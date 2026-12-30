#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "hkbContext.h"
#include "BSTArray.h"
#include "BSScrapArray.h"
#include "BSTArray_inst.h"
#include "types/hkClass.h"

// src: PC_PDB_2019 layouts of hkbContext, hkbNode, BShkbUtils::GraphInspectionConfiguration and
// BShkbUtils::RecursionParameters; the other Havok Behavior classes follow the Havok 2014.1 SDK layouts

class hkbVariableBindingSet;
class hkbNodeInfo;
class hkbBoneWeightArray;

enum hkbNodeType
{
    HKB_NODE_TYPE_INVALID = 0,
    HKB_NODE_TYPE_BEHAVIOR_GRAPH = 1,
    HKB_NODE_TYPE_BEHAVIOR_REFERENCE_GENERATOR = 2,
    HKB_NODE_TYPE_BLENDER_GENERATOR = 3,
    HKB_NODE_TYPE_CLIP_GENERATOR = 4,
    HKB_NODE_TYPE_MANUAL_SELECTOR_GENERATOR = 5,
    HKB_NODE_TYPE_MODIFIER_GENERATOR = 6,
    HKB_NODE_TYPE_REFERENCE_POSE_GENERATOR = 7,
    HKB_NODE_TYPE_STATE_MACHINE = 8,
    HKB_NODE_TYPE_SCRIPT_GENERATOR = 9,
    HKB_NODE_TYPE_LAYER_GENERATOR = 10,
    HKB_NODE_TYPE_BONE_SWITCH_GENERATOR = 17,
    HKB_NODE_TYPE_SYNCHRONIZED_CLIP_GENERATOR = 18,
    HKB_NODE_TYPE_FIRST_TRANSITION_EFFECT = 48,
    HKB_NODE_TYPE_BLENDING_TRANSITION_EFFECT = 48,
    HKB_NODE_TYPE_GENERATOR_TRANSITION_EFFECT = 49,
    HKB_NODE_TYPE_FIRST_MODIFIER = 64
};

class hkbBindable : public hkReferencedObject
{
public:
    virtual void collectBindables(void* collector);

    hkRefPtr<hkbVariableBindingSet> m_variableBindingSet;
    hkArray<hkbBindable*> m_cachedBindables;
    hkBool m_areBindablesCached;
    hkBool m_hasEnableChanged;
};

class hkbNode : public hkbBindable
{
public:
    enum CloneState
    {
        CLONE_STATE_DEFAULT = 0,
        CLONE_STATE_TEMPLATE = 1,
        CLONE_STATE_CLONE = 2
    };

    enum GetChildrenFlagBits
    {
        FLAG_ACTIVE_ONLY = 1,
        FLAG_IGNORE_REFERENCED_BEHAVIORS = 2,
        FLAG_GENERATORS_ONLY = 4
    };
    typedef int GetChildrenFlags;

    struct ChildInfo
    {
        hkbNode* m_node;
        hkbNode** m_nodePtr;
        hkUint64 m_flags;
    };

    struct ChildrenInfo
    {
        ChildrenInfo(hkArray<ChildInfo>& childInfos) : m_childInfos(childInfos) {}

        hkArray<ChildInfo>& m_childInfos;
    };

    virtual void activate(const hkbContext& context);
    virtual void update(const hkbContext& context, float timestep);
    virtual void handleEvent(const hkbContext& context, const void* e);
    virtual void deactivate(const hkbContext& context);
    virtual void updateSync(const hkbContext& context);
    virtual bool canRecycle();
    virtual int getMaxNumChildren(GetChildrenFlags flags);
    virtual void getChildren(GetChildrenFlags flags, ChildrenInfo& childrenInfo);

    bool isGenerator() const { return (m_type >= HKB_NODE_TYPE_BEHAVIOR_GRAPH) && (m_type < HKB_NODE_TYPE_FIRST_MODIFIER); }

    hkUlong m_userData;
    hkStringPtr m_name;
    hkUint16 m_id;
    hkEnum<CloneState, hkInt8> m_cloneState;
    hkEnum<hkbNodeType, hkUint8> m_type;
    hkbNodeInfo* m_nodeInfo;
};

class hkbGenerator : public hkbNode
{
public:
    hkUint64 unk50;
    hkUint64 unk58;
    hkUint64 unk60;
    hkUint64 unk68;
    hkUint64 unk70;
    hkUint64 unk78;
    hkUint64 unk80;
};

class hkbBehaviorGraph : public hkbGenerator
{
public:
    hkbNode* getNodeClone(hkbNode* nodeTemplate) const;
    hkbNode* getNodeTemplate(const hkbNode* nodeClone) const;

    hkUint64 unk88;
    hkUint64 unk90;
    hkUint64 unk98;
    hkUint64 unkA0;
    hkUint64 unkA8;
    hkUint64 unkB0;
    hkUint64 unkB8;
    hkRefPtr<hkbGenerator> m_rootGenerator;
};

