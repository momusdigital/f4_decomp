#include "f4_common.h"
#include "hkbContext.h"

// Private stand-ins (Q5) for the behavior types this function reads.

class hkbTransitionEffect;
class hkbStateMachine;

class hkbGeneratorSyncInfo {
public:
    __forceinline void* __cdecl operator new(hk_size_t nbytes)
    {
        return hkMemoryRouter::getInstance().heap().blockAlloc(sizeof(hkbGeneratorSyncInfo));
    }
    __forceinline void __cdecl operator delete(void* p, hk_size_t nbytes)
    {
        if (p) hkMemoryRouter::getInstance().heap().blockFree(p, sizeof(hkbGeneratorSyncInfo));
    }
    hkbGeneratorSyncInfo();
    char pad00[0x8d];
    hkBool m_isCyclic;   // 0x8d
    char pad8e[0xa8 - 0x8e];
};

struct GlobalTransitionData {
    char pad00[0x50];
    hkPointerMap<int, hkbStateMachine*> m_stateMachineIdToStateMachineMap;   // 0x50
};

class hkbBehaviorGraph {
public:
    char pad00[0xe8];
    GlobalTransitionData* m_globalTransitionData;   // 0xe8
};

class hkbCharacter {
public:
    char pad00[0x80];
    hkbBehaviorGraph* m_behaviorGraph;   // 0x80
};

template <typename T>
class hkLocalBuffer {
public:
    hkLocalBuffer(int n) : m_n(n) { m_p = hkAllocateStack<T>(n); }
    ~hkLocalBuffer() { hkDeallocateStack<T>(m_p, m_n); }
    T* begin() { return m_p; }
    int getSize() const { return m_n; }
    T* m_p;
    int m_n;
};

template <typename K, typename V>
class hkLocalPointerMap : public hkPointerMap<K, V> {
public:
    hkLocalPointerMap(int numKeys)
        : hkPointerMap<K, V>(hkPointerMap<K, V>::UNINITIALIZED), m_buffer(hkPointerMap<K, V>::getSizeInBytesFor(numKeys))
    {
        this->init(m_buffer.begin(), m_buffer.getSize());
    }
    ~hkLocalPointerMap() { this->m_map.clearAndDeallocate(hkContainerHeapAllocator().get(&this->m_map)); }
    hkLocalBuffer<char> m_buffer;
};

class hkbStateMachine {
public:
    struct TransitionInfoReference {
        TransitionInfoReference() : m_fromStateIndex(-2), m_transitionIndex(-1), m_stateMachineId(-1) {}
        hkInt16 m_fromStateIndex;    // 0
        hkInt16 m_transitionIndex;   // 2
        hkInt16 m_stateMachineId;    // 4
    };

    struct TransitionInfo {
        char pad00[0x20];
        hkbTransitionEffect* m_transition;   // 0x20
        void* m_condition;                   // 0x28
        int m_eventId;                       // 0x30
        int m_toStateId;                     // 0x34
        int m_fromNestedStateId;             // 0x38
        int m_toNestedStateId;               // 0x3c
        hkInt16 m_priority;                  // 0x40
        hkInt16 m_flags;                     // 0x42
    };

    struct TransitionInfoArray : public hkReferencedObject {
        hkArray<TransitionInfo> m_transitions;   // 0x10
    };

    struct StateInfo {
        char pad00[0x50];
        TransitionInfoArray* m_transitions;   // 0x50
    };

    struct ProspectiveTransitionInfo {
        TransitionInfoReference m_transitionInfoReference;        // 0x0
        TransitionInfoReference m_transitionInfoReferenceForTE;   // 0x6
        int m_toStateId;                                          // 0xc
    };

    struct ActiveTransitionInfo {
        char pad00[0x10];
        TransitionInfoReference m_transitionInfoReference;   // 0x10
        char pad16[0x28 - 0x16];
    };

    struct DelayedTransitionInfo {
        ProspectiveTransitionInfo m_delayedTransition;        // 0x00
        hkReal m_timeDelayStarted;                            // 0x10
        hkBool m_isDelayedTransitionReturnToPreviousState;    // 0x14
        hkBool m_wasInAbutRangeLastFrame;                     // 0x15
    };

