// Functions of Havok/behavior/behavior/generator/hkbGeneratorOutputUtils in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <windows.h>
#include <Windows.h>
#include "shared/hkFixedArray.h"
#include "shared/hkbGeneratorPartitionInfo.h"
#include "types/hkLocalFrame.h"

// @f4 0x14188a3b0  Havok/behavior/behavior/generator/hkbGeneratorOutputUtils.cpp:802
namespace ns_hkbGeneratorOutputUtils_zeroTracks {
extern hkVector4f xmm_7f7fffee7f7fffee7f7fffee7f7fffee;

// stand-in: hkbGeneratorOutput
class hkbGeneratorOutput {
public:
  struct TrackHeader {
    short m_capacity, m_numData, m_dataOffset, m_elementSizeBytes;
    float m_onFraction;
    signed char m_flags, m_type;
  };
  struct Tracks {
    int m_numBytes, m_numTracks;
    char masterAlignment[8];
    TrackHeader m_trackHeaders[1];
  } *m_tracks;
  bool m_deleteTracks;

  bool hasTrack(int id) const {
    return m_tracks->m_numTracks > id && !(m_tracks->m_trackHeaders[id].m_flags & 16);
  }
  struct Track {
    TrackHeader *m_header;
    char *m_data;
    bool isSparse() const { return (m_header->m_flags & 4) != 0; }
    bool isPalette() const { return (m_header->m_flags & 8) != 0; }
  };
  Track accessTrack(int id) {
    TrackHeader *header = &(m_tracks->m_trackHeaders[id]);
    char *data = reinterpret_cast<char *>(m_tracks) + m_tracks->m_trackHeaders[id].m_dataOffset;
    Track t = {header, data};
    return t;
  }
};
class hkbGeneratorOutputUtils {
public:
  static void zeroTracks(hkbGeneratorOutput &output);
};

// src: PC_PDB_2019 0x14188a3b0
void hkbGeneratorOutputUtils::zeroTracks(hkbGeneratorOutput &output)
{
  const int numTracks = output.m_tracks->m_numTracks;
  for (int i = 3; i < numTracks; ++i) {
    if (output.hasTrack(i) && i != 3 && i != 4) {
      hkbGeneratorOutput::Track track = output.accessTrack(i);
      track.m_header->m_onFraction = 0.0f;
      if (track.isSparse() || track.isPalette()) {
        track.m_header->m_numData = 0;
      } else {
        const int numBytes = track.m_header->m_elementSizeBytes * track.m_header->m_capacity;
        if (numBytes > 0)
          hkString::memSet16(track.m_data, &xmm_7f7fffee7f7fffee7f7fffee7f7fffee, (numBytes + 15) >> 4);
      }
    }
  }
}
}   // namespace ns_hkbGeneratorOutputUtils_zeroTracks

// @f4 0x14188a960  Havok/behavior/behavior/generator/hkbGeneratorOutputUtils.cpp:547
namespace ns_hkbGeneratorOutputUtils_overlayPaletteTrack {
extern int hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(int);
extern float real_3f800000;

struct hkLifoAllocator;

extern "C" void* hkLifoAllocator_allocateFromNewSlab(hkLifoAllocator*, int);
extern "C" void hkLifoAllocator_slowBlockFree(hkLifoAllocator*, void*, int);

struct hkLifoAllocator
{
    uint8_t pad00[0x10];
    int m_slabSize;
    uint8_t pad14[4];
    char* m_cur;
    char* m_end;
    void* m_firstNonLifoEnd;
};

struct hkbGeneratorOutput
{
    struct TrackHeader
    {
        short m00;
    };

    struct ConstTrack
    {
        TrackHeader* m_header;
        float* m_data;
    };

    struct Track : ConstTrack
    {
    };
};

extern "C" void hkbGeneratorOutputUtils_blendInPaletteTrack(const hkbGeneratorOutput::ConstTrack&, float, hkbGeneratorOutput::Track, float*, bool);

class hkbGeneratorOutputUtils
{
public:
    static void overlayPaletteTrack(const hkbGeneratorOutput::ConstTrack& trackIn, hkbGeneratorOutput::Track& trackInOut);
};

// src: PC_PDB_2019 0x14188a960
void hkbGeneratorOutputUtils::overlayPaletteTrack(const hkbGeneratorOutput::ConstTrack& trackIn, hkbGeneratorOutput::Track& trackInOut)
{
    hkbGeneratorOutput::TrackHeader* header = trackIn.m_header;
    int capacity = header->m00;
    hkLifoAllocator* allocator = (hkLifoAllocator*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    int rounded = (capacity * 4 + 0x7f) & 0xffffff80;
    char* block = allocator->m_cur;
    char* end = block + rounded;
    if (rounded > allocator->m_slabSize || end > allocator->m_end)
        block = (char*)hkLifoAllocator_allocateFromNewSlab(allocator, rounded);
    else
        allocator->m_cur = end;

    hkbGeneratorOutputUtils_blendInPaletteTrack(trackIn, real_3f800000, trackInOut, (float*)block, true);

    allocator = (hkLifoAllocator*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    int aligned = (rounded + 0xf) & 0xfffffff0;
    if (rounded > allocator->m_slabSize || block + aligned != allocator->m_cur || allocator->m_firstNonLifoEnd == block)
        hkLifoAllocator_slowBlockFree(allocator, block, aligned);
    else
        allocator->m_cur = block;
}
}   // namespace ns_hkbGeneratorOutputUtils_overlayPaletteTrack

// @f4 0x14188aa40  Havok/behavior/behavior/generator/hkbGeneratorOutputUtils.cpp:556
namespace ns_hkbGeneratorOutputUtils_overlaySparseTrack {
extern "C" {
extern uint32_t hkMemoryRouter_s_memoryRouter;
}

class hkbGeneratorOutput {
public:
    struct TrackHeader {
        hkInt16 m_capacity;
    };

    class ConstTrack {
    public:
        TrackHeader* m_header;
        float* m_data;
    };

    class Track : public ConstTrack {
    };
};

class hkbGeneratorOutputUtils {
public:
    static void overlaySparseTrack(
        const hkbGeneratorOutput::ConstTrack& trackIn,
        hkbGeneratorOutput::Track& trackInOut);

private:
    static void blendInSparseTrack(
        const hkbGeneratorOutput::ConstTrack& trackIn,
        float weight,
        hkbGeneratorOutput::Track trackInOut,
        float* weightsOut,
        bool overlay);
};

// src: PC_PDB_2019 0x14188aa40
void hkbGeneratorOutputUtils::overlaySparseTrack(
    const hkbGeneratorOutput::ConstTrack& trackIn,
    hkbGeneratorOutput::Track& trackInOut)
{
    int numData = trackIn.m_header->m_capacity;
    float* tempWeights = static_cast<float*>(
        static_cast<hkMemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter))->stack().fastBlockAlloc(
            (numData * static_cast<int>(sizeof(float)) + 127) & ~127));
    blendInSparseTrack(trackIn, 1.0f, trackInOut, tempWeights, true);
    static_cast<hkMemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter))->stack().fastBlockFree(
        tempWeights,
        (numData * static_cast<int>(sizeof(float)) + 127) & ~127);
}
}   // namespace ns_hkbGeneratorOutputUtils_overlaySparseTrack

