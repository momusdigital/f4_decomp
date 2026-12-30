// Functions of Havok/behavior/behavior/utils/hkbLodUtils in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include "shared/hkbGeneratorPartitionInfo.h"
#include "types/hkaSkeletonUtils.h"

// @f4 0x1418a6170  Havok/behavior/behavior/utils/hkbLodUtils.cpp:24
namespace ns_hkbLodUtils_computeFullPoseModelFromPartialPoseLocal_int {
class hkaBone;
class hkaSkeleton : public hkReferencedObject {
public:
    hkStringPtr m_name;
    hkArray<hkInt16> m_parentIndices;
    hkArray<hkaBone> m_bones;
};


class hkbLodUtils {
public:
    static void computeFullPoseModelFromPartialPoseLocal(const hkQsTransformf* partialPoseLocal, int numBonesInPartialPose,
        const hkaSkeleton* skeleton, const hkbGeneratorPartitionInfo& partitionInfo, const float* boneWeights,
        hkQsTransformf* fullPoseModel);
    static void initPoseFromPartialPoseLocal(const hkQsTransformf* partialPoseLocal, int numBonesInPartialPose,
        const float* boneWeights, const hkaSkeleton* skeleton, const hkbGeneratorPartitionInfo& partitionInfo,
        hkQsTransformf* fullPoseLocal, int numBones);
};

// src: PC_PDB_2019 0x1418a6170
void hkbLodUtils::computeFullPoseModelFromPartialPoseLocal(const hkQsTransformf* poseLocal,
    int numPoseLocal, const hkaSkeleton* skeleton, const hkbGeneratorPartitionInfo& partitionInfo,
    const float* boneWeights, hkQsTransformf* poseModelOut)
{
    const int numBones = skeleton->m_bones.getSize();
    if (numBones == numPoseLocal && 1.0f == boneWeights[numBones]) {
        hkaSkeletonUtils::transformLocalPoseToModelPose(numBones, skeleton->m_parentIndices.begin(),
            poseLocal, poseModelOut);
    } else {
        hkQsTransformf* fullPoseLocal = hkAllocateStack<hkQsTransformf>(numBones);
        initPoseFromPartialPoseLocal(poseLocal, numPoseLocal, boneWeights, skeleton, partitionInfo,
            fullPoseLocal, numBones);
        hkaSkeletonUtils::transformLocalPoseToModelPose(numBones, skeleton->m_parentIndices.begin(),
            fullPoseLocal, poseModelOut);
        hkDeallocateStack(fullPoseLocal, numBones);
    }
}
}   // namespace ns_hkbLodUtils_computeFullPoseModelFromPartialPoseLocal_int

