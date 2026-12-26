// src/f4staging/f4blk_141890000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x14189b010
namespace f4m_14189b010 {
// src: PDB facts (Mathisto, PC_PDB_2019 dev build) via Geiger-1 hklayout


template<class T0> class hkQueue;
struct _RTL_CRITICAL_SECTION;
struct _RTL_CRITICAL_SECTION_DEBUG;
class hkClass;
class hkCriticalSection;
struct hkJob;
class hkPseudoRandomGenerator;
class hkaBoneAttachment;
class hkaRaycastInterface;
class hkbAnimationBindingSet;
struct hkbAttachmentInstance;
class hkbAttachmentManager;
class hkbBehaviorGraph;
class hkbBehaviorGraphData;
class hkbBehaviorGraphStringData;
class hkbBehaviorJob;
class hkbBindable;
class hkbBindableCollector;
class hkbCharacter;
class hkbCharacterControllerDriver;
class hkbCharacterSetup;
class hkbCondition;
class hkbContext;
class hkbCustomIdSelector;
class hkbDockingDriver;
class hkbEvent;
class hkbEventBase;
class hkbEventInfo;
class hkbEventPayload;
class hkbEventProperty;
class hkbEventQueue;
class hkbFootIkDriver;
class hkbGenerateNodesJob;
struct hkbGenerateNodesJobNodeSetup;
class hkbGenerator;
class hkbGeneratorOutput;
class hkbGeneratorOutputListener;
class hkbGeneratorPartitionInfo;
class hkbGeneratorSyncInfo;
class hkbHandIkDriver;
class hkbNode;
struct hkbNodeChildInfo;
struct hkbNodeInfo;
class hkbNodeInternalStateInfo;
struct hkbNodePartitionInfo;
class hkbPhysicsInterface;
class hkbProjectAssetManager;
class hkbProjectData;
class hkbRagdollDriver;
class hkbRagdollInterface;
class hkbReferencedGeneratorSyncInfo;
class hkbSharedEventQueue;
class hkbSpatialQueryInterface;
class hkbStateListener;
class hkbStateMachine;
class hkbSymbolIdMap;
struct hkbSyncVariableSetup;
class hkbTransitionEffect;
class hkbVariableBindingSet;
struct hkbVariableBounds;
class hkbVariableInfo;
class hkbVariableValue;
class hkbVariableValueSet;
class hkbWorld;
enum hkJobSpuType {};   // enumerators are not in the PDB facts
enum hkJobType {};   // enumerators are not in the PDB facts
enum hkbNodeType {};   // enumerators are not in the PDB facts
// havok/source/behavior/behavior/node/hkbbindable.h:30  (size 0x30)
class hkbBindable : public hkReferencedObject
{
public:
    // virtual functions in vftable order (the overrides and new slots of this class)
    virtual ~hkbBindable();   // slot 0 (+0x0)
    virtual void collectBindables(hkbBindableCollector & collector);   // slot 4 (+0x20)
    virtual unsigned int copyVariablesToMembers(hkbSyncVariableSetup & syncVariableSetup, hkbBehaviorGraph & rootBehavior, bool reverse);   // slot 5 (+0x28)
    virtual void copyVariableToEnable(hkbSyncVariableSetup & syncVariableSetup, hkbBehaviorGraph & rootBehavior);   // slot 6 (+0x30)
    hkRefPtr<hkbVariableBindingSet> m_variableBindingSet;   // 0x10
    hkArray<hkbBindable *,hkContainerHeapAllocator> m_cachedBindables;   // 0x18
    hkBool m_areBindablesCached;   // 0x28
    hkBool m_hasEnableChanged;   // 0x29
};
// havok/source/behavior/behavior/event/hkbevent.h:22  (size 0x10)
class hkbEventBase
{
public:
    hkbEventBase(int id, hkbEventPayload* payload);
    hkbEventBase(const hkbEventBase& e);
    int m_id;   // 0x0
    hkbEventPayload* m_payload;   // 0x8
};
// havok/source/behavior/behavior/event/hkbevent.h:82  (size 0x18)
class hkbEvent : public hkbEventBase
{
public:
    hkbEvent(int id, hkbEventPayload* payload, hkbNode* sender);
    hkbEvent(const hkbEvent& e);
    hkbNode* m_sender;   // 0x10
};
// havok/source/behavior/behavior/generator/hkbgeneratorpartitioninfo.h:16  (size 0x28)
class hkbGeneratorPartitionInfo
{
public:
    unsigned int m_boneMask[8];   // 0x0
    unsigned int m_partitionMask[1];   // 0x20
    short m_numBones;   // 0x24
    short m_numMaxPartitions;   // 0x26
};
// havok/source/behavior/behavior/node/hkbnode.h:191  (size 0x50)
class hkbNode : public hkbBindable
{
public:
    enum CloneState {};   // enumerators are not in the PDB facts
    // virtual list not emitted: hkbNode adds slots 7 to 22, with handleEvent in slot 9 (+0x48)
    unsigned __int64 m_userData;   // 0x30
    hkStringPtr m_name;   // 0x38
    unsigned short m_id;   // 0x40
    hkEnum<hkbNode::CloneState,signed char> m_cloneState;   // 0x42
    hkEnum<hkbNodeType,unsigned char> m_type;   // 0x43
    hkbNodeInfo* m_nodeInfo;   // 0x48
};
// havok/source/behavior/behavior/generator/hkbgenerator.h:25  (size 0x88)
class hkbGenerator : public hkbNode
{
public:
    // virtual list not emitted: base hkbNode has none here either
    hkbGeneratorPartitionInfo m_partitionInfo;   // 0x50
    hkbGeneratorSyncInfo* m_syncInfo;   // 0x78
    char m_pad[4];   // 0x80
};
// Havok/behavior/behavior/statemachine/hkbstatemachine.h:44  (size 0x148)
class hkbStateMachine : public hkbGenerator
{
public:
    struct ActiveTransitionInfo;
    struct DelayedTransitionInfo;
    class EventPropertyArray;
    struct ProspectiveTransitionInfo;
    class StateInfo;
    struct TimeInterval;
    class TransitionInfo;
    class TransitionInfoArray;
    struct TransitionInfoReference;
    enum StartStateMode {};   // enumerators are not in the PDB facts
    enum StateMachineSelfTransitionMode {};   // enumerators are not in the PDB facts
    // Havok/behavior/behavior/statemachine/hkbstatemachine.h:485  (size 0x78)
    class StateInfo : public hkbBindable
    {
    public:
        // virtual functions in vftable order (the overrides and new slots of this class)
        virtual ~StateInfo();   // slot 0 (+0x0)
        void onEnter(hkbContext const & context, hkbStateMachine & sm);   // the target
        hkArray<hkbStateListener *,hkContainerHeapAllocator> m_listeners;   // 0x30
        hkRefPtr<hkbStateMachine::EventPropertyArray> m_enterNotifyEvents;   // 0x40
        hkRefPtr<hkbStateMachine::EventPropertyArray> m_exitNotifyEvents;   // 0x48
        hkRefPtr<hkbStateMachine::TransitionInfoArray> m_transitions;   // 0x50
        hkRefPtr<hkbGenerator> m_generator;   // 0x58
        hkStringPtr m_name;   // 0x60
        int m_stateId;   // 0x68
        float m_probability;   // 0x6c
        hkBool m_enable;   // 0x70
        hkBool m_hasEventlessTransitions;   // 0x71
    };
    // Havok/behavior/behavior/statemachine/hkbstatemachine.h:435  (size 0x28)
    class TransitionInfoArray : public hkReferencedObject
    {
    public:
        // virtual functions in vftable order (the overrides and new slots of this class)
        virtual ~TransitionInfoArray();   // slot 0 (+0x0)
        hkArray<hkbStateMachine::TransitionInfo,hkContainerHeapAllocator> m_transitions;   // 0x10
        hkBool m_hasEventlessTransitions;   // 0x20
        hkBool m_hasTimeBoundedTransitions;   // 0x21
    };
    // Havok/behavior/behavior/statemachine/hkbstatemachine.h:150  (size 0x10)
    struct TimeInterval
    {
        int m_enterEventId;   // 0x0
        int m_exitEventId;   // 0x4
        float m_enterTime;   // 0x8
        float m_exitTime;   // 0xc
    };
    // Havok/behavior/behavior/statemachine/hkbstatemachine.h:173  (size 0x48)
    class TransitionInfo
    {
    public:
        enum TransitionFlags {};   // enumerators are not in the PDB facts
        hkbStateMachine::TimeInterval m_triggerInterval;   // 0x0
        hkbStateMachine::TimeInterval m_initiateInterval;   // 0x10
        hkbTransitionEffect* m_transition;   // 0x20
        hkbCondition* m_condition;   // 0x28
        int m_eventId;   // 0x30
        int m_toStateId;   // 0x34
        int m_fromNestedStateId;   // 0x38
        int m_toNestedStateId;   // 0x3c
        short m_priority;   // 0x40
        hkFlags<hkbStateMachine::TransitionInfo::TransitionFlags,short> m_flags;   // 0x42
    };
    // Havok/behavior/behavior/statemachine/hkbstatemachine.h:325  (size 0x6)
    struct TransitionInfoReference
    {
        short m_fromStateIndex;   // 0x0
        short m_transitionIndex;   // 0x2
        short m_stateMachineId;   // 0x4
    };
    // Havok/behavior/behavior/statemachine/hkbstatemachine.h:368  (size 0x28)
    struct ActiveTransitionInfo
    {
        hkbTransitionEffect* m_transitionEffect;   // 0x0
        hkbNodeInternalStateInfo* m_transitionEffectInternalStateInfo;   // 0x8
        hkbStateMachine::TransitionInfoReference m_transitionInfoReference;   // 0x10
        hkbStateMachine::TransitionInfoReference m_transitionInfoReferenceForTE;   // 0x16
        int m_fromStateId;   // 0x1c
        int m_toStateId;   // 0x20
        hkBool m_isReturnToPreviousState;   // 0x24
    };
    // Havok/behavior/behavior/statemachine/hkbstatemachine.h:409  (size 0x10)
    struct ProspectiveTransitionInfo
    {
        hkbStateMachine::TransitionInfoReference m_transitionInfoReference;   // 0x0
        hkbStateMachine::TransitionInfoReference m_transitionInfoReferenceForTE;   // 0x6
        int m_toStateId;   // 0xc
    };
    // Havok/behavior/behavior/statemachine/hkbstatemachine.h:1087  (size 0x18)
    struct DelayedTransitionInfo
    {
        hkbStateMachine::ProspectiveTransitionInfo m_delayedTransition;   // 0x0
        float m_timeDelayed;   // 0x10
        hkBool m_isDelayedTransitionReturnToPreviousState;   // 0x14
        hkBool m_wasInAbutRangeLastFrame;   // 0x15
    };
    // Havok/behavior/behavior/statemachine/hkbstatemachine.h:466  (size 0x20)
    class EventPropertyArray : public hkReferencedObject
    {
    public:
        // virtual functions in vftable order (the overrides and new slots of this class)
        virtual ~EventPropertyArray();   // slot 0 (+0x0)
        hkArray<hkbEventProperty,hkContainerHeapAllocator> m_events;   // 0x10
    };
    // virtual list not emitted: bases hkbGenerator and hkbNode have none here either
    hkbEvent m_eventToSendWhenStateOrTransitionChanges;   // 0x88
    hkRefPtr<hkbCustomIdSelector> m_startStateIdSelector;   // 0xa0
    int m_startStateId;   // 0xa8
    int m_returnToPreviousStateEventId;   // 0xac
    int m_randomTransitionEventId;   // 0xb0
    int m_transitionToNextHigherStateEventId;   // 0xb4
    int m_transitionToNextLowerStateEventId;   // 0xb8
    int m_syncVariableIndex;   // 0xbc
    int m_currentStateId;   // 0xc0
    hkBool m_wrapAroundStateId;   // 0xc4
    char m_maxSimultaneousTransitions;   // 0xc5
    hkEnum<hkbStateMachine::StartStateMode,signed char> m_startStateMode;   // 0xc6
    hkEnum<hkbStateMachine::StateMachineSelfTransitionMode,signed char> m_selfTransitionMode;   // 0xc7
    hkBool m_isActive;   // 0xc8
    hkArray<hkbStateMachine::StateInfo *,hkContainerHeapAllocator> m_states;   // 0xd0
    hkbStateMachine::TransitionInfoArray* m_wildcardTransitions;   // 0xe0
    hkPointerMap<int,int,hkContainerHeapAllocator>* m_stateIdToIndexMap;   // 0xe8
    hkArray<hkbStateMachine::ActiveTransitionInfo,hkContainerHeapAllocator> m_activeTransitions;   // 0xf0
    hkArray<unsigned char,hkContainerHeapAllocator> m_transitionFlags;   // 0x100
    hkArray<unsigned char,hkContainerHeapAllocator> m_wildcardTransitionFlags;   // 0x110
    hkArray<hkbStateMachine::DelayedTransitionInfo,hkContainerHeapAllocator> m_delayedTransitions;   // 0x120
    float m_timeInState;   // 0x130
    float m_lastLocalTime;   // 0x134
    int m_previousStateId;   // 0x138
    int m_nextStartStateIndexOverride;   // 0x13c
    hkBool m_stateOrTransitionChanged;   // 0x140
    hkBool m_echoNextUpdate;   // 0x141
    hkBool m_hasEventlessWildcardTransitions;   // 0x142
    unsigned short m_sCurrentStateIndexAndEntered;   // 0x144
};
// havok/source/behavior/behavior/variables/hkbvariablebindingset.h:25  (size 0x28)
class hkbVariableBindingSet : public hkReferencedObject
{
public:
    struct Binding;
    // havok/source/behavior/behavior/variables/hkbvariablebindingset.h:55  (size 0x28)
    struct Binding
    {
        enum BindingType {};   // enumerators are not in the PDB facts
        enum InternalBindingFlags {};   // enumerators are not in the PDB facts
        hkStringPtr m_memberPath;   // 0x0
        const hkClass* m_memberClass;   // 0x8
        int m_offsetInObjectPlusOne;   // 0x10
        int m_offsetInArrayPlusOne;   // 0x14
        int m_rootVariableIndex;   // 0x18
        int m_variableIndex;   // 0x1c
        char m_bitIndex;   // 0x20
        hkEnum<hkbVariableBindingSet::Binding::BindingType,signed char> m_bindingType;   // 0x21
        hkEnum<hkClassMember::Type,unsigned char> m_memberType;   // 0x22
        char m_variableType;   // 0x23
        hkFlags<hkbVariableBindingSet::Binding::InternalBindingFlags,signed char> m_flags;   // 0x24
    };
    // virtual functions in vftable order (the overrides and new slots of this class)
    virtual ~hkbVariableBindingSet();   // slot 0 (+0x0)
    hkArray<hkbVariableBindingSet::Binding,hkContainerHeapAllocator> m_bindings;   // 0x10
    int m_indexOfBindingToEnable;   // 0x20
    hkBool m_hasOutputBinding;   // 0x24
    hkBool m_initializedOffsets;   // 0x25
};
// havok/source/behavior/behavior/node/hkbnodeinfo.h:52  (size 0x40)
struct hkbNodeInfo
{
    enum Flags {};   // enumerators are not in the PDB facts
    hkbNode* m_nodeTemplate;   // 0x0
    hkbNode* m_nodeClone;   // 0x8
    hkbBehaviorGraph* m_behavior;   // 0x10
    hkbNode* m_rootwardmostParentClone;   // 0x18
    hkbNode* m_parentClone;   // 0x20
    hkArray<hkbNodeChildInfo,hkContainerHeapAllocator> m_activeChildren;   // 0x28
    short m_index;   // 0x38
    unsigned char m_numParents;   // 0x3a
    unsigned char m_countParents;   // 0x3b
    hkFlags<hkbNodeInfo::Flags,signed char> m_flags;   // 0x3c
};
// havok/source/behavior/behavior/behaviorgraph/hkbbehaviorgraph.h:40  (size 0x1b0)
class hkbBehaviorGraph : public hkbGenerator
{
public:
    class GenerateWorkingData;
    class GlobalTransitionData;
    struct StateMachineInfo;
    enum VariableMode {};   // enumerators are not in the PDB facts
    // havok/source/behavior/behavior/behaviorgraph/hkbbehaviorgraph.h:244  (size 0x60)
    class GlobalTransitionData : public hkReferencedObject
    {
    public:
        hkArray<hkbBehaviorGraph::StateMachineInfo,hkContainerHeapAllocator> m_stateMachineInfos;   // 0x10
        hkArray<int,hkContainerHeapAllocator> m_eventlessGlobalTransitionStateMachineIndices;   // 0x20
        hkPointerMap<hkbStateMachine *,int,hkContainerHeapAllocator> m_stateMachineTemplateToIndexMap;   // 0x30
        hkPointerMap<int,hkArray<int,hkContainerHeapAllocator> *,hkContainerHeapAllocator> m_eventToStateMachineInfoIndices;   // 0x40
        hkPointerMap<unsigned short,hkbStateMachine *,hkContainerHeapAllocator> m_idToStateMachineTemplateMap;   // 0x50
    };
    // virtual list not emitted: bases hkbGenerator and hkbNode have none here either
    hkbNode * getNodeTemplate(hkbNode const * nodeClone) const;   // callee 0x14173dbe0
    hkbSymbolIdMap* getEventIdMap() const;
    hkEnum<hkbBehaviorGraph::VariableMode,signed char> m_variableMode;   // 0x88
    hkArray<unsigned short,hkContainerHeapAllocator> m_uniqueIdPool;   // 0x90
    hkPointerMap<unsigned short,hkbStateMachine *,hkContainerHeapAllocator>* m_idToStateMachineTemplateMap;   // 0xa0
    hkArray<int,hkContainerHeapAllocator> m_mirroredExternalIdMap;   // 0xa8
    hkPseudoRandomGenerator* m_pseudoRandomGenerator;   // 0xb8
    hkRefPtr<hkbGenerator> m_rootGenerator;   // 0xc0
    hkRefPtr<hkbBehaviorGraphData> m_data;   // 0xc8
    hkRefPtr<hkbBehaviorGraph> m_template;   // 0xd0
    hkbGenerator* m_rootGeneratorClone;   // 0xd8
    hkArray<hkbNodeInfo *,hkContainerHeapAllocator>* m_activeNodes;   // 0xe0
    hkRefPtr<hkbBehaviorGraph::GlobalTransitionData> m_globalTransitionData;   // 0xe8
    hkRefPtr<hkbSymbolIdMap> m_eventIdMap;   // 0xf0
    hkRefPtr<hkbSymbolIdMap> m_attributeIdMap;   // 0xf8
    hkRefPtr<hkbSymbolIdMap> m_variableIdMap;   // 0x100
    hkRefPtr<hkbSymbolIdMap> m_characterPropertyIdMap;   // 0x108
    hkbVariableValueSet* m_variableValueSet;   // 0x110
    hkPointerMap<hkbNode *,hkbNode *,hkContainerHeapAllocator>* m_nodeTemplateToCloneMap;   // 0x118
    hkPointerMap<hkbStateListener *,hkbStateListener *,hkContainerHeapAllocator>* m_stateListenerTemplateToCloneMap;   // 0x120
    hkArray<hkbNode *,hkContainerHeapAllocator> m_recentlyCreatedClones;   // 0x128
    hkbNodePartitionInfo* m_nodePartitionInfo;   // 0x138
    int m_numIntermediateOutputs;   // 0x140
    hkArray<short,hkContainerHeapAllocator> m_intermediateOutputSizes;   // 0x148
    hkArray<hkbGenerateNodesJob *,hkContainerHeapAllocator> m_jobs;   // 0x158
    hkArray<void *,hkContainerHeapAllocator> m_allPartitionMemory;   // 0x168
    hkArray<int,hkContainerHeapAllocator> m_internalToRootVariableIdMap;   // 0x178
    hkArray<int,hkContainerHeapAllocator> m_internalToCharacterCharacterPropertyIdMap;   // 0x188
    hkArray<int,hkContainerHeapAllocator> m_internalToRootAttributeIdMap;   // 0x198
    unsigned short m_nextUniqueId;   // 0x1a8
    hkBool m_isActive;   // 0x1aa
    hkBool m_isLinked;   // 0x1ab
    hkBool m_updateActiveNodes;   // 0x1ac
    hkBool m_updateActiveNodesForEnable;   // 0x1ad
    hkBool m_checkNodeValidity;   // 0x1ae
    hkBool m_stateOrTransitionChanged;   // 0x1af
};
// havok/source/behavior/behavior/node/hkbnodeinfo.h:17  (size 0x18)
struct hkbNodeChildInfo
{
    hkbNode* m_node;   // 0x0
    hkbNode* m_nodeClone;   // 0x8
    hkBool m_ignoreEvents;   // 0x10
    hkBool m_reset;   // 0x11
    hkBool m_syncToParent;   // 0x12
    hkBool m_stopped;   // 0x13
};
// havok/source/behavior/behavior/generator/hkbgeneratorsyncinfo.h:23  (size 0xa8)
class hkbGeneratorSyncInfo
{
public:
    struct ActiveInterval;
    struct SyncPoint;
    // havok/source/behavior/behavior/generator/hkbgeneratorsyncinfo.h:57  (size 0x8)
    struct SyncPoint
    {
        int m_id;   // 0x0
        float m_time;   // 0x4
    };
    // havok/source/behavior/behavior/generator/hkbgeneratorsyncinfo.h:78  (size 0x14)
    struct ActiveInterval
    {
        hkbGeneratorSyncInfo::SyncPoint m_syncPoints[2];   // 0x0
        float m_fraction;   // 0x10
    };
    hkbGeneratorSyncInfo::SyncPoint m_syncPoints[16];   // 0x0
    float m_duration;   // 0x80
    float m_localTime;   // 0x84
    float m_playbackSpeed;   // 0x88
    char m_numSyncPoints;   // 0x8c
    hkBool m_isCyclic;   // 0x8d
    hkBool m_isMirrored;   // 0x8e
    hkBool m_isAdditive;   // 0x8f
    hkbGeneratorSyncInfo::ActiveInterval m_activeInterval;   // 0x90
    float m_nativePlaybackSpeed;   // 0xa4
};
// havok/source/behavior/behavior/event/hkbeventpayload.h:32  (size 0x10)
class hkbEventPayload : public hkReferencedObject
{
public:
    // virtual functions in vftable order (the overrides and new slots of this class)
    virtual ~hkbEventPayload();   // slot 0 (+0x0)
};
// Havok/behavior/behavior/utils/hkbcustomidselector.h:18  (size 0x10)
class hkbCustomIdSelector : public hkReferencedObject
{
public:
    // virtual list not emitted: slot 4 (+0x20) holds __atonexitinit, not a hkbCustomIdSelector member (folded code or pure virtual)
};
// havok/source/behavior/behavior/transitioneffect/hkbtransitioneffect.h:26  (size 0xa8)
class hkbTransitionEffect : public hkbGenerator
{
public:
    enum EventMode {};   // enumerators are not in the PDB facts
    enum SelfTransitionMode {};   // enumerators are not in the PDB facts
    hkEnum<hkbTransitionEffect::SelfTransitionMode,signed char> m_selfTransitionMode;   // 0x88
    hkEnum<hkbTransitionEffect::EventMode,signed char> m_eventMode;   // 0x89
    hkEnum<hkbTransitionEffect::EventMode,signed char> m_defaultEventMode;   // 0x8a
    hkRefPtr<hkReferencedObject> m_patchedBindingInfo;   // 0x90
    hkbGenerator* m_fromGenerator;   // 0x98
    hkbGenerator* m_toGenerator;   // 0xa0
};
// Havok/behavior/behavior/behaviorgraph/hkbbehaviorgraphinternalstate.h:20  (size 0x30)
class hkbNodeInternalStateInfo : public hkReferencedObject
{
public:
    hkRefPtr<hkbReferencedGeneratorSyncInfo> m_syncInfo;   // 0x10
    hkStringPtr m_name;   // 0x18
    hkRefPtr<hkReferencedObject> m_internalState;   // 0x20
    unsigned short m_nodeId;   // 0x28
    hkBool m_hasActivateBeenCalled;   // 0x2a
    hkBool m_isModifierEnabled;   // 0x2b
};
// Havok/behavior/behavior/statemachine/hkbstatelistener.h:25  (size 0x10)
class hkbStateListener : public hkReferencedObject
{
public:
    virtual void onEnterImplementation(const hkbContext& context, hkbStateMachine& sm);
    virtual void onUpdateImplementation(const hkbContext& context, float timestep, hkbStateMachine& sm);
    virtual void onExitImplementation(const hkbContext& context, hkbStateMachine& sm);
};
// havok/source/behavior/behavior/event/hkbevent.h:122  (size 0x10)
class hkbEventProperty : public hkbEventBase
{
public:
};
// Havok/behavior/behavior/condition/hkbcondition.h:21  (size 0x10)
class hkbCondition : public hkReferencedObject
{
public:
};
// havok/source/behavior/behavior/context/hkbcontext.h:45  (size 0x60)
class hkbContext
{
public:
    hkbBehaviorGraph* getRootBehavior() const;
    hkbBehaviorGraph* getBehavior() const;
    hkbEventQueue* getEventQueue() const;
    hkbCharacter* m_character;   // 0x0
    hkbBehaviorGraph* m_rootBehavior;   // 0x8
    hkbBehaviorGraph* m_behavior;   // 0x10
    const hkPointerMap<hkbNode const *,int,hkContainerHeapAllocator>* m_nodeToIndexMap;   // 0x18
    hkbEventQueue* m_eventQueue;   // 0x20
    hkbSharedEventQueue* m_sharedEventQueue;   // 0x28
    hkbGeneratorOutputListener* m_generatorOutputListener;   // 0x30
    hkbSyncVariableSetup* m_syncVariableSetup;   // 0x38
    hkBool m_eventTriggeredTransition;   // 0x40
    hkPointerMap<short,hkbNodeInternalStateInfo const *,hkContainerHeapAllocator>* m_nodeIdToInternalState;   // 0x48
    hkRefPtr<hkbPhysicsInterface> m_physicsInterface;   // 0x50
    hkbAttachmentManager* m_attachmentManager;   // 0x58
};
// havok/source/behavior/behavior/character/hkbcharacter.h:37  (size 0xd8)
class hkbCharacter : public hkReferencedObject
{
public:
    hkbBehaviorGraph* getBehavior() const;
    hkbEventQueue* getEventQueue() const;
    hkArray<hkbCharacter *,hkContainerHeapAllocator> m_nearbyCharacters;   // 0x10
    unsigned __int64 m_userData;   // 0x20
    short m_currentLod;   // 0x28
    short m_numTracksInLod;   // 0x2a
    hkbGeneratorOutput* m_generatorOutput;   // 0x30
    hkStringPtr m_name;   // 0x38
    hkRefPtr<hkbRagdollDriver> m_ragdollDriver;   // 0x40
    hkRefPtr<hkbRagdollInterface> m_ragdollInterface;   // 0x48
    hkRefPtr<hkbCharacterControllerDriver> m_characterControllerDriver;   // 0x50
    hkRefPtr<hkbFootIkDriver> m_footIkDriver;   // 0x58
    hkRefPtr<hkbHandIkDriver> m_handIkDriver;   // 0x60
    hkRefPtr<hkbDockingDriver> m_dockingDriver;   // 0x68
    hkRefPtr<hkReferencedObject> m_aiControlDriver;   // 0x70
    hkRefPtr<hkbCharacterSetup> m_setup;   // 0x78
    hkRefPtr<hkbBehaviorGraph> m_behaviorGraph;   // 0x80
    hkRefPtr<hkbProjectData> m_projectData;   // 0x88
    hkRefPtr<hkbAnimationBindingSet> m_animationBindingSet;   // 0x90
    hkbSpatialQueryInterface* m_spatialQueryInterface;   // 0x98
    hkbWorld* m_world;   // 0xa0
    hkArray<hkaBoneAttachment *,hkContainerHeapAllocator> m_boneAttachments;   // 0xa8
    hkbEventQueue* m_eventQueue;   // 0xb8
    void* m_characterLuaState;   // 0xc0
    hkbProjectAssetManager* m_assetManager;   // 0xc8
    int m_capabilities;   // 0xd0
    int m_effectiveCapabilities;   // 0xd4
};
// Havok/common/base/container/queue/hkqueue.h:20  (size 0x18)
template<> class hkQueue<hkbEvent>
{
public:
    void setCapacity(int n);   // callee 0x14164a9d0
    void enqueue(const hkbEvent& element);
    inline void increaseCapacity()   // SDK hkQueue.inl:137-148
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
    hkbEvent* m_data;   // 0x0
    int m_capacity;   // 0x8
    int m_head;   // 0xc
    int m_tail;   // 0x10
    int m_elementsInUse;   // 0x14
};
// Havok/behavior/behavior/event/hkbeventqueue.h:25  (size 0x18)
class hkbEventQueue
{
public:
    void enqueueWithInternalId(hkbEvent event, const hkbSymbolIdMap* eventIdMap);
    void enqueueWithInternalId(const hkbEventProperty& ep, hkbNode* sender, const hkbSymbolIdMap* eventIdMap);
    hkQueue<hkbEvent> m_queue;   // 0x0
};
// winnt.h:17231  (size 0x28)
struct _RTL_CRITICAL_SECTION
{
    _RTL_CRITICAL_SECTION_DEBUG* DebugInfo;   // 0x0
    long LockCount;   // 0x8
    long RecursionCount;   // 0xc
    void* OwningThread;   // 0x10
    void* LockSemaphore;   // 0x18
    unsigned __int64 SpinCount;   // 0x20
};
// havok/source/common/base/thread/criticalsection/hkcriticalsection.h:56  (size 0x28)
class hkCriticalSection
{
public:
    _RTL_CRITICAL_SECTION m_section;   // 0x0
};
// Havok/behavior/behavior/event/hkbsharedeventqueue.h:21  (size 0x38)
class hkbSharedEventQueue
{
public:
    struct QueueEntry;
    hkArray<hkbSharedEventQueue::QueueEntry,hkContainerHeapAllocator> m_queue;   // 0x0
    hkCriticalSection m_criticalSection;   // 0x10
};
// Havok/behavior/behavior/generator/hkbgeneratoroutputlistener.h:21  (size 0x10)
class hkbGeneratorOutputListener : public hkReferencedObject
{
public:
};
// Havok/behavior/behavior/variables/hkbvariablebindingsetutils.h:23  (size 0x50)
struct hkbSyncVariableSetup
{
    hkbVariableValueSet* m_variableValues;   // 0x0
    hkbVariableValueSet* m_characterPropertyValues;   // 0x8
    const int* m_variableIdMap;   // 0x10
    const int* m_characterPropertyIdMap;   // 0x18
    hkbVariableInfo* m_variableInfos;   // 0x20
    hkbVariableInfo* m_characterPropertyInfos;   // 0x28
    hkbVariableBounds* m_variableBounds;   // 0x30
    int m_numVariableInfos;   // 0x38
    int m_numCharacterPropertyInfos;   // 0x3c
    int m_numMinMaxVariableValues;   // 0x40
    bool m_hasEnableChanged;   // 0x44
    unsigned char pad_0045[0xb];
};
// Havok/animation/animation/ik/footplacement/hkafootplacementiksolver.h:20  (size 0x8)
class hkaRaycastInterface
{
public:
    virtual ~hkaRaycastInterface();   // the vptr at 0 (declared only)
};
// havok/source/behavior/utilities/physics/interface/hkbspatialqueryinterface.h:29  (size 0x8)
class hkbSpatialQueryInterface : public hkaRaycastInterface
{
public:
};
// havok/source/behavior/utilities/physics/interface/hkbphysicsinterface.h:24  (size 0x18)
class hkbPhysicsInterface : public hkReferencedObject, public hkbSpatialQueryInterface
{
public:
};
// Havok/behavior/behavior/attachment/hkbattachmentmanager.h:25  (size 0x20)
class hkbAttachmentManager
{
public:
    hkArray<hkbAttachmentInstance *,hkContainerHeapAllocator> m_attachments;   // 0x0
    hkRefPtr<hkbPhysicsInterface> m_physicsInterface;   // 0x10
    hkCriticalSection* m_criticalSection;   // 0x18
};
// Havok/common/base/algorithm/pseudorandom/hkpseudorandomgenerator.h:15  (size 0x8)
class hkPseudoRandomGenerator
{
public:
    unsigned int m_seed;   // 0x0
    unsigned int m_current;   // 0x4
};
// havok/source/behavior/behavior/behaviorgraph/hkbbehaviorgraphdata.h:25  (size 0x70)
class hkbBehaviorGraphData : public hkReferencedObject
{
public:
    hkArray<float,hkContainerHeapAllocator> m_attributeDefaults;   // 0x10
    hkArray<hkbVariableInfo,hkContainerHeapAllocator> m_variableInfos;   // 0x20
    hkArray<hkbVariableInfo,hkContainerHeapAllocator> m_characterPropertyInfos;   // 0x30
    hkArray<hkbEventInfo,hkContainerHeapAllocator> m_eventInfos;   // 0x40
    hkArray<hkbVariableBounds,hkContainerHeapAllocator> m_variableBounds;   // 0x50
    hkbVariableValueSet* m_variableInitialValues;   // 0x60
    hkRefPtr<hkbBehaviorGraphStringData> m_stringData;   // 0x68
};
// havok/source/behavior/behavior/linker/hkbsymbolidmap.h:18  (size 0x30)
class hkbSymbolIdMap : public hkReferencedObject
{
public:
    virtual int getExternal(int id) const;
    hkArray<int,hkContainerHeapAllocator> m_internalToExternalMap;   // 0x10
    hkPointerMap<int,int,hkContainerHeapAllocator> m_externalToInternalMap;   // 0x20
};
// havok/source/behavior/behavior/variables/hkbvariablevalueset.h:17  (size 0x40)
class hkbVariableValueSet : public hkReferencedObject
{
public:
    hkArray<hkbVariableValue,hkContainerHeapAllocator> m_wordVariableValues;   // 0x10
    hkArray<hkVector4f,hkContainerHeapAllocator> m_quadVariableValues;   // 0x20
    hkArray<hkRefVariant,hkContainerHeapAllocator> m_variantVariableValues;   // 0x30
};
// Havok/behavior/behavior/multithreaded/cpu/hkbcpuutils.h:22  (size 0x10)
struct hkbNodePartitionInfo
{
    int m_cpuOutputIndex;   // 0x0
    int m_numNodesInPartition;   // 0x4
    int m_numGeneratorsInPartition;   // 0x8
    hkBool m_runOnSpu;   // 0xc
    hkBool m_requiresOwnOutput;   // 0xd
};
// havok/source/common/base/thread/jobqueue/hkjobqueue.h:60  (size 0x10)
struct hkJob
{
    unsigned char m_jobSubType;   // 0x0
    hkEnum<hkJobType,unsigned char> m_jobType;   // 0x1
    hkEnum<hkJobSpuType,unsigned char> m_jobSpuType;   // 0x2
    unsigned short m_size;   // 0x4
    short m_threadAffinity;   // 0x6
    unsigned char pad_0008[0x8];
};
// Havok/behavior/behavior/multithreaded/hkbbehaviorjob.h:25  (size 0x20)
class hkbBehaviorJob : public hkJob
{
public:
    hkbBehaviorGraph::GenerateWorkingData* m_behaviorGenerateData;   // 0x10
    unsigned char pad_0018[0x8];
};
// havok/source/behavior/behavior/generator/hkbgeneratoroutput.h:18  (size 0x10)
class hkbGeneratorOutput
{
public:
    struct Tracks;
    hkbGeneratorOutput::Tracks* m_tracks;   // 0x0
    bool m_deleteTracks;   // 0x8
};
// Havok/behavior/behavior/multithreaded/hkbbehaviorjob.h:127  (size 0x80)
class hkbGenerateNodesJob : public hkbBehaviorJob
{
public:
    struct CharacterInfo;
    struct VariableAndAttributeSetup;
    hkbGenerateNodesJob::CharacterInfo* m_characterInfo;   // 0x20
    hkbGenerateNodesJobNodeSetup* m_nodeSetups;   // 0x28
    hkbGeneratorOutput::Tracks* m_tracksTemplate;   // 0x30
    hkbGenerateNodesJob::VariableAndAttributeSetup* m_variableAndAttributeSetups;   // 0x38
    hkVector4f* m_intermediateOutputTracksBufferCpu;   // 0x40
    short* m_intermediateOutputSizesSpu;   // 0x48
    unsigned int* m_intermediateOutputTracksBufferOffsetCpu;   // 0x50
    int* m_childrenIndices;   // 0x58
    float* m_attributes;   // 0x60
    unsigned int m_intermediateOutputTotalTracksBufferSizeSpu;   // 0x68
    unsigned int m_numIntermediateOutputsCpu;   // 0x6c
    unsigned short m_tracksTemplateSizeBytes;   // 0x70
    short m_childrenIndicesSizeBytes;   // 0x72
    short m_numVariableAndAttributeSetups;   // 0x74
    unsigned short m_numAttributes;   // 0x76
    unsigned char m_numNodes;   // 0x78
    unsigned char m_numIntermediateOutputsSpu;   // 0x79
    char m_nodeSetupIndexOfRootNode;   // 0x7a
};

// Inline helpers ported literally from Project Anarchy 2013 (ext\projectanarchy_2013, approved; cited like the SDK).
// Every one is HK_FORCE_INLINE there (HK_FORCE_INLINE = __forceinline); paths under Source/Behavior/Behavior/:
//   hkbEventBase::hkbEventBase(Id, hkbEventPayload*)        Event/hkbEvent.inl:25-29
//   hkbEventBase::hkbEventBase(const hkbEventBase&)         Event/hkbEvent.inl:31-35
//   hkbEvent::hkbEvent(Id, hkbEventPayload*, hkbNode*)      Event/hkbEvent.inl:87-91
//   hkbEvent::hkbEvent(const hkbEvent&)                     Event/hkbEvent.inl:93-97
//   hkbCharacter::getBehavior                               Character/hkbCharacter.inl:87-90
//   hkbCharacter::getEventQueue                             Character/hkbCharacter.inl:112-115
//   hkbContext::getRootBehavior / getBehavior / getEventQueue   Context/hkbContext.inl:19-22, 24-27, 34-44
//   hkbBehaviorGraph::getEventIdMap                         BehaviorGraph/hkbBehaviorGraph.inl:123-126
//   hkbEventQueue::enqueueWithInternalId (both overloads)   Event/hkbEventQueue.inl:28-44, 46-50 (asserts dropped: release)
// hkQueue<T>::enqueue (plain inline): 2014 SDK Common/Base/Container/Queue/hkQueue.inl:151-168;
// hkQueue<T>::increaseCapacity: hkQueue.inl:136-148 (already in the layout above).
__forceinline hkbEventBase::hkbEventBase(int id, hkbEventPayload* payload)
:	m_id(id),
	m_payload(payload)
{
}
__forceinline hkbEventBase::hkbEventBase(const hkbEventBase& e)
:	m_id(e.m_id),
	m_payload(e.m_payload)
{
}
__forceinline hkbEvent::hkbEvent(int id, hkbEventPayload* payload, hkbNode* sender)
:	hkbEventBase(id, payload),
	m_sender(sender)
{
}
__forceinline hkbEvent::hkbEvent(const hkbEvent& e)
:	hkbEventBase(e),
	m_sender(e.m_sender)
{
}
__forceinline hkbBehaviorGraph* hkbCharacter::getBehavior() const
{
	return m_behaviorGraph;
}
__forceinline hkbEventQueue* hkbCharacter::getEventQueue() const
{
	return m_eventQueue;
}
__forceinline hkbBehaviorGraph* hkbContext::getRootBehavior() const
{
	return m_rootBehavior != 0 ? m_rootBehavior : m_character->getBehavior();
}
__forceinline hkbBehaviorGraph* hkbContext::getBehavior() const
{
	return m_behavior;
}
__forceinline hkbEventQueue* hkbContext::getEventQueue() const
{
	if (m_eventQueue != 0)
	{
		return m_eventQueue;
	}
	else
	{
		return m_character->getEventQueue();
	}
}
__forceinline hkbSymbolIdMap* hkbBehaviorGraph::getEventIdMap() const
{
	return m_eventIdMap;
}
inline void hkQueue<hkbEvent>::enqueue(const hkbEvent& element)
{
	if (m_elementsInUse >= m_capacity)
	{
		increaseCapacity();
	}
	if (m_tail == m_capacity)
	{
		m_tail = 0;
	}
	m_data[m_tail++] = element;
	m_elementsInUse++;
}
__forceinline void hkbEventQueue::enqueueWithInternalId(hkbEvent event, const hkbSymbolIdMap* eventIdMap)
{
	if (eventIdMap != 0)
	{
		int externalEventId = eventIdMap->getExternal(event.m_id);
		event.m_id = externalEventId;
	}
	m_queue.enqueue(event);
}
__forceinline void hkbEventQueue::enqueueWithInternalId(const hkbEventProperty& ep, hkbNode* sender, const hkbSymbolIdMap* eventIdMap)
{
	hkbEvent e(ep.m_id, ep.m_payload, sender);
	enqueueWithInternalId(e, eventIdMap);
}
void hkbStateMachine::StateInfo::onEnter(const hkbContext& context, hkbStateMachine& sm)
{
	if (m_enterNotifyEvents != 0)
	{
		const hkArray<hkbEventProperty,hkContainerHeapAllocator>& events = m_enterNotifyEvents->m_events;
		const int numEvents = events.getSize();
		for (int i = 0; i < numEvents; i++)
		{
			if (events[i].m_id != -1)
			{
				context.getEventQueue()->enqueueWithInternalId(events[i], context.getRootBehavior()->getNodeTemplate(&sm), context.getBehavior()->getEventIdMap());
			}
		}
	}
	for (int i = 0; i < m_listeners.getSize(); i++)
	{
		m_listeners[(int)i]->onEnterImplementation(context, sm);
	}
}
}   // namespace f4m_14189b010

