// Functions of game/ai/AttractionObjectLOS in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <xmmintrin.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <windows.h>
#include <string.h>
#include "MemoryManager.h"
#include <new>
#include "BSFixedString.h"
#include "NiPoint3.h"
#include <stdint.h>
#include "shared/AlwaysMatch.h"
#include "shared/HashMap.h"
#include "shared/ManagedObject.h"
#include "shared/Member38_Object.h"
#include "shared/NiPtrElem.h"
#include "shared/NiRefObj.h"
#include "shared/OwnedRef.h"
#include "shared/RefBase.h"
#include "shared/RegistryHost.h"
#include "shared/RegistryKey.h"
#include "shared/RemovedEntry.h"
#include "shared/ScatterEntry.h"
#include "shared/ScatterTable.h"
#include "shared/TableEntry.h"
#include "hkcdRay.h"
#include "types/hknpRayCastQuery.h"

// @f4 0x140834e20  bsmain/BSQueuedResourceCollection.h:216
namespace ns_AttractionObjectLOS_lambda_3917b636_operator_call {
class RegistryItem;

extern RegistryHost* BSTSingletonSDMBase_pinstanceS_BSModelDB;  // the host singleton

void BSResource_Streamer_RescheduleEntry_NiNode(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool AttractionObjectLOS_lambda_3917b636_operator_call(const RegistryKey* key, RegistryItem* const& aHandle)
{
    RegistryItem* entry = aHandle;
    if (entry) {
        BSResource_Streamer_RescheduleEntry_NiNode(BSTSingletonSDMBase_pinstanceS_BSModelDB->table, entry, key->id);
    }
    return false;
}
}   // namespace ns_AttractionObjectLOS_lambda_3917b636_operator_call

// @f4 0x140834e70  bsmain/BSQueuedResourceCollection.h:251
namespace ns_AttractionObjectLOS_lambda_4b841932_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool AttractionObjectLOS_lambda_4b841932_operator_call(void* context, ManagedObject* const& aHandle)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSModelDB);
    ManagedObject* item = aHandle;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_AttractionObjectLOS_lambda_4b841932_operator_call

// @f4 0x140834ec0  game/ai/AttractionObjectLOS.cpp:70
namespace ns_AttractionObjectLOSManager_ctor {
class AttractionObjectLOSManager;
extern AttractionObjectLOSManager* BSTSingletonSDMBase_pinstanceS_AttractionObjectLOSManager;
extern unsigned char BSTScatterTableKernel_deadbeef_AttractionObjectLOSUtils;
struct AttractionCacheEntry;
struct AttractionCacheMap
{
    unsigned char mapTraits[8];
    unsigned char tableTraits[4];
    unsigned int uiSize, uiFree, uiLastFree;
    void* pTerminator;
    unsigned char allocator[8];
    AttractionCacheEntry* pTable;
    AttractionCacheMap() : uiSize(0), uiFree(0), uiLastFree(0), pTerminator(&BSTScatterTableKernel_deadbeef_AttractionObjectLOSUtils), pTable(0) {}
};
extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator*);
extern void BSTArrayBase_ctor(BSTArrayBase*);
struct ConstructedHeapAllocator : BSTArrayHeapAllocator { ConstructedHeapAllocator() { BSTArrayHeapAllocator_ctor(this); } };
struct ConstructedArrayBase : BSTArrayBase { ConstructedArrayBase() { BSTArrayBase_ctor(this); } };
struct AttractionCacheArray : ConstructedHeapAllocator, ConstructedArrayBase {};
struct ConstructedSpinLock : BSSpinLock { ConstructedSpinLock() { owningThread=0;lockCount=0; } };
struct AttractionSingleton
{
    unsigned char storage;
    AttractionSingleton() { BSTSingletonSDMBase_pinstanceS_AttractionObjectLOSManager = reinterpret_cast<AttractionObjectLOSManager*>(this); }
};
class AttractionObjectLOSManager : public AttractionSingleton
{
    AttractionCacheMap CachedAttractionObjectLOSMap;
    AttractionCacheArray QueuedCachedAttractionObjectLOSArray;
    ConstructedSpinLock AttractionObjectLOSQueueLock;
public:
    AttractionObjectLOSManager();
    void Clear();
};
// src: PC_PDB_2019 0x140834ec0
AttractionObjectLOSManager::AttractionObjectLOSManager() : AttractionObjectLOSQueueLock(ConstructedSpinLock()) { Clear(); }
}   // namespace ns_AttractionObjectLOSManager_ctor

// @f4 0x140834f30  game/ai/AttractionObjectLOS.cpp:76
namespace ns_AttractionObjectLOSManager_dtor {
struct AttractionObjectLOSManager;

struct Member10_Object
{
	char data[0x28];
};

struct AttractionObjectLOSManager
{
	char pad00[0x10];
	Member10_Object k10;
	Member38_Object k38;
};

extern unsigned __int64 BSTSingletonSDMBase_pinstanceS_AttractionObjectLOSManager;
void AttractionObjectLOSManager_Clear();
unsigned __int64 BSTArray_dtor_AttractionObjectLOSUtils(void*);
unsigned __int64 BSTScatterTableBase_dtor_AttractionObjectLOSUtils(void*);

void AttractionObjectLOSManager_dtor(AttractionObjectLOSManager* apThis)
{
	AttractionObjectLOSManager_Clear();
	unsigned __int64 k382 = BSTArray_dtor_AttractionObjectLOSUtils(&apThis->k38);
	unsigned __int64 v0 = k382;
	unsigned __int64 k102 = BSTScatterTableBase_dtor_AttractionObjectLOSUtils(&apThis->k10);
	unsigned __int64 v1 = k102;
	BSTSingletonSDMBase_pinstanceS_AttractionObjectLOSManager = 0;
}
}   // namespace ns_AttractionObjectLOSManager_dtor

// @f4 0x140834f70  game/ai/AttractionObjectLOS.cpp:82
namespace ns_AttractionObjectLOSManager_Clear {
extern "C" {
    extern uint32_t AttractMapLock;
    extern uint32_t AttractMapLock_uiLockCount;
}

struct NiRefObject
{
    virtual void unk00() = 0;
    virtual void DeleteThis() = 0;
    long m_uiRefCount;
};

struct TargetEntry
{
    uint64_t unk00;
    NiRefObject* ref;
    uint64_t handle;
};

// src: PC_PDB_2019 0x140834f70
class AttractionObjectLOSManager
{
public:
    void Clear();

