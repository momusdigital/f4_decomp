// Functions of Havok/behavior/custom/generator/gamebryosequence/BGSGamebryoSequenceGenerator in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <float.h>
#include <intrin.h>
#include <math.h>
#include "shared/hkbEventBase.h"

// @f4 0x14171dca0  Havok/behavior/custom/generator/gamebryosequence/BGSGamebryoSequenceGenerator.cpp:180
// src: PC_PDB_2019 0x14171dca0

class hkMonitorStream;
extern hkThreadLocalData<hkMonitorStream*> hkMonitorStream_m_instance; // hkMonitorStream__m_instance
extern "C" char str_Et[];

class hkbBehaviorGraph;
class hkbBindableCollector;
class hkbEventPayload;
class hkbSyncVariableSetup;
class BGSGamebryoSequenceGenerator;

// src: PDB 1.10.155 (the command and timer command structs, the stream members, the size, 0x28)
class hkMonitorStream
{
public:
    struct Command
    {
        const char* m_commandAndMonitor;
    };

    struct TimerCommand : public Command
    {
        unsigned int m_time0;
        unsigned int m_time1;
    };

    char* m_start;
    char* m_end;
    char* m_capacity;
    char* m_capacityMinus16;
    hkBool m_isBufferAllocatedOnTheHeap;
    uint8_t unknown021[0x7];
};


// src: PDB 1.10.155 (the destructor slot, the gap named by its offset, the size, 0x50)
class hkbNode
{
public:
    virtual ~hkbNode();

protected:
    uint8_t unknown008[0x48];
};

// src: PDB 1.10.155 (base class, the gap named by its offset, the size, 0x88)
class hkbGenerator : public hkbNode
{
protected:
    uint8_t unknown050[0x38];
};


// src: PDB 1.10.155 (base class, the size, 0x10)
class hkbEventProperty : public hkbEventBase
{
};

// src: PDB 1.10.155 (the time and event members, the size, 0x18)
class BGSGamebryoSequenceTrigger
{
public:
    float m_fTime;
    uint8_t unknown004[0x4];
    hkbEventProperty m_Event;
};

// src: PDB 1.10.155 (base class, the sender member, the size, 0x18)
class hkbEvent : public hkbEventBase
{
public:
    hkbNode* m_sender;
};

// src: PDB 1.10.155 (template argument, the data, capacity, head, tail and elements-in-use members, the size, 0x18)
template<typename T>
class hkQueue
{
public:
    void setCapacity(int n);
    void enqueue(const T& element);

private:
    T* m_data;
    int m_capacity;
    int m_head;
    int m_tail;
    int m_elementsInUse;
};

// src: PC_PDB_2019 0x14164a090
template<typename T>
void hkQueue<T>::enqueue(const T& element)
{
    if (m_elementsInUse >= m_capacity)
    {
        if (m_capacity == 0)
        {
            setCapacity(8);
        }
        else
        {
            setCapacity(m_capacity * 2);
        }
    }
    if (m_tail == m_capacity)
    {
        m_tail = 0;
    }
    m_data[m_tail] = element;
    ++m_tail;
    ++m_elementsInUse;
}

// src: PDB 1.10.155 (the queue member, the size, 0x18)
class hkbEventQueue
{
public:
    hkQueue<hkbEvent> m_queue;
};

// src: PDB 1.10.155 (the behavior graph and event queue members, the gaps named by their offsets, the size, 0xd8)
class hkbCharacter
{
public:
    uint8_t unknown000[0x80];
    hkbBehaviorGraph* m_behaviorGraph;
    uint8_t unknown088[0x30];
    hkbEventQueue* m_eventQueue;
    uint8_t unknown0c0[0x18];
};

// src: PDB 1.10.155 (the character, root behavior and event queue members, the gaps named by their offsets, the size, 0x60, the root behavior and event queue getters)
class hkbContext
{
public:
    hkbCharacter* m_character;
    hkbBehaviorGraph* m_rootBehavior;
    uint8_t unknown010[0x10];
    hkbEventQueue* m_eventQueue;
    uint8_t unknown028[0x38];

    hkbBehaviorGraph* getRootBehavior() const
    {
        return m_rootBehavior ? m_rootBehavior : m_character->m_behaviorGraph;
    }

    hkbEventQueue* getEventQueue() const
    {
        return m_eventQueue ? m_eventQueue : m_character->m_eventQueue;
    }
};

class IGamebryoSequenceGeneratorHolderSingleton;
extern IGamebryoSequenceGeneratorHolderSingleton* IGamebryoSequenceGeneratorHolderSingleton_pInstance; // IGamebryoSequenceGeneratorHolderSingleton::pInstance

// src: PDB 1.10.155 (the virtual slots in slot order, the size, 0x8, the two sequence wrappers)
class IGamebryoSequenceGeneratorHolderSingleton
{
public:
    virtual ~IGamebryoSequenceGeneratorHolderSingleton();
    virtual bool ActivateSequenceImpl(const hkbBehaviorGraph& graph, BGSGamebryoSequenceGenerator& generator, float& fSequenceLength, hkArray<BGSGamebryoSequenceTrigger, hkContainerHeapAllocator>& events) = 0;
    virtual bool DeactivateSequenceImpl(const BGSGamebryoSequenceGenerator& generator) = 0;
    virtual bool UpdateSequenceImpl(const BGSGamebryoSequenceGenerator& generator, float& fSequenceLength) = 0;

