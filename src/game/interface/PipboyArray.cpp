// Functions of game/interface/PipboyArray in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <cstdint>
#include <intrin.h>
#include "BSTArray.h"
#include <new>
#include <string.h>
#include "MemoryManager.h"
#include "shared/BSTSetKeyValuePolicy.h"
#include "shared/BSTScatterTableEntry.h"
#include "shared/BSTScatterTableHeapAllocator.h"
#include "types/BSByteBuffer.h"
#include "shared/PipboyValue.h"
#include "enums/Json.h"

// @f4 0x140c04260  game/interface/PipboyArray.cpp:35
struct ObjectWithValue28 {
  void *unk00;
  void *unk08;
  void *unk10;
  void *unk18;
  void *unk20;
  uint32_t value28;
};

// src: reasoned name: reads the 32-bit value at offset 0x28.
uint32_t ReadValue28(const ObjectWithValue28 *object) {
  return object->value28;
}

// @f4 0x140c04270  game/interface/PipboyArray.cpp:73
namespace ns_PipboyArray_RemoveElement {
extern "C" uint32_t PipboyValue_GetId(void* self);
extern "C" void PipboyArray_RecordRemovedElement(void* self, uint32_t index);

struct PipboyArray {
    uint8_t unk00[0x18];
    void** Elements_pBuffer;
    uint8_t unk20[8];
    uint32_t Elements_iSize;
};

extern "C" void PipboyArray_RemoveElement(PipboyArray* self, uint32_t aiIndex)
{
    void* item = self->Elements_pBuffer[aiIndex];
    if (self->Elements_iSize == 1) {
        if (self->Elements_pBuffer != nullptr) {
            self->Elements_iSize = 0;
        }
    } else {
        uint32_t count = self->Elements_iSize - aiIndex - 1;
        BSTArrayBase* base = reinterpret_cast<BSTArrayBase*>(&self->Elements_iSize);
        base->MoveItems(self->Elements_pBuffer, aiIndex, aiIndex + 1, count, 8);
        --self->Elements_iSize;
    }
    uint32_t r = PipboyValue_GetId(item);
    PipboyArray_RecordRemovedElement(self, r);
    if (item != nullptr) {
        void** vtbl = *reinterpret_cast<void***>(item);
        reinterpret_cast<void(*)(void*, int)>(vtbl[0])(item, 1);
    }
}
}   // namespace ns_PipboyArray_RemoveElement

// @f4 0x140c04300  game/interface/PipboyArray.cpp:86
namespace ns_PipboyArray_Clear {
extern "C" int PipboyValue_GetId(void* self);
extern "C" void PipboyArray_RecordRemovedElement(void* self, int value);

struct PipboyArray {
    uint8_t unk00[0x18];
    void** Elements_pBuffer;
    uint8_t unk20[8];
    uint32_t Elements_iSize;
};

extern "C" void PipboyArray_Clear(PipboyArray* self)
{
    uint32_t i = 0;
    if (self->Elements_iSize > 0) {
        do {
            void* item = self->Elements_pBuffer[i];
            int v = PipboyValue_GetId(item);
            PipboyArray_RecordRemovedElement(self, v);
            if (item != nullptr) {
                void** vtbl = *reinterpret_cast<void***>(item);
                reinterpret_cast<void(*)(void*, int)>(vtbl[0])(item, 1);
            }
            ++i;
        } while (i < self->Elements_iSize);
    }
    if (self->Elements_pBuffer != nullptr) {
        self->Elements_iSize = 0;
    }
}
}   // namespace ns_PipboyArray_Clear

// @f4 0x140c04380  game/interface/PipboyArray.cpp:119
struct Task {
    virtual void unk00();
    virtual void unk08();
    uint8_t field08[4];
    uint8_t pending;
};

struct TaskQueue {
    uint64_t unk00;
    uint32_t field08;
    uint8_t pending;
    uint8_t unk0d[3];
    uint64_t unk10;
    Task** tasks;
    uint64_t unk20;
    uint32_t count;
};

void PipboyArray_ClearDirtyToGame(TaskQueue* queue)
{
    queue->pending = 0;
    for (uint32_t i = 0; i < queue->count; ++i)
    {
        Task* task = queue->tasks[i];
        if (task->pending != 0)
            task->unk08();
    }
}

