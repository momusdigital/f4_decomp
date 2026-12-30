// Functions of shared/misc/OldScreenEffectControl in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <math.h>
#include "NiPoint2.h"

// @f4 0x1401e2570  shared/misc/OldScreenEffectControl.cpp:49
struct OldScreenEffectControl {
    NiPoint2 UVOffset;
    float impulseOutput, scale, phase, phaseRate, waveAmplitude, waveFrequency;
    float shortMin, shortMax, longMin, longMax, extraFrequency, extraBias;
    float intervalMin, intervalMax, reserved, impulse, decay, waveTime;
    float interval, toggleTime, delay, amplitude, duration, delayRate, elapsed;
    bool bFlickering;
    void Update();
};
extern float appTimer_fRealTimeDelta;
extern float BSRandom_Float(float minimum, float maximum);
extern float BSRandom_Float0To1();
extern float BSNoise1D_Noise(float angle);

void OldScreenEffectControl::Update() {
    const float dt = appTimer_fRealTimeDelta;
    elapsed += dt;
    if (impulse > 0.0f)
        impulse -= dt * decay;
    if (impulse < 0.0f)
        impulse = 0.0f;
    if (interval <= 0.0f) {
        interval = BSRandom_Float(intervalMin, intervalMax);
        phase = -0.5f;
    }
    if (phase >= -0.5f) {
        phase += dt * phaseRate;
        if (phase > 1.5f)
            phase = -1.0f;
    } else {
        interval -= dt;
    }
    toggleTime -= dt;
    if (toggleTime <= 0.0f) {
        bFlickering = !bFlickering;
        toggleTime = bFlickering ? BSRandom_Float(longMin, longMax)
                                              : BSRandom_Float(shortMin, shortMax);
        if (!bFlickering && BSRandom_Float0To1() < 0.15f) {
            impulse = 0.25f;
            decay = 2.0f;
        }
    }
    if (waveTime >= 0.0f)
        waveTime += dt * 64.0f;
    if (waveTime >= duration)
        waveTime = -1.0f;
    if (delay > 0.0f) {
        delay -= dt * delayRate;
        if (delay <= 0.0f) {
            waveTime = 0.0f;
            amplitude = 0.2f;
            duration = 16.0f;
            delay = 0.0f;
        }
    }
    impulseOutput = impulse * 4.0f;
    float y = fmodf(delay, 1.0f);
    if (waveTime >= 0.0f)
        y -= sinf(waveTime) * (duration - waveTime) / duration * amplitude;
    NiPoint2 offset = {0.0f, y};
    UVOffset = offset;
    scale = 1.0f + BSNoise1D_Noise(waveFrequency * elapsed) * waveAmplitude;
    if (bFlickering)
        scale += BSNoise1D_Noise(extraFrequency * elapsed) + extraBias;
}
