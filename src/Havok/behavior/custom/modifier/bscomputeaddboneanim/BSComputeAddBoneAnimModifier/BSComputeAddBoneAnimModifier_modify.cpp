#include "hkPlanarPrelude.h"
#include "hkbGeneratorOutput.h"
#include "hkbContext.h"
#include "havok_base.h"
#include "shared/hkbGeneratorPartitionInfo.h"

extern unsigned long hkMonitorStream_m_instance;
extern const char str_Et[];

class hkMonitorStream {
public:
    struct TimerCommand {
        const char* m_commandAndMonitor;
        unsigned m_time0, m_time1;
        __forceinline void setTime() { m_time0 = static_cast<unsigned>(__rdtsc()); }
    };
    static __forceinline hkMonitorStream& getInstance()
    {
        return *static_cast<hkMonitorStream*>(TlsGetValue(hkMonitorStream_m_instance));
    }
    __forceinline char* getEnd() { return m_end.val(); }
    __forceinline char* getCapacityMinus16() { return m_capacityMinus16.val(); }
    __forceinline hkBool memoryAvailable() { return getEnd() < getCapacityMinus16(); }
    __forceinline void setEnd(char* ptr) { m_end = ptr; }

private:
    hkPadSpu<char*> m_start, m_end, m_capacity, m_capacityMinus16;
};
#define TIMER_INTERN(NAME) { hkMonitorStream& mStream = hkMonitorStream::getInstance(); if (mStream.memoryAvailable()) { hkMonitorStream::TimerCommand* __restrict h = reinterpret_cast<hkMonitorStream::TimerCommand*>(mStream.getEnd()); h->m_commandAndMonitor = NAME; h->setTime(); mStream.setEnd((char*)(h + 1)); } }

class hkaBone;
class hkaSkeleton : public hkReferencedObject {
public:
    hkStringPtr m_name;
    hkArray<hkInt16> m_parentIndices;
    hkArray<hkaBone> m_bones;
    hkArray<hkQsTransformf> m_referencePose;
    hkArray<hkFloat32> m_referenceFloats;
    hkArray<hkStringPtr> m_floatSlots;
};

static __forceinline void invertPose(hkQsTransformf& inverse, const hkQsTransformf& ref)
{
    inverse.m_translation.setRotatedInverseDir(ref.m_rotation, ref.m_translation);
    inverse.m_translation.setNeg<4>(inverse.m_translation);
    inverse.m_rotation.setInverse(ref.m_rotation);
    const hkVector4f scale = ref.m_scale;
    inverse.m_scale.setReciprocal(scale);
    inverse.m_scale.zeroComponent<3>();
}

class hkaPose {
public:
    typedef hkUint32 hkaPoseFlag;
    enum { F_BONE_LOCAL_DIRTY = 0x1, F_BONE_MODEL_DIRTY = 0x2 };

    __forceinline static int getRequiredMemorySize(const hkaSkeleton* skeleton)
    {
        const int numBonesRoundedUp = (skeleton->m_bones.getSize() + 3) & ~3;
        const int floatSizeRoundedUp = (skeleton->m_floatSlots.getSize() + 3) & ~3;
        const int totalSize = numBonesRoundedUp * (2 * static_cast<int>(sizeof(hkQsTransformf)) + static_cast<int>(sizeof(hkaPoseFlag))) +
                              floatSizeRoundedUp * static_cast<int>(sizeof(hkFloat32));
        return totalSize;
    }

    __forceinline hkaPose(const hkaSkeleton* skeleton, void* preallocatedMemory)
        : m_skeleton(skeleton),
          m_localPose(reinterpret_cast<hkQsTransformf*>(preallocatedMemory), skeleton->m_bones.getSize(),
                      skeleton->m_bones.getSize()),
          m_modelPose(reinterpret_cast<hkQsTransformf*>(preallocatedMemory) + skeleton->m_bones.getSize(), skeleton->m_bones.getSize(),
                      skeleton->m_bones.getSize()),
          m_boneFlags(reinterpret_cast<hkaPoseFlag*>(m_modelPose.begin() + skeleton->m_bones.getSize()),
                      skeleton->m_bones.getSize(), skeleton->m_bones.getSize()),
          m_modelInSync(false),
          m_localInSync(false),
          m_floatSlotValues(reinterpret_cast<hkFloat32*>(m_boneFlags.begin() + skeleton->m_bones.getSize()),
                            skeleton->m_floatSlots.getSize(),
                            (skeleton->m_floatSlots.getSize() + 3) & ~3)
    {
    }
    ~hkaPose();

