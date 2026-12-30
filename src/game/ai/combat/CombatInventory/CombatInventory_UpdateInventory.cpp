#define BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "BSIntrusiveRefCounted.h"
#include "BSReadWriteLock.h"
#include "BSUntypedPointerHandle_21_5.h"
#include "BSPointerHandle.h"
#include "NiPointer.h"
#include "TESForm.h"
#include "TESObjectREFR.h"
#include <string.h>
#include <new>
#include "shared/BSTArrayIteratorBase.h"

class Actor;
class SpellItem;
class TESObjectWEAP;
class TESBoundObject;
class CombatInventoryItem;
class HandleManager;

namespace BSCRC32
{
    void GenerateCRC(unsigned int& auiCRC, const void* __restrict apData, unsigned int auiSize, unsigned int auiSeed);
}

// Stand-in: the instance data of an object (reference counted, virtual destructor).
class TBO_InstanceData : public BSIntrusiveRefCounted
{
public:
    virtual ~TBO_InstanceData();
};

// Stand-in: the intrusive smart pointer over BSIntrusiveRefCounted.
template <class T> class BSTSmartPointer<T, BSTSmartPointerIntrusiveRefCount>
{
public:
    ~BSTSmartPointer()
    {
        T* pOld = pObject;
        if (pOld && !pOld->DecRef())
            delete pOld;
    }

    T* pObject;   // 0x0
};

// Stand-in: an object with its instance data (0x10 bytes).
class BGSObjectInstance
{
public:
    BGSObjectInstance(TESForm* apObject, TBO_InstanceData* apInstanceData = 0);
    BGSObjectInstance(const BGSObjectInstance& arRhs);
    BGSObjectInstance& operator=(const BGSObjectInstance& arRhs);

    bool operator==(const BGSObjectInstance& arRhs) const
    {
        return pObject == arRhs.pObject && spInstanceData.pObject == arRhs.spInstanceData.pObject;
    }

    TESForm* pObject;                                   // 0x0
    BSTSmartPointer<TBO_InstanceData, BSTSmartPointerIntrusiveRefCount> spInstanceData;   // 0x8
};

template <class T> class BGSObjectInstanceT : public BGSObjectInstance
{
};


// Stand-in: the iterator class of the array (empty base destructor keeps iterators in memory).
template <class T> class BSTArrayIterator : public BSTArrayIteratorBase
{
public:
    BSTArrayIterator(T* apCurrent) : pCurrent(apCurrent) {}
    BSTArrayIterator(const BSTArrayIterator& arRhs) : pCurrent(arRhs.pCurrent) {}
    ~BSTArrayIterator() {}

    bool operator!=(const BSTArrayIterator& arRhs) const { return pCurrent != arRhs.pCurrent; }
    BSTArrayIterator& operator++()
    {
        ++pCurrent;
        return *this;
    }
    BSTArrayIterator operator+(int aiOffset) const { return BSTArrayIterator(pCurrent + aiOffset); }
    T& operator*() const { return *pCurrent; }

    T* pCurrent;
};

// Stand-in: the shared dynamic array over the shared base types.
template <class T> class BSTArray<T, BSTArrayHeapAllocator> : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    typedef BSTArrayIterator<T> iterator;

    iterator begin() { return iterator(!size ? 0 : static_cast<T*>(data)); }
    iterator end() { return iterator(!size ? 0 : static_cast<T*>(data) + size); }
    T& operator[](uint32_t auiIndex) { return static_cast<T*>(data)[auiIndex]; }

    void Remove(uint32_t auiIndex, uint32_t auiCount);
    iterator RemoveAt(iterator aIter);

    iterator erase(const iterator& arIter)
    {
        uint32_t uiIndex = static_cast<uint32_t>(arIter.pCurrent - static_cast<T*>(data));
        Remove(uiIndex, 1);
        if (!size)
            return iterator(0);
        return iterator(static_cast<T*>(data) + uiIndex);
    }
};

struct BSTSetKeyValuePolicy
{
};

template <class T> struct BSTScatterTableDefaultHashPolicy
{
};

template <class K, class V, class KVPolicy> struct BSTScatterTableEntry
{
    BSTScatterTableEntry(const K& arKey, BSTScatterTableEntry* apNext) : key(arKey), pNext(apNext) {}

    K key;                                      // 0x0
    BSTScatterTableEntry* pNext;                // 0x10
};

