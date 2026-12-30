// Functions of bspathfinding/BSPathingLOSGridMap in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiPoint3.h"
#include "BSTArray.h"
#include <new>
#include "BSScrapArray.h"
#include <emmintrin.h>
#include <intrin.h>
#include "BSSpinLock.h"
#include <atomic>
#include <stdint.h>
#include "MemoryManager.h"
#include "shared/HashMap.h"
#include "shared/Member40_Object.h"
#include "shared/PoolEntry.h"
#include "shared/PoolOwner.h"
#include "shared/RefCounted.h"
#include "shared/Visitor.h"
#include "BSReadWriteLock.h"
#include "shared/BSTScatterTableDefaultKVStorage.h"
#include "shared/BSTScatterTableHeapAllocator.h"
#include "shared/Handler.h"
#include "shared/BSPathingStreamRead.h"
#include "shared/ScatterEntry.h"
#include "types/BSPathingLOSGrid.h"
#include "BSPathingLocation.h"
#include "types/BSNavmeshInfo.h"
#include "types/BSPathingCell.h"
#include "types/BSPathingLOSGridMap.h"
#include "enums/BSContainer.h"

// @f4 0x14251b2f0  bspathfinding/BSPathingLOSGridMap.cpp:415
namespace ns_BSPathingLOSGridMap_ctor {
extern const unsigned int BSTScatterTableKernel_deadbeef_BSPathingLOSGrid;

class BSPathingLocation {
public:
    void* pad[6];
    BSPathingLocation();
};

class BSReadWriteLock {
public:
    unsigned int uiThreadID;
    volatile unsigned int uiLock;
    BSReadWriteLock();
};

struct BSTHashMapStub {
    char pad0[0x0c];
    unsigned int uiSize;
    unsigned int uiFreeCount;
    unsigned int uiFreeOffset;
    const void* pSentinel;
    void* pad1;
    void* pEntries;

    BSTHashMapStub()
        : uiSize(0)
        , uiFreeCount(0)
        , uiFreeOffset(0)
        , pSentinel(&BSTScatterTableKernel_deadbeef_BSPathingLOSGrid)
        , pEntries(0)
    {
    }
};

class BSPathingLOSGridMap {
public:
    virtual ~BSPathingLOSGridMap();
    BSTHashMapStub NavMeshToLOSGridMap;
    float fPercentSeen;
    BSPathingLocation Center;
    float fRadius;
    float fSightRadius;
    BSReadWriteLock Lock;
    unsigned int iRefCount;

    BSPathingLOSGridMap();
};

// src: PC_PDB_2019 0x14251b2f0
BSPathingLOSGridMap::BSPathingLOSGridMap()
    : fPercentSeen(0.0f)
    , fRadius(0.0f)
    , fSightRadius(0.0f)
    , iRefCount(0)
{
}
}   // namespace ns_BSPathingLOSGridMap_ctor

// @f4 0x14251b360  bspathfinding/BSPathingLOSGridMap.cpp:421
namespace ns_BSPathingLOSGridMap_dtor {
struct BSPathingLOSGridMap;

struct Member10_Object
{
	char data[0x30];
};

struct BSPathingLOSGridMap
{
	void** pVtable;
	char pad08[0x8];
	Member10_Object k10;
	Member40_Object k40;
};

extern void* BSPathingLOSGridMap_vftable[];
void BSPathingLOSGridMap_Clear();
void BSPathingLocation_dtor(void*);
void BSTScatterTableBase_dtor_BSPathingLOSGrid(void*);

void BSPathingLOSGridMap_dtor(BSPathingLOSGridMap* apThis)
{
	apThis->pVtable = BSPathingLOSGridMap_vftable;
	BSPathingLOSGridMap_Clear();
	BSPathingLocation_dtor(&apThis->k40);
	BSTScatterTableBase_dtor_BSPathingLOSGrid(&apThis->k10);
}
}   // namespace ns_BSPathingLOSGridMap_dtor

// @f4 0x14251b3a0  bspathfinding/BSPathingLOSGridMap.cpp:429
namespace ns_BSPathingLOSGridMap_Initialize {
extern "C" void BSReadWriteLock_LockForWrite(void* self);
extern "C" void BSPathingLocation_operator_assign(void* self, void* arg);
extern "C" void BSTObjectArenaScrapAllocBase_ctor(void* self);
extern "C" void BSPathingLOSGridMap_Setup(void* self, void* arg);
extern "C" void BSReadWriteLock_UnlockWrite(void* self);
extern "C" void BSTObjectArena_dtor_BSNavmesh(void* self);
extern "C" void* BSTSingletonExplicit_BSPathingCellManager_QinstancePtr_pInstanceS;

struct BSPathingLOSGridMap {
    uint8_t unk00[0x40];
    uint8_t unk40[0x30];
    float fRadius;
    uint8_t unk74[4];
    uint8_t unk78[8];
};

struct Stack {
    uint8_t unk00[8];
    void* unk08;
    void* unk10;
    void* unk18;
    uint8_t unk20[0x18];
    uint32_t unk38;
};

extern "C" void BSPathingLOSGridMap_Initialize(BSPathingLOSGridMap* self, void* arCenter, float afRadius)
{
    BSReadWriteLock_LockForWrite(&self->unk78);
    BSPathingLocation_operator_assign(&self->unk40, arCenter);
    self->fRadius = afRadius;

    Stack navmeshes;
    BSTObjectArenaScrapAllocBase_ctor(&navmeshes);

    void* table = BSTSingletonExplicit_BSPathingCellManager_QinstancePtr_pInstanceS;
    __m128 zero = _mm_setzero_ps();
    navmeshes.unk08 = nullptr;
    navmeshes.unk10 = &navmeshes.unk08;
    navmeshes.unk18 = nullptr;
    *reinterpret_cast<__m128i*>(reinterpret_cast<uint8_t*>(&navmeshes) + 0x20) = _mm_castps_si128(zero);
    *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(&navmeshes) + 0x30) = nullptr;
    navmeshes.unk38 = 0;

    void** vtbl = *reinterpret_cast<void***>(table);
    reinterpret_cast<void(*)(void*, void*, float, void*)>(vtbl[7])(table, &self->unk40, afRadius, &navmeshes);

    if (navmeshes.unk38 != 0) {
        BSPathingLOSGridMap_Setup(self, &navmeshes);
    } else {
        self->fRadius = 0.0f;
    }

    BSReadWriteLock_UnlockWrite(&self->unk78);
    BSTObjectArena_dtor_BSNavmesh(&navmeshes);
}
}   // namespace ns_BSPathingLOSGridMap_Initialize

// @f4 0x14251b480  bspathfinding/BSPathingLOSGridMap.cpp:452
namespace ns_BSPathingLOSGridMap_Clear {


template <class Key>
struct BSTScatterTableDefaultHashPolicy {};


template <class Key, class Value, class Storage>
struct BSTScatterTableEntry {
    Key key;
    Value value;
    BSTScatterTableEntry* next;
};

template <class Key, class Value, class Storage, class Hash, class Allocator,
          unsigned int Alignment>
struct BSTScatterTableTraits {
    typedef Key key_type;
    typedef Value mapped_type;
    typedef BSTScatterTableEntry<Key, Value, Storage> entry_type;
};

template <class Traits>
struct BSTScatterTableKernel {
    typedef typename Traits::key_type Key;
    typedef typename Traits::mapped_type Value;
    typedef typename Traits::entry_type Entry;

    struct iterator {
        Entry* current;
        Entry* limit;

        iterator(Entry* entries, unsigned int capacity)
            : current(0), limit(0) {
            if (entries) {
                limit = entries + capacity;
                current = entries;
                bool done;
                do {
                    done = current >= limit || current->next;
                    if (!done)
                        ++current;
                } while (!done);
            }
        }

        explicit iterator(Entry* last) : current(last), limit(last) {}

        Value operator*() const { return current ? current->value : 0; }

        bool operator!=(const iterator& other) const {
            return current != other.current;
        }

        iterator& operator++() {
            do {
                ++current;
            } while (current < limit && !current->next);
            return *this;
        }
    };

    iterator begin() {
        return iterator(entries, capacity);
    }

    iterator end() {
        Entry* last = entries ? entries + capacity : 0;
        return iterator(last);
    }

    static void NoOpFunctor(const Key&, const Value&);

    void clear() {
        Entry* entry = entries;
        if (entry) {
            unsigned int remaining = capacity;
            while (remaining) {
                --remaining;
                if (entry->next) {
                    NoOpFunctor(entry->key, entry->value);
                    entry->next = 0;
                }
                ++entry;
            }
        } else {
            capacity = 0;
        }
        freeCount = capacity;
        freeIndex = capacity;
    }

private:
    unsigned char tableState[0xC];
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int freeIndex;
    unsigned char allocatorState[0x10];
    Entry* entries;
};

template <class Key, class Value>
class BSTHashMap : public BSTScatterTableKernel<BSTScatterTableTraits<
    Key, Value, BSTScatterTableDefaultKVStorage,
    BSTScatterTableDefaultHashPolicy<Key>,
    BSTScatterTableHeapAllocator<BSTScatterTableEntry<
        Key, Value, BSTScatterTableDefaultKVStorage> >, 8> > {};

class BSPathingLOSGridMap {
public:
    virtual ~BSPathingLOSGridMap();
    void Clear();

private:
    BSTHashMap<unsigned int, BSPathingLOSGrid*> NavMeshToLOSGridMap;
    float fPercentSeen;
    uint64_t Center[6];
    float fRadius;
    float fSightRadius;
    BSReadWriteLock Lock;
    unsigned int iRefCount;
};

// src: PC_PDB_2019 0x14251b480
void BSPathingLOSGridMap::Clear() {
    Lock.LockForWrite();
    for (auto it = NavMeshToLOSGridMap.begin(); it != NavMeshToLOSGridMap.end(); ++it)
        delete *it;
    NavMeshToLOSGridMap.clear();
    Lock.UnlockWrite();
}
}   // namespace ns_BSPathingLOSGridMap_Clear

// @f4 0x14251b590  bspathfinding/BSPathingLOSGridMap.cpp:472
namespace ns_BSPathingLOSGridMap_ClearSeen {
void BSPathingLOSGridMap_Clear(void* object);
void BSPathingLOSGridMap_Initialize(void* object, void* member, float value);

// Resets the 32-bit value at +0x38, runs BSPathingLOSGridMap_Clear, then BSPathingLOSGridMap_Initialize with the member at +0x40 and the float at +0x70.
void BSPathingLOSGridMap_ClearSeen(char* object)
{
    *reinterpret_cast<uint32_t*>(object + 0x38) = 0;
    BSPathingLOSGridMap_Clear(object);
    BSPathingLOSGridMap_Initialize(object, object + 0x40, *reinterpret_cast<float*>(object + 0x70));
}
}   // namespace ns_BSPathingLOSGridMap_ClearSeen

// @f4 0x14251b5d0  bspathfinding/BSPathingLOSGridMap.cpp:509
namespace ns_BSPathingLOSGridMap_CopyTo {
struct Entry
{
	uint32_t key;
	uint32_t unk04;
	void* value;
	void* next;
};


struct BSPathingLOSGridMap;

struct SourceRef
{
	BSPathingLOSGridMap* target;
};

struct BSPathingLOSGridMap
{
	void* unk00;
	void* unk08;
	uint32_t unk10;
	uint32_t NavMeshToLOSGridMap_uiSize;
	void* unk18;
	void* NavMeshToLOSGridMap_pTerminator;
	void* unk28;
	Entry* NavMeshToLOSGridMap_pTable;
	uint32_t fPercentSeen;
	uint32_t unk3C;
	BSPathingLocation Center;
	uint32_t fRadius;
	uint32_t fSightRadius;
	BSSpinLock lock;

	void BSPathingLOSGridMap_CopyTo(BSPathingLOSGridMap& dst);
};

void BSReadWriteLock_LockForRead(BSSpinLock* lock);
void BSReadWriteLock_UnlockRead(BSSpinLock* lock);
int BSPathingLOSGridMap_lambda_21c00a25_operator_call(SourceRef* ref, uint32_t key, void* value);
void BSPathingLocation_operator_assign(BSPathingLocation* dst, BSPathingLocation* src);

struct LockGuard_BSPathingLOSGridMap_CopyTo
{
	explicit LockGuard_BSPathingLOSGridMap_CopyTo(BSSpinLock* l) : lock(l) { BSReadWriteLock_LockForRead(lock); }
	void Release() { if (lock) BSReadWriteLock_UnlockRead(lock); }
	BSSpinLock* lock;
};

struct EntryRange
{
	EntryRange(Entry* data, uint32_t count) : cur(0), end(0)
	{
		if (data) {
			cur = data;
			end = data + count;
		}
	}
	Entry* cur;
	Entry* end;
};

static bool IsEmpty(const Entry* cur, const Entry* end)
{
	return cur < end && cur->next == 0;
}

void BSPathingLOSGridMap::BSPathingLOSGridMap_CopyTo(BSPathingLOSGridMap& arCopy)
{
	LockGuard_BSPathingLOSGridMap_CopyTo guard(&lock);
	Entry* data = NavMeshToLOSGridMap_pTable;
	SourceRef ref;
	ref.target = &arCopy;
	Entry* last = 0;
	EntryRange range(data, NavMeshToLOSGridMap_uiSize);
	if (data) {
		while (IsEmpty(range.cur, range.end))
			++range.cur;
	}
	if (NavMeshToLOSGridMap_pTable)
		last = NavMeshToLOSGridMap_pTable + NavMeshToLOSGridMap_uiSize;
	int result = 1;
	while (range.cur != last && result == 1) {
		result = BSPathingLOSGridMap_lambda_21c00a25_operator_call(&ref, range.cur->key, range.cur->value);
		++range.cur;
		while (IsEmpty(range.cur, range.end))
			++range.cur;
	}
	arCopy.fPercentSeen = fPercentSeen;
	BSPathingLocation_operator_assign(&arCopy.Center, &Center);
	arCopy.fRadius = fRadius;
	arCopy.fSightRadius = fSightRadius;
	guard.Release();
}
}   // namespace ns_BSPathingLOSGridMap_CopyTo

