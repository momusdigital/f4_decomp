// hkJobQueueCinfo: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/hkJobQueueHwSetup.h"

struct hkJobQueueCinfo
{
public:
    hkJobQueueHwSetup m_jobQueueHwSetup;   // 0x0
    int m_maxNumJobTypes;   // 0x20
};   // 0x28
