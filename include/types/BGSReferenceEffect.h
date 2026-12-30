// BGSReferenceEffect: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "TESForm.h"

class TESFile;

class BGSReferenceEffect : public TESForm
{
public:
    virtual ~BGSReferenceEffect();
    virtual bool Load(TESFile *);
    virtual void InitializeData();
    virtual void ClearData();

    __declspec(align(8)) uint8_t tData[0x18];   // BGSReferenceEffect::Data, 0x20
};   // 0x38
