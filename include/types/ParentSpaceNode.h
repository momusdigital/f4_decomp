// ParentSpaceNode: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

class TESObjectCELL;
class TESWorldSpace;

struct ParentSpaceNode
{
public:
    bool bWorldSpace;   // 0x0
    TESWorldSpace *pWorldSpace;   // 0x8
    TESObjectCELL *pInteriorCell;   // 0x10
};   // 0x18
