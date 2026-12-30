// src: PC_PDB_2019 0x142009320
// src: PDB 1.10.155 (stand-in types and fields, accessors and function parameters where known)
// src: Havok 2014.1.0 SDK, hkMonitorStream.h (monitor commands and timing)
// The unit's mask table is indexed by four vectors for the Z lane.
#include "f4_common.h"
#define HKMASKALIGN_SPECIAL_MEMBERS
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_BSLookAtModifierUtils
#include "hkPlanarPrelude.h"
#include "hkbContext.h"
#include "hkbGeneratorOutput.h"
#include "shared/hkbVariableBindingSet.h"
#include "shared/hkbGeneratorPartitionInfo.h"

class hkMonitorStream;
extern hkThreadLocalData<hkMonitorStream*> hkMonitorStream__m_instance;

// src: PDB 1.10.155 (class and members)
class hkMonitorStream
{
public:
    struct Command
    {
        const char* m_commandAndMonitor;
    };

    struct TimerCommand : public Command
    {
        hkUint32 m_time0;
        hkUint32 m_time1;

        void setTime()
        {
            m_time0 = static_cast<hkUint32>(__rdtsc());
        }
    };

    struct TimerBeginListCommand : public TimerCommand
    {
        const char* m_nameOfFirstSplit;
    };

    static hkMonitorStream* getInstancePtr()
    {
        return hkMonitorStream__m_instance.getData();
    }

    static hkMonitorStream& getInstance()
    {
        return *getInstancePtr();
    }

    char* getEnd()
    {
        return m_end.val();
    }

    char* getCapacityMinus16()
    {
        return m_capacityMinus16.val();
    }

    hkBool memoryAvailable()
    {
        return getEnd() < getCapacityMinus16();
    }

    void setEnd(char* ptr)
    {
        m_end = ptr;
    }

    hkPadSpu<char*> m_start;
    hkPadSpu<char*> m_end;
    hkPadSpu<char*> m_capacity;
    hkPadSpu<char*> m_capacityMinus16;
    hkBool m_isBufferAllocatedOnTheHeap;
};

// src: PDB 1.10.155 (hkError::messageWarning)
int hkError_messageWarning(int id, const char* description, const char* file, int line);

class hkbEventPayload;
class hkbNode;
class hkbEventQueue;
class hkaPose;
// src: PC_PDB_2019 0x1418bdd50 (hkaPose::calculateBoneModelSpace)
extern const hkQsTransformf& hkaPose_calculateBoneModelSpace(const hkaPose*, int);

// src: PDB 1.10.155 (class and members)
template <typename ElementType>
class hkQueue
{
public:
    void enqueue(const ElementType& element);

    ElementType* m_data;
    int m_capacity;
    int m_head;
    int m_tail;
    int m_elementsInUse;
};

// src: PDB 1.10.155 (class and members)
class hkbSymbolIdMap : public hkReferencedObject
{
public:
    virtual int getExternal(int internal) const;
    virtual int getInternal(int external) const;

    hkArray<int, hkContainerHeapAllocator> m_internalToExternalMap;
    hkPointerMap<int, int, hkContainerHeapAllocator> m_externalToInternalMap;
};

struct hkbNodeInfo;

// src: PDB 1.10.155 (class and members)
class hkbBindable : public hkReferencedObject
{
public:
    hkRefPtr<hkbVariableBindingSet> m_variableBindingSet;
    hkArray<hkbBindable*, hkContainerHeapAllocator> m_cachedBindables;
    hkBool m_areBindablesCached;
    hkBool m_hasEnableChanged;
};

// src: PDB 1.10.155 (node type)
enum hkbNodeType { HKB_NODE_TYPE_INVALID = 0 };

// src: PDB 1.10.155 (class and members)
class hkbNode : public hkbBindable
{
public:
    enum CloneState { CLONE_STATE_DEFAULT, CLONE_STATE_TEMPLATE, CLONE_STATE_CLONE };

    unsigned __int64 m_userData;
    hkStringPtr m_name;
    unsigned short m_id;
    hkEnum<CloneState, signed char> m_cloneState;
    hkEnum<hkbNodeType, unsigned char> m_type;
    hkbNodeInfo* m_nodeInfo;
};

// src: PDB 1.10.155 (class and members)
class hkbModifier : public hkbNode
{
public:
    hkBool m_enable;
    hkBool m_padModifier[3];
};

// src: PDB 1.10.155 (class and members)
class hkbEventBase
{
public:
    hkbEventBase(int id, hkbEventPayload* payload)
        : m_id(id)
        , m_payload(payload)
    {}
    int m_id;
    hkbEventPayload* m_payload;
};

// src: PDB 1.10.155 (class and members)
class hkbEvent : public hkbEventBase
{
public:
    hkbNode* m_sender;

    hkbEvent(int id, hkbEventPayload* payload, hkbNode* sender)
        : hkbEventBase(id, payload)
        , m_sender(sender)
    {}
};

// src: PDB 1.10.155 (class and members)
class hkbEventQueue
{
public:
    hkQueue<hkbEvent> m_queue;
};

// src: PDB 1.10.155 (class and members)
class hkbEventProperty : public hkbEventBase
{
};

// src: PDB 1.10.155 (class and members)
struct BSLookAtModifierBoneData
{
    enum AXIS_COLOR
    {
        Red = 0,
        Green = 1,
        Blue = 2
    };

    void GetFwdAxisMS(const hkQsTransformf& arBoneMS, hkVector4f& arOut) const;
    void GetUpAxisMS(const hkQsTransformf& arBoneMS, hkVector4f& arOut) const;
    void GetSideAxisMS(const hkQsTransformf& arBoneMS, hkVector4f& arOut) const;

    short m_index;
    hkVector4f m_fwdAxisLS;
    hkVector4f m_upAxisLS;
    hkBool m_specifyAxesByColor;
    hkEnum<AXIS_COLOR, signed char> m_forwardAxisColor;
    hkEnum<AXIS_COLOR, signed char> m_upAxisColor;
    float m_limitAngleDegrees;
    float m_limitAngleDegreesLeft;
    float m_limitAngleDegreesRight;
    float m_limitAngleDegreesUp;
    float m_limitAngleDegreesDown;
    float m_onGain;
    float m_offGain;
    float m_onLeadIn;
    float m_offLeadIn;
    hkBool m_rotateAboutAxes;
    hkBool m_enabled;
    hkBool m_drawDebugInfo;
    hkVector4f m_axisFwdLS;
    hkVector4f m_axisUpLS;
    hkVector4f m_axisSideLS;
    hkVector4f m_currentFwdAxisLS;
    hkQuaternionf m_currentRotMS;
    float m_currentGain;
    hkQsTransformf m_defaultRefTransformMS;
    hkQsTransformf m_defaultRefTransformLS;
    float m_defaultOffsetFwd;
    float m_defaultOffsetVert;
    hkQsTransformf m_customRefTransformMS;
    hkQsTransformf m_customRefTransformLS;
    float m_customOffsetFwd;
    float m_customOffsetVert;
    hkQsTransformf m_currentRefTransformMS;
    hkQsTransformf m_currentRefTransformLS;
    float m_currentOffsetFwd;
    float m_currentOffsetVert;
};

