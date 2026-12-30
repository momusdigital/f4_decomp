#define BSFIXEDSTRING_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#include "hkPlanarPrelude.h"
#include "hkbContext.h"
#include "hkbGeneratorOutput.h"
#include "havok_base.h"
#include "BSFixedString.h"
#include "BSScrapArray.h"
#include <new>
#include "shared/hkbVariableBindingSet.h"
#include "shared/hkbProjectData.h"
#include "shared/hkbSpatialQueryInterface.h"
#include "shared/hkPseudoRandomGenerator.h"
#include "shared/hkbVariableBounds.h"
#include "shared/hkbGeneratorPartitionInfo.h"
#include "shared/hkbEventBase.h"
#include "shared/hkbEvent.h"
#include "shared/hkbEventProperty.h"
#include "shared/BSTObjectArenaScrapAllocBase.h"

// Node types as this build of the behavior runtime numbers them (read from the type compares).
enum hkbNodeType {
    HKB_NODE_TYPE_BEHAVIOR_GRAPH = 1,
    HKB_NODE_TYPE_BLENDER_GENERATOR = 3,
    HKB_NODE_TYPE_CLIP_GENERATOR = 4,
    HKB_NODE_TYPE_MANUAL_SELECTOR_GENERATOR = 5,
    HKB_NODE_TYPE_STATE_MACHINE = 8,
    HKB_NODE_TYPE_LAYER_GENERATOR = 10,
    HKB_NODE_TYPE_BS_GAMEBRYO_SEQUENCE_GENERATOR = 15,
    HKB_NODE_TYPE_BLENDING_TRANSITION_EFFECT = 48,
    HKB_NODE_TYPE_GENERATOR_TRANSITION_EFFECT = 49,
    HKB_NODE_TYPE_EVENT_DRIVEN_MODIFIER = 75,
    HKB_NODE_TYPE_BS_DIRECT_AT_MODIFIER = 106,
    HKB_NODE_TYPE_BS_LIMB_IK_MODIFIER = 115,
    HKB_NODE_TYPE_BS_LOOK_AT_MODIFIER = 116,
    HKB_NODE_TYPE_BS_PASS_BY_TARGET_TRIGGER_MODIFIER = 118,
    HKB_NODE_TYPE_BS_TIMER_MODIFIER = 123,
    HKB_NODE_TYPE_BS_TWEENER_MODIFIER = 124,
    HKB_NODE_TYPE_BS_LIMB_CYCLE_MODIFIER = 127
};

class hkbNode;
class hkbGenerator;
class hkbModifier;
class hkbTransitionEffect;
class hkbStateMachine;
class hkbBehaviorGraph;
class hkbVariableValueSet;
class hkbStateListener;
class hkbCondition;
class hkbCustomIdSelector;
class hkbReferencedGeneratorSyncInfo;
class hkbGeneratorSyncInfo;
class hkbNodeInternalStateInfo;
class hkbNodePartitionInfo;
class hkbGenerateNodesJob;
class hkbEventPayload;
class hkbClipTriggerArray;
class hkbBlenderGenerator;
class hkbBlenderGeneratorChild;
class hkbBoneWeightArray;
class hkbBoneIndexArray;
class hkbRagdollDriver;
class hkbRagdollInterface;
class hkbCharacterControllerDriver;
class hkbFootIkDriver;
class hkbHandIkDriver;
class hkbDockingDriver;
class hkbCharacterSetup;
class hkbAnimationBindingSet;
class hkbWorld;
class hkbEventQueue;
class hkbProjectAssetManager;
class hkaDefaultAnimationControl;
struct hkaDefaultAnimationControlMapperData;
class hkaAnimationBinding;
class hkaBoneAttachment;
class hkaPoseMatchingUtility;
class BGSGamebryoSequenceTrigger;
struct hkbVariableInfo;
struct hkbNodeInfo;
class ScrapHeap;

class hkbBindable : public hkReferencedObject {
public:
    hkRefPtr<hkbVariableBindingSet> m_variableBindingSet;   // 0x10
    hkArray<hkbBindable*> m_cachedBindables;                // 0x18
    hkBool m_areBindablesCached;                            // 0x28
    hkBool m_hasEnableChanged;                              // 0x29
};

class hkbNode : public hkbBindable {
public:
    virtual void collectBindables(void* collector);
    virtual hkBool32 copyVariablesToMembers(void* syncVariableSetup, void* rootBehavior, bool reverse);
    virtual void copyVariableToEnable(void* syncVariableSetup, void* rootBehavior);
    virtual void activate(const hkbContext& context);
    virtual void update(const hkbContext& context, hkReal timestep);
    virtual void handleEvent(const hkbContext& context, int e);
    virtual void deactivate(const hkbContext& context);
    virtual int getMaxNumChildren(int flags);
    virtual void getChildren(int flags, void* childrenInfo);
    virtual bool isValid(const hkbCharacter* character, hkStringPtr& errorString) const;
    virtual void precompute(const hkbContext& context);
    virtual hkbNode* cloneNode(void* rootBehavior) const;
    virtual hkReferencedObject* createInternalState();
    virtual void getInternalState(hkReferencedObject& internalState) const;

    hkUlong m_userData;                    // 0x30
    hkStringPtr m_name;                    // 0x38
    hkUint16 m_id;                         // 0x40
    hkInt8 m_cloneState;                   // 0x42
    hkEnum<hkbNodeType, hkUint8> m_type;   // 0x43
    hkbNodeInfo* m_nodeInfo;               // 0x48
};


class hkbGenerator : public hkbNode {
public:
    hkbGeneratorPartitionInfo m_partitionInfo;   // 0x50
    hkbGeneratorSyncInfo* m_syncInfo;            // 0x78
    char m_pad[4];                               // 0x80
};

class hkbModifier : public hkbNode {
public:
    hkBool m_enable;           // 0x50
    hkBool m_padModifier[3];   // 0x51
};

class hkbTransitionEffect : public hkbGenerator {
public:
    enum SelfTransitionMode {
        SELF_TRANSITION_MODE_CONTINUE_IF_CYCLIC_BLEND_IF_ACYCLIC,
        SELF_TRANSITION_MODE_CONTINUE,
        SELF_TRANSITION_MODE_RESET,
        SELF_TRANSITION_MODE_BLEND
    };

    hkInt8 m_selfTransitionMode;                         // 0x88
    hkInt8 m_eventMode;                                  // 0x89
    hkInt8 m_defaultEventMode;                           // 0x8a
    hkRefPtr<hkReferencedObject> m_patchedBindingInfo;   // 0x90
    hkbGenerator* m_fromGenerator;                       // 0x98
    hkbGenerator* m_toGenerator;                         // 0xa0
};




struct hkbNodeChildInfo {
    hkbNode* m_node;         // 0x0
    hkbNode* m_nodeClone;    // 0x8
    hkBool m_ignoreEvents;   // 0x10
    hkBool m_reset;          // 0x11
    hkBool m_syncToParent;   // 0x12
    hkBool m_stopped;        // 0x13
};

struct hkbNodeInfo {
    hkbNode* m_nodeTemplate;                      // 0x0
    hkbNode* m_nodeClone;                         // 0x8
    hkbBehaviorGraph* m_behavior;                 // 0x10
    hkbNode* m_rootwardmostParentClone;           // 0x18
    hkbNode* m_parentClone;                       // 0x20
    hkArray<hkbNodeChildInfo> m_activeChildren;   // 0x28
    hkInt16 m_index;                              // 0x38
    hkUint8 m_numParents;                         // 0x3a
    hkUint8 m_countParents;                       // 0x3b
    hkInt8 m_flags;                               // 0x3c
};

class hkbSymbolIdMap : public hkReferencedObject {
public:
    virtual int getInternal(int externalId) const;

    hkArray<int> m_internalToExternalMap;             // 0x10
    hkPointerMap<int, int> m_externalToInternalMap;   // 0x20
};

class hkbBehaviorGraphStringData : public hkReferencedObject {
public:
    hkArray<hkStringPtr> m_eventNames;               // 0x10
    hkArray<hkStringPtr> m_attributeNames;           // 0x20
    hkArray<hkStringPtr> m_variableNames;            // 0x30
    hkArray<hkStringPtr> m_characterPropertyNames;   // 0x40
};

class hkbEventInfo {
public:
    hkUint32 m_flags;   // 0x0
};

class hkbBehaviorGraphData : public hkReferencedObject {
public:
    hkArray<hkReal> m_attributeDefaults;                 // 0x10
    hkArray<hkbVariableInfo> m_variableInfos;            // 0x20
    hkArray<hkbVariableInfo> m_characterPropertyInfos;   // 0x30
    hkArray<hkbEventInfo> m_eventInfos;                  // 0x40
    hkArray<hkbVariableBounds> m_variableBounds;         // 0x50
    hkbVariableValueSet* m_variableInitialValues;        // 0x60
    hkRefPtr<hkbBehaviorGraphStringData> m_stringData;   // 0x68
};

class hkbBehaviorGraph : public hkbGenerator {
public:
    struct StateMachineInfo {
        hkbStateMachine* m_stateMachineTemplate;                    // 0x0
        hkbBehaviorGraph* m_behaviorTemplate;                       // 0x8
        hkArray<hkInt16>* m_eventlessGlobalTransitions;             // 0x10
        hkPointerMap<int, hkInt16>* m_eventToGlobalTransitionMap;   // 0x18
        hkArray<int>* m_childStateMachineInfoIndices;               // 0x20
        int m_parentStateMachineInfoIndex;                          // 0x28
        int m_stateIndexInParent;                                   // 0x2c
    };

    class GlobalTransitionData : public hkReferencedObject {
    public:
        hkArray<StateMachineInfo> m_stateMachineInfos;                            // 0x10
        hkArray<int> m_eventlessGlobalTransitionStateMachineIndices;              // 0x20
        hkPointerMap<hkbStateMachine*, int> m_stateMachineTemplateToIndexMap;     // 0x30
        hkPointerMap<int, hkArray<int>*> m_eventToStateMachineInfoIndices;        // 0x40
        hkPointerMap<hkUint16, hkbStateMachine*> m_idToStateMachineTemplateMap;   // 0x50
    };

    const GlobalTransitionData* getGlobalTransitionData() const;
    hkbNode* getNodeClone(hkbNode* nodeTemplate) const;

