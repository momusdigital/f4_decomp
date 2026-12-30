// BSBitReader: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

class BSBitReader
{
public:
    __int64 GetBitOffset(const void *, __int64) const;
    unsigned __int64 Read(unsigned __int64);
    unsigned __int64 Peek(unsigned __int64);
    unsigned int Read32();
    void Skip(__int64);

    unsigned __int64 *pPtr;   // 0x0
    unsigned __int64 uiBitOffset;   // 0x8
};   // 0x10