// @f4 0x140c043d0  game/interface/PipboyArray.cpp:134
struct Source {
    uint8_t unk00[0x18];
    void** items;
    uint8_t unk20[8];
    uint32_t count;
};

struct Unknown {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10(void* out);
};

void Json_Value_ctor_ValueType(void* out, uint32_t index);
void* Json_Value_ctor_jsoncpp(void* out, void* out2);
void* Json_Value_operator_index_uint_jsoncpp(void* array, uint32_t index);
void Json_Value_operator_assign(void* array, void* value);
void Json_Value_dtor(void* out);

void PipboyArray_Serialize(Source* source, void* output)
{
    char parsed[0x28];
    char other[0x28];

    for (uint32_t i = 0; i < source->count; ++i)
    {
        Json_Value_ctor_ValueType(parsed, Json::nullValue);

        Unknown* item = (Unknown*)source->items[i];
        item->unk10(parsed);

        void* value = Json_Value_ctor_jsoncpp(other, parsed);
        Json_Value_operator_assign(Json_Value_operator_index_uint_jsoncpp(output, i), value);
        Json_Value_dtor(parsed);
    }
}

// @f4 0x140c04470  game/interface/PipboyArray.cpp:147
namespace ns_PipboyArray_SerializeChanges {

class BSBinarySerializer {
public:
    template <class T>
    void Write(T value)
    {
        buffer->Write(&value, sizeof(value));
    }

private:
    BSByteBuffer* buffer;
};

class PipboyValue {
public:
    virtual ~PipboyValue();
    virtual void ClearDirtyToGame();
    virtual void Serialize(class JsonValue&) const;
    virtual void SerializeChanges(BSBinarySerializer& serializer, bool full);

    uint32_t GetId() const;
    bool IsDirtyToPipboy() const { return dirtyToPipboy; }

protected:
    uint32_t id;
    bool dirtyToGame;
    bool dirtyToPipboy;
    PipboyValue* parent;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray {
public:
    uint32_t size() const { return elements.size; }
    T& operator[](uint32_t index) { return static_cast<T*>(allocator.data)[index]; }

    void ClearAndRelease()
    {
        if (allocator.data) {
            allocator.Deallocate();
            elements.size = 0;
        }
    }

private:
    Allocator allocator;
    BSTArrayBase elements;
};

template <class K> struct BSTScatterTableDefaultHashPolicy;
template <class K, class V> struct BSTScatterTableEntry<K, V, BSTSetKeyValuePolicy> {
    K key;
    BSTScatterTableEntry* next;
};
template <class K, class V, class Storage, class Hash, class Allocator, unsigned MinimumBits> struct BSTScatterTableTraits;

template <class Traits> class BSTScatterTableKernel;
template <class K, class V, class Storage, class Hash, class Allocator, unsigned MinimumBits>
class BSTScatterTableKernel<BSTScatterTableTraits<K, V, Storage, Hash, Allocator, MinimumBits>> {
public:
    static void NoOpFunctor(const K& key, const V& value);