template <class Entry> struct BSTScatterTableHeapAllocator
{
    uint64_t unk00;                 // 0x0
    Entry* pEntryArray;             // 0x8
};

template <class K, class V, class KVPolicy, class HashPolicy, class Allocator, unsigned int Grow> struct BSTScatterTableTraits
{
    typedef K key_type;
    typedef V value_type;
    typedef BSTScatterTableEntry<K, V, KVPolicy> Entry;
    typedef Allocator allocator_type;
};

template <class Traits> class BSTScatterTableKernel
{
public:
    typedef typename Traits::key_type K;
    typedef typename Traits::value_type V;
    typedef typename Traits::Entry Entry;

    struct NoOpPreviousValueFunctor
    {
        NoOpPreviousValueFunctor() {}
    };
    struct AlwaysMatchFunctor
    {
    };

    static unsigned int CalculateHash(const K& arKey)
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, &arKey, 0x10, 0);
        return uiHash;
    }

    template <class F> bool ConditionalRemoveAt(Entry* apEntries, unsigned int auiHash, const K& arKey, F& arFunctor);
    template <class F> bool SetAt(Entry* apEntries, unsigned int auiHash, const K& arKey, const V& arValue, F& arFunctor);

    uint32_t unk00;                 // 0x0
    uint32_t uiCapacity;            // 0x4
    uint32_t uiFree;                // 0x8
    uint32_t uiGood;                // 0xc
    Entry* pSentinel;               // 0x10
};

typedef BSTScatterTableTraits<
    BGSObjectInstance,
    BGSObjectInstance,
    BSTSetKeyValuePolicy,
    BSTScatterTableDefaultHashPolicy<BGSObjectInstance>,
    BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSObjectInstance, BGSObjectInstance, BSTSetKeyValuePolicy> >,
    8> BGSObjectInstanceSetTraits;

