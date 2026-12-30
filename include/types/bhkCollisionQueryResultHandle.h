// bhkCollisionQueryResultHandle: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

struct bhkCollisionQueryResultHandle
{
public:
    bool IsValid() const;
    void Invalidate();

    unsigned __int64 ullData;   // 0x0
};   // 0x8
