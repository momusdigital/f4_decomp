// Functions of gamebryo/corelibs/niparticle/NiPSysAirFieldAirFrictionCtlr in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiRefObject.h"
#include "BSFixedString.h"
#include <float.h>
#include <cmath>
#include <math.h>
#include "fields/NiPSysAirFieldAirFrictionCtlr.h"

// @f4 0x141c67d30  gamebryo/corelibs/niparticle/NiPSysAirFieldAirFrictionCtlr.cpp:54
extern float real_3f800000;

// src: PC_PDB_2019 0x141c67d30
void NiPSysAirFieldAirFrictionCtlr_SetTargetFloatValue(void* self, float fValue) {
    void* rax = *(void* *)&((fields::NiPSysAirFieldAirFrictionCtlr *)self)->m_pkModifier;
    float zero = 0.0f;
    float value = fValue;
    if (value < zero) {
        value = zero;
    } else {
        float maxv = real_3f800000;
        if (value > maxv)
            value = maxv;
    }
    *(float*)((char*)rax + 0x78) = value;
}

// @f4 0x141c67e10  gamebryo/corelibs/niparticle/NiPSysAirFieldModifier.inl:60
namespace ns_NiPSysAirFieldModifier_SetAirFriction {
extern float real_3f800000;

struct NiPSysAirFieldModifier
{
    char pad00[0x78];
    float m_fAirFriction;                // 0x78

    void NiPSysAirFieldModifier_SetAirFriction(float v);
};

void NiPSysAirFieldModifier::NiPSysAirFieldModifier_SetAirFriction(float fAirFriction)
{
    float lo = 0.0f;
    if (fAirFriction < lo)
        fAirFriction = lo;
    else if (fAirFriction > real_3f800000)
        fAirFriction = real_3f800000;
    m_fAirFriction = fAirFriction;
}
}   // namespace ns_NiPSysAirFieldModifier_SetAirFriction

// @f4 0x142af2d70  gamebryo/corelibs/nimain/NiQuaternion.inl:220
extern "C" float real_3f758559;
extern "C" float real_3f800a31;
extern "C" float ISQRT_ADDITIVE_CONSTANT_NiPSysAirFieldAirFrictionCtlr;

void init_ISQRT_ADDITIVE_CONSTANT_NiPSysAirFieldAirFrictionCtlr()
{
    float val1 = real_3f758559;
    float val2 = real_3f800a31;

    float sqrt_val = std::sqrt(val1);
    float result = val2 / sqrt_val;

    ISQRT_ADDITIVE_CONSTANT_NiPSysAirFieldAirFrictionCtlr = result;
}

// @f4 0x142af2d90  gamebryo/corelibs/nimain/NiQuaternion.inl:222
extern "C" float real_3f758559;
extern "C" float real_bf000000;
extern "C" float real_3f800a31;
extern "C" float ISQRT_FACTOR_NiPSysAirFieldAirFrictionCtlr;

void init_ISQRT_FACTOR_NiPSysAirFieldAirFrictionCtlr()
{
    float val1 = real_3f758559;
    float val2 = real_bf000000;
    float val3 = real_3f800a31;

    float sqrt_val = std::sqrt(val1);
    float product = sqrt_val * val1;
    float result = (val2 / product) * val3;

    ISQRT_FACTOR_NiPSysAirFieldAirFrictionCtlr = result;
}