template <class Traits> class BSTScatterTableBase : public BSTScatterTableKernel<Traits>, public Traits::allocator_type
{
    friend class BSTSet_BGSObjectInstance;
    friend class CombatInventory;
public:
    typedef typename Traits::Entry Entry;
    typedef typename BSTScatterTableKernel<Traits>::NoOpPreviousValueFunctor NoOpPreviousValueFunctor;
    typedef typename BSTScatterTableKernel<Traits>::AlwaysMatchFunctor AlwaysMatchFunctor;
private:
    void Rehash();
protected:
    ~BSTScatterTableBase();
public:

    // the body of SetAt, which the game inlines at two of its three call sites here
    bool SetAtInline(Entry* pEntries, unsigned int auiHash, const BGSObjectInstance& arKey, const BGSObjectInstance& arValue, NoOpPreviousValueFunctor& arFunctor)
    {
        if (!pEntries)
            return false;
        unsigned int uiMask = uiCapacity - 1;
        Entry* pBucket = &pEntries[auiHash & uiMask];
        if (!pBucket->pNext)
        {
            new (pBucket) Entry(arValue, pSentinel);
            --uiFree;
            return true;
        }
        Entry* pEntry = pBucket;
        do
        {
            if (arKey == pEntry->key)
                return true;
            pEntry = pEntry->pNext;
        } while (pEntry != pSentinel);
        Entry* pFree = 0;
        if (!uiFree)
            return false;
        do
        {
            uiGood = (uiGood - 1) & uiMask;
            if (!pEntries[uiGood].pNext)
                pFree = &pEntries[uiGood];
        } while (!pFree);
        --uiFree;
        Entry* pHome = &pEntries[CalculateHash(pBucket->key) & (uiCapacity - 1)];
        if (pBucket == pHome)
        {
            new (pFree) Entry(arValue, pBucket->pNext);
            pBucket->pNext = pFree;
        }
        else
        {
            Entry* pPrev = pHome;
            while (pPrev->pNext != pBucket)
                pPrev = pPrev->pNext;
            memcpy_s(pFree, sizeof(Entry), pBucket, sizeof(Entry));
            pPrev->pNext = pFree;
            new (pBucket) Entry(arValue, pSentinel);
        }
        return true;
    }

    void Insert(const BGSObjectInstance& arKey, NoOpPreviousValueFunctor& arFunctor)
    {
        unsigned int uiHash = CalculateHash(arKey);
        while (!SetAt(pEntryArray, uiHash, arKey, arKey, arFunctor))
            Rehash();
    }

    bool GetAt(const BGSObjectInstance& arKey, BGSObjectInstance& arValue) const
    {
        unsigned int uiHash = CalculateHash(arKey);
        Entry* pFound = 0;
        Entry* pEntries = pEntryArray;
        if (pEntries)
        {
            Entry* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
            if (pEntry && pEntry->pNext)
            {
                do
                {
                    if (arKey == pEntry->key)
                    {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                } while (pEntry && pEntry != pSentinel);
            }
        }
        bool bFound = pFound != 0;
        if (bFound)
            arValue = pFound->key;
        return bFound;
    }

    __forceinline bool Contains(const BGSObjectInstance& arKey) const
    {
        BGSObjectInstance value(0, 0);
        return GetAt(arKey, value);
    }

    bool Remove(const BGSObjectInstance& arKey, AlwaysMatchFunctor& arFunctor)
    {
        unsigned int uiHash = CalculateHash(arKey);
        return ConditionalRemoveAt(pEntryArray, uiHash, arKey, arFunctor);
    }

    uint32_t GetSize() const { return uiCapacity - uiFree; }

};

typedef BSTScatterTableBase<BGSObjectInstanceSetTraits> BSTScatterTableBase_BGSObjectInstance;

extern BSTScatterTableEntry<BGSObjectInstance, BGSObjectInstance, BSTSetKeyValuePolicy> BSTScatterTableKernel_deadbeef_BGSObjectInstance_BSTSetKeyValuePolicy;
extern const void* const ForEachFunctorAdapter_vftable_lambda_7f2e9e90;
extern const void* const Actor_ForEachSpellVisitor_vftable;
extern const BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > BSUntypedPointerHandle_21_5_hNull;

// Stand-in: the set of object instances (0x30 bytes).
class BSTSet_BGSObjectInstance
{
public:
    BSTSet_BGSObjectInstance()
    {
        kTable.uiCapacity = 0;
        kTable.uiFree = 0;
        kTable.uiGood = 0;
        kTable.pSentinel = &BSTScatterTableKernel_deadbeef_BGSObjectInstance_BSTSetKeyValuePolicy;
        kTable.pEntryArray = 0;
    }

    uint64_t unk00;                                     // 0x0
    BSTScatterTableBase_BGSObjectInstance kTable;       // 0x8
};

// Stand-in: one entry of the item data map (0x20 bytes).
struct CombatInventoryItemDataEntry
{
    BGSObjectInstance key;                      // 0x0
    void* pValue;                               // 0x10
    CombatInventoryItemDataEntry* pNext;        // 0x18
};

void BSTScatterTableKernel_NoOpFunctor_BGSObjectInstance_uint(BGSObjectInstance& arKey, void*& arValue);

// Stand-in: the map from object instance to combat item data (0x30 bytes).
class CombatInventoryItemDataMap
{
public:
    static void NoOpFunctor(BGSObjectInstance& arKey, void*& arValue);

    void Clear()
    {
        if (pEntryArray)
        {
            CombatInventoryItemDataEntry* pEntry = pEntryArray;
            for (uint32_t uiCount = uiCapacity; uiCount; ++pEntry)
            {
                --uiCount;
                if (pEntry->pNext)
                {
                    BSTScatterTableKernel_NoOpFunctor_BGSObjectInstance_uint(pEntry->key, pEntry->pValue);
                    TBO_InstanceData* pOld = pEntry->key.spInstanceData.pObject;
                    pEntry->pNext = 0;
                    if (pOld && !pOld->DecRef())
                        delete pOld;
                }
            }
        }
        else
        {
            uiCapacity = 0;
        }
        uiFree = uiCapacity;
        uiGood = uiCapacity;
    }

    uint64_t unk00;                             // 0x0
    uint32_t unk08;                             // 0x8
    uint32_t uiCapacity;                        // 0xc
    uint32_t uiFree;                            // 0x10
    uint32_t uiGood;                            // 0x14
    void* pSentinel;                            // 0x18
    uint64_t unk20;                             // 0x20
    CombatInventoryItemDataEntry* pEntryArray;  // 0x28
};

// Stand-in: the combat controller (attacker handle and cached attacker).
class CombatController
{
public:
    uint64_t unk00;             // 0x0
    uint64_t unk08;             // 0x8
    uint64_t unk10;             // 0x10
    uint64_t Map_pTerminator;             // 0x18
    uint64_t unk20;             // 0x20
    uint64_t Map_pTable;             // 0x28
    uint64_t unk30;             // 0x30
    uint64_t unk38;             // 0x38
    uint64_t pCombatGroup;             // 0x40
    uint64_t pCombatState;             // 0x48
    uint64_t pCombatInventory;             // 0x50
    uint64_t pCombatBlackboard;             // 0x58
    uint64_t pBehaviorController;             // 0x60
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hAttacker;   // 0x68
    uint32_t hTarget_iBits;                                                     // 0x6c
    uint64_t unk70;             // 0x70
    uint64_t unk78;             // 0x78
    uint64_t pCurrentCombatStyle;             // 0x80
    uint64_t unk88;             // 0x88
    uint64_t unk90;             // 0x90
    uint64_t AimControllerArray_pBuffer;             // 0x98
    uint64_t unka0;             // 0xa0
    uint64_t unka8;             // 0xa8
    uint64_t pActiveAimController;             // 0xb0
    uint64_t pCurrentAimController;             // 0xb8
    uint64_t ViewControllerArray_pBuffer;             // 0xc0
    uint64_t unkc8;             // 0xc8
    uint64_t unkd0;             // 0xd0
    uint64_t pActiveViewController;             // 0xd8
    uint64_t CombatAreaArray_pBuffer;             // 0xe0
    uint64_t unke8;             // 0xe8
    uint64_t unkf0;             // 0xf0
    uint64_t pActiveCombatArea;             // 0xf8
    uint64_t TargetSelectorArray_pBuffer;            // 0x100
    uint64_t unk108;            // 0x108
    uint64_t unk110;            // 0x110
    uint64_t spDefaultTargetSelector_m_pObject;            // 0x118
    uint64_t pActiveTargetSelector;            // 0x120
    uint64_t CombatObjectArray_pBuffer;            // 0x128
    uint64_t unk130;            // 0x130
    uint64_t unk138;            // 0x138
    uint64_t unk140;            // 0x140
    uint64_t unk148;            // 0x148
    uint64_t unk150;            // 0x150
    uint64_t BehaviorTreeMap_pTerminator;            // 0x158
    uint64_t unk160;            // 0x160
    uint64_t BehaviorTreeMap_pTable;            // 0x168
    uint64_t unk170;            // 0x170
    Actor* pCachedAttacker;                                             // 0x178
};

template <class T, class M> class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle, NiPointer<T>& arSmartPointer);
};

