// ExtraPromotedRef: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSExtraData.h"
#include "BSTArray.h"
#include "BSTArray_inst.h"
#include "TESForm.h"

class TESForm;

class ExtraPromotedRef : public BSExtraData
{
public:
    virtual ~ExtraPromotedRef();
    bool IsOwner(TESForm *) const;
    void AddOwner(TESForm *);
    void RemoveOwner(TESForm *);

    BSTArray<TESForm *,BSTArrayHeapAllocator> PromotedRefOwners;   // 0x18
};   // 0x30
