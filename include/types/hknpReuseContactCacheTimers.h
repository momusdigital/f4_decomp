// hknpReuseContactCacheTimers: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

struct hknpReuseContactCacheTimers
{
public:
    __declspec(align(8)) uint8_t m_reuseContactCache[0x18];   // hkMonitorStream::MultiTimerCommand, 0x0
    __declspec(align(4)) uint8_t m_compositeNumCachesReused[0x4];   // hkPadSpu<unsigned int>, 0x18
};   // 0x20
