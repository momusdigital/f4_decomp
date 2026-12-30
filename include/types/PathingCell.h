// PathingCell: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "shared/PathingCellInfo.h"
#include "types/BSPathingCell.h"

class TESForm;
class TESObjectCELL;
class TESWorldSpace;

class PathingCell : public BSPathingCell
{
public:
    virtual ~PathingCell();
    virtual unsigned int GetType() const;
    TESForm *GetParentSpace() const;
    TESWorldSpace *GetWorldSpace() const;
    TESObjectCELL *GetInteriorCell() const;
    TESObjectCELL *GetCell() const;

    PathingCellInfo Info;   // 0x10

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    static unsigned int GetClassType();
    TESObjectCELL *GetExteriorCell() const;
};   // 0x18
