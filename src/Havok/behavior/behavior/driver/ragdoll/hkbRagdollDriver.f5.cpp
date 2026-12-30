// Functions of Havok/behavior/behavior/driver/ragdoll/hkbRagdollDriver in the original source (src: PDB 1.10.155).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "shared/hkbProjectData.h"
#include "shared/hkbSpatialQueryInterface.h"
#include "shared/hkbGeneratorPartitionInfo.h"
#include "types/hkCriticalSection.h"
#include "types/hkLocalFrame.h"

// @f4 0x1416fde80  Havok/behavior/behavior/driver/ragdoll/hkbRagdollDriver.cpp:588
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#define HK_DISABLE_MATH_CONSTRUCTORS

class hkaBone;
class hkaSkeletonMapper;
class hkbAnimationBindingSet;
class hkbBehaviorGraph;
class hkbCharacter;
class hkbCharacterControllerDriver;
class hkbCharacterData;
class hkbCharacterSetup;
class hkbDockingDriver;
class hkbEventQueue;
class hkbFootIkDriver;
class hkbGeneratorOutputListener;
class hkbHandIkDriver;
class hkbNode;
class hkbNodeInternalStateInfo;
class hkbPhysicsInterface;
class hkbProjectAssetManager;
class hkbRagdollController : public hkReferencedObject {};
class hkbRagdollInterface;
class hkbSharedEventQueue;
class hkbSymbolIdMap;
class hkbSyncVariableSetup;
class hkbWorld;
class hkbAttachmentManager;
class hkaMirroredSkeleton;

struct hkbPoweredRagdollControlData
{
    float m_maxForce;
    float m_tau;
    float m_damping;
    float m_proportionalRecoveryVelocity;
    float m_constantRecoveryVelocity;
    float m_pad[3];
};

struct hkbRigidBodyRagdollControlData
{
    char m_keyFrameControlData[48];
    float m_durationToBlend;
    char m_pad[12];
};

template <typename T>
class hkFixedArray
{
public:
    hkPadSpu<T*> m_data;
    hkPadSpu<int> m_size;

    __forceinline T* begin() { return m_data; }
    __forceinline const T* begin() const { return m_data; }
    __forceinline T& operator[](int i) { return m_data[i]; }
    __forceinline const T& operator[](int i) const { return m_data[i]; }
    __forceinline int getSize() const { return m_size; }
};

template <typename T>
class hkLocalBuffer : public hkFixedArray<T>
{
public:
    __forceinline hkLocalBuffer(int n, const char* name = 0)
    {
        this->m_data = hkAllocateStack<T>(n, name);
        this->m_size = n;
    }

    __forceinline ~hkLocalBuffer()
    {
        hkDeallocateStack<T>(this->m_data, this->m_size);
    }
};

class hkbContext;

class BSIRagdollDriverSingleton
{
public:
    virtual ~BSIRagdollDriverSingleton();
    virtual void TransformWorldSpacePoseToCharacterWorldSpaceImpl(const hkbContext& context, hkQsTransformf* pose, const unsigned int numPoses);
    virtual void TransformCharacterWorldSpacePoseToWorldSpaceImpl(const hkbContext& context, hkQsTransformf* pose, const unsigned int numPoses);
    virtual short GetRagdollBoneIndexImpl(const hkbContext& context, short boneIndex);

    __forceinline static void TransformCharacterWorldSpacePoseToWorldSpace(const hkbContext& context, hkQsTransformf* pose, const unsigned int numPoses);
    __forceinline static short GetRagdollBoneIndex(const hkbContext& context, short boneIndex);
};

extern BSIRagdollDriverSingleton* BSIRagdollDriverSingleton_pInstanceS;

__forceinline void BSIRagdollDriverSingleton::TransformCharacterWorldSpacePoseToWorldSpace(const hkbContext& context, hkQsTransformf* pose, const unsigned int numPoses)
{
    if (BSIRagdollDriverSingleton_pInstanceS)
    {
        BSIRagdollDriverSingleton_pInstanceS->TransformCharacterWorldSpacePoseToWorldSpaceImpl(context, pose, numPoses);
    }
}

__forceinline short BSIRagdollDriverSingleton::GetRagdollBoneIndex(const hkbContext& context, short boneIndex)
{
    if (BSIRagdollDriverSingleton_pInstanceS)
    {
        return BSIRagdollDriverSingleton_pInstanceS->GetRagdollBoneIndexImpl(context, boneIndex);
    }
    return boneIndex;
}

class hkbRigidBodySetup
{
public:
    enum Type
    {
        KEYFRAMED = 0,
        DYNAMIC = 1,
        FIXED = 2
    };
};

struct hkbRagdollControllerSetup
{
    enum Type
    {
        POWERED = 1,
        RIGID_BODY = 2
    };

    hkEnum<Type, signed char> m_type;
};

struct hkbRagdollControllerInstanceSetup
{
    const hkbContext* m_context;
    hkbRagdollInterface* m_ragdollInterface;
};

struct hkbRagdollControllerData
{
    union
    {
        const hkbPoweredRagdollControlData* m_poweredControlData;
        const hkbRigidBodyRagdollControlData* m_rigidBodyControlData;
    };
    signed char m_numControlDatas;
    const int* m_boneIndexToDataIndex;
    const float* m_boneWeights;
    const hkQsTransformf* m_poseLocalSpace;
    const hkQsTransformf* m_worldFromModel;
};