// @f4 0x14189b1b0
namespace f4m_14189b1b0 {
// src: PDB facts (Mathisto, PC_PDB_2019 dev build) via Geiger-1 hklayout


template<class T0> class hkQueue;
struct _RTL_CRITICAL_SECTION;
struct _RTL_CRITICAL_SECTION_DEBUG;
class hkClass;
class hkCriticalSection;
struct hkJob;
class hkPseudoRandomGenerator;
class hkaBoneAttachment;
class hkaRaycastInterface;
class hkbAnimationBindingSet;
struct hkbAttachmentInstance;
class hkbAttachmentManager;
class hkbBehaviorGraph;
class hkbBehaviorGraphData;
class hkbBehaviorGraphStringData;
class hkbBehaviorJob;
class hkbBindable;
class hkbBindableCollector;
class hkbCharacter;
class hkbCharacterControllerDriver;
class hkbCharacterSetup;
class hkbCondition;
class hkbContext;
class hkbCustomIdSelector;
class hkbDockingDriver;
class hkbEvent;
class hkbEventBase;
class hkbEventInfo;
class hkbEventPayload;
class hkbEventProperty;
class hkbEventQueue;
class hkbFootIkDriver;
class hkbGenerateNodesJob;
struct hkbGenerateNodesJobNodeSetup;
class hkbGenerator;
class hkbGeneratorOutput;
class hkbGeneratorOutputListener;
class hkbGeneratorPartitionInfo;
class hkbGeneratorSyncInfo;
class hkbHandIkDriver;
class hkbNode;
struct hkbNodeChildInfo;
struct hkbNodeInfo;
class hkbNodeInternalStateInfo;
struct hkbNodePartitionInfo;
class hkbPhysicsInterface;
class hkbProjectAssetManager;
class hkbProjectData;
class hkbRagdollDriver;
class hkbRagdollInterface;
class hkbReferencedGeneratorSyncInfo;
class hkbSharedEventQueue;
class hkbSpatialQueryInterface;
class hkbStateListener;
class hkbStateMachine;
class hkbSymbolIdMap;
struct hkbSyncVariableSetup;
class hkbTransitionEffect;
class hkbVariableBindingSet;
struct hkbVariableBounds;
class hkbVariableInfo;
class hkbVariableValue;
class hkbVariableValueSet;
class hkbWorld;
enum hkJobSpuType {};   // enumerators are not in the PDB facts
enum hkJobType {};   // enumerators are not in the PDB facts
enum hkbNodeType {};   // enumerators are not in the PDB facts
// havok/source/behavior/behavior/node/hkbbindable.h:30  (size 0x30)
class hkbBindable : public hkReferencedObject
{
public:
    // virtual functions in vftable order (the overrides and new slots of this class)
    virtual ~hkbBindable();   // slot 0 (+0x0)
    virtual void collectBindables(hkbBindableCollector & collector);   // slot 4 (+0x20)
    virtual unsigned int copyVariablesToMembers(hkbSyncVariableSetup & syncVariableSetup, hkbBehaviorGraph & rootBehavior, bool reverse);   // slot 5 (+0x28)
    virtual void copyVariableToEnable(hkbSyncVariableSetup & syncVariableSetup, hkbBehaviorGraph & rootBehavior);   // slot 6 (+0x30)
    hkRefPtr<hkbVariableBindingSet> m_variableBindingSet;   // 0x10
    hkArray<hkbBindable *,hkContainerHeapAllocator> m_cachedBindables;   // 0x18
    hkBool m_areBindablesCached;   // 0x28
    hkBool m_hasEnableChanged;   // 0x29
};
// havok/source/behavior/behavior/event/hkbevent.h:22  (size 0x10)
class hkbEventBase
{
public:
    hkbEventBase(int id, hkbEventPayload* payload);
    hkbEventBase(const hkbEventBase& e);
    int m_id;   // 0x0
    hkbEventPayload* m_payload;   // 0x8
};
// havok/source/behavior/behavior/event/hkbevent.h:82  (size 0x18)
class hkbEvent : public hkbEventBase
{
public:
    hkbEvent(int id, hkbEventPayload* payload, hkbNode* sender);
    hkbEvent(const hkbEvent& e);
    hkbNode* m_sender;   // 0x10
};
// havok/source/behavior/behavior/generator/hkbgeneratorpartitioninfo.h:16  (size 0x28)
class hkbGeneratorPartitionInfo
{
public:
    unsigned int m_boneMask[8];   // 0x0
    unsigned int m_partitionMask[1];   // 0x20
    short m_numBones;   // 0x24
    short m_numMaxPartitions;   // 0x26
};
// havok/source/behavior/behavior/node/hkbnode.h:191  (size 0x50)
class hkbNode : public hkbBindable
{
public:
    enum CloneState {};   // enumerators are not in the PDB facts
    // virtual list not emitted: hkbNode adds slots 7 to 22, with handleEvent in slot 9 (+0x48)
    unsigned __int64 m_userData;   // 0x30
    hkStringPtr m_name;   // 0x38
    unsigned short m_id;   // 0x40
    hkEnum<hkbNode::CloneState,signed char> m_cloneState;   // 0x42
    hkEnum<hkbNodeType,unsigned char> m_type;   // 0x43
    hkbNodeInfo* m_nodeInfo;   // 0x48
};
// havok/source/behavior/behavior/generator/hkbgenerator.h:25  (size 0x88)
class hkbGenerator : public hkbNode
{
public:
    // virtual list not emitted: base hkbNode has none here either
    hkbGeneratorPartitionInfo m_partitionInfo;   // 0x50
    hkbGeneratorSyncInfo* m_syncInfo;   // 0x78
    char m_pad[4];   // 0x80
};
// Havok/behavior/behavior/statemachine/hkbstatemachine.h:44  (size 0x148)
class hkbStateMachine : public hkbGenerator
{
public:
    struct ActiveTransitionInfo;
    struct DelayedTransitionInfo;
    class EventPropertyArray;
    struct ProspectiveTransitionInfo;
    class StateInfo;
    struct TimeInterval;
    class TransitionInfo;
    class TransitionInfoArray;
    struct TransitionInfoReference;
    enum StartStateMode {};   // enumerators are not in the PDB facts
    enum StateMachineSelfTransitionMode {};   // enumerators are not in the PDB facts
    // Havok/behavior/behavior/statemachine/hkbstatemachine.h:485  (size 0x78)
    class StateInfo : public hkbBindable
    {
    public:
        // virtual functions in vftable order (the overrides and new slots of this class)
        virtual ~StateInfo();   // slot 0 (+0x0)
        void onExit(hkbContext const & context, hkbStateMachine & sm);   // the target
        hkArray<hkbStateListener *,hkContainerHeapAllocator> m_listeners;   // 0x30
        hkRefPtr<hkbStateMachine::EventPropertyArray> m_enterNotifyEvents;   // 0x40
        hkRefPtr<hkbStateMachine::EventPropertyArray> m_exitNotifyEvents;   // 0x48
        hkRefPtr<hkbStateMachine::TransitionInfoArray> m_transitions;   // 0x50
        hkRefPtr<hkbGenerator> m_generator;   // 0x58
        hkStringPtr m_name;   // 0x60
        int m_stateId;   // 0x68
        float m_probability;   // 0x6c
        hkBool m_enable;   // 0x70
        hkBool m_hasEventlessTransitions;   // 0x71
    };
    // Havok/behavior/behavior/statemachine/hkbstatemachine.h:435  (size 0x28)
    class TransitionInfoArray : public hkReferencedObject
    {
    public:
        // virtual functions in vftable order (the overrides and new slots of this class)
        virtual ~TransitionInfoArray();   // slot 0 (+0x0)
        hkArray<hkbStateMachine::TransitionInfo,hkContainerHeapAllocator> m_transitions;   // 0x10
        hkBool m_hasEventlessTransitions;   // 0x20
        hkBool m_hasTimeBoundedTransitions;   // 0x21
    };
    // Havok/behavior/behavior/statemachine/hkbstatemachine.h:150  (size 0x10)
    struct TimeInterval
    {
        int m_enterEventId;   // 0x0
        int m_exitEventId;   // 0x4
        float m_enterTime;   // 0x8
        float m_exitTime;   // 0xc
    };
    // Havok/behavior/behavior/statemachine/hkbstatemachine.h:173  (size 0x48)
    class TransitionInfo
    {
    public:
        enum TransitionFlags {};   // enumerators are not in the PDB facts
        hkbStateMachine::TimeInterval m_triggerInterval;   // 0x0
        hkbStateMachine::TimeInterval m_initiateInterval;   // 0x10
        hkbTransitionEffect* m_transition;   // 0x20
        hkbCondition* m_condition;   // 0x28
        int m_eventId;   // 0x30
        int m_toStateId;   // 0x34
        int m_fromNestedStateId;   // 0x38
        int m_toNestedStateId;   // 0x3c
        short m_priority;   // 0x40
        hkFlags<hkbStateMachine::TransitionInfo::TransitionFlags,short> m_flags;   // 0x42
    };
    // Havok/behavior/behavior/statemachine/hkbstatemachine.h:325  (size 0x6)
    struct TransitionInfoReference
    {
        short m_fromStateIndex;   // 0x0
        short m_transitionIndex;   // 0x2
        short m_stateMachineId;   // 0x4
    };
    // Havok/behavior/behavior/statemachine/hkbstatemachine.h:368  (size 0x28)
    struct ActiveTransitionInfo
    {
        hkbTransitionEffect* m_transitionEffect;   // 0x0
        hkbNodeInternalStateInfo* m_transitionEffectInternalStateInfo;   // 0x8
        hkbStateMachine::TransitionInfoReference m_transitionInfoReference;   // 0x10
        hkbStateMachine::TransitionInfoReference m_transitionInfoReferenceForTE;   // 0x16
        int m_fromStateId;   // 0x1c
        int m_toStateId;   // 0x20
        hkBool m_isReturnToPreviousState;   // 0x24
    };
    // Havok/behavior/behavior/statemachine/hkbstatemachine.h:409  (size 0x10)
    struct ProspectiveTransitionInfo
    {
        hkbStateMachine::TransitionInfoReference m_transitionInfoReference;   // 0x0
        hkbStateMachine::TransitionInfoReference m_transitionInfoReferenceForTE;   // 0x6
        int m_toStateId;   // 0xc
    };
    // Havok/behavior/behavior/statemachine/hkbstatemachine.h:1087  (size 0x18)
    struct DelayedTransitionInfo
    {
        hkbStateMachine::ProspectiveTransitionInfo m_delayedTransition;   // 0x0
        float m_timeDelayed;   // 0x10
        hkBool m_isDelayedTransitionReturnToPreviousState;   // 0x14
        hkBool m_wasInAbutRangeLastFrame;   // 0x15
    };
    // Havok/behavior/behavior/statemachine/hkbstatemachine.h:466  (size 0x20)
    class EventPropertyArray : public hkReferencedObject
    {
    public:
        // virtual functions in vftable order (the overrides and new slots of this class)
        virtual ~EventPropertyArray();   // slot 0 (+0x0)
        hkArray<hkbEventProperty,hkContainerHeapAllocator> m_events;   // 0x10
    };
    // virtual list not emitted: bases hkbGenerator and hkbNode have none here either
    hkbEvent m_eventToSendWhenStateOrTransitionChanges;   // 0x88
    hkRefPtr<hkbCustomIdSelector> m_startStateIdSelector;   // 0xa0
    int m_startStateId;   // 0xa8
    int m_returnToPreviousStateEventId;   // 0xac
    int m_randomTransitionEventId;   // 0xb0
    int m_transitionToNextHigherStateEventId;   // 0xb4
    int m_transitionToNextLowerStateEventId;   // 0xb8
    int m_syncVariableIndex;   // 0xbc
    int m_currentStateId;   // 0xc0
    hkBool m_wrapAroundStateId;   // 0xc4
    char m_maxSimultaneousTransitions;   // 0xc5
    hkEnum<hkbStateMachine::StartStateMode,signed char> m_startStateMode;   // 0xc6
    hkEnum<hkbStateMachine::StateMachineSelfTransitionMode,signed char> m_selfTransitionMode;   // 0xc7
    hkBool m_isActive;   // 0xc8
    hkArray<hkbStateMachine::StateInfo *,hkContainerHeapAllocator> m_states;   // 0xd0
    hkbStateMachine::TransitionInfoArray* m_wildcardTransitions;   // 0xe0
    hkPointerMap<int,int,hkContainerHeapAllocator>* m_stateIdToIndexMap;   // 0xe8
    hkArray<hkbStateMachine::ActiveTransitionInfo,hkContainerHeapAllocator> m_activeTransitions;   // 0xf0
    hkArray<unsigned char,hkContainerHeapAllocator> m_transitionFlags;   // 0x100
    hkArray<unsigned char,hkContainerHeapAllocator> m_wildcardTransitionFlags;   // 0x110
    hkArray<hkbStateMachine::DelayedTransitionInfo,hkContainerHeapAllocator> m_delayedTransitions;   // 0x120
    float m_timeInState;   // 0x130
    float m_lastLocalTime;   // 0x134
    int m_previousStateId;   // 0x138
    int m_nextStartStateIndexOverride;   // 0x13c
    hkBool m_stateOrTransitionChanged;   // 0x140
    hkBool m_echoNextUpdate;   // 0x141
    hkBool m_hasEventlessWildcardTransitions;   // 0x142
    unsigned short m_sCurrentStateIndexAndEntered;   // 0x144
};
// havok/source/behavior/behavior/variables/hkbvariablebindingset.h:25  (size 0x28)
class hkbVariableBindingSet : public hkReferencedObject
{
public:
    struct Binding;
    // havok/source/behavior/behavior/variables/hkbvariablebindingset.h:55  (size 0x28)
    struct Binding
    {
        enum BindingType {};   // enumerators are not in the PDB facts
        enum InternalBindingFlags {};   // enumerators are not in the PDB facts
        hkStringPtr m_memberPath;   // 0x0
        const hkClass* m_memberClass;   // 0x8
        int m_offsetInObjectPlusOne;   // 0x10
        int m_offsetInArrayPlusOne;   // 0x14
        int m_rootVariableIndex;   // 0x18
        int m_variableIndex;   // 0x1c
        char m_bitIndex;   // 0x20
        hkEnum<hkbVariableBindingSet::Binding::BindingType,signed char> m_bindingType;   // 0x21
        hkEnum<hkClassMember::Type,unsigned char> m_memberType;   // 0x22
        char m_variableType;   // 0x23
        hkFlags<hkbVariableBindingSet::Binding::InternalBindingFlags,signed char> m_flags;   // 0x24
    };
    // virtual functions in vftable order (the overrides and new slots of this class)
    virtual ~hkbVariableBindingSet();   // slot 0 (+0x0)
    hkArray<hkbVariableBindingSet::Binding,hkContainerHeapAllocator> m_bindings;   // 0x10
    int m_indexOfBindingToEnable;   // 0x20
    hkBool m_hasOutputBinding;   // 0x24
    hkBool m_initializedOffsets;   // 0x25
};
// havok/source/behavior/behavior/node/hkbnodeinfo.h:52  (size 0x40)
struct hkbNodeInfo
{
    enum Flags {};   // enumerators are not in the PDB facts
    hkbNode* m_nodeTemplate;   // 0x0
    hkbNode* m_nodeClone;   // 0x8
    hkbBehaviorGraph* m_behavior;   // 0x10
    hkbNode* m_rootwardmostParentClone;   // 0x18
    hkbNode* m_parentClone;   // 0x20
    hkArray<hkbNodeChildInfo,hkContainerHeapAllocator> m_activeChildren;   // 0x28
    short m_index;   // 0x38
    unsigned char m_numParents;   // 0x3a
    unsigned char m_countParents;   // 0x3b
    hkFlags<hkbNodeInfo::Flags,signed char> m_flags;   // 0x3c
};
// havok/source/behavior/behavior/behaviorgraph/hkbbehaviorgraph.h:40  (size 0x1b0)
class hkbBehaviorGraph : public hkbGenerator
{
public:
    class GenerateWorkingData;
    class GlobalTransitionData;
    struct StateMachineInfo;
    enum VariableMode {};   // enumerators are not in the PDB facts
    // havok/source/behavior/behavior/behaviorgraph/hkbbehaviorgraph.h:244  (size 0x60)
    class GlobalTransitionData : public hkReferencedObject
    {
    public:
        hkArray<hkbBehaviorGraph::StateMachineInfo,hkContainerHeapAllocator> m_stateMachineInfos;   // 0x10
        hkArray<int,hkContainerHeapAllocator> m_eventlessGlobalTransitionStateMachineIndices;   // 0x20
        hkPointerMap<hkbStateMachine *,int,hkContainerHeapAllocator> m_stateMachineTemplateToIndexMap;   // 0x30
        hkPointerMap<int,hkArray<int,hkContainerHeapAllocator> *,hkContainerHeapAllocator> m_eventToStateMachineInfoIndices;   // 0x40
        hkPointerMap<unsigned short,hkbStateMachine *,hkContainerHeapAllocator> m_idToStateMachineTemplateMap;   // 0x50
    };
    // virtual list not emitted: bases hkbGenerator and hkbNode have none here either
    hkbNode * getNodeTemplate(hkbNode const * nodeClone) const;   // callee 0x14173dbe0
    hkbSymbolIdMap* getEventIdMap() const;
    hkEnum<hkbBehaviorGraph::VariableMode,signed char> m_variableMode;   // 0x88
    hkArray<unsigned short,hkContainerHeapAllocator> m_uniqueIdPool;   // 0x90
    hkPointerMap<unsigned short,hkbStateMachine *,hkContainerHeapAllocator>* m_idToStateMachineTemplateMap;   // 0xa0
    hkArray<int,hkContainerHeapAllocator> m_mirroredExternalIdMap;   // 0xa8
    hkPseudoRandomGenerator* m_pseudoRandomGenerator;   // 0xb8
    hkRefPtr<hkbGenerator> m_rootGenerator;   // 0xc0
    hkRefPtr<hkbBehaviorGraphData> m_data;   // 0xc8
    hkRefPtr<hkbBehaviorGraph> m_template;   // 0xd0
    hkbGenerator* m_rootGeneratorClone;   // 0xd8
    hkArray<hkbNodeInfo *,hkContainerHeapAllocator>* m_activeNodes;   // 0xe0
    hkRefPtr<hkbBehaviorGraph::GlobalTransitionData> m_globalTransitionData;   // 0xe8
    hkRefPtr<hkbSymbolIdMap> m_eventIdMap;   // 0xf0
    hkRefPtr<hkbSymbolIdMap> m_attributeIdMap;   // 0xf8
    hkRefPtr<hkbSymbolIdMap> m_variableIdMap;   // 0x100
    hkRefPtr<hkbSymbolIdMap> m_characterPropertyIdMap;   // 0x108
    hkbVariableValueSet* m_variableValueSet;   // 0x110
    hkPointerMap<hkbNode *,hkbNode *,hkContainerHeapAllocator>* m_nodeTemplateToCloneMap;   // 0x118
    hkPointerMap<hkbStateListener *,hkbStateListener *,hkContainerHeapAllocator>* m_stateListenerTemplateToCloneMap;   // 0x120
    hkArray<hkbNode *,hkContainerHeapAllocator> m_recentlyCreatedClones;   // 0x128
    hkbNodePartitionInfo* m_nodePartitionInfo;   // 0x138
    int m_numIntermediateOutputs;   // 0x140
    hkArray<short,hkContainerHeapAllocator> m_intermediateOutputSizes;   // 0x148
    hkArray<hkbGenerateNodesJob *,hkContainerHeapAllocator> m_jobs;   // 0x158
    hkArray<void *,hkContainerHeapAllocator> m_allPartitionMemory;   // 0x168
    hkArray<int,hkContainerHeapAllocator> m_internalToRootVariableIdMap;   // 0x178
    hkArray<int,hkContainerHeapAllocator> m_internalToCharacterCharacterPropertyIdMap;   // 0x188
    hkArray<int,hkContainerHeapAllocator> m_internalToRootAttributeIdMap;   // 0x198
    unsigned short m_nextUniqueId;   // 0x1a8
    hkBool m_isActive;   // 0x1aa
    hkBool m_isLinked;   // 0x1ab
    hkBool m_updateActiveNodes;   // 0x1ac
    hkBool m_updateActiveNodesForEnable;   // 0x1ad
    hkBool m_checkNodeValidity;   // 0x1ae
    hkBool m_stateOrTransitionChanged;   // 0x1af
};
// havok/source/behavior/behavior/node/hkbnodeinfo.h:17  (size 0x18)
struct hkbNodeChildInfo
{
    hkbNode* m_node;   // 0x0
    hkbNode* m_nodeClone;   // 0x8
    hkBool m_ignoreEvents;   // 0x10
    hkBool m_reset;   // 0x11
    hkBool m_syncToParent;   // 0x12
    hkBool m_stopped;   // 0x13
};
// havok/source/behavior/behavior/generator/hkbgeneratorsyncinfo.h:23  (size 0xa8)
class hkbGeneratorSyncInfo
{
public:
    struct ActiveInterval;
    struct SyncPoint;
    // havok/source/behavior/behavior/generator/hkbgeneratorsyncinfo.h:57  (size 0x8)
    struct SyncPoint
    {
        int m_id;   // 0x0
        float m_time;   // 0x4
    };
    // havok/source/behavior/behavior/generator/hkbgeneratorsyncinfo.h:78  (size 0x14)
    struct ActiveInterval
    {
        hkbGeneratorSyncInfo::SyncPoint m_syncPoints[2];   // 0x0
        float m_fraction;   // 0x10
    };
    hkbGeneratorSyncInfo::SyncPoint m_syncPoints[16];   // 0x0
    float m_duration;   // 0x80
    float m_localTime;   // 0x84
    float m_playbackSpeed;   // 0x88
    char m_numSyncPoints;   // 0x8c
    hkBool m_isCyclic;   // 0x8d
    hkBool m_isMirrored;   // 0x8e
    hkBool m_isAdditive;   // 0x8f
    hkbGeneratorSyncInfo::ActiveInterval m_activeInterval;   // 0x90
    float m_nativePlaybackSpeed;   // 0xa4
};
// havok/source/behavior/behavior/event/hkbeventpayload.h:32  (size 0x10)
class hkbEventPayload : public hkReferencedObject
{
public:
    // virtual functions in vftable order (the overrides and new slots of this class)
    virtual ~hkbEventPayload();   // slot 0 (+0x0)
};
// Havok/behavior/behavior/utils/hkbcustomidselector.h:18  (size 0x10)
class hkbCustomIdSelector : public hkReferencedObject
{
public:
    // virtual list not emitted: slot 4 (+0x20) holds __atonexitinit, not a hkbCustomIdSelector member (folded code or pure virtual)
};
// havok/source/behavior/behavior/transitioneffect/hkbtransitioneffect.h:26  (size 0xa8)
class hkbTransitionEffect : public hkbGenerator
{
public:
    enum EventMode {};   // enumerators are not in the PDB facts
    enum SelfTransitionMode {};   // enumerators are not in the PDB facts
    hkEnum<hkbTransitionEffect::SelfTransitionMode,signed char> m_selfTransitionMode;   // 0x88
    hkEnum<hkbTransitionEffect::EventMode,signed char> m_eventMode;   // 0x89
    hkEnum<hkbTransitionEffect::EventMode,signed char> m_defaultEventMode;   // 0x8a
    hkRefPtr<hkReferencedObject> m_patchedBindingInfo;   // 0x90
    hkbGenerator* m_fromGenerator;   // 0x98
    hkbGenerator* m_toGenerator;   // 0xa0
};
// Havok/behavior/behavior/behaviorgraph/hkbbehaviorgraphinternalstate.h:20  (size 0x30)
class hkbNodeInternalStateInfo : public hkReferencedObject
{
public:
    hkRefPtr<hkbReferencedGeneratorSyncInfo> m_syncInfo;   // 0x10
    hkStringPtr m_name;   // 0x18
    hkRefPtr<hkReferencedObject> m_internalState;   // 0x20
    unsigned short m_nodeId;   // 0x28
    hkBool m_hasActivateBeenCalled;   // 0x2a
    hkBool m_isModifierEnabled;   // 0x2b
};
// Havok/behavior/behavior/statemachine/hkbstatelistener.h:25  (size 0x10)
class hkbStateListener : public hkReferencedObject
{
public:
    virtual void onEnterImplementation(const hkbContext& context, hkbStateMachine& sm);
    virtual void onUpdateImplementation(const hkbContext& context, float timestep, hkbStateMachine& sm);
    virtual void onExitImplementation(const hkbContext& context, hkbStateMachine& sm);
};
// havok/source/behavior/behavior/event/hkbevent.h:122  (size 0x10)
class hkbEventProperty : public hkbEventBase
{
public:
};
// Havok/behavior/behavior/condition/hkbcondition.h:21  (size 0x10)
class hkbCondition : public hkReferencedObject
{
public:
};
// havok/source/behavior/behavior/context/hkbcontext.h:45  (size 0x60)
class hkbContext
{
public:
    hkbBehaviorGraph* getRootBehavior() const;
    hkbBehaviorGraph* getBehavior() const;
    hkbEventQueue* getEventQueue() const;
    hkbCharacter* m_character;   // 0x0
    hkbBehaviorGraph* m_rootBehavior;   // 0x8
    hkbBehaviorGraph* m_behavior;   // 0x10
    const hkPointerMap<hkbNode const *,int,hkContainerHeapAllocator>* m_nodeToIndexMap;   // 0x18
    hkbEventQueue* m_eventQueue;   // 0x20
    hkbSharedEventQueue* m_sharedEventQueue;   // 0x28
    hkbGeneratorOutputListener* m_generatorOutputListener;   // 0x30
    hkbSyncVariableSetup* m_syncVariableSetup;   // 0x38
    hkBool m_eventTriggeredTransition;   // 0x40
    hkPointerMap<short,hkbNodeInternalStateInfo const *,hkContainerHeapAllocator>* m_nodeIdToInternalState;   // 0x48
    hkRefPtr<hkbPhysicsInterface> m_physicsInterface;   // 0x50
    hkbAttachmentManager* m_attachmentManager;   // 0x58
};
// havok/source/behavior/behavior/character/hkbcharacter.h:37  (size 0xd8)
class hkbCharacter : public hkReferencedObject
{
public:
    hkbBehaviorGraph* getBehavior() const;
    hkbEventQueue* getEventQueue() const;
    hkArray<hkbCharacter *,hkContainerHeapAllocator> m_nearbyCharacters;   // 0x10
    unsigned __int64 m_userData;   // 0x20
    short m_currentLod;   // 0x28
    short m_numTracksInLod;   // 0x2a
    hkbGeneratorOutput* m_generatorOutput;   // 0x30
    hkStringPtr m_name;   // 0x38
    hkRefPtr<hkbRagdollDriver> m_ragdollDriver;   // 0x40
    hkRefPtr<hkbRagdollInterface> m_ragdollInterface;   // 0x48
    hkRefPtr<hkbCharacterControllerDriver> m_characterControllerDriver;   // 0x50
    hkRefPtr<hkbFootIkDriver> m_footIkDriver;   // 0x58
    hkRefPtr<hkbHandIkDriver> m_handIkDriver;   // 0x60
    hkRefPtr<hkbDockingDriver> m_dockingDriver;   // 0x68
    hkRefPtr<hkReferencedObject> m_aiControlDriver;   // 0x70
    hkRefPtr<hkbCharacterSetup> m_setup;   // 0x78
    hkRefPtr<hkbBehaviorGraph> m_behaviorGraph;   // 0x80
    hkRefPtr<hkbProjectData> m_projectData;   // 0x88
    hkRefPtr<hkbAnimationBindingSet> m_animationBindingSet;   // 0x90
    hkbSpatialQueryInterface* m_spatialQueryInterface;   // 0x98
    hkbWorld* m_world;   // 0xa0
    hkArray<hkaBoneAttachment *,hkContainerHeapAllocator> m_boneAttachments;   // 0xa8
    hkbEventQueue* m_eventQueue;   // 0xb8
    void* m_characterLuaState;   // 0xc0
    hkbProjectAssetManager* m_assetManager;   // 0xc8
    int m_capabilities;   // 0xd0
    int m_effectiveCapabilities;   // 0xd4
};
// Havok/common/base/container/queue/hkqueue.h:20  (size 0x18)
template<> class hkQueue<hkbEvent>
{
public:
    void setCapacity(int n);   // callee 0x14164a9d0
    void enqueue(const hkbEvent& element);
    inline void increaseCapacity()   // SDK hkQueue.inl:137-148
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
    hkbEvent* m_data;   // 0x0
    int m_capacity;   // 0x8
    int m_head;   // 0xc
    int m_tail;   // 0x10
    int m_elementsInUse;   // 0x14
};
// Havok/behavior/behavior/event/hkbeventqueue.h:25  (size 0x18)
class hkbEventQueue
{
public:
    void enqueueWithInternalId(hkbEvent event, const hkbSymbolIdMap* eventIdMap);
    void enqueueWithInternalId(const hkbEventProperty& ep, hkbNode* sender, const hkbSymbolIdMap* eventIdMap);
    hkQueue<hkbEvent> m_queue;   // 0x0
};
// winnt.h:17231  (size 0x28)
struct _RTL_CRITICAL_SECTION
{
    _RTL_CRITICAL_SECTION_DEBUG* DebugInfo;   // 0x0
    long LockCount;   // 0x8
    long RecursionCount;   // 0xc
    void* OwningThread;   // 0x10
    void* LockSemaphore;   // 0x18
    unsigned __int64 SpinCount;   // 0x20
};
// havok/source/common/base/thread/criticalsection/hkcriticalsection.h:56  (size 0x28)
class hkCriticalSection
{
public:
    _RTL_CRITICAL_SECTION m_section;   // 0x0
};
// Havok/behavior/behavior/event/hkbsharedeventqueue.h:21  (size 0x38)
class hkbSharedEventQueue
{
public:
    struct QueueEntry;
    hkArray<hkbSharedEventQueue::QueueEntry,hkContainerHeapAllocator> m_queue;   // 0x0
    hkCriticalSection m_criticalSection;   // 0x10
};
// Havok/behavior/behavior/generator/hkbgeneratoroutputlistener.h:21  (size 0x10)
class hkbGeneratorOutputListener : public hkReferencedObject
{
public:
};
// Havok/behavior/behavior/variables/hkbvariablebindingsetutils.h:23  (size 0x50)
struct hkbSyncVariableSetup
{
    hkbVariableValueSet* m_variableValues;   // 0x0
    hkbVariableValueSet* m_characterPropertyValues;   // 0x8
    const int* m_variableIdMap;   // 0x10
    const int* m_characterPropertyIdMap;   // 0x18
    hkbVariableInfo* m_variableInfos;   // 0x20
    hkbVariableInfo* m_characterPropertyInfos;   // 0x28
    hkbVariableBounds* m_variableBounds;   // 0x30
    int m_numVariableInfos;   // 0x38
    int m_numCharacterPropertyInfos;   // 0x3c
    int m_numMinMaxVariableValues;   // 0x40
    bool m_hasEnableChanged;   // 0x44
    unsigned char pad_0045[0xb];
};
// Havok/animation/animation/ik/footplacement/hkafootplacementiksolver.h:20  (size 0x8)
class hkaRaycastInterface
{
public:
    virtual ~hkaRaycastInterface();   // the vptr at 0 (declared only)
};
// havok/source/behavior/utilities/physics/interface/hkbspatialqueryinterface.h:29  (size 0x8)
class hkbSpatialQueryInterface : public hkaRaycastInterface
{
public:
};
// havok/source/behavior/utilities/physics/interface/hkbphysicsinterface.h:24  (size 0x18)
class hkbPhysicsInterface : public hkReferencedObject, public hkbSpatialQueryInterface
{
public:
};
// Havok/behavior/behavior/attachment/hkbattachmentmanager.h:25  (size 0x20)
class hkbAttachmentManager
{
public:
    hkArray<hkbAttachmentInstance *,hkContainerHeapAllocator> m_attachments;   // 0x0
    hkRefPtr<hkbPhysicsInterface> m_physicsInterface;   // 0x10
    hkCriticalSection* m_criticalSection;   // 0x18
};
// Havok/common/base/algorithm/pseudorandom/hkpseudorandomgenerator.h:15  (size 0x8)
class hkPseudoRandomGenerator
{
public:
    unsigned int m_seed;   // 0x0
    unsigned int m_current;   // 0x4
};
// havok/source/behavior/behavior/behaviorgraph/hkbbehaviorgraphdata.h:25  (size 0x70)
class hkbBehaviorGraphData : public hkReferencedObject
{
public:
    hkArray<float,hkContainerHeapAllocator> m_attributeDefaults;   // 0x10
    hkArray<hkbVariableInfo,hkContainerHeapAllocator> m_variableInfos;   // 0x20
    hkArray<hkbVariableInfo,hkContainerHeapAllocator> m_characterPropertyInfos;   // 0x30
    hkArray<hkbEventInfo,hkContainerHeapAllocator> m_eventInfos;   // 0x40
    hkArray<hkbVariableBounds,hkContainerHeapAllocator> m_variableBounds;   // 0x50
    hkbVariableValueSet* m_variableInitialValues;   // 0x60
    hkRefPtr<hkbBehaviorGraphStringData> m_stringData;   // 0x68
};
// havok/source/behavior/behavior/linker/hkbsymbolidmap.h:18  (size 0x30)
class hkbSymbolIdMap : public hkReferencedObject
{
public:
    virtual int getExternal(int id) const;
    hkArray<int,hkContainerHeapAllocator> m_internalToExternalMap;   // 0x10
    hkPointerMap<int,int,hkContainerHeapAllocator> m_externalToInternalMap;   // 0x20
};
// havok/source/behavior/behavior/variables/hkbvariablevalueset.h:17  (size 0x40)
class hkbVariableValueSet : public hkReferencedObject
{
public:
    hkArray<hkbVariableValue,hkContainerHeapAllocator> m_wordVariableValues;   // 0x10
    hkArray<hkVector4f,hkContainerHeapAllocator> m_quadVariableValues;   // 0x20
    hkArray<hkRefVariant,hkContainerHeapAllocator> m_variantVariableValues;   // 0x30
};
// Havok/behavior/behavior/multithreaded/cpu/hkbcpuutils.h:22  (size 0x10)
struct hkbNodePartitionInfo
{
    int m_cpuOutputIndex;   // 0x0
    int m_numNodesInPartition;   // 0x4
    int m_numGeneratorsInPartition;   // 0x8
    hkBool m_runOnSpu;   // 0xc
    hkBool m_requiresOwnOutput;   // 0xd
};
// havok/source/common/base/thread/jobqueue/hkjobqueue.h:60  (size 0x10)
struct hkJob
{
    unsigned char m_jobSubType;   // 0x0
    hkEnum<hkJobType,unsigned char> m_jobType;   // 0x1
    hkEnum<hkJobSpuType,unsigned char> m_jobSpuType;   // 0x2
    unsigned short m_size;   // 0x4
    short m_threadAffinity;   // 0x6
    unsigned char pad_0008[0x8];
};
// Havok/behavior/behavior/multithreaded/hkbbehaviorjob.h:25  (size 0x20)
class hkbBehaviorJob : public hkJob
{
public:
    hkbBehaviorGraph::GenerateWorkingData* m_behaviorGenerateData;   // 0x10
    unsigned char pad_0018[0x8];
};
// havok/source/behavior/behavior/generator/hkbgeneratoroutput.h:18  (size 0x10)
class hkbGeneratorOutput
{
public:
    struct Tracks;
    hkbGeneratorOutput::Tracks* m_tracks;   // 0x0
    bool m_deleteTracks;   // 0x8
};
// Havok/behavior/behavior/multithreaded/hkbbehaviorjob.h:127  (size 0x80)
class hkbGenerateNodesJob : public hkbBehaviorJob
{
public:
    struct CharacterInfo;
    struct VariableAndAttributeSetup;
    hkbGenerateNodesJob::CharacterInfo* m_characterInfo;   // 0x20
    hkbGenerateNodesJobNodeSetup* m_nodeSetups;   // 0x28
    hkbGeneratorOutput::Tracks* m_tracksTemplate;   // 0x30
    hkbGenerateNodesJob::VariableAndAttributeSetup* m_variableAndAttributeSetups;   // 0x38
    hkVector4f* m_intermediateOutputTracksBufferCpu;   // 0x40
    short* m_intermediateOutputSizesSpu;   // 0x48
    unsigned int* m_intermediateOutputTracksBufferOffsetCpu;   // 0x50
    int* m_childrenIndices;   // 0x58
    float* m_attributes;   // 0x60
    unsigned int m_intermediateOutputTotalTracksBufferSizeSpu;   // 0x68
    unsigned int m_numIntermediateOutputsCpu;   // 0x6c
    unsigned short m_tracksTemplateSizeBytes;   // 0x70
    short m_childrenIndicesSizeBytes;   // 0x72
    short m_numVariableAndAttributeSetups;   // 0x74
    unsigned short m_numAttributes;   // 0x76
    unsigned char m_numNodes;   // 0x78
    unsigned char m_numIntermediateOutputsSpu;   // 0x79
    char m_nodeSetupIndexOfRootNode;   // 0x7a
};

// Inline helpers ported literally from Project Anarchy 2013 (ext\projectanarchy_2013, approved; cited like the SDK).
// Every one is HK_FORCE_INLINE there (HK_FORCE_INLINE = __forceinline); paths under Source/Behavior/Behavior/:
//   hkbEventBase::hkbEventBase(Id, hkbEventPayload*)        Event/hkbEvent.inl:25-29
//   hkbEventBase::hkbEventBase(const hkbEventBase&)         Event/hkbEvent.inl:31-35
//   hkbEvent::hkbEvent(Id, hkbEventPayload*, hkbNode*)      Event/hkbEvent.inl:87-91
//   hkbEvent::hkbEvent(const hkbEvent&)                     Event/hkbEvent.inl:93-97
//   hkbCharacter::getBehavior                               Character/hkbCharacter.inl:87-90
//   hkbCharacter::getEventQueue                             Character/hkbCharacter.inl:112-115
//   hkbContext::getRootBehavior / getBehavior / getEventQueue   Context/hkbContext.inl:19-22, 24-27, 34-44
//   hkbBehaviorGraph::getEventIdMap                         BehaviorGraph/hkbBehaviorGraph.inl:123-126
//   hkbEventQueue::enqueueWithInternalId (both overloads)   Event/hkbEventQueue.inl:28-44, 46-50 (asserts dropped: release)
// hkQueue<T>::enqueue (plain inline): 2014 SDK Common/Base/Container/Queue/hkQueue.inl:151-168;
// hkQueue<T>::increaseCapacity: hkQueue.inl:136-148 (already in the layout above).
__forceinline hkbEventBase::hkbEventBase(int id, hkbEventPayload* payload)
:	m_id(id),
	m_payload(payload)
{
}
__forceinline hkbEventBase::hkbEventBase(const hkbEventBase& e)
:	m_id(e.m_id),
	m_payload(e.m_payload)
{
}
__forceinline hkbEvent::hkbEvent(int id, hkbEventPayload* payload, hkbNode* sender)
:	hkbEventBase(id, payload),
	m_sender(sender)
{
}
__forceinline hkbEvent::hkbEvent(const hkbEvent& e)
:	hkbEventBase(e),
	m_sender(e.m_sender)
{
}
__forceinline hkbBehaviorGraph* hkbCharacter::getBehavior() const
{
	return m_behaviorGraph;
}
__forceinline hkbEventQueue* hkbCharacter::getEventQueue() const
{
	return m_eventQueue;
}
__forceinline hkbBehaviorGraph* hkbContext::getRootBehavior() const
{
	return m_rootBehavior != 0 ? m_rootBehavior : m_character->getBehavior();
}
__forceinline hkbBehaviorGraph* hkbContext::getBehavior() const
{
	return m_behavior;
}
__forceinline hkbEventQueue* hkbContext::getEventQueue() const
{
	if (m_eventQueue != 0)
	{
		return m_eventQueue;
	}
	else
	{
		return m_character->getEventQueue();
	}
}
__forceinline hkbSymbolIdMap* hkbBehaviorGraph::getEventIdMap() const
{
	return m_eventIdMap;
}
inline void hkQueue<hkbEvent>::enqueue(const hkbEvent& element)
{
	if (m_elementsInUse >= m_capacity)
	{
		increaseCapacity();
	}
	if (m_tail == m_capacity)
	{
		m_tail = 0;
	}
	m_data[m_tail++] = element;
	m_elementsInUse++;
}
__forceinline void hkbEventQueue::enqueueWithInternalId(hkbEvent event, const hkbSymbolIdMap* eventIdMap)
{
	if (eventIdMap != 0)
	{
		int externalEventId = eventIdMap->getExternal(event.m_id);
		event.m_id = externalEventId;
	}
	m_queue.enqueue(event);
}
__forceinline void hkbEventQueue::enqueueWithInternalId(const hkbEventProperty& ep, hkbNode* sender, const hkbSymbolIdMap* eventIdMap)
{
	hkbEvent e(ep.m_id, ep.m_payload, sender);
	enqueueWithInternalId(e, eventIdMap);
}
void hkbStateMachine::StateInfo::onExit(const hkbContext& context, hkbStateMachine& sm)
{
	if (m_exitNotifyEvents != 0)
	{
		const hkArray<hkbEventProperty,hkContainerHeapAllocator>& events = m_exitNotifyEvents->m_events;
		const int numEvents = events.getSize();
		for (int i = 0; i < numEvents; i++)
		{
			if (events[i].m_id != -1)
			{
				context.getEventQueue()->enqueueWithInternalId(events[i], context.getRootBehavior()->getNodeTemplate(&sm), context.getBehavior()->getEventIdMap());
			}
		}
	}
	for (int i = 0; i < m_listeners.getSize(); i++)
	{
		m_listeners[(int)i]->onExitImplementation(context, sm);
	}
}
}   // namespace f4m_14189b1b0