    hkInt8 m_variableMode;                                                                   // 0x88
    hkArray<hkUint16> m_uniqueIdPool;                                                        // 0x90
    hkPointerMap<hkUint16, hkbStateMachine*>* m_idToStateMachineTemplateMap;                 // 0xa0
    hkArray<int> m_mirroredExternalIdMap;                                                    // 0xa8
    hkPseudoRandomGenerator* m_pseudoRandomGenerator;                                        // 0xb8
    hkRefPtr<hkbGenerator> m_rootGenerator;                                                  // 0xc0
    hkRefPtr<hkbBehaviorGraphData> m_data;                                                   // 0xc8
    hkRefPtr<hkbBehaviorGraph> m_template;                                                   // 0xd0
    hkbGenerator* m_rootGeneratorClone;                                                      // 0xd8
    hkArray<hkbNodeInfo*>* m_activeNodes;                                                    // 0xe0
    hkRefPtr<GlobalTransitionData> m_globalTransitionData;                                   // 0xe8
    hkRefPtr<hkbSymbolIdMap> m_eventIdMap;                                                   // 0xf0
    hkRefPtr<hkbSymbolIdMap> m_attributeIdMap;                                               // 0xf8
    hkRefPtr<hkbSymbolIdMap> m_variableIdMap;                                                // 0x100
    hkRefPtr<hkbSymbolIdMap> m_characterPropertyIdMap;                                       // 0x108
    hkbVariableValueSet* m_variableValueSet;                                                 // 0x110
    hkPointerMap<hkbNode*, hkbNode*>* m_nodeTemplateToCloneMap;                              // 0x118
    hkPointerMap<hkbStateListener*, hkbStateListener*>* m_stateListenerTemplateToCloneMap;   // 0x120
    hkArray<hkbNode*> m_recentlyCreatedClones;                                               // 0x128
    hkbNodePartitionInfo* m_nodePartitionInfo;                                               // 0x138
    int m_numIntermediateOutputs;                                                            // 0x140
    hkArray<hkInt16> m_intermediateOutputSizes;                                              // 0x148
    hkArray<hkbGenerateNodesJob*> m_jobs;                                                    // 0x158
    hkArray<void*> m_allPartitionMemory;                                                     // 0x168
    hkArray<int> m_internalToRootVariableIdMap;                                              // 0x178
    hkArray<int> m_internalToCharacterCharacterPropertyIdMap;                                // 0x188
    hkArray<int> m_internalToRootAttributeIdMap;                                             // 0x198
    hkUint16 m_nextUniqueId;                                                                 // 0x1a8
    hkBool m_isActive;                                                                       // 0x1aa
    hkBool m_isLinked;                                                                       // 0x1ab
    hkBool m_updateActiveNodes;                                                              // 0x1ac
    hkBool m_updateActiveNodesForEnable;                                                     // 0x1ad
    hkBool m_checkNodeValidity;                                                              // 0x1ae
    hkBool m_stateOrTransitionChanged;                                                       // 0x1af
};

class hkbStateMachine : public hkbGenerator {
public:
    class EventPropertyArray;
    struct ProspectiveTransitionInfo;
    struct DelayedTransitionInfo;
    struct TimeInterval {
        int m_enterEventId;   // 0x0
        int m_exitEventId;    // 0x4
        hkReal m_enterTime;   // 0x8
        hkReal m_exitTime;    // 0xc
    };

    class TransitionInfo {
    public:
        enum TransitionFlags { FLAG_IS_GLOBAL_WILDCARD = 0x2000 };

        TimeInterval m_triggerInterval;      // 0x0
        TimeInterval m_initiateInterval;     // 0x10
        hkbTransitionEffect* m_transition;   // 0x20
        hkbCondition* m_condition;           // 0x28
        int m_eventId;                       // 0x30
        int m_toStateId;                     // 0x34
        int m_fromNestedStateId;             // 0x38
        int m_toNestedStateId;               // 0x3c
        hkInt16 m_priority;                  // 0x40
        hkInt16 m_flags;                     // 0x42
    };

    class TransitionInfoArray : public hkReferencedObject {
    public:
        hkArray<TransitionInfo> m_transitions;   // 0x10
        hkBool m_hasEventlessTransitions;        // 0x20
        hkBool m_hasTimeBoundedTransitions;      // 0x21
    };

    class StateInfo : public hkbBindable {
    public:
        hkArray<hkbStateListener*> m_listeners;             // 0x30
        hkRefPtr<EventPropertyArray> m_enterNotifyEvents;   // 0x40
        hkRefPtr<EventPropertyArray> m_exitNotifyEvents;    // 0x48
        hkRefPtr<TransitionInfoArray> m_transitions;        // 0x50
        hkRefPtr<hkbGenerator> m_generator;                 // 0x58
        hkStringPtr m_name;                                 // 0x60
        int m_stateId;                                      // 0x68
        hkReal m_probability;                               // 0x6c
        hkBool m_enable;                                    // 0x70
        hkBool m_hasEventlessTransitions;                   // 0x71
    };

    struct TransitionInfoReference {
        hkInt16 m_fromStateIndex;    // 0x0
        hkInt16 m_transitionIndex;   // 0x2
        hkInt16 m_stateMachineId;    // 0x4
    };

    struct ActiveTransitionInfo {
        hkbTransitionEffect* m_transitionEffect;                         // 0x0
        hkbNodeInternalStateInfo* m_transitionEffectInternalStateInfo;   // 0x8
        TransitionInfoReference m_transitionInfoReference;               // 0x10
        TransitionInfoReference m_transitionInfoReferenceForTE;          // 0x16
        int m_fromStateId;                                               // 0x1c
        int m_toStateId;                                                 // 0x20
        hkBool m_isReturnToPreviousState;                                // 0x24
    };

    int getStateIndex(int stateId) const;

    hkbEvent m_eventToSendWhenStateOrTransitionChanges;     // 0x88
    hkRefPtr<hkbCustomIdSelector> m_startStateIdSelector;   // 0xa0
    int m_startStateId;                                     // 0xa8
    int m_returnToPreviousStateEventId;                     // 0xac
    int m_randomTransitionEventId;                          // 0xb0
    int m_transitionToNextHigherStateEventId;               // 0xb4
    int m_transitionToNextLowerStateEventId;                // 0xb8
    int m_syncVariableIndex;                                // 0xbc
    int m_currentStateId;                                   // 0xc0
    hkBool m_wrapAroundStateId;                             // 0xc4
    char m_maxSimultaneousTransitions;                      // 0xc5
    hkInt8 m_startStateMode;                                // 0xc6
    hkInt8 m_selfTransitionMode;                            // 0xc7
    hkBool m_isActive;                                      // 0xc8
    hkArray<StateInfo*> m_states;                           // 0xd0
    TransitionInfoArray* m_wildcardTransitions;             // 0xe0
    hkPointerMap<int, int>* m_stateIdToIndexMap;            // 0xe8
    hkArray<ActiveTransitionInfo> m_activeTransitions;      // 0xf0
    hkArray<hkUint8> m_transitionFlags;                     // 0x100
    hkArray<hkUint8> m_wildcardTransitionFlags;             // 0x110
    hkArray<DelayedTransitionInfo> m_delayedTransitions;    // 0x120
    hkReal m_timeInState;                                   // 0x130
    hkReal m_lastLocalTime;                                 // 0x134
    int m_previousStateId;                                  // 0x138
    int m_nextStartStateIndexOverride;                      // 0x13c
    hkBool m_stateOrTransitionChanged;                      // 0x140
    hkBool m_echoNextUpdate;                                // 0x141
    hkBool m_hasEventlessWildcardTransitions;               // 0x142
    hkUint16 m_sCurrentStateIndexAndEntered;                // 0x144
};

class hkbBlendingTransitionEffect : public hkbTransitionEffect {
public:
    hkReal m_duration;                                                // 0xa8
    hkReal m_toGeneratorStartTimeFraction;                            // 0xac
    hkUint16 m_flags;                                                 // 0xb0
    hkInt8 m_endMode;                                                 // 0xb2
    hkInt8 m_blendCurve;                                              // 0xb3
    hkInt16 m_alignmentBone;                                          // 0xb4
    hkVector4f m_fromPos;                                             // 0xc0
    hkQuaternionf m_fromRot;                                          // 0xd0
    hkVector4f m_toPos;                                               // 0xe0
    hkQuaternionf m_toRot;                                            // 0xf0
    hkVector4f m_lastPos;                                             // 0x100
    hkQuaternionf m_lastRot;                                          // 0x110
    hkArray<hkQsTransformf> m_characterPoseAtBeginningOfTransition;   // 0x120
    hkReal m_timeRemaining;                                           // 0x130
    hkReal m_timeInTransition;                                        // 0x134
    hkInt8 m_toGeneratorSelfTranstitionMode;                          // 0x138
    hkBool m_initializeCharacterPose;                                 // 0x139
    hkBool m_alignThisFrame;                                          // 0x13a
    hkBool m_alignmentFinished;                                       // 0x13b
};

class hkbGeneratorTransitionEffect : public hkbTransitionEffect {
public:
    hkRefPtr<hkbGenerator> m_transitionGenerator;   // 0xa8
    hkReal m_blendInDuration;                       // 0xb0
    hkReal m_blendOutDuration;                      // 0xb4
    hkBool m_syncToGeneratorStartTime;              // 0xb8
    hkInt8 m_childState[2];                         // 0xb9
    hkReal m_timeInTransition;                      // 0xbc
    hkReal m_duration;                              // 0xc0
    hkReal m_effectiveBlendInDuration;              // 0xc4
    hkReal m_effectiveBlendOutDuration;             // 0xc8
    hkInt8 m_toGeneratorState;                      // 0xcc
    hkBool m_echoTransitionGenerator;               // 0xcd
    hkInt8 m_toGeneratorSelfTransitionMode;         // 0xce
    hkBool m_justActivated;                         // 0xcf
    hkBool m_updateActiveNodes;                     // 0xd0
    hkInt8 m_stage;                                 // 0xd1
};

class hkbClipGenerator : public hkbGenerator {
public:
    struct Echo;

    float getLocalLocalTime() const;

    hkStringPtr m_animationBundleName;                         // 0x88
    hkStringPtr m_animationName;                               // 0x90
    hkRefPtr<hkbClipTriggerArray> m_triggers;                  // 0x98
    hkUint32 m_userPartitionMask;                              // 0xa0
    hkReal m_cropStartAmountLocalTime;                         // 0xa4
    hkReal m_cropEndAmountLocalTime;                           // 0xa8
    hkReal m_startTime;                                        // 0xac
    hkReal m_playbackSpeed;                                    // 0xb0
    hkReal m_enforcedDuration;                                 // 0xb4
    hkReal m_userControlledTimeFraction;                       // 0xb8
    hkInt16 m_animationBindingIndex;                           // 0xbc
    hkInt8 m_mode;                                             // 0xbe
    char m_flags;                                              // 0xbf
    hkArray<void*> m_animDatas;                                // 0xc0
    hkRefPtr<hkaDefaultAnimationControl> m_animationControl;   // 0xd0
    hkRefPtr<hkbClipTriggerArray> m_originalTriggers;          // 0xd8
    hkaDefaultAnimationControlMapperData* m_mapperData;        // 0xe0
    hkaAnimationBinding* m_binding;                            // 0xe8
    int m_numAnimationTracks;                                  // 0xf0
    hkQsTransformf m_extractedMotion;                          // 0x100
    hkArray<Echo> m_echos;                                     // 0x130
    hkReal m_localTime;                                        // 0x140
    hkReal m_time;                                             // 0x144
    hkReal m_previousUserControlledTimeFraction;               // 0x148
    int m_bufferSize;                                          // 0x14c
    hkBool m_atEnd;                                            // 0x150
    hkBool m_ignoreStartTime;                                  // 0x151
    hkBool m_pingPongBackward;                                 // 0x152
};

class hkbModifierWrapper : public hkbModifier {
public:
    hkRefPtr<hkbModifier> m_modifier;   // 0x58
};

class hkbEventDrivenModifier : public hkbModifierWrapper {
public:
    int m_activateEventId;      // 0x60
    int m_deactivateEventId;    // 0x64
    hkBool m_activeByDefault;   // 0x68
    hkBool m_isActive;          // 0x69
};