    bool Empty() const { return capacity - freeEntries == 0; }
    void Clear()
    {
        Entry* current = entries;
        if (current) {
            uint32_t remaining = capacity;
            while (remaining) {
                --remaining;
                if (current->next) {
                    NoOpFunctor(current->key, current->key);
                    current->next = nullptr;
                }
                ++current;
            }
        } else {
            capacity = 0;
        }
        freeEntries = capacity;
        freeIndex = capacity;
    }

private:
    typedef BSTScatterTableEntry<K, V, Storage> Entry;
    uint32_t flags;
    uint32_t capacity;
    uint32_t freeEntries;
    uint32_t freeIndex;
    Entry* chainEnd;
    uint64_t allocatorState;
    Entry* entries;
};

typedef BSTScatterTableEntry<uint32_t, uint32_t, BSTSetKeyValuePolicy> PipboyIdEntry;
typedef BSTScatterTableTraits<uint32_t, uint32_t, BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<uint32_t>, BSTScatterTableHeapAllocator<PipboyIdEntry>, 8> PipboyIdSetTraits;

class PipboyArray : public PipboyValue {
public:
    virtual void SerializeChanges(BSBinarySerializer& serializer, bool full);

private:
    BSTArray<PipboyValue*> children;
    char arrayState[8];
    BSTScatterTableKernel<PipboyIdSetTraits> addedIds;
    BSTArray<uint32_t> removedIds;
    bool orderChanged;
};

// src: PC_PDB_2019 0x140c04470
void PipboyArray::SerializeChanges(BSBinarySerializer& arSerializer, bool abFullSerialize)
{
    for (uint32_t i = 0; i < children.size(); ++i) {
        if (abFullSerialize || children[i]->IsDirtyToPipboy())
            children[i]->SerializeChanges(arSerializer, abFullSerialize);
    }

    if (!addedIds.Empty() || removedIds.size() || abFullSerialize || orderChanged) {
        PipboyValue::SerializeChanges(arSerializer, abFullSerialize);
        arSerializer.Write(static_cast<uint16_t>(children.size()));
        for (uint32_t i = 0; i < children.size(); ++i)
            arSerializer.Write(children[i]->GetId());
        addedIds.Clear();
        removedIds.ClearAndRelease();
        orderChanged = false;
    } else {
        dirtyToPipboy = false;
    }
}
}   // namespace ns_PipboyArray_SerializeChanges

// @f4 0x140c045c0  game/interface/PipboyArray.cpp:42
namespace ns_PipboyArray_AddElement {
namespace BSCRC32 {
void GenerateCRC(uint32_t& crc, uint32_t value, uint32_t seed);
}

class PipboyArray;

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : private Allocator, public BSTArrayBase {
    uint32_t AddUninitialized() {
        BSTArrayAllocatorFunctor<Allocator> allocator(this);
        return BSTArrayBase::AddUninitialized(allocator, this->capacity, sizeof(T));
    }

public:
    void PushBack(T value) {
        const uint32_t index = AddUninitialized();
        if (index != static_cast<uint32_t>(-1)) {
            new (static_cast<T*>(this->data) + index) T(value);
        }
    }
};


template <class Key>
struct BSTScatterTableDefaultHashPolicy {
    static uint32_t Hash(Key key) {
        uint32_t hash;
        BSCRC32::GenerateCRC(hash, key, 0);
        return hash;
    }
};


template <class Key>
struct BSTScatterTableEntry<Key, Key, BSTSetKeyValuePolicy> {
    Key key;
    BSTScatterTableEntry* next;
};


template <class Key, class Value, class Storage, class Hash, class Allocator, unsigned int InitialCapacity>
struct BSTScatterTableTraits {
    typedef BSTScatterTableEntry<Key, Value, Storage> Entry;
};

template <class Traits>
class BSTScatterTableKernel {
    friend class PipboyArray;
protected:
    typedef typename Traits::Entry Entry;

    uint32_t reserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeOffset;
    Entry* end;

public:
    Entry* HashToEntry(Entry* table, uint32_t hash) {
        return table + (static_cast<size_t>(capacity - 1) & hash);
    }

    Entry* GetNewEntry(Entry* table) {
        Entry* result = nullptr;
        if (const uint32_t available = freeCount) {
            const uint32_t mask = capacity - 1;
            do {
                freeOffset = (freeOffset - 1) & mask;
                Entry* slot = table + freeOffset;
                if (!slot->next) {
                    result = slot;
                }
            } while (!result);
            freeCount = available - 1;
        }
        return result;
    }
};

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits> {
    friend class PipboyArray;
    typedef typename Traits::Entry Entry;

    uint64_t allocatorState;
    Entry* entries;

    void Rehash();
};

template <class T, template <class> class Hash = BSTScatterTableDefaultHashPolicy>
class BSTSet
    : public BSTScatterTableBase<
          BSTScatterTableTraits<T, T, BSTSetKeyValuePolicy, Hash<T>,
                               BSTScatterTableHeapAllocator<BSTScatterTableEntry<T, T, BSTSetKeyValuePolicy>>, 8>> {};


class PipboyArray : public PipboyValue {
    BSTArray<PipboyValue*> elements;
    uint64_t reserved;
    BSTSet<uint32_t> addedElements;