    char pad00[0x78];
    hkbGeneratorSyncInfo* m_syncInfo;                     // 0x78
    char pad80[0x88 - 0x80];
    hkUint8 m_eventToSendWhenStateOrTransitionChanges[0x18]; // hkbEvent
    hkRefPtr<class hkbCustomIdSelector> m_startStateIdSelector;
    int m_startStateId;
    int m_returnToPreviousStateEventId;                   // 0xac
    int m_randomTransitionEventId;
    int m_transitionToNextHigherStateEventId;
    int m_transitionToNextLowerStateEventId;
    int m_syncVariableIndex;
    int m_currentStateId;                                 // 0xc0
    hkBool m_wrapAroundStateId;
    char m_maxSimultaneousTransitions;
    hkInt8 m_startStateMode;
    hkInt8 m_selfTransitionMode;
    hkBool m_isActive;                                    // 0xc8
    hkArray<StateInfo*> m_states;                         // 0xd0
    TransitionInfoArray* m_wildcardTransitions;           // 0xe0
    hkPointerMap<int, int>* m_stateIdToIndexMap;                            // 0xe8
    hkArray<ActiveTransitionInfo> m_activeTransitions;    // 0xf0
    hkArray<hkUint8> m_transitionFlags;                   // 0x100
    hkArray<hkUint8> m_wildcardTransitionFlags;           // 0x110
    hkArray<DelayedTransitionInfo> m_delayedTransitions;  // 0x120
    hkReal m_timeInState;                                 // 0x130
    hkReal m_lastLocalTime;                               // 0x134
    int m_previousStateId;                                // 0x138
    int m_nextStartStateIndexOverride;
    hkBool m_stateOrTransitionChanged;
    hkBool m_echoNextUpdate;
    hkBool m_hasEventlessWildcardTransitions;
    hkUint16 m_sCurrentStateIndexAndEntered;

private:
    void requestTransitions(const hkbContext& context, hkArray<ProspectiveTransitionInfo>& ptis, int eventId, bool setClearHistory, bool clearHistoryValue, bool isGlobal);
    void setStateInternal(int stateId, bool clearHistory, const hkbContext& context, bool isGlobal);
    void beginTransition(const hkbContext& context, ProspectiveTransitionInfo& pti, bool clearHistory, bool isGlobal);
    bool isTransitionInAbutmentRange(const hkbGeneratorSyncInfo& syncInfo, hkbTransitionEffect* te) const;

    __forceinline const TransitionInfo& getTransitionInfo(const hkbBehaviorGraph* rootBehavior, const TransitionInfoReference& ref) const
    {
        if (ref.m_fromStateIndex == -1)
        {
            const hkbStateMachine* sm = (ref.m_stateMachineId == -1)
                ? this
                : rootBehavior->m_globalTransitionData->m_stateMachineIdToStateMachineMap.getWithDefault(hkUint16(ref.m_stateMachineId), 0);
            return sm->m_wildcardTransitions->m_transitions[ref.m_transitionIndex];
        }
        return m_states[ref.m_fromStateIndex]->m_transitions->m_transitions[ref.m_transitionIndex];
    }

    __forceinline bool isReturnToPreviousState(int eventId, const TransitionInfo& ti) const
    {
        return (eventId != -1) && (eventId == m_returnToPreviousStateEventId)
            && (ti.m_toStateId == m_previousStateId) && (m_previousStateId != m_currentStateId)
            && !(ti.m_flags & 0x40);
    }
};

static_assert(sizeof(hkbStateMachine) == 0x148, "state machine layout");
static_assert(sizeof(hkbStateMachine::TransitionInfo) == 0x48, "transition stride");
static_assert(sizeof(hkbStateMachine::ProspectiveTransitionInfo) == 0x10, "candidate stride");
static_assert(sizeof(hkbStateMachine::DelayedTransitionInfo) == 0x18, "delayed stride");

