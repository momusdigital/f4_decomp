// Functions of gamebryo/corelibs/nianimation/NiInterpScalar in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "types/NiInterpScalar.h"

// @f4 0x141c56db0  gamebryo/corelibs/nianimation/NiInterpScalar.cpp:53

void NiInterpScalar::AdjustBezier(float fLastValue, float fLastTime,
    float& fLastOut, float fNextValue, float fNextTime, float& fNextIn,
    float fNewTime, float, float& fNewIn, float& fNewOut)
{
    // Find the coefficients of a cubic polynomial that fits the given values and slopes.
    float fOldDeltaX = fNextValue - fLastValue;
    float fOldDeltaT = fNextTime - fLastTime;
    float fNewDeltaTA = fNewTime - fLastTime;
    float fNewDeltaTB = fNextTime - fNewTime;

    // Calculate normalized time.
    float t = fNewDeltaTA / fOldDeltaT;

    float a = -2.0f * fOldDeltaX + fLastOut + fNextIn;
    float b = 3.0f * fOldDeltaX - 2.0f * fLastOut - fNextIn;

    // Calculate the tangent at the new key.
    fNewIn = (((3.0f * a * t + 2.0f * b) * t + fLastOut) / fOldDeltaT);

    // Normalize the in and out tangents.
    fNewOut = fNewIn * fNewDeltaTB;
    fNewIn *= fNewDeltaTA;

    // Renormalize the last and next tangents.
    fLastOut *= fNewDeltaTA / fOldDeltaT;
    fNextIn *= fNewDeltaTB / fOldDeltaT;
}
