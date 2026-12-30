#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "hkbContext.h"
#include "hkbGeneratorOutput.h"
#include "shared/hkbVariableBindingSet.h"

class hkaSkeleton;
class hkbNodeInfo;
class hkbBoneIndexArray;
class hkbJigglerGroup;
class hkbRagdollDriver;
class hkbRagdollInterface;
class hkbCharacterControllerDriver;
class hkbFootIkDriver;
class hkbHandIkDriver;
class hkbDockingDriver;
class hkbCharacterSetup;
class hkaSkeletonMapper;

template <typename Storage>
struct hkBitFieldStorage
{
    Storage m_words;
    int m_numBits;

    __forceinline hkBitFieldStorage(hkUint32* buffer, int numWords, int numBits)
        : m_words(buffer, numWords, numWords | hkArrayBase<hkUint32>::DONT_DEALLOCATE_FLAG)
        , m_numBits(numBits)
    {
    }

    ~hkBitFieldStorage();

    __forceinline hkBool32 get(int bitIndex) const
    {
        return (m_words[bitIndex >> 5] >> (bitIndex & 31)) & 1;
    }
};

class hkbGeneratorPartitionInfo
{
public:
    hkUint32 m_boneMask[8];
    hkUint32 m_partitionMask[1];
    hkInt16 m_numBones;
    hkInt16 m_numMaxPartitions;

    __forceinline bool isBoneUsed(hkInt16 boneIndex) const
    {
        hkBitFieldStorage<hkArray<hkUint32, hkContainerHeapAllocator> > bitField(
            const_cast<hkUint32*>(m_boneMask), 8, 256);
        return (m_numMaxPartitions <= 0) || (bitField.get(boneIndex) != 0);
    }
};

struct hkbGeneratorOutput::Tracks
{
    enum TrackFlags
    {
        TRACK_FLAG_ADDITIVE_POSE = 1,
        TRACK_FLAG_ADDITIVE_DEPRECATED_POSE = 2,
        TRACK_FLAG_PALETTE = 4,
        TRACK_FLAG_SPARSE = 8,
        TRACK_FLAG_DISABLED = 16
    };

    enum TrackTypes
    {
        TRACK_TYPE_REAL = 0,
        TRACK_TYPE_QSTRANSFORM = 1,
        TRACK_TYPE_BINARY = 2
    };

    struct TrackMasterHeader
    {
        int m_numBytes;
        int m_numTracks;
        hkInt8 m_unused[8];
    };

    struct TrackHeader
    {
        hkInt16 m_capacity;
        hkInt16 m_numData;
        hkInt16 m_dataOffset;
        hkInt16 m_elementSizeBytes;
        hkReal m_onFraction;
        hkFlags<TrackFlags, hkInt8> m_flags;
        hkEnum<TrackTypes, hkInt8> m_type;
    };

    TrackMasterHeader m_masterHeader;
    TrackHeader m_trackHeaders[1];
};

struct hkbGeneratorOutput_ConstTrack
{
    hkbGeneratorOutput::Tracks::TrackHeader* m_header;
    float* m_data;

    __forceinline hkbGeneratorOutput_ConstTrack(hkbGeneratorOutput::Tracks::TrackHeader* header, float* data)
        : m_header(header), m_data(data) {}
    __forceinline int getNumData() const { return m_header->m_numData; }
    __forceinline const hkQsTransformf* getDataQsTransform() const { return reinterpret_cast<const hkQsTransformf*>(m_data); }
};

static __forceinline bool hkbGeneratorOutput_trackExists(const hkbGeneratorOutput& out, int trackIndex)
{
    return (out.m_tracks->m_masterHeader.m_numTracks > trackIndex) &&
           (out.m_tracks->m_trackHeaders[trackIndex].m_flags.noneIsSet(hkbGeneratorOutput::Tracks::TRACK_FLAG_DISABLED));
}

static __forceinline int hkbGeneratorOutput_getNumData(const hkbGeneratorOutput& out, int trackIndex)
{
    if (hkbGeneratorOutput_trackExists(out, trackIndex))
    {
        return out.m_tracks->m_trackHeaders[trackIndex].m_numData;
    }
    return 0;
}

