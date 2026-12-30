// ExtraOwnership: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSExtraData.h"
#include "types/OWNERSHIP_DATA.h"

class TESFile;
class TESForm;

class ExtraOwnership : public BSExtraData
{
public:
    virtual ~ExtraOwnership();
    void Load(TESFile *);
    void SetOwner(TESForm *);
    void SetOwnerFormID(unsigned int);

    OWNERSHIP_DATA Data;   // 0x18
};   // 0x28
