#include "f4_common.h"
#include "hkbContext.h"
#include "hkPlanarPrelude.h"
#include <new>
#include "shared/hkbVariableBindingSet.h"
#include "shared/hkbEventBase.h"
#include "shared/hkbEvent.h"
#include "types/BSTObjectArenaScrapAlloc.h"

class hkbNodeInternalStateInfo;
class hkbStateMachine;
class hkbEventPayload;
class hkbCustomIdSelector;
class hkbTransitionEffect;
class hkbCondition;
class hkbStateListener;
class hkbEventsArray;

// Stack-allocated array from the Havok SDK: the buffer comes from the thread's LIFO allocator.
template <typename T>
class hkLocalArray : public hkArray<T>
{
public:
    __forceinline hkLocalArray(int capacity)
        : m_initialCapacity(capacity)
    {
        this->m_data = hkAllocateStack<T>(capacity, "hkLocalArray");
        this->m_capacityAndFlags = capacity | hkArray<T>::DONT_DEALLOCATE_FLAG;
        m_localMemory = this->m_data;
    }

    __forceinline hkBool wasReallocated() const { return m_localMemory != this->m_data; }

    __forceinline ~hkLocalArray()
    {
        if (!wasReallocated())
        {
            this->m_size = 0;
        }
        hkDeallocateStack<T>(m_localMemory, m_initialCapacity);
    }

    T* m_localMemory;
    int m_initialCapacity;
};

// Event-id translation table; the virtual at +0x28 maps an external event id to the internal one.
class hkbSymbolIdMap : public hkReferencedObject
{
public:
    virtual void getExternal();
    virtual int getInternal(int externalId);
};

class hkbBehaviorGraph
{
public:
    // Global transition data of the graph: among others, the state machine templates keyed by node id.
    struct GlobalTransitionData
    {
        char m_nodeTemplateData[0x50];
        hkMapBase<hkUint64, hkUint64, hkMapOperations<hkUint64> > m_idToStateMachineTemplateMap;   // 0x50
    };

    char m_generatorData[0xe8];
    GlobalTransitionData* m_globalTransitionData;   // 0xe8
    hkbSymbolIdMap* m_eventIdMap;                   // 0xf0
};

class hkbCharacter
{
public:
    char m_characterData[0x80];
    hkbBehaviorGraph* m_behaviorGraph;   // 0x80
};

class hkbBindable : public hkReferencedObject
{
public:
    hkRefPtr<hkbVariableBindingSet> m_variableBindingSet;
    hkArray<hkbBindable*, hkContainerHeapAllocator> m_cachedBindables;
    hkBool m_areBindablesCached;
    hkBool m_hasEnableChanged;
};

class hkbNode : public hkbBindable
{
public:
    char m_nodeData[0x58];
};

class hkbGenerator : public hkbNode
{
};



namespace BShkbUtils
{
    struct StateMachineActivated;
}

template <class T, class Alloc, int N>
class BSTObjectArena;

namespace
{
    bool GraphInspectStateMachineWithEvent(const hkbContext& arContext, hkbStateMachine& arStateMachine, int aiCurrentStateID, int aiEventID, BSTObjectArena<BShkbUtils::StateMachineActivated, BSTObjectArenaScrapAlloc, 32>& arActivatedA);
}

class hkbStateMachine : public hkbGenerator
{
public:
    struct TimeInterval
    {
        int m_enterEventId;
        int m_exitEventId;
        float m_enterTime;
        float m_exitTime;
    };

    struct TransitionInfo
    {
        TimeInterval m_triggerInterval;
        TimeInterval m_initiateInterval;
        hkbTransitionEffect* m_transition;
        hkbCondition* m_condition;
        int m_eventId;
        int m_toStateId;
        int m_fromNestedStateId;
        int m_toNestedStateId;
        hkInt16 m_priority;
        hkInt16 m_flags;
    };

