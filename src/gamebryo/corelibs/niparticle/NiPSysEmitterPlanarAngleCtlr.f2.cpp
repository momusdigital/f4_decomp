// Functions of gamebryo/corelibs/niparticle/NiPSysEmitterPlanarAngleCtlr in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <cmath>
#include <math.h>

// @f4 0x142af3490  gamebryo/corelibs/nimain/NiQuaternion.inl:220
namespace ns_init_ISQRT_ADDITIVE_CONSTANT_NiPSysEmitterPlanarAngleCtlr {
extern "C" float real_3f758559;
extern "C" float real_3f800a31;
extern "C" float ISQRT_ADDITIVE_CONSTANT_NiPSysEmitterPlanarAngleCtlr;

void init_ISQRT_ADDITIVE_CONSTANT_NiPSysEmitterPlanarAngleCtlr()
{
    float val1 = real_3f758559;
    float val2 = real_3f800a31;

    float sqrt_val = std::sqrt(val1);
    float result = val2 / sqrt_val;

    ISQRT_ADDITIVE_CONSTANT_NiPSysEmitterPlanarAngleCtlr = result;
}
}   // namespace ns_init_ISQRT_ADDITIVE_CONSTANT_NiPSysEmitterPlanarAngleCtlr

// @f4 0x142af34b0  gamebryo/corelibs/nimain/NiQuaternion.inl:222
extern const float real_3f758559;
extern const float real_bf000000;
extern const float real_3f800a31;
extern float ISQRT_FACTOR_NiPSysEmitterPlanarAngleCtlr;

// Static initializer: derives a constant from the first value as scale / (sqrt(v) * v) times the second value.
void init_ISQRT_FACTOR_NiPSysEmitterPlanarAngleCtlr()
{
    float value = real_3f758559;
    ISQRT_FACTOR_NiPSysEmitterPlanarAngleCtlr = real_bf000000 / (sqrtf(value) * value) * real_3f800a31;
}
