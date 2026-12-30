#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_ALL_MATH_CONSTRUCTORS
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION
#include "f4_common.h"
#include "hkbContext.h"
#include "hkbGeneratorOutput.h"

// src: PDB 1.10.155
struct hkaBone
{
    hkStringPtr m_name;
    hkBool m_lockTranslation;
};

class hkaSkeleton : public hkReferencedObject
{
public:
    hkStringPtr m_name;
    hkArray<hkInt16> m_parentIndices;
    hkArray<hkaBone> m_bones;
    hkArray<hkQsTransformf> m_referencePose;
};

class hkaSkeletonUtils
{
public:
    static void transformLocalPoseToModelPose(int numBones, const hkInt16* parents,
                                              const hkQsTransformf* __restrict localPose,
                                              hkQsTransformf* __restrict modelPose);
};

class hkaSkeletonMapper
{
public:
    enum ConstraintSource { CURRENT_POSE = 2 };

    void mapPose(const hkQsTransformf* sourcePose, const hkQsTransformf* targetLocalPose,
                 hkQsTransformf* targetModelPose, ConstraintSource constraints) const;
};

class hkbRagdollInterface : public hkReferencedObject
{
public:
    virtual bool isInWorld() const;
    virtual hkbRagdollInterface* clone() const;
    virtual void scaleBy(float scale);
    virtual hkReferencedObject* getRigidBodyOfBone(int boneIndex) const;
    virtual hkReferencedObject* getConstraintOfBone(int boneIndex) const;
    virtual void updateConstraints();
    virtual const hkaSkeleton* getSkeleton() const;
    virtual void setSkeleton(hkaSkeleton* skeleton);
    virtual void getPoseWorldSpace(hkQsTransformf* poseOut) const;
};

class hkbCharacterData : public hkReferencedObject
{
public:
    unsigned char m_characterControllerSetup[0x30];
    hkVector4f m_modelUpMS;
};

class hkbAnimationBindingSet;
class hkbCharacterSetup : public hkReferencedObject
{
public:
    hkArray<hkRefPtr<const hkaSkeletonMapper> > m_retargetingSkeletonMappers;
    hkRefPtr<const hkaSkeleton> m_animationSkeleton;
    hkRefPtr<const hkaSkeletonMapper> m_ragdollToAnimationSkeletonMapper;
    hkRefPtr<const hkaSkeletonMapper> m_animationToRagdollSkeletonMapper;
    hkbAnimationBindingSet* m_animationBindingSet;
    hkRefPtr<hkbCharacterData> m_data;
};

class hkbRagdollDriver;
class hkbCharacterControllerDriver;
class hkbFootIkDriver;
class hkbHandIkDriver;
class hkbDockingDriver;
class hkbAiControlDriver;

class hkbCharacter : public hkReferencedObject
{
public:
    hkArray<hkbCharacter*> m_nearbyCharacters;
    hkUint64 m_userData;
    hkInt16 m_currentLod;
    hkInt16 m_numTracksInLod;
    hkbGeneratorOutput* m_generatorOutput;
    hkStringPtr m_name;
    hkbRagdollDriver* m_ragdollDriver;
    hkRefPtr<hkbRagdollInterface> m_ragdollInterface;
    hkbCharacterControllerDriver* m_characterControllerDriver;
    hkbFootIkDriver* m_footIkDriver;
    hkbHandIkDriver* m_handIkDriver;
    hkbDockingDriver* m_dockingDriver;
    hkbAiControlDriver* m_aiControlDriver;
    hkRefPtr<const hkbCharacterSetup> m_setup;
};

struct GeneratorTracks
{
    enum TrackID { TRACK_WORLD_FROM_MODEL = 0, TRACK_POSE = 2 };
    enum TrackFlags { TRACK_FLAG_DISABLED = 0x10 };

    struct TrackMasterHeader
    {
        int m_numBytes;
        int m_numTracks;
        char m_unused[8];
    };

