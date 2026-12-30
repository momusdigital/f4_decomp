#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include "hkbContext.h"
#include "shared/hkPseudoRandomGenerator.h"
#include "types/hkbBehaviorGraphData.h"

class hkbCustomIdSelector;
class hkbEventPayload;
class hkbNode;
class hkbStateListener;
class hkbStateMachine;
class hkbVariableBindingSet;

// Event: id, payload and the node that sent it.
struct hkbEventBase
{
    int m_id;
    hkRefPtr<hkbEventPayload> m_payload;
};

struct hkbEvent : public hkbEventBase
{
    hkbNode* m_sender;
};

class hkbCondition : public hkReferencedObject
{
public:
    virtual bool isTrue(const hkbContext& context) const;
};

// Object whose members can be bound to behavior variables.
class hkbBindable : public hkReferencedObject
{
public:
    hkRefPtr<hkbVariableBindingSet> m_variableBindingSet;
    hkArray<hkbBindable*, hkContainerHeapAllocator> m_cachedBindables;
    hkBool m_areBindablesCached;
    hkBool m_hasEnableChanged;
};

// Stand-in: only the virtual function used here is named; the node members are kept by offset.
class hkbNodeInfo;
class hkbGeneratorSyncInfo;
class hkbGenerator : public hkbBindable
{
public:
    virtual void virtualFunction20();
    virtual void virtualFunction28();
    virtual void virtualFunction30();
    virtual void virtualFunction38();
    virtual void virtualFunction40();
    virtual void virtualFunction48();
    virtual void virtualFunction50();
    virtual void virtualFunction58();
    virtual void virtualFunction60();
    virtual bool isValid(const hkbCharacter* character, hkStringPtr& errorString) const;

    void* m_userData;
    void* m_name_m_stringAndFlag;
    void* unk40;
    hkbNodeInfo* m_nodeInfo;
    void* unk50;
    void* unk58;
    void* unk60;
    void* unk68;
    void* unk70;
    hkbGeneratorSyncInfo* m_syncInfo;
    void* unk80;
};

class hkbBehaviorGraphGlobalTransitionData : public hkReferencedObject
{
public:
    hkArray<hkbStateMachine*, hkContainerHeapAllocator> m_stateMachineInfos;
    hkArray<int, hkContainerHeapAllocator> m_eventlessGlobalTransitionStateMachineIndices;
    hkPointerMap<hkbStateMachine*, int, hkContainerHeapAllocator> m_stateMachineTemplateToIndexMap;
    hkPointerMap<int, hkArray<int, hkContainerHeapAllocator>*, hkContainerHeapAllocator> m_eventToStateMachineInfoIndices;
    hkPointerMap<hkUint16, hkbStateMachine*, hkContainerHeapAllocator> m_idToStateMachineTemplateMap;
};

// Stand-in: the two members used here are named, the rest are kept by offset.
class hkbSymbolIdMap;
class hkbVariableValueSet;
class hkbNodePartitionInfo;
class hkbBehaviorGraph : public hkbGenerator
{
public:
    void* unk88;
    void* m_uniqueIdPool_m_data;
    void* unk98;
    void* m_idToStateMachineTemplateMap;
    void* m_mirroredExternalIdMap_m_data;
    void* unkb0;
    hkPseudoRandomGenerator* m_pseudoRandomGenerator;
    hkbGenerator* m_rootGenerator_m_pntr;
    hkbBehaviorGraphData* m_data_m_pntr;
    hkbBehaviorGraph* m_template_m_pntr;
    hkbGenerator* m_rootGeneratorClone;
    void* m_activeNodes;
    hkRefPtr<hkbBehaviorGraphGlobalTransitionData> m_globalTransitionData;
    hkbSymbolIdMap* m_eventIdMap_m_pntr;
    hkbSymbolIdMap* m_attributeIdMap_m_pntr;
    hkbSymbolIdMap* m_variableIdMap_m_pntr;
    hkbSymbolIdMap* m_characterPropertyIdMap_m_pntr;
    hkbVariableValueSet* m_variableValueSet;
    void* m_nodeTemplateToCloneMap;
    void* m_stateListenerTemplateToCloneMap;
    void* m_recentlyCreatedClones_m_data;
    void* unk130;
    hkbNodePartitionInfo* m_nodePartitionInfo;
    void* unk140;
    void* m_intermediateOutputSizes_m_data;
    void* unk150;
    void* m_jobs_m_data;
    void* unk160;
    void* m_allPartitionMemory_m_data;
    void* unk170;
    void* m_internalToRootVariableIdMap_m_data;
    void* unk180;
    void* m_internalToCharacterCharacterPropertyIdMap_m_data;
    void* unk190;
    void* m_internalToRootAttributeIdMap_m_data;
    void* unk1a0;
    int unk1a8;
    hkInt16 unk1ac;
    hkBool m_checkNodeValidity;
};

