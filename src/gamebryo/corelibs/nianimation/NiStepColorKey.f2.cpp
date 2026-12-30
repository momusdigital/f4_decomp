// Functions of gamebryo/corelibs/nianimation/NiStepColorKey in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "shared/NiAnimationKey.h"
#include "shared/NiColorA.h"

// @f4 0x141c50b40  gamebryo/corelibs/nianimation/NiStepColorKey.cpp:58

class NiColorKey : public NiAnimationKey
{
protected:
    NiColorA color;     // 0x04
};
class NiStepColorKey : public NiColorKey
{
protected:
    static void Interpolate(float fraction, const NiAnimationKey* startKey, const NiAnimationKey* endKey, void* result);
};

// src: TABLE (Interpolate slot of the interpolation table of the animation keys; the other functions of the class are in the same row)
void NiStepColorKey::Interpolate(float fTime, const NiAnimationKey* pkKey0, const NiAnimationKey* pkKey1, void* pvResult)
{
    if (fTime < 1.0f)
        *static_cast<NiColorA*>(pvResult) = static_cast<const NiStepColorKey*>(pkKey0)->color;
    else
        *static_cast<NiColorA*>(pvResult) = static_cast<const NiStepColorKey*>(pkKey1)->color;
}