// @f4 0x1418a6a60  Havok/behavior/behavior/utils/hkbLodUtils.cpp:191
namespace ns_hkbLodUtils_mapRagdollPoseUsingPartialLocalPose {
// src: PDB facts (Mathisto, PC_PDB_2019 dev build) via Geiger-1 hklayout
// Layout header for hkbLodUtils::mapRagdollPoseUsingPartialLocalPose (0x1418a6a60, 433 bytes). Inline this text into the source; keep the shared include.
//
// decorated:  ?mapRagdollPoseUsingPartialLocalPose@hkbLodUtils@@SAXPEBVhkQsTransformf@@AEBVhkbGeneratorOutput@@PEBVhkaSkeletonMapper@@PEAV2@@Z
// signature:  public: static void __cdecl hkbLodUtils::mapRagdollPoseUsingPartialLocalPose(class hkQsTransformf const *,class hkbGeneratorOutput const &,class hkaSkeletonMapper const *,class hkQsTransformf *)
// params:     hkQsTransformf const * ragdollPoseModel, hkbGeneratorOutput const & output, hkaSkeletonMapper const * mapper, hkQsTransformf * fullPoseModelInOut
// locals:     (none)  (names only: the PDB facts carry no local types)
// inlined:    (none recorded)
// callee:     0x1418733e0 hkaSkeletonMapper::mapPose
// callee:     0x141506f20 hkLifoAllocator::allocateFromNewSlab
// callee:     0x1418a6620 hkbLodUtils::initPoseFromPartialPoseLocal
// callee:     0x141507190 hkLifoAllocator::slowBlockFree
//   note:     hkLifoAllocator::allocateFromNewSlab is a member of the shared hkLifoAllocator: protected: void * __cdecl hkLifoAllocator::allocateFromNewSlab(int)
//   note:     hkLifoAllocator::slowBlockFree is a member of the shared hkLifoAllocator: protected: void __cdecl hkLifoAllocator::slowBlockFree(void *,int)
// lines:      29 statement groups from the dev PDB line table (1.10.155 rva 0x18a6a50, relocations only)
//   +0x00..+0x0b hkblodutils.cpp:191  5 ins
//   +0x0c..+0x0e hkblodutils.cpp:192  1 ins
//   +0x0f..+0x14 hkblodutils.cpp:191  2 ins
//   +0x15..+0x19 hkblodutils.cpp:192  1 ins
//   +0x1a..+0x1c hkblodutils.cpp:191  1 ins
//   +0x1d..+0x2d hkblodutils.cpp:192  3 ins
//   +0x2e..+0x42 hkblodutils.cpp:195  5 ins
//   +0x43..+0x47 hkblodutils.cpp:194  1 ins
//   +0x48..+0x4b hkblodutils.cpp:196  1 ins
//   +0x4c..+0x4e hkblodutils.cpp:194  1 ins
//   +0x4f..+0x53 hkblodutils.cpp:197  1 ins
//   +0x54..+0x57 hkblodutils.cpp:196  1 ins
//   +0x58..+0x5b hkblodutils.cpp:195  1 ins
//   +0x5c..+0x5e hkblodutils.cpp:196  1 ins
//   +0x5f..+0x69 hkblodutils.cpp:197  3 ins
//   +0x6a..+0x6c hkblodutils.cpp:196  1 ins
//   +0x6d..+0x7d hkblodutils.cpp:197  4 ins
//   +0x7e..+0x81 hkblodutils.cpp:199  1 ins
//   +0x82..+0x84 hkblodutils.cpp:200  1 ins
//   +0x85..+0x89 hkblodutils.cpp:199  1 ins
//   +0x8a..+0x90 hkblodutils.cpp:200  1 ins
//   +0x91..+0x9f hkblodutils.cpp:202  5 ins
//   +0xa0..+0xb5 hkblodutils.cpp:207  5 ins  calls ?mapPose@hkaSkeletonMapper@@QEBAXPEBVhkQsTransformf@@0PEAV2@
//   +0xb6..+0xba hkblodutils.cpp:209  1 ins
//   +0xbb..+0x102 hkblodutils.cpp:211  20 ins  calls qword ptr [rip -> __imp_TlsGetValue], ?allocateFromNewSlab@hkLifoAllocator@@IEAAPEAXH@Z
//   +0x103..+0x12f hkblodutils.cpp:218  10 ins  calls ?initPoseFromPartialPoseLocal@hkbLodUtils@@SAXPEBVhkQsTransf
//   +0x130..+0x148 hkblodutils.cpp:223  6 ins  calls ?mapPose@hkaSkeletonMapper@@QEBAXPEBVhkQsTransformf@@0PEAV2@
//   +0x149..+0x1a6 hkblodutils.cpp:224  22 ins  calls qword ptr [rip -> __imp_TlsGetValue], ?slowBlockFree@hkLifoAllocator@@IEAAXPEAXH@Z
//   +0x1a7..+0x1b0 hkblodutils.cpp:226  5 ins
//   statement order: 191 192 191 192 191 192 195 194 196 194 197 196 195 196 197 196 197 199 200 199 200 202 207 209 211 218 223 224 226
// NOTE:       hkArray growth: the prelude's pushBack/reserve name hkContainerHeapAllocator::s_alloc (game: hkContainerHeapAllocator_s_alloc). On 2026-11-28
//             the checker showed that lea as an unnamed [rip] row with s_alloc, with extern hkContainerHeapAllocator::Allocator hkContainerHeapAllocator_s_alloc
//             and with a byte-array cast alike (one row each time); pushBack and an explicit _reserveMore + pushBackUnchecked gave the same code.
//             Index with a[(int)i] (operator[]), not a.begin()[i]: on 141755c00 begin() moved the address math (5 rows -> 15).
// object:     hkbLodUtils.obj  (module hkbLodUtils.obj, compiler 17.0.61030.0, build_diff relocations only, tier high)
// source:     Havok/Behavior/Behavior/Utils/hkbLodUtils.cpp
// flags:      -Zi -W4 -WX- -Ox -Ob1 -Oi -Ot -GF -Gm- -MD -GS- -fp:fast -Zc:wchar_t -Zc:forScope -GR -YuBehavior/Behavior/hkbBehavior.h -Gd -TP
// NOTE:       this unit is /fp:fast WITHOUT /EHsc (no C++ exception handling): check with those flags
// defines:    _WINDOWS WIN32 _WIN32 NDEBUG _LIB _ALLOW_ITERATOR_DEBUG_LEVEL_MISMATCH HKB_BUILD_SET_SCRIPT_SYMBOLS HKB_BUILD_SET_SCRIPT_DIRECTORY_PATH_INTERNAL _UNICODE UNICODE
// class hdr:  Havok/behavior/behavior/utils/hkblodutils.h:21
// types:      11 defined here, 4 forward-declared, 4 enums
// enums:      hkaSkeletonMapperData::MappingType, hkbGeneratorOutput::TrackFlags, hkbGeneratorOutput::TrackTypes (no class record: taken as enums, 4 bytes; enumerators not in the facts)
// Every field below is at its PDB offset; the checks at the end generate no code.


class hkaBone;
class hkaSkeleton;
class hkaSkeletonMapper;
class hkaSkeletonMapperData;
class hkbGeneratorOutput;
class hkbLodUtils;
// Havok/behavior/behavior/utils/hkblodutils.h:21  (size 0x1)
class hkbLodUtils
{
public:
    static void mapRagdollPoseUsingPartialLocalPose(hkQsTransformf const * ragdollPoseModel, hkbGeneratorOutput const & output, hkaSkeletonMapper const * mapper, hkQsTransformf * fullPoseModelInOut);   // the target
    static void initPoseFromPartialPoseLocal(hkQsTransformf const * poseLocalIn, int numPoseLocal, float const * boneWeightsIn, hkaSkeleton const * skeleton, hkbGeneratorPartitionInfo const & partitionInfo, hkQsTransformf * poseLocalOut, int numPoseLocalOut);   // callee 0x1418a6620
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
// havok/source/animation/animation/mapper/hkaskeletonmapperdata.h:23  (size 0xb0)
class hkaSkeletonMapperData
{
public:
    struct ChainMapping;
    struct PartitionMappingRange;
    struct SimpleMapping;
    enum MappingType {};   // enumerators are not in the PDB facts
    // havok/source/animation/animation/mapper/hkaskeletonmapperdata.h:103  (size 0x8)
    struct PartitionMappingRange
    {
        int m_startMappingIndex;   // 0x0
        int m_numMappings;   // 0x4
    };
    // havok/source/animation/animation/mapper/hkaskeletonmapperdata.h:41  (size 0x40)
    struct SimpleMapping
    {
        short m_boneA;   // 0x0
        short m_boneB;   // 0x2
        hkQsTransformf m_aFromBTransform;   // 0x10
    };
    // havok/source/animation/animation/mapper/hkaskeletonmapperdata.h:66  (size 0x70)
    struct ChainMapping
    {
        short m_startBoneA;   // 0x0
        short m_endBoneA;   // 0x2
        short m_startBoneB;   // 0x4
        short m_endBoneB;   // 0x6
        hkQsTransformf m_startAFromBTransform;   // 0x10
        hkQsTransformf m_endAFromBTransform;   // 0x40
    };
    hkRefPtr<hkaSkeleton const > m_skeletonA;   // 0x0
    hkRefPtr<hkaSkeleton const > m_skeletonB;   // 0x8
    hkArray<short,hkContainerHeapAllocator> m_partitionMap;   // 0x10
    hkArray<hkaSkeletonMapperData::PartitionMappingRange,hkContainerHeapAllocator> m_simpleMappingPartitionRanges;   // 0x20
    hkArray<hkaSkeletonMapperData::PartitionMappingRange,hkContainerHeapAllocator> m_chainMappingPartitionRanges;   // 0x30
    hkArray<hkaSkeletonMapperData::SimpleMapping,hkContainerHeapAllocator> m_simpleMappings;   // 0x40
    hkArray<hkaSkeletonMapperData::ChainMapping,hkContainerHeapAllocator> m_chainMappings;   // 0x50
    hkArray<short,hkContainerHeapAllocator> m_unmappedBones;   // 0x60
    hkQsTransformf m_extractedMotionMapping;   // 0x70
    hkBool m_keepUnmappedLocal;   // 0xa0
    hkEnum<hkaSkeletonMapperData::MappingType,int> m_mappingType;   // 0xa4
};
// havok/source/animation/animation/mapper/hkaskeletonmapper.h:23  (size 0xc0)
class hkaSkeletonMapper : public hkReferencedObject
{
public:
    enum ConstraintSource {};   // enumerators are not in the PDB facts
    void mapPose(hkQsTransformf const * poseAModelSpace, hkQsTransformf const * originalPoseBLocalSpace, hkQsTransformf * poseBModelSpace, hkaSkeletonMapper::ConstraintSource source) const;   // callee 0x1418733e0
    hkaSkeletonMapperData m_mapping;   // 0x10
};
// havok/source/animation/animation/rig/hkaskeleton.h:29  (size 0x88)
class hkaSkeleton : public hkReferencedObject
{
public:
    struct LocalFrameOnBone;
    struct Partition;
    hkStringPtr m_name;   // 0x10
    hkArray<short,hkContainerHeapAllocator> m_parentIndices;   // 0x18
    hkArray<hkaBone,hkContainerHeapAllocator> m_bones;   // 0x28
    hkArray<hkQsTransformf,hkContainerHeapAllocator> m_referencePose;   // 0x38
    hkArray<float,hkContainerHeapAllocator> m_referenceFloats;   // 0x48
    hkArray<hkStringPtr,hkContainerHeapAllocator> m_floatSlots;   // 0x58
    hkArray<hkaSkeleton::LocalFrameOnBone,hkContainerHeapAllocator> m_localFrames;   // 0x68
    hkArray<hkaSkeleton::Partition,hkContainerHeapAllocator> m_partitions;   // 0x78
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
typedef hkaSkeletonMapper hkl_t5;
typedef char hkl_size5[sizeof(hkl_t5) == 192 ? 1 : -1];
typedef char hkl_off5_m_mapping[offsetof(hkl_t5, m_mapping) == 16 ? 1 : -1];
typedef hkaSkeletonMapperData hkl_t6;
typedef char hkl_size6[sizeof(hkl_t6) == 176 ? 1 : -1];
typedef char hkl_off6_m_skeletonA[offsetof(hkl_t6, m_skeletonA) == 0 ? 1 : -1];
typedef char hkl_off6_m_skeletonB[offsetof(hkl_t6, m_skeletonB) == 8 ? 1 : -1];
typedef char hkl_off6_m_partitionMap[offsetof(hkl_t6, m_partitionMap) == 16 ? 1 : -1];
typedef char hkl_off6_m_simpleMappingPartitionRanges[offsetof(hkl_t6, m_simpleMappingPartitionRanges) == 32 ? 1 : -1];
typedef char hkl_off6_m_chainMappingPartitionRanges[offsetof(hkl_t6, m_chainMappingPartitionRanges) == 48 ? 1 : -1];
typedef char hkl_off6_m_simpleMappings[offsetof(hkl_t6, m_simpleMappings) == 64 ? 1 : -1];
typedef char hkl_off6_m_chainMappings[offsetof(hkl_t6, m_chainMappings) == 80 ? 1 : -1];
typedef char hkl_off6_m_unmappedBones[offsetof(hkl_t6, m_unmappedBones) == 96 ? 1 : -1];
typedef char hkl_off6_m_extractedMotionMapping[offsetof(hkl_t6, m_extractedMotionMapping) == 112 ? 1 : -1];
typedef char hkl_off6_m_keepUnmappedLocal[offsetof(hkl_t6, m_keepUnmappedLocal) == 160 ? 1 : -1];
typedef char hkl_off6_m_mappingType[offsetof(hkl_t6, m_mappingType) == 164 ? 1 : -1];
typedef hkaSkeleton hkl_t7;
typedef char hkl_size7[sizeof(hkl_t7) == 136 ? 1 : -1];
typedef char hkl_off7_m_name[offsetof(hkl_t7, m_name) == 16 ? 1 : -1];
typedef char hkl_off7_m_parentIndices[offsetof(hkl_t7, m_parentIndices) == 24 ? 1 : -1];
typedef char hkl_off7_m_bones[offsetof(hkl_t7, m_bones) == 40 ? 1 : -1];
typedef char hkl_off7_m_referencePose[offsetof(hkl_t7, m_referencePose) == 56 ? 1 : -1];
typedef char hkl_off7_m_referenceFloats[offsetof(hkl_t7, m_referenceFloats) == 72 ? 1 : -1];
typedef char hkl_off7_m_floatSlots[offsetof(hkl_t7, m_floatSlots) == 88 ? 1 : -1];
typedef char hkl_off7_m_localFrames[offsetof(hkl_t7, m_localFrames) == 104 ? 1 : -1];
typedef char hkl_off7_m_partitions[offsetof(hkl_t7, m_partitions) == 120 ? 1 : -1];
typedef hkaSkeletonMapperData::PartitionMappingRange hkl_t8;
typedef char hkl_size8[sizeof(hkl_t8) == 8 ? 1 : -1];
typedef char hkl_off8_m_startMappingIndex[offsetof(hkl_t8, m_startMappingIndex) == 0 ? 1 : -1];
typedef char hkl_off8_m_numMappings[offsetof(hkl_t8, m_numMappings) == 4 ? 1 : -1];
typedef hkaSkeletonMapperData::SimpleMapping hkl_t9;
typedef char hkl_size9[sizeof(hkl_t9) == 64 ? 1 : -1];
typedef char hkl_off9_m_boneA[offsetof(hkl_t9, m_boneA) == 0 ? 1 : -1];
typedef char hkl_off9_m_boneB[offsetof(hkl_t9, m_boneB) == 2 ? 1 : -1];
typedef char hkl_off9_m_aFromBTransform[offsetof(hkl_t9, m_aFromBTransform) == 16 ? 1 : -1];
typedef hkaSkeletonMapperData::ChainMapping hkl_t10;
typedef char hkl_size10[sizeof(hkl_t10) == 112 ? 1 : -1];
typedef char hkl_off10_m_startBoneA[offsetof(hkl_t10, m_startBoneA) == 0 ? 1 : -1];
typedef char hkl_off10_m_endBoneA[offsetof(hkl_t10, m_endBoneA) == 2 ? 1 : -1];
typedef char hkl_off10_m_startBoneB[offsetof(hkl_t10, m_startBoneB) == 4 ? 1 : -1];
typedef char hkl_off10_m_endBoneB[offsetof(hkl_t10, m_endBoneB) == 6 ? 1 : -1];
typedef char hkl_off10_m_startAFromBTransform[offsetof(hkl_t10, m_startAFromBTransform) == 16 ? 1 : -1];
typedef char hkl_off10_m_endAFromBTransform[offsetof(hkl_t10, m_endAFromBTransform) == 64 ? 1 : -1];

void hkbLodUtils::mapRagdollPoseUsingPartialLocalPose(hkQsTransformf const * ragdollPoseModel, hkbGeneratorOutput const & output, hkaSkeletonMapper const * mapper, hkQsTransformf * fullPoseModelInOut)
{
    if (output.trackExists(hkbGeneratorOutput::TRACK_POSE) && (output.m_tracks->m_trackHeaders[hkbGeneratorOutput::TRACK_POSE].m_flags.get() & 0x10) == 0)
    {
        const hkQsTransformf* poseLocal = output.getPoseLocal();
        const int numPoseLocal = output.getNumPoseLocal();
        const float* boneWeights = output.getBoneWeights();
        const hkbGeneratorPartitionInfo& partitionInfo = output.getPartitionInfo();
        const hkaSkeleton* skeleton = mapper->m_mapping.m_skeletonB;
        const int numBones = skeleton->m_bones.getSize();
        if (numBones == numPoseLocal && boneWeights[numPoseLocal] != 0.0f)
        {
            mapper->mapPose(ragdollPoseModel, poseLocal, fullPoseModelInOut, (hkaSkeletonMapper::ConstraintSource)2);
        }
        else
        {
            hkQsTransformf* tempPose = hkAllocateStack<hkQsTransformf>(numBones);
            initPoseFromPartialPoseLocal(poseLocal, numPoseLocal, boneWeights, skeleton, partitionInfo, tempPose, numBones);
            mapper->mapPose(ragdollPoseModel, tempPose, fullPoseModelInOut, (hkaSkeletonMapper::ConstraintSource)2);
            hkDeallocateStack(tempPose, numBones);
        }
    }
}
}   // namespace ns_hkbLodUtils_mapRagdollPoseUsingPartialLocalPose

// @f4 0x1418a6c20  Havok/behavior/behavior/utils/hkbLodUtils.cpp:266
namespace ns_hkbLodUtils_transformLocalBoneToModelBone {
// src: PC_PDB_2019 0x1418a6c20

class hkaSkeleton : public hkReferencedObject {
public:
    const char* m_name;                                         // +0x10
    hkArray<hkInt16, hkContainerHeapAllocator> m_parentIndices;  // +0x18
};

class hkbGeneratorPartitionInfo {
public:
    hkUint32 m_boneMask[8];          // +0x00
    hkUint32 m_partitionMask[1];     // +0x20
    hkInt16 m_numBones;              // +0x24
    hkInt16 m_numMaxPartitions;      // +0x26
};

class hkbGeneratorOutput {
public:
    enum StandardTracks {
        TRACK_WORLD_FROM_MODEL,
        TRACK_EXTRACTED_MOTION,
        TRACK_POSE,
        TRACK_FLOAT_SLOTS,
        TRACK_RIGID_BODY_RAGDOLL_CONTROLS,
        TRACK_RIGID_BODY_RAGDOLL_BLEND_TIME,
        TRACK_POWERED_RAGDOLL_CONTROLS,
        TRACK_POWERED_RAGDOLL_WORLD_FROM_MODEL_MODE,
        TRACK_KEYFRAMED_RAGDOLL_BONES,
        TRACK_KEYFRAME_TARGETS,
        TRACK_ANIMATION_BLEND_FRACTION,
        TRACK_ATTRIBUTES,
        TRACK_FOOT_IK_CONTROLS,
        TRACK_CHARACTER_CONTROLLER_CONTROL_DATA,
        TRACK_HAND_IK_CONTROLS_0,
        TRACK_HAND_IK_CONTROLS_1,
        TRACK_HAND_IK_CONTROLS_2,
        TRACK_HAND_IK_CONTROLS_3,
        TRACK_HAND_IK_CONTROLS_NON_BLENDABLE_0,
        TRACK_HAND_IK_CONTROLS_NON_BLENDABLE_1,
        TRACK_HAND_IK_CONTROLS_NON_BLENDABLE_2,
        TRACK_HAND_IK_CONTROLS_NON_BLENDABLE_3,
        TRACK_DOCKING_CONTROLS,
        TRACK_AI_CONTROL_CONTROLS_BLENDABLE,
        TRACK_AI_CONTROL_CONTROLS_NON_BLENDABLE,
        NUM_STANDARD_TRACKS
    };

