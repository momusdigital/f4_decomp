// BSFileEntry: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/BSHash.h"

class BSFileEntry : public BSHash
{
public:
    bool GetCheckedFileFlag() const;
    bool GetCompressionFlag() const;

    unsigned int iSize;   // 0x8
    unsigned int iOffset;   // 0xc

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void SetOffset(unsigned int);
};   // 0x10
