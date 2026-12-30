#include "f4_common.h"
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_ALL_MATH_CONSTRUCTORS
#include "hkbContext.h"
#include "hkbGeneratorOutput.h"

// src: The interpolation weight is a packed unit scalar in the image.
extern const hkSimdFloat32 xmm_3f8000003f8000003f8000003f800000;   // rotation gain

// src: PDB 1.10.155, skeleton, pose and behavior layouts
// src: Reasoned names for track accessors and pose storage.
// Unidentified members are named by offset.

class hkaBone;

class hkaSkeleton : public hkReferencedObject
{
public:
    hkStringPtr m_name;
    hkArray<hkInt16, hkContainerHeapAllocator> m_parentIndices;
    hkArray<hkaBone, hkContainerHeapAllocator> m_bones;
    hkArray<hkQsTransformf, hkContainerHeapAllocator> m_referencePose;
    hkArray<hkReal, hkContainerHeapAllocator> m_referenceFloats;
    hkArray<hkStringPtr, hkContainerHeapAllocator> m_floatSlots;
};

class hkaPose
{
public:
    enum PropagateOrNot
    {
        DONT_PROPAGATE = 0,
        PROPAGATE = 1
    };

    typedef hkUint32 hkaPoseFlag;

    enum
    {
        F_BONE_MODEL_DIRTY = 0x2
    };

    // A single allocation holds the local transforms, model transforms, dirty flags and float slots.
    hkaPose(const hkaSkeleton* skeleton, void* preallocatedMemory)
        : m_skeleton(skeleton),
          m_localPose(reinterpret_cast<hkQsTransformf*>(preallocatedMemory),
              skeleton->m_bones.getSize(), skeleton->m_bones.getSize()),
          m_modelPose(m_localPose.begin() + skeleton->m_bones.getSize(),
              skeleton->m_bones.getSize(), skeleton->m_bones.getSize()),
          m_boneFlags(reinterpret_cast<hkaPoseFlag*>(m_modelPose.begin() + skeleton->m_bones.getSize()),
              skeleton->m_bones.getSize(), skeleton->m_bones.getSize()),
          m_modelInSync(false),
          m_localInSync(false),
          m_floatSlotValues(reinterpret_cast<hkReal*>(m_boneFlags.begin() + skeleton->m_bones.getSize()),
              skeleton->m_floatSlots.getSize(), (skeleton->m_floatSlots.getSize() + 3) & ~3)
    {
    }

    static uint32_t getRequiredMemorySize(const hkaSkeleton* skeleton)
    {
        const int numBonesRoundedUp = (skeleton->m_bones.getSize() + 3) & ~3;
        const int floatSizeRoundedUp = (skeleton->m_floatSlots.getSize() + 3) & ~3;
        const unsigned int totalSize = numBonesRoundedUp * static_cast<int>(2 * sizeof(hkQsTransformf) + sizeof(hkaPoseFlag))
            + floatSizeRoundedUp * static_cast<int>(sizeof(hkReal));
        return (totalSize + 15) & ~15;
    }

    hkQsTransformf& accessBoneModelSpace(int boneIdx, PropagateOrNot propagateOrNot);

    hkBool32 isFlagOn(int boneIdx, hkaPoseFlag enumToCheck) const
    {
        return m_boneFlags[boneIdx] & enumToCheck;
    }

    const hkQsTransformf& getBoneModelSpace(uint32_t boneIdx) const
    {
        if (!isFlagOn(boneIdx, F_BONE_MODEL_DIRTY))
        {
            return m_modelPose[boneIdx];
        }
        else
        {
            return calculateBoneModelSpace(boneIdx);
        }
    }

private:
    const hkQsTransformf& calculateBoneModelSpace(int boneIdx) const;

