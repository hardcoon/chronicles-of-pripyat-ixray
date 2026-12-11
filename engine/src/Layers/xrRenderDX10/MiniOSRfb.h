#pragma once
// COP_ENGINE_PATCH: COP-ENG-315 - bounded framebuffer/audio transport.
#include <cstdint>
#include <functional>
#include <memory>
#include <string>
#include <vector>
namespace PFMiniOS
{
struct Frame
{
    unsigned width = 1024, height = 768;
    std::uint64_t serial = 0;
    std::vector<unsigned char> pixels;
};
class Rfb
{
public:
    using Audio = std::function<void(const unsigned char*, unsigned)>;
    using Error = std::function<void(const std::string&)>;
    Rfb(Audio audio, Error error);
    ~Rfb();
    void Start(unsigned port);
    void Stop();
    void Visible(bool value);
    void Key(unsigned scanCode, bool down);
    void Pointer(float x, float y, unsigned buttons, int wheel);
    void Release();
    void ReleaseBeforeSave(); // worker-only fence, never called on a render/game frame
    std::shared_ptr<const Frame> Current() const;
private:
    struct Impl;
    std::unique_ptr<Impl> impl;
};
}
