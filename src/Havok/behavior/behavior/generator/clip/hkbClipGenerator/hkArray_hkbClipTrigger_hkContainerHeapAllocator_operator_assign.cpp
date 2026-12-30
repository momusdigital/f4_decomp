#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "types/hkbEventPayload.h"


class hkbEventBase
{
public:
    typedef hkInt32 Id;

    __forceinline hkbEventBase() : m_id(-1), m_payload(0) {}
    __forceinline hkbEventBase(Id id, hkbEventPayload* payload) : m_id(id), m_payload(payload) {}

    __forceinline Id getId() const { return m_id; }
    __forceinline hkbEventPayload* getPayload() const { return m_payload; }

    Id m_id;
    hkbEventPayload* m_payload;
};

class hkbEventProperty : public hkbEventBase
{
public:
    __forceinline hkbEventProperty() : hkbEventBase() {}
    __forceinline hkbEventProperty(Id id, hkbEventPayload* payload) : hkbEventBase(id, 0) { setPayload(payload); }
    __forceinline hkbEventProperty(const hkbEventBase& e) : hkbEventBase(e.m_id, 0) { setPayload(e.m_payload); }
    __forceinline hkbEventProperty(const hkbEventProperty& e) : hkbEventBase(e.m_id, 0) { setPayload(e.m_payload); }
    __forceinline ~hkbEventProperty()
    {
        if (m_payload)
        {
            m_payload->removeReference();
        }
        m_payload = 0;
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

class hkbClipTrigger
{
public:
    __forceinline void* __cdecl operator new(hk_size_t)
    {
        return hkMemoryRouter::getInstance().heap().blockAlloc(sizeof(hkbClipTrigger));
    }
    __forceinline void __cdecl operator delete(void* p, hk_size_t)
    {
        if (p)
        {
            hkMemoryRouter::getInstance().heap().blockFree(p, sizeof(hkbClipTrigger));
        }
    }
    __forceinline void* __cdecl operator new(hk_size_t, void* p) { return p; }
    __forceinline void __cdecl operator delete(void*, void*) {}

    __forceinline hkbClipTrigger(const hkbClipTrigger& other)
        : m_localTime(other.m_localTime)
        , m_event(other.m_event)
        , m_relativeToEndOfClip(other.m_relativeToEndOfClip)
        , m_acyclic(other.m_acyclic)
        , m_isAnnotation(other.m_isAnnotation)
    {
    }

    __forceinline ~hkbClipTrigger() {}

    hkbClipTrigger& operator=(const hkbClipTrigger& other);

    hkReal m_localTime;
    hkbEventProperty m_event;
    hkBool m_relativeToEndOfClip;
    hkBool m_acyclic;
    hkBool m_isAnnotation;
};

// src: PC_PDB_2019 0x1418af720
template hkArray<hkbClipTrigger, hkContainerHeapAllocator>&
hkArray<hkbClipTrigger, hkContainerHeapAllocator>::operator=(
    const hkArray<hkbClipTrigger, hkContainerHeapAllocator>&);
