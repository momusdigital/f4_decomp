// hkTrackerTypeLayout: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "havok_base.h"
#include "types/hkBool.h"

class hkTrackerTypeTreeNode;

class hkTrackerTypeLayout : public hkReferencedObject
{
public:
    virtual ~hkTrackerTypeLayout();

    const hkTrackerTypeTreeNode *m_type;   // 0x10
    __declspec(align(8)) uint8_t m_members[0x10];   // hkArray<hkTrackerTypeLayout::Member,hkContainerHeapAllocator>, 0x18
    __declspec(align(8)) uint8_t m_nameBuffer[0x10];   // hkArray<char,hkContainerHeapAllocator>, 0x28
    unsigned char m_alignment;   // 0x38
    unsigned short m_size;   // 0x3a
    hkBool m_isVirtual;   // 0x3c
    hkBool m_fullScan;   // 0x3d
};   // 0x40
