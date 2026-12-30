#include "f4_common.h"
#include "Actor.h"
#include "BSTArray.h"
#include <intrin.h>
#include "shared/TESObjectWEAP.h"
#include "shared/HandleManager.h"
#include "types/BGSEquipSlot.h"
#include "types/EquipSlotData.h"
#include "AIProcess.h"

class CombatController;

template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    NiPointer& operator=(T* apObject)
    {
        if (m_pObject != apObject) {
            if (apObject)
                apObject->IncRefCount();
            T* pPrevious = m_pObject;
            m_pObject = apObject;
            if (pPrevious)
                pPrevious->DecRefCount();
        }
        return *this;
    }
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;


template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle, NiPointer<T>& arSmartPointer);
};

struct HandleEntry
{
    unsigned int uiBits;
    BSHandleRefObject* pObject;
};

extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

// @f4-second-body 0x140023870
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle,
                                                                 NiPointer<T>& arSmartPointer)
{
    unsigned int uiBits = arHandle.iBits;
    if (uiBits) {
        unsigned int uiIndex = uiBits & 0x1fffff;
        unsigned int uiAge = uiBits & 0x3e00000;
        HandleEntry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiIndex];
        arSmartPointer = static_cast<T*>(rEntry.pObject);
        unsigned int uiEntryBits = rEntry.uiBits;
        if (!(uiEntryBits & 0x4000000) || (uiEntryBits & 0x3e00000) != uiAge
            || arSmartPointer.m_pObject->m_uiRefCount >> 11 != uiIndex)
            arSmartPointer = 0;
    } else {
        arSmartPointer = 0;
    }
    return arSmartPointer != 0;
}

extern ActorHandle BSUntypedPointerHandle_21_5_hNull;   // the empty handle

class TBO_InstanceData
{
public:
    virtual void DeleteThis(unsigned int auiFlags);   // slot 0: the deleting destructor

    long iRefCount;   // 0x8

    void DecRef()
    {
        if (_InterlockedDecrement(&iRefCount) == 0)
            DeleteThis(1);
    }
};

class BGSObjectInstance
{
public:
    BGSObjectInstance(TESForm* apObject, TBO_InstanceData* apInstanceData);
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
    bool operator!=(const BGSObjectInstance& arOther) const { return !(*this == arOther); }

    TESForm* pObject;                  // 0x0
    TBO_InstanceData* pInstanceData;   // 0x8
};

template <class T>
class BGSObjectInstanceT : public BGSObjectInstance
{
};


class CombatActor : public Actor
{
public:
    BGSObjectInstanceT<TESObjectWEAP> Actor_GetUnarmedWeapon() const;
};

class BGSEquipType
{
public:
    static BGSEquipSlot* GetEquipSlotForForm(TESForm* apObject, const TBO_InstanceData* apInstanceData);
};

class CombatController
{
public:
    unsigned char unk000[0x68];
    ActorHandle hAttacker;      // 0x68
    unsigned char unk06c[0x10c];
    Actor* pCachedAttacker;     // 0x178
};

struct CachedActor
{
    CachedActor(Actor* apActor, ActorHandle ahActor) : pActor(apActor), hActor(apActor ? BSUntypedPointerHandle_21_5_hNull : ahActor) {}

    Actor* pActor;
    ActorHandle hActor;
};

struct ActorPointer
{
    Actor* operator->() const { return pActor; }
    operator Actor*() const { return pActor; }

    NiPointer<Actor> spActor;
    Actor* pActor;
};

inline ActorPointer GetAttacker(const CombatController* apController)
{
    CachedActor kAttacker(apController->pCachedAttacker, apController->hAttacker);
    ActorPointer kResult;
    if (kAttacker.hActor.iBits) {
        BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(kAttacker.hActor, kResult.spActor);
        kResult.pActor = kResult.spActor;
    } else {
        kResult.pActor = kAttacker.pActor;
    }
    return kResult;
}

class CombatInventoryItem : public NiRefObject
{
public:
    virtual unsigned int GetObjectType() const;
    virtual void SaveGame(void*) const;
    virtual void LoadGame(void*);
    virtual float GetMinRange() const;
    virtual float GetMaxRange() const;
    virtual float GetOptimalRange() const;
    virtual float GetEquipRange() const;
    virtual float CalculateScore(CombatController*);
    virtual CombatInventoryItem* Clone() const;
    virtual bool CheckBusy(CombatController*);
    virtual bool CheckShouldEquip(CombatController*);
    virtual bool GetResource(CombatController*, void*);
    virtual void Equip(CombatController*);
    virtual void Unequip(CombatController*);

    BGSObjectInstance GetObjectInstance() const { return kInstance; }

    BGSObjectInstance kInstance;        // 0x10
    float fScore;                       // 0x20
    unsigned int uiFlags;               // 0x24
    const BGSEquipSlot* pEquipSlot;     // 0x28
};

class CombatEquippedItem
{
public:
    NiPointer<CombatInventoryItem> spItem;
    float fEquippedTimeStamp;
};

template <>
class BSTArray<CombatEquippedItem, BSTArrayHeapAllocator> : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    CombatEquippedItem& operator[](unsigned int auiIndex) { return static_cast<CombatEquippedItem*>(this->data)[auiIndex]; }
    unsigned int GetSize() const { return this->size; }
    void Remove(unsigned int auiIndex, unsigned int auiCount);
};

class CombatInventory
{
protected:
    void VerifyEquippedItems();

    CombatController* pCombatController;   // 0x0
    unsigned char unk008[0x188];
    BSTArray<CombatEquippedItem, BSTArrayHeapAllocator> EquippedItemArray;   // 0x190
};

// src: PC_PDB_2019 0x141044810
void CombatInventory::VerifyEquippedItems()
{
    ActorPointer spattacker = GetAttacker(pCombatController);
    BGSObjectInstanceT<TESObjectWEAP> kUnarmed = static_cast<CombatActor*>(static_cast<Actor*>(spattacker))->Actor_GetUnarmedWeapon();
    for (unsigned int i = 0; i < EquippedItemArray.GetSize(); ++i) {
        CombatEquippedItem& rItem = EquippedItemArray[i];
        BGSEquipSlot* pSlot;
        {
            BGSObjectInstance kData(rItem.spItem->GetObjectInstance());
            const TBO_InstanceData* pInstanceData = kData.pInstanceData;
            pSlot = BGSEquipType::GetEquipSlotForForm(rItem.spItem->GetObjectInstance().pObject, pInstanceData);
        }
        if (pSlot) {
            TESForm* pExpected = (kUnarmed != rItem.spItem->GetObjectInstance()
                                      ? rItem.spItem->GetObjectInstance()
                                      : BGSObjectInstance(0, 0)).pObject;
            const BGSEquipSlot* pEquipSlot = rItem.spItem->pEquipSlot;
            AIProcess* pProcess = spattacker->pCurrentProcess;
            if (pExpected != pProcess->GetEquippedItem(pEquipSlot).pObject) {
                rItem.spItem->Unequip(pCombatController);
                EquippedItemArray.Remove(i, 1);
                --i;
            }
        }
    }
}
