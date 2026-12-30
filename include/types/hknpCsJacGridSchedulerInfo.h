// hknpCsJacGridSchedulerInfo: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

class hknpCsJacGridSchedulerInfo
{
public:
    bool isLinkGrid() const;
    unsigned char getPriority() const;

    __declspec(align(4)) uint8_t m_flags[0x4];   // hkFlags<enum hknpCsJacGridSchedulerInfo::FlagBits,int>, 0x0
    unsigned char m_priority;   // 0x4
};   // 0x8
