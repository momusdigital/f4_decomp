// Functions of gamebryo/corelibs/niparticle/NiPSysAirFieldSpreadCtlr in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <cfloat>
#include <cmath>
#include <math.h>

// @f4 0x141c69e00  gamebryo/corelibs/niparticle/NiPSysAirFieldSpreadCtlr.cpp:54
extern float real_3f800000;

struct FloatTarget
{
    char pad00[0x84];
    float value;
};

struct NiPSysAirFieldSpreadCtlr
{
    char pad00[0x58];
    FloatTarget* m_pkModifier;
};

// src: PC_PDB_2019 0x141c69e00
void NiPSysAirFieldSpreadCtlr_SetTargetFloatValue(NiPSysAirFieldSpreadCtlr* self, float fValue)
{
    self->m_pkModifier->value = (fValue < 0.0f) ? 0.0f : ((fValue > real_3f800000) ? real_3f800000 : fValue);
}

// @f4 0x142af2ec0  gamebryo/corelibs/nimain/NiQuaternion.inl:220
extern "C" float real_3f758559;
extern "C" float real_3f800a31;
extern "C" float ISQRT_ADDITIVE_CONSTANT_NiPSysAirFieldSpreadCtlr;

void init_ISQRT_ADDITIVE_CONSTANT_NiPSysAirFieldSpreadCtlr()
{
    float val1 = real_3f758559;
    float val2 = real_3f800a31;

    float sqrt_val = std::sqrt(val1);
    float result = val2 / sqrt_val;

    ISQRT_ADDITIVE_CONSTANT_NiPSysAirFieldSpreadCtlr = result;
}

// @f4 0x142af2ee0  gamebryo/corelibs/nimain/NiQuaternion.inl:222
extern "C" float real_3f758559;
extern "C" float real_bf000000;
extern "C" float real_3f800a31;
extern "C" float ISQRT_FACTOR_NiPSysAirFieldSpreadCtlr;

void init_ISQRT_FACTOR_NiPSysAirFieldSpreadCtlr()
{
    float val1 = real_3f758559;
    float val2 = real_bf000000;
    float val3 = real_3f800a31;

    float sqrt_val = std::sqrt(val1);
    float product = sqrt_val * val1;
    float result = (val2 / product) * val3;

    ISQRT_FACTOR_NiPSysAirFieldSpreadCtlr = result;
}