// Stand-in: a stack of an inventory item.
struct Stack
{
    uint64_t unk00;             // 0x0
    uint64_t unk08;             // 0x8
    uint64_t spNextStack;             // 0x10
    uint64_t spExtra;             // 0x18
    uint32_t uiCount;    // 0x20
};

// Stand-in: one inventory item (0x10 bytes).
class BGSInventoryItem
{
public:
    static BGSInventoryItem& GetScratchItem();
    template <class F> void ForEachStack(F& arFunctor);

    TESBoundObject* pObject;            // 0x0
    Stack* pStackData;  // 0x8
};

template <> class BSTArrayIterator<BGSInventoryItem>
{
public:
    BSTArrayIterator(BGSInventoryItem* apCurrent) : pCurrent(apCurrent) {}
    bool operator!=(const BSTArrayIterator& arRhs) const { return pCurrent != arRhs.pCurrent; }
    BSTArrayIterator& operator++() { ++pCurrent; return *this; }
    BGSInventoryItem& operator*() const { return *pCurrent; }
    BGSInventoryItem* pCurrent;
};

// Stand-in: the inventory list of a reference.
class BGSInventoryList
{
public:
    uint64_t unk00;             // 0x0
    uint64_t pSinksA_pBuffer;             // 0x8
    uint64_t unk10;             // 0x10
    uint64_t unk18;             // 0x18
    uint64_t pPendingRegistersA_pBuffer;             // 0x20
    uint64_t unk28;             // 0x28
    uint64_t unk30;             // 0x30
    uint64_t pPendingUnregistersA_pBuffer;             // 0x38
    uint64_t unk40;             // 0x40
    uint64_t unk48;             // 0x48
    uint64_t unk50;             // 0x50
    BSTArray<BGSInventoryItem, BSTArrayHeapAllocator> data;        // 0x58
    uint64_t unk70;                         // 0x70
    BSReadWriteLock rwLock;                 // 0x78
};

struct ContainerObject
{
    int32_t count;              // 0x0
    TESBoundObject* pObj;       // 0x8
};

