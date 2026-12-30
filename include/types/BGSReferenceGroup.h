// BGSReferenceGroup: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "TESForm.h"

class TESFile;

class BGSReferenceGroup : public TESForm
{
public:
    virtual ~BGSReferenceGroup();
    virtual bool Load(TESFile *);
    virtual void InitItemImpl();
};   // 0x20