class hkbCharacter : public hkReferencedObject
{
public:
    hkUint64 unk10;
    hkUint64 unk18;
    hkUint64 unk20;
    hkUint64 unk28;
    hkUint64 unk30;
    hkUint64 unk38;
    hkUint64 unk40;
    hkUint64 unk48;
    hkUint64 unk50;
    hkUint64 unk58;
    hkUint64 unk60;
    hkUint64 unk68;
    hkUint64 unk70;
    hkUint64 unk78;
    hkbBehaviorGraph* m_behaviorGraph;
};

class hkbBlenderGeneratorChild : public hkbBindable
{
public:
    hkRefPtr<hkbGenerator> m_generator;
    hkRefPtr<hkbBoneWeightArray> m_boneWeights;
    float m_weight;
    float m_worldFromModelWeight;
};

class hkbBlenderGenerator : public hkbGenerator
{
public:
    enum BlenderFlags
    {
        FLAG_SYNC = 1,
        FLAG_SMOOTH_GENERATOR_WEIGHTS = 4,
        FLAG_DONT_DEACTIVATE_CHILDREN_WITH_ZERO_WEIGHTS = 8
    };

    float m_referencePoseWeightThreshold;
    float m_blendParameter;
    float m_minCyclicBlendParameter;
    float m_maxCyclicBlendParameter;
    hkInt16 m_indexOfSyncMasterChild;
    hkInt16 m_flags;
    hkBool m_subtractLastChild;
    hkArray<hkbBlenderGeneratorChild*> m_children;
    hkArray<hkUint64> m_childrenInternalStates;
    hkArray<hkInt16> m_sortedChildren;
    float m_endIntervalWeight;
    int m_numActiveChildren;
    hkInt16 m_beginIntervalIndex;
    hkInt16 m_endIntervalIndex;
    hkBool m_initSync;
    hkBool m_doSubtractiveBlend;
};

class hkbBlenderGeneratorUtils
{
public:
    static float getGeneratorWeight(const hkbBlenderGenerator& blender, int childIndex);
};

class hkbLayer : public hkbBindable
{
public:
    hkRefPtr<hkbGenerator> m_generator;
    float m_weight;
    hkRefPtr<hkbBoneWeightArray> m_boneWeights;
    float m_fadeInDuration;
    float m_fadeOutDuration;
    int m_onEventId;
    int m_offEventId;
    hkBool m_onByDefault;
    hkBool m_useMotion;
    hkBool m_forceFullFadeDurations;
};

struct hkbLayerGeneratorLayerInternalState
{
    float m_weight;
    float m_timeElapsed;
    float m_onFraction;
    hkBool m_fadingOutBegun;
    hkBool m_useMotion;
    hkInt8 m_syncNextFrame;
    hkBool m_isActive;
};

class hkbLayerGenerator : public hkbGenerator
{
public:
    hkArray<hkbLayer*> m_layers;
    hkInt16 m_indexOfSyncMasterChild;
    hkUint16 m_flags;
    int m_numActiveLayers;
    hkArray<hkbLayerGeneratorLayerInternalState> m_layerInternalStates;
    hkBool m_initSync;
};

class hkbModifier : public hkbNode
{
public:
    hkUint64 unk50;
};

class hkbModifierGenerator : public hkbGenerator
{
public:
    hkRefPtr<hkbModifier> m_modifier;
    hkRefPtr<hkbGenerator> m_generator;
};

class BSBoneSwitchGeneratorBoneData : public hkbBindable
{
public:
    hkRefPtr<hkbGenerator> pGenerator;
    hkRefPtr<hkbBoneWeightArray> spBoneWeight;
};

class BSBoneSwitchGenerator : public hkbGenerator
{
public:
    hkUint64 unk88;
    hkRefPtr<hkbGenerator> pDefaultGenerator;
    hkArray<BSBoneSwitchGeneratorBoneData*> ChildrenA;
};

class BSSynchronizedClipGenerator : public hkbGenerator
{
public:
    hkUint64 unk88;
    hkUint64 unk90;
    hkUint64 unk98;
    hkbNode* pClipGenerator;
};

class hkbStateMachine : public hkbGenerator
{
public:
    class StateInfo : public hkbBindable
    {
    public:
        hkArray<void*> m_listeners;
        void* m_enterNotifyEvents;
        void* m_exitNotifyEvents;
        void* m_transitions;
        hkRefPtr<hkbGenerator> m_generator;
        hkStringPtr m_name;
        int m_stateId;
        float m_probability;
        hkBool m_enable;
    };

    int getStateIndex(int stateId) const;

    hkUint64 unk88;
    hkUint64 unk90;
    hkUint64 unk98;
    hkUint64 unkA0;
    int m_startStateId;
    int m_returnToPreviousStateEventId;
    int m_randomTransitionEventId;
    int m_transitionToNextHigherStateEventId;
    int m_transitionToNextLowerStateEventId;
    int m_syncVariableIndex;
    int m_currentStateId;
    hkBool m_wrapAroundStateId;
    hkInt8 m_maxSimultaneousTransitions;
    hkInt8 m_startStateMode;
    hkInt8 m_selfTransitionMode;
    hkBool m_isActive;
    hkArray<StateInfo*> m_states;
};

