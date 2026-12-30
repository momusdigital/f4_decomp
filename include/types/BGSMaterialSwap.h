// BGSMaterialSwap: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "TESForm.h"

class BSFixedString;
class TESFile;

class BGSMaterialSwap : public TESForm
{
public:
    virtual ~BGSMaterialSwap();
    virtual bool Load(TESFile *);
    bool GetSwapMaterial(const BSFixedString &, BSFixedString &) const;
    void SetSwapMaterial(const BSFixedString &, const char *);
    float GetColorRemappingIndex(const BSFixedString &) const;
    void SetColorRemappingIndex(const BSFixedString &, float);

    __declspec(align(8)) uint8_t SwapMap[0x30];   // BSTHashMap<BSFixedString,BGSMaterialSwap::Entry,BSTDefaultScatterTable>, 0x20
};   // 0x50
