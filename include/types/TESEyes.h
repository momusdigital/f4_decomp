// TESEyes: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "TESForm.h"
#include "types/TESFullName.h"
#include "types/TESTexture.h"

class TESFile;

class TESEyes : public TESForm, public TESFullName, public TESTexture
{
public:
    virtual ~TESEyes();
    virtual bool Load(TESFile *);

    char cFlags;   // 0x40
};   // 0x48
