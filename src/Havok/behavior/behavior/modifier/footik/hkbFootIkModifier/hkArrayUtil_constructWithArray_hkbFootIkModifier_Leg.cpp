#include "hkPlanarPrelude.h"
#include "types/hkbEventPayload.h"

// src: PC_PDB_2019 0x141edc7c0
// src: Havok 2014.1.0 (Source/Common/Base/Container/Array/hkArrayUtil.inl:50-57)


class hkbEventBase
{
public:
    __forceinline hkbEventBase(int id, hkbEventPayload* payload)
        : m_id(id)
        , m_payload(payload)
    {
    }

    int m_id;
    hkbEventPayload* m_payload;
};

class hkbEventProperty : public hkbEventBase
{
public:
    __forceinline hkbEventProperty(const hkbEventProperty& other)
        : hkbEventBase(other.m_id, 0)
    {
        setPayload(other.m_payload);
    }

    __forceinline void setPayload(hkbEventPayload* payload)
    {
        if (payload)
        {
            payload->addReference();
        }
        if (m_payload)
        {
            m_payload->removeReference();
        }
        m_payload = payload;
    }
};

class hkbFootIkModifier
{
public:
    struct Leg
    {
        hkQsTransformf m_originalAnkleTransformMS;
        hkVector4f m_kneeAxisLS;
        hkVector4f m_footEndLS;
        hkbEventProperty m_ungroundedEvent;
        float m_footPlantedAnkleHeightMS;
        float m_footRaisedAnkleHeightMS;
        float m_maxAnkleHeightMS;
        float m_minAnkleHeightMS;
        float m_maxKneeAngleDegrees;
        float m_minKneeAngleDegrees;
        float m_verticalError;
        short m_hipIndex;
        short m_kneeIndex;
        short m_ankleIndex;
        hkBool m_hitSomething;
        hkBool m_isPlantedMS;
        hkBool m_isOriginalAnkleTransformMSSet;
    };
};

template<>
void hkArrayUtil::constructWithArray<hkbFootIkModifier::Leg>(
    hkbFootIkModifier::Leg* t,
    int n,
    const hkbFootIkModifier::Leg* tcopy,
    hkTrait::TypeIsClass)
{
    for (int i = 0; i < n; ++i)
    {
        ::new (reinterpret_cast<hkPlacementNewArg*>(t + i)) hkbFootIkModifier::Leg(tcopy[i]);
    }
}