// Stand-in: the behavior graph member is named, the rest are kept by offset.
class hkbGeneratorOutput;
class hkbRagdollDriver;
class hkbRagdollInterface;
class hkbCharacterControllerDriver;
class hkbFootIkDriver;
class hkbHandIkDriver;
class hkbDockingDriver;
class hkbCharacterSetup;
class hkbCharacter : public hkReferencedObject
{
public:
    void* m_nearbyCharacters_m_data;
    void* unk18;
    void* m_userData;
    void* unk28;
    hkbGeneratorOutput* m_generatorOutput;
    void* m_name_m_stringAndFlag;
    hkbRagdollDriver* m_ragdollDriver_m_pntr;
    hkbRagdollInterface* m_ragdollInterface_m_pntr;
    hkbCharacterControllerDriver* m_characterControllerDriver_m_pntr;
    hkbFootIkDriver* m_footIkDriver_m_pntr;
    hkbHandIkDriver* m_handIkDriver_m_pntr;
    hkbDockingDriver* m_dockingDriver_m_pntr;
    hkReferencedObject* m_aiControlDriver_m_pntr;
    hkbCharacterSetup* m_setup_m_pntr;
    hkRefPtr<hkbBehaviorGraph> m_behaviorGraph;

    hkbBehaviorGraph* getBehavior() const { return m_behaviorGraph.val(); }
};

class hkbStateMachine : public hkbGenerator
{
public:
    enum TransitionFlagBits
    {
        FLAG_USE_TRIGGER_INTERVAL = 0x1,
        FLAG_USE_INITIATE_INTERVAL = 0x2,
        FLAG_DISABLED = 0x20,
        FLAG_DISALLOW_RETURN_TO_PREVIOUS_STATE = 0x40,
        FLAG_DISALLOW_RANDOM_TRANSITION = 0x80,
        FLAG_DISABLE_CONDITION = 0x100,
        FLAG_ALLOW_SELF_TRANSITION_BY_TRANSITION_FROM_ANY_STATE = 0x200,
        FLAG_IS_LOCAL_WILDCARD = 0x800,
        FLAG_FROM_NESTED_STATE_ID_IS_VALID = 0x1000,
        FLAG_ABUT_AT_END_OF_FROM_GENERATOR = 0x4000
    };

    enum InternalTransitionFlagBits
    {
        FLAG_INTERNAL_IN_TRIGGER_INTERVAL = 0x1,
        FLAG_INTERNAL_IN_INITIATE_INTERVAL = 0x2
    };

    enum StartStateMode
    {
        START_STATE_MODE_DEFAULT = 0
    };

    enum StateMachineSelfTransitionMode
    {
        SELF_TRANSITION_MODE_NO_TRANSITION = 0
    };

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
        hkReferencedObject* m_transition;
        hkbCondition* m_condition;
        int m_eventId;
        int m_toStateId;
        int m_fromNestedStateId;
        int m_toNestedStateId;
        hkInt16 m_priority;
        hkUint16 m_flags;
    };

    struct TransitionInfoArray : public hkReferencedObject
    {
        hkArray<TransitionInfo, hkContainerHeapAllocator> m_transitions;
        hkBool m_hasEventlessTransitions;
        hkBool m_hasTimeBoundedTransitions;
    };

    struct TransitionInfoReference
    {
        hkInt16 m_fromStateIndex;
        hkInt16 m_transitionIndex;
        hkInt16 m_stateMachineId;

        TransitionInfoReference()
            : m_fromStateIndex(-2)
            , m_transitionIndex(-1)
            , m_stateMachineId(-1)
        {
        }
    };

    struct ActiveTransitionInfo;
    struct DelayedTransitionInfo;

    struct StateInfo : public hkbBindable
    {
        hkArray<hkbStateListener*, hkContainerHeapAllocator> m_listeners;
        hkRefPtr<hkReferencedObject> m_enterNotifyEvents;
        hkRefPtr<hkReferencedObject> m_exitNotifyEvents;
        hkRefPtr<TransitionInfoArray> m_transitions;
        hkRefPtr<hkbGenerator> m_generator;
        hkStringPtr m_name;
        int m_stateId;
        float m_probability;
        hkBool m_enable;
    };

    int getStateIndex(int stateId) const;