// src: PDB 1.10.155 (class and members)
class BSLookAtModifier : public hkbModifier
{
public:
    enum TARGET
    {
        Default = 0,
        AppSupplied = 1,
        Camera = 2
    };

    enum CHARACTER_TYPE
    {
        Generic = 0,
        Biped = 1
    };

    void ResetGains();

    hkBool m_additive;
    hkBool m_clampAdditive;
    hkEnum<TARGET, signed char> m_target;
    hkBool m_HeadTrackingOn1;
    hkBool m_HeadTrackingOn2;
    hkEnum<CHARACTER_TYPE, signed char> m_characterType;
    BSLookAtModifierBoneData m_rootBone;
    hkArray<BSLookAtModifierBoneData, hkContainerHeapAllocator> m_bones;
    hkArray<BSLookAtModifierBoneData, hkContainerHeapAllocator> m_eyeBones;
    hkBool m_useIndividualLimitAngles;
    float m_limitAngleThresholdDegrees;
    hkBool m_continueLookOutsideOfLimit;
    float m_onGain;
    float m_offGain;
    float m_onLeadIn;
    float m_offLeadIn;
    hkBool m_useBoneGains;
    float m_refPoseBlendGain;
    int m_restoreDefaultRefPosEventId;
    hkVector4f m_targetLocation;
    hkBool m_targetOutsideLimits;
    hkbEventProperty m_targetOutOfLimitEvent;
    int m_snapToTargetEventId;
    hkBool m_lookActive;
    hkBool m_modificationActive;
    float m_lookAtCameraX;
    float m_lookAtCameraY;
    float m_lookAtCameraZ;
    hkBool m_drawDebugInfo;
    hkBool m_prevLookAtTarget;
    hkBool m_targetOutsideLimitsPrev;
    hkBool m_buseCustomRefPose;
    float m_refPoseGain;
    hkBool m_snapToTarget;
    float m_timeStep;
    hkBool m_curLookAtTarget;
    hkVector4f m_curTargetLocation;
    hkBool m_ballBonesValid;
};

// src: PDB 1.10.155 (class and members)
class hkbCharacter : public hkReferencedObject
{
public:
    hkArray<hkbCharacter*, hkContainerHeapAllocator> m_nearbyCharacters;
    unsigned __int64 m_userData;
    short m_currentLod;
    short m_numTracksInLod;
    hkbGeneratorOutput* m_generatorOutput;
    hkStringPtr m_name;
    hkRefPtr<class hkbRagdollDriver> m_ragdollDriver;
    hkRefPtr<class hkbRagdollInterface> m_ragdollInterface;
    hkRefPtr<class hkbCharacterControllerDriver> m_characterControllerDriver;
    hkRefPtr<class hkbFootIkDriver> m_footIkDriver;
    hkRefPtr<class hkbHandIkDriver> m_handIkDriver;
    hkRefPtr<class hkbDockingDriver> m_dockingDriver;
    hkRefPtr<hkReferencedObject> m_aiControlDriver;
    hkRefPtr<class hkbCharacterSetup> m_setup;
    hkRefPtr<hkbBehaviorGraph> m_behaviorGraph;
    hkRefPtr<class hkbProjectData> m_projectData;
    hkRefPtr<class hkbAnimationBindingSet> m_animationBindingSet;
    class hkbSpatialQueryInterface* m_spatialQueryInterface;
    class hkbWorld* m_world;
    hkArray<class hkaBoneAttachment*, hkContainerHeapAllocator> m_boneAttachments;
    hkbEventQueue* m_eventQueue;
    void* m_characterLuaState;
    class hkbProjectAssetManager* m_assetManager;
    int m_capabilities;
    int m_effectiveCapabilities;
};


// src: PDB 1.10.155 (class and members)
class hkbGenerator : public hkbNode
{
public:
    hkbGeneratorPartitionInfo m_partitionInfo;
    class hkbGeneratorSyncInfo* m_syncInfo;
    signed char m_pad[4];
};

// src: PDB 1.10.155 (class and members)
class hkbBehaviorGraph : public hkbGenerator
{
public:
    enum VariableMode { VARIABLE_MODE_DISCARD_WHEN_INACTIVE, VARIABLE_MODE_MAINTAIN_VALUES_WHEN_INACTIVE };
    class GlobalTransitionData;

    hkEnum<VariableMode, signed char> m_variableMode;
    hkArray<unsigned short, hkContainerHeapAllocator> m_uniqueIdPool;
    hkPointerMap<unsigned short, class hkbStateMachine*, hkContainerHeapAllocator>* m_idToStateMachineTemplateMap;
    hkArray<int, hkContainerHeapAllocator> m_mirroredExternalIdMap;
    class hkPseudoRandomGenerator* m_pseudoRandomGenerator;
    hkRefPtr<hkbGenerator> m_rootGenerator;
    hkRefPtr<class hkbBehaviorGraphData> m_data;
    hkRefPtr<hkbBehaviorGraph> m_template;
    hkbGenerator* m_rootGeneratorClone;
    hkArray<hkbNodeInfo*, hkContainerHeapAllocator>* m_activeNodes;
    hkRefPtr<GlobalTransitionData> m_globalTransitionData;
    hkRefPtr<hkbSymbolIdMap> m_eventIdMap;
    hkRefPtr<hkbSymbolIdMap> m_attributeIdMap;
    hkRefPtr<hkbSymbolIdMap> m_variableIdMap;
    hkRefPtr<hkbSymbolIdMap> m_characterPropertyIdMap;
    class hkbVariableValueSet* m_variableValueSet;
    hkPointerMap<hkbNode*, hkbNode*, hkContainerHeapAllocator>* m_nodeTemplateToCloneMap;
    hkPointerMap<class hkbStateListener*, class hkbStateListener*, hkContainerHeapAllocator>* m_stateListenerTemplateToCloneMap;
    hkArray<hkbNode*, hkContainerHeapAllocator> m_recentlyCreatedClones;
    struct hkbNodePartitionInfo* m_nodePartitionInfo;
    int m_numIntermediateOutputs;
    hkArray<short, hkContainerHeapAllocator> m_intermediateOutputSizes;
    hkArray<class hkbGenerateNodesJob*, hkContainerHeapAllocator> m_jobs;
    hkArray<void*, hkContainerHeapAllocator> m_allPartitionMemory;
    hkArray<int, hkContainerHeapAllocator> m_internalToRootVariableIdMap;
    hkArray<int, hkContainerHeapAllocator> m_internalToCharacterCharacterPropertyIdMap;
    hkArray<int, hkContainerHeapAllocator> m_internalToRootAttributeIdMap;
    unsigned short m_nextUniqueId;
    hkBool m_isActive;
    hkBool m_isLinked;
    hkBool m_updateActiveNodes;
    hkBool m_updateActiveNodesForEnable;
    hkBool m_checkNodeValidity;
    hkBool m_stateOrTransitionChanged;
};

