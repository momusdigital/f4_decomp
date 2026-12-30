// BGSTextureModel: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/TESModel.h"

class BGSTextureModel : public TESModel
{
public:
    virtual ~BGSTextureModel();
    virtual void SetModel(const char *);
};   // 0x30
