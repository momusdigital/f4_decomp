// hkbAttributeModifier: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/hkbModifier.h"

class hkbAttributeModifier : public hkbModifier
{
public:
    virtual ~hkbAttributeModifier();

    __declspec(align(8)) uint8_t m_assignments[0x10];   // hkArray<hkbAttributeModifier::Assignment,hkContainerHeapAllocator>, 0x58
};   // 0x68