// @f4 0x14251bc20  bspathfinding/BSPathingLOSGridMap.cpp:614
namespace ns_BSPathingLOSGridMap_IsLocationSeen {
struct BSPathingLocation
{
    char pad00[0x10];
    uint32_t* pNavMesh;                      // 0x10
    char pad18[0x10];
    uint16_t usTriangle;                      // 0x28: 0xffff when unassigned
};


struct HashEntry
{
    uint32_t key;                       // 0x00
    Handler* value;           // 0x08
    HashEntry* next;          // 0x10: null when the slot is empty
};

struct HashTable
{
    uint32_t pad00;
    uint32_t capacity;                  // 0x04: power of two
    uint32_t free;                      // 0x08
    uint32_t pad0c;
    HashEntry* sentinel;      // 0x10: end of a chain
    uint64_t pad18;
    HashEntry* entries;       // 0x20
};

void BSCRC32_GenerateCRC_2(uint32_t* hash, uint32_t key, uint32_t seed);
bool BSPathingLOSGrid_IsLocationSeen(Handler* handler, BSPathingLocation* request);

inline HashEntry* Find(HashTable* table, HashEntry* entries, uint32_t hash, uint32_t key)
{
    HashEntry* result = 0;
    if (entries)
    {
        HashEntry* entry = &entries[hash & (table->capacity - 1)];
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
            } while (entry && entry != table->sentinel);
        }
    }
    return result;
}

struct BSPathingLOSGridMap
{
    char pad00[0x10];
    HashTable table;          // 0x10

    bool BSPathingLOSGridMap_IsLocationSeen(BSPathingLocation* request);
};

bool BSPathingLOSGridMap::BSPathingLOSGridMap_IsLocationSeen(BSPathingLocation* request)
{
    if (!request->pNavMesh || request->usTriangle == 0xffff)
        return false;
    uint32_t pNavMesh = *request->pNavMesh;
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, pNavMesh, 0);
    HashEntry* found = Find(&table, table.entries, hash, pNavMesh);
    bool ok = found != 0;
    Handler* handler = 0;
    if (ok)
        handler = found->value;
    if (!ok)
        return false;
    return BSPathingLOSGrid_IsLocationSeen(handler, request);
}
}   // namespace ns_BSPathingLOSGridMap_IsLocationSeen

// @f4 0x14251bcf0  bspathfinding/BSPathingLOSGridMap.cpp:631
namespace ns_BSPathingLOSGridMap_SetLocationSeen {
namespace BSCRC32 {
void GenerateCRC(unsigned int& arCRC, unsigned int auiData, unsigned int auiSeed);
}

class BSPathingLocation;

class BSPathingLOSGrid
{
public:
    bool SetLocationSeen(const BSPathingLocation& arLocation, bool abSeen);
};


class BSPathingLocation
{
public:
    unsigned char pad00[0x10];
    BSNavmeshInfo* pCell;
    unsigned char pad18[0x10];
    unsigned short usTriangle;
};

struct GridMapEntry
{
    unsigned int uiKey;
    BSPathingLOSGrid* pValue;
    GridMapEntry* pNext;
};

struct GridMap
{
    bool GetAt(unsigned int auiKey, BSPathingLOSGrid*& arValue) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, auiKey, 0);
        GridMapEntry* pFound = 0;
        if (pEntries) {
            GridMapEntry* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
            if (pEntry && pEntry->pNext) {
                do {
                    if (pEntry->uiKey == auiKey) {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                    if (!pEntry)
                        break;
                } while (pEntry != pSentinel);
            }
        }
        bool bFound = pFound != 0;
        if (bFound)
            arValue = pFound->pValue;
        return bFound;
    }

    unsigned int uiPad00;
    unsigned int uiCapacity;
    unsigned int uiFree;
    unsigned int uiGood;
    GridMapEntry* pSentinel;
    void* pAllocatorPad;
    GridMapEntry* pEntries;
};

class BSPathingLOSGridMap
{
public:
    bool SetLocationSeen(const BSPathingLocation& arLocation, bool abSeen);

    unsigned char pad00[0x10];
    GridMap kGrids;
};

// src: PC_PDB_2019 0x14251bcf0
bool BSPathingLOSGridMap::SetLocationSeen(const BSPathingLocation& arLocation, bool abSeen)
{
    if (arLocation.pCell && arLocation.usTriangle != 0xffff) {
        BSPathingLOSGrid* pGrid;
        if (kGrids.GetAt(arLocation.pCell->NavMeshID, pGrid))
            return pGrid->SetLocationSeen(arLocation, abSeen);
    }
    return false;
}
}   // namespace ns_BSPathingLOSGridMap_SetLocationSeen

// @f4 0x14251bdd0  bspathfinding/BSPathingLOSGridMap.cpp:666
namespace ns_BSPathingLOSGridMap_Read {
extern "C" void BSPathingStream_Trait_Read_BSPathingLOSGrid(void* self, void* ptr);
extern "C" void BSPathingLocation_Read(void* self, void* ptr);

struct BSPathingLOSGridMap {
    uint8_t unk00[0x38];
    uint8_t unk38[0x38];
    uint8_t unk70[4];
    uint8_t unk74[4];
};

extern "C" void BSPathingLOSGridMap_Read(BSPathingLOSGridMap* self, void* aStream)
{
    BSPathingStream_Trait_Read_BSPathingLOSGrid(aStream, self->unk00 + 8);
    void** vt = *reinterpret_cast<void***>(aStream);
    reinterpret_cast<void(*)(void*, void*)>(vt[1])(aStream, self->unk38);
    BSPathingLocation_Read(self->unk70 - 0x30, aStream);
    vt = *reinterpret_cast<void***>(aStream);
    reinterpret_cast<void(*)(void*, void*)>(vt[1])(aStream, self->unk70);
    vt = *reinterpret_cast<void***>(aStream);
    reinterpret_cast<void(*)(void*, void*)>(vt[1])(aStream, self->unk74);
}
}   // namespace ns_BSPathingLOSGridMap_Read

// @f4 0x14251be30  bspathfinding/BSPathingLOSGridMap.cpp:677
namespace ns_BSPathingLOSGridMap_Write {
extern "C" void BSPathingStream_Trait_Write_BSPathingLOSGrid(void* self, void* ptr);
extern "C" void BSPathingLocation_Write(void* self, void* ptr);


struct Vtbl {
    uint8_t unk00[0x8];
    void (*fn08)(void* self, float value);
};

extern "C" void BSPathingLOSGridMap_Write(BSPathingLOSGridMap* self, void* aStream)
{
    BSPathingStream_Trait_Write_BSPathingLOSGrid(aStream, reinterpret_cast<uint8_t*>(self) + 8);
    Vtbl* vtbl = *reinterpret_cast<Vtbl**>(aStream);
    vtbl->fn08(aStream, self->fPercentSeen);
    BSPathingLocation_Write(reinterpret_cast<uint8_t*>(self) + 0x40, aStream);
    vtbl = *reinterpret_cast<Vtbl**>(aStream);
    vtbl->fn08(aStream, self->fRadius);
    vtbl = *reinterpret_cast<Vtbl**>(aStream);
    vtbl->fn08(aStream, self->fSightRadius);
}
}   // namespace ns_BSPathingLOSGridMap_Write

// @f4 0x14251c150  bspathfinding/BSPathingLOSGridMap.cpp:250
namespace ns_BSPathingLOSGrid_Setup_BSNavmeshInfo {
uint64_t BSNavmeshInfo_GetNavMesh_BSTSmartPointer(uint64_t, uint64_t);
uint64_t BSPathingLOSGrid_Setup_BSTSmartPointer(uint64_t, uint64_t);
class BSNavmesh {
public:

    virtual uint64_t Invoke(uint32_t) = 0;
};

uint64_t BSPathingLOSGrid_Setup_BSNavmeshInfo(uint64_t self, uint64_t apNavMeshInfo)
{
    uint64_t outputValue1;
    uint64_t result;
    *reinterpret_cast<uint64_t*>(self + 0x20) = apNavMeshInfo;
    outputValue1 = 0;
    const uint64_t callResult331 = BSNavmeshInfo_GetNavMesh_BSTSmartPointer(apNavMeshInfo, reinterpret_cast<uintptr_t>(&outputValue1));
    if (!(static_cast<uint8_t>(callResult331) != 0)) {
        *reinterpret_cast<uint64_t*>(self + 0x20) = 0;
        const uint64_t value651 = outputValue1;
        if (!(value651 == 0)) {
            const uint32_t atomicValue751 = static_cast<uint32_t>(reinterpret_cast<std::atomic<uint32_t>*>(value651 + 0x8)->fetch_sub(1) - 1);
            if (!(atomicValue751 != 0)) {
                const uint64_t value811 = *reinterpret_cast<const uint64_t*>(value651);
                const uint64_t callResult891 = reinterpret_cast<BSNavmesh*>(value651)->Invoke(1);
                result = callResult891;
            } else {
                result = callResult331;
            }
        } else {
            result = callResult331;
        }
    } else {
        const uint64_t callResult601 = BSPathingLOSGrid_Setup_BSTSmartPointer(self, reinterpret_cast<uintptr_t>(&outputValue1));
        const uint64_t value651 = outputValue1;
        if (!(value651 == 0)) {
            const uint32_t atomicValue751 = static_cast<uint32_t>(reinterpret_cast<std::atomic<uint32_t>*>(value651 + 0x8)->fetch_sub(1) - 1);
            if (!(atomicValue751 != 0)) {
                const uint64_t value811 = *reinterpret_cast<const uint64_t*>(value651);
                const uint64_t callResult891 = reinterpret_cast<BSNavmesh*>(value651)->Invoke(1);
                result = callResult891;
            } else {
                result = callResult601;
            }
        } else {
            result = callResult601;
        }
    }
    return result;
}
}   // namespace ns_BSPathingLOSGrid_Setup_BSNavmeshInfo

// @f4 0x14251c370  bspathfinding/BSPathingLOSGridMap.cpp:289
namespace ns_BSPathingLOSGrid_CopyTo {
// src: reasoned name. Copies this collection into another: every item goes through the add-to-target functor
// (BSPathingLOSGridMap_lambda_cf1976af_operator_call) until it asks to stop, then the field at +0x20 is copied over.

struct Item;
struct BSPathingLOSGrid;

enum ForEachResult
{
    kStop = 0,
    kContinue = 1
};

struct AddToCollectionFunctor
{
    ForEachResult BSPathingLOSGridMap_lambda_cf1976af_operator_call(Item* item);

    BSPathingLOSGrid* target;
};

class BSNavmeshInfo;
struct BSPathingLOSGrid
{
    void CopyTo(BSPathingLOSGrid& target);

    Item** begin() { Item** p = 0; if (size) p = items; return p; }
    Item** end() { Item** p = 0; if (size) p = items + size; return p; }

    void* unk00;          // 00
    Item** items;         // 08
    uint32_t LOSGridCells_iAllocSize;    // 10
    uint32_t unk14;       // 14
    uint32_t size;        // 18
    uint32_t unk1c;       // 1c
    BSNavmeshInfo* pNavMeshInfo;          // 20
};

void BSPathingLOSGrid::CopyTo(BSPathingLOSGrid& arCopy)
{
    AddToCollectionFunctor add = { &arCopy };
    for (Item** it = begin(), **last = end(); it != last; ++it) {
        if (add.BSPathingLOSGridMap_lambda_cf1976af_operator_call(*it) != kContinue)
            break;
    }
    arCopy.pNavMeshInfo = pNavMeshInfo;
}
}   // namespace ns_BSPathingLOSGrid_CopyTo

