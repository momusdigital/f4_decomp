// Functions of Havok/animation/animation/animation/mirrored/hkaMirroredSkeleton in the original source (src: PDB 1.10.155).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "shared/hkStringMapOperations.h"
#include "shared/hkCachedHashMap.h"
#include "types/hkLocalFrame.h"
#include "types/hkaMirroredSkeleton.h"

// @f4 0x141986e40  Havok/animation/animation/animation/mirrored/hkaMirroredSkeleton.cpp:74
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
// src: layouts from PDB facts (Mathisto, PC_PDB_2019 dev build) via Geiger-1 hklayout; function body rebuilt from the listing and PDB line map (hkaMirroredSkeleton.cpp lines 74-89), using the prelude's hkQuaternionf/hkVector4f inlines
// Layout header for hkaMirroredSkeleton::mirrorPairedBone (0x141986e40, 453 bytes). Inline this text into the source; keep the shared include.
//
// decorated:  ?mirrorPairedBone@hkaMirroredSkeleton@@QEBAXAEAVhkQsTransformf@@H_N@Z
// signature:  public: void __cdecl hkaMirroredSkeleton::mirrorPairedBone(class hkQsTransformf &,int,bool)const
// params:     hkQsTransformf & qInOut, int bone, bool isAdditive
// locals:     (none)  (names only: the PDB facts carry no local types)
// inlined:    (none recorded)
// callee:     0x141988090 hkaMirroredSkeleton::getBoneParent
// callee:     0x1419875e0 hkaMirroredSkeleton::getBoneInvariant
// lines:      25 statement groups from the dev PDB line table (1.10.155 rva 0x1986e30, relocations only)
//   +0x00..+0x1c hkamirroredskeleton.cpp:74  7 ins
//   +0x1d..+0x33 hkamirroredskeleton.cpp:75  6 ins  calls ?getBoneParent@hkaMirroredSkeleton@@AEBAHH@Z
//   +0x34..+0x4a hkamirroredskeleton.cpp:80  8 ins  calls ?getBoneInvariant@hkaMirroredSkeleton@@QEBAAEBVhkQuaternionf
//   +0x4b..+0x4c hkamirroredskeleton.cpp:81  1 ins
//   +0x4d..+0x4f hkamirroredskeleton.cpp:80  1 ins
//   +0x50..+0x52 hkamirroredskeleton.cpp:81  1 ins
//   +0x53..+0xa8 hkamirroredskeleton.cpp:80  26 ins
//   +0xa9..+0xbb hkamirroredskeleton.cpp:81  5 ins  calls ?getBoneInvariant@hkaMirroredSkeleton@@QEBAAEBVhkQuaternionf
//   +0xbc..+0xbd hkamirroredskeleton.cpp:85  1 ins
//   +0xbe..+0xc0 hkamirroredskeleton.cpp:81  1 ins
//   +0xc1..+0xc3 hkamirroredskeleton.cpp:85  1 ins
//   +0xc4..+0x120 hkamirroredskeleton.cpp:81  28 ins
//   +0x121..+0x124 hkamirroredskeleton.cpp:84  1 ins
//   +0x125..+0x150 hkamirroredskeleton.cpp:85  13 ins  calls ?getBoneInvariant@hkaMirroredSkeleton@@QEBAAEBVhkQuaternionf
//   +0x151..+0x15f hkamirroredskeleton.cpp:89  3 ins
//   +0x160..+0x175 hkamirroredskeleton.cpp:85  6 ins
//   +0x176..+0x17a hkamirroredskeleton.cpp:89  1 ins
//   +0x17b..+0x17f hkamirroredskeleton.cpp:86  1 ins
//   +0x180..+0x19b hkamirroredskeleton.cpp:85  8 ins
//   +0x19c..+0x1a0 hkamirroredskeleton.cpp:89  1 ins
//   +0x1a1..+0x1a9 hkamirroredskeleton.cpp:85  3 ins
//   +0x1aa..+0x1ae hkamirroredskeleton.cpp:86  1 ins
//   +0x1af..+0x1b1 hkamirroredskeleton.cpp:85  1 ins
//   +0x1b2..+0x1bd hkamirroredskeleton.cpp:86  3 ins
//   +0x1be..+0x1c4 hkamirroredskeleton.cpp:89  3 ins
//   statement order: 74 75 80 81 80 81 80 81 85 81 85 81 84 85 89 85 89 86 85 89 85 86 85 86 89
// NOTE:       hkArray growth: the prelude's pushBack/reserve name hkContainerHeapAllocator::s_alloc (game: hkContainerHeapAllocator_s_alloc). On 2026-11-28
//             the checker showed that lea as an unnamed [rip] row with s_alloc, with extern hkContainerHeapAllocator::Allocator hkContainerHeapAllocator_s_alloc
//             and with a byte-array cast alike (one row each time); pushBack and an explicit _reserveMore + pushBackUnchecked gave the same code.
//             Index with a[(int)i] (operator[]), not a.begin()[i]: on 141755c00 begin() moved the address math (5 rows -> 15).
// object:     hkaMirroredSkeleton.obj  (module hkaMirroredSkeleton.obj, compiler 17.0.61030.0, build_diff relocations only, tier high)
// source:     Havok/Animation/Animation/Animation/Mirrored/hkaMirroredSkeleton.cpp
// flags:      -Zi -W4 -WX- -Ox -Ob1 -Oi -Ot -GF -Gm- -MD -GS- -fp:fast -Zc:wchar_t -Zc:forScope -GR -YuAnimation/Animation/hkaAnimation.h -Gd -TP
// NOTE:       this unit is /fp:fast WITHOUT /EHsc (no C++ exception handling): check with those flags
// defines:    _WINDOWS WIN32 _WIN32 NDEBUG _LIB _ALLOW_ITERATOR_DEBUG_LEVEL_MISMATCH HK_DISABLE_MATH_CONSTRUCTORS HK_DISABLE_OLD_VECTOR4_INTERFACE HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION HK_DISABLE_MIXED_FLOAT_DOUBLE_OPERATORS HK_ANIMATION_BUILD _UNICODE UNICODE
// class hdr:  havok/source/animation/animation/animation/mirrored/hkamirroredskeleton.h:20
// types:      8 defined here, 2 forward-declared, 0 enums
// Every field below is at its PDB offset; the checks at the end generate no code.

