// Functions of Havok/physics/physics/dynamics/material/hknpMaterial in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <xmmintrin.h>
#include "hkPlanarPrelude.h"
#include "types/hknpSurfaceVelocity.h"
#include "hknpCollisionTypes.h"

// @f4 0x1414b09c0  Havok/physics/physics/dynamics/material/hknpMaterial.cpp:51
namespace ns_hknpMaterial_synchronizeFlags {
extern float real_7f7fffee;

class hknpMaterial {
public:
    void synchronizeFlags();

private:
    void* m_name;
    uint32_t m_isExclusive;
    uint32_t m_flags;
    uint8_t m_triggerType;
    uint8_t m_triggerManifoldTolerance;
    uint16_t m_dynamicFriction;
    uint16_t m_staticFriction;
    uint16_t m_restitution;
    uint8_t m_frictionCombinePolicy;
    uint8_t m_restitutionCombinePolicy;
    uint16_t m_weldingTolerance;
    float m_maxContactImpulse;
    float m_fractionOfClippedImpulseToApply;
    uint8_t m_massChangerCategory;
    uint16_t m_massChangerHeavyObjectFactor;
    uint16_t m_softContactForceFactor;
    uint16_t m_softContactDampFactor;
    uint8_t m_softContactSeperationVelocity;
    uint8_t pad2d[3];
    hknpSurfaceVelocity* m_surfaceVelocity;
    uint16_t m_disablingCollisionsBetweenCvxCvxDynamicObjectsDistance;
    uint8_t pad3a[6];
    uint64_t m_userData;
    uint8_t m_isShared;
    uint8_t pad49[7];
};

// src: PC_PDB_2019 0x1414b09c0
void hknpMaterial::synchronizeFlags()
{
    uint32_t mask = 0;
    uint16_t value = m_restitution;
    uint16_t limit = 0x7fff;
    uint16_t masked = static_cast<uint16_t>(value & limit);
    uint16_t zero = 0;
    uint32_t bit = 0x100000;
    if (zero != masked)
        mask = bit;
    if (m_triggerType != zero)
        mask |= 1u << 21;
    if (real_7f7fffee == m_maxContactImpulse ? false : true)
        mask |= 1u << 22;
    if (m_massChangerCategory == 2 || (m_flags & 0x800000) != 0)
        mask |= 1u << 23;
    int weldingBits = static_cast<int>(static_cast<int16_t>(m_softContactForceFactor)) << 16;
    float weldingValue;
    memcpy(&weldingValue, &weldingBits, 4);
    if (weldingValue == 0.0f ? false : true)
        mask |= 1u << 24;
    if (m_surfaceVelocity != 0)
        mask |= 1u << 25;
    m_flags = (m_flags & 0xfc0fffff) | (mask & 0x3f00000);
}
}   // namespace ns_hknpMaterial_synchronizeFlags

// @f4 0x1414b0a50  Havok/physics/physics/dynamics/material/hknpMaterial.cpp:85


// src: PC_PDB_2019 0x1414b0a50
void hknpMaterial::mergeWith(const hknpMaterial& other)
{
    m_isExclusive = m_isExclusive || other.m_isExclusive;
    m_staticFriction = hkMath::max2(m_staticFriction, other.m_staticFriction);
    m_weldingTolerance = hkMath::max2<hkReal>(m_weldingTolerance, other.m_weldingTolerance);

    if (other.m_maxContactImpulse < m_maxContactImpulse)
    {
        m_maxContactImpulse = other.m_maxContactImpulse;
        m_fractionOfClippedImpulseToApply = other.m_fractionOfClippedImpulseToApply;
    }

    if (other.m_surfaceVelocity)
    {
        m_surfaceVelocity = other.m_surfaceVelocity;
    }

    switch (m_frictionCombinePolicy)
    {
    case COMBINE_MIN:
        m_dynamicFriction.setReal<true>(hkMath::min2(m_dynamicFriction, other.m_dynamicFriction));
        break;
    case COMBINE_MAX:
        m_dynamicFriction.setReal<true>(hkMath::max2(m_dynamicFriction, other.m_dynamicFriction));
        break;
    default:
        m_dynamicFriction.setReal<true>(hkMath::sqrt(m_dynamicFriction * other.m_dynamicFriction));
        break;
    }

    switch (m_restitutionCombinePolicy)
    {
    case COMBINE_MIN:
        m_restitution.setReal<true>(hkMath::min2(m_restitution, other.m_restitution));
        break;
    case COMBINE_MAX:
        m_restitution.setReal<true>(hkMath::max2(m_restitution, other.m_restitution));
        break;
    default:
        m_restitution.setReal<true>(hkMath::sqrt(m_restitution * other.m_restitution));
        break;
    }

    if (other.m_triggerType > m_triggerType)
    {
        m_triggerType = other.m_triggerType;
        m_triggerManifoldTolerance = other.m_triggerManifoldTolerance;
    }

    if (other.m_massChangerCategory > m_massChangerCategory)
    {
        m_massChangerCategory = other.m_massChangerCategory;
        m_massChangerHeavyObjectFactor = other.m_massChangerHeavyObjectFactor;
    }

    m_disablingCollisionsBetweenCvxCvxDynamicObjectsDistance = hkMath::max2(
        m_disablingCollisionsBetweenCvxCvxDynamicObjectsDistance,
        other.m_disablingCollisionsBetweenCvxCvxDynamicObjectsDistance);
    m_softContactSeperationVelocity = hkMath::max2(m_softContactSeperationVelocity, other.m_softContactSeperationVelocity);
    m_softContactDampFactor = hkMath::max2(m_softContactDampFactor, other.m_softContactDampFactor);
    m_softContactForceFactor = hkMath::min2(m_softContactForceFactor, other.m_softContactForceFactor);

    synchronizeFlags();
}
