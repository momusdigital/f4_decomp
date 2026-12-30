// hkbEventInfo: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

class hkClass;
class hkbEventInfo
{
public:
    bool isSyncPoint();

    __declspec(align(4)) uint8_t m_flags[0x4];   // hkFlags<enum hkbEventInfo::Flags,unsigned int>, 0x0

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    static const hkClass &staticClass();
};   // 0x4
