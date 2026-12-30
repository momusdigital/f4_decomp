// Functions of Havok/behavior/behavior/utils/hkbLodUtils in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include "shared/hkbGeneratorPartitionInfo.h"
#include "types/hkLocalFrame.h"

// @f4 0x1418a6340  Havok/behavior/behavior/utils/hkbLodUtils.cpp:72
namespace ns_hkbLodUtils_initPoseFromPartialPoseLocal_hkbGeneratorOutput {
// src: PDB layout (Geiger-1 hklayout, hkbLodUtils::initPoseFromPartialPoseLocal 0x1418a6340, hkbLodUtils.cpp:72-84) plus hkbGeneratorOutput inline accessors ported from Project Anarchy 2013 hkbGeneratorOutput.inl (cited below)
// src: PDB facts (Mathisto, PC_PDB_2019 dev build) via Geiger-1 hklayout
// Layout header for hkbLodUtils::initPoseFromPartialPoseLocal (0x1418a6340, 212 bytes). Inline this text into the source; keep the shared include.
//
// decorated:  ?initPoseFromPartialPoseLocal@hkbLodUtils@@SAXAEBVhkbGeneratorOutput@@PEBVhkaSkeleton@@AEAV2@@Z
// signature:  public: static void __cdecl hkbLodUtils::initPoseFromPartialPoseLocal(class hkbGeneratorOutput const &,class hkaSkeleton const *,class hkbGeneratorOutput &)
// params:     hkbGeneratorOutput const & outputIn, hkaSkeleton const * skeleton, hkbGeneratorOutput & outputOut
// locals:     (none)  (names only: the PDB facts carry no local types)
// inlined:    (none recorded)
// callee:     0x1418a67f0 hkbLodUtils::initPoseFromPartialPoseLocal
// lines:      6 statement groups from the dev PDB line table (1.10.155 rva 0x18a6330, identical)
//   +0x00..+0x09 hkblodutils.cpp:72  3 ins
//   +0x0a..+0x0c hkblodutils.cpp:73  1 ins
//   +0x0d..+0x0f hkblodutils.cpp:72  1 ins
//   +0x10..+0x3c hkblodutils.cpp:73  9 ins
//   +0x3d..+0xc8 hkblodutils.cpp:82  33 ins  calls ?initPoseFromPartialPoseLocal@hkbLodUtils@@SAXPEBVhkQsTransf
//   +0xc9..+0xd3 hkblodutils.cpp:84  4 ins
//   statement order: 72 73 72 73 82 84
// NOTE:       hkArray growth: the prelude's pushBack/reserve name hkContainerHeapAllocator::s_alloc (game: hkContainerHeapAllocator_s_alloc). On 2026-11-28
//             the checker showed that lea as an unnamed [rip] row with s_alloc, with extern hkContainerHeapAllocator::Allocator hkContainerHeapAllocator_s_alloc
//             and with a byte-array cast alike (one row each time); pushBack and an explicit _reserveMore + pushBackUnchecked gave the same code.
//             Index with a[(int)i] (operator[]), not a.begin()[i]: on 141755c00 begin() moved the address math (5 rows -> 15).
// object:     hkbLodUtils.obj  (module hkbLodUtils.obj, compiler 17.0.61030.0, build_diff identical, tier high)
// source:     Havok/Behavior/Behavior/Utils/hkbLodUtils.cpp
// flags:      -Zi -W4 -WX- -Ox -Ob1 -Oi -Ot -GF -Gm- -MD -GS- -fp:fast -Zc:wchar_t -Zc:forScope -GR -YuBehavior/Behavior/hkbBehavior.h -Gd -TP
// NOTE:       this unit is /fp:fast WITHOUT /EHsc (no C++ exception handling): check with those flags
// defines:    _WINDOWS WIN32 _WIN32 NDEBUG _LIB _ALLOW_ITERATOR_DEBUG_LEVEL_MISMATCH HKB_BUILD_SET_SCRIPT_SYMBOLS HKB_BUILD_SET_SCRIPT_DIRECTORY_PATH_INTERNAL _UNICODE UNICODE
// class hdr:  Havok/behavior/behavior/utils/hkblodutils.h:21
// types:      9 defined here, 2 forward-declared, 2 enums
// enums:      hkbGeneratorOutput::TrackFlags, hkbGeneratorOutput::TrackTypes (no class record: taken as enums, 4 bytes; enumerators not in the facts)
// Every field below is at its PDB offset; the checks at the end generate no code.


class hkaBone;
class hkaSkeleton;
class hkbGeneratorOutput;
class hkbLodUtils;
// Havok/behavior/behavior/utils/hkblodutils.h:21  (size 0x1)
class hkbLodUtils
{
public:
    static void initPoseFromPartialPoseLocal(hkbGeneratorOutput const & outputIn, hkaSkeleton const * skeleton, hkbGeneratorOutput & outputOut);   // the target
    static void initPoseFromPartialPoseLocal(hkQsTransformf const * poseLocalIn, int numPoseLocal, float const * boneWeightsIn, hkaSkeleton const * skeleton, hkbGeneratorPartitionInfo const & partitionInfo, hkQsTransformf * poseLocalOut, int numPoseLocalOut, float * boneWeightsOut, bool fillInMissingBones);   // callee 0x1418a67f0
};
// havok/source/behavior/behavior/generator/hkbgeneratoroutput.h:18  (size 0x10)
class hkbGeneratorOutput
{
public:
    struct TrackHeader;
    struct TrackMasterHeader;
    struct Tracks;
    enum TrackFlags {};   // enumerators are not in the PDB facts
    enum TrackTypes {};   // enumerators are not in the PDB facts
    // havok/source/behavior/behavior/generator/hkbgeneratoroutput.h:163  (size 0x10)
    struct TrackHeader
    {
        short m_capacity;   // 0x0
        short m_numData;   // 0x2
        short m_dataOffset;   // 0x4
        short m_elementSizeBytes;   // 0x6
        float m_onFraction;   // 0x8
        hkFlags<hkbGeneratorOutput::TrackFlags,signed char> m_flags;   // 0xc
        hkEnum<hkbGeneratorOutput::TrackTypes,signed char> m_type;   // 0xd
    };
    // havok/source/behavior/behavior/generator/hkbgeneratoroutput.h:192  (size 0x10)
    struct TrackMasterHeader
    {
        int m_numBytes;   // 0x0
        int m_numTracks;   // 0x4
        char m_unused[8];   // 0x8
    };
    // havok/source/behavior/behavior/generator/hkbgeneratoroutput.h:211  (size 0x20)
    struct Tracks
    {
        hkbGeneratorOutput::TrackMasterHeader m_masterHeader;   // 0x0
        hkbGeneratorOutput::TrackHeader m_trackHeaders[1];   // 0x10
    };
    enum { TRACK_POSE = 2 };   // Project Anarchy 2013 hkbGeneratorOutput.h StandardTracks
    // Project Anarchy 2013 Source/Behavior/Behavior/Generator/hkbGeneratorOutput.inl, all HK_FORCE_INLINE: ConstTrack ctor :9, getDataQsTransform :25, getNumData :44, Track ctor :79, accessDataQsTransform :89, trackExists :181, getTrack :203, accessTrack :214, getPoseLocal :272, getBoneWeights :277, getNumPoseLocal :298, getNumBoneWeights :308, getPartitionInfo :318, accessPoseLocal :375, accessBoneWeights :380
    class ConstTrack
    {
    public:
        __forceinline ConstTrack(TrackHeader* header, float* data) : m_header(header), m_data(data) {}
        __forceinline const hkQsTransformf* getDataQsTransform() const { return reinterpret_cast<hkQsTransformf*>(m_data); }
        __forceinline int getNumData() const { return m_header->m_numData; }
        TrackHeader* m_header;
        float* m_data;
    };
    class Track : public ConstTrack
    {
    public:
        __forceinline Track(TrackHeader* header, float* data) : ConstTrack(header, data) {}
        __forceinline hkQsTransformf* accessDataQsTransform() { return reinterpret_cast<hkQsTransformf*>(m_data); }
    };
    __forceinline bool trackExists(int trackId) const { return m_tracks->m_masterHeader.m_numTracks > trackId; }
    __forceinline ConstTrack getTrack(int trackId) const
    {
        TrackHeader* header = &(m_tracks->m_trackHeaders[trackId]);
        float* data = reinterpret_cast<float*>(reinterpret_cast<char*>(m_tracks) + m_tracks->m_trackHeaders[trackId].m_dataOffset);
        return ConstTrack(header, data);
    }
    __forceinline Track accessTrack(int trackId)
    {
        TrackHeader* header = &(m_tracks->m_trackHeaders[trackId]);
        float* data = reinterpret_cast<float*>(reinterpret_cast<char*>(m_tracks) + m_tracks->m_trackHeaders[trackId].m_dataOffset);
        return Track(header, data);
    }
    __forceinline int getNumPoseLocal() const
    {
        if (trackExists(TRACK_POSE)) { return m_tracks->m_trackHeaders[TRACK_POSE].m_numData; }
        return 0;
    }
    __forceinline int getNumBoneWeights() const
    {
        if (trackExists(TRACK_POSE)) { return m_tracks->m_trackHeaders[TRACK_POSE].m_numData + 1; }
        return 0;
    }
    __forceinline const hkQsTransformf* getPoseLocal() const
    {
        return reinterpret_cast<const hkQsTransformf*>(reinterpret_cast<char*>(m_tracks) + m_tracks->m_trackHeaders[TRACK_POSE].m_dataOffset);
    }
    __forceinline hkQsTransformf* accessPoseLocal()
    {
        return reinterpret_cast<hkQsTransformf*>(reinterpret_cast<char*>(m_tracks) + m_tracks->m_trackHeaders[TRACK_POSE].m_dataOffset);
    }
    __forceinline const float* getBoneWeights() const
    {
        const ConstTrack trackInfo = getTrack(TRACK_POSE);
        return reinterpret_cast<const float*>(trackInfo.getDataQsTransform() + trackInfo.getNumData());
    }
    __forceinline float* accessBoneWeights()
    {
        Track trackInfo = accessTrack(TRACK_POSE);
        return reinterpret_cast<float*>(trackInfo.accessDataQsTransform() + trackInfo.getNumData());
    }
    __forceinline const hkbGeneratorPartitionInfo& getPartitionInfo() const
    {
        return *reinterpret_cast<const hkbGeneratorPartitionInfo*>(getBoneWeights() + ((getNumBoneWeights() + 3) & ~3));
    }
    hkbGeneratorOutput::Tracks* m_tracks;   // 0x0
    bool m_deleteTracks;   // 0x8
};
// havok/source/animation/animation/rig/hkaskeleton.h:29  (size 0x88)
class hkaSkeleton : public hkReferencedObject
{
public:
    struct LocalFrameOnBone;
    struct Partition;
    // havok/source/animation/animation/rig/hkaskeleton.h:41  (size 0x10)
    struct LocalFrameOnBone
    {
        hkRefPtr<hkLocalFrame> m_localFrame;   // 0x0
        short m_boneIndex;   // 0x8
    };
    // havok/source/animation/animation/rig/hkaskeleton.h:57  (size 0x10)
    struct Partition
    {
        hkStringPtr m_name;   // 0x0
        short m_startBoneIndex;   // 0x8
        short m_numBones;   // 0xa
    };
    hkStringPtr m_name;   // 0x10
    hkArray<short,hkContainerHeapAllocator> m_parentIndices;   // 0x18
    hkArray<hkaBone,hkContainerHeapAllocator> m_bones;   // 0x28
    hkArray<hkQsTransformf,hkContainerHeapAllocator> m_referencePose;   // 0x38
    hkArray<float,hkContainerHeapAllocator> m_referenceFloats;   // 0x48
    hkArray<hkStringPtr,hkContainerHeapAllocator> m_floatSlots;   // 0x58
    hkArray<hkaSkeleton::LocalFrameOnBone,hkContainerHeapAllocator> m_localFrames;   // 0x68
    hkArray<hkaSkeleton::Partition,hkContainerHeapAllocator> m_partitions;   // 0x78
};
// havok/source/animation/animation/rig/hkabone.h:17  (size 0x10)
class hkaBone
{
public:
    hkStringPtr m_name;   // 0x0
    hkBool m_lockTranslation;   // 0x8
};

// Layout checks (PDB size and field offsets): a wrong layout fails to compile; no code is generated.
typedef hkbLodUtils hkl_t0;
typedef char hkl_size0[sizeof(hkl_t0) == 1 ? 1 : -1];
typedef hkbGeneratorOutput hkl_t1;
typedef char hkl_size1[sizeof(hkl_t1) == 16 ? 1 : -1];
typedef char hkl_off1_m_tracks[offsetof(hkl_t1, m_tracks) == 0 ? 1 : -1];
typedef char hkl_off1_m_deleteTracks[offsetof(hkl_t1, m_deleteTracks) == 8 ? 1 : -1];
typedef hkbGeneratorOutput::Tracks hkl_t2;
typedef char hkl_size2[sizeof(hkl_t2) == 32 ? 1 : -1];
typedef char hkl_off2_m_masterHeader[offsetof(hkl_t2, m_masterHeader) == 0 ? 1 : -1];
typedef char hkl_off2_m_trackHeaders[offsetof(hkl_t2, m_trackHeaders) == 16 ? 1 : -1];
typedef hkbGeneratorOutput::TrackMasterHeader hkl_t3;
typedef char hkl_size3[sizeof(hkl_t3) == 16 ? 1 : -1];
typedef char hkl_off3_m_numBytes[offsetof(hkl_t3, m_numBytes) == 0 ? 1 : -1];
typedef char hkl_off3_m_numTracks[offsetof(hkl_t3, m_numTracks) == 4 ? 1 : -1];
typedef char hkl_off3_m_unused[offsetof(hkl_t3, m_unused) == 8 ? 1 : -1];
typedef hkbGeneratorOutput::TrackHeader hkl_t4;
typedef char hkl_size4[sizeof(hkl_t4) == 16 ? 1 : -1];
typedef char hkl_off4_m_capacity[offsetof(hkl_t4, m_capacity) == 0 ? 1 : -1];
typedef char hkl_off4_m_numData[offsetof(hkl_t4, m_numData) == 2 ? 1 : -1];
typedef char hkl_off4_m_dataOffset[offsetof(hkl_t4, m_dataOffset) == 4 ? 1 : -1];
typedef char hkl_off4_m_elementSizeBytes[offsetof(hkl_t4, m_elementSizeBytes) == 6 ? 1 : -1];
typedef char hkl_off4_m_onFraction[offsetof(hkl_t4, m_onFraction) == 8 ? 1 : -1];
typedef char hkl_off4_m_flags[offsetof(hkl_t4, m_flags) == 12 ? 1 : -1];
typedef char hkl_off4_m_type[offsetof(hkl_t4, m_type) == 13 ? 1 : -1];
typedef hkaSkeleton hkl_t5;
typedef char hkl_size5[sizeof(hkl_t5) == 136 ? 1 : -1];
typedef char hkl_off5_m_name[offsetof(hkl_t5, m_name) == 16 ? 1 : -1];
typedef char hkl_off5_m_parentIndices[offsetof(hkl_t5, m_parentIndices) == 24 ? 1 : -1];
typedef char hkl_off5_m_bones[offsetof(hkl_t5, m_bones) == 40 ? 1 : -1];
typedef char hkl_off5_m_referencePose[offsetof(hkl_t5, m_referencePose) == 56 ? 1 : -1];
typedef char hkl_off5_m_referenceFloats[offsetof(hkl_t5, m_referenceFloats) == 72 ? 1 : -1];
typedef char hkl_off5_m_floatSlots[offsetof(hkl_t5, m_floatSlots) == 88 ? 1 : -1];
typedef char hkl_off5_m_localFrames[offsetof(hkl_t5, m_localFrames) == 104 ? 1 : -1];
typedef char hkl_off5_m_partitions[offsetof(hkl_t5, m_partitions) == 120 ? 1 : -1];
typedef hkaBone hkl_t6;
typedef char hkl_size6[sizeof(hkl_t6) == 16 ? 1 : -1];
typedef char hkl_off6_m_name[offsetof(hkl_t6, m_name) == 0 ? 1 : -1];
typedef char hkl_off6_m_lockTranslation[offsetof(hkl_t6, m_lockTranslation) == 8 ? 1 : -1];
typedef hkaSkeleton::LocalFrameOnBone hkl_t7;
typedef char hkl_size7[sizeof(hkl_t7) == 16 ? 1 : -1];
typedef char hkl_off7_m_localFrame[offsetof(hkl_t7, m_localFrame) == 0 ? 1 : -1];
typedef char hkl_off7_m_boneIndex[offsetof(hkl_t7, m_boneIndex) == 8 ? 1 : -1];
typedef hkaSkeleton::Partition hkl_t8;
typedef char hkl_size8[sizeof(hkl_t8) == 16 ? 1 : -1];
typedef char hkl_off8_m_name[offsetof(hkl_t8, m_name) == 0 ? 1 : -1];
typedef char hkl_off8_m_startBoneIndex[offsetof(hkl_t8, m_startBoneIndex) == 8 ? 1 : -1];
typedef char hkl_off8_m_numBones[offsetof(hkl_t8, m_numBones) == 10 ? 1 : -1];

void hkbLodUtils::initPoseFromPartialPoseLocal(hkbGeneratorOutput const & outputIn, hkaSkeleton const * skeleton, hkbGeneratorOutput & outputOut)
{
    if (outputIn.trackExists(hkbGeneratorOutput::TRACK_POSE) && (outputIn.m_tracks->m_trackHeaders[hkbGeneratorOutput::TRACK_POSE].m_flags.get() & 0x10) == 0 &&
        outputOut.trackExists(hkbGeneratorOutput::TRACK_POSE) && (outputOut.m_tracks->m_trackHeaders[hkbGeneratorOutput::TRACK_POSE].m_flags.get() & 0x10) == 0)
    {
        initPoseFromPartialPoseLocal(outputIn.getPoseLocal(), outputIn.getNumPoseLocal(), outputIn.getBoneWeights(), skeleton,
            outputIn.getPartitionInfo(), outputOut.accessPoseLocal(), outputOut.getNumPoseLocal(), outputOut.accessBoneWeights(), true);
    }
}
}   // namespace ns_hkbLodUtils_initPoseFromPartialPoseLocal_hkbGeneratorOutput