// @f4 0x14188ace0  Havok/behavior/behavior/generator/hkbGeneratorOutputUtils.cpp:594
namespace ns_hkbGeneratorOutputUtils_scaleTracksOnFraction {
// Track headers follow the aligned master header in the same allocation.
class hkbGeneratorOutput
{
public:
    struct MasterHeader
    {
        int m_numBytes;
        int m_numTracks;
    };

    struct TrackHeader
    {
        short m_capacity;
        short m_numData;
        short m_dataOffset;
        short m_elementSize;
        float m_onFraction;
        unsigned char m_flags;
        unsigned char m_type;
    };

    struct Tracks
    {
        __declspec(align(16)) MasterHeader m_masterHeader;

        TrackHeader* headers() { return reinterpret_cast<TrackHeader*>(this + 1); }
    };

    struct Track
    {
        TrackHeader* m_header;
        void* m_data;
    };

    Track getTrack(int trackId)
    {
        TrackHeader* header = &m_tracks->headers()[trackId];
        Track track = {header, m_tracks + header->m_dataOffset};
        return track;
    }

    Tracks* m_tracks;
    bool m_ownsTracks;
};

static_assert(sizeof(hkbGeneratorOutput) == 0x10, "Generator output size");
static_assert(sizeof(hkbGeneratorOutput::TrackHeader) == 0x10, "Generator track header size");
static_assert(sizeof(hkbGeneratorOutput::Tracks) == 0x10, "First track header offset");

class hkbGeneratorOutputUtils
{
public:
    static void scaleTracksOnFraction(float fraction, hkbGeneratorOutput& output);
};

// src: PC_PDB_2019 0x14188ace0
void hkbGeneratorOutputUtils::scaleTracksOnFraction(float scalar, hkbGeneratorOutput& output)
{
    const int firstTrackAfterPose = 3;
    const int lastUnscaledTrack = 4;
    for (int track = firstTrackAfterPose; track < output.m_tracks->m_masterHeader.m_numTracks; ++track)
    {
        if (track < firstTrackAfterPose || track > lastUnscaledTrack)
            output.getTrack(track).m_header->m_onFraction *= scalar;
    }
}
}   // namespace ns_hkbGeneratorOutputUtils_scaleTracksOnFraction

// @f4 0x14188b200  Havok/behavior/behavior/generator/hkbGeneratorOutputUtils.cpp:706
void hkbGeneratorOutputUtils_copyTrackData(void*, void*, unsigned char);

void hkbGeneratorOutputUtils_copyGeneratorOutput(void* apArg1, void* apArg2)
{
    hkbGeneratorOutputUtils_copyTrackData(apArg1, apArg2, 1);
}

// @f4 0x14188b380  Havok/behavior/behavior/generator/hkbGeneratorOutputUtils.cpp:914
namespace ns_hkbGeneratorOutputUtils_initTrackInfos {
// src: PC_PDB_2019 0x14188b380 hkbGeneratorOutputUtils::initTrackInfos
struct hkBitField {
    unsigned int* m_storage_m_words_m_data;
    int m_storage_m_words_m_size;
    int m_storage_m_words_m_capacityAndFlags;
    int m_storage_m_numBits;
};

#pragma pack(push, 1)
struct TrackInfo {
    short m_capacity;
    short m_elementSizeBytes;
    signed char m_flags;
    signed char m_type;
};
#pragma pack(pop)

namespace hkString { void memCpy(void* dst, const void* value, int numBytes); }
extern char hkbGeneratorOutputUtils_m_defaultTrackInfos[];   // src: reasoned

void hkbGeneratorOutputUtils_initTrackInfos(int numBones, int numRagdollBones, int numAttributes, int numHands, int numFloatSlots, int numTracks, TrackInfo* trackInfos, const hkBitField& enabledTracks)
{
    hkString::memCpy(trackInfos, hkbGeneratorOutputUtils_m_defaultTrackInfos, numTracks * 6);
    if (numTracks > 2) trackInfos[2].m_capacity = (short)numBones;
    if (numTracks > 5) trackInfos[5].m_capacity = (short)numFloatSlots;
    if (numTracks > 13) trackInfos[13].m_capacity = (short)numRagdollBones;
    if (numTracks > 15) trackInfos[15].m_capacity = (short)numRagdollBones;
    if (numTracks > 17) trackInfos[17].m_capacity = (short)numRagdollBones;
    if (numTracks > 18) trackInfos[18].m_capacity = (short)numRagdollBones;
    if (numTracks > 6) trackInfos[6].m_capacity = (short)numAttributes;
    if (numTracks > 3) trackInfos[3].m_capacity = (short)(numBones * 2);
    if (numTracks > 4) trackInfos[4].m_capacity = (short)numBones;
    if (enabledTracks.m_storage_m_numBits != 0) {
        for (int i = 0; i < numTracks; ++i) {
            if (!((enabledTracks.m_storage_m_words_m_data[(long long)i >> 5] >> (i & 0x1f)) & 1)) {
                trackInfos[i].m_flags |= 0x10;
                trackInfos[i].m_capacity = 0;
            }
        }
    }
}
}   // namespace ns_hkbGeneratorOutputUtils_initTrackInfos

// @f4 0x14188b4a0  Havok/behavior/behavior/generator/hkbGeneratorOutputUtils.cpp:979
namespace ns_hkbGeneratorOutputUtils_computeTrackBufferSizeBytes {
// hkbGeneratorOutputUtils::computeTrackBufferSizeBytes
// src: PC_PDB_2019 0x14188b4a0

class hkbGeneratorOutputUtils {
public:
    struct TrackInfo {
        hkInt16 m_capacity;          // 00
        hkInt16 m_elementSizeBytes;  // 02
        hkUint8 m_flags;             // 04
        hkUint8 m_type;              // 05
    };

    static int getSizeOfBoneWeightsBuffer(int numBones);
    static int getSizeOfPartitionInfoBuffer();
    static int computeTrackBufferSizeBytes(int numTracks, TrackInfo* trackInfo);
};

int hkbGeneratorOutputUtils::computeTrackBufferSizeBytes(int numTracks, TrackInfo* trackInfos)
{
    int sizeBytes = 0;
    for (int i = 0; i < numTracks; ++i) {
        const TrackInfo& info = trackInfos[i];
        sizeBytes += (info.m_elementSizeBytes * info.m_capacity + 15) & ~15;
        if (info.m_flags & 0xC) {
            sizeBytes += (info.m_capacity + 15) & ~15;
        }
    }
    if (numTracks > 2) {
        sizeBytes += getSizeOfBoneWeightsBuffer(trackInfos[2].m_capacity) + getSizeOfPartitionInfoBuffer();
    }
    return int(16 + numTracks * sizeof(hkUint64[2]) + sizeBytes);
}
}   // namespace ns_hkbGeneratorOutputUtils_computeTrackBufferSizeBytes