template <typename T>
class hkLocalArray : public hkArray<T> // Q14: the SDK's stack array (Common/Base/Container/LocalArray/hkLocalArray.h)
{
public:
    __forceinline hkLocalArray(int capacity) : m_initialCapacity(capacity) // Q14: HK_FORCE_INLINE in the SDK
    {
        this->m_data = capacity ? hkAllocateStack<T>(capacity, "hkLocalArray") : 0;
        this->m_capacityAndFlags = capacity | hkArray<T>::DONT_DEALLOCATE_FLAG;
        m_localMemory = this->m_data;
    }

    __forceinline hkBool wasReallocated() const { return m_localMemory != this->m_data; } // Q14: HK_FORCE_INLINE in the SDK

    __forceinline ~hkLocalArray() // Q14: HK_FORCE_INLINE in the SDK
    {
        if (!wasReallocated())
        {
            this->clear();
        }
        hkDeallocateStack<T>(m_localMemory, m_initialCapacity);
    }

    T* m_localMemory;
    int m_initialCapacity;
};

// The scrap-allocated array: reserve on construction, free the block on destruction.
template <class T>
class BSTArray<T, BSScrapArrayAllocator> : public BSScrapArrayAllocator, public BSTArrayBase
{
public:
    explicit BSTArray(unsigned int auiInitialReserve)
    {
        InitialReserve(BSTArrayAllocatorFunctor<BSScrapArrayAllocator>(this), auiInitialReserve, sizeof(T));
    }

    ~BSTArray()
    {
        if (QBuffer())
        {
            Deallocate();
            size = 0;
        }
    }

    T& operator[](unsigned int auiIndex) { return static_cast<T*>(QBuffer())[auiIndex]; }
};

template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator>
{
public:
    explicit BSScrapArray(unsigned int auiInitialReserve) : BSTArray<T, BSScrapArrayAllocator>(auiInitialReserve) {}
};

template <class T>
class BSTScrapSet
{
public:
    hkUint64 unk00;
};

namespace BShkbUtils
{
    struct GraphInspectionConfiguration
    {
        float fOffsetTime;
        bool bCheckClips;
        bool bCheckStateMachines;
        bool bUpdateBehavior;
        bool bRecurseAllBlenderChildren;
        bool bCheckModifiers;
        bool bInitiallyInactive;
        bool bCheckAllMSGChildren;
        bool bActivateWhileRecursing;
        bool bRestoring;
    };

    struct RecursionParameters
    {
        float fBlendWeight;
        float fMotionWeight;
        unsigned short usUserData;
        unsigned char InactiveAndDepth;
        bool bUseNodeMap;
    };

    struct StateMachineChildInfo
    {
        hkbNode* pNode;
        hkbBehaviorGraph* pBehavior;
        int iStateID;
        unsigned short usUserData;
    };

    class GraphInspectionFunctor
    {
    public:
        virtual ~GraphInspectionFunctor();
        virtual void InspectGenerator(hkbContext& arContext, hkbNode& arNode, RecursionParameters& arRecursionParams);
        virtual void InspectModifier(hkbContext& arContext, hkbNode& arNode, RecursionParameters& arRecursionParams);
        virtual bool InspectClip(hkbContext& arContext, float afOffsetTime, hkbNode& arNode, RecursionParameters& arRecursionParams);
        virtual bool InspectStateMachine(hkbContext& arContext, hkbStateMachine& arStateMachine, RecursionParameters& arRecursionParams, BSScrapArray<StateMachineChildInfo>& arChildInfos);
        virtual void ActivateBlenderChild(hkbContext& arContext, hkbBlenderGenerator& arBlender, RecursionParameters& arRecursionParams, int aiChildIndex, RecursionParameters& arChildRecursionParams);
    };

    void SetStateOfStateMachine(const hkbContext& arContext, hkbStateMachine& arStateMachine, int aiStateID);
    void CopyVariablesToMembersToNode(hkbNode& arNode, const hkbContext& arContext);
}

using BShkbUtils::GraphInspectionConfiguration;
using BShkbUtils::GraphInspectionFunctor;
using BShkbUtils::RecursionParameters;
using BShkbUtils::StateMachineChildInfo;

bool BSTBTreePolicy_SetAtIfNotPresentImpl_hkbNode_BSTScrapSet(BSTScrapSet<hkbNode*>& arSet, hkbNode* const& arKey, hkbNode* const& arValue); // BSTBTreePolicy<...>::SetAtIfNotPresentImpl
int hkbStateMachine_getStartStateId(hkbStateMachine& arStateMachine, const hkbContext& arContext);                   // hkbStateMachine::getStartStateId
void hkbBlenderGenerator_computeEndInterval(hkbBlenderGenerator& arBlender);                                                // hkbBlenderGenerator::computeEndInterval
const hkClass& hkbPoseMatchingGenerator_staticClass();
class hkbBlendCurveUtils
{
public:
    static float evaluateBlendCurve(int blendCurve, float t);
};

class hkbBlendingTransitionEffect : public hkbGenerator
{
public:
    enum FlagBits
    {
        FLAG_NONE = 0,
        FLAG_IGNORE_FROM_WORLD_FROM_MODEL = 1,
        FLAG_SYNC = 2,
        FLAG_IGNORE_TO_WORLD_FROM_MODEL = 4
    };