    enum TrackFlags {
        TRACK_FLAG_ADDITIVE_POSE = 1,
        TRACK_FLAG_PALETTE = 2,
        TRACK_FLAG_SPARSE = 4,
        TRACK_FLAG_TRANSFORM = 8,
        TRACK_FLAG_INVALID = 0x10
    };

    struct TrackElementCounts {
        hkInt16 m_capacity;
        hkInt16 m_numData;
    };

    struct TrackHeader {
        TrackElementCounts m_counts;
        hkInt16 m_dataOffset;        // +0x04
        hkInt16 m_elementSizeBytes;  // +0x06
        hkReal m_onFraction;         // +0x08
        hkInt8 m_flags;              // +0x0c
        hkInt8 m_type;               // +0x0d
    };

    struct TrackMasterHeader {
        hkInt32 m_numBytes;   // +0x00
        hkInt32 m_numTracks;  // +0x04
        hkInt32 m_unused0;
        hkInt32 m_unused1;   // +0x08
    };

    struct Tracks {
        TrackMasterHeader m_masterHeader;  // +0x00
        TrackHeader m_trackHeaders[1];     // +0x10
    };

    bool isValid(int trackId) const {
        return (m_tracks->m_masterHeader.m_numTracks > trackId) &&
               !(m_tracks->m_trackHeaders[trackId].m_flags & TRACK_FLAG_INVALID);
    }

