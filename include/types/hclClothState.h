// hclClothState: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "havok_base.h"
#include "types/hkStringPtr.h"

class hclClothState : public hkReferencedObject
{
public:
    virtual ~hclClothState();

    hkStringPtr m_name;   // 0x10
    __declspec(align(8)) uint8_t m_operators[0x10];   // hkArray<unsigned int,hkContainerHeapAllocator>, 0x18
    __declspec(align(8)) uint8_t m_usedBuffers[0x10];   // hkArray<hclClothState::BufferAccess,hkContainerHeapAllocator>, 0x28
    __declspec(align(8)) uint8_t m_usedTransformSets[0x10];   // hkArray<hclClothState::TransformSetAccess,hkContainerHeapAllocator>, 0x38
    __declspec(align(8)) uint8_t m_usedSimCloths[0x10];   // hkArray<unsigned int,hkContainerHeapAllocator>, 0x48
};   // 0x58
