#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "types/hkbEventPayload.h"


class hkbEventBase
{
public:
    __forceinline hkbEventBase(int id, const hkRefPtr<hkbEventPayload>& payload)
    {
        m_id = id;
        hkbEventPayload* p = payload;
        if (p)
            p->addReference();
        m_payload = hkRefNew<hkbEventPayload>(p);
    }

    __forceinline hkbEventBase& operator=(const hkbEventBase& eventBase)
    {
        m_id = eventBase.m_id;
        hkbEventPayload* p = eventBase.m_payload;
        if (p)
            p->addReference();
        m_payload = hkRefNew<hkbEventPayload>(p);
        return *this;
    }

    int m_id;
    hkRefPtr<hkbEventPayload> m_payload;
};

class hkbEventProperty : public hkbEventBase
{
public:
    __forceinline hkbEventProperty(const hkbEventProperty& eventProperty)
        : hkbEventBase(eventProperty.m_id, eventProperty.m_payload)
    {
    }

    __forceinline hkbEventProperty& operator=(const hkbEventProperty& eventProperty)
    {
        hkbEventBase::operator=(eventProperty);
        return *this;
    }
};

class hkbClipTrigger
{
public:
    __forceinline hkbClipTrigger(const hkbClipTrigger& clipTrigger)
        : m_localTime(clipTrigger.m_localTime),
          m_event(clipTrigger.m_event),
          m_relativeToEndOfClip(clipTrigger.m_relativeToEndOfClip),
          m_acyclic(clipTrigger.m_acyclic),
          m_isAnnotation(clipTrigger.m_isAnnotation)
    {
    }

    float m_localTime;
    hkbEventProperty m_event;
    bool m_relativeToEndOfClip;
    bool m_acyclic;
    bool m_isAnnotation;
};

class hkbClipTriggerArray : public hkReferencedObject
{
public:
    hkbClipTriggerArray(const hkbClipTriggerArray& clipTriggerArray);
    virtual ~hkbClipTriggerArray();

    hkArray<hkbClipTrigger, hkContainerHeapAllocator> m_triggers;
};

// Q14: hand-shaped copy loop. It does the same as hkArrayBase::copy (dst[i] = src[i]); the single-pass
// outer loop, the byte offset and the order of the three locals are chosen for the original's load order
// and its lea rdx,[rbx+rsi]. The header's plain loop differs in that one instruction only.
static __forceinline void copyTriggers(hkbClipTrigger* dst, const hkbClipTrigger* src, int n)
{
    while (n > 0)
    {
        hk_size_t offset = hk_size_t(src) - hk_size_t(dst);
        hk_size_t left = unsigned(n);
        hkbClipTrigger* to = dst;
        do
        {
            *to = *(const hkbClipTrigger*)(hk_size_t(to) + offset);
            ++to;
        } while (--left);
        n = 0;
    }
}

template <>
__forceinline hkArrayBase<hkbClipTrigger>& hkArrayBase<hkbClipTrigger>::copyFromArray(hkMemoryAllocator& alloc, const hkArrayBase<hkbClipTrigger>& a, hkTrait::TypeIsClass)
{
    int oldSize = m_size;
    int newSize = a.getSize();
    int copiedSize = newSize > oldSize ? oldSize : newSize;

    _reserve(alloc, newSize);
    hkArrayUtil::destruct(m_data + newSize, oldSize - newSize, hkTrait::TypeIsClass());
    copyTriggers(m_data, a.m_data, copiedSize);
    hkArrayUtil::constructWithArray(m_data + copiedSize, newSize - copiedSize, a.m_data + copiedSize, hkTrait::TypeIsClass());
    m_size = newSize;
    return *this;
}

// src: PC_PDB_2019 0x1418aa040
hkbClipTriggerArray::hkbClipTriggerArray(const hkbClipTriggerArray& clipTriggerArray)
{
    m_triggers = clipTriggerArray.m_triggers;
}