    static bool ActivateSequence(const hkbBehaviorGraph& arRootGraphC, BGSGamebryoSequenceGenerator& arGamebryoSequenceGenerator, float& arfSequenceLength, hkArray<BGSGamebryoSequenceTrigger, hkContainerHeapAllocator>& arEventA)
    {
        if (IGamebryoSequenceGeneratorHolderSingleton_pInstance != 0)
        {
            return IGamebryoSequenceGeneratorHolderSingleton_pInstance->ActivateSequenceImpl(arRootGraphC, arGamebryoSequenceGenerator, arfSequenceLength, arEventA);
        }
        return false;
    }

    static bool UpdateSequence(const BGSGamebryoSequenceGenerator& arGamebryoSequenceGenerator, float& arfSequenceLength)
    {
        if (IGamebryoSequenceGeneratorHolderSingleton_pInstance != 0)
        {
            return IGamebryoSequenceGeneratorHolderSingleton_pInstance->UpdateSequenceImpl(arGamebryoSequenceGenerator, arfSequenceLength);
        }
        return false;
    }
};

// src: PDB 1.10.155 (base class, the virtual slots in slot order, the sequence members and enumerators, the size, 0xb8)
class BGSGamebryoSequenceGenerator : public hkbGenerator
{
public:
    enum BlendModeFunction
    {
        BMF_NONE = 0,
        BMF_PERCENT = 1,
        BMF_ONE_MINUS_PERCENT = 2
    };

    enum UseTimeVariable
    {
        NOT_USING_TIME_PERCENTAGE = 0,
        USING_TIME_PERCENTAGE = 1
    };

    virtual void __first_virtual_table_function__();
    virtual const hkClass* getClassType() const;
    virtual void deleteThisReferencedObject() const;
    virtual void collectBindables(hkbBindableCollector& collector);
    virtual unsigned int copyVariablesToMembers(hkbSyncVariableSetup& setup, hkbBehaviorGraph& graph, bool value);
    virtual void copyVariableToEnable(hkbSyncVariableSetup& setup, hkbBehaviorGraph& graph);
    virtual void activate(const hkbContext& context);
    virtual void update(const hkbContext& context, float timestep);

    char* m_pSequence;
    hkEnum<BlendModeFunction, signed char> m_eBlendModeFunction;
    uint8_t unknown091[0x3];
    float m_fPercent;
    hkEnum<UseTimeVariable, signed char> m_eUseTimePercentage;
    uint8_t unknown099[0x3];
    float m_fTimePercent;
    hkArray<BGSGamebryoSequenceTrigger, hkContainerHeapAllocator> m_events;
    float m_fTime;
    hkBool m_bDelayedActivate;
    hkBool m_bLooping;
};

void BGSGamebryoSequenceGenerator::update(const hkbContext& context, float timestep)
{
    hkMonitorStream* stream1 = hkMonitorStream_m_instance.getData();
    if (stream1->m_end < stream1->m_capacityMinus16)
    {
        hkMonitorStream::TimerCommand* entry1 = reinterpret_cast<hkMonitorStream::TimerCommand*>(stream1->m_end);
        entry1->m_commandAndMonitor = "TtBGSGamebryoSequenceGenerator::update";
        entry1->m_time0 = static_cast<unsigned int>(__rdtsc());
        stream1->m_end = reinterpret_cast<char*>(entry1 + 1);
    }

    if (m_eUseTimePercentage == NOT_USING_TIME_PERCENTAGE && !m_bDelayedActivate)
    {
        m_fTime += timestep;
    }

    if (context.getRootBehavior() && m_bDelayedActivate)
    {
        float fsequenceLength = 0.0f;
        if (IGamebryoSequenceGeneratorHolderSingleton::ActivateSequence(*context.getRootBehavior(), *this, fsequenceLength, m_events))
        {
            if (m_eUseTimePercentage == USING_TIME_PERCENTAGE)
            {
                m_fTime = fsequenceLength * m_fTimePercent;
            }
        }
        m_bDelayedActivate = false;
    }

    float fsequenceLength = FLT_MAX;
    if (IGamebryoSequenceGeneratorHolderSingleton::UpdateSequence(*this, fsequenceLength))
    {
        if (m_eUseTimePercentage == NOT_USING_TIME_PERCENTAGE)
        {
            hkbEventQueue* eventQueue = context.getEventQueue();
            if (eventQueue != 0)
            {
                float fCurrentTime = m_fTime;
                float fPreviousTime = m_bLooping ? fmodf(fCurrentTime - timestep, fsequenceLength) : fCurrentTime - timestep;
                if (m_bLooping)
                {
                    fCurrentTime = fmodf(fCurrentTime, fsequenceLength);
                }

                for (int i = 0; i < m_events.getSize(); ++i)
                {
                    if ((fPreviousTime < fCurrentTime && fPreviousTime <= m_events[i].m_fTime && m_events[i].m_fTime < fCurrentTime) ||
                        (fPreviousTime > fCurrentTime && (fPreviousTime <= m_events[i].m_fTime || m_events[i].m_fTime < fCurrentTime)))
                    {
                        hkbEvent event;
                        event.m_id = m_events[i].m_Event.m_id;
                        event.m_sender = this;
                        event.m_payload = m_events[i].m_Event.m_payload;
                        eventQueue->m_queue.enqueue(event);
                    }
                }
            }
        }
        else
        {
            m_fTime = fsequenceLength * m_fTimePercent;
        }
    }

    hkMonitorStream* stream2 = hkMonitorStream_m_instance.getData();
    if (stream2->m_end < stream2->m_capacityMinus16)
    {
        hkMonitorStream::TimerCommand* entry2 = reinterpret_cast<hkMonitorStream::TimerCommand*>(stream2->m_end);
        entry2->m_commandAndMonitor = str_Et;
        entry2->m_time0 = static_cast<unsigned int>(__rdtsc());
        stream2->m_end = reinterpret_cast<char*>(entry2 + 1);
    }
}
