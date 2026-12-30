#define g_vectorfConstants g_vectorfConstants_2
#define hkQsTransformf_identityStorage hkQsTransformf_identityStorage_2
#define hkSse_floatTwo hkMath_hkSse_floatTwo
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include "types/hkbAnimationBindingSet.h"

template <typename T> class hkLocalBuffer {
public:
    __forceinline hkLocalBuffer(int size) { m_data = hkAllocateStack<T>(size); m_size = size; }
    __forceinline ~hkLocalBuffer() { hkDeallocateStack<T>(m_data, m_size); }
    __forceinline T* begin() { return m_data; }

    T* m_data;
    int m_size;
};

class hkaSkeleton : public hkReferencedObject {
public:
    hkStringPtr m_name;                       // 10
    hkArray<hkInt16> m_parentIndices;         // 18
    hkArray<char> m_bones;                    // 28
    hkArray<hkQsTransformf> m_referencePose;  // 38
};

class hkaSkeletonMapper {
public:
    enum ConstraintSource { NO_CONSTRAINTS, REFERENCE_POSE, CURRENT_POSE };
    void mapPose(const hkQsTransformf* poseAModelSpace, const hkQsTransformf* originalPoseBLocalSpace,
                 hkQsTransformf* poseBModelSpace, ConstraintSource source) const;
};

class hkaSkeletonUtils {
public:
    static void __cdecl transformLocalPoseToModelPose(int numTransforms, const hkInt16* parentIndices,
                                                      const hkQsTransformf* __restrict poseLocal,
                                                      hkQsTransformf* __restrict poseModelOut);
};

class hkaPoseMatchingUtility {
public:
    struct CandidatePoseInfo {
        hkVector4f m_a;
        hkVector4f m_b;
    };

    hkaPoseMatchingUtility(hkInt16 rootBoneIndex, hkInt16 otherBoneIndex, hkInt16 anotherBoneIndex,
                           const hkVector4f& rotationAxis);
    void computeReferenceFrame(const hkQsTransformf* animPoseModelSpace, const hkQsTransformf* ragdollPoseWorldSpace,
                               hkQsTransformf& animWorldFromModel, hkQsTransformf& ragdollWorldFromModel) const;

    hkArray<CandidatePoseInfo> m_candidatePoses;   // 00
    hkInt16 m_rootBoneIndex;                       // 10
    hkInt16 m_otherBoneIndex;
    hkInt16 m_anotherBoneIndex;
    hkVector4f m_rotationAxis;                     // 20
};

class hkbRagdollInterface : public hkReferencedObject {
public:
    virtual bool isInWorld() const = 0;
    virtual hkbRagdollInterface* clone() const = 0;
    virtual void scaleBy(hkFloat32 scale) = 0;
    virtual void* getRigidBodyOfBone(int index) const = 0;
    virtual void* getConstraintOfBone(int index) const = 0;
    virtual void updateConstraints() = 0;
    virtual const hkaSkeleton* getSkeleton() const = 0;
    virtual void setSkeleton(hkaSkeleton* skeleton) = 0;
    virtual void getPoseWorldSpace(hkQsTransformf* poseWorldSpaceOut) const = 0;

    __forceinline hkInt16 getNumBones() const { return (hkInt16)getSkeleton()->m_bones.getSize(); }

    __forceinline void getPoseModelSpace(hkQsTransformf* poseModelSpaceOut, const hkQsTransformf& worldFromModel) const
    {
        getPoseWorldSpace(poseModelSpaceOut);

        const int numBones = getNumBones();

        hkQsTransformf modelFromWorld;
        modelFromWorld.setInverse(worldFromModel);

        for (int b = 0; b < numBones; b++) {
            poseModelSpaceOut[b].setMul(modelFromWorld, poseModelSpaceOut[b]);
        }
    }
};

class hkbCharacterData {
public:
    char m_pad[0x40];
    hkVector4f m_modelUpMS;   // 40
};

class hkbCharacterSetup {
public:
    char m_pad[0x20];
    const hkaSkeleton* m_animationSkeleton;                          // 20
    const hkaSkeletonMapper* m_ragdollToAnimationSkeletonMapper;     // 28
    const hkaSkeletonMapper* m_animationToRagdollSkeletonMapper;     // 30
    hkbAnimationBindingSet* m_animationBindingSet;                                     // 38
    hkbCharacterData* m_data;                                        // 40
};