// @f4 0x14189b610
namespace f4m_14189b610 {
class hkbEventPayload;
class hkbGeneratorSyncInfo;
class hkbNodeInfo;
class hkbStateListener;
class hkbStateMachineStateIdSelector;
class hkbVariableBindingSet;

class hkbBindable : public hkReferencedObject
{
    hkRefPtr<hkbVariableBindingSet> m_variableBindingSet;
    hkArray<hkbBindable*> m_cachedBindables;
    hkBool m_areBindablesCached;
    hkBool m_hasEnableChanged;
};

class hkbNode : public hkbBindable
{
    hkUlong m_userData;
    hkStringPtr m_name;
    hkUint16 m_id;
    hkInt8 m_cloneState;
    hkUint8 m_type;
    hkbNodeInfo* m_nodeInfo;
};

struct hkbGeneratorPartitionInfo
{
    hkUint32 m_boneMask[8];
    hkUint32 m_partitionMask[1];
    hkInt16 m_numBones;
    hkInt16 m_numMaxPartitions;
};

class hkbGenerator : public hkbNode
{
    hkbGeneratorPartitionInfo m_partitionInfo;
    hkbGeneratorSyncInfo* m_syncInfo;
    hkInt8 m_pad[4];
};

class hkbEventBase
{
    int m_id;
    hkRefPtr<hkbEventPayload> m_payload;
};

class hkbEvent : public hkbEventBase
{
    hkbNode* m_sender;
};

class hkbStateMachine : public hkbGenerator
{
    class EventPropertyArray;
    class TransitionInfoArray;
    struct ActiveTransitionInfo;
    struct DelayedTransitionInfo;

