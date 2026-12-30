// BSNavmeshTriLocation: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "NiPoint3.h"
#include "types/BSNavmeshTriHandle.h"

struct BSNavmeshTriLocation : public BSNavmeshTriHandle
{
public:
    void Print(char *, unsigned int) const;

    NiPoint3 Location;   // 0x10
};   // 0x20