    uint8_t unk00[0x14];
    uint32_t count;
    uint32_t count18;
    uint32_t count1c;
    uint8_t unk20[0x10];
    TargetEntry* entries;
    BSTArrayHeapAllocator items;
    uint32_t itemCount;
    uint32_t unk4c;
    BSSpinLock lock;
};

extern "C" void BSTScatterTableKernel_NoOpFunctor_AttractionObjectLOSUtils(TargetEntry* entry, NiRefObject** ref);

static inline void ReleaseRef(NiRefObject* ref)
{
    if (ref) {
        uint32_t newRefCount = (uint32_t)_InterlockedDecrement(&ref->m_uiRefCount);
        if (newRefCount == 0)
            ref->DeleteThis();
    }
}

void AttractionObjectLOSManager::Clear()
{
    this->lock.Lock();

    NiRefObject** items = static_cast<NiRefObject**>(this->items.data);
    if (items)
    {
        uint32_t count = this->itemCount;
        if (count)
        {
            for (uint64_t index = count; index != 0; --index)
            {
                ReleaseRef(*items);
                ++items;
            }
        }
        this->items.Deallocate();
        this->itemCount = 0;
    }
    this->lock.Unlock();

    uint32_t threadId = GetCurrentThreadId();
    if (AttractMapLock == threadId)
    {
        _InterlockedIncrement((long*)&AttractMapLock_uiLockCount);
    }
    else
    {
        uint32_t spinCount = 0;
        while (_InterlockedCompareExchange((long*)&AttractMapLock_uiLockCount, 1, 0) != 0)
        {
            if (spinCount < 10000)
            {
                ++spinCount;
                Sleep(0);
            }
            else
            {
                Sleep(1);
            }
        }
        AttractMapLock = threadId;
        _mm_mfence();
    }

    TargetEntry* entry = this->entries;
    if (entry)
    {
        uint32_t count = this->count;
        while (count)
        {
            --count;
            if (entry->handle)
            {
                BSTScatterTableKernel_NoOpFunctor_AttractionObjectLOSUtils(entry, &entry->ref);
                NiRefObject* ref = entry->ref;
                entry->handle = 0;
                ReleaseRef(ref);
            }
            ++entry;
        }
    }
    else
    {
        this->count = 0;
    }
    this->count18 = this->count;
    this->count1c = this->count;

    uint32_t lockCount = AttractMapLock_uiLockCount;
    uint32_t remaining = lockCount - 1;
    if (remaining == 0)
    {
        AttractMapLock = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&AttractMapLock_uiLockCount, 0, lockCount);
    }
    else
    {
        _InterlockedDecrement((long*)&AttractMapLock_uiLockCount);
    }
}
}   // namespace ns_AttractionObjectLOSManager_Clear

// @f4 0x140835af0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_AttractionObjectLOS_lambda_81dd6ffd_operator_call {
class RegistryItem;

extern RegistryHost* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;  // the host singleton

void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool AttractionObjectLOS_lambda_81dd6ffd_operator_call(const RegistryKey* key, RegistryItem* const& aHandle)
{
    RegistryItem* entry = aHandle;
    if (entry) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB->table, entry, key->id);
    }
    return false;
}
}   // namespace ns_AttractionObjectLOS_lambda_81dd6ffd_operator_call

// @f4 0x140835b70  bsmain/BSQueuedResourceCollection.h:216
namespace ns_AttractionObjectLOS_lambda_248191de_operator_call {
class RegistryItem;

extern RegistryHost* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;  // the host singleton

void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool AttractionObjectLOS_lambda_248191de_operator_call(const RegistryKey* key, RegistryItem* const& aHandle)
{
    RegistryItem* entry = aHandle;
    if (entry) {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB->table, entry, key->id);
    }
    return false;
}
}   // namespace ns_AttractionObjectLOS_lambda_248191de_operator_call

// @f4 0x140835c00  bsmain/BSQueuedResourceCollection.h:251
namespace ns_AttractionObjectLOS_lambda_9182a2a1_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* context, void* entry);

bool AttractionObjectLOS_lambda_9182a2a1_operator_call(void*, void* aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_AttractionObjectLOS_lambda_9182a2a1_operator_call

// @f4 0x140835c20  bsmain/BSQueuedResourceCollection.h:251
namespace ns_AttractionObjectLOS_lambda_9182a2a1_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool AttractionObjectLOS_lambda_9182a2a1_helper_func_cdecl(void* const& aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_AttractionObjectLOS_lambda_9182a2a1_helper_func_cdecl

// @f4 0x140835c70  bsmain/BSQueuedResourceCollection.h:251
namespace ns_AttractionObjectLOS_lambda_21799a7c_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool AttractionObjectLOS_lambda_21799a7c_operator_call(void* context, ManagedObject* const& aHandle)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB);
    ManagedObject* item = aHandle;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_AttractionObjectLOS_lambda_21799a7c_operator_call

// @f4 0x140835cc0  bsmain/BSQueuedResourceCollection.h:251
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool AttractionObjectLOS_lambda_21799a7c_helper_func_cdecl(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}

// @f4 0x140835d60  bscore/BSTScatterTable.h:606
namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_AttractionObjectLOSUtils {
struct NiRefObject {
    virtual ~NiRefObject();
    virtual void DeleteThis();
    volatile long refCount;
};

struct NiPtr {
    NiRefObject* ptr;

    __forceinline ~NiPtr() {
        NiRefObject* p = ptr;
        if (p) {
            long c = _InterlockedExchangeAdd(&p->refCount, -1) - 1;
            if (c == 0) {
                p->DeleteThis();
            }
        }
    }

};

struct ScatterEntry {
    uint64_t key;
    NiPtr value;
    ScatterEntry* next;

    __forceinline ~ScatterEntry() {
        next = 0;
    }
};

struct ScatterTable {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry* sentinel;

    bool ConditionalRemoveAt(ScatterEntry* entries, uint32_t hash, const uint64_t* key, AlwaysMatch* pred);
};

// src: PC_PDB_2019 0x140835d60
bool ScatterTable::ConditionalRemoveAt(ScatterEntry* apTable, uint32_t auiHashValue, const uint64_t* arKey, AlwaysMatch* arFunctor) {
    bool removed = false;
    if (apTable) {
        ScatterEntry* cur = &apTable[auiHashValue & (capacity - 1)];
        if (cur->next) {
            ScatterEntry* prev = 0;
            do {
                if (cur->key == *arKey) {
                    ScatterEntry* next = cur->next;
                    removed = true;
                    if (next == sentinel) {
                        if (prev) {
                            prev->next = sentinel;
                        }
                        cur->~ScatterEntry();
                    } else {
                        cur->~ScatterEntry();
                        memcpy_s(cur, sizeof(ScatterEntry), next, sizeof(ScatterEntry));
                        next->next = 0;
                    }
                    ++freeCount;
                } else {
                    prev = cur;
                    cur = cur->next;
                }
            } while (!removed && cur != sentinel);
        }
    }
    return removed;
}
}   // namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_AttractionObjectLOSUtils

// @f4 0x140835ec0  bscore/BSTScatterTable.h:342
namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_uint64_NiPointer_AttractionObjectLOS {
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
}   // namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_uint64_NiPointer_AttractionObjectLOS

// @f4 0x140835f60  bscore/BSTScatterTable.h:962
namespace ns_BSTScatterTableBase_KillTable_AttractionObjectLOSUtils {
extern MemoryManager MemoryManager_Instance_cbuffer;  // the memory manager
extern int MemoryManager_Instance_uiinitFence;            // its initialisation state (2 once set up)
void MemoryManager_UpdateInitState(MemoryManager* a_manager, int* a_state);

// The memory manager, set up on first use.
inline MemoryManager& GetMemoryManager()
{
	if (MemoryManager_Instance_uiinitFence != 2)
		MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	return MemoryManager_Instance_cbuffer;
}

// A reference-counted object (count at +8) that deletes itself through its second virtual.
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0)
			DeleteThis();
		return count;
	}

	volatile long m_refCount;  // 08
};

// A counted pointer that releases its object when destroyed.
struct RefPointer
{
	NiRefObject* m_object;

