// Functions of Havok/behavior/behavior/driver/ragdoll/hkbRagdollDriver in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include "types/hkbPhysicsInterface.h"
#include "types/hkbRagdollController.h"
#include "shared/hkbGeneratorPartitionInfo.h"
#include "types/hkbRagdollInterface.h"
#include "types/hkbWorldFromModelModeData.h"

// @f4 0x1416ffbf0  Havok/behavior/behavior/driver/ragdoll/hkbRagdollDriver.cpp:1654
#pragma push_macro("g_vectorfConstants")
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
#define g_vectorfConstants g_vectorfConstants_2
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatHalf hkMath_hkSse_floatHalf


template <typename T> class hkFixedArray {
public:
    __forceinline T& operator[](int i) { return m_data[i]; }
    __forceinline const T& operator[](int i) const { return m_data[i]; }
    __forceinline T* begin() { return m_data; }
    __forceinline const T* begin() const { return m_data; }
    __forceinline hkFixedArray(T* t, int n) : m_data(t) {}

protected:
    __forceinline hkFixedArray() {}

    hkPadSpu<T*> m_data;
    hkPadSpu<int> m_size;
};

template <typename T> class hkLocalBuffer : public hkFixedArray<T> {
public:
    __forceinline hkLocalBuffer(int capacity, const char* what = 0)
    {
        this->m_data = hkAllocateStack<T>(capacity);
        this->m_size = capacity;
    }
    __forceinline ~hkLocalBuffer() { hkDeallocateStack(this->m_data.val(), this->m_size); }
    __forceinline int getSize() const { return this->m_size; }
};

class hkaSkeleton : public hkReferencedObject {
public:
    hkStringPtr m_name;                       // 10
    hkArray<hkInt16> m_parentIndices;         // 18
    hkArray<char> m_bones;                    // 28
    hkArray<hkQsTransformf> m_referencePose;  // 38
};

class hkaSkeletonMapper : public hkReferencedObject {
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


class hkbGeneratorOutput {
public:
    enum StandardTracks { TRACK_WORLD_FROM_MODEL, TRACK_EXTRACTED_MOTION, TRACK_POSE };

    struct TrackHeader {
        hkInt16 m_capacity;
        hkInt16 m_numData;
        hkInt16 m_dataOffset;
        hkInt16 m_elementSizeBytes;
        hkFloat32 m_onFraction;
        hkInt8 m_flags;
        hkInt8 m_type;
    };
    struct Tracks {
        int m_numBytes;
        int m_numTracks;
        char m_masterAlignment[8];
        TrackHeader m_trackHeaders[1];
    };

    __forceinline const hkQsTransformf* getTrackDataQsTransform(int trackId) const
    {
        return reinterpret_cast<const hkQsTransformf*>(reinterpret_cast<char*>(m_tracks) +
                                                       m_tracks->m_trackHeaders[trackId].m_dataOffset);
    }
    __forceinline const hkQsTransformf& getWorldFromModel() const
    {
        return *getTrackDataQsTransform(TRACK_WORLD_FROM_MODEL);
    }
    __forceinline const hkQsTransformf* getPoseLocal() const { return getTrackDataQsTransform(TRACK_POSE); }

    Tracks* m_tracks;
};

class hkbLodUtils {
public:
    static void __cdecl computeFullPoseModelFromPartialPoseLocal(const hkbGeneratorOutput& output,
                                                                 const hkaSkeleton* skeleton,
                                                                 hkQsTransformf* poseModelOut);
    static void __cdecl computeFullPoseModelFromPartialPoseLocal(const hkQsTransformf* poseLocal, int numPoseLocal,
                                                                 const hkaSkeleton* skeleton,
                                                                 const hkbGeneratorPartitionInfo& partitionInfo,
                                                                 const hkFloat32* boneWeights,
                                                                 hkQsTransformf* poseModelOut);
    static void __cdecl fillWeights(int numWeightsBones, hkFloat32* weightsInOut);
};


class hkbRagdollUtils {
public:
    static void __cdecl setPoseAndVelocitiesModelSpace(hkbPhysicsInterface* physicsInterface,
                                                       hkbRagdollInterface* ragdollInterface,
                                                       const hkQsTransformf* poseModelSpaceA, int poseModelSpaceASize,
                                                       const hkQsTransformf& worldFromModelA,
                                                       const hkQsTransformf* poseModelSpaceB, int poseModelSpaceBSize,
                                                       const hkQsTransformf& worldFromModelB, hkFloat32 timestep);
};

class hkbCharacterSetup : public hkReferencedObject {
public:
    hkArray<const hkaSkeletonMapper*> m_retargetingSkeletonMappers;   // 10
    const hkaSkeleton* m_animationSkeleton;                           // 20
    const hkaSkeletonMapper* m_ragdollToAnimationSkeletonMapper;      // 28
    const hkaSkeletonMapper* m_animationToRagdollSkeletonMapper;      // 30
};

class hkbCharacter {
public:
    char m_pad0[0x30];
    hkbGeneratorOutput* m_generatorOutput;   // 30
    char m_pad1[0x78 - 0x38];
    hkbCharacterSetup* m_setup;              // 78
};

class hkbContext {
public:
    hkbPhysicsInterface* getPhysicsInterface() const;
    void unmarkPhysicsForWrite() const;