    // src: PC_PDB_2019 name and inferred track view layout
    class ConstTrack {
    public:
        const TrackHeader* m_header;
        const void* m_data;

        int getNumData() const { return m_header->m_counts.m_numData; }

        template <class T>
        const T* getData() const { return static_cast<const T*>(m_data); }
    };

    ConstTrack getTrack(int trackId) const {
        const TrackHeader& header = m_tracks->m_trackHeaders[trackId];
        const ConstTrack track = { &header, reinterpret_cast<const char*>(m_tracks) + header.m_dataOffset };
        return track;
    }

    int getNumPoseLocal() const { return getTrack(TRACK_POSE).getNumData(); }

    const hkQsTransformf* getPoseLocal() const { return getTrack(TRACK_POSE).getData<hkQsTransformf>(); }

    const hkReal* getBoneWeights() const { return reinterpret_cast<const hkReal*>(getPoseLocal() + getNumPoseLocal()); }

    const hkbGeneratorPartitionInfo& getPartitionInfo() const {
        return *reinterpret_cast<const hkbGeneratorPartitionInfo*>(getBoneWeights() +
                                                                   ((getNumPoseLocal() + 1 + 3) & ~3));
    }

    Tracks* m_tracks;     // +0x00
    bool m_deleteTracks;  // +0x08
};

class hkaSkeletonUtils {
public:
    static void transformLocalBoneToModelBone(int boneIndex, const hkInt16* parentIndices,
                                              const hkQsTransformf* poseLocal, hkQsTransformf& boneModelOut);
};

class hkbLodUtils {
public:
    static void transformLocalBoneToModelBone(int boneIndexIn, const hkbGeneratorOutput& output,
                                              const hkaSkeleton* skeleton, hkQsTransformf& boneModelOut);

private:
    static const hkQsTransformf& getLocalOrReferenceTransform(hkInt16 boneIndex, const hkQsTransformf* poseLocal,
                                                             int numPoseLocal, const hkReal* boneWeights,
                                                             const hkaSkeleton* skeleton,
                                                             const hkbGeneratorPartitionInfo& partitionInfo);
};

void hkbLodUtils::transformLocalBoneToModelBone(int boneIndexIn, const hkbGeneratorOutput& output,
                                                const hkaSkeleton* skeleton, hkQsTransformf& boneModelOut) {
    if (!output.isValid(hkbGeneratorOutput::TRACK_POSE)) return;

    const hkQsTransformf* poseLocal = output.getPoseLocal();
    const int numPoseLocal = output.getNumPoseLocal();
    const hkReal* boneWeights = output.getBoneWeights();
    const hkbGeneratorOutput::TrackElementCounts counts = output.getTrack(hkbGeneratorOutput::TRACK_POSE).m_header->m_counts;
    const hkbGeneratorPartitionInfo& partitionInfo = *reinterpret_cast<const hkbGeneratorPartitionInfo*>(
        reinterpret_cast<const hkReal*>(poseLocal + counts.m_numData) + ((numPoseLocal + 1 + 3) & ~3));

    if (1.0f == boneWeights[numPoseLocal] && partitionInfo.m_numMaxPartitions <= 0 && boneIndexIn < numPoseLocal) {
        hkaSkeletonUtils::transformLocalBoneToModelBone((hkInt16)boneIndexIn, skeleton->m_parentIndices.begin(),
                                                        poseLocal, boneModelOut);
        return;
    }

    const hkInt16 boneIndex = (hkInt16)boneIndexIn;
    boneModelOut = getLocalOrReferenceTransform(boneIndex, poseLocal, numPoseLocal, boneWeights, skeleton, partitionInfo);

    const hkInt16* parentIndices = skeleton->m_parentIndices.begin();
    for (hkInt16 parent = parentIndices[boneIndex]; parent >= 0; parent = parentIndices[parent]) {
        const hkQsTransformf& parentLocal =
            getLocalOrReferenceTransform(parent, poseLocal, numPoseLocal, boneWeights, skeleton, partitionInfo);
        boneModelOut.setMul(parentLocal, boneModelOut);
    }
}
}   // namespace ns_hkbLodUtils_transformLocalBoneToModelBone

// @f4 0x1418a6eb0  Havok/behavior/behavior/utils/hkbLodUtils.cpp:235
namespace ns_hkbLodUtils_getLocalOrReferenceTransform {
class hkaBone;

class hkaSkeleton : public hkReferencedObject
{
public:
    hkStringPtr m_name;
    hkArray<short, hkContainerHeapAllocator> m_parentIndices;
    hkArray<hkaBone, hkContainerHeapAllocator> m_bones;
    hkArray<hkQsTransformf, hkContainerHeapAllocator> m_referencePose;
};

int hkBitFieldBase_countOnes(const unsigned int* bits, int numBits);

class hkbGeneratorPartitionInfo
{
public:
    unsigned int m_boneMask[8];
    unsigned int m_partitionMask;
    short m_numBones;
    short m_numMaxPartitions;

