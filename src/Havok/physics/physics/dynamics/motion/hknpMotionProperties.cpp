// Functions of Havok/physics/physics/dynamics/motion/hknpMotionProperties in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <xmmintrin.h>
#include <emmintrin.h>
#include "hknpCollisionTypes.h"

// @f4 0x1417bf060  Havok/physics/physics/dynamics/motion/hknpMotionProperties.cpp:26
// Same code as 0x1400d9fc0 (matched). Original name unknown.
void* hknpMotionProperties_ctor_hkFinishLoadedObjectFlag(void* value)
{
    return value;
}

// @f4 0x1417bf070  Havok/physics/physics/dynamics/motion/hknpMotionProperties.cpp:29
namespace ns_hknpMotionProperties_setPreset {
extern "C" void hkString_memSet(void* destination, int value, int size);

struct hknpMotionPropertiesId
{
    enum Preset
    {
        STATIC,
        DYNAMIC,
        NO_GRAVITY,
        FROZEN,
        DEBRIS
    };
};

class hknpMotionProperties
{
public:
    enum FlagsEnum
    {
        NEVER_REBUILD_MASS_PROPERTIES = 2,
        ENABLE_GRAVITY_MODIFICATION = 0x20000000,
        ENABLE_TIME_FACTOR = 0x40000000,
        FLAGS_MASK = 0xe0000000,
        AUTO_FLAGS_MASK = 0x03f00000
    };

    enum SolverStabilizationType
    {
        SOLVER_STABILIZATION_OFF,
        SOLVER_STABILIZATION_LOW,
        SOLVER_STABILIZATION_MEDIUM,
        SOLVER_STABILIZATION_HIGH,
        SOLVER_STABILIZATION_AGGRESSIVE
    };

    enum DeactivationStrategy
    {
        DEACTIVATION_STRATEGY_AGGRESSIVE = 3,
        DEACTIVATION_STRATEGY_BALANCED,
        DEACTIVATION_STRATEGY_ACCURATE
    };

    void setPreset(hknpMotionPropertiesId::Preset preset, hkReal gravity, hkReal unitScale);
    void setSolverStabilization(SolverStabilizationType type, hkReal gravity);
    void setDeactivationParameters(hkReal linearThreshold, hkReal angularThreshold, DeactivationStrategy strategy);

    hkUint32 m_isExclusive;
    hkFlags<FlagsEnum, hkUint32> m_flags;
    hkReal m_gravityFactor;
    hkReal m_timeFactor;
    hkReal m_maxLinearSpeed;
    hkReal m_maxAngularSpeed;
    hkReal m_linearDamping;
    hkReal m_angularDamping;
    hkReal m_solverStabilizationSpeedThreshold;
    hkReal m_solverStabilizationSpeedReduction;
    hkReal m_maxDistSqrd;
    hkReal m_maxRotSqrd;
    hkReal m_invBlockSize;
    hkInt16 m_pathingUpperThreshold;
    hkInt16 m_pathingLowerThreshold;
    hkUint8 m_numDeactivationFrequencyPasses;
    hkUint8 m_deactivationVelocityScaleSquare;
    hkUint8 m_minimumPathingVelocityScaleSquare;
    hkUint8 m_spikingVelocityScaleThresholdSquared;
    hkUint8 m_minimumSpikingVelocityScaleSquared;
};

// src: PC_PDB_2019 0x1417bf070
void hknpMotionProperties::setPreset(hknpMotionPropertiesId::Preset preset, hkReal gravityHint, hkReal unitScaleHint)
{
    hkString_memSet(&m_flags, 0, sizeof(*this) - offsetof(hknpMotionProperties, m_flags));

    switch (preset)
    {
    case hknpMotionPropertiesId::STATIC:
        m_linearDamping = 0.0f;
        m_angularDamping = 0.0f;
        m_maxLinearSpeed = 0.0f;
        m_maxAngularSpeed = 0.0f;
        m_gravityFactor = 0.0f;
        m_timeFactor = 1.0f;
        setSolverStabilization(SOLVER_STABILIZATION_OFF, gravityHint);
        break;
    case hknpMotionPropertiesId::DYNAMIC:
        m_linearDamping = 0.0f;
        m_angularDamping = 0.0f;
        m_maxLinearSpeed = 200.0f * unitScaleHint;
        m_maxAngularSpeed = 100.0f;
        m_gravityFactor = 1.0f;
        m_timeFactor = 1.0f;
        setSolverStabilization(SOLVER_STABILIZATION_OFF, gravityHint);
        break;
    case hknpMotionPropertiesId::NO_GRAVITY:
        m_linearDamping = 0.0f;
        m_angularDamping = 0.0f;
        m_maxLinearSpeed = 200.0f * unitScaleHint;
        m_maxAngularSpeed = 100.0f;
        m_gravityFactor = 0.0f;
        m_timeFactor = 1.0f;
        setSolverStabilization(SOLVER_STABILIZATION_OFF, gravityHint);
        break;
    case hknpMotionPropertiesId::FROZEN:
        m_linearDamping = 30.0f;
        m_angularDamping = 30.0f;
        m_maxLinearSpeed = 0.0f;
        m_maxAngularSpeed = 0.0f;
        m_gravityFactor = 0.0f;
        m_timeFactor = 1.0f;
        setSolverStabilization(SOLVER_STABILIZATION_OFF, gravityHint);
        break;
    case hknpMotionPropertiesId::DEBRIS:
        m_linearDamping = 0.01f;
        m_angularDamping = 0.5f;
        m_maxLinearSpeed = 100.0f * unitScaleHint;
        m_maxAngularSpeed = 10.0f;
        m_gravityFactor = 1.0f;
        m_timeFactor = 1.0f;
        setSolverStabilization(SOLVER_STABILIZATION_HIGH, gravityHint);
        break;
    }

    setDeactivationParameters(0.05f, 0.15707963705062866f, DEACTIVATION_STRATEGY_BALANCED);
}
}   // namespace ns_hknpMotionProperties_setPreset