static __forceinline hkbGeneratorOutput_ConstTrack hkbGeneratorOutput_getTrack(const hkbGeneratorOutput& out, int trackIndex)
{
    hkbGeneratorOutput::Tracks::TrackHeader* header = &out.m_tracks->m_trackHeaders[trackIndex];
    float* data = reinterpret_cast<float*>(reinterpret_cast<char*>(out.m_tracks) + header->m_dataOffset);
    return hkbGeneratorOutput_ConstTrack(header, data);
}

static __forceinline int hkbGeneratorOutput_getNumPoseLocal(const hkbGeneratorOutput& out)
{
    return hkbGeneratorOutput_getNumData(out, 2);
}

static __forceinline int hkbGeneratorOutput_getNumBoneWeights(const hkbGeneratorOutput& out)
{
    if (hkbGeneratorOutput_trackExists(out, 2))
    {
        return out.m_tracks->m_trackHeaders[2].m_numData + 1;
    }
    return 0;
}

static __forceinline const hkQsTransformf& hkbGeneratorOutput_getWorldFromModel(const hkbGeneratorOutput& out)
{
    return *hkbGeneratorOutput_getTrack(out, 0).getDataQsTransform();
}

static __forceinline hkQsTransformf* hkbGeneratorOutput_accessPoseLocal(hkbGeneratorOutput& out)
{
    return reinterpret_cast<hkQsTransformf*>(
        reinterpret_cast<char*>(out.m_tracks) + out.m_tracks->m_trackHeaders[2].m_dataOffset);
}

static __forceinline const float* hkbGeneratorOutput_getBoneWeights(const hkbGeneratorOutput& out)
{
    hkbGeneratorOutput_ConstTrack t = hkbGeneratorOutput_getTrack(out, 2);
    return reinterpret_cast<const float*>(t.getDataQsTransform() + t.getNumData());
}

static __forceinline const hkbGeneratorPartitionInfo& hkbGeneratorOutput_getPartitionInfo(const hkbGeneratorOutput& out)
{
    return *reinterpret_cast<const hkbGeneratorPartitionInfo*>(
        hkbGeneratorOutput_getBoneWeights(out) + ((hkbGeneratorOutput_getNumBoneWeights(out) + 3) & ~3));
}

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
    hkArray<hkReal> m_referenceFloats;
    hkArray<hkStringPtr> m_floatSlots;
};

class hkaPose;

extern "C" hkArray<hkQsTransformf>& hkaPose_accessUnsyncedPoseLocalSpace(hkaPose* pose);
extern "C" const hkArray<hkQsTransformf>& hkaPose_getSyncedPoseLocalSpace(const hkaPose* pose);

class hkaPose
{
public:
    enum PropagateOrNot
    {
        DONT_PROPAGATE = 0,
        PROPAGATE = 1
    };

    enum BoneFlags
    {
        F_BONE_LOCAL_DIRTY = 0x1,
        F_BONE_MODEL_DIRTY = 0x2
    };

    __forceinline hkaPose(const hkaSkeleton* skeleton)
        : m_skeleton(skeleton)
        , m_localPose()
        , m_modelPose()
        , m_boneFlags()
        , m_modelInSync(false)
        , m_localInSync(false)
        , m_floatSlotValues()
    {
        const int numBones = skeleton->m_bones.getSize();
        const int numBonesRoundedUp = (numBones + 3) & ~3;
        m_modelPose.reserveExactly(numBonesRoundedUp);
        m_localPose.reserveExactly(numBonesRoundedUp);
        m_boneFlags.reserveExactly(numBonesRoundedUp);

        m_modelPose.setSize(numBones);
        m_localPose.setSize(numBones);
        m_boneFlags.setSize(numBones);

        const int numFloats = m_skeleton->m_floatSlots.getSize();
        m_floatSlotValues.reserveExactly((numFloats + 3) & ~3);
        m_floatSlotValues.setSize(numFloats, 0.0f);
    }

    ~hkaPose();

    __forceinline hkArray<hkQsTransformf>& accessUnsyncedPoseLocalSpace()
    {
        return hkaPose_accessUnsyncedPoseLocalSpace(this);
    }