private:
    void findBestTransitions(const hkbStateMachine* currentNestedStateMachine, short fromStateIndex, int eventId, int toStateId, bool ignoreEvents, bool ignoreToState, bool fromAnyState, const hkbContext& context, hkArray<TransitionInfoReference, hkContainerHeapAllocator>& transitionsOut);

public:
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
    hkEnum<StartStateMode, hkInt8> m_startStateMode;
    hkEnum<StateMachineSelfTransitionMode, hkInt8> m_selfTransitionMode;
    hkBool m_isActive;
    hkArray<StateInfo*, hkContainerHeapAllocator> m_states;
    TransitionInfoArray* m_wildcardTransitions;
    hkPointerMap<int, int, hkContainerHeapAllocator>* m_stateIdToIndexMap;
    hkArray<ActiveTransitionInfo, hkContainerHeapAllocator> m_activeTransitions;
    hkArray<hkUint8, hkContainerHeapAllocator> m_transitionFlags;
    hkArray<hkUint8, hkContainerHeapAllocator> m_wildcardTransitionFlags;
    hkArray<DelayedTransitionInfo, hkContainerHeapAllocator> m_delayedTransitions;
    float m_timeInState;
    float m_lastLocalTime;
    int m_previousStateId;
    int m_nextStartStateIndexOverride;
    hkBool m_stateOrTransitionChanged;
    hkBool m_echoNextUpdate;
    hkBool m_hasEventlessWildcardTransitions;
    hkUint16 m_sCurrentStateIndexAndEntered;
};

