#include "hkPlanarPrelude.h"
#include "hkbContext.h"
#include "hkbGeneratorOutput.h"
#include "types/hkCriticalSection.h"

class hkaBone;
class hkaSkeletonMapper;
class hkaMirroredSkeleton;
class hkbAnimationBindingSet;
class hkbCharacterData;
class hkbSymbolIdMap;
class hkbRagdollDriver;
class hkbRagdollInterface;
class hkbRagdollController;
class hkbCharacterControllerDriver;
class hkbFootIkDriver;
class hkbHandIkDriver;
class hkbDockingDriver;
class hkbBehaviorGraph;
class hkbProjectData;
class hkbSpatialQueryInterface;
class hkbWorld;
class hkaBoneAttachment;
class hkbProjectAssetManager;

struct BSIRagdollDriverSingleton
{
    virtual void slot0() = 0;
    virtual void mirrorPose(const hkbContext& context, hkQsTransformf* pose, int numBones) = 0;
    virtual void TransformCharacterWorldSpacePoseToWorldSpaceImpl() = 0;
    virtual hkInt16 mirrorBoneIndex(const hkbContext& context, hkInt16 boneIndex) = 0;
};

extern "C" BSIRagdollDriverSingleton* BSIRagdollDriverSingleton_pInstanceS;
extern "C" hkbPhysicsInterface* hkbContext_getPhysicsInterface(const hkbContext*);
extern "C" void hkbGeneratorOutput_setPoseLocalDense(hkbGeneratorOutput*);

class hkaSkeleton : public hkReferencedObject
{
public:
    hkStringPtr m_name;
    hkArray<hkInt16> m_parentIndices;
    hkArray<hkaBone*> m_bones;
    hkArray<hkQsTransformf> m_referencePose;
};

class hkaSkeletonMapper : public hkReferencedObject
{
public:
    enum ConstraintSource
    {
        NO_CONSTRAINTS = 0,
        REFERENCE_POSE = 1,
        CURRENT_POSE = 2
    };
    void mapPose(const hkQsTransformf* poseA, const hkQsTransformf* poseBLocalSpace, hkQsTransformf* poseBOut, ConstraintSource source) const;
};

class hkbCharacterData : public hkReferencedObject
{
public:
    char m_pad[0x30];
    hkVector4f m_modelUpMS;
};

class hkbCharacterSetup : public hkReferencedObject
{
public:
    hkArray<const hkaSkeletonMapper*> m_retargetingSkeletonMappers;
    const hkaSkeleton* m_animationSkeleton;
    const hkaSkeletonMapper* m_ragdollToAnimationSkeletonMapper;
    const hkaSkeletonMapper* m_animationToRagdollSkeletonMapper;
    hkbAnimationBindingSet* m_animationBindingSet;
    hkbCharacterData* m_data;
};

class hkbCharacter : public hkReferencedObject
{
public:
    char m_pad[0x68];
    hkbCharacterSetup* m_setup;
};

class hkbRagdollInterface : public hkReferencedObject
{
public:
    virtual void isInWorld() = 0;
    virtual void clone() = 0;
    virtual void scaleBy() = 0;
    virtual void* getRigidBody(int idx) const = 0;       // +0x38
    virtual void getConstraintOfBone() = 0;
    virtual void updateConstraints() = 0;
    virtual const hkaSkeleton* getSkeleton() const = 0;  // +0x50
    virtual void setSkeleton() = 0;
    virtual void getPoseWorldSpace() = 0;
    virtual void setPoseWorldSpace() = 0;
    virtual void addToWorld() = 0;
    virtual void removeFromWorld() = 0;
    virtual void setRigidBodyDisabled() = 0;
    virtual void isRigidBodyDisabled() = 0;
    virtual bool hasKeyframedBones() const = 0;          // +0x90
    virtual bool isBoneKeyframed(int idx) const = 0;     // +0x98
    virtual void addRagdollToWorld() = 0;
    virtual void setDisabledRigidBodiesSize() = 0;
    virtual int getNumBones() const = 0;                 // +0xb0
};

class hkaPoseMatchingUtility
{
public:
    struct CandidatePoseInfo
    {
        char m_data[0x20];
    };
    hkaPoseMatchingUtility(hkInt16 rootBoneIdx, hkInt16 otherBoneIdx, hkInt16 anotherBoneIdx, const hkVector4f& rotationAxis);
    void computeReferenceFrame(const hkQsTransformf* poseAModelSpace, const hkQsTransformf* poseBWorldSpace, hkQsTransformf& worldFromModelAOut, hkQsTransformf& worldFromModelBOut) const;