    hkUint64 unk88;
    hkUint64 unk90;
    hkUint64 unk98;
    hkUint64 unkA0;
    float m_duration;
    float m_toGeneratorStartTimeFraction;
    hkUint16 m_flags;
    hkInt8 m_endMode;
    hkInt8 m_blendCurve;
    hkUint64 unkB8;
    hkUint64 unkC0;
    hkUint64 unkC8;
    hkUint64 unkD0;
    hkUint64 unkD8;
    hkUint64 unkE0;
    hkUint64 unkE8;
    hkUint64 unkF0;
    hkUint64 unkF8;
    hkUint64 unk100;
    hkUint64 unk108;
    hkUint64 unk110;
    hkUint64 unk118;
    hkUint64 unk120;
    hkUint64 unk128;
    float m_timeRemaining;
    float m_timeInTransition;
};

// Q14: stand-in body of `anonymous namespace'::GetRecursionInfoFromTransitionEffect (0x14172b300), defined ahead as in the unit
void GetRecursionInfoFromTransitionEffect(const hkbNode& arNode, float afOffsetTime, float& arfBlendFraction, float& arfToWeightFraction)
{
    if (arNode.m_type == HKB_NODE_TYPE_BLENDING_TRANSITION_EFFECT)
    {
        const hkbBlendingTransitionEffect& effect = static_cast<const hkbBlendingTransitionEffect&>(arNode);
        float fduration = effect.m_timeInTransition + effect.m_timeRemaining;
        float ffraction = 0.0f;
        if (fduration != 0.0f)
        {
            ffraction = (effect.m_timeInTransition + afOffsetTime) / fduration;
            if (ffraction <= 0.0f)
            {
                ffraction = 0.0f;
            }
            else if (ffraction >= 1.0f)
            {
                ffraction = 1.0f;
            }
        }
        float fweight = hkbBlendCurveUtils::evaluateBlendCurve(effect.m_blendCurve, ffraction);
        arfBlendFraction = fweight;
        arfToWeightFraction = fweight;
        if (effect.m_flags & hkbBlendingTransitionEffect::FLAG_IGNORE_FROM_WORLD_FROM_MODEL)
        {
            arfToWeightFraction = 1.0f;
        }
        else if (effect.m_flags & hkbBlendingTransitionEffect::FLAG_IGNORE_TO_WORLD_FROM_MODEL)
        {
            arfToWeightFraction = 0.0f;
        }
    }
    else if (arNode.m_type == HKB_NODE_TYPE_GENERATOR_TRANSITION_EFFECT)
    {
        arfBlendFraction = 0.0f;
        arfToWeightFraction = 0.0f;
    }
}
class hkbBehaviorReferenceGenerator : public hkbGenerator
{
public:
    hkStringPtr m_behaviorName;
    hkbBehaviorGraph* m_behavior;
};

// Q14: stand-in for the four Bethesda generators (node types 16, 18, 20 and 22) with one child generator at 0x90
class BSSingleChildGenerator : public hkbGenerator
{
public:
    hkUint64 unk88;
    hkbGenerator* pChild;
};

// Q14: the manual selector's generator list and selected index
class hkbManualSelectorGenerator : public hkbGenerator
{
public:
    hkArray<hkbGenerator*> m_generators;
    hkInt16 m_selectedGeneratorIndex;
};


hkbNode* FindClipInStateMachine(hkbStateMachine& arStateMachine, const hkbContext& arContext, bool abInitiallyInactive, int aiStateID);

// Q14: stand-in body of `anonymous namespace'::GraphInspectionInactiveHelper (0x14172b3e0), defined ahead as in the unit;
// the caller sees that the node type is only read
hkbNode* GraphInspectionInactiveHelper(const hkbContext& arContext, hkbNode& arNode, const hkbNodeType& aeNodeType, bool abInitiallyInactive)
{
    hkbNode* pchild = 0;
    if (aeNodeType == HKB_NODE_TYPE_BEHAVIOR_GRAPH)
    {
        pchild = static_cast<hkbBehaviorGraph&>(arNode).m_rootGenerator;
    }
    else if (aeNodeType == HKB_NODE_TYPE_MODIFIER_GENERATOR)
    {
        pchild = static_cast<hkbModifierGenerator&>(arNode).m_generator;
    }
    else if (aeNodeType == HKB_NODE_TYPE_STATE_MACHINE)
    {
        pchild = FindClipInStateMachine(static_cast<hkbStateMachine&>(arNode), arContext, abInitiallyInactive, -1);
    }
    else if (aeNodeType == HKB_NODE_TYPE_MANUAL_SELECTOR_GENERATOR)
    {
        hkbManualSelectorGenerator& selector = static_cast<hkbManualSelectorGenerator&>(arNode);
        if (!abInitiallyInactive)
        {
            BShkbUtils::CopyVariablesToMembersToNode(arNode, arContext);
        }
        int iindex = selector.m_selectedGeneratorIndex;
        int ilast = selector.m_generators.getSize() - 1;
        if (iindex > ilast)
        {
            iindex = ilast;
        }
        else if (iindex < 0)
        {
            iindex = 0;
        }
        pchild = selector.m_generators[iindex];
    }
    else if (aeNodeType == HKB_NODE_TYPE_BEHAVIOR_REFERENCE_GENERATOR)
    {
        pchild = static_cast<hkbBehaviorReferenceGenerator&>(arNode).m_behavior;
        if (!abInitiallyInactive && pchild)
        {
            BShkbUtils::CopyVariablesToMembersToNode(*pchild, arContext);
        }
    }
    else if (aeNodeType == 16 || aeNodeType == HKB_NODE_TYPE_SYNCHRONIZED_CLIP_GENERATOR || aeNodeType == 20 || aeNodeType == 22)
    {
        pchild = static_cast<BSSingleChildGenerator&>(arNode).pChild;
    }
    else if (arNode.getMaxNumChildren(0) == 1)
    {
        hkLocalArray<hkbNode::ChildInfo> childInfos(1);
        hkbNode::ChildrenInfo childInfo(childInfos);
        arNode.getChildren(0, childInfo);
        if (childInfo.m_childInfos.getSize() > 0)
        {
            pchild = childInfo.m_childInfos[0].m_node;
        }
    }
    return pchild;
}

