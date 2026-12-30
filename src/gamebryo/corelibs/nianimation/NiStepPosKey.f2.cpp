// Functions of gamebryo/corelibs/nianimation/NiStepPosKey in the original source (src: PDB 1.10.155).
#define NIPOINT3COPY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint3.h"
#include "shared/NiAnimationKey.h"

// @f4 0x141c518b0  gamebryo/corelibs/nianimation/NiStepPosKey.cpp:64
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#define NIPOINT3COPY_SPECIAL_MEMBERS

class NiPosKey : public NiAnimationKey
{
protected:
    NiPoint3 position;  // 0x04
};
class NiStepPosKey : public NiPosKey
{
protected:
    static void Interpolate(float fraction, const NiAnimationKey* startKey, const NiAnimationKey* endKey, void* result);
};

// src: TABLE (Interpolate slot of the interpolation table of the animation keys; the other functions of the class are in the same row)
void NiStepPosKey::Interpolate(float fTime, const NiAnimationKey* pkKey0, const NiAnimationKey* pkKey1, void* pvResult)
{
    if (fTime < 1.0f)
        *static_cast<NiPoint3*>(pvResult) = static_cast<const NiStepPosKey*>(pkKey0)->position;
    else
        *static_cast<NiPoint3*>(pvResult) = static_cast<const NiStepPosKey*>(pkKey1)->position;
}
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
