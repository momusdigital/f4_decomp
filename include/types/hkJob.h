// hkJob: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

struct __declspec(align(16)) hkJob
{
public:
    unsigned char m_jobSubType;   // 0x0
    uint8_t m_jobType[0x1];   // hkEnum<enum hkJobType,unsigned char>, 0x1
    uint8_t m_jobSpuType[0x1];   // hkEnum<enum hkJobSpuType,unsigned char>, 0x2
    unsigned short m_size;   // 0x4
    short m_threadAffinity;   // 0x6
};   // 0x10
