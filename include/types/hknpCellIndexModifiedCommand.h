// hknpCellIndexModifiedCommand: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/hknpInternalCommand.h"

class hkOstream;
class hknpWorld;

struct hknpCellIndexModifiedCommand : public hknpInternalCommand
{
public:
    void printCommand(hknpWorld *, hkOstream &) const;

    unsigned char m_oldCellIndex;   // 0xc
    unsigned char m_newCellIndex;   // 0xd
};   // 0x10
