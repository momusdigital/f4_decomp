// src/f4staging/f4blk_140220000_7_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSExtraData.h"
#include "BSTArray.h"
#include <intrin.h>
#include "BSSpinLock.h"

// @f4 0x1402276a0
namespace f4m_1402276a0 {
// FUN_1402276a0: under the owner's read lock, finds the owner's item of kind 0xD0; then hands each of its entries to
// FUN_1402008c0 with the visitor, as the handle of the entry's form (the null handle when the form id is not loaded)
// and the entry's value, as long as the visitor answers 1. The owner, the item and its entries are private stand-ins
// in own words; the handle after CommonLibF4 BSPointerHandle (a 32-bit value class).

struct BSReadWriteLock
{
    uint8_t unknown000[0x8];
};

void FUN_141b10930(BSReadWriteLock* lock);   // takes the lock for reading
void FUN_141b10bf0(BSReadWriteLock* lock);   // gives the read lock back

class ReadLock
{
public:
    explicit ReadLock(BSReadWriteLock* lock) : lock(lock) { FUN_141b10930(this->lock); }
    ~ReadLock()
    {
        if (lock)
            FUN_141b10bf0(lock);
    }

private:
    BSReadWriteLock* lock;
};

class Handle
{
public:
    Handle() {}
    Handle(const Handle& other) : handle(other.handle) {}

    uint32_t handle;
};

class TESForm;
class Visitor;
struct ItemList
{
    uint8_t unknown000[0x18];
};

struct FormEntry
{
    uint32_t formID;
    uint32_t value;
};

struct FormEntryArray
{
    bool empty() const { return base.size == 0; }
    FormEntry* begin() { return empty() ? 0 : static_cast<FormEntry*>(allocator.data); }
    FormEntry* end() { return empty() ? 0 : static_cast<FormEntry*>(allocator.data) + base.size; }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct Item
{
    uint8_t unknown000[0x18];
    FormEntryArray entries;
};

struct Owner
{
    uint8_t unknown000[0x8];
    ItemList items;
    BSReadWriteLock lock;
};

extern Handle DAT_1438cce04;   // the null handle
Item* FUN_140080680(ItemList* items, uint8_t kind);
TESForm* FUN_140152c90(uint32_t formID);               // the form with an id
Handle* FUN_140411410(TESForm* form, Handle* handle);  // the form's handle
uint32_t FUN_1402008c0(Visitor* visitor, Handle* handle, uint32_t value);

void FUN_1402276a0(Owner* owner, Visitor* visitor)
{
    Item* item;
    {
        ReadLock guard(&owner->lock);
        item = FUN_140080680(&owner->items, 0xD0);
    }
    if (item)
    {
        for (FormEntry& entry : item->entries)
        {
            TESForm* form = FUN_140152c90(entry.formID);
            Handle temporary;
            Handle handle = form ? Handle(*FUN_140411410(form, &temporary)) : Handle(DAT_1438cce04);
            if (FUN_1402008c0(visitor, &handle, entry.value) != 1)
                break;
        }
    }
}
}   // namespace f4m_1402276a0

// @f4 0x140227770
namespace f4m_140227770 {
class HandleManager;

// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t m_handle;
};

// src: PC_PDB_2019 (BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    BSPointerHandle(const Handle& arHandle) : m_handle(arHandle) {}

    Handle m_handle;
};

class TESObjectREFR;

// src: reasoned name (the handle that stands for no reference, kept by the game as a data object of its own)
extern BSPointerHandle<TESObjectREFR> DAT_1438cce04;

// src: PC_PDB_2019 (BSReadWriteLock; 8 bytes)
// src: modding-community layout (the writing thread, then the lock count)
class BSReadWriteLock
{
public:
    void LockForRead();   // src: PC_PDB_2019 0x141b10930
    void UnlockRead();    // src: PC_PDB_2019 0x141b10bf0

    uint32_t uiWriterThread;    // 00
    uint32_t uiLock;            // 04
};