// Stand-in: a container's object list.
struct TESContainer
{
    uint64_t unk00;                     // 0x0
    ContainerObject** pContainerObjects; // 0x8
    uint32_t numContainerObjects;       // 0x10
};

// Stand-in: the scoped read lock.
class BSAutoReadLock
{
public:
    BSAutoReadLock(BSReadWriteLock* apLock) : pLock(apLock) { pLock->LockForRead(); }
    ~BSAutoReadLock()
    {
        if (pLock)
            pLock->UnlockRead();
    }

    BSReadWriteLock* pLock;
};

class Actor : public TESObjectREFR
{
public:
    class ForEachSpellVisitor
    {
    public:
        virtual ~ForEachSpellVisitor() {}
        virtual bool operator()(SpellItem& arSpell) = 0;
    };

    TESContainer* HasContainer();
    void ForEachSpell(ForEachSpellVisitor& arVisitor);
    BGSObjectInstanceT<TESObjectWEAP> GetUnarmedWeapon() const;
};

template <class A, class V, class F> class ForEachFunctorAdapter : public V
{
public:
    ForEachFunctorAdapter(const F& arFunctor) : kFunctor(arFunctor) {}
    virtual bool operator()(A aArg);

    F kFunctor;
};

// Stand-in: the combat inventory item (instance at 0x10, type in the flags at 0x24).
class CombatInventoryItem
{
public:
    BGSObjectInstance GetObjectInstance() const { return kObjectInstance; }

    uint64_t unk00;                     // 0x0
    uint64_t unk08;                     // 0x8
    BGSObjectInstance kObjectInstance;  // 0x10
    uint32_t fScore;                     // 0x20
    uint32_t uiFlags;                   // 0x24
    uint64_t Slot_pEquipSlot;                     // 0x28
    uint64_t unk30;                     // 0x30
    TESForm* pAmmo;                     // 0x38
};

class CombatInventory
{
protected:
    void UpdateInventory();
    bool AddItem(const BGSObjectInstance& arObjectInstance);
public:
    void UpdateItem(BSTSet_BGSObjectInstance& arItemSet, BGSInventoryItem& arItem, Stack* apStack);
    void UpdateSpell(BSTSet_BGSObjectInstance& arItemSet, SpellItem& arSpell);

    CombatController* pCombatController;                            // 0x0
    BSTArray<NiPointer<CombatInventoryItem>, BSTArrayHeapAllocator> InventoryArray[7];   // 0x8
    BSTArray<BGSObjectInstance, BSTArrayHeapAllocator> PrimaryItemArray;                  // 0xb0
    BSTArray<TESForm*, BSTArrayHeapAllocator> SecondaryItemArray;                         // 0xc8
    const void* pEquipSlotArray;                                   // 0xe0
    CombatInventoryItemDataMap ItemDataMap;                        // 0xe8
    BSTArray<BGSObjectInstance, BSTArrayHeapAllocator> DefaultEquipmentArray;             // 0x118
};

// stand-in for the per-stack lambda nested in the item update lambda (captures by reference: the stop flag, the
// item, the item set, and the enclosing lambda's copy of this)
struct CombatInventoryStackFunctor
{
    bool operator()(Stack* apStack) const;

    bool* pStop;
    BGSInventoryItem* pItem;
    BSTSet_BGSObjectInstance* pItemSet;
    CombatInventory* const* ppInventory;
};

// stand-in for the item update lambda (captures: the item set by reference, this)
void BGSInventoryItem_ForEachStack_lambda_be1f6e86(BGSInventoryItem* apItem, CombatInventoryStackFunctor& arFunctor);

struct CombatInventoryUpdateItemFunctor
{
    void operator()(BGSInventoryItem& arItem) const
    {
        bool bStop = false;
        CombatInventoryStackFunctor kStackFunctor = { &bStop, &arItem, pItemSet, &pInventory };
        BGSInventoryItem_ForEachStack_lambda_be1f6e86(&arItem, kStackFunctor);
    }

    BSTSet_BGSObjectInstance* pItemSet;
    CombatInventory* pInventory;
};

// stand-in for the spell update lambda (captures: the item set by reference, this)
struct CombatInventoryUpdateSpellFunctor
{
    bool operator()(SpellItem& arSpell) const;

    BSTSet_BGSObjectInstance* pItemSet;
    CombatInventory* pInventory;
};