// @f4 0x14188b530  Havok/behavior/behavior/generator/hkbGeneratorOutputUtils.cpp:1007
namespace ns_hkbGeneratorOutputUtils_adjustTrackBufferSizeBytes {
int hkbGeneratorOutputUtils_getSizeOfBoneWeightsBuffer(int numBones);

namespace hkbGeneratorOutputUtils
{
	// src: PC_PDB_2019 0x14188b530
	int adjustTrackBufferSizeBytes(int trackBufferSizeBytesIn, int numBonesIn, int numBonesOut)
	{
		int delta = numBonesIn - numBonesOut;
		int result = trackBufferSizeBytesIn;
		if (delta != 0)
		{
			result -= (delta * 48 + 15) & ~15;
			result -= hkbGeneratorOutputUtils_getSizeOfBoneWeightsBuffer(numBonesIn);
			result += hkbGeneratorOutputUtils_getSizeOfBoneWeightsBuffer(numBonesOut);
		}
		return result;
	}
}
}   // namespace ns_hkbGeneratorOutputUtils_adjustTrackBufferSizeBytes

// @f4 0x14188b5a0  Havok/behavior/behavior/generator/hkbGeneratorOutputUtils.cpp:1027
namespace ns_hkbGeneratorOutputUtils_initTracks {
class hkbGeneratorOutput
{
public:
    struct TrackHeader
    {
        hkInt16 m_capacity;
        hkInt16 m_numData;
        hkInt16 m_dataOffset;
        hkInt16 m_elementSizeBytes;
        hkReal m_onFraction;
        hkInt8 m_flags;
        hkInt8 m_type;
    };

    struct Tracks
    {
        hkInt32 m_numBytes;
        hkInt32 m_numTracks;
        hkInt8 m_unused[8];
        TrackHeader m_trackHeaders[1u];
    };
};

class hkbGeneratorOutputUtils
{
public:
    struct TrackInfo
    {
        hkInt16 m_capacity;
        hkInt16 m_elementSizeBytes;
        hkInt8 m_flags;
        hkInt8 m_type;
    };

    static void initOffsets(hkbGeneratorOutput::Tracks* tracks) throw();
    static void initTracks(uint32_t numBytes, int32_t numTracks, const TrackInfo* trackInfos, hkbGeneratorOutput::Tracks* __restrict tracks) throw();
};

// src: PC_PDB_2019 0x14188b5a0
void hkbGeneratorOutputUtils::initTracks(uint32_t numBytes, int32_t numTracks, const TrackInfo* trackInfos, hkbGeneratorOutput::Tracks* tracks)
{
    (&tracks->m_numBytes)[0] = numBytes;
    tracks->m_numTracks = numTracks;

    for (int32_t i = 0; i < numTracks; i += 1u)
    {
        hkbGeneratorOutput::TrackHeader& header = *((&tracks->m_trackHeaders)[0] + i);
        const TrackInfo& info = *(trackInfos + i);
        (&header.m_capacity)[0] = (&info.m_capacity)[0];
        (&header.m_elementSizeBytes)[0] = (&info.m_elementSizeBytes)[0];
        (&header.m_flags)[0] = (&info.m_flags)[0];
        (&header.m_type)[0] = (&info.m_type)[0];
        (&header.m_onFraction)[0] = 0.0f;
        if (12 & header.m_flags) {
            (&header.m_numData)[0] = 0;
        } else {
            header.m_numData = (&header.m_capacity)[0];
        }
    }

    initOffsets(tracks);
}
}   // namespace ns_hkbGeneratorOutputUtils_initTracks

// @f4 0x14188b750  Havok/behavior/behavior/generator/hkbGeneratorOutputUtils.cpp:1057
#pragma push_macro("HK_NEXT_MULTIPLE_OF")
namespace ns_hkbGeneratorOutputUtils_initOffsets {
// src: PC_PDB_2019 0x14188b750
class hkbGeneratorOutput
{
public:
    enum StandardTracks { TRACK_WORLD_FROM_MODEL, TRACK_EXTRACTED_MOTION, TRACK_POSE };
    struct TrackHeader
    {
        short m_capacity;
        short m_numData;
        short m_dataOffset;
        short m_elementSizeBytes;
        float m_onFraction;
        unsigned char m_flags;
        unsigned char m_type;
        char pad0e[2];
    };
    struct TracksHeader
    {
        int m_capacity;
        int m_numTracks;
        char pad08[8];
    };
    struct Tracks
    {
        TracksHeader m_masterHeader;
        TrackHeader m_trackHeaders[1];
    };
};

#define HK_NEXT_MULTIPLE_OF(ALIGNMENT, VALUE) (((VALUE) + ((ALIGNMENT) - 1)) & (~((ALIGNMENT) - 1)))

class hkbGeneratorOutputUtils
{
public:
    static int getSizeOfBoneWeightsBuffer(int numBones);
    static int getSizeOfPartitionInfoBuffer();
    static void initOffsets(hkbGeneratorOutput::Tracks* tracks);
};

void hkbGeneratorOutputUtils::initOffsets(hkbGeneratorOutput::Tracks* tracks)
{
    int numTracks = tracks->m_masterHeader.m_numTracks;
    int offset = (numTracks + 1) * 16;
    for (__int64 i = 0; i < numTracks; i++)
    {
        hkbGeneratorOutput::TrackHeader& header = tracks->m_trackHeaders[i];
        header.m_dataOffset = (short)offset;
        offset += HK_NEXT_MULTIPLE_OF(16, header.m_capacity * header.m_elementSizeBytes);
        if (header.m_flags & 0xc)
            offset += HK_NEXT_MULTIPLE_OF(16, header.m_capacity);
        if (i == hkbGeneratorOutput::TRACK_POSE)
        {
            offset += getSizeOfPartitionInfoBuffer() + getSizeOfBoneWeightsBuffer(tracks->m_trackHeaders[hkbGeneratorOutput::TRACK_POSE].m_capacity);
        }
    }
}
}   // namespace ns_hkbGeneratorOutputUtils_initOffsets
#pragma pop_macro("HK_NEXT_MULTIPLE_OF")