    struct TrackHeader
    {
        hkInt16 m_capacity;
        hkInt16 m_numData;
        hkInt16 m_dataOffset;
        hkInt16 m_elementSizeBytes;
        float m_onFraction;
        hkInt8 m_flags;
        hkInt8 m_type;
    };

    TrackMasterHeader m_masterHeader;
    TrackHeader m_trackHeaders[1];

    __forceinline const TrackHeader& getTrackHeader(TrackID track) const
    {
        return *(m_trackHeaders + track);
    }

    __forceinline hkQsTransformf* getTransformData(TrackID track)
    {
        return reinterpret_cast<hkQsTransformf*>(reinterpret_cast<char*>(this) + getTrackHeader(track).m_dataOffset);
    }
};

static __forceinline GeneratorTracks& getTracks(hkbGeneratorOutput& output)
{
    return *reinterpret_cast<GeneratorTracks*>(output.m_tracks);
}

class hkaAnimationBinding;

class hkaPoseMatchingUtility
{
public:
    struct CandidatePoseInfo
    {
        hkQuaternionf m_reference;
        const hkaAnimationBinding* m_binding;
        float m_time;
    };

    hkaPoseMatchingUtility(hkInt16 rootBone, hkInt16 otherBone, hkInt16 anotherBone, const hkVector4f& upAxis);
    void computeReferenceFrame(const hkQsTransformf* animationPose, const hkQsTransformf* ragdollPose,
                               hkQsTransformf& animWorldFromModel, hkQsTransformf& ragdollWorldFromModel) const;

    hkArrayBase<CandidatePoseInfo> m_candidatePoses;
    hkVector4f m_rotationAxis;
    hkInt16 m_rootBoneIdx;
    hkInt16 m_otherBoneIdx;
    hkInt16 m_anotherBoneIdx;
};

class hkbModifier : public hkReferencedObject
{
    unsigned char m_nodeState[0x48];
};

class hkbComputeWorldFromModelModifier : public hkbModifier
{
public:
    virtual void modify(const hkbContext& context, hkbGeneratorOutput& inOut);

private:
    hkInt16 m_poseMatchingRootBoneIndex;
    hkInt16 m_poseMatchingOtherBoneIndex;
    hkInt16 m_poseMatchingAnotherBoneIndex;
};

extern "C" float hkQsTransformf_identityStorage_2[];

static __forceinline const hkQsTransformf& getIdentityFrame()
{
    union
    {
        const float* storage;
        const hkQsTransformf* transform;
    } identity;
    identity.storage = hkQsTransformf_identityStorage_2;
    return *identity.transform;
}