    class StateInfo : public hkbBindable
    {
        hkArray<hkbStateListener*> m_listeners;
        hkRefPtr<EventPropertyArray> m_enterNotifyEvents;
        hkRefPtr<EventPropertyArray> m_exitNotifyEvents;
        hkRefPtr<TransitionInfoArray> m_transitions;
        hkRefPtr<hkbGenerator> m_generator;
        hkStringPtr m_name;

    public:
        int m_stateId;
    };

    enum StartStateMode : int;
    enum StateMachineSelfTransitionMode : int;
    enum { ON_ENTER_EVENT_SENT = 1, CURRENT_STATE_INDEX_SHIFT = 1 };

    hkbEvent m_eventToSendWhenStateOrTransitionChanges;
    hkRefPtr<hkbStateMachineStateIdSelector> m_startStateIdSelector;
    int m_startStateId;
    int m_returnToPreviousStateEventId;
    int m_randomTransitionEventId;
    int m_transitionToNextHigherStateEventId;
    int m_transitionToNextLowerStateEventId;
    int m_syncVariableIndex;
    int m_currentStateId;
    hkBool m_wrapAroundStateId;
    hkInt8 m_maxSimultaneousTransitions;
    hkEnum<StartStateMode, hkInt8> m_startStateMode;
    hkEnum<StateMachineSelfTransitionMode, hkInt8> m_selfTransitionMode;
    hkBool m_isActive;
    hkArray<StateInfo*> m_states;
    hkRefPtr<TransitionInfoArray> m_wildcardTransitions;
    hkPointerMap<int, int>* m_stateIdToIndexMap;
    hkArray<ActiveTransitionInfo> m_activeTransitions;
    hkArray<hkUint8> m_transitionFlags;
    hkArray<hkUint8> m_wildcardTransitionFlags;
    hkArray<DelayedTransitionInfo> m_delayedTransitions;
    float m_timeInState;
    float m_lastLocalTime;
    float m_timeInTransition;
    int m_previousStateId;
    hkBool m_stateOrTransitionChanged;
    hkBool m_echoNextUpdate;
    hkBool m_hasEventlessTransitions;
    hkUint16 m_currentStateIndexAndOnEnterEventSent;

