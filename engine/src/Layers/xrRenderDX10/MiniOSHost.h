#pragma once
// COP_ENGINE_PATCH: COP-ENG-315 - process and persistent-session owner.
#include <atomic>
#include <functional>
#include <memory>
#include <string>

namespace PFMiniOS
{
enum class PowerState : unsigned { Off, Starting, Running, Saving, Error };
struct HostConfig
{
    std::wstring addonRoot;
    std::wstring userRoot;
};
struct HostStatus
{
    PowerState state = PowerState::Off;
    std::string error;
    unsigned processId = 0;
    unsigned displayWidth = 0, displayHeight = 0;
    unsigned memoryMiB = 0, cpuCores = 0, targetFps = 0;
    bool guestShutdown = false;
};
class Host
{
public:
    using Connected = std::function<void(unsigned)>;
    using Disconnected = std::function<void()>;
    Host(HostConfig config, Connected connected, Disconnected disconnected, Disconnected beforeSave = {});
    ~Host();
    Host(const Host&) = delete;
    Host& operator=(const Host&) = delete;
    void Power(bool on,unsigned monitorRefresh = 60);
    bool Restart(bool resetSystem,unsigned monitorRefresh = 60);
    HostStatus Status() const;
    void Shutdown();
private:
    struct Impl;
    std::unique_ptr<Impl> impl;
};
}