class hkbCharacter {
public:
    char m_pad[0x48];
    hkbRagdollInterface* m_ragdollInterface;   // 48
    char m_pad50[0x28];
    hkbCharacterSetup* m_setup;                // 78

    hkbRagdollInterface* getRagdollInterface() const { return m_ragdollInterface; }
    const hkbCharacterSetup* getSetup() const { return m_setup; }
};

class hkbContext {
public:
    hkbCharacter* m_character;

    hkbCharacter* getCharacter() const { return m_character; }
    const hkVector4f& getWorldUpWS() const;
};

class hkbGeneratorOutput {
public:
    struct TrackHeader {
        hkInt16 m_capacity, m_numData, m_dataOffset, m_elementSizeBytes;
        hkFloat32 m_onFraction;
        signed char m_flags, m_type;
    };
    struct Tracks {
        int m_numBytes, m_numTracks;
        char m_masterAlignment[8];
        TrackHeader m_trackHeaders[1];
    };

    hkQsTransformf& accessWorldFromModel()
    {
        return *reinterpret_cast<hkQsTransformf*>(reinterpret_cast<char*>(m_tracks) +
                                                  m_tracks->m_trackHeaders[0].m_dataOffset);
    }

    Tracks* m_tracks;
};

class hkbLodUtils {
public:
    static void __cdecl computeFullPoseModelFromPartialPoseLocal(const hkbGeneratorOutput& output,
                                                                 const hkaSkeleton* skeleton,
                                                                 hkQsTransformf* poseModelOut);
};

class hkbRagdollDriver {
public:
    static void __cdecl scalePose(bool toPhysics, int numTransforms, const hkQsTransformf* unscaled,
                                  hkQsTransformf* scaled, hkFloat32 characterScale);
};

class hkbUtils {
public:
    static void __cdecl alignLocalAxis(const hkQuaternionf& a, const hkQuaternionf& b, const hkVector4f& aAxis,
                                       const hkVector4f& bAxis, hkQuaternionf& bAligned, hkFloat32 fraction,
                                       hkFloat32 minAngle);
};

// The game's hook for ragdoll bone bookkeeping.
class BSIRagdollDriverSingleton {
public:
    virtual ~BSIRagdollDriverSingleton();
    virtual void fixupPose(const hkbContext& context, hkQsTransformf* pose, int numBones);
    virtual void unused10();
    virtual hkInt16 remapBone(const hkbContext& context, hkInt16 boneIndex);
};
extern BSIRagdollDriverSingleton* BSIRagdollDriverSingleton_pInstanceS;

static __forceinline hkInt16 remapRagdollBone(const hkbContext& context, hkInt16 boneIndex)
{
    if (BSIRagdollDriverSingleton_pInstanceS) {
        return BSIRagdollDriverSingleton_pInstanceS->remapBone(context, boneIndex);
    }
    return boneIndex;
}

class hkbGetUpModifier {
public:
    virtual void modify(const hkbContext& context, hkbGeneratorOutput& inOut);

    char m_pad[0x58];
    hkVector4f m_groundNormal;            // 60
    hkFloat32 m_duration;                 // 70
    hkFloat32 m_alignWithGroundDuration;  // 74
    hkInt16 m_rootBoneIndex;              // 78
    hkInt16 m_otherBoneIndex;             // 7a
    hkInt16 m_anotherBoneIndex;           // 7c
    hkFloat32 m_timeSinceBegin;           // 80
    hkFloat32 m_timeStep;                 // 84
    hkBool m_initNextModify;              // 88
};