    void AddElement(PipboyValue* value);
};

// src: shared symbol map
void PipboyArray::AddElement(PipboyValue* apElement) {
    elements.PushBack(apElement);
    typedef BSTSet<uint32_t>::Entry Entry;

    const uint32_t key = apElement->GetId();
    const size_t hash = BSTScatterTableDefaultHashPolicy<uint32_t>::Hash(key);
    BSTSet<uint32_t>& ids = addedElements;
    for (;;) {
        if (Entry* const table = ids.entries) {
            const uint32_t mask = ids.capacity - 1;
            Entry* const bucket = table + (mask & hash);
            if (!bucket->next) {
                Entry* const end = ids.end;
                bucket->key = key;
                bucket->next = end;
                --ids.freeCount;
                break;
            }

            Entry* entry = bucket;
            do {
                if (entry->key == key) {
                    return SetDirty();
                }
                entry = entry->next;
            } while (entry != ids.end);

            if (Entry* freeEntry = ids.GetNewEntry(table)) {
                const uint32_t bucketHash = BSTScatterTableDefaultHashPolicy<uint32_t>::Hash(bucket->key);
                Entry* home = ids.HashToEntry(table, bucketHash);
                if (bucket == home) {
                    Entry* const successor = bucket->next;
                    freeEntry->key = key;
                    freeEntry->next = successor;
                    bucket->next = freeEntry;
                } else {
                    while (home->next != bucket) {
                        home = home->next;
                    }
                    memcpy_s(freeEntry, sizeof(Entry), bucket, sizeof(Entry));
                    home->next = freeEntry;
                    bucket->next = ids.end;
                    bucket->key = key;
                }
                break;
            }
        }
        ids.Rehash();
    }
    return SetDirty();
}
}   // namespace ns_PipboyArray_AddElement

// @f4 0x140c04780  game/interface/PipboyArray.cpp:52
namespace ns_PipboyArray_InsertElement {
// PipboyArray::InsertElement (0x140c04780): inserts a value into the array at an index, records its id as added,
// and marks the array dirty.

namespace BSCRC32
{
    void GenerateCRC(unsigned int& uiCRC, unsigned int uiData, unsigned int uiSeed);
}

template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    void Insert(uint32_t auiIndex, const T& arItem)
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> kFunctor(this);
        if (InsertUninitialized(kFunctor, data, capacity, auiIndex, sizeof(T)))
        {
            T* pItem = &static_cast<T*>(data)[auiIndex];
            if (pItem)
                *pItem = arItem;
        }
    }
};

template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
    unsigned int operator()(const Key& kKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, kKey, 0);
        return uiHash;
    }
};

template <class Key>
struct BSTSetEntry
{
    Key kKey;
    BSTSetEntry* pNext;
};

// The scatter table of a BSTSet.
template <class Key>
class BSTSetTable
{
public:
    typedef BSTSetEntry<Key> entry_type;

    void BSTScatterTableBase_Rehash_uint_BSTSetKeyValuePolicy();   // Rehash

    // Adds the key unless it is already there; false if it was.
    __forceinline bool Insert(const Key& kKey)
    {
        unsigned int uiHash = BSTScatterTableDefaultHashPolicy<Key>()(kKey);
        entry_type* pFree = 0;
        for (;;)
        {
            entry_type* pTable = pEntries;
            if (pTable)
            {
                const unsigned int uiMask = uiCapacity - 1;
                entry_type* pBucket = &pTable[uiHash & (uiCapacity - 1)];
                if (!pBucket->pNext)
                {
                    pBucket->pNext = pSentinel;
                    pBucket->kKey = kKey;
                    --uiFree;
                    return true;
                }
                entry_type* pEntry = pBucket;
                do
                {
                    if (pEntry->kKey == kKey)
                        return false;
                    pEntry = pEntry->pNext;
                } while (pEntry != pSentinel);

                const unsigned int uiFreeCount = uiFree;
                if (uiFreeCount)
                {
                    do
                    {
                        uiGood = (uiGood - 1) & uiMask;
                        entry_type* pCandidate = &pTable[uiGood];
                        if (!pCandidate->pNext)
                            pFree = pCandidate;
                    } while (!pFree);
                    uiFree = uiFreeCount - 1;

                    entry_type* pHome = &pTable[BSTScatterTableDefaultHashPolicy<Key>()(pBucket->kKey) & (uiCapacity - 1)];
                    if (pBucket == pHome)
                    {
                        pFree->pNext = pBucket->pNext;
                        pFree->kKey = kKey;
                        pBucket->pNext = pFree;
                    }
                    else
                    {
                        entry_type* pPrev = pHome;
                        while (pPrev->pNext != pBucket)
                            pPrev = pPrev->pNext;
                        memcpy_s(pFree, sizeof(entry_type), pBucket, sizeof(entry_type));
                        pPrev->pNext = pFree;
                        pBucket->pNext = pSentinel;
                        pBucket->kKey = kKey;
                    }
                    return true;
                }
            }
            BSTScatterTableBase_Rehash_uint_BSTSetKeyValuePolicy();
        }
    }

