// BGSEquipType: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BaseFormComponent.h"

class BGSEquipSlot;
class BGSObjectInstance;
class BaseFormComponent;
class TBO_InstanceData;
class TESForm;

class BGSEquipType : public BaseFormComponent
{
public:
    virtual ~BGSEquipType();
    virtual BGSEquipSlot *GetEquipSlot(const TBO_InstanceData *) const;
    virtual void SetEquipSlot(BGSEquipSlot *);
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void CopyComponent(BaseFormComponent *);
    static const BGSEquipSlot *GetEquipSlot(const BGSObjectInstance &, unsigned int);
    static const BGSEquipSlot *GetEquipSlot(const BGSObjectInstance &);
    static BGSEquipType *GetFormAsEquipType(TESForm *);
    static BGSEquipSlot *GetEquipSlotForForm(TESForm *, const TBO_InstanceData *);
    static unsigned int GetEquipSlotIndex(const BGSObjectInstance &, const BGSEquipSlot *);
    static short GetEquipTypeID(TESForm *);

    BGSEquipSlot *pEquipSlot;   // 0x8
};   // 0x10
