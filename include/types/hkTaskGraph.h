// hkTaskGraph: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

struct hkTaskGraph
{
public:
    void clear();

    __declspec(align(8)) uint8_t m_tasks[0x10];   // hkArray<hkTaskGraph::TaskInfo,hkContainerHeapAllocator>, 0x0
    __declspec(align(8)) uint8_t m_dependencies[0x10];   // hkArray<hkTaskGraph::Dependency,hkContainerHeapAllocator>, 0x10
};   // 0x20
