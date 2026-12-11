#pragma once
// COP_ENGINE_PATCH: COP-ENG-315
#include <memory>
#include <string>
namespace PFMiniOS
{
class Audio
{
public:
    Audio();
    ~Audio();
    bool Start(const std::wstring& library,unsigned queueMs=300,unsigned prebufferMs=100,unsigned outputMs=100);
    void Stop();
    void Gain(float value);
    void Push(const unsigned char* samples, unsigned size);
private:
    struct Impl;
    std::unique_ptr<Impl> impl;
};
}
