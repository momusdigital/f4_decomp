// Functions of Havok/behavior/behavior/generator/clip/hkbClipGeneratorUtils in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <cstdint>
#include <stdint.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <xmmintrin.h>
#include <intrin.h>
#include "shared/hkBitFieldStorage.h"
#include "types/hkbClipGeneratorUtils.h"
#include "types/hkaDefaultAnimationControlMapperData.h"
#include "types/hkaMirroredSkeleton.h"

// @f4 0x1419ac9f0  Havok/behavior/behavior/generator/clip/hkbClipGeneratorUtils.cpp:53
namespace ns_hkbClipGeneratorUtils_convertTrackPoseToBonePose {


class hkaSkeleton : public hkReferencedObject
{
public:
    struct Partition
    {
        hkStringPtr m_name;
        hkInt16 m_startBoneIndex;
        hkInt16 m_numBones;
    };

    hkStringPtr m_name;
    hkArray<hkInt16> m_parentIndices;
    hkArray<struct hkaBone> m_bones;
    hkArray<hkQsTransformf> m_referencePose;
    hkArray<hkReal> m_referenceFloats;
    hkArray<hkStringPtr> m_floatSlots;
    hkArray<struct LocalFrameOnBone> m_localFrames;
    hkArray<Partition> m_partitions;
};


template <typename Storage>
class hkBitFieldBase
{
public:
    static int countOnes(const hkUint32* words, int numBits);
};

class hkbGeneratorPartitionInfo
{
public:
    hkInt16 getTrackIndexFromBoneIndex(hkInt16 boneIndex) const
    {
        if (boneIndex == 0) {
            return 0;
        }
        if (m_numPartitions <= 0) {
            return boneIndex;
        }
        typedef hkBitFieldBase<hkBitFieldStorage<hkArray<hkUint32> > > BitField;
        return static_cast<hkInt16>(BitField::countOnes(m_boneMask, boneIndex));
    }

    bool hasMaskedBone(hkInt16 boneIndex) const
    {
        const hkLong index = boneIndex;
        return ((m_boneMask[index >> 5] >> (static_cast<int>(index) & 31)) & 1) != 0;
    }

    hkUint32 m_boneMask[8];
    hkUint32 m_partitionMask;
    hkInt16 m_numBones;
    hkInt16 m_numPartitions;
};

class hkbGeneratorOutput
{
public:
    enum { TRACK_POSE = 2, FLAG_DISABLED = 0x10 };

    struct TrackHeader
    {
        hkInt16 m_capacity;
        hkInt16 m_numData;
        hkInt16 m_dataOffset;
        hkInt16 m_elementSize;
        hkReal m_onFraction;
        hkUint8 m_flags;
        hkUint8 m_type;
    };

    struct Tracks
    {
        int m_numBytes;
        int m_numTracks;
        int m_reserved[2];
        TrackHeader m_trackHeaders[TRACK_POSE + 1];
    };