// @f4 0x14188bcf0  Havok/behavior/behavior/generator/hkbGeneratorOutputUtils.cpp:1260
#pragma push_macro("g_vectorfConstants")
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
namespace ns_hkbGeneratorOutputUtils_blendPose {
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatHalf hkMath_hkSse_floatHalf
#define g_vectorfConstants g_vectorfConstants_2

class hkaBone;
class hkaSkeleton : public hkReferencedObject {
public:
    struct Partition {
        hkStringPtr m_name;
        short m_startBoneIndex, m_numBones;
    };
    struct LocalFrameOnBone;
    hkStringPtr m_name;
    hkArray<short> m_parentIndices;
    hkArray<hkaBone> m_bones;
    hkArray<hkQsTransformf> m_referencePose;
    hkArray<float> m_referenceFloats;
    hkArray<hkStringPtr> m_floatSlots;
    hkArray<LocalFrameOnBone> m_localFrames;
    hkArray<Partition> m_partitions;
};
class hkbGeneratorPartitionInfo {
public:
    unsigned m_boneMask[8], m_partitionMask[1];
    short m_numBones, m_numMaxPartitions;
    hkBool32 hasPartition(short p) const {
        const int i = p;
        return ((m_partitionMask[i >> 5] >> (i & 31)) & 1) != 0;
    }
};
class hkbGeneratorOutputUtils {
public:
    static void blendPose(const hkaSkeleton*, const hkQsTransformf*, const float*,
        const hkbGeneratorPartitionInfo&, int, float, hkQsTransformf*, float*, const hkbGeneratorPartitionInfo&);
};

static __forceinline void accumulate(hkQsTransformf& pose, const hkQsTransformf& child, float t, float& boneWeight) {
    boneWeight += t;
    hkSimdFloat32 s;
    s.m_real = _mm_set1_ps(t);
    pose.m_translation.addMul(s, child.m_translation);
    pose.m_scale.addMul(s, child.m_scale);
    const hkVector4fComparison lessZero = child.m_rotation.m_vec.dot<4>(pose.m_rotation.m_vec).lessZero();
    hkVector4f signedChild;
    signedChild.setFlipSign(child.m_rotation.m_vec, lessZero);
    pose.m_rotation.m_vec.addMul(s, signedChild);
}

// src: PC_PDB_2019 0x14188bcf0
void hkbGeneratorOutputUtils::blendPose(const hkaSkeleton *skeleton, const hkQsTransformf *childPose,
    const float *childBoneWeights, const hkbGeneratorPartitionInfo& childPartitionInfo,
    int childNumPoseLocal, float weight, hkQsTransformf *poseOut, float *boneWeights,
    const hkbGeneratorPartitionInfo& partitionInfoOut)
{
    if (childPartitionInfo.m_numMaxPartitions > 0) {
        int outputStart = 0, childStart = 0;
        const int outputBones = partitionInfoOut.m_numBones;
        for (short p = 0; p < partitionInfoOut.m_numMaxPartitions; ++p) {
            if (partitionInfoOut.m_numMaxPartitions > 0 && !partitionInfoOut.hasPartition(p))
                continue;
            const hkaSkeleton::Partition& partition = skeleton->m_partitions[p];
            if (childPartitionInfo.m_numMaxPartitions <= 0 || childPartitionInfo.hasPartition(p)) {
                for (int bone = 0; bone < partition.m_numBones; ++bone) {
                    const int out = outputStart + bone, child = childStart + bone;
                    accumulate(poseOut[out], childPose[child], weight * childBoneWeights[child], boneWeights[out]);
                    if (out >= outputBones)
                        return;
                }
                childStart += partition.m_numBones;
            }
            outputStart += partition.m_numBones;
        }
    } else {
        for (int i = 0; i < childNumPoseLocal; ++i)
            accumulate(poseOut[i], childPose[i], weight * childBoneWeights[i], boneWeights[i]);
    }
}
}   // namespace ns_hkbGeneratorOutputUtils_blendPose
#pragma pop_macro("g_vectorfConstants")
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")

// @f4 0x14188bfe0  Havok/behavior/behavior/generator/hkbGeneratorOutputUtils.cpp:1320
#pragma push_macro("g_vectorfConstants")
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
namespace ns_hkbGeneratorOutputUtils_blendAdditivePose {
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatHalf hkMath_hkSse_floatHalf
#define g_vectorfConstants g_vectorfConstants_2

class hkaBone;
class hkaSkeleton : public hkReferencedObject {
public:
    struct Partition {
        hkStringPtr m_name;
        short m_startBoneIndex, m_numBones;
    };
    struct LocalFrameOnBone;
    hkStringPtr m_name;
    hkArray<short> m_parentIndices;
    hkArray<hkaBone> m_bones;
    hkArray<hkQsTransformf> m_referencePose;
    hkArray<float> m_referenceFloats;
    hkArray<hkStringPtr> m_floatSlots;
    hkArray<LocalFrameOnBone> m_localFrames;
    hkArray<Partition> m_partitions;
};
class hkbGeneratorPartitionInfo {
public:
    unsigned m_boneMask[8], m_partitionMask[1];
    short m_numBones, m_numMaxPartitions;
    hkBool32 hasPartition(short p) const {
        const int i = p;
        return ((m_partitionMask[i >> 5] >> (i & 31)) & 1) != 0;
    }
};
class hkbGeneratorOutputUtils {
public:
    static void blendAdditivePose(const hkaSkeleton*, const hkQsTransformf*, const float*,
        const hkbGeneratorPartitionInfo&, int, float, signed char, hkQsTransformf*, const hkbGeneratorPartitionInfo&);
};
extern void hkaAdditiveAnimationUtility_applyAdditiveTransform(const hkQsTransformf& poseTransform, const hkQsTransformf& additiveTransform,
                          int blendHint, hkQsTransformf& resultOut);

// src: PC_PDB_2019 0x14188bfe0
void hkbGeneratorOutputUtils::blendAdditivePose(const hkaSkeleton *skeleton, const hkQsTransformf *childPose,
    const float *childBoneWeights, const hkbGeneratorPartitionInfo& childPartitionInfo,
    int childNumPoseLocal, float weight, signed char additiveFlag, hkQsTransformf *poseOut,
    const hkbGeneratorPartitionInfo& partitionInfoOut)
{
    const int hint = (additiveFlag & 1) ? 2 : 1;
    if (childPartitionInfo.m_numMaxPartitions > 0) {
        int outputStart = 0, childStart = 0;
        const int outputBones = partitionInfoOut.m_numBones;
        for (short p = 0; p < partitionInfoOut.m_numMaxPartitions; ++p) {
            if (partitionInfoOut.m_numMaxPartitions > 0 && !partitionInfoOut.hasPartition(p))
                continue;
            const hkaSkeleton::Partition& partition = skeleton->m_partitions[p];
            if (childPartitionInfo.m_numMaxPartitions <= 0 || childPartitionInfo.hasPartition(p)) {
                for (int bone = 0; bone < partition.m_numBones; ++bone) {
                    const int out = outputStart + bone, child = childStart + bone;
                    hkQsTransformf additiveResult;
                    hkaAdditiveAnimationUtility_applyAdditiveTransform(poseOut[out], childPose[child], hint, additiveResult);
                    hkSimdFloat32 t;
                    t.m_real = _mm_set1_ps(weight * childBoneWeights[child]);
                    hkQsTransformf& pose = poseOut[out];
                    const hkVector4f rotation = additiveResult.m_rotation.m_vec;
                    pose.m_scale.setInterpolate(pose.m_scale, additiveResult.m_scale, t);
                    pose.m_translation.setInterpolate(pose.m_translation, additiveResult.m_translation, t);
                    const hkSimdFloat32 oneMinusT = hkSimdFloat32::getConstant<HK_QUADREAL_1>() - t;
                    const hkVector4fComparison lessZero = rotation.dot<4>(pose.m_rotation.m_vec).lessZero();
                    hkSimdFloat32 signedT;
                    signedT.setFlipSign(t, lessZero);
                    hkQuaternionf rot;
                    rot.m_vec.setMul(signedT, rotation);
                    rot.m_vec.addMul(oneMinusT, pose.m_rotation.m_vec);
                    rot.normalize();
                    pose.m_rotation = rot;
                    if (out >= outputBones)
                        return;
                }
                childStart += partition.m_numBones;
            }
            outputStart += partition.m_numBones;
        }
    } else {
        for (int i = 0; i < childNumPoseLocal; ++i) {
            hkQsTransformf additiveResult;
            hkaAdditiveAnimationUtility_applyAdditiveTransform(poseOut[i], childPose[i], hint, additiveResult);
            hkSimdFloat32 t;
            t.m_real = _mm_set1_ps(weight * childBoneWeights[i]);
            poseOut[i].setInterpolate4(poseOut[i], additiveResult, t);
        }
    }
}
}   // namespace ns_hkbGeneratorOutputUtils_blendAdditivePose
#pragma pop_macro("g_vectorfConstants")
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")

