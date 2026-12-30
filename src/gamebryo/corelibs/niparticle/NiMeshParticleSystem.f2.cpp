// Functions of gamebryo/corelibs/niparticle/NiMeshParticleSystem in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <cmath>
#include <math.h>

// @f4 0x142af2680  gamebryo/corelibs/nimain/NiQuaternion.inl:220
namespace ns_init_ISQRT_ADDITIVE_CONSTANT_NiMeshParticleSystem {
extern "C" float real_3f758559;
extern "C" float real_3f800a31;
extern "C" float ISQRT_ADDITIVE_CONSTANT_NiMeshParticleSystem;

void init_ISQRT_ADDITIVE_CONSTANT_NiMeshParticleSystem()
{
    float val1 = real_3f758559;
    float val2 = real_3f800a31;

    float sqrt_val = std::sqrt(val1);
    float result = val2 / sqrt_val;

    ISQRT_ADDITIVE_CONSTANT_NiMeshParticleSystem = result;
}
}   // namespace ns_init_ISQRT_ADDITIVE_CONSTANT_NiMeshParticleSystem

// @f4 0x142af26a0  gamebryo/corelibs/nimain/NiQuaternion.inl:222
// ISQRT_FACTOR for NiMeshParticleSystem // src: PDB 1.10.155
extern const float real_bf000000;
extern const float real_3f758559;
extern const float real_3f800a31;
extern float ISQRT_FACTOR_NiMeshParticleSystem;

void init_ISQRT_FACTOR_NiMeshParticleSystem()
{
    ISQRT_FACTOR_NiMeshParticleSystem = real_bf000000 / (sqrtf(real_3f758559) * real_3f758559) * real_3f800a31;
}
