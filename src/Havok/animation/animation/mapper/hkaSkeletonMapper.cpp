// Functions of Havok/animation/animation/mapper/hkaSkeletonMapper in the original source (src: PDB 1.10.155).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <windows.h>
#include <xmmintrin.h>
#include <cstdint>
#include <intrin.h>
#include "BSTArray.h"
#include "havok_base.h"
#include "shared/GameObject.h"
#include "shared/Handler.h"
#include "shared/ThreadData.h"
#include "shared/hkObj.h"
#include "types/hkLocalFrame.h"

// @f4 0x141873340  Havok/animation/animation/mapper/hkaSkeletonMapper.cpp:29
namespace ns_hkaSkeletonMapper_ctor_hkaSkeletonMapperData {
struct hkaSkeletonMapper;

struct hkaSkeletonMapper
{
    void* m0; // +0x0
    unsigned int m8; // +0x8
    uint8_t padc[0x4];
    unsigned char m10; // +0x10
};

extern unsigned char hkaSkeletonMapper_vftable[];
void hkaSkeletonMapperData_operator_assign(void*, void*);
void hkaSkeletonMapperData_ctor(void*, void*);

void* hkaSkeletonMapper_ctor(hkaSkeletonMapper* apArg1, void* mapping)
{
    apArg1->m8 = 0xffff0001;
    apArg1->m0 = hkaSkeletonMapper_vftable;
    hkaSkeletonMapperData_ctor(&apArg1->m10, mapping);
    hkaSkeletonMapperData_operator_assign(&apArg1->m10, mapping);
    return apArg1;
}
}   // namespace ns_hkaSkeletonMapper_ctor_hkaSkeletonMapperData

// @f4 0x141874120  Havok/animation/animation/mapper/hkaSkeletonMapper.cpp:286
namespace ns_hkaSkeletonMapper_mapPoseLocalSpace {
namespace hkaAnimationBinding
{
    enum BlendHint
    {
        BLEND_HINT_NONE = 0
    };
}


class hkaSkeletonMapper
{
public:
    void mapPoseLocalSpace(const hkQsTransformf* poseALocalSpace,
                           hkQsTransformf* poseBLocalSpaceInOut,
                           hkaAnimationBinding::BlendHint blendHint) const;
    void mapPoseLocalSpace(const hkQsTransformf* poseALocalSpace,
                           hkQsTransformf* poseBLocalSpaceInOut,
                           const short* a, const short* b,
                           hkaAnimationBinding::BlendHint blendHint,
                           const float* c, float* d) const;
};

// src: PC_PDB_2019 0x141874120
void hkaSkeletonMapper::mapPoseLocalSpace(const hkQsTransformf* poseALocalSpace,
                                          hkQsTransformf* poseBLocalSpaceInOut,
                                          hkaAnimationBinding::BlendHint blendHint) const
{
    mapPoseLocalSpace(poseALocalSpace, poseBLocalSpaceInOut,
                      (const short*)0, (const short*)0, blendHint,
                      (const float*)0, (float*)0);
}
}   // namespace ns_hkaSkeletonMapper_mapPoseLocalSpace

// @f4 0x141874270  Havok/animation/animation/mapper/hkaSkeletonMapper.cpp:832
namespace ns_hkaSkeletonMapper_mapPoseLocalSpace_hkArray {




class hkaAnimationBinding {
public:
    enum BlendHint {
        NORMAL = 0,
        ADDITIVE_DEPRECATED = 1,
        ADDITIVE = 2
    };
};


class hkaSkeletonMapperData {
public:
    uint8_t pad[176];
};

class hkaSkeletonMapper : public hkReferencedObject {
public:
    void mapPoseLocalSpace(
        const hkQsTransformf* poseALocalSpaceOriginal,
        hkQsTransformf* poseBLocalSpaceInOut,
        const hkArray<short, hkContainerHeapAllocator>& partitionIndicesA,
        hkaAnimationBinding::BlendHint blendHint,
        bool mapToFullPose,
        const float* weightsA,
        float* weightsBOut) const;

    hkaSkeletonMapperData m_mapping;

private:
    static void mapPoseLocalSpaceInternal(
        const hkaSkeletonMapperData& mapping,
        const hkQsTransformf* poseALocalSpaceOriginal,
        hkQsTransformf* poseBLocalSpaceInOut,
        const short* partitionIndicesA,
        const short* partitionIndicesB,
        const hkArray<short, hkContainerHeapAllocator>& partitionIndices,
        hkaAnimationBinding::BlendHint blendHint,
        bool mapToFullPose,
        const float* weightsA,
        float* weightsBOut);
};

// src: PC_PDB_2019 0x141874270
void hkaSkeletonMapper::mapPoseLocalSpace(
    const hkQsTransformf* poseALocalSpaceOriginal,
    hkQsTransformf* poseBLocalSpaceInOut,
    const hkArray<short, hkContainerHeapAllocator>& partitionIndicesA,
    hkaAnimationBinding::BlendHint blendHint,
    bool mapToFullPose,
    const float* weightsA,
    float* weightsBOut) const {
    mapPoseLocalSpaceInternal(
        m_mapping,
        poseALocalSpaceOriginal,
        poseBLocalSpaceInOut,
        nullptr,
        nullptr,
        partitionIndicesA,
        blendHint,
        mapToFullPose,
        weightsA,
        weightsBOut);
}
}   // namespace ns_hkaSkeletonMapper_mapPoseLocalSpace_hkArray

// @f4 0x1418742f0  Havok/animation/animation/mapper/hkaSkeletonMapper.cpp:873
namespace ns_hkaSkeletonMapper_mapPose_hkaPose {
struct hkaSkeletonMapper;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct hkaSkeletonMapper
{
    uint8_t pad0[0xb4];
    int m_mapping_m_mappingType; // +0xb4
    void mapPose(void* apArg2, void* apArg3, int apArg4);
};

struct Object2
{
    void* m0; // +0x0
};

struct Object3
{
    void* m0; // +0x0
};

struct Object4
{
    void* m0; // +0x0
};

struct Object5
{
    void* m0; // +0x0
};

void hkaSkeletonMapper_mapPose_hkQsTransformf(hkaSkeletonMapper*, void*, void*, void*, int);
void hkaSkeletonMapper_mapPoseLocalSpace(hkaSkeletonMapper*, void*, void*, int);
Object3* hkaPose_getSyncedPoseLocalSpace(void*);
Object2* hkaPose_getSyncedPoseModelSpace(void*, void*, void*, int);
Object5* hkaPose_accessSyncedPoseLocalSpace(void*);
Object4* hkaPose_accessSyncedPoseModelSpace(void*);

void hkaSkeletonMapper::mapPose(void* poseAIn, void* poseBInOut, int source)
{
    if (m_mapping_m_mappingType == 0)
    {
        Object2* result = (Object2*)(hkaPose_getSyncedPoseModelSpace(poseAIn, poseAIn, poseBInOut, source));
        void* value2 = result->m0;
        Object3* result2 = hkaPose_getSyncedPoseLocalSpace(poseBInOut);
        void* value4 = result2->m0;
        Object4* result3 = hkaPose_accessSyncedPoseModelSpace(poseBInOut);
        hkaSkeletonMapper_mapPose_hkQsTransformf(this, value2, value4, result3->m0, source);
    }
    else
    {
        if (m_mapping_m_mappingType == 1)
        {
            Object3* result5 = hkaPose_getSyncedPoseLocalSpace(poseAIn);
            void* value8 = result5->m0;
            Object5* result6 = hkaPose_accessSyncedPoseLocalSpace(poseBInOut);
            hkaSkeletonMapper_mapPoseLocalSpace(this, value8, result6->m0, 0);
        }
    }
}
}   // namespace ns_hkaSkeletonMapper_mapPose_hkaPose

// @f4 0x1418743a0  Havok/animation/animation/mapper/hkaSkeletonMapper.cpp:903
namespace ns_hkaSkeletonMapper_mapExtractedMotion {
struct hkaSkeletonMapper;

struct hkaSkeletonMapper
{
    uint8_t pad0[0x80];
    unsigned char m80; // +0x80
    uint8_t pad81[0x33];
    int mb4; // +0xb4
    void mapExtractedMotion(void* apArg2, void* apArg3);
};

void hkaSkeletonMapper_setMulWithScaling(int, void*, void*, void*);

void hkaSkeletonMapper::mapExtractedMotion(void* deltaMotionIn, void* deltaMotionOut)
{
    hkaSkeletonMapper_setMulWithScaling(mb4, deltaMotionOut, &m80, deltaMotionIn);
}
}   // namespace ns_hkaSkeletonMapper_mapExtractedMotion