// @f4 0x14251c6e0  bspathfinding/BSPathingLOSGridMap.cpp:328
namespace ns_BSPathingLOSGrid_IsLocationSeen {
extern "C" bool BSPathingLocation_GetNavMesh_BSTSmartPointer(void* self, void** out);
extern "C" uint32_t BSNavmesh_GetGridIndex(void* a, void* b);
extern "C" bool BSPathingLOSGridCell_IsLocationSeen(void* a, void* b);

struct BSPathingLOSGrid {
    uint8_t unk00[8];
    void** LOSGridCells_pBuffer;
    uint8_t unk10[8];
    uint32_t LOSGridCells_iSize;
};

extern "C" bool BSPathingLOSGrid_IsLocationSeen(const BSPathingLOSGrid* self, void* arLocation)
{
    void* spmesh = nullptr;
    bool b;
    if (BSPathingLocation_GetNavMesh_BSTSmartPointer(arLocation, &spmesh)) {
        uint32_t idx = BSNavmesh_GetGridIndex(spmesh, arLocation);
        if (idx < self->LOSGridCells_iSize) {
            void** arr = self->LOSGridCells_pBuffer;
            b = BSPathingLOSGridCell_IsLocationSeen(arr[idx], arLocation);
        } else {
            b = false;
        }
    } else {
        b = false;
    }
    void* ptr = spmesh;
    if (ptr != nullptr) {
        RefCounted* rc = reinterpret_cast<RefCounted*>(ptr);
        long old = _InterlockedExchangeAdd(&rc->refCount, -1);
        if (old - 1 == 0) {
            void** vtbl = *reinterpret_cast<void***>(rc);
            reinterpret_cast<void(*)(void*, int)>(vtbl[0])(rc, 1);
        }
    }
    return b;
}
}   // namespace ns_BSPathingLOSGrid_IsLocationSeen

// @f4 0x14251c8c0  bspathfinding/BSPathingLOSGridMap.cpp:392
namespace ns_BSPathingLOSGrid_Read {
// One converted entry: a single pointer-sized value.
struct Entry {
    void* value;
};

// The object the entries are read from. Only the two count readers are used.
struct BSPathingStreamRead {
    virtual void Reserved0();
    virtual void Reserved1();
    virtual void Reserved2();
    virtual void Reserved3();
    virtual void GetEntryCount(uint32_t* outCount);
    virtual void Reserved5();
    virtual void Reserved6();
    virtual void Reserved7();
    virtual void Reserved8();
    virtual void Reserved9();
    virtual void Reserved10();
    virtual void Reserved11();
    virtual void GetSelectedCount(uint32_t* outCount);
};

// The resolver singleton the final value comes from.
struct BSNavmeshInfoMap {
    virtual void Reserved0();
    virtual void GetNavMeshInfoFixID();
    virtual void* Resolve(uint32_t count);
};

// The list the entries are collected into.
struct BSPathingLOSGrid {
    BSTArrayBase base;
    BSTArrayHeapAllocator allocator;
    void* field18;
    void* pNavMeshInfo;
};

extern BSNavmeshInfoMap* BSTSingletonExplicit_BSNavmeshInfoMap_QinstancePtr_pInstanceS;

void BSTArray_BSPathingLOSGridCell_BSTArrayHeapAllocator_SetSize(BSTArrayHeapAllocator* allocator, uint32_t count);
void BSPathingStream_Trait_BSPathingLOSGridCell_Read(BSPathingStreamRead* source, Entry* entry);

void BSPathingLOSGrid_Read(BSPathingLOSGrid* list, BSPathingStreamRead& aStream)
{
    uint32_t count;
    aStream.GetEntryCount(&count);
    BSTArray_BSPathingLOSGridCell_BSTArrayHeapAllocator_SetSize(&list->allocator, count);
    for (uint32_t i = 0; i < count; ++i)
        BSPathingStream_Trait_BSPathingLOSGridCell_Read(&aStream, static_cast<Entry*>(list->allocator.data) + i);
    count = 0;
    aStream.GetSelectedCount(&count);
    if (count != 0)
        list->pNavMeshInfo = BSTSingletonExplicit_BSNavmeshInfoMap_QinstancePtr_pInstanceS->Resolve(count);
    else
        list->pNavMeshInfo = 0;
}
}   // namespace ns_BSPathingLOSGrid_Read

// @f4 0x14251c970  bspathfinding/BSPathingLOSGridMap.cpp:401
namespace ns_BSPathingLOSGrid_Write {
// src: reasoned. The pathing save stream; vtable slot 4 writes a count and slot 11 writes an id.
class BSPathingStreamWrite {
public:
    virtual ~BSPathingStreamWrite();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void WriteCount(uint32_t count);
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk10();
    virtual void WriteID(uint32_t id);
};

// src: reasoned. One line-of-sight grid cell; vtable slot 2 saves it.
class BSPathingLOSGridCell {
public:
    virtual ~BSPathingLOSGridCell();
    virtual void Read();
    virtual void Save(BSPathingStreamWrite& stream);
};


// src: RTTI (.?AVBSPathingLOSGrid@@); fields from this function
class BSPathingLOSGrid {
public:
    virtual ~BSPathingLOSGrid();

    BSPathingLOSGridCell** cells;   // 08 (array storage)
    void* unk10;
    uint32_t cellCount;       // 18
    uint32_t unk1C;
    BSNavmeshInfo* owner;   // 20
};

// src: RTTI (slot 2 of BSPathingLOSGrid's vtable) and a reasoned name. Writes the cell count, every cell, and the
// owner's id (0 without one).
void Save(BSPathingLOSGrid* grid, BSPathingStreamWrite& aStream)
{
    uint32_t count = grid->cellCount;
    aStream.WriteCount(count);
    for (uint32_t i = 0; i < count; ++i) {
        grid->cells[i]->Save(aStream);
    }
    aStream.WriteID(grid->owner ? grid->owner->NavMeshID : 0);
}
}   // namespace ns_BSPathingLOSGrid_Write

// @f4 0x14251ca30  bspathfinding/BSPathingLOSGridMap.cpp:42
namespace ns_BSPathingLOSGridCell_CopyTo {
void BSTArray_char_BSTArrayHeapAllocator_CopyTo_char_BSTArrayHeapAllocator(const void* source, void* target);

// Copies the object into the target: the part at +0x10 with BSTArray_char_BSTArrayHeapAllocator_CopyTo_char_BSTArrayHeapAllocator, the byte at +0x8, the pointer at +0x28 and
// the 32-bit value at +0x30.
void BSPathingLOSGridCell_CopyTo(const char* object, char* arCopy)
{
    BSTArray_char_BSTArrayHeapAllocator_CopyTo_char_BSTArrayHeapAllocator(object + 0x10, arCopy + 0x10);
    arCopy[8] = object[8];
    *reinterpret_cast<void**>(arCopy + 0x28) = *reinterpret_cast<void* const*>(object + 0x28);
    *reinterpret_cast<uint32_t*>(arCopy + 0x30) = *reinterpret_cast<const uint32_t*>(object + 0x30);
}
}   // namespace ns_BSPathingLOSGridCell_CopyTo

// @f4 0x14251ccf0  bspathfinding/BSPathingLOSGridMap.cpp:147
namespace ns_BSPathingLOSGridCell_IsLocationSeen {
class BSNavmesh {
public:
    virtual void* Destroy(uint32_t flags);
    uint32_t uiRefCount;
};

struct IdTable {
    uint16_t* ids;
    void* unk08;
    uint32_t count;
};

struct Source;

struct BSPathingLOSGridCell {
    void* unk00;
    uint8_t bAllSeen;
    int8_t* SeenTriangleList_pBuffer;
    void* unk18;
    uint32_t SeenTriangleList_iSize;
    Source* pNavMeshInfo;
    uint32_t iNavMeshGridCellIndex;
    bool IsLocationSeen(BSPathingLocation* key);
};

bool BSNavmeshInfo_GetNavMesh_BSTSmartPointer(Source* source, BSNavmesh** out);
IdTable* BSNavmesh_GetTrianglesForGridCell(BSNavmesh* held, uint32_t index);

static void ReleaseHeld(BSNavmesh* held)
{
    if (held) {
        if (_InterlockedDecrement((long*)&held->uiRefCount) == 0)
            held->Destroy(1);
    }
}

static bool Lookup(BSPathingLOSGridCell* self, BSNavmesh* held, BSPathingLocation* key)
{
    IdTable* table = BSNavmesh_GetTrianglesForGridCell(held, self->iNavMeshGridCellIndex);
    uint32_t n = table->count;
    if (n != self->SeenTriangleList_iSize)
        return false;
    for (uint32_t i = 0; i < n; ++i) {
        if (table->ids[i] == key->usTriangle)
            return self->SeenTriangleList_pBuffer[i] > 0;
    }
    return false;
}

bool BSPathingLOSGridCell::IsLocationSeen(BSPathingLocation* arLocation)
{
    if (bAllSeen)
        return true;
    BSNavmesh* spmesh = 0;
    bool result;
    if (!BSNavmeshInfo_GetNavMesh_BSTSmartPointer(pNavMeshInfo, &spmesh))
        result = false;
    else
        result = Lookup(this, spmesh, arLocation);
    ReleaseHeld(spmesh);
    return result;
}
}   // namespace ns_BSPathingLOSGridCell_IsLocationSeen

// @f4 0x14251cee0  bspathfinding/BSPathingLOSGridMap.cpp:225
namespace ns_BSPathingLOSGridCell_Read {
class BSNavmeshInfo;

class BSPathingStreamRead {
public:
    virtual ~BSPathingStreamRead();
    virtual bool ReadFloat(float& value);
    virtual bool ReadDouble(double& value);
    virtual bool ReadInt64(__int64& value);
    virtual void ReadUInt(unsigned int& value);
    virtual bool ReadInt(int& value);
    virtual bool ReadUShort(unsigned short& value);
    virtual bool ReadShort(short& value);
    virtual bool ReadByte(unsigned char& value);
    virtual bool ReadChar(char& value);
    virtual bool ReadBool(bool& value);
    virtual bool DoReadNumericID(unsigned int& value, bool& resolved);
    virtual bool ReadNumericID(unsigned int& value);
};

class BSNavmeshInfoMap {
public:
    virtual ~BSNavmeshInfoMap();
    virtual BSNavmeshInfo* GetNavMeshInfoFixID(unsigned int formID);
    virtual BSNavmeshInfo* GetNavMeshInfo(unsigned int formID);
};

extern "C" BSNavmeshInfoMap* BSTSingletonExplicit_BSNavmeshInfoMap_QinstancePtr_pInstanceS;

template <class T, class Allocator = BSTArrayHeapAllocator> class BSTArray : public Allocator, public BSTArrayBase {
public:
    bool SetSize(uint32_t count);
    T& operator[](uint32_t index) { return static_cast<T*>(this->data)[index]; }
};

class BSPathingLOSGridCell {
public:
    virtual void Read(BSPathingStreamRead& stream);

private:
    bool allTrianglesSeen;
    BSTArray<char> seenTriangles;
    BSNavmeshInfo* navmesh;
    unsigned int cellID;
};

// src: PC_PDB_2019 0x14251cee0
void BSPathingLOSGridCell::Read(BSPathingStreamRead& aStream)
{
    aStream.ReadBool(allTrianglesSeen);
    {
        unsigned int count;
        aStream.ReadUInt(count);
        seenTriangles.SetSize(count);
        for (unsigned int index = 0; index < count; ++index)
            aStream.ReadChar(seenTriangles[index]);
    }

    {
        unsigned int formID = 0;
        aStream.ReadNumericID(formID);
        if (formID)
            navmesh = BSTSingletonExplicit_BSNavmeshInfoMap_QinstancePtr_pInstanceS->GetNavMeshInfo(formID);
        else
            navmesh = 0;
    }
    aStream.ReadUInt(cellID);
}
}   // namespace ns_BSPathingLOSGridCell_Read

// @f4 0x14251cfb0  bspathfinding/BSPathingLOSGridMap.cpp:236
namespace ns_BSPathingLOSGridCell_Write {
struct BSPathingStreamWrite
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20(uint32_t value);
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48(uint8_t value);
    virtual void unk50(uint8_t value);
    virtual void DoWriteNumericID(uint32_t value);
};

struct BSPathingLOSGridCell
{
    uint64_t unk00;
    uint8_t bAllSeen;
    uint8_t unk09[0x7];
    uint8_t* SeenTriangleList_pBuffer;
    uint64_t unk18;
    uint32_t SeenTriangleList_iSize;
    uint32_t unk24;
    uint32_t* pNavMeshInfo;
    uint32_t iNavMeshGridCellIndex;
};

void BSPathingLOSGridCell_Write(const BSPathingLOSGridCell* source, BSPathingStreamWrite& aStream)
{
    aStream.unk50(source->bAllSeen);

    uint32_t count = source->SeenTriangleList_iSize;
    aStream.unk20(count);

    for (uint32_t i = 0; i < count; ++i)
        aStream.unk48(source->SeenTriangleList_pBuffer[i]);

    uint32_t extra = 0;
    if (source->pNavMeshInfo != 0)
        extra = *source->pNavMeshInfo;
    aStream.DoWriteNumericID(extra);

    aStream.unk20(source->iNavMeshGridCellIndex);
}
}   // namespace ns_BSPathingLOSGridCell_Write

// @f4 0x14251d1a0  bspathfinding/BSPathingLOSGridMap.cpp:513
namespace ns_BSPathingLOSGridMap_lambda_21c00a25_operator_call {
extern char MemoryManager_Instance_cbuffer;      // the memory manager
extern int MemoryManager_Instance_uiinitFence;       // its initialization state (2 = ready)

void MemoryManager_UpdateInitState(void* manager, int* state) throw();

class BSTArrayHeapAllocator_ctor_ : public BSTArrayHeapAllocator
{
public:
    BSTArrayHeapAllocator_ctor_() throw();
};

struct BSTArrayBase_ctor_ : public BSTArrayBase
{
    BSTArrayBase_ctor_() throw();
};

template <class T>
class LocalBSTArray : public BSTArrayHeapAllocator_ctor_, public BSTArrayBase_ctor_
{
public:
    LocalBSTArray() throw() {}
};

// src: RTTI (??_7BSPathingLOSGrid@@6B@)
class BSNavmeshInfo;
class BSPathingLOSGrid
{
public:
    BSPathingLOSGrid() throw() : extra(0) {}
    virtual ~BSPathingLOSGrid();