class BSDirectAtModifier : public hkbModifier {
public:
    hkBool m_directAtOn;                            // 0x58
    hkInt8 m_target;                                // 0x59
    hkInt8 m_context;                               // 0x5a
    hkInt16 m_sourceBoneIndex;                      // 0x5c
    hkBool m_offsetsCharacterRelative;              // 0x5e
    hkInt16 m_startBoneIndex;                       // 0x60
    hkInt16 m_endBoneIndex;                         // 0x62
    hkReal m_limitHeadingDegreesCCW;                // 0x64
    hkReal m_limitHeadingDegreesCW;                 // 0x68
    hkReal m_limitPitchDegreesUp;                   // 0x6c
    hkReal m_limitPitchDegreesDown;                 // 0x70
    hkReal m_onGain;                                // 0x74
    hkReal m_offGain;                               // 0x78
    hkReal m_onLeadIn;                              // 0x7c
    hkReal m_offLeadIn;                             // 0x80
    hkReal m_initialHeadingOffset;                  // 0x84
    hkReal m_initialPitchOffset;                    // 0x88
    hkReal m_initialGain;                           // 0x8c
    hkBool m_allowSourceBonePoseCapture;            // 0x90
    hkReal m_sourceBonePoseCaptureBlendGain;        // 0x94
    int m_useCurrentSourceBonePoseEventId;          // 0x98
    hkBool m_counteractSourceBoneWorldSpaceDelta;   // 0x9c
    int m_snapToTargetEventId;                      // 0xa0
    hkReal m_directAtCameraX;                       // 0xa4
    hkReal m_directAtCameraY;                       // 0xa8
    hkReal m_directAtCameraZ;                       // 0xac
    hkBool m_drawDebugInfo;                         // 0xb0
    hkBool m_active;                                // 0xb1
    hkReal m_currentHeadingOffset;                  // 0xb4
    hkReal m_currentPitchOffset;                    // 0xb8
    hkReal m_currentGain;                           // 0xbc
    hkBool m_firstModify;                           // 0xc0
    hkReal m_headingOffset;                         // 0xc4
    hkReal m_pitchOffset;                           // 0xc8
    hkBool m_buseSourceBonePoseCapture;             // 0xcc
    hkReal m_sourceBonePoseGain;                    // 0xd0
    hkQsTransformf m_sourceBonePoseCapture;         // 0xe0
    hkQsTransformf m_sourceBonePose;                // 0x110
    hkVector4f m_sourceBoneDirWS;                   // 0x140
    hkBool m_snapToTarget;                          // 0x150
    hkReal m_timeStep;                              // 0x154
    hkBool m_directAtTarget;                        // 0x158
    hkVector4f m_targetLocation;                    // 0x160
    hkQsTransformf m_worldTransform;                // 0x170
    hkArray<hkInt16> m_boneChainIndices;            // 0x1a0
};

class BGSGamebryoSequenceGenerator : public hkbGenerator {
public:
    // Q14: our inline accessor; the float is read before the name is built
    float GetTime() const { return m_fTime; }

    char* m_pSequence;                              // 0x88
    hkInt8 m_eBlendModeFunction;                    // 0x90
    hkReal m_fPercent;                              // 0x94
    hkInt8 m_eUseTimePercentage;                    // 0x98
    hkReal m_fTimePercent;                          // 0x9c
    hkArray<BGSGamebryoSequenceTrigger> m_events;   // 0xa0
    hkReal m_fTime;                                 // 0xb0
    hkBool m_bDelayedActivate;                      // 0xb4
    hkBool m_bLooping;                              // 0xb5
};

class BSLimbIKModifier : public hkbModifier {
public:
    hkReal m_limitAngleDegrees;   // 0x58
    hkReal m_currentAngle;        // 0x5c
    hkInt16 m_startBoneIndex;     // 0x60
    hkInt16 m_endBoneIndex;       // 0x62
    hkReal m_gain;                // 0x64
    hkReal m_boneRadius;          // 0x68
    hkReal m_castOffset;          // 0x6c
    hkReal m_timeStep;            // 0x70
    char* m_pSkeletonMemory;      // 0x78
};

struct BSLookAtModifierBoneData {
    hkInt16 m_index;                          // 0x0
    hkVector4f m_fwdAxisLS;                   // 0x10
    hkVector4f m_upAxisLS;                    // 0x20
    hkBool m_specifyAxesByColor;              // 0x30
    hkInt8 m_forwardAxisColor;                // 0x31
    hkInt8 m_upAxisColor;                     // 0x32
    hkReal m_limitAngleDegrees;               // 0x34
    hkReal m_limitAngleDegreesLeft;           // 0x38
    hkReal m_limitAngleDegreesRight;          // 0x3c
    hkReal m_limitAngleDegreesUp;             // 0x40
    hkReal m_limitAngleDegreesDown;           // 0x44
    hkReal m_onGain;                          // 0x48
    hkReal m_offGain;                         // 0x4c
    hkReal m_onLeadIn;                        // 0x50
    hkReal m_offLeadIn;                       // 0x54
    hkBool m_rotateAboutAxes;                 // 0x58
    hkBool m_enabled;                         // 0x59
    hkBool m_drawDebugInfo;                   // 0x5a
    hkVector4f m_axisFwdLS;                   // 0x60
    hkVector4f m_axisUpLS;                    // 0x70
    hkVector4f m_axisSideLS;                  // 0x80
    hkVector4f m_currentFwdAxisLS;            // 0x90
    hkQuaternionf m_currentRotMS;             // 0xa0
    hkReal m_currentGain;                     // 0xb0
    hkQsTransformf m_defaultRefTransformMS;   // 0xc0
    hkQsTransformf m_defaultRefTransformLS;   // 0xf0
    hkReal m_defaultOffsetFwd;                // 0x120
    hkReal m_defaultOffsetVert;               // 0x124
    hkQsTransformf m_customRefTransformMS;    // 0x130
    hkQsTransformf m_customRefTransformLS;    // 0x160
    hkReal m_customOffsetFwd;                 // 0x190
    hkReal m_customOffsetVert;                // 0x194
    hkQsTransformf m_currentRefTransformMS;   // 0x1a0
    hkQsTransformf m_currentRefTransformLS;   // 0x1d0
    hkReal m_currentOffsetFwd;                // 0x200
    hkReal m_currentOffsetVert;               // 0x204
};

class BSLookAtModifier : public hkbModifier {
public:
    hkBool m_additive;                              // 0x58
    hkBool m_clampAdditive;                         // 0x59
    hkInt8 m_target;                                // 0x5a
    hkBool m_HeadTrackingOn1;                       // 0x5b
    hkBool m_HeadTrackingOn2;                       // 0x5c
    hkInt8 m_characterType;                         // 0x5d
    BSLookAtModifierBoneData m_rootBone;            // 0x60
    hkArray<BSLookAtModifierBoneData> m_bones;      // 0x270
    hkArray<BSLookAtModifierBoneData> m_eyeBones;   // 0x280
    hkBool m_useIndividualLimitAngles;              // 0x290
    hkReal m_limitAngleThresholdDegrees;            // 0x294
    hkBool m_continueLookOutsideOfLimit;            // 0x298
    hkReal m_onGain;                                // 0x29c
    hkReal m_offGain;                               // 0x2a0
    hkReal m_onLeadIn;                              // 0x2a4
    hkReal m_offLeadIn;                             // 0x2a8
    hkBool m_useBoneGains;                          // 0x2ac
    hkReal m_refPoseBlendGain;                      // 0x2b0
    int m_restoreDefaultRefPosEventId;              // 0x2b4
    hkVector4f m_targetLocation;                    // 0x2c0
    hkBool m_targetOutsideLimits;                   // 0x2d0
    hkbEventProperty m_targetOutOfLimitEvent;       // 0x2d8
    int m_snapToTargetEventId;                      // 0x2e8
    hkBool m_lookActive;                            // 0x2ec
    hkBool m_modificationActive;                    // 0x2ed
    hkReal m_lookAtCameraX;                         // 0x2f0
    hkReal m_lookAtCameraY;                         // 0x2f4
    hkReal m_lookAtCameraZ;                         // 0x2f8
    hkBool m_drawDebugInfo;                         // 0x2fc
    hkBool m_prevLookAtTarget;                      // 0x2fd
    hkBool m_targetOutsideLimitsPrev;               // 0x2fe
    hkBool m_buseCustomRefPose;                     // 0x2ff
    hkReal m_refPoseGain;                           // 0x300
    hkBool m_snapToTarget;                          // 0x304
    hkReal m_timeStep;                              // 0x308
    hkBool m_curLookAtTarget;                       // 0x30c
    hkVector4f m_curTargetLocation;                 // 0x310
    hkBool m_ballBonesValid;                        // 0x320
};

class BSPassByTargetTriggerModifier : public hkbModifier {
public:
    hkVector4f m_targetPosition;       // 0x60
    hkReal m_radius;                   // 0x70
    hkVector4f m_movementDirection;    // 0x80
    hkbEventProperty m_triggerEvent;   // 0x90
    bool m_targetPassed;               // 0xa0
};

class BSTimerModifier : public hkbModifier {
public:
    hkReal m_alarmTimeSeconds;       // 0x58
    hkbEventProperty m_alarmEvent;   // 0x60
    hkBool m_resetAlarm;             // 0x70
    hkReal m_secondsElapsed;         // 0x74
};

class BSTweenerModifier : public hkbModifier {
public:
    hkBool m_tweenPosition;            // 0x58
    hkBool m_tweenRotation;            // 0x59
    hkBool m_useTweenDuration;         // 0x5a
    hkReal m_tweenDuration;            // 0x5c
    hkVector4f m_targetPosition;       // 0x60
    hkQuaternionf m_targetRotation;    // 0x70
    hkReal m_duration;                 // 0x80
    hkQsTransformf m_startTransform;   // 0x90
    hkReal m_time;                     // 0xc0
};

class BSLimbCycleModifier : public hkbModifier {
public:
    hkRefPtr<hkbBoneIndexArray> m_limbBoneIndexA;   // 0x58
    hkbEventProperty m_EventCycleLeft;              // 0x60
    hkbEventProperty m_EventCycleRight;             // 0x70
    hkbEventProperty m_EventCycleReset;             // 0x80
    hkArray<hkArray<hkInt16>> m_boneChainIndexA;    // 0x90
    hkInt16 m_iFrontIndex;                          // 0xa0
};

class hkbBlenderGenerator : public hkbGenerator {
public:
    struct ChildInternalState;

    hkReal m_referencePoseWeightThreshold;                                       // 0x88
    hkReal m_blendParameter;                                                     // 0x8c
    hkReal m_minCyclicBlendParameter;                                            // 0x90
    hkReal m_maxCyclicBlendParameter;                                            // 0x94
    hkInt16 m_indexOfSyncMasterChild;                                            // 0x98
    hkInt16 m_flags;                                                             // 0x9a
    hkBool m_subtractLastChild;                                                  // 0x9c
    hkArray<hkbBlenderGeneratorChild*> m_children;                               // 0xa0
    hkArray<hkbBlenderGenerator::ChildInternalState> m_childrenInternalStates;   // 0xb0
    hkArray<hkInt16> m_sortedChildren;                                           // 0xc0
    hkReal m_endIntervalWeight;                                                  // 0xd0
    int m_numActiveChildren;                                                     // 0xd4
    hkInt16 m_beginIntervalIndex;                                                // 0xd8
    hkInt16 m_endIntervalIndex;                                                  // 0xda
    hkBool m_initSync;                                                           // 0xdc
    hkBool m_doSubtractiveBlend;                                                 // 0xdd
};

