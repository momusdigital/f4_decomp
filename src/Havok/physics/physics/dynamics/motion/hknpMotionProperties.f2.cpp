// Functions of Havok/physics/physics/dynamics/motion/hknpMotionProperties in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <emmintrin.h>
#include "hkPlanarPrelude.h"

// @f4 0x1417bf1a0  Havok/physics/physics/dynamics/motion/hknpMotionProperties.cpp:112
namespace ns_hknpMotionProperties_setSolverStabilization {
// src: PC_PDB_2019 0x1417bf1a0 (hknpMotionProperties::setSolverStabilization,
// Havok/Physics/Physics/Dynamics/Motion/hknpMotionProperties.cpp)

namespace hkMath
{
    inline float fabs(float r)
    {
        __m128 v = _mm_load_ss(&r);
        v = _mm_castsi128_ps(_mm_srli_epi32(_mm_slli_epi32(_mm_castps_si128(v), 1), 1));
        return _mm_cvtss_f32(v);
    }
}

class hknpMotionProperties
{
public:
    enum SolverStabilizationType
    {
        SOLVER_STABILIZATION_OFF,
        SOLVER_STABILIZATION_LOW,
        SOLVER_STABILIZATION_MEDIUM,
        SOLVER_STABILIZATION_HIGH,
        SOLVER_STABILIZATION_AGGRESSIVE
    };

    void setSolverStabilization(SolverStabilizationType type, float gravity);

    unsigned int m_isExclusive;
    unsigned int m_flags;
    float m_gravityFactor;
    float m_timeFactor;
    float m_maxLinearSpeed;
    float m_maxAngularSpeed;
    float m_linearDamping;
    float m_angularDamping;
    float m_solverStabilizationSpeedThreshold;
    float m_solverStabilizationSpeedReduction;
};

void hknpMotionProperties::setSolverStabilization(SolverStabilizationType type, float gravity)
{
    float g = hkMath::fabs(gravity);
    if (g == 0.0f)
        g = 10.0f;

    float threshold;
    float reduction;
    switch (type)
    {
    case SOLVER_STABILIZATION_LOW:
        threshold = 0.1f;
        reduction = 0.03f;
        break;
    case SOLVER_STABILIZATION_MEDIUM:
        threshold = 0.17f;
        reduction = 0.05f;
        break;
    case SOLVER_STABILIZATION_HIGH:
        threshold = 0.2f;
        reduction = 0.1f;
        break;
    case SOLVER_STABILIZATION_AGGRESSIVE:
        threshold = 0.4f;
        reduction = 0.2f;
        break;
    case SOLVER_STABILIZATION_OFF:
    default:
        threshold = 0.0f;
        reduction = 0.0f;
        break;
    }
    m_solverStabilizationSpeedThreshold = threshold;
    m_solverStabilizationSpeedReduction = reduction * g;
}
}   // namespace ns_hknpMotionProperties_setSolverStabilization

// @f4 0x1417bf270  Havok/physics/physics/dynamics/motion/hknpMotionProperties.cpp:152
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
// src: PDB facts (Mathisto, PC_PDB_2019 dev build) via Geiger-1 hklayout
// target: ?setDeactivationParameters@hknpMotionProperties@@QEAAXMMW4DeactivationStrategy@1@@Z
// unit:   -Zi -W4 -WX- -Ox -Ob1 -Oi -Ot -GF -Gm- -MD -GS- -fp:fast -Zc:wchar_t -Zc:forScope -GR -YuPhysics/Physics/hknpPhysics.h -Gd -TP
// source: Havok/Physics/Physics/Dynamics/Motion/hknpMotionProperties.cpp (submit form: comments, line map and layout checks left out; full header: hklayout.h)
#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS   // as the unit was built
#endif
class hknpMotionProperties;
class hknpMotionProperties
{
public:
	enum DeactivationStrategy {};
	enum FlagsEnum {};
	void setDeactivationParameters(float referenceDistance, float referenceRotation, hknpMotionProperties::DeactivationStrategy deactivationStrategy);
	void setAdvancedDeactivationParameters(float deactivationVelocity, float pathingUpperThreshold, float pathingLowerThreshold, unsigned char spikingVelocityThreshold, float minimumSpikingVelocity);
	unsigned int m_isExclusive;
	hkFlags<hknpMotionProperties::FlagsEnum,unsigned int> m_flags;
	float m_gravityFactor;
	float m_timeFactor;
	float m_maxLinearSpeed;
	float m_maxAngularSpeed;
	float m_linearDamping;
	float m_angularDamping;
	float m_solverStabilizationSpeedThreshold;
	float m_solverStabilizationSpeedReduction;
	float m_maxDistSqrd;
	float m_maxRotSqrd;
	float m_invBlockSize;
	short m_pathingUpperThreshold;
	short m_pathingLowerThreshold;
	unsigned char m_numDeactivationFrequencyPasses;
	unsigned char m_deactivationVelocityScaleSquare;
	unsigned char m_minimumPathingVelocityScaleSquare;
	unsigned char m_spikingVelocityScaleThresholdSquared;
	unsigned char m_minimumSpikingVelocityScaleSquared;
};
void hknpMotionProperties::setDeactivationParameters(float referenceDistance, float referenceRotation, hknpMotionProperties::DeactivationStrategy deactivationStrategy)
{
    m_maxDistSqrd = referenceDistance * referenceDistance;
    float rot = hkMath::min2(referenceRotation * 0.31830987f, 0.6f);
    m_maxRotSqrd = rot * rot;
    float blockSize = referenceDistance * 20.0f;
    m_invBlockSize = 1.0f / blockSize;
    hkUint8 passes = (hkUint8)deactivationStrategy;
    m_numDeactivationFrequencyPasses = passes;
    float minimumPathingVelocitySquare = referenceDistance / 0.05f * 0.035f;
    int shift = 4 - passes;
    if (shift >= 0)
        minimumPathingVelocitySquare *= (float)(1 << shift);
    float sq = minimumPathingVelocitySquare * minimumPathingVelocitySquare;
    m_minimumPathingVelocityScaleSquare = (hkUint8)(*(hkUint32*)&sq >> 23);
    setAdvancedDeactivationParameters(minimumPathingVelocitySquare * 0.5f, 0.8125f, -0.8f, 3, 0.016f);
}
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
