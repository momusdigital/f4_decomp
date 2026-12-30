// hknpSolverSchedulerTaskData: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

struct hknpSolverSchedulerTaskData
{
public:
    uint8_t m_processType[0x1];   // hkEnum<enum hknpSolverSchedulerTaskData::ProcessType,unsigned char>, 0x0
    unsigned char m_grid;   // 0x1
    unsigned char m_gridEntryIndex;   // 0x2
    unsigned char m_cellA;   // 0x3
    unsigned char m_cellB;   // 0x4
    unsigned char m_launchAB;   // 0x5
    unsigned short m_pad;   // 0x6
};   // 0x8