// src: PC_PDB_2019 0x14189c6c0
void hkbStateMachine::findBestTransitions(const hkbStateMachine* currentNestedStateMachine, short fromStateIndex, int eventId, int toStateId, bool ignoreEvents, bool ignoreToState, bool fromAnyState, const hkbContext& context, hkArray<TransitionInfoReference, hkContainerHeapAllocator>& transitionsOut)
{
    TransitionInfoArray* transitions = (fromStateIndex == -1) ? m_wildcardTransitions : m_states[fromStateIndex]->m_transitions.val();
    hkArray<hkUint8, hkContainerHeapAllocator>* transitionFlags = (fromStateIndex == -1) ? &m_wildcardTransitionFlags : &m_transitionFlags;

    if (transitions != NULL)
    {
        if (ignoreEvents || eventId != -1 || transitions->m_hasEventlessTransitions)
        {
            for (int transitionIndex = 0; transitionIndex < transitions->m_transitions.getSize(); ++transitionIndex)
            {
                const TransitionInfo* transition = &transitions->m_transitions[transitionIndex];
                bool inTriggerInterval = transitionFlags->getSize() == 0 || ((*transitionFlags)[transitionIndex] & FLAG_INTERNAL_IN_TRIGGER_INTERVAL) != 0;

                if (!ignoreEvents && transition->m_eventId != eventId)
                {
                    if (eventId == -1)
                    {
                        continue;
                    }
                    if (!(eventId == m_returnToPreviousStateEventId && transition->m_toStateId == m_previousStateId && m_previousStateId != m_currentStateId && (transition->m_flags & FLAG_DISALLOW_RETURN_TO_PREVIOUS_STATE) == 0) &&
                        !(eventId == m_randomTransitionEventId && (transition->m_flags & FLAG_DISALLOW_RANDOM_TRANSITION) == 0))
                    {
                        continue;
                    }
                }

                if (!ignoreToState && transition->m_toStateId != toStateId)
                {
                    continue;
                }

                if (fromAnyState)
                {
                    if ((transition->m_flags & FLAG_IS_LOCAL_WILDCARD) == 0)
                    {
                        continue;
                    }
                    if (m_currentStateId == transition->m_toStateId && (transition->m_flags & FLAG_ALLOW_SELF_TRANSITION_BY_TRANSITION_FROM_ANY_STATE) == 0)
                    {
                        continue;
                    }
                }

                if ((transition->m_flags & FLAG_USE_TRIGGER_INTERVAL) != 0 && !inTriggerInterval)
                {
                    continue;
                }
                if ((transition->m_flags & FLAG_DISABLED) != 0)
                {
                    continue;
                }
                if ((transition->m_flags & FLAG_FROM_NESTED_STATE_ID_IS_VALID) != 0 && (currentNestedStateMachine == NULL || transition->m_fromNestedStateId != currentNestedStateMachine->m_currentStateId))
                {
                    continue;
                }

                bool isValid;
                {
                    hkStringPtr errorString;
                    const StateInfo* stateInfo = m_states[getStateIndex(transition->m_toStateId)];
                    hkbCondition* const& condition = transition->m_condition;
                    isValid = stateInfo->m_enable &&
                        (!((context.m_rootBehavior != NULL) ? context.m_rootBehavior : context.m_character->getBehavior())->m_checkNodeValidity || (stateInfo->m_generator.val() != NULL && stateInfo->m_generator.val()->isValid(context.m_character, errorString))) &&
                        (condition == NULL || (transition->m_flags & FLAG_DISABLE_CONDITION) != 0 || condition->isTrue(context));
                }
                if (!isValid)
                {
                    continue;
                }

                if (transitionsOut.getSize() != 0)
                {
                    const TransitionInfoReference& bestTransitionRef = transitionsOut[0];
                    const hkbBehaviorGraph* rootBehavior = (context.m_rootBehavior != NULL) ? context.m_rootBehavior : context.m_character->getBehavior();
                    const TransitionInfo* bestTransition;
                    if (bestTransitionRef.m_fromStateIndex == -1)
                    {
                        const hkbStateMachine* bestStateMachine = (bestTransitionRef.m_stateMachineId == -1)
                            ? this
                            : rootBehavior->m_globalTransitionData.val()->m_idToStateMachineTemplateMap.getWithDefault(static_cast<hkUint16>(bestTransitionRef.m_stateMachineId), NULL);
                        bestTransition = &bestStateMachine->m_wildcardTransitions->m_transitions[bestTransitionRef.m_transitionIndex];
                    }
                    else
                    {
                        bestTransition = &m_states[bestTransitionRef.m_fromStateIndex]->m_transitions.val()->m_transitions[bestTransitionRef.m_transitionIndex];
                    }

                    bool clearExisting = false;
                    if (bestTransition->m_priority < transition->m_priority)
                    {
                        clearExisting = true;
                    }
                    else if (bestTransition->m_priority == transition->m_priority)
                    {
                        if (!(((bestTransition->m_flags & FLAG_USE_INITIATE_INTERVAL) != 0 && (*((transitionsOut[0].m_fromStateIndex == -1) ? &m_wildcardTransitionFlags[transitionsOut[0].m_transitionIndex] : &m_transitionFlags[transitionsOut[0].m_transitionIndex]) & FLAG_INTERNAL_IN_INITIATE_INTERVAL) == 0) ||
                            (bestTransition->m_flags & FLAG_ABUT_AT_END_OF_FROM_GENERATOR) != 0))
                        {
                            continue;
                        }
                        if (!(((transition->m_flags & FLAG_USE_INITIATE_INTERVAL) != 0 && ((*transitionFlags)[transitionIndex] & FLAG_INTERNAL_IN_INITIATE_INTERVAL) == 0) ||
                            (transition->m_flags & FLAG_ABUT_AT_END_OF_FROM_GENERATOR) != 0))
                        {
                            clearExisting = true;
                        }
                    }
                    else
                    {
                        continue;
                    }
                    if (clearExisting)
                    {
                        transitionsOut.clear();
                    }
                }

                TransitionInfoReference& newTransitionRef = transitionsOut._expandOne(hkContainerHeapAllocator::s_alloc);
                newTransitionRef.m_fromStateIndex = fromStateIndex;
                newTransitionRef.m_transitionIndex = static_cast<hkInt16>(transitionIndex);
            }
        }
    }
}