    static void* operator new(size_t size) throw()
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return reinterpret_cast<MemoryManager*>(&MemoryManager_Instance_cbuffer)->Allocate(size, 0, false);
    }

    LocalBSTArray<uint32_t> cells;     // 0x08
    BSNavmeshInfo* extra;                            // 0x20
};

class GridSource;
void BSPathingLOSGrid_CopyTo(GridSource* source, BSPathingLOSGrid* grid);

void BSCRC32_GenerateCRC_2(uint32_t* hash, uint32_t key, uint32_t seed);

struct GridEntry;

struct GridMap {
    char pad00[0x20];
    GridEntry* entries;   // 0x20

    bool BSTScatterTableKernel_SetAt_BSPathingLOSGrid_NoOpPreviousValueFunctor(GridEntry* table, uint32_t hash, const uint32_t* key, BSPathingLOSGrid** value,
                       bool* inserted);
    void BSTScatterTableBase_Rehash_BSPathingLOSGrid();          // grow
};

struct GridCache {
    char pad00[0x10];
    GridMap grids;        // 0x10
};

struct GridOwner {
    int BSPathingLOSGridMap_lambda_21c00a25_operator_call(uint32_t key, GridSource* source);

    GridCache* cache;
};

int GridOwner::BSPathingLOSGridMap_lambda_21c00a25_operator_call(uint32_t auiNavmeshID, GridSource* apLOSGrid)
{
    uint32_t id = auiNavmeshID;
    BSPathingLOSGrid* pnewLOSGrid = new BSPathingLOSGrid();
    BSPathingLOSGrid_CopyTo(apLOSGrid, pnewLOSGrid);
    GridMap* grids = &cache->grids;
    uint32_t hashValue;
    BSCRC32_GenerateCRC_2(&hashValue, id, 0);
    uint32_t hash = hashValue;
    bool inserted;
    while (!grids->BSTScatterTableKernel_SetAt_BSPathingLOSGrid_NoOpPreviousValueFunctor(grids->entries, hash, &auiNavmeshID, &pnewLOSGrid, &inserted))
        grids->BSTScatterTableBase_Rehash_BSPathingLOSGrid();
    return BSContainer::Continue;
}
}   // namespace ns_BSPathingLOSGridMap_lambda_21c00a25_operator_call

// @f4 0x14251d320  bscore/BSTArray.inl:166
namespace ns_BSTArray_char_BSTArrayHeapAllocator_CopyTo_char_BSTArrayHeapAllocator {
bool BSTArrayBase_SetAllocSize(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t count, uint32_t itemSize);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// A BSTArray of bytes on the heap.
struct ByteArray : public BSTArrayHeapAllocator, public BSTArrayBase {
    struct iterator {
        uint8_t* ptr;
        iterator(uint8_t* ptr) : ptr(ptr) {}
        uint8_t& operator*() const { return *ptr; }
        iterator& operator++() { ++ptr; return *this; }
        bool operator!=(const iterator& other) const { return ptr != other.ptr; }
    };
    iterator begin() const
    {
        uint8_t* first = 0;
        if (size) {
            first = static_cast<uint8_t*>(data);
        }
        return iterator(first);
    }
    iterator end() const
    {
        uint8_t* last;
        if (size == 0) {
            last = 0;
        } else {
            last = static_cast<uint8_t*>(data) + size;
        }
        return iterator(last);
    }

    bool Reserve(uint32_t count)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = this;
        bool result = BSTArrayBase_SetAllocSize(this, reinterpret_cast<IAllocatorFunctor&>(functor), capacity, count, 1);
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        return result;
    }

    void push_back(const uint8_t& value)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, 1);
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != 0xFFFFFFFF) {
            new (static_cast<uint8_t*>(data) + index) uint8_t(value);
        }
    }
};

bool BSTArray_char_BSTArrayHeapAllocator_SetSize(ByteArray* array, uint32_t count);

bool BSTArray_char_BSTArrayHeapAllocator_CopyTo_char_BSTArrayHeapAllocator(const ByteArray* source, ByteArray* arDestArray)
{
    if (arDestArray->size >= source->size) {
        uint32_t index = 0;
        for (const uint8_t& value : *source) {
            static_cast<uint8_t*>(arDestArray->data)[index++] = value;
        }
        BSTArray_char_BSTArrayHeapAllocator_SetSize(arDestArray, source->size);
        return true;
    }
    if (arDestArray->capacity < source->size && !arDestArray->Reserve(source->size)) {
        return false;
    }
    uint32_t oldSize = arDestArray->size;
    uint32_t index = 0;
    for (const uint8_t& value : *source) {
        if (index < oldSize) {
            static_cast<uint8_t*>(arDestArray->data)[index++] = value;
        } else {
            arDestArray->push_back(value);
        }
    }
    return true;
}
}   // namespace ns_BSTArray_char_BSTArrayHeapAllocator_CopyTo_char_BSTArrayHeapAllocator

// @f4 0x14251d4a0  bscore/BSTArray.h:712
namespace ns_BSTArray_ForEach_BSPathingLOSGridCell {
struct Item;
struct Context;

uint32_t BSPathingLOSGridMap_lambda_cf1976af_operator_call(Context* context, Item* item);

// The engine array as the shared header lays it out: allocator (data, capacity), then the count.
struct ItemArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    Item** begin() const { return base.size == 0 ? 0 : static_cast<Item**>(allocator.data); }
    Item** end() const { return base.size == 0 ? 0 : static_cast<Item**>(allocator.data) + base.size; }
};

// Calls a function on each element until one returns something other than 1.
uint32_t BSTArray_ForEach_BSPathingLOSGridCell(ItemArray* items, Context* functor)
{
    Item** it = items->begin();
    Item** end = items->end();
    uint32_t result = 1;
    while (it != end) {
        result = BSPathingLOSGridMap_lambda_cf1976af_operator_call(functor, *it);
        if (result != 1)
            break;
        ++it;
    }
    return result;
}
}   // namespace ns_BSTArray_ForEach_BSPathingLOSGridCell

// @f4 0x14251d510  bscore/BSTScatterTable.h:1505
namespace ns_BSTScatterTableBase_ForEachImpl_BSPathingLOSGrid {
struct Entry {
    int key;
    void* value;
    void* link;
};

static bool IsEmpty(const Entry* current, const Entry* limit) { return current < limit && !current->link; }

struct EntryIterator {
    Entry* current;
    Entry* limit;

    void SkipEmpty()
    {
        while (IsEmpty(current, limit))
            ++current;
    }

    void Advance()
    {
        do {
            ++current;
        } while (current < limit && !current->link);
    }
};

struct EntryTable {
    uint32_t field_00;
    uint32_t count;
    uint64_t pHeap;
    uint64_t EntryPages_Root_pVoidPrev;
    uint64_t EntryPages_Root_pVoidNext;
    Entry* entries;
};

int BSPathingLOSGridMap_lambda_21c00a25_operator_call(Visitor* visitor, int key, void* value);

// Visits each entry that has a link until the callee returns something other than 1.
int BSTScatterTableBase_ForEachImpl_BSPathingLOSGrid(EntryTable* table, Visitor* aFunctor)
{
    Entry* last = 0;
    EntryIterator it = { 0, 0 };
    if (table->entries) {
        it.current = table->entries;
        it.limit = table->entries + table->count;
        it.SkipEmpty();
    }
    if (table->entries)
        last = table->entries + table->count;
    int result = 1;
    while (it.current != last && result == 1) {
        result = BSPathingLOSGridMap_lambda_21c00a25_operator_call(aFunctor, it.current->key, it.current->value);
        it.Advance();
    }
    return result;
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_BSPathingLOSGrid

// @f4 0x14251d5b0  bscore/BSTScatterTable.h:342
namespace ns_BSTScatterTableKernel_GetAt_BSPathingLOSGridMap {
struct TableEntry
{
	uint32_t key;
	void* value;
	TableEntry* next;
};

struct TableHeader
{
	uint32_t unk00;
	uint32_t capacity;
	uint64_t unk08;
	TableEntry* sentinel;
};

// Finds the entry for key in the bucket chain and copies its value out.
bool BSTScatterTableKernel_GetAt_BSPathingLOSGridMap(TableHeader* table, TableEntry* apTable, uint32_t auiHashValue, const uint32_t* aKey, void** aValue)
{
	TableEntry* found = NULL;
	if (apTable)
	{
		TableEntry* entry = &apTable[auiHashValue & (table->capacity - 1)];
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
			} while (entry && entry != table->sentinel);
		}
	}
	bool ok = found != NULL;
	if (ok)
		*aValue = found->value;
	return ok;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BSPathingLOSGridMap

// @f4 0x14251d620  bscore/BSTScatterTable.h:962
namespace ns_BSTScatterTableBase_KillTable_BSPathingLOSGrid {
struct PoolAllocator;

extern int MemoryManager_Instance_uiinitFence;
extern PoolAllocator MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(PoolAllocator* allocator, int* state);
void MemoryManager_Deallocate(PoolAllocator* allocator, void* block, int flags);

void BSTScatterTableBase_KillTable_BSPathingLOSGrid(PoolOwner* owner, void (*aFunctor)(PoolEntry*, void*), bool abFreeMemory)
{
    PoolEntry* entry = owner->entries;
    if (entry != 0) {
        uint32_t remaining = owner->count;
        while (remaining != 0) {
            remaining--;
            if (entry->handle != 0) {
                aFunctor(entry, entry->payload);
                entry->handle = 0;
            }
            entry++;
        }
        if (abFreeMemory) {
            PoolEntry* block = owner->entries;
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, 0);
            owner->count = 0;
            owner->entries = 0;
        }
    } else {
        owner->count = 0;
    }
    owner->field_08 = owner->count;
    owner->field_0C = owner->count;
}
}   // namespace ns_BSTScatterTableBase_KillTable_BSPathingLOSGrid

// @f4 0x14251d6e0  bspathfinding/bspathingstream.h:122
namespace ns_BSPathingStreamRead_Read_BSTArray_char_BSTArrayHeapAllocator {
extern "C" void BSTArray_char_BSTArrayHeapAllocator_SetSize(void* self, uint32_t count);

struct VTable {
    void* pad00[4];
    void (*func20)(void* self, uint32_t* out);
    void* pad28[4];
    void (*func48)(void* self, void* item);
};

struct BSPathingStreamRead {
    VTable* vtable;
};

struct Target {
    void* data;
};

extern "C" bool BSPathingStreamRead_Read_BSTArray_char_BSTArrayHeapAllocator(BSPathingStreamRead* self, Target* arRetVal)
{
    uint32_t count;
    self->vtable->func20(self, &count);
    BSTArray_char_BSTArrayHeapAllocator_SetSize(arRetVal, count);
    for (uint32_t i = 0; i < count; ++i) {
        self->vtable->func48(self, (uint8_t*)arRetVal->data + i);
    }
    return true;
}
}   // namespace ns_BSPathingStreamRead_Read_BSTArray_char_BSTArrayHeapAllocator

// @f4 0x14251d750  bspathfinding/bspathingstream.h:122
namespace ns_BSPathingStreamRead_Read_BSPathingLOSGridCell {
extern "C" void BSTArray_BSPathingLOSGridCell_BSTArrayHeapAllocator_SetSize(void* self, uint32_t count);
extern "C" void BSPathingStream_Trait_BSPathingLOSGridCell_Read(void* self, void* item);

struct BSPathingStreamRead {
    void** vtable;
};

struct Cls_arg {
    void** data;
};

extern "C" bool BSPathingStreamRead_Read_BSPathingLOSGridCell(BSPathingStreamRead* self, Cls_arg* arRetVal)
{
    uint32_t count;
    void** vtbl = self->vtable;
    reinterpret_cast<void(*)(BSPathingStreamRead*, uint32_t*)>(vtbl[4])(self, &count);
    BSTArray_BSPathingLOSGridCell_BSTArrayHeapAllocator_SetSize(arRetVal, count);
    uint32_t i = 0;
    if (count > 0) {
        do {
            void** data = arRetVal->data;
            BSPathingStream_Trait_BSPathingLOSGridCell_Read(self, &data[i]);
            ++i;
        } while (i < count);
    }
    return true;
}
}   // namespace ns_BSPathingStreamRead_Read_BSPathingLOSGridCell

// @f4 0x14251d7d0  bscore/BSTScatterTable.h:438
namespace ns_BSTScatterTableKernel_SetAt_BSPathingLOSGrid_NoOpPreviousValueFunctor {
struct HashEntry
{
    uint32_t key;
    uintptr_t value;
    HashEntry* next;
};

struct HashTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    HashEntry* chainEnd;
};

extern HashEntry* BSTScatterTableKernel_GetNewEntry_BSPathingLOSGrid(HashTable* table, HashEntry* entries);
extern void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t key, uint32_t seed);