    Tracks* m_tracks;
};

class hkbClipGeneratorUtils
{
public:
    static void convertTrackPoseToBonePose(int numTracks, hkQsTransformf* trackPose, hkbGeneratorOutput& output,
        const hkArray<hkInt16>& trackToBoneIndices, const hkInt16* partitionIndices, hkInt16 numPartitions,
        const hkaDefaultAnimationControlMapperData* mapperData, const hkQsTransformf* referencePose, bool additive,
        const hkaSkeleton* skeleton, const hkaMirroredSkeleton* mirroredSkeleton,
        const hkbGeneratorPartitionInfo& partitionInfo, bool mirrorTransforms);
};

// src: PC_PDB_2019 0x1419ac9f0
void hkbClipGeneratorUtils::convertTrackPoseToBonePose(int numTransformTracks, hkQsTransformf* transformTracks,
    hkbGeneratorOutput& output, const hkArray<hkInt16>& transformTrackToBoneIndices, const hkInt16* partitionIndices,
    hkInt16 numPartitionsIndices, const hkaDefaultAnimationControlMapperData*, const hkQsTransformf*, bool isAdditive,
    const hkaSkeleton* skeleton, const hkaMirroredSkeleton* mirroredSkeleton,
    const hkbGeneratorPartitionInfo& mirroredPartitionInfo, bool mirrorBoneTransforms)
{
    hkbGeneratorOutput::Tracks* tracks = output.m_tracks;
    const hkbGeneratorOutput::TrackHeader& poseHeader = tracks->m_trackHeaders[hkbGeneratorOutput::TRACK_POSE];
    if (tracks->m_numTracks <= hkbGeneratorOutput::TRACK_POSE ||
        (poseHeader.m_flags & hkbGeneratorOutput::FLAG_DISABLED) != 0) {
        return;
    }

    const hkLong poseOffset = poseHeader.m_dataOffset;
    hkQsTransformf* pose = reinterpret_cast<hkQsTransformf*>(reinterpret_cast<char*>(tracks) + poseOffset);
    hkReal* boneWeights = reinterpret_cast<hkReal*>(
        reinterpret_cast<char*>(tracks) + (poseOffset + static_cast<hkLong>(poseHeader.m_numData) * sizeof(hkQsTransformf)));
    const int numPoseBones = poseHeader.m_numData;
    const bool mirror = mirroredSkeleton != 0;
    const bool identityMapping = transformTrackToBoneIndices.isEmpty();
    int bonesWritten = 0;

    if (numPartitionsIndices > 0) {
        hkInt16 firstTrack = 0;
        hkInt16 partitionTrack = 0;
        for (int partitionIndex = 0; partitionIndex < numPartitionsIndices; ++partitionIndex) {
            if (bonesWritten >= numPoseBones) {
                break;
            }
            const hkaSkeleton::Partition& partition = skeleton->m_partitions[partitionIndices[partitionIndex]];
            if (partitionTrack < partition.m_numBones) {
                hkInt16 trackIndex = firstTrack;
                const hkInt16 trackOffset = static_cast<hkInt16>(-firstTrack);
                do {
                    hkInt16 poseIndex;
                    if (bonesWritten >= numPoseBones || (poseIndex = trackIndex) >= numTransformTracks) {
                        break;
                    }
                    hkQsTransformf& transform = transformTracks[trackIndex];
                    if (mirror) {
                        const hkInt16 boneIndex = mirroredSkeleton->getBonePair(
                            static_cast<hkInt16>(partition.m_startBoneIndex + trackOffset + trackIndex));
                        poseIndex = mirroredPartitionInfo.getTrackIndexFromBoneIndex(boneIndex);
                        if (poseIndex >= numPoseBones ||
                            (mirroredPartitionInfo.m_numPartitions > 0 && !mirroredPartitionInfo.hasMaskedBone(boneIndex))) {
                            continue;
                        }
                        if (mirrorBoneTransforms) {
                            mirroredSkeleton->mirrorPairedBone(transform, boneIndex, isAdditive);
                        }
                    }
                    if (poseIndex < numPoseBones) {
                        pose[poseIndex] = transform;
                        ++bonesWritten;
                        boneWeights[poseIndex] = 1.0f;
                    }
                } while ((partitionTrack = static_cast<hkInt16>(trackOffset + ++trackIndex)) < partition.m_numBones);
            }
            partitionTrack = 0;
            firstTrack += partition.m_numBones;
        }
    } else {
        for (hkInt16 trackIndex = 0; trackIndex < static_cast<hkInt16>(numTransformTracks); ++trackIndex) {
            hkInt16 boneIndex = identityMapping ? trackIndex : transformTrackToBoneIndices[trackIndex];
            hkQsTransformf& transform = transformTracks[trackIndex];
            if (boneIndex == -1) {
                continue;
            }
            if (mirror) {
                boneIndex = mirroredSkeleton->getBonePair(boneIndex);
                if (boneIndex >= numPoseBones) {
                    continue;
                }
                if (mirrorBoneTransforms) {
                    mirroredSkeleton->mirrorPairedBone(transform, boneIndex, isAdditive);
                }
            }
            if (boneIndex < numPoseBones) {
                pose[boneIndex] = transform;
                ++bonesWritten;
                boneWeights[boneIndex] = 1.0f;
            }
        }
    }
    boneWeights[numPoseBones] = static_cast<hkReal>(bonesWritten == numPoseBones);
}
}   // namespace ns_hkbClipGeneratorUtils_convertTrackPoseToBonePose