// stand-in for the controller's attacker reference (cached pointer and handle), copied to the stack
// The table of live handles.
struct HandleEntry
{
    unsigned int uiBits;
    BSHandleRefObject* pObject;
};

extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

// @f4-second-body 0x140023870
template <class T, class M>
bool BSPointerHandleManagerInterface<T, M>::GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle,
                                                           NiPointer<T>& arSmartPointer)
{
    unsigned int uiBits = arHandle.iBits;
    if (uiBits)
    {
        unsigned int uiIndex = uiBits & 0x1fffff;
        unsigned int uiAge = uiBits & 0x3e00000;
        HandleEntry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiIndex];
        arSmartPointer = static_cast<T*>(rEntry.pObject);
        unsigned int uiEntryBits = rEntry.uiBits;
        if (!(uiEntryBits & 0x4000000) || (uiEntryBits & 0x3e00000) != uiAge
            || (static_cast<T*>(arSmartPointer))->m_uiRefCount >> 11 != uiIndex)
            arSmartPointer = 0;
    }
    else
    {
        arSmartPointer = 0;
    }
    return arSmartPointer != 0;
}

struct CombatActorReference
{
    Actor* pActor;
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hActor;
};

void BSTScatterTableKernel_NoOpFunctor_BGSObjectInstance_uint(BGSObjectInstance& arKey, void*& arValue);

TESContainer* TESObjectREFR_HasContainer(TESObjectREFR* apRef);

// Q14: the removal from one inventory array, merged by the compiler
static __forceinline void RemoveItemsInSet(BSTArray<NiPointer<CombatInventoryItem>, BSTArrayHeapAllocator>* pArray, BSTSet_BGSObjectInstance& arSet)
{
    for (BSTArray<NiPointer<CombatInventoryItem>, BSTArrayHeapAllocator>::iterator it = pArray->begin(); pArray && it != pArray->end();)
    {
        CombatInventoryItem* pItem = *it;
        TESForm* pAmmo = (pItem->uiFlags & 0xf0) == 0x20 ? pItem->pAmmo : 0;
        if (arSet.kTable.Contains(pItem->GetObjectInstance()) || (pAmmo && arSet.kTable.Contains(pAmmo)))
            it = pArray->erase(it);
        else
            ++it;
    }
}

struct CachedActor
{
    CachedActor(Actor* apActor, const BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> >& ahActor) : pActor(apActor), hActor(apActor ? BSUntypedPointerHandle_21_5_hNull : ahActor) {}

    Actor* pActor;
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hActor;
};

// An actor and the smart pointer that keeps it alive.
struct ActorPointer
{
    operator Actor*() const { return pActor; }

    NiPointer<Actor> spActor;
    Actor* pActor;
};

inline ActorPointer GetAttacker(const CombatController* apController)
{
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hAttacker = apController->hAttacker;
    CachedActor kAttacker(apController->pCachedAttacker, hAttacker);
    ActorPointer kResult;
    if (kAttacker.hActor.iBits)
    {
        BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(kAttacker.hActor, kResult.spActor);
        kResult.pActor = kResult.spActor;
    }
    else
    {
        kResult.pActor = kAttacker.pActor;
    }
    return kResult;
}

