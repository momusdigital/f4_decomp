#pragma once
#include "f4_common.h"

struct PathingCellInfo
{
    unsigned int uiWorldSpaceID;   // +0x10
    unsigned int uiCellID;         // +0x14

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    int QCellKey() const;
};
