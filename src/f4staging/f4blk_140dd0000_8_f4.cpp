// src/f4staging/f4blk_140dd0000_8_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSExtraData.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <intrin.h>

// @f4 0x140dd8200
namespace f4m_140dd8200 {
struct ItemData_140dd8200 {
    uint8_t unk00[0x38];
    uint32_t flags;            // +0x38
};

struct Entry_140dd8200 {
    void* owner;               // +0x00
    uint64_t unk08;
    ItemData_140dd8200* data;  // +0x10
    uint8_t unk18[0x10];
};

struct HasFlag2_140dd8200 {
    uint32_t operator()(Entry_140dd8200& a_entry) const
    {
        *found = (a_entry.data->flags >> 2) & 1;
        return !*found;
    }

    bool* found;
};

template <class T>
class Iter_140dd8200 {
public:
    explicit Iter_140dd8200(T* a_ptr) : ptr(a_ptr) {}
    T& operator*() const { return *ptr; }
    Iter_140dd8200& operator++()
    {
        ++ptr;
        return *this;
    }
    bool operator!=(const Iter_140dd8200& a_other) const { return ptr != a_other.ptr; }

    T* ptr;
};

struct EntryArray_140dd8200 {
    Iter_140dd8200<Entry_140dd8200> begin()
    {
        Entry_140dd8200* first = 0;
        if (size) {
            first = data;
        }
        return Iter_140dd8200<Entry_140dd8200>(first);
    }
    Iter_140dd8200<Entry_140dd8200> end()
    {
        Entry_140dd8200* last;
        if (!size) {
            last = 0;
        } else {
            last = data + size;
        }
        return Iter_140dd8200<Entry_140dd8200>(last);
    }

    Entry_140dd8200* data;
    uint32_t capacity;
    uint32_t pad;
    uint32_t size;             // +0x10
};

class AIProcess {
public:
    BSSpinLock* FUN_140e7ace0();
    EntryArray_140dd8200* FUN_140e7ad00();
    uint32_t FUN_140dd8200(const HasFlag2_140dd8200& a_functor);
};

uint32_t AIProcess::FUN_140dd8200(const HasFlag2_140dd8200& a_functor)
{
    BSAutoLock<BSSpinLock> guard(FUN_140e7ace0());
    EntryArray_140dd8200* entries = FUN_140e7ad00();
    uint32_t result;
    if (entries) {
        result = 1;
        for (Entry_140dd8200& entry : *entries) {
            result = a_functor(entry);
            if (result != 1) {
                break;
            }
        }
    } else {
        result = 1;
    }
    return result;
}
}   // namespace f4m_140dd8200

// @f4 0x140dd82f0
namespace f4m_140dd82f0 {
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    class iterator {
    public:
        iterator(T* apEntry) : pEntry(apEntry) {}
        T& operator*() const { return *pEntry; }
        iterator& operator++() { ++pEntry; return *this; }
        bool operator!=(const iterator& arOther) const { return pEntry != arOther.pEntry; }
        T* pEntry;
    };
    iterator begin() { return iterator(this->size == 0 ? 0 : static_cast<T*>(this->data)); }
    iterator end() { return iterator(this->size == 0 ? 0 : static_cast<T*>(this->data) + this->size); }
};

namespace BSContainer {
enum ForEachResult {
    kStop = 0,
    kContinue = 1
};
}

class TESForm {
public:
    uint8_t auiData00[0x1A];
    uint8_t ucFormType;  // +0x1A
};

class EquippedWeaponData {
public:
    void ReleaseSounds(bool abReleaseAll);

    uint8_t auiData00[0x10];
    const void* pData10;  // +0x10
};

class EquippedItem {
public:
    TESForm* pObject;
    uint8_t auiData08[0x18];
    EquippedWeaponData* pData;  // +0x20
};

struct Unknown140dd82f0Lambda {
    BSContainer::ForEachResult operator()(const EquippedItem& arItem) const
    {
        arItem.pData->ReleaseSounds(**ppbReleaseAll);
        return BSContainer::kContinue;
    }

    bool** ppbReleaseAll;
};

class AIProcess {
public:
    BSSpinLock* FUN_140e7ace0() const;
    BSTArray<EquippedItem, BSTArrayHeapAllocator>* FUN_140e7ad00() const;

    template <class F>
    BSContainer::ForEachResult ForEachEquippedItem(unsigned char aeFormType, const F& arFunctor) const;
};

// src: PC_PDB_2019 0x140dd82f0
template <>
BSContainer::ForEachResult AIProcess::ForEachEquippedItem<Unknown140dd82f0Lambda>(unsigned char aeFormType, const Unknown140dd82f0Lambda& arFunctor) const
{
    BSContainer::ForEachResult eResult = BSContainer::kContinue;
    BSAutoLock<BSSpinLock> kAutoLock(FUN_140e7ace0());
    BSTArray<EquippedItem, BSTArrayHeapAllocator>* pArray = FUN_140e7ad00();
    if (pArray) {
        for (EquippedItem& rItem : *pArray) {
            if (rItem.pObject->ucFormType == aeFormType) {
                eResult = arFunctor(rItem);
                if (eResult != BSContainer::kContinue)
                    break;
            }
        }
    }
    return eResult;
}
}   // namespace f4m_140dd82f0