// @f4 0x14188c3f0  Havok/behavior/behavior/generator/hkbGeneratorOutputUtils.cpp:1385
namespace ns_hkbGeneratorOutputUtils_subtractPose {
class hkaBone;
class hkaSkeleton : public hkReferencedObject {
public:
    struct Partition {
        hkStringPtr m_name;
        short m_startBoneIndex, m_numBones;
    };
    struct LocalFrameOnBone;
    hkStringPtr m_name;
    hkArray<short> m_parentIndices;
    hkArray<hkaBone> m_bones;
    hkArray<hkQsTransformf> m_referencePose;
    hkArray<float> m_referenceFloats;
    hkArray<hkStringPtr> m_floatSlots;
    hkArray<LocalFrameOnBone> m_localFrames;
    hkArray<Partition> m_partitions;
};
template <class Words>
struct hkBitFieldStorage {
    Words m_words;
    int m_numBits;
    hkBitFieldStorage(unsigned* data, int count)
        : m_words(data, (count + 31) / 32, (count + 31) / 32), m_numBits(count) {}
};

template <class Storage>
class hkBitFieldBase {
    Storage m_storage;
public:
    hkBitFieldBase(unsigned* data, int count) : m_storage(data, count) {}
    unsigned get(int bit) const { return (m_storage.m_words[bit >> 5] >> (bit & 31)) & 1; }
};

class hkBitField : public hkBitFieldBase<hkBitFieldStorage<hkArray<unsigned, hkContainerHeapAllocator> > > {
public:
    hkBitField(unsigned* data, int count) : hkBitFieldBase(data, count) {}
};

class hkbGeneratorPartitionInfo {
public:
    unsigned m_boneMask[8], m_partitionMask[1];
    short m_numBones, m_numMaxPartitions;
    bool hasPartitions() const { return m_numMaxPartitions > 0; }
    bool hasPartitionIndex(short index) const {
        const hkBitField bits(const_cast<unsigned*>(m_partitionMask), 32);
        return !hasPartitions() || bits.get(index);
    }
};
class hkaAdditiveAnimationUtility {
public:
    static void computeDefaultAdditiveTransform(const hkQsTransformf& origTransform, const hkQsTransformf& baseTransform,
                          hkQsTransformf& resultOut);
};

class hkbGeneratorOutputUtils {
public:
    static void subtractPose(const hkaSkeleton* skeleton, const hkQsTransformf* childPose,
                             const float* childBoneWeights, const hkbGeneratorPartitionInfo& childPartitionInfo,
                             int childNumPoseLocal, float weight, hkQsTransformf* poseOut,
                             const hkbGeneratorPartitionInfo& partitionInfoOut);
};

// src: PC_PDB_2019 0x14188c3f0
void hkbGeneratorOutputUtils::subtractPose(const hkaSkeleton* skeleton, const hkQsTransformf* childPose,
                                           const float* childBoneWeights,
                                           const hkbGeneratorPartitionInfo& childPartitionInfo,
                                           int childNumPoseLocal, float weight, hkQsTransformf* poseOut,
                                           const hkbGeneratorPartitionInfo& partitionInfoOut) {
    if (childPartitionInfo.hasPartitions()) {
        int outputStart = 0, childStart = 0;
        const int boneLimit = partitionInfoOut.m_numBones;
        for (short p = 0; p < partitionInfoOut.m_numMaxPartitions; ++p) {
            if (!partitionInfoOut.hasPartitionIndex(p))
                continue;
            const hkaSkeleton::Partition& partition = skeleton->m_partitions[p];
            if (childPartitionInfo.hasPartitionIndex(p)) {
                for (int b = 0; b < partition.m_numBones; ++b) {
                    const int child = childStart + b, output = outputStart + b;
                    const hkSimdFloat32 t =
                        hkSimdFloat32::convert(_mm_set1_ps(weight * childBoneWeights[child]));
                    hkQsTransformf temp;
                    temp.setInterpolate4(poseOut[output], childPose[child], t);
                    hkaAdditiveAnimationUtility::computeDefaultAdditiveTransform(poseOut[output], temp, poseOut[output]);
                    if (output >= boneLimit)
                        return;
                }
                childStart += partition.m_numBones;
            }
            outputStart += partition.m_numBones;
        }
    } else {
        for (int output = 0, b = 0; b < childNumPoseLocal; ++b, ++output) {
            const hkSimdFloat32 t = hkSimdFloat32::convert(_mm_set1_ps(weight * childBoneWeights[b]));
            hkQsTransformf temp;
            temp.setInterpolate4(poseOut[output], childPose[b], t);
            hkaAdditiveAnimationUtility::computeDefaultAdditiveTransform(poseOut[output], temp, poseOut[output]);
        }
    }
}
}   // namespace ns_hkbGeneratorOutputUtils_subtractPose

// @f4 0x14188cfa0  Havok/behavior/behavior/generator/hkbGeneratorOutputUtils.cpp:1574
namespace ns_hkbGeneratorOutputUtils_computeNumSparseTrackWeights {
// The pose and property tracks a behavior generator writes (layout from the 2019 PC symbols and the Havok SDK).
class hkbGeneratorOutput
{
public:
    // Per-track flags: bit 2 and bit 3 mark the sparse track kinds, bit 4 a track that is not valid.
    enum TrackFlags
    {
        TRACK_FLAG_SPARSE_A = 0x4,
        TRACK_FLAG_SPARSE_B = 0x8,
        TRACK_FLAG_INVALID  = 0x10
    };