class hkaSkeleton : public hkReferencedObject
{
public:
    hkStringPtr m_name;
    hkArray<short, hkContainerHeapAllocator> m_parentIndices;
    hkArray<hkaBone, hkContainerHeapAllocator> m_bones;
    hkArray<hkQsTransformf, hkContainerHeapAllocator> m_referencePose;
    hkArray<float, hkContainerHeapAllocator> m_referenceFloats;
    hkArray<hkStringPtr, hkContainerHeapAllocator> m_floatSlots;
};

class hkbCharacterSetup : public hkReferencedObject
{
public:
    hkArray<hkRefPtr<const hkaSkeletonMapper>, hkContainerHeapAllocator> m_retargetingSkeletonMappers;
    hkRefPtr<const hkaSkeleton> m_animationSkeleton;
    hkRefPtr<const hkaSkeletonMapper> m_ragdollToAnimationSkeletonMapper;
    hkRefPtr<const hkaSkeletonMapper> m_animationToRagdollSkeletonMapper;
    hkRefPtr<hkbAnimationBindingSet> m_animationBindingSet;
    hkRefPtr<hkbCharacterData> m_data;
    hkRefPtr<const hkaSkeleton> m_unscaledAnimationSkeleton;
    hkRefPtr<hkaMirroredSkeleton> m_mirroredSkeleton;
    hkRefPtr<hkbSymbolIdMap> m_characterPropertyIdMap;
    hkCriticalSection* m_criticalSection;
};

class hkbCharacter : public hkReferencedObject
{
public:
    hkArray<hkbCharacter*, hkContainerHeapAllocator> m_nearbyCharacters;
    unsigned __int64 m_userData;
    short m_currentLod;
    short m_numTracksInLod;
    class hkbGeneratorOutput* m_generatorOutput;
    hkStringPtr m_name;
    hkRefPtr<class hkbRagdollDriver> m_ragdollDriver;
    hkRefPtr<hkbRagdollInterface> m_ragdollInterface;
    hkRefPtr<hkbCharacterControllerDriver> m_characterControllerDriver;
    hkRefPtr<hkbFootIkDriver> m_footIkDriver;
    hkRefPtr<hkbHandIkDriver> m_handIkDriver;
    hkRefPtr<hkbDockingDriver> m_dockingDriver;
    hkRefPtr<hkReferencedObject> m_aiControlDriver;
    hkRefPtr<hkbCharacterSetup> m_setup;
};

class hkbRagdollInterface : public hkReferencedObject
{
public:
    virtual bool isInWorld() const;
    virtual hkbRagdollInterface* clone() const;
    virtual void scaleBy(float);
    virtual hkReferencedObject* getRigidBodyOfBone(int) const;
    virtual hkReferencedObject* getConstraintOfBone(int) const;
    virtual void updateConstraints();
    virtual const hkaSkeleton* getSkeleton() const;
    virtual void setSkeleton(hkaSkeleton*);
    virtual void getPoseWorldSpace(hkQsTransformf*) const;
    virtual void setPoseWorldSpace(const hkQsTransformf*);
    virtual void addToWorld(hkbPhysicsInterface*);
    virtual void removeFromWorld();
};

class hkbPhysicsInterface : public hkReferencedObject
{
public:
    virtual void* createRagdollInterface(const hkbCharacterSetup*, const void*);
    virtual void* createCharacterController(const void*, const void*);
    virtual hkbRagdollController* createRagdollController(const hkbRagdollControllerSetup*, const hkbRagdollControllerInstanceSetup*);
    virtual hkBool* isRigidBodyInWorld(hkBool* result, hkReferencedObject*);
    virtual hkBool* isCollisionEnabled(hkBool* result, unsigned int, unsigned int);
    virtual void getGravity(hkVector4f*);
    virtual void step(float);
    virtual void endFrame();
    virtual void getRigidBodyCenterOfMassImpl(hkReferencedObject*, hkVector4f*);
    virtual void setRigidBodyTransformImpl(hkReferencedObject*, const hkQsTransformf*);
    virtual void getRigidBodyTransformImpl(hkReferencedObject*, hkQsTransformf*);
    virtual void getRigidBodyFutureTransformImpl(hkReferencedObject*, float, hkQsTransformf*);
    virtual const hkLocalFrame* getRigidBodyLocalFrameImpl(hkReferencedObject*);
    virtual void setRigidBodyLinearVelocityImpl(hkReferencedObject*, const hkVector4f*);
    virtual void getRigidBodyLinearVelocityImpl(hkReferencedObject*, hkVector4f*);
    virtual void setRigidBodyAngularVelocityImpl(hkReferencedObject*, const hkVector4f*);
    virtual void getRigidBodyAngularVelocityImpl(hkReferencedObject*, hkVector4f*);
    virtual hkbRigidBodySetup::Type getRigidBodyTypeImpl(hkReferencedObject*) const;
    virtual void setRigidBodyTypeImpl(hkReferencedObject*, hkbRigidBodySetup::Type, hkbRagdollInterface*) const;
};