    __forceinline const hkArray<hkQsTransformf>& getSyncedPoseLocalSpace() const
    {
        return hkaPose_getSyncedPoseLocalSpace(this);
    }

    __forceinline const hkQsTransformf& getBoneModelSpace(int boneIdx) const
    {
        if (!(m_boneFlags[boneIdx] & F_BONE_MODEL_DIRTY))
        {
            return m_modelPose[boneIdx];
        }
        return calculateBoneModelSpace(boneIdx);
    }

    hkQsTransformf& accessBoneModelSpace(int boneIdx, PropagateOrNot propagate = DONT_PROPAGATE);

private:
    const hkQsTransformf& calculateBoneModelSpace(int boneIdx) const;

public:
    const hkaSkeleton* m_skeleton;
    hkArray<hkQsTransformf> m_localPose;
    hkArray<hkQsTransformf> m_modelPose;
    hkArray<hkUint32> m_boneFlags;
    hkBool m_modelInSync;
    hkBool m_localInSync;
    hkArray<hkReal> m_floatSlotValues;
};

class hkbCharacterSetup : public hkReferencedObject
{
public:
    hkArray<const hkaSkeletonMapper*> m_retargetingSkeletonMappers;
    const hkaSkeleton* m_animationSkeleton;
};

class hkbCharacter : public hkReferencedObject
{
public:
    hkArray<hkbCharacter*> m_nearbyCharacters;
    hkUlong m_userData;
    hkInt16 m_currentLod;
    hkInt16 m_numTracksInLod;
    hkbGeneratorOutput* m_generatorOutput;
    hkStringPtr m_name;
    hkbRagdollDriver* m_ragdollDriver;
    hkbRagdollInterface* m_ragdollInterface;
    hkbCharacterControllerDriver* m_characterControllerDriver;
    hkbFootIkDriver* m_footIkDriver;
    hkbHandIkDriver* m_handIkDriver;
    hkbDockingDriver* m_dockingDriver;
    hkReferencedObject* m_aiControlDriver;
    hkbCharacterSetup* m_setup;
};

class hkbBindable : public hkReferencedObject
{
public:
    hkbVariableBindingSet* m_variableBindingSet;
    hkArray<hkbBindable*> m_cachedBindables;
    hkBool m_areBindablesCached;
    hkBool m_hasEnableChanged;
};

class hkbNode : public hkbBindable
{
public:
    hkUlong m_userData;
    hkStringPtr m_name;
    hkUint16 m_id;
    hkInt8 m_cloneState;
    hkUint8 m_type;
    hkbNodeInfo* m_nodeInfo;
};

class hkbModifier : public hkbNode
{
public:
    hkBool m_enable;
    hkBool m_padModifier[3];
};

class hkbBoneIndexArray : public hkbBindable
{
public:
    hkArray<hkInt16> m_boneIndices;
};

class hkbJigglerGroup : public hkbBindable
{
public:
    hkbBoneIndexArray* m_boneIndices;
    hkReal m_mass;
    hkReal m_stiffness;
    hkReal m_damping;
    hkReal m_maxElongation;
    hkReal m_maxCompression;
    hkBool m_propagateToChildren;
    hkBool m_affectSiblings;
    hkBool m_rotateBonesForSkinning;
    hkBool m_pad[5];
};

class hkbGeneratorOutputUtils
{
public:
    static bool isBoneWithinRange(const hkbGeneratorOutput& output, const hkaSkeleton& skeleton, hkInt16 boneIndex, hkInt16 numBones);
};

class hkbLodUtils
{
public:
    static void initPoseFromPartialPoseLocal(const hkbGeneratorOutput& output, const hkaSkeleton* skeleton, const hkbGeneratorPartitionInfo& partitionInfo, hkQsTransformf* poseLocalOut, int numBones);
};

class hkbJigglerModifier : public hkbModifier
{
public:
    enum JiggleCoordinates
    {
        JIGGLE_IN_WORLD_COORDINATES = 0,
        JIGGLE_IN_MODEL_COORDINATES = 1
    };

