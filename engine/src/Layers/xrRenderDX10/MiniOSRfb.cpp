#ifndef PF_MINIOS_STANDALONE
#include "stdafx.h"
#endif
// COP_ENGINE_PATCH: COP-ENG-315
#include <winsock2.h>
#include <ws2tcpip.h>
#include <windows.h>
#include "MiniOSRfb.h"
#include <algorithm>
#include <array>
#include <atomic>
#include <chrono>
#include <cmath>
#include <cstring>
#include <deque>
#include <future>
#include <mutex>
#include <stdexcept>
#include <thread>
#pragma comment(lib, "ws2_32.lib")
namespace PFMiniOS
{
namespace
{
unsigned RfbU16(const unsigned char* b) { return unsigned(b[0]) * 256 + b[1]; }
unsigned RfbU32(const unsigned char* b)
{ return (unsigned(b[0]) << 24) | (unsigned(b[1]) << 16) | (unsigned(b[2]) << 8) | b[3]; }
void RfbPut16(std::vector<unsigned char>& o, unsigned v)
{ o.push_back(static_cast<unsigned char>(v >> 8)); o.push_back(static_cast<unsigned char>(v)); }
void RfbPut32(std::vector<unsigned char>& o, unsigned v) { RfbPut16(o, v >> 16); RfbPut16(o, v); }
unsigned KeySym(unsigned code)
{
    static const char digits[] = "1234567890-=";
    static const char upper[] = "qwertyuiop[]";
    static const char middle[] = "asdfghjkl;'";
    static const char lower[] = "zxcvbnm,./";
    if (code >= 2 && code <= 13) return digits[code - 2];
    if (code >= 16 && code <= 27) return upper[code - 16];
    if (code >= 30 && code <= 40) return middle[code - 30];
    if (code >= 44 && code <= 53) return lower[code - 44];
    if (code >= 59 && code <= 68) return 0xffbe + code - 59;
    switch (code)
    {
    case 1: return 0xff1b; case 14: return 0xff08; case 15: return 0xff09;
    case 28: return 0xff0d; case 29: return 0xffe3; case 42: return 0xffe1;
    case 54: return 0xffe2; case 56: return 0xffe9; case 57: return ' ';
    case 58: return 0xffe5; case 69: return 0xff7f; case 70: return 0xff14;
    case 71: return 0xffb7; case 72: return 0xffb8; case 73: return 0xffb9;
    case 74: return 0xffad; case 75: return 0xffb4; case 76: return 0xffb5;
    case 77: return 0xffb6; case 78: return 0xffab; case 79: return 0xffb1;
    case 80: return 0xffb2; case 81: return 0xffb3; case 82: return 0xffb0;
    case 83: return 0xffae; case 86: return '<'; case 87: return 0xffc8;
    case 88: return 0xffc9; case 156: return 0xff8d; case 157: return 0xffe4;
    case 181: return 0xffaf; case 184: return 0xffea; case 197: return 0xff13;
    case 199: return 0xff50; case 200: return 0xff52; case 201: return 0xff55;
    case 203: return 0xff51; case 205: return 0xff53; case 207: return 0xff57;
    case 208: return 0xff54; case 209: return 0xff56; case 210: return 0xff63;
    case 211: return 0xffff; case 41: return 0x60; case 43: return '\\';
    case 221: return 0xff67;
    default: return 0;
    }
}
}
struct Rfb::Impl
{
    struct Event
    {
        unsigned kind = 0, code = 0, buttons = 0;
        bool down = false;
        float x = 0, y = 0;
        int wheel = 0;
        std::shared_ptr<std::promise<void>> flushed;
    };
    Audio audio;
    Error error;
    std::atomic<bool> stop{false}, visible{false};
    mutable std::mutex queueMutex;
    std::deque<Event> input;
    std::thread worker;
    SOCKET sock = INVALID_SOCKET;
    unsigned port = 0, width = 0, height = 0;
    std::vector<unsigned char> working;
    std::shared_ptr<const Frame> published;
    std::uint64_t serial = 0;
    std::array<bool, 256> held{};
    bool extendedKeys = false, audioEnabled = false, requestPending = false;
    std::array<char,65536> receiveBuffer{};
    size_t receivePosition=0,receiveSize=0;
    unsigned pointerX = 0, pointerY = 0;
    bool winsock = false;
    Impl(Audio onAudio, Error onError) : audio(std::move(onAudio)), error(std::move(onError))
    {
        WSADATA data{};
        if (WSAStartup(MAKEWORD(2, 2), &data) != 0) throw std::runtime_error("VNC Winsock startup failed");
        winsock = true;
    }
    ~Impl() { Stop(); if (winsock) WSACleanup(); }
    void Send(const std::vector<unsigned char>& bytes)
    {
        size_t position = 0;
        while (position < bytes.size())
        {
            const int count = send(sock, reinterpret_cast<const char*>(bytes.data() + position), int(bytes.size() - position), 0);
            if (count <= 0) throw std::runtime_error("MiniOS VNC send failed");
            position += count;
        }
    }
    void SendKey(unsigned code, bool down)
    {
        const unsigned symbol = KeySym(code);
        std::vector<unsigned char> packet;
        if (extendedKeys)
        {
            packet = {255, 0}; RfbPut16(packet, down ? 1 : 0); RfbPut32(packet, symbol);
            RfbPut32(packet, code == 197 ? 0xc6 : code == 183 ? 0x54 : code);
        }
        else
        {
            if (!symbol) return;
            packet = {4, static_cast<unsigned char>(down), 0, 0}; RfbPut32(packet, symbol);
        }
        Send(packet); held[code] = down;
    }
    void SendPointer(unsigned buttons)
    {
        std::vector<unsigned char> packet{5, static_cast<unsigned char>(buttons)};
        RfbPut16(packet, pointerX); RfbPut16(packet, pointerY); Send(packet);
    }
    void DrainInput()
    {
        std::deque<Event> events;
        { std::lock_guard<std::mutex> guard(queueMutex); events.swap(input); }
        for (const auto& event : events)
        {
            if (event.kind == 0) SendKey(event.code, event.down);
            else if (event.kind == 1)
            {
                pointerX = unsigned(event.x * (width - 1) + .5f);
                pointerY = unsigned(event.y * (height - 1) + .5f);
                if (event.wheel) SendPointer(event.buttons | (event.wheel > 0 ? 8u : 16u));
                SendPointer(event.buttons);
            }
            else
            {
                for (unsigned code = 0; code < held.size(); ++code) if (held[code]) SendKey(code, false);
                SendPointer(0);
            }
            if (event.flushed) event.flushed->set_value();
        }
        // COP_ENGINE_PATCH: COP-ENG-315 - the server owns the configured FPS.
        // Keep one request outstanding, without a second 15 ms client ceiling.
        if (visible && !requestPending && width && height)
        {
            std::vector<unsigned char> packet{3, 1, 0, 0, 0, 0};
            RfbPut16(packet, width); RfbPut16(packet, height); Send(packet);
            requestPending = true;
        }
    }
    void Read(void* target, size_t size, bool pump = true)
    {
        size_t done = 0;
        while (done < size)
        {
            if (stop) throw std::runtime_error("MiniOS VNC stopped");
            if(receivePosition<receiveSize)
            {
                const auto count=(std::min)(size-done,receiveSize-receivePosition);
                std::memcpy(static_cast<char*>(target)+done,receiveBuffer.data()+receivePosition,count);
                receivePosition+=count;done+=count;continue;
            }
            if (pump) DrainInput();
            fd_set readable; FD_ZERO(&readable); FD_SET(sock, &readable);
            timeval interval{0, 4000};
            const int ready = select(0, &readable, nullptr, nullptr, &interval);
            if (ready == SOCKET_ERROR) throw std::runtime_error("MiniOS VNC socket failed");
            if (!ready) continue;
            const int count = recv(sock, receiveBuffer.data(), int(receiveBuffer.size()), 0);
            if (count <= 0) throw std::runtime_error("MiniOS VNC connection closed");
            receivePosition=0;receiveSize=size_t(count);
        }
    }
    unsigned U8(bool pump = true) { unsigned char value; Read(&value, 1, pump); return value; }
    unsigned U16(bool pump = true) { unsigned char bytes[2]; Read(bytes, 2, pump); return RfbU16(bytes); }
    unsigned U32(bool pump = true) { unsigned char bytes[4]; Read(bytes, 4, pump); return RfbU32(bytes); }
    void Skip(size_t size, bool pump = true)
    {
        if (size > 16 * 1024 * 1024) throw std::runtime_error("Oversized MiniOS VNC message");
        unsigned char bytes[4096];
        while (size) { const size_t count = (std::min)(size, sizeof(bytes)); Read(bytes, count, pump); size -= count; }
    }
    void Resize(unsigned w, unsigned h)
    {
        if (!w || !h || w > 2048 || h > 2048) throw std::runtime_error("Unsupported MiniOS screen size");
        width = w; height = h; working.assign(size_t(w) * h * 4, 0);
    }
    void Handshake()
    {
        char version[12]; Read(version, sizeof(version), false);
        if (std::memcmp(version, "RFB 003.", 8) != 0) throw std::runtime_error("Invalid MiniOS VNC server");
        Send({'R','F','B',' ','0','0','3','.','0','0','8','\n'});
        const unsigned count = U8(false);
        if (!count) throw std::runtime_error("MiniOS VNC security negotiation failed");
        bool none = false;
        for (unsigned index = 0; index < count; ++index) if (U8(false) == 1) none = true;
        if (!none) throw std::runtime_error("Unexpected MiniOS VNC authentication");
        Send({1});
        if (U32(false) != 0) throw std::runtime_error("MiniOS VNC authentication failed");
        Send({1});
        const unsigned w = U16(false), h = U16(false); Skip(16, false);
        Skip(U32(false), false); Resize(w, h);
        std::vector<unsigned char> format{0, 0, 0, 0, 32, 24, 0, 1};
        RfbPut16(format, 255); RfbPut16(format, 255); RfbPut16(format, 255);
        format.insert(format.end(), {16, 8, 0, 0, 0, 0}); Send(format);
        const int encodings[] = {0, 1, -223, -258, -259, -257};
        std::vector<unsigned char> supported{2, 0}; RfbPut16(supported, 6);
        for (int encoding : encodings) RfbPut32(supported, static_cast<unsigned>(encoding));
        Send(supported);
        std::vector<unsigned char> first{3, 0, 0, 0, 0, 0};
        RfbPut16(first, width); RfbPut16(first, height); Send(first); requestPending = true;
    }
    void Publish()
    {
        auto result = std::make_shared<Frame>();
        result->width = width; result->height = height; result->serial = ++serial; result->pixels = working;
        // RFB's unused channel is not alpha. A valid black desktop must stay opaque.
        for (size_t byte = 3; byte < result->pixels.size(); byte += 4) result->pixels[byte] = 255;
        std::atomic_store(&published, std::shared_ptr<const Frame>(std::move(result)));
    }
    void Framebuffer()
    {
        U8(); const unsigned count = U16();
        if (count > 4096) throw std::runtime_error("Too many MiniOS VNC rectangles");
        bool changed = false;
        for (unsigned rect = 0; rect < count; ++rect)
        {
            const unsigned x = U16(), y = U16(), w = U16(), h = U16();
            const int encoding = static_cast<std::int32_t>(U32());
            if (encoding == -223) { Resize(w, h); changed = true; continue; }
            if (encoding == -258) { extendedKeys = true; continue; }
            if (encoding == -257) continue;
            if (encoding == -259)
            {
                if (!audioEnabled)
                {
                    std::vector<unsigned char> audioFormat{255, 1, 0, 2, 3, 2};
                    RfbPut32(audioFormat, 48000); Send(audioFormat);
                    Send({255, 1, 0, 0}); audioEnabled = true;
                }
                continue;
            }
            if (x + w > width || y + h > height) throw std::runtime_error("Invalid MiniOS VNC rectangle");
            if (encoding == 0)
            {
                if(x==0 && w==width)Read(working.data()+size_t(y)*width*4,size_t(w)*h*4);
                else for (unsigned row = 0; row < h; ++row)
                    Read(working.data() + (size_t(y + row) * width + x) * 4, size_t(w) * 4);
            }
            else if (encoding == 1)
            {
                const unsigned sourceX = U16(), sourceY = U16();
                if (sourceX + w > width || sourceY + h > height) throw std::runtime_error("Invalid MiniOS VNC copy");
                if (y > sourceY)
                    for (unsigned row = h; row > 0; --row)
                        std::memmove(working.data() + (size_t(y + row - 1) * width + x) * 4,
                            working.data() + (size_t(sourceY + row - 1) * width + sourceX) * 4, size_t(w) * 4);
                else for (unsigned row = 0; row < h; ++row)
                    std::memmove(working.data() + (size_t(y + row) * width + x) * 4,
                        working.data() + (size_t(sourceY + row) * width + sourceX) * 4, size_t(w) * 4);
            }
            else throw std::runtime_error("Unsupported MiniOS VNC rectangle encoding");
            changed = true;
        }
        requestPending = false;
        if (changed) Publish();
    }
    void Message()
    {
        switch (U8())
        {
        case 0: Framebuffer(); break;
        case 1: { U8(); U16(); const unsigned colors = U16(); Skip(size_t(colors) * 6); break; }
        case 2: break;
        case 3: Skip(3); Skip(U32()); break;
        case 255:
        {
            if (U8() != 1) throw std::runtime_error("Unknown MiniOS VNC extension");
            const unsigned operation = U16();
            if (operation <= 1) break;
            if (operation != 2) throw std::runtime_error("Unknown MiniOS audio operation");
            const unsigned size = U32();
            if (size > 1024 * 1024 || size % 4) throw std::runtime_error("Invalid MiniOS audio packet");
            std::vector<unsigned char> samples(size);
            if (size) { Read(samples.data(), samples.size()); if (audio) audio(samples.data(), size); }
            break;
        }
        default: throw std::runtime_error("Unknown MiniOS VNC server message");
        }
    }
    void Run()
    {
        try
        {
            sockaddr_in address{}; address.sin_family = AF_INET;
            address.sin_addr.s_addr = htonl(INADDR_LOOPBACK); address.sin_port = htons(u_short(port));
            const auto deadline = std::chrono::steady_clock::now() + std::chrono::seconds(15);
            do
            {
                sock = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
                if (connect(sock, reinterpret_cast<sockaddr*>(&address), sizeof(address)) == 0) break;
                closesocket(sock); sock = INVALID_SOCKET;
                if (stop) return;
                std::this_thread::sleep_for(std::chrono::milliseconds(50));
            } while (std::chrono::steady_clock::now() < deadline);
            if (sock == INVALID_SOCKET) throw std::runtime_error("MiniOS VNC startup timeout");
            DWORD timeout = 1000;
            setsockopt(sock, SOL_SOCKET, SO_SNDTIMEO, reinterpret_cast<char*>(&timeout), sizeof(timeout));
            int noDelay = 1;
            setsockopt(sock, IPPROTO_TCP, TCP_NODELAY, reinterpret_cast<char*>(&noDelay), sizeof(noDelay));
            Handshake();
            while (!stop) Message();
        }
        catch (const std::exception& failure) { if (!stop && error) error(failure.what()); }
        if (sock != INVALID_SOCKET) closesocket(sock);
        sock = INVALID_SOCKET;
    }
    void Stop()
    {
        stop = true;
        if (worker.joinable()) worker.join();
        { std::lock_guard<std::mutex> guard(queueMutex); input.clear(); }
    }
    void Start(unsigned value)
    {
        Stop(); port = value; stop = false; held.fill(false); extendedKeys = false;
        audioEnabled = false; requestPending = false; width = height = 0;
        receivePosition=receiveSize=0;
        working.clear(); std::atomic_store(&published, std::shared_ptr<const Frame>{});
        worker = std::thread([this] { Run(); });
    }
    void Queue(Event event)
    {
        std::lock_guard<std::mutex> guard(queueMutex);
        if (input.size() >= 1024) { input.clear(); Event release; release.kind = 2; input.push_back(release); }
        if (event.kind == 1 && !event.wheel && !input.empty() && input.back().kind == 1 &&
            !input.back().wheel && input.back().buttons == event.buttons) input.back() = event;
        else input.push_back(event);
    }
};
Rfb::Rfb(Audio audio, Error error) : impl(new Impl(std::move(audio), std::move(error))) {}
Rfb::~Rfb() = default;
void Rfb::Start(unsigned port) { impl->Start(port); }
void Rfb::Stop() { impl->Stop(); }
void Rfb::Visible(bool value) { impl->visible = value; }
void Rfb::Key(unsigned code, bool down)
{
    if (!code || code > 255 || code == 219 || code == 220) return;
    Impl::Event event; event.code = code; event.down = down; impl->Queue(event);
}
void Rfb::Pointer(float x, float y, unsigned buttons, int wheel)
{
    if (!std::isfinite(x) || !std::isfinite(y) || x < 0 || y < 0 || x > 1 || y > 1) return;
    Impl::Event event; event.kind = 1; event.x = x; event.y = y; event.buttons = buttons & 7;
    event.wheel = wheel; impl->Queue(event);
}
void Rfb::Release() { Impl::Event event; event.kind = 2; impl->Queue(event); }
void Rfb::ReleaseBeforeSave()
{
    Impl::Event event; event.kind = 2; event.flushed = std::make_shared<std::promise<void>>();
    auto done = event.flushed->get_future(); impl->Queue(std::move(event));
    done.wait_for(std::chrono::milliseconds(500));
}
std::shared_ptr<const Frame> Rfb::Current() const { return std::atomic_load(&impl->published); }
}