// @f4 0x1419acdf0  Havok/behavior/behavior/generator/clip/hkbClipGeneratorUtils.cpp:181
namespace ns_hkbClipGeneratorUtils_generateWeightedFloatSlots {
// src: PC_PDB_2019 0x1419acdf0
extern "C" unsigned char hkContainerHeapAllocator_s_alloc[];


template <typename T, typename Alloc = hkContainerHeapAllocator>
class hkArray {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

class hkaAnimationBinding {
public:
    unsigned char m_f00[0x30];
    hkArray<short> m_floatTrackToFloatSlotIndices;
};

class hkbClipGeneratorUtils {
public:
    static void generateWeightedFloatSlots(int numFloatSlots, float* floatSlotValues, int numCharacterFloatSlots, const hkaAnimationBinding& binding, float weight, float* characterFloatSlotValues);
};

void hkbClipGeneratorUtils::generateWeightedFloatSlots(int numFloatTracks, float* floatTracks, int numFloatSlots, const hkaAnimationBinding& binding, float weight, float* floatSlotsOut) {
    bool useIdentity = (binding.m_floatTrackToFloatSlotIndices.m_size == 0);
    for (int i = 0; i < numFloatTracks; ++i) {
        int slotIdx = useIdentity ? i : binding.m_floatTrackToFloatSlotIndices.m_data[i];
        if (slotIdx < numFloatSlots) {
            floatSlotsOut[slotIdx] = weight * floatTracks[i];
        }
    }
}
}   // namespace ns_hkbClipGeneratorUtils_generateWeightedFloatSlots

// @f4 0x1419ad1a0  Havok/behavior/behavior/generator/clip/hkbClipGeneratorUtils.cpp:229
namespace ns_hkbClipGeneratorUtils_initializeFloatSlots {
namespace hkString {
    __forceinline void __cdecl memCpy4(void* dst, const void* src, int numWords) {
        const uint32_t* src32 = reinterpret_cast<const uint32_t*>(src);
        uint32_t* dst32 = reinterpret_cast<uint32_t*>(dst);
        for (int i = 0; i < numWords; i++) {
            *(dst32++) = *(src32++);
        }
    }

    __forceinline void __cdecl memSet4(void* dst, const int value, int numWords) {
        uint32_t* dst32 = reinterpret_cast<uint32_t*>(dst);
        for (int i = numWords - 1; i >= 0; i--) {
            *dst32 = value;
            dst32++;
        }
    }
}

struct hkbTrackHeader {
    int16_t m_unk0;
    int16_t m_capacity;
    int16_t m_dataOffset;
    int16_t m_unk6;
    float m_onFraction;
    uint32_t m_flags;
};

class hkbGeneratorOutput {
public:
    struct Tracks {
        int32_t m_masterHeader;
        int32_t m_numTracks;
        uint8_t m_pad[8];
        hkbTrackHeader m_trackHeaders[6];
    };

    Tracks* m_tracks;
    bool m_deleteTracks;
};

class hkbClipGeneratorUtils {
public:
    static void initializeFloatSlots(hkbGeneratorOutput& output, int numReferenceFloats, float const* referenceFloats, int& numFloatSlotsOut, float*& floatSlotsOut);
};

// src: PC_PDB_2019 0x1419ad1a0
void hkbClipGeneratorUtils::initializeFloatSlots(hkbGeneratorOutput& output, int numReferenceFloats, float const* referenceFloats, int& numFloatSlotsOut, float*& floatSlotsOut) {
    hkbGeneratorOutput::Tracks* tracks = output.m_tracks;
    if (tracks->m_numTracks > 5 && (tracks->m_trackHeaders[5].m_flags & 0x10) == 0) {
        numFloatSlotsOut = tracks->m_trackHeaders[5].m_capacity;
        hkbGeneratorOutput::Tracks* t = output.m_tracks;
        floatSlotsOut = reinterpret_cast<float*>(reinterpret_cast<char*>(t) + t->m_trackHeaders[5].m_dataOffset);
        if (numFloatSlotsOut > 0) {
            int numWords = static_cast<int>((static_cast<size_t>(numFloatSlotsOut) * sizeof(float)) >> 2);
            if (numReferenceFloats == 0) {
                hkString::memSet4(floatSlotsOut, 0, numWords);
            } else {
                hkString::memCpy4(floatSlotsOut, referenceFloats, numWords);
            }
            output.m_tracks->m_trackHeaders[5].m_onFraction = 1.0f;
        }
    }
}
}   // namespace ns_hkbClipGeneratorUtils_initializeFloatSlots

// @f4 0x1419ae160  Havok/behavior/behavior/generator/clip/hkbClipGeneratorUtils.cpp:750
class hkQsTransformf;

class hkaAnimation
{
public:
    virtual void v0();
    virtual void v1();
    virtual void getClassType();
    virtual void deleteThisReferencedObject();
    virtual void v4();
    virtual void sampleTracks(float time, int numTransformTracks, hkQsTransformf* transformTracks, int numFloatTracks, float* floatTracks) const;
};

class hkaAnimationBinding
{
public:
    char pad[0x18];
    hkaAnimation* m_animation;
};

class hkbClipGenerator
{
public:
    char pad[0xe8];
    hkaAnimationBinding* m_binding;
};


// src: PC_PDB_2019 0x1419ae160
void hkbClipGeneratorUtils::decompressAnimation(const hkbClipGenerator& clip, int echoIndex, float localTime, const hkQsTransformf* referencePose, const float* referenceFloats, int numTransformTracks, int numFloatTracks, hkQsTransformf* transformTracks, float* floatTracks)
{
    clip.m_binding->m_animation->sampleTracks(localTime, numTransformTracks, transformTracks, numFloatTracks, floatTracks);
}

// @f4 0x1419ae1a0  Havok/behavior/behavior/generator/clip/hkbClipGeneratorUtils.cpp:569
namespace ns_hkbClipGeneratorUtils_applyUserPartitions {

template <typename Storage>
class hkBitFieldBase {
public:
    static int countOnes(const unsigned int* words, int numBits);
};


class hkbLodUtils {
public:
    static void fillWeights(int numWeights, float* weightsOut);
};

class hkaSkeleton : public hkReferencedObject {
public:
    struct Partition {
        hkStringPtr m_name;
        short m_startBoneIndex;
        short m_numBones;
        int m_pad;
    };

