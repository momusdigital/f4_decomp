// BGSMenuIcon: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "TESForm.h"
#include "types/TESIcon.h"

class TESFile;

class BGSMenuIcon : public TESForm, public TESIcon
{
public:
    virtual ~BGSMenuIcon();
    virtual bool Load(TESFile *);
};   // 0x30