inline void Fill(HashEntry* entry, HashEntry* next, const uint32_t* key, const uintptr_t* value)
{
    entry->key = *key;
    entry->value = *value;
    entry->next = next;
}

inline HashEntry* Find(HashTable* table, HashEntry* start, const uint32_t* key)
{
    HashEntry* entry = start;
    do {
        if (entry->key == *key) {
            return entry;
        }
        entry = entry->next;
    } while (entry != table->chainEnd);
    return 0;
}

// Inserts a key and value into a chained scatter table, or updates the value of an existing key.
bool BSTScatterTableKernel_SetAt_BSPathingLOSGrid_NoOpPreviousValueFunctor(HashTable* table, HashEntry* entries, uint32_t auiHashValue, const uint32_t* aKey, const uintptr_t* aValue)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(auiHashValue) & (table->capacity - 1)];
        if (!bucket->next) {
            Fill(bucket, table->chainEnd, aKey, aValue);
            --table->freeCount;
            inserted = true;
        } else {
            HashEntry* found = Find(table, bucket, aKey);
            if (found) {
                found->value = *aValue;
                inserted = true;
            } else {
                HashEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_BSPathingLOSGrid(table, entries);
                if (freeEntry) {
                    uint32_t residentHash;
                    BSCRC32_GenerateCRC_2(&residentHash, bucket->key, 0);
                    HashEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
                    if (bucket == home) {
                        Fill(freeEntry, bucket->next, aKey, aValue);
                        bucket->next = freeEntry;
                    } else {
                        while (home->next != bucket) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                        home->next = freeEntry;
                        Fill(bucket, table->chainEnd, aKey, aValue);
                    }
                    inserted = true;
                }
            }
        }
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BSPathingLOSGrid_NoOpPreviousValueFunctor

// @f4 0x14251d940  bscore/BSTScatterTable.h:1058
namespace ns_BSTScatterTableBase_SetAtImpl_uint_BSPathingLOSGrid_BSTScatterTableKernel {
struct Key {
    uint32_t value;
};

struct Object {
    char field_00[0x20];
    void* field_20;
};

void BSCRC32_GenerateCRC_2(Key* key, uint32_t id, uint32_t flag);
bool BSTScatterTableKernel_SetAt_BSPathingLOSGrid_NoOpPreviousValueFunctor(Object* object, void* first, uint32_t key, uint32_t* id, void* arg, void* extra);
void BSTScatterTableBase_Rehash_BSPathingLOSGrid(Object* object);

// Retries an operation until it succeeds.
void BSTScatterTableBase_SetAtImpl_uint_BSPathingLOSGrid_BSTScatterTableKernel(Object* object, uint32_t* aKey, void* aValue, void* arPreviousValue)
{
    Key key;
    BSCRC32_GenerateCRC_2(&key, *aKey, 0);
    uint32_t value = key.value;
    while (!BSTScatterTableKernel_SetAt_BSPathingLOSGrid_NoOpPreviousValueFunctor(object, object->field_20, value, aKey, aValue, arPreviousValue))
        BSTScatterTableBase_Rehash_BSPathingLOSGrid(object);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_uint_BSPathingLOSGrid_BSTScatterTableKernel

// @f4 0x14251d9d0  bspathfinding/bspathingstream.h:215
namespace ns_BSPathingStreamWrite_Write_BSTArray_char_BSTArrayHeapAllocator {
// Stream used to serialize pathing data.  src: PDB 1.10.155
struct BSPathingStreamWrite;

// Serialization methods, in vtable order.  src: PDB 1.10.155
struct BSPathingStreamWriteVtbl {
    bool (__fastcall *DoWrite)(BSPathingStreamWrite *, const void *);
    bool (__fastcall *DoWrite_2)(BSPathingStreamWrite *, float);
    bool (__fastcall *DoWrite_3)(BSPathingStreamWrite *, unsigned __int64);
    bool (__fastcall *DoWrite_4)(BSPathingStreamWrite *, __int64);
    bool (__fastcall *DoWrite_5)(BSPathingStreamWrite *, unsigned int);
    bool (__fastcall *DoWrite_6)(BSPathingStreamWrite *, int);
    bool (__fastcall *DoWrite_7)(BSPathingStreamWrite *, unsigned short);
    bool (__fastcall *DoWrite_8)(BSPathingStreamWrite *, short);
    bool (__fastcall *DoWrite_9)(BSPathingStreamWrite *, unsigned char);
    bool (__fastcall *DoWrite_10)(BSPathingStreamWrite *, unsigned char);
};

struct BSPathingStreamWrite {
    BSPathingStreamWriteVtbl *vtable;
};

// A BSTArray of bytes: the allocator's data pointer is the buffer and the
// base's size field holds the element count.
struct ByteStreamArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// BSPathingStreamWrite::Write<BSTArray<char, BSTArrayHeapAllocator> >  // src: PDB 1.10.155
bool BSPathingStreamWrite_Write_BSTArray_char_BSTArrayHeapAllocator(BSPathingStreamWrite *stream, const ByteStreamArray *arVal)
{
    __int64 remaining = arVal->size;
    stream->vtable->DoWrite_5(stream, (unsigned int)remaining);

    if ((unsigned int)remaining != 0) {
        __int64 index = 0;
        do {
            const unsigned char *buffer = (const unsigned char *)arVal->data;
            stream->vtable->DoWrite_10(stream, buffer[index]);
            ++index;
            --remaining;
        } while (remaining != 0);
    }
    return true;
}
}   // namespace ns_BSPathingStreamWrite_Write_BSTArray_char_BSTArrayHeapAllocator

// @f4 0x14251da40  bspathfinding/bspathingstream.h:215
namespace ns_BSPathingStreamWrite_Write_BSPathingLOSGridCell {
// The engine's dynamic array (only what this unit uses).
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    uint32_t GetSize() const { return size; }
    const T& operator[](uint32_t auiIndex) const { return static_cast<const T*>(this->data)[auiIndex]; }
};

class BSPathingStreamWrite;

// One cell of a line-of-sight grid.
class BSPathingLOSGridCell {
public:
    virtual ~BSPathingLOSGridCell();
    virtual void Read(BSPathingStreamRead& arStream);
    virtual void Write(BSPathingStreamWrite& arStream) const;
};

// The output side of the pathing serializer.
class BSPathingStreamWrite {
public:
    virtual ~BSPathingStreamWrite();
    virtual bool DoWriteBytes(const void* apData, uint32_t auiSize);
    virtual bool DoWriteString(const char* apString);
    virtual bool DoWriteNumericID(uint32_t auiID);
    virtual bool DoWriteCount(uint32_t auiCount);

    template <class T>
    bool Write(const T& akValue);
};

// Writes the cell count, then every cell.
// src: PC_PDB_2019 0x14251da40
template <>
bool BSPathingStreamWrite::Write<BSTArray<BSPathingLOSGridCell*> >(const BSTArray<BSPathingLOSGridCell*>& akValue) {
    uint32_t uiCount = akValue.GetSize();
    DoWriteCount(uiCount);
    for (uint32_t i = 0; i < uiCount; ++i) {
        akValue[i]->Write(*this);
    }
    return true;
}
}   // namespace ns_BSPathingStreamWrite_Write_BSPathingLOSGridCell

// @f4 0x14251dad0  bscore/BSTArray.inl:43
namespace ns_BSTArray_char_BSTArrayHeapAllocator_ctor_BSPathingLOSGridMap {
extern "C" {
void BSTArrayHeapAllocator_ctor(void* self);
void BSTArrayBase_ctor(void* self);
}

// BSTArray_char_BSTArrayHeapAllocator_ctor_BSPathingLOSGridMap: construct the array allocator and base, then return it.
void* BSTArray_char_BSTArrayHeapAllocator_ctor_BSPathingLOSGridMap(void* array)
{
    BSTArrayHeapAllocator_ctor(array);
    BSTArrayBase_ctor((char*)array + 0x10);
    return array;
}
}   // namespace ns_BSTArray_char_BSTArrayHeapAllocator_ctor_BSPathingLOSGridMap

// @f4 0x14251daf0  bscore/BSTArray.inl:43
namespace ns_BSTArray_BSPathingLOSGridCell_BSTArrayHeapAllocator_ctor {
extern "C" {
void BSTArrayHeapAllocator_ctor(void* self);
void BSTArrayBase_ctor(void* self);
}

// BSTArray_BSPathingLOSGridCell_BSTArrayHeapAllocator_ctor: construct the array allocator and base, then return it.
void* BSTArray_BSPathingLOSGridCell_BSTArrayHeapAllocator_ctor(void* array)
{
    BSTArrayHeapAllocator_ctor(array);
    BSTArrayBase_ctor((char*)array + 0x10);
    return array;
}
}   // namespace ns_BSTArray_BSPathingLOSGridCell_BSTArrayHeapAllocator_ctor

// @f4 0x14251dc30  bspathfinding/BSPathingLOSGridMap.h:258
namespace ns_BSPathingLOSGrid_ctor_BSTSmartPointer {
// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(void* array);
// BSTArrayHeapAllocator::BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_ctor(void* allocator);

// An array on the heap.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct BSTArray {
    BSTArray() { BSTArrayHeapAllocator_ctor(&allocator); BSTArrayBase_ctor(&base); }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// A counted pointer.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct BSTSmartPointer {
    void* object;
};

// A grid of line-of-sight cells over a navmesh.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
class BSNavmeshInfo;
class BSPathingLOSGrid {
public:
    BSPathingLOSGrid(BSTSmartPointer& navmesh);

    virtual ~BSPathingLOSGrid();
    BSTArray cells;
    BSNavmeshInfo* navmesh;
    // BSPathingLOSGrid::Setup  // src: modding community (Buffout 4 PDB)
    void Setup(BSTSmartPointer& navmesh);
};

// src: modding community (Buffout 4 PDB)
BSPathingLOSGrid::BSPathingLOSGrid(BSTSmartPointer& navmesh) : navmesh(0)
{
    Setup(navmesh);
}
}   // namespace ns_BSPathingLOSGrid_ctor_BSTSmartPointer

// @f4 0x14251dd20  bspathfinding/BSPathingLOSGridMap.h:243
namespace ns_BSPathingLOSGrid_ctor_BSPathingLOSGridMap {
extern "C" uint8_t BSPathingLOSGrid_vftable[];  // src: RTTI - BSPathingLOSGrid vtable
extern "C" void* BSTArrayHeapAllocator_ctor(void* allocator);
extern "C" void* BSTArrayBase_ctor(void* arrayBase);

// One engine array of the grid: the allocator block and the element base.
// src: reasoned name
struct LOSGridArray
{
    uint8_t m_auAllocator[0x10];  // 0x00
    uint8_t m_auBase[0x08];       // 0x10

    LOSGridArray()
    {
        BSTArrayHeapAllocator_ctor(m_auAllocator);
        BSTArrayBase_ctor(m_auBase);
    }
};

// The grid: vtable, one array and a trailing field.
// src: RTTI (??_7BSPathingLOSGrid@@6B@)
struct BSPathingLOSGrid
{
    void* m_pVtable;              // 0x00
    LOSGridArray m_kArray;        // 0x08
    uint64_t m_uField20;          // 0x20

    BSPathingLOSGrid();
};

// Constructs the grid in member order.  src: RTTI (??_7BSPathingLOSGrid@@6B@)
BSPathingLOSGrid::BSPathingLOSGrid()
    : m_pVtable(BSPathingLOSGrid_vftable)
    , m_kArray()
    , m_uField20(0)
{
}
}   // namespace ns_BSPathingLOSGrid_ctor_BSPathingLOSGridMap

// @f4 0x14251dd60  bspathfinding/BSPathingLOSGridMap.h:219
namespace ns_BSPathingLOSGridCell_ctor_BSNavmeshInfo {
// The navmesh-info type is only used as a pointer: declare it by name.
class BSNavmeshInfo;

// The BSTArray constructors, called by placeholder as BSTArray.h says (not declared there yet).
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* a_allocator);
void BSTArrayBase_ctor(BSTArrayBase* a_array);

// The class's vtable. src: RTTI (??_7BSPathingLOSGridCell@@6B@)
extern const void* BSPathingLOSGridCell_vftable;

// The heap block and the array state, each built by its own constructor.
struct Array
{
	BSTArrayHeapAllocator m_allocator;  // 00
	BSTArrayBase          m_base;       // 10

	Array* Init()
	{
		BSTArrayHeapAllocator_ctor(&m_allocator);
		BSTArrayBase_ctor(&m_base);
		return this;
	}
};

// BSPathingLOSGridCell's layout: vtable, seen flag, the array, the mesh pointer and the grid index.
struct LocalBSPathingLOSGridCell
{
	const void*       m_vtable;            // 00
	bool              bAllSeen;            // 08
	Array   SeenTriangleList;    // 10
	BSNavmeshInfo*    pNavMeshInfo;        // 28
	unsigned int      iNavMeshGridCellIndex; // 30

	LocalBSPathingLOSGridCell(BSNavmeshInfo* apNavMeshInfo, unsigned int aiGridIndex);
};