    struct TrackHeader
    {
        hkInt16 m_capacity;                         // 0x0
        hkInt16 m_numData;                          // 0x2
        hkInt16 m_dataOffset;                       // 0x4
        hkInt16 m_elementSizeBytes;                 // 0x6
        hkReal  m_onFraction;                       // 0x8
        hkFlags<TrackFlags, hkInt8> m_flags;        // 0xC
        hkInt8  m_type;                             // 0xD
    };

    struct TrackMasterHeader
    {
        hkInt32 m_numBytes;                         // 0x0
        hkInt32 m_numTracks;                        // 0x4
        hkInt8  m_unused[8];                        // 0x8
    };

    struct Tracks
    {
        TrackMasterHeader m_masterHeader;           // 0x00
        TrackHeader       m_trackHeaders[1];        // 0x10
    };

    // A read-only view of one track: its header and its data (the SDK hands tracks out this way). Building it is
    // what makes the compiler read the flags again after isValid.
    class ConstTrack
    {
    public:
        ConstTrack(const TrackHeader* header, const hkReal* data) : m_header(header), m_data(data) {}

        __forceinline bool hasSparseFlagA() const { return m_header->m_flags.anyIsSet(TRACK_FLAG_SPARSE_A) != 0; }
        __forceinline bool hasSparseFlagB() const { return m_header->m_flags.anyIsSet(TRACK_FLAG_SPARSE_B) != 0; }
        __forceinline int getCapacity() const { return m_header->m_capacity; }

        const TrackHeader* m_header;
        const hkReal* m_data;
    };

    __forceinline ConstTrack getTrack(int trackIndex) const
    {
        const TrackHeader* header = &m_tracks->m_trackHeaders[trackIndex];
        const hkReal* data = reinterpret_cast<const hkReal*>(hkAddByteOffsetConst(m_tracks, header->m_dataOffset));
        return ConstTrack(header, data);
    }

    __forceinline bool isValid(int trackIndex) const
    {
        return m_tracks->m_masterHeader.m_numTracks > trackIndex
            && m_tracks->m_trackHeaders[trackIndex].m_flags.noneIsSet(TRACK_FLAG_INVALID);
    }

    Tracks* m_tracks;                               // 0x0
    bool    m_deleteTracks;                         // 0x8
};

class hkbGeneratorOutputUtils
{
public:
    static int computeNumSparseTrackWeights(const hkbGeneratorOutput& output);
};

// src: PC_PDB_2019 0x14188cfa0
int hkbGeneratorOutputUtils::computeNumSparseTrackWeights(const hkbGeneratorOutput& output)
{
    int numWeights = 0;
    const int numTracks = output.m_tracks->m_masterHeader.m_numTracks;
    for (int i = 0; i < numTracks; i++)
    {
        if (output.isValid(i))
        {
            hkbGeneratorOutput::ConstTrack track = output.getTrack(i);
            if (track.hasSparseFlagA() || track.hasSparseFlagB())
                numWeights += track.getCapacity();
        }
    }
    return numWeights;
}
}   // namespace ns_hkbGeneratorOutputUtils_computeNumSparseTrackWeights

// @f4 0x14188d020  Havok/behavior/behavior/generator/hkbGeneratorOutputUtils.cpp:1595
uint64_t hkbGeneratorOutputUtils_getSizeOfBoneWeightsBuffer(uint32_t count)
{
    uint64_t n = (uint64_t)(uint32_t)(count + 1);
    return (n * 4 + 0xf) & 0xfffffffffffffff0ull;
}

// @f4 0x14188d040  Havok/behavior/behavior/generator/hkbGeneratorOutputUtils.cpp:1601
int hkbGeneratorOutputUtils_getSizeOfPartitionInfoBuffer()
{
    return 0x30;
}

// @f4 0x14188d050  Havok/behavior/behavior/generator/hkbGeneratorOutputUtils.cpp:1680
namespace ns_hkbGeneratorOutputUtils_isBoneWithinRange {
class hkaBone;

// src: PC_PDB_2019 0x14188d050
class hkaSkeleton : public hkReferencedObject
{
public:
    struct LocalFrameOnBone
    {
        hkRefPtr<hkLocalFrame> m_localFrame;
        short m_boneIndex;
    };

    struct Partition
    {
        const char* m_name;
        short m_startBoneIndex;
        short m_numBones;
    };

    const char* m_name;
    hkArray<short> m_parentIndices;
    hkArray<hkaBone> m_bones;
    hkArray<hkQsTransformf> m_referencePose;
    hkArray<float> m_referenceFloats;
    hkArray<hkStringPtr> m_floatSlots;
    hkArray<LocalFrameOnBone> m_localFrames;
    hkArray<Partition> m_partitions;
};

// src: PC_PDB_2019 0x14188d050
class hkbGeneratorOutput
{
public:
    enum TrackID
    {
        TRACK_POSE = 2 // src: reasoned name for the local pose track
    };

    enum TrackFlags
    {
        TRACK_FLAG_NO_PARTITION_INFO = 0x10 // src: reasoned name for the partition lookup exclusion
    };

    enum TrackTypes {};

    struct __declspec(align(16)) TrackHeader
    {
        short m_capacity;
        short m_numData;
        short m_dataOffset;
        short m_elementSizeBytes;
        float m_onFraction;
        hkFlags<TrackFlags, signed char> m_flags;
        hkEnum<TrackTypes, signed char> m_type;
    };

    struct __declspec(align(16)) TrackMasterHeader
    {
        int m_numBytes;
        int m_numTracks;
    };

    struct Tracks
    {
        TrackMasterHeader m_masterHeader;
        TrackHeader m_trackHeaders[1];
    };

    // src: reasoned layout for read-only access to a packed track
    class ConstTrack
    {
    public:
        const char* m_data;
        const TrackHeader* m_header;
    };

    // src: reasoned name for looking up a packed track by ID
    ConstTrack getTrack(TrackID trackId) const
    {
        const TrackHeader& header = m_tracks->m_trackHeaders[trackId];
        ConstTrack track = {reinterpret_cast<const char*>(m_tracks) + header.m_dataOffset, &header};
        return track;
    }

    // src: reasoned name for the usable local pose count
    int getNumPoseLocal() const
    {
        if (m_tracks->m_masterHeader.m_numTracks <= TRACK_POSE)
            return 0;

        const TrackHeader& poseTrack = m_tracks->m_trackHeaders[TRACK_POSE];
        if (poseTrack.m_flags.anyIsSet(TRACK_FLAG_NO_PARTITION_INFO))
            return 0;
        return poseTrack.m_numData;
    }

