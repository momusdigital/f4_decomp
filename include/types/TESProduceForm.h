// TESProduceForm: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BaseFormComponent.h"

class BGSSoundDescriptorForm;
class NiAVObject;
class TESBoundObject;
class TESForm;
class TESObjectREFR;

class TESProduceForm : public BaseFormComponent
{
public:
    virtual ~TESProduceForm();
    virtual void InitializeDataComponent();
    virtual void InitComponent(TESForm *);
    bool HandleActivate(TESObjectREFR *, TESObjectREFR *) const;
    static void UpdateProduce3D(TESObjectREFR &, NiAVObject *, bool);
    static bool SetHarvested(TESObjectREFR *, bool);

    BGSSoundDescriptorForm *pHarvestSound;   // 0x8
    TESBoundObject *pProduceItem;   // 0x10
    unsigned char iProduceChance[4];   // 0x18

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void SetHarvestSound(BGSSoundDescriptorForm *);
};   // 0x20