// src: PC_PDB_2019 0x141ede530
void hkbGetUpModifier::modify(const hkbContext& context, hkbGeneratorOutput& inOut)
{
    const hkbCharacter* character = context.getCharacter();
    if (character == 0) {
        return;
    }

    hkbRagdollInterface* ragdoll = character->getRagdollInterface();
    if (ragdoll == 0) {
        return;
    }

    if (m_initNextModify) {
        const hkbCharacterSetup* setup = character->getSetup();
        const hkInt16 numRagdollBones = ragdoll->getNumBones();

        m_rootBoneIndex = remapRagdollBone(context, m_rootBoneIndex);
        m_otherBoneIndex = remapRagdollBone(context, m_otherBoneIndex);
        m_anotherBoneIndex = remapRagdollBone(context, m_anotherBoneIndex);

        if ((m_rootBoneIndex >= 0) && (m_rootBoneIndex < numRagdollBones) && (m_otherBoneIndex >= 0) &&
            (m_otherBoneIndex < numRagdollBones) && (m_anotherBoneIndex >= 0) &&
            (m_anotherBoneIndex < numRagdollBones) && (m_rootBoneIndex != m_otherBoneIndex) &&
            (m_otherBoneIndex != m_anotherBoneIndex) && (m_anotherBoneIndex != m_rootBoneIndex)) {
            const hkaSkeleton* ragdollSkeleton = ragdoll->getSkeleton();
            const hkaSkeleton* animationSkeleton = context.getCharacter()->getSetup()->m_animationSkeleton;

            // the animation pose in model space
            hkLocalBuffer<hkQsTransformf> animPoseModelSpace(animationSkeleton->m_bones.getSize());
            hkbLodUtils::computeFullPoseModelFromPartialPoseLocal(inOut, animationSkeleton,
                                                                  animPoseModelSpace.begin());

            // map it to the ragdoll skeleton
            hkLocalBuffer<hkQsTransformf> animPoseRagdollSpace(ragdollSkeleton->m_bones.getSize());
            hkaSkeletonUtils::transformLocalPoseToModelPose(ragdollSkeleton->m_bones.getSize(),
                                                            ragdollSkeleton->m_parentIndices.begin(),
                                                            ragdollSkeleton->m_referencePose.begin(),
                                                            animPoseRagdollSpace.begin());
            setup->m_animationToRagdollSkeletonMapper->mapPose(animPoseModelSpace.begin(),
                                                               ragdollSkeleton->m_referencePose.begin(),
                                                               animPoseRagdollSpace.begin(),
                                                               hkaSkeletonMapper::CURRENT_POSE);

            // the current ragdoll pose
            hkLocalBuffer<hkQsTransformf> ragdollPose(ragdollSkeleton->m_bones.getSize());
            ragdoll->getPoseModelSpace(ragdollPose.begin(), hkQsTransformf::getIdentity());

            hkLocalBuffer<hkQsTransformf> scaledRagdollPose(numRagdollBones);
            hkbRagdollDriver::scalePose(false, numRagdollBones, ragdollPose.begin(), scaledRagdollPose.begin(), 1.0f);
            if (BSIRagdollDriverSingleton_pInstanceS) {
                BSIRagdollDriverSingleton_pInstanceS->fixupPose(context, scaledRagdollPose.begin(), numRagdollBones);
            }

            hkaPoseMatchingUtility poseMatchingUtility(m_rootBoneIndex, m_otherBoneIndex, m_anotherBoneIndex,
                                                       setup->m_data->m_modelUpMS);

            hkQsTransformf animFrame;
            hkQsTransformf ragdollFrame;
            poseMatchingUtility.computeReferenceFrame(animPoseRagdollSpace.begin(), scaledRagdollPose.begin(),
                                                      animFrame, ragdollFrame);

            inOut.accessWorldFromModel() = ragdollFrame;
        }

        m_initNextModify = false;
    }

    if (!m_initNextModify) {
        hkFloat32 duration;
        hkVector4f alignTargetAxis;

        if (!m_groundNormal.allEqual<4>(hkVector4f::getZero(), hkSimdFloat32::convert(_mm_set1_ps(1.0e-3f))) &&
            (m_alignWithGroundDuration >= m_timeSinceBegin)) {
            duration = m_alignWithGroundDuration;
            alignTargetAxis = m_groundNormal;
        } else {
            duration = m_duration;
            alignTargetAxis = context.getWorldUpWS();
        }

        hkFloat32 fraction = 1.0f;
        if (duration > m_timeSinceBegin) {
            fraction = m_timeStep / (duration - m_timeSinceBegin);
            if (fraction > 1.0f) {
                fraction = 1.0f;
            }
        }

        hkQuaternionf alignTarget;
        alignTarget.setIdentity();

        const hkQuaternionf alignFrom = inOut.accessWorldFromModel().m_rotation;

        hkQuaternionf alignTo;
        hkbUtils::alignLocalAxis(alignTarget, alignFrom, alignTargetAxis, context.getCharacter()->getSetup()->m_data->m_modelUpMS,
                                 alignTo, fraction, 0.0043633231f);

        inOut.accessWorldFromModel().m_rotation = alignTo;

        m_timeStep = 0.0f;
    }
}