    unsigned int uiPad00;
    unsigned int uiCapacity;    // 04
    unsigned int uiFree;        // 08
    unsigned int uiGood;        // 0c
    entry_type* pSentinel;      // 10
    unsigned __int64 uiAllocatorPad;    // 18
    entry_type* pEntries;       // 20
};

template <class Key, template <class> class HashPolicy>
class BSTSet : public HashPolicy<Key>, public BSTSetKeyValuePolicy, public BSTSetTable<Key>
{
};


class PipboyArray : public PipboyValue
{
private:
    void InsertElement(PipboyValue* apElement, int aiIndex);

public:
    BSTArray<PipboyValue*> Elements;                                        // 18
    BSTSet<unsigned int, BSTScatterTableDefaultHashPolicy> AddedElementsIds; // 30
    BSTArray<unsigned int> RemovedElementIds;                               // 60
    bool bNewlyCreated;                                                     // 78
};

// src: PC_PDB_2019 0x140c04780
void PipboyArray::InsertElement(PipboyValue* apElement, int aiIndex)
{
    Elements.Insert(aiIndex, apElement);
    AddedElementsIds.Insert(apElement->GetId());
    SetDirty();
}
}   // namespace ns_PipboyArray_InsertElement

// @f4 0x140c04950  game/interface/PipboyArray.cpp:62
namespace ns_PipboyArray_SetElement {
// PipboyArray::SetElement (0x140c04950): replaces the value at an index: the old value is recorded as removed and
// deleted, the new one is stored and recorded as added, and the array is marked dirty.

namespace BSCRC32
{
    void GenerateCRC(unsigned int& uiCRC, unsigned int uiData, unsigned int uiSeed);
}

template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    T& operator[](uint32_t auiIndex) { return static_cast<T*>(data)[auiIndex]; }

    void RemoveAt(uint32_t auiIndex)
    {
        if (size == 1)
        {
            if (data)
                size = 0;
        }
        else
        {
            MoveItems(data, auiIndex, auiIndex + 1, size - auiIndex - 1, sizeof(T));
            --size;
        }
    }

    void Insert(uint32_t auiIndex, const T& arItem)
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> kFunctor(this);
        if (InsertUninitialized(kFunctor, data, capacity, auiIndex, sizeof(T)))
        {
            T* pItem = &data[auiIndex];
            if (pItem)
                *pItem = arItem;
        }
    }
};

template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
    unsigned int operator()(const Key& kKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, kKey, 0);
        return uiHash;
    }
};

template <class Key>
struct BSTSetEntry
{
    Key kKey;
    BSTSetEntry* pNext;
};

// The scatter table of a BSTSet.
template <class Key>
class BSTSetTable
{
public:
    typedef BSTSetEntry<Key> entry_type;

    void BSTScatterTableBase_Rehash_uint_BSTSetKeyValuePolicy();   // Rehash

    // Adds the key unless it is already there; false if it was.
    __forceinline bool Insert(const Key& kKey)
    {
        unsigned int uiHash = BSTScatterTableDefaultHashPolicy<Key>()(kKey);
        entry_type* pFree = 0;
        for (;;)
        {
            entry_type* pTable = pEntries;
            if (pTable)
            {
                const unsigned int uiMask = uiCapacity - 1;
                entry_type* pBucket = &pTable[uiHash & (uiCapacity - 1)];
                if (!pBucket->pNext)
                {
                    pBucket->pNext = pSentinel;
                    pBucket->kKey = kKey;
                    --uiFree;
                    return true;
                }
                entry_type* pEntry = pBucket;
                do
                {
                    if (pEntry->kKey == kKey)
                        return false;
                    pEntry = pEntry->pNext;
                } while (pEntry != pSentinel);

                const unsigned int uiFreeCount = uiFree;
                if (uiFreeCount)
                {
                    do
                    {
                        uiGood = (uiGood - 1) & uiMask;
                        entry_type* pCandidate = &pTable[uiGood];
                        if (!pCandidate->pNext)
                            pFree = pCandidate;
                    } while (!pFree);
                    uiFree = uiFreeCount - 1;

                    entry_type* pHome = &pTable[BSTScatterTableDefaultHashPolicy<Key>()(pBucket->kKey) & (uiCapacity - 1)];
                    if (pBucket == pHome)
                    {
                        pFree->pNext = pBucket->pNext;
                        pFree->kKey = kKey;
                        pBucket->pNext = pFree;
                    }
                    else
                    {
                        entry_type* pPrev = pHome;
                        while (pPrev->pNext != pBucket)
                            pPrev = pPrev->pNext;
                        memcpy_s(pFree, sizeof(entry_type), pBucket, sizeof(entry_type));
                        pPrev->pNext = pFree;
                        pBucket->pNext = pSentinel;
                        pBucket->kKey = kKey;
                    }
                    return true;
                }
            }
            BSTScatterTableBase_Rehash_uint_BSTSetKeyValuePolicy();
        }
    }