// src: reasoned name (holds a read lock on a BSReadWriteLock for its scope)
class BSAutoReadLock
{
public:
    explicit BSAutoReadLock(BSReadWriteLock* apLock) : pLock(apLock) { pLock->LockForRead(); }
    ~BSAutoReadLock()
    {
        if (pLock)
            pLock->UnlockRead();
    }

    BSReadWriteLock* pLock;     // 00
};

// src: PC_PDB_2019 (BaseExtraList)
// src: modding-community layout (head of the list, tail link, presence flags)
class BaseExtraList
{
public:
    BSExtraData* GetExtraData(uint8_t aeType) const;    // src: PC_PDB_2019 0x140080680

    BSExtraData* pHead;         // 00
    BSExtraData** ppTail;       // 08
    uint8_t* pFlags;            // 10
};

// src: PC_PDB_2019 (BSTArrayIterator<T>: the element pointer)
template <class T>
class BSTArrayIterator
{
public:
    BSTArrayIterator(T* apCurrent) : pCurrent(apCurrent) {}

    T& operator*() const { return *pCurrent; }
    BSTArrayIterator& operator++()
    {
        ++pCurrent;
        return *this;
    }
    bool operator!=(const BSTArrayIterator& arOther) const { return pCurrent != arOther.pCurrent; }

    T* pCurrent;
};

// src: PC_PDB_2019 (BSTArray<T,BSTArrayHeapAllocator>: the allocator at 0, BSTArrayBase with the count at 10)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    typedef BSTArrayIterator<T> iterator;

    // src: reasoned name (the first element, or no element when the array is empty)
    iterator ElementsBegin()
    {
        T* pFirst = 0;
        if (size)
            pFirst = static_cast<T*>(data);
        return iterator(pFirst);
    }

    // src: reasoned name (one past the last element, or no element when the array is empty)
    iterator ElementsEnd() { return iterator(!size ? 0 : static_cast<T*>(data) + size); }
};

// src: reasoned name (one power link of a reference: the form id of the linked reference, then the link index)
struct PowerLinkEntry
{
    uint32_t uiFormID;          // 00
    uint32_t uiIndex;           // 04
};

// src: PC_PDB_2019 (ExtraPowerLinks; extra data type 0xd0)
// src: reasoned name (the member: the links of the reference)
class ExtraPowerLinks : public BSExtraData
{
public:
    BSTArray<PowerLinkEntry> kLinks;    // 18
};

// src: PC_PDB_2019 (ExtraDataList)
// src: modding-community layout (reference count at 00, the list at 08, its lock at 20)
class ExtraDataList
{
public:
    // src: PC_PDB_2019 0x14008e630
    void RemovePowerLink(TESObjectREFR& arRef);

    template <class F>
    void ForEachPowerLink(const F& arFunc);

    // src: reasoned name (finds extra data of one type while holding the list's read lock)
    BSExtraData* GetExtraDataLocked(uint8_t aeType)
    {
        BSAutoReadLock lock(&kExtraRWLock);
        return kExtraData.GetExtraData(aeType);
    }

    uint32_t uiRefCount;            // 00
    BaseExtraList kExtraData;       // 08
    BSReadWriteLock kExtraRWLock;   // 20
};

// src: RTTI (BSHandleRefObject; its NiRefObject base, which owns the virtual functions and the count, is folded in)
// src: modding-community layout (DeleteThis in virtual slot 1, the count at 08)
class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    // src: reasoned name (drops one reference; the low 10 bits of the count hold the references)
    void DecRefCount()
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3ff) == 0)
            DeleteThis();
    }

    long m_uiRefCount;          // 08
};

// src: PC_PDB_2019 (TESForm; 0x20 bytes)
// src: modding-community layout (the members; AddChange in virtual slot 0d)
class TESForm
{
public:
    virtual ~TESForm();
    virtual void Unk01(); virtual void Unk02(); virtual void Unk03(); virtual void Unk04(); virtual void Unk05();
    virtual void Unk06(); virtual void Unk07(); virtual void Unk08(); virtual void Unk09(); virtual void Unk0A();
    virtual void Unk0B(); virtual void Unk0C();
    virtual void AddChange(uint32_t auiChangeFlags);   // 0d