class hkbPoseMatchingGenerator : public hkbBlenderGenerator {
public:
    hkQuaternionf m_worldFromModelRotation;          // 0xe0
    hkReal m_blendSpeed;                             // 0xf0
    hkReal m_minSpeedToSwitch;                       // 0xf4
    hkReal m_minSwitchTimeNoError;                   // 0xf8
    hkReal m_minSwitchTimeFullError;                 // 0xfc
    int m_startPlayingEventId;                       // 0x100
    int m_startMatchingEventId;                      // 0x104
    hkInt16 m_rootBoneIndex;                         // 0x108
    hkInt16 m_otherBoneIndex;                        // 0x10a
    hkInt16 m_anotherBoneIndex;                      // 0x10c
    hkInt16 m_pelvisIndex;                           // 0x10e
    hkInt8 m_mode;                                   // 0x110
    int m_currentMatch;                              // 0x114
    int m_bestMatch;                                 // 0x118
    hkReal m_timeSinceBetterMatch;                   // 0x11c
    hkReal m_error;                                  // 0x120
    hkBool m_resetCurrentMatchLocalTime;             // 0x124
    hkaPoseMatchingUtility* m_poseMatchingUtility;   // 0x128
};

class hkbPoseMatchingGeneratorInternalState : public hkReferencedObject {
public:
    hkbPoseMatchingGeneratorInternalState() {}
    int m_currentMatch;                    // 0x10
    int m_bestMatch;                       // 0x14
    hkReal m_timeSinceBetterMatch;         // 0x18
    hkReal m_error;                        // 0x1c
    hkBool m_resetCurrentMatchLocalTime;   // 0x20
};

class hkbLayer : public hkbBindable {
public:
    hkbGenerator* m_generator;                    // 0x30
    hkReal m_weight;                              // 0x38
    hkRefPtr<hkbBoneWeightArray> m_boneWeights;   // 0x40
    hkReal m_fadeInDuration;                      // 0x48
    hkReal m_fadeOutDuration;                     // 0x4c
    int m_onEventId;                              // 0x50
    int m_offEventId;                             // 0x54
    hkBool m_onByDefault;                         // 0x58
    hkBool m_useMotion;                           // 0x59
    hkBool m_forceFullFadeDurations;              // 0x5a
};

class hkbLayerGenerator : public hkbGenerator {
public:
    struct LayerInternalState {
        enum FadingState { FADING_STATE_NONE, FADING_STATE_IN, FADING_STATE_OUT };

        hkReal m_weight;                             // 0x0
        hkReal m_timeElapsed;                        // 0x4
        hkReal m_onFraction;                         // 0x8
        hkEnum<FadingState, hkInt8> m_fadingState;   // 0xc
        hkBool m_useMotion;                          // 0xd
        hkBool m_syncNextFrame;                      // 0xe
        hkBool m_isActive;                           // 0xf
    };

    hkArray<hkbLayer*> m_layers;                         // 0x88
    hkInt16 m_indexOfSyncMasterChild;                    // 0x98
    hkUint16 m_flags;                                    // 0x9a
    int m_numActiveLayers;                               // 0x9c
    hkArray<LayerInternalState> m_layerInternalStates;   // 0xa0
    hkBool m_initSync;                                   // 0xb0
};

class hkbManualSelectorGenerator : public hkbGenerator {
public:
    hkArray<hkbGenerator*> m_generators;                                  // 0x88
    hkInt16 m_selectedGeneratorIndex;                                     // 0x98
    hkRefPtr<hkbCustomIdSelector> m_indexSelector;                        // 0xa0
    hkBool m_selectedIndexCanChangeAfterActivate;                         // 0xa8
    hkbTransitionEffect* m_generatorChangedTransitionEffect;              // 0xb0
    hkInt16 m_currentGeneratorIndex;                                      // 0xb8
    hkInt16 m_generatorIndexAtActivate;                                   // 0xba
    hkArray<hkbStateMachine::ActiveTransitionInfo> m_activeTransitions;   // 0xc0
};

struct hkbGeneratorOutputTrackMasterHeader {
    int m_numBytes;     // 0x0
    int m_numTracks;    // 0x4
    char m_unused[8];   // 0x8
};

struct hkbGeneratorOutputTrackHeader {
    hkInt16 m_capacity;           // 0x0
    hkInt16 m_numData;            // 0x2
    hkInt16 m_dataOffset;         // 0x4
    hkInt16 m_elementSizeBytes;   // 0x6
    hkReal m_onFraction;          // 0x8
    hkInt8 m_flags;               // 0xc
    hkInt8 m_type;                // 0xd
};

struct hkbGeneratorOutput::Tracks {
    hkbGeneratorOutputTrackMasterHeader m_masterHeader;   // 0x0
    hkbGeneratorOutputTrackHeader m_trackHeaders[1];      // 0x10
};

class hkbCharacter : public hkReferencedObject {
public:
    hkArray<hkbCharacter*> m_nearbyCharacters;                            // 0x10
    hkUlong m_userData;                                                   // 0x20
    hkInt16 m_currentLod;                                                 // 0x28
    hkInt16 m_numTracksInLod;                                             // 0x2a
    hkbGeneratorOutput* m_generatorOutput;                                // 0x30
    hkStringPtr m_name;                                                   // 0x38
    hkRefPtr<hkbRagdollDriver> m_ragdollDriver;                           // 0x40
    hkRefPtr<hkbRagdollInterface> m_ragdollInterface;                     // 0x48
    hkRefPtr<hkbCharacterControllerDriver> m_characterControllerDriver;   // 0x50
    hkRefPtr<hkbFootIkDriver> m_footIkDriver;                             // 0x58
    hkRefPtr<hkbHandIkDriver> m_handIkDriver;                             // 0x60
    hkRefPtr<hkbDockingDriver> m_dockingDriver;                           // 0x68
    hkRefPtr<hkReferencedObject> m_aiControlDriver;                       // 0x70
    hkRefPtr<hkbCharacterSetup> m_setup;                                  // 0x78
    hkRefPtr<hkbBehaviorGraph> m_behaviorGraph;                           // 0x80
    hkRefPtr<hkbProjectData> m_projectData;                               // 0x88
    hkRefPtr<hkbAnimationBindingSet> m_animationBindingSet;               // 0x90
    hkbSpatialQueryInterface* m_spatialQueryInterface;                    // 0x98
    hkbWorld* m_world;                                                    // 0xa0
    hkArray<hkaBoneAttachment*> m_boneAttachments;                        // 0xa8
    hkbEventQueue* m_eventQueue;                                          // 0xb8
    void* m_characterLuaState;                                            // 0xc0
    hkbProjectAssetManager* m_assetManager;                               // 0xc8
    int m_capabilities;                                                   // 0xd0
    int m_effectiveCapabilities;                                          // 0xd4
};

struct SubgraphIdentifier;
extern void SubgraphIdentifier_ctor_BSSubGraphDataTypes(SubgraphIdentifier* apIdentifier);   // SubgraphIdentifier's constructor (no name in the map)
struct SubgraphIdentifier {
    SubgraphIdentifier() { SubgraphIdentifier_ctor_BSSubGraphDataTypes(this); }
    uint64_t ulIdentifier;
};

class BShkbAnimationGraph;
class BSBehaviorGraphSwapSingleton {
public:
    bool GetSubGraphID(BShkbAnimationGraph& arAnimationGraph, unsigned __int64 auiRootSubGraph,
                       SubgraphIdentifier& arIdentifier);
};
extern BSBehaviorGraphSwapSingleton* BSTSingletonSDMBase_pinstanceS_BSBehaviorGraphSwapSingleton;   // the singleton's instance pointer

namespace BSBehaviorGraphSwapUtils {
    hkbStateMachine& GetTemplateStateMachine();
    bool GetIDForContext(const hkbContext& arContext, SubgraphIdentifier& arIdentifier);
}
namespace BShkbAnimationGraphHelpers {
    BShkbAnimationGraph* GetGraphFromRootBehavior(const hkbBehaviorGraph& arRootBehavior);
}

template <class T, unsigned int N>
class FixedLengthMemoryManagementPol {
public:
    T pMemberString[N];   // 0x0
};

template <class T, unsigned int N, template <class, unsigned int> class MemoryPolicy>
class BSStringT : public MemoryPolicy<T, N> {
public:
    BSStringT() : pString(0), sLen(0), sMaxLen(0) {}
    ~BSStringT() {
        if (pString)
            pString = 0;
    }
    const T* QString() const { return pString ? pString : ""; }

    T* pString;               // 0x108
    unsigned short sLen;      // 0x110
    unsigned short sMaxLen;   // 0x112
};

template <unsigned int N>
class BSStaticStringT : public BSStringT<char, N, FixedLengthMemoryManagementPol> {};

// Q14: an inline function-local static, as the guarded initialization at each use shows.
inline const BSFixedString& BSShaderDataEmptyPath() {
    static BSFixedString empty("");
    return empty;
}

// hkbContext's constructor and destructor are not declared by the shared header: called by address.
extern void hkbContext_ctor_hkbCharacter(hkbContext* apContext, hkbCharacter* apCharacter, hkbPhysicsInterface* apPhysicsInterface,
                          hkbAttachmentManager* apAttachmentManager);
extern void hkbContext_dtor(hkbContext* apContext);
// hkbPoseMatchingGenerator::staticClass (no name in the map)
extern const hkClass& hkbPoseMatchingGenerator_staticClass();

template <class T1, class T2>
struct BSTTuple {
    __forceinline BSTTuple(const T1& aFirst, const T2& aSecond) : First(aFirst), Second(aSecond) {}
    __forceinline BSTTuple(const BSTTuple& aRhs) : First(aRhs.First), Second(aRhs.Second) {}
    T1 First;
    T2 Second;
};

struct BSTObjectArenaScrapAlloc : public BSTObjectArenaScrapAllocBase {};

template <class T, class Allocator, unsigned int N>
class BSTObjectArena : public Allocator {
public:
    // Q14: Push is our name for the inlined Add; __forceinline here and on the copy constructors below because the
    // game inlines them all in this 9 KB body.
    __forceinline void Push(const T& aItem) {
        void* pItem = Reserve();
        if (pItem)
            new (pItem) T(aItem);
    }
    template <class K, class V>
    __forceinline void Push(const K& aKey, const V& aValue) {
        void* pItem = Reserve();
        if (pItem)
            new (pItem) T(aKey, aValue);
    }
    template <class A1, class A2>
    unsigned int Add(A1 aP0, A2 aP1);
    template <class A1, class A2, class A3>
    unsigned int Add(A1 aP0, A2 aP1, A3 aP2);
    unsigned int QSize() const { return Size; }

private:
    void* Reserve();
    struct Page {
        char cBuffer[N * sizeof(T)];
        Page* pNext;
    };

    Page* pHead;          // 0x8
    Page** ppTail;        // 0x10
    Page* pCurr;          // 0x18
    Page* pAvail;         // 0x20
    char* pCurrAddPos;    // 0x28
    char* pCurrHeadPos;   // 0x30
    unsigned int Size;    // 0x38
};

// The scrap instantiation's members; the copy constructor stays out of line (0x14162fbb0).
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    explicit BSTArray(unsigned int auiCount) {
        InitialReserve(BSTArrayAllocatorFunctor<Allocator>(this), auiCount, sizeof(T));
    }
    BSTArray(const BSTArray& arRhs);
    ~BSTArray() {
        if (this->QBuffer()) {
            this->Deallocate();
            size = 0;
        }
    }
    __forceinline unsigned int Add(const T& arItem) {
        unsigned int uiIndex =
            AddUninitialized(BSTArrayAllocatorFunctor<Allocator>(this), this->QAllocSize(), sizeof(T));
        if (uiIndex != 0xffffffff)
            new (static_cast<T*>(this->QBuffer()) + uiIndex) T(arItem);
        return uiIndex;
    }
};