// src: PC_PDB_2019 0x1410405d0
void CombatInventory::UpdateInventory()
{
    ActorPointer spattacker = GetAttacker(pCombatController);
    Actor* pAttacker = spattacker;

    BSTSet_BGSObjectInstance currentItemSet;
    BSTScatterTableBase_BGSObjectInstance::NoOpPreviousValueFunctor kNoOp;

    // the set's insert (hash, then SetAt until it succeeds, rehashing in between) is written out at the two call
    // sites where the game inlines SetAt; the primary array's insert keeps the call

    for (int iArray = 0; iArray < 7; ++iArray)
    {
        for (uint32_t i = 0; i < InventoryArray[iArray].size; ++i)
        {
            BGSObjectInstance kObject = InventoryArray[iArray][i]->GetObjectInstance();
            unsigned int uiHash = BSTScatterTableBase_BGSObjectInstance::CalculateHash(kObject);
            while (!currentItemSet.kTable.SetAtInline(currentItemSet.kTable.pEntryArray, uiHash, kObject, kObject, kNoOp))
                currentItemSet.kTable.Rehash();
        }
    }
    for (uint32_t i = 0; i < PrimaryItemArray.size; ++i)
        currentItemSet.kTable.Insert(PrimaryItemArray[i], kNoOp);
    for (uint32_t i = 0; i < SecondaryItemArray.size; ++i)
    {
        BGSObjectInstance kObject(SecondaryItemArray[i], 0);
        unsigned int uiHash = BSTScatterTableBase_BGSObjectInstance::CalculateHash(kObject);
        while (!currentItemSet.kTable.SetAtInline(currentItemSet.kTable.pEntryArray, uiHash, kObject, kObject, kNoOp))
            currentItemSet.kTable.Rehash();
    }

    // the item data map's Clear and the default equipment array's clear-and-free are written out where the game
    // inlines them
    ItemDataMap.Clear();

    if (DefaultEquipmentArray.data)
    {
        BGSObjectInstance* pObjects = static_cast<BGSObjectInstance*>(DefaultEquipmentArray.data);
        uint32_t uiSize = DefaultEquipmentArray.size;
        for (uint32_t i = 0; i < uiSize; ++i)
            pObjects[i].~BGSObjectInstance();
        DefaultEquipmentArray.Deallocate();
        DefaultEquipmentArray.size = 0;
    }

    CombatInventoryUpdateItemFunctor updateItemFunctor = { &currentItemSet, this };

    BGSInventoryList* pInventoryList = pAttacker->pInventoryList;
    if (pInventoryList)
    {
        BSAutoReadLock kLock(&pInventoryList->rwLock);
        for (BGSInventoryItem& kItem : pInventoryList->data)
        {
            updateItemFunctor(kItem);
        }
    }
    else
    {
        TESContainer* pContainer = TESObjectREFR_HasContainer(pAttacker);
        if (pContainer)
        {
            BGSInventoryItem& kScratch = BGSInventoryItem::GetScratchItem();
            for (uint32_t i = 0; i < pContainer->numContainerObjects; ++i)
            {
                ContainerObject* pObject = pContainer->pContainerObjects[i];
                if (pObject)
                {
                    uint32_t uiCount = pObject->count;
                    kScratch.pObject = pObject->pObj;
                    if (kScratch.pStackData)
                        kScratch.pStackData->uiCount = uiCount < 1 ? 1 : uiCount;
                    updateItemFunctor(kScratch);
                }
            }
        }
    }

    CombatInventoryUpdateSpellFunctor updateSpellFunctor = { &currentItemSet, this };
    struct SpellVisitorHolder
    {
        SpellVisitorHolder(const CombatInventoryUpdateSpellFunctor& arFunctor) : pVftable(&ForEachFunctorAdapter_vftable_lambda_7f2e9e90), kFunctor(arFunctor) {}
        ~SpellVisitorHolder() { pVftable = &Actor_ForEachSpellVisitor_vftable; }
        const void* pVftable;
        CombatInventoryUpdateSpellFunctor kFunctor;
    } kSpellVisitor(updateSpellFunctor);
    pAttacker->ForEachSpell(*reinterpret_cast<Actor::ForEachSpellVisitor*>(&kSpellVisitor));

    BGSObjectInstanceT<TESObjectWEAP> kUnarmed = pAttacker->GetUnarmedWeapon();
    BSTScatterTableBase_BGSObjectInstance::AlwaysMatchFunctor kAlwaysMatch;
    if (!currentItemSet.kTable.Remove(kUnarmed, kAlwaysMatch))
        AddItem(kUnarmed);

    if (currentItemSet.kTable.GetSize())
    {
        for (BSTArray<NiPointer<CombatInventoryItem>, BSTArrayHeapAllocator>& kArray : InventoryArray)
            RemoveItemsInSet(&kArray, currentItemSet);

        for (BSTArray<BGSObjectInstance, BSTArrayHeapAllocator>::iterator it2 = PrimaryItemArray.begin(); it2 != PrimaryItemArray.end();)
        {
            bool bFound = currentItemSet.kTable.Contains(*it2);
            it2 = bFound ? PrimaryItemArray.erase(it2) : it2 + 1;
        }

        for (BSTArray<TESForm*, BSTArrayHeapAllocator>::iterator it3 = SecondaryItemArray.begin(); it3 != SecondaryItemArray.end();)
        {
            BGSObjectInstance kObject(*it3, 0);
            bool bFound = currentItemSet.kTable.Contains(kObject);
            it3 = bFound ? SecondaryItemArray.RemoveAt(it3) : it3 + 1;
        }
    }
}
