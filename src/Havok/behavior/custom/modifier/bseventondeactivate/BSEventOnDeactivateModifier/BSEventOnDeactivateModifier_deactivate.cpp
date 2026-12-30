#include "f4_common.h"
#include "hkbContext.h"
#include "shared/hkbEventProperty.h"
#include "types/hkbEventPayload.h"

class hkbNode;


class hkbEvent : public hkbEventProperty
{
public:
    hkbNode* m_sender;

    hkbEvent(const hkbEventProperty& arProp, hkbNode* apSender)
        : m_sender(apSender)
    {
        m_id = arProp.m_id;
        m_payload = arProp.m_payload;
    }
};

template <typename T>
class hkQueue
{
public:
    T* m_data;
    int m_capacity;
    int m_head;
    int m_tail;
    int m_elementsInUse;

    void enqueue(const T& arElement);
};

class hkbSymbolIdMap
{
public:
    virtual void slot0();
    virtual void slot1();
    virtual void getClassType();
    virtual void deleteThisReferencedObject();
    virtual int getExternal(int aiId) const;
};

class hkbEventQueue
{
public:
    hkQueue<hkbEvent> m_queue;

    void enqueueWithExternalId(const hkbEventProperty& arProp, hkbNode* apSender, const hkbSymbolIdMap* apIdMap)
    {
        hkbEvent kEvent(arProp, apSender);
        if (apIdMap)
        {
            kEvent.m_id = apIdMap->getExternal(kEvent.m_id);
        }
        m_queue.enqueue(kEvent);
    }
};

class hkbCharacter
{
public:
    char m_pad[0xB8];
    hkbEventQueue* m_eventQueue;
};

class hkbBehaviorGraph
{
public:
    char m_pad[0xF0];
    hkbSymbolIdMap* m_eventIdMap;
};

class hkbNode
{
public:
    virtual void slot0();
    virtual void slot1();
    virtual void getClassType();
    virtual void deleteThisReferencedObject();
    virtual void collectBindables();
    virtual void copyVariablesToMembers();
    virtual void copyVariableToEnable();
    virtual void activate();
    virtual void update();
    virtual void handleEvent();
    virtual void deactivate(const hkbContext& arContext);

    char m_baseFields[0x50];
};

class hkbModifier : public hkbNode
{
};

class BSEventOnDeactivateModifier : public hkbModifier
{
public:
    hkbEventProperty m_event;

    virtual void deactivate(const hkbContext& arContext);
};

static inline hkbEventQueue* GetEventQueue(const hkbContext& arContext)
{
    return arContext.m_eventQueue ? arContext.m_eventQueue : arContext.m_character->m_eventQueue;
}

// src: PC_PDB_2019 0x141f67030
void BSEventOnDeactivateModifier::deactivate(const hkbContext& arContext)
{
    hkbEventQueue* pQueue = GetEventQueue(arContext);
    if (pQueue)
    {
        pQueue->enqueueWithExternalId(m_event, this, arContext.m_behavior->m_eventIdMap);
    }
}
