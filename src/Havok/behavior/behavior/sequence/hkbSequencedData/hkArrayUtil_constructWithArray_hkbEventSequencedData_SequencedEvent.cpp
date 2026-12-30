#include "hkPlanarPrelude.h"
#include "types/hkbEventPayload.h"

class hkbNode;

struct hkbEvent
{
    int m_id;
    hkbEventPayload* m_payload;
    hkbNode* m_sender;
    __forceinline hkbEvent(const hkbEvent& e) : m_id(e.m_id), m_payload(e.m_payload), m_sender(e.m_sender) {}
};

struct hkbEventSequencedData
{
    struct SequencedEvent
    {
        hkbEvent m_event;
        float m_time;
        __forceinline SequencedEvent(const SequencedEvent& e) : m_event(e.m_event), m_time(e.m_time) {}
    };
};

// src: PC_PDB_2019 0x141a79550
template<>
void hkArrayUtil::constructWithArray<hkbEventSequencedData::SequencedEvent>(hkbEventSequencedData::SequencedEvent* t, int n, const hkbEventSequencedData::SequencedEvent* tcopy, hkTrait::TypeIsClass)
{
    for (int i = 0; i < n; ++i)
    {
        ::new (reinterpret_cast<hkPlacementNewArg*>(t + i)) hkbEventSequencedData::SequencedEvent(tcopy[i]);
    }
}