    class TransitionInfoArray : public hkReferencedObject
    {
    public:
        hkArray<TransitionInfo, hkContainerHeapAllocator> m_transitions;
    };

    class StateInfo : public hkbBindable
    {
    public:
        hkArray<hkbStateListener*, hkContainerHeapAllocator> m_listeners;
        hkbEventsArray* m_enterNotifyEvents;
        hkbEventsArray* m_exitNotifyEvents;
        TransitionInfoArray* m_transitions;
        hkRefPtr<hkbGenerator> m_generator;
    };

    struct TransitionInfoReference
    {
        hkInt16 m_fromStateIndex;
        hkInt16 m_transitionIndex;
        hkInt16 m_stateMachineId;
    };

    struct ProspectiveTransitionInfo
    {
        TransitionInfoReference m_transitionInfoReference;
        TransitionInfoReference m_transitionInfoReferenceForTE;
        int m_toStateId;
    };

    struct ActiveTransitionInfo
    {
        hkbTransitionEffect* m_transitionEffect;
        hkbNodeInternalStateInfo* m_transitionEffectInternalStateInfo;
        TransitionInfoReference m_transitionInfoReference;
        TransitionInfoReference m_transitionInfoReferenceForTE;
        int m_fromStateId;
        int m_toStateId;
        hkBool m_isReturnToPreviousState;
    };

    int getStateIndex(int stateId) const;

    hkbEvent m_eventToSendWhenStateOrTransitionChanges;
    hkRefPtr<hkbCustomIdSelector> m_startStateIdSelector;
    int m_startStateId;
    int m_returnToPreviousStateEventId;
    int m_randomTransitionEventId;
    int m_transitionToNextHigherStateEventId;
    int m_transitionToNextLowerStateEventId;
    int m_syncVariableIndex;
    int m_currentStateId;
    hkBool m_wrapAroundStateId;
    char m_maxSimultaneousTransitions;
    signed char m_startStateMode;
    signed char m_selfTransitionMode;
    hkBool m_isActive;
    hkArray<StateInfo*, hkContainerHeapAllocator> m_states;
    TransitionInfoArray* m_wildcardTransitions;
    hkPointerMap<int, int, hkContainerHeapAllocator>* m_stateIdToIndexMap;
    hkArray<ActiveTransitionInfo, hkContainerHeapAllocator> m_activeTransitions;

private:
    void findBestTransitions(const hkbBehaviorGraph& rootBehavior, int eventId, int stateId, int fromNestedStateId, bool isReturnToPrevious, bool isInspecting, hkbSymbolIdMap* eventIdMap, const hkbContext& context, hkArray<ProspectiveTransitionInfo, hkContainerHeapAllocator>& prospectiveTransitions);

    friend bool ::GraphInspectStateMachineWithEvent(const hkbContext& arContext, hkbStateMachine& arStateMachine, int aiCurrentStateID, int aiEventID, BSTObjectArena<BShkbUtils::StateMachineActivated, BSTObjectArenaScrapAlloc, 32>& arActivatedA);
};

namespace BShkbUtils
{
    // What a transition found while inspecting the graph activates: the state machine, its behavior graph, the
    // destination state's generator and the destination state id.
    struct StateMachineActivated
    {
        StateMachineActivated() : m_stateMachine(nullptr), m_behavior(nullptr), m_generator(nullptr), m_toStateId(-1), m_toNestedStateId(-1) {}

        hkbStateMachine* m_stateMachine;
        hkbBehaviorGraph* m_behavior;
        hkbGenerator* m_generator;
        int m_toStateId;
        int m_toNestedStateId;
    };

    void CopyVariablesToMembersToNode(hkbNode& node, const hkbContext& context);
}

template <class T, class Alloc, int N>
class BSTObjectArena
{
    friend bool ::GraphInspectStateMachineWithEvent(const hkbContext& arContext, hkbStateMachine& arStateMachine, int aiCurrentStateID, int aiEventID, BSTObjectArena<BShkbUtils::StateMachineActivated, BSTObjectArenaScrapAlloc, 32>& arActivatedA);

private:
    void* Reserve();
};

