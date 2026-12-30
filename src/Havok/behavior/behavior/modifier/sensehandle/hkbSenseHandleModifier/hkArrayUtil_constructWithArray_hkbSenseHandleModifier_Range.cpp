#include "hkPlanarPrelude.h"
#include "types/hkbEventPayload.h"


class hkbEventProperty
{
public:
    int m_id;
    hkbEventPayload* m_payload;
    __forceinline void setPayload(hkbEventPayload* p)
    {
        if (p)
            p->addReference();
        if (m_payload)
            m_payload->removeReference();
        m_payload = p;
    }
    __forceinline hkbEventProperty(const hkbEventProperty& e) : m_id(e.m_id), m_payload(0) { setPayload(e.m_payload); }
};

struct hkbSenseHandleModifier
{
    struct Range
    {
        hkbEventProperty m_event;
        float m_minDistance;
        float m_maxDistance;
        hkBool m_ignoreHandle;
    };
};

// src: PC_PDB_2019 0x141ef5090
template<>
void hkArrayUtil::constructWithArray<hkbSenseHandleModifier::Range>(hkbSenseHandleModifier::Range* t, int n, const hkbSenseHandleModifier::Range* tcopy, hkTrait::TypeIsClass)
{
    for (int i = 0; i < n; ++i)
    {
        ::new (reinterpret_cast<hkPlacementNewArg*>(t + i)) hkbSenseHandleModifier::Range(tcopy[i]);
    }
}
