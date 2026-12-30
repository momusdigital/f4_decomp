// hkbMirroredSkeletonInfo: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "havok_base.h"
#include "types/hkVector4f.h"

class hkbMirroredSkeletonInfo : public hkReferencedObject
{
public:
    virtual ~hkbMirroredSkeletonInfo();

    hkVector4f m_mirrorAxis;   // 0x10
    __declspec(align(8)) uint8_t m_bonePairMap[0x10];   // hkArray<short,hkContainerHeapAllocator>, 0x20
    __declspec(align(8)) uint8_t m_partitionPairMap[0x10];   // hkArray<short,hkContainerHeapAllocator>, 0x30
};   // 0x40