// @f4 0x1418a67f0  Havok/behavior/behavior/utils/hkbLodUtils.cpp:129
namespace ns_hkbLodUtils_initPoseFromPartialPoseLocal_bool {
class hkaSkeleton : public hkReferencedObject {
public:
  struct Partition {
    const char *m_name;
    short m_startBoneIndex, m_numBones;
  };
  const char *m_name;
  hkArray<short> m_parentIndices;
  hkArray<class hkaBone> m_bones;
  hkArray<hkQsTransformf> m_referencePose;
  hkArray<float> m_referenceFloats;
  hkArray<const char *> m_floatSlots;
  hkArray<class LocalFrameOnBone> m_localFrames;
  hkArray<Partition> m_partitions;
};
class hkbGeneratorPartitionInfo {
public:
  unsigned m_boneMask[8], m_partitionMask[1];
  short m_numBones, m_numMaxPartitions;
  bool contains(short index) const {
    if (m_numMaxPartitions > 0) {
      ptrdiff_t pos = index;
      unsigned bit = static_cast<unsigned>(pos) & 31;
      unsigned word = m_partitionMask[pos >> 5];
      if (!((word >> bit) & 1))
        return false;
    }
    return true;
  }
};
class hkbGeneratorOutputUtils {
public:
  static void fillInMissingBones(int, hkQsTransformf *, const float *,
                                 const hkQsTransformf *);
};
class hkbLodUtils {
  static void clearWeights(int, float *);

public:
  static void fillWeights(int, float *);
  static void initPoseFromPartialPoseLocal(const hkQsTransformf *, int,
                                           const float *, const hkaSkeleton *,
                                           const hkbGeneratorPartitionInfo &,
                                           hkQsTransformf *, int, float *,
                                           bool);
};

// src: PC_PDB_2019 0x1418a67f0
void hkbLodUtils::initPoseFromPartialPoseLocal(
    const hkQsTransformf *poseLocalIn, int numPoseLocal,
    const float *boneWeightsIn, const hkaSkeleton *skeleton,
    const hkbGeneratorPartitionInfo &partitionInfo,
    hkQsTransformf *poseLocalOut, int numPoseLocalOut, float *boneWeightsOut,
    bool fillInMissingBones) {
  clearWeights(numPoseLocalOut + 1, boneWeightsOut);
  if (partitionInfo.m_numMaxPartitions > 0) {
    short used = 0;
    for (short i = 0;
         i < partitionInfo.m_numMaxPartitions && used < numPoseLocal; ++i) {
      if (!partitionInfo.contains(i))
        continue;
      const hkaSkeleton::Partition &partition = skeleton->m_partitions[i];
      short left = static_cast<short>(numPoseLocal - used);
      short count = hkMath::min2(left, partition.m_numBones);
      if (partition.m_startBoneIndex < numPoseLocalOut) {
        hkString::memCpy16(poseLocalOut + partition.m_startBoneIndex,
                           poseLocalIn + used, count * 3);
        hkString::memCpy4(boneWeightsOut + partition.m_startBoneIndex,
                          boneWeightsIn + used, count);
        used += count;
      }
    }
    if (fillInMissingBones)
      hkbGeneratorOutputUtils::fillInMissingBones(
          numPoseLocalOut, poseLocalOut, boneWeightsOut,
          skeleton->m_referencePose.begin());
  } else {
    hkString::memCpy16(poseLocalOut, poseLocalIn, numPoseLocal * 3);
    hkString::memCpy4(boneWeightsOut, boneWeightsIn, numPoseLocal);
    int extra = numPoseLocalOut - numPoseLocal;
    if (fillInMissingBones)
      hkbGeneratorOutputUtils::fillInMissingBones(
          numPoseLocal, poseLocalOut, boneWeightsIn,
          skeleton->m_referencePose.begin());
    if (extra > 0) {
      hkString::memCpy16(poseLocalOut + numPoseLocal,
                         skeleton->m_referencePose.begin() + numPoseLocal,
                         extra * 3);
      fillWeights(extra, boneWeightsOut + numPoseLocal);
    }
  }
}
}   // namespace ns_hkbLodUtils_initPoseFromPartialPoseLocal_bool

