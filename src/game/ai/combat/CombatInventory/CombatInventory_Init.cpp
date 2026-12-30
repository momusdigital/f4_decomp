#include "f4_common.h"
#include "Actor.h"
#include "MemoryManager.h"
#include <intrin.h>
#include "shared/TESObjectWEAP.h"
#include "shared/HandleManager.h"
#include "types/BGSEquipSlot.h"
#include "types/EquipSlotData.h"
#include "types/TESContainer.h"

class SpellItem;
class TESRace;

namespace BSContainer
{
    enum ForEachResult
    {
        Stop,
        Continue
    };
}

// The lock routines (BSReadWriteLock members, called by address).
void BSReadWriteLock_LockForWrite(BSReadWriteLock* apLock);   // LockForWrite
void BSReadWriteLock_LockForRead(BSReadWriteLock* apLock);   // LockForRead
void BSReadWriteLock_UnlockRead(BSReadWriteLock* apLock);   // UnlockRead
void BSReadWriteLock_UnlockWrite(BSReadWriteLock* apLock);   // UnlockWrite

class BSAutoWriteLock
{
public:
    BSAutoWriteLock(BSReadWriteLock& arLock) : pLock(&arLock) { BSReadWriteLock_LockForWrite(pLock); }
    ~BSAutoWriteLock()
    {
        if (pLock)
            BSReadWriteLock_UnlockWrite(pLock);
    }

    BSReadWriteLock* pLock;
};

class BSAutoReadLock
{
public:
    BSAutoReadLock(BSReadWriteLock& arLock) : pLock(&arLock) { BSReadWriteLock_LockForRead(pLock); }
    ~BSAutoReadLock()
    {
        if (pLock)
            BSReadWriteLock_UnlockRead(pLock);
    }

    BSReadWriteLock* pLock;
};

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

// The table of live handles.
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
    ~BGSObjectInstance()
    {
        if (pInstanceData)
            pInstanceData->DecRef();
    }

    TESForm* pObject;                  // 0x0
    TBO_InstanceData* pInstanceData;   // 0x8
};

template <class T>
class BGSObjectInstanceT : public BGSObjectInstance
{
};

class BGSInventoryItem
{
public:
    static BGSInventoryItem& GetScratchItem();

    TESForm* pObject;   // 0x0
    void* pStackData;   // 0x8
};

// BSTArray<BGSInventoryItem>
class BGSInventoryItemArray
{
public:
    BGSInventoryItem* begin() { BGSInventoryItem* p = 0; if (uiSize) p = pItems; return p; }
    BGSInventoryItem* end() { if (!uiSize) return 0; return pItems + uiSize; }

    BGSInventoryItem* pItems;   // 0x0
    unsigned int uiCapacity;    // 0x8
    unsigned int uiPad0c;
    unsigned int uiSize;        // 0x10
};

// A position in the item array.
class BGSInventoryItemIterator
{
public:
    BGSInventoryItemIterator(BGSInventoryItem* apItem) : pItem(apItem) {}
    bool operator!=(const BGSInventoryItemIterator& arOther) const { return pItem != arOther.pItem; }
    BGSInventoryItemIterator& operator++()
    {
        ++pItem;
        return *this;
    }
    BGSInventoryItem& operator*() const { return *pItem; }

    BGSInventoryItem* pItem;
};

class BGSInventoryList
{
public:
    unsigned char unk00[0x58];
    BGSInventoryItemArray kItems;   // 0x58
    unsigned char unk70[0x8];
    BSReadWriteLock kLock;      // 0x78
};

class CombatController
{
public:
    unsigned char unk000[0x68];
    ActorHandle hAttacker;      // 0x68
    unsigned char unk06c[0x10c];
    Actor* pCachedAttacker;     // 0x178
};


// Actor routines called by address.
class CombatActor : public Actor
{
public:
    BGSObjectInstanceT<TESObjectWEAP> Actor_GetUnarmedWeapon() const;   // GetUnarmedWeapon
};
void Actor_ForEachSpell(Actor* apActor, void* apVisitor);            // ForEachSpell
void Actor_ResetDamagePerSecond(Actor* apActor, Actor* apTarget);            // ResetDamagePerSecond
bool TESRace_QCanUseMeleeWeapons(TESRace* apRace);                            // TESRace::QCanUseMeleeWeapons
TESContainer* TESObjectREFR_HasContainer(TESObjectREFR* apRef);              // TESObjectREFR::HasContainer

class CombatInventoryItem
{
public:
    unsigned char unk00[0x40];
};

class CombatInventoryItemOneHandedBlock : public CombatInventoryItem
{
public:
    CombatInventoryItemOneHandedBlock(TESForm* apObject, float afA, float afB);
    void* operator new(size_t uiSize) { return MemoryManager::Instance().Allocate(uiSize, 0, false); }
};