    hkArray<CandidatePoseInfo> m_candidatePoses;
    hkVector4f m_rotationAxis;
    hkInt16 m_rootBoneIdx;
    hkInt16 m_otherBoneIdx;
    hkInt16 m_anotherBoneIdx;
};

class hkbLodUtils
{
public:
    static void __cdecl computeFullPoseModelFromPartialPoseLocal(const hkbGeneratorOutput& output, const hkaSkeleton* skeleton, hkQsTransformf* poseModelOut);
    static void __cdecl mapRagdollPoseUsingPartialLocalPose(const hkQsTransformf* ragdollPoseModel, const hkbGeneratorOutput& output, const hkaSkeletonMapper* mapper, hkQsTransformf* animPoseModelInOut);
};

class hkaSkeletonUtils
{
public:
    static void __cdecl transformLocalPoseToModelPose(int numBones, const hkInt16* parentIndices, const hkQsTransformf* __restrict poseLocal, hkQsTransformf* __restrict poseModelOut);
    static void __cdecl transformModelPoseToLocalPose(int numBones, const hkInt16* parentIndices, const hkQsTransformf* __restrict poseModel, hkQsTransformf* __restrict poseLocalOut);
    static void __cdecl transformWorldPoseToLocalPose(int numBones, const hkInt16* parentIndices, const hkQsTransformf& worldFromModel, const hkQsTransformf* __restrict poseWorld, hkQsTransformf* __restrict poseLocalOut);
    static void __cdecl transformWorldPoseToModelPose(int numBones, const hkQsTransformf& worldFromModel, const hkQsTransformf* __restrict poseWorld, hkQsTransformf* __restrict poseModelOut);
    static void __cdecl blendPoses(hkUint32 numBones, const hkQsTransformf* __restrict poseA, const hkQsTransformf* poseB, hkReal weight, hkQsTransformf* poseOut);
    static void __cdecl getModelSpaceScale(const hkaSkeleton& skeleton, const hkQsTransformf* poseLocal, int boneIndex, hkVector4f& scaleOut);
};

struct hkbGeneratorOutput::Tracks
{
    int m_numBytes;
    int m_numTracks;
    char m_pad[8];
    struct TrackHeader
    {
        hkInt16 m_capacity;
        hkInt16 m_numData;
        hkInt16 m_dataOffset;
        hkInt16 m_elementSizeBytes;
        hkReal m_onFraction;
        hkInt8 m_flags;
        hkInt8 m_type;
    } m_trackHeaders[24];
};

static __forceinline hkQsTransformf& getWorldFromModel(hkbGeneratorOutput& out)
{
    hkbGeneratorOutput::Tracks* t = out.m_tracks;
    return *reinterpret_cast<hkQsTransformf*>(reinterpret_cast<char*>(t) + t->m_trackHeaders[0].m_dataOffset);
}

static __forceinline hkQsTransformf* getPoseLocal(hkbGeneratorOutput& out)
{
    hkbGeneratorOutput::Tracks* t = out.m_tracks;
    return reinterpret_cast<hkQsTransformf*>(reinterpret_cast<char*>(t) + t->m_trackHeaders[2].m_dataOffset);
}

static __forceinline hkBool isTrackValid(const hkbGeneratorOutput& out, int trackId)
{
    const hkbGeneratorOutput::Tracks* t = out.m_tracks;
    return t->m_numTracks > trackId && !(t->m_trackHeaders[trackId].m_flags & 0x10);
}

static __forceinline hkBool isTrackActive(const hkbGeneratorOutput& out, int trackId)
{
    if (isTrackValid(out, trackId))
    {
        return out.m_tracks->m_trackHeaders[trackId].m_onFraction > 0.0f;
    }
    return false;
}

static __forceinline int getTrackNumData(const hkbGeneratorOutput& out, int trackId)
{
    return isTrackValid(out, trackId) ? out.m_tracks->m_trackHeaders[trackId].m_numData : 0;
}


struct hkbGeneratorOutputConstTrack
{
    hkbGeneratorOutput::Tracks::TrackHeader* m_header;
    hkReal* m_data;

    __forceinline hkbGeneratorOutputConstTrack(hkbGeneratorOutput::Tracks* tracks, int trackId)
    {
        m_header = &tracks->m_trackHeaders[trackId];
        m_data = reinterpret_cast<hkReal*>(reinterpret_cast<char*>(tracks) + m_header->m_dataOffset);
    }
};