// @f4 0x1418747c0  Havok/animation/animation/mapper/hkaSkeletonMapper.cpp:1317
void hkaSkeletonMapper_combineSparsePoseWithFullPose();

void hkaSkeletonMapper_combinedPoseFromAdditivePoseAndReferencePose(void)
{
    hkaSkeletonMapper_combineSparsePoseWithFullPose();
    return;
}

// @f4 0x1418747d0  Havok/animation/animation/mapper/hkaSkeletonMapper.cpp:1336
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("g_vectorfConstants")
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
namespace ns_hkaSkeletonMapper_additivePoseFromCombinedPoseAndReferencePose {
#define HK_DISABLE_MATH_CONSTRUCTORS
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatHalf hkMath_hkSse_floatHalf
#define g_vectorfConstants g_vectorfConstants_2

class hkaAnimationBinding {
public:
    enum BlendHint { NORMAL = 0, ADDITIVE_DEPRECATED = 1, ADDITIVE = 2 };
};

class hkaSkeletonMapper {
public:
    static void combineSparsePoseWithFullPose(const hkQsTransformf* combinedPose, const hkQsTransformf* referencePose,
                                              const hkInt16* boneToTrackIndices, int startBoneIndex, int numBones,
                                              hkaAnimationBinding::BlendHint additiveHint, hkQsTransformf* poseOut);
    static void additivePoseFromCombinedPoseAndReferencePose(const hkQsTransformf* combinedPose,
                                                             const hkQsTransformf* referencePose,
                                                             const hkInt16* boneToTrackIndices, int startBoneIndex,
                                                             int numBones, hkaAnimationBinding::BlendHint additiveHint,
                                                             hkQsTransformf* additivePoseOut);
};

// src: PC_PDB_2019 0x1418747d0
void hkaSkeletonMapper::additivePoseFromCombinedPoseAndReferencePose(const hkQsTransformf* combinedPose,
                                                                     const hkQsTransformf* referencePose,
                                                                     const hkInt16* boneToTrackIndices,
                                                                     int startBoneIndex, int numBones,
                                                                     hkaAnimationBinding::BlendHint additiveHint,
                                                                     hkQsTransformf* additivePoseOut) {
    hkQsTransformf* inverseReference = hkAllocateStack<hkQsTransformf>(numBones);
    for (int i = 0; i < numBones; i++) {
        const hkQsTransformf& reference = referencePose[startBoneIndex + i];
        hkQsTransformf& inverse = inverseReference[i];
        hkVector4f& translation = inverse.m_translation;
        translation.setRotatedInverseDir(reference.m_rotation, reference.m_translation);
        translation.setNeg<4>(translation);
        inverse.m_rotation.setInverse(reference.m_rotation);
        inverse.m_scale.setReciprocal(reference.m_scale);
        inverse.m_scale.zeroComponent<3>();
    }
    combineSparsePoseWithFullPose(combinedPose, inverseReference, boneToTrackIndices, 0, numBones, additiveHint,
                                  additivePoseOut);
    hkDeallocateStack(inverseReference, numBones);
}
}   // namespace ns_hkaSkeletonMapper_additivePoseFromCombinedPoseAndReferencePose
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("g_vectorfConstants")
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")

// @f4 0x1418749d0  Havok/animation/animation/mapper/hkaSkeletonMapper.cpp:1259
namespace ns_hkaSkeletonMapper_combineSparsePoseWithFullPose {
// src: PC_PDB_2019 0x1418749d0
// The animation classes below are minimal stand-ins for the types this unit
// needs; only the members and signatures used here are declared.

namespace hkaAnimationBinding
{
    enum BlendHint
    {
        BLEND_HINT_NONE = 0,
        BLEND_HINT_ADDITIVE = 1,
        BLEND_HINT_ADDITIVE_SEQUENTIAL = 2
    };
}

class hkaAdditiveAnimationUtility
{
public:
    static void applyAdditiveTransform(hkQsTransformf const& reference,
                                       hkQsTransformf const& delta,
                                       hkaAnimationBinding::BlendHint hint,
                                       hkQsTransformf& result);
};

class hkaSkeletonMapper
{
public:
    static void combineSparsePoseWithFullPose(
        hkQsTransformf const* sparsePose,
        hkQsTransformf const* fullPose,
        short const* sparsePoseBoneToTrackIndices,
        int startBoneIndex,
        int numBones,
        hkaAnimationBinding::BlendHint additiveHint,
        hkQsTransformf* sparseMulFull_sparseOut);
};

void hkaSkeletonMapper::combineSparsePoseWithFullPose(
    hkQsTransformf const* sparsePose,
    hkQsTransformf const* fullPose,
    short const* sparsePoseBoneToTrackIndices,
    int startBoneIndex,
    int numBones,
    hkaAnimationBinding::BlendHint additiveHint,
    hkQsTransformf* sparseMulFull_sparseOut)
{
    if (!sparsePoseBoneToTrackIndices)
    {
        for (int i = 0; i < numBones; ++i)
        {
            hkaAdditiveAnimationUtility::applyAdditiveTransform(
                fullPose[startBoneIndex + i], sparsePose[i], additiveHint,
                sparseMulFull_sparseOut[i]);
        }
    }
    else
    {
        hkQsTransformf trackTransform;
        for (int i = 0; i < numBones; ++i)
        {
            const short index = sparsePoseBoneToTrackIndices[i];
            if (index >= 0)
            {
                trackTransform = sparsePose[index];
                hkaAdditiveAnimationUtility::applyAdditiveTransform(
                    fullPose[i], trackTransform, additiveHint,
                    sparseMulFull_sparseOut[index]);
            }
        }
    }
}
}   // namespace ns_hkaSkeletonMapper_combineSparsePoseWithFullPose

// @f4 0x1418753e0  Havok/animation/animation/mapper/hkaSkeletonMapper.cpp:1080
namespace ns_hkaSkeletonMapper_checkTransform {
// src: PC_PDB_2019 0x1418753e0
class hkaSkeletonMapperData
{
public:
    enum MappingType : int;
};

// src: PC_PDB_2019 0x1418753e0
class hkaSkeletonMapper
{
public:
    static bool checkTransform(hkaSkeletonMapperData::MappingType type, const hkQsTransformf& q);
};

extern "C" const float real_3a83126f;

// src: PC_PDB_2019 0x1418753e0
bool hkaSkeletonMapper::checkTransform(hkaSkeletonMapperData::MappingType, const hkQsTransformf& q)
{
    if (!q.getRotation().isOk(real_3a83126f))
        return false;

    if (!q.getTranslation().isOk<3>())
        return false;

    const hkQuadFloat32& scale = q.getScale().getQuad();
    const hkUint8 xyzMask = hkVector4ComparisonMask::MASK_XYZ;
    const hkUint8 ordered =
        static_cast<hkUint8>(_mm_movemask_ps(_mm_cmpord_ps(scale, scale)) & xyzMask);
    const hkBool32 scaleIsOk = ordered == xyzMask;
    return scaleIsOk;
}
}   // namespace ns_hkaSkeletonMapper_checkTransform

