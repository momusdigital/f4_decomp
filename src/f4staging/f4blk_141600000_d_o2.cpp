// src/f4staging/f4blk_141600000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSFixedString.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <new>
#include <stdlib.h>
#include <stdint.h>

// @f4 0x14160d070
namespace f4m_14160d070 {
struct TableEntry {
    uint64_t key;
    uint64_t value;
    TableEntry* next;
};

struct HashTable {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t unk08;
    TableEntry* sentinel;

    TableEntry* FUN_14160d070(TableEntry* table, uint32_t hash, const uint64_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::FUN_14160d070(TableEntry* table, uint32_t hash, const uint64_t& key) const {
    TableEntry* res = 0;
    if (table) {
        TableEntry* entry = &table[hash & (capacity - 1)];
        if (entry && entry->next) {
            uint64_t k = key;
            do {
                if (entry->key == k) {
                    res = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
    }
    return res;
}
}   // namespace f4m_14160d070

// @f4 0x14160d0d0
namespace f4m_14160d0d0 {
// FUN_14160d0d0: looks a 64-bit key up in a scatter table that keeps its entries in a fixed block inside the table;
// when it is there, copies its value out. Returns whether it was found.

typedef unsigned int uint32_t;
typedef unsigned long long uint64_t;

void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t seed);  // the engine's hash of a 64-bit key

inline uint32_t HashKey(const uint64_t& key)
{
    uint32_t hash;
    FUN_141b10830(&hash, key, 0);
    return hash;
}

// A BSTScatterTable with a fixed in-place allocator of 8 entries (field names after CommonLibF4); a private stand-in
// until include/ has the type.
class ScatterTable
{
public:
    struct Entry
    {
        uint64_t key;
        uint64_t value;
        Entry* next;
    };

    bool FUN_14160d0d0(const uint64_t& key, uint64_t& value) const;

    unsigned char unknown000[4];
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeIndex;
    Entry* sentinel;  // ends every chain
    unsigned char unknown018[0xc0];
    Entry* entries;
};

bool ScatterTable::FUN_14160d0d0(const uint64_t& key, uint64_t& value) const
{
    uint32_t hash = HashKey(key);
    Entry* result = 0;
    if (entries)
    {
        Entry* entry = &entries[hash & (capacity - 1)];
        if (entry && entry->next)
        {
            do
            {
                if (entry->key == key)
                {
                    result = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
    }

    bool found = result != 0;
    if (found)
        value = result->value;
    return found;
}
}   // namespace f4m_14160d0d0

// @f4 0x14160d170
namespace f4m_14160d170 {
extern "C" void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t seed);

struct Entry_14160d170 { uint64_t key; void* value; Entry_14160d170* next; };

struct Table_14160d170 {
    uint8_t pad0[0x4];
    uint32_t capacity;
    uint8_t pad8[0x8];
    Entry_14160d170* sentinel;
    uint8_t pad18[0xc0];
    Entry_14160d170* entries;

    __forceinline Entry_14160d170* find(const uint64_t& key)
    {
        uint32_t hash;
        FUN_141b10830(&hash, key, 0);
        Entry_14160d170* result = 0;
        if (entries) {
            Entry_14160d170* e = &entries[hash & (capacity - 1)];
            if (e && e->next) {
                do {
                    if (e->key == key) { result = e; break; }
                    e = e->next;
                } while (e && e != sentinel);
            }
        }
        return result;
    }
};

struct Owner_14160d170 {
    uint8_t pad0[0x8];
    Table_14160d170 table;
};

// src: reasoned name (hash-table find returning the mapped value, or 0)
void* ScatterTableFindValue_14160d170(Owner_14160d170* table, const uint64_t& key)
{
    void* value = 0;
    Entry_14160d170* e = table->table.find(key);
    if (e)
        value = e->value;
    return value;
}
}   // namespace f4m_14160d170

// @f4 0x14160d230
namespace f4m_14160d230 {
// The scrap-heap block of an array.  src: RTTI (class key); layout: modding community
class BSScrapArrayAllocator {
public:
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
};

// An array: the allocator, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;

    void FUN_14160d230(uint32_t count);
};

void FUN_141b10d50(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t count, uint32_t itemSize);

// Reserves room for the count, growing through the allocator.
void Array::FUN_14160d230(uint32_t count)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
    FUN_141b10d50(&base, functor, count, 16);
}
}   // namespace f4m_14160d230

// @f4 0x14160d270
namespace f4m_14160d270 {
// The scrap-heap block of an array.  src: RTTI (class key); layout: modding community
class BSScrapArrayAllocator {
public:
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
};

// An array: the allocator, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;

    void FUN_14160d270(uint32_t count);
};

void FUN_141b10d50(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t count, uint32_t itemSize);

// Reserves room for the count, growing through the allocator.
void Array::FUN_14160d270(uint32_t count)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
    FUN_141b10d50(&base, functor, count, 64);
}
}   // namespace f4m_14160d270

// @f4 0x14160d2b0
namespace f4m_14160d2b0 {
// The scrap allocator at the head of the owning container.  src: RTTI (vtable of
// BSTArrayAllocatorFunctor<BSScrapArrayAllocator>).
class BSScrapArrayAllocator {
public:
    void* data;
    uint32_t capacity;
};

// A scrap-backed array: allocator, lock, then the array's element count at +0x18.
// src: reasoned name.
class ScrapArrayContainer {
public:
    BSScrapArrayAllocator allocator;
    BSSpinLock lock;
    BSTArrayBase array;