extern BGSEquipSlot* OneHandBlockEquipSlot_pForm;   // the default one-handed equip slot

class CombatInventory
{
public:
    void Init();
    void Clear();

protected:
    bool AddItem(const BGSObjectInstance& arObjInstance);
    bool AddItem(CombatInventoryItem* apItem, const BGSEquipSlot* apSlot);
    void DetermineEquipment();

public:

    CombatController* pCombatController;   // 0x0
    unsigned char unk008[0xd8];
    const void* pEquipSlotArray;           // 0xe0
    unsigned char unk0e8[0x104];
    BSReadWriteLock Lock;                  // 0x1ec
};

// The item visitor (captures the inventory).
struct AddItemFunctor
{
    CombatInventory* pThis;
};

// The per-item stack visitor.
struct AddStacksFunctor
{
    bool* pbFound;
    BGSInventoryItem* pItem;
    AddItemFunctor* pAddItem;
};

// The container object visitor.
struct AddContainerObjectFunctor
{
    BGSInventoryItem* pScratch;
    AddItemFunctor* pAddItem;
};

void BGSInventoryItem_ForEachStack_lambda_26edd084(BGSInventoryItem* apItem, AddStacksFunctor& arFunctor);            // BGSInventoryItem::ForEachStack<lambda>
void TESContainer_ForEachContainerObject_lambda_cd692fed(TESContainer* apContainer, AddContainerObjectFunctor& arFunctor);  // TESContainer::ForEachContainerObject<lambda>

extern const void* ForEachFunctorAdapter_vftable_lambda_74d47e06;   // ForEachFunctorAdapter<SpellItem&, Actor::ForEachSpellVisitor, lambda>
extern const void* Actor_ForEachSpellVisitor_vftable;   // Actor::ForEachSpellVisitor

// Actor::ForEachSpellVisitor adapter holding the spell lambda (captures the inventory).
struct AddSpellAdapter
{
    AddSpellAdapter(CombatInventory* apThis) : pVtable(&ForEachFunctorAdapter_vftable_lambda_74d47e06), pThis(apThis) {}
    ~AddSpellAdapter() { pVtable = &Actor_ForEachSpellVisitor_vftable; }

    const void* pVtable;
    CombatInventory* pThis;
};

struct CachedActor
{
    CachedActor(Actor* apActor, ActorHandle ahActor) : pActor(apActor), hActor(apActor ? BSUntypedPointerHandle_21_5_hNull : ahActor) {}

    Actor* pActor;
    ActorHandle hActor;
};

// An actor and the smart pointer that keeps it alive.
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

// src: PC_PDB_2019 0x14103e3e0
void CombatInventory::Init()
{
    BSAutoWriteLock lock(Lock);
    ActorPointer spattacker = GetAttacker(pCombatController);
    Actor* pattacker = spattacker;
    pEquipSlotArray = reinterpret_cast<char*>(pattacker->pRace) + 0x5d8;
    Clear();

    AddItemFunctor addItemFunctor = { this };
    BGSInventoryList* pList = pattacker->pInventoryList;
    if (pList) {
        BSAutoReadLock readLock(pList->kLock);
        for (BGSInventoryItemIterator it(pList->kItems.begin()), itEnd(pList->kItems.end()); it != itEnd; ++it) {
            bool bFound = false;
            AddStacksFunctor kFunctor = { &bFound, &*it, &addItemFunctor };
            BGSInventoryItem_ForEachStack_lambda_26edd084(&*it, kFunctor);
        }
    } else {
        TESContainer* pContainer = TESObjectREFR_HasContainer(pattacker);
        if (pContainer) {
            AddContainerObjectFunctor kFunctor = { &BGSInventoryItem::GetScratchItem(), &addItemFunctor };
            TESContainer_ForEachContainerObject_lambda_cd692fed(pContainer, kFunctor);
        }
    }

    AddSpellAdapter addSpellFunctor(this);
    Actor_ForEachSpell(pattacker, &addSpellFunctor);

    BGSObjectInstanceT<TESObjectWEAP> kUnarmed = static_cast<CombatActor*>(pattacker)->Actor_GetUnarmedWeapon();
    AddItem(kUnarmed);

    BGSEquipSlot* pSlot = OneHandBlockEquipSlot_pForm;
    if (pSlot && TESRace_QCanUseMeleeWeapons(pattacker->pRace))
        AddItem(new CombatInventoryItemOneHandedBlock(kUnarmed.pObject, 1.0f, 0.0f), pSlot);

    DetermineEquipment();
    Actor_ResetDamagePerSecond(pattacker, 0);
}
