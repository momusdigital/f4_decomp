// hkUFloat8: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

class hkUFloat8
{
public:
    static float decodeFloat(const unsigned short);
    static unsigned short getEncodedFloat(unsigned char);

    unsigned char m_value;   // 0x0
};   // 0x1