// src: PC_PDB_2019 0x14251dd60
LocalBSPathingLOSGridCell::LocalBSPathingLOSGridCell(BSNavmeshInfo* apNavMeshInfo, unsigned int aiGridIndex)
{
	m_vtable = &BSPathingLOSGridCell_vftable;
	SeenTriangleList.Init();
	bAllSeen = false;
	pNavMeshInfo = apNavMeshInfo;
	iNavMeshGridCellIndex = aiGridIndex;
}
}   // namespace ns_BSPathingLOSGridCell_ctor_BSNavmeshInfo

// @f4 0x14251ddc0  bspathfinding/BSPathingLOSGridMap.h:210
namespace ns_BSPathingLOSGridCell_ctor_BSPathingLOSGridMap {
// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(void* array);
// BSTArrayHeapAllocator::BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_ctor(void* allocator);

// An array on the heap.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct BSTArray {
    BSTArray() { BSTArrayHeapAllocator_ctor(&allocator); BSTArrayBase_ctor(&base); }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// One cell of a pathing line-of-sight grid.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
class BSNavmeshInfo;
class BSPathingLOSGridCell {
public:
    BSPathingLOSGridCell();

    virtual ~BSPathingLOSGridCell();
    bool loaded;
    BSTArray navmeshes;
    BSNavmeshInfo* cover;
    int32_t index;
};

// src: modding community (Buffout 4 PDB)
BSPathingLOSGridCell::BSPathingLOSGridCell()
{
    loaded = false;
    cover = 0;
    index = -1;
}
}   // namespace ns_BSPathingLOSGridCell_ctor_BSPathingLOSGridMap

// @f4 0x14251de30  bscore/BSTArray.inl:155
namespace ns_BSTArray_char_BSTArrayHeapAllocator_dtor_BSPathingLOSGridMap {
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<char, BSTArrayHeapAllocator>
struct CharArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_char_BSTArrayHeapAllocator_dtor_BSPathingLOSGridMap();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void CharArray::BSTArray_char_BSTArrayHeapAllocator_dtor_BSPathingLOSGridMap()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_char_BSTArrayHeapAllocator_dtor_BSPathingLOSGridMap

// @f4 0x14251de70  bscore/BSTArray.inl:155
namespace ns_BSTArray_BSPathingLOSGridCell_BSTArrayHeapAllocator_dtor {
struct BSPathingLOSGridCell;  // BSPathingLOSGridCell
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSPathingLOSGridCell*, BSTArrayHeapAllocator>
struct BSPathingLOSGridCellPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_BSPathingLOSGridCell_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSPathingLOSGridCellPtrArray::BSTArray_BSPathingLOSGridCell_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_BSPathingLOSGridCell_BSTArrayHeapAllocator_dtor

// @f4 0x14251df10  bscore/BSTScatterTable.h:1024
namespace ns_BSTScatterTableBase_dtor_BSPathingLOSGrid {
struct Entry {
    void* value;
    void* owner;
    void* data;
};

struct Collection {
    uint32_t type;
    uint32_t size;
    uint32_t capacity;
    uint32_t flags;
    void* first;
    void* second;
    Entry* entries;
};

void BSTScatterTableKernel_NoOpFunctor_BSPathingLOSGrid(Entry* entry, void** owner);
extern char MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* heap, uint32_t* flags);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t flags);

// Releases every entry that still holds data, frees the entry storage and resets the collection.
void BSTScatterTableBase_dtor_BSPathingLOSGrid(Collection* object)
{
    Entry* entry = object->entries;
    if (entry) {
        uint32_t count = object->size;
        while (count-- != 0) {
            if (entry->data) {
                BSTScatterTableKernel_NoOpFunctor_BSPathingLOSGrid(entry, &entry->owner);
                entry->data = 0;
            }
            ++entry;
        }
        Entry* memory = object->entries;
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, 0);
        object->size = 0;
        object->capacity = 0;
        object->entries = 0;
        object->flags = 0;
        return;
    }
    object->size = 0;
    object->capacity = 0;
    object->flags = 0;
}
}   // namespace ns_BSTScatterTableBase_dtor_BSPathingLOSGrid

// @f4 0x14251e080  bspathfinding/BSPathingLOSGridMap.h:226
namespace ns_BSPathingLOSGridCell_dtor {
// The array halves' destructors.  src: BSTArray.h note
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// A BSTArray: the heap block, then the count.  src: modding community (BSTArray layout)
struct HeapArray {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;

    // Frees the block and tears both halves down.
    void Destroy()
    {
        if (heap.data) {
            heap.Deallocate();
            base.size = 0;
        }
        BSTArrayBase_dtor(&base);
        BSTArrayHeapAllocator_dtor(&heap);
    }
};

// src: RTTI BSPathingLOSGridCell
extern void* BSPathingLOSGridCell_vftable[];

// src: RTTI BSPathingLOSGridCell
struct BSPathingLOSGridCell {
    void** vtable;
    char unknown008[0x8];
    HeapArray array;

    void BSPathingLOSGridCell_dtor();
};

// The destructor body: back to its own vtable, then the array is torn down.
void BSPathingLOSGridCell::BSPathingLOSGridCell_dtor()
{
    vtable = BSPathingLOSGridCell_vftable;
    array.Destroy();
}
}   // namespace ns_BSPathingLOSGridCell_dtor

// @f4 0x14251e200
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BSPathingLOSGrid {
struct MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

// Returns memory to the game heap, setting the heap up first if needed.
inline void GameHeapFree(void* memory)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, false);
}

// Holder that forgets its target pointer (0x10) when destroyed.
struct TargetHolder
{
    void* unk00;
    void* unk08;
    void* target;  // 0x10

    ~TargetHolder() { target = 0; }

    TargetHolder* BSTScatterTableEntry_scalar_deleting_dtor_BSPathingLOSGrid(uint32_t flags);
};

// Deleting destructor: clears the target and frees the holder when asked to.
TargetHolder* TargetHolder::BSTScatterTableEntry_scalar_deleting_dtor_BSPathingLOSGrid(uint32_t flags)
{
    this->~TargetHolder();
    if (flags & 1)
        GameHeapFree(this);
    return this;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BSPathingLOSGrid

// @f4 0x14251e250
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSPathingLOSGrid_dtor(void*, int);

void* BSPathingLOSGrid_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSPathingLOSGrid_dtor(apArg1, apArg2);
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

// @f4 0x14251e2b0
namespace ns_BSPathingLOSGridCell_scalar_deleting_dtor {
// One cell of the pathing line-of-sight grid. The class name and the vtable slot this
// function sits in come from the executable's RTTI; the array member is the engine's
// dynamic array of cell pointers, which is not in include/ yet, so the cell, its array and
// the memory manager are modelled here with only the members this code touches (Q5).
// src: RTTI

// The cell's own vtable, which the teardown writes back over the object's pointer to it.
struct BSPathingLOSGridCellVtable;
extern BSPathingLOSGridCellVtable BSPathingLOSGridCell_vftable;

// BSTArray.h leaves the array's element count and heap block without constructors or
// destructors, because declaring them changes the code of every class built on them; until
// the BSTArray template lands they are reached by their addresses.
extern void BSTArrayBase_dtor(BSTArrayBase* self);
extern void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* self);

extern MemoryManager MemoryManager_Instance_cbuffer;
extern unsigned int MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(MemoryManager* self, unsigned int* state);

// The cell's array of grid cell pointers, released by handing its block back and dropping the
// count, then tearing down the count and the heap block themselves.
class BSPathingLOSGridCellPtrArray
{
public:
    ~BSPathingLOSGridCellPtrArray()
    {
        if (allocator.data != 0) {
            allocator.Deallocate();
            base.size = 0;
        }
        BSTArrayBase_dtor(&base);
        BSTArrayHeapAllocator_dtor(&allocator);
    }

    BSTArrayHeapAllocator allocator; // +0x00: the heap block and its capacity
    BSTArrayBase base;               // +0x10: the element count
};

class BSPathingLOSGridCell
{
public:
    // Tears the cell down and, when the delete flag is set in the caller's flags, gives the
    // cell's own block back to the memory manager. Taking the flags and returning the object
    // is the shape of the class's destructor-and-free slot.  src: RTTI
    void* Destroy(unsigned int flags);

    BSPathingLOSGridCellVtable* vtable; // +0x00
    void* unknown08;                    // +0x08
    BSPathingLOSGridCellPtrArray cells; // +0x10
};

void* BSPathingLOSGridCell::Destroy(unsigned int flags)
{
    vtable = &BSPathingLOSGridCell_vftable;

    cells.~BSPathingLOSGridCellPtrArray();

    if ((flags & 1) != 0) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(this, false);
    }

    return this;
}
}   // namespace ns_BSPathingLOSGridCell_scalar_deleting_dtor

// @f4 0x14251e340
namespace ns_BSPathingLOSGridMap_scalar_deleting_dtor {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* apManager, int* apState);

struct Member10
{
	char data[0x30];
};


struct BSPathingLOSGridMap
{
	void** pVtable;
	char pad08[0x8];
	Member10 k10;
	BSPathingLocation Center;
};
extern void* BSPathingLOSGridMap_vftable[];
void BSPathingLOSGridMap_Clear(BSPathingLOSGridMap* apThis);
void BSPathingLocation_dtor(void* apThis);
void BSTScatterTableBase_dtor_BSPathingLOSGrid(void* apThis);

BSPathingLOSGridMap* BSPathingLOSGridMap_scalar_deleting_dtor(BSPathingLOSGridMap* apThis, unsigned int auiFlags)
{
	apThis->pVtable = BSPathingLOSGridMap_vftable;
	BSPathingLOSGridMap_Clear(apThis);
	BSPathingLocation_dtor(&apThis->Center);
	BSTScatterTableBase_dtor_BSPathingLOSGrid(&apThis->k10);
	if (auiFlags & 1)
	{
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Instance_cbuffer.Deallocate(apThis, false);
	}
	return apThis;
}
}   // namespace ns_BSPathingLOSGridMap_scalar_deleting_dtor

// @f4 0x14251e3c0  bscore/BSTArray.inl:584
namespace ns_BSTArray_char_BSTArrayHeapAllocator_Add_BSPathingLOSGridMap {
// BSTArray<char, BSTArrayHeapAllocator>
struct CharArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(const char& item);  // BSTArray::Add  // src: modding community (Buffout 4 PDB)
};

// Adds a copy of item at the end; returns its index, or -1 when the block could not grow.
uint32_t CharArray::Add(const char& aValue)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(char));
    if (index != (uint32_t)-1) {
        new (&static_cast<char*>(data)[index]) char(aValue);
    }
    return index;
}
}   // namespace ns_BSTArray_char_BSTArrayHeapAllocator_Add_BSPathingLOSGridMap

// @f4 0x14251e420  bscore/BSTArray.inl:602
// The element type: the array holds pointers to keywords.
struct Keyword;

// The array object: the heap block and its capacity, followed by the element count.
struct KeywordPointerArray
{
    BSTArrayHeapAllocator storage;  // 0x00
    BSTArrayBase base;              // 0x10
};

// Appends one keyword pointer, growing the array first when it is full, and returns its index.
uint32_t BSTArray_BSPathingLOSGridCell_BSTArrayHeapAllocator_Add(KeywordPointerArray* array, Keyword* const& keyword)
{
    const uint32_t capacity = array->storage.capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(&array->storage);
    const uint32_t index = array->base.AddUninitialized(allocator, capacity, 8);
    new (static_cast<Keyword**>(array->storage.data) + index) Keyword*(keyword);
    return index;
}

// @f4 0x14251e480  bscore/BSTArray.inl:584
namespace ns_BSTArray_BSPathingLOSGridCell_BSTArrayHeapAllocator_Add_BSPathingLOSGridMap_2 {
struct BSPathingLOSGridCell;  // BSPathingLOSGridCell

// BSTArray<BSPathingLOSGridCell*, BSTArrayHeapAllocator>
struct BSPathingLOSGridCellPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(BSPathingLOSGridCell* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSPathingLOSGridCellPtrArray::Add(BSPathingLOSGridCell* const& aValue)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BSPathingLOSGridCell*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSPathingLOSGridCell**>(data)[index]) BSPathingLOSGridCell*(aValue);
    }
    return index;
}
}   // namespace ns_BSTArray_BSPathingLOSGridCell_BSTArrayHeapAllocator_Add_BSPathingLOSGridMap_2

// @f4 0x14251e4e0  bscore/BSTArray.inl:731
namespace ns_BSTArray_char_BSTArrayHeapAllocator_AddUninitialized_BSPathingLOSGridMap {
// BSTArray<char, BSTArrayHeapAllocator>
struct CharArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t CharArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 1  /* sizeof(char) */);
}
}   // namespace ns_BSTArray_char_BSTArrayHeapAllocator_AddUninitialized_BSPathingLOSGridMap

// @f4 0x14251e520  bscore/BSTArray.inl:731
namespace ns_BSTArray_BSPathingLOSGridCell_BSTArrayHeapAllocator_AddUninitialized {
struct BSPathingLOSGridCell;  // BSPathingLOSGridCell

// BSTArray<BSPathingLOSGridCell*, BSTArrayHeapAllocator>
struct BSPathingLOSGridCellPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSPathingLOSGridCellPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSPathingLOSGridCell*));
}
}   // namespace ns_BSTArray_BSPathingLOSGridCell_BSTArrayHeapAllocator_AddUninitialized