    const hkaSkeleton* m_skeleton;
    mutable hkArrayBase<hkQsTransformf> m_localPose;
    mutable hkArrayBase<hkQsTransformf> m_modelPose;
    mutable hkArrayBase<hkaPoseFlag> m_boneFlags;
    mutable hkBool m_modelInSync;
    mutable hkBool m_localInSync;
    hkArrayBase<hkReal> m_floatSlotValues;
};

// hkaPose cleanup for a pose stored in a caller-owned buffer.
extern void hkaPose_dtor(hkaPose* pose);

// Access the unsynchronized local pose for writing and the synchronized pose for copying.
extern hkArray<hkQsTransformf>& hkaPose_accessUnsyncedPoseLocalSpace(hkaPose* pose);
extern const hkArray<hkQsTransformf>& hkaPose_getSyncedPoseLocalSpace(const hkaPose* pose);

class hkbCharacterSetup : public hkReferencedObject
{
public:
    hkUint8 unknown010[0x10];
    hkaSkeleton* m_animationSkeleton;
    hkUint8 unknown028[0x18];
    class hkbCharacterData* m_data;
};

class hkbFootIkDriverInfo;

class hkbCharacterData : public hkReferencedObject
{
public:
    hkUint8 unknown010[0x30];
    hkVector4f m_modelUpMS;
    hkUint8 unknown050[0x48];
    hkbFootIkDriverInfo* m_footIkDriverInfo;
};

class hkbCharacter : public hkReferencedObject
{
public:
    hkUint8 unknown010[0x20];
    hkbGeneratorOutput* m_generatorOutput;
    hkUint8 unknown038[0x40];
    hkbCharacterSetup* m_setup;
};

class hkbFootIkDriverInfo : public hkReferencedObject
{
public:
    struct Leg
    {
        hkVector4f m_kneeAxisLS;
        hkVector4f m_footEndLS;
        hkReal m_footPlantedAnkleHeightMS;
        hkReal m_footRaisedAnkleHeightMS;
        hkReal m_maxAnkleHeightMS;
        hkReal m_minAnkleHeightMS;
        hkReal m_maxKneeAngleDegrees;
        hkReal m_minKneeAngleDegrees;
        hkReal m_maxAnkleAngleDegrees;
        hkInt16 m_hipIndex;
        hkInt16 m_hipSiblingIndex;
        hkInt16 m_kneeIndex;
        hkInt16 m_kneeSiblingIndex;
        hkInt16 m_ankleIndex;
    };

    hkArray<Leg, hkContainerHeapAllocator> m_legs;
    hkUint8 unknown020[0x20];
    hkBool m_lockFeetWhenPlanted;
    hkBool m_useCharacterUpVector;
};

class hkbGenerator : public hkReferencedObject
{
public:
    hkUint8 unknown010[0x80];
};

// src: PC_PDB_2019 0x14200d320
class BSRetargetBodyBlend : public hkbGenerator
{
public:
    __declspec(align(16)) hkbGenerator* m_pDefaultGenerator;
    __declspec(align(16)) hkbGenerator* m_pTargetGenerator;
};

class hkaTwoJointsIkSolver
{
public:
    struct Setup
    {
        Setup()
        {
            m_firstJointIdx = -1;
            m_secondJointIdx = -1;
            m_endBoneIdx = -1;
            m_firstJointTwistIdx = -1;
            m_secondJointTwistIdx = -1;
            m_hingeAxisLS = hkVector4f::getZero();
            m_cosineMaxHingeAngle = -1.0f;
            m_cosineMinHingeAngle = 1.0f;
            m_maxHingeAngleDifference = 0.0f;
            m_firstJointIkGain = 1.0f;
            m_secondJointIkGain = 1.0f;
            m_endJointIkGain = 1.0f;
            m_endTargetMS = hkVector4f::getZero();
            m_endTargetRotationMS = hkQuaternionf::getIdentity();
            m_endBoneOffsetLS = hkVector4f::getZero();
            m_endBoneRotationOffsetLS = hkQuaternionf::getIdentity();
            m_enforceEndPosition = true;
            m_enforceEndRotation = false;
        }

