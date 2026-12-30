// Functions of game/interface/hud/HUDQuickContainerDataModel in the original source (src: PDB 1.10.155).
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "BSScrapArray.h"
#include <new>
#include "shared/InvInterfaceStateChangeEvent.h"
#include "TESObjectREFR.h"
#include "enums/BSContainer.h"

// @f4 0x140a96230  game/interface/InventoryUserUIInterface.h:305
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_HUDQuickContainerDataModel_lambda_6e1e0665_operator_call {
#define BSTARRAY_SPECIAL_MEMBERS
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS

class TESBoundObject;

template <int A, int B>
class BSUntypedPointerHandle {};

template <class T, class H>
class BSPointerHandle {
public:
    BSPointerHandle(const BSPointerHandle& arOther) : uiHandle(arOther.uiHandle) {}
    unsigned int uiHandle;
};

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;

namespace InventoryInterface {
class Handle {
public:
    Handle(ObjectRefHandle ahItemOwner, TESBoundObject* apObject);
    Handle(const Handle& arOther) { InventoryInterface_Handle_ctor_BGSInventoryInterface(arOther); }
    ~Handle() { InventoryInterface_Handle_dtor(); }
    void InventoryInterface_Handle_ctor_BGSInventoryInterface(const Handle& arOther);
    void InventoryInterface_Handle_dtor();
    unsigned int uiID;
};
}

class BSTSmallArrayHeapAllocatorCore {
public:
    void Deallocate();
};

class BSTSmallArrayHeapAllocator : public BSTSmallArrayHeapAllocatorCore {
public:
    BSTSmallArrayHeapAllocator()
    {
        uiAllocSize = 0;
        uiUsingInternalBuffer = 1;
    }
    unsigned short* QInternalBuffer() { return Buffer.internal; }
    unsigned short* QHeapBuffer() { return uiUsingInternalBuffer ? 0 : Buffer.heap; }
    unsigned short* QBuffer() { return uiUsingInternalBuffer ? QInternalBuffer() : QHeapBuffer(); }
    unsigned int uiAllocSize : 31;
    unsigned int uiUsingInternalBuffer : 1;
    union {
        unsigned short internal[4];
        unsigned short* heap;
    } Buffer;
};

class StackIndexArray : public BSTSmallArrayHeapAllocator, public BSTArrayBase {
public:
    StackIndexArray() {}
    StackIndexArray(const StackIndexArray& arOther) { arOther.BSTArray_CopyTo_ushort_8(*this); }
    ~StackIndexArray()
    {
        if (QBuffer()) {
            Deallocate();
            size = 0;
        }
    }
    bool BSTArray_CopyTo_ushort_8(StackIndexArray& arDest) const;
    unsigned short& operator[](unsigned int auiIndex) { return QBuffer()[auiIndex]; }
};

class InventoryUserUIInterfaceEntry {
public:
    InventoryUserUIInterfaceEntry(ObjectRefHandle ahItemOwner, TESBoundObject* apObject, unsigned int auiStackID)
        : hInvHandle(ahItemOwner, apObject)
    {
        AddStackID(auiStackID);
    }
    void AddStackID(unsigned int auiStackID);

    InventoryInterface::Handle hInvHandle;
    StackIndexArray usStackIndexA;
};

namespace InventoryUserUIUtils {
class ItemSorter {
public:
    int operator()(const InventoryUserUIInterfaceEntry& arEntry1, const InventoryUserUIInterfaceEntry& arEntry2) const;
};
}

class BGSInventoryItem {
public:
    TESBoundObject* pObject;
    void* spStackData;
};

class InvInterfaceStateChangeEventSource {
public:
    void BSTEventSource_InvInterfaceStateChangeEvent_Notify(const InvInterfaceStateChangeEvent& arEvent);
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    ~BSTArray()
    {
        if (this->data) {
            DestructItems(static_cast<T*>(this->data), size);
            this->Deallocate();
            size = 0;
        }
    }
    static void DestructItems(T* apItems, unsigned int auiCount)
    {
        for (unsigned int i = 0; i < auiCount; ++i)
            apItems[i].~T();
    }
    T& operator[](unsigned int auiIndex) { return static_cast<T*>(this->data)[auiIndex]; }
    T* begin()
    {
        T* pitem = static_cast<T*>(this->data);
        if (!size)
            pitem = 0;
        return pitem;
    }
    T* end()
    {
        T* pitem;
        if (!size)
            pitem = 0;
        else
            pitem = static_cast<T*>(this->data) + size;
        return pitem;
    }
    void Insert(unsigned int auiIndex, const T& arValue)
    {
        if (InsertUninitialized(BSTArrayAllocatorFunctor<Allocator>(this), this->data, this->capacity, auiIndex, sizeof(T)))
            new (&static_cast<T*>(this->data)[auiIndex]) T(arValue);
    }
};

class InventoryUserUIInterface : public InvInterfaceStateChangeEventSource {
public:
    unsigned char eventSourceState[0x58];
    ObjectRefHandle hInventoryRef;
    BSTArray<InventoryUserUIInterfaceEntry> stackedEntries;
};

struct ProcessedStack {
    const void* pStack;
    StackIndexArray usStackIDs;
};

// Closure of the lambda run by BGSInventoryItem::ForEachStack.
struct lambda_1fa819fcc9eb9abcac755f1c13283ec0 {
    BSTArray<ProcessedStack, BSScrapArrayAllocator>* pprocessedStacksA;
    unsigned short* puistackID;
    void* pvalidationFunctor;
    const BGSInventoryItem* pitem;
};

void BGSInventoryItem_ForEachStack_lambda_1fa819fc(const BGSInventoryItem* apItem, const lambda_1fa819fcc9eb9abcac755f1c13283ec0& arFunctor);

// Closure of this lambda.
struct lambda_6e1e06659427c058fd2796349d0fbc26 {
    void* pvalidationFunctor;
    InventoryUserUIInterface* pinterface;
    const InventoryUserUIUtils::ItemSorter* psorter;
};

template <class T, class Compare>
__forceinline unsigned int SortedInsert(BSTArray<T>& arArray, const T& arValue, const Compare& arCompare)
{
    unsigned int index = ~0u;
    if (arArray.size == 0) {
        index = 0;
    } else {
        int low = 0;
        int high = static_cast<int>(arArray.size) - 1;
        while (low <= high && index == ~0u) {
            int middle = low + ((high - low) >> 1);
            int iresult = arCompare(arValue, arArray[static_cast<unsigned int>(middle)]);
            if (iresult > 0)
                low = middle + 1;
            else if (iresult < 0)
                high = middle - 1;
            else
                index = middle;
        }
        if (index == ~0u)
            index = low;
    }
    if (index != ~0u)
        arArray.Insert(index, arValue);
    return index;
}

// src: PC_PDB_2019 0x140a96230
int HUDQuickContainerDataModel_lambda_6e1e0665_operator_call(const lambda_6e1e06659427c058fd2796349d0fbc26* apThis, const BGSInventoryItem& arItem)
{
    BSTArray<ProcessedStack, BSScrapArrayAllocator> processedStacksA;
    unsigned short uistackID = 0;
    {
        lambda_1fa819fcc9eb9abcac755f1c13283ec0 functor = {
            &processedStacksA, &uistackID, apThis->pvalidationFunctor, &arItem
        };
        BGSInventoryItem_ForEachStack_lambda_1fa819fc(&arItem, functor);
    }

    for (ProcessedStack* pstack = processedStacksA.begin(), *pend = processedStacksA.end(); pstack != pend; ++pstack) {
        InventoryUserUIInterfaceEntry newEntry(apThis->pinterface->hInventoryRef, arItem.pObject, pstack->usStackIDs[0]);
        for (unsigned int i = 1; i < pstack->usStackIDs.size; ++i)
            newEntry.AddStackID(pstack->usStackIDs[i]);

        InvInterfaceStateChangeEvent newAddEvent(
            0, SortedInsert(apThis->pinterface->stackedEntries, newEntry, *apThis->psorter));
        apThis->pinterface->BSTEventSource_InvInterfaceStateChangeEvent_Notify(newAddEvent);
    }
    return BSContainer::Continue;
}
}   // namespace ns_HUDQuickContainerDataModel_lambda_6e1e0665_operator_call
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