    void removeTransitionsToState(int stateId);

public:
    int getStateIndex(int stateId) const;
    void removeState(int stateId);
};

// src: reasoned name, hkbStateMachine state removal
void hkbStateMachine::removeState(int stateId)
{
    const int stateIndex = getStateIndex(stateId);
    if (stateIndex == -1)
        return;

    removeTransitionsToState(stateId);
    m_states[stateIndex]->removeReference();
    m_states.removeAt(stateIndex);

    if (stateId != 0)
        m_stateIdToIndexMap->remove(m_stateIdToIndexMap->findKey(stateId));

    if (stateIndex < m_states.getSize()) {
        m_stateIdToIndexMap->insert(m_states[stateIndex]->m_stateId, stateIndex);
        if (m_isActive && (m_currentStateIndexAndOnEnterEventSent >> CURRENT_STATE_INDEX_SHIFT) == m_states.getSize()) {
            m_currentStateIndexAndOnEnterEventSent = static_cast<hkUint16>(
                (m_currentStateIndexAndOnEnterEventSent & ON_ENTER_EVENT_SENT) | (stateIndex << CURRENT_STATE_INDEX_SHIFT));
        }
    }
}
}   // namespace f4m_14189b610

// @f4 0x14189b920
namespace f4m_14189b920 {
int FUN_14189bb90(void* collection, int index);

int FUN_14189b920(void* collection)
{
    int index = 0;
    while (FUN_14189bb90(collection, index) != -1)
        ++index;
    return index;
}
}   // namespace f4m_14189b920