// `anonymous namespace'::GetInformationFromTransitionInfoHelper
extern "C" bool GetInformationFromTransitionInfoHelper(hkbStateMachine& stateMachine, const hkbBehaviorGraph& rootBehavior, const hkbBehaviorGraph* behavior, const hkbStateMachine::TransitionInfo* transition, BShkbUtils::StateMachineActivated& activated);

namespace
{
    // src: PC_PDB_2019 0x141708580
    bool GraphInspectStateMachineWithEvent(const hkbContext& arContext, hkbStateMachine& arStateMachine, int aiCurrentStateID, int aiEventID, BSTObjectArena<BShkbUtils::StateMachineActivated, BSTObjectArenaScrapAlloc, 32>& arActivatedA)
    {
        bool found = false;
        const hkbBehaviorGraph* rootBehavior = arContext.m_rootBehavior ? arContext.m_rootBehavior : arContext.m_character->m_behaviorGraph;
        if (rootBehavior != nullptr)
        {
            hkLocalArray<hkbStateMachine::ProspectiveTransitionInfo> ptiTempA(5);

            if (aiCurrentStateID < 0)
            {
                if (!arStateMachine.m_isActive)
                {
                    BShkbUtils::CopyVariablesToMembersToNode(arStateMachine, arContext);
                }
                int numActive = arStateMachine.m_activeTransitions.getSize();
                if (numActive > 0)
                {
                    int lastIndex = numActive - 1u;
                    aiCurrentStateID = arStateMachine.m_activeTransitions[lastIndex].m_toStateId;
                }
                else
                {
                    aiCurrentStateID = arStateMachine.m_currentStateId;
                }
            }

            if (arStateMachine.getStateIndex(aiCurrentStateID) >= 0)
            {
                hkbSymbolIdMap* eventIdMap = rootBehavior->m_eventIdMap;
                hkbSymbolIdMap* behaviorEventIdMap = arContext.m_behavior->m_eventIdMap;
                int eventId = behaviorEventIdMap ? behaviorEventIdMap->getInternal(aiEventID) : aiEventID;
                arStateMachine.findBestTransitions(*rootBehavior, eventId, aiCurrentStateID, 0, false, true, eventIdMap, arContext, ptiTempA);
            }

            for (int i = 0; i < ptiTempA.getSize(); ++i)
            {
                const hkbStateMachine::ProspectiveTransitionInfo& info = ptiTempA[i];
                BShkbUtils::StateMachineActivated transitionData;
                const hkbStateMachine::TransitionInfo* transition;
                if (info.m_transitionInfoReference.m_fromStateIndex == -1)
                {
                    const hkbStateMachine* owner;
                    if (info.m_transitionInfoReference.m_stateMachineId == -1)
                    {
                        owner = &arStateMachine;
                    }
                    else
                    {
                        owner = reinterpret_cast<const hkbStateMachine*>(rootBehavior->m_globalTransitionData->m_idToStateMachineTemplateMap.getWithDefault(static_cast<unsigned short>(info.m_transitionInfoReference.m_stateMachineId), 0));
                    }
                    transition = &owner->m_wildcardTransitions->m_transitions[info.m_transitionInfoReference.m_transitionIndex];
                }
                else
                {
                    transition = &arStateMachine.m_states[info.m_transitionInfoReference.m_fromStateIndex]->m_transitions->m_transitions[info.m_transitionInfoReference.m_transitionIndex];
                }

                if (transition != nullptr && GetInformationFromTransitionInfoHelper(arStateMachine, *rootBehavior, arContext.m_behavior, transition, transitionData))
                {
                    new (arActivatedA.Reserve()) BShkbUtils::StateMachineActivated(transitionData);
                    found = true;
                }
            }
        }
        return found;
    }
}
