#ifndef PF_MINIOS_STANDALONE
#include "stdafx.h"
#endif
// COP_ENGINE_PATCH: COP-ENG-315 - use the existing TV libmpv, a separate PCM-only core.
#include <windows.h>
#include "MiniOSAudio.h"
#include "mpv/client.h"
#include "mpv/stream_cb.h"
#include <algorithm>
#include <atomic>
#include <chrono>
#include <condition_variable>
#include <cstdio>
#include <cstring>
#include <deque>
#include <mutex>

namespace PFMiniOS
{
struct Audio::Impl
{
    HMODULE library = nullptr;
    mpv_handle* core = nullptr;
    std::mutex apiMutex, pcmMutex;
    std::condition_variable readable;
    std::deque<unsigned char> pcm;
    std::atomic<float> desiredGain{0};
    float appliedGain = -1;
    bool ended = true;
    bool primed = false;
    size_t queueBytes = 57600, prebufferBytes = 19200;
    unsigned prebufferMs = 100;
#define MINIOS_MPV(name) decltype(&mpv_##name) name = nullptr
    MINIOS_MPV(create);
    MINIOS_MPV(set_option_string);
    MINIOS_MPV(initialize);
    MINIOS_MPV(command_async);
    MINIOS_MPV(wait_event);
    MINIOS_MPV(terminate_destroy);
    MINIOS_MPV(stream_cb_add_ro);
#undef MINIOS_MPV
    static int64_t Read(void* cookie, char* target, uint64_t size)
    {
        auto& self = *static_cast<Impl*>(cookie);
        std::unique_lock<std::mutex> guard(self.pcmMutex);
        self.readable.wait(guard, [&] { return self.ended || !self.pcm.empty(); });
        if (self.ended) return 0;
        // COP_ENGINE_PATCH: COP-ENG-315 - absorb bursty TCG/VNC audio before
        // starting the hardware clock. Short sounds still play after the wait.
        if(!self.primed)
        {
            self.readable.wait_for(guard,std::chrono::milliseconds(self.prebufferMs),[&]{return self.ended || self.pcm.size()>=self.prebufferBytes;});
            if(self.ended)return 0;
            self.primed=true;
        }
        const auto count = (std::min)(size, uint64_t(self.pcm.size()));
        for (size_t index = 0; index < count; ++index) { target[index] = char(self.pcm.front()); self.pcm.pop_front(); }
        return int64_t(count);
    }
    static void Cancel(void* cookie)
    {
        auto& self = *static_cast<Impl*>(cookie);
        { std::lock_guard<std::mutex> guard(self.pcmMutex); self.ended = true; }
        self.readable.notify_all();
    }
    static void Close(void*) {}
    static int Open(void* cookie, char*, mpv_stream_cb_info* info)
    {
        info->cookie = cookie; info->read_fn = Read; info->seek_fn = nullptr;
        info->size_fn = nullptr; info->close_fn = Close; info->cancel_fn = Cancel;
        return 0;
    }
    void Stop()
    {
        { std::lock_guard<std::mutex> guard(pcmMutex); ended = true; pcm.clear(); }
        readable.notify_all();
        std::lock_guard<std::mutex> guard(apiMutex);
        if (core) { terminate_destroy(core); core = nullptr; }
        if (library) { FreeLibrary(library); library = nullptr; }
        appliedGain = -1;
    }
    bool Start(const std::wstring& path,unsigned queueMs,unsigned initialMs,unsigned outputMs)
    {
        Stop();
        std::lock_guard<std::mutex> guard(apiMutex);
        library = LoadLibraryExW(path.c_str(), nullptr, LOAD_WITH_ALTERED_SEARCH_PATH);
        if (!library) return false;
#define MINIOS_LOAD(name) name = reinterpret_cast<decltype(name)>(GetProcAddress(library, "mpv_" #name)); if (!name) return false
        MINIOS_LOAD(create); MINIOS_LOAD(set_option_string); MINIOS_LOAD(initialize);
        MINIOS_LOAD(command_async); MINIOS_LOAD(wait_event); MINIOS_LOAD(terminate_destroy); MINIOS_LOAD(stream_cb_add_ro);
#undef MINIOS_LOAD
        core = create();
        if (!core) return false;
        const char* options[][2] = {
            {"config", "no"}, {"terminal", "no"}, {"input-default-bindings", "no"},
            {"load-scripts", "no"}, {"ytdl", "no"}, {"video", "no"}, {"vo", "null"},
            {"cache", "no"}, {"demuxer", "rawaudio"}, {"demuxer-rawaudio-format", "s16le"},
            {"demuxer-rawaudio-rate", "48000"}, {"demuxer-rawaudio-channels", "stereo"},
            {"volume", "0"}
        };
        for (const auto& option : options)
            if (set_option_string(core, option[0], option[1]) < 0) return false;
        char output[32];sprintf_s(output,"%.3f",std::clamp(outputMs,20u,500u)/1000.0);
        if(set_option_string(core,"audio-buffer",output)<0)return false;
        if (initialize(core) < 0 || stream_cb_add_ro(core, "minios-pcm", this, Open) < 0) return false;
        {
            std::lock_guard<std::mutex> pcmGuard(pcmMutex);ended=false;pcm.clear();primed=false;
            queueBytes=std::clamp(queueMs,100u,1000u)*192;
            prebufferMs=std::min(initialMs,unsigned(queueBytes/192));prebufferBytes=prebufferMs*192;
        }
        const char* command[] = {"loadfile", "minios-pcm://session", "replace", nullptr};
        return command_async(core, 0, command) >= 0;
    }
    void Push(const unsigned char* data, unsigned size)
    {
        {
            std::lock_guard<std::mutex> guard(pcmMutex);
            if (ended) return;
            // Bounded stereo S16/48kHz queue. Drop complete sample frames only.
            const size_t limit = queueBytes;
            if (size >= limit) { data += size - limit; size = unsigned(limit); pcm.clear(); }
            while (pcm.size() + size > limit) pcm.pop_front();
            pcm.insert(pcm.end(), data, data + size);
        }
        readable.notify_one();
        std::lock_guard<std::mutex> guard(apiMutex);
        if (!core) return;
        const float gain = desiredGain.load();
        if (gain != appliedGain)
        {
            char text[32]; sprintf_s(text, "%.3f", gain);
            const char* command[] = {"set", "volume", text, nullptr};
            command_async(core, 0, command); appliedGain = gain;
        }
        // Consume acknowledgements so a long-running desktop cannot grow the mpv event queue.
        for (unsigned count = 0; count < 32; ++count)
            if (wait_event(core, 0)->event_id == MPV_EVENT_NONE) break;
    }
    ~Impl() { Stop(); }
};
Audio::Audio() : impl(new Impl) {}
Audio::~Audio() = default;
bool Audio::Start(const std::wstring& path,unsigned queueMs,unsigned prebufferMs,unsigned outputMs) { return impl->Start(path,queueMs,prebufferMs,outputMs); }
void Audio::Stop() { impl->Stop(); }
void Audio::Gain(float value) { impl->desiredGain = (std::max)(0.f, (std::min)(100.f, value)); }
void Audio::Push(const unsigned char* samples, unsigned size) { impl->Push(samples, size); }
}