// src: PC_PDB_2019 0x14189d7b0
void hkbStateMachine::requestTransitions(const hkbContext& context, hkArray<ProspectiveTransitionInfo>& ptis, int eventId, bool setClearHistory, bool clearHistoryValue, bool isGlobal)
{
    const hkbBehaviorGraph* rootBehavior = context.m_rootBehavior;
    if (!rootBehavior)
    {
        rootBehavior = context.m_character->m_behaviorGraph;
    }

    if (!m_isActive)
    {
        setStateInternal(ptis[0].m_toStateId,
            setClearHistory ? clearHistoryValue : isReturnToPreviousState(eventId,
                getTransitionInfo(rootBehavior, ptis[0].m_transitionInfoReference)),
            context, false);
        return;
    }

    if (m_delayedTransitions.getSize() > 0)
    {
        const TransitionInfo& delayedTi = getTransitionInfo(rootBehavior, m_delayedTransitions[0].m_delayedTransition.m_transitionInfoReference);
        const TransitionInfo& newTi = getTransitionInfo(rootBehavior, ptis[0].m_transitionInfoReference);
        bool done = delayedTi.m_priority > newTi.m_priority;

        {
            hkLocalPointerMap<const TransitionInfo*, int> transitionInfos(m_delayedTransitions.getSize());

            if (!done)
            {
                for (int i = 0; i < m_delayedTransitions.getSize(); i++)
                {
                    if (getTransitionInfo(rootBehavior,
                            m_delayedTransitions[i].m_delayedTransition.m_transitionInfoReference).m_flags & 8)
                    {
                        done = true;
                        break;
                    }
                    transitionInfos.insert(&getTransitionInfo(rootBehavior,
                            m_delayedTransitions[i].m_delayedTransition.m_transitionInfoReference), 1);
                }
            }

            if (!done)
            {
                hkArray<ProspectiveTransitionInfo>& candidates = ptis;
                for (int i = 0; i < candidates.getSize(); )
                {
                    if (transitionInfos.getWithDefault(&getTransitionInfo(rootBehavior, candidates[i].m_transitionInfoReference), 0))
                    {
                        candidates.removeAt(i);
                    }
                    else
                    {
                        i++;
                    }
                }
                done = (ptis.getSize() == 0);
            }
        }

        if (done)
        {
            return;
        }
    }
    else
    {
        const ActiveTransitionInfo* ati = (m_activeTransitions.getSize() > 0)
            ? &m_activeTransitions[m_activeTransitions.getSize() - 1] : 0;
        if (ati)
        {
            const TransitionInfo& activeTi = getTransitionInfo(rootBehavior, ati->m_transitionInfoReference);
            if (activeTi.m_flags & 4)
            {
                return;
            }
            if (activeTi.m_priority > getTransitionInfo(rootBehavior, ptis[0].m_transitionInfoReference).m_priority)
            {
                return;
            }
        }
    }

    m_delayedTransitions.clear();

    if (!m_syncInfo)
    {
        m_syncInfo = new hkbGeneratorSyncInfo();
    }
    hkbGeneratorSyncInfo* syncInfo = m_syncInfo;

    hkArray<DelayedTransitionInfo>& delayedTransitions = m_delayedTransitions;
    for (int i = 0; i < ptis.getSize(); i++)
    {
        const TransitionInfo& ti = getTransitionInfo(rootBehavior, ptis[i].m_transitionInfoReference);

        const hkUint8* flags;
        if (ptis[i].m_transitionInfoReference.m_stateMachineId == -1)
        {
            if (ptis[i].m_transitionInfoReference.m_fromStateIndex == -1)
                flags = &m_wildcardTransitionFlags[ptis[i].m_transitionInfoReference.m_transitionIndex];
            else
                flags = &m_transitionFlags[ptis[i].m_transitionInfoReference.m_transitionIndex];
        }
        else
        {
            flags = 0;
        }

        const hkInt16& transitionFlags = ti.m_flags;
        if (flags && (transitionFlags & 2) && !(*flags & 2))
        {
            continue;
        }

        if (transitionFlags & 0x4000)
        {
            if (syncInfo->m_isCyclic)
            {
                continue;
            }
            if (!isTransitionInAbutmentRange(*syncInfo,
                    getTransitionInfo(rootBehavior, ptis[i].m_transitionInfoReferenceForTE).m_transition))
            {
                continue;
            }
        }

        beginTransition(context, ptis[i], isReturnToPreviousState(eventId, ti), isGlobal);
        return;
    }

    delayedTransitions.setSize(ptis.getSize());
    for (int i = 0; i < ptis.getSize(); i++)
    {
        const hkArray<ProspectiveTransitionInfo>& source = ptis;
        delayedTransitions[i].m_delayedTransition = source[i];
        const bool clearHistory = setClearHistory ? clearHistoryValue
            : isReturnToPreviousState(eventId, getTransitionInfo(rootBehavior, source[i].m_transitionInfoReference));
        delayedTransitions[i].m_isDelayedTransitionReturnToPreviousState = clearHistory;
        delayedTransitions[i].m_wasInAbutRangeLastFrame = true;
        delayedTransitions[i].m_timeDelayStarted = 0.0f;
    }

    const_cast<hkbContext&>(context).m_eventTriggeredTransition = true;
}
