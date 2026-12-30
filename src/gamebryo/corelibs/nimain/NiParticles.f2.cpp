// Functions of gamebryo/corelibs/nimain/NiParticles in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiPoint3.h"
#include <math.h>
#include <cmath>
#include "types/NiParticles.h"

// @f4 0x141bb7110  gamebryo/corelibs/nimain/NiParticles.cpp:244

// NiParticles::ComputeParticleDistanceFadeSettings: the particles' opacity (0 to 1) at the camera's distance, from the
// near and far fade distances (a far fade only applies when sFarFadeEnd is set).
// src: PC_PDB_2019 0x141bb7110
float NiParticles::ComputeParticleDistanceFadeSettings(const NiPoint3& aCameraPos, const NiPoint3& aParticlePos) const
{
    float fDX = aCameraPos.x - aParticlePos.x;
    float fDY = aCameraPos.y - aParticlePos.y;
    float fDZ = aCameraPos.z - aParticlePos.z;
    float fDistanceSq = fDX * fDX;
    fDistanceSq += fDY * fDY;
    fDistanceSq += fDZ * fDZ;
    float fDistance = sqrtf(fDistanceSq);

    float fFarFadeBegin = sFarFadeBegin;
    float fFarFadeEnd = sFarFadeEnd;
    float fNearFadeBegin = sNearFadeBegin;
    float fNearFadeEnd = sNearFadeEnd;

    float fFade = 1.0f;
    if ((fDistance >= fFarFadeBegin && fFarFadeEnd > 0.0f) || !(fDistance > fNearFadeEnd))
        fFade = 0.0f;
    else if (fDistance >= fFarFadeEnd && fFarFadeEnd > 0.0f)
        fFade -= (fDistance - fFarFadeEnd) / (fFarFadeBegin - fFarFadeEnd);
    else if (!(fDistance > fNearFadeBegin))
        fFade = (fDistance - fNearFadeEnd) / (fNearFadeBegin - fNearFadeEnd);
    return fFade;
}

// @f4 0x142aef350  gamebryo/corelibs/nimain/NiQuaternion.inl:220
extern "C" float real_3f758559;
extern "C" float real_3f800a31;
extern "C" float ISQRT_ADDITIVE_CONSTANT_NiParticles;

void init_ISQRT_ADDITIVE_CONSTANT_NiParticles()
{
    float val1 = real_3f758559;
    float val2 = real_3f800a31;

    float sqrt_val = std::sqrt(val1);
    float result = val2 / sqrt_val;

    ISQRT_ADDITIVE_CONSTANT_NiParticles = result;
}

// @f4 0x142aef370  gamebryo/corelibs/nimain/NiQuaternion.inl:222
extern "C" float real_3f758559;
extern "C" float real_bf000000;
extern "C" float real_3f800a31;
extern "C" float ISQRT_FACTOR_NiParticles;

void init_ISQRT_FACTOR_NiParticles()
{
    float val1 = real_3f758559;
    float val2 = real_bf000000;
    float val3 = real_3f800a31;

    float sqrt_val = std::sqrt(val1);
    float product = sqrt_val * val1;
    float result = (val2 / product) * val3;

    ISQRT_FACTOR_NiParticles = result;
}
