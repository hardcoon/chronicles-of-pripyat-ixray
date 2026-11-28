#pragma once

#include "Sound.h"

extern "C" XRSOUND_API void xrVehicleRadioSetMix(ref_sound& sound, const Fvector& position,
    bool listener_relative, float volume);