// @f4 0x141876e40  Havok/animation/animation/mapper/hkaSkeletonMapper.cpp:1106
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
// src: PDB facts (Mathisto, PC_PDB_2019 dev build) via Geiger-1 hklayout
// Layout header for hkaSkeletonMapper::setMulWithScaling (0x141876e40, 158 bytes). Inline this text into the source; keep the shared include.
//
// decorated:  ?setMulWithScaling@hkaSkeletonMapper@@CAXW4MappingType@hkaSkeletonMapperData@@AEAVhkQsTransformf@@AEBV4@2@Z
// signature:  private: static void __cdecl hkaSkeletonMapper::setMulWithScaling(enum hkaSkeletonMapperData::MappingType,class hkQsTransformf &,class hkQsTransformf const &,class hkQsTransformf const &)
// params:     hkaSkeletonMapperData::MappingType type, hkQsTransformf & dst, hkQsTransformf const & map, hkQsTransformf const & src
// locals:     (none)  (names only: the PDB facts carry no local types)
// inlined:    (none recorded)
// lines:      7 statement groups from the dev PDB line table (1.10.155 rva 0x1876e30, identical)
//   +0x00..+0x03 hkaskeletonmapper.cpp:1106  1 ins
//   +0x04..+0x17 hkaskeletonmapper.cpp:1110  5 ins
//   +0x18..+0x8b hkaskeletonmapper.cpp:1113  34 ins
//   +0x8c..+0x90 hkaskeletonmapper.cpp:1116  1 ins
//   +0x91..+0x94 hkaskeletonmapper.cpp:1117  1 ins
//   +0x95..+0x98 hkaskeletonmapper.cpp:1116  1 ins
//   +0x99..+0x9d hkaskeletonmapper.cpp:1117  2 ins
//   statement order: 1106 1110 1113 1116 1117 1116 1117
// NOTE:       hkArray growth: the prelude's pushBack/reserve name hkContainerHeapAllocator::s_alloc (game: hkContainerHeapAllocator_s_alloc). On 2026-11-28
//             the checker showed that lea as an unnamed [rip] row with s_alloc, with extern hkContainerHeapAllocator::Allocator hkContainerHeapAllocator_s_alloc
//             and with a byte-array cast alike (one row each time); pushBack and an explicit _reserveMore + pushBackUnchecked gave the same code.
//             Index with a[(int)i] (operator[]), not a.begin()[i]: on 141755c00 begin() moved the address math (5 rows -> 15).
// object:     hkaSkeletonMapper.obj  (module hkaSkeletonMapper.obj, compiler 17.0.61030.0, build_diff identical, tier high)
// source:     Havok/Animation/Animation/Mapper/hkaSkeletonMapper.cpp
// flags:      -Zi -W4 -WX- -Ox -Ob1 -Oi -Ot -GF -Gm- -MD -GS- -fp:fast -Zc:wchar_t -Zc:forScope -GR -YuAnimation/Animation/hkaAnimation.h -Gd -TP
// NOTE:       this unit is /fp:fast WITHOUT /EHsc (no C++ exception handling): check with those flags
// defines:    _WINDOWS WIN32 _WIN32 NDEBUG _LIB _ALLOW_ITERATOR_DEBUG_LEVEL_MISMATCH HK_DISABLE_MATH_CONSTRUCTORS HK_DISABLE_OLD_VECTOR4_INTERFACE HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION HK_DISABLE_MIXED_FLOAT_DOUBLE_OPERATORS HK_ANIMATION_BUILD _UNICODE UNICODE
// class hdr:  havok/source/animation/animation/mapper/hkaskeletonmapper.h:23
// types:      9 defined here, 1 forward-declared, 1 enums
// enums:      hkaSkeletonMapperData::MappingType (no class record: taken as enums, 4 bytes; enumerators not in the facts)
// Every field below is at its PDB offset; the checks at the end generate no code.

#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS   // as the unit was built
#endif

class hkaBone;
class hkaSkeleton;
class hkaSkeletonMapper;
class hkaSkeletonMapperData;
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
private:
    static void setMulWithScaling(hkaSkeletonMapperData::MappingType type, hkQsTransformf & dst, hkQsTransformf const & map, hkQsTransformf const & src);   // the target
public:
    hkaSkeletonMapperData m_mapping;   // 0x10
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
typedef hkaSkeletonMapper hkl_t0;
typedef char hkl_size0[sizeof(hkl_t0) == 192 ? 1 : -1];
typedef char hkl_off0_m_mapping[offsetof(hkl_t0, m_mapping) == 16 ? 1 : -1];
typedef hkaSkeletonMapperData hkl_t1;
typedef char hkl_size1[sizeof(hkl_t1) == 176 ? 1 : -1];
typedef char hkl_off1_m_skeletonA[offsetof(hkl_t1, m_skeletonA) == 0 ? 1 : -1];
typedef char hkl_off1_m_skeletonB[offsetof(hkl_t1, m_skeletonB) == 8 ? 1 : -1];
typedef char hkl_off1_m_partitionMap[offsetof(hkl_t1, m_partitionMap) == 16 ? 1 : -1];
typedef char hkl_off1_m_simpleMappingPartitionRanges[offsetof(hkl_t1, m_simpleMappingPartitionRanges) == 32 ? 1 : -1];
typedef char hkl_off1_m_chainMappingPartitionRanges[offsetof(hkl_t1, m_chainMappingPartitionRanges) == 48 ? 1 : -1];
typedef char hkl_off1_m_simpleMappings[offsetof(hkl_t1, m_simpleMappings) == 64 ? 1 : -1];
typedef char hkl_off1_m_chainMappings[offsetof(hkl_t1, m_chainMappings) == 80 ? 1 : -1];
typedef char hkl_off1_m_unmappedBones[offsetof(hkl_t1, m_unmappedBones) == 96 ? 1 : -1];
typedef char hkl_off1_m_extractedMotionMapping[offsetof(hkl_t1, m_extractedMotionMapping) == 112 ? 1 : -1];
typedef char hkl_off1_m_keepUnmappedLocal[offsetof(hkl_t1, m_keepUnmappedLocal) == 160 ? 1 : -1];
typedef char hkl_off1_m_mappingType[offsetof(hkl_t1, m_mappingType) == 164 ? 1 : -1];
typedef hkaSkeleton hkl_t2;
typedef char hkl_size2[sizeof(hkl_t2) == 136 ? 1 : -1];
typedef char hkl_off2_m_name[offsetof(hkl_t2, m_name) == 16 ? 1 : -1];
typedef char hkl_off2_m_parentIndices[offsetof(hkl_t2, m_parentIndices) == 24 ? 1 : -1];
typedef char hkl_off2_m_bones[offsetof(hkl_t2, m_bones) == 40 ? 1 : -1];
typedef char hkl_off2_m_referencePose[offsetof(hkl_t2, m_referencePose) == 56 ? 1 : -1];
typedef char hkl_off2_m_referenceFloats[offsetof(hkl_t2, m_referenceFloats) == 72 ? 1 : -1];
typedef char hkl_off2_m_floatSlots[offsetof(hkl_t2, m_floatSlots) == 88 ? 1 : -1];
typedef char hkl_off2_m_localFrames[offsetof(hkl_t2, m_localFrames) == 104 ? 1 : -1];
typedef char hkl_off2_m_partitions[offsetof(hkl_t2, m_partitions) == 120 ? 1 : -1];
typedef hkaBone hkl_t3;
typedef char hkl_size3[sizeof(hkl_t3) == 16 ? 1 : -1];
typedef char hkl_off3_m_name[offsetof(hkl_t3, m_name) == 0 ? 1 : -1];
typedef char hkl_off3_m_lockTranslation[offsetof(hkl_t3, m_lockTranslation) == 8 ? 1 : -1];
typedef hkaSkeleton::LocalFrameOnBone hkl_t4;
typedef char hkl_size4[sizeof(hkl_t4) == 16 ? 1 : -1];
typedef char hkl_off4_m_localFrame[offsetof(hkl_t4, m_localFrame) == 0 ? 1 : -1];
typedef char hkl_off4_m_boneIndex[offsetof(hkl_t4, m_boneIndex) == 8 ? 1 : -1];
typedef hkaSkeleton::Partition hkl_t5;
typedef char hkl_size5[sizeof(hkl_t5) == 16 ? 1 : -1];
typedef char hkl_off5_m_name[offsetof(hkl_t5, m_name) == 0 ? 1 : -1];
typedef char hkl_off5_m_startBoneIndex[offsetof(hkl_t5, m_startBoneIndex) == 8 ? 1 : -1];
typedef char hkl_off5_m_numBones[offsetof(hkl_t5, m_numBones) == 10 ? 1 : -1];
typedef hkaSkeletonMapperData::PartitionMappingRange hkl_t6;
typedef char hkl_size6[sizeof(hkl_t6) == 8 ? 1 : -1];
typedef char hkl_off6_m_startMappingIndex[offsetof(hkl_t6, m_startMappingIndex) == 0 ? 1 : -1];
typedef char hkl_off6_m_numMappings[offsetof(hkl_t6, m_numMappings) == 4 ? 1 : -1];
typedef hkaSkeletonMapperData::SimpleMapping hkl_t7;
typedef char hkl_size7[sizeof(hkl_t7) == 64 ? 1 : -1];
typedef char hkl_off7_m_boneA[offsetof(hkl_t7, m_boneA) == 0 ? 1 : -1];
typedef char hkl_off7_m_boneB[offsetof(hkl_t7, m_boneB) == 2 ? 1 : -1];
typedef char hkl_off7_m_aFromBTransform[offsetof(hkl_t7, m_aFromBTransform) == 16 ? 1 : -1];
typedef hkaSkeletonMapperData::ChainMapping hkl_t8;
typedef char hkl_size8[sizeof(hkl_t8) == 112 ? 1 : -1];
typedef char hkl_off8_m_startBoneA[offsetof(hkl_t8, m_startBoneA) == 0 ? 1 : -1];
typedef char hkl_off8_m_endBoneA[offsetof(hkl_t8, m_endBoneA) == 2 ? 1 : -1];
typedef char hkl_off8_m_startBoneB[offsetof(hkl_t8, m_startBoneB) == 4 ? 1 : -1];
typedef char hkl_off8_m_endBoneB[offsetof(hkl_t8, m_endBoneB) == 6 ? 1 : -1];
typedef char hkl_off8_m_startAFromBTransform[offsetof(hkl_t8, m_startAFromBTransform) == 16 ? 1 : -1];
typedef char hkl_off8_m_endAFromBTransform[offsetof(hkl_t8, m_endAFromBTransform) == 64 ? 1 : -1];