// src: PDB 1.10.155 (context and character fields, local accessor name)
// Q14: forced inline, kept for the bytes; without it 3457 B against 3473 B, 2524 bytes differing
static __forceinline hkbEventQueue* getContextEventQueue(const hkbContext* ctx)
{
    return ctx->m_eventQueue ? ctx->m_eventQueue : ctx->m_character->m_eventQueue;
}

// src: PDB 1.10.155 (class and members)
class hkaPose
{
public:
    enum PropagateOrNot { DONT_PROPAGATE = 0, PROPAGATE = 1 };
    hkQsTransformf& accessBoneModelSpace(int boneIdx, PropagateOrNot propagateOrNot);

    const class hkaSkeleton* m_skeleton;
    hkArray<hkQsTransformf, hkContainerHeapAllocator> m_localPose;
    hkArray<hkQsTransformf, hkContainerHeapAllocator> m_modelPose;
    hkArray<unsigned int, hkContainerHeapAllocator> m_boneFlags;
    hkBool m_modelInSync;
    hkBool m_localInSync;
    hkArray<float, hkContainerHeapAllocator> m_floatSlotValues;

    int isFlagOn(int boneIdx, unsigned int enumToCheck) const
    {
        return m_boneFlags[boneIdx] & enumToCheck;
    }

    const hkQsTransformf& getBoneModelSpace(int boneIdx) const
    {
        if (!isFlagOn(boneIdx, 2))
            return m_modelPose[boneIdx];
        return hkaPose_calculateBoneModelSpace(this, boneIdx);
    }
};

// src: PDB 1.10.155 (hkaPose::getSyncedPoseLocalSpace)
const hkArray<hkQsTransformf, hkContainerHeapAllocator>& hkaPose_getSyncedPoseLocalSpace(const hkaPose& pose);

namespace BSCustomUtils
{
    // src: PDB 1.10.155 (drawing and interpolation)
    void DrawDebugTripod(const hkQsTransformf& arTransC, float aScale);
    void DrawDebugVector(const hkVector4f& arVectorC, const hkVector4f& arPosC, float aScale, int aiColor);
    float CalcTimeDeltaAdjustedGain(float aGain, float aTimeStep);
    void Slerp(const hkQuaternionf& aQuat1C, const hkQuaternionf& aQuat2C, float aPct, hkQuaternionf& arResult);
    float ComputePitchOffsetBetweenVectors(const hkVector4f& arVectorFrom, const hkVector4f& arVectorTo);
}

// src: PDB 1.10.155 (class and members)
class BSLookAtModifierUtils
{
public:
    struct TargetAngles
    {
        TargetAngles()
        {
            Reset();
        }

        void Reset()
        {
            ForwardPlane = 0.0f;
            VerticalPlane = 0.0f;
        }

        float ForwardPlane;
        float VerticalPlane;
    };

    struct LimitAngles
    {
        LimitAngles()
        {
            Reset();
        }

        void Reset()
        {
            Total = 0.0f;
            FwdNeg = 0.0f;
            FwdPos = 0.0f;
            VertNeg = 0.0f;
            VertPos = 0.0f;
        }

        float Total;
        float FwdNeg;
        float FwdPos;
        float VertNeg;
        float VertPos;
    };

    static void modifyInternal(BSLookAtModifier& arLookAtModifier, hkaPose& arPose, hkbGeneratorOutput& arInOut, const hkbContext* apContext);

protected:
    static void DrawDebugBoneAxis(const hkQsTransformf& arCharacterWorldFromModelC, const hkQsTransformf& arBoneTransMSC,
        const hkVector4f& arBoneAxisLSC, int aiColor);
    static void DrawDebugBoneLimitCone(const hkQsTransformf& arCharacterWorldFromModelC, const hkQsTransformf& arBoneTransMSC,
        const hkVector4f& arBoneAxisMSC, const hkVector4f& arLimitVectorC, float aLimitAngle);
    static void DrawDebugTargetLocation(const hkVector4f& arTargetLocationWSC);
    static void ApplyLookToBone(BSLookAtModifier& arLookAtModifier, const hkQsTransformf& arCharacterWorldFromModelC, BSLookAtModifierBoneData& arBone, hkQsTransformf& arBoneMS, hkaPose& arPose, hkBool wantLookAt, const hkVector4f& targetLocationMS, TargetAngles& arBoneTargetAngles, hkBool& arBoneAtTargetAngle);
};

// src: PDB 1.10.155 (Tracks and the two header layouts. The track types are scoped here with their data.)
struct hkbGeneratorOutput::Tracks
{
    enum TrackFlags { TRACK_FLAG_DISABLED = 0x10 };
    enum TrackTypes { TRACK_TYPE_REAL, TRACK_TYPE_QSTRANSFORM, TRACK_TYPE_BINARY };

    struct TrackMasterHeader
    {
        int m_numBytes;
        int m_numTracks;
        signed char m_unused[8];
    };

    struct TrackHeader
    {
        short m_capacity;
        short m_numData;
        short m_dataOffset;
        short m_elementSizeBytes;
        float m_onFraction;
        hkFlags<TrackFlags, signed char> m_flags;
        hkEnum<TrackTypes, signed char> m_type;
    };

    TrackMasterHeader m_masterHeader;
    TrackHeader m_trackHeaders[1];
};

