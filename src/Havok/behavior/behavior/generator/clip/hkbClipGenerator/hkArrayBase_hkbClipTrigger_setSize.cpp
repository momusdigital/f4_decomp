#include "f4_common.h"

#include "hkPlanarPrelude.h"
#include "types/hkbEventPayload.h"


struct hkbEventBase
{
    int m_id;
    hkRefPtr<hkbEventPayload> m_payload;

    hkbEventBase()
      : m_id(-1), m_payload(nullptr)
    {
    }
};

struct hkbEventProperty : hkbEventBase
{
};

// src: PDB 1.10.155
struct hkbClipTrigger
{
    float m_localTime;
    hkbEventProperty m_event;
    bool m_relativeToEndOfClip;
    bool m_acyclic;
    bool m_isAnnotation;

    hkbClipTrigger()
      : m_localTime(0.0f), m_event(), m_relativeToEndOfClip(false), m_acyclic(false), m_isAnnotation(false)
    {
    }
};

// src: PC_PDB_2019 0x1418b02f0
template void hkArrayBase<hkbClipTrigger>::_setSize(hkMemoryAllocator&, int);