void hkaSkeletonMapper::setMulWithScaling(hkaSkeletonMapperData::MappingType type, hkQsTransformf& dst, const hkQsTransformf& map, const hkQsTransformf& src)
{
	dst.m_translation.setAddMul(map.m_translation, src.m_translation, map.m_scale);
	dst.m_rotation.setMul(map.m_rotation, src.m_rotation);
	dst.m_scale = src.m_scale;
}

#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141876ef0  Havok/animation/animation/mapper/hkaSkeletonMapper.cpp:47
// src: PC_PDB_2019 0x141876ef0
// Normalizes two vectors (xyz) with one inverse square root.
void normalize3TwoAtOnce(hkVector4f& a, hkVector4f& b)
{
	hkVector4f lenSq;
	lenSq.setAll(a.lengthSquared<3>());
	lenSq.setXYZ_W(lenSq, b.lengthSquared<3>());
	hkVector4f invLen;
	invLen.setSqrtInverse<HK_ACC_23_BIT, HK_SQRT_SET_ZERO>(lenSq);
	a.mul(invLen.getComponent<0>());
	b.mul(invLen.getComponent<3>());
}

// @f4 0x141876f90  Havok/animation/animation/mapper/hkaSkeletonMapper.cpp:64
// src: PDB 1.10.155 (names and layouts of this function and its classes)

int getBoneIndexFromPartition(bool mapToFullPose, int boneIndex, int partitionStartIndex, int offset)
{
    if (mapToFullPose)
        return boneIndex;
    return offset + boneIndex - partitionStartIndex;
}

// @f4 0x141876fb0  Havok/common/base/math/functions/sse/hkssemathfuncs.inl:823
namespace ns_hkMath_max2_short_short {
namespace hkMath {

// Returns the larger of the two values, converted to the first argument's type.
template <typename T1, typename T2> T1 max2(T1 x, T2 y) // src: PC_PDB_2019 0x141876fb0
{
    return x > y ? x : static_cast<T1>(y);
}

template short max2<short, short>(short x, short y);

} // namespace hkMath
}   // namespace ns_hkMath_max2_short_short

// @f4 0x141876fc0  Havok/common/base/memory/allocator/hkMemoryAllocator.h:187
namespace ns_hkMemoryAllocator_bufAlloc_hkaSkeletonMapperData_ChainMapping {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

struct ChainMapping
{
    uint8_t unknown000[0x70];
};

struct hkMemoryAllocator
{
    virtual void unknown000();
    virtual void blockAlloc();
    virtual void blockFree();
    virtual void* bufAlloc(int& size);
};

ChainMapping* hkMemoryAllocator_bufAlloc_hkaSkeletonMapperData_ChainMapping(hkMemoryAllocator* object, int& reqNumInOut)
{
    int bytes = reqNumInOut * 0x70;
    void* memory = object->bufAlloc(bytes);
    reqNumInOut = bytes / 0x70;
    return static_cast<ChainMapping*>(memory);
}
}   // namespace ns_hkMemoryAllocator_bufAlloc_hkaSkeletonMapperData_ChainMapping

// @f4 0x141877010  Havok/common/base/memory/allocator/hkMemoryAllocator.h:187
namespace ns_hkMemoryAllocator_bufAlloc_hkaSkeletonMapperData_PartitionMappingRange {
struct hkMemoryAllocator {
    virtual void unk00();
    virtual void blockAlloc();
    virtual void blockFree();
    virtual void* allocate(uint32_t* size);
};

void* hkMemoryAllocator_bufAlloc_hkaSkeletonMapperData_PartitionMappingRange(hkMemoryAllocator* allocator, uint32_t* reqNumInOut)
{
    uint32_t bytes = *reqNumInOut << 3;
    void* result = allocator->allocate(&bytes);
    *reqNumInOut = (int)bytes / 8;
    return result;
}
}   // namespace ns_hkMemoryAllocator_bufAlloc_hkaSkeletonMapperData_PartitionMappingRange

// @f4 0x141877050  Havok/common/base/memory/allocator/hkMemoryAllocator.h:187
namespace ns_hkMemoryAllocator_bufAlloc_hkaSkeletonMapperData_SimpleMapping {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

struct hkaSkeletonMapperData {
    struct SimpleMapping {
        uint8_t unknown000[1];
    };
};

struct hkMemoryAllocator {
    virtual void* unknown000(unsigned int);
    virtual void* blockAlloc(int);
    virtual void blockFree(void*, int);
    virtual void* bufAlloc(int&);
    virtual void bufFree(void*, int);
    virtual void* bufRealloc(void*, int, int&);
    virtual void blockAllocBatch(void**, int, int);
    virtual void blockFreeBatch(void**, int, int);
    virtual void getMemoryStatistics(void*);
    virtual int getAllocatedSize(const void*, int);
    virtual void resetPeakMemoryStatistics();
    virtual void* getExtendedInterface();
};

hkaSkeletonMapperData::SimpleMapping* hkMemoryAllocator_bufAlloc_hkaSkeletonMapperData_SimpleMapping(hkMemoryAllocator* object, int& reqNumInOut)
{
    int n = reqNumInOut * 64;
    void* memory = object->bufAlloc(n);
    reqNumInOut = n / 64;
    return (hkaSkeletonMapperData::SimpleMapping*)memory;
}
}   // namespace ns_hkMemoryAllocator_bufAlloc_hkaSkeletonMapperData_SimpleMapping

// @f4 0x141877150  Havok/common/base/memory/router/hkMemoryRouter.h:372
namespace ns_hkAllocateStack_hkaSkeleton_Partition {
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

void* hkAllocateStack_hkaSkeleton_Partition(int n)
{
    hkLifoAllocator* stack = (hkLifoAllocator*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    return stack->fastBlockAlloc(n * 16);
}
}   // namespace ns_hkAllocateStack_hkaSkeleton_Partition

// @f4 0x1418771a0  Havok/common/base/memory/router/hkMemoryRouter.h:385
namespace ns_hkDeallocateStack_hkaSkeleton_Partition {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern unsigned long hkMemoryRouter_s_memoryRouter;  // hkMemoryRouter::s_memoryRouter (the TLS slot)

void hkLifoAllocator_slowBlockFree(void* allocator, void* p, int numBytes);  // hkLifoAllocator::slowBlockFree


struct Partition {
    char bytes[0x10];
};

// src: PC_PDB_2019 0x1418771a0 (hkDeallocateStack<hkaSkeleton::Partition>)
// Frees a stack (LIFO) allocation of n elements: pops it when it is the top block, otherwise the slow path.
void hkDeallocateStack_hkaSkeleton_Partition(Partition* ptr, int n)
{
    int numBytes = (n * (int)sizeof(Partition) + 127) & ~127;
    ((hkLifoAllocator*)TlsGetValue(hkMemoryRouter_s_memoryRouter))->fastBlockFree(ptr, numBytes);
}
}   // namespace ns_hkDeallocateStack_hkaSkeleton_Partition

// @f4 0x141877210  Havok/common/base/container/localarray/hklocalarray.h:35
namespace ns_hkLocalArray_hkaSkeleton_Partition_ctor {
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