namespace
{
    // src: PDB 1.10.155 (bone limits and angle helpers)
    void DrawDebugBoneLimitsCone(const BSLookAtModifierBoneData& arBoneDataC,
        const hkQsTransformf& arCharacterWorldFromModelC, const hkQsTransformf& arBoneTransMSC);
    void GetBoneTargetRotation(const BSLookAtModifierBoneData& arBoneC, const hkQsTransformf& arBoneMSC,
        BSLookAtModifierUtils::TargetAngles& arBoneTargetAngles, const hkVector4f& arVecToTargetMSC, hkQuaternionf& arTargetRotMS);
    float GetFwdPlaneAngleToTarget(const hkVector4f& arBoneFwdMSC, const hkVector4f& arBoneUpMSC,
        const hkVector4f& arBoneSideMSC, const hkVector4f& arVecToTargetMSC);
    float GetVerticalPlaneAngleToTarget(const hkVector4f& arBoneUpMSC, const hkVector4f& arVecToTargetMSC);
    void GetBoneLimitsFwd(const BSLookAtModifier& arModifierC, const hkaPose& arPoseC, const int aiBoneCountC,
        const BSLookAtModifierBoneData& arBoneC, float& aFwdPlaneLimitPos, float& aFwdPlaneLimitNeg);
    void GetBoneLimitsVert(const BSLookAtModifier& arModifierC, const hkaPose& arPoseC, const int aiBoneCountC,
        const BSLookAtModifierBoneData& arBoneC, float& aVertPlaneLimitPos, float& aVertPlaneLimitNeg);
    void GetBoneLimits(const BSLookAtModifier& arModifierC, const hkaPose& arPoseC, const int aiBoneCountC,
        const BSLookAtModifierBoneData& arBoneC, BSLookAtModifierUtils::LimitAngles& arBoneLimits);
    void GetTotalBoneLimits(const BSLookAtModifier& arModifierC, const hkaPose& arPoseC, const int aiBoneCountC, BSLookAtModifierUtils::LimitAngles& arBoneLimits, int aiBoneStartIndex);
    void GetTargetAngles(const BSLookAtModifier& arModifierC, const BSLookAtModifierBoneData& arSourceBoneC,
        const hkQsTransformf& arSourceBoneMS, const hkVector4f& arVecToTargetMSC, BSLookAtModifierUtils::TargetAngles& arTargetAnglesTotal);
    void GetTargetInLimits(const BSLookAtModifier& arModifierC, const BSLookAtModifierUtils::TargetAngles& arTargetAnglesTotalC, const BSLookAtModifierUtils::LimitAngles& arLimitAnglesTotalC, hkBool& arbTargetInLimits, hkBool& arbTargetOutsideLimitsAndThreshold);
    void GetBoneTargetAngles(const BSLookAtModifier& arModifierC, const hkaPose& arPoseC, const int aiBoneCountC,
        const BSLookAtModifierUtils::TargetAngles arTargetAnglesTotalC, const BSLookAtModifierUtils::LimitAngles& arLimitAnglesTotalC,
        BSLookAtModifierUtils::TargetAngles* arTargetAnglesA, int aiBoneStartIndex);
    void GetEyeTargetAngles(const BSLookAtModifier& arModifierC, const BSLookAtModifierUtils::TargetAngles arTargetAnglesTotalC, BSLookAtModifierUtils::TargetAngles* arTargetAnglesA);
}