namespace BShkbUtils {
    struct SavedStateMachineData {
        SavedStateMachineData(const char* apStateName, const SubgraphIdentifier& aSubgraph, int aiStateId,
                              unsigned short ausFirstTransition, unsigned short ausNumTransitions,
                              unsigned short ausFirstInterval, unsigned short ausNumIntervals)
            : ActiveStateName(apStateName),
              ActiveSubgraphIdentifier(aSubgraph),
              iActiveStateID(aiStateId),
              usActiveTransitionInfoArrayIndex(ausFirstTransition),
              usNumActiveTransitions(ausNumTransitions),
              usIntervalTransitionInfoArrayIndex(ausFirstInterval),
              usNumIntervalTransitions(ausNumIntervals) {}
        BSFixedString ActiveStateName;                       // 0x0
        SubgraphIdentifier ActiveSubgraphIdentifier;         // 0x8
        int iActiveStateID;                                  // 0x10
        unsigned short usActiveTransitionInfoArrayIndex;     // 0x14
        unsigned short usNumActiveTransitions;               // 0x16
        unsigned short usIntervalTransitionInfoArrayIndex;   // 0x18
        unsigned short usNumIntervalTransitions;             // 0x1a
    };

    struct SavedActiveTransitionInfo {
        SavedActiveTransitionInfo()
            : iToStateID(-1),
              TimeInTransition(0.0f),
              sStateMachineTransitionHeldID(-1),
              usTransitionIndex(0xffff),
              sFromStateIndex(-1),
              bGlobalTransition(false),
              bApplySelfTransition(false) {}
        __forceinline SavedActiveTransitionInfo(const SavedActiveTransitionInfo& arRhs)
            : StateMachineTransitionHeldIdentifier(arRhs.StateMachineTransitionHeldIdentifier),
              FromStateName(arRhs.FromStateName),
              FromStateIdentifier(arRhs.FromStateIdentifier),
              ToStateName(arRhs.ToStateName),
              ToStateIdentifier(arRhs.ToStateIdentifier),
              StateMachineTransitionHeldName(arRhs.StateMachineTransitionHeldName),
              EventName(arRhs.EventName),
              iToStateID(arRhs.iToStateID),
              TimeInTransition(arRhs.TimeInTransition),
              sStateMachineTransitionHeldID(arRhs.sStateMachineTransitionHeldID),
              usTransitionIndex(arRhs.usTransitionIndex),
              sFromStateIndex(arRhs.sFromStateIndex),
              bGlobalTransition(arRhs.bGlobalTransition),
              bApplySelfTransition(arRhs.bApplySelfTransition) {}
        SubgraphIdentifier StateMachineTransitionHeldIdentifier;   // 0x0
        BSFixedString FromStateName;                               // 0x8
        SubgraphIdentifier FromStateIdentifier;                    // 0x10
        BSFixedString ToStateName;                                 // 0x18
        SubgraphIdentifier ToStateIdentifier;                      // 0x20
        BSFixedString StateMachineTransitionHeldName;              // 0x28
        BSFixedString EventName;                                   // 0x30
        int iToStateID;                                            // 0x38
        float TimeInTransition;                                    // 0x3c
        short sStateMachineTransitionHeldID;                       // 0x40
        unsigned short usTransitionIndex;                          // 0x42
        short sFromStateIndex;                                     // 0x44
        bool bGlobalTransition;                                    // 0x46
        bool bApplySelfTransition;                                 // 0x47
    };

    struct SavedIntervalTransitionInfo;

    struct ClipGeneratorSaveData {
        ClipGeneratorSaveData(const BSFixedString& arAnimationName, float afLocalTime)
            : sAnimationFileName(arAnimationName), fClipLocalTime(afLocalTime) {}
        BSFixedString sAnimationFileName;   // 0x0
        float fClipLocalTime;               // 0x8
    };

    struct SavedHavokVectorData {
        char VectorData[16];   // 0x0
    };
    struct SavedHavokQuaternionData {
        char QuaternionData[16];   // 0x0
    };
    struct SavedHavokQsTransformData {
        char TransformData[48];   // 0x0
    };

    struct SavedDirectAtModifierData {
        SavedDirectAtModifierData(bool abFirstModify, float afHeadingOffset, float afPitchOffset,
                                  bool abUseSourceBonePoseCapture, float afSourceBonePoseGain,
                                  const hkQsTransformf& arSourceBonePoseCapture, const hkQsTransformf& arSourceBonePose,
                                  const hkVector4f& arSourceBoneDirWS, bool abSnapToTarget)
            : bFirstModify(abFirstModify),
              fHeadingOffset(afHeadingOffset),
              fPitchOffset(afPitchOffset),
              bUseSourceBonePoseCapture(abUseSourceBonePoseCapture),
              fSourceBonePoseGain(afSourceBonePoseGain) {
            memcpy_s(&SourceBonePoseCapture, sizeof(SourceBonePoseCapture), &arSourceBonePoseCapture,
                     sizeof(SourceBonePoseCapture));
            memcpy_s(&SourceBonePose, sizeof(SourceBonePose), &arSourceBonePose, sizeof(SourceBonePose));
            memcpy_s(&SourceBoneDirWS, sizeof(SourceBoneDirWS), &arSourceBoneDirWS, sizeof(SourceBoneDirWS));
            SnapToTarget = abSnapToTarget;
        }
        bool bFirstModify;                                 // 0x0
        float fHeadingOffset;                              // 0x4
        float fPitchOffset;                                // 0x8
        bool bUseSourceBonePoseCapture;                    // 0xc
        float fSourceBonePoseGain;                         // 0x10
        SavedHavokQsTransformData SourceBonePoseCapture;   // 0x14
        SavedHavokQsTransformData SourceBonePose;          // 0x44
        SavedHavokVectorData SourceBoneDirWS;              // 0x74
        bool SnapToTarget;                                 // 0x84
    };

    struct SavedLookAtModifierBoneData {
        SavedLookAtModifierBoneData(const hkVector4f& arCurrentFwdAxisLS, const hkQuaternionf& arCurrentRotMS,
                                    float afCurrentGain, float afDefaultOffsetFwd, float afDefaultOffsetVert,
                                    const hkQsTransformf& arCustomRefTransformMS,
                                    const hkQsTransformf& arCustomRefTransformLS, float afCustomOffsetFwd,
                                    float afCustomOffsetVert, const hkQsTransformf& arCurrentRefTransformMS,
                                    const hkQsTransformf& arCurrentRefTransformLS, float afCurrentOffsetFwd,
                                    float afCurrentOffsetVert);
        SavedHavokVectorData CurrentFwdAxisLS;             // 0x0
        SavedHavokQuaternionData CurrentRotMS;             // 0x10
        float fCurrentGain;                                // 0x20
        float fDefaultOffsetFwd;                           // 0x24
        float fDefaultOffsetVert;                          // 0x28
        SavedHavokQsTransformData CustomRefTransformMS;    // 0x2c
        SavedHavokQsTransformData CustomRefTransformLS;    // 0x5c
        float fCustomOffsetFwd;                            // 0x8c
        float fCustomOffsetVert;                           // 0x90
        SavedHavokQsTransformData CurrentRefTransformMS;   // 0x94
        SavedHavokQsTransformData CurrentRefTransformLS;   // 0xc4
        float fCurrentOffsetFwd;                           // 0xf4
        float fCurrentOffsetVert;                          // 0xf8
    };

    typedef BSTArray<SavedLookAtModifierBoneData, BSScrapArrayAllocator> SavedLookAtModifierBoneDataArray;

    struct SavedLookAtModifierData {
        SavedLookAtModifierData(bool abPrevLookAtTarget, bool abTargetOutsideLimitsPrev, bool abUseCustomRefPose,
                                float afRefPoseGain, bool abSnapToTarget,
                                const SavedLookAtModifierBoneDataArray& arBones,
                                const SavedLookAtModifierBoneDataArray& arEyeBones)
            : bPrevLookAtTarget(abPrevLookAtTarget),
              bTargetOutsideLimitsPrev(abTargetOutsideLimitsPrev),
              bUseCustomRefPose(abUseCustomRefPose),
              fRefPoseGain(afRefPoseGain),
              bSnapToTarget(abSnapToTarget),
              bonesA(arBones),
              eyeBonesA(arEyeBones) {}
        __forceinline SavedLookAtModifierData(const SavedLookAtModifierData& arRhs)
            : bPrevLookAtTarget(arRhs.bPrevLookAtTarget),
              bTargetOutsideLimitsPrev(arRhs.bTargetOutsideLimitsPrev),
              bUseCustomRefPose(arRhs.bUseCustomRefPose),
              fRefPoseGain(arRhs.fRefPoseGain),
              bSnapToTarget(arRhs.bSnapToTarget),
              bonesA(arRhs.bonesA),
              eyeBonesA(arRhs.eyeBonesA) {}
        bool bPrevLookAtTarget;                       // 0x0
        bool bTargetOutsideLimitsPrev;                // 0x1
        bool bUseCustomRefPose;                       // 0x2
        float fRefPoseGain;                           // 0x4
        bool bSnapToTarget;                           // 0x8
        SavedLookAtModifierBoneDataArray bonesA;      // 0x10
        SavedLookAtModifierBoneDataArray eyeBonesA;   // 0x30
    };

    struct SavedTweenerModifierData {
        SavedTweenerModifierData() : fDuration(0.0f), fTime(0.0f) {}
        SavedHavokQsTransformData CurrentTransform;   // 0x0
        SavedHavokQsTransformData StartTransform;     // 0x30
        float fDuration;                              // 0x60
        float fTime;                                  // 0x64
    };

    struct SavedPoseMatchingGenData {
        SavedPoseMatchingGenData(int aiCurrentMatch, int aiBestMatch, float afTimeSinceBetterMatch, float afError,
                                 short asMode, bool abResetCurrentMatchLocalTime)
            : iCurrentMatch(aiCurrentMatch),
              iBestMatch(aiBestMatch),
              fTimeSinceBetterMatch(afTimeSinceBetterMatch),
              fError(afError),
              sMode(asMode),
              bResetCurrentMatchLocalTime(abResetCurrentMatchLocalTime) {}
        int iCurrentMatch;                  // 0x0
        int iBestMatch;                     // 0x4
        float fTimeSinceBetterMatch;        // 0x8
        float fError;                       // 0xc
        short sMode;                        // 0x10
        bool bResetCurrentMatchLocalTime;   // 0x12
    };

    struct SavedLayerData;
    struct SavedSyncClipGenData;

    struct SavedLayerGeneratorData {
        unsigned int LayerStartIndex;   // 0x0
        unsigned int NumberOfLayers;    // 0x4
    };

    struct SavedManualSelectorGeneratorData {
        SavedManualSelectorGeneratorData(const BSFixedString& arGeneratorName, short asSelectedIndex,
                                         unsigned short ausFirstTransition, unsigned short ausNumTransitions)
            : CurrentGeneratorName(arGeneratorName),
              CurrentGeneratorIndex(asSelectedIndex),
              ActiveTransitionInfoArrayIndex(ausFirstTransition),
              NumActiveTransitions(ausNumTransitions) {}
        BSFixedString CurrentGeneratorName;              // 0x0
        short CurrentGeneratorIndex;                     // 0x8
        unsigned short ActiveTransitionInfoArrayIndex;   // 0xa
        unsigned short NumActiveTransitions;             // 0xc
    };