// @f4 0x1418a6e70  Havok/behavior/behavior/utils/hkbLodUtils.cpp:308
extern float real_3f800000;

void hkbLodUtils_fillWeights(int count, float* dest)
{
    float value = real_3f800000;
    int64_t offset = (int64_t)count * sizeof(float);
    size_t n = (size_t)offset / sizeof(float);
    int m = (int)n - 1;
    if (m >= 0) {
        unsigned long bits;
        memcpy(&bits, &value, sizeof(bits));
        __stosd((unsigned long*)dest, bits, (unsigned int)(m + 1));
    }
}

// @f4 0x1418a6f90  Havok/behavior/behavior/utils/hkbLodUtils.cpp:316
class hkbLodUtils
{
public:
    static void clearWeights(int numWeightsBones, float* weightsInOut);
};

// src: PC_PDB_2019 0x1418a6f90
void hkbLodUtils::clearWeights(int numWeightsBones, float* weightsInOut)
{
    size_t bytes = (size_t)numWeightsBones * sizeof(float);
    float* p = weightsInOut;
    for (int n = (int)(bytes >> 2) - 1; n >= 0; --n)
        *p++ = 0.0f;
}

// @f4 0x1418a6fd0  Havok/common/base/container/localarray/hklocalarray.h:35
namespace ns_hkLocalArray_float_ctor {
extern unsigned hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

class hkLifoAllocator
{
public:
    char pad00[0x10];
    int slabSize;           // 0x10
    char* cur;              // 0x18
    char* end;              // 0x20

protected:
    void* allocateFromNewSlab(int size);