    hkStringPtr m_name;
    hkArray<short, hkContainerHeapAllocator> m_parentIndices;
    hkArray<void*, hkContainerHeapAllocator> m_bones;
    hkArray<void*, hkContainerHeapAllocator> m_referencePose;
    hkArray<float, hkContainerHeapAllocator> m_referenceFloats;
    hkArray<hkStringPtr, hkContainerHeapAllocator> m_floatSlots;
    hkArray<void*, hkContainerHeapAllocator> m_localFrames;
    hkArray<Partition, hkContainerHeapAllocator> m_partitions;
};

struct hkbGeneratorPartitionInfo {
    unsigned int m_words[9];
    short m_numBones;
    short m_numMaxPartitions;

    short mapBoneIndex(short boneIndex) const {
        if (boneIndex == 0) {
            return 0;
        }
        if (m_numMaxPartitions > 0) {
            return static_cast<short>(
                hkBitFieldBase<hkBitFieldStorage<hkArray<unsigned int, hkContainerHeapAllocator> > >::countOnes(
                    m_words, boneIndex));
        }
        return boneIndex;
    }
};

class hkbClipGenerator {
public:
    uint8_t m_pad00[0x50];
    hkbGeneratorPartitionInfo m_lodInfo;
    uint8_t m_pad78[0x28];
    unsigned int m_userPartitionMask;
};

class hkbGeneratorOutput {
public:
    struct TrackHeader {
        short m_capacity;
        short m_numData;
        short m_dataOffset;
        short m_elementSizeBytes;
        float m_onFraction;
        uint8_t m_flags;
        uint8_t m_type;
        short m_pad0e;
    };

    struct Tracks {
        int m_capacity;
        int m_numTracks;
        uint8_t m_pad08[8];
        TrackHeader m_trackHeaders[3];
    };

    bool isValid(int id) const {
        return (m_tracks->m_numTracks > id) && ((m_tracks->m_trackHeaders[id].m_flags & 0x10) == 0);
    }

    int getTrackNumData(int id) const {
        return m_tracks->m_trackHeaders[id].m_numData;
    }