    bool FUN_14160d2b0(uint32_t minCapacity, uint32_t count);
};

extern "C" bool FUN_141b10d50(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t itemSize);
extern "C" void FUN_14160cdf0(ScrapArrayContainer* owner, uint32_t start, uint32_t count);

// Reserves at least the larger of the two sizes and constructs `count` elements.
bool ScrapArrayContainer::FUN_14160d2b0(uint32_t minCapacity, uint32_t count)
{
    uint32_t capacity = minCapacity > count ? minCapacity : count;
    array.size = 0;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
    bool ok = FUN_141b10d50(&array, functor, capacity, 0x40);
    if (ok && count != 0) {
        FUN_14160cdf0(this, 0, count);
        array.size = count;
    }
    return ok;
}
}   // namespace f4m_14160d2b0

// @f4 0x14160d350
namespace f4m_14160d350 {
struct BSTSmartPointerBSAnimationGraphChannelBSTSmartPointerIntrusiveRefCount;  // BSTSmartPointer<BSAnimationGraphChannel,BSTSmartPointerIntrusiveRefCount>

// BSTArray<BSTSmartPointer<BSAnimationGraphChannel,BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>
struct BSTSmartPointerBSAnimationGraphChannelBSTSmartPointerIntrusiveRefCountArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTSmartPointerBSAnimationGraphChannelBSTSmartPointerIntrusiveRefCountArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, 8  /* sizeof(BSTSmartPointer<BSAnimationGraphChannel,BSTSmartPointerIntrusiveRefCount>) */);
}
}   // namespace f4m_14160d350

// @f4 0x14160d380
namespace f4m_14160d380 {
struct BSAnimationGraphManager_DependentManagerSmartPtr;  // BSAnimationGraphManager::DependentManagerSmartPtr

// BSTArray<BSAnimationGraphManager::DependentManagerSmartPtr, BSTArrayHeapAllocator>
struct BSAnimationGraphManager_DependentManagerSmartPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSAnimationGraphManager_DependentManagerSmartPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, 8  /* sizeof(BSAnimationGraphManager::DependentManagerSmartPtr) */);
}
}   // namespace f4m_14160d380

// @f4 0x14160d3b0
namespace f4m_14160d3b0 {
// Does nothing (an empty override or callback).
void FUN_14160d3b0()
{
}
}   // namespace f4m_14160d3b0

// @f4 0x14160d3c0
namespace f4m_14160d3c0 {
void FUN_1400244d0(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown14160d3c0Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

template <class T>
inline T Min(T a, T b) { return a < b ? a : b; }

// A position in a BSTArray.
template <class T>
class BSTArrayIterator {
public:
    explicit BSTArrayIterator(T* item) : item(item) {}
    T*& Get() { return item; }
    T& operator*() const { return *item; }
    BSTArrayIterator& operator++()
    {
        ++Get();
        return *this;
    }
    bool operator!=(const BSTArrayIterator& other) const { return item != other.item; }

    T* item;
};

// A BSTArray of pointers on the heap allocator.  src: RTTI (BSTArray layout)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin()
    {
        T* first = nullptr;
        if (size) {
            first = static_cast<T*>(data);
        }
        return BSTArrayIterator<T>(first);
    }
    BSTArrayIterator<T> end()
    {
        T* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<T*>(data) + size;
        }
        return BSTArrayIterator<T>(last);
    }

