// Functions of shared/misc/BGSInventoryList in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSimpleList.h"
#include "BSSpinLock.h"
#include "TESForm.h"
#include <intrin.h>
#include "BSReadWriteLock.h"
#include "shared/BSAutoLockReadLockPolicy.h"
#include "BSTEventSource.h"
#include "types/BGSInventoryItem.h"

// @f4 0x1401abb40  shared/misc/BGSInventoryList.cpp:105
namespace ns_BGSInventoryList_GetCount {


// src: PC_PDB_2019 (class TESBoundObject, 104 bytes, base TESObject)
class TESBoundObject;


// The engine's dynamic array: the allocator's block first, then the shared element count.
// src: PC_PDB_2019 (class BSTArray<T, Allocator>, base BSTArrayHeapAllocator at 0, BSTArrayBase at 0x10)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    T* begin() const { return static_cast<T*>(this->data); }
    T& operator[](uint32_t index) const { return begin()[index]; }
};

// src: PC_PDB_2019 (struct BGSInventoryListEvent, nested Event)
struct BGSInventoryListEvent {
    struct Event {
        enum EventID id;
    };

    enum EventID { kAdd, kRemove, kMove, kEquip, kUnk };
};


// src: PC_PDB_2019 (BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >, 4 bytes)
template <class T, class Base>
class BSPointerHandle {
public:
    uint32_t id;
};

// src: PC_PDB_2019 (class BGSInventoryList, 128 bytes, base BSTEventSource<BGSInventoryListEvent::Event>)
class BGSInventoryList : public BSTEventSource<BGSInventoryListEvent::Event> {
public:
    // src: PC_PDB_2019 0x1401abb40
    unsigned int GetCount(const TESBoundObject* apObject) const;

    unsigned int FindItemIndex(const TESBoundObject* apObject) const;  // 0x1401abc40

    BSTArray<BGSInventoryItem, BSTArrayHeapAllocator> DataA;
    float fCachedWeight;
    BSPointerHandle<class TESObjectREFR, class BSUntypedPointerHandle> hOwner;
    mutable BSReadWriteLock RWLock;
};

// The total stack count of one object in the inventory, read under the lock's reader side.
// src: PC_PDB_2019 0x1401abb40
unsigned int BGSInventoryList::GetCount(const TESBoundObject* apObject) const
{
    BSAutoLock<BSReadWriteLock, BSAutoLockReadLockPolicy> readLock(RWLock);
    const uint32_t index = FindItemIndex(apObject);
    if (index < DataA.size) {
        return DataA[index].SumStackCounts();
    }
    return 0;
}
}   // namespace ns_BGSInventoryList_GetCount
