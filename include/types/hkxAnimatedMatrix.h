// hkxAnimatedMatrix: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "havok_base.h"

class hkxAnimatedMatrix : public hkReferencedObject
{
public:
    virtual ~hkxAnimatedMatrix();

    __declspec(align(8)) uint8_t m_matrices[0x10];   // hkArray<float,hkContainerHeapAllocator>, 0x10
    uint8_t m_hint[0x1];   // hkEnum<enum hkxAttribute::Hint,unsigned char>, 0x20
};   // 0x28