// @f4 0x14189b970
namespace f4m_14189b970 {
typedef unsigned __int64 hkUint64;
typedef unsigned __int64 hkUlong;

class hkMemoryAllocator;

extern hkMemoryAllocator DAT_14382a4d0;

// src: Havok (class name)
enum hkResultEnum
{
    HK_SUCCESS = 0,
    HK_FAILURE = 1
};

// src: Havok (class name)
struct hkResult
{
    hkResult() {}
    hkResult(hkResultEnum e) : m_enum(e) {}

    hkResultEnum m_enum;
};

// src: Havok (class name)
template <typename T>
class hkArray
{
public:
    int getSize() const { return m_size; }
    T& operator[](int i) { return m_data[i]; }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// src: Havok (class name)
template <typename KEY>
struct hkMapOperations
{
};

// src: Havok (class name)
template <typename KEY, typename VAL, typename OPS>
class hkMapBase
{
public:
    // src: PC_PDB_2019 0x1416dca50
    unsigned int insert(hkMemoryAllocator& alloc, KEY key, VAL val);
    // src: PC_PDB_2019 0x1416dc990
    VAL getWithDefault(KEY key, VAL def) const;
    // src: PC_PDB_2019 0x1416dcbc0
    hkResult remove(KEY key);

    void* m_elem;
    int m_numElems;
    int m_hashMod;
};

// src: Havok (class name)
struct hkContainerHeapAllocator
{
    static hkMemoryAllocator& get() { return DAT_14382a4d0; }
};

// src: Havok (class name)
template <typename KEY, typename VAL, typename ALLOCATOR = hkContainerHeapAllocator>
class hkPointerMap
{
public:
    void insert(KEY key, VAL val) { m_map.insert(ALLOCATOR::get(), hkUlong(key), hkUlong(val)); }
    VAL getWithDefault(KEY key, VAL def) const { return (VAL)m_map.getWithDefault(hkUlong(key), hkUlong(def)); }
    hkResult remove(KEY key) { return m_map.remove(hkUlong(key)); }

