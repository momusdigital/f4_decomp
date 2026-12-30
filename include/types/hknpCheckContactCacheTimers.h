// hknpCheckContactCacheTimers: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

class hkMonitorStream;

struct hknpCheckContactCacheTimers
{
public:
    void exportTimers(hkMonitorStream *);

    __declspec(align(8)) uint8_t m_checkContactCache[0x18];   // hkMonitorStream::MultiTimerCommand, 0x0
    __declspec(align(4)) uint8_t m_maxRotationExceeded[0x4];   // hkPadSpu<unsigned int>, 0x18
    __declspec(align(4)) uint8_t m_maxPositionExceeded[0x4];   // hkPadSpu<unsigned int>, 0x1c
};   // 0x20
