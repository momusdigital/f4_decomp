// hkbModifierList: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/hkbModifier.h"

class hkbModifier;

class hkbModifierList : public hkbModifier
{
public:
    virtual ~hkbModifierList();
    void addModifier(hkbModifier *);

    __declspec(align(8)) uint8_t m_modifiers[0x10];   // hkArray<hkbModifier *,hkContainerHeapAllocator>, 0x58
};   // 0x68