    struct DataToSave {
        BSTObjectArena<BSTTuple<BSFixedString, SavedStateMachineData>, BSTObjectArenaScrapAlloc, 32>
            StateMachineData;                                                                                    // 0x0
        BSTObjectArena<BSTTuple<BSFixedString, ClipGeneratorSaveData>, BSTObjectArenaScrapAlloc, 32> ClipData;   // 0x40
        BSTObjectArena<BSTTuple<BSFixedString, float>, BSTObjectArenaScrapAlloc, 32> GamebryoSequenceData;       // 0x80
        BSTObjectArena<BSTTuple<BSFixedString, bool>, BSTObjectArenaScrapAlloc, 32> EventDrivenModifierData;     // 0xc0
        BSTObjectArena<SavedActiveTransitionInfo, BSTObjectArenaScrapAlloc, 32> ActiveTransitionDataA;       // 0x100
        BSTObjectArena<SavedIntervalTransitionInfo, BSTObjectArenaScrapAlloc, 32> IntervalTransitionDataA;   // 0x140
        BSTObjectArena<BSTTuple<BSFixedString, float>, BSTObjectArenaScrapAlloc, 32> TimerModifierData;      // 0x180
        BSTObjectArena<BSTTuple<BSFixedString, float>, BSTObjectArenaScrapAlloc, 32> LimbIKModifierData;     // 0x1c0
        BSTObjectArena<BSTTuple<BSFixedString, SavedLookAtModifierData>, BSTObjectArenaScrapAlloc, 32>
            LookAtModifierData;   // 0x200
        BSTObjectArena<BSTTuple<BSFixedString, bool>, BSTObjectArenaScrapAlloc, 32>
            PassByTargetTriggerModifierData;   // 0x240
        BSTObjectArena<BSTTuple<BSFixedString, SavedTweenerModifierData>, BSTObjectArenaScrapAlloc, 32>
            TweenerModifierData;   // 0x280
        BSTObjectArena<BSTTuple<BSFixedString, SavedSyncClipGenData>, BSTObjectArenaScrapAlloc, 32>
            SyncClipGeneratorData;   // 0x2c0
        BSTObjectArena<BSTTuple<BSFixedString, SavedPoseMatchingGenData>, BSTObjectArenaScrapAlloc, 32>
            PoseMatchGeneratorData;   // 0x300
        BSTObjectArena<BSTTuple<BSFixedString, SavedDirectAtModifierData>, BSTObjectArenaScrapAlloc, 32>
            DirectAtModifierData;   // 0x340
        BSTObjectArena<BSTTuple<BSFixedString, SavedLayerGeneratorData>, BSTObjectArenaScrapAlloc, 32>
            LayerGeneratorData;                                                                               // 0x380
        BSTObjectArena<SavedLayerData, BSTObjectArenaScrapAlloc, 32> LayerData;                               // 0x3c0
        BSTObjectArena<BSTTuple<BSFixedString, short>, BSTObjectArenaScrapAlloc, 32> LimbCycleModifierData;   // 0x400
        BSTObjectArena<BSTTuple<BSFixedString, SavedManualSelectorGeneratorData>, BSTObjectArenaScrapAlloc, 32>
            ManualSelectorGeneratorData;   // 0x440
    };

    void CreateBehaviorPrependedName(const hkbBehaviorGraph* apUpdateGraph, const hkStringPtr& arStringName,
                                     BSStaticStringT<260>& arBehaviorStateString);
    void CollectSaveInformation(hkbCharacter& arCharacter, bool abSaveClipInfo, DataToSave& arData);
}

// The game keeps these two tuple constructors out of line.
template <>
BSTTuple<BSFixedString, BShkbUtils::SavedDirectAtModifierData>::BSTTuple(
    const BSFixedString& aFirst, const BShkbUtils::SavedDirectAtModifierData& aSecond);
template <>
BSTTuple<BSFixedString, BShkbUtils::SavedDirectAtModifierData>::BSTTuple(const BSTTuple& aRhs);
template <>
BSTTuple<BSFixedString, BShkbUtils::SavedTweenerModifierData>::BSTTuple(
    const BSFixedString& aFirst, const BShkbUtils::SavedTweenerModifierData& aSecond);
template <>
BSTTuple<BSFixedString, BShkbUtils::SavedTweenerModifierData>::BSTTuple(const BSTTuple& aRhs);

// `anonymous namespace'::CreateIntervalSaveInformation (its namespace hash cannot be reproduced: bound by address)
extern unsigned int CreateIntervalSaveInformation(
    const hkbBehaviorGraph& arLocalBehavior, const hkbStateMachine& arStateMachine,
    BSTObjectArena<BShkbUtils::SavedIntervalTransitionInfo, BSTObjectArenaScrapAlloc, 32>& arIntervalDataA);

// Q14: the four inline helpers below are ours; the game inlines this code at each use.
static __forceinline void GetStateSubgraphID(const hkbBehaviorGraph& arRootBehavior,
                                             const hkbStateMachine& arStateMachine, int aiStateIndex,
                                             SubgraphIdentifier& arIdentifier) {
    if (aiStateIndex > 0 && aiStateIndex < arStateMachine.m_states.getSize()) {
        BShkbAnimationGraph* pAnimationGraph = BShkbAnimationGraphHelpers::GetGraphFromRootBehavior(arRootBehavior);
        hkbNode* pGenerator = arStateMachine.m_states[aiStateIndex]->m_generator;
        const hkbBehaviorGraph* pSubBehavior = (pGenerator && pGenerator->m_type == HKB_NODE_TYPE_BEHAVIOR_GRAPH)
                                                   ? static_cast<hkbBehaviorGraph*>(pGenerator)
                                                   : 0;
        if (pAnimationGraph && pSubBehavior)
            BSTSingletonSDMBase_pinstanceS_BSBehaviorGraphSwapSingleton->GetSubGraphID(*pAnimationGraph, pSubBehavior->m_userData, arIdentifier);
    }
}

static __forceinline void SetStateName(BSFixedString& arName, const hkbStateMachine& arStateMachine, int aiStateIndex) {
    if (aiStateIndex >= 0 && aiStateIndex < arStateMachine.m_states.getSize())
        arName = BSFixedString(arStateMachine.m_states[aiStateIndex]->m_name.cString());
}

static __forceinline const hkArray<hkbStateMachine::TransitionInfo>* TransitionsOf(
    const hkbStateMachine::TransitionInfoArray* apArray) {
    return apArray ? &apArray->m_transitions : 0;
}

static __forceinline const char* GetSelectorGeneratorName(const hkbManualSelectorGenerator& arSelector, int aiIndex) {
    if (aiIndex >= 0 && aiIndex < arSelector.m_generators.getSize() && arSelector.m_generators[aiIndex])
        return arSelector.m_generators[aiIndex]->m_name.cString();
    return "";
}