    // src: PC_PDB_2019 0x140152c90
    static TESForm* GetFormByNumericID(uint32_t auiFormID);

    void* sourceFiles;          // 08
    uint32_t formFlags;         // 10
    uint32_t formID;            // 14
    uint16_t inGameFormFlags;   // 18
    uint8_t formType;           // 1a
};

// src: RTTI (TESObjectREFR: TESForm at 0, BSHandleRefObject at 20)
// src: PC_PDB_2019 (the extra data list at 100)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    // src: PC_PDB_2019 0x140411410
    BSPointerHandle<TESObjectREFR> GetHandle();

    // src: RTTI (further base sub-objects, each one virtual table pointer)
    void* activeGraphIfInactiveEventSink;   // 30
    void* animationGraphEventSink;          // 38
    void* inventoryListEventSink;           // 40
    void* animationGraphManagerHolder;      // 48
    void* keywordFormBase;                  // 50
    void* actorValueOwner;                  // 58
    // src: RTTI (BSTEventSource<ActorValueEvents::ActorValueChangedEvent> base sub-object, 60 to b8)
    uint64_t unk60;                         // 60
    uint64_t unk68;                         // 68
    uint64_t unk70;                         // 70
    uint64_t unk78;                         // 78
    uint64_t unk80;                         // 80
    uint64_t unk88;                         // 88
    uint64_t unk90;                         // 90
    uint64_t unk98;                         // 98
    uint64_t unka0;                         // a0
    uint64_t unka8;                         // a8
    uint64_t unkb0;                         // b0
    // src: PC_PDB_2019 (TESObjectREFR tail: parent cell, rotation, position, base object, loaded data,
    // inventory, extra data)
    void* parentCell;                       // b8
    uint64_t unkc0;                         // c0
    uint64_t unkc8;                         // c8
    uint64_t unkd0;                         // d0
    uint64_t unkd8;                         // d8
    TESForm* data_objectReference;          // e0
    uint64_t unke8;                         // e8
    void* pLoadedData;                      // f0
    void* pInventoryList;                   // f8
    ExtraDataList* spExtraList;             // 100
};

// src: PC_PDB_2019 (NiPointer<TESObjectREFR>)
// Holds the pointer only: the reference it stands for is dropped by BSScopedHandleRef below.
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

// src: PC_PDB_2019 (BSPointerHandleManagerInterface<TESObjectREFR,HandleManager>)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // src: PC_PDB_2019 0x14000ab60
    static bool GetSmartPointer(BSPointerHandle<T>& handle, NiPointer<T>& pointer);
};

// src: reasoned name (takes over the reference a handle lookup added and drops it when it goes out of scope)
template <class T>
class BSScopedHandleRef : public NiPointer<T>
{
public:
    explicit BSScopedHandleRef(const NiPointer<T>& arPointer) : NiPointer<T>(arPointer) {}
    ~BSScopedHandleRef() { this->m_pObject->DecRefCount(); }

private:
    BSScopedHandleRef(const BSScopedHandleRef&);
    BSScopedHandleRef& operator=(const BSScopedHandleRef&);
};

// src: reasoned name (looks a reference up by its handle; the pointer comes back holding one reference)
inline NiPointer<TESObjectREFR> LookupRefByHandle(BSPointerHandle<TESObjectREFR> handle)
{
    NiPointer<TESObjectREFR> spref;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(handle, spref);
    return spref;
}

// src: PC_PDB_2019 (<lambda_29e03b8854a5590ee1e24692737b2f74>, the lambda of Workshop.cpp handed to ForEachPowerLink)
// src: reasoned name (the member: the reference whose links are being removed)
namespace
{
struct lambda_29e03b8854a5590ee1e24692737b2f74
{
    TESObjectREFR* pRef;    // 00

