// hkMonitorStreamStringMap: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

struct hkMonitorStreamStringMap
{
public:
    __declspec(align(8)) uint8_t m_map[0x10];   // hkArray<hkMonitorStreamStringMap::StringMap,hkContainerHeapAllocator>, 0x0
};   // 0x10
