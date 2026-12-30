// Functions of Havok/behavior/behavior/modifier/mirror/hkbMirrorModifierUtils in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include "types/hkaMirroredSkeleton.h"

// @f4 0x141fd2c40  Havok/behavior/behavior/modifier/mirror/hkbMirrorModifierUtils.cpp:25
#pragma push_macro("g_vectorfConstants")
#pragma push_macro("hkSse_floatTwo")
#define g_vectorfConstants g_vectorfConstants_2
#define hkSse_floatTwo hkMath_hkSse_floatTwo

template <typename T> class hkLocalBuffer {
public:
    __forceinline hkLocalBuffer(int size) { m_data = hkAllocateStack<T>(size); m_size = size; }
    __forceinline ~hkLocalBuffer() { hkDeallocateStack<T>(m_data, m_size); }
    __forceinline T* begin() { return m_data; }
    __forceinline T& operator[](int i) { return m_data[i]; }

    T* m_data;
    int m_size;
};

extern void hkString_memCpy(void* dst, const void* src, int n);          // hkString::memCpy
extern int hkBitFieldBase_countOnes(const hkUint32* words, int numBits);          // hkBitField::countOnes

class hkaSkeleton : public hkReferencedObject {
public:
    struct Partition {
        hkStringPtr m_name;
        hkInt16 m_startBoneIndex;
        hkInt16 m_numBones;
    };

    hkStringPtr m_name;                       // 10
    hkArray<hkInt16> m_parentIndices;         // 18
    hkArray<char> m_bones;                    // 28
    hkArray<hkQsTransformf> m_referencePose;  // 38
    hkArray<hkFloat32> m_referenceFloats;     // 48
    hkArray<hkStringPtr> m_floatSlots;        // 58
    hkArray<char> m_localFrames;              // 68
    hkArray<Partition> m_partitions;          // 78
};


class hkbGeneratorPartitionInfo {
public:
    enum { MAX_NUM_PARTITIONS = 32, MAX_NUM_BONES = 256 };

    hkbGeneratorPartitionInfo();

    void mirror(const hkaSkeleton& skeleton, const hkaMirroredSkeleton& mirroredSkeleton);

    static __forceinline int getBit(const hkUint32* words, int index)
    {
        return (words[index >> 5] >> (index & 31)) & 1;
    }
    __forceinline bool hasPartitions() const { return m_numMaxPartitions > 0; }
    __forceinline bool hasPartitionIndex(const hkInt16 partitionIndex) const
    {
        return (!hasPartitions()) || (getBit(m_partitionMask, partitionIndex) & 0x1);
    }
    __forceinline hkInt16 getNumBones() const { return m_numBones; }
    __forceinline hkInt16 getMaxNumPartitions() const { return m_numMaxPartitions; }
    __forceinline void setNumBones(const hkaSkeleton& skeleton, hkInt16 numBones)
    {
        m_numBones = numBones;
        truncateMasksToLOD(skeleton);
    }
    __forceinline hkInt16 getTrackIndexFromBoneIndex(hkInt16 boneIndex) const
    {
        if (boneIndex == 0) {
            return 0;
        }
        return !hasPartitions() ? boneIndex : (hkInt16)hkBitFieldBase_countOnes(m_boneMask, boneIndex);
    }

private:
    hkUint32 m_boneMask[(MAX_NUM_BONES + 31) / 32];             // 00
    hkUint32 m_partitionMask[(MAX_NUM_PARTITIONS + 31) / 32];   // 20
    hkInt16 m_numBones;                                         // 24
    hkInt16 m_numMaxPartitions;                                 // 26

    void truncateMasksToLOD(const hkaSkeleton& skeleton);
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

