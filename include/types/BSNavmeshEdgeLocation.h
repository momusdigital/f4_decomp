// BSNavmeshEdgeLocation: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "NiPoint3.h"
#include "types/BSNavmeshEdgeHandle.h"

struct BSNavmeshEdgeLocation : public BSNavmeshEdgeHandle
{
public:
    NiPoint3 Location;   // 0x18

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void Print(char *, unsigned int) const;
};   // 0x28