#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS   // as the unit was built
#endif

template<class T0, class T1> class hkStringMap;
class hkaBone;
class hkaSkeleton;
// Havok/common/base/container/stringmap/hkcachedhashmap.h:14  (size 0x18)
template<> class hkCachedHashMap<hkStringMapOperations,hkContainerHeapAllocator>
{
public:
    struct Elem;
    hkCachedHashMap<hkStringMapOperations,hkContainerHeapAllocator>::Elem* m_elem;   // 0x0
    int m_numElems;   // 0x8
    int m_hashMod;   // 0xc
    hkStringMapOperations m_ops;   // 0x10
};
// havok/source/common/base/container/stringmap/hkstringmap.h:36  (size 0x18)
template<> class hkStringMap<char const *,hkContainerHeapAllocator>
{
public:
    hkCachedHashMap<hkStringMapOperations,hkContainerHeapAllocator> m_map;   // 0x0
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
typedef hkaMirroredSkeleton hkl_t0;
typedef char hkl_size0[sizeof(hkl_t0) == 104 ? 1 : -1];
typedef char hkl_off0_m_bonePairMap[offsetof(hkl_t0, m_bonePairMap) == 16 ? 1 : -1];
typedef char hkl_off0_m_partitionPairMap[offsetof(hkl_t0, m_partitionPairMap) == 24 ? 1 : -1];
typedef char hkl_off0_m_skeleton[offsetof(hkl_t0, m_skeleton) == 32 ? 1 : -1];
typedef char hkl_off0_m_parentIndices[offsetof(hkl_t0, m_parentIndices) == 40 ? 1 : -1];
typedef char hkl_off0_m_numBones[offsetof(hkl_t0, m_numBones) == 48 ? 1 : -1];
typedef char hkl_off0_m_boneInvariants[offsetof(hkl_t0, m_boneInvariants) == 56 ? 1 : -1];
typedef char hkl_off0_m_annotationNameMap[offsetof(hkl_t0, m_annotationNameMap) == 64 ? 1 : -1];
typedef char hkl_off0_m_partitions[offsetof(hkl_t0, m_partitions) == 88 ? 1 : -1];
typedef char hkl_off0_m_numPartitions[offsetof(hkl_t0, m_numPartitions) == 96 ? 1 : -1];
typedef hkaSkeleton hkl_t1;
typedef char hkl_size1[sizeof(hkl_t1) == 136 ? 1 : -1];
typedef char hkl_off1_m_name[offsetof(hkl_t1, m_name) == 16 ? 1 : -1];
typedef char hkl_off1_m_parentIndices[offsetof(hkl_t1, m_parentIndices) == 24 ? 1 : -1];
typedef char hkl_off1_m_bones[offsetof(hkl_t1, m_bones) == 40 ? 1 : -1];
typedef char hkl_off1_m_referencePose[offsetof(hkl_t1, m_referencePose) == 56 ? 1 : -1];
typedef char hkl_off1_m_referenceFloats[offsetof(hkl_t1, m_referenceFloats) == 72 ? 1 : -1];
typedef char hkl_off1_m_floatSlots[offsetof(hkl_t1, m_floatSlots) == 88 ? 1 : -1];
typedef char hkl_off1_m_localFrames[offsetof(hkl_t1, m_localFrames) == 104 ? 1 : -1];
typedef char hkl_off1_m_partitions[offsetof(hkl_t1, m_partitions) == 120 ? 1 : -1];
typedef hkaBone hkl_t2;
typedef char hkl_size2[sizeof(hkl_t2) == 16 ? 1 : -1];
typedef char hkl_off2_m_name[offsetof(hkl_t2, m_name) == 0 ? 1 : -1];
typedef char hkl_off2_m_lockTranslation[offsetof(hkl_t2, m_lockTranslation) == 8 ? 1 : -1];
typedef hkaSkeleton::LocalFrameOnBone hkl_t3;
typedef char hkl_size3[sizeof(hkl_t3) == 16 ? 1 : -1];
typedef char hkl_off3_m_localFrame[offsetof(hkl_t3, m_localFrame) == 0 ? 1 : -1];
typedef char hkl_off3_m_boneIndex[offsetof(hkl_t3, m_boneIndex) == 8 ? 1 : -1];
typedef hkaSkeleton::Partition hkl_t4;
typedef char hkl_size4[sizeof(hkl_t4) == 16 ? 1 : -1];
typedef char hkl_off4_m_name[offsetof(hkl_t4, m_name) == 0 ? 1 : -1];
typedef char hkl_off4_m_startBoneIndex[offsetof(hkl_t4, m_startBoneIndex) == 8 ? 1 : -1];
typedef char hkl_off4_m_numBones[offsetof(hkl_t4, m_numBones) == 10 ? 1 : -1];
typedef hkStringMap<char const *,hkContainerHeapAllocator> hkl_t5;
typedef char hkl_size5[sizeof(hkl_t5) == 24 ? 1 : -1];
typedef char hkl_off5_m_map[offsetof(hkl_t5, m_map) == 0 ? 1 : -1];
typedef hkStringMapOperations hkl_t6;
typedef char hkl_size6[sizeof(hkl_t6) == 1 ? 1 : -1];
typedef hkCachedHashMap<hkStringMapOperations,hkContainerHeapAllocator> hkl_t7;
typedef char hkl_size7[sizeof(hkl_t7) == 24 ? 1 : -1];
typedef char hkl_off7_m_elem[offsetof(hkl_t7, m_elem) == 0 ? 1 : -1];
typedef char hkl_off7_m_numElems[offsetof(hkl_t7, m_numElems) == 8 ? 1 : -1];
typedef char hkl_off7_m_hashMod[offsetof(hkl_t7, m_hashMod) == 12 ? 1 : -1];
typedef char hkl_off7_m_ops[offsetof(hkl_t7, m_ops) == 16 ? 1 : -1];

void hkaMirroredSkeleton::mirrorPairedBone(hkQsTransformf& qInOut, int bone, bool isAdditive) const
{
    int parent = getBoneParent(bone);
    hkQuaternionf tmp;
    hkQuaternionf& rot = qInOut.m_rotation;
    const hkQuaternionf& a = isAdditive ? getBoneInvariant(parent) : getBoneInvariant(bone);
    tmp.setMulInverse(rot, a);
    rot.setMul(getBoneInvariant(parent), tmp);
    hkVector4f t = qInOut.m_translation;
    t._setRotatedDir(getBoneInvariant(parent), t);
    qInOut.m_translation.setNeg<4>(t);
}

#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
