// BGSOutfit: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSTArray.h"
#include "BSTArray_inst.h"
#include "TESForm.h"

class TESFile;

class BGSOutfit : public TESForm
{
public:
    virtual ~BGSOutfit();
    virtual bool Load(TESFile *);
    virtual void InitItemImpl();

    BSTArray<TESForm *,BSTArrayHeapAllocator> OutfitItemA;   // 0x20
};   // 0x38