    hkMapBase<hkUlong, hkUlong, hkMapOperations<hkUlong> > m_map;
};

class hkbStateMachine
{
public:
    // src: Havok (class name)
    struct TransitionInfo
    {
        hkUint64 unk00;
        hkUint64 unk08;
        hkUint64 unk10;
        hkUint64 unk18;
        hkUint64 unk20;
        hkUint64 unk28;
        int unk30;
        int m_toStateId;
        hkUint64 unk38;
        hkUint64 unk40;
    };

    // src: Havok (class name)
    class TransitionInfoArray
    {
    public:
        hkUint64 unk00;
        hkUint64 unk08;
        hkArray<TransitionInfo> m_transitions;
    };

    // src: Havok (class name)
    struct StateInfo
    {
        hkUint64 unk00;
        hkUint64 unk08;
        hkUint64 unk10;
        hkUint64 unk18;
        hkUint64 unk20;
        hkUint64 unk28;
        hkUint64 unk30;
        hkUint64 unk38;
        hkUint64 unk40;
        hkUint64 unk48;
        TransitionInfoArray* m_transitions;
        hkUint64 unk58;
        hkUint64 unk60;
        int m_stateId;
    };

    // src: PC_PDB_2019 0x14189b970
    void changeStateId(int oldStateId, int newStateId);

