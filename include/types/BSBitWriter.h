// BSBitWriter: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/BSBitReader.h"

class BSBitWriter : public BSBitReader
{
public:
    void Write(unsigned __int64, unsigned __int64);
    void Poke(unsigned __int64, unsigned __int64);
    void ZeroToAlignment(unsigned __int64);
};   // 0x10