    // src: reasoned name for the partition data following the pose and weights
    const hkbGeneratorPartitionInfo& getPartitionInfo(int numPoseLocal) const
    {
        const ConstTrack poseTrack = getTrack(TRACK_POSE);
        const int weightsPerBlock = 16 / sizeof(float);
        const int weightCount = numPoseLocal + 1;
        const hkLong alignedWeightCount = static_cast<hkLong>(weightCount + weightsPerBlock - 1) &
                                          ~hkLong(weightsPerBlock - 1);
        const hkLong poseFloatCount = static_cast<hkLong>(poseTrack.m_header->m_numData) *
                                      static_cast<hkLong>(sizeof(hkQsTransformf) / sizeof(float));
        // Q14: Compute the byte offset separately from the payload address.
        const hkUlong partitionAddress = reinterpret_cast<hkUlong>(poseTrack.m_data) +
                                         (alignedWeightCount + poseFloatCount) * sizeof(float);
        return *reinterpret_cast<const hkbGeneratorPartitionInfo*>(partitionAddress);
    }

    Tracks* m_tracks;
    bool m_deleteTracks;
};

class hkbGeneratorOutputUtils
{
public:
    static bool hasBoneIndex(const hkbGeneratorPartitionInfo& partitionInfo, int numPoseLocal, short boneIdx); // src: PC_PDB_2019 0x14188d170
    static bool isBoneWithinRange(const hkbGeneratorOutput& output, const hkaSkeleton& skeleton,
                                  short leafwardBoneIdx, short rootwardBoneIdx);
};

// src: PC_PDB_2019 0x14188d050
bool hkbGeneratorOutputUtils::isBoneWithinRange(const hkbGeneratorOutput& output, const hkaSkeleton& skeleton,
                                                short leafwardBoneIdx, short rootwardBoneIdx)
{
    int numPoseLocal;
    if (leafwardBoneIdx < 0 || rootwardBoneIdx < 0 || rootwardBoneIdx > leafwardBoneIdx ||
        (numPoseLocal = output.getNumPoseLocal()) == 0)
        return false;

    const hkbGeneratorPartitionInfo& partitionInfo = output.getPartitionInfo(numPoseLocal);
    if (!hasBoneIndex(partitionInfo, numPoseLocal, leafwardBoneIdx))
        return false;

    if (leafwardBoneIdx == rootwardBoneIdx)
        return true;

    short boneIdx = skeleton.m_parentIndices[leafwardBoneIdx];
    short lastBoneIdx = -1;
    while (boneIdx >= rootwardBoneIdx)
    {
        if (!hasBoneIndex(partitionInfo, numPoseLocal, boneIdx))
            return false;

        lastBoneIdx = boneIdx;
        boneIdx = skeleton.m_parentIndices[boneIdx];
    }
    return lastBoneIdx == rootwardBoneIdx;
}
}   // namespace ns_hkbGeneratorOutputUtils_isBoneWithinRange

// @f4 0x14188d170  Havok/behavior/behavior/generator/hkbGeneratorOutputUtils.cpp:1655
namespace ns_hkbGeneratorOutputUtils_hasBoneIndex {
class hkbGeneratorPartitionInfo
{
    uint32_t bits[9];
    char pad[2];
    int16_t numPartitions;
public:
    bool hkbGeneratorOutputUtils_hasBoneIndex(int32_t numPoseLocal, int16_t boneIdx) const;
};

bool hkbGeneratorPartitionInfo::hkbGeneratorOutputUtils_hasBoneIndex(int32_t numPoseLocal, int16_t boneIdx) const
{
    if (numPartitions > 0)
    {
        const int64_t wide = boneIdx;
        const int shift = static_cast<int>(wide & 31);
        const int64_t index = wide >> 5;
        if (!((bits[index] >> shift) & 1))
            return false;
    }
    else if (boneIdx >= numPoseLocal)
    {
        return false;
    }
    return true;
}
}   // namespace ns_hkbGeneratorOutputUtils_hasBoneIndex

// @f4 0x14188e630  Havok/behavior/behavior/generator/hkbGeneratorOutputUtils.cpp:1550
namespace ns_hkbGeneratorOutputUtils_blendOutput {
class hkaSkeleton;

class hkbGeneratorOutput {
public:
  struct TrackHeader {
    short m_capacity, m_numData, m_dataOffset, m_elementSizeBytes;
    float m_onFraction;
    signed char m_flags, m_type;
  };
  struct Tracks {
    int m_numBytes, m_numTracks;
    char masterAlignment[8];
    TrackHeader m_trackHeaders[1];
  } *m_tracks;
  bool m_deleteTracks;

  bool hasTrack(int id) const {
    return m_tracks->m_numTracks > id && !(m_tracks->m_trackHeaders[id].m_flags & 16);
  }
  struct Track {
    TrackHeader* m_header;
    char* m_data;
  };
  Track getTrack(int id) const {
    TrackHeader* header = &(m_tracks->m_trackHeaders[id]);
    char* data = reinterpret_cast<char*>(m_tracks) + m_tracks->m_trackHeaders[id].m_dataOffset;
    Track t = {header, data};
    return t;
  }
  int getNumPoseLocal() const {
    if (m_tracks->m_numTracks > 2) return m_tracks->m_trackHeaders[2].m_numData;
    return 0;
  }
  int getNumBoneWeights() const {
    if (m_tracks->m_numTracks > 2) return m_tracks->m_trackHeaders[2].m_numData + 1;
    return 0;
  }
  const hkQsTransformf* getPoseLocal() const { return reinterpret_cast<const hkQsTransformf*>(getTrack(2).m_data); }
  const float* getBoneWeights() const {
    return reinterpret_cast<const float*>(getPoseLocal() + m_tracks->m_trackHeaders[2].m_numData);
  }
  const hkbGeneratorPartitionInfo& getPartitionInfo() const {
    return *reinterpret_cast<const hkbGeneratorPartitionInfo*>(reinterpret_cast<const char*>(getPoseLocal()) + getTrack(2).m_header->m_numData * sizeof(hkQsTransformf) + ((getNumBoneWeights() + 3) & ~3) * sizeof(float));
  }
  hkQsTransformf* accessPoseLocal() { return reinterpret_cast<hkQsTransformf*>(getTrack(2).m_data); }
  float* accessBoneWeights() {
    Track t = getTrack(2);
    return reinterpret_cast<float*>(reinterpret_cast<hkQsTransformf*>(t.m_data) + t.m_header->m_numData);
  }
  hkbGeneratorPartitionInfo& accessPartitionInfo() {
    return *reinterpret_cast<hkbGeneratorPartitionInfo*>(reinterpret_cast<char*>(accessPoseLocal()) + ((getTrack(2).m_header->m_numData + 1 + 3) & ~3) * sizeof(float) + m_tracks->m_trackHeaders[2].m_numData * sizeof(hkQsTransformf));
  }
};

class hkbGeneratorOutputUtils {
public:
  static void blendPose(const hkaSkeleton* skeleton, const hkQsTransformf* childPose, const float* childBoneWeights,
                        const hkbGeneratorPartitionInfo& childPartitionInfo, int childNumPoseLocal, float weight,
                        hkQsTransformf* poseOut, float* boneWeights, const hkbGeneratorPartitionInfo& partitionInfoOut);
private:
  static void blendOutput(const hkaSkeleton* skeleton, const hkbGeneratorOutput& childOutput, float weight, hkbGeneratorOutput& output);
};

// src: PC_PDB_2019 0x14188e630
void hkbGeneratorOutputUtils::blendOutput(const hkaSkeleton* skeleton, const hkbGeneratorOutput& childOutput, float weight, hkbGeneratorOutput& output)
{
  if (childOutput.hasTrack(2) && output.hasTrack(2)) {
    blendPose(skeleton, childOutput.getPoseLocal(), childOutput.getBoneWeights(), childOutput.getPartitionInfo(),
              childOutput.getNumPoseLocal(), weight, output.accessPoseLocal(), output.accessBoneWeights(), output.accessPartitionInfo());
  }
}
}   // namespace ns_hkbGeneratorOutputUtils_blendOutput