    template <class T> friend struct hkLocalArray;
};

struct hkaSkeleton { struct Partition { char data[16]; }; };

template <class T>
struct hkLocalArray
{
    hkLocalArray(int capacity);

    T* m_data;           // 0x00
    int m_size;                             // 0x08
    int m_capacityAndFlags;                 // 0x0c
    T* m_localMemory;    // 0x10
    int m_initialCapacity;                  // 0x18
};

// src: PC_PDB_2019 0x141877210
template <>
hkLocalArray<hkaSkeleton::Partition>::hkLocalArray(int capacity)
{
    m_capacityAndFlags = 0x80000000;
    m_initialCapacity = capacity;
    m_data = 0;
    m_size = 0;
    void* memory = 0;
    if (capacity != 0)
    {
        hkLifoAllocator* allocator = (hkLifoAllocator*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
        int bytes = (capacity * (int)sizeof(hkaSkeleton::Partition) + 127) & ~127;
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
    m_data = (hkaSkeleton::Partition*)memory;
    m_localMemory = (hkaSkeleton::Partition*)memory;
    m_capacityAndFlags = capacity | 0x80000000;
}
}   // namespace ns_hkLocalArray_hkaSkeleton_Partition_ctor

// @f4 0x141877290  Havok/common/base/container/localarray/hklocalarray.h:54
namespace ns_hkLocalArray_hkaSkeleton_Partition_dtor {

struct Partition
{
    hkStringPtr m_name;
    void* m_unused;
};

struct LocalArray
{
    Partition* m_data;             // +0x00
    int m_size;                    // +0x08
    int m_capacity;                // +0x0c
    Partition* m_localMemory;      // +0x10
    int m_initialCapacity;         // +0x18
    char m_pad1c[4];
};

class hkLifoAllocator
{
public:
    void* m_vtable;
    char m_pad08[8];
    int m_blockSize;          // +0x10
    char m_pad14[4];
    void* m_top;              // +0x18
    char m_pad20[8];
    void* m_block;            // +0x28

protected:
    void slowBlockFree(void* p, int size);
    friend void hkLocalArray_hkaSkeleton_Partition_dtor(LocalArray* self, int dummy);
};

extern "C" __declspec(dllimport) void* TlsGetValue(unsigned long dwTlsIndex);
extern unsigned long hkMemoryRouter_s_memoryRouter;
extern void* hkContainerHeapAllocator_s_alloc;

// src: PC_PDB_2019 0x141877290
void hkLocalArray_hkaSkeleton_Partition_dtor(LocalArray* self, int dummy)
{
    Partition* data = self->m_data;

    if (self->m_localMemory == data)
    {
        for (int i = self->m_size - 1; i >= 0; --i)
            data[i].m_name.~hkStringPtr();
        self->m_size = 0;
    }

    void* local = self->m_localMemory;
    const int blockSize = ((self->m_initialCapacity * 16) + 127) & ~127;
    hkLifoAllocator* tls = (hkLifoAllocator*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    const int allocSize = (blockSize + 15) & ~15;

    if (blockSize <= tls->m_blockSize &&
        (char*)local + allocSize == tls->m_top &&
        tls->m_block != local)
    {
        tls->m_top = local;
    }
    else
    {
        tls->slowBlockFree(local, allocSize);
    }

    int n = self->m_size - 1;
    Partition* heap = self->m_data;
    if (n >= 0)
    {
        for (; n >= 0; --n)
            heap[n].m_name.~hkStringPtr();
    }

    int cap = self->m_capacity;
    self->m_size = 0;
    if (cap >= 0)
    {
        void* block = self->m_data;
        int bytes = (cap & 0x3fffffff) * 16;
        reinterpret_cast<hkMemoryAllocator*>((void*)&hkContainerHeapAllocator_s_alloc)->bufFree(block, bytes);
    }

    self->m_data = 0;
    self->m_capacity = 0x80000000;
}
}   // namespace ns_hkLocalArray_hkaSkeleton_Partition_dtor

// @f4 0x141877390  Havok/animation/animation/mapper/hkaSkeletonMapper.h:27
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

void hkaSkeletonMapper_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}

// @f4 0x1418773e0  Havok/common/base/container/array/hkarray.inl:583
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hkArray_operator_assign_ChainMapping {
// permuter: matched under flags: /O2 /GS- /MD /GR /fp:fast
#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS
#endif

class hkaSkeletonMapperData
{
public:
    struct ChainMapping
    {
        short m_startBoneA;
        short m_endBoneA;
        short m_startBoneB;
        short m_endBoneB;
        hkQsTransformf m_startAFromBTransform;
        hkQsTransformf m_endAFromBTransform;
    };
};

struct ChainMappingArray : hkArray<hkaSkeletonMapperData::ChainMapping, hkContainerHeapAllocator>
{
    int getCapFlags() const { return static_cast<int>(m_capacityAndFlags); }
    void setCapFlags(int v) { m_capacityAndFlags = v; }
    int getSizeVal() const { return static_cast<uint32_t>(m_size); }
    void setSizeVal(int v) { m_size = v; }
    hkaSkeletonMapperData::ChainMapping* getDataPtr() { return m_data; }
    const hkaSkeletonMapperData::ChainMapping* getDataPtr() const { return m_data; }
    void setDataPtr(hkaSkeletonMapperData::ChainMapping* p) { m_data = p; }
};

// src: PC_PDB_2019 0x1418773e0
hkArray<hkaSkeletonMapperData::ChainMapping, hkContainerHeapAllocator>& hkArray_operator_assign_hkaSkeletonMapperData(
    hkArray<hkaSkeletonMapperData::ChainMapping, hkContainerHeapAllocator>* self,
    const hkArray<hkaSkeletonMapperData::ChainMapping, hkContainerHeapAllocator>& a)
{
    ChainMappingArray* dstArr = static_cast<ChainMappingArray*>(self);
    int capAndFlags = dstArr->getCapFlags();
    const ChainMappingArray& srcArr = static_cast<const ChainMappingArray&>(a);
    int cap = 0x3fffffff & capAndFlags;
    if (cap < srcArr.getSizeVal())
    {
        hkMemoryAllocator& alloc = hkContainerHeapAllocator::s_alloc;
        if ((capAndFlags & static_cast<int>(0x80000000)) == 0)
        {
            alloc.bufFree(dstArr->getDataPtr(), cap * static_cast<int>(sizeof(hkaSkeletonMapperData::ChainMapping)));
        }
        int reqBytes = srcArr.getSizeVal() * static_cast<int>(sizeof(hkaSkeletonMapperData::ChainMapping));
        dstArr->setDataPtr(static_cast<hkaSkeletonMapperData::ChainMapping*>(alloc.bufAlloc(reqBytes)));
        dstArr->setCapFlags(reqBytes / static_cast<int>(sizeof(hkaSkeletonMapperData::ChainMapping)));
    }
    int n = srcArr.getSizeVal();
    dstArr->setSizeVal(n);
    const hkaSkeletonMapperData::ChainMapping* src = srcArr.getDataPtr();
    hkaSkeletonMapperData::ChainMapping* dst = dstArr->getDataPtr();
    for (int i = 0; n > i; ++i)
    {
        hkaSkeletonMapperData::ChainMapping& d = dst[i];
        const hkaSkeletonMapperData::ChainMapping& s = src[i];
        d.m_startBoneA = s.m_startBoneA;
        d.m_endBoneA = s.m_endBoneA;
        d.m_startBoneB = s.m_startBoneB;
        d.m_endBoneB = s.m_endBoneB;
        dst[i].m_startAFromBTransform = src[i].m_startAFromBTransform;
        dst[i].m_endAFromBTransform = src[i].m_endAFromBTransform;
    }
    return *self;
}
}   // namespace ns_hkArray_operator_assign_ChainMapping
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141877510  Havok/common/base/container/array/hkarray.inl:583
namespace ns_hkArray_operator_assign_PartitionMappingRange {

extern "C" {
    extern char hkContainerHeapAllocator_s_alloc[];
}

struct hkArray {
    void** m_data;
    int m_size;
    int m_capacityAndFlags;

    hkArray& operator=(const hkArray& a);
};

// src: PC_PDB_2019 0x141877510
hkArray& hkArray::operator=(const hkArray& a) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < a.m_size) {
        if (m_capacityAndFlags >= 0) {
            ((hkMemoryAllocator*)hkContainerHeapAllocator_s_alloc)->bufFree(m_data, cap * (int)sizeof(void*));
        }
        int req = a.m_size * (int)sizeof(void*);
        m_data = (void**)((hkMemoryAllocator*)hkContainerHeapAllocator_s_alloc)->bufAlloc(req);
        m_capacityAndFlags = req / (int)sizeof(void*);
    }
    int n = a.m_size;
    m_size = n;
    void** dst = m_data;
    void** src = a.m_data;
    for (int i = 0; i < n; ++i) {
        dst[i] = src[i];
    }
    return *this;
}
}   // namespace ns_hkArray_operator_assign_PartitionMappingRange