    virtual void predictiveModify(const hkbContext& context, hkbGeneratorOutput& inOut, float timeOffset);

private:
    void initialize(const hkaPose& pose, const hkbGeneratorOutput& inOut);
    void jiggleBone(const hkVector4f& desiredPositionWS, const hkbJigglerGroup& jigglerGroup, hkVector4f& currentVelocityWS, hkVector4f& currentPositionWS);
    void preserveBoneLength(hkReal boneLength, const hkVector4f& desiredPositionOfParentWS, const hkbJigglerGroup& jigglerGroup, hkVector4f& currentPositionWS);
    void computeJiggleBoneTransform(const hkQsTransformf& worldFromModel, const hkbJigglerGroup& jigglerGroup, const hkQuaternionf& rotationWS, const hkQsTransformf* actualChildTransformMS, const hkQsTransformf* desiredChildTransformMS, hkQsTransformf& modelFromBoneInOut);
    void computeJiggleBoneTransformIgnoreSiblings(const hkQsTransformf& worldFromModel, const hkbJigglerGroup& jigglerGroup, const hkQuaternionf& rotationWS, const bool hasChildren, hkQsTransformf& modelFromBoneInOut, bool& wantToPropagateOut);
    void computeJiggleBoneOrientation(const hkQsTransformf& worldFromModel, const hkQsTransformf& worldFromBone, const hkQsTransformf& actualChildTransformMS, const hkQsTransformf& desiredChildTransformMS, hkQuaternionf& newWorldFromBoneOrientationOut);
    void computeRotation(const hkVector4f& pivotWS, const hkVector4f& desiredPositionWS, const hkVector4f& currentPositionWS, hkQuaternionf& rotationWSOut);
    void rotateModelFromBone(const hkQuaternionf& rotationWS, const hkQsTransformf& worldFromModel, hkQsTransformf& modelFromBoneInOut);

public:
    hkArray<hkbJigglerGroup*> m_jigglerGroups;
    hkEnum<JiggleCoordinates, hkInt8> m_jiggleCoordinates;
    hkArray<hkVector4f> m_currentVelocitiesWS;
    hkArray<hkVector4f> m_currentPositions;
    hkReal m_timeStep;
    hkBool m_initNextModify;
};

