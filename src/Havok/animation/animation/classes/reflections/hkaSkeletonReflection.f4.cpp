// Functions of Havok/animation/animation/classes/reflections/hkaSkeletonReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <xmmintrin.h>
#include <intrin.h>
#include <new>
#include "hkPlanarPrelude.h"

// @f4 0x1419b3df0  Havok/animation/animation/rig/hkaSkeleton.inl:45
namespace ns_hkaSkeleton_ctor_hkFinishLoadedObjectFlag {
// src: PC_PDB_2019 0x1419b3df0 (class layout from the same build; stand-in types are named after the
// field types, their members after offsets)


class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();

    uint8_t pad08[0x8];
};


class hkaSkeleton : public hkReferencedObject
{
public:
    hkaSkeleton(hkFinishLoadedObjectFlag);

    hkStringPtr m_name;   // 10
    uint8_t m_parentIndices[0x10];   // 18 hkArray<short,hkContainerHeapAllocator>
    uint8_t m_bones[0x10];   // 28 hkArray<hkaBone,hkContainerHeapAllocator>
    uint8_t m_referencePose[0x10];   // 38 hkArray<hkQsTransformf,hkContainerHeapAllocator>
    uint8_t m_referenceFloats[0x10];   // 48 hkArray<float,hkContainerHeapAllocator>
    uint8_t m_floatSlots[0x10];   // 58 hkArray<hkStringPtr,hkContainerHeapAllocator>
    uint8_t m_localFrames[0x10];   // 68 hkArray<hkaSkeleton::LocalFrameOnBone,hkContainerHeapAllocator>
    uint8_t m_partitions[0x10];   // 78 hkArray<hkaSkeleton::Partition,hkContainerHeapAllocator>
};

hkaSkeleton::hkaSkeleton(hkFinishLoadedObjectFlag f)
    : m_name(f)
{
}
}   // namespace ns_hkaSkeleton_ctor_hkFinishLoadedObjectFlag
