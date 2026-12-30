// Functions of shared/facegen/BSFaceGenModelMap in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "MemoryManager.h"
#include <stdint.h>
#include <string.h>
#include <new>
#include <atomic>
#include "BSTArray.h"
#include <DirectXMath.h>
#include "shared/BSTHashMapTraits.h"
#include "shared/BSTScatterTableTraits.h"
#include "shared/DispatchSink.h"
#include "shared/Dispatcher.h"
#include "shared/HashEntry.h"
#include "shared/HashMap.h"
#include "shared/HashTable.h"
#include "shared/ManagedObject.h"
#include "shared/OwnedRef.h"
#include "shared/OwnerStandIn.h"
#include "shared/ScatterEntry.h"
#include "BSFixedString.h"
#include "NiPointer.h"
#include "shared/BSTScatterTableHeapAllocator.h"
#include "BSReadWriteLock.h"
#include "shared/RefObject.h"

// @f4 0x14067fe20  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BSFaceGenModelMap_lambda_3917b636_operator_call {
extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool BSFaceGenModelMap_lambda_3917b636_operator_call(uint32_t* key, uint64_t* aHandle) {
    if (*aHandle != 0) {
        BSResource_Streamer_RescheduleEntry_NiNode(&BSTSingletonSDMBase_pinstanceS_BSModelDB->field_0200, *aHandle, *key);
    }
    return false;
}
}   // namespace ns_BSFaceGenModelMap_lambda_3917b636_operator_call

// @f4 0x14067fe70  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BSFaceGenModelMap_lambda_4b841932_operator_call {
// Handles a record whose kind field is 0x10000000 or 0x20000000 by passing it to the
// dispatcher's sink, then reports success.

struct Record {
    uint32_t field_00;
    uint32_t field_04;
    uint32_t field_08;
    volatile uint32_t flags;
};

extern Dispatcher* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(DispatchSink* sink, Record* record);

bool BSFaceGenModelMap_lambda_4b841932_operator_call(void* unused, Record** aHandle) {
    Record* record = *aHandle;
    Dispatcher* dispatcher = BSTSingletonSDMBase_pinstanceS_BSModelDB;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace ns_BSFaceGenModelMap_lambda_4b841932_operator_call

// @f4 0x14067fec0  shared/facegen/BSFaceGenModelMap.cpp:29
namespace ns_BSFaceGenModelMap_ctor {

class BSReadWriteLock {
    uint32_t writerThread;
    volatile uint32_t lockState;

public:
    BSReadWriteLock();
};

template <class Key, class Value> struct BSTScatterTableEntry;
template <class Key> struct BSTScatterTableDefaultHashPolicy {};

template <class Key, class Value> class BSTScatterTableKernel
    : BSTScatterTableTraits<Key, Value>, BSTScatterTableDefaultHashPolicy<Key> {
    typedef BSTScatterTableEntry<Key, Value> Entry;
    uint32_t size;
    uint32_t freeCount;
    uint32_t lastFree;
    const Entry* terminator;

protected:
    explicit BSTScatterTableKernel(const Entry* endEntry)
        : size(0), freeCount(0), lastFree(0), terminator(endEntry) {}
};


template <class Key, class Value> class BSTDefaultScatterTable : BSTScatterTableKernel<Key, Value> {
    typedef BSTScatterTableEntry<Key, Value> Entry;
    BSTScatterTableHeapAllocator<Entry> allocator;
    Entry* entries;

protected:
    explicit BSTDefaultScatterTable(const Entry* endEntry)
        : BSTScatterTableKernel<Key, Value>(endEntry), entries(nullptr) {}
};

template <class Key, class Value, template <class, class> class Table> class BSTHashMap
    : BSTHashMapTraits<Key, Value>, Table<Key, Value> {
public:
    explicit BSTHashMap(const BSTScatterTableEntry<Key, Value>* endEntry) : Table<Key, Value>(endEntry) {}
};

class BSFaceGenModelMap {
public:
    class Entry;
    BSFaceGenModelMap();

private:
    BSTHashMap<BSFixedString, NiPointer<Entry>, BSTDefaultScatterTable> Map;
    BSReadWriteLock Lock;
    bool bHasFaceGenData;
};

extern "C" const BSTScatterTableEntry<BSFixedString, NiPointer<BSFaceGenModelMap::Entry>> BSTScatterTableKernel_deadbeef_BSFaceGenModelMap;

// src: PC_PDB_2019 0x14067fec0
BSFaceGenModelMap::BSFaceGenModelMap()
    : Map(&BSTScatterTableKernel_deadbeef_BSFaceGenModelMap), Lock(BSReadWriteLock()), bHasFaceGenData(false)
{
    static_assert(offsetof(BSFaceGenModelMap, Lock) == 0x30, "FaceGen map lock layout");
    static_assert(offsetof(BSFaceGenModelMap, bHasFaceGenData) == 0x38, "FaceGen data flag layout");
}
}   // namespace ns_BSFaceGenModelMap_ctor

// @f4 0x14067ff00  shared/facegen/BSFaceGenModelMap.cpp:33
namespace ns_BSFaceGenModelMap_dtor {
struct BSFaceGenModelMap;

struct BSFaceGenModelMap
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void BSTScatterTableBase_dtor_BSFaceGenModelMap(void*);

void BSFaceGenModelMap_dtor(BSFaceGenModelMap* apArg1)
{
    BSTScatterTableBase_dtor_BSFaceGenModelMap(&apArg1->m8);
}
}   // namespace ns_BSFaceGenModelMap_dtor

// @f4 0x140680a20  shared/facegen/BSFaceGenModelMap.cpp:58
namespace ns_BSFaceGenModelMap_Remove {

struct BSAutoWriteLock
{
    explicit BSAutoWriteLock(BSReadWriteLock* lock) throw() : lock(lock) { lock->LockForWrite(); }
    ~BSAutoWriteLock() throw()
    {
        if (lock)
            lock->UnlockWrite();
    }

    BSReadWriteLock* lock;
};

void BSCRC32_GenerateCRC_uint64(uint32_t& crc, uint64_t data, uint32_t seed) throw();

struct Table
{
    char pad00[0x20];
    void* entries;          // 0x20
    bool BSTScatterTableKernel_ConditionalRemoveAt_BSFaceGenModelMap(void* entries, uint32_t hash, const uint64_t* key, void* out) throw();
};

struct BSFaceGenModelMap
{
    char pad00[8];
    Table table;  // 0x08
    BSReadWriteLock lock;   // 0x30

    bool BSFaceGenModelMap_Remove(const uint64_t* key);
};

bool BSFaceGenModelMap::BSFaceGenModelMap_Remove(const uint64_t* arKey)
{
    BSAutoWriteLock guard(&lock);
    Table* t = &table;
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(hash, *arKey, 0);
    bool out;
    return t->BSTScatterTableKernel_ConditionalRemoveAt_BSFaceGenModelMap(t->entries, hash, arKey, &out);
}
}   // namespace ns_BSFaceGenModelMap_Remove

// @f4 0x140680ab0  bsmain/BSQueuedResourceCollection.h:216
extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_TRI;
void BSResource_Streamer_RescheduleEntry_BSTSmartPointer(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool BSFaceGenModelMap_lambda_944c6d90_operator_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry_BSTSmartPointer(&BSTSingletonSDMBase_pinstanceS_TRI->field_0200, *value, *key);
    }
    return false;
}

