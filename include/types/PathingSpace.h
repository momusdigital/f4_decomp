// PathingSpace: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/BSPathingSpace.h"

class TESObjectCELL;
class TESWorldSpace;

class PathingSpace : public BSPathingSpace
{
public:
    virtual ~PathingSpace();

    union
    {
        TESWorldSpace *pWorldSpace;   // 0x10
        TESObjectCELL *pInteriorCell;   // 0x10
    };
    int eType;   // 0x18

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    static unsigned int GetClassType();
};   // 0x20