    unsigned int uiPad00;
    unsigned int uiCapacity;    // 04
    unsigned int uiFree;        // 08
    unsigned int uiGood;        // 0c
    entry_type* pSentinel;      // 10
    unsigned __int64 uiAllocatorPad;    // 18
    entry_type* pEntries;       // 20
};

template <class Key, template <class> class HashPolicy>
class BSTSet : public HashPolicy<Key>, public BSTSetKeyValuePolicy, public BSTSetTable<Key>
{
};

class PipboyValue
{
public:
    virtual ~PipboyValue();

    unsigned int GetId() const;

protected:
    void SetDirty();

public:
    unsigned int uiId;              // 08
    bool IsDirtyToGame;             // 0c
    bool IsDirtyToCompanion;        // 0d
    PipboyValue* pParentValue;      // 10
};

class PipboyArray : public PipboyValue
{
private:
    void SetElement(unsigned int aiIndex, PipboyValue* apElement);
    void RecordRemovedElement(unsigned int auiId);

public:
    BSTArray<PipboyValue*> Elements;                                        // 18
    BSTSet<unsigned int, BSTScatterTableDefaultHashPolicy> AddedElementsIds; // 30
    BSTArray<unsigned int> RemovedElementIds;                               // 60
    bool bNewlyCreated;                                                     // 78
};

// src: PC_PDB_2019 0x140c04950
void PipboyArray::SetElement(unsigned int aiIndex, PipboyValue* apElement)
{
    PipboyValue* pOldElement = Elements[aiIndex];
    Elements.RemoveAt(aiIndex);
    RecordRemovedElement(pOldElement->GetId());
    delete pOldElement;
    Elements[aiIndex] = apElement;
    AddedElementsIds.Insert(apElement->GetId());
    SetDirty();
}
}   // namespace ns_PipboyArray_SetElement

// @f4 0x140c04b40  game/interface/PipboyArray.cpp:104
namespace ns_PipboyArray_RecordRemovedElement {
namespace BSCRC32 {
void GenerateCRC(unsigned& crc, unsigned value, unsigned seed);
}


template <class Key>
struct BSTSet {
    struct Entry {
        Key id;
        Entry* next;
    };

    uintptr_t traitsState;
    unsigned reserved;
    unsigned capacity;
    unsigned freeCount;
    unsigned lastFree;
    Entry* sentinel;
    uintptr_t allocatorState;
    Entry* entries;

    Entry* GetBucket(unsigned crc) const
    {
        Entry* buckets = entries;
        return buckets ? buckets + (crc & (capacity - 1)) : nullptr;
    }

    bool Contains(Entry* entry, Key id) const
    {
        if (entry && entry->next) {
            do {
                if (entry->id == id)
                    return true;
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
        return false;
    }
};

template <class T>
class BSTArray {
    BSTArrayHeapAllocator storage;
    BSTArrayBase array;

public:
    void PushBack(const T& value)
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(&storage);
        unsigned index = array.AddUninitialized(allocator, storage.capacity, sizeof(T));
        if (index != static_cast<unsigned>(-1))
            new (static_cast<T*>(storage.data) + index) T(value);
    }
};

class PipboyArray : public PipboyValue {
    void RecordRemovedElement(unsigned id);