struct hkbWorldFromModelModeData
{
    hkInt16 m_poseMatchingBone0;
    hkInt16 m_poseMatchingBone1;
    hkInt16 m_poseMatchingBone2;
    hkInt8 m_mode;
};

class hkbRagdollDriver : public hkReferencedObject
{
public:
    hkReal m_ragdollBlendOutTime;                           // 0x10
    hkbWorldFromModelModeData m_worldFromModelModeData;     // 0x14
    hkBool m_autoAddRemoveRagdollToWorld;                   // 0x1c
    hkBool m_useAsynchronousStepping;                       // 0x1d
    hkBool m_wroteTransformToCharacter;                     // 0x1e
    hkQsTransformf m_lastWorldFromModel;                    // 0x20
    hkbWorldFromModelModeData m_worldFromModelModeDataInternal; // 0x50
    hkPointerMap<hkReferencedObject*, hkUint32> m_attachedRigidBodyToIndexMap; // 0x58
    hkbCharacter* m_character;                              // 0x68
    hkbRagdollInterface* m_ragdollInterface;                // 0x70
    hkQsTransformf* m_ragdollPoseWS;                        // 0x78
    hkbRagdollController* m_ragdollPoweredController;       // 0x80
    hkbRagdollController* m_ragdollRigidBodyController;     // 0x88
    hkQsTransformf* m_ragdollPoseHiResLocal;                // 0x90
    hkQsTransformf* m_lastPoseLocal;                        // 0x98
    int m_lastNumPoseLocal;                                 // 0xa0
    hkReal m_lastFrameRigidBodyOnFraction;                  // 0xa4
    hkReal m_lastFramePoweredOnFraction;                    // 0xa8
    hkReal m_timeRigidBodyControllerActive;                 // 0xac
    hkReal m_ragdollBlendOutTimeElapsed;                    // 0xb0
    hkBool m_firstGenerateAfterRagdollIsAddedToWorld;       // 0xb4
    hkBool m_firstGenerateAfterRigidBodyControllerActive;   // 0xb5
    hkBool m_firstGenerateAfterPoweredControllerActive;     // 0xb6
    hkBool m_isEnabled;                                     // 0xb7
    hkBool m_isPoweredControllerEnabled;                    // 0xb8
    hkBool m_isRigidBodyControllerEnabled;                  // 0xb9
    hkBool m_ragdollPoseWasUsed;                            // 0xba
    hkBool m_allBonesKeyframed;                             // 0xbb
    hkBool m_lastDriveHadPoweredRagdoll;                    // 0xbc

private:
    void extractRagdollPoseInternal(
        const hkbContext& context,
        hkbGeneratorOutput& inOut,
        hkReal rigidBodyRagdollOnFraction,
        hkReal poweredRagdollOnFraction,
        bool blendPoses,
        bool computeWorldFromModel,
        int poseMatchingBone0,
        int poseMatchingBone1,
        int poseMatchingBone2);
};