// @f4 0x1418775c0  Havok/common/base/container/array/hkarray.inl:583
namespace ns_hkArray_operator_assign_SimpleMapping {

extern char hkContainerHeapAllocator_s_alloc[];


namespace hkaSkeletonMapperData
{
struct __declspec(align(16)) SimpleMapping
{
    int16_t m_boneA;
    int16_t m_boneB;
    hkQsTransformf m_aFromBTransform;
};
}



template <class T, class Allocator>
class hkArray : public hkArrayBase<T>
{
public:
    hkArray& operator=(const hkArray& a);
};

// src: PC_PDB_2019 0x1418775c0
template <>
hkArray<hkaSkeletonMapperData::SimpleMapping, hkContainerHeapAllocator>&
hkArray<hkaSkeletonMapperData::SimpleMapping, hkContainerHeapAllocator>::operator=(const hkArray& a)
{
    int capacity = m_capacityAndFlags & CAPACITY_MASK;
    if (capacity < a.m_size)
    {
        hkMemoryAllocator& alloc = *reinterpret_cast<hkMemoryAllocator*>(hkContainerHeapAllocator_s_alloc);
        if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        {
            alloc.bufFree(m_data, capacity * static_cast<int>(sizeof(hkaSkeletonMapperData::SimpleMapping)));
        }

        int numBytes = a.m_size * static_cast<int>(sizeof(hkaSkeletonMapperData::SimpleMapping));
        m_data = static_cast<hkaSkeletonMapperData::SimpleMapping*>(alloc.bufAlloc(numBytes));
        m_capacityAndFlags = numBytes / static_cast<int>(sizeof(hkaSkeletonMapperData::SimpleMapping));
    }

    int count = a.m_size;
    m_size = count;
    hkaSkeletonMapperData::SimpleMapping* dest = m_data;
    const hkaSkeletonMapperData::SimpleMapping* source = a.m_data;
    for (int i = 0; i < count; ++i)
    {
        dest[i].m_boneA = source[i].m_boneA;
        dest[i].m_boneB = source[i].m_boneB;
        dest[i].m_aFromBTransform = source[i].m_aFromBTransform;
    }
    return *this;
}
}   // namespace ns_hkArray_operator_assign_SimpleMapping

// @f4 0x1418776a0  Havok/common/base/types/hkrefptr.inl:73
namespace ns_hkRefPtr_hkaSkeleton_operator_assign_hkaSkeletonMapper {
// src: PC_PDB_2019 0x14165cd30 (twin 0x1418776a0)

struct hkRefObj {
    void* vftable;
    union {
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
        long m_refAndFlags;
    };

    void addReference() const {
        if (m_memSizeAndFlags != 0) {
            long oldVal, newVal;
            do {
                oldVal = m_refAndFlags;
                newVal = (((oldVal + 1) ^ oldVal) & 0xFFFF) ^ oldVal;
            } while (_InterlockedCompareExchange(const_cast<long*>(&m_refAndFlags), newVal, oldVal) != oldVal);
        }
    }

    void removeReference() const {
        if (m_memSizeAndFlags != 0) {
            long oldVal, newVal;
            do {
                oldVal = m_refAndFlags;
                newVal = (((oldVal - 1) ^ oldVal) & 0xFFFF) ^ oldVal;
            } while (_InterlockedCompareExchange(const_cast<long*>(&m_refAndFlags), newVal, oldVal) != oldVal);
            if (static_cast<uint16_t>(newVal) == 0) {
                typedef void (*DtorFn)(const hkRefObj*);
                reinterpret_cast<DtorFn*>(vftable)[3](this);
            }
        }
    }
};

struct hkRefPtr {
    const hkRefObj* m_pntr;

    void hkRefPtr_hkaSkeleton_operator_assign_hkaSkeletonMapper(const hkRefPtr& rp) {
        if (rp.m_pntr) {
            rp.m_pntr->addReference();
        }
        if (m_pntr) {
            m_pntr->removeReference();
        }
        m_pntr = rp.m_pntr;
    }
};

void call(hkRefPtr* a, const hkRefPtr& b) {
    a->hkRefPtr_hkaSkeleton_operator_assign_hkaSkeletonMapper(b);
}
}   // namespace ns_hkRefPtr_hkaSkeleton_operator_assign_hkaSkeletonMapper

// @f4 0x1418777d0
namespace ns_hkaSkeletonMapperData_operator_assign {
// Mapping data between two skeletons: the two skeletons, the partition map and ranges, the simple and chain
// mappings, the unmapped bones and the extracted motion transform. Assignment copies every member.

// The container heap allocator's static instance (hkContainerHeapAllocator::s_alloc) is not in the symbol map, so the
// arrays reach it through its placeholder. The allocator only decides where memory comes from; the arrays are the
// SDK's hkArray.
extern hkContainerHeapAllocator::Allocator hkContainerHeapAllocator_s_alloc;

struct ContainerHeap
{
    hkMemoryAllocator& get(const void*) { return hkContainerHeapAllocator_s_alloc; }
};

class hkaSkeleton : public hkReferencedObject
{
};

class hkaSkeletonMapperData
{
public:
    enum MappingType
    {
        HK_RAGDOLL_MAPPING,
        HK_RETARGETING_MAPPING
    };

    struct PartitionMappingRange
    {
        hkBool::CompileTimeTrueType operator==(const hkTrait::TypeIsPod&) const;

        int m_startMappingIndex;
        int m_numMappings;
    };

    struct SimpleMapping
    {
        hkBool::CompileTimeTrueType operator==(const hkTrait::TypeIsPod&) const;

        hkInt16 m_boneA;
        hkInt16 m_boneB;
        hkQsTransformf m_aFromBTransform;
    };

    struct ChainMapping
    {
        hkBool::CompileTimeTrueType operator==(const hkTrait::TypeIsPod&) const;

        hkInt16 m_startBoneA;
        hkInt16 m_endBoneA;
        hkInt16 m_startBoneB;
        hkInt16 m_endBoneB;
        hkQsTransformf m_startAFromBTransform;
        hkQsTransformf m_endAFromBTransform;
    };

    hkaSkeletonMapperData& operator=(const hkaSkeletonMapperData& other);

    hkRefPtr<const hkaSkeleton> m_skeletonA;
    hkRefPtr<const hkaSkeleton> m_skeletonB;
    hkArray<hkInt16, ContainerHeap> m_partitionMap;
    hkArray<PartitionMappingRange, ContainerHeap> m_simpleMappingPartitionRanges;
    hkArray<PartitionMappingRange, ContainerHeap> m_chainMappingPartitionRanges;
    hkArray<SimpleMapping, ContainerHeap> m_simpleMappings;
    hkArray<ChainMapping, ContainerHeap> m_chainMappings;
    hkArray<hkInt16, ContainerHeap> m_unmappedBones;
    hkQsTransformf m_extractedMotionMapping;
    hkBool m_keepUnmappedLocal;
    hkEnum<MappingType, hkInt32> m_mappingType;
};

// src: PC_PDB_2019 0x1418777d0
hkaSkeletonMapperData& hkaSkeletonMapperData::operator=(const hkaSkeletonMapperData& other)
{
    m_skeletonA = other.m_skeletonA;
    m_skeletonB = other.m_skeletonB;
    m_partitionMap = other.m_partitionMap;
    m_simpleMappingPartitionRanges = other.m_simpleMappingPartitionRanges;
    m_chainMappingPartitionRanges = other.m_chainMappingPartitionRanges;
    m_simpleMappings = other.m_simpleMappings;
    m_chainMappings = other.m_chainMappings;
    m_unmappedBones = other.m_unmappedBones;
    m_extractedMotionMapping = other.m_extractedMotionMapping;
    m_keepUnmappedLocal = other.m_keepUnmappedLocal;
    m_mappingType = other.m_mappingType;
    return *this;
}
}   // namespace ns_hkaSkeletonMapperData_operator_assign