class hkbContext
{
public:
    hkbPhysicsInterface* getPhysicsInterface() const;
    void unmarkPhysicsForWrite() const;

    hkbCharacter* m_character;
    hkbBehaviorGraph* m_rootBehavior;
    hkbBehaviorGraph* m_behavior;
    const hkPointerMap<const hkbNode*, int, hkContainerHeapAllocator>* m_nodeToIndexMap;
    hkbEventQueue* m_eventQueue;
    hkbSharedEventQueue* m_sharedEventQueue;
    hkbGeneratorOutputListener* m_generatorOutputListener;
    hkbSyncVariableSetup* m_syncVariableSetup;
    hkBool m_eventTriggeredTransition;
    hkPointerMap<short, const hkbNodeInternalStateInfo*, hkContainerHeapAllocator>* m_nodeIdToInternalState;
    hkRefPtr<hkbPhysicsInterface> m_physicsInterface;
    hkbAttachmentManager* m_attachmentManager;
};

extern "C" void hkbContext_markPhysicsForWrite(const hkbContext* context);

class hkbGeneratorOutput
{
public:
    enum TrackFlags
    {
        TRACK_FLAG_ADDITIVE_POSE = 0x1,
        TRACK_FLAG_ADDITIVE_DEPRECATED_POSE = 0x2,
        TRACK_FLAG_PALETTE = 0x4,
        TRACK_FLAG_SPARSE = 0x8,
        TRACK_FLAG_DISABLED = 0x10
    };

    enum TrackTypes
    {
        TRACK_TYPE_REAL = 0x0,
        TRACK_TYPE_QSTRANSFORM = 0x1,
        TRACK_TYPE_BINARY = 0x2
    };

    struct TrackMasterHeader
    {
        int m_numBytes;
        int m_numTracks;
        char m_unused[8];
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

    struct Tracks
    {
        TrackMasterHeader m_masterHeader;
        TrackHeader m_trackHeaders[1];
    };

    class ConstTrack
    {
    public:
        TrackHeader* m_header;
        float* m_data;

        __forceinline ConstTrack(TrackHeader* header, float* data) : m_header(header), m_data(data) {}
        __forceinline const TrackHeader* getTrackHeader() const { return m_header; }
        __forceinline const float* getDataReal() const { return m_data; }
        __forceinline const hkQsTransformf* getDataQsTransform() const { return reinterpret_cast<const hkQsTransformf*>(m_data); }
        __forceinline const signed char* getIndices() const
        {
            int sizeBytes = (m_header->m_capacity * m_header->m_elementSizeBytes + 0xf) & ~0xf;
            return reinterpret_cast<const signed char*>(m_data) + sizeBytes;
        }
        __forceinline int getNumData() const { return m_header->m_numData; }
        __forceinline int getCapacity() const { return m_header->m_capacity; }
        __forceinline float getOnFraction() const { return m_header->m_onFraction; }
    };

    __forceinline bool trackExists(int trackId) const
    {
        return m_tracks->m_masterHeader.m_numTracks > trackId &&
               !(m_tracks->m_trackHeaders[trackId].m_flags.get() & TRACK_FLAG_DISABLED);
    }

    __forceinline bool isValid(int trackId) const
    {
        if (trackExists(trackId))
        {
            return m_tracks->m_trackHeaders[trackId].m_onFraction > 0.0f;
        }
        return false;
    }

    __forceinline ConstTrack getTrack(int trackId) const
    {
        TrackHeader* header = &m_tracks->m_trackHeaders[trackId];
        float* data = reinterpret_cast<float*>(reinterpret_cast<char*>(m_tracks) + header->m_dataOffset);
        return ConstTrack(header, data);
    }

    __forceinline const float* getTrackDataReal(int trackId) const
    {
        return reinterpret_cast<const float*>(reinterpret_cast<const char*>(m_tracks) + m_tracks->m_trackHeaders[trackId].m_dataOffset);
    }

    __forceinline const hkQsTransformf& getWorldFromModel() const
    {
        return *reinterpret_cast<const hkQsTransformf*>(reinterpret_cast<const char*>(m_tracks) + m_tracks->m_trackHeaders[0].m_dataOffset);
    }

    __forceinline const hkQsTransformf* getPoseLocal() const
    {
        return reinterpret_cast<const hkQsTransformf*>(reinterpret_cast<const char*>(m_tracks) + m_tracks->m_trackHeaders[2].m_dataOffset);
    }

    __forceinline int getNumPoseLocal() const
    {
        return trackExists(2) ? m_tracks->m_trackHeaders[2].m_numData : 0;
    }

    __forceinline int getNumBoneWeights() const
    {
        return trackExists(2) ? m_tracks->m_trackHeaders[2].m_numData + 1 : 0;
    }

    __forceinline const float* getBoneWeights() const
    {
        return reinterpret_cast<const float*>(getPoseLocal() + m_tracks->m_trackHeaders[2].m_numData);
    }

    __forceinline const hkbGeneratorPartitionInfo& getPartitionInfo() const
    {
        const hkQsTransformf* pose = getPoseLocal();
        int numWeights = getNumBoneWeights();
        int numWeightsAligned = (numWeights + 3) & ~3;
        return *reinterpret_cast<const hkbGeneratorPartitionInfo*>(
            reinterpret_cast<const float*>(pose + m_tracks->m_trackHeaders[2].m_numData) + numWeightsAligned);
    }