    // Removes the reference from the power links of the linked reference.
    void operator()(TESObjectREFR& arLinked) const
    {
        arLinked.spExtraList->RemovePowerLink(*pRef);
        arLinked.AddChange(0x200);
    }
};
}

// src: PC_PDB_2019 0x140227770
// Hands the reference behind every power link of the list to the function; the list's read lock is held only
// for the search, and a link whose reference no longer exists is skipped.
template <>
void ExtraDataList::ForEachPowerLink<lambda_29e03b8854a5590ee1e24692737b2f74>(
    const lambda_29e03b8854a5590ee1e24692737b2f74& arFunc)
{
    ExtraPowerLinks* pLinks = static_cast<ExtraPowerLinks*>(GetExtraDataLocked(0xd0));
    if (pLinks)
    {
        BSTArray<PowerLinkEntry>::iterator it = pLinks->kLinks.ElementsBegin();
        BSTArray<PowerLinkEntry>::iterator itEnd = pLinks->kLinks.ElementsEnd();
        for (; it != itEnd; ++it)
        {
            // Q14: the link is reached through a const reference to the iterator; dereferencing the iterator
            // directly keeps it in a register, where the game keeps it on the stack and reloads it after the release.
            const BSTArray<PowerLinkEntry>::iterator& itCurrent = it;

            // Find the linked reference by its form id and take its handle, or the empty handle.
            TESObjectREFR* pLinked = static_cast<TESObjectREFR*>(TESForm::GetFormByNumericID((*itCurrent).uiFormID));
            // Q14: the choice is made between the untyped handles inside the two handles and turned back into a
            // handle; choosing between the handles themselves writes the looked-up handle straight into the chosen
            // one and drops a copy the game makes.
            NiPointer<TESObjectREFR> splinked =
                LookupRefByHandle(pLinked ? pLinked->GetHandle().m_handle : DAT_1438cce04.m_handle);

            // Hand the reference to the function while holding it.
            // Q14: the looked-up pointer is tested first and copied into the owning holder inside the test; one
            // holder taking the lookup's result tests the pointer again before the release.
            if (splinked)
            {
                BSScopedHandleRef<TESObjectREFR> spref(splinked);
                arFunc(*spref);
            }
        }
    }
}
}   // namespace f4m_140227770

// @f4 0x1402278c0
namespace f4m_1402278c0 {
// FUN_1402278c0: under the owner's read lock, finds the owner's item of kind 0xD0; then hands each of its entries to
// FUN_1402027b0 with the visitor, as the handle of the entry's form (the null handle when the form id is not loaded)
// and the entry's value, as long as the visitor answers 1. The owner, the item and its entries are private stand-ins
// in own words; the handle after CommonLibF4 BSPointerHandle (a 32-bit value class).

struct BSReadWriteLock
{
    uint8_t unknown000[0x8];
};

void FUN_141b10930(BSReadWriteLock* lock);   // takes the lock for reading
void FUN_141b10bf0(BSReadWriteLock* lock);   // gives the read lock back

class ReadLock
{
public:
    explicit ReadLock(BSReadWriteLock* lock) : lock(lock) { FUN_141b10930(this->lock); }
    ~ReadLock()
    {
        if (lock)
            FUN_141b10bf0(lock);
    }

private:
    BSReadWriteLock* lock;
};

class Handle
{
public:
    Handle() {}
    Handle(const Handle& other) : handle(other.handle) {}

