// Functions of bscore/BSTimer in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "types/BSTimer.h"

// @f4 0x141b138d0  bscore/BSTimer.cpp:83
extern float BSTimer_fGlobalTimeMultiplier;     // global time multiplier


// src: PC_PDB_2019 0x141b138d0
void BSTimer::Update(unsigned int auiTime)
{
    uint64_t uiCurrentTime = auiTime - uiFirstTime;
    if (uiDisableCounter == 0)
    {
    if (fClamp != 0.0f)
    {
        float fTime = fClamp + fClampRemainder;
        unsigned int uiMS = (unsigned int)(int64_t)fTime;
        fDelta = fClamp * 0.001f;
        fClampRemainder = fTime - (float)uiMS;
        uiCurrentTime = uiLastTime + uiMS;
    }
    else
    {
        uint64_t uiDiff = uiCurrentTime - uiLastTime;
        if (uiDiff > 0xa6)
            uiDiff = 0xa6;
        else if (uiDiff < 8)
            uiDiff = 8;
        fDelta = (float)uiDiff * 0.001f;
    }
    uiLastTime = uiCurrentTime;
    fRealTimeDelta = fDelta;
    fDelta = fDelta * BSTimer_fGlobalTimeMultiplier;
    }
    else
    {
        fDelta = 0.0f;
        fRealTimeDelta = 0.0f;
    }
}

// @f4 0x141b139a0  bscore/BSTimer.cpp:36
namespace ns_BSTimer_SetGlobalTimeMultiplier {
struct BSTimer
{
    char pad00[0x10];
    float fDelta;                // 0x10
    char pad14[0x3c - 0x14];
    uint8_t bUseGlobalTimeMultiplierTarget;             // 0x3c

    void BSTimer_SetGlobalTimeMultiplier(float newRate, bool rescale);
};

extern float BSTimer_fGlobalTimeMultiplier;     // current rate
extern float BSTimer_fGlobalTimeMultiplierTarget;     // requested rate

void BSTimer::BSTimer_SetGlobalTimeMultiplier(float afMult, bool abNow)
{
    if (bUseGlobalTimeMultiplierTarget)
    {
        BSTimer_fGlobalTimeMultiplierTarget = afMult;
        if (abNow)
        {
            float current = BSTimer_fGlobalTimeMultiplier;
            float ratio = current > 0.0f ? afMult / current : 0.0f;
            fDelta = ratio * fDelta;
            BSTimer_fGlobalTimeMultiplier = BSTimer_fGlobalTimeMultiplierTarget;
        }
    }
    else
    {
        BSTimer_fGlobalTimeMultiplierTarget = afMult;
        float current = BSTimer_fGlobalTimeMultiplier;
        if (afMult != current)
        {
            fDelta = fDelta / current;
            BSTimer_fGlobalTimeMultiplier = afMult;
            fDelta = afMult * fDelta;
        }
    }
}
}   // namespace ns_BSTimer_SetGlobalTimeMultiplier

// @f4 0x141b13a20  bscore/BSTimer.cpp:64
extern float BSTimer_fGlobalTimeMultiplier; // Current global time multiplier.
extern float BSTimer_fGlobalTimeMultiplierTarget; // Target global time multiplier.


// src: PC_PDB_2019 0x141b13a20
void BSTimer::UpdateGlobalTimeMultiplier()
{
    float current = BSTimer_fGlobalTimeMultiplier;
    const float target = BSTimer_fGlobalTimeMultiplierTarget;
    if (current != target) {
        const float scaledStep = current * 0.02f;
        const float step = scaledStep < 0.02f ? 0.02f : scaledStep;
        if (current < target) {
            current += step;
            if (current < target) {
                BSTimer_fGlobalTimeMultiplier = current;
            } else {
                BSTimer_fGlobalTimeMultiplier = target;
            }
        } else {
            current -= step;
            if (current > target) {
                BSTimer_fGlobalTimeMultiplier = current;
            } else {
                BSTimer_fGlobalTimeMultiplier = target;
            }
        }
    }
}
