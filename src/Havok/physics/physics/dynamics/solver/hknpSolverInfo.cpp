// Functions of Havok/physics/physics/dynamics/solver/hknpSolverInfo in the original source (src: PDB 1.10.155).
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include <cstdint>
#include "hkPlanarPrelude.h"
#include <new>
#include <intrin.h>
#include <xmmintrin.h>
#include "hknpSolverInfo.h"

// @f4 0x1417647c0  Havok/physics/physics/dynamics/solver/hknpSolverInfo.cpp:18
namespace ns_hknpSolverInfo_ctor {

extern "C" float real_3f666666;
extern "C" float real_3f000000;
extern "C" __m128 xmm_0000000000000000c11cf5c300000000;
extern "C" float real_3c83126f;
extern "C" float real_3dcccccd;
extern "C" float real_42c80000;

void hknpSolverInfo_setTauAndDamping(hknpSolverInfo* object, float weight, float minimum);
void hknpSolverInfo_setStepInfo(hknpSolverInfo* object, const void* config, float scale, float delta, int count, int flags);
void hknpSolverInfo_setMaxTimDistance(hknpSolverInfo* object, float threshold);

hknpSolverInfo* hknpSolverInfo_ctor(hknpSolverInfo* __restrict object)
{
    hknpSolverInfo_setTauAndDamping(object, real_3f000000, real_3f666666);

    __m128 gravity = xmm_0000000000000000c11cf5c300000000;
    hknpSolverInfo_setStepInfo(object, &gravity, real_3dcccccd, real_3c83126f, 4, 1);

    object->m_maxApproachSpeedForHighQualitySolver = 0.1f;
    hknpSolverInfo_setMaxTimDistance(object, real_42c80000);
    object->m_stepSolveCount = 0;

    return object;
}
}   // namespace ns_hknpSolverInfo_ctor

// @f4 0x141764970  Havok/physics/physics/dynamics/solver/hknpSolverInfo.cpp:56
#pragma push_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION

// src: PC_PDB_2019 0x141764970, hknpSolverInfo::setStepInfo
void hknpSolverInfo_setStepInfo(hknpSolverInfo* solverInfo, const hkVector4f& gravity, float collisionTolerance,
                  float dt, int numSubsteps, int numMicrosteps)
{
    solverInfo->m_numSteps = numSubsteps;
    solverInfo->m_numMicroSteps = numMicrosteps;
    solverInfo->m_expectedDeltaTime = dt;
    // Q14: The tolerance and time assignments retain the original scheduling.
    solverInfo->m_collisionTolerance.setFromFloat(collisionTolerance);
    solverInfo->m_deltaTime.setFromFloat(dt);
    solverInfo->m_invNumSteps = 1.0f / static_cast<float>(numSubsteps);
    solverInfo->m_invNumMicroSteps = 1.0f / static_cast<float>(numMicrosteps);

    // Q14: Convert the time values before assigning them to the solver.
    hkSimdFloat32 invDeltaTime;
    invDeltaTime.setFromFloat(1.0f / dt);
    hkSimdFloat32 subStepDeltaTime;
    subStepDeltaTime.setFromFloat(dt * solverInfo->m_invNumSteps);
    hkSimdFloat32 substepCount;
    substepCount.setFromInt32(numSubsteps);
    solverInfo->m_invDeltaTime = invDeltaTime;
    solverInfo->m_subStepDeltaTime = subStepDeltaTime;
    solverInfo->m_subStepInvDeltaTime.setMul(substepCount, invDeltaTime);

    solverInfo->m_globalAccelerationPerSubStep.setMul(gravity, solverInfo->m_subStepDeltaTime);
    solverInfo->m_globalAccelerationPerStep.setMul(gravity, solverInfo->m_deltaTime);
    solverInfo->m_globalAccelerationPerStep.setW(solverInfo->m_globalAccelerationPerStep.length<3>());

    const float subStepInvDeltaTime = solverInfo->m_subStepInvDeltaTime.getReal();
    solverInfo->m_rhsFactor.setFromFloat(subStepInvDeltaTime * solverInfo->m_tauDivDamp);
    solverInfo->m_frictionRhsFactor.setFromFloat(-(subStepInvDeltaTime * solverInfo->m_frictionTauDivDamp));

    const hkSimdFloat32 gravityLength = gravity.length<3>();
    solverInfo->m_nominalGravityLength = gravityLength.getReal();
    if (gravityLength.isEqualZero())
        solverInfo->m_nominalGravityLength = 9.81f;
}
#pragma pop_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141764b90  Havok/physics/physics/dynamics/solver/hknpSolverInfo.cpp:31
namespace ns_hknpSolverInfo_setMaxTimDistance {
extern float real_46fffe00;
extern __m128 hkMath_hkSse_floatTwo;

struct hknpSolverInfo
{
    char pad[0x60];
    float invValue[4];
    float refinedValue[4];
    void setMaxTimDistance(float x);
};

struct SimdFloat4
{
    __m128 value;
    SimdFloat4() {}
    SimdFloat4(float scalar) { value = _mm_shuffle_ps(_mm_load_ss(&scalar), _mm_load_ss(&scalar), 0); }
    operator __m128() const { return value; }
};

void hknpSolverInfo::setMaxTimDistance(float d)
{
    float inv = real_46fffe00 / d;
    SimdFloat4 v(inv);
    __m128 r = _mm_rcp_ps(v);
    _mm_store_ps(invValue, v);
    __m128 product = _mm_mul_ps(v, r);
    __m128 refined = _mm_sub_ps(hkMath_hkSse_floatTwo, product);
    __m128 result = _mm_mul_ps(refined, r);
    _mm_store_ps(refinedValue, result);
}
}   // namespace ns_hknpSolverInfo_setMaxTimDistance