    BSTArray<PipboyValue*> Elements;
    BSTSet<unsigned> AddedElementsIds;
    BSTArray<unsigned> RemovedElementIds;
    bool bNewlyCreated;
};

// src: PC_PDB_2019 0x140c04b40
void PipboyArray::RecordRemovedElement(unsigned auiRemovedElementId)
{
    {
        BSTSet<unsigned>& addedIds = AddedElementsIds;
        unsigned crc;
        BSCRC32::GenerateCRC(crc, auiRemovedElementId, 0);
        BSTSet<unsigned>::Entry* entry;
        if (addedIds.entries && addedIds.Contains(entry = addedIds.GetBucket(crc), auiRemovedElementId)) {
            BSCRC32::GenerateCRC(crc, auiRemovedElementId, 0);
            if (addedIds.entries) {
                entry = addedIds.GetBucket(crc);
                if (entry->next) {
                    decltype(entry) previous = nullptr;
                    do {
                        if (entry->id == auiRemovedElementId) {
                            auto next = entry->next;
                            if (next == addedIds.sentinel) {
                                if (previous)
                                    previous->next = addedIds.sentinel;
                                entry->next = nullptr;
                                ++addedIds.freeCount;
                                break;
                            }

                            entry->next = nullptr;
                            memcpy_s(entry, sizeof(*entry), next, sizeof(*next));
                            next->next = nullptr;
                            ++addedIds.freeCount;
                            break;
                        }
                        previous = entry;
                        entry = entry->next;
                    } while (entry != addedIds.sentinel);
                }
            }
        } else {
            RemovedElementIds.PushBack(auiRemovedElementId);
        }
    }

    SetDirty();
}
}   // namespace ns_PipboyArray_RecordRemovedElement

// @f4 0x140c04cb0  bscompanion/BSBinarySerializer.h:46
void BSByteBuffer_Write(void* target, void* argument, uint32_t mode);

// src: reasoned name (passes the object held at offset 0 and its argument to BSByteBuffer_Write with mode 2, then answers 2).
uint32_t BSBinarySerializer_Serialize_unsigned_short(void** holder, void* argument)
{
    BSByteBuffer_Write(*holder, argument, 2);
    return 2;
}

// @f4 0x140c04cd0  bscompanion/BSBinarySerializer.h:46
void BSByteBuffer_Write(void* target, void* argument, uint32_t mode);

// src: reasoned name (passes the object held at offset 0 and its argument to BSByteBuffer_Write with mode 4, then answers 4).
uint32_t BSBinarySerializer_Serialize_unsigned_int(void** holder, void* argument)
{
    BSByteBuffer_Write(*holder, argument, 4);
    return 4;
}

// @f4 0x140c04cf0  bscore/BSTArray.inl:43
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_PipboyValue_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}

// @f4 0x140c04d10  bscore/BSTArray.inl:155
namespace ns_BSTArray_PipboyValue_BSTArrayHeapAllocator_dtor {
struct Arr : BSTArrayHeapAllocator { BSTArrayBase base; };
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(Arr* self);
// Frees the array's block, zeroes its size, and runs the base destructors.
void BSTArray_PipboyValue_BSTArrayHeapAllocator_dtor(Arr* self)
{
    if (self->data) {
        self->Deallocate();
        self->base.size = 0;
    }
    BSTArrayBase_dtor(&self->base);
    BSTArrayHeapAllocator_dtor(self);
}
}   // namespace ns_BSTArray_PipboyValue_BSTArrayHeapAllocator_dtor

// @f4 0x140c04d50
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class PipboyArray;

void PipboyArray_dtor(PipboyArray* object);  // PipboyArray's destructor

// src: RTTI (slot 0 of PipboyArray's vtable, .?AVPipboyArray@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(PipboyArray* object, unsigned int flags)
{
    PipboyArray_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}

// @f4 0x140c04db0  bscore/BSTArray.inl:584
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t BSTArray_PipboyValue_BSTArrayHeapAllocator_Add(PointerArray* array, void* const& item) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xffffffff) {
        void** elements = static_cast<void**>(array->allocator.data);
        void** slot = &elements[index];
        if (slot) {
            *slot = item;
        }
    }
    return index;
}