// @f4 0x141877d70
namespace ns_hkaSkeletonMapper_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkaSkeletonMapper_dtor(void* self);

struct hkMemoryAllocator {
    virtual void v0();
    virtual void blockAlloc();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    hkMemoryAllocator* alloc58;
};

hkObj* target(hkObj* self, uint32_t flags) {
    hkaSkeletonMapper_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0xc0 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hkaSkeletonMapper_scalar_deleting_dtor

// @f4 0x141877dd0  Havok/common/base/container/array/hkarray.inl:274
namespace ns_hkArrayBase_hkaSkeleton_Partition_pushBack {
struct Partition
{
    uint64_t m_name;
    uint16_t m_startBoneIndex;
    uint16_t m_numBones;
    uint32_t unk0c;
};

struct EntryArray
{
    Partition* data;
    int32_t size;
    uint32_t capacityBits;
};

void hkArrayUtil_reserveMore(void* lock, void* owner, int size);
void hkStringPtr_ctor_2(void*,void*);

void hkArrayBase_hkaSkeleton_Partition_pushBack(EntryArray* array, void* alloc, const Partition* t)
{
    if (array->size == (int32_t)(array->capacityBits & 0x3fffffff))
        hkArrayUtil_reserveMore(alloc, array, 0x10);

    Partition* slot = &array->data[array->size];
    if (slot != 0)
    {
        hkStringPtr_ctor_2(slot, (void*)t);
        slot->m_startBoneIndex = t->m_startBoneIndex;
        slot->m_numBones = t->m_numBones;
    }

    array->size++;
}
}   // namespace ns_hkArrayBase_hkaSkeleton_Partition_pushBack

// @f4 0x141877e50  Havok/common/base/container/array/hkarray.inl:319
namespace ns_hkArrayBase_short_setSize_hkaSkeletonMapper {
// Havok's array base: storage, size and capacity with a "do not deallocate" flag; the allocator is passed
// to every operation that allocates or frees.

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);

    template <class T>
    void _bufFree(T* p, int numElements) { bufFree(p, numElements * int(sizeof(T))); }

    // Allocates room for at least numInOut elements and returns how many fit.
    template <class T>
    T* _bufAlloc(int& numInOut)
    {
        int numBytes = numInOut * int(sizeof(T));
        T* p = bufAlloc(numBytes);
        numInOut = numBytes / int(sizeof(T));
        return p;
    }
};

namespace hkTrait
{
template <bool B>
struct TraitBool
{
    enum
    {
        result = B
    };
};
}


struct hkArrayUtil
{
    // Destroys n elements, last first.
    template <class T>
    static __forceinline void destruct(T* ptr, int numElements)
    {
        for (int i = numElements - 1; i >= 0; --i)
            ptr[i].~T();
    }

    // Copy-constructs n plain-data elements from one value.
    template <class T>
    static __forceinline void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
            t[i] = tcopy;
    }

    // Copies n plain-data elements.
    template <class T>
    static __forceinline void copy(T* dst, const T* src, int n)
    {
        for (int i = 0; i < n; ++i)
            dst[i] = src[i];
    }

    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqCapacity, int sizeElem);
};

template <class T>
class hkArrayBase
{
public:
    enum
    {
        CAPACITY_MASK = 0x3fffffff,
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    __forceinline void clear()
    {
        hkArrayUtil::destruct(m_data, m_size);
        m_size = 0;
    }

    void _clearAndDeallocate(hkMemoryAllocator& alloc);
    void _pushBack(hkMemoryAllocator& alloc, const T& t);
    void _setSize(hkMemoryAllocator& alloc, int n, const T& fill);

protected:
    hkArrayBase& copyFromArray(hkMemoryAllocator& alloc, const hkArrayBase& a, hkTrait::TraitBool<true>);

public:

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <class T>
__forceinline void hkArrayBase<T>::_clearAndDeallocate(hkMemoryAllocator& alloc)
{
    clear();
    if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        alloc._bufFree<T>(m_data, getCapacity());
    m_data = 0;
    m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
}

template <class T>
__forceinline void hkArrayBase<T>::_pushBack(hkMemoryAllocator& alloc, const T& t)
{
    if (m_size == getCapacity())
        hkArrayUtil::_reserveMore(alloc, this, int(sizeof(T)));
    hkArrayUtil::constructWithCopy<T>(m_data + m_size, 1, t);
    m_size++;
}

template <class T>
__forceinline void hkArrayBase<T>::_setSize(hkMemoryAllocator& alloc, int n, const T& fill)
{
    const int cap = getCapacity();
    if (cap < n)
    {
        int cap2 = 2 * cap;
        int newSize = (n < cap2) ? cap2 : n;
        hkArrayUtil::_reserve(alloc, this, newSize, int(sizeof(T)));
    }
    hkArrayUtil::destruct<T>(m_data + n, m_size - n);
    hkArrayUtil::constructWithCopy<T>(m_data + m_size, n - m_size, fill);
    m_size = n;
}

// The container heap allocator's shared instance.
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;


template <class T, class Allocator>
class hkArray : public hkArrayBase<T>
{
public:
    void pushBack(const T& t);
    void clearAndDeallocate();
    T* expandBy(int n);
};

template <class T, class Allocator>
__forceinline void hkArray<T, Allocator>::pushBack(const T& t)
{
    this->_pushBack(Allocator::get(), t);
}

template <class T, class Allocator>
__forceinline void hkArray<T, Allocator>::clearAndDeallocate()
{
    this->_clearAndDeallocate(Allocator::get());
}

template <class T, class Allocator>
__forceinline T* hkArray<T, Allocator>::expandBy(int n)
{
    const int oldSize = this->m_size;
    const int newSize = oldSize + n;
    const int cap = this->getCapacity();
    if (cap < newSize)
    {
        int cap2 = 2 * cap;
        hkArrayUtil::_reserve(Allocator::get(), this, (newSize < cap2) ? cap2 : newSize, int(sizeof(T)));
    }
    this->m_size += n;
    return this->m_data + oldSize;
}

// src: PC_PDB_2019 0x141877e50
template <>
void hkArrayBase<short>::_setSize(hkMemoryAllocator& alloc, int n, short const& fill)
{
    const int cap = getCapacity();
    if (cap < n)
    {
        int cap2 = 2 * cap;
        int newSize = (n < cap2) ? cap2 : n;
        hkArrayUtil::_reserve(alloc, this, newSize, int(sizeof(short)));
    }
    hkArrayUtil::destruct<short>(m_data + n, m_size - n);
    hkArrayUtil::constructWithCopy<short>(m_data + m_size, n - m_size, fill);
    m_size = n;
}
}   // namespace ns_hkArrayBase_short_setSize_hkaSkeletonMapper

// @f4 0x141878000  Havok/common/base/container/array/hkarray.inl:119
namespace ns_hkArrayBase_hkaSkeletonMapperData_ChainMapping_copyFromArray {
typedef int16_t hkInt16;


namespace hkTrait
{
    template<bool B>
    struct TraitBool
    {
    };
}




class hkaSkeletonMapperData
{
public:
    struct ChainMapping
    {
        hkInt16 m_startBoneA;
        hkInt16 m_endBoneA;
        hkInt16 m_startBoneB;
        hkInt16 m_endBoneB;
        hkQsTransformf m_startAFromBTransform;
        hkQsTransformf m_endAFromBTransform;
    };
};

template<typename T>
class hkArrayBase
{
public:
    enum
    {
        CAPACITY_MASK = 0x3FFFFFFF,
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

