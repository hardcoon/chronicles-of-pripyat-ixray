#pragma once
// COP_ENGINE_PATCH: COP-ENG-315
#include "MiniOSRfb.h"
namespace PFMiniOS
{
bool IsTexture(const char* name);
void Command(const char* args);
void Status(char* output, unsigned size);
std::shared_ptr<const Frame> CurrentFrame();
void WorldReset();
void Shutdown();
}
