// hkMonitorStreamFrameInfo: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/hkStringPtr.h"

struct hkMonitorStreamFrameInfo
{
public:
    hkStringPtr m_heading;   // 0x0
    int m_indexOfTimer0;   // 0x8
    int m_indexOfTimer1;   // 0xc
    __declspec(align(4)) uint8_t m_absoluteTimeCounter[0x4];   // hkEnum<enum hkMonitorStreamFrameInfo::AbsoluteTimeCounter,unsigned int>, 0x10
    float m_timerFactor0;   // 0x14
    float m_timerFactor1;   // 0x18
    int m_threadId;   // 0x1c
    int m_frameStreamStart;   // 0x20
    int m_frameStreamEnd;   // 0x24
};   // 0x28