    int getSize() const { return m_size; }
    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    // (Havok declares this HK_FORCE_INLINE.)
    static __forceinline void copy(T* dst, const T* src, int n)
    {
        for (int i = 0; i < n; ++i)
        {
            dst[i] = src[i];
        }
    }

protected:
    // Assigns a's elements (plain-data version): reallocates exactly when the capacity is too small, then copies.
    // src: PC_PDB_2019 0x141878000
    hkArrayBase& copyFromArray(hkMemoryAllocator& alloc, const hkArrayBase& a, hkTrait::TraitBool<true>)
    {
        if (getCapacity() < a.getSize())
        {
            if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
                alloc.bufFree(m_data, getCapacity() * int(sizeof(T)));
            int n = a.getSize();
            m_data = alloc._bufAlloc<T>(n);
            m_capacityAndFlags = n;
        }
        m_size = a.getSize();
        copy(m_data, a.m_data, m_size);
        return *this;
    }

public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template hkArrayBase<hkaSkeletonMapperData::ChainMapping>& hkArrayBase<hkaSkeletonMapperData::ChainMapping>::copyFromArray(
    hkMemoryAllocator& alloc, const hkArrayBase<hkaSkeletonMapperData::ChainMapping>& a, hkTrait::TraitBool<true>);
}   // namespace ns_hkArrayBase_hkaSkeletonMapperData_ChainMapping_copyFromArray

// @f4 0x141878130  Havok/common/base/container/array/hkarray.inl:119
namespace ns_hkArrayBase_hkaSkeletonMapperData_PartitionMappingRange_copyFromArray {
// hkArrayBase<hkaSkeletonMapperData::PartitionMappingRange>::copyFromArray
// src: PDB 1.10.155


struct hkaSkeletonMapperData
{
    struct PartitionMappingRange
    {
        int partitionIndex;
        int rangeIndex;
    };
};

template <typename T>
class hkArrayBase
{
public:
    enum
    {
        CAPACITY_MASK = 0x3fffffff,
        ELEMENT_SIZE = sizeof(T)
    };

    hkArrayBase& copyFromArray(hkMemoryAllocator* allocator, const hkArrayBase& array);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <typename T>
hkArrayBase<T>& hkArrayBase<T>::copyFromArray(hkMemoryAllocator* alloc, const hkArrayBase& a)
{
    int capacity = m_capacityAndFlags & CAPACITY_MASK;
    if (capacity < a.m_size)
    {
        if (m_capacityAndFlags >= 0)
        {
            alloc->bufFree(m_data, capacity * ELEMENT_SIZE);
        }

        int numBytes = a.m_size * ELEMENT_SIZE;
        m_data = static_cast<T*>(alloc->bufAlloc(numBytes));
        m_capacityAndFlags = numBytes / ELEMENT_SIZE;
    }

    int count = a.m_size;
    m_size = count;
    T* dst = m_data;
    const T* src = a.m_data;
    for (int i = 0; i < count; ++i)
    {
        dst[i] = src[i];
    }
    return *this;
}

template class hkArrayBase<hkaSkeletonMapperData::PartitionMappingRange>;
}   // namespace ns_hkArrayBase_hkaSkeletonMapperData_PartitionMappingRange_copyFromArray

// @f4 0x1418781f0  Havok/common/base/container/array/hkarray.inl:119
namespace ns_hkArrayBase_hkaSkeletonMapperData_SimpleMapping_copyFromArray {
// src: PDB 1.10.155

struct hkTrait {
    template <bool B> struct TraitBool {};
};




struct hkaSkeletonMapperData {
    struct __declspec(align(16)) SimpleMapping {
        int16_t m_boneA;
        int16_t m_boneB;
        hkQsTransformf m_aFromBTransform;
    };
};

template <class T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    __forceinline int getCapacity() const { return m_capacityAndFlags & 0x3fffffff; }
    hkArrayBase<T>& copyFromArray(hkMemoryAllocator& alloc, const hkArrayBase<T>& a, hkTrait::TraitBool<true>);
};

template <>
hkArrayBase<hkaSkeletonMapperData::SimpleMapping>& hkArrayBase<hkaSkeletonMapperData::SimpleMapping>::copyFromArray(hkMemoryAllocator& alloc, const hkArrayBase<hkaSkeletonMapperData::SimpleMapping>& a, hkTrait::TraitBool<true>) {
    int oldCap = getCapacity();
    if (oldCap < a.m_size) {
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            alloc.bufFree(m_data, oldCap * static_cast<int>(sizeof(hkaSkeletonMapperData::SimpleMapping)));
        }
        int numBytes = a.m_size * static_cast<int>(sizeof(hkaSkeletonMapperData::SimpleMapping));
        m_data = static_cast<hkaSkeletonMapperData::SimpleMapping*>(alloc.bufAlloc(numBytes));
        m_capacityAndFlags = numBytes / static_cast<int>(sizeof(hkaSkeletonMapperData::SimpleMapping));
    }
    int n = a.m_size;
    m_size = n;
    hkaSkeletonMapperData::SimpleMapping* dst = m_data;
    const hkaSkeletonMapperData::SimpleMapping* src = a.m_data;
    for (int i = 0; i < n; ++i) {
        dst[i] = src[i];
    }
    return *this;
}
}   // namespace ns_hkArrayBase_hkaSkeletonMapperData_SimpleMapping_copyFromArray

// @f4 0x141878330  Havok/common/base/container/array/hkarray.h:345
namespace ns_hkArray_hkaSkeleton_Partition_hkContainerHeapAllocator_pushBack {
struct Partition
{
    uint64_t m_name;
    uint16_t m_startBoneIndex;
    uint16_t m_numBones;
    uint32_t unk0c;
};

struct EntryArray
{
    Partition* data;
    int32_t size;
    uint32_t capacityBits;
};

extern uint8_t hkContainerHeapAllocator_s_alloc;

void hkArrayUtil_reserveMore(void* lock, void* owner, int size);
void hkStringPtr_ctor_2(void*,void*);

void hkArray_hkaSkeleton_Partition_hkContainerHeapAllocator_pushBack(EntryArray* array, const Partition* e)
{
    if (array->size == (int32_t)(array->capacityBits & 0x3fffffff))
        hkArrayUtil_reserveMore(&hkContainerHeapAllocator_s_alloc, array, 0x10);

    Partition* slot = &array->data[array->size];
    if (slot != 0)
    {
        hkStringPtr_ctor_2(slot, (void*)e);
        slot->m_startBoneIndex = e->m_startBoneIndex;
        slot->m_numBones = e->m_numBones;
    }

    ++array->size;
}
}   // namespace ns_hkArray_hkaSkeleton_Partition_hkContainerHeapAllocator_pushBack

// @f4 0x1418783b0  Havok/common/base/container/array/hkarray.h:349
namespace ns_hkArray_short_hkContainerHeapAllocator_setSize_hkaSkeletonMapper {

struct hkResult
{
    hkResult(hkResultEnum b) : m_enum(b) {}

    hkResultEnum m_enum;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

class hkArrayUtil
{
public:
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqElem, int sizeElem);

    // Copies tcopy into n elements (the POD path assigns).
    template<typename T>
    static void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
        {
            t[i] = tcopy;
        }
    }
};

template<typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    void _reserve(hkMemoryAllocator& alloc, int n)
    {
        const int capacity = getCapacity();
        if (capacity < n)
        {
            int cap2 = 2 * capacity;
            int newSize = (n < cap2) ? cap2 : n;
            hkArrayUtil::_reserve(alloc, this, newSize, sizeof(T));
        }
    }

    // Resizes to n elements, filling new ones with a copy of fill.
    // (Havok declares this HK_FORCE_INLINE.)
    __forceinline void _setSize(hkMemoryAllocator& alloc, int n, const T& fill)
    {
        _reserve(alloc, n);
        const int numToAdd = n - m_size;
        hkArrayUtil::constructWithCopy<T>(m_data + m_size, numToAdd, fill);
        m_size = n;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};


struct hkContainerHeapAllocator
{
    struct Allocator : public hkMemoryAllocator
    {
    };

    static hkMemoryAllocator& get(const void*);
};

// hkContainerHeapAllocator::s_alloc
extern hkContainerHeapAllocator::Allocator hkContainerHeapAllocator_s_alloc;

inline hkMemoryAllocator& hkContainerHeapAllocator::get(const void*)
{
    return hkContainerHeapAllocator_s_alloc;
}

template<typename T, typename Allocator>
class hkArray : public hkArrayBase<T>
{
public:
    // src: PC_PDB_2019 0x1418783b0
    void setSize(int size, const T& fill)
    {
        this->_setSize(Allocator::get(this), size, fill);
    }
};

template void hkArray<short, hkContainerHeapAllocator>::setSize(int n, short const& fill);
}   // namespace ns_hkArray_short_hkContainerHeapAllocator_setSize_hkaSkeletonMapper