    __forceinline int isFlagOn(int boneIdx, hkaPoseFlag enumToCheck) const
    {
        return m_boneFlags[boneIdx] & enumToCheck;
    }
    __forceinline void clearFlag(int boneIdx, hkaPoseFlag enumToCheck) const
    {
        m_boneFlags[boneIdx] &= static_cast<hkaPoseFlag>(~enumToCheck);
    }

    __forceinline const hkQsTransformf& getBoneModelSpace(int boneIdx) const
    {
        if (!isFlagOn(boneIdx, F_BONE_MODEL_DIRTY)) {
            return m_modelPose[boneIdx];
        } else {
            return calculateBoneModelSpace(boneIdx);
        }
    }

    static __forceinline void toLocal(hkQsTransformf& result, const hkQsTransformf& parent, const hkQsTransformf& bone)
    {
        hkQsTransformf inverse;
        invertPose(inverse, parent);

        const hkVector4f& direction = bone.m_translation;
        // The imaginary vector keeps the scalar part of the quaternion in lane three.
        const hkVector4f axis = inverse.m_rotation.getImag();
        const hkSimdFloat32 real = axis.getComponent<3>();
        const hkSimdFloat32 weight = real * real - hkSimdFloat32::getConstant<HK_QUADREAL_INV_2>();

        hkVector4f cross;
        cross.setCross(axis, direction);
        hkVector4f offset;
        offset.setMul(direction, weight);
        const hkSimdFloat32 projection = axis.dot<3>(direction);
        offset.addMul(axis, projection);
        offset.addMul(cross, real);
        offset.add(offset);

        result.m_translation.setAdd(inverse.m_translation, offset);
        result.m_rotation.setMul(inverse.m_rotation, bone.m_rotation);
        result.m_scale.setMul(inverse.m_scale, bone.m_scale);
    }

    __forceinline const hkQsTransformf& getBoneLocalSpace(int boneIdx) const
    {
        if (!isFlagOn(boneIdx, F_BONE_LOCAL_DIRTY)) {
            return m_localPose[boneIdx];
        } else {
            const hkQsTransformf& modelFromBone = m_modelPose[boneIdx];
            const hkInt16 parentIdx = m_skeleton->m_parentIndices[boneIdx];
            if (parentIdx != -1) {
                const hkQsTransformf& modelFromParent = getBoneModelSpace(parentIdx);
                toLocal(m_localPose[boneIdx], modelFromParent, modelFromBone);
            } else {
                m_localPose[boneIdx] = modelFromBone;
            }
            clearFlag(boneIdx, F_BONE_LOCAL_DIRTY);
            return m_localPose[boneIdx];
        }
    }

private:
    const hkQsTransformf& calculateBoneModelSpace(int boneIdx) const;

    const hkaSkeleton* m_skeleton;
    mutable hkArray<hkQsTransformf> m_localPose;
    mutable hkArray<hkQsTransformf> m_modelPose;
    mutable hkArray<hkaPoseFlag> m_boneFlags;
    mutable hkBool m_modelInSync;
    mutable hkBool m_localInSync;
    hkArray<hkFloat32> m_floatSlotValues;
};

extern hkArray<hkQsTransformf>& hkaPose_accessUnsyncedPoseLocalSpace(hkaPose* pose);

struct hkbGeneratorOutput::Tracks {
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
    int m_numBytes;
    int m_numTracks;
    char m_masterAlignment[8];
    TrackHeader m_trackHeaders[1];

    struct ConstTrack {
        const TrackHeader* m_header;
        const hkQsTransformf* m_data;
        ConstTrack(const TrackHeader& header, const hkQsTransformf* data) : m_header(&header), m_data(data) {}
        const hkQsTransformf* getDataQsTransform() const { return m_data; }
        int getNumData() const { return m_header->m_numData; }
    };