void BSLookAtModifierUtils::modifyInternal(BSLookAtModifier& arLookAtModifier, hkaPose& arPose, hkbGeneratorOutput& arInOut, const hkbContext* apContext)
{
    if (arLookAtModifier.m_drawDebugInfo && arLookAtModifier.m_target != BSLookAtModifier::Camera)
        DrawDebugTargetLocation(arLookAtModifier.m_curTargetLocation);

    if (!arLookAtModifier.m_modificationActive)
        return;

    {
        hkMonitorStream& mStream = hkMonitorStream::getInstance();
        if (mStream.memoryAvailable())
        {
            hkMonitorStream::TimerCommand* h = reinterpret_cast<hkMonitorStream::TimerCommand*>(mStream.getEnd());
            h->m_commandAndMonitor = "TtBSLookAtModifier";
            h->setTime();
            mStream.setEnd(reinterpret_cast<char*>(h + 1));
        }
    }

    const hkbGeneratorOutput::Tracks* poseTracks = arInOut.m_tracks;
    int iLastBoneIndex = (poseTracks->m_masterHeader.m_numTracks > 2 &&
        poseTracks->m_trackHeaders[2].m_flags.noneIsSet(hkbGeneratorOutput::Tracks::TRACK_FLAG_DISABLED)) ? poseTracks->m_trackHeaders[2].m_numData : 0;

    {
        hkMonitorStream& mStream = hkMonitorStream::getInstance();
        if (mStream.memoryAvailable())
        {
            hkMonitorStream::TimerBeginListCommand* h = reinterpret_cast<hkMonitorStream::TimerBeginListCommand*>(mStream.getEnd());
            h->m_commandAndMonitor = "LtDoModification";
            h->m_nameOfFirstSplit = "StDetermineLookatTarget";
            h->setTime();
            mStream.setEnd(reinterpret_cast<char*>(h + 1));
        }
    }

    BSLookAtModifierBoneData& lastBone = arLookAtModifier.m_bones[arLookAtModifier.m_bones.getSize() - 1];

    if (lastBone.m_index < iLastBoneIndex)
    {
        BSLookAtModifierUtils::LimitAngles limitAngles;
        BSLookAtModifierUtils::TargetAngles targetAngles;
        hkQsTransformf boneMS;
        hkVector4f targetLocationClampedMS;
        hkVector4f targetLocationMS;
        float pitchOffset = 0.0f;

        if (arLookAtModifier.m_curLookAtTarget)
        {
            GetTotalBoneLimits(arLookAtModifier, arPose, iLastBoneIndex, limitAngles, 0);

            const hkQsTransformf* boneTransform = 0;
            if (arLookAtModifier.m_additive)
                boneTransform = &lastBone.m_currentRefTransformMS;
            else
                boneTransform = &arPose.getBoneModelSpace(lastBone.m_index);

            hkVector4f vecToTargetMS;

            const hkbGeneratorOutput::Tracks* initialTracks = arInOut.m_tracks;
            const char* initialData = reinterpret_cast<const char*>(initialTracks);
            const hkQsTransformf& initialWorldFromModel = *reinterpret_cast<const hkQsTransformf*>(initialData + initialTracks->m_trackHeaders[0].m_dataOffset);
            vecToTargetMS.setTransformedInversePos(initialWorldFromModel, arLookAtModifier.m_curTargetLocation);
            vecToTargetMS.setSub(vecToTargetMS, boneTransform->m_translation);

            float distanceToTarget = vecToTargetMS.length<3, HK_ACC_MID, HK_SQRT_SET_ZERO>();
            vecToTargetMS.normalize3();

            GetTargetAngles(arLookAtModifier, lastBone, *boneTransform, vecToTargetMS, targetAngles);

            hkBool btargetInLimits = false;
            hkBool btargetOutsideLimitsAndThreshold = false;
            GetTargetInLimits(arLookAtModifier, targetAngles, limitAngles, btargetInLimits, btargetOutsideLimitsAndThreshold);

            if (!btargetInLimits)
            {
                if (btargetOutsideLimitsAndThreshold)
                {
                    if (!arLookAtModifier.m_targetOutsideLimits && arLookAtModifier.m_targetOutOfLimitEvent.m_id != -1)
                    {
                        if (apContext)
                        {
                            hkbSymbolIdMap* eventIdMap = apContext->m_behavior->m_eventIdMap;
                            hkbEventQueue* queue = getContextEventQueue(apContext);
                            hkbEvent event(arLookAtModifier.m_targetOutOfLimitEvent.m_id, arLookAtModifier.m_targetOutOfLimitEvent.m_payload, &arLookAtModifier);
                            if (eventIdMap)
                                event.m_id = eventIdMap->getExternal(event.m_id);
                            queue->m_queue.enqueue(event);
                        }
                        else
                        {
                            char assertBuf[512];
                            hkErrStream ostr(assertBuf, sizeof(assertBuf));
                            ostr << "BSLookAtModifierUtils::modifyInternal - ignoring target outside limits event";
                            hkError_messageWarning(0, assertBuf, "Modifier\\BSLookAt\\BSLookAtModifierUtils.cpp", 610);
                        }
                    }
                    arLookAtModifier.m_targetOutsideLimits = true;
                }
            }
            else
            {
                arLookAtModifier.m_targetOutsideLimits = false;
            }

            if (arLookAtModifier.m_targetOutsideLimits && !arLookAtModifier.m_continueLookOutsideOfLimit)
            {
                targetAngles.Reset();
            }
            else
            {
                hkVector4f lastBoneFwdMS;
                lastBone.GetFwdAxisMS(*boneTransform, lastBoneFwdMS);

                const hkbGeneratorOutput::Tracks* currentTracks = arInOut.m_tracks;
                const char* currentData = reinterpret_cast<const char*>(currentTracks);
                const hkQsTransformf& currentWorldFromModel = *reinterpret_cast<const hkQsTransformf*>(currentData + currentTracks->m_trackHeaders[0].m_dataOffset);
                targetLocationMS.setTransformedInversePos(currentWorldFromModel, arLookAtModifier.m_curTargetLocation);

                if (arLookAtModifier.m_targetOutsideLimits && arLookAtModifier.m_continueLookOutsideOfLimit && !arLookAtModifier.m_useIndividualLimitAngles)
                {
                    hkVector4f characterUpVec(0.0f, 0.0f, 1.0f, 0.0f);
                    hkVector4f crossVec;
                    crossVec.setCross(lastBoneFwdMS, characterUpVec);
                    crossVec.normalize3();

                    float totalAngle = (vecToTargetMS.dot3(crossVec).getReal() >= 0.0f) ? -limitAngles.Total : limitAngles.Total;

                    hkQuaternionf q;
                    q.setAxisAngle(characterUpVec, totalAngle);

                    hkVector4f lastBoneFwdMSAdj = lastBoneFwdMS;
                    lastBoneFwdMSAdj(2) = 0.0f;
                    lastBoneFwdMSAdj.normalize3();

                    hkVector4f targetVec;
                    targetVec.setRotatedDir(q, lastBoneFwdMSAdj);

                    targetAngles.ForwardPlane = limitAngles.Total;

                    targetVec.normalize3();
                    targetVec.mul(distanceToTarget);
                    targetLocationClampedMS.setAdd(targetVec, boneTransform->m_translation);
                }
                else
                {
                    targetLocationClampedMS = targetLocationMS;
                }

                if (arLookAtModifier.m_characterType == BSLookAtModifier::Biped && !arLookAtModifier.m_useIndividualLimitAngles)
                {
                    hkVector4f vecMS;
                    vecMS.setSub(targetLocationClampedMS, boneTransform->m_translation);
                    vecMS.normalize3();
                    pitchOffset = BSCustomUtils::ComputePitchOffsetBetweenVectors(vecMS, lastBoneFwdMS);
                }
            }
        }
        else
        {
            arLookAtModifier.m_targetOutsideLimits = false;
        }

        if (arLookAtModifier.m_targetOutsideLimits != arLookAtModifier.m_targetOutsideLimitsPrev && !arLookAtModifier.m_continueLookOutsideOfLimit)
            arLookAtModifier.ResetGains();

        {
            {
                hkMonitorStream& mStream = hkMonitorStream::getInstance();
                if (mStream.memoryAvailable())
                {
                    hkMonitorStream::TimerCommand* h = reinterpret_cast<hkMonitorStream::TimerCommand*>(mStream.getEnd());
                    h->m_commandAndMonitor = "StApplyLookat";
                    h->setTime();
                    mStream.setEnd(reinterpret_cast<char*>(h + 1));
                }
            }

            BSLookAtModifierUtils::TargetAngles boneTargetAnglesA[64];

            GetBoneTargetAngles(arLookAtModifier, arPose, iLastBoneIndex, targetAngles, limitAngles, boneTargetAnglesA, 0);

            arLookAtModifier.m_lookActive = arLookAtModifier.m_curLookAtTarget && (!arLookAtModifier.m_targetOutsideLimits || arLookAtModifier.m_continueLookOutsideOfLimit);

            hkBool pitchWithinLimit = false;
            if (arLookAtModifier.m_lookActive)
            {
                switch (arLookAtModifier.m_characterType)
                {
                case BSLookAtModifier::Biped:
                    if (!arLookAtModifier.m_useIndividualLimitAngles)
                        pitchWithinLimit = (hkMath::fabs(pitchOffset) < arLookAtModifier.m_bones[arLookAtModifier.m_bones.getSize() - 1].m_limitAngleDegrees * 0.017453292f);
                    break;
                default:
                    break;
                }
            }

            hkBool anyBoneAtTarget = true;
            hkBool firstBone = true;

            for (int i = 0; i < arLookAtModifier.m_bones.getSize(); ++i)
            {
                BSLookAtModifierBoneData& bone = arLookAtModifier.m_bones[i];
                if (bone.m_index >= iLastBoneIndex)
                    continue;

                if (arLookAtModifier.m_additive)
                {
                    if (firstBone)
                    {
                        boneMS = bone.m_currentRefTransformMS;
                        firstBone = false;
                    }
                    else
                    {
                        boneMS.setMulEq(bone.m_currentRefTransformLS);
                    }
                }
                else
                {
                    boneMS = arPose.getBoneModelSpace(bone.m_index);
                }

                hkVector4f targetMS = targetLocationClampedMS;
                if (pitchWithinLimit)
                    targetMS(2) = boneMS.m_translation.getComponent(2);

                BSLookAtModifierUtils::TargetAngles boneTargetAngles = boneTargetAnglesA[i];
                hkBool boneAtTargetAngle = false;

                const hkbGeneratorOutput::Tracks* currentTracks = arInOut.m_tracks;
                const char* currentData = reinterpret_cast<const char*>(currentTracks);
                const hkQsTransformf& currentWorldFromModel = *reinterpret_cast<const hkQsTransformf*>(currentData + currentTracks->m_trackHeaders[0].m_dataOffset);
                BSLookAtModifierUtils::ApplyLookToBone(arLookAtModifier, currentWorldFromModel, bone, boneMS, arPose, arLookAtModifier.m_lookActive, targetMS, boneTargetAngles, boneAtTargetAngle);

                anyBoneAtTarget = anyBoneAtTarget && boneAtTargetAngle;

                if (i < arLookAtModifier.m_bones.getSize() - 1)
                {
                    targetAngles.ForwardPlane -= boneTargetAngles.ForwardPlane;
                    targetAngles.VerticalPlane -= boneTargetAngles.VerticalPlane;
                    GetTotalBoneLimits(arLookAtModifier, arPose, iLastBoneIndex, limitAngles, i + 1);
                    GetBoneTargetAngles(arLookAtModifier, arPose, iLastBoneIndex, targetAngles, limitAngles, boneTargetAnglesA, i + 1);
                }
            }

            GetEyeTargetAngles(arLookAtModifier, targetAngles, boneTargetAnglesA);

            for (int i = 0; i < arLookAtModifier.m_eyeBones.getSize(); ++i)
            {
                BSLookAtModifierBoneData& eyeBone = arLookAtModifier.m_eyeBones[i];
                if (eyeBone.m_index >= iLastBoneIndex)
                    continue;

                boneMS = arLookAtModifier.m_additive ? eyeBone.m_defaultRefTransformMS : arPose.getBoneModelSpace(eyeBone.m_index);

                hkBool boneAtTargetAngle = false;

                const hkbGeneratorOutput::Tracks* currentTracks = arInOut.m_tracks;
                const char* currentData = reinterpret_cast<const char*>(currentTracks);
                const hkQsTransformf& currentWorldFromModel = *reinterpret_cast<const hkQsTransformf*>(currentData + currentTracks->m_trackHeaders[0].m_dataOffset);
                BSLookAtModifierUtils::ApplyLookToBone(arLookAtModifier, currentWorldFromModel, eyeBone, boneMS, arPose, arLookAtModifier.m_lookActive, targetLocationMS, boneTargetAnglesA[i], boneAtTargetAngle);

                anyBoneAtTarget = anyBoneAtTarget && boneAtTargetAngle;
            }

            arLookAtModifier.m_snapToTarget = false;
            arLookAtModifier.m_modificationActive = arLookAtModifier.m_curLookAtTarget || !anyBoneAtTarget;

            {
                hkMonitorStream& mStream = hkMonitorStream::getInstance();
                if (mStream.memoryAvailable())
                {
                    hkMonitorStream::TimerCommand* h = reinterpret_cast<hkMonitorStream::TimerCommand*>(mStream.getEnd());
                    h->m_commandAndMonitor = "StCopyPose";
                    h->setTime();
                    mStream.setEnd(reinterpret_cast<char*>(h + 1));
                }
            }

            hkString::memCpy(reinterpret_cast<char*>(arInOut.m_tracks) + arInOut.m_tracks->m_trackHeaders[2].m_dataOffset, &hkaPose_getSyncedPoseLocalSpace(arPose)[0], iLastBoneIndex * sizeof(hkQsTransformf));

            hkbGeneratorOutput::Tracks* outputTracks = arInOut.m_tracks;
            const hkbGeneratorOutput::Tracks::TrackHeader& poseHeader = outputTracks->m_trackHeaders[2];
            float* boneWeights = reinterpret_cast<float*>(reinterpret_cast<char*>(outputTracks) + poseHeader.m_dataOffset + poseHeader.m_numData * sizeof(hkQsTransformf));
            for (int i = 0; i < ((arInOut.m_tracks->m_masterHeader.m_numTracks > 2 &&
            arInOut.m_tracks->m_trackHeaders[2].m_flags.noneIsSet(hkbGeneratorOutput::Tracks::TRACK_FLAG_DISABLED)) ? arInOut.m_tracks->m_trackHeaders[2].m_numData + 1 : 0); ++i)
                boneWeights[i] = 1.0f;
        }
    }

    {
        hkMonitorStream& mStream = hkMonitorStream::getInstance();
        if (mStream.memoryAvailable())
        {
            hkMonitorStream::TimerCommand* h = reinterpret_cast<hkMonitorStream::TimerCommand*>(mStream.getEnd());
            h->m_commandAndMonitor = "lt";
            h->setTime();
            mStream.setEnd(reinterpret_cast<char*>(h + 1));
        }
    }

    {
        hkMonitorStream& mStream = hkMonitorStream::getInstance();
        if (mStream.memoryAvailable())
        {
            hkMonitorStream::TimerCommand* h = reinterpret_cast<hkMonitorStream::TimerCommand*>(mStream.getEnd());
            h->m_commandAndMonitor = "Et";
            h->setTime();
            mStream.setEnd(reinterpret_cast<char*>(h + 1));
        }
    }
}