// @f4 0x140680b40  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BSFaceGenModelMap_lambda_49cf2494_operator_call {
// Handles a record whose kind field is 0x10000000 or 0x20000000 by passing it to the
// dispatcher's sink, then reports success.

struct Record {
    uint32_t field_00;
    uint32_t field_04;
    uint32_t field_08;
    volatile uint32_t flags;
};

extern Dispatcher* BSTSingletonSDMBase_pinstanceS_TRI;

void BSResource_EntryDBBase_ForceLoadEntry_ModelLoader(DispatchSink* sink, Record* record);

bool BSFaceGenModelMap_lambda_49cf2494_operator_call(void* unused, Record** aHandle) {
    Record* record = *aHandle;
    Dispatcher* dispatcher = BSTSingletonSDMBase_pinstanceS_TRI;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_ModelLoader(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace ns_BSFaceGenModelMap_lambda_49cf2494_operator_call

// @f4 0x140680b90  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BSFaceGenModelMap_lambda_49cf2494_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_TRI;

void BSResource_EntryDBBase_ForceLoadEntry_ModelLoader(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BSFaceGenModelMap_lambda_49cf2494_helper_func_cdecl(ManagedObject* const& aHandle)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_TRI);
    ManagedObject* item = aHandle;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_ModelLoader(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_BSFaceGenModelMap_lambda_49cf2494_helper_func_cdecl

// @f4 0x140680d40  bscore/BSTScatterTable.h:342
namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSFixedString_NiPointer_BSFaceGenModelMap {
struct NiRefObject
{
    virtual ~NiRefObject();
    virtual void DeleteThis();

    long refCount;
};

struct RefPtr
{
    NiRefObject* object;

    RefPtr& operator=(NiRefObject* rhs)
    {
        NiRefObject* old = object;
        if (old != rhs)
        {
            if (rhs)
                _InterlockedIncrement(&rhs->refCount);
            object = rhs;
            if (old && _InterlockedDecrement(&old->refCount) == 0)
                old->DeleteThis();
        }
        return *this;
    }
};

struct HashEntry
{
    unsigned __int64 key;
    NiRefObject* value;
    HashEntry* next;
};

struct HashTable
{
    unsigned int pad0;
    unsigned int capacity;
    unsigned __int64 free;
    HashEntry* eol;

    bool Get(HashEntry* entries, unsigned int hash, const unsigned __int64* key, RefPtr& out);
};

bool HashTable::Get(HashEntry* apTable, unsigned int auiHashValue, const unsigned __int64* aKey, RefPtr& aValue)
{
    HashEntry* found = 0;
    if (apTable)
    {
        HashEntry* entry = &apTable[auiHashValue & (capacity - 1)];
        if (entry && entry->next)
        {
            do
            {
                if (entry->key == *aKey)
                {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != eol);
        }
    }
    bool result = found != 0;
    if (result)
        aValue = found->value;
    return result;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSFixedString_NiPointer_BSFaceGenModelMap

// @f4 0x140680ec0  bscore/BSTScatterTable.h:438
namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_NiPointer_BSFaceGenModelMap {
struct BSFixedString;
extern "C" void BSFixedString_ctor_2(BSFixedString* dst, const BSFixedString* src);

struct BSFixedString {
    void* pData;
    __forceinline BSFixedString(const BSFixedString& o) { BSFixedString_ctor_2(this, &o); }
};

struct NiRefObject {
    virtual ~NiRefObject();
    virtual void DeleteThis();
    volatile long refCount;
};

struct NiPtr {
    NiRefObject* ptr;

    __forceinline NiPtr& operator=(const NiPtr& other) {
        NiRefObject* old = ptr;
        NiRefObject* p = other.ptr;
        if (old != p) {
            if (p) {
                _InterlockedIncrement(&p->refCount);
            }
            ptr = p;
            if (old && _InterlockedDecrement(&old->refCount) == 0) {
                old->DeleteThis();
            }
        }
        return *this;
    }

    __forceinline NiPtr(const NiPtr& other) : ptr(other.ptr) {
        NiRefObject* p = other.ptr;
        if (p) {
            _InterlockedIncrement(&p->refCount);
        }
        ptr = p;
    }
};

struct ScatterEntry;
extern "C" void BSTScatterTableKernel_ConstructEntry_BSFaceGenModelMap(ScatterEntry* dst, ScatterEntry* next, const BSFixedString* key, const NiPtr* value);

struct ScatterEntry {
    BSFixedString key;
    NiPtr value;
    ScatterEntry* next;

    __forceinline ScatterEntry(ScatterEntry* nextEntry, const BSFixedString& newKey, const NiPtr& newValue)
        : key(newKey), value(newValue), next(nextEntry) {}
};

struct ScatterTable;
extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_BSFaceGenModelMap(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_uint64(uint32_t* outHash, void* key, uint32_t seed);

struct ScatterTable {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry* sentinel;
    bool SetAt(ScatterEntry* entries, uint32_t hash, const BSFixedString* key, const NiPtr* value);
};

// src: PC_PDB_2019 0x140680ec0
bool ScatterTable::SetAt(ScatterEntry* entries, uint32_t auiHashValue, const BSFixedString* aKey, const NiPtr* aValue) {
    bool result = false;
    if (entries) {
        ScatterEntry* entry = &entries[auiHashValue & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry(sentinel, *aKey, *aValue);
            --freeCount;
            result = true;
        } else {
            ScatterEntry* cur = entry;
            do {
                if (cur->key.pData == aKey->pData) {
                    cur->value = *aValue;
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);
            if (!result) {
                ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_BSFaceGenModelMap(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC_uint64(&existingHash, entry->key.pData, 0);
                    ScatterEntry* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        BSTScatterTableKernel_ConstructEntry_BSFaceGenModelMap(freeEntry, entry->next, aKey, aValue);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry), entry, sizeof(ScatterEntry));
                        home->next = freeEntry;
                        BSTScatterTableKernel_ConstructEntry_BSFaceGenModelMap(entry, sentinel, aKey, aValue);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_NiPointer_BSFaceGenModelMap

// @f4 0x140681070  bscore/BSTScatterTable.h:1058
namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSFixedString_NiPointer_BSFaceGenModelMap {
// Header of a scatter (open hash) table: only the slot array pointer is used here.
struct ScatterTableHeader20 {
    uint8_t pad00[0x20];  // 00
    void* entries;      // 20  slot array
};

void BSCRC32_GenerateCRC_uint64(uint32_t* result, uint64_t key, uint32_t seed);  // hashes a 64-bit key
bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_NiPointer_BSFaceGenModelMap(ScatterTableHeader20* table, void* entries, uint32_t hash, const uint64_t* key, void* arg1, void* arg2);  // tries to insert
void BSTScatterTableBase_Rehash_BSFaceGenModelMap(ScatterTableHeader20* table);  // grows the table

// The table's hash of a key.
inline uint32_t HashKey(uint64_t key)
{
    uint32_t result;
    BSCRC32_GenerateCRC_uint64(&result, key, 0);
    return result;
}

// src: reasoned name (real name unknown). Hashes the key, then inserts it, growing the table until the insert finds room.
void BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSFixedString_NiPointer_BSFaceGenModelMap(ScatterTableHeader20* table, const uint64_t* aKey, void* aValue, void* arPreviousValue)
{
    const uint32_t hash = HashKey(*aKey);
    while (!BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_NiPointer_BSFaceGenModelMap(table, table->entries, hash, aKey, aValue, arPreviousValue)) {
        BSTScatterTableBase_Rehash_BSFaceGenModelMap(table);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSFixedString_NiPointer_BSFaceGenModelMap

// @f4 0x1406811a0  bscore/BSTScatterTable.h:1611
namespace ns_BSTScatterTableDefaultKVStorage_ctor_BSFaceGenModelMap {
struct BSFixedString;

void BSFixedString_ctor_2(BSFixedString* string, const char* text);

// Interned engine string (BSFixedString).
struct BSFixedString
{
    const char* pData;

    BSFixedString(const char* text) { BSFixedString_ctor_2(this, text); }
};


// Counted pointer: copying takes a reference.
struct RefPointer
{
    RefObject* object;

    RefPointer(const RefPointer& other) : object(other.object) { Attach(other.object); }

    // Takes a reference on the new object and points at it.
    void Attach(RefObject* newObject)
    {
        if (newObject)
            _InterlockedIncrement(&newObject->refCount);
        object = newObject;
    }
};

// A name paired with a counted object.
struct NamedReference
{
    BSFixedString name;
    RefPointer object;  // 0x08

    NamedReference(const char* text, const RefPointer& source) : name(text), object(source) {}

    NamedReference* BSTScatterTableDefaultKVStorage_ctor_BSFaceGenModelMap(const char* text, const RefPointer& source);
};

// Constructor: interns the name and takes a reference on the object.
NamedReference* NamedReference::BSTScatterTableDefaultKVStorage_ctor_BSFaceGenModelMap(const char* aKey, const RefPointer& aValue)
{
    this->NamedReference::NamedReference(aKey, aValue);
    return this;
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_ctor_BSFaceGenModelMap

// @f4 0x1406811e0  bscore/BSTScatterTable.h:70
void BSFixedString_ctor_2(uint64_t, uint64_t);

int64_t BSTScatterTableEntry_ctor_BSFaceGenModelMap(int64_t self,uint64_t apNext,uint64_t aKey,int64_t *aValue)

{
  int64_t value1;

  BSFixedString_ctor_2((uint64_t)(self),(uint64_t)(aKey));
  *(int64_t *)(self + 8) = *aValue;
  value1 = *aValue;
  if (value1 != 0) {
        _InterlockedIncrement((long *)((int *)(value1 + 8)));
  }
  *(int64_t *)(self + 8) = value1;
  *(uint64_t *)(self + 0x10) = apNext;
  return self;
}

// @f4 0x140681300  bscore/BSTScatterTable.h:1024
namespace ns_BSTScatterTableBase_dtor_BSFaceGenModelMap {
struct NiRefObject
{
    virtual void vf0();
    virtual void* vf1();
    int m_uiRefCount;
};

struct Object2
{
    uint8_t pad0[0x8];
    NiRefObject* m8;
    void* m10;
};

struct Object
{
    uint8_t pad0[0x4];
    int m4;
    uint8_t pad8[0x4];
    int mc;
    uint8_t pad10[0x10];
    void* m20;
};

extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void BSTScatterTableKernel_NoOpFunctor_BSFaceGenModelMap(void*, void*);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSFixedString_dtor(void*);

void BSTScatterTableBase_dtor_BSFaceGenModelMap(Object* apArg1)
{
    Object2* pTable = (Object2*)apArg1->m20;
    void* zero = nullptr;
    if (pTable != nullptr)
    {
        uint32_t count = (uint32_t)apArg1->m4;
        if (count != 0)
        {
            do
            {
                --count;
                if (pTable->m10 != zero)
                {
                    BSTScatterTableKernel_NoOpFunctor_BSFaceGenModelMap(pTable, (uint8_t*)pTable + 8);
                    NiRefObject* value = pTable->m8;
                    pTable->m10 = zero;
                    if (value != nullptr)
                    {
                        long refCount = _InterlockedDecrement((long*)&value->m_uiRefCount);
                        if (refCount == 0)
                        {
                            value->vf1();
                        }
                    }
                    BSFixedString_dtor(pTable);
                }
                pTable = (Object2*)((uint8_t*)pTable + 0x18);
            } while (count != 0);
        }
        Object2* block = (Object2*)apArg1->m20;
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, block, 0);
        *(void**)((uint8_t*)apArg1 + 4) = zero;
        apArg1->m20 = zero;
        apArg1->mc = 0;
        return;
    }
    *(void**)((uint8_t*)apArg1 + 4) = zero;
    apArg1->mc = 0;
}
}   // namespace ns_BSTScatterTableBase_dtor_BSFaceGenModelMap

// @f4 0x1406813d0
namespace ns_BSTScatterTableDefaultKVStorage_dtor_BSFaceGenModelMap {
struct Entry
{
    virtual ~Entry();
    virtual void DeleteThis();
    volatile long referenceCount;
};

struct Object
{
    void* dispatch;
    Entry* retained;
};

void BSFixedString_dtor(Object* object);

void BSTScatterTableDefaultKVStorage_dtor_BSFaceGenModelMap(Object* object)
{
    Entry* retained = object->retained;
    if (retained && !_InterlockedDecrement(&retained->referenceCount))
        retained->DeleteThis();
    BSFixedString_dtor(object);
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_dtor_BSFaceGenModelMap

// @f4 0x140681400  bscore/BSTScatterTable.h:73
namespace ns_BSTScatterTableEntry_dtor_BSFaceGenModelMap {
uint64_t BSFixedString_dtor(uint64_t);
class NiRefObject {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke() = 0;
};

uint64_t BSTScatterTableEntry_dtor_BSFaceGenModelMap(uint64_t self)
{
    *reinterpret_cast<uint64_t*>(self + 0x10) = 0;
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(self + 0x8);
    if (value2 == 0) {
        return BSFixedString_dtor(self);
    }
    const uint32_t atomicValue3 = static_cast<uint32_t>(reinterpret_cast<std::atomic<uint32_t>*>(value2 + 0x8)->fetch_sub(1) - 1);
    if (atomicValue3 != 0) {
        return BSFixedString_dtor(self);
    }
    reinterpret_cast<NiRefObject*>(value2)->Invoke();
    return BSFixedString_dtor(self);
}
}   // namespace ns_BSTScatterTableEntry_dtor_BSFaceGenModelMap

// @f4 0x140681480
namespace ns_BSFaceGenModelMap_Entry_dtor {
// The live-object counter every reference-counted engine object updates.
// src: reasoned name (incremented by the constructors, dropped by this
// destructor and by the other NiRefObject-derived destructors)
extern long NiRefObject_ms_uiObjects;

// The engine's base class for reference-counted objects: the vtable at 0, the
// count at 8, and a virtual delete that frees the object.  src: RTTI
// (??_7NiRefObject@@6B@, slots: deleting destructor, DeleteThis)
struct NiRefObject {
    long refCount;  // 0x08

    virtual ~NiRefObject() throw()
    {
        _InterlockedDecrement(&NiRefObject_ms_uiObjects);
    }
    virtual void DeleteThis();
};

// A pointer that drops its reference when it goes away.  src: Fallout 3 /
// New Vegas twin (Gamebryo NiPointer)
struct NiPointer {
    NiRefObject* object;  // 0x00

    ~NiPointer() throw()
    {
        NiRefObject* old = object;
        if (old != 0 && _InterlockedDecrement(&old->refCount) == 0) {
            void** vtbl = *reinterpret_cast<void***>(old);
            reinterpret_cast<void(__fastcall*)(NiRefObject*)>(vtbl[1])(old);
        }
    }
};

namespace BSFaceGenModelMap {

// One map entry of the face-gen model map.  src: RTTI
// (??_7Entry@BSFaceGenModelMap@@6B@)
struct Entry : NiRefObject {
    NiPointer model;  // 0x10
};

// The entry's destructor is implicitly declared; this reference keeps the
// unit's out-of-line copy of it (a stack object makes the compiler emit the
// constructor and the destructor rather than delete them with the code).
inline void TouchEntry()
{
    Entry entry;
    (void)entry;
}

}  // namespace BSFaceGenModelMap

void (*g_touchEntry)() = &BSFaceGenModelMap::TouchEntry;
}   // namespace ns_BSFaceGenModelMap_Entry_dtor

// @f4 0x1406814d0  bscore/BSTScatterTable.h:75
namespace ns_BSTScatterTableEntry_operator_assign_BSFaceGenModelMap {
// Reference-counted object: the count at +8, deletion through the second virtual; DecRefCount returns the new count.
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0) {
			DeleteThis();
		}
		return count;
	}

	volatile long m_refCount;  // 08
};

template <class T>
class NiPointer
{
public:
	void Release()
	{
		if (m_object) {
			m_object->DecRefCount();
		}
	}

	T* m_object;
};
// The base part (one pointer-sized field); BSFixedString_operator_assign copies it from another.
struct CopiedBase814d0
{
	void* unk00;  // 00

	void BSFixedString_operator_assign(const CopiedBase814d0& a_source);
};

// A record over that base: a reference-counted pointer at +8 and a pointer-sized value at +0x10. BSTScatterTableEntry_operator_assign_BSFaceGenModelMap is its
// copy assignment: the base part, the pointer as a counted assignment written out, then the value; returns *this.
struct PointerRecord814d0 : CopiedBase814d0
{
	NiPointer<NiRefObject> m_object;  // 08
	void*                  m_value;   // 10

	PointerRecord814d0& BSTScatterTableEntry_operator_assign_BSFaceGenModelMap(const PointerRecord814d0& a_source);
};

PointerRecord814d0& PointerRecord814d0::BSTScatterTableEntry_operator_assign_BSFaceGenModelMap(const PointerRecord814d0& aRhs)
{
	CopiedBase814d0::BSFixedString_operator_assign(aRhs);
	NiRefObject* old = m_object.m_object;
	NiRefObject* object = aRhs.m_object.m_object;
	if (old != object) {
		if (object) {
			_InterlockedIncrement(&object->m_refCount);
		}
		m_object.m_object = object;
		if (old) {
			old->DecRefCount();
		}
	}
	m_value = aRhs.m_value;
	return *this;
}
}   // namespace ns_BSTScatterTableEntry_operator_assign_BSFaceGenModelMap

// @f4 0x140681530  gamebryo/corelibs/nimain/nismartpointer.h:143
namespace ns_NiPointer_BSFaceGenModel_operator_assign_BSFaceGenModelMap {
// src: REASONED; Retains the new reference before releasing the old one.
OwnedRef** NiPointer_BSFaceGenModel_operator_assign_BSFaceGenModelMap(OwnedRef** destination, OwnedRef* const* arPtr) {
    auto next = *arPtr;
    auto previous = *destination;
    if (previous != next) {
        if (next) {
            _InterlockedIncrement(&next->referenceCount);
        }
        *destination = next;
        if (previous && _InterlockedDecrement(&previous->referenceCount) == 0) {
            previous->OnLastReference();
        }
    }
    return destination;
}
}   // namespace ns_NiPointer_BSFaceGenModel_operator_assign_BSFaceGenModelMap

// @f4 0x140681570  gamebryo/corelibs/nimain/nismartpointer.h:143
// src: REASONED; Retains the new reference before releasing the old one.
OwnedRef** NiPointer_BSFaceGenModelMap_Entry_operator_assign(OwnedRef** destination, OwnedRef* const* source) {
    auto next = *source;
    auto previous = *destination;
    if (previous != next) {
        if (next) {
            _InterlockedIncrement(&next->referenceCount);
        }
        *destination = next;
        if (previous && _InterlockedDecrement(&previous->referenceCount) == 0) {
            previous->OnLastReference();
        }
    }
    return destination;
}

// @f4 0x140681610
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BSFaceGenModelMap {
struct Object;
struct NiRefObject;

struct Object
{
    uint8_t pad0[0x8];
    NiRefObject* m8; // +0x8
    void* m10; // +0x10
};

struct NiRefObject
{
    virtual void vf0();
    virtual void* vf1(int);
    int m8; // +0x8
};


extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);
void* BSFixedString_dtor(void*);

void* BSTScatterTableEntry_scalar_deleting_dtor_BSFaceGenModelMap(Object* apArg1, int apArg2)
{
    apArg1->m10 = 0;
    if (apArg1->m8 != 0)
    {
        NiRefObject* value = apArg1->m8;
        if (_InterlockedDecrement((long*)&apArg1->m8->m8) == 0)
        {
            value->vf1(apArg2);
        }
    }
    BSFixedString_dtor(apArg1);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BSFaceGenModelMap

// @f4 0x140681690
namespace ns_BSFaceGenModelMap_Entry_scalar_deleting_dtor {
struct Entry;
struct BSFaceGenModel;

struct Entry
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    BSFaceGenModel* spModel; // +0x10
};

struct BSFaceGenModel
{
    virtual void vf0();
    virtual void* DeleteThis(int);
    int m_uiRefCount; // +0x8
};


extern int MemoryManager_Instance_uiinitFence;
extern int NiRefObject_ms_uiObjects;
extern unsigned char NiRefObject_vftable[];
extern unsigned char MemoryManager_Instance_cbuffer[];
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);

void* BSFaceGenModelMap_Entry_scalar_deleting_dtor(Entry* apArg1, int apArg2)
{
    if (apArg1->spModel != 0)
    {
        BSFaceGenModel* value = apArg1->spModel;
        if (_InterlockedDecrement((long*)&apArg1->spModel->m_uiRefCount) == 0)
        {
            value->DeleteThis(apArg2);
        }
    }
    apArg1->m0 = NiRefObject_vftable;
    _InterlockedDecrement((long*)&NiRefObject_ms_uiObjects);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_BSFaceGenModelMap_Entry_scalar_deleting_dtor

// @f4 0x140681720  bscore/BSTScatterTable.h:1665
namespace ns_BSTScatterTableHeapAllocator_Allocate_BSFaceGenModelMap {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_BSFaceGenModelMap(ArrayAllocator*, uint32_t auiCount)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    const size_t elementSize = 24;
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, auiCount * elementSize, 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_BSFaceGenModelMap

// @f4 0x1406817f0  bscore/BSTScatterTable.h:209
namespace ns_BSTScatterTableKernel_ConstructEntry_BSFaceGenModelMap {
extern "C" void BSFixedString_ctor_2(void* dst, void* src);

struct Entry {
    uint64_t unk00;
    volatile long refcount;
};

struct Obj {
    uint64_t unk00;
    Entry* ref;
    void* unk10;
};

static __forceinline void SetRef(Entry** dst, Entry** src) {
    Entry* r = *src;
    *dst = r;
    r = *src;
    if (r) {
        _InterlockedIncrement(&r->refcount);
    }
    *dst = r;
}

void BSTScatterTableKernel_ConstructEntry_BSFaceGenModelMap(Obj* apEntry, void* apNext, void* aKey, Entry** aValue) {
    if (!apEntry) {
        return;
    }
    BSFixedString_ctor_2(apEntry, aKey);
    SetRef(&apEntry->ref, aValue);
    apEntry->unk10 = apNext;
}
}   // namespace ns_BSTScatterTableKernel_ConstructEntry_BSFaceGenModelMap

// @f4 0x140681850  bscore/BSTScatterTable.h:1666
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_BSFaceGenModelMap(void*, void* block)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
}

// @f4 0x140681890  bscore/BSTScatterTable.h:211
namespace ns_BSTScatterTableKernel_DestructEntry_BSFaceGenModelMap {
extern "C" void BSFixedString_dtor(void* self);

struct BSTScatterTableEntry_dtor_BSFaceGenModelMap_Struct
{
    uint64_t unk00;
    void* unk08;
    uint64_t unk10;
};

extern "C" void BSTScatterTableKernel_DestructEntry_BSFaceGenModelMap(BSTScatterTableEntry_dtor_BSFaceGenModelMap_Struct* apEntry)
{
    apEntry->unk10 = 0;
    void* p = apEntry->unk08;
    if (p != nullptr) {
        long* refcount = reinterpret_cast<long*>(reinterpret_cast<uint8_t*>(p) + 8);
        if (_InterlockedDecrement(refcount) == 0) {
            void** vtable = *reinterpret_cast<void***>(p);
            reinterpret_cast<void(*)(void*)>(vtable[1])(p);
        }
    }
    BSFixedString_dtor(apEntry);
}
}   // namespace ns_BSTScatterTableKernel_DestructEntry_BSFaceGenModelMap

// @f4 0x140681930  bscore/bsthashmap.h:211
namespace ns_BSTHashMapBase_GetAt_BSFaceGenModelMap {
struct FaceGenKey;
struct FaceGenResource;

struct FaceGenCacheEntry
{
    const FaceGenKey* key;
    FaceGenResource* resource;
    FaceGenCacheEntry* next;
};

struct FaceGenCacheTable
{
    uint32_t minimumCapacity;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t nextFreeIndex;
    FaceGenCacheEntry* endOfChain;
    void* allocator;
    FaceGenCacheEntry* entries;
};

struct FaceGenCache
{
    const void* vtable;
    FaceGenCacheTable table;
};

void BSCRC32_GenerateCRC_uint64(uint32_t* hash, const FaceGenKey* key, uint32_t seed);
bool BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSFixedString_NiPointer_BSFaceGenModelMap(FaceGenCacheTable* table, FaceGenCacheEntry* entries, uint32_t hash,
                   const FaceGenKey* const& key, FaceGenResource** resource);

inline uint32_t HashFaceGenKey(const FaceGenKey* key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, key, 0);
    return hash;
}

bool BSTHashMapBase_GetAt_BSFaceGenModelMap(FaceGenCache* cache, const FaceGenKey* const& aKey, FaceGenResource** aValue)
{
    FaceGenCacheTable& table = cache->table;
    const uint32_t hash = HashFaceGenKey(aKey);
    return BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSFixedString_NiPointer_BSFaceGenModelMap(&table, table.entries, hash, aKey, aValue);
}
}   // namespace ns_BSTHashMapBase_GetAt_BSFaceGenModelMap

// @f4 0x140681990  bscore/BSTScatterTable.h:301
namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSFixedString_NiPointer_BSFaceGenModelMap_2 {
// One slot of a scatter (open hash) table holding 16-byte key/value pairs; next is the chain link.
struct ScatterEntry24 {
    uint64_t key;          // 00
    uint64_t value;        // 08
    ScatterEntry24* next;  // 10  NULL = free slot; the table's sentinel ends a chain
};

// Header of the table (only the members these functions touch).
struct ScatterTable24 {
    uint32_t pad00;            // 00
    uint32_t capacity;         // 04  power of two
    uint32_t freeCount;        // 08
    uint32_t freeIndex;        // 0C  where the search for a free slot resumes
    ScatterEntry24* sentinel;  // 10  end-of-chain marker
};

// The slot a hash maps to.
inline ScatterEntry24* SlotFor(const ScatterTable24* table, ScatterEntry24* entries, uint32_t hash)
{
    return &entries[hash & (table->capacity - 1)];
}

// src: reasoned name. Looks up key in the chain for hash; returns its entry, or NULL.
ScatterEntry24* BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSFixedString_NiPointer_BSFaceGenModelMap_2(ScatterTable24* table, ScatterEntry24* apTable, uint32_t aHashValue, const uint64_t* aKey)
{
    ScatterEntry24* result = NULL;
    if (apTable) {
        ScatterEntry24* entry = SlotFor(table, apTable, aHashValue);
        if (entry && entry->next) {
            do {
                if (entry->key == *aKey) {
                    result = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != table->sentinel);
        }
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSFixedString_NiPointer_BSFaceGenModelMap_2

// @f4 0x1406819f0  bscore/BSTScatterTable.h:1133
namespace ns_BSTScatterTableBase_GetAtImpl_BSFaceGenModelMap {
// BSTScatterTableBase_GetAtImpl_BSFaceGenModelMap: hash a 64-bit key, then look its owner up in a table.
// Callees: BSCRC32_GenerateCRC_uint64 (hash), BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSFixedString_NiPointer_BSFaceGenModelMap (table lookup).
struct TargetObj {
    char pad[0x20];
    void* table;
};

extern "C" {
uint32_t BSCRC32_GenerateCRC_uint64(uint32_t* out, uint64_t value, uint32_t seed);
bool BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSFixedString_NiPointer_BSFaceGenModelMap(TargetObj* obj, void* table, uint32_t hash, void* key, void** value);
}

void BSTScatterTableBase_GetAtImpl_BSFaceGenModelMap(TargetObj* self, void* aKey, void** aValue) {
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *(uint64_t*)aKey, 0);
    BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSFixedString_NiPointer_BSFaceGenModelMap(self, self->table, hash, aKey, aValue);
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_BSFaceGenModelMap

// @f4 0x140681a50  bscore/BSTScatterTable.h:236
namespace ns_BSTScatterTableKernel_GetNewEntry_BSFaceGenModelMap {
// One slot of a scatter (open hash) table holding 16-byte key/value pairs; next is the chain link.
struct ScatterEntry24 {
    uint64_t key;          // 00
    uint64_t value;        // 08
    ScatterEntry24* next;  // 10  NULL = free slot; the table's sentinel ends a chain
};

// Header of the table (only the members these functions touch).
struct ScatterTable24 {
    uint32_t pad00;            // 00
    uint32_t capacity;         // 04  power of two
    uint32_t freeCount;        // 08
    uint32_t freeIndex;        // 0C  where the search for a free slot resumes
    ScatterEntry24* sentinel;  // 10  end-of-chain marker
};

// src: reasoned name. Finds a free slot by walking down from the last one handed out, and counts it as used.
ScatterEntry24* BSTScatterTableKernel_GetNewEntry_BSFaceGenModelMap(ScatterTable24* table, ScatterEntry24* apTable)
{
    ScatterEntry24* result = NULL;
    const uint32_t freeCount = table->freeCount;
    if (freeCount) {
        const uint32_t mask = table->capacity - 1;
        do {
            table->freeIndex = (table->freeIndex - 1) & mask;
            ScatterEntry24* entry = &apTable[table->freeIndex];
            if (!entry->next) {
                result = entry;
            }
        } while (!result);
        table->freeCount = freeCount - 1;
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_BSFaceGenModelMap

// @f4 0x140681ba0  bscore/BSTScatterTable.h:148
namespace ns_BSTScatterTableKernel_NoOpFunctor_BSFaceGenModelMap {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_BSFaceGenModelMap()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_BSFaceGenModelMap

// @f4 0x140681bb0  bscore/BSTScatterTable.h:163
extern void* BSTScatterTableKernel_deadbeef_BSFaceGenModelMap;

// src: reasoned name (a global accessor; its real name is not known yet). Returns the address of global 0x1437340b0.
void* BSTScatterTableKernel_QTerminatorAddr_BSFaceGenModelMap()
{
    return &BSTScatterTableKernel_deadbeef_BSFaceGenModelMap;
}

// @f4 0x140681bc0  bscore/BSTScatterTable.h:916
namespace ns_BSTScatterTableBase_Rehash_BSFaceGenModelMap {
// src: modding community
struct MemoryManager;
// src: reasoned
extern "C" void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
// src: reasoned
extern "C" void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
// src: reasoned
extern "C" void MemoryManager_Deallocate(MemoryManager* manager, void* ptr, bool aligned);
// src: reasoned
extern "C" void BSCRC32_GenerateCRC_uint64(uint32_t* outHash, uint64_t key, uint32_t seed);

// src: reasoned
extern "C" MemoryManager MemoryManager_Instance_cbuffer;
// src: reasoned
extern "C" uint32_t MemoryManager_Instance_uiinitFence;

// src: modding community
struct MemoryManager {
    static MemoryManager* GetSingleton() {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return &MemoryManager_Instance_cbuffer;
    }
};

// src: modding community
struct BSTScatterTable;
// src: reasoned
extern "C" void BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_NiPointer_BSFaceGenModelMap_2(
    BSTScatterTable* table,
    ScatterEntry* entries,
    uint32_t hash,
    ScatterEntry* sourceEntry);

// BSTScatterTable  // src: modding community
struct BSTScatterTable {
    uint32_t tableFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFree;
    const ScatterEntry* sentinel;
    uint64_t allocatorTag;
    ScatterEntry* entries;

    // BSTScatterTable<uint64_t, uint64_t>::Grow instantiation; exact owner unverified
    void BSTScatterTableBase_Rehash_BSFaceGenModelMap();
};

void BSTScatterTable::BSTScatterTableBase_Rehash_BSFaceGenModelMap() {
    uint32_t oldCapacity = capacity;
    ScatterEntry* oldEntries = entries;
    uint32_t newCapacity = (oldCapacity != 0) ? (oldCapacity * 2) : 8;

    ScatterEntry* newEntries = static_cast<ScatterEntry*>(
        MemoryManager_Allocate(
            MemoryManager::GetSingleton(),
            static_cast<size_t>(newCapacity) * sizeof(ScatterEntry),
            0,
            false));
    capacity = newCapacity;
    freeCount = newCapacity;
    entries = newEntries;
    lastFree = newCapacity;

    if (newEntries) {
        ScatterEntry* cur = newEntries;
        for (uint32_t count = newCapacity; count != 0; --count) {
            cur->next = nullptr;
            ++cur;
        }
    }

    if (oldEntries) {
        ScatterEntry* entry = oldEntries;
        uint32_t remaining = oldCapacity;
        while (remaining != 0) {
            --remaining;
            if (entry->next != nullptr) {
                uint32_t hash;
                BSCRC32_GenerateCRC_uint64(&hash, entry->key, 0);
                BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_NiPointer_BSFaceGenModelMap_2(this, entries, hash, entry);
            }
            ++entry;
        }
        MemoryManager_Deallocate(MemoryManager::GetSingleton(), oldEntries, false);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_BSFaceGenModelMap

// @f4 0x140681cf0  bscore/bsthashmap.h:238
namespace ns_BSTHashMapBase_Remove_BSFaceGenModelMap {
struct UnkTable
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* unk20;
};

struct UnkOwner
{
    uint64_t unk00;
    UnkTable table;
};

void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t seed);
void BSTScatterTableKernel_ConditionalRemoveAt_BSFaceGenModelMap(UnkTable* table, void* entries, uint32_t hash, uint64_t* key, bool* result);

void BSTHashMapBase_Remove_BSFaceGenModelMap(UnkOwner* owner, uint64_t* aKey)
{
    UnkTable* table = &owner->table;
    uint32_t hash;
    bool result;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    BSTScatterTableKernel_ConditionalRemoveAt_BSFaceGenModelMap(table, table->unk20, hash, aKey, &result);
}
}   // namespace ns_BSTHashMapBase_Remove_BSFaceGenModelMap

// @f4 0x140681d40  bscore/BSTScatterTable.h:691
namespace ns_BSTScatterTableKernel_Remove_BSFaceGenModelMap {
uintptr_t BSTScatterTableKernel_ConditionalRemoveAt_BSFaceGenModelMap(void* self, void* a, void* b, void* c, void* scratch);

uintptr_t BSTScatterTableKernel_Remove_BSFaceGenModelMap(void* self, void* apTable, void* auiHashValue, void* aKey)
{
    uintptr_t functor[1];
    return BSTScatterTableKernel_ConditionalRemoveAt_BSFaceGenModelMap(self, apTable, auiHashValue, aKey, functor);
}
}   // namespace ns_BSTScatterTableKernel_Remove_BSFaceGenModelMap

// @f4 0x140681d60  bscore/bsthashmap.h:410
void BSTScatterTableBase_RemoveAtImpl_BSFaceGenModelMap(void*, void*);

void* BSTHashMapBase_RemoveAt_BSFaceGenModelMap(void* apArg1, void* apArg2)
{
    BSTScatterTableBase_RemoveAtImpl_BSFaceGenModelMap(reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(apArg1) + 8), apArg2);
    return apArg2;
}

// @f4 0x140681d80  bscore/BSTScatterTable.h:1442
namespace ns_BSTScatterTableBase_RemoveAtImpl_BSFaceGenModelMap {
// Reference-counted object: vtable, then the count; slot 1 deletes it.
struct NiRefObject {
    virtual ~NiRefObject();
    virtual void DeleteThis();
    long m_uiRefCount;
};

struct StringKey {
    const char* data;
};

// One slot of the scatter table: key, value, chain link (null = slot free).
struct ScatterEntry {
    StringKey key;
    NiRefObject* value;
    ScatterEntry* next;
};

struct ScatterTable {
    unsigned int pad00;
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int lastFree;
    ScatterEntry* sentinel;
    void* allocator;
    ScatterEntry* entries;
};

struct ScatterIterator {
    ScatterEntry* current;
    ScatterEntry* end;
};

// First used slot at or after entry, or the iterator's end when there is none.
inline ScatterEntry* ScatterTable_SkipFree(ScatterEntry* entry, ScatterIterator* where)
{
    while (entry < where->end && entry->next == 0 && (++entry, entry >= (ScatterEntry*)0)) {
    }
    return entry;
}

void BSCRC32_GenerateCRC_uint64(unsigned int* hash, const char* data, unsigned int seed);
void BSTScatterTableEntry_operator_assign_BSFaceGenModelMap(ScatterEntry* dest, ScatterEntry* source);
void BSFixedString_dtor(StringKey* key);

// Removes the entry an iterator points at and returns an iterator to the next used slot.
// src: reasoned name (scatter-table erase by iterator: unlinks the entry, releases its value and key)
ScatterIterator* ScatterTable_Erase(ScatterTable* table, ScatterIterator* result, ScatterIterator* aWhere)
{
    ScatterEntry* entry = aWhere->current;
    if (entry) {
        ScatterEntry* next = entry->next;
        if (next) {
            if (next == table->sentinel) {
                unsigned int hash;
                BSCRC32_GenerateCRC_uint64(&hash, entry->key.data, 0);
                ScatterEntry* bucket = &table->entries[hash & (table->capacity - 1)];
                if (bucket != entry) {
                    while (bucket->next != entry) {
                        bucket = bucket->next;
                    }
                    bucket->next = table->sentinel;
                }
                next = entry;
                ++entry;
            } else {
                BSTScatterTableEntry_operator_assign_BSFaceGenModelMap(entry, next);
                if (next < entry) {
                    ++entry;
                }
            }
            NiRefObject* value = next->value;
            next->next = 0;
            if (value && _InterlockedDecrement(&value->m_uiRefCount) == 0) {
                value->DeleteThis();
            }
            BSFixedString_dtor(&next->key);
            ++table->freeCount;
        }
        entry = ScatterTable_SkipFree(entry, aWhere);
    }
    result->end = aWhere->end;
    result->current = entry;
    return result;
}
}   // namespace ns_BSTScatterTableBase_RemoveAtImpl_BSFaceGenModelMap

// @f4 0x140681e80  bscore/BSTScatterTable.h:1159
namespace ns_BSTScatterTableBase_RemoveImpl_BSFaceGenModelMap {
void BSCRC32_GenerateCRC_uint64(uint32_t* a_hash, void* a_key, uint32_t a_seed);
bool BSTScatterTableKernel_ConditionalRemoveAt_BSFaceGenModelMap(HashMap* a_map, void* a_entries, uint32_t a_hash, void** a_key, bool* a_result);

bool BSTScatterTableBase_RemoveImpl_BSFaceGenModelMap(HashMap* a_map, void** aKey)
{
	uint32_t hash;
	bool result;
	BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
	return BSTScatterTableKernel_ConditionalRemoveAt_BSFaceGenModelMap(a_map, a_map->entries, hash, aKey, &result);
}
}   // namespace ns_BSTScatterTableBase_RemoveImpl_BSFaceGenModelMap

// @f4 0x140681ed0  bscore/BSTScatterTable.h:1621
namespace ns_BSTScatterTableDefaultKVStorage_Set_BSFixedString_NiPointer_BSFaceGenModelMap_BSFaceGenModelMap {
// Reference-counted object: the count at +8, deletion through the second virtual; DecRefCount returns the new count.
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0) {
			DeleteThis();
		}
		return count;
	}

	volatile long m_refCount;  // 08
};

template <class T>
class NiPointer
{
public:
	void Release()
	{
		if (m_object) {
			m_object->DecRefCount();
		}
	}

	T* m_object;
};
// The base part (one pointer-sized field); BSFixedString_operator_assign copies it from another.
struct CopiedBase81ed0
{
	void* unk00;  // 00

	void BSFixedString_operator_assign(const CopiedBase81ed0& a_source);
};

// A record over that base with a reference-counted pointer at +8. BSTScatterTableDefaultKVStorage_Set_BSFixedString_NiPointer_BSFaceGenModelMap_BSFaceGenModelMap copies the base part, then the pointer
// as a counted assignment written out.
struct PointerRecord81ed0 : CopiedBase81ed0
{
	NiPointer<NiRefObject> m_object;  // 08

	void BSTScatterTableDefaultKVStorage_Set_BSFixedString_NiPointer_BSFaceGenModelMap_BSFaceGenModelMap(const PointerRecord81ed0& a_source);
};

void PointerRecord81ed0::BSTScatterTableDefaultKVStorage_Set_BSFixedString_NiPointer_BSFaceGenModelMap_BSFaceGenModelMap(const PointerRecord81ed0& aRhs)
{
	CopiedBase81ed0::BSFixedString_operator_assign(aRhs);
	NiRefObject* old = m_object.m_object;
	NiRefObject* object = aRhs.m_object.m_object;
	if (old != object) {
		if (object) {
			_InterlockedIncrement(&object->m_refCount);
		}
		m_object.m_object = object;
		if (old) {
			old->DecRefCount();
		}
	}
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_Set_BSFixedString_NiPointer_BSFaceGenModelMap_BSFaceGenModelMap

// @f4 0x140681f20  bscore/BSTScatterTable.h:1619
namespace ns_BSTScatterTableDefaultKVStorage_Set_BSFixedString_NiPointer_BSFaceGenModelMap_BSFaceGenModelMap_2 {
// Reference-counted object: the count at +8, deletion through the second virtual; DecRefCount returns the new count.
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0) {
			DeleteThis();
		}
		return count;
	}

	volatile long m_refCount;  // 08
};

template <class T>
class NiPointer
{
public:
	void Release()
	{
		if (m_object) {
			m_object->DecRefCount();
		}
	}

	T* m_object;
};
// The base part (one pointer-sized field); BSFixedString_operator_assign copies it from another.
struct BSFixedString
{
	void* pData;  // 00

	void BSFixedString_operator_assign(const BSFixedString& a_source);
};

// A record over that base with a reference-counted pointer at +8. BSTScatterTableDefaultKVStorage_Set_BSFixedString_NiPointer_BSFaceGenModelMap_BSFaceGenModelMap_2 copies the base part from one source
// and takes the pointer from another (a counted assignment written out).
struct PointerRecord81f20 : BSFixedString
{
	NiPointer<NiRefObject> m_object;  // 08

	void BSTScatterTableDefaultKVStorage_Set_BSFixedString_NiPointer_BSFaceGenModelMap_BSFaceGenModelMap_2(const BSFixedString& a_base, const NiPointer<NiRefObject>& a_object);
};

void PointerRecord81f20::BSTScatterTableDefaultKVStorage_Set_BSFixedString_NiPointer_BSFaceGenModelMap_BSFaceGenModelMap_2(const BSFixedString& aKey, const NiPointer<NiRefObject>& aValue)
{
	BSFixedString::BSFixedString_operator_assign(aKey);
	NiRefObject* old = m_object.m_object;
	NiRefObject* object = aValue.m_object;
	if (old != object) {
		if (object) {
			_InterlockedIncrement(&object->m_refCount);
		}
		m_object.m_object = object;
		if (old) {
			old->DecRefCount();
		}
	}
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_Set_BSFixedString_NiPointer_BSFaceGenModelMap_BSFaceGenModelMap_2

// @f4 0x140681f80  bscore/BSTScatterTable.h:370
extern HashEntry* BSTScatterTableKernel_GetNewEntry_BSFaceGenModelMap(HashTable* table, HashEntry* entries);
extern void BSCRC32_GenerateCRC_uint64(uint32_t* result, uint64_t key, uint32_t seed);

bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_NiPointer_BSFaceGenModelMap_2(HashTable* table, HashEntry* entries, uint32_t hash, const HashEntry* entry)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), entry, sizeof(*entry));
            bucket->next = table->chainEnd;
            --table->freeCount;
        } else {
            HashEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_BSFaceGenModelMap(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC_uint64(&residentHash, bucket->key, 0);
            HashEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), entry, sizeof(*entry));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket)
                    home = home->next;
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), entry, sizeof(*entry));
                bucket->next = table->chainEnd;
            }
        }
        inserted = true;
    }
    return inserted;
}

// @f4 0x1406820d0  bscore/BSTScatterTable.h:1077
namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSFixedString_NiPointer_BSFaceGenModelMap_2 {
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_NiPointer_BSFaceGenModelMap(HashMap* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash_BSFaceGenModelMap(HashMap* map);

void BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSFixedString_NiPointer_BSFaceGenModelMap_2(HashMap* map, void** aKey, void** aValue)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_NiPointer_BSFaceGenModelMap(map, map->entries, keyHash, aKey, aValue, &result))
        BSTScatterTableBase_Rehash_BSFaceGenModelMap(map);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSFixedString_NiPointer_BSFaceGenModelMap_2