namespace
{
    // Q14: the clone of a node under a given root behaviour, unless the walk is in an inactive part of the graph
    inline hkbNode* GetNodeCloneFromRoot(hkbBehaviorGraph* apRootBehavior, hkbNode* apNode, const RecursionParameters& arRecursionParams)
    {
        if (arRecursionParams.InactiveAndDepth > 0 || !apRootBehavior)
        {
            return apNode;
        }
        return apRootBehavior->getNodeClone(apNode);
    }

    // Q14: the root behaviour of the context, or the character's behaviour graph
    inline hkbBehaviorGraph* GetRootBehavior(const hkbContext& arContext)
    {
        return arContext.m_rootBehavior ? arContext.m_rootBehavior : arContext.m_character->m_behaviorGraph;
    }

    // Q14: the active clone of a template node, unless the walk is in an inactive part of the graph
    inline hkbNode* GetNodeClone(const hkbContext& arContext, hkbNode* const& arpNode, const RecursionParameters& arRecursionParams)
    {
        hkbBehaviorGraph* prootBehavior = arContext.m_rootBehavior ? arContext.m_rootBehavior : arContext.m_character->m_behaviorGraph;
        hkbNode* pnode = arpNode;
        return GetNodeCloneFromRoot(prootBehavior, pnode, arRecursionParams);
    }

    // Q14: the same for a reference-counted child generator
    inline hkbNode* GetNodeClone(const hkbContext& arContext, const hkRefPtr<hkbGenerator>& arpNode, const RecursionParameters& arRecursionParams)
    {
        hkbBehaviorGraph* prootBehavior = arContext.m_rootBehavior ? arContext.m_rootBehavior : arContext.m_character->m_behaviorGraph;
        hkbNode* pnode = arpNode;
        if (arRecursionParams.InactiveAndDepth > 0 || !prootBehavior)
        {
            return pnode;
        }
        return prootBehavior->getNodeClone(pnode);
    }

    // Q14: the template of a clone node, unless the walk is in an inactive part of the graph
    inline hkbNode* GetNodeTemplate(const hkbContext& arContext, hkbNode* apNode, const RecursionParameters& arRecursionParams)
    {
        hkbBehaviorGraph* prootBehavior = arContext.m_rootBehavior ? arContext.m_rootBehavior : arContext.m_character->m_behaviorGraph;
        if (arRecursionParams.InactiveAndDepth > 0 || !prootBehavior)
        {
            return apNode;
        }
        return prootBehavior->getNodeTemplate(apNode);
    }

    // Q14: the clone of a bone switch child's generator, unless the walk is in an inactive part of the graph
    inline hkbNode* GetBoneChildClone(const hkbContext& arContext, BSBoneSwitchGeneratorBoneData* const& arpBoneData, const RecursionParameters& arRecursionParams)
    {
        hkbBehaviorGraph* prootBehavior = arContext.m_rootBehavior ? arContext.m_rootBehavior : arContext.m_character->m_behaviorGraph;
        hkbNode* pnode = arpBoneData->pGenerator;
        return GetNodeCloneFromRoot(prootBehavior, pnode, arRecursionParams);
    }

