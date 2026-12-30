// Functions of game/ai/camera/PlayerCamera in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "types/PlayerCamera.h"


// @f4 0x14124d290  game/ai/camera/PlayerCamera.cpp:2237
// Retarget a value and estimate how long the change will take: no work if the
// target is unchanged; otherwise divide the distance from the current base by
// the rate, or snap to the target when the rate is not positive.
// src: reasoned name

void PlayerCamera::SetFOVAdjust(float afAdjust, float afAnimSeconds)
{
    char* self = (char*)this;
    float* base = (float*)(self + 0x170);
    float* current = (float*)(self + 0x174);
    float* timeLeft = (float*)(self + 0x178);

    if (afAdjust == *current)
        return;

    *current = afAdjust;
    if (afAnimSeconds <= 0.0f) {
        *base = afAdjust;
        *timeLeft = 0.0f;
    } else {
        *timeLeft = (afAdjust - *base) / afAnimSeconds;
    }
}