// src: PC_PDB_2019 0x141ee62b0
void hkbJigglerModifier::predictiveModify(const hkbContext& context, hkbGeneratorOutput& inOut, float timeOffset)
{
    if (m_jigglerGroups.getSize() == 0 || !hkbGeneratorOutput_trackExists(inOut, 2))
    {
        return;
    }

    bool anyBonesJiggled = false;

    const hkaSkeleton* skeleton = context.m_character->m_setup->m_animationSkeleton;
    const hkbGeneratorPartitionInfo& partitionInfo = hkbGeneratorOutput_getPartitionInfo(inOut);

    hkaPose pose(skeleton);

    hkbLodUtils::initPoseFromPartialPoseLocal(inOut, skeleton, partitionInfo, pose.accessUnsyncedPoseLocalSpace().begin(), skeleton->m_bones.getSize());

    if (m_initNextModify && (timeOffset == 0.0f))
    {
        initialize(pose, inOut);
        return;
    }

    int boneCount = 0;

    for (int i = 0; i < m_jigglerGroups.getSize(); ++i)
    {
        hkbJigglerGroup* group = m_jigglerGroups[i];

        int numBones = (group->m_boneIndices == 0) ? 0 : group->m_boneIndices->m_boneIndices.getSize();

        for (int j = 0; j < numBones; ++j, ++boneCount)
        {
            hkInt16 boneIndex = group->m_boneIndices->m_boneIndices[j];

            if (!hkbGeneratorOutputUtils::isBoneWithinRange(inOut, *skeleton, boneIndex, 0))
            {
                continue;
            }

            anyBonesJiggled = true;

            hkVector4f desiredPositionWS;
            desiredPositionWS.setTransformedPos(hkbGeneratorOutput_getWorldFromModel(inOut), pose.getBoneModelSpace(boneIndex).getTranslation());

            hkVector4f currentPositionWS;
            if (m_jiggleCoordinates == JIGGLE_IN_WORLD_COORDINATES)
            {
                currentPositionWS = m_currentPositions[boneCount];
            }
            else
            {
                currentPositionWS.setTransformedPos(hkbGeneratorOutput_getWorldFromModel(inOut), m_currentPositions[boneCount]);
            }

            hkVector4f& currentVelocityWS = m_currentVelocitiesWS[boneCount];
            jiggleBone(desiredPositionWS, *group, currentVelocityWS, currentPositionWS);

            hkInt16 parentBone = skeleton->m_parentIndices[boneIndex];

            hkArray<hkInt16> childBoneIndices;

            if (!group->m_propagateToChildren)
            {
                for (int k = boneIndex + 1; k < hkbGeneratorOutput_getNumPoseLocal(inOut); ++k)
                {
                    hkInt16 parent = skeleton->m_parentIndices[k];

                    if ((parent == boneIndex) && (parent >= 0) && (parent < hkbGeneratorOutput_getNumPoseLocal(inOut)))
                    {
                        childBoneIndices.pushBack((hkInt16)k);
                    }
                }
            }

            if ((parentBone >= 0) && (parentBone < hkbGeneratorOutput_getNumPoseLocal(inOut)) && group->m_rotateBonesForSkinning)
            {
                hkVector4f desiredPositionOfParentWS;
                desiredPositionOfParentWS.setTransformedPos(hkbGeneratorOutput_getWorldFromModel(inOut), pose.getBoneModelSpace(parentBone).getTranslation());

                hkVector4f parentToBone;
                parentToBone.setSub(desiredPositionWS, desiredPositionOfParentWS);

                preserveBoneLength(parentToBone.length<3>().getReal(), desiredPositionOfParentWS, *group, currentPositionWS);

                hkArray<hkQsTransformf> childBoneTransforms;

                hkQuaternionf rotationWS;
                computeRotation(desiredPositionOfParentWS, desiredPositionWS, currentPositionWS, rotationWS);

                hkaPose::PropagateOrNot propagate;
                {
                    hkQsTransformf modelFromBone = pose.getBoneModelSpace(parentBone);
                    rotateModelFromBone(rotationWS, hkbGeneratorOutput_getWorldFromModel(inOut), modelFromBone);

                    for (int k = 0; k < childBoneIndices.getSize(); ++k)
                    {
                        childBoneTransforms.pushBack(pose.getBoneModelSpace(childBoneIndices[k]));
                    }

                    propagate = group->m_affectSiblings ? hkaPose::PROPAGATE : hkaPose::DONT_PROPAGATE;

                    pose.accessBoneModelSpace(parentBone, propagate).m_rotation = modelFromBone.m_rotation;
                }

                if (group->m_affectSiblings)
                {
                    hkVector4f positionMS;
                    positionMS.setTransformedInversePos(hkbGeneratorOutput_getWorldFromModel(inOut), currentPositionWS);
                    pose.accessBoneModelSpace(boneIndex, propagate).m_translation = positionMS;
                }

                const bool hasChildren = (childBoneIndices.getSize() > 0);

                if (group->m_affectSiblings)
                {
                    if (!group->m_propagateToChildren && hasChildren)
                    {
                        hkQsTransformf modelFromBone = pose.getBoneModelSpace(boneIndex);

                        computeJiggleBoneTransform(
                            hkbGeneratorOutput_getWorldFromModel(inOut),
                            *group,
                            rotationWS,
                            &pose.getBoneModelSpace(childBoneIndices[0]),
                            &childBoneTransforms[0],
                            modelFromBone);

                        pose.accessBoneModelSpace(boneIndex, hkaPose::DONT_PROPAGATE).m_rotation = modelFromBone.m_rotation;

                        for (int k = 0; k < childBoneIndices.getSize(); ++k)
                        {
                            pose.accessBoneModelSpace(childBoneIndices[k], hkaPose::PROPAGATE) = childBoneTransforms[k];
                        }
                    }
                }
                else
                {
                    bool wantToPropagate;
                    {
                        hkQsTransformf modelFromBone = pose.getBoneModelSpace(boneIndex);
                        computeJiggleBoneTransformIgnoreSiblings(
                            hkbGeneratorOutput_getWorldFromModel(inOut),
                            *group,
                            rotationWS,
                            hasChildren,
                            modelFromBone,
                            wantToPropagate);

                        hkVector4f positionMS;
                        positionMS.setTransformedInversePos(hkbGeneratorOutput_getWorldFromModel(inOut), currentPositionWS);
                        hkQsTransformf& boneModel = pose.accessBoneModelSpace(boneIndex, wantToPropagate ? hkaPose::PROPAGATE : hkaPose::DONT_PROPAGATE);
                        boneModel.m_translation = positionMS;
                        boneModel.m_rotation = modelFromBone.m_rotation;
                        boneModel.m_scale = modelFromBone.m_scale;
                    }

                    if (!group->m_propagateToChildren && wantToPropagate)
                    {
                        const hkQsTransformf mfb = pose.getBoneModelSpace(boneIndex);
                        hkQsTransformf worldFromBone;
                        worldFromBone.setMul(hkbGeneratorOutput_getWorldFromModel(inOut), mfb);

                        hkQuaternionf newWorldFromBoneOrientation;
                        computeJiggleBoneOrientation(
                            hkbGeneratorOutput_getWorldFromModel(inOut),
                            worldFromBone,
                            pose.getBoneModelSpace(childBoneIndices[0]),
                            childBoneTransforms[0],
                            newWorldFromBoneOrientation);

                        worldFromBone.m_rotation = newWorldFromBoneOrientation;
                        hkQsTransformf modelFromBone;
                        modelFromBone.setMulInverseMul(hkbGeneratorOutput_getWorldFromModel(inOut), worldFromBone);
                        pose.accessBoneModelSpace(boneIndex, hkaPose::DONT_PROPAGATE).m_rotation = modelFromBone.m_rotation;

                        for (int k = 0; k < childBoneIndices.getSize(); ++k)
                        {
                            pose.accessBoneModelSpace(childBoneIndices[k], hkaPose::PROPAGATE) = childBoneTransforms[k];
                        }
                    }
                }
            }
            else
            {
                hkVector4f positionMS;
                positionMS.setTransformedInversePos(hkbGeneratorOutput_getWorldFromModel(inOut), currentPositionWS);
                hkaPose::PropagateOrNot propagate = group->m_propagateToChildren ? hkaPose::PROPAGATE : hkaPose::DONT_PROPAGATE;
                pose.accessBoneModelSpace(boneIndex, propagate).m_translation = positionMS;
            }

            if (!group->m_propagateToChildren)
            {
                for (int k = 0; k < childBoneIndices.getSize(); ++k)
                {
                    hkInt16 childBone = childBoneIndices[k];

                    hkVector4f desiredPositionOfChildWS;
                    desiredPositionOfChildWS.setTransformedPos(hkbGeneratorOutput_getWorldFromModel(inOut), pose.getBoneModelSpace(childBone).getTranslation());

                    hkVector4f boneToChild;
                    boneToChild.setSub(desiredPositionWS, desiredPositionOfChildWS);

                    preserveBoneLength(boneToChild.length<3>().getReal(), currentPositionWS, *group, desiredPositionOfChildWS);

                    hkVector4f positionOfChildMS;
                    positionOfChildMS.setTransformedInversePos(hkbGeneratorOutput_getWorldFromModel(inOut), desiredPositionOfChildWS);

                    pose.accessBoneModelSpace(childBone, hkaPose::PROPAGATE).m_translation = positionOfChildMS;
                }
            }

            if (m_jiggleCoordinates == JIGGLE_IN_WORLD_COORDINATES)
            {
                m_currentPositions[boneCount] = currentPositionWS;
            }
            else
            {
                m_currentPositions[boneCount].setTransformedInversePos(hkbGeneratorOutput_getWorldFromModel(inOut), currentPositionWS);
            }
        }
    }

    if (anyBonesJiggled)
    {
        const int numPoseLocal = hkbGeneratorOutput_getNumPoseLocal(inOut);
        const float* boneWeights = hkbGeneratorOutput_getBoneWeights(inOut);
        hkInt16 compactedIndex = 0;

        for (hkInt16 i = 0; (i < pose.getSyncedPoseLocalSpace().getSize()) && (compactedIndex < numPoseLocal); ++i)
        {
            if (partitionInfo.isBoneUsed(i))
            {
                if (boneWeights[i] > 0.0f)
                {
                    hkbGeneratorOutput_accessPoseLocal(inOut)[i] = pose.getSyncedPoseLocalSpace()[i];
                }
                ++compactedIndex;
            }
        }
    }

    m_timeStep = 0.0f;
}