namespace
{

    // src: PDB 1.10.155 (GetTotalBoneLimits and parameters)
    void GetTotalBoneLimits(const BSLookAtModifier& arModifierC, const hkaPose& arPoseC, const int aiBoneCountC, BSLookAtModifierUtils::LimitAngles& arBoneLimits, int aiBoneStartIndex)
    {
        arBoneLimits.Reset();
        for (int i = aiBoneStartIndex; i < arModifierC.m_bones.getSize(); ++i)
        {
            const BSLookAtModifierBoneData& bone = arModifierC.m_bones[i];
            if (!bone.m_enabled)
                continue;

            BSLookAtModifierUtils::LimitAngles boneLimits;
            GetBoneLimits(arModifierC, arPoseC, aiBoneCountC, bone, boneLimits);
            if (arModifierC.m_useIndividualLimitAngles)
            {
                arBoneLimits.FwdPos += boneLimits.FwdPos;
                arBoneLimits.FwdNeg += boneLimits.FwdNeg;
                arBoneLimits.VertPos += boneLimits.VertPos;
                arBoneLimits.VertNeg += boneLimits.VertNeg;
            }
            else
            {
                arBoneLimits.Total += boneLimits.Total;
            }
        }
    }

    // src: PDB 1.10.155 (GetTargetAngles and parameters)
    void GetTargetAngles(const BSLookAtModifier& arModifierC, const BSLookAtModifierBoneData& arSourceBoneC,
        const hkQsTransformf& arSourceBoneMS, const hkVector4f& arVecToTargetMSC, BSLookAtModifierUtils::TargetAngles& arTargetAnglesTotal)
    {
        hkVector4f sourceBoneFwdMS;
        arSourceBoneC.GetFwdAxisMS(arSourceBoneMS, sourceBoneFwdMS);
        if (arModifierC.m_useIndividualLimitAngles)
        {
            hkVector4f sourceBoneUpMS;
            hkVector4f sourceBoneSideMS;
            arSourceBoneC.GetUpAxisMS(arSourceBoneMS, sourceBoneUpMS);
            arSourceBoneC.GetSideAxisMS(arSourceBoneMS, sourceBoneSideMS);
            arTargetAnglesTotal.ForwardPlane = GetFwdPlaneAngleToTarget(sourceBoneFwdMS, sourceBoneUpMS, sourceBoneSideMS, arVecToTargetMSC);
            arTargetAnglesTotal.VerticalPlane = GetVerticalPlaneAngleToTarget(sourceBoneUpMS, arVecToTargetMSC);
        }
        else
        {
            arTargetAnglesTotal.ForwardPlane = hkMath::acos(sourceBoneFwdMS.dot3(arVecToTargetMSC).getReal());
        }
    }