        hkInt16 m_firstJointIdx;
        hkInt16 m_secondJointIdx;
        hkInt16 m_endBoneIdx;
        hkInt16 m_firstJointTwistIdx;
        hkInt16 m_secondJointTwistIdx;
        hkVector4f m_hingeAxisLS;
        hkReal m_cosineMaxHingeAngle;
        hkReal m_cosineMinHingeAngle;
        hkReal m_maxHingeAngleDifference;
        hkReal m_firstJointIkGain;
        hkReal m_secondJointIkGain;
        hkReal m_endJointIkGain;
        hkVector4f m_endTargetMS;
        hkQuaternionf m_endTargetRotationMS;
        hkVector4f m_endBoneOffsetLS;
        hkQuaternionf m_endBoneRotationOffsetLS;
        hkBool m_enforceEndPosition;
        hkBool m_enforceEndRotation;
    };

    static hkBool solve(const Setup& setup, hkaPose& poseInOut);
};

class hkbGeneratorPartitionInfo;

class hkbLodUtils
{
public:
    static void initPoseFromPartialPoseLocal(const hkbGeneratorOutput& generatorOutput, const hkaSkeleton* skeleton,
        const hkbGeneratorPartitionInfo& partitionInfo, hkQsTransformf* poseLocal, int numBones);
};

// src: PDB 1.10.155, track headers and the packed pose track
struct hkbGeneratorOutput::Tracks
{
    enum TrackId
    {
        WORLD_FROM_MODEL = 0,
        EXTRACTED_MOTION = 1,
        POSE = 2
    };

    enum { TRACK_INVALID = 16 };

    struct Header
    {
        hkInt16 m_capacity;
        hkInt16 m_numData;
        hkInt16 m_dataOffset;
        hkInt16 m_elementSizeBytes;
        hkReal m_onFraction;
        hkInt8 m_flags;
        hkInt8 m_type;
    };

    hkInt32 m_capacity;
    hkInt32 m_numTracks;
    hkInt32 m_numPoseLocalAlloc;
    hkInt32 m_numPartitions;
    Header m_trackHeaders[1];  // Variable-length table, followed by track data.

    uint8_t hasPose() const
    {
        return m_numTracks > POSE && !(m_trackHeaders[POSE].m_flags & TRACK_INVALID);
    }

    int getNumPoseLocal() const
    {
        if (hasPose())
            return m_trackHeaders[POSE].m_numData;
        return 0;
    }

    int getNumBoneWeights() const
    {
        if (hasPose())
            return m_trackHeaders[POSE].m_numData + 1;
        return 0;
    }

    const hkQsTransformf& getWorldFromModel() const
    {
        const char* data = reinterpret_cast<const char*>(this) + m_trackHeaders[WORLD_FROM_MODEL].m_dataOffset;
        return *reinterpret_cast<const hkQsTransformf*>(data);
    }

    hkQsTransformf* accessPoseLocal()
    {
        char* data = reinterpret_cast<char*>(this) + m_trackHeaders[POSE].m_dataOffset;
        return reinterpret_cast<hkQsTransformf*>(data);
    }

    __forceinline const hkbGeneratorPartitionInfo& getPartitionInfo() const
    {
        // The weights between the transforms and the partition info occupy whole vectors.
        const char* pose = reinterpret_cast<const char*>(this) + m_trackHeaders[POSE].m_dataOffset;
        const int weights = (getNumBoneWeights() + 3) & ~3;
        const hkQsTransformf* transforms = reinterpret_cast<const hkQsTransformf*>(pose);
        const hkReal* boneWeights = reinterpret_cast<const hkReal*>(transforms + m_trackHeaders[POSE].m_numData);
        return *reinterpret_cast<const hkbGeneratorPartitionInfo*>(boneWeights + weights);
    }
};

// hkbContext::getWorldUpWS (the shared header carries the data members only)
const hkVector4f& hkbContext_getWorldUpWS(const hkbContext& context);