	~RefPointer()
	{
		if (m_object)
			m_object->DecRefCount();
	}
};

// One entry of the hash map: key, counted value, next entry in its chain (null when the slot is free).
struct HashMapEntry
{
	void* m_key;                        // 00
	RefPointer m_value;       // 08
	HashMapEntry* m_next;     // 10
};

// A hash map of counted values whose entries come from the memory manager.
struct HashMap
{
	uint32_t m_unk00;                   // 00
	uint32_t m_capacity;                // 04
	uint32_t m_free;                    // 08
	uint32_t m_good;                    // 0C
	const void* m_sentinel;             // 10
	void* m_allocator;                  // 18
	HashMapEntry* m_entries;  // 20

	void BSTScatterTableBase_KillTable_AttractionObjectLOSUtils(void (*a_visit)(HashMapEntry*, RefPointer*), bool a_freeEntries);
};

// Empties the map: every used entry is handed to a_visit, unlinked and its value released; with a_freeEntries the
// entry array goes back to the memory manager and the capacity becomes zero. The free and good counts are reset.
void HashMap::BSTScatterTableBase_KillTable_AttractionObjectLOSUtils(void (*aFunctor)(HashMapEntry*, RefPointer*), bool abFreeMemory)
{
	if (m_entries)
	{
		HashMapEntry* entry = m_entries;
		for (uint32_t count = m_capacity; count; ++entry)
		{
			--count;
			if (entry->m_next)
			{
				aFunctor(entry, &entry->m_value);
				NiRefObject* object = entry->m_value.m_object;
				entry->m_next = 0;
				if (object)
					object->DecRefCount();
			}
		}
		if (abFreeMemory)
		{
			HashMapEntry* entries = m_entries;
			GetMemoryManager().Deallocate(entries, false);
			m_capacity = 0;
			m_entries = 0;
		}
	}
	else
		m_capacity = 0;
	m_free = m_capacity;
	m_good = m_capacity;
}
}   // namespace ns_BSTScatterTableBase_KillTable_AttractionObjectLOSUtils