    Tracks* m_tracks;
    bool m_deleteTracks;
};

struct hkbWorldFromModelModeData
{
    enum WorldFromModelMode
    {
        WORLD_FROM_MODEL_MODE_USE_OLD = 0,
        WORLD_FROM_MODEL_MODE_USE_INPUT = 1,
        WORLD_FROM_MODEL_MODE_COMPUTE = 2,
        WORLD_FROM_MODEL_MODE_NONE = 3,
        WORLD_FROM_MODEL_MODE_RAGDOLL = 4
    };

    short m_poseMatchingBone0;
    short m_poseMatchingBone1;
    short m_poseMatchingBone2;
    hkEnum<WorldFromModelMode, signed char> m_mode;
};

class hkaSkeletonUtils
{
public:
    static void transformLocalPoseToWorldPose(int numBones, const short* parentIndices, const hkQsTransformf& worldFromModel, const hkQsTransformf* __restrict poseLocal, hkQsTransformf* __restrict poseWorldOut);
    static void transformWorldPoseToLocalPose(int numBones, const short* parentIndices, const hkQsTransformf& worldFromModel, const hkQsTransformf* __restrict poseWorld, hkQsTransformf* __restrict poseLocalOut);
    static void blendPoses(unsigned int numBones, const hkQsTransformf* __restrict poseA, const hkQsTransformf* poseB, float weight, hkQsTransformf* poseOut);
};

class hkbLodUtils
{
public:
    static void initPoseFromPartialPoseLocal(const hkbGeneratorOutput& generatorOutput, const hkaSkeleton* skeleton, const hkbGeneratorPartitionInfo& partitionInfo, hkQsTransformf* poseLocalOut, int numBones);
};

class hkbRagdollUtils
{
public:
    static void driveControllerToPose(hkbPhysicsInterface* physicsInterface, hkbRagdollControllerSetup& setup, hkbRagdollControllerInstanceSetup& instanceSetup, hkbRagdollControllerData& data, hkBool firstGenerate, float* boneWeights, int numBones, float deltaTime, const hkQsTransformf* poseLocal, int numPoseLocal, const hkQsTransformf& worldFromModel, hkbRagdollController*& controller);
};

class hkbPhysicsUtils
{
public:
    static void applyHardKeyFrame(hkbPhysicsInterface* physicsInterface, const hkVector4f& pos, const hkQuaternionf& rot, float invDeltaTime, hkReferencedObject* rigidBody);
};

class hkbRagdollDriver : public hkReferencedObject
{
public:
    struct KeyframeInfo
    {
        hkVector4f m_targetPosition;
        hkQuaternionf m_targetRotation;
        hkBool m_isKeyframed;
        hkBool m_isTargetValid;
    };

    void driveToPose(float deltaTime, const hkbContext& context, hkbGeneratorOutput& generatorOutput);