// @f4 0x14188e770  Havok/common/base/memory/router/hkMemoryRouter.h:372
namespace ns_hkAllocateStack_signed_char {
// Havok's per-thread LIFO (stack) allocator, the first member of the memory router.  src: reasoned
struct hkLifoAllocator {
    void* vtable;      // src: reasoned
    void* m_impl;      // src: reasoned
    int m_slabSize;    // src: reasoned
    char* m_cur;       // src: reasoned
    char* m_end;       // src: reasoned

    void* hkLifoAllocator_allocateFromNewSlab(int numBytes);  // slowBlockAlloc  src: reasoned

    void* fastBlockAlloc(int numBytesIn) {
        int numBytes = (numBytesIn + 127) & ~127;
        void* result = m_cur;
        char* nextPtr = m_cur + numBytes;
        if (numBytes <= m_slabSize && nextPtr <= m_end) {
            m_cur = nextPtr;
            return result;
        }
        return hkLifoAllocator_allocateFromNewSlab(numBytes);
    }
};

extern DWORD hkMemoryRouter_s_memoryRouter;  // TLS slot of the memory router  src: reasoned

void* hkAllocateStack_signed_char(int n)
{
    hkLifoAllocator* stack = (hkLifoAllocator*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    return stack->fastBlockAlloc(n);
}
}   // namespace ns_hkAllocateStack_signed_char

// @f4 0x14188e7c0  Havok/common/base/memory/router/hkMemoryRouter.h:385
namespace ns_hkDeallocateStack_signed_char {
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t index);

template <typename T> void hkDeallocateStack(T* ptr, int n);

class hkLifoAllocator
{
public:
    char pad[0x10];
    int slabSize;               // 0x10
    int pad14;
    char* current;              // 0x18
    char* end;                  // 0x20
    char* firstNonLifoEnd;      // 0x28

    template <typename T> friend void hkDeallocateStack(T* ptr, int n);

protected:
    void slowBlockFree(void* block, int numBytes);
};

// src: PC_PDB_2019 0x14188e7c0
template <typename T> void hkDeallocateStack(T* ptr, int n)
{
    int bytes = (n * (int)sizeof(T) + 127) & 0xffffff80;
    hkLifoAllocator* allocator = (hkLifoAllocator*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    int aligned = (bytes + 15) & 0xfffffff0;
    if (bytes > allocator->slabSize || (char*)ptr + aligned != allocator->current || allocator->firstNonLifoEnd == (char*)ptr)
        allocator->slowBlockFree(ptr, aligned);
    else
        allocator->current = (char*)ptr;
}

template void hkDeallocateStack<signed char>(signed char* ptr, int n);
}   // namespace ns_hkDeallocateStack_signed_char

// @f4 0x14188e8a0  Havok/common/base/container/localarray/hklocalbuffer.h:69
namespace ns_hkLocalBuffer_signed_char_ctor {
extern DWORD hkMemoryRouter_s_memoryRouter;

class hkLifoAllocator
{
public:
    class Implementation;
    Implementation* m_impl;
    void* m_slabAllocator;
    int m_slabSize;
    char* m_cur;
    char* m_end;

protected:
    void* allocateFromNewSlab(int numBytes);

public:
    char* blockAlloc(int numBytes)
    {
        char* p = m_cur;
        char* end = p + numBytes;
        if (numBytes > m_slabSize || end > m_end)
            return static_cast<char*>(allocateFromNewSlab(numBytes));
        m_cur = end;
        return p;
    }

};

template <typename T>
class hkLocalBuffer : public hkFixedArray<T>
{
public:
    hkLocalBuffer(int capacity, const char* what);
};
// src: PC_PDB_2019 0x14188e8a0
template <>
hkLocalBuffer<signed char>::hkLocalBuffer(int capacity, const char*)
{
    hkLifoAllocator* allocator = static_cast<hkLifoAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    int numBytes = (capacity * static_cast<int>(sizeof(signed char)) + 127) & ~127;
    m_data = reinterpret_cast<signed char*>(allocator->blockAlloc(numBytes));
    m_size = capacity;
}
}   // namespace ns_hkLocalBuffer_signed_char_ctor

// @f4 0x14188e910  Havok/common/base/container/localarray/hklocalbuffer.h:76
namespace ns_hkLocalBuffer_signed_char_dtor {
// Release the buffer held by a hkLocalBuffer back to the per-thread LIFO allocator. The
// allocator's fast path is inlined here: a block that exactly completes the region already
// marked as freed, and that is not the block still handed out, simply becomes the new tail of
// the freed region; every other block goes to the out-of-line slow path.
// src: PC_PDB_2019 0x14188e910

template<class T>
class hkFixedArray {
public:
    T* m_data;
    int m_size;
};

class hkLifoAllocator {
public:
    void* vtbl;
    void* m_impl;
    int m_maxSize;
    void* m_lastFreedBlock;
    void* m_end;
    void* m_lastAllocedBlock;
};

// hkLifoAllocator::slowBlockFree is protected, so this toolchain mangles it under a name the
// symbol map does not bind; it is called through its placeholder name.
extern void hkLifoAllocator_slowBlockFree(hkLifoAllocator* pAllocator, void* pBlock, unsigned int iSize);

extern unsigned int hkMemoryRouter_s_memoryRouter;

template<class T>
class hkLocalBuffer : public hkFixedArray<T> {
};

extern "C" void hkLocalBuffer_signed_char_dtor(hkLocalBuffer<signed char>* pBuffer) {
    signed char* pData = pBuffer->m_data;
    const int iSize = (pBuffer->m_size + 0x7F) & ~0x7F;
    hkLifoAllocator* pAllocator = reinterpret_cast<hkLifoAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    const int iAligned = (iSize + 0x0F) & ~0x0F;

    if (iSize <= pAllocator->m_maxSize &&
        pData + iAligned == pAllocator->m_lastFreedBlock &&
        pAllocator->m_lastAllocedBlock != pData) {
        pAllocator->m_lastFreedBlock = pData;
    } else {
        hkLifoAllocator_slowBlockFree(pAllocator, pData, iAligned);
    }
}
}   // namespace ns_hkLocalBuffer_signed_char_dtor