// @f4-second-body 0x141ee77c0
void hkbJigglerModifier::computeJiggleBoneTransform(
    const hkQsTransformf& worldFromModel,
    const hkbJigglerGroup& jigglerGroup,
    const hkQuaternionf& rotationWS,
    const hkQsTransformf* actualChildModelFromBone,
    const hkQsTransformf* desiredChildModelFromBone,
    hkQsTransformf& modelFromBone)
{
    (void)jigglerGroup;
    (void)rotationWS;
    hkQsTransformf worldFromBone;
    worldFromBone.setMul(worldFromModel, modelFromBone);

    hkQuaternionf newWorldFromBoneOrientation;
    computeJiggleBoneOrientation(
        worldFromModel,
        worldFromBone,
        *actualChildModelFromBone,
        *desiredChildModelFromBone,
        newWorldFromBoneOrientation);

    worldFromBone.m_rotation = newWorldFromBoneOrientation;
    modelFromBone.setMulInverseMul(worldFromModel, worldFromBone);
}

// @f4-second-body 0x141ee8350
void hkbJigglerModifier::rotateModelFromBone(
    const hkQuaternionf& rotationWS,
    const hkQsTransformf& worldFromModel,
    hkQsTransformf& modelFromBone)
{
    hkQsTransformf worldFromBone;
    worldFromBone.setMul(worldFromModel, modelFromBone);
    worldFromBone.m_rotation.setMul(rotationWS, worldFromBone.m_rotation);
    modelFromBone.setMulInverseMul(worldFromModel, worldFromBone);
}