// @f4 0x14251e560  bscore/BSTScatterTable.h:1665
namespace ns_BSTScatterTableHeapAllocator_Allocate_BSPathingLOSGrid {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_BSPathingLOSGrid(ArrayAllocator*, uint32_t auiCount)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    const size_t elementSize = 24;
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, auiCount * elementSize, 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_BSPathingLOSGrid

// @f4 0x14251e6b0  bscore/BSTArray.inl:1188
namespace ns_BSTArray_char_BSTArrayHeapAllocator_Clear_BSPathingLOSGridMap {
// BSTArray<char, BSTArrayHeapAllocator>
struct CharArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void CharArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_char_BSTArrayHeapAllocator_Clear_BSPathingLOSGridMap

// @f4 0x14251e6e0  bscore/BSTArray.inl:1188
namespace ns_BSTArray_BSPathingLOSGridCell_BSTArrayHeapAllocator_Clear {
struct BSPathingLOSGridCell;  // BSPathingLOSGridCell

// BSTArray<BSPathingLOSGridCell*, BSTArrayHeapAllocator>
struct BSPathingLOSGridCellPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSPathingLOSGridCellPtrArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_BSPathingLOSGridCell_BSTArrayHeapAllocator_Clear

// @f4 0x14251e780  bscore/BSTScatterTable.h:1666
namespace ns_BSTScatterTableHeapAllocator_Deallocate_BSPathingLOSGrid {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_BSPathingLOSGrid(void*, void* apBlock)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, apBlock, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_BSPathingLOSGrid

// @f4 0x14251e8e0  bscore/BSTScatterTable.h:301
namespace ns_BSTScatterTableKernel_GetAt_BSPathingLOSGridMap_2 {
struct TableEntry {
    uint32_t key;
    uint32_t pad04;
    uint64_t value;
    TableEntry* next;
};

struct HashTable {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t m_next;
    TableEntry* sentinel;