    // src: PC_PDB_2019 0x14172b660
    bool GraphInspectionHelper(hkbContext& arContext, const GraphInspectionConfiguration& arConfig, GraphInspectionFunctor& arInspect, hkbNode& arNode, RecursionParameters& arRecursionParams, BSTScrapSet<hkbNode*>& arNodeMap)
    {
        bool bresult = false;
        hkbNodeType enodeType = arNode.m_type;
        bool brecurseChildren = true;
        bool binspectGenerator = arNode.isGenerator();
        bool bisTransitionEffect = false;
        bool brestoreBehavior = false;
        hkbBehaviorGraph* ppreviousBehavior = 0;

        hkbNode* pnodeTemplate = (&arNode != GetRootBehavior(arContext)) ? GetNodeTemplate(arContext, &arNode, arRecursionParams) : &arNode;

        if (!pnodeTemplate || (arRecursionParams.bUseNodeMap && !BSTBTreePolicy_SetAtIfNotPresentImpl_hkbNode_BSTScrapSet(arNodeMap, pnodeTemplate, pnodeTemplate)))
        {
            enodeType = HKB_NODE_TYPE_INVALID;
            brecurseChildren = false;
            binspectGenerator = false;
        }

        if (arConfig.bUpdateBehavior && enodeType == HKB_NODE_TYPE_BEHAVIOR_GRAPH)
        {
            ppreviousBehavior = arContext.m_behavior;
            brestoreBehavior = true;
            arContext.m_behavior = static_cast<hkbBehaviorGraph*>(&arNode);
        }
        else if (enodeType == HKB_NODE_TYPE_CLIP_GENERATOR)
        {
            if (arConfig.bCheckClips)
            {
                bresult = arInspect.InspectClip(arContext, arConfig.fOffsetTime, arNode, arRecursionParams);
            }
            brecurseChildren = false;
            binspectGenerator = false;
        }
        else if (enodeType == HKB_NODE_TYPE_BLENDER_GENERATOR && arNode.getClassType() != &hkbPoseMatchingGenerator_staticClass())
        {
            hkbBlenderGenerator& blender = static_cast<hkbBlenderGenerator&>(arNode);
            arInspect.InspectGenerator(arContext, arNode, arRecursionParams);
            if (arRecursionParams.InactiveAndDepth > 0 && !arConfig.bInitiallyInactive)
            {
                BShkbUtils::CopyVariablesToMembersToNode(arNode, arContext);
                hkbBlenderGenerator_computeEndInterval(blender);
            }
            for (int i = 0; i < blender.m_children.getSize(); ++i)
            {
                RecursionParameters recursionParams = arRecursionParams;
                if (arConfig.bActivateWhileRecursing)
                {
                    arInspect.ActivateBlenderChild(arContext, blender, arRecursionParams, i, recursionParams);
                }
                float fblendFraction = hkbBlenderGeneratorUtils::getGeneratorWeight(blender, i);
                hkbNode* pchild = GetNodeClone(arContext, blender.m_children[i]->m_generator.val(), arRecursionParams);
                if (pchild && (arConfig.bRecurseAllBlenderChildren || fblendFraction > 0.0f || (blender.m_flags & hkbBlenderGenerator::FLAG_DONT_DEACTIVATE_CHILDREN_WITH_ZERO_WEIGHTS)))
                {
                    recursionParams.InactiveAndDepth |= (fblendFraction == 0.0f && !(blender.m_flags & hkbBlenderGenerator::FLAG_DONT_DEACTIVATE_CHILDREN_WITH_ZERO_WEIGHTS));
                    recursionParams.fBlendWeight *= fblendFraction;
                    recursionParams.fMotionWeight *= fblendFraction * blender.m_children[i]->m_worldFromModelWeight;
                    bresult = GraphInspectionHelper(arContext, arConfig, arInspect, *pchild, recursionParams, arNodeMap) || bresult;
                }
            }
            if (arConfig.bRestoring)
            {
                blender.m_initSync = true;
            }
            brecurseChildren = false;
            binspectGenerator = false;
        }
        else if (enodeType >= HKB_NODE_TYPE_BLENDING_TRANSITION_EFFECT && enodeType <= HKB_NODE_TYPE_GENERATOR_TRANSITION_EFFECT)
        {
            bisTransitionEffect = true;
        }
        else if (arConfig.bCheckStateMachines && enodeType == HKB_NODE_TYPE_STATE_MACHINE)
        {
            hkbStateMachine& stateMachine = static_cast<hkbStateMachine&>(arNode);
            BSScrapArray<StateMachineChildInfo> childInfos(5);
            if (arInspect.InspectStateMachine(arContext, stateMachine, arRecursionParams, childInfos))
            {
                int istartStateId;
                if (arRecursionParams.InactiveAndDepth != 0 && !arConfig.bInitiallyInactive)
                {
                    istartStateId = hkbStateMachine_getStartStateId(stateMachine, arContext);

                }
                else
                {
                    istartStateId = stateMachine.m_currentStateId;
                }
                int istateIndex = stateMachine.getStateIndex(istartStateId);
                hkbNode* activatedNodeA = (istateIndex >= 0 && istateIndex < stateMachine.m_states.getSize()) ? stateMachine.m_states[istateIndex]->m_generator.val() : 0;

                for (unsigned int i = 0; i < childInfos.size; ++i)
                {
                    if (arConfig.bUpdateBehavior && childInfos[i].pNode)
                    {
                        if (arConfig.bActivateWhileRecursing)
                        {
                            int ichildStateIndex = stateMachine.getStateIndex(childInfos[i].iStateID);
                            if (ichildStateIndex >= 0 && ichildStateIndex < stateMachine.m_states.getSize())
                            {
                                BShkbUtils::SetStateOfStateMachine(arContext, stateMachine, childInfos[i].iStateID);
                                activatedNodeA = stateMachine.m_states[ichildStateIndex]->m_generator;
                            }
                        }
                        hkbBehaviorGraph* poldBehavior = arContext.m_behavior;
                        if (childInfos[i].pBehavior)
                        {
                            arContext.m_behavior = childInfos[i].pBehavior;
                        }
                        RecursionParameters recursionParams = arRecursionParams;
                        recursionParams.usUserData = childInfos[i].usUserData;
                        if (activatedNodeA != childInfos[i].pNode)
                        {
                            recursionParams.InactiveAndDepth = (unsigned char)(((arRecursionParams.InactiveAndDepth >> 1) + 1) * 2 + 1);
                        }
                        hkbNode* pchild = GetNodeCloneFromRoot(arContext.m_rootBehavior ? arContext.m_rootBehavior : arContext.m_character->m_behaviorGraph, childInfos[i].pNode, recursionParams);
                        bresult = pchild ? (GraphInspectionHelper(arContext, arConfig, arInspect, *pchild, recursionParams, arNodeMap) || bresult) : false;
                        if (childInfos[i].pBehavior)
                        {
                            arContext.m_behavior = poldBehavior;
                        }
                    }
                }
                brecurseChildren = false;
            }
            binspectGenerator = false;
        }
        else if (enodeType == HKB_NODE_TYPE_BONE_SWITCH_GENERATOR)
        {
            BSBoneSwitchGenerator& boneSwitch = static_cast<BSBoneSwitchGenerator&>(arNode);
            hkbNode* pdefault = GetNodeClone(arContext, boneSwitch.pDefaultGenerator, arRecursionParams);
            if (pdefault)
            {
                bresult = GraphInspectionHelper(arContext, arConfig, arInspect, *pdefault, arRecursionParams, arNodeMap) || bresult;
            }
            RecursionParameters recursionParams = arRecursionParams;
            recursionParams.fMotionWeight = 0.0f;
            for (int i = 0; i < boneSwitch.ChildrenA.getSize(); ++i)
            {
                if (boneSwitch.ChildrenA[i])
                {
                    hkbNode* pchild = GetBoneChildClone(arContext, boneSwitch.ChildrenA[i], arRecursionParams);
                    if (pchild)
                    {
                        bresult = GraphInspectionHelper(arContext, arConfig, arInspect, *pchild, recursionParams, arNodeMap) || bresult;
                    }
                }
            }
            brecurseChildren = false;
        }
        else if (arRecursionParams.InactiveAndDepth > 0 && ((enodeType == HKB_NODE_TYPE_BLENDER_GENERATOR && arNode.getClassType() == &hkbPoseMatchingGenerator_staticClass()) || (arConfig.bCheckAllMSGChildren && enodeType == HKB_NODE_TYPE_MANUAL_SELECTOR_GENERATOR)))
        {
            brecurseChildren = false;
            hkbNode::GetChildrenFlags eflags = arConfig.bCheckModifiers ? 0 : hkbNode::FLAG_GENERATORS_ONLY;
            hkLocalArray<hkbNode::ChildInfo> childInfos(arNode.getMaxNumChildren(eflags));
            hkbNode::ChildrenInfo childInfo(childInfos);
            arNode.getChildren(eflags, childInfo);
            for (int i = 0; i < childInfo.m_childInfos.getSize(); ++i)
            {
                if (childInfo.m_childInfos[i].m_node)
                {
                    bresult = GraphInspectionHelper(arContext, arConfig, arInspect, *childInfo.m_childInfos[i].m_node, arRecursionParams, arNodeMap) || bresult;
                }
            }
        }
        else if (enodeType == HKB_NODE_TYPE_LAYER_GENERATOR)
        {
            hkbLayerGenerator& layerGenerator = static_cast<hkbLayerGenerator&>(arNode);
            arInspect.InspectGenerator(arContext, arNode, arRecursionParams);
            if (arRecursionParams.InactiveAndDepth > 0 && !arConfig.bInitiallyInactive)
            {
                BShkbUtils::CopyVariablesToMembersToNode(arNode, arContext);
            }
            RecursionParameters recursionParams;
            for (int i = 0; i < layerGenerator.m_layers.getSize(); ++i)
            {
                hkbLayer* player = layerGenerator.m_layers[i];
                if (player && player->m_generator)
                {
                    recursionParams = arRecursionParams;

                    if (arRecursionParams.InactiveAndDepth > 0)
                    {
                        recursionParams.fBlendWeight *= player->m_onByDefault ? player->m_weight : 0.0f;
                        recursionParams.fMotionWeight *= (player->m_onByDefault && player->m_useMotion) ? player->m_weight : 0.0f;
                    }
                    else
                    {
                        hkbLayerGeneratorLayerInternalState* pinternalState = (i >= 0 && i < layerGenerator.m_layerInternalStates.getSize()) ? &layerGenerator.m_layerInternalStates[i] : 0;
                        if (pinternalState)
                        {
                            recursionParams.fBlendWeight *= pinternalState->m_weight;
                            recursionParams.fMotionWeight *= pinternalState->m_useMotion ? pinternalState->m_weight : 0.0f;
                        }
                    }
                    hkbBehaviorGraph* prootBehavior = arContext.m_rootBehavior ? arContext.m_rootBehavior : arContext.m_character->m_behaviorGraph;
                    hkbNode* pchild = GetNodeCloneFromRoot(prootBehavior, layerGenerator.m_layers[i]->m_generator, arRecursionParams);
                    if (pchild)
                    {
                        bresult = GraphInspectionHelper(arContext, arConfig, arInspect, *pchild, recursionParams, arNodeMap) || bresult;
                    }
                }
            }
            brecurseChildren = false;
            binspectGenerator = false;
        }
        else if (arConfig.bCheckModifiers && !arNode.isGenerator())
        {
            arInspect.InspectModifier(arContext, arNode, arRecursionParams);
            if (arRecursionParams.InactiveAndDepth > 0)
            {
                int imaxChildren = arNode.getMaxNumChildren(0);
                if (imaxChildren > 0)
                {
                    hkLocalArray<hkbNode::ChildInfo> childInfos(imaxChildren);
                    hkbNode::ChildrenInfo childInfo(childInfos);
                    arNode.getChildren(0, childInfo);
                    for (int i = 0; i < childInfos.getSize(); ++i)
                    {
                        if (childInfos[i].m_node)
                        {
                            bresult = GraphInspectionHelper(arContext, arConfig, arInspect, *childInfos[i].m_node, arRecursionParams, arNodeMap) || bresult;
                        }
                    }
                }
                brecurseChildren = false;
            }
        }
        else if (arConfig.bCheckModifiers && arRecursionParams.InactiveAndDepth > 0 && enodeType == HKB_NODE_TYPE_MODIFIER_GENERATOR)
        {
            hkbModifierGenerator& modifierGenerator = static_cast<hkbModifierGenerator&>(arNode);
            if (modifierGenerator.m_modifier)
            {
                bresult = GraphInspectionHelper(arContext, arConfig, arInspect, *modifierGenerator.m_modifier, arRecursionParams, arNodeMap) || bresult;
            }
        }
        else if (arConfig.bCheckClips && arConfig.bInitiallyInactive && enodeType == HKB_NODE_TYPE_SYNCHRONIZED_CLIP_GENERATOR)
        {
            BSSynchronizedClipGenerator& syncClip = static_cast<BSSynchronizedClipGenerator&>(arNode);
            if (syncClip.pClipGenerator)
            {
                bresult = GraphInspectionHelper(arContext, arConfig, arInspect, *syncClip.pClipGenerator, arRecursionParams, arNodeMap) || bresult;
            }
        }

        if (binspectGenerator)
        {
            arInspect.InspectGenerator(arContext, arNode, arRecursionParams);
        }

        if (brecurseChildren)
        {
            if (arRecursionParams.InactiveAndDepth > 0)
            {
                hkbNode* pinactiveChild = GraphInspectionInactiveHelper(arContext, arNode, enodeType, arConfig.bInitiallyInactive);
                if (pinactiveChild)
                {
                    bresult = GraphInspectionHelper(arContext, arConfig, arInspect, *pinactiveChild, arRecursionParams, arNodeMap) || bresult;
                }
            }
            else
            {
                hkbNode::GetChildrenFlags eflags = (arConfig.bCheckModifiers ? 0 : hkbNode::FLAG_GENERATORS_ONLY) | hkbNode::FLAG_ACTIVE_ONLY;
                hkLocalArray<hkbNode::ChildInfo> childInfos(arNode.getMaxNumChildren(eflags));
                hkbNode::ChildrenInfo childInfo(childInfos);
                arNode.getChildren(eflags, childInfo);
                if (bisTransitionEffect && childInfo.m_childInfos.getSize() == 2)
                {
                    float fblendFraction = 0.0f;
                    float ftoWeightFraction = 0.0f;
                    GetRecursionInfoFromTransitionEffect(arNode, arConfig.fOffsetTime, fblendFraction, ftoWeightFraction);
                    hkbNode* pfromNode = GetNodeClone(arContext, childInfo.m_childInfos[0].m_node, arRecursionParams);
                    hkbNode* ptoNode = GetNodeClone(arContext, childInfo.m_childInfos[1].m_node, arRecursionParams);
                    if (pfromNode && pfromNode->m_cloneState != hkbNode::CLONE_STATE_TEMPLATE)
                    {
                        RecursionParameters recursionParams = arRecursionParams;
                        recursionParams.fBlendWeight *= fblendFraction;
                        recursionParams.fMotionWeight *= ftoWeightFraction;
                        bresult = GraphInspectionHelper(arContext, arConfig, arInspect, *pfromNode, recursionParams, arNodeMap) || bresult;
                    }
                    if (ptoNode)
                    {
                        RecursionParameters recursionParams = arRecursionParams;
                        recursionParams.fBlendWeight *= 1.0f - fblendFraction;
                        recursionParams.fMotionWeight *= 1.0f - ftoWeightFraction;
                        bresult = GraphInspectionHelper(arContext, arConfig, arInspect, *ptoNode, recursionParams, arNodeMap) || bresult;
                    }
                }
                else
                {
                    for (int i = 0; i < childInfo.m_childInfos.getSize(); ++i)
                    {
                        hkbNode* pchild = GetNodeClone(arContext, childInfo.m_childInfos[i].m_node, arRecursionParams);
                        if (pchild)
                        {
                            bresult = GraphInspectionHelper(arContext, arConfig, arInspect, *pchild, arRecursionParams, arNodeMap) || bresult;
                        }
                    }
                }
            }
        }

        if (brestoreBehavior)
        {
            arContext.m_behavior = ppreviousBehavior;
        }
        return bresult;
    }
}
