// ExtraLargeRefOwnerCells: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSExtraData.h"
#include "BSTArray.h"
#include "BSTArray_inst.h"
#include "TESForm.h"

class TESForm;

class ExtraLargeRefOwnerCells : public BSExtraData
{
public:
    virtual ~ExtraLargeRefOwnerCells();
    void RemoveOwner(TESForm *);

    BSTArray<TESForm *,BSTArrayHeapAllocator> OwnerCellsA;   // 0x18

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void AddOwner(TESForm *);
    bool IsEmpty() const;
};   // 0x30