    TableEntry* BSTScatterTableKernel_GetAt_BSPathingLOSGridMap_2(TableEntry* table, uint32_t hash, const uint32_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::BSTScatterTableKernel_GetAt_BSPathingLOSGridMap_2(TableEntry* apTable, uint32_t aHashValue, const uint32_t& aKey) const {
    TableEntry* res = 0;
    if (apTable) {
        TableEntry* entry = &apTable[aHashValue & (capacity - 1)];
        if (entry && entry->next) {
            uint32_t k = aKey;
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
}   // namespace ns_BSTScatterTableKernel_GetAt_BSPathingLOSGridMap_2

// @f4 0x14251e960  bscore/BSTScatterTable.h:1133
namespace ns_BSTScatterTableBase_GetAtImpl_BSPathingLOSGrid {
// One 24-byte slot of the table's bucket array, also used as the node of a
// collision chain.
struct TableBucket
{
    uint32_t key;       // 0x00
    uint32_t unk04;     // 0x04
    uint64_t value;     // 0x08
    TableBucket* next;  // 0x10
};

struct HashTable
{
    uint32_t unk00;        // 0x00
    uint32_t mask;         // 0x04
    uint64_t m_next;        // 0x08
    TableBucket* end;      // 0x10
    uint64_t unk18;        // 0x18
    TableBucket* buckets;  // 0x20
};

// Hashes a key into the table's bucket index space.
void BSCRC32_GenerateCRC_2(uint32_t* hash, uint32_t key, uint32_t seed);

// Looks a key up in the hash table and reports its stored value.
bool BSTScatterTableBase_GetAtImpl_BSPathingLOSGrid(HashTable* table, const uint32_t* aKey, uint64_t* aValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, *aKey, 0);

    TableBucket* found = nullptr;
    if (table->buckets != nullptr)
    {
        TableBucket* bucket = &table->buckets[hash & (table->mask - 1)];
        if (bucket != nullptr && bucket->next != nullptr)
        {
            do
            {
                if (bucket->key == *aKey)
                {
                    found = bucket;
                    break;
                }
                bucket = bucket->next;
            } while (bucket != nullptr && bucket != table->end);
        }
    }

    bool any = found != nullptr;
    if (any)
        *aValue = found->value;
    return any;
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_BSPathingLOSGrid

// @f4 0x14251ea20  bscore/BSTScatterTable.h:236
// BSTScatterTableEntry<uint, BSPathingLOSGrid*>: one slot of the hash table.
struct UintBSPathingLOSGridEntry {
    uint32_t key;
    void* value;
    UintBSPathingLOSGridEntry* next;
};

// BSTScatterTableKernel for keys uint and values BSPathingLOSGrid*: the counts of a hash table.
struct UintBSPathingLOSGridEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    UintBSPathingLOSGridEntry* GetNewEntry(UintBSPathingLOSGridEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
UintBSPathingLOSGridEntry* UintBSPathingLOSGridEntryKernel::GetNewEntry(UintBSPathingLOSGridEntry* entries)
{
    UintBSPathingLOSGridEntry* entry = nullptr;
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

// @f4 0x14251eb40  bscore/BSTScatterTable.h:148
namespace ns_BSTScatterTableKernel_NoOpFunctor_BSPathingLOSGrid {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_BSPathingLOSGrid()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_BSPathingLOSGrid

// @f4 0x14251eb50  bscore/BSTArray.inl:367
struct Record
{
    int unk00;
    int unk04;
    int unk08;
};
int BSTArray_char_BSTArrayHeapAllocator_QAllocSize_BSPathingLOSGridMap(const Record* record)
{
    return record->unk08;
}

// @f4 0x14251eb60  bscore/BSTScatterTable.h:1615
// Returns its argument unchanged.
void* BSTScatterTableDefaultKVStorage_unsigned_int_BSPathingLOSGrid_QKey(void* object)
{
    return object;
}

// @f4 0x14251eb70  bscore/BSTScatterTable.h:77
void* BSTScatterTableEntry_QKey_BSPathingLOSGrid(void* value)
{
    return value;
}

// @f4 0x14251eb80  bscore/bsthashmap.h:309
struct Obj {
    char m_pad_0x0[0xc];
    int m_a;
    int m_b;
};
int BSTHashMapBase_QSize_BSPathingLOSGrid(Obj* self) { return self->m_a - self->m_b; }

// @f4 0x14251eb90  bscore/BSTScatterTable.h:1243
// src: REASONED combines the two unsigned fields with the observed arithmetic operation.
uint32_t SubtractDwordFieldsAt4And8(const uint32_t* fields) {
    return fields[1] - fields[2];
}

// @f4 0x14251eba0  bscore/BSTScatterTable.h:163
namespace ns_BSTScatterTableKernel_QTerminatorAddr_BSPathingLOSGrid {
extern char BSTScatterTableKernel_deadbeef_BSPathingLOSGrid;

class BGSProcedureRangeExecState
{
public:
    const void* BSTScatterTableKernel_QTerminatorAddr_BSPathingLOSGrid() const;
};

const void* BGSProcedureRangeExecState::BSTScatterTableKernel_QTerminatorAddr_BSPathingLOSGrid() const
{
    return &BSTScatterTableKernel_deadbeef_BSPathingLOSGrid;
}
}   // namespace ns_BSTScatterTableKernel_QTerminatorAddr_BSPathingLOSGrid

// @f4 0x14251ebb0  bscore/BSTScatterTable.h:1616
namespace ns_BSTScatterTableDefaultKVStorage_unsigned_int_BSPathingLOSGrid_QValue {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableDefaultKVStorage_unsigned_int_BSPathingLOSGrid_QValue(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_unsigned_int_BSPathingLOSGrid_QValue

// @f4 0x14251ebc0  bscore/BSTScatterTable.h:78
namespace ns_BSTScatterTableEntry_QValue_BSPathingLOSGrid {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableEntry_QValue_BSPathingLOSGrid(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_BSTScatterTableEntry_QValue_BSPathingLOSGrid

// @f4 0x14251ebd0  bspathfinding/bspathingstream.h:266
struct vc0 {
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
    virtual void s6();
    virtual void s7();
    virtual void s8();
    virtual void s9();
};


void BSPathingStream_Trait_char_Read(__int64 arStream)
{
    (*(__int64*)((char*)((__int64)(arStream))));
    ((vc0*)((__int64)(arStream)))->s9();
    return;
}

// @f4 0x14251ed40  bspathfinding/bspathingstreamhelper.h:239
namespace ns_BSPathingStream_Trait_BSTArray_char_BSTArrayHeapAllocator_Read {
extern "C" void BSTArray_char_BSTArrayHeapAllocator_SetSize(void* self, uint32_t count);

struct VTable {
    void* pad00[4];
    void (*func20)(void* self, uint32_t* out);
    void* pad28[4];
    void (*func48)(void* self, void* item);
};

struct BSPathingStreamRead {
    VTable* vtable;
};

struct Target {
    void* data;
};

extern "C" bool BSPathingStream_Trait_BSTArray_char_BSTArrayHeapAllocator_Read(BSPathingStreamRead* self, Target* arRetVal)
{
    uint32_t count;
    self->vtable->func20(self, &count);
    BSTArray_char_BSTArrayHeapAllocator_SetSize(arRetVal, count);
    for (uint32_t i = 0; i < count; ++i) {
        self->vtable->func48(self, (uint8_t*)arRetVal->data + i);
    }
    return true;
}
}   // namespace ns_BSPathingStream_Trait_BSTArray_char_BSTArrayHeapAllocator_Read

// @f4 0x14251edb0  bspathfinding/bspathingstreamhelper.h:239
namespace ns_BSPathingStream_Trait_Read_BSPathingLOSGridCell {
extern "C" void BSTArray_BSPathingLOSGridCell_BSTArrayHeapAllocator_SetSize(void* self, uint32_t count);
extern "C" void BSPathingStream_Trait_BSPathingLOSGridCell_Read(void* self, void* item);

struct BSPathingStreamRead {
    void** vtable;
};

struct Cls_arg {
    void** data;
};

extern "C" bool BSPathingStream_Trait_Read_BSPathingLOSGridCell(BSPathingStreamRead* self, Cls_arg* arRetVal)
{
    uint32_t count;
    void** vtbl = self->vtable;
    reinterpret_cast<void(*)(BSPathingStreamRead*, uint32_t*)>(vtbl[4])(self, &count);
    BSTArray_BSPathingLOSGridCell_BSTArrayHeapAllocator_SetSize(arRetVal, count);
    uint32_t i = 0;
    if (count > 0) {
        do {
            void** data = arRetVal->data;
            BSPathingStream_Trait_BSPathingLOSGridCell_Read(self, &data[i]);
            ++i;
        } while (i < count);
    }
    return true;
}
}   // namespace ns_BSPathingStream_Trait_Read_BSPathingLOSGridCell

// @f4 0x14251efe0  bscore/BSTScatterTable.h:916
namespace ns_BSTScatterTableBase_Rehash_BSPathingLOSGrid {
// Hash table grow: doubles the slot count (8 when empty), makes a new slot
// array, marks every slot empty, then re-inserts each used old slot and frees
// the old array.

extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(void* heap, void* initState);
void* MemoryManager_Allocate(void* heap, size_t size, unsigned int alignment, bool aligned);
void MemoryManager_Deallocate(void* heap, void* memory, bool aligned);
void BSCRC32_GenerateCRC_2(unsigned int* hash, unsigned int key, unsigned int seed);

struct Entry_BSTScatterTableBase_Rehash_BSPathingLOSGrid
{
    unsigned int key;
    unsigned int pad04;
    void* value;
    Entry_BSTScatterTableBase_Rehash_BSPathingLOSGrid* next;
};

struct Table_BSTScatterTableBase_Rehash_BSPathingLOSGrid
{
    unsigned int pad00;
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int freeIndex;
    void* pad10;
    void* sentinel;
    Entry_BSTScatterTableBase_Rehash_BSPathingLOSGrid* entries;
};

void BSTScatterTableKernel_SetAt_BSPathingLOSGrid_BSTScatterTableHeapAllocator(Table_BSTScatterTableBase_Rehash_BSPathingLOSGrid* table, Entry_BSTScatterTableBase_Rehash_BSPathingLOSGrid* entries, unsigned int hash, Entry_BSTScatterTableBase_Rehash_BSPathingLOSGrid* source);

void BSTScatterTableBase_Rehash_BSPathingLOSGrid(Table_BSTScatterTableBase_Rehash_BSPathingLOSGrid* table)
{
    unsigned int oldCapacity = table->capacity;
    Entry_BSTScatterTableBase_Rehash_BSPathingLOSGrid* oldEntries = table->entries;
    unsigned int newCapacity = oldCapacity ? oldCapacity * 2 : 8;

    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    Entry_BSTScatterTableBase_Rehash_BSPathingLOSGrid* entries = (Entry_BSTScatterTableBase_Rehash_BSPathingLOSGrid*)MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, (size_t)newCapacity * sizeof(Entry_BSTScatterTableBase_Rehash_BSPathingLOSGrid), 0, false);
    table->capacity = newCapacity;
    table->freeCount = newCapacity;
    table->entries = entries;
    table->freeIndex = newCapacity;

    if (entries)
    {
        for (unsigned int n = newCapacity; n; --n)
        {
            entries->next = 0;
            ++entries;
        }
    }

    if (oldEntries)
    {
        Entry_BSTScatterTableBase_Rehash_BSPathingLOSGrid* e = oldEntries;
        while (oldCapacity)
        {
            --oldCapacity;
            if (e->next)
            {
                unsigned int hash;
                BSCRC32_GenerateCRC_2(&hash, e->key, 0);
                BSTScatterTableKernel_SetAt_BSPathingLOSGrid_BSTScatterTableHeapAllocator(table, table->entries, hash, e);
            }
            ++e;
        }
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, oldEntries, false);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_BSPathingLOSGrid

// @f4 0x14251f0f0  bscore/BSTArray.inl:451
namespace ns_BSTArray_char_BSTArrayHeapAllocator_SetAllocSize_BSPathingLOSGridMap {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void BSTArray_char_BSTArrayHeapAllocator_SetAllocSize_BSPathingLOSGridMap(uint32_t count);
};

void BSTArrayBase_SetAllocSize(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Resizes to the count, growing through the allocator.
void Array::BSTArray_char_BSTArrayHeapAllocator_SetAllocSize_BSPathingLOSGridMap(uint32_t aiAllocSize)
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    BSTArrayBase_SetAllocSize(this, functor, oldCapacity, aiAllocSize, 1);
}
}   // namespace ns_BSTArray_char_BSTArrayHeapAllocator_SetAllocSize_BSPathingLOSGridMap

// @f4 0x14251f130  bscore/BSTArray.inl:451
namespace ns_BSTArray_BSPathingLOSGridCell_BSTArrayHeapAllocator_SetAllocSize {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void BSTArray_BSPathingLOSGridCell_BSTArrayHeapAllocator_SetAllocSize(uint32_t count);
};

void BSTArrayBase_SetAllocSize(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Resizes to the count, growing through the allocator.
void Array::BSTArray_BSPathingLOSGridCell_BSTArrayHeapAllocator_SetAllocSize(uint32_t aiAllocSize)
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    BSTArrayBase_SetAllocSize(this, functor, oldCapacity, aiAllocSize, 8);
}
}   // namespace ns_BSTArray_BSPathingLOSGridCell_BSTArrayHeapAllocator_SetAllocSize

// @f4 0x14251f180  bscore/BSTScatterTable.h:370
namespace ns_BSTScatterTableKernel_SetAt_BSPathingLOSGrid_BSTScatterTableHeapAllocator {

struct ScatterTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    ScatterEntry* chainEnd;
};

extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_BSPathingLOSGrid(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool BSTScatterTableKernel_SetAt_BSPathingLOSGrid_BSTScatterTableHeapAllocator(ScatterTable* table, ScatterEntry* entries, uint32_t auiHashValue, const ScatterEntry* apEntry)
{
    bool inserted = false;
    if (entries) {
        ScatterEntry* bucket = &entries[size_t(auiHashValue) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), apEntry, sizeof(*apEntry));
            bucket->next = table->chainEnd;
            --table->freeCount;
            inserted = true;
        } else {
            ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_BSPathingLOSGrid(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC_2(&residentHash, bucket->key, 0);
            ScatterEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), apEntry, sizeof(*apEntry));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket) {
                    home = home->next;
                }
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), apEntry, sizeof(*apEntry));
                bucket->next = table->chainEnd;
            }
            inserted = true;
        }
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BSPathingLOSGrid_BSTScatterTableHeapAllocator

// @f4 0x14251f2d0  bscore/BSTScatterTable.h:1077
namespace ns_BSTScatterTableBase_SetAtImpl_uint_BSPathingLOSGrid_BSTScatterTableHeapAllocator {
void BSCRC32_GenerateCRC_2(uint32_t* hash, uint32_t key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_BSPathingLOSGrid_NoOpPreviousValueFunctor(HashMap* map, void* entries, uint32_t hash, const uint32_t* key, void* value, bool* existed);
void BSTScatterTableBase_Rehash_BSPathingLOSGrid(HashMap* map);

inline uint32_t CalcHash(const uint32_t& key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, key, 0);
    return hash;
}

void BSTScatterTableBase_SetAtImpl_uint_BSPathingLOSGrid_BSTScatterTableHeapAllocator(HashMap* map, const uint32_t* aKey, void* aValue)
{
    uint32_t hash = CalcHash(*aKey);
    bool existed;
    while (!BSTScatterTableKernel_SetAt_BSPathingLOSGrid_NoOpPreviousValueFunctor(map, map->entries, hash, aKey, aValue, &existed))
    {
        BSTScatterTableBase_Rehash_BSPathingLOSGrid(map);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_uint_BSPathingLOSGrid_BSTScatterTableHeapAllocator

// @f4 0x14251f360  bscore/BSTArray.inl:380
namespace ns_BSTArray_char_BSTArrayHeapAllocator_SetSize {
struct ByteArray;
bool BSTArrayHeapAllocator_Allocate(ByteArray* array, uint32_t capacity, uint32_t elementSize);
bool BSTArrayHeapAllocator_Reallocate(ByteArray* array, uint32_t capacity, uint32_t usedCount, uint32_t first,
                   uint32_t last, uint32_t elementSize);

struct ByteArray
{
    uint8_t* data;
    uint32_t capacity;
    uint32_t unk0c;
    uint32_t size;

    bool BSTArray_char_BSTArrayHeapAllocator_SetSize(uint32_t newSize);
};

// Sets the element count, growing the allocation when it is too small.
bool ByteArray::BSTArray_char_BSTArrayHeapAllocator_SetSize(uint32_t aiNewSize)
{
    bool ok = true;
    if (aiNewSize == 0)
    {
        if (data)
        {
            size = aiNewSize;
        }
    }
    else if (aiNewSize == size)
    {
        ok = true;
    }
    else if (aiNewSize > capacity)
    {
        if (capacity == 0)
            ok = BSTArrayHeapAllocator_Allocate(this, aiNewSize, 1);
        else
            ok = BSTArrayHeapAllocator_Reallocate(this, aiNewSize, size, 0, 0, 1);
    }
    if (ok)
        size = aiNewSize;
    return ok;
}
}   // namespace ns_BSTArray_char_BSTArrayHeapAllocator_SetSize

// @f4 0x14251f3f0  bscore/BSTArray.inl:380
namespace ns_BSTArray_BSPathingLOSGridCell_BSTArrayHeapAllocator_SetSize {
bool BSTArrayHeapAllocator_Allocate(BSTArrayHeapAllocator* allocator, uint32_t count, uint32_t itemSize);
bool BSTArrayHeapAllocator_Reallocate(BSTArrayHeapAllocator* allocator, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);

// A BSTArray of 8-byte elements.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Sets the element count, growing the block when needed.
bool BSTArray_BSPathingLOSGridCell_BSTArrayHeapAllocator_SetSize(PointerArray* array, uint32_t aiNewSize)
{
    bool ok = true;
    if (aiNewSize == 0) {
        if (array->allocator.data) {
            array->base.size = 0;
        }
    } else if (aiNewSize == array->base.size) {
        ok = true;
    } else if (aiNewSize > array->allocator.capacity) {
        if (array->allocator.capacity == 0) {
            ok = BSTArrayHeapAllocator_Allocate(&array->allocator, aiNewSize, 8);
        } else {
            ok = BSTArrayHeapAllocator_Reallocate(&array->allocator, aiNewSize, array->base.size, 0, 0, 8);
        }
    }
    if (ok) {
        array->base.size = aiNewSize;
    }
    return ok;
}
}   // namespace ns_BSTArray_BSPathingLOSGridCell_BSTArrayHeapAllocator_SetSize

// @f4 0x14251f4c0  bspathfinding/BSPathingLOSGridMap.cpp:649
namespace ns_BSPathingStream_Trait_BSPathingLOSGrid_Write {
struct BSPathingLOSGrid {
    virtual void Unused0();
    virtual void Unused1();
    virtual void Visit(void* object);
};

// Lets the visitor it is given visit the object (the visitor's virtual function 2) and answers true.
bool BSPathingStream_Trait_BSPathingLOSGrid_Write(void* arStream, BSPathingLOSGrid* apGrid)
{
    apGrid->Visit(arStream);
    return true;
}
}   // namespace ns_BSPathingStream_Trait_BSPathingLOSGrid_Write

// @f4 0x14251f4e0  bspathfinding/BSPathingLOSGridMap.cpp:376
namespace ns_BSPathingStream_Trait_BSPathingLOSGridCell_Write {
struct BSPathingLOSGridCell {
    virtual void Unused0();
    virtual void Unused1();
    virtual void Visit(void* object);
};

// Lets the visitor it is given visit the object (the visitor's virtual function 2) and answers true.
bool BSPathingStream_Trait_BSPathingLOSGridCell_Write(void* arStream, BSPathingLOSGridCell* apGridCell)
{
    apGridCell->Visit(arStream);
    return true;
}
}   // namespace ns_BSPathingStream_Trait_BSPathingLOSGridCell_Write

// @f4 0x14251f500  bspathfinding/bspathingstreamhelper.h:226
namespace ns_BSPathingStream_Trait_BSTArray_char_BSTArrayHeapAllocator_Write {
class BSPathingStreamWrite {
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void WriteCount(uint32_t count);
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void WriteByte(uint8_t value);
};

struct ByteArray {
    uint8_t* data;
    uint64_t capacity;
    uint32_t size;
};

// Writes the byte array to the stream.
bool BSPathingStream_Trait_BSTArray_char_BSTArrayHeapAllocator_Write(BSPathingStreamWrite* arStream, const ByteArray& arVal) {
    uint32_t count = arVal.size;
    arStream->WriteCount(count);
    for (uint32_t i = 0; i < count; ++i) {
        arStream->WriteByte(arVal.data[i]);
    }
    return true;
}
}   // namespace ns_BSPathingStream_Trait_BSTArray_char_BSTArrayHeapAllocator_Write

// @f4 0x14251f570  bspathfinding/bspathingstreamhelper.h:226
namespace ns_BSPathingStream_Trait_Write_BSPathingLOSGridCell {
class BSPathingStreamWrite;

// src: reasoned name for an element that accepts a visitor
class BSPathingLOSGridCell {
public:
    virtual void Reserved0() = 0;
    virtual void Read() = 0;
    virtual void Accept(BSPathingStreamWrite* visitor) = 0;
};

// src: reasoned name for the array of elements to visit
struct VisitableItemArray : BSTArrayHeapAllocator, BSTArrayBase {};

// src: reasoned name for the object notified before each batch of visits
class BSPathingStreamWrite {
public:
    virtual void Reserved0() = 0;
    virtual void Reserved1() = 0;
    virtual void Reserved2() = 0;
    virtual void Reserved3() = 0;
    virtual void BeginVisit(uint32_t count) = 0;

    bool VisitItems(const VisitableItemArray& items);
};

// src: reasoned name from the batch notification and per-item visits
bool BSPathingStreamWrite::VisitItems(const VisitableItemArray& arVal)
{
    const uint32_t count = arVal.size;
    BeginVisit(count);
    for (uint32_t index = 0; index < count; ++index) {
        static_cast<BSPathingLOSGridCell**>(arVal.data)[index]->Accept(this);
    }
    return true;
}
}   // namespace ns_BSPathingStream_Trait_Write_BSPathingLOSGridCell

// @f4 0x14251f5e0  bspathfinding/bspathingstreamhelper.h:272
namespace ns_BSPathingStream_Trait_Write_BSPathingLOSGrid {
struct BSPathingStreamWrite {
    virtual void v0() = 0;
    virtual void v1() = 0;
    virtual void v2() = 0;
    virtual void v3() = 0;
    virtual void WriteU32(uint32_t v) = 0;
};

struct BSPathingLOSGrid {
    virtual void v0() = 0;
    virtual void Read() = 0;
    virtual void Write(BSPathingStreamWrite* w) = 0;
};

struct Entry {
    uint32_t key;
    uint32_t pad04;
    BSPathingLOSGrid* val;
    Entry* next;
};

struct Map {
    uint8_t pad00[0x0c];
    uint32_t capacity;
    uint32_t freeCount;
    uint8_t pad14[0x14];
    Entry* entries;
};

// Serializes the entry count and each key-value pair of the hash map to the writer.
// src: PC_PDB_2019 0x14251f5e0
bool LocalWrite(BSPathingStreamWrite* arStream, const Map& arVal) {
    arStream->WriteU32(arVal.capacity - arVal.freeCount);
    Entry* cur = 0;
    Entry* end = 0;
    if (arVal.entries) {
        cur = arVal.entries;
        end = arVal.entries + arVal.capacity;
        bool go = true;
        while (go) {
            if (cur >= end || cur->next) {
                go = false;
            } else {
                ++cur;
            }
        }
    }
    while (cur != (arVal.entries ? arVal.entries + arVal.capacity : 0)) {
        uint32_t k = 0;
        BSPathingLOSGrid* v = 0;
        if (cur) {
            k = cur->key;
            v = cur->val;
        }
        arStream->WriteU32(k);
        v->Write(arStream);
        do {
            ++cur;
        } while (cur < end && !cur->next);
    }
    return true;
}
}   // namespace ns_BSPathingStream_Trait_Write_BSPathingLOSGrid