// src: PC_PDB_2019 0x141700e70
void hkbRagdollDriver::extractRagdollPoseInternal(
    const hkbContext& context,
    hkbGeneratorOutput& inOut,
    hkReal rigidBodyRagdollOnFraction,
    hkReal poweredRagdollOnFraction,
    bool blendPoses,
    bool computeWorldFromModel,
    int poseMatchingBone0,
    int poseMatchingBone1,
    int poseMatchingBone2)
{
    m_wroteTransformToCharacter = false;
    if (poseMatchingBone0 == -1)
    {
        hkInt16 b = m_worldFromModelModeDataInternal.m_poseMatchingBone0;
        if (BSIRagdollDriverSingleton_pInstanceS) b = BSIRagdollDriverSingleton_pInstanceS->mirrorBoneIndex(context, b);
        poseMatchingBone0 = b;
    }
    if (poseMatchingBone1 == -1)
    {
        hkInt16 b = m_worldFromModelModeDataInternal.m_poseMatchingBone1;
        if (BSIRagdollDriverSingleton_pInstanceS) b = BSIRagdollDriverSingleton_pInstanceS->mirrorBoneIndex(context, b);
        poseMatchingBone1 = b;
    }
    if (poseMatchingBone2 == -1)
    {
        hkInt16 b = m_worldFromModelModeDataInternal.m_poseMatchingBone2;
        if (BSIRagdollDriverSingleton_pInstanceS) b = BSIRagdollDriverSingleton_pInstanceS->mirrorBoneIndex(context, b);
        poseMatchingBone2 = b;
    }

    const hkaSkeleton* animSkeleton = m_character->m_setup->m_animationSkeleton;
    const hkaSkeleton* ragdollSkeleton = m_ragdollInterface->getSkeleton();
    int numRagdollBones = ragdollSkeleton->m_bones.getSize();
    int numAnimBones = animSkeleton->m_bones.getSize();

    hkQsTransformf* ragdollPoseWS = hkAllocateStack<hkQsTransformf>(numRagdollBones);
    m_ragdollPoseWasUsed = true;
    const hkQsTransformf* srcPose = m_ragdollPoseWS;
    for (int i = 0; i < numRagdollBones; ++i)
    {
        ragdollPoseWS[i] = srcPose[i];
    }
    if (BSIRagdollDriverSingleton_pInstanceS)
    {
        BSIRagdollDriverSingleton_pInstanceS->mirrorPose(context, ragdollPoseWS, numRagdollBones);
    }

    if (computeWorldFromModel &&
        poseMatchingBone0 != -1 && poseMatchingBone1 != -1 && poseMatchingBone2 != -1 &&
        m_isEnabled && (m_isPoweredControllerEnabled || m_isRigidBodyControllerEnabled))
    {
        int numAnim = animSkeleton->m_bones.getSize();
        hkQsTransformf* animPoseMS = hkAllocateStack<hkQsTransformf>(numAnim);
        hkbLodUtils::computeFullPoseModelFromPartialPoseLocal(inOut, animSkeleton, animPoseMS);

        hkQsTransformf* animPoseMappedToRagdollMS = hkAllocateStack<hkQsTransformf>(numRagdollBones);
        hkaSkeletonUtils::transformLocalPoseToModelPose(numRagdollBones, ragdollSkeleton->m_parentIndices.begin(), ragdollSkeleton->m_referencePose.begin(), animPoseMappedToRagdollMS);

        const hkbCharacterSetup* setup = context.m_character->m_setup;
        setup->m_animationToRagdollSkeletonMapper->mapPose(animPoseMS, ragdollSkeleton->m_referencePose.begin(), animPoseMappedToRagdollMS, hkaSkeletonMapper::CURRENT_POSE);

        hkQsTransformf animWorldFromModel;
        hkQsTransformf ragdollWorldFromModel;
        {
            hkaPoseMatchingUtility poseMatchingUtility((hkInt16)poseMatchingBone0, (hkInt16)poseMatchingBone1, (hkInt16)poseMatchingBone2, setup->m_data->m_modelUpMS);
            poseMatchingUtility.computeReferenceFrame(animPoseMappedToRagdollMS, ragdollPoseWS, animWorldFromModel, ragdollWorldFromModel);
        }

        getWorldFromModel(inOut) = ragdollWorldFromModel;
        m_wroteTransformToCharacter = true;

        hkDeallocateStack(animPoseMappedToRagdollMS, numRagdollBones);
        hkDeallocateStack(animPoseMS, numAnim);
    }

    if (m_isEnabled && m_worldFromModelModeDataInternal.m_mode == 4)
    {
        hkReal scale0 = getWorldFromModel(inOut).m_scale.m_quad.m128_f32[0];
        hkQsTransformf rootTransform;
        rootTransform.setIdentity();
        if (m_ragdollInterface->getRigidBody(0) && hkbContext_getPhysicsInterface(&context))
        {
            m_ragdollPoseWasUsed = true;
            rootTransform = m_ragdollPoseWS[0];
            hkaSkeletonUtils::getModelSpaceScale(*m_ragdollInterface->getSkeleton(), m_ragdollInterface->getSkeleton()->m_referencePose.begin(), 0, rootTransform.m_scale);
        }
        if (BSIRagdollDriverSingleton_pInstanceS)
        {
            BSIRagdollDriverSingleton_pInstanceS->mirrorPose(context, &rootTransform, 1);
        }
        hkVector4f s;
        s.setAll(scale0);
        hkVector4f zero;
        zero.setZero();
        rootTransform.m_scale.setXYZ_W(s, zero);
        getWorldFromModel(inOut) = rootTransform;
        m_wroteTransformToCharacter = true;
    }

    int numPoseLocal = getTrackNumData(inOut, 2);
    hkQsTransformf* poseLocal = getPoseLocal(inOut);
    hkVector4f* savedScales = hkAllocateStack<hkVector4f>(numPoseLocal);
    for (int i = 0; i < numPoseLocal; ++i)
    {
        savedScales[i] = poseLocal[i].m_scale;
    }

    hkQsTransformf* ragdollPoseMS = hkAllocateStack<hkQsTransformf>(numRagdollBones);
    if (m_ragdollInterface && m_ragdollInterface->hasKeyframedBones() &&
        m_ragdollInterface->getSkeleton() && m_ragdollInterface->getSkeleton()->m_referencePose.getSize() >= numRagdollBones)
    {
        hkQsTransformf* ragdollPoseLS = hkAllocateStack<hkQsTransformf>(numRagdollBones);
        hkaSkeletonUtils::transformWorldPoseToLocalPose(numRagdollBones, m_ragdollInterface->getSkeleton()->m_parentIndices.begin(), getWorldFromModel(inOut), ragdollPoseWS, ragdollPoseLS);
        int numBones = hkMath::min2(numRagdollBones, m_ragdollInterface->getNumBones());
        for (int i = 0; i < numBones; ++i)
        {
            if (m_ragdollInterface->isBoneKeyframed(i))
            {
                ragdollPoseLS[i] = m_ragdollInterface->getSkeleton()->m_referencePose[i];
            }
        }
        hkaSkeletonUtils::transformLocalPoseToModelPose(numRagdollBones, m_ragdollInterface->getSkeleton()->m_parentIndices.begin(), ragdollPoseLS, ragdollPoseMS);
        hkDeallocateStack(ragdollPoseLS, numRagdollBones);
    }
    else
    {
        hkaSkeletonUtils::transformWorldPoseToModelPose(numRagdollBones, getWorldFromModel(inOut), ragdollPoseWS, ragdollPoseMS);
    }

    hkQsTransformf* animPoseMS = hkAllocateStack<hkQsTransformf>(numAnimBones);
    hkbLodUtils::computeFullPoseModelFromPartialPoseLocal(inOut, animSkeleton, animPoseMS);
    hkbLodUtils::mapRagdollPoseUsingPartialLocalPose(ragdollPoseMS, inOut, context.m_character->m_setup->m_ragdollToAnimationSkeletonMapper, animPoseMS);

    if (blendPoses)
    {
        hkReal blendWeight = 1.0f;
        if (isTrackActive(inOut, 19))
        {
            hkbGeneratorOutputConstTrack t(inOut.m_tracks, 19);
            if (t.m_header->m_numData > 0)
            {
                blendWeight -= t.m_data[0];
            }
        }
        if ((rigidBodyRagdollOnFraction < m_lastFrameRigidBodyOnFraction && poweredRagdollOnFraction == 0.0f) ||
            (poweredRagdollOnFraction < m_lastFramePoweredOnFraction && rigidBodyRagdollOnFraction == 0.0f) ||
            (rigidBodyRagdollOnFraction < m_lastFrameRigidBodyOnFraction && poweredRagdollOnFraction < m_lastFramePoweredOnFraction))
        {
            blendWeight *= (rigidBodyRagdollOnFraction > poweredRagdollOnFraction ? rigidBodyRagdollOnFraction : poweredRagdollOnFraction);
        }
        hkQsTransformf* animPoseLS = hkAllocateStack<hkQsTransformf>(numAnimBones);
        hkaSkeletonUtils::transformModelPoseToLocalPose(numAnimBones, animSkeleton->m_parentIndices.begin(), animPoseMS, animPoseLS);
        hkaSkeletonUtils::blendPoses(numPoseLocal, animPoseLS, reinterpret_cast<hkQsTransformf*>(reinterpret_cast<char*>(inOut.m_tracks) + inOut.m_tracks->m_trackHeaders[2].m_dataOffset), 1.0f - blendWeight, reinterpret_cast<hkQsTransformf*>(reinterpret_cast<char*>(inOut.m_tracks) + inOut.m_tracks->m_trackHeaders[2].m_dataOffset));
        hkDeallocateStack(animPoseLS, numAnimBones);
    }
    else
    {
        hkaSkeletonUtils::transformModelPoseToLocalPose(numPoseLocal, animSkeleton->m_parentIndices.begin(), animPoseMS, getPoseLocal(inOut));
    }

    hkbGeneratorOutput_setPoseLocalDense(&inOut);
    for (int i = 0; i < numPoseLocal; ++i)
    {
        poseLocal[i].m_scale = savedScales[i];
    }

    hkDeallocateStack(animPoseMS, numAnimBones);
    hkDeallocateStack(ragdollPoseMS, numRagdollBones);
    hkDeallocateStack(savedScales, numPoseLocal);
    hkDeallocateStack(ragdollPoseWS, numRagdollBones);
}