// src: PC_PDB_2019 0x141f492e0
void hkbComputeWorldFromModelModifier::modify(const hkbContext& context, hkbGeneratorOutput& inOut)
{
    typedef GeneratorTracks Tracks;
    if (!context.m_character)
        return;

    hkbRagdollInterface* ragdoll = context.m_character->m_ragdollInterface;
    if (!ragdoll || !ragdoll->isInWorld()
        || getTracks(inOut).m_masterHeader.m_numTracks <= Tracks::TRACK_POSE
        || (getTracks(inOut).getTrackHeader(Tracks::TRACK_POSE).m_flags & Tracks::TRACK_FLAG_DISABLED))
        return;

    const hkbCharacterSetup* setup = context.m_character->m_setup;
    const hkaSkeleton* animationSkeleton = setup->m_animationSkeleton;
    const int animationBoneCount = animationSkeleton->m_bones.getSize();
    hkQsTransformf* animationPose = hkAllocateStack<hkQsTransformf>(animationBoneCount);
    hkaSkeletonUtils::transformLocalPoseToModelPose(animationSkeleton->m_bones.getSize(),
        animationSkeleton->m_parentIndices.begin(), getTracks(inOut).getTransformData(Tracks::TRACK_POSE),
        animationPose);

    const hkaSkeleton* ragdollSkeleton = ragdoll->getSkeleton();
    const int mappedBoneCount = ragdollSkeleton->m_bones.getSize();
    hkQsTransformf* mappedPose = hkAllocateStack<hkQsTransformf>(mappedBoneCount);
    hkaSkeletonUtils::transformLocalPoseToModelPose(ragdollSkeleton->m_bones.getSize(),
        ragdollSkeleton->m_parentIndices.begin(), ragdollSkeleton->m_referencePose.begin(), mappedPose);
    setup->m_animationToRagdollSkeletonMapper->mapPose(animationPose, ragdollSkeleton->m_referencePose.begin(),
        mappedPose, hkaSkeletonMapper::CURRENT_POSE);

    const int liveBoneCount = ragdollSkeleton->m_bones.getSize();
    hkQsTransformf* livePose = hkAllocateStack<hkQsTransformf>(liveBoneCount);
    ragdoll->getPoseWorldSpace(livePose);

    const int boneCount = static_cast<hkInt16>(ragdoll->getSkeleton()->m_bones.getSize());
    const hkQsTransformf& identity = getIdentityFrame();
    hkQsTransformf rotatedFrame;
    rotatedFrame.m_translation.setRotatedInverseDir(identity.m_rotation, identity.m_translation);
    hkQsTransformf inverse;
    inverse.m_translation.setNeg<4>(rotatedFrame.m_translation);
    inverse.m_rotation.setInverse(identity.m_rotation);
    inverse.m_scale.setReciprocal(identity.m_scale);
    inverse.m_scale.zeroComponent<3>();
    hkLong remaining = boneCount;
    if (remaining > 0)
    {
        hkQsTransformf* cursor = livePose;
        while (remaining != 0)
        {
            hkVector4f rotated;
            rotated._setRotatedDir(inverse.m_rotation, cursor->m_translation);
            cursor->m_translation.setAdd(inverse.m_translation, rotated);
            // Q14: Use the same component snapshots for the vector and scalar parts of the product.
            const hkVector4f frameImaginary = inverse.m_rotation.getImag();
            const hkVector4f boneImaginary = cursor->m_rotation.getImag();
            const hkSimdFloat32 frameReal = frameImaginary.getComponent<3>();
            const hkSimdFloat32 boneReal = boneImaginary.getComponent<3>();
            hkVector4f imaginary;
            imaginary.setCross(frameImaginary, boneImaginary);
            imaginary.addMul(frameReal, boneImaginary);
            imaginary.addMul(boneReal, frameImaginary);
            const hkSimdFloat32 real = (frameReal * boneReal) - frameImaginary.dot<3>(boneImaginary);
            cursor->m_rotation.m_vec.setXYZ_W(imaginary, real);
            cursor->m_scale.mul(inverse.m_scale);
            ++cursor;
            --remaining;
        }
    }

    hkaPoseMatchingUtility poseMatchingUtility(m_poseMatchingRootBoneIndex, m_poseMatchingOtherBoneIndex,
        m_poseMatchingAnotherBoneIndex, setup->m_data->m_modelUpMS);
    hkQsTransformf animWorldFromModel;
    hkQsTransformf ragdollWorldFromModel;
    poseMatchingUtility.computeReferenceFrame(mappedPose, livePose, animWorldFromModel, ragdollWorldFromModel);
    *getTracks(inOut).getTransformData(Tracks::TRACK_WORLD_FROM_MODEL) = ragdollWorldFromModel;
    poseMatchingUtility.m_candidatePoses._clearAndDeallocate(hkContainerHeapAllocator::s_alloc);

    hkDeallocateStack(livePose, liveBoneCount);
    hkDeallocateStack(mappedPose, mappedBoneCount);
    hkDeallocateStack(animationPose, animationBoneCount);
}