    uint32_t handle;
};

class TESForm;
class Visitor;
struct ItemList
{
    uint8_t unknown000[0x18];
};

struct FormEntry
{
    uint32_t formID;
    uint32_t value;
};

struct FormEntryArray
{
    bool empty() const { return base.size == 0; }
    FormEntry* begin() { return empty() ? 0 : static_cast<FormEntry*>(allocator.data); }
    FormEntry* end() { return empty() ? 0 : static_cast<FormEntry*>(allocator.data) + base.size; }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct Item
{
    uint8_t unknown000[0x18];
    FormEntryArray entries;
};

struct Owner
{
    uint8_t unknown000[0x8];
    ItemList items;
    BSReadWriteLock lock;
};

extern Handle DAT_1438cce04;   // the null handle
Item* FUN_140080680(ItemList* items, uint8_t kind);
TESForm* FUN_140152c90(uint32_t formID);               // the form with an id
Handle* FUN_140411410(TESForm* form, Handle* handle);  // the form's handle
uint32_t FUN_1402027b0(Visitor* visitor, Handle* handle, uint32_t value);

void FUN_1402278c0(Owner* owner, Visitor* visitor)
{
    Item* item;
    {
        ReadLock guard(&owner->lock);
        item = FUN_140080680(&owner->items, 0xD0);
    }
    if (item)
    {
        for (FormEntry& entry : item->entries)
        {
            TESForm* form = FUN_140152c90(entry.formID);
            Handle temporary;
            Handle handle = form ? Handle(*FUN_140411410(form, &temporary)) : Handle(DAT_1438cce04);
            if (FUN_1402027b0(visitor, &handle, entry.value) != 1)
                break;
        }
    }
}
}   // namespace f4m_1402278c0

// @f4 0x140227a60
namespace f4m_140227a60 {
template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle() {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& aRhs) : uiHandle(aRhs.uiHandle) {}

    uint32_t uiHandle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {
public:
    BSPointerHandle() {}
    BSPointerHandle(const Handle& aRhs) : Handle(aRhs) {}
};

// The empty handle (placeholder name: not in the symbols).
extern const BSUntypedPointerHandle<21, 5> DAT_1438cce04;

class TESObjectREFR;
class TESForm {
public:
    static TESForm* GetFormByNumericID(uint32_t auiFormID);
};

class TESObjectREFR : public TESForm {
public:
    BSPointerHandle<TESObjectREFR> GetHandle();
};

class BSReadWriteLock {
public:
    void LockForRead();
    void UnlockRead();
};

template <class T>
struct BSAutoLockReadLockPolicy {
    static void Lock(T& lock) { lock.LockForRead(); }
    static void Unlock(T& lock) { lock.UnlockRead(); }
};

typedef BSAutoLock<BSReadWriteLock, BSAutoLockReadLockPolicy> ReadGuard;

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    class iterator {
    public:
        iterator(BSTArray* array, uint32_t index) : ptr(array->size == 0 ? 0 : static_cast<T*>(array->data) + index) {}
        bool operator!=(const iterator& other) const { return ptr != other.ptr; }
        T& operator*() const { return *ptr; }
        iterator& operator++()
        {
            ++ptr;
            return *this;
        }
        T* ptr;
    };

    iterator begin() { return iterator(this, 0); }
    iterator end() { return iterator(this, size); }
};

class ExtraPowerLinks : public BSExtraData {
public:
    // Field names reasoned from the traversal: a form id and a value.
    struct Element {
        uint32_t uiFormID;
        uint32_t uiValue;
    };

    BSTArray<Element, BSTArrayHeapAllocator> PowerLinksA;
};

class BaseExtraList {
public:
    BSExtraData* GetExtraData(unsigned char type) const;
    BSExtraData* pHead;
    BSExtraData** ppTail;
    unsigned char* pPresenceBits;
};

class BSIntrusiveRefCounted {
public:
    unsigned int uiRefCount;
};

// Capture names inferred from their use: fills the first two free slots.
struct lambda_f072903c9f43c7a96682e3ea14407c08 {
    BSPointerHandle<TESObjectREFR>& rhFirst;
    uint32_t& ruiFirst;
    BSPointerHandle<TESObjectREFR>& rhSecond;
    uint32_t& ruiSecond;

