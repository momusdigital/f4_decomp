// BGSInventoryItem: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

class BGSEquipSlot;
class BGSLoadFormBuffer;
class BGSSaveFormBuffer;
class EnchantmentItem;
class ExtraDataList;
class TBO_InstanceData;
class TESBoundObject;
class TESForm;

class AlchemyItem;
class BGSInventoryItem
{
public:
    static BGSInventoryItem &GetScratchItem();
    void SetBaseObject(TESBoundObject *, unsigned int);
    TESBoundObject *QObject() const;
    unsigned int SumStackCounts() const;
    TBO_InstanceData *GetInstanceData(unsigned int) const;
    unsigned int GetInstanceDataStack(const TBO_InstanceData *) const;
    float GetTotalWeight() const;
    bool IsQuestObject(unsigned int) const;
    bool CanBePickedUp() const;
    const char *GetDisplayFullName(const ExtraDataList &) const;
    const char *GetDisplayFullName(unsigned int) const;
    static const char *GetDisplayFullName(TESBoundObject &, const ExtraDataList &);
    void SaveGame(BGSSaveFormBuffer *) const;
    void LoadGame(BGSLoadFormBuffer *);
    void InitLoadGame(BGSLoadFormBuffer *);
    void FinishLoadGame(BGSLoadFormBuffer *);
    bool IsEquipped(unsigned int) const;
    bool IsEquipped(int) const;
    unsigned int GetEquippedCount() const;
    unsigned int GetEquippedStackID() const;
    bool HasExtra(unsigned int, int) const;
    bool HasExtra(int) const;
    const ExtraDataList *GetExtraDataAt(unsigned int) const;
    void SetEquipStateLocked(bool);
    void SetEquipState(bool, const ExtraDataList *, const BGSEquipSlot *, unsigned int, bool, bool);
    void SetEquipState(bool, unsigned int, const BGSEquipSlot *, unsigned int, bool, bool);
    char GetQuickkeyIndex(unsigned int) const;
    void ToggleFavorite(unsigned int);
    int GetInventoryValue(unsigned short, bool) const;
    int GetInventoryValue(unsigned int, bool) const;
    int GetInventoryValue(bool) const;
    TESForm *GetOwnerForm() const;
    unsigned int GetStealValue(TESForm *, unsigned int, int, bool) const;
    void Enchant(EnchantmentItem *);
    bool IsEmpty() const;
    bool RemoveStack(void *);
    bool IsAnyStackFlagged(int) const;
    unsigned int GetStackCount() const;
    void *GetStackAt(unsigned int) const;
    void MergeStacks();

    TESBoundObject *pObject;   // 0x0
    __declspec(align(8)) uint8_t spStackData[0x8];   // BSTSmartPointer<BGSInventoryItem::Stack,BSTSmartPointerIntrusiveRefCount>, 0x8

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void ShareWith(BGSInventoryItem &) const;
    int GetTotalValue() const;
    void SetQuickkeyIndex(unsigned int, char);
    void Poison(AlchemyItem *, unsigned int);
    bool HasMultipleStacks() const;
};   // 0x10
