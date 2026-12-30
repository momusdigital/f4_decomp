// BGSEquipSlot: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSTArray.h"
#include "BSTArray_inst.h"
#include "TESForm.h"

class ActorValueInfo;
class TESFile;

class BGSEquipSlot : public TESForm
{
public:
    virtual ~BGSEquipSlot();
    static void InitEquipSlots();
    virtual void InitializeData();
    virtual bool Load(TESFile *);
    virtual void InitItemImpl();
    bool CheckForSlotConflict(const BGSEquipSlot *) const;
    bool UsesSlot(const BGSEquipSlot *, bool) const;
    bool ConditionRequired(const ActorValueInfo *) const;
    unsigned int GetBaseSlotCount() const;
    const BGSEquipSlot *GetBaseSlot(unsigned int) const;
    unsigned int GetSlotCount() const;
    const BGSEquipSlot *GetSlot(unsigned int) const;

    BSTArray<BGSEquipSlot *,BSTArrayHeapAllocator> ParentSlotA;   // 0x20
    unsigned int uiFlags;   // 0x38
    ActorValueInfo *pConditionActorValue;   // 0x40

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    bool QUseAllParents() const;
    bool QParentsOptional() const;
    const ActorValueInfo *QConditionActorValue() const;
    unsigned int GetBaseSlotIndex(const BGSEquipSlot *) const;
    unsigned int GetSlotIndex(const BGSEquipSlot *) const;
    unsigned int QParentCount() const;
    BGSEquipSlot *QParent(unsigned int) const;
};   // 0x48