    __forceinline bool trackExists(int trackId) const
    {
        return (m_tracks->m_numTracks > trackId) && !(m_tracks->m_trackHeaders[trackId].m_flags & 0x10);
    }
    __forceinline hkQsTransformf* accessTrackDataQsTransform(int trackId)
    {
        return reinterpret_cast<hkQsTransformf*>(reinterpret_cast<char*>(m_tracks) +
                                                 m_tracks->m_trackHeaders[trackId].m_dataOffset);
    }
    __forceinline int getNumPoseLocal() const
    {
        if (trackExists(TRACK_POSE)) {
            return m_tracks->m_trackHeaders[TRACK_POSE].m_numData;
        }
        return 0;
    }
    __forceinline int getNumBoneWeights() const
    {
        if (trackExists(TRACK_POSE)) {
            return m_tracks->m_trackHeaders[TRACK_POSE].m_numData + 1;
        }
        return 0;
    }
    __forceinline hkQsTransformf& accessWorldFromModel() { return *accessTrackDataQsTransform(TRACK_WORLD_FROM_MODEL); }
    __forceinline hkQsTransformf* accessPoseLocal() { return accessTrackDataQsTransform(TRACK_POSE); }
    class Track {
    public:
        __forceinline Track(TrackHeader* header, hkFloat32* data) : m_header(header), m_data(data) {}
        __forceinline hkQsTransformf* accessDataQsTransform() { return reinterpret_cast<hkQsTransformf*>(m_data); }
        __forceinline int getNumData() const { return m_header->m_numData; }

        TrackHeader* m_header;
        hkFloat32* m_data;
    };
    __forceinline Track accessTrack(int trackId)
    {
        TrackHeader* header = &(m_tracks->m_trackHeaders[trackId]);
        hkFloat32* data = reinterpret_cast<hkFloat32*>(reinterpret_cast<char*>(m_tracks) +
                                                       m_tracks->m_trackHeaders[trackId].m_dataOffset);
        return Track(header, data);
    }
    __forceinline hkFloat32* accessBoneWeights()
    {
        Track trackInfo = accessTrack(TRACK_POSE);
        return reinterpret_cast<hkFloat32*>(trackInfo.accessDataQsTransform() + trackInfo.getNumData());
    }
    __forceinline hkbGeneratorPartitionInfo& accessPartitionInfo()
    {
        return *reinterpret_cast<hkbGeneratorPartitionInfo*>(accessBoneWeights() + ((getNumBoneWeights() + 3) & ~3));
    }

    Tracks* m_tracks;
};

class hkbGeneratorOutputUtils {
public:
    static void __cdecl forceDensePose(hkbGeneratorOutput& inOut, const hkQsTransformf* referencePose);
};

class hkbMirrorModifier {
public:
    char m_pad[0x58];
    hkBool m_isAdditive;   // 58
};

class hkbMirrorModifierUtils {
public:
    static void __cdecl modifyInternal(hkbMirrorModifier& mod, const hkaSkeleton& animatedSkeleton,
                                       const hkaMirroredSkeleton& mirroredSkeleton,
                                       const hkQsTransformf* referencePose, const hkQsTransformf& oldWorldFromModel,
                                       hkbGeneratorOutput& inOut);
};