class BSRetargetBodyBlendUtils
{
public:
    static void generateInternal(const hkbContext& arContext, const BSRetargetBodyBlend& arOffsetGenerator,
        const hkbGeneratorOutput** apActiveChildrenOutput, hkbGeneratorOutput& arOutput);
};

// For unit directions, cos^2(theta / 2) = (1 + dot) / 2.
static __forceinline hkSimdFloat32 halfAngleCosineSquared(hkSimdFloat32Parameter dot, hkSimdFloat32Parameter half)
{
    return half + half * dot;
}

// src: PC_PDB_2019 0x14200d320
void BSRetargetBodyBlendUtils::generateInternal(const hkbContext& arContext,
    const BSRetargetBodyBlend& arOffsetGenerator, const hkbGeneratorOutput** apActiveChildrenOutput,
    hkbGeneratorOutput& arOutput)
{
    const hkbCharacter* character = arContext.m_character;
    if (!character)
        return;

    const hkbCharacterSetup* setup = character->m_setup;
    if (!setup)
        return;

    const hkbCharacterData* characterData = setup->m_data;
    if (!characterData)
        return;

    const hkbFootIkDriverInfo* footIkInfo = characterData->m_footIkDriverInfo;
    if (!arOffsetGenerator.m_pDefaultGenerator || !arOffsetGenerator.m_pTargetGenerator || !footIkInfo)
        return;

    if (apActiveChildrenOutput[1]->m_tracks->getNumPoseLocal() <= 0)
        return;

    const hkaSkeleton* skeleton = setup->m_animationSkeleton;
    hkQsTransformf modelFromWorld;
    hkVector4f groundNormalWS;

    const int requiredSize = hkaPose::getRequiredMemorySize(skeleton);
    char* poseBuffer = hkAllocateStack<char>(requiredSize);
    char* outposeBuffer = hkAllocateStack<char>(requiredSize);
    hkaPose pose(skeleton, poseBuffer);
    hkaPose outpose(skeleton, outposeBuffer);

    // Take the ankle targets from the second child and solve against the first child.
    hkbLodUtils::initPoseFromPartialPoseLocal(
        *apActiveChildrenOutput[1], skeleton, apActiveChildrenOutput[1]->m_tracks->getPartitionInfo(),
        hkaPose_accessUnsyncedPoseLocalSpace(&pose).begin(), skeleton->m_bones.getSize());
    hkbLodUtils::initPoseFromPartialPoseLocal(
        *apActiveChildrenOutput[0], skeleton, apActiveChildrenOutput[0]->m_tracks->getPartitionInfo(),
        hkaPose_accessUnsyncedPoseLocalSpace(&outpose).begin(), skeleton->m_bones.getSize());

    modelFromWorld.setInverse(arContext.m_character->m_generatorOutput->m_tracks->getWorldFromModel());

    if (footIkInfo->m_useCharacterUpVector)
    {
        // Both calls in the character-up path read the current transforms and write the same normal.
        groundNormalWS.setRotatedDir(arOutput.m_tracks->getWorldFromModel().getRotation(),
            arContext.m_character->m_setup->m_data->m_modelUpMS);
        groundNormalWS.setRotatedDir(arOutput.m_tracks->getWorldFromModel().getRotation(),
            arContext.m_character->m_setup->m_data->m_modelUpMS);
    }
    else
    {
        groundNormalWS = hkbContext_getWorldUpWS(arContext);
    }

    hkVector4f desiredUpMS;
    hkQuaternionf extraRotation;
    hkVector4f worldUpDirectionMS;

    for (int i = 0; i < footIkInfo->m_legs.getSize(); ++i)
    {
        // Snapshot the leg and its target transform before running the solver.
        hkbFootIkDriverInfo::Leg leg;
        leg = footIkInfo->m_legs[i];
        hkQsTransformf ankleMS;
        ankleMS = pose.getBoneModelSpace(leg.m_ankleIndex);

        hkaTwoJointsIkSolver::Setup ikSetup;
        ikSetup.m_firstJointIdx = leg.m_hipIndex;
        ikSetup.m_secondJointIdx = leg.m_kneeIndex;
        ikSetup.m_endBoneIdx = leg.m_ankleIndex;
        ikSetup.m_hingeAxisLS = leg.m_kneeAxisLS;
        ikSetup.m_endTargetMS = ankleMS.getTranslation();
        ikSetup.m_cosineMinHingeAngle = hkMath::cos(leg.m_minKneeAngleDegrees * 0.017453292f);
        ikSetup.m_cosineMaxHingeAngle = hkMath::cos(leg.m_maxKneeAngleDegrees * 0.017453292f);
        ikSetup.m_endTargetRotationMS = ankleMS.getRotation();
        ikSetup.m_maxHingeAngleDifference = 1.0f;
        ikSetup.m_enforceEndRotation = true;

        hkaTwoJointsIkSolver::solve(ikSetup, outpose);

        // Convert the same normal into the two inputs of the shortest-rotation calculation.
        worldUpDirectionMS.setRotatedDir(modelFromWorld.getRotation(), groundNormalWS);
        desiredUpMS.setRotatedDir(modelFromWorld.getRotation(), groundNormalWS);

        // Opposite directions have no unique axis of shortest rotation.
        const hkSimdFloat32 dot = worldUpDirectionMS.dot<3>(desiredUpMS);
        const hkSimdFloat32 nearlyOne = hkSimdFloat32::fromFloat(1.0f - 1.0e-5f);
        if (dot.isGreater(nearlyOne))
        {
            extraRotation.setIdentity();
        }
        else if (dot.isLess(-nearlyOne))
        {
            extraRotation.setFlippedRotation(worldUpDirectionMS);
        }
        else
        {
            const hkSimdFloat32 half = hkSimdFloat32::getConstant<HK_QUADREAL_INV_2>();
            const hkSimdFloat32 invCos = halfAngleCosineSquared(dot, half).sqrtInverse();
            hkVector4f axis;
            axis.setCross(worldUpDirectionMS, desiredUpMS);
            hkSimdFloat32 scale = half * invCos;
            if (dot.isLess(hkSimdFloat32::fromFloat(-0.999f)))
            {
                const hkSimdFloat32 sinSquared = halfAngleCosineSquared(dot, half) - dot;
                const hkSimdFloat32 invLength = axis.lengthInverse<3>();
                scale = sinSquared * sinSquared.sqrtInverse() * invLength;
            }
            axis.mul(scale);
            extraRotation.m_vec.setXYZ_W(axis, halfAngleCosineSquared(dot, half) * invCos);
        }

        const hkReal* ankleRotation =
            outpose.getBoneModelSpace(leg.m_ankleIndex).getRotation().m_vec.m_quad.m128_f32;
        hkQuaternionf endRotation;
        endRotation.m_vec.m_quad = _mm_load_ps(ankleRotation);
        hkQuaternionf newRotation;
        newRotation.setMul(extraRotation, endRotation);
        newRotation.m_vec.setInterpolate(endRotation.m_vec, newRotation.m_vec, xmm_3f8000003f8000003f8000003f800000);
        newRotation.normalize();
        outpose.accessBoneModelSpace(leg.m_ankleIndex, hkaPose::PROPAGATE).setRotation(newRotation);
    }

    hkString::memCpy(arOutput.m_tracks->accessPoseLocal(), hkaPose_getSyncedPoseLocalSpace(&outpose).begin(),
        arOutput.m_tracks->getNumPoseLocal() * static_cast<int>(sizeof(hkQsTransformf)));

    // Destroy both poses before releasing their stack buffers in reverse order.
    hkaPose_dtor(&outpose);
    hkaPose_dtor(&pose);
    hkDeallocateStack(outposeBuffer, requiredSize);
    hkDeallocateStack(poseBuffer, requiredSize);
}
