// hkTrackerLayoutBlock: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

class hkTrackerTypeTreeNode;

struct hkTrackerLayoutBlock
{
public:
    const hkTrackerTypeTreeNode *m_type;   // 0x0
    const void *m_start;   // 0x8
    unsigned __int64 m_size;   // 0x10
    int m_arraySize;   // 0x18
    __declspec(align(8)) uint8_t m_references[0x10];   // hkArray<void const *,hkContainerHeapAllocator>, 0x20
};   // 0x30