    hkbCharacter* m_character;   // 00
};

extern void hkbContext_markPhysicsForWrite(const hkbContext* self);


class hkbRagdollDriver : public hkReferencedObject {
public:
    static void __cdecl scalePose(bool abToPhysics, int aiNumTransf, const hkQsTransformf* apUnscaledTransfAC,
                                  hkQsTransformf* apScaleTransfA, float afCharacterScale);
    static void __cdecl scaleTransf(bool abToPhysics, const hkQsTransformf& arUnscaledTransfC,
                                    hkQsTransformf& arScaledTransf);

protected:
    void initRagdollPoseAndVelocity(const hkbContext& context, const hkbGeneratorOutput& inOut, hkFloat32 timestep);

    hkFloat32 m_ragdollBlendOutTime;                              // 10
    hkbWorldFromModelModeData m_worldFromModelModeData;           // 14
    hkBool m_autoAddRemoveRagdollToWorld;                         // 1c
    hkBool m_useAsynchronousStepping;                             // 1d
    hkBool m_wroteTransformToCharacter;                           // 1e
    hkQsTransformf m_lastWorldFromModel;                          // 20
    hkbWorldFromModelModeData m_worldFromModelModeDataInternal;   // 50
    char m_attachedRigidBodyToIndexMap[16];                       // 58
    hkbCharacter* m_character;                                    // 68
    hkbRagdollInterface* m_ragdollInterface;                      // 70
    hkQsTransformf* m_ragdollPoseWS;                              // 78
    hkbRagdollController* m_ragdollPoweredController;             // 80
    hkbRagdollController* m_ragdollRigidBodyController;           // 88
    hkQsTransformf* m_ragdollPoseHiResLocal;                      // 90
    hkQsTransformf* m_lastPoseLocal;                              // 98
    int m_lastNumPoseLocal;                                       // a0
};

// src: PC_PDB_2019 0x1416ffbf0
void hkbRagdollDriver::initRagdollPoseAndVelocity(const hkbContext& context, const hkbGeneratorOutput& inOut,
                                                  hkFloat32 timestep)
{
    hkbPhysicsInterface* physicsInterface = context.getPhysicsInterface();
    const hkbCharacterSetup* setup = context.m_character->m_setup;
    const hkaSkeleton* ragdollSkeleton = m_ragdollInterface->getSkeleton();
    const hkaSkeleton* animationSkeleton = setup->m_animationSkeleton;
    const int numRagdollBones = ragdollSkeleton->m_bones.getSize();
    const int numAnimationBones = animationSkeleton->m_bones.getSize();

    // the ragdoll reference pose in model space
    hkLocalBuffer<hkQsTransformf> ragdollReferencePoseModel(numRagdollBones);
    hkaSkeletonUtils::transformLocalPoseToModelPose(numRagdollBones, ragdollSkeleton->m_parentIndices.begin(),
                                                    ragdollSkeleton->m_referencePose.begin(),
                                                    ragdollReferencePoseModel.begin());

    hkLocalBuffer<hkQsTransformf> ragdollPoseModel(numRagdollBones);
    hkLocalBuffer<hkQsTransformf> ragdollPoseModelScaled(numRagdollBones);

    // the mapper needs the root of the ragdoll
    hkString::memCpy16NonEmpty(ragdollPoseModel.begin(), ragdollReferencePoseModel.begin(), 3);

    hkQsTransformf worldFromModelScaled;
    {
        hkLocalBuffer<hkQsTransformf> animationPoseModel(numAnimationBones);

        if (m_lastPoseLocal == 0) {
            hkbLodUtils::computeFullPoseModelFromPartialPoseLocal(inOut, animationSkeleton,
                                                                  animationPoseModel.begin());
        } else {
            hkbGeneratorPartitionInfo tempPartitionInfo;
            tempPartitionInfo.initWithAllPartitions(*ragdollSkeleton);
            tempPartitionInfo.setNumLodBones(*ragdollSkeleton, (hkInt16)m_lastNumPoseLocal);

            const int numWeights = m_lastNumPoseLocal + 1;
            hkLocalBuffer<hkFloat32> weights(numWeights);
            hkbLodUtils::fillWeights(numWeights, weights.begin());

            hkbLodUtils::computeFullPoseModelFromPartialPoseLocal(m_character->m_generatorOutput->getPoseLocal(),
                                                                  m_lastNumPoseLocal, animationSkeleton,
                                                                  tempPartitionInfo, weights.begin(),
                                                                  animationPoseModel.begin());
        }

        setup->m_animationToRagdollSkeletonMapper->mapPose(animationPoseModel.begin(),
                                                           ragdollSkeleton->m_referencePose.begin(),
                                                           ragdollPoseModel.begin(),
                                                           hkaSkeletonMapper::CURRENT_POSE);

        scalePose(true, numRagdollBones, ragdollPoseModel.begin(), ragdollPoseModelScaled.begin(),
                  m_character->m_generatorOutput->getWorldFromModel().m_scale(0));
        scaleTransf(true, inOut.getWorldFromModel(), worldFromModelScaled);
        worldFromModelScaled.m_scale.setZero();
        worldFromModelScaled.m_scale.setXYZ(1.0f);
    }

    if ((m_lastPoseLocal != 0) && (timestep > 0.0f)) {
        // map the last pose too, so that the ragdoll picks up the velocities of the animation
        hkLocalBuffer<hkQsTransformf> lastRagdollPoseModel(numRagdollBones);
        hkString::memCpy16NonEmpty(lastRagdollPoseModel.begin(), ragdollReferencePoseModel.begin(), 3);

        {
            hkLocalBuffer<hkQsTransformf> lastAnimationPoseModel(numAnimationBones);

            hkbGeneratorPartitionInfo tempPartitionInfo;
            tempPartitionInfo.initWithAllPartitions(*ragdollSkeleton);
            tempPartitionInfo.setNumLodBones(*ragdollSkeleton, (hkInt16)m_lastNumPoseLocal);

            const int numWeights = m_lastNumPoseLocal + 1;
            hkLocalBuffer<hkFloat32> weights(numWeights);
            hkbLodUtils::fillWeights(numWeights, weights.begin());

            hkbLodUtils::computeFullPoseModelFromPartialPoseLocal(m_character->m_generatorOutput->getPoseLocal(),
                                                                  m_lastNumPoseLocal, animationSkeleton,
                                                                  tempPartitionInfo, weights.begin(),
                                                                  lastAnimationPoseModel.begin());

            setup->m_animationToRagdollSkeletonMapper->mapPose(lastAnimationPoseModel.begin(),
                                                               ragdollSkeleton->m_referencePose.begin(),
                                                               lastRagdollPoseModel.begin(),
                                                               hkaSkeletonMapper::CURRENT_POSE);
        }

        hkbContext_markPhysicsForWrite(&context);

        hkLocalBuffer<hkQsTransformf> lastRagdollPoseModelScaled(ragdollSkeleton->m_bones.getSize());
        scalePose(true, ragdollSkeleton->m_bones.getSize(), lastRagdollPoseModel.begin(),
                  lastRagdollPoseModelScaled.begin(), 1.0f);

        hkQsTransformf lastWorldFromModelScaled;
        scaleTransf(true, m_lastWorldFromModel, lastWorldFromModelScaled);
        lastWorldFromModelScaled.m_scale.setZero();
        lastWorldFromModelScaled.m_scale.setXYZ(1.0f);

        hkbRagdollUtils::setPoseAndVelocitiesModelSpace(physicsInterface, m_ragdollInterface,
                                                        lastRagdollPoseModelScaled.begin(),
                                                        lastRagdollPoseModelScaled.getSize(),
                                                        lastWorldFromModelScaled, ragdollPoseModelScaled.begin(),
                                                        ragdollPoseModelScaled.getSize(), worldFromModelScaled,
                                                        timestep);

        context.unmarkPhysicsForWrite();
    } else {
        // no velocities: just put the ragdoll into the pose
        hkbRagdollInterface* ragdollInterface = m_ragdollInterface;
        const int numBones = (hkInt16)ragdollInterface->getSkeleton()->m_bones.getSize();

        hkLocalBuffer<hkQsTransformf> ragdollPoseWorld(numBones);
        for (int i = 0; i < numBones; i++) {
            hkQsTransformf& t = ragdollPoseWorld[i];
            t.setMul(worldFromModelScaled, ragdollPoseModelScaled[i]);
            // normalize the rotation
            hkVector4f len2; len2.setAll(t.m_rotation.m_vec.lengthSquared<4>());
            hkVector4f inv; inv.setSqrtInverse<HK_ACC_MID, HK_SQRT_IGNORE>(len2);
            t.m_rotation.m_vec.mul(inv);
        }

        ragdollInterface->setPoseWorldSpace(ragdollPoseWorld.begin());
    }
}
#pragma pop_macro("g_vectorfConstants")
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")