    hkUint64 unk000;
    hkUint64 unk008;
    hkUint64 unk010;
    hkUint64 unk018;
    hkUint64 unk020;
    hkUint64 unk028;
    hkUint64 unk030;
    hkUint64 unk038;
    hkUint64 unk040;
    hkUint64 unk048;
    hkUint64 unk050;
    hkUint64 unk058;
    hkUint64 unk060;
    hkUint64 unk068;
    hkUint64 unk070;
    hkUint64 unk078;
    hkUint64 unk080;
    hkUint64 unk088;
    hkUint64 unk090;
    hkUint64 unk098;
    hkUint64 unk0A0;
    hkUint64 unk0A8;
    hkUint64 unk0B0;
    hkUint64 unk0B8;
    hkUint64 unk0C0;
    hkUint64 unk0C8;
    hkArray<StateInfo*> m_states;
    TransitionInfoArray* m_wildcardTransitions;
    hkPointerMap<int, int>* m_stateIdToIndexMap;
};

// Gives a state a new id. If another state already has that id, the two states trade ids, and every transition
// that targets either id is updated. State id 0 is always kept at index 0.
// src: PC_PDB_2019 0x14189b970
void hkbStateMachine::changeStateId(int oldStateId, int newStateId)
{
    if (oldStateId == newStateId)
    {
        return;
    }

    int oldStateIndex = (oldStateId == 0) ? 0 : m_stateIdToIndexMap->getWithDefault(oldStateId, -1);
    if (oldStateIndex == -1)
    {
        return;
    }

    int newStateIndex = (newStateId == 0) ? 0 : m_stateIdToIndexMap->getWithDefault(newStateId, -1);

    if (oldStateId != 0)
    {
        m_stateIdToIndexMap->remove(oldStateId);
    }
    if (newStateId != 0)
    {
        m_stateIdToIndexMap->remove(newStateId);
    }

    TransitionInfoArray* wildcardTransitions = m_wildcardTransitions;
    if (wildcardTransitions)
    {
        const int numTransitions = wildcardTransitions->m_transitions.getSize();
        for (int i = 0; i < numTransitions; i++)
        {
            TransitionInfo& transition = wildcardTransitions->m_transitions[i];
            if (transition.m_toStateId == oldStateId)
            {
                transition.m_toStateId = newStateId;
            }
            else if (transition.m_toStateId == newStateId)
            {
                transition.m_toStateId = oldStateId;
            }
        }
    }

    const int numStates = m_states.getSize();
    for (int i = 0; i < numStates; i++)
    {
        StateInfo* state = m_states[i];
        const int numTransitions = (state->m_transitions == 0) ? 0 : state->m_transitions->m_transitions.getSize();
        for (int j = 0; j < numTransitions; j++)
        {
            TransitionInfo& transition = state->m_transitions->m_transitions[j];
            if (transition.m_toStateId == oldStateId)
            {
                transition.m_toStateId = newStateId;
            }
            else if (transition.m_toStateId == newStateId)
            {
                transition.m_toStateId = oldStateId;
            }
        }
    }

    StateInfo* oldState = m_states[oldStateIndex];
    oldState->m_stateId = newStateId;

    StateInfo* newState = 0;
    if (newStateIndex != -1)
    {
        newState = m_states[newStateIndex];
        newState->m_stateId = oldStateId;
    }

    // the state with id 0 must stay at index 0
    if ((newStateId == 0 || oldStateId == 0) && newState)
    {
        m_states[newStateIndex] = oldState;
        m_states[oldStateIndex] = newState;
        int temp = newStateIndex;
        newStateIndex = oldStateIndex;
        oldStateIndex = temp;
    }

    if (newStateId != 0)
    {
        m_stateIdToIndexMap->insert(newStateId, oldStateIndex);
    }
    if (oldStateId != 0 && newState)
    {
        m_stateIdToIndexMap->insert(oldStateId, newStateIndex);
    }
}
}   // namespace f4m_14189b970

// @f4 0x14189bb90
namespace f4m_14189bb90 {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

struct hkbStateMachine;
struct Object2;
struct Object3;

struct hkbStateMachine
{
    int getStateIndex(int stateId) const;
    uint8_t pad0[0xd0];
    Object2* md0; // +0xd0
    int md8; // +0xd8
    uint8_t paddc[0xc];
    void* me8; // +0xe8
};

struct Object2
{
    Object3* m0; // +0x0
};

struct Object3
{
    uint8_t pad0[0x68];
    int m68; // +0x68
};

int FUN_1416dc990(void*, __int64, __int64);

// src: PC_PDB_2019 0x14189bb90
int hkbStateMachine::getStateIndex(int stateId) const
{
    if (stateId == 0)
    {
        if (this->md8 != stateId && this->md0->m0->m68 == stateId)
        {
            return 0;
        }
        return -1;
    }
    return FUN_1416dc990(this->me8, (__int64)stateId, -1);
}
}   // namespace f4m_14189bb90

// @f4 0x14189bbd0
namespace f4m_14189bbd0 {
struct Machine;
struct Ref { short state, index; short machine; };
struct Pending { Ref transition, effect; int destination; };
struct Info { char intervals[0x30]; int event; char condition[12]; short priority; char flags[6]; };
struct Table { char referencedObject[16]; Info* entries; };
struct State { char properties[0x50]; Table* transitions; };
struct GraphData { char properties[0x50]; char nodeMap[16]; };
struct Graph { char properties[0xe8]; GraphData* data; };
struct Character { char properties[0x80]; Graph* behavior; };
struct Context { Character* character; Graph* root; };
struct Allocator;
struct AllocatorVTable {
    void* allocationMethods[4];
    void (*freeBuffer)(Allocator*, void*, int);
};
struct Allocator { AllocatorVTable* methods; };
extern Allocator DAT_14382a4d0;
extern unsigned long DAT_145b02960;
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
struct StackAllocator { char base[16]; int slabSize; char* top; char* end; char* firstNonLifo; };
extern char* FUN_141506f20(StackAllocator*, int);
extern void FUN_141507190(StackAllocator*, void*, int);
extern void FUN_1414d7200(Allocator*, void*, int);
extern Machine* FUN_1416dc990(const void*, unsigned __int64, unsigned __int64);

template<class T> struct Array {
    T* data;
    int size, capacity;
    Array() : data(0), size(0), capacity(0x80000000) {}
    void clear() {
        size = 0;
        if (capacity >= 0) DAT_14382a4d0.methods->freeBuffer(&DAT_14382a4d0, data, (capacity & 0x3fffffff) * sizeof(T));
        data = 0;
        capacity = 0x80000000;
    }
};
struct LocalArray : Array<Pending> { Pending* local; int count; };
extern void FUN_14189c6c0(Machine*, const Machine*, short, int, int, bool, bool, bool, const Context&, Array<Ref>&);
extern void FUN_14189d7b0(Machine*, const Context&, Array<Pending>&, int, bool, bool, bool);

struct Machine {
    char generatorAndSettings[0xd0];
    State** states;
    int stateCount, stateCapacity;
    Table* wildcards;
    char runtimeState[0x5c];
    unsigned short currentStateIndexAndEntered;

};
void FUN_14189bbd0(Machine* machine, const Context& context, Pending& transition) {
    Array<Ref> state;
    FUN_14189c6c0(machine, 0, machine->currentStateIndexAndEntered >> 1, -1, transition.destination, true, false, false, context, state);
    Array<Ref> global;
    FUN_14189c6c0(machine, 0, -1, -1, transition.destination, true, false, true, context, global);
    Graph* root = context.root ? context.root : context.character->behavior;
    Info* localInfo;
    if (!state.size) localInfo = 0;
    else {
        const Ref& candidate = state.data[0];
        if (candidate.state == -1) {
            Machine* owner = candidate.machine == -1 ? machine : FUN_1416dc990(root->data->nodeMap, (unsigned short)candidate.machine, 0);
            localInfo = &owner->wildcards->entries[candidate.index];
        } else {
            localInfo = &machine->states[candidate.state]->transitions->entries[candidate.index];
        }
    }
    Info* globalInfo;
    if (!global.size) globalInfo = 0;
    else {
        const Ref& candidate = global.data[0];
        if (candidate.state == -1) {
            Machine* owner = candidate.machine == -1 ? machine : FUN_1416dc990(root->data->nodeMap, (unsigned short)candidate.machine, 0);
            globalInfo = &owner->wildcards->entries[candidate.index];
        } else {
            globalInfo = &machine->states[candidate.state]->transitions->entries[candidate.index];
        }
    }
    Info* active;
    {
        const Ref& candidate = transition.transition;
        if (candidate.state == -1) {
            Machine* owner = candidate.machine == -1 ? machine : FUN_1416dc990(root->data->nodeMap, (unsigned short)candidate.machine, 0);
            active = &owner->wildcards->entries[candidate.index];
        } else {
            active = &machine->states[candidate.state]->transitions->entries[candidate.index];
        }
    }
    if (globalInfo && (!localInfo || globalInfo->priority > localInfo->priority)) {
        if (globalInfo->priority > active->priority) transition.effect = global.data[0];
    } else if (localInfo && localInfo->priority > active->priority) transition.effect = state.data[0];

    LocalArray requests;
    requests.count = 1;
    StackAllocator* stack = static_cast<StackAllocator*>(TlsGetValue(DAT_145b02960));
    char* buffer = stack->top;
    char* next = buffer + 128;
    if (128 <= stack->slabSize && next <= stack->end) stack->top = next;
    else buffer = FUN_141506f20(stack, 128);
    requests.data = reinterpret_cast<Pending*>(buffer);
    requests.capacity = 0x80000001;
    requests.local = requests.data;
    if (requests.size == 1) FUN_1414d7200(&DAT_14382a4d0, &requests, sizeof(Pending));
    Pending* slot = requests.data + requests.size;
    if (slot) *slot = transition;
    ++requests.size;
    FUN_14189d7b0(machine, context, requests, active->event, false, false, true);

    char* start = reinterpret_cast<char*>(requests.local);
    if (start == reinterpret_cast<char*>(requests.data)) requests.size = 0;
    int bytes = (requests.count * sizeof(Pending) + 127) & ~127;
    stack = static_cast<StackAllocator*>(TlsGetValue(DAT_145b02960));
    int aligned = (bytes + 15) & ~15;
    if (bytes <= stack->slabSize && start + aligned == stack->top && stack->firstNonLifo != start) stack->top = start;
    else FUN_141507190(stack, start, aligned);
    requests.clear();
    global.clear();
    state.clear();
}
}   // namespace f4m_14189bbd0
