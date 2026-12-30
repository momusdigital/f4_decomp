// TESClass: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "TESForm.h"
#include "types/BGSPropertySheet.h"
#include "types/CLASS_DATA.h"
#include "types/TESDescription.h"
#include "types/TESFullName.h"
#include "types/TESTexture.h"

class TESFile;

class TESClass : public TESForm, public TESFullName, public TESDescription, public TESTexture, public BGSPropertySheet
{
public:
    virtual ~TESClass();
    virtual void InitializeData();
    virtual bool Load(TESFile *);

    CLASS_DATA data;   // 0x68
};   // 0x70
