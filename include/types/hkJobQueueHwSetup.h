// hkJobQueueHwSetup: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/hkBool.h"

struct hkJobQueueHwSetup
{
public:
    int m_cellRules;   // 0x0
    hkBool m_noSpu;   // 0x4
    int m_spuSchedulePolicy;   // 0x8
    int m_numCpuThreads;   // 0xc
    __declspec(align(8)) uint8_t m_threadIdsSharingCaches[0x10];   // hkArray<hkArray<int,hkContainerHeapAllocator>,hkContainerHeapAllocator>, 0x10
};   // 0x20
