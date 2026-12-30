#include "f4_common.h"
#include "TESForm.h"
#include "ActorValueOwner.h"
#include "BSScrapArray.h"
#include <intrin.h>
#include <cstddef>
#include "BSTSingletonImplicit.h"

class BGSEquipSlot;
class CombatController;
class CombatInventory;
class CombatInventoryItem;

extern float real_7f7fffff;

class ActorValueInfo : public TESForm
{
public:
    unsigned char unk020[0x150];
    unsigned int eAVType;   // 0x170
};

class ActorValue
{
public:
    unsigned char unk000[0x120];
    const ActorValueInfo* pHealth;         // 0x120
    unsigned char unk128[0xd8];
    const ActorValueInfo* pActionPoints;   // 0x200
};


class Actor : public TESForm
{
public:
    float GetRestoreActorValueRate(const ActorValueInfo& arInfo);

    unsigned char unk020[0x38];
    ActorValueOwner avOwner;   // 0x58
};

class TBO_InstanceData
{
public:
    virtual void DeleteThis(unsigned int auiFlags);

    long iRefCount;

    void DecRef()
    {
        if (_InterlockedDecrement(&iRefCount) == 0)
            DeleteThis(1);
    }
};

class BGSObjectInstance
{
public:
    BGSObjectInstance(const BGSObjectInstance& arOther);
    ~BGSObjectInstance()
    {
        if (pInstanceData)
            pInstanceData->DecRef();
    }

    bool operator==(const BGSObjectInstance& arOther) const
    {
        return pObject == arOther.pObject && pInstanceData == arOther.pInstanceData;
    }

    TESForm* pObject;                  // 0x0
    TBO_InstanceData* pInstanceData;   // 0x8
};

class CombatInventoryItem
{
public:
    BGSObjectInstance GetObjectInstance() const { return kInstance; }

    unsigned char unk00[0x10];
    BGSObjectInstance kInstance;   // 0x10
};

class CombatInventoryItemDataMap
{
public:
    unsigned int GetCount(const BGSObjectInstance& arObjInstance) const;
};

struct CombatEquippedItem
{
    CombatInventoryItem* pItem;
    float fEquippedTimeStamp;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    T& operator[](unsigned int auiIndex) { return static_cast<T*>(this->data)[auiIndex]; }
    const T& operator[](unsigned int auiIndex) const { return static_cast<const T*>(this->data)[auiIndex]; }

    unsigned int Find(CombatInventoryItem* apItem) const
    {
        unsigned int uiFound = 0xFFFFFFFF;
        unsigned int uiCount = this->size;
        for (unsigned int i = 0; i < uiCount && uiFound == 0xFFFFFFFF; ++i) {
            if ((*this)[i].pItem == apItem)
                uiFound = i;
        }
        return uiFound;
    }

    __forceinline unsigned int Find(const BGSObjectInstance& arObjInstance) const
    {
        unsigned int uiFound = 0xFFFFFFFF;
        unsigned int uiCount = this->size;
        for (unsigned int i = 0; i < uiCount && uiFound == 0xFFFFFFFF; ++i) {
            if (arObjInstance == (*this)[i].pItem->GetObjectInstance())
                uiFound = i;
        }
        return uiFound;
    }

    unsigned int Find(const ActorValueInfo* apActorValue) const
    {
        unsigned int uiFound = 0xFFFFFFFF;
        unsigned int uiCount = this->size;
        for (unsigned int i = 0; i < uiCount && uiFound == 0xFFFFFFFF; ++i) {
            if ((*this)[i].pActorValue == apActorValue)
                uiFound = i;
        }
        return uiFound;
    }

    template <class T0, class T1, class T2>
    unsigned int Add(T0 a0, T1 a1, T2 a2);
};

class CombatInventory
{
public:
    unsigned char unk000[0xe8];
    CombatInventoryItemDataMap ItemDataMap;   // 0xe8
    unsigned char unk0f0[0xa0];
    BSTArray<CombatEquippedItem, BSTArrayHeapAllocator> EquippedItemArray;   // 0x190
};

class CombatInventoryResourceManager
{
public:
    struct ActorValueEntry
    {
        const ActorValueInfo* pActorValue;
        float fValue;
        float fCurrentValue;
        float fRegenRate;
    };

    ActorValueEntry& GetActorValueEntry(CombatInventoryItem* apItem, const ActorValueInfo* apActorValue);

    BSTArray<ActorValueEntry, BSScrapArrayAllocator> ActorValueArray;   // 0x00
    Actor* pOwner;                                                      // 0x20
    const CombatInventory* pInventory;                                  // 0x28
    float fRequiredMult;                                                // 0x30
    float fRegenTime;                                                   // 0x34
};

// src: PC_PDB_2019 0x141045260
CombatInventoryResourceManager::ActorValueEntry& CombatInventoryResourceManager::GetActorValueEntry(
    CombatInventoryItem* apItem, const ActorValueInfo* apActorValue)
{
    unsigned int uiIndex = 0;
    if (apActorValue) {
        if (apActorValue->eAVType == 6
            && pInventory->EquippedItemArray.Find(apItem) == 0xFFFFFFFF) {
            if (pInventory->ItemDataMap.GetCount(apItem->GetObjectInstance()) == 1
                && pInventory->EquippedItemArray.Find(apItem->GetObjectInstance()) != 0xFFFFFFFF) {
                const ActorValueInfo* pAV = (apActorValue == BSTSingletonImplicit<ActorValue>::QInstance().pActionPoints)
                    ? BSTSingletonImplicit<ActorValue>::QInstance().pHealth
                    : BSTSingletonImplicit<ActorValue>::QInstance().pActionPoints;
                uiIndex = ActorValueArray.Add(nullptr, pOwner->avOwner.GetActorValue(*pAV), 0.0f);
            } else {
                uiIndex = ActorValueArray.Add(nullptr, real_7f7fffff, 0.0f);
            }
        } else {
            uiIndex = ActorValueArray.Find(apActorValue);
            if (uiIndex == 0xFFFFFFFF)
                uiIndex = ActorValueArray.Add(apActorValue, pOwner->avOwner.GetActorValue(*apActorValue), pOwner->GetRestoreActorValueRate(*apActorValue));
        }
    }
    return ActorValueArray[uiIndex];
}