    bool hasBone(int boneIndex) const
    {
        return ((m_boneMask[boneIndex >> 5] >> (boneIndex & 31)) & 1) != 0;
    }

    short getLocalBoneIndex(short boneIndex) const
    {
        return (boneIndex == 0) ? 0 : static_cast<short>(hkBitFieldBase_countOnes(m_boneMask, boneIndex));
    }
};

class hkbLodUtils
{
public:
    static const hkQsTransformf& getLocalOrReferenceTransform(short boneIndex,
        const hkQsTransformf* poseLocal, int numPoseLocal, const float* boneWeights,
        const hkaSkeleton* skeleton, const hkbGeneratorPartitionInfo& partitionInfo);
};

// src: PC_PDB_2019 0x1418a6eb0
const hkQsTransformf& hkbLodUtils::getLocalOrReferenceTransform(short boneIndex,
    const hkQsTransformf* poseLocal, int numPoseLocal, const float* boneWeights,
    const hkaSkeleton* skeleton, const hkbGeneratorPartitionInfo& partitionInfo)
{
    if (partitionInfo.m_numMaxPartitions > 0)
    {
        if (partitionInfo.hasBone(boneIndex))
        {
            const short poseIndex = partitionInfo.getLocalBoneIndex(boneIndex);
            return (boneWeights[poseIndex] > 0.0f) ? poseLocal[poseIndex] : skeleton->m_referencePose[boneIndex];
        }
        return skeleton->m_referencePose[boneIndex];
    }
    if (boneIndex < numPoseLocal)
    {
        return (boneWeights[boneIndex] > 0.0f) ? poseLocal[boneIndex] : skeleton->m_referencePose[boneIndex];
    }
    return skeleton->m_referencePose[boneIndex];
}
}   // namespace ns_hkbLodUtils_getLocalOrReferenceTransform