// @f4 0x140836030  bscore/BSTScatterTable.h:438
namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_uint64_NiPointer_AttractionObjectLOS {

struct NiPtr {
    NiRefObj* ptr;

    __forceinline NiPtr& operator=(const NiPtr& other) {
        NiRefObj* old = ptr;
        NiRefObj* p = other.ptr;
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

    NiPtr(const NiPtr& other) : ptr(other.ptr) {
        NiRefObj* p = other.ptr;
        if (p) {
            _InterlockedIncrement(&p->refCount);
        }
        ptr = p;
    }
};

struct ScatterEntry {
    uint64_t key;
    NiPtr value;
    ScatterEntry* next;

    ScatterEntry(const uint64_t& newKey, const NiPtr& newValue, ScatterEntry* nextEntry)
        : key(newKey), value(newValue), next(nextEntry) {}
};

struct ScatterTable;
extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_AttractionObjectLOSUtils(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_uint64(uint32_t* outHash, uint64_t key, uint32_t seed);

struct ScatterTable {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry* sentinel;

    bool SetAt(ScatterEntry* entries, uint32_t hash, const uint64_t* key, const NiPtr* value);
};

// src: PC_PDB_2019 0x140836030
bool ScatterTable::SetAt(ScatterEntry* entries, uint32_t auiHashValue, const uint64_t* aKey, const NiPtr* aValue) {
    bool result = false;
    if (entries) {
        ScatterEntry* entry = &entries[auiHashValue & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry(*aKey, *aValue, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterEntry* cur = entry;
            do {
                if (cur->key == *aKey) {
                    cur->value = *aValue;
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);

            if (!result) {
                ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_AttractionObjectLOSUtils(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC_uint64(&existingHash, entry->key, 0);
                    ScatterEntry* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        new (freeEntry) ScatterEntry(*aKey, *aValue, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry), entry, sizeof(ScatterEntry));
                        home->next = freeEntry;
                        new (entry) ScatterEntry(*aKey, *aValue, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_uint64_NiPointer_AttractionObjectLOS

// @f4 0x140836200  bscore/BSTScatterTable.h:1058
namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint64_NiPointer_AttractionObjectLOS {
void BSTScatterTableBase_Rehash_AttractionObjectLOSUtils(ScatterTable* table);
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t mode);
bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_uint64_NiPointer_AttractionObjectLOS(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint64_NiPointer_AttractionObjectLOS(ScatterTable* table, const uint64_t* aKey, uint64_t aValue, uint64_t arPreviousValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_BSTScatterTableTraits_uint64_NiPointer_AttractionObjectLOS(table, table->entries, keyHash, aKey, aValue, arPreviousValue)) {
        BSTScatterTableBase_Rehash_AttractionObjectLOSUtils(table);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint64_NiPointer_AttractionObjectLOS

// @f4 0x140836290  bscore/BSTArray.inl:43
namespace ns_BSTArray_ctor_AttractionObjectLOSUtils {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_AttractionObjectLOSUtils(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_ctor_AttractionObjectLOSUtils

// @f4 0x140836580  bscore/BSTArray.inl:155
namespace ns_BSTArray_dtor_AttractionObjectLOSUtils {
struct Elem { RefBase* obj; };

struct ScrapArr {
    Elem* data;
    uint64_t cap;
    uint32_t size;

    void BSTArrayHeapAllocator_Deallocate();
    void BSTArrayHeapAllocator_dtor();
    void BSTArray_dtor_AttractionObjectLOSUtils();
};

void BSTArrayBase_dtor(uint32_t* pSize);

// src: reasoned name (clear refcounted scrap array and release allocator)
void ScrapArr::BSTArray_dtor_AttractionObjectLOSUtils() {
    Elem* p = data;
    if (p) {
        if (size) {
            size_t i = size;
            do {
                if (p->obj) {
                    p->obj->DecRefCount();
                }
                ++p;
                --i;
            } while (i);
        }
        BSTArrayHeapAllocator_Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(&size);
    BSTArrayHeapAllocator_dtor();
}
}   // namespace ns_BSTArray_dtor_AttractionObjectLOSUtils

// @f4 0x140836630  bscore/BSTScatterTable.h:1024
namespace ns_BSTScatterTableBase_dtor_AttractionObjectLOSUtils {
inline long AtomicDecrement(volatile long* v) { long count = _InterlockedDecrement(v); return count; }

extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(void* manager, int* state) throw();

class NiRefObject
{
public:
    virtual void Unk00();
    virtual void DeleteThis();      // 0x08

    volatile long refCount;
};

struct Entry
{
    void* unk00;
    NiRefObject* ref;   // 0x08
    void* handle;                // 0x10

    void BSTScatterTableKernel_NoOpFunctor_AttractionObjectLOSUtils(NiRefObject** ref) throw();
};

struct Table
{
    uint32_t unk00;
    uint32_t count;              // 0x04
    uint32_t unk08;              // 0x08
    uint32_t unk0c;              // 0x0c
    char pad10[0x10];
    Entry* entries;    // 0x20

    void BSTScatterTableBase_dtor_AttractionObjectLOSUtils() throw();
};

void Table::BSTScatterTableBase_dtor_AttractionObjectLOSUtils() throw()
{
    Entry* entry = entries;
    if (entry)
    {
        for (uint32_t remaining = count; remaining; )
        {
            --remaining;
            if (entry->handle)
            {
                entry->BSTScatterTableKernel_NoOpFunctor_AttractionObjectLOSUtils(&entry->ref);
                NiRefObject* ref = entry->ref;
                entry->handle = 0;
                if (ref && AtomicDecrement(&ref->refCount) == 0)
                    ref->DeleteThis();
            }
            ++entry;
        }
        void* block = entries;
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        ((MemoryManager*)&MemoryManager_Instance_cbuffer)->Deallocate(block, false);
        count = 0;
        unk08 = 0;
        entries = 0;
        unk0c = 0;
    }
    else
    {
        count = 0;
        unk08 = 0;
        unk0c = 0;
    }
}
}   // namespace ns_BSTScatterTableBase_dtor_AttractionObjectLOSUtils

// @f4 0x1408367d0  gamebryo/corelibs/nimain/nismartpointer.h:143
// src: REASONED; Retains the new reference before releasing the old one.
OwnedRef** NiPointer_AttractionObjectLOSUtils_CacheEntry_operator_assign(OwnedRef** destination, OwnedRef* const* source) {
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

// @f4 0x140836810  gamebryo/corelibs/nimain/nismartpointer.h:155
namespace ns_NiPointer_AttractionObjectLOSUtils_CacheEntry_operator_assign_2 {
// src: modding community (NiRefObject: virtual destructor, DeleteThis at slot 1, reference count at +8)
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    long refCount;  // 08
};

// src: modding community (NiPointer: one counted reference)
struct NiPointer {
    NiRefObject* object;
};

// src: reasoned name (NiPointer<T>::operator=(T*), one instance of the template). Takes a reference to other,
// stores it and drops the old reference, deleting the old object when it was the last.
NiPointer* NiPointer_AttractionObjectLOSUtils_CacheEntry_operator_assign_2(NiPointer* self, NiRefObject* apObject)
{
    NiRefObject* old = self->object;
    if (old != apObject) {
        if (apObject) {
            _InterlockedIncrement(&apObject->refCount);
        }
        self->object = apObject;
        if (old && _InterlockedDecrement(&old->refCount) == 0) {
            old->DeleteThis();
        }
    }
    return self;
}
}   // namespace ns_NiPointer_AttractionObjectLOSUtils_CacheEntry_operator_assign_2

// @f4 0x1408368a0
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* BSTScatterTableEntry_scalar_deleting_dtor_AttractionObjectLOSUtils(void** self, uint32_t flags) {
    self[2] = nullptr;
    void** ref = static_cast<void**>(self[1]);
    if (ref != nullptr && _InterlockedDecrement(reinterpret_cast<long*>(reinterpret_cast<uint8_t*>(ref) + 8)) == 0) {
        typedef void (*ReleaseFn)(void*);
        reinterpret_cast<ReleaseFn*>(ref[0])[1](ref);
    }
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}

// @f4 0x140836910
namespace ns_NiPointer_AttractionObjectLOSUtils_CacheEntry_scalar_deleting_dtor {
// src: modding community (NiRefObject: virtual destructor, DeleteThis at slot 1, reference count at +8)
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    long refCount;  // 08
};

// src: modding community (NiPointer: one counted reference)
struct NiPointer {
    NiRefObject* object;
};

void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

// src: reasoned name (the scalar deleting destructor of a heap-allocated holder of one counted reference,
// written out). Drops the reference, deleting the object when it was the last, and returns the holder's memory to
// the engine heap when bit 0 of flags is set.
NiPointer* NiPointer_AttractionObjectLOSUtils_CacheEntry_scalar_deleting_dtor(NiPointer* holder, uint32_t flags)
{
    NiRefObject* object = holder->object;
    if (object && _InterlockedDecrement(&object->refCount) == 0) {
        object->DeleteThis();
    }
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(holder, false);
    }
    return holder;
}
}   // namespace ns_NiPointer_AttractionObjectLOSUtils_CacheEntry_scalar_deleting_dtor

// @f4 0x140836980
namespace ns_AttractionObjectLOSUtils_CacheEntry_scalar_deleting_dtor {
extern char NiRefObject_vftable;
extern long NiRefObject_ms_uiObjects;
extern int MemoryManager_Instance_uiinitFence;
extern BSSpinLock MemoryManager_Instance_cbuffer;
extern void MemoryManager_UpdateInitState(BSSpinLock*, int*);
extern void MemoryManager_Deallocate(BSSpinLock*, void*, int);

// Stand-in (Q5 flagged until include/ has the class).
class CacheEntry {
public:
    void* vtbl;         // +0x00

    CacheEntry* AttractionObjectLOSUtils_CacheEntry_scalar_deleting_dtor(int flags);
};

CacheEntry* CacheEntry::AttractionObjectLOSUtils_CacheEntry_scalar_deleting_dtor(int flags)
{
    vtbl = &NiRefObject_vftable;
    _InterlockedDecrement(&NiRefObject_ms_uiObjects);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, 0);
    }
    return this;
}
}   // namespace ns_AttractionObjectLOSUtils_CacheEntry_scalar_deleting_dtor

// @f4 0x1408369f0  bscore/BSTScatterTable.h:1665
namespace ns_BSTScatterTableHeapAllocator_Allocate_AttractionObjectLOSUtils {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_AttractionObjectLOSUtils(ArrayAllocator*, uint32_t auiCount)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    const size_t elementSize = 24;
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, auiCount * elementSize, 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_AttractionObjectLOSUtils

// @f4 0x140836a40  bscore/BSTArray.inl:1188
namespace ns_BSTArray_Clear_AttractionObjectLOSUtils {
struct Elem8 {
    RefBase* obj;
};
struct Elem16 {
    RefBase* obj;
    uint64_t unk08;
};

struct ScrapArr {
    Elem8* data;
    uint64_t cap;
    uint32_t size;

    void BSTArrayHeapAllocator_Deallocate();
    void BSTArray_Clear_AttractionObjectLOSUtils(bool freeMem);
};

// src: reasoned name (clear 24-byte refcounted scrap array, optionally freeing buffer)
void ScrapArr::BSTArray_Clear_AttractionObjectLOSUtils(bool abFreeMemory) {
    Elem8* p = data;
    if (p) {
        if (size) {
            size_t i = size;
            do {
                if (p->obj) {
                    p->obj->DecRefCount();
                }
                ++p;
                --i;
            } while (i);
        }
        if (abFreeMemory) {
            BSTArrayHeapAllocator_Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_Clear_AttractionObjectLOSUtils

// @f4 0x140836b20  bscore/BSTScatterTable.h:1666
namespace ns_BSTScatterTableHeapAllocator_Deallocate_AttractionObjectLOSUtils {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_AttractionObjectLOSUtils(void*, void* apBlock)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, apBlock, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_AttractionObjectLOSUtils

// @f4 0x140836b80  bscore/BSTArray.inl:1452
// src: reasoned name. A reference-counted object (NiRefObject-style: count at +8, vtable slot 1 frees it).
class CountedSlotObject {
public:
    virtual ~CountedSlotObject();
    virtual void DeleteThis();

    long refCount;  // 08
};

// src: reasoned name. A slot holding a counted reference; destroying it releases the reference.
struct CountedSlot {
    ~CountedSlot()
    {
        CountedSlotObject* held = object;
        if (held && _InterlockedDecrement(&held->refCount) == 0) {
            held->DeleteThis();
        }
    }

    CountedSlotObject* object;  // 00
};

// src: reasoned name. An array of counted references whose block is at +0.
struct CountedSlotArray {
    CountedSlot* data;  // 00
};

// src: reasoned name (one instance of a BSTArray template: destroys count items from the index on, each one
// releasing its reference).
void BSTArray_DestructItems_AttractionObjectLOSUtils(CountedSlotArray* array, uint32_t index, uint32_t count)
{
    CountedSlot* slot = array->data + index;
    if (count) {
        uint64_t i = count;
        do {
            slot->~CountedSlot();
            ++slot;
        } while (--i);
    }
}

// @f4 0x140836bd0  bscore/bsthashmap.h:211
namespace ns_BSTHashMapBase_GetAt_AttractionObjectLOSUtils {
struct HashTable;

void BSCRC32_GenerateCRC_uint64(uint32_t& hash, void* key, uint32_t seed);  // CalculateCRC32_64 (src: F4SE 0.6.23 GameUtilities.cpp)
bool BSTScatterTableKernel_GetAt_BSTScatterTableTraits_uint64_NiPointer_AttractionObjectLOS(HashTable* table, void* entries, uint32_t hash, void* const& key, void*& value);

struct HashTable
{
    bool Lookup(void* const& key, void*& value)
    {
        uint32_t hash;
        BSCRC32_GenerateCRC_uint64(hash, key, 0);
        return BSTScatterTableKernel_GetAt_BSTScatterTableTraits_uint64_NiPointer_AttractionObjectLOS(this, entries, hash, key, value);
    }

    uint8_t unknown000[0x20];
    void* entries;
};

struct TableOwner
{
    uint8_t unknown000[0x8];
    HashTable table;
};

// Looks a key up in the owner's table and returns whether it was found.
bool BSTHashMapBase_GetAt_AttractionObjectLOSUtils(TableOwner* owner, void* const& aKey, void*& aValue)
{
    return owner->table.Lookup(aKey, aValue);
}
}   // namespace ns_BSTHashMapBase_GetAt_AttractionObjectLOSUtils

// @f4 0x140836c30  bscore/BSTScatterTable.h:301
namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_uint64_NiPointer_AttractionObjectLOS_2 {
struct HashTable {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t m_next;
    TableEntry* sentinel;

    TableEntry* BSTScatterTableKernel_GetAt_BSTScatterTableTraits_uint64_NiPointer_AttractionObjectLOS_2(TableEntry* table, uint32_t hash, const uint64_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::BSTScatterTableKernel_GetAt_BSTScatterTableTraits_uint64_NiPointer_AttractionObjectLOS_2(TableEntry* apTable, uint32_t aHashValue, const uint64_t& aKey) const {
    TableEntry* res = 0;
    if (apTable) {
        TableEntry* entry = &apTable[aHashValue & (capacity - 1)];
        if (entry && entry->next) {
            uint64_t k = aKey;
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
}   // namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_uint64_NiPointer_AttractionObjectLOS_2

// @f4 0x140836c90  bscore/BSTScatterTable.h:1133
namespace ns_BSTScatterTableBase_GetAtImpl_AttractionObjectLOSUtils {
// BSTScatterTableBase_GetAtImpl_AttractionObjectLOSUtils: hashes a pointer key and inserts (key, value) into this hash table.
// src: reasoned (shape of a BSTHashMap insert; name unknown)

void BSCRC32_GenerateCRC_uint64(uint32_t* a_out, void* a_data, uint32_t a_seed);  // hashes a pointer-sized key

struct Table
{
	uint64_t unk00;
	uint64_t unk08;
	uint64_t unk10;
	uint64_t unk18;
	void*    entries;  // 20

	void BSTScatterTableKernel_GetAt_BSTScatterTableTraits_uint64_NiPointer_AttractionObjectLOS(void* a_entries, uint32_t a_hash, void* const& a_key, void* a_value);
	void BSTScatterTableBase_GetAtImpl_AttractionObjectLOSUtils(void* const& a_key, void* a_value);
};

void Table::BSTScatterTableBase_GetAtImpl_AttractionObjectLOSUtils(void* const& aKey, void* aValue)
{
	Table* t = this;
	uint32_t hash;
	BSCRC32_GenerateCRC_uint64(&hash, aKey, 0);
	t->BSTScatterTableKernel_GetAt_BSTScatterTableTraits_uint64_NiPointer_AttractionObjectLOS(t->entries, hash, aKey, aValue);
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_AttractionObjectLOSUtils

// @f4 0x140836d00  bscore/BSTScatterTable.h:236
// BSTScatterTableEntry<unsigned___int64, NiPointer<AttractionObjectLOSUtils::CacheEntry>>: one slot of the hash table.
struct UInt64NiPointerAttractionObjectLOSUtils_CacheEntryEntry {
    uint64_t key;
    void* value;
    UInt64NiPointerAttractionObjectLOSUtils_CacheEntryEntry* next;
};

// BSTScatterTableKernel for keys unsigned___int64 and values NiPointer<AttractionObjectLOSUtils::CacheEntry>: the counts of a hash table.
struct UInt64NiPointerAttractionObjectLOSUtils_CacheEntryEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    UInt64NiPointerAttractionObjectLOSUtils_CacheEntryEntry* GetNewEntry(UInt64NiPointerAttractionObjectLOSUtils_CacheEntryEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
UInt64NiPointerAttractionObjectLOSUtils_CacheEntryEntry* UInt64NiPointerAttractionObjectLOSUtils_CacheEntryEntryKernel::GetNewEntry(UInt64NiPointerAttractionObjectLOSUtils_CacheEntryEntry* entries)
{
    UInt64NiPointerAttractionObjectLOSUtils_CacheEntryEntry* entry = nullptr;
    if (freeCount) {
        uint32_t mask = capacity - 1;
        do {
            freeIndex = (freeIndex - 1) & mask;
            if (!entries[freeIndex].next) {
                entry = &entries[freeIndex];
            }
        } while (!entry);
        --freeCount;
    }
    return entry;
}

// @f4 0x140836dd0  bscore/BSTArray.inl:745
namespace ns_BSTArray_Insert_AttractionObjectLOSUtils {
// addr: 0x140836dd0
// src: PC_PDB_2019 0x140836dd0
// src: reasoned layouts from the disassembly

struct CacheEntry
{
	virtual ~CacheEntry();
	long refCount;
};
struct CachePtr
{
	CacheEntry* ptr;
	CachePtr(const CachePtr& a_rhs) : ptr(a_rhs.ptr)  // copies, then takes a reference
	{
		CacheEntry* p = a_rhs.ptr;
		if (p)
			_InterlockedIncrement(&p->refCount);
		ptr = p;
	}
};
class CacheArray : public BSTArrayHeapAllocator
{
public:
	BSTArrayBase base;
};

bool BSTArrayBase_InsertUninitialized(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& allocator, void* items,
                   uint32_t capacity, uint32_t position, uint32_t itemSize);

bool BSTArray_Insert_AttractionObjectLOSUtils(CacheArray* array, uint32_t aiIndex, const CachePtr& aValue)
{
	BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(array);
	bool inserted = BSTArrayBase_InsertUninitialized(&array->base, allocator, array->data, array->capacity, aiIndex, 8);
	if (inserted)
	{
		new (static_cast<CachePtr*>(array->data) + aiIndex) CachePtr(aValue);
	}
	return inserted;
}
}   // namespace ns_BSTArray_Insert_AttractionObjectLOSUtils

// @f4 0x140836e50  bscore/BSTArray.inl:1024
namespace ns_BSTArray_InsertUninitialized_AttractionObjectLOSUtils {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void BSTArray_InsertUninitialized_AttractionObjectLOSUtils(uint32_t count);
};

void BSTArrayBase_InsertUninitialized(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, void* data, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Changes the array to the count, growing through the allocator.
void Array::BSTArray_InsertUninitialized_AttractionObjectLOSUtils(uint32_t aiIndex)
{
    uint32_t oldCapacity = capacity;
    void* oldData = data;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    BSTArrayBase_InsertUninitialized(this, functor, oldData, oldCapacity, aiIndex, 8);
}
}   // namespace ns_BSTArray_InsertUninitialized_AttractionObjectLOSUtils

// @f4 0x140836e90  bscore/BSTScatterTable.h:148
namespace ns_BSTScatterTableKernel_NoOpFunctor_AttractionObjectLOSUtils {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_AttractionObjectLOSUtils()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_AttractionObjectLOSUtils

// @f4 0x140836ea0  bscore/bstsingleton.h:81
namespace ns_BSTSingletonSDMBase_QInstancePtr_AttractionObjectLOSManager {
struct StaticObject;

extern StaticObject BSTSingletonSDMBase_pinstanceS_AttractionObjectLOSManager;  // a static object

// src: reasoned name (one instance of a singleton getter). Returns the static object.
StaticObject* BSTSingletonSDMBase_QInstancePtr_AttractionObjectLOSManager()
{
    return &BSTSingletonSDMBase_pinstanceS_AttractionObjectLOSManager;
}
}   // namespace ns_BSTSingletonSDMBase_QInstancePtr_AttractionObjectLOSManager

// @f4 0x140836eb0  bscore/BSTScatterTable.h:1615
// Returns the object pointer handed to it.
// src: reasoned name from the instruction sequence (returns its first argument)
struct UnkObject;

UnkObject* BSTScatterTableDefaultKVStorage_QKey_AttractionObjectLOSUtils(UnkObject* self)
{
    return self;
}

// @f4 0x140836ec0  bscore/BSTScatterTable.h:77
// Returns the object it is given, unchanged.
void* BSTScatterTableEntry_QKey_AttractionObjectLOSUtils(void* object)
{
    return object;
}

// @f4 0x140836ed0  bscore/BSTScatterTable.h:163
namespace ns_BSTScatterTableKernel_QTerminatorAddr_AttractionObjectLOSUtils {
struct StaticObject;

extern StaticObject BSTScatterTableKernel_deadbeef_AttractionObjectLOSUtils;  // a static object

// src: reasoned name (one instance of a singleton getter). Returns the static object.
StaticObject* BSTScatterTableKernel_QTerminatorAddr_AttractionObjectLOSUtils()
{
    return &BSTScatterTableKernel_deadbeef_AttractionObjectLOSUtils;
}
}   // namespace ns_BSTScatterTableKernel_QTerminatorAddr_AttractionObjectLOSUtils

// @f4 0x140836ee0  bscore/BSTScatterTable.h:1616
namespace ns_BSTScatterTableDefaultKVStorage_QValue_AttractionObjectLOSUtils {
// src: reasoned name. An owner with an embedded member at +0x8.
struct MemberOwner8 {
    char unk00[0x8];
    char member[1];  // 8
};

// src: reasoned name (one instance of a member getter). Returns the address of the embedded member.
void* BSTScatterTableDefaultKVStorage_QValue_AttractionObjectLOSUtils(MemberOwner8* owner)
{
    return owner->member;
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_QValue_AttractionObjectLOSUtils

// @f4 0x140836ef0  bscore/BSTScatterTable.h:78
namespace ns_BSTScatterTableEntry_QValue_AttractionObjectLOSUtils {
// src: reasoned name. An owner with an embedded member at +0x8.
struct MemberOwner8 {
    char unk00[0x8];
    char member[1];  // 8
};

// src: reasoned name (one instance of a member getter). Returns the address of the embedded member.
void* BSTScatterTableEntry_QValue_AttractionObjectLOSUtils(MemberOwner8* owner)
{
    return owner->member;
}
}   // namespace ns_BSTScatterTableEntry_QValue_AttractionObjectLOSUtils

// @f4 0x140836f00  bscore/BSTScatterTable.h:916
namespace ns_BSTScatterTableBase_Rehash_AttractionObjectLOSUtils {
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
extern "C" void BSTScatterTableKernel_SetAt_BSTScatterTableTraits_uint64_NiPointer_AttractionObjectLOS_2(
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
    void BSTScatterTableBase_Rehash_AttractionObjectLOSUtils();
};

void BSTScatterTable::BSTScatterTableBase_Rehash_AttractionObjectLOSUtils() {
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
                BSTScatterTableKernel_SetAt_BSTScatterTableTraits_uint64_NiPointer_AttractionObjectLOS_2(this, entries, hash, entry);
            }
            ++entry;
        }
        MemoryManager_Deallocate(MemoryManager::GetSingleton(), oldEntries, false);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_AttractionObjectLOSUtils

// @f4 0x140837030  bscore/bsthashmap.h:238
namespace ns_BSTHashMapBase_Remove_AttractionObjectLOSUtils {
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
void BSTScatterTableKernel_ConditionalRemoveAt_AttractionObjectLOSUtils(UnkTable* table, void* entries, uint32_t hash, uint64_t* key, bool* result);

void BSTHashMapBase_Remove_AttractionObjectLOSUtils(UnkOwner* owner, uint64_t* aKey)
{
    UnkTable* table = &owner->table;
    uint32_t hash;
    bool result;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    BSTScatterTableKernel_ConditionalRemoveAt_AttractionObjectLOSUtils(table, table->unk20, hash, aKey, &result);
}
}   // namespace ns_BSTHashMapBase_Remove_AttractionObjectLOSUtils

// @f4 0x140837080  bscore/BSTScatterTable.h:691
namespace ns_BSTScatterTableKernel_Remove_AttractionObjectLOSUtils {
struct ScatterTable64;
struct ScatterTableEntry64;

bool BSTScatterTableKernel_ConditionalRemoveAt_AttractionObjectLOSUtils(ScatterTable64* table, ScatterTableEntry64* entries, uint32_t count, const uint64_t* key, RemovedEntry* removed);

// Removes the key, discarding the removed entry.
bool BSTScatterTableKernel_Remove_AttractionObjectLOSUtils(ScatterTable64* table, ScatterTableEntry64* apTable, uint32_t auiHashValue, const uint64_t* aKey)
{
    RemovedEntry functor;
    return BSTScatterTableKernel_ConditionalRemoveAt_AttractionObjectLOSUtils(table, apTable, auiHashValue, aKey, &functor);
}
}   // namespace ns_BSTScatterTableKernel_Remove_AttractionObjectLOSUtils

// @f4 0x1408370a0  bscore/BSTScatterTable.h:1159
namespace ns_BSTScatterTableBase_RemoveImpl_AttractionObjectLOSUtils {
void BSCRC32_GenerateCRC_uint64(uint32_t* a_hash, void* a_key, uint32_t a_seed);
bool BSTScatterTableKernel_ConditionalRemoveAt_AttractionObjectLOSUtils(HashMap* a_map, void* a_entries, uint32_t a_hash, void** a_key, bool* a_result);

bool BSTScatterTableBase_RemoveImpl_AttractionObjectLOSUtils(HashMap* a_map, void** aKey)
{
	uint32_t hash;
	bool result;
	BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
	return BSTScatterTableKernel_ConditionalRemoveAt_AttractionObjectLOSUtils(a_map, a_map->entries, hash, aKey, &result);
}
}   // namespace ns_BSTScatterTableBase_RemoveImpl_AttractionObjectLOSUtils

// @f4 0x1408370f0  bscore/BSTArray.inl:1173
class Ref {
public:
    virtual void Unk00();
    virtual void DeleteThis();  // slot 1
    volatile long refCount;     // 08
};
struct Stack {
    Ref** items;  // 00
    char pad08[8];
    uint32_t count;         // 10
};

// Pops the top reference, releasing it.
void BSTArray_RemoveLast_AttractionObjectLOSUtils(Stack* stack)
{
    Ref* top = stack->items[stack->count - 1];
    if (top && _InterlockedDecrement(&top->refCount) == 0) {
        top->DeleteThis();
    }
    --stack->count;
}

// @f4 0x140837130  bscore/BSTScatterTable.h:370
namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_uint64_NiPointer_AttractionObjectLOS_2 {
// BSTScatterTable<uint64_t, uint64_t>  // src: modding community
class BSTScatterTable {
public:
    // src: modding community
    struct Entry {
        uint64_t key;
        uint64_t value;
        Entry* next;
    };

    uint32_t tableFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeOffset;
    Entry* sentinel;

    // BSTScatterTable<uint64_t, uint64_t>::InsertNoGrow instantiation; exact owner unverified
    bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_uint64_NiPointer_AttractionObjectLOS_2(Entry* entries, uint32_t hash, const Entry* entry);
};

extern "C" {
// src: reasoned
BSTScatterTable::Entry* BSTScatterTableKernel_GetNewEntry_AttractionObjectLOSUtils(BSTScatterTable* table, BSTScatterTable::Entry* entries);
// src: reasoned
void BSCRC32_GenerateCRC_uint64(uint32_t* outHash, uint64_t key, uint32_t seed);
}

bool BSTScatterTable::BSTScatterTableKernel_SetAt_BSTScatterTableTraits_uint64_NiPointer_AttractionObjectLOS_2(Entry* entries, uint32_t auiHashValue, const Entry* apEntry) {
    bool result = false;
    if (entries) {
        Entry* bucket = &entries[auiHashValue & (capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(Entry), apEntry, sizeof(Entry));
            bucket->next = sentinel;
            --freeCount;
        } else {
            Entry* freeSlot = BSTScatterTableKernel_GetNewEntry_AttractionObjectLOSUtils(this, entries);
            uint32_t existingHash;
            BSCRC32_GenerateCRC_uint64(&existingHash, bucket->key, 0);
            Entry* home = &entries[existingHash & (capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeSlot, sizeof(Entry), apEntry, sizeof(Entry));
                freeSlot->next = bucket->next;
                bucket->next = freeSlot;
            } else {
                while (home->next != bucket) {
                    home = home->next;
                }
                memcpy_s(freeSlot, sizeof(Entry), bucket, sizeof(Entry));
                home->next = freeSlot;
                memcpy_s(bucket, sizeof(Entry), apEntry, sizeof(Entry));
                bucket->next = sentinel;
            }
        }
        result = true;
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_uint64_NiPointer_AttractionObjectLOS_2

// @f4 0x140837280  bscore/BSTScatterTable.h:1077
namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint64_NiPointer_AttractionObjectLOS_2 {
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_uint64_NiPointer_AttractionObjectLOS(HashMap* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash_AttractionObjectLOSUtils(HashMap* map);

void BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint64_NiPointer_AttractionObjectLOS_2(HashMap* map, void** aKey, void** aValue)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_BSTScatterTableTraits_uint64_NiPointer_AttractionObjectLOS(map, map->entries, keyHash, aKey, aValue, &result))
        BSTScatterTableBase_Rehash_AttractionObjectLOSUtils(map);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint64_NiPointer_AttractionObjectLOS_2

// @f4 0x140837310  bshavok/bhkWorld.h:772
#pragma push_macro("hkSse_floatTwo")
// hkMath::hkSse_floatTwo is the game's (2, 2, 2, 2) reciprocal constant; here it
// is bound under its address in the executable.
#define hkSse_floatTwo hkMath_hkSse_floatTwo

class hknpCollisionFilter;



class bhkPickData
{
public:
	hknpRayCastQuery npCastQuery;

	void SetStartEnd(const hkVector4f& arStart, const hkVector4f& arEnd);
}; // src: PDB 1.10.155

// Sets the pick ray's origin and direction and the per-component reciprocal of
// the direction; the low 24 bits of the reciprocal's w lane carry the sign mask
// of the direction's components.
// src: PC_PDB_2019 0x140837310
void bhkPickData::SetStartEnd(const hkVector4f& arStart, const hkVector4f& arEnd)
{
	hkVector4f dir;
	dir.setSub(arEnd, arStart);
	dir.setComponent<3>(hkSimdFloat32::getConstant<HK_QUADREAL_1>()); // the (1, 1, 1, 1) constant
	dir.zeroIfTrue(dir.equalZero());

	hkVector4f invDir;
	invDir.setReciprocal<HK_ACC_23_BIT, HK_DIV_SET_MAX>(dir);

	const int signBits = dir.greaterEqualZero().getMask<hkVector4ComparisonMask::MASK_XYZ>();
	invDir.setInt24W(signBits);

	npCastQuery.m_ray.m_direction = dir;
	npCastQuery.m_ray.m_invDirection = invDir;
	npCastQuery.m_ray.m_origin = arStart;
}
#pragma pop_macro("hkSse_floatTwo")

// @f4 0x142a6e4a0  bsmain/bspointerhandlemanager.h:615
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_AttractionObjectLOS {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_AttractionObjectLOS();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_AttractionObjectLOS() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_AttractionObjectLOS);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_AttractionObjectLOS

// @f4 0x142a6e4d0  bsmain/bspointerhandlemanager.h:614
extern uint8_t BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock;
void* BSReadWriteLock_ctor(void*);

void* init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_AttractionObjectLOS(void) {
    return BSReadWriteLock_ctor(&BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}

// @f4 0x142a6e4e0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_AttractionObjectLOS {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_AttractionObjectLOS();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_AttractionObjectLOS()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_AttractionObjectLOS);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_AttractionObjectLOS

// @f4 0x142a6e4f0  bsresource/bsresourcestreamer.h:162
void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_AttractionObjectLOS();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_AttractionObjectLOS()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_AttractionObjectLOS);
}

// @f4 0x142a6e500  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_AttractionObjectLOS {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_AttractionObjectLOS;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_AttractionObjectLOS(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_AttractionObjectLOS);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_AttractionObjectLOS

// @f4 0x142a6e510  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_AttractionObjectLOS {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_AttractionObjectLOS();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_AttractionObjectLOS()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_AttractionObjectLOS);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_AttractionObjectLOS

// @f4 0x142a6e520  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_AttractionObjectLOS {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_AttractionObjectLOS;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_AttractionObjectLOS(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_AttractionObjectLOS);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_AttractionObjectLOS

// @f4 0x142a6e530  game/ai/AttractionObjectLOS.cpp:65
namespace ns_init_AttractMapLock {
extern uint32_t AttractMapLock_uiLockCount;

void init_AttractMapLock()
{
    AttractMapLock_uiLockCount = 0;
}
}   // namespace ns_init_AttractMapLock

// @f4 0x142a6e540  bscore/bscoremath.h:47
namespace ns_init_DEG_15_AttractionObjectLOS {
extern float DEG_1_AttractionObjectLOS;
extern float DEG_15_AttractionObjectLOS;

// Derives one global setting from another at startup.
void init_DEG_15_AttractionObjectLOS()
{
    DEG_15_AttractionObjectLOS = DEG_1_AttractionObjectLOS * 15.0f;
}
}   // namespace ns_init_DEG_15_AttractionObjectLOS

// @f4 0x142a6e560  bscore/bscoremath.h:44
namespace ns_init_DEG_1_AttractionObjectLOS {
extern float DEG_TO_RAD_AttractionObjectLOS;
extern float DEG_1_AttractionObjectLOS;

void init_DEG_1_AttractionObjectLOS()
{
    DEG_1_AttractionObjectLOS = DEG_TO_RAD_AttractionObjectLOS;
}
}   // namespace ns_init_DEG_1_AttractionObjectLOS

// @f4 0x142a6e580  bscore/bscoremath.h:58
namespace ns_init_DEG_360_AttractionObjectLOS {
extern float DEG_1_AttractionObjectLOS;
extern float DEG_360_AttractionObjectLOS;

// Derives one global setting from another at startup.
void init_DEG_360_AttractionObjectLOS()
{
    DEG_360_AttractionObjectLOS = DEG_1_AttractionObjectLOS * 360.0f;
}
}   // namespace ns_init_DEG_360_AttractionObjectLOS

// @f4 0x142a6e5a0  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_AttractionObjectLOS[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_AttractionObjectLOS()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_AttractionObjectLOS, 0);
}

// @f4 0x142a6e5b0  bshavok/bhkconvert.h:58
namespace ns_init_bhkConvert_fBS2HkScaleSC_AttractionObjectLOS {
extern float fHk2BSScaleSC_AttractionObjectLOS;
extern float fBS2HkScaleSC_AttractionObjectLOS;

// Derives one global setting from another at startup.
void init_bhkConvert_fBS2HkScaleSC_AttractionObjectLOS()
{
    fBS2HkScaleSC_AttractionObjectLOS = 1.0f / fHk2BSScaleSC_AttractionObjectLOS;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_AttractionObjectLOS

// @f4 0x142a6e5d0  bspathfinding/MovementDefines.h:247
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_AttractionObjectLOS {
extern float DEG_15_AttractionObjectLOS;
extern float fMaxAngleToConsiderForwardC_AttractionObjectLOS;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_AttractionObjectLOS()
{
    fMaxAngleToConsiderForwardC_AttractionObjectLOS = DEG_15_AttractionObjectLOS;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_AttractionObjectLOS

// @f4 0x142a6e5f0  bspathfinding/MovementDefines.h:205
namespace ns_init_Movement_Constants_fSmallAngleS_AttractionObjectLOS {
extern float DEG_1_AttractionObjectLOS;
extern float fSmallAngleS_AttractionObjectLOS;

void init_Movement_Constants_fSmallAngleS_AttractionObjectLOS()
{
    fSmallAngleS_AttractionObjectLOS = DEG_1_AttractionObjectLOS;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_AttractionObjectLOS

// @f4 0x142a6e610  bspathfinding/MovementDefines.h:208
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_AttractionObjectLOS {
extern float DEG_1_AttractionObjectLOS;
extern float fSmallAngleSpeedS_AttractionObjectLOS;

void init_Movement_Constants_fSmallAngleSpeedS_AttractionObjectLOS()
{
    fSmallAngleSpeedS_AttractionObjectLOS = DEG_1_AttractionObjectLOS;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_AttractionObjectLOS

// @f4 0x142a6e630  bshavok/bhkconvert.h:61
namespace ns_init_bhkConvert_vBS2HkScaleSC_AttractionObjectLOS {
extern float fBS2HkScaleSC_AttractionObjectLOS;
extern float vBS2HkScaleSC_AttractionObjectLOS;
extern float vBS2HkScaleSC_m128_f32_1_AttractionObjectLOS;
extern float vBS2HkScaleSC_m128_f32_2_AttractionObjectLOS;

// Fills three global settings from one at startup.
void init_bhkConvert_vBS2HkScaleSC_AttractionObjectLOS()
{
    vBS2HkScaleSC_AttractionObjectLOS = fBS2HkScaleSC_AttractionObjectLOS;
    vBS2HkScaleSC_m128_f32_1_AttractionObjectLOS = fBS2HkScaleSC_AttractionObjectLOS;
    vBS2HkScaleSC_m128_f32_2_AttractionObjectLOS = fBS2HkScaleSC_AttractionObjectLOS;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_AttractionObjectLOS

// @f4 0x142a6e660  bshavok/bhkconvert.h:55
namespace ns_init_bhkConvert_vHk2BSScaleSC_AttractionObjectLOS {
extern float fHk2BSScaleSC_AttractionObjectLOS;
extern float vHk2BSScaleSC_AttractionObjectLOS;
extern float vHk2BSScaleSC_m128_f32_1_AttractionObjectLOS;
extern float vHk2BSScaleSC_m128_f32_2_AttractionObjectLOS;

// Fills three global settings from one at startup.
void init_bhkConvert_vHk2BSScaleSC_AttractionObjectLOS()
{
    vHk2BSScaleSC_AttractionObjectLOS = fHk2BSScaleSC_AttractionObjectLOS;
    vHk2BSScaleSC_m128_f32_1_AttractionObjectLOS = fHk2BSScaleSC_AttractionObjectLOS;
    vHk2BSScaleSC_m128_f32_2_AttractionObjectLOS = fHk2BSScaleSC_AttractionObjectLOS;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_AttractionObjectLOS

// @f4 0x142bc36a0
extern "C" extern NiPtrElem BSTSingletonSDMBase_pinstanceS_Pathing[];

// src: reasoned name (atexit NiPointer array destructor)
void DestroyNiPtrArray() {
    int i = 0x1fffff;
    NiPtrElem* p = BSTSingletonSDMBase_pinstanceS_Pathing;
    for (; i >= 0; --i) {
        --p;
        NiRefObj* obj = p->ptr;
        if (obj && ((_InterlockedExchangeAdd(&obj->refCount, -1) - 1) & 0x3ff) == 0) {
            obj->DeleteThis();
        }
    }
}

// @f4 0x142bc3700
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_AttractionObjectLOS()
{
}

// @f4 0x142bc3710
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_AttractionObjectLOS {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_AttractionObjectLOS()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_AttractionObjectLOS

// @f4 0x142bc3720
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_AttractionObjectLOS {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_AttractionObjectLOS()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_AttractionObjectLOS

// @f4 0x142bc3730
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_AttractionObjectLOS {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_AttractionObjectLOS()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_AttractionObjectLOS

// @f4 0x142bc3740
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_AttractionObjectLOS {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_AttractionObjectLOS()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_AttractionObjectLOS
