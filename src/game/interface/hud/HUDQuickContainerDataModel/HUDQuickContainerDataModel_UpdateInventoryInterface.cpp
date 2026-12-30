#include "f4_common.h"
#include "BSReadWriteLock.h"
#define BSTARRAY_SPECIAL_MEMBERS
#include "BSTArray.h"
#include "TESForm.h"
#include "BSHandleRefObject.h"
#include "Setting.h"
#include <intrin.h>
#include "shared/HandleManager.h"
#include "types/BGSInventoryItem.h"


template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t iHandle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
public:
    BSPointerHandle(const BSPointerHandle& other) : Handle(other) {}
};


class BSAutoReadLock
{
public:
    explicit BSAutoReadLock(BSReadWriteLock* lock) : pLock(lock) { pLock->LockForRead(); }
    ~BSAutoReadLock()
    {
        if (pLock)
            pLock->UnlockRead();
    }

private:
    BSReadWriteLock* pLock;
};

class TESBoundObject;

namespace BSContainer
{
    enum ForEachResult { kStop, kContinue };
}

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    struct iterator
    {
        explicit iterator(T* apEntry) : pEntry(apEntry) {}
        T& operator*() const { return *pEntry; }
        iterator& operator++() { ++pEntry; return *this; }
        bool operator!=(const iterator& arOther) const { return pEntry != arOther.pEntry; }
        T* pEntry;
    };
    iterator begin() { return iterator(size == 0 ? nullptr : static_cast<T*>(Allocator::data)); }
    iterator end() { return iterator(size == 0 ? nullptr : static_cast<T*>(Allocator::data) + size); }

    ~BSTArray()
    {
        if (Allocator::data) {
            Allocator::Deallocate();
            size = 0;
        }
    }
};

class BGSInventoryList
{
public:
    template <class Visitor>
    void ForEachItem(const Visitor& visitor)
    {
        BSAutoReadLock lock(&RWLock);
        for (typename BSTArray<BGSInventoryItem>::iterator item = DataA.begin(), end = DataA.end(); item != end; ++item) {
            if (visitor(*item) != BSContainer::kContinue)
                break;
        }
    }

private:
    uint8_t pad00[0x58];
    BSTArray<BGSInventoryItem> DataA;
    float fCachedWeight;
    uint32_t hOwner;
    BSReadWriteLock RWLock;
};

class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    unsigned int GetInventoryItemCount() const;

private:
    uint8_t pad30[0xc8];

public:
    BGSInventoryList* pInventoryList;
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
        if (m_pObject != apObject)
        {
            T* pOld = m_pObject;
            if (apObject)
                apObject->IncRefCount();
            m_pObject = apObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

struct HandleEntry
{
    unsigned int uiBits;
    BSHandleRefObject* pObject;
};

extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // Looks a handle up; clears the handle and the pointer when the handle is stale (PC_PDB_2019 0x14000ab60, the TESObjectREFR
    // instance). Q14: the body is carried here (in-class, so it stays out of line as in the game) because the caller's code
    // depends on the compiler seeing that it keeps no pointer to the NiPointer.
    static bool GetSmartPointer(BSPointerHandle<T>& arHandle, NiPointer<T>& arSmartPointer)
    {
        const unsigned int uiBits = arHandle.iHandle;
        if (uiBits)
        {
            const unsigned int uiIndex = uiBits & 0x1fffff;
            const unsigned int uiAge = uiBits & 0x3e00000;
            const HandleEntry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiIndex];
            arSmartPointer = static_cast<T*>(rEntry.pObject);
            if (!((rEntry.uiBits >> 26) & 1) || (rEntry.uiBits & 0x3e00000) != uiAge
                || (arSmartPointer.m_pObject->m_uiRefCount >> 11) != uiIndex)
            {
                arHandle.iHandle = 0;
                arSmartPointer = 0;
            }
        }
        else
        {
            arSmartPointer = 0;
        }
        return arSmartPointer != 0;
    }
};

