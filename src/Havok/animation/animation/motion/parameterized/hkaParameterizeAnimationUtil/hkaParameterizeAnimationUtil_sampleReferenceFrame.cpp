#define HK_DISABLE_ALL_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
// solved-twin starting_draft (f4decomp maintainers), ported by TW-twin-2 (kylechoidev)
#include "hkPlanarPrelude.h"
// src: PC_PDB_2019 0x1420130d0
hkQsTransformf sampleReferenceFrame(float sampleTime, const hkQsTransformf* t, int numT, float duration)
{
    numT -= 1;
    hkSimdFloat32 relativeTime;
    hkSimdFloat32 count;
    count.setFromInt32(numT);
    relativeTime.setFromFloat(sampleTime / duration);
    relativeTime = count * relativeTime;
    int frame;
    relativeTime.storeSaturateInt32(&frame);
    if (hkUint32(frame) > hkUint32(numT - 1))
    {
        return t[hkUint32(numT)];
    }
    hkQsTransformf result;
    result.setInterpolate4(t[hkUint32(frame)], t[hkUint32(frame) + 1], relativeTime - hkSimdFloat32::fromInt32(frame));
    return result;
}
