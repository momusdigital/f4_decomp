// BGSSoundCategorySnapshot: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "TESForm.h"

class BGSSoundCategory;
class TESFile;

class BGSSoundCategorySnapshot : public TESForm
{
public:
    virtual ~BGSSoundCategorySnapshot();
    float GetCategoryMult(BGSSoundCategory *) const;
    virtual bool Load(TESFile *);
    virtual void InitItemImpl();

    __declspec(align(8)) uint8_t CategoryMultM[0x30];   // BSTHashMap<BGSSoundCategory *,float,BSTDefaultScatterTable>, 0x20
    unsigned char ucPriority;   // 0x50
};   // 0x58