    friend struct hkLocalArrayFloat;
};

typedef float hkFloat;

struct hkLocalArrayFloat
{
    hkLocalArrayFloat(int capacity);

    hkFloat* m_data;           // 0x00
    int m_size;                             // 0x08
    int m_capacityAndFlags;                 // 0x0c
    hkFloat* m_localMemory;    // 0x10
    int m_initialCapacity;                  // 0x18
};

// src: PC_PDB_2019 0x1418a6fd0
hkLocalArrayFloat::hkLocalArrayFloat(int capacity)
{
    m_capacityAndFlags = 0x80000000;
    m_initialCapacity = capacity;
    m_data = 0;
    m_size = 0;
    void* memory = 0;
    if (capacity != 0)
    {
        hkLifoAllocator* allocator = (hkLifoAllocator*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
        int bytes = (capacity * (int)sizeof(hkFloat) + 127) & ~127;
        char* p = allocator->cur;
        char* next = p + bytes;
        if (bytes > allocator->slabSize || next > allocator->end)
            memory = allocator->allocateFromNewSlab(bytes);
        else
        {
            allocator->cur = next;
            memory = p;
        }
    }
    m_data = (hkFloat*)memory;
    m_localMemory = (hkFloat*)memory;
    m_capacityAndFlags = capacity | 0x80000000;
}
}   // namespace ns_hkLocalArray_float_ctor

// @f4 0x1418a7060  Havok/common/base/container/localarray/hklocalarray.h:54
namespace ns_hkLocalArray_float_dtor {
// src: PC_PDB_2019 0x1418a7060

extern "C" __declspec(dllimport) void* TlsGetValue(unsigned long);

extern unsigned hkMemoryRouter_s_memoryRouter;

// Container heap allocator singleton (hkContainerHeapAllocator::s_alloc). // src: PDB 1.10.155
struct AllocatorVTable
{
    void (*unk00)();
    void (*unk08)();
    void (*unk10)();
    void (*unk18)();
    void (*bufFree)(void* allocator, void* block, unsigned int byteCount);
};

struct HeapAllocator
{
    AllocatorVTable* vtable;
};

extern HeapAllocator hkContainerHeapAllocator_s_alloc;


template<typename T>
struct hkLocalArray : hkArrayBase<T>  // src: PDB 1.10.155
{
    T*        m_localMemory;     // +10
    int       m_initialCapacity; // +18

