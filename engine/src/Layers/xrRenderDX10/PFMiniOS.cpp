#include "stdafx.h"
// COP_ENGINE_PATCH: COP-ENG-315 - native Lua/renderer facade; no process waits on a frame.
#include "PFMiniOS.h"
#include "MiniOSHost.h"
#include "MiniOSAudio.h"
#include "MiniOSSettings.h"
#include "../../xrCore/appinfo.h"
#include <atomic>
#include <cmath>
#include <filesystem>
#include <mutex>
#include <stdexcept>

namespace PFMiniOS
{
namespace
{
std::wstring NativePath(const char* value)
{
    const int length = int(strlen(value));
    UINT encoding = CP_UTF8;
    int count = MultiByteToWideChar(encoding, MB_ERR_INVALID_CHARS, value, length, nullptr, 0);
    if (!count) { encoding = CP_ACP; count = MultiByteToWideChar(encoding, 0, value, length, nullptr, 0); }
    std::wstring result(count, 0);
    MultiByteToWideChar(encoding, 0, value, length, result.data(), count);
    return result;
}
struct Service
{
    Audio audio;
    Rfb rfb;
    std::unique_ptr<Host> host;
    std::atomic<bool> focused{false};
    mutable std::mutex errorMutex;
    std::string transportError;
    std::wstring mpv;
    Service()
        : rfb([this](const unsigned char* data, unsigned size) { audio.Push(data, size); },
            [this](const std::string& value) {
                std::lock_guard<std::mutex> guard(errorMutex); transportError = value;
                Msg("! [MiniOS] transport: %s", value.c_str());
            })
    {
        string_path addonPath, userPath;
        FS.update_path(addonPath, "$arch_dir_addons$", "~pf-minios\\");
        FS.update_path(userPath, "$app_data_root$", "minios\\");
        wchar_t module[32768]{};
        const DWORD length = GetModuleFileNameW(nullptr, module, DWORD(std::size(module)));
        if (!length || length >= std::size(module)) throw std::runtime_error("Cannot locate MiniOS audio runtime");
        mpv = (std::filesystem::path(module).parent_path()/L"pf_tv"/L"libmpv-2.dll").wstring();
        host.reset(new Host({NativePath(addonPath), NativePath(userPath)},
            [this,config=std::filesystem::path(NativePath(addonPath))/L"configs"/L"pf_minios.ltx"](unsigned port) {
                { std::lock_guard<std::mutex> guard(errorMutex); transportError.clear(); }
                const auto settings=LoadSettings(config);
                if (!audio.Start(mpv,settings.audioQueueMs,settings.audioPrebufferMs,settings.audioOutputMs)) Msg("! [MiniOS] TV libmpv PCM output is unavailable");
                rfb.Start(port);
                Msg("* [MiniOS] framebuffer connected to 127.0.0.1:%u", port);
            },
            [this] { rfb.Stop(); audio.Stop(); focused = false; },
            [this] { focused = false; rfb.ReleaseBeforeSave(); }));
    }
    ~Service() { host->Shutdown(); rfb.Stop(); audio.Stop(); }
    std::string Error() const
    {
        std::lock_guard<std::mutex> guard(errorMutex); return transportError;
    }
};
std::shared_ptr<Service> service;
std::mutex initializeMutex;
std::atomic<bool> shuttingDown{false};
std::atomic<bool> startupHandled{false}; // COP-ENG-315: process-owned, survives Lua/F9.
std::string initializationError;
unsigned MonitorRefresh()
{
    const SDL_DisplayID display=SDL_GetDisplayForWindow(g_AppInfo.Window);
    const SDL_DisplayMode* mode=display ? SDL_GetCurrentDisplayMode(display) : nullptr;
    if(!mode && display)mode=SDL_GetDesktopDisplayMode(display);
    return mode && std::isfinite(mode->refresh_rate) && mode->refresh_rate>=30.f ?
        std::clamp(unsigned(std::lround(mode->refresh_rate)),30u,240u) : 60u;
}
std::shared_ptr<Service> EnsureService()
{
    // Missing or disabled addon is a supported state, with no background work.
    if (!FS.exist("$game_scripts$", "pf_minios.script") || !FS.exist("$game_config$", "pf_minios.ltx")) return {};
    auto current = std::atomic_load(&service);
    if (current || shuttingDown) return current;
    std::lock_guard<std::mutex> guard(initializeMutex);
    current = std::atomic_load(&service);
    if (!current)
    {
        try { current = std::make_shared<Service>(); std::atomic_store(&service, current); initializationError.clear(); }
        catch (const std::exception& error) { initializationError = error.what(); Msg("! [MiniOS] %s", error.what()); }
    }
    return current;
}
std::string Hex(const std::string& text)
{
    static const char digits[] = "0123456789abcdef";
    std::string result;
    for (size_t index = 0; index < text.size() && index < 80; ++index)
    {
        const unsigned byte = static_cast<unsigned char>(text[index]);
        result += digits[byte >> 4]; result += digits[byte & 15];
    }
    return result.empty() ? "-" : result;
}
// Lua DIK_keys are SDL physical scan codes in this engine. RFB uses the
// PC set-1/QEMU extended codes, independent of the host keyboard layout.
unsigned GuestKey(unsigned code)
{
    static constexpr unsigned letters[] = {30,48,46,32,18,33,34,35,23,36,37,38,50,
        49,24,25,16,19,31,20,22,47,17,45,21,44};
    if (code >= 4 && code <= 29) return letters[code - 4];
    if (code >= 30 && code <= 38) return code - 28;
    if (code == 39) return 11;
    if (code >= 58 && code <= 67) return code + 1;
    if (code == 68 || code == 69) return code + 19;
    switch (code)
    {
    case 40: return 28; case 41: return 1; case 42: return 14; case 43: return 15;
    case 44: return 57; case 45: return 12; case 46: return 13; case 47: return 26;
    case 48: return 27; case 49: return 43; case 50: return 86; case 51: return 39;
    case 52: return 40; case 53: return 41; case 54: return 51; case 55: return 52;
    case 56: return 53; case 57: return 58; case 70: return 183; case 71: return 70;
    case 72: return 197; case 73: return 210; case 74: return 199; case 75: return 201;
    case 76: return 211; case 77: return 207; case 78: return 209; case 79: return 205;
    case 80: return 203; case 81: return 208; case 82: return 200; case 83: return 69;
    case 84: return 181; case 85: return 55; case 86: return 74; case 87: return 78;
    case 88: return 156; case 89: return 79; case 90: return 80; case 91: return 81;
    case 92: return 75; case 93: return 76; case 94: return 77; case 95: return 71;
    case 96: return 72; case 97: return 73; case 98: return 82; case 99: return 83;
    case 100: return 86; case 101: return 221;
    case 224: return 29; case 225: return 42; case 226: return 56;
    case 228: return 157; case 229: return 54; case 230: return 184;
    default: return 0;
    }
}
}
bool IsTexture(const char* name)
{
    if (!name) return false;
    const char* tail = name;
    for (const char* ch = name; *ch; ++ch) if (*ch == '\\' || *ch == '/') tail = ch + 1;
    return _stricmp(tail, "pf_minios_screen") == 0;
}
void Command(const char* args)
{
    if (!args || shuttingDown) return;
    if (!FS.exist("$game_scripts$", "pf_minios.script") || !FS.exist("$game_config$", "pf_minios.ltx")) return;
    auto current = std::atomic_load(&service);
    unsigned value = 0, code = 0, buttons = 0; int wheel = 0; float x = 0, y = 0, gain = 0; char trailing = 0;
    if (sscanf(args, "resume %u %c", &value, &trailing) == 1 && value <= 1)
    {
        if (!startupHandled.exchange(true) && value)
        {
            current = EnsureService();
            if (current) current->host->Power(true,MonitorRefresh());
        }
    }
    else if (sscanf(args, "power %u %c", &value, &trailing) == 1 && value <= 1)
    {
        startupHandled = true;
        if (value) current = EnsureService();
        if (current)
        {
            if (!value) { current->focused = false; current->rfb.Release(); }
            current->host->Power(value != 0,MonitorRefresh());
        }
    }
    else if(!strcmp(args,"restart") || !strcmp(args,"reset-system"))
    {
        const bool reset=!strcmp(args,"reset-system");
        if(reset && !current)current=EnsureService();
        if(current)current->host->Restart(reset,MonitorRefresh());
    }
    else if (!current) return;
    else if (sscanf(args, "video %u %c", &value, &trailing) == 1 && value <= 1) current->rfb.Visible(value != 0);
    else if (sscanf(args, "focus %u %c", &value, &trailing) == 1 && value <= 1)
    {
        current->focused = value != 0;
        if (!value) current->rfb.Release();
    }
    else if (sscanf(args, "gain %f %c", &gain, &trailing) == 1 && std::isfinite(gain) && gain >= 0 && gain <= 100)
        current->audio.Gain(gain);
    else if (current->focused && sscanf(args, "key %u %u %c", &code, &value, &trailing) == 2 && value <= 1)
        { const unsigned scan = GuestKey(code); if (scan) current->rfb.Key(scan, value != 0); }
    else if (current->focused && sscanf(args, "pointer %f %f %u %d %c", &x, &y, &buttons, &wheel, &trailing) == 4)
        current->rfb.Pointer(x, y, buttons, wheel);
}
void Status(char* output, unsigned size)
{
    auto current = std::atomic_load(&service);
    HostStatus status;
    std::shared_ptr<const Frame> frame;
    std::string error;
    if (current)
    {
        status = current->host->Status(); frame = current->rfb.Current();
        error = status.error.empty() ? current->Error() : status.error;
    }
    else
    {
        std::lock_guard<std::mutex> guard(initializeMutex);
        error = initializationError;
        if (!error.empty()) status.state = PowerState::Error;
    }
    _snprintf_s(output, size, _TRUNCATE, "MO2 %u %u %u %u %llu %s %u %u %u %u %u %u",
        unsigned(status.state), status.processId, frame ? frame->width : 1024u,
        frame ? frame->height : 768u, frame ? frame->serial : 0ull, Hex(error).c_str(), status.displayWidth, status.displayHeight,
        status.memoryMiB,status.cpuCores,status.targetFps,status.guestShutdown?1u:0u);
}
std::shared_ptr<const Frame> CurrentFrame()
{
    auto current = std::atomic_load(&service);
    if (!current) return {};
    const auto state = current->host->Status().state;
    if (state == PowerState::Off) return {};
    return current->rfb.Current();
}
void WorldReset()
{
    auto current = std::atomic_load(&service);
    if (!current) return;
    current->focused = false;
    current->rfb.Release(); current->rfb.Visible(false); current->audio.Gain(0);
}
void Shutdown()
{
    shuttingDown = true;
    auto current = std::atomic_exchange(&service, std::shared_ptr<Service>{});
    if (current) { current->focused = false; current->rfb.Release(); current->host->Shutdown(); }
}
}