    // src: PDB 1.10.155 (GetTargetInLimits and parameters)
    void GetTargetInLimits(const BSLookAtModifier& arModifierC, const BSLookAtModifierUtils::TargetAngles& arTargetAnglesTotalC, const BSLookAtModifierUtils::LimitAngles& arLimitAnglesTotalC, hkBool& arbTargetInLimits, hkBool& arbTargetOutsideLimitsAndThreshold)
    {
        if (arModifierC.m_useIndividualLimitAngles)
        {
            const float forward = arTargetAnglesTotalC.ForwardPlane;
            const float vertical = arTargetAnglesTotalC.VerticalPlane;
            arbTargetInLimits = forward > 0.0f ?
                forward <= arLimitAnglesTotalC.FwdPos : hkMath::fabs(forward) <= arLimitAnglesTotalC.FwdNeg;
            arbTargetInLimits = arbTargetInLimits && (vertical > 0.0f ?
                vertical <= arLimitAnglesTotalC.VertPos : hkMath::fabs(vertical) <= arLimitAnglesTotalC.VertNeg);

            const float threshold = arModifierC.m_limitAngleThresholdDegrees * 0.017453292f;
            arbTargetOutsideLimitsAndThreshold = forward > 0.0f ?
                forward > arLimitAnglesTotalC.FwdPos + threshold : hkMath::fabs(forward) > arLimitAnglesTotalC.FwdNeg + threshold;
            arbTargetOutsideLimitsAndThreshold = arbTargetOutsideLimitsAndThreshold || (vertical > 0.0f ?
                vertical > arLimitAnglesTotalC.VertPos + threshold : hkMath::fabs(vertical) > arLimitAnglesTotalC.VertNeg + threshold);
        }
        else
        {
            arbTargetInLimits = arTargetAnglesTotalC.ForwardPlane <= arLimitAnglesTotalC.Total;
            arbTargetOutsideLimitsAndThreshold = arTargetAnglesTotalC.ForwardPlane >
                arLimitAnglesTotalC.Total + arModifierC.m_limitAngleThresholdDegrees * 0.017453292f;
        }
    }

    // src: PDB 1.10.155 (GetBoneTargetAngles and parameters)
    void GetBoneTargetAngles(const BSLookAtModifier& arModifierC, const hkaPose& arPoseC, const int aiBoneCountC,
        const BSLookAtModifierUtils::TargetAngles arTargetAnglesTotalC, const BSLookAtModifierUtils::LimitAngles& arLimitAnglesTotalC,
        BSLookAtModifierUtils::TargetAngles* arTargetAnglesA, int aiBoneStartIndex)
    {
        for (int i = aiBoneStartIndex; i < arModifierC.m_bones.getSize(); ++i)
        {
            const BSLookAtModifierBoneData& bone = arModifierC.m_bones[i];
            if (!bone.m_enabled)
                continue;

            if (arModifierC.m_useIndividualLimitAngles)
            {
                const float forward = arTargetAnglesTotalC.ForwardPlane;
                const float vertical = arTargetAnglesTotalC.VerticalPlane;
                const float fwdTotal = forward > 0.0f ? arLimitAnglesTotalC.FwdPos : arLimitAnglesTotalC.FwdNeg;
                if (fwdTotal != 0.0f)
                {
                    float fwdPlaneLimitPos, fwdPlaneLimitNeg;
                    GetBoneLimitsFwd(arModifierC, arPoseC, aiBoneCountC, bone, fwdPlaneLimitPos, fwdPlaneLimitNeg);
                    const float share = (forward > 0.0f ? fwdPlaneLimitPos : fwdPlaneLimitNeg) / fwdTotal;
                    arTargetAnglesA[i].ForwardPlane = hkMath::clamp(share * forward, -fwdPlaneLimitNeg, fwdPlaneLimitPos);
                }

                const float vertTotal = vertical > 0.0f ? arLimitAnglesTotalC.VertPos : arLimitAnglesTotalC.VertNeg;
                if (vertTotal != 0.0f)
                {
                    float vertPlaneLimitPos, vertPlaneLimitNeg;
                    GetBoneLimitsVert(arModifierC, arPoseC, aiBoneCountC, bone, vertPlaneLimitPos, vertPlaneLimitNeg);
                    const float share = (vertical > 0.0f ? vertPlaneLimitPos : vertPlaneLimitNeg) / vertTotal;
                    arTargetAnglesA[i].VerticalPlane = hkMath::clamp(share * vertical, -vertPlaneLimitNeg, vertPlaneLimitPos);
                }
            }
            else if (arLimitAnglesTotalC.Total != 0.0f)
            {
                const float limit = bone.m_limitAngleDegrees * 0.017453292f;
                const float share = limit / arLimitAnglesTotalC.Total;
                arTargetAnglesA[i].ForwardPlane = hkMath::clamp(share * arTargetAnglesTotalC.ForwardPlane, 0.0f, limit);
            }
        }
    }

    // src: PDB 1.10.155 (GetEyeTargetAngles and parameters)
    void GetEyeTargetAngles(const BSLookAtModifier& arModifierC, const BSLookAtModifierUtils::TargetAngles arTargetAnglesTotalC, BSLookAtModifierUtils::TargetAngles* arTargetAnglesA)
    {
        for (int i = 0; i < arModifierC.m_eyeBones.getSize(); ++i)
        {
            const BSLookAtModifierBoneData& eyeBone = arModifierC.m_eyeBones[i];
            if (!eyeBone.m_enabled)
                continue;

            if (arModifierC.m_useIndividualLimitAngles)
            {
                arTargetAnglesA[i].ForwardPlane = (arTargetAnglesTotalC.ForwardPlane > 0.0f ?
                    eyeBone.m_limitAngleDegreesRight : eyeBone.m_limitAngleDegreesLeft) * 0.017453292f;
                arTargetAnglesA[i].VerticalPlane = (arTargetAnglesTotalC.VerticalPlane > 0.0f ?
                    eyeBone.m_limitAngleDegreesDown : eyeBone.m_limitAngleDegreesUp) * 0.017453292f;
            }
            else
            {
                arTargetAnglesA[i].ForwardPlane = eyeBone.m_limitAngleDegrees * 0.017453292f;
            }
        }
    }
}

// Debug vector colors (yellow and black).
extern const unsigned int hkColor_YELLOW;
extern const unsigned int hkColor_BLACK;