    ~hkLocalArray();
};

struct hkLifoAllocator
{
    void*         pad0;          // +00
    void*         pad8;          // +08
    int           m_slabSize;    // +10
    void*         m_cur;         // +18
    void*         m_end;         // +20
    void*         m_firstNonLifoEnd; // +28
};

extern void hkLifoAllocator_slowBlockFree(hkLifoAllocator* allocator, char* ptr, int size);

template<>
hkLocalArray<float>::~hkLocalArray()  // src: PC_PDB_2019 0x1418a7060
{
    float* m_localMemory = this->m_localMemory;
    if (m_localMemory == this->m_data)
        this->m_size = 0;

    int v3 = (4 * this->m_initialCapacity + 127) & 0xFFFFFF80;
    hkLifoAllocator* allocator = (hkLifoAllocator*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    int alignedSize = (v3 + 15) & 0xFFFFFFF0;

    if (v3 > allocator->m_slabSize || (char*)m_localMemory + alignedSize != allocator->m_cur || allocator->m_firstNonLifoEnd == m_localMemory)
        hkLifoAllocator_slowBlockFree(allocator, (char*)m_localMemory, alignedSize);
    else
        allocator->m_cur = m_localMemory;

    int m_capacityAndFlags = this->m_capacityAndFlags;
    this->m_size = 0;

    if (m_capacityAndFlags >= 0)
    {
        hkContainerHeapAllocator_s_alloc.vtable->bufFree(&hkContainerHeapAllocator_s_alloc, this->m_data, (m_capacityAndFlags & 0x3FFFFFFF) * 4);
    }

    this->m_data = nullptr;
    this->m_capacityAndFlags = 0x80000000;
}
}   // namespace ns_hkLocalArray_float_dtor