// @f4 0x1417bf360  Havok/physics/physics/dynamics/motion/hknpMotionProperties.cpp:188
// src: PC_PDB_2019 0x1417bf360
// hknpMotionProperties::setAdvancedDeactivationParameters


void hknpMotionProperties::setAdvancedDeactivationParameters(
    float deactivationVelocity, float pathingUpperThreshold,
    float pathingLowerThreshold, unsigned char spikingVelocityThreshold,
    float minimumSpikingVelocity)
{
    float upper = pathingUpperThreshold * 32767.0f;
    float lower = pathingLowerThreshold * 32767.0f;
    float dsq = deactivationVelocity * deactivationVelocity;
    unsigned int dlim = *(unsigned int*)&dsq >> 23;
    unsigned char mt = m_minimumPathingVelocityScaleSquare;
    m_deactivationVelocityScaleSquare = ((unsigned char)dlim < mt) ? (unsigned char)dlim : mt;
    m_pathingUpperThreshold = (short)(long long)upper;
    m_pathingLowerThreshold = (short)(long long)lower;
    unsigned char doubled = spikingVelocityThreshold + spikingVelocityThreshold;
    m_spikingVelocityScaleThresholdSquared = doubled;
    float msq = minimumSpikingVelocity * minimumSpikingVelocity; m_minimumSpikingVelocityScaleSquared = (unsigned char)(*(unsigned int*)&msq >> 23);
}

// @f4 0x1417bf3e0  Havok/physics/physics/dynamics/motion/hknpMotionProperties.cpp:210

// src: PC_PDB_2019 0x1417bf3e0
void hknpMotionProperties::mergeWith(const hknpMotionProperties& other)
{
    m_isExclusive = m_isExclusive || other.m_isExclusive;
    m_flags.orWith(other.m_flags.get());

    // Bodies with different time factors fall back to the default factor.
    if (!hkMath::equal(m_timeFactor, other.m_timeFactor, 1.192092896e-07f))
    {
        m_timeFactor = 1.0f;
    }

    m_maxLinearSpeed = hkMath::min2(m_maxLinearSpeed, other.m_maxLinearSpeed);
    m_maxAngularSpeed = hkMath::min2(m_maxAngularSpeed, other.m_maxAngularSpeed);
    m_linearDamping = hkMath::max2(m_linearDamping, other.m_linearDamping);
    m_angularDamping = hkMath::max2(m_angularDamping, other.m_angularDamping);

    if (other.m_solverStabilizationSpeedThreshold > m_solverStabilizationSpeedThreshold)
    {
        m_solverStabilizationSpeedThreshold = other.m_solverStabilizationSpeedThreshold;
        m_solverStabilizationSpeedReduction = other.m_solverStabilizationSpeedReduction;
        m_gravityFactor = other.m_gravityFactor;
    }

    if (other.m_numDeactivationFrequencyPasses > m_numDeactivationFrequencyPasses)
    {
        m_numDeactivationFrequencyPasses = other.m_numDeactivationFrequencyPasses;
        m_spikingVelocityScaleThresholdSquared = other.m_spikingVelocityScaleThresholdSquared;
        m_minimumPathingVelocityScaleSquare = other.m_minimumPathingVelocityScaleSquare;
        m_minimumSpikingVelocityScaleSquared = other.m_minimumSpikingVelocityScaleSquared;
        m_deactivationVelocityScaleSquare = other.m_deactivationVelocityScaleSquare;
        m_pathingUpperThreshold = other.m_pathingUpperThreshold;
        m_pathingLowerThreshold = other.m_pathingLowerThreshold;
        m_maxDistSqrd = other.m_maxDistSqrd;
        m_maxRotSqrd = other.m_maxRotSqrd;
        m_invBlockSize = other.m_invBlockSize;
    }
}

// @f4 0x1417bf560  Havok/common/base/math/functions/sse/hkssemathfuncs.inl:856
namespace ns_hkMath_min2_unsigned_char_unsigned_char {
// src: PC_PDB_2019 0x1417bf560

namespace hkMath
{

// Returns the smaller of the two arguments, comparing them in their common type.
template <class T, class U>
T min2(T x, U y)
{
    return x < y ? x : y;
}

template unsigned char min2<unsigned char, unsigned char>(unsigned char x, unsigned char y);

}  // namespace hkMath
}   // namespace ns_hkMath_min2_unsigned_char_unsigned_char

// @f4 0x1417bf570  Havok/common/base/types/hkBaseTypes.h:44
// hkAddByteOffset_hknpMotionProperties: adds a byte offset to a buffer pointer.
char* hkAddByteOffset_hknpMotionProperties(char* a, size_t b) {
    return a + b;
}

// @f4 0x1417bf580  Havok/common/base/types/hkBaseTypes.h:799
namespace ns_hkFlags_hknpMotionProperties_FlagsEnum_unsigned_int_orWith {
namespace hknpMotionProperties
{
    enum FlagsEnum { kFlagNone = 0 };
}

template <class E, class T>
struct hkFlags
{
    T m_value;          // 0x00

    void orWith(T s);
};

template <class E, class T>
void hkFlags<E, T>::orWith(T s)
{
    m_value |= s;
}

// src: PC_PDB_2019 0x1417bf580
template void hkFlags<hknpMotionProperties::FlagsEnum, unsigned int>::orWith(unsigned int s);
}   // namespace ns_hkFlags_hknpMotionProperties_FlagsEnum_unsigned_int_orWith