// @f4 0x140dd8ee0
namespace f4m_140dd8ee0 {
// FUN_140dd8ee0: finds the holder for a key (FUN_1403f74d0) and, when there is one, hands the value to its table
// (FUN_140dd1bb0) under the global spin lock in DAT_1458d0658. The shared BSSpinLock (scoped lock and unlock after
// CommonLibF4's BSAutoLock); the holder and its table are private stand-ins in own words.

void FUN_1400244d0(BSSpinLock* lock, const char* id);   // BSSpinLock::Lock

class AutoLock
{
public:
    AutoLock(BSSpinLock& lock) : lock(&lock)
    {
        FUN_1400244d0(this->lock, 0);
    }

    ~AutoLock()
    {
        if (lock)
        {
            uint32_t count = lock->lockCount;
            uint32_t remaining = count - 1;
            if (remaining == 0)
            {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, remaining, count);
            }
            else
            {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

private:
    BSSpinLock* lock;
};

extern BSSpinLock DAT_1458d0658;

struct HolderTable
{
    void FUN_140dd1bb0(void* const& value);

    uint8_t unknown000[0x8];
};

struct Holder
{
    uint8_t unknown000[0x18];
    HolderTable table;
};

Holder* FUN_1403f74d0(void* key);

void FUN_140dd8ee0(void* key, void* value)
{
    Holder* holder = FUN_1403f74d0(key);
    if (holder)
    {
        AutoLock guard(DAT_1458d0658);
        holder->table.FUN_140dd1bb0(value);
    }
}
}   // namespace f4m_140dd8ee0

// @f4 0x140dd8fb0
namespace f4m_140dd8fb0 {
class Actor;
template <int, int> class BSUntypedPointerHandle;
template <class, class> class BSPointerHandle;
class SyncQueueObj {
public:
    enum SYNC_STATUS;
    virtual ~SyncQueueObj();
    virtual SYNC_STATUS QueuedSync();
    volatile long uiRefCount;
};

class RefrInteraction : public SyncQueueObj {
public:
    virtual BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > GetTargetActorHandle() const;
    virtual unsigned int UnknownVirtual18() = 0; // Unknown slot name.
    virtual bool UnknownVirtual20() = 0; // Unknown slot name.
    virtual void InitHavok();
};

struct BSTSmartPointerIntrusiveRefCount;
template <class T, class Policy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer(const BSTSmartPointer& rhs) : pPtr(rhs.pPtr) {
        if (pPtr)
            _InterlockedIncrement(&pPtr->uiRefCount);
    }
    ~BSTSmartPointer() {
        T* object = pPtr;
        if (object && _InterlockedDecrement(&object->uiRefCount) == 0)
            delete object;
    }
    T* operator->() const { return pPtr; }
    T* pPtr;
};

template <class T>
class BSTArrayIterator
{
public:
    BSTArrayIterator() : pItem(0) {}
    BSTArrayIterator(T* apItem) : pItem(apItem) {}
    BSTArrayIterator(const BSTArrayIterator& arOther) : pItem(arOther.pItem) {}
    BSTArrayIterator& operator=(const BSTArrayIterator& rhs) {
        if (this != &rhs)
            pItem = rhs.pItem;
        return *this;
    }
    T& operator*() const { return *pItem; }
    BSTArrayIterator& operator++() { ++pItem; return *this; }
    bool operator!=(const BSTArrayIterator& arOther) const { return pItem != arOther.pItem; }

    T* pItem;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    typedef BSTArrayIterator<T> iterator;
    iterator begin() { return iterator(!size ? 0 : static_cast<T*>(data)); }
    iterator end() { return iterator(!size ? 0 : static_cast<T*>(data) + size); }
};

typedef BSTSmartPointer<RefrInteraction> InteractionPtr;
class ExtraInteraction : public BSExtraData {
public:
    BSTArray<InteractionPtr, BSTArrayHeapAllocator> interactions; // inferred name
};

extern BSSpinLock DAT_1458d0658;
class TESObjectREFR {
public:
    ExtraInteraction* GetInteractionExtra() const;
    template <class F> void ForEachInteraction(F aFunc) const;
};

struct lambda_9a100de12d917d21c83ff5137323f668 {
    void operator()(InteractionPtr interaction) const { interaction->InitHavok(); }
};

// src: PC_PDB_2019 0x140dd8fb0
template <class F>
void TESObjectREFR::ForEachInteraction(F aFunc) const {
    ExtraInteraction* extra = GetInteractionExtra();
    if (extra) {
        BSAutoLock<BSSpinLock> guard(DAT_1458d0658);
        BSTArrayIterator<InteractionPtr> it;
        it = extra->interactions.begin();
        const BSTArrayIterator<InteractionPtr> end = extra->interactions.end();
        for (; it != end; ++it) {
            aFunc(*it);
        }
    }
}

template void TESObjectREFR::ForEachInteraction(lambda_9a100de12d917d21c83ff5137323f668) const;
}   // namespace f4m_140dd8fb0