typedef BSPointerHandle<TESObjectREFR> ObjectRefHandle;
typedef BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> ObjectRefHandleManager;

namespace InventoryUserUIUtils
{
    class ItemChangeComparator
    {
        struct EquippedItem
        {
            float fRating;
            TESBoundObject* pObject;
        };

        BSTArray<EquippedItem> EquippedItems;
        int iEquippedItemValues[32];

    public:
        ItemChangeComparator();
        bool bSortByItemStats;
    };
}

class InventoryUserUIInterface;

struct QuickContainerStackFilter {};

// the lambda UpdateEntries hands to the inventory walk (captures the filter, the interface and the sorter); the game keeps
// its body out of line at 0x140a96230, which the symbol map names only by the lambda's hash
struct lambda_6e1e06659427c058fd2796349d0fbc26
{
    BSContainer::ForEachResult operator()(const BGSInventoryItem& arItem) const { return HUDQuickContainerDataModel_lambda_6e1e0665_operator_call(arItem); }
    BSContainer::ForEachResult HUDQuickContainerDataModel_lambda_6e1e0665_operator_call(const BGSInventoryItem& arItem) const;

    const QuickContainerStackFilter& filter;
    InventoryUserUIInterface* pThis;
    const InventoryUserUIUtils::ItemChangeComparator& sorter;
};

class InventoryUserUIInterface
{
public:
    void SetInventoryRef(ObjectRefHandle handle);
    void QueueListUpdate();
    void ClearEntries();

    void UpdateEntries(const QuickContainerStackFilter& filter,
                       const InventoryUserUIUtils::ItemChangeComparator& sorter)
    {
        ClearEntries();
        {
            NiPointer<TESObjectREFR> inventoryRef;
            ObjectRefHandleManager::GetSmartPointer(hInventoryRef, inventoryRef);
            if (inventoryRef) {
                BGSInventoryList* inventory = inventoryRef->pInventoryList;
                if (inventory) {
                    lambda_6e1e06659427c058fd2796349d0fbc26 visitor = {filter, this, sorter};
                    inventory->ForEachItem(visitor);
                }
            }
        }
        bListUpdateQueued = false;
    }

    uint8_t pad00[0x58];
    ObjectRefHandle hInventoryRef;
    uint8_t pad5c[0x1c];
    bool bListUpdateQueued;
};

class HUDQuickContainerDataModel
{
    void UpdateInventoryInterface(ObjectRefHandle ahContainerRef, bool aShouldHideList);

    uint8_t pad00[0x1b0];
    InventoryUserUIInterface InvInterface;
};

extern SettingT<INISettingCollection> uQCInventorySortThreshold;

// src: PC_PDB_2019 0x140a91e20
void HUDQuickContainerDataModel::UpdateInventoryInterface(ObjectRefHandle ahContainerRef, bool aShouldHideList)
{
    if (InvInterface.hInventoryRef.iHandle != ahContainerRef.iHandle) {
        InvInterface.SetInventoryRef(ahContainerRef);
        InvInterface.QueueListUpdate();
    }

    if (InvInterface.bListUpdateQueued && !aShouldHideList) {
        NiPointer<TESObjectREFR> spcontainerRef;
        ObjectRefHandleManager::GetSmartPointer(ahContainerRef, spcontainerRef);
        // Q14: the threshold is read into a local after the null test and before the count call (the game keeps it in edi
        // across the call), and the false result is shared by both tests as with &&; a local declared inside an if/else
        // gives setb, an unsequenced read is loaded after the call.
        unsigned int itemLimit;
        const bool sortByItemStats = spcontainerRef && (itemLimit = uQCInventorySortThreshold.uValue.u, spcontainerRef->GetInventoryItemCount() < itemLimit);

        InventoryUserUIUtils::ItemChangeComparator sorter;
        sorter.bSortByItemStats = sortByItemStats;
        QuickContainerStackFilter validationFunctor;
        InvInterface.UpdateEntries(validationFunctor, sorter);
    }
}