    bool trackExists(int trackId) const
    {
        return trackId < m_numTracks && !(m_trackHeaders[trackId].m_flags & 16);
    }
    __forceinline const hkQsTransformf* getTrackDataQsTransform(int trackId) const
    {
        return reinterpret_cast<const hkQsTransformf*>(reinterpret_cast<const char*>(this) +
                                                       m_trackHeaders[trackId].m_dataOffset);
    }
    ConstTrack getTrack(int trackId) const
    {
        return ConstTrack(m_trackHeaders[trackId], getTrackDataQsTransform(trackId));
    }
    const hkFloat32* getBoneWeights() const
    {
        ConstTrack trackInfo = getTrack(TRACK_POSE);
        return reinterpret_cast<const hkFloat32*>(trackInfo.getDataQsTransform() + trackInfo.getNumData());
    }
    int getNumBoneWeights() const
    {
        if (trackExists(TRACK_POSE)) {
            return m_trackHeaders[TRACK_POSE].m_numData + 1;
        }
        return 0;
    }
    __forceinline const hkbGeneratorPartitionInfo& getPartitionInfo() const
    {
        return *reinterpret_cast<const hkbGeneratorPartitionInfo*>(
            getBoneWeights() + (static_cast<hkLong>(getNumBoneWeights() + 3) & ~hkLong(3)));
    }

};

class hkbCharacterSetup {
public:
    char m_setupData[0x20];
    const hkaSkeleton* m_animationSkeleton;
};

class hkbCharacter {
public:
    char m_characterState[0x78];
    hkbCharacterSetup* m_setup;

    const hkbCharacterSetup* getSetup() const { return m_setup; }
};

class hkbLodUtils {
public:
    static void __cdecl initPoseFromPartialPoseLocal(const hkbGeneratorOutput& outputIn, const hkaSkeleton* skeleton,
                                                     const hkbGeneratorPartitionInfo& partitionInfo,
                                                     hkQsTransformf* poseLocalOut, int numPoseLocalOut);
};

class BSComputeAddBoneAnimModifier {
public:
    virtual void modify(const hkbContext& context, hkbGeneratorOutput& inOut);

    char m_modifierState[0x50];
    hkInt16 m_boneIndex;
    hkVector4f m_translationLSOut;
    hkQuaternionf m_rotationLSOut;
    hkVector4f m_scaleLSOut;
    char* m_pSkeletonMemory;
};

static __forceinline void relativeTransform(hkQsTransformf& additive, const hkQsTransformf& ref, const hkQsTransformf& boneLocal)
{
    hkQsTransformf inverse;
    invertPose(inverse, ref);
    additive.setMul(inverse, boneLocal);
}

// src: PC_PDB_2019 0x141f62b70
void BSComputeAddBoneAnimModifier::modify(const hkbContext& context, hkbGeneratorOutput& inOut)
{
    TIMER_INTERN("TtBSComputeAddBoneAnimModifier");
    const hkaSkeleton* skeleton = context.m_character->getSetup()->m_animationSkeleton;
    if (m_boneIndex != -1 && skeleton) {
        const int bytes = (hkaPose::getRequiredMemorySize(skeleton) + 15) & ~15;
        char* storage = hkAllocateStack<char>(bytes);
        {
            hkaPose pose(skeleton, storage);
            hkbLodUtils::initPoseFromPartialPoseLocal(inOut, skeleton, inOut.m_tracks->getPartitionInfo(),
                                                      hkaPose_accessUnsyncedPoseLocalSpace(&pose).begin(), skeleton->m_bones.getSize());
            const hkQsTransformf& boneLocal = pose.getBoneLocalSpace(m_boneIndex);
            const hkQsTransformf& ref = skeleton->m_referencePose[m_boneIndex];
            hkQsTransformf additive;
            relativeTransform(additive, ref, boneLocal);
            m_translationLSOut = additive.m_translation;
            m_rotationLSOut = additive.m_rotation;
            m_scaleLSOut = additive.m_scale;
        }
        hkDeallocateStack(storage, bytes);
    }
    TIMER_INTERN(str_Et);
}
