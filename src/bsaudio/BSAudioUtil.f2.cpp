// Functions of bsaudio/BSAudioUtil in the original source (src: PDB 1.10.155).
#include "f4_common.h"

// @f4 0x141aedff0  bsaudio/BSAudioUtil.cpp:87
extern "C" float __cdecl log10f(float value);

// src: reasoned; a linear gain in decibels (20 * log10), or -FLT_MAX for silence. Name unknown.
float BSAudioUtil_AmplitudeRatioToDecibels(float afVolume)
{
    if (afVolume != 0.0f) {
        return log10f(afVolume) * 20.0f;
    }
    return -3.402823466e+38f;
}