// src: PC_PDB_2019 0x141fd2c40
void __cdecl hkbMirrorModifierUtils::modifyInternal(hkbMirrorModifier& mod, const hkaSkeleton& animatedSkeleton,
                                                    const hkaMirroredSkeleton& mirroredSkeleton,
                                                    const hkQsTransformf* referencePose,
                                                    const hkQsTransformf& oldWorldFromModel, hkbGeneratorOutput& inOut)
{
    const int numPoseLocal = inOut.getNumPoseLocal();
    const int numBoneWeights = inOut.getNumBoneWeights();

    if (numPoseLocal > 0) {
        hkbGeneratorOutputUtils::forceDensePose(inOut, referencePose);

        hkQsTransformf* poseLocal = inOut.accessPoseLocal();
        hkFloat32* boneWeights = inOut.accessBoneWeights();

        // work from copies of the pose and the weights
        hkLocalBuffer<hkQsTransformf> poseLocalCopy(numPoseLocal);
        hkLocalBuffer<hkFloat32> boneWeightsCopy(numBoneWeights);
        hkString_memCpy(poseLocalCopy.begin(), poseLocal, numPoseLocal * (int)sizeof(hkQsTransformf));
        hkString_memCpy(boneWeightsCopy.begin(), boneWeights, numBoneWeights * (int)sizeof(hkFloat32));

        hkString::memSet4(boneWeights, 0, numBoneWeights);

        hkbGeneratorPartitionInfo& partitionInfo = inOut.accessPartitionInfo();
        const int numBones = partitionInfo.getNumBones();

        hkbGeneratorPartitionInfo partitionInfoCopy;
        partitionInfoCopy = partitionInfo;

        partitionInfo.mirror(animatedSkeleton, mirroredSkeleton);
        partitionInfo.setNumBones(animatedSkeleton, (hkInt16)numPoseLocal);

        int numBonesMirrored = 0;

        if (partitionInfo.hasPartitions()) {
            hkInt16 trackIndex = 0;
            for (hkInt16 partitionIndex = 0; partitionIndex < partitionInfoCopy.getMaxNumPartitions();
                 partitionIndex++) {
                if (trackIndex >= numBones) {
                    break;
                }
                if (partitionInfoCopy.hasPartitionIndex(partitionIndex)) {
                    const hkaSkeleton::Partition& partition = animatedSkeleton.m_partitions[partitionIndex];
                    for (hkInt16 i = 0; i < partition.m_numBones; i++) {
                        if (trackIndex >= numBones) {
                            break;
                        }
                        const hkInt16 boneIndex = (hkInt16)(partition.m_startBoneIndex + i);
                        hkQsTransformf& transform = poseLocalCopy[trackIndex];
                        const hkInt16 mirroredBoneIndex = mirroredSkeleton.getBonePair(boneIndex);
                        const int mirroredTrackIndex = partitionInfo.getTrackIndexFromBoneIndex(mirroredBoneIndex);
                        if (mirroredTrackIndex < numPoseLocal) {
                            mirroredSkeleton.mirrorPairedBone(transform, mirroredBoneIndex, mod.m_isAdditive);
                            poseLocal[mirroredTrackIndex] = transform;
                            boneWeights[mirroredTrackIndex] = boneWeightsCopy[trackIndex];
                            numBonesMirrored++;
                        }
                        trackIndex++;
                    }
                }
            }

            boneWeights[numPoseLocal] = (numBonesMirrored == numPoseLocal) ? boneWeightsCopy[numPoseLocal] : 0.0f;
        } else {
            for (int i = 0; i < numPoseLocal; i++) {
                mirroredSkeleton.mirrorPairedBone(poseLocalCopy[i], (hkInt16)i, mod.m_isAdditive);
                const hkInt16 mirroredBoneIndex = mirroredSkeleton.getBonePair((hkInt16)i);
                if ((mirroredBoneIndex >= 0) && (mirroredBoneIndex < numPoseLocal)) {
                    inOut.accessPoseLocal()[mirroredBoneIndex] = poseLocalCopy[i];
                    inOut.accessBoneWeights()[mirroredBoneIndex] = boneWeightsCopy[i];
                    numBonesMirrored++;
                }
            }

            boneWeights[numPoseLocal] = (numBonesMirrored == numPoseLocal) ? boneWeightsCopy[numPoseLocal] : 0.0f;
        }

    }

    // mirror the change of the world-from-model
    {
        hkQsTransformf& worldFromModel = inOut.accessWorldFromModel();
        hkQsTransformf motion;
        motion.setMulInverseMul(oldWorldFromModel, worldFromModel);
        mirroredSkeleton.mirrorExtractedMotion(motion);
        inOut.accessWorldFromModel().setMul(oldWorldFromModel, motion);
    }
}
#pragma pop_macro("g_vectorfConstants")
#pragma pop_macro("hkSse_floatTwo")