    void operator()(const BSPointerHandle<TESObjectREFR>& ahHandle, uint32_t auiValue) const
    {
        if (rhFirst.uiHandle == DAT_1438cce04.uiHandle) {
            rhFirst = ahHandle;
            ruiFirst = auiValue;
        } else if (rhSecond.uiHandle == DAT_1438cce04.uiHandle) {
            rhSecond = ahHandle;
            ruiSecond = auiValue;
        }
    }
};

class ExtraDataList : public BSIntrusiveRefCounted {
public:
    template <class F>
    void ForEachPowerLink(F& arFunc);

    BaseExtraList ExtraData;
    BSReadWriteLock ExtraRWLock;
};

// src: PC_PDB_2019 0x140227a60
template <class F>
void ExtraDataList::ForEachPowerLink(F& arFunc)
{
    ExtraPowerLinks* pLinks;
    {
        ReadGuard kGuard(ExtraRWLock);
        pLinks = static_cast<ExtraPowerLinks*>(ExtraData.GetExtraData(0xD0));
    }
    if (pLinks) {
        for (BSTArray<ExtraPowerLinks::Element, BSTArrayHeapAllocator>::iterator kIt = pLinks->PowerLinksA.begin(), kEnd = pLinks->PowerLinksA.end(); kIt != kEnd; ++kIt) {
            ExtraPowerLinks::Element* pLink = &*kIt;
            TESForm* pForm = TESForm::GetFormByNumericID(pLink->uiFormID);
            BSPointerHandle<TESObjectREFR> hRef = pForm ? static_cast<TESObjectREFR*>(pForm)->GetHandle() : DAT_1438cce04;
            arFunc(hRef, pLink->uiValue);
        }
    }
}

template void ExtraDataList::ForEachPowerLink(lambda_f072903c9f43c7a96682e3ea14407c08&);
}   // namespace f4m_140227a60

// @f4 0x140227ca0
namespace f4m_140227ca0 {
void FUN_1400244d0(BSSpinLock* lock, int spinCount);
int FUN_140212e10(void* context, void* item);

struct ItemArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct LockedContainer {
    char field_00[0x70];
    ItemArray items;
    char field_88[0x38];
    BSSpinLock lock;
};

struct SpinLockGuard {
    BSSpinLock* lock;

    SpinLockGuard(BSSpinLock* target) : lock(target)
    {
        FUN_1400244d0(lock, 0);
    }
    ~SpinLockGuard()
    {
        if (lock) {
            lock->Unlock();
        }
    }
};

// Calls a function on each element, last to first, while it keeps returning one.
int FUN_140227ca0(LockedContainer* container, void* context)
{
    SpinLockGuard guard(&container->lock);
    int result = 1;
    for (int64_t index = static_cast<int>(container->items.base.size) - 1; index >= 0 && result == 1; --index) {
        void* item = static_cast<void**>(container->items.allocator.data)[index];
        result = FUN_140212e10(context, item);
    }
    return result;
}
}   // namespace f4m_140227ca0

// @f4 0x140227d40
namespace f4m_140227d40 {
void FUN_1400244d0(BSSpinLock* lock, int spinCount);
int FUN_140217720(void* context, void* item);

struct ItemArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct LockedContainer {
    char field_00[0x70];
    ItemArray items;
    char field_88[0x38];
    BSSpinLock lock;
};

struct SpinLockGuard {
    BSSpinLock* lock;

    SpinLockGuard(BSSpinLock* target) : lock(target)
    {
        FUN_1400244d0(lock, 0);
    }
    ~SpinLockGuard()
    {
        if (lock) {
            lock->Unlock();
        }
    }
};

// Calls a function on each element, last to first, while it keeps returning one.
int FUN_140227d40(LockedContainer* container, void* context)
{
    SpinLockGuard guard(&container->lock);
    int result = 1;
    for (int64_t index = static_cast<int>(container->items.base.size) - 1; index >= 0 && result == 1; --index) {
        void* item = static_cast<void**>(container->items.allocator.data)[index];
        result = FUN_140217720(context, item);
    }
    return result;
}
}   // namespace f4m_140227d40