    static void scalePose(bool scale, int numBones, const hkQsTransformf* poseIn, hkQsTransformf* poseOut, float scaleFactor);
    static void scaleTransf(bool scale, const hkQsTransformf& transfIn, hkQsTransformf& transfOut);

protected:
    void mapHighResPoseLocalToLowResPoseLocal(const hkQsTransformf* highResPoseLocal, int numHighResBones, hkQsTransformf* lowResPoseLocal, int numLowResBones) const;
    void addRagdollToWorld(const hkbContext& context, hkbGeneratorOutput& generatorOutput, float deltaTime);

public:
    float m_ragdollBlendOutTime;
    hkbWorldFromModelModeData m_worldFromModelModeData;
    hkBool m_autoAddRemoveRagdollToWorld;
    hkBool m_useAsynchronousStepping;
    hkBool m_wroteTransformToCharacter;
    hkQsTransformf m_lastWorldFromModel;
    hkbWorldFromModelModeData m_worldFromModelModeDataInternal;
    hkPointerMap<hkReferencedObject*, unsigned int, hkContainerHeapAllocator> m_attachedRigidBodyToIndexMap;
    hkbCharacter* m_character;
    hkbRagdollInterface* m_ragdollInterface;
    hkQsTransformf* m_ragdollPoseWS;
    hkbRagdollController* m_ragdollPoweredController;
    hkbRagdollController* m_ragdollRigidBodyController;
    hkQsTransformf* m_ragdollPoseHiResLocal;
    hkQsTransformf* m_lastPoseLocal;
    int m_lastNumPoseLocal;
    float m_lastFrameRigidBodyOnFraction;
    float m_lastFramePoweredOnFraction;
    float m_timeRigidBodyControllerActive;
    float m_ragdollBlendOutTimeElapsed;
    hkBool m_firstGenerateAfterRagdollIsAddedToWorld;
    hkBool m_firstGenerateAfterRigidBodyControllerActive;
    hkBool m_firstGenerateAfterPoweredControllerActive;
    hkBool m_isEnabled;
    hkBool m_isPoweredControllerEnabled;
    hkBool m_isRigidBodyControllerEnabled;
    hkBool m_ragdollPoseWasUsed;
    hkBool m_allBonesKeyframed;
    hkBool m_lastDriveHadPoweredRagdoll;
};

// src: PC_PDB_2019 0x1416fde80
void hkbRagdollDriver::driveToPose(float deltaTime, const hkbContext& context, hkbGeneratorOutput& generatorOutput)
{
    if (!m_isEnabled || !generatorOutput.trackExists(2))
    {
        return;
    }

    if (!m_ragdollInterface)
    {
        return;
    }

    hkbPhysicsInterface* physicsInterface = context.getPhysicsInterface();
    if (!physicsInterface)
    {
        return;
    }

    if (deltaTime <= 0.0f)
    {
        m_isPoweredControllerEnabled = generatorOutput.isValid(15);
        m_isRigidBodyControllerEnabled = generatorOutput.isValid(13);

        if (generatorOutput.isValid(16))
        {
            const float* data = generatorOutput.getTrackDataReal(16);
            hkString::memCpy(&m_worldFromModelModeDataInternal, data, sizeof(hkbWorldFromModelModeData));
        }
        else
        {
            m_worldFromModelModeDataInternal = m_worldFromModelModeData;
        }

        addRagdollToWorld(context, generatorOutput, deltaTime);
        return;
    }

    const hkaSkeleton* animSkeleton = m_character->m_setup->m_animationSkeleton;
    const hkaSkeleton* ragdollSkeleton = m_ragdollInterface->getSkeleton();

    int numRagdollBones = static_cast<short>(m_ragdollInterface->getSkeleton()->m_bones.getSize());
    int numAnimBones = animSkeleton->m_bones.getSize();

    hkLocalBuffer<KeyframeInfo> keyframeInfos(numRagdollBones);
    for (int i = 0; i < numRagdollBones; ++i)
    {
        keyframeInfos[i].m_isKeyframed = false;
    }

    const hkbPoweredRagdollControlData* poweredControlData = 0;
    signed char numPoweredControlDatas = 0;
    const hkbRigidBodyRagdollControlData* rigidBodyControlData = 0;
    signed char numRigidBodyControlDatas = 0;

    hkLocalBuffer<int> poweredBoneIndexToDataIndex(numRagdollBones);
    hkLocalBuffer<int> rigidBodyBoneIndexToDataIndex(numRagdollBones);
    hkString::memSet4(poweredBoneIndexToDataIndex.begin(), -1, numRagdollBones);
    hkString::memSet4(rigidBodyBoneIndexToDataIndex.begin(), -1, numRagdollBones);

    hkLocalBuffer<float> rigidBodyBoneWeights(numRagdollBones);
    hkLocalBuffer<float> poweredBoneWeights(numRagdollBones);

    float rigidBodyOnFraction = 0.0f;
    float poweredOnFraction = 0.0f;

    if (generatorOutput.isValid(15))
    {
        m_isPoweredControllerEnabled = true;
        hkbGeneratorOutput::ConstTrack track = generatorOutput.getTrack(15);
        poweredControlData = reinterpret_cast<const hkbPoweredRagdollControlData*>(track.getDataReal());
        poweredOnFraction = track.getOnFraction();
        numPoweredControlDatas = static_cast<signed char>(track.getNumData());
        const signed char* indices = track.getIndices();
        int capacity = track.getCapacity();
        for (int i = 0; i < capacity; ++i)
        {
            poweredBoneIndexToDataIndex[i] = indices[i];
        }
    }

    if (generatorOutput.isValid(13))
    {
        m_isRigidBodyControllerEnabled = true;
        hkbGeneratorOutput::ConstTrack track = generatorOutput.getTrack(13);
        rigidBodyControlData = reinterpret_cast<const hkbRigidBodyRagdollControlData*>(track.getDataReal());
        rigidBodyOnFraction = track.getOnFraction();
        numRigidBodyControlDatas = static_cast<signed char>(track.getNumData());
        const signed char* indices = track.getIndices();
        int capacity = track.getCapacity();
        for (int i = 0; i < capacity; ++i)
        {
            rigidBodyBoneIndexToDataIndex[i] = indices[i];
        }
    }

    static const float NEARLY_ONE = 1.0f;
    bool onlyPowered = false;
    bool poweredOn = (poweredOnFraction <= NEARLY_ONE);
    bool rigidBodyOn = (rigidBodyOnFraction > NEARLY_ONE);
    if (rigidBodyOn && poweredOn)
    {
        rigidBodyOnFraction = 1.0f - poweredOnFraction;
    }
    else
    {
        onlyPowered = true;
    }

    float blendTime = 0.0f;
    if (generatorOutput.isValid(14))
    {
        hkbGeneratorOutput::ConstTrack track = generatorOutput.getTrack(14);
        if (track.getNumData() > 0)
        {
            blendTime = track.getDataReal()[0];
        }
    }

    if (generatorOutput.isValid(17) && generatorOutput.getTrack(17).getOnFraction() >= NEARLY_ONE)
    {
        hkbGeneratorOutput::ConstTrack track = generatorOutput.getTrack(17);
        const float* boneWeights = track.getDataReal();
        int numData = track.getNumData();
        for (int i = 0; i < numData; ++i)
        {
            if (boneWeights[i] >= NEARLY_ONE)
            {
                keyframeInfos[i].m_isKeyframed = true;
                keyframeInfos[i].m_isTargetValid = false;
            }
        }
    }

    if (generatorOutput.isValid(18))
    {
        hkbGeneratorOutput::ConstTrack track = generatorOutput.getTrack(18);
        const hkQsTransformf* transforms = track.getDataQsTransform();
        const signed char* indices = track.getIndices();
        int numData = track.getNumData();
        for (int i = 0; i < numData; ++i)
        {
            int boneIdx = indices[i];
            keyframeInfos[boneIdx].m_isKeyframed = true;
            keyframeInfos[boneIdx].m_isTargetValid = true;
            keyframeInfos[boneIdx].m_targetPosition = transforms[i].m_translation;
            keyframeInfos[boneIdx].m_targetRotation = transforms[i].m_rotation;
        }
    }

    if (generatorOutput.isValid(16))
    {
        const float* data = generatorOutput.getTrackDataReal(16);
        hkString::memCpy(&m_worldFromModelModeDataInternal, data, sizeof(hkbWorldFromModelModeData));
    }
    else
    {
        m_worldFromModelModeDataInternal = m_worldFromModelModeData;
    }

    if (!m_isRigidBodyControllerEnabled && m_ragdollRigidBodyController)
    {
        m_ragdollRigidBodyController->removeReference();
        m_ragdollRigidBodyController = 0;
    }

    if (!m_isPoweredControllerEnabled && m_ragdollPoweredController)
    {
        m_ragdollPoweredController->removeReference();
        m_ragdollPoweredController = 0;
    }

    if (!m_isRigidBodyControllerEnabled && !m_isPoweredControllerEnabled)
    {
        m_ragdollBlendOutTimeElapsed += deltaTime;
        if (m_autoAddRemoveRagdollToWorld && m_ragdollInterface->isInWorld())
        {
            m_ragdollInterface->removeFromWorld();
        }

        if (!m_lastPoseLocal)
        {
            m_lastNumPoseLocal = numAnimBones;
            m_lastPoseLocal = hkAllocateChunk<hkQsTransformf>(numAnimBones, 0);
        }

        if (m_character->m_generatorOutput->getNumPoseLocal() > 0)
        {
            hkString::memCpy16NonEmpty(
                m_lastPoseLocal,
                m_character->m_generatorOutput->getPoseLocal(),
                static_cast<int>((m_lastNumPoseLocal * sizeof(hkQsTransformf)) >> 4));
        }

        m_lastWorldFromModel = m_character->m_generatorOutput->getWorldFromModel();
        m_firstGenerateAfterRagdollIsAddedToWorld = true;
        m_firstGenerateAfterRigidBodyControllerActive = true;
        m_firstGenerateAfterPoweredControllerActive = true;
    }
    else
    {
        m_ragdollBlendOutTimeElapsed = 0.0f;
        if (m_ragdollPoseHiResLocal)
        {
            hkDeallocate(m_ragdollPoseHiResLocal);
            m_ragdollPoseHiResLocal = 0;
        }

        addRagdollToWorld(context, generatorOutput, deltaTime);

        m_isRigidBodyControllerEnabled = false;
        for (int i = 0; i < numRagdollBones; ++i)
        {
            poweredBoneWeights[i] = 0.0f;
            rigidBodyBoneWeights[i] = 0.0f;

            if (poweredBoneIndexToDataIndex[i] == -1)
            {
                if (rigidBodyBoneIndexToDataIndex[i] == -1)
                {
                    if (!keyframeInfos[i].m_isKeyframed)
                    {
                        keyframeInfos[i].m_isKeyframed = true;
                        keyframeInfos[i].m_isTargetValid = false;
                    }
                }
                else
                {
                    rigidBodyBoneWeights[i] = 1.0f;
                    m_isRigidBodyControllerEnabled = true;
                }
            }
            else if (rigidBodyBoneIndexToDataIndex[i] == -1)
            {
                poweredBoneWeights[i] = 1.0f;
            }
            else
            {
                if (onlyPowered)
                {
                    rigidBodyBoneIndexToDataIndex[i] = -1;
                }
                else
                {
                    poweredBoneWeights[i] = poweredOnFraction;
                    rigidBodyBoneWeights[i] = rigidBodyOnFraction;
                    m_isRigidBodyControllerEnabled = true;
                }
            }

            if (poweredBoneIndexToDataIndex[i] != -1 && poweredControlData[poweredBoneIndexToDataIndex[i]].m_maxForce == 0.0f)
            {
                poweredBoneWeights[i] = 0.0f;
            }
        }

        if (!m_isRigidBodyControllerEnabled)
        {
            m_firstGenerateAfterRigidBodyControllerActive = true;
            m_timeRigidBodyControllerActive = 0.0f;
        }

        if (!m_isPoweredControllerEnabled)
        {
            m_firstGenerateAfterPoweredControllerActive = true;
        }

        hkbContext_markPhysicsForWrite(&context);

        for (int i = 0; i < numRagdollBones; ++i)
        {
            hkReferencedObject* rb = m_ragdollInterface->getRigidBodyOfBone(i);
            if (rb)
            {
                hkbRigidBodySetup::Type rbType = physicsInterface->getRigidBodyTypeImpl(rb);
                if (m_attachedRigidBodyToIndexMap.getWithDefault(rb, 0) == 0)
                {
                    if (keyframeInfos[i].m_isKeyframed)
                    {
                        if (rbType != hkbRigidBodySetup::KEYFRAMED)
                        {
                            physicsInterface->setRigidBodyTypeImpl(rb, hkbRigidBodySetup::KEYFRAMED, m_ragdollInterface);
                        }
                    }
                    else
                    {
                        if (rbType == hkbRigidBodySetup::KEYFRAMED)
                        {
                            physicsInterface->setRigidBodyTypeImpl(rb, hkbRigidBodySetup::DYNAMIC, m_ragdollInterface);
                        }
                    }
                }
            }
        }

        if (m_ragdollInterface->isInWorld())
        {
            m_ragdollInterface->updateConstraints();
        }
        context.unmarkPhysicsForWrite();

        bool anyPoweredMotorActive = false;
        if (m_isPoweredControllerEnabled)
        {
            hkbGeneratorOutput::ConstTrack track = generatorOutput.getTrack(15);
            const hkbPoweredRagdollControlData* controlData = reinterpret_cast<const hkbPoweredRagdollControlData*>(track.getDataReal());
            const signed char* indices = track.getIndices();
            if (controlData && indices)
            {
                for (int i = 0; i < numRagdollBones && !anyPoweredMotorActive; ++i)
                {
                    const hkbPoweredRagdollControlData* data = (indices[i] == -1) ? 0 : &controlData[indices[i]];
                    anyPoweredMotorActive = (data != 0 && data->m_maxForce != 0.0f);
                }
            }
            if (!anyPoweredMotorActive && m_lastDriveHadPoweredRagdoll)
            {
                anyPoweredMotorActive = true;
                m_lastDriveHadPoweredRagdoll = false;
            }
            else
            {
                m_lastDriveHadPoweredRagdoll = anyPoweredMotorActive;
            }
        }

        bool anyKeyframed = false;
        for (int i = 0; i < numRagdollBones && !anyKeyframed; ++i)
        {
            hkReferencedObject* rb = m_ragdollInterface->getRigidBodyOfBone(i);
            anyKeyframed = (rb != 0 && keyframeInfos[i].m_isKeyframed && m_attachedRigidBodyToIndexMap.getWithDefault(rb, 0) == 0);
        }

        if (m_isRigidBodyControllerEnabled || anyPoweredMotorActive || anyKeyframed)
        {
            hkLocalBuffer<hkQsTransformf> fullPoseLocal(numAnimBones);
            int numPoseLocal = generatorOutput.getNumPoseLocal();
            const float* boneWeights = generatorOutput.getBoneWeights();
            const hkQsTransformf* highResPoseLocal = generatorOutput.getPoseLocal();

            if (numPoseLocal != numAnimBones || boneWeights[numPoseLocal] == 0.0f)
            {
                hkbLodUtils::initPoseFromPartialPoseLocal(generatorOutput, animSkeleton, generatorOutput.getPartitionInfo(), fullPoseLocal.begin(), numAnimBones);
                highResPoseLocal = fullPoseLocal.begin();
            }

            hkLocalBuffer<hkQsTransformf> lowResPoseLocal(numRagdollBones);
            mapHighResPoseLocalToLowResPoseLocal(highResPoseLocal, numAnimBones, lowResPoseLocal.begin(), numRagdollBones);

            hkLocalBuffer<hkQsTransformf> lowResPoseLocalScaled(numRagdollBones);
            scalePose(true, ragdollSkeleton->m_bones.getSize(), lowResPoseLocal.begin(), lowResPoseLocalScaled.begin(),
                      m_character->m_generatorOutput->getWorldFromModel().m_scale(0));

            hkQsTransformf worldFromModelWS = generatorOutput.getWorldFromModel();
            BSIRagdollDriverSingleton::TransformCharacterWorldSpacePoseToWorldSpace(context, &worldFromModelWS, 1);

            hkQsTransformf worldFromModelScaled;
            scaleTransf(true, worldFromModelWS, worldFromModelScaled);
            worldFromModelScaled.m_scale.setAll3(1.0f);

            if (m_isRigidBodyControllerEnabled)
            {
                if (deltaTime > 0.0f)
                {
                    if (!m_ragdollPoseWS)
                    {
                        m_timeRigidBodyControllerActive = blendTime;
                    }
                    if (m_timeRigidBodyControllerActive < blendTime)
                    {
                        float blendWeight = m_timeRigidBodyControllerActive / blendTime;
                        hkLocalBuffer<hkQsTransformf> ragdollPoseLocal(numRagdollBones);
                        hkaSkeletonUtils::transformWorldPoseToLocalPose(
                            numRagdollBones,
                            m_ragdollInterface->getSkeleton()->m_parentIndices.begin(),
                            worldFromModelWS,
                            m_ragdollPoseWS,
                            ragdollPoseLocal.begin());
                        hkaSkeletonUtils::blendPoses(numRagdollBones, ragdollPoseLocal.begin(), lowResPoseLocal.begin(), blendWeight, lowResPoseLocal.begin());
                    }
                    m_timeRigidBodyControllerActive += deltaTime;
                    scalePose(true, ragdollSkeleton->m_bones.getSize(), lowResPoseLocal.begin(), lowResPoseLocalScaled.begin(),
                              m_character->m_generatorOutput->getWorldFromModel().m_scale(0));
                }

                hkbRagdollControllerSetup rbControllerSetup;
                rbControllerSetup.m_type = hkbRagdollControllerSetup::RIGID_BODY;

                hkbRagdollControllerInstanceSetup rbControllerInstanceSetup;
                rbControllerInstanceSetup.m_context = &context;
                rbControllerInstanceSetup.m_ragdollInterface = m_ragdollInterface;

                hkbRagdollControllerData rbControllerData;
                rbControllerData.m_rigidBodyControlData = rigidBodyControlData;
                rbControllerData.m_numControlDatas = numRigidBodyControlDatas;
                rbControllerData.m_boneIndexToDataIndex = rigidBodyBoneIndexToDataIndex.begin();

                hkbContext_markPhysicsForWrite(&context);
                hkbRagdollUtils::driveControllerToPose(
                    physicsInterface,
                    rbControllerSetup,
                    rbControllerInstanceSetup,
                    rbControllerData,
                    m_firstGenerateAfterRigidBodyControllerActive,
                    rigidBodyBoneWeights.begin(),
                    numRagdollBones,
                    deltaTime,
                    lowResPoseLocalScaled.begin(),
                    numRagdollBones,
                    worldFromModelScaled,
                    m_ragdollRigidBodyController);
                context.unmarkPhysicsForWrite();
            }

            if (m_isPoweredControllerEnabled)
            {
                hkbRagdollControllerSetup poweredControllerSetup;
                poweredControllerSetup.m_type = hkbRagdollControllerSetup::POWERED;

                hkbRagdollControllerInstanceSetup poweredControllerInstanceSetup;
                poweredControllerInstanceSetup.m_context = &context;
                poweredControllerInstanceSetup.m_ragdollInterface = m_ragdollInterface;

                hkbRagdollControllerData poweredControllerData;
                poweredControllerData.m_poweredControlData = poweredControlData;
                poweredControllerData.m_numControlDatas = numPoweredControlDatas;
                poweredControllerData.m_boneIndexToDataIndex = poweredBoneIndexToDataIndex.begin();

                hkbContext_markPhysicsForWrite(&context);
                hkbRagdollUtils::driveControllerToPose(
                    physicsInterface,
                    poweredControllerSetup,
                    poweredControllerInstanceSetup,
                    poweredControllerData,
                    m_isPoweredControllerEnabled && m_firstGenerateAfterPoweredControllerActive,
                    poweredBoneWeights.begin(),
                    numRagdollBones,
                    deltaTime,
                    lowResPoseLocalScaled.begin(),
                    numRagdollBones,
                    worldFromModelScaled,
                    m_ragdollPoweredController);
                context.unmarkPhysicsForWrite();
            }

            hkLocalBuffer<hkQsTransformf> worldPose(numRagdollBones);
            hkQsTransformf worldFromBone;
            worldFromBone.m_scale.set(1.0f, 1.0f, 1.0f, 0.0f);
            int numKeyframedApplied = 0;
            bool worldPoseComputed = false;

            for (int i = 0; i < numRagdollBones; ++i)
            {
                short mappedIdx = BSIRagdollDriverSingleton::GetRagdollBoneIndex(context, static_cast<short>(i));
                hkReferencedObject* rb = m_ragdollInterface->getRigidBodyOfBone(mappedIdx);
                if (rb && keyframeInfos[i].m_isKeyframed && m_attachedRigidBodyToIndexMap.getWithDefault(rb, 0) == 0)
                {
                    if (keyframeInfos[i].m_isTargetValid)
                    {
                        worldFromBone.m_translation = keyframeInfos[i].m_targetPosition;
                        worldFromBone.m_rotation = keyframeInfos[i].m_targetRotation;
                    }
                    else
                    {
                        if (!worldPoseComputed)
                        {
                            hkaSkeletonUtils::transformLocalPoseToWorldPose(
                                numRagdollBones,
                                ragdollSkeleton->m_parentIndices.begin(),
                                worldFromModelScaled,
                                lowResPoseLocalScaled.begin(),
                                worldPose.begin());
                            worldPoseComputed = true;
                        }
                        const hkQsTransformf& bonePose = worldPose[mappedIdx];
                        worldFromBone.m_translation = bonePose.m_translation;
                        worldFromBone.m_rotation = bonePose.m_rotation;
                    }

                    hkbContext_markPhysicsForWrite(&context);
                    hkbPhysicsUtils::applyHardKeyFrame(physicsInterface, worldFromBone.m_translation, worldFromBone.m_rotation, 1.0f / deltaTime, rb);
                    context.unmarkPhysicsForWrite();
                    ++numKeyframedApplied;
                }
            }

            if (numKeyframedApplied == numRagdollBones)
            {
                m_allBonesKeyframed = true;
            }
        }

        if (m_isRigidBodyControllerEnabled)
        {
            m_firstGenerateAfterRigidBodyControllerActive = false;
        }
        if (m_isPoweredControllerEnabled)
        {
            m_firstGenerateAfterPoweredControllerActive = false;
        }
    }
}
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
