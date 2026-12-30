// CELL_LOAD_DATA: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

class TESObjectCELL;
class TESWorldSpace;

struct CELL_LOAD_DATA
{
public:
    TESWorldSpace *pWorld;   // 0x0
    TESObjectCELL *pCell;   // 0x8
    int iX;   // 0x10
    int iY;   // 0x14
    unsigned int uiState;   // 0x18
    bool bFull3D;   // 0x1c
    bool bInterior;   // 0x1d
    bool bPreload;   // 0x1e
};   // 0x20