    Tracks* m_tracks;
    bool m_deleteTracks;
};

class hkbClipGeneratorUtils {
public:
    static void applyUserPartitions(
        const hkbClipGenerator& clip,
        const hkaSkeleton* animationSkeleton,
        hkbGeneratorOutput& output);
};


// src: reasoned name (the pose track view of hkbGeneratorOutput: header + data, bone weights after the pose)
struct PoseTrack {
    PoseTrack(hkbGeneratorOutput::TrackHeader* h, float* d) : m_header(h), m_data(d) {}
    int getNumData() const { return m_header->m_numData; }
    hkQsTransformf* getDataQsTransform() const { return reinterpret_cast<hkQsTransformf*>(m_data); }
    float* getBoneWeights() const { return reinterpret_cast<float*>(getDataQsTransform() + m_header->m_numData); }
    hkbGeneratorOutput::TrackHeader* m_header;
    float* m_data;
};
inline PoseTrack getPoseTrack(hkbGeneratorOutput& o) { return PoseTrack(&o.m_tracks->m_trackHeaders[2], reinterpret_cast<float*>(reinterpret_cast<char*>(o.m_tracks) + o.m_tracks->m_trackHeaders[2].m_dataOffset)); }

// src: PC_PDB_2019 0x1419ae1a0
void hkbClipGeneratorUtils::applyUserPartitions(const hkbClipGenerator& clip, const hkaSkeleton* animationSkeleton, hkbGeneratorOutput& output)
{
    if (output.isValid(2)) {
        PoseTrack track = getPoseTrack(output);
        float* weights = track.getBoneWeights();
        const int numPose = track.getNumData();
        const hkbGeneratorPartitionInfo& lodInfo = clip.m_lodInfo;
        // Q14: the pose count plus the trailing weight, bound to a reference so the loop bound is not folded
        const int& numWeights = numPose + 1;
        hkString::memSet4(weights, 0, numWeights);

        short numBonesFilled = 0;
        unsigned int userPartitionMask = clip.m_userPartitionMask;
        short partitionIdx = 0;
        for (; partitionIdx < animationSkeleton->m_partitions.getSize() && numBonesFilled < numPose; ++partitionIdx) {
            if ((userPartitionMask & 1) != 0) {
                const hkaSkeleton::Partition& partition = animationSkeleton->m_partitions[partitionIdx];
                short remaining = static_cast<short>(numPose - numBonesFilled);
                short numBones = (remaining < partition.m_numBones) ? remaining : partition.m_numBones;
                short startBoneIndex = lodInfo.mapBoneIndex(partition.m_startBoneIndex);
                hkbLodUtils::fillWeights(numBones, weights + startBoneIndex);
                numBonesFilled = static_cast<short>(numBonesFilled + numBones);
            }
            userPartitionMask >>= 1;
        }
        weights[numPose] = (numBonesFilled == numPose) ? 1.0f : 0.0f;
    }
}

}   // namespace ns_hkbClipGeneratorUtils_applyUserPartitions

// @f4 0x1419ae390  Havok/behavior/behavior/generator/clip/hkbClipGenerator.inl:94
namespace ns_hkbClipGenerator_offsetLocalTime {
class hkaAnimation {
public:
  void *m_vtable;
  int m_pad0[2];
  float m_pad1;
  float m_duration;
};

class hkaAnimationBinding {
public:
  char m_pad[0x18];
  hkaAnimation *m_animation;
};

class hkaDefaultAnimationControl {
public:
  virtual void v0();
  virtual void v1();
  virtual void getClassType();
  virtual void deleteThisReferencedObject();
  virtual void update();
  virtual void getFutureTime(float time, float &localTimeOut, int &loopsOut) const;
  char m_pad[0x38 - 8];
  hkaAnimationBinding *m_binding;
  char m_pad2[0x5c - 0x40];
  float m_playbackSpeed;
  char m_pad3[0x9c - 0x60];
  float m_cropStartAmountLocalTime;
};

class hkbClipGenerator {
public:
  float offsetLocalTime(float localTimeOffset) const;
  char m_pad[0xbe];
  char m_mode;
  char m_pad2[0xd0 - 0xbf];
  hkaDefaultAnimationControl *m_animationControl;
};

// src: PC_PDB_2019 0x1419ae390
float hkbClipGenerator::offsetLocalTime(float localTimeOffset) const {
  float localTime;
  int loops;
  {
    float oldPlaybackSpeed = m_animationControl->m_playbackSpeed;
    m_animationControl->m_playbackSpeed = 1.0f;
    m_animationControl->getFutureTime(localTimeOffset, localTime, loops);
    m_animationControl->m_playbackSpeed = oldPlaybackSpeed;
  }
  if ((m_mode == 0) && loops) {
    localTime = m_animationControl->m_binding->m_animation->m_duration +
                m_animationControl->m_cropStartAmountLocalTime;
  }
  return localTime;
}
}   // namespace ns_hkbClipGenerator_offsetLocalTime