    uint32_t GetItemIndex(const T& item) const
    {
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < size && index == (uint32_t)-1; ++i) {
            if (static_cast<T*>(data)[i] == item) {
                index = i;
            }
        }
        return index;
    }

    void Add(const T& item)
    {
        Unknown14160d3c0Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = DAT_142c496c8;
        if (index != (uint32_t)-1) {
            T* slot = static_cast<T*>(data) + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    void Clear()
    {
        if (data) {
            size = 0;
        }
    }

    void RemoveFast(uint32_t index)
    {
        uint32_t moved = 1;
        uint32_t count = size - index - 1;
        if (count < moved) {
            moved = count;
        }
        MoveItems(data, index, size - moved, moved, sizeof(T));
        --size;
    }
};

class UnknownEvent14160d3c0;
class Unknown14160d3c0;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink14160d3c0 {
public:
    virtual ~UnknownSink14160d3c0();
    virtual int ProcessEvent(const UnknownEvent14160d3c0* event, Unknown14160d3c0* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown14160d3c0 {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink14160d3c0*> sinks;
    BSTArray<UnknownSink14160d3c0*> pendingRegisters;
    BSTArray<UnknownSink14160d3c0*> pendingUnregisters;
    int8_t notifying;

    void FUN_14160d3c0(const UnknownEvent14160d3c0* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown14160d3c0::FUN_14160d3c0(const UnknownEvent14160d3c0* event)
{
    FUN_1400244d0(&lock, nullptr);
    if (!notifying && pendingRegisters.size) {
        for (auto& sink : pendingRegisters) {
            if (sinks.GetItemIndex(sink) == (uint32_t)-1) {
                sinks.Add(sink);
            }
        }
        pendingRegisters.Clear();
    }
    ++notifying;
    for (auto& sink : sinks) {
        if (!pendingUnregisters.size || pendingUnregisters.GetItemIndex(sink) == (uint32_t)-1) {
            if (sink->ProcessEvent(event, this)) {
                break;
            }
        }
    }
    if (!--notifying && pendingUnregisters.size) {
        for (auto& sink : pendingUnregisters) {
            uint32_t index = sinks.GetItemIndex(sink);
            if (index != (uint32_t)-1) {
                sinks.RemoveFast(index);
            }
        }
        pendingUnregisters.Clear();
    }
    lock.Unlock();
}
}   // namespace f4m_14160d3c0

// @f4 0x14160d760
namespace f4m_14160d760 {
// src: PC_PDB_2019 0x14160d760
// BSTSingletonImplicit<BSTFactoryManager<unsigned int,BSAnimationGraphLoadScrapper,64,BSTSingletonImplicit> >::QInstance


extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);

class BSAnimationGraphLoadScrapper;

// src: PC_PDB_2019 (IBSTCreator<T>)
template <class T>
struct IBSTCreator
{
    virtual ~IBSTCreator();
    virtual T* Create() const = 0;
};

// src: PC_PDB_2019 (BSTScatterTableEntry<Key, const Creator*>)
template <class Key, class Creator>
struct FactoryMapEntry
{
    Key key;                            // 00
    const Creator* value;               // 08
    FactoryMapEntry* next;              // 10
};

// The scatter tables' shared end-of-chain sentinel ("deadbeef").
extern char DAT_14382b020;

// src: PC_PDB_2019 (BSTFactoryManager: a BSTStaticHashMap<Key, const Creator*, N>, reduced)
template <class Key, class Creator, int N, template <class> class Singleton>
class BSTFactoryManager
{
public:
    typedef FactoryMapEntry<Key, Creator> Entry;

    BSTFactoryManager() : uiCapacity(0), uiFree(0), uiGood(0), pSentinel((Entry*)&DAT_14382b020), pEntries(0) {}
    ~BSTFactoryManager();

    uint64_t uiHashPad;                 // 00
    uint32_t uiPad08;                   // 08
    uint32_t uiCapacity;                // 0c
    uint32_t uiFree;                    // 10
    uint32_t uiGood;                    // 14
    Entry* pSentinel;                   // 18
    Entry staticEntries[(N<=8?8:N<=16?16:N<=32?32:N<=64?64:N<=128?128:N<=256?256:N<=512?512:1024)];             // 20
    Entry* pEntries;                    // 620 (N = 64)
};

template <class T>
class BSTSingletonImplicit
{
public:
    static T& QInstance();
};

typedef BSTFactoryManager<BSFixedString, BSAnimationGraphLoadScrapper, 2, BSTSingletonImplicit> FactoryInstance;

extern unsigned int DAT_145b02bc8;
extern uint32_t DAT_145b02cb8;
extern FactoryInstance DAT_145b02bd0;
void FUN_142bfc0a0();

template <>
FactoryInstance& BSTSingletonImplicit<FactoryInstance>::QInstance()
{
    struct SpinCounter { unsigned int uiCount; };
    unsigned int uiBarrier = DAT_145b02bc8;
    if (uiBarrier != 2)
    {
        uiBarrier = (unsigned int)_InterlockedCompareExchange((long*)&DAT_145b02bc8, 1, 0);
        if (uiBarrier == 1)
        {
            SpinCounter spin = { 0 };
            do
            {
                if (spin.uiCount < 10000)
                {
                    ++spin.uiCount;
                    Sleep(0);
                }
                else
                {
                    Sleep(1);
                }
                uiBarrier = DAT_145b02bc8;
            } while (uiBarrier == 1);
        }
    }

    if (!(DAT_145b02cb8 & 1))
    {
        DAT_145b02cb8 |= 1;
        new (&DAT_145b02bd0) FactoryInstance;
        atexit(FUN_142bfc0a0);
    }

    if (uiBarrier == 0)
    {
        _mm_mfence();
        DAT_145b02bc8 = 2;
    }
    return DAT_145b02bd0;
}
}   // namespace f4m_14160d760

// @f4 0x14160d8c0
namespace f4m_14160d8c0 {
struct RefCounted {
    virtual void* Destroy(uint32_t flags) = 0;
    uint32_t refCount;
};

struct RefArray {
    RefCounted** data;
    uint32_t capacity;
    uint32_t pad_0c;
    BSTArrayBase base;
};

static inline void Release(RefCounted* object)
{
    if (object && _InterlockedDecrement(reinterpret_cast<long*>(&object->refCount)) == 0)
        object->Destroy(1);
}

// Removes a run of reference-counted elements from an array, releasing them.
void FUN_14160d8c0(RefArray* array, uint32_t index, uint32_t count)
{
    if (count == array->base.size) {
        RefCounted** item = array->data;
        if (item) {
            if (array->base.size != 0) {
                for (uint64_t remaining = array->base.size; remaining != 0; ++item, --remaining)
                    Release(*item);
            }
            array->base.size = 0;
        }
    } else {
        RefCounted** item = array->data + index;
        if (count != 0) {
            for (uint64_t remaining = count; remaining != 0; ++item, --remaining)
                Release(*item);
        }
        array->base.MoveItems(array->data, index, index + count, array->base.size - index - count, 8);
        array->base.size -= count;
    }
}
}   // namespace f4m_14160d8c0

// @f4 0x14160d9b0
namespace f4m_14160d9b0 {
struct Counted_14160d9b0
{
    virtual void* Delete(uint32_t flags);
    volatile long refCount;         // 0x08
};

struct Slot_14160d9b0
{
    uint64_t bits;

    ~Slot_14160d9b0() throw()
    {
        bits &= 0xfffffffffffffffeull;
        Counted_14160d9b0* object = (Counted_14160d9b0*)bits;
        if (object)
        {
            if (_InterlockedDecrement(&object->refCount) == 0)
                object->Delete(1);
        }
    }
};

class SlotArray_14160d9b0
{
public:
    Slot_14160d9b0* data;           // 0x00
    uint32_t capacity;              // 0x08
    uint32_t pad0c;
    BSTArrayBase base;              // 0x10

    void FUN_14160d9b0(uint32_t index, uint32_t count);
};

void SlotArray_14160d9b0::FUN_14160d9b0(uint32_t index, uint32_t count)
{
    if (count == base.size)
    {
        if (data)
        {
            Slot_14160d9b0* it = data;
            if (base.size)
            {
                uint64_t i = base.size;
                do
                {
                    it->~Slot_14160d9b0();
                    ++it;
                    --i;
                } while (i != 0);
            }
            base.size = 0;
        }
        return;
    }
    Slot_14160d9b0* it = data + index;
    if (count)
    {
        uint64_t i = count;
        do
        {
            it->~Slot_14160d9b0();
            ++it;
            --i;
        } while (i != 0);
    }
    base.MoveItems(data, index, index + count, base.size - index - count, 8);
    base.size -= count;
}
}   // namespace f4m_14160d9b0

// @f4 0x14160daa0
namespace f4m_14160daa0 {
struct _14160daa0_Ref {
    void* vtbl;
    volatile long refCount;
    void Delete(int d) {
        typedef void (__fastcall *Fn)(void*, int);
        (*(Fn**)this)[0](this, d);
    }
};

struct _14160daa0_Ptr {
    _14160daa0_Ref* p;
    ~_14160daa0_Ptr() {
        _14160daa0_Ref* r = p;
        if (r && _InterlockedDecrement(&r->refCount) == 0) {
            r->Delete(1);
        }
    }
};

struct _14160daa0_Arr {
    _14160daa0_Ptr* data;
    uint32_t pad08;
    uint32_t cap;
    uint32_t size;

    // src: reasoned name
    void __fastcall RemoveRange(uint32_t idx, uint32_t count);
};

void __fastcall _14160daa0_Arr::RemoveRange(uint32_t idx, uint32_t count) {
    uint32_t tail = size - idx - count;
    uint32_t moveCnt = count;
    if (tail < count) {
        moveCnt = tail;
    }
    _14160daa0_Ptr* p = &data[idx];
    if (count) {
        uint64_t i = count;
        do {
            p->~_14160daa0_Ptr();
            ++p;
            --i;
        } while (i);
    }
    ((BSTArrayBase*)&size)->MoveItems(data, idx, size - moveCnt, moveCnt, 8);
    size -= count;
}
}   // namespace f4m_14160daa0

// @f4 0x14160db90
namespace f4m_14160db90 {
// The scrap-heap block of an array.  src: RTTI (class key); layout: modding community
class BSScrapArrayAllocator {
public:
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
};

// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    void FUN_14160db90(uint32_t count);
};

void FUN_141b10f40(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Resizes to the count, growing through the allocator.
void Array::FUN_14160db90(uint32_t count)
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    FUN_141b10f40(this, functor, oldCapacity, count, 16);
}
}   // namespace f4m_14160db90

// @f4 0x14160dbd0
namespace f4m_14160dbd0 {
struct ArrayReserveStorage : BSTArrayHeapAllocator, BSTArrayBase {
    bool ReserveItems16(uint32_t minimumCount);
};

bool FUN_141b10f40(BSTArrayBase* elements, BSTArrayBase::IAllocatorFunctor& allocator,
                   uint32_t capacity, uint32_t minimumCount, uint32_t itemSize);

// src: REASONED reserves capacity for an array with 16-byte elements.
bool ArrayReserveStorage::ReserveItems16(uint32_t minimumCount) {
    const uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return FUN_141b10f40(this, allocator, currentCapacity, minimumCount, 16);
}
}   // namespace f4m_14160dbd0

// @f4 0x14160dc10
namespace f4m_14160dc10 {
struct BSTSmartPointerBShkbAnimationGraphBSTSmartPointerIntrusiveRefCount;  // BSTSmartPointer<BShkbAnimationGraph,BSTSmartPointerIntrusiveRefCount>

// A BSTArray block that keeps up to LocalSize bytes in the object itself.  src: RTTI
template <uint32_t LocalSize>
class BSTSmallArrayHeapAllocator {
public:
    // The capacity without the "items are local" flag (the top bit).  src: reasoned
    uint32_t GetCapacity() const { return capacityAndFlag & 0x7FFFFFFF; }

    uint32_t capacityAndFlag;
    union {
        void* heapData;
        uint8_t localData[LocalSize];
    };
};
// BSTArrayBase::SetAllocSize  // src: modding community (Buffout 4 PDB)
void FUN_141b10f40(BSTArrayBase& array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t newSize, uint32_t itemSize);

// BSTArray<BSTSmartPointer<BShkbAnimationGraph,BSTSmartPointerIntrusiveRefCount>, BSTSmallArrayHeapAllocator<8>>
struct BSTSmartPointerBShkbAnimationGraphBSTSmartPointerIntrusiveRefCountArraySmall8 : BSTSmallArrayHeapAllocator<8>, BSTArrayBase {
    void SetAllocSize(uint32_t newSize);  // BSTArray::SetAllocSize  // src: modding community (Buffout 4 PDB)
};

// Grows or shrinks the block to room for newSize items.
void BSTSmartPointerBShkbAnimationGraphBSTSmartPointerIntrusiveRefCountArraySmall8::SetAllocSize(uint32_t newSize)
{
    uint32_t currentCapacity = GetCapacity();
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<8>> allocator(this);
    FUN_141b10f40(*this, allocator, currentCapacity, newSize, 8  /* sizeof(BSTSmartPointer<BShkbAnimationGraph,BSTSmartPointerIntrusiveRefCount>) */);
}
}   // namespace f4m_14160dc10

// @f4 0x14160dc80
namespace f4m_14160dc80 {
class RefObject {
public:
    virtual ~RefObject();

    uint32_t refCount;
};

// An array of reference-counted pointers whose storage is either inline or on the heap.
struct RefObjectArray {
    uint32_t capacity;
    union {
        RefObject** heapItems;
        RefObject* inlineItems[1];
    };
    uint32_t size;

    bool IsInline() const { return (capacity >> 31) != 0; }
    RefObject** GetItems() { return IsInline() ? inlineItems : heapItems; }
};

bool FUN_141b119a0(RefObjectArray* array, uint32_t count, uint32_t itemSize, uint32_t alignment);
bool FUN_141b11a60(RefObjectArray* array, uint32_t count, uint32_t oldSize, uint32_t shift, uint32_t back, uint32_t itemSize, uint32_t alignment);
void FUN_14160ce60(RefObjectArray* array, uint32_t first, uint32_t count);
void FUN_14160cf60(RefObjectArray* array, uint32_t first, uint32_t count);

bool FUN_14160dc80(RefObjectArray* array, uint32_t newSize)
{
    bool result = true;
    if (newSize == 0) {
        RefObject** items = array->GetItems();
        if (items) {
            uint32_t count = array->size;
            items = array->GetItems();
            if (count != 0) {
                for (uint64_t i = count; i != 0; --i) {
                    RefObject* object = *items;
                    if (object && _InterlockedDecrement(reinterpret_cast<long*>(&object->refCount)) == 0) {
                        delete object;
                    }
                    ++items;
                }
            }
            array->size = 0;
        }
    } else if (newSize == array->size) {
        result = true;
    } else {
        uint32_t capacity = array->capacity & 0x7FFFFFFF;
        if (newSize > capacity) {
            if (capacity == 0) {
                result = FUN_141b119a0(array, newSize, 8, 8);
            } else {
                result = FUN_141b11a60(array, newSize, array->size, 0, 0, 8, 8);
            }
            if (result) {
                FUN_14160ce60(array, array->size, newSize - array->size);
            }
        } else if (newSize < array->size) {
            FUN_14160cf60(array, newSize, array->size - newSize);
        } else {
            FUN_14160ce60(array, array->size, newSize - array->size);
        }
    }
    if (result) {
        array->size = newSize;
    }
    return result;
}
}   // namespace f4m_14160dc80

// @f4 0x14160de70
namespace f4m_14160de70 {
struct Cursor {
    char* position;
    void* owner;

    Cursor() {}
    Cursor(char* positionValue, void* ownerValue) : position(positionValue), owner(ownerValue) {}
};

struct Container {
    char pad_00[8];
    void* field_08;
    char pad_10[8];
    char* field_18;
    char pad_20[8];
    char* field_28;
    char* field_30;
};

inline Cursor EmptyCursor(Container* container)
{
    char* begin = container->field_28;
    if (container->field_18 != 0) {
        char* limit = container->field_18 + 0x100;
        if (begin >= limit) {
            char* target = *reinterpret_cast<char**>(limit);
            if (target != 0) {
                begin = target;
            }
        }
    }
    return Cursor(begin, 0);
}

inline Cursor FilledCursor(Container* container)
{
    void* owner = container->field_08;
    return Cursor(owner != 0 ? container->field_30 : 0, owner);
}

// Builds a cursor from the container's two position fields and stores it in the result.
Cursor* FUN_14160de70(Container* container, Cursor* result)
{
    *result = container->field_30 == container->field_28 ? EmptyCursor(container) : FilledCursor(container);
    return result;
}
}   // namespace f4m_14160de70