// @f4-second-body 0x141ee7db0
void hkbJigglerModifier::computeJiggleBoneOrientation(
    const hkQsTransformf& worldFromModel,
    const hkQsTransformf& worldFromBone,
    const hkQsTransformf& actualChildModelFromBone,
    const hkQsTransformf& desiredChildModelFromBone,
    hkQuaternionf& newWorldFromBoneOrientation)
{
    hkQsTransformf actualChildWorldFromBone;
    actualChildWorldFromBone.setMul(worldFromModel, actualChildModelFromBone);

    hkQsTransformf desiredChildWorldFromBone;
    desiredChildWorldFromBone.setMul(worldFromModel, desiredChildModelFromBone);

    hkQuaternionf rotationWS;
    computeRotation(worldFromBone.m_translation, actualChildWorldFromBone.m_translation, desiredChildWorldFromBone.m_translation, rotationWS);

    newWorldFromBoneOrientation.setMul(rotationWS, worldFromBone.m_rotation);
}

// @f4-second-body 0x141ee7a80
void hkbJigglerModifier::computeJiggleBoneTransformIgnoreSiblings(
    const hkQsTransformf& worldFromModel,
    const hkbJigglerGroup& jigglerGroup,
    const hkQuaternionf& rotationWS,
    const bool hasChildBones,
    hkQsTransformf& modelFromBone,
    bool& propagetOrNot)
{
    hkQsTransformf worldFromBone;
    worldFromBone.setMul(worldFromModel, modelFromBone);

    propagetOrNot = jigglerGroup.m_propagateToChildren || hasChildBones;
    worldFromBone.m_rotation.setMul(rotationWS, worldFromBone.m_rotation);

    modelFromBone.setMulInverseMul(worldFromModel, worldFromBone);
}

// @f4-second-body 0x141ee8080
void hkbJigglerModifier::computeRotation(
    const hkVector4f& a,
    const hkVector4f& b,
    const hkVector4f& c,
    hkQuaternionf& rotation)
{
    hkVector4f aTob;
    aTob.setSub(b, a);
    aTob.normalize<3>();

    hkVector4f aToc;
    aToc.setSub(c, a);
    aToc.normalize<3>();

    hkQuaternionUtil::_computeShortestRotation(aTob, aToc, rotation);
}
