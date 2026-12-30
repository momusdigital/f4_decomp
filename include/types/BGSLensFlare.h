// BGSLensFlare: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "TESForm.h"
#include "types/BSLensFlareRenderData.h"

class TESFile;

class BGSLensFlare : public TESForm, public BSLensFlareRenderData
{
public:
    virtual ~BGSLensFlare();
    virtual bool Load(TESFile *);
    virtual void InitItemImpl();
};   // 0x50
