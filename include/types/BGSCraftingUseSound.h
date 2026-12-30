// BGSCraftingUseSound: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BaseFormComponent.h"

class BGSSoundDescriptorForm;
class TESFile;
class TESForm;

class BGSCraftingUseSound : public BaseFormComponent
{
public:
    virtual ~BGSCraftingUseSound();
    void Load(TESFile *);
    virtual void InitComponent(TESForm *);

    BGSSoundDescriptorForm *pCraftingUseSound;   // 0x8

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    static BGSSoundDescriptorForm *GetCraftingUseSound(TESForm *);
    void SetCraftingUseSound(BGSSoundDescriptorForm *);
};   // 0x10