// src: PC_PDB_2019 0x14172d070
void BShkbUtils::CollectSaveInformation(hkbCharacter& arCharacter, bool abSaveClipInfo, DataToSave& arData) {
    hkbBehaviorGraph* pRootBehavior = arCharacter.m_behaviorGraph;
    if (!pRootBehavior || !pRootBehavior->m_isActive)
        return;

    hkArray<hkbNodeInfo*>& activeNodes = *pRootBehavior->m_activeNodes;
    for (hkbNodeInfo** ppNodeInfo = activeNodes.begin(); ppNodeInfo != activeNodes.end(); ++ppNodeInfo) {
        hkbNode* pNodeTemplate = *ppNodeInfo ? (*ppNodeInfo)->m_nodeTemplate : 0;
        hkbNode* pNodeClone = *ppNodeInfo ? (*ppNodeInfo)->m_nodeClone : 0;
        if (!pNodeTemplate)
            continue;

        const int iType = pNodeTemplate->m_type;
        if (iType == HKB_NODE_TYPE_STATE_MACHINE) {
            hkbStateMachine* pStateMachine = static_cast<hkbStateMachine*>(pNodeClone);
            if (!pStateMachine)
                continue;
            const bool bTemplateStateMachine = pNodeTemplate == &BSBehaviorGraphSwapUtils::GetTemplateStateMachine();
            BSStaticStringT<260> stateBehaviorString;
            CreateBehaviorPrependedName((*ppNodeInfo)->m_behavior, pStateMachine->m_name, stateBehaviorString);
            const unsigned int uiNumActiveTransitions = pStateMachine->m_activeTransitions.getSize();
            const char* pStateName =
                pStateMachine->m_states[pStateMachine->getStateIndex(pStateMachine->m_currentStateId)]
                    ->m_name.cString();
            const unsigned int uiFirstInterval = arData.IntervalTransitionDataA.QSize();
            const unsigned int uiNumIntervals =
                (*ppNodeInfo)->m_behavior
                    ? CreateIntervalSaveInformation(*(*ppNodeInfo)->m_behavior, *pStateMachine, arData.IntervalTransitionDataA)
                    : 0;
            SubgraphIdentifier activeSubgraphIdentifier;
            if (bTemplateStateMachine)
                GetStateSubgraphID(*pRootBehavior, *pStateMachine,
                                   pStateMachine->getStateIndex(pStateMachine->m_currentStateId),
                                   activeSubgraphIdentifier);
            SavedStateMachineData stateData(pStateName, activeSubgraphIdentifier, pStateMachine->m_currentStateId,
                                            static_cast<unsigned short>(arData.ActiveTransitionDataA.QSize()),
                                            static_cast<unsigned short>(uiNumActiveTransitions),
                                            static_cast<unsigned short>(uiFirstInterval),
                                            static_cast<unsigned short>(uiNumIntervals));
            SavedActiveTransitionInfo savedActiveTransitionInfo;
            for (unsigned int i = 0; i < uiNumActiveTransitions; ++i) {
                const hkbStateMachine::ActiveTransitionInfo& activeTransition = pStateMachine->m_activeTransitions[i];
                const hkbStateMachine::TransitionInfoReference& reference = activeTransition.m_transitionInfoReference;

                const hkbStateMachine::TransitionInfo* pTransition;
                if (reference.m_fromStateIndex == -1) {
                    const hkbStateMachine* pOwner =
                        reference.m_stateMachineId == -1
                            ? pStateMachine
                            : pRootBehavior->m_globalTransitionData->m_idToStateMachineTemplateMap.getWithDefault(
                                  reference.m_stateMachineId, 0);
                    pTransition = &pOwner->m_wildcardTransitions->m_transitions[reference.m_transitionIndex];
                } else {
                    pTransition = &pStateMachine->m_states[reference.m_fromStateIndex]
                                       ->m_transitions->m_transitions[reference.m_transitionIndex];
                }
                savedActiveTransitionInfo.iToStateID = activeTransition.m_toStateId;

                const hkbStateMachine* pToStateMachine;
                if (pTransition && (pTransition->m_flags & hkbStateMachine::TransitionInfo::FLAG_IS_GLOBAL_WILDCARD) &&
                    reference.m_stateMachineId != -1)
                    pToStateMachine =
                        pRootBehavior->m_globalTransitionData->m_idToStateMachineTemplateMap.getWithDefault(
                            reference.m_stateMachineId, 0);
                else
                    pToStateMachine = pStateMachine;

                savedActiveTransitionInfo.ToStateName = BSShaderDataEmptyPath();
                savedActiveTransitionInfo.ToStateIdentifier.ulIdentifier = 0;
                SetStateName(savedActiveTransitionInfo.ToStateName, *pToStateMachine,
                             pToStateMachine->getStateIndex(activeTransition.m_toStateId));
                bool bValid = false;
                if (savedActiveTransitionInfo.ToStateName.QLength() != 0) {
                    if (bTemplateStateMachine)
                        GetStateSubgraphID(*pRootBehavior, *pStateMachine,
                                           pStateMachine->getStateIndex(pStateMachine->m_currentStateId),
                                           savedActiveTransitionInfo.ToStateIdentifier);

                    savedActiveTransitionInfo.TimeInTransition = 0.0f;
                    savedActiveTransitionInfo.bApplySelfTransition = false;
                    hkbNode* pEffect = activeTransition.m_transitionEffect;
                    if (pEffect) {
                        if (pEffect->m_type == HKB_NODE_TYPE_BLENDING_TRANSITION_EFFECT) {
                            hkbBlendingTransitionEffect* pBlending = static_cast<hkbBlendingTransitionEffect*>(pEffect);
                            savedActiveTransitionInfo.TimeInTransition = pBlending->m_timeInTransition;
                            savedActiveTransitionInfo.bApplySelfTransition =
                                pBlending->m_toGeneratorSelfTranstitionMode !=
                                hkbTransitionEffect::SELF_TRANSITION_MODE_CONTINUE;
                        } else if (pEffect->m_type == HKB_NODE_TYPE_GENERATOR_TRANSITION_EFFECT) {
                            hkbGeneratorTransitionEffect* pGenerator =
                                static_cast<hkbGeneratorTransitionEffect*>(pEffect);
                            savedActiveTransitionInfo.TimeInTransition = pGenerator->m_timeInTransition;
                            savedActiveTransitionInfo.bApplySelfTransition =
                                pGenerator->m_toGeneratorSelfTransitionMode !=
                                hkbTransitionEffect::SELF_TRANSITION_MODE_CONTINUE;
                        }
                    }
                    savedActiveTransitionInfo.usTransitionIndex = reference.m_transitionIndex;

                    const hkbStateMachine* pTemplateStateMachine = static_cast<hkbStateMachine*>(pNodeTemplate);
                    const hkArray<hkbStateMachine::TransitionInfo>* pTransitions = 0;
                    if (reference.m_fromStateIndex == -1) {
                        pTemplateStateMachine =
                            reference.m_stateMachineId != -1
                                ? pRootBehavior->m_globalTransitionData->m_idToStateMachineTemplateMap.getWithDefault(
                                      reference.m_stateMachineId, 0)
                                : static_cast<hkbStateMachine*>(pNodeTemplate);
                        // Q14: the null case is written out, not left to the initializer.
                        pTransitions = pTemplateStateMachine && pTemplateStateMachine->m_wildcardTransitions
                                           ? &pTemplateStateMachine->m_wildcardTransitions->m_transitions
                                           : 0;
                    } else if (reference.m_fromStateIndex >= 0 &&
                               reference.m_fromStateIndex < pStateMachine->m_states.getSize()) {
                        pTransitions =
                            TransitionsOf(pStateMachine->m_states[reference.m_fromStateIndex]->m_transitions);
                    }

                    {
                        hkRefPtr<const hkbBehaviorGraph::GlobalTransitionData> pGlobalTransitionData =
                            pRootBehavior->getGlobalTransitionData();
                        savedActiveTransitionInfo.EventName = BSShaderDataEmptyPath();
                        if (pTransitions && reference.m_transitionIndex >= 0 &&
                            reference.m_transitionIndex < pTransitions->getSize()) {
                            int iEventId = (*pTransitions)[reference.m_transitionIndex].m_eventId;
                            if (pGlobalTransitionData && iEventId >= 0) {
                                const int iInfoIndex =
                                    pGlobalTransitionData->m_stateMachineTemplateToIndexMap.getWithDefault(
                                        const_cast<hkbStateMachine*>(pTemplateStateMachine), -1);
                                if (iInfoIndex >= 0 &&
                                    iInfoIndex < pGlobalTransitionData->m_stateMachineInfos.getSize()) {
                                    const hkbBehaviorGraph::StateMachineInfo& info =
                                        pGlobalTransitionData->m_stateMachineInfos[iInfoIndex];
                                    // Q14: the root graph's event id is its own local, not iEventId reassigned.
                                    hkbBehaviorGraph* pBehaviorClone =
                                        info.m_behaviorTemplate
                                            ? static_cast<hkbBehaviorGraph*>(
                                                  pRootBehavior->getNodeClone(info.m_behaviorTemplate))
                                            : 0;
                                    const int iRootEventId = pBehaviorClone && pBehaviorClone->m_eventIdMap
                                                                 ? pBehaviorClone->m_eventIdMap->getInternal(iEventId)
                                                                 : iEventId;
                                    hkbBehaviorGraphData* pData = pRootBehavior->m_data;
                                    if (pData && pData->m_stringData && iRootEventId >= 0 &&
                                        iRootEventId < pData->m_stringData->m_eventNames.getSize())
                                        savedActiveTransitionInfo.EventName =
                                            pData->m_stringData->m_eventNames[iRootEventId].cString();
                                }
                            }
                        }

                        savedActiveTransitionInfo.bGlobalTransition = reference.m_stateMachineId != -1;
                        savedActiveTransitionInfo.sStateMachineTransitionHeldID = reference.m_stateMachineId;
                        savedActiveTransitionInfo.StateMachineTransitionHeldName = BSShaderDataEmptyPath();
                        savedActiveTransitionInfo.StateMachineTransitionHeldIdentifier.ulIdentifier = 0;
                        if (savedActiveTransitionInfo.bGlobalTransition && pGlobalTransitionData) {
                            hkbStateMachine* pHeldStateMachine =
                                pGlobalTransitionData->m_idToStateMachineTemplateMap.getWithDefault(
                                    reference.m_stateMachineId, 0);
                            if (pHeldStateMachine) {
                                const int iInfoIndex =
                                    pGlobalTransitionData->m_stateMachineTemplateToIndexMap.getWithDefault(
                                        pHeldStateMachine, -1);
                                if (iInfoIndex >= 0 &&
                                    iInfoIndex < pGlobalTransitionData->m_stateMachineInfos.getSize()) {
                                    const hkbBehaviorGraph::StateMachineInfo& info =
                                        pGlobalTransitionData->m_stateMachineInfos[iInfoIndex];
                                    // Raw storage: the shared hkbContext header declares no constructor or destructor.
                                    __declspec(align(16)) char tempContext[sizeof(hkbContext)];
                                    hkbContext* pTempContext = reinterpret_cast<hkbContext*>(tempContext);
                                    hkbContext_ctor_hkbCharacter(pTempContext, &arCharacter, 0, 0);
                                    pTempContext->m_behavior = info.m_behaviorTemplate;
                                    SubgraphIdentifier identifier;
                                    if (BSBehaviorGraphSwapUtils::GetIDForContext(
                                            *pTempContext,
                                            savedActiveTransitionInfo.StateMachineTransitionHeldIdentifier)) {
                                        savedActiveTransitionInfo.sStateMachineTransitionHeldID =
                                            pHeldStateMachine->m_id & 0x1ff;
                                        savedActiveTransitionInfo.StateMachineTransitionHeldName =
                                            pHeldStateMachine->m_name.cString();
                                    }
                                    hkbContext_dtor(pTempContext);
                                }
                            }
                        }

                        savedActiveTransitionInfo.sFromStateIndex = reference.m_fromStateIndex;
                        savedActiveTransitionInfo.FromStateIdentifier.ulIdentifier = 0;
                        savedActiveTransitionInfo.FromStateName = BSShaderDataEmptyPath();
                        const short sFromStateIndex =
                            static_cast<short>(pStateMachine->getStateIndex(activeTransition.m_fromStateId));
                        if (bTemplateStateMachine)
                            GetStateSubgraphID(*pRootBehavior, *pStateMachine, sFromStateIndex,
                                               savedActiveTransitionInfo.FromStateIdentifier);
                        SetStateName(savedActiveTransitionInfo.FromStateName, *pStateMachine, sFromStateIndex);
                        bValid = savedActiveTransitionInfo.FromStateName.QLength() != 0;
                    }
                }
                if (bValid)
                    arData.ActiveTransitionDataA.Push(savedActiveTransitionInfo);
                else
                    --stateData.usNumActiveTransitions;
            }
            BSTTuple<BSFixedString, SavedStateMachineData> stateDataToAdd(BSFixedString(stateBehaviorString.QString()),
                                                                          stateData);
            arData.StateMachineData.Push(stateDataToAdd);
        } else if (iType == HKB_NODE_TYPE_CLIP_GENERATOR) {
            hkbClipGenerator* pClip = static_cast<hkbClipGenerator*>(pNodeClone);
            if (!pClip)
                continue;
            if (abSaveClipInfo || !pClip->m_mode) {
                BSStaticStringT<260> clipBehaviorString;
                CreateBehaviorPrependedName((*ppNodeInfo)->m_behavior, pClip->m_name, clipBehaviorString);
                BSFixedString animationName((pClip->m_userData & 8) ? pClip->m_animationName.cString() : "");
                BSTTuple<BSFixedString, ClipGeneratorSaveData> clipDataToAdd(
                    BSFixedString(clipBehaviorString.QString()),
                    ClipGeneratorSaveData(animationName, pClip->getLocalLocalTime()));
                arData.ClipData.Push(clipDataToAdd);
            }
        } else if (iType == HKB_NODE_TYPE_EVENT_DRIVEN_MODIFIER) {
            hkbEventDrivenModifier* pModifier = static_cast<hkbEventDrivenModifier*>(pNodeClone);
            if (!pModifier)
                continue;
            BSStaticStringT<260> eventDrivenModifierBehaviorString;
            CreateBehaviorPrependedName((*ppNodeInfo)->m_behavior, pModifier->m_name,
                                        eventDrivenModifierBehaviorString);
            BSTTuple<BSFixedString, bool> edmDataToAdd(BSFixedString(eventDrivenModifierBehaviorString.QString()),
                                                       pModifier->m_isActive);
            arData.EventDrivenModifierData.Push(edmDataToAdd);
        } else if (iType == HKB_NODE_TYPE_BS_DIRECT_AT_MODIFIER) {
            BSDirectAtModifier* pModifier = static_cast<BSDirectAtModifier*>(pNodeClone);
            if (!pModifier)
                continue;
            BSStaticStringT<260> directAtModifierBehaviorString;
            CreateBehaviorPrependedName((*ppNodeInfo)->m_behavior, pModifier->m_name.cString(),
                                        directAtModifierBehaviorString);
            SavedDirectAtModifierData directAtModifierData(
                pModifier->m_firstModify, pModifier->m_headingOffset, pModifier->m_pitchOffset,
                pModifier->m_buseSourceBonePoseCapture, pModifier->m_sourceBonePoseGain,
                pModifier->m_sourceBonePoseCapture, pModifier->m_sourceBonePose, pModifier->m_sourceBoneDirWS,
                pModifier->m_snapToTarget);
            BSTTuple<BSFixedString, SavedDirectAtModifierData> directAtDataToAdd(
                BSFixedString(directAtModifierBehaviorString.QString()), directAtModifierData);
            arData.DirectAtModifierData.Push(directAtDataToAdd);
        } else if (iType == HKB_NODE_TYPE_BS_GAMEBRYO_SEQUENCE_GENERATOR) {
            BGSGamebryoSequenceGenerator* pGenerator = static_cast<BGSGamebryoSequenceGenerator*>(pNodeClone);
            if (!pGenerator)
                continue;
            if (abSaveClipInfo || !pGenerator->m_bLooping) {
                BSStaticStringT<260> gamebryoSequenceGeneratorBehaviorString;
                CreateBehaviorPrependedName((*ppNodeInfo)->m_behavior, pGenerator->m_name,
                                            gamebryoSequenceGeneratorBehaviorString);
                BSTTuple<BSFixedString, float> clipDataToAdd(
                    BSFixedString(gamebryoSequenceGeneratorBehaviorString.QString()), pGenerator->GetTime());
                arData.GamebryoSequenceData.Push(clipDataToAdd);
            }
        } else if (iType == HKB_NODE_TYPE_BS_LIMB_IK_MODIFIER) {
            BSLimbIKModifier* pModifier = static_cast<BSLimbIKModifier*>(pNodeClone);
            if (!pModifier)
                continue;
            BSStaticStringT<260> limbIKModifierBehaviorString;
            CreateBehaviorPrependedName((*ppNodeInfo)->m_behavior, pModifier->m_name, limbIKModifierBehaviorString);
            BSTTuple<BSFixedString, float> limbIKDataToAdd(BSFixedString(limbIKModifierBehaviorString.QString()),
                                                           pModifier->m_currentAngle);
            arData.LimbIKModifierData.Push(limbIKDataToAdd);
        } else if (iType == HKB_NODE_TYPE_BS_LOOK_AT_MODIFIER) {
            BSLookAtModifier* pModifier = static_cast<BSLookAtModifier*>(pNodeClone);
            if (!pModifier)
                continue;
            BSStaticStringT<260> lookAtModifierBehaviorString;
            CreateBehaviorPrependedName((*ppNodeInfo)->m_behavior, pModifier->m_name.cString(),
                                        lookAtModifierBehaviorString);
            SavedLookAtModifierBoneDataArray bonesA(pModifier->m_bones.getSize());
            SavedLookAtModifierBoneDataArray eyeBonesA(pModifier->m_bones.getSize());
            for (int i = 0; i < pModifier->m_bones.getSize(); ++i) {
                const BSLookAtModifierBoneData& bone = pModifier->m_bones[i];
                SavedLookAtModifierBoneData boneData(
                    bone.m_currentFwdAxisLS, bone.m_currentRotMS, bone.m_currentGain, bone.m_defaultOffsetFwd,
                    bone.m_defaultOffsetVert, bone.m_customRefTransformMS, bone.m_customRefTransformLS,
                    bone.m_customOffsetFwd, bone.m_customOffsetVert, bone.m_currentRefTransformMS,
                    bone.m_currentRefTransformLS, bone.m_currentOffsetFwd, bone.m_currentOffsetVert);
                bonesA.Add(boneData);
            }
            for (int i = 0; i < pModifier->m_eyeBones.getSize(); ++i) {
                const BSLookAtModifierBoneData& bone = pModifier->m_eyeBones[i];
                SavedLookAtModifierBoneData boneData(
                    bone.m_currentFwdAxisLS, bone.m_currentRotMS, bone.m_currentGain, bone.m_defaultOffsetFwd,
                    bone.m_defaultOffsetVert, bone.m_customRefTransformMS, bone.m_customRefTransformLS,
                    bone.m_customOffsetFwd, bone.m_customOffsetVert, bone.m_currentRefTransformMS,
                    bone.m_currentRefTransformLS, bone.m_currentOffsetFwd, bone.m_currentOffsetVert);
                eyeBonesA.Add(boneData);
            }
            SavedLookAtModifierData lookAtModifierData(
                pModifier->m_prevLookAtTarget, pModifier->m_targetOutsideLimitsPrev, pModifier->m_buseCustomRefPose,
                pModifier->m_refPoseGain, pModifier->m_snapToTarget, bonesA, eyeBonesA);
            BSTTuple<BSFixedString, SavedLookAtModifierData> lookAtDataToAdd(
                BSFixedString(lookAtModifierBehaviorString.QString()), lookAtModifierData);
            arData.LookAtModifierData.Push(lookAtDataToAdd);
        } else if (iType == HKB_NODE_TYPE_BS_PASS_BY_TARGET_TRIGGER_MODIFIER) {
            BSPassByTargetTriggerModifier* pModifier = static_cast<BSPassByTargetTriggerModifier*>(pNodeClone);
            if (!pModifier)
                continue;
            BSStaticStringT<260> passByTargetTriggerModifierName;
            CreateBehaviorPrependedName((*ppNodeInfo)->m_behavior, pModifier->m_name.cString(),
                                        passByTargetTriggerModifierName);
            BSTTuple<BSFixedString, bool> passByTargetTriggerDataToAdd(
                BSFixedString(passByTargetTriggerModifierName.QString()), pModifier->m_targetPassed);
            arData.PassByTargetTriggerModifierData.Push(passByTargetTriggerDataToAdd);
        } else if (iType == HKB_NODE_TYPE_BS_TIMER_MODIFIER) {
            BSTimerModifier* pModifier = static_cast<BSTimerModifier*>(pNodeClone);
            if (!pModifier)
                continue;
            BSTTuple<BSFixedString, float> timerDataToAdd(BSFixedString(pModifier->m_name.cString()),
                                                          pModifier->m_secondsElapsed);
            arData.TimerModifierData.Push(timerDataToAdd);
        } else if (iType == HKB_NODE_TYPE_BS_TWEENER_MODIFIER) {
            BSTweenerModifier* pModifier = static_cast<BSTweenerModifier*>(pNodeClone);
            if (!pModifier)
                continue;
            BSStaticStringT<260> tweenerModifierName;
            CreateBehaviorPrependedName((*ppNodeInfo)->m_behavior, pModifier->m_name.cString(), tweenerModifierName);
            SavedTweenerModifierData tweenerModifierData;
            hkbGeneratorOutput::Tracks* pTracks = arCharacter.m_generatorOutput->m_tracks;
            memcpy_s(&tweenerModifierData.CurrentTransform, sizeof(tweenerModifierData.CurrentTransform),
                     reinterpret_cast<const char*>(pTracks) + pTracks->m_trackHeaders[0].m_dataOffset,
                     sizeof(tweenerModifierData.CurrentTransform));
            memcpy_s(&tweenerModifierData.StartTransform, sizeof(tweenerModifierData.StartTransform),
                     &pModifier->m_startTransform, sizeof(tweenerModifierData.StartTransform));
            tweenerModifierData.fDuration = pModifier->m_duration;
            tweenerModifierData.fTime = pModifier->m_time;
            BSTTuple<BSFixedString, SavedTweenerModifierData> tweenerDataToAdd(
                BSFixedString(tweenerModifierName.QString()), tweenerModifierData);
            arData.TweenerModifierData.Push(tweenerDataToAdd);
        } else if (iType == HKB_NODE_TYPE_BLENDER_GENERATOR) {
            if (pNodeTemplate->getClassType() == &hkbPoseMatchingGenerator_staticClass() && pNodeClone) {
                hkbPoseMatchingGenerator* pGenerator = static_cast<hkbPoseMatchingGenerator*>(pNodeClone);
                BSStaticStringT<260> poseMatchingGenName;
                CreateBehaviorPrependedName((*ppNodeInfo)->m_behavior, pGenerator->m_name.cString(),
                                            poseMatchingGenName);
                hkbPoseMatchingGeneratorInternalState interalState;
                pGenerator->getInternalState(interalState);
                SavedPoseMatchingGenData saveData(interalState.m_currentMatch, interalState.m_bestMatch,
                                                         interalState.m_timeSinceBetterMatch, interalState.m_error,
                                                         pGenerator->m_mode, interalState.m_resetCurrentMatchLocalTime);
                BSTTuple<BSFixedString, SavedPoseMatchingGenData> poseMatcherData(BSFixedString(poseMatchingGenName.QString()),
                                                                           saveData);
                arData.PoseMatchGeneratorData.Push(poseMatcherData);
            }
        } else if (iType == HKB_NODE_TYPE_LAYER_GENERATOR) {
            hkbLayerGenerator* pGenerator = static_cast<hkbLayerGenerator*>(pNodeClone);
            if (!pGenerator)
                continue;
            unsigned int uiNumLayers = 0;   // Q14: declared before the start index
            const unsigned int uiFirstLayer = arData.LayerData.QSize();
            for (int i = 0; i < pGenerator->m_layers.getSize(); ++i) {
                hkbLayer* pLayer = pGenerator->m_layers[i];
                const hkbLayerGenerator::LayerInternalState* pInternal =
                    (i >= 0 && i < pGenerator->m_layerInternalStates.getSize()) ? &pGenerator->m_layerInternalStates[i]
                                                                                : 0;
                if (pLayer && pLayer->m_generator && pInternal) {
                    arData.LayerData.Add<BSFixedString, float, unsigned char>(
                        BSFixedString(pLayer->m_generator->m_name.cString()), pInternal->m_onFraction,
                        static_cast<unsigned char>(pInternal->m_fadingState));
                    ++uiNumLayers;
                }
            }
            if (uiNumLayers) {
                BSStaticStringT<260> layerGenName;
                CreateBehaviorPrependedName((*ppNodeInfo)->m_behavior, pGenerator->m_name.cString(), layerGenName);
                SavedLayerGeneratorData layerInfo;
                layerInfo.LayerStartIndex = uiFirstLayer;
                layerInfo.NumberOfLayers = uiNumLayers;
                arData.LayerGeneratorData.Push(BSFixedString(layerGenName.QString()), layerInfo);
            }
        } else if (iType == HKB_NODE_TYPE_BS_LIMB_CYCLE_MODIFIER) {
            BSLimbCycleModifier* pModifier = static_cast<BSLimbCycleModifier*>(pNodeClone);
            if (!pModifier)
                continue;
            BSStaticStringT<260> limbCycleModifierName;
            CreateBehaviorPrependedName((*ppNodeInfo)->m_behavior, pModifier->m_name.cString(), limbCycleModifierName);
            arData.LimbCycleModifierData.Add<const BSFixedString&, short>(
                BSFixedString(limbCycleModifierName.QString()), pModifier->m_iFrontIndex);
        } else if (iType == HKB_NODE_TYPE_MANUAL_SELECTOR_GENERATOR) {
            hkbManualSelectorGenerator* pSelector = static_cast<hkbManualSelectorGenerator*>(pNodeClone);
            if (!pSelector)
                continue;
            BSStaticStringT<260> modifierGeneratorName;
            CreateBehaviorPrependedName((*ppNodeInfo)->m_behavior, pSelector->m_name.cString(), modifierGeneratorName);
            const int iNumTransitions = pSelector->m_activeTransitions.getSize();
            BSFixedString generatorName;
            const short sSelected = pSelector->m_currentGeneratorIndex;
            if (sSelected >= 0 && sSelected < pSelector->m_generators.getSize() && pSelector->m_generators[sSelected])
                generatorName = pSelector->m_generators[sSelected]->m_name.cString();
            SavedManualSelectorGeneratorData selectorData(
                generatorName, pSelector->m_currentGeneratorIndex,
                static_cast<unsigned short>(arData.ActiveTransitionDataA.QSize()),
                static_cast<unsigned short>(iNumTransitions));
            SavedActiveTransitionInfo savedActiveTransitionInfo;
            // Q14: range-for (the end pointer is read once).
            for (const hkbStateMachine::ActiveTransitionInfo& transition : pSelector->m_activeTransitions) {
                savedActiveTransitionInfo.sFromStateIndex = static_cast<unsigned short>(transition.m_fromStateId);
                savedActiveTransitionInfo.FromStateName =
                    GetSelectorGeneratorName(*pSelector, transition.m_fromStateId);
                savedActiveTransitionInfo.iToStateID = transition.m_toStateId;
                savedActiveTransitionInfo.ToStateName = GetSelectorGeneratorName(*pSelector, transition.m_toStateId);
                arData.ActiveTransitionDataA.Push(savedActiveTransitionInfo);
            }
            arData.ManualSelectorGeneratorData.Add<const BSFixedString&, SavedManualSelectorGeneratorData>(
                BSFixedString(modifierGeneratorName.QString()), selectorData);
        }
    }
}
