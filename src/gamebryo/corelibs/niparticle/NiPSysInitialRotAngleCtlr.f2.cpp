// Functions of gamebryo/corelibs/niparticle/NiPSysInitialRotAngleCtlr in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <cmath>
#include <math.h>

// @f4 0x142af3880  gamebryo/corelibs/nimain/NiQuaternion.inl:220
// Reciprocal of the square root of a stored scale, cached back to a global.
// src: reasoned name - reads two globals, stores 1/sqrt(scale) into ISQRT_ADDITIVE_CONSTANT_NiPSysInitialRotAngleCtlr.
extern float real_3f758559;
extern float real_3f800a31;
extern float ISQRT_ADDITIVE_CONSTANT_NiPSysInitialRotAngleCtlr;

void ComputeInverseSquareRoot()
{
    ISQRT_ADDITIVE_CONSTANT_NiPSysInitialRotAngleCtlr = real_3f800a31 / sqrtf(real_3f758559);
}

// @f4 0x142af38a0  gamebryo/corelibs/nimain/NiQuaternion.inl:222
extern "C" float real_3f758559;
extern "C" float real_bf000000;
extern "C" float real_3f800a31;
extern "C" float ISQRT_FACTOR_NiPSysInitialRotAngleCtlr;

void init_ISQRT_FACTOR_NiPSysInitialRotAngleCtlr()
{
    float val1 = real_3f758559;
    float val2 = real_bf000000;
    float val3 = real_3f800a31;

    float sqrt_val = std::sqrt(val1);
    float product = sqrt_val * val1;
    float result = (val2 / product) * val3;

    ISQRT_FACTOR_NiPSysInitialRotAngleCtlr = result;
}