// @f4 0x140c04e10  bscore/BSTArray.inl:731
namespace ns_BSTArray_PipboyValue_BSTArrayHeapAllocator_AddUninitialized {
struct PipboyValue;  // PipboyValue

// BSTArray<PipboyValue*, BSTArrayHeapAllocator>
struct PipboyValuePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t PipboyValuePtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(PipboyValue*));
}
}   // namespace ns_BSTArray_PipboyValue_BSTArrayHeapAllocator_AddUninitialized

// @f4 0x140c04e50  bscore/BSTArray.inl:1188
namespace ns_BSTArray_PipboyValue_BSTArrayHeapAllocator_Clear {
struct PipboyValue;  // PipboyValue

// BSTArray<PipboyValue*, BSTArrayHeapAllocator>
struct PipboyValuePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void PipboyValuePtrArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_PipboyValue_BSTArrayHeapAllocator_Clear

// @f4 0x140c04e90  game/interface/PipboyValue.h:50
struct UnkObject {
    uint64_t unk00;
    uint32_t unk08;
    uint8_t unk0C;
};

void PipboyValue_ClearDirtyToGame(UnkObject* self) {
    self->unk0C = 0;
}

// @f4 0x140c04ea0  bscore/BSTArray.inl:1452
// Does nothing (an empty override or callback).
void BSTArray_PipboyValue_BSTArrayHeapAllocator_DestructItems()
{
}

// @f4 0x140c04eb0  game/interface/PipboyArray.h:81
// Returns the constant byte value.
uint8_t PipboyArray_GetType()
{
    return 7;
}

// @f4 0x140c04ec0  bscore/BSTArray.inl:745
namespace ns_BSTArray_PipboyValue_BSTArrayHeapAllocator_Insert {
// Array object: the allocator (block pointer and capacity) followed by the element count.
struct ItemArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

bool BSTArrayBase_InsertUninitialized(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& allocator, void* block, uint32_t capacity, uint32_t index, uint32_t itemSize);

bool BSTArray_PipboyValue_BSTArrayHeapAllocator_Insert(ItemArray* array, uint32_t aiIndex, void* const* aValue)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    bool grown = BSTArrayBase_InsertUninitialized(&array->base, functor, array->allocator.data, array->allocator.capacity, aiIndex, sizeof(void*));
    if (grown) {
        void** element = static_cast<void**>(array->allocator.data) + aiIndex;
        if (element != nullptr) {
            *element = *aValue;
        }
    }
    return grown;
}
}   // namespace ns_BSTArray_PipboyValue_BSTArrayHeapAllocator_Insert

// @f4 0x140c04f30  bscore/BSTArray.inl:1024
namespace ns_BSTArray_PipboyValue_BSTArrayHeapAllocator_InsertUninitialized {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void BSTArray_PipboyValue_BSTArrayHeapAllocator_InsertUninitialized(uint32_t count);
};

void BSTArrayBase_InsertUninitialized(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, void* data, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Changes the array to the count, growing through the allocator.
void Array::BSTArray_PipboyValue_BSTArrayHeapAllocator_InsertUninitialized(uint32_t aiIndex)
{
    uint32_t oldCapacity = capacity;
    void* oldData = data;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    BSTArrayBase_InsertUninitialized(this, functor, oldData, oldCapacity, aiIndex, 8);
}
}   // namespace ns_BSTArray_PipboyValue_BSTArrayHeapAllocator_InsertUninitialized

// @f4 0x140c04f70  bscore/BSTArray.inl:1478
namespace ns_BSTArray_PipboyValue_BSTArrayHeapAllocator_MoveItems {
struct PipboyValue;  // PipboyValue

// BSTArray<PipboyValue*, BSTArrayHeapAllocator>
struct PipboyValuePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void PipboyValuePtrArray::MoveItems(uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    BSTArrayBase::MoveItems(data, aiDestIndex, aiSrcIndex, aiCount, sizeof(PipboyValue*));
}
}   // namespace ns_BSTArray_PipboyValue_BSTArrayHeapAllocator_MoveItems

// @f4 0x140c04fb0  bscore/BSTArray.inl:1040
void BSTArray_PipboyValue_BSTArrayHeapAllocator_Remove(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);

    if (count == array->elements.size) {
        if (array->allocator.data)
            array->elements.size = 0;
    } else {
        array->elements.MoveItems(array->allocator.data, first, first + count,
                                  array->elements.size - first - count, 8);
        array->elements.size -= count;
    }
}
