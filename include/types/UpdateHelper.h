// UpdateHelper: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

struct hkAabb16;

class UpdateHelper
{
public:
    hkAabb16 &getAabb(unsigned int);
    const hkAabb16 &getAabb(unsigned int) const;
    char getLeafOpened(unsigned int) const;
    char &getLeafOpened(unsigned int);

    __declspec(align(8)) uint8_t m_idxMap[0x210];   // hkInplaceArray<int,128,hkContainerTempAllocator>, 0x0
    __declspec(align(8)) uint8_t m_leafOpened[0x410];   // hkInplaceArray<char,1024,hkContainerTempAllocator>, 0x210
    __declspec(align(8)) uint8_t m_leafSpace[0x420];   // hkInplaceArrayAligned16<hkAabb16,64,hkContainerHeapAllocator>, 0x620
};   // 0xa40