// src: PC_PDB_2019 0x14200a3e0
void BSLookAtModifierUtils::ApplyLookToBone(BSLookAtModifier& arLookAtModifier, const hkQsTransformf& arCharacterWorldFromModelC,
    BSLookAtModifierBoneData& arBone, hkQsTransformf& arBoneMS, hkaPose& arPose, hkBool wantLookAt,
    const hkVector4f& targetLocationMS, TargetAngles& arBoneTargetAngles, hkBool& arBoneAtTargetAngle)
{
    arBoneAtTargetAngle = false;
    if (arBone.m_index == -1)
        return;

    if (arBone.m_drawDebugInfo)
    {
        if (arLookAtModifier.m_useIndividualLimitAngles)
            BSCustomUtils::DrawDebugTripod(arBoneMS, 15.0f);
        else
            DrawDebugBoneAxis(arCharacterWorldFromModelC, arBoneMS, arBone.m_axisFwdLS, 0xff000000);
    }

    hkVector4f boneFwdMS;
    arBone.GetFwdAxisMS(arBoneMS, boneFwdMS);
    hkVector4f boneTargetFwdMS = boneFwdMS;
    hkQuaternionf targetRotMS;
    targetRotMS.setIdentity();

    if (arBone.m_enabled && wantLookAt)
    {
        // Q14: normalized direction retained for the dot, kept for the bytes (the PDB lists no such local); 3117 B with it (exact), 3116 B without it with 2180 bytes differing.
        hkVector4f directionMS;
        directionMS.setSub(targetLocationMS, arBoneMS.m_translation);
        directionMS.normalize3();
        hkVector4f vecToTargetMS = directionMS;

        if (arLookAtModifier.m_useIndividualLimitAngles)
        {
            if (arBone.m_drawDebugInfo)
                DrawDebugBoneLimitsCone(arBone, arCharacterWorldFromModelC, arBoneMS);
            GetBoneTargetRotation(arBone, arBoneMS, arBoneTargetAngles, vecToTargetMS, targetRotMS);
        }
        else
        {
            // Q14: the cross axis reference reuses the vector, kept for the bytes (the PDB lists no such local); 3117 B with it (exact), 3117 B without it with 5 bytes differing.
            hkVector4f& cross = vecToTargetMS;
            // Q14: the rotation axis is formed in cyclic coordinates, kept for the bytes (the PDB lists no such locals); 3117 B with them (exact), 3117 B with setCross with 5 bytes differing.
            hkVector4f forwardYZX, targetYZX;
            forwardYZX.setPermutation<hkVectorPermutation::YZXW>(boneFwdMS);
            forwardYZX.mul(directionMS);
            targetYZX.setPermutation<hkVectorPermutation::YZXW>(directionMS);
            targetYZX.mul(boneFwdMS);
            targetYZX.sub(forwardYZX);
            cross.setPermutation<hkVectorPermutation::YZXW>(targetYZX);
            cross.normalize3();
            if (arBone.m_drawDebugInfo)
                DrawDebugBoneLimitCone(arCharacterWorldFromModelC, arBoneMS, boneFwdMS, cross, arBone.m_limitAngleDegrees * 0.017453292f);

            if (hkMath::fabs(cross.length3().getReal() - 1.0f) < 0.01f)
            {
                const float angle = hkMath::acos(directionMS.dot3(boneFwdMS).getReal());
                hkQuaternionf q;
                // Q14: bounded rotation, kept for the bytes (the PDB lists no such local); 3117 B with it (exact), 3120 B without it with 1616 bytes differing.
                const float clampedAngle = hkMath::clamp(angle, 0.0f, arBoneTargetAngles.ForwardPlane);
                q.setAxisAngle(cross, clampedAngle);
                // Q14: rotation output, kept for the bytes (the PDB lists no such local); 3117 B with it (exact), 3122 B without it with 2521 bytes differing.
                hkVector4f rotatedFwdMS;
                rotatedFwdMS.setRotatedDir(q, boneFwdMS);
                rotatedFwdMS.normalize3();
                boneTargetFwdMS = rotatedFwdMS;
            }
        }
    }

    const float gain = BSCustomUtils::CalcTimeDeltaAdjustedGain(wantLookAt ?
        (arLookAtModifier.m_useBoneGains ? arBone.m_onGain : arLookAtModifier.m_onGain) :
        (arLookAtModifier.m_useBoneGains ? arBone.m_offGain : arLookAtModifier.m_offGain), arLookAtModifier.m_timeStep);
    const float leadIn = BSCustomUtils::CalcTimeDeltaAdjustedGain(wantLookAt ?
        (arLookAtModifier.m_useBoneGains ? arBone.m_onLeadIn : arLookAtModifier.m_onLeadIn) :
        (arLookAtModifier.m_useBoneGains ? arBone.m_offLeadIn : arLookAtModifier.m_offLeadIn), arLookAtModifier.m_timeStep);
    arBone.m_currentGain += (gain - arBone.m_currentGain) * leadIn;
    const float blend = arLookAtModifier.m_snapToTarget ? 1.0f : arBone.m_currentGain;

    hkQuaternionf rotationToApply;
    // Q14: rotation validity as hkBool; 3117 B with it (exact), 3107 B as a plain bool with 2549 bytes differing.
    hkBool applyRotation = false;
    if (arLookAtModifier.m_useIndividualLimitAngles)
    {
        BSCustomUtils::Slerp(arBone.m_currentRotMS, targetRotMS, blend, arBone.m_currentRotMS);
        hkVector4f currentFwdMS;
        currentFwdMS.setRotatedDir(arBone.m_currentRotMS, boneFwdMS);
        hkVector4f targetFwdMS;
        targetFwdMS.setRotatedDir(targetRotMS, boneFwdMS);
        arBoneAtTargetAngle = hkMath::acos(currentFwdMS.dot3(targetFwdMS).getReal()) < 0.004363323f;
        if (arBone.m_drawDebugInfo)
            BSCustomUtils::DrawDebugVector(currentFwdMS, arBoneMS.m_translation, 10.0f, arBoneAtTargetAngle ? hkColor_YELLOW : hkColor_BLACK);

        // Q14: mark the rotation valid before copying; 3117 B with it (exact), 3109 B marking it after with 1215 bytes differing.
        applyRotation = true;
        rotationToApply = arBone.m_currentRotMS;
    }
    else
    {
        hkVector4f currentFwdMS;
        currentFwdMS.setRotatedDir(arBoneMS.m_rotation, arBone.m_currentFwdAxisLS);
        currentFwdMS.normalize3();
        // Q14: blend for interpolation, kept for the bytes (the PDB lists no such local); 3117 B with it (exact), 3117 B without it with 5 bytes differing.
        const float fraction = blend;
        currentFwdMS.setInterpolate(currentFwdMS, boneTargetFwdMS, fraction);
        currentFwdMS.normalize3();

        hkQuaternionf boneMSInv;
        boneMSInv.setInverse(arBoneMS.m_rotation);
        arBone.m_currentFwdAxisLS.setRotatedDir(boneMSInv, currentFwdMS);
        arBone.m_currentFwdAxisLS.normalize3();

        const float angle = hkMath::acos(currentFwdMS.dot3(boneFwdMS).getReal());
        arBoneAtTargetAngle = angle < 0.004363323f;
        if (arBone.m_drawDebugInfo)
            DrawDebugBoneAxis(arCharacterWorldFromModelC, arBoneMS, arBone.m_currentFwdAxisLS, arBoneAtTargetAngle ? 0xff49b84b : 0xffb84949);

        if (!arBoneAtTargetAngle)
        {
            hkVector4f cross;
            cross.setCross(boneFwdMS, currentFwdMS);
            cross.normalize3();
            if (hkMath::fabs(cross.length3().getReal() - 1.0f) < 0.01f)
            {
                // Q14: mark the axis rotation valid before construction; 3117 B with it (exact), 3117 B marking it after with 3 bytes differing.
                applyRotation = true;
                rotationToApply.setAxisAngle(cross, angle);
            }
        }
    }

    if (arBoneAtTargetAngle)
        arBone.m_currentGain = 0.0f;

    if (applyRotation)
    {
        if (arLookAtModifier.m_additive)
            arBoneMS.m_rotation.setMul(rotationToApply, arBoneMS.m_rotation);
        hkQsTransformf& poseBoneMS = arPose.accessBoneModelSpace(arBone.m_index, hkaPose::PROPAGATE);
        poseBoneMS.m_rotation.setMul(rotationToApply, poseBoneMS.m_rotation);
    }
}
