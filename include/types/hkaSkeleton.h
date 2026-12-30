// hkaSkeleton: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "havok_base.h"
#include "types/hkStringPtr.h"

class hkClass;
class hkaSkeleton : public hkReferencedObject
{
public:
    virtual ~hkaSkeleton();
    short getPartitionIndexFromName(const char *) const;
    short getPartitionIndexForBone(short) const;

    hkStringPtr m_name;   // 0x10
    __declspec(align(8)) uint8_t m_parentIndices[0x10];   // hkArray<short,hkContainerHeapAllocator>, 0x18
    __declspec(align(8)) uint8_t m_bones[0x10];   // hkArray<hkaBone,hkContainerHeapAllocator>, 0x28
    __declspec(align(8)) uint8_t m_referencePose[0x10];   // hkArray<hkQsTransformf,hkContainerHeapAllocator>, 0x38
    __declspec(align(8)) uint8_t m_referenceFloats[0x10];   // hkArray<float,hkContainerHeapAllocator>, 0x48
    __declspec(align(8)) uint8_t m_floatSlots[0x10];   // hkArray<hkStringPtr,hkContainerHeapAllocator>, 0x58
    __declspec(align(8)) uint8_t m_localFrames[0x10];   // hkArray<hkaSkeleton::LocalFrameOnBone,hkContainerHeapAllocator>, 0x68
    __declspec(align(8)) uint8_t m_partitions[0x10];   // hkArray<hkaSkeleton::Partition,hkContainerHeapAllocator>, 0x78

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    static const hkClass &staticClass();
};   // 0x88
