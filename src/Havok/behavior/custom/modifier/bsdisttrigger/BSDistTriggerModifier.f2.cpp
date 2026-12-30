// Functions of Havok/behavior/custom/modifier/bsdisttrigger/BSDistTriggerModifier in the original source (src: PDB 1.10.155).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <intrin.h>
#include "shared/hkbEventBase.h"

// @f4 0x141f66590  Havok/behavior/custom/modifier/bsdisttrigger/BSDistTriggerModifier.cpp:70
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
#define HK_DISABLE_MATH_CONSTRUCTORS
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatHalf hkMath_hkSse_floatHalf
#undef hkSse_floatThree
#undef hkSse_floatHalf

extern "C" unsigned long hkMonitorStream_m_instance;
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);
extern "C" char str_Et[];

class hkbNode;
class hkbBehaviorGraph;

class hkbEventProperty : public hkbEventBase
{
};

class hkbEvent : public hkbEventBase
{
public:
    hkbNode* m_sender;
};

template <typename T>
class hkQueue
{
public:
    void enqueue(const T& element);
};

class hkbEventQueue
{
public:
    hkQueue<hkbEvent> m_queue;
};

class hkbSymbolIdMap
{
public:
    virtual ~hkbSymbolIdMap() {}
    virtual void pad1() = 0;
    virtual void pad2() = 0;
    virtual void pad3() = 0;
    virtual int getExternal(int internalId) const = 0;
};

class hkbBehaviorGraph
{
public:
    char pad00[0xf0];
    hkbSymbolIdMap* m_eventIdMap;
};

class hkbGeneratorOutput
{
public:
    struct Tracks
    {
        char pad00[0x14];
        short m_worldFromModelOffset;
    };

    Tracks* m_tracks;
    bool m_deleteTracks;
};

class hkbCharacter
{
public:
    char pad00[0x30];
    hkbGeneratorOutput* m_poseLocal;
    char pad38[0x80];
    hkbEventQueue* m_eventQueue;
};

class hkbContext
{
public:
    hkbCharacter* m_character;
    hkbBehaviorGraph* m_rootBehavior;
    hkbBehaviorGraph* m_behavior;
    void* m_nodeToIndexMap;
    hkbEventQueue* m_eventQueue;
};

struct hkMonitorStreamLocal
{
    struct TimerCommand
    {
        const char* m_commandAndMonitor;
        unsigned int m_time0;
        unsigned int m_time1;

        void setTime()
        {
            m_time0 = static_cast<unsigned int>(__rdtsc());
        }
    };

    char* m_start;
    char* m_end;
    char* m_capacity;
    char* m_capacityMinus16;

    static hkMonitorStreamLocal& getInstance()
    {
        return *static_cast<hkMonitorStreamLocal*>(TlsGetValue(hkMonitorStream_m_instance));
    }

    bool memoryAvailable() const
    {
        return m_end < m_capacityMinus16;
    }

    char* getEnd() const
    {
        return m_end;
    }

    void setEnd(char* ptr)
    {
        m_end = ptr;
    }
};

class hkbNode
{
public:
    virtual ~hkbNode() {}
};

class hkbModifier : public hkbNode
{
public:
    char pad08[0x58];
};

class BSDistTriggerModifier : public hkbModifier
{
public:
    hkVector4f m_targetPosition;
    float m_distance;
    float m_distanceTrigger;
    hkbEventProperty m_triggerEvent;

    virtual void modify(const hkbContext& context, hkbGeneratorOutput& inOut);
};

// src: PC_PDB_2019 0x141f66590
void BSDistTriggerModifier::modify(const hkbContext& context, hkbGeneratorOutput& inOut)
{
    (void)inOut;

    {
        hkMonitorStreamLocal& stream = hkMonitorStreamLocal::getInstance();
        if (stream.memoryAvailable())
        {
            hkMonitorStreamLocal::TimerCommand* h = reinterpret_cast<hkMonitorStreamLocal::TimerCommand*>(stream.getEnd());
            h->m_commandAndMonitor = "TtBSDistTriggerModifier";
            h->setTime();
            stream.setEnd(reinterpret_cast<char*>(h + 1));
        }
    }

    hkbGeneratorOutput::Tracks* tracks = context.m_character->m_poseLocal->m_tracks;
    const hkVector4f& pos = *reinterpret_cast<const hkVector4f*>(reinterpret_cast<const char*>(tracks) + tracks->m_worldFromModelOffset);
    hkVector4f delta;
    delta.setSub(m_targetPosition, pos);
    hkSimdFloat32 dist = delta.length<3>();
    m_distance = dist.getReal();

    int eventId = m_triggerEvent.m_id;
    if (eventId != -1 && dist.getReal() <= m_distanceTrigger)
    {
        hkbEventQueue* eventQueue = context.m_eventQueue;
        hkbSymbolIdMap* eventIdMap = context.m_behavior->m_eventIdMap;
        if (!eventQueue)
        {
            eventQueue = context.m_character->m_eventQueue;
        }

        hkbEvent ev;
        ev.m_id = eventId;
        ev.m_payload = m_triggerEvent.m_payload;
        ev.m_sender = this;
        if (eventIdMap)
        {
            ev.m_id = eventIdMap->getExternal(eventId);
        }
        eventQueue->m_queue.enqueue(ev);
    }

    {
        hkMonitorStreamLocal& stream = hkMonitorStreamLocal::getInstance();
        if (stream.memoryAvailable())
        {
            hkMonitorStreamLocal::TimerCommand* h = reinterpret_cast<hkMonitorStreamLocal::TimerCommand*>(stream.getEnd());
            h->m_commandAndMonitor = str_Et;
            h->setTime();
            stream.setEnd(reinterpret_cast<char*>(h + 1));
        }
    }
}
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")
