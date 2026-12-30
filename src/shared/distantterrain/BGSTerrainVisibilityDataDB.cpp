// Functions of shared/distantterrain/BGSTerrainVisibilityDataDB in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "MemoryManager.h"
#include "BSTArray.h"
#include <intrin.h>
#include <stdint.h>
#include <string.h>
#include <new>
#include "BSSpinLock.h"
#include <cstdint>
#include "shared/BSFixedString_dtor_.h"
#include "shared/Container.h"
#include "shared/Ctrl.h"
#include "shared/Cursor.h"
#include "shared/EntryNode.h"
#include "shared/RbNode.h"
#include "shared/RbTree.h"
#include "shared/SlotBlock.h"
#include "shared/Token.h"
#include "shared/TreeNode.h"
#include "shared/VolInt.h"
#include "BSFixedString.h"
#include "NiPointer.h"
#include "types/BGSTerrainVisibilityData.h"
#include "enums/BSResource.h"

// @f4 0x1407cbca0  shared/distantterrain/BGSTerrainVisibilityDataDB.cpp:92
namespace ns_BGSTerrainVisibilityDataDB_DBTraits_Destroy {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void BGSTerrainVisibilityData_dtor(void*);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void BGSTerrainVisibilityDataDB_DBTraits_Destroy(void* arpData)
{
    void* obj = *(void**)arpData;
    if (obj != nullptr)
    {
        BGSTerrainVisibilityData_dtor(obj);
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, obj, 0);
        *(void**)arpData = nullptr;
    }
    else
    {
        *(void**)arpData = nullptr;
    }
}
}   // namespace ns_BGSTerrainVisibilityDataDB_DBTraits_Destroy

// @f4 0x1407cbd20  shared/distantterrain/BGSTerrainVisibilityDataDB.cpp:98
// Returns a fixed byte-sized constant.
unsigned char BGSTerrainVisibilityDataDB_DBTraits_IsReleasable() { return 1; }

// @f4 0x1407cbdd0  shared/distantterrain/BGSTerrainVisibilityDataDB.cpp:117
namespace ns_BGSTerrainVisibilityDataDB_KillSDM {
namespace BSResource {
class IEntryDB;
bool UnregisterDBExtension(unsigned int auiExtension, IEntryDB*& arpDB);
}

struct TerrainVisibilityRecord;
struct TerrainVisibilityQueue;

void BSResource_EntryBucketQueue_Process_lambda_6c1d3102(TerrainVisibilityQueue* apQueue, TerrainVisibilityRecord** appRecords);

struct TerrainVisibilityDataStore {
    virtual ~TerrainVisibilityDataStore();
    virtual void Shutdown();
};

extern TerrainVisibilityDataStore* BSTSingletonSDMBase_pinstanceS_BGSTerrainVisibilityDataDB;
extern unsigned int BGSTerrainVisibilityDataDB_ExtensionID_at_4;

namespace BGSTerrainVisibilityDataDB {

// src: PC_PDB_2019 0x1407cbdd0
void KillSDM()
{
    BSTSingletonSDMBase_pinstanceS_BGSTerrainVisibilityDataDB->Shutdown();

    TerrainVisibilityRecord* pRecords =
        reinterpret_cast<TerrainVisibilityRecord*>(reinterpret_cast<char*>(BSTSingletonSDMBase_pinstanceS_BGSTerrainVisibilityDataDB) + 0x100);
    TerrainVisibilityQueue* pQueue =
        reinterpret_cast<TerrainVisibilityQueue*>(reinterpret_cast<char*>(pRecords) + 0x2600);
    for (int i = 0; i < 128; ++i) {
        BSResource_EntryBucketQueue_Process_lambda_6c1d3102(pQueue, &pRecords);
    }

    BSResource::IEntryDB* pDB;
    BSResource::UnregisterDBExtension(BGSTerrainVisibilityDataDB_ExtensionID_at_4, pDB);

    if (BSTSingletonSDMBase_pinstanceS_BGSTerrainVisibilityDataDB) {
        BSTSingletonSDMBase_pinstanceS_BGSTerrainVisibilityDataDB->~TerrainVisibilityDataStore();
        BSTSingletonSDMBase_pinstanceS_BGSTerrainVisibilityDataDB = 0;
    }
}

}
}   // namespace ns_BGSTerrainVisibilityDataDB_KillSDM

// @f4 0x1407cbe60  shared/distantterrain/BGSTerrainVisibilityDataDB.cpp:130
namespace ns_BGSTerrainVisibilityDataDB_Request {
// Loads a resource by name: builds the path under the "vis" folder, finds the entry in the
// resource table, releases the caller's previous reference if it is the same entry and asks the
// loader to load it. Returns 1 when no entry exists.

namespace BSResource {
struct ID {
    ID(const char* name);
    uint32_t file;
    uint32_t ext;
    uint64_t dir;
};
}

struct ResourceManager {
    uint8_t unk000[0x100];
    uint8_t loader[0x80];  // +0x100
    uint8_t table[0x80];   // +0x180
};

extern ResourceManager* BSTSingletonSDMBase_pinstanceS_BGSTerrainVisibilityDataDB;
extern void (*BSResource_IEntryDB_QRequestQueuedCB_instance)();

char* BSResource_PrepareName(char* buffer, uint32_t size, const char* name, const char* folder);
void* BSResource_REntryCache_Acquire_BGSTerrainVisibilityData_BGSTerrainVisibilityDataDB(void* table, const BSResource::ID& id, void* callback);
void BSResource_REntryCache_NoOpFunctor_BGSTerrainVisibilityData();
void BSResource_RHandleType_operator_assign_BGSTerrainVisibilityData(void** holder, int flag);
int BSResource_EntryDBBase_RequestEntry_BGSTerrainVisibilityDataDB(void* loader, const char* name, void* entry, void** holder, int flag, void* arg);

// src: reasoned name from the "vis" folder string and the resource table calls
int BGSTerrainVisibilityDataDB_Request(const char* apNameText, void** arResult, void* arArgs)
{
    struct Scratch {
        char buffer[260];
        char* name;
    } ctx;
    char* name = ctx.name = BSResource_PrepareName(ctx.buffer, 260, apNameText, "vis\\");
    ResourceManager* manager = BSTSingletonSDMBase_pinstanceS_BGSTerrainVisibilityDataDB;
    int result;
    void* entry = BSResource_REntryCache_Acquire_BGSTerrainVisibilityData_BGSTerrainVisibilityDataDB(manager->table, BSResource::ID(name), BSResource_REntryCache_NoOpFunctor_BGSTerrainVisibilityData);
    if (entry) {
        if (*arResult == entry)
            BSResource_RHandleType_operator_assign_BGSTerrainVisibilityData(arResult, 0);
        result = BSResource_EntryDBBase_RequestEntry_BGSTerrainVisibilityDataDB(manager->loader, name, entry, arResult, 1, arArgs);
        if (result == 6)
            BSResource_IEntryDB_QRequestQueuedCB_instance();
    } else
        result = 1;
    return result;
}
}   // namespace ns_BGSTerrainVisibilityDataDB_Request

// @f4 0x1407cbf50  shared/distantterrain/BGSTerrainVisibilityDataDB.cpp:149
namespace ns_BGSTerrainVisibilityDataDB_Demand {
extern unsigned char BSResource_REntryCache_NoOpFunctor_BGSTerrainVisibilityData_address[];
extern unsigned char str_vis[];
extern __int64 BSTSingletonSDMBase_pinstanceS_BGSTerrainVisibilityDataDB;
__int64 BSResource_REntryCache_Acquire_BGSTerrainVisibilityData_BGSTerrainVisibilityDataDB(__int64, __int64, __int64);
void BSResource_RHandleType_operator_assign_BGSTerrainVisibilityData(__int64, int);
__int64 BSResource_EntryDBBase_DemandEntry_BGSTerrainVisibilityDataDB(__int64, __int64, __int64, __int64, __int64, unsigned char);
__int64 BSResource_ID_ctor_char_BSResourceID(__int64, __int64);
__int64 BSResource_PrepareName(__int64, int, __int64, __int64);

__int64 BGSTerrainVisibilityDataDB_Demand(__int64 apNameText, __int64 arResult, __int64 arArgs)
{
    struct Locals {
        __int64 first;
        __int64 second;
        __int64 third;
        __int64 fourth;
        __int64 fifth;
        __int64 sixth;
        __int64 seventh;
        __int64 eighth;
        __int64 ninth;
        __int64 tenth;
        __int64 eleventh;
        __int64 twelfth;
        __int64 item13;
        __int64 item14;
        __int64 item15;
        __int64 item16;
        __int64 item17;
        __int64 item18;
        __int64 item19;
        __int64 item20;
        __int64 item21;
        __int64 item22;
        __int64 item23;
        __int64 item24;
        __int64 item25;
        __int64 item26;
        __int64 item27;
        __int64 item28;
        __int64 item29;
        __int64 item30;
        __int64 item31;
        __int64 item32;
        __int64 item33;
        __int64 item34;
        __int64 item35;
        __int64 item36;
    } locals;
    __int64 result;
    __int64 prepareName = BSResource_PrepareName((__int64)&locals.third, 260, apNameText, (__int64)str_vis);
    __int64 value4 = BSTSingletonSDMBase_pinstanceS_BGSTerrainVisibilityDataDB;
    __int64 value5 = (__int64)&locals;
    __int64 value6 = prepareName;
    __int64 value7 = prepareName;
    locals.item36 = prepareName;
    __int64 bGSTerrainVisibilityDataDB = BSResource_REntryCache_Acquire_BGSTerrainVisibilityData_BGSTerrainVisibilityDataDB(value4 + 384, BSResource_ID_ctor_char_BSResourceID(value5, value6), (__int64)BSResource_REntryCache_NoOpFunctor_BGSTerrainVisibilityData_address);
    __int64 value9 = bGSTerrainVisibilityDataDB;
    if (bGSTerrainVisibilityDataDB != 0) {
        if (*(__int64*)arResult == bGSTerrainVisibilityDataDB) {
            BSResource_RHandleType_operator_assign_BGSTerrainVisibilityData(arResult, 0);
        }
        result = BSResource_EntryDBBase_DemandEntry_BGSTerrainVisibilityDataDB(value4 + 256, value7, value9, arResult, arArgs, 1);
    } else {
        result = 1;
    }
    return result;
}
}   // namespace ns_BGSTerrainVisibilityDataDB_Demand

// @f4 0x1407cc070  bsresource/bsresourceentrycache.h:415
namespace ns_BSResource_REntryCache_Acquire_BGSTerrainVisibilityData_BGSTerrainVisibilityDataDB {
namespace BSResource {

struct FileID {
    uint32_t uiFile;
    uint32_t uiExt;
};

struct LocalID : public FileID {
    uint32_t uiDir;
};

struct Entry {
    LocalID id;
    volatile long refCount;
    uint64_t pad10;
    void* pData18;
    void* pData20;
    uint32_t uiFlags28;
    uint32_t pad2c;
};

struct VolInt {
    volatile long v;
    explicit VolInt(long x) : v(x) {}
};

} // namespace BSResource

extern "C" {
__declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);
}

extern uint32_t BSResource_REntryCache_deadbeef_BGSTerrainVisibilityData;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;

extern BSResource::Entry* BSResource_REntryCache_Create_BGSTerrainVisibilityData(void* self, const BSResource::LocalID& arID);
extern void BSResource_REntryCache_RemoveTombstones_BGSTerrainVisibilityData(void* self);
extern BSResource::Entry** BSResource_REntryCache_Search_BGSTerrainVisibilityData(void* self, const BSResource::LocalID& arID, void* sentinel);
extern void* MemoryManager_Allocate(void* memMgr, uint64_t size, uint32_t align, bool aligned);
extern void MemoryManager_UpdateInitState(void* memMgr, uint32_t* fence);
extern void BSResource_EntryBase_ctor_BSResourceEntryDB(void* entry, const BSResource::LocalID& arID);
extern void* BSResource_DAP_Allocate(uint32_t size);
extern void BSResource_DAP_Deallocate(void* ptr);

namespace BSResource {

struct REntryCache {
    volatile long lock;
    uint32_t pad04;
    Entry** pTable;
    uint32_t uiCapacity;
    uint32_t uiTombstones;
    uint32_t uiCount;
    uint32_t uiGrowThreshold;
    uint32_t uiTotalAllocated;

    void LockRead(uint32_t& spins) {
        int32_t cur = lock & 0x7FFFFFFF;
        VolInt expected(cur);
        VolInt desired(cur + 1);
        long prev = _InterlockedCompareExchange(&lock, desired.v, expected.v);
        while (prev != cur) {
            if (prev < 0) {
                if (spins < 10000) {
                    ++spins;
                    Sleep(0);
                } else {
                    Sleep(1);
                }
                cur = lock & 0x7FFFFFFF;
            } else {
                cur = prev & 0x7FFFFFFF;
            }
            VolInt exp2(cur);
            VolInt des2(cur + 1);
            prev = _InterlockedCompareExchange(&lock, des2.v, exp2.v);
        }
    }

    bool UpgradeToWrite(uint32_t& spins) {
        VolInt desired((long)0x80000000);
        VolInt expected(1);
        bool ok = (_InterlockedCompareExchange(&lock, desired.v, expected.v) == 1);
        if (!ok) {
            _InterlockedDecrement(&lock);
            if (spins < 10000) {
                ++spins;
                Sleep(0);
            } else {
                Sleep(1);
            }
        } else {
            _mm_mfence();
        }
        return ok;
    }

    void UnlockWrite() {
        VolInt zero(0);
        _mm_mfence();
        _InterlockedExchange(&lock, zero.v);
    }

    static void InsertIntoTable(Entry** table, uint32_t cap, Entry* entry) {
        uint32_t mask = cap - 1;
        uint32_t idx = entry->id.uiFile & mask;
        uint32_t probes = mask;
        do {
            if (!table[idx]) {
                table[idx] = entry;
                probes = 1;
            } else {
                idx = (idx * 5 + 1) & mask;
            }
        } while (--probes != 0);
    }

    Entry* Acquire(const LocalID& arID, void (&arFunctor)(const Entry&));
};

// Acquires or creates a cached resource entry by ID, growing or purging tombstones as needed.
// src: PC_PDB_2019 0x1407cc070
Entry* REntryCache::Acquire(const LocalID& arID, void (&arFunctor)(const Entry&)) {
    Entry* pEntry = 0;
    struct { uint32_t n; } uiSpins = { 0 };

    do {
        LockRead(uiSpins.n);
        Entry** ppSlot = BSResource_REntryCache_Search_BGSTerrainVisibilityData(this, arID, &BSResource_REntryCache_deadbeef_BGSTerrainVisibilityData);
        if (ppSlot) {
            Entry* pFound = *ppSlot;
            uint32_t bTombstone = (pFound == (Entry*)&BSResource_REntryCache_deadbeef_BGSTerrainVisibilityData);
            if (!bTombstone && pFound) {
                _InterlockedIncrement(&pFound->refCount);
                pEntry = pFound;
                _mm_mfence();
                _InterlockedDecrement(&lock);
                continue;
            }
            if (uiCount + 1 < uiGrowThreshold) {
                if (UpgradeToWrite(uiSpins.n)) {
                    pEntry = BSResource_REntryCache_Create_BGSTerrainVisibilityData(this, arID);
                    arFunctor(*pEntry);
                    if (uiCapacity > 0x20 && uiTombstones > (uiCapacity >> 1)) {
                        BSResource_REntryCache_RemoveTombstones_BGSTerrainVisibilityData(this);
                        InsertIntoTable(pTable, uiCapacity, pEntry);
                        ++uiCount;
                        ++uiTotalAllocated;
                    } else {
                        *ppSlot = pEntry;
                        uiTombstones -= bTombstone;
                        ++uiCount;
                        ++uiTotalAllocated;
                    }
                    UnlockWrite();
                }
                continue;
            }
        }

        if (UpgradeToWrite(uiSpins.n)) {
            uint32_t oldCap = uiCapacity;
            uint32_t newCap = oldCap + oldCap;
            Entry** newTable = (Entry**)BSResource_DAP_Allocate(newCap * 8);
            memset(newTable, 0, (size_t)newCap * 8);
            for (uint32_t i = 0; i < uiCapacity; ++i) {
                Entry* e = pTable[i];
                if (e && e != (Entry*)&BSResource_REntryCache_deadbeef_BGSTerrainVisibilityData) {
                    InsertIntoTable(newTable, newCap, e);
                }
            }
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            Entry* e = (Entry*)MemoryManager_Allocate(MemoryManager_Instance_cbuffer, sizeof(Entry), 0, false);
            if (e) {
                BSResource_EntryBase_ctor_BSResourceEntryDB(e, arID);
                e->pData18 = 0;
                e->pData20 = 0;
                e->uiFlags28 = 0;
                pEntry = e;
            } else {
                pEntry = 0;
            }
            arFunctor(*pEntry);
            InsertIntoTable(newTable, newCap, pEntry);
            BSResource_DAP_Deallocate(pTable);
            uiCapacity = newCap;
            pTable = newTable;
            uiTombstones = 0;
            uint32_t newThresh = (newCap * 2) / 3;
            if (newThresh < 16) {
                newThresh = 16;
            }
            ++uiCount;
            ++uiTotalAllocated;
            uiGrowThreshold = newThresh;
            UnlockWrite();
        }
    } while (!pEntry);

    return pEntry;
}

} // namespace BSResource
}   // namespace ns_BSResource_REntryCache_Acquire_BGSTerrainVisibilityData_BGSTerrainVisibilityDataDB

// @f4 0x1407cc400  bsresource/bsresourceentrycache.h:415
namespace ns_BSResource_REntryCache_Acquire_lambda_c93c53fb {
extern "C" __declspec(dllimport) void __stdcall Sleep(uint32_t dwMilliseconds);

extern char MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;


template <class T>
class BSTAtomicValue {
public:
    union {
        T Value;
        long lValue;
    };

    __forceinline uint32_t CompareExchange(T aExpected, T aDesired)
    {
        return static_cast<uint32_t>(_InterlockedCompareExchange(
            &lValue,
            static_cast<long>(aDesired),
            static_cast<long>(aExpected)));
    }

    __forceinline uint32_t Increment()
    {
        return static_cast<uint32_t>(_InterlockedIncrement(&lValue));
    }

    __forceinline uint32_t Decrement()
    {
        return static_cast<uint32_t>(_InterlockedDecrement(&lValue));
    }

    __forceinline uint32_t DecrementRelease()
    {
        _mm_mfence();
        return static_cast<uint32_t>(_InterlockedDecrement(&lValue));
    }

    __forceinline uint32_t ExchangeRelease(T aDesired)
    {
        _mm_mfence();
        return static_cast<uint32_t>(_InterlockedExchange(&lValue, static_cast<long>(aDesired)));
    }
};

struct BSTSmartPointerIntrusiveRefCount {};

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    T* pPtr;
};


class BGSTerrainVisibilityData;
namespace BGSTerrainVisibilityDataDB { struct DBTraits {}; }

namespace anon {
class CacheWrapper;
}

namespace BSResource {

class Stream;

struct ID {
    uint32_t uiFile;
    uint32_t uiExt;
    uint32_t uiDir;
};

struct DAP {
    static void* Allocate(uint32_t auiBytes);
    static void Deallocate(void* apPtr);
};

namespace SDirectory2 {
class Cursor;
bool Retrieve(Cursor& arCursor, BSTSmartPointer<Stream>& aspStream);
}

template <class TTraits>
class EntryDB {};

template <class TTraits, class TDB>
struct EntryDBTraits {
    struct CArgs {};
};

struct EntryBase {
    ID NameID;
    BSTAtomicValue<volatile uint32_t> Ctrl;
    BSTSmartPointer<Stream> pStream;
};

} // namespace BSResource

extern "C" void* BSResource_EntryBase_ctor_BSResourceEntryDB(BSResource::EntryBase* apThis, const BSResource::ID& arID);
extern "C" void BSResource_REntryCache_RemoveTombstones_BGSTerrainVisibilityData(void* apThis);

namespace BSResource {

template <class TType, class TCArgs>
class Entry : public EntryBase {
public:
    Entry* pNext;
    TType Data;
    uint32_t UserFlags;

    __forceinline static Entry* AllocEntry(const ID& arID)
    {
        Entry* p = static_cast<Entry*>(MemoryManager::Instance().Allocate(sizeof(Entry), 0, false));
        if (p) {
            BSResource_EntryBase_ctor_BSResourceEntryDB(p, arID);
            p->pNext = 0;
            p->Data = 0;
            p->UserFlags = 0;
            return p;
        }
        return 0;
    }
};

template <class TType, class TCArgs, class TAlloc, uint32_t N>
struct EntryCacheTraits {
    typedef Entry<TType, TCArgs> TEntry;
};

template <class TTraits>
class REntryCache {
public:
    typedef typename TTraits::TEntry TEntry;

    BSTAtomicValue<volatile uint32_t> Ctrl;
    TEntry** ppTable;
    uint32_t TableSize;
    uint32_t TombstoneCount;
    uint32_t Active;
    uint32_t MaxActive;
    uint32_t Misses;

private:
    friend class anon::CacheWrapper;
    TEntry** Search(const ID& arID, const TEntry* const apSentinel) const;

public:
    TEntry* Create(const ID& arID);
};

} // namespace BSResource

typedef BSResource::EntryCacheTraits<
    BGSTerrainVisibilityData*,
    BSResource::EntryDBTraits<BGSTerrainVisibilityDataDB::DBTraits, BSResource::EntryDB<BGSTerrainVisibilityDataDB::DBTraits> >::CArgs,
    BSResource::DAP,
    64> CacheTraits;

extern "C" CacheTraits::TEntry BSResource_REntryCache_deadbeef_BGSTerrainVisibilityData;

namespace anon {

struct RetrieveLambda {
    BSResource::SDirectory2::Cursor** ppCursor;

    __forceinline void operator()(CacheTraits::TEntry* apEntry) const
    {
        BSResource::SDirectory2::Retrieve(**ppCursor, apEntry->pStream);
    }
};

struct SpinBackoff {
    uint32_t uiCount;
    __forceinline SpinBackoff() : uiCount(0) {}
    __forceinline void Wait()
    {
        if (uiCount < 10000) {
            ++uiCount;
            Sleep(0);
        } else {
            Sleep(1);
        }
    }
};

static __forceinline void InsertFresh(CacheTraits::TEntry** appTable, uint32_t auiTableSize, CacheTraits::TEntry* apEntry)
{
    uint32_t mask = auiTableSize - 1;
    uint32_t idx = mask;
    idx &= (&apEntry->NameID.uiFile)[0];
    uint32_t rem = mask;
    do {
        if (appTable[idx] == 0) {
            appTable[idx] = apEntry;
            rem = 1;
        } else {
            idx = (idx * 5 + 1) & mask;
        }
    } while (--rem != 0);
}

class CacheWrapper : public BSResource::REntryCache<CacheTraits> {
public:
    __forceinline bool CompareUpgrade()
    {
        return Ctrl.CompareExchange(1, 0x80000000U) == 1;
    }

    TEntry* AcquireImpl(const BSResource::ID& arID, const RetrieveLambda& arFunctor);
};

// src: PC_PDB_2019 0x1407cc400
CacheWrapper::TEntry* CacheWrapper::AcquireImpl(
    const BSResource::ID& arID,
    const RetrieveLambda& arFunctor)
{
    TEntry* pResult = 0;
    SpinBackoff spinCount;
    do {
        uint32_t expected = Ctrl.Value & 0x7fffffffU;
        uint32_t prev = Ctrl.CompareExchange(expected, expected + 1);
        while (prev != expected) {
            if (static_cast<int32_t>(prev) < 0) {
                spinCount.Wait();
                expected = Ctrl.Value;
            } else {
                expected = prev;
            }
            expected &= 0x7fffffffU;
            prev = Ctrl.CompareExchange(expected, expected + 1);
        }

        TEntry** ppSlot = Search(arID, &BSResource_REntryCache_deadbeef_BGSTerrainVisibilityData);
        if (ppSlot) {
            TEntry* pFound = *ppSlot;
            uint32_t isTombstone = (pFound == &BSResource_REntryCache_deadbeef_BGSTerrainVisibilityData);
            if (!isTombstone && pFound) {
                pFound->Ctrl.Increment();
                pResult = pFound;
                Ctrl.DecrementRelease();
                continue;
            }
            if (Active + 1 < MaxActive) {
                bool bUpgraded = CompareUpgrade();
                if (!bUpgraded) {
                    Ctrl.Decrement();
                    spinCount.Wait();
                } else {
                    _mm_mfence();
                    pResult = Create(arID);
                    arFunctor(pResult);
                    if (TableSize > 0x20 && TombstoneCount > (TableSize >> 1)) {
                        BSResource_REntryCache_RemoveTombstones_BGSTerrainVisibilityData(this);
                        InsertFresh(ppTable, TableSize, pResult);
                        ++Active;
                        ++Misses;
                    } else {
                        *ppSlot = pResult;
                        TombstoneCount -= isTombstone;
                        ++Active;
                        ++Misses;
                    }
                    Ctrl.ExchangeRelease(0);
                }
                continue;
            }
        }

        bool bUpgraded = CompareUpgrade();
        if (!bUpgraded) {
            Ctrl.Decrement();
            spinCount.Wait();
        } else {
            _mm_mfence();
            uint32_t newSize = TableSize << 1;
            TEntry** ppNewTable = static_cast<TEntry**>(BSResource::DAP::Allocate(newSize * 8));
            memset(ppNewTable, 0, static_cast<size_t>(newSize) * 8);
            for (uint32_t i = 0; i < TableSize; ++i) {
                TEntry* pOld = ppTable[i];
                if (pOld && pOld != &BSResource_REntryCache_deadbeef_BGSTerrainVisibilityData) {
                    InsertFresh(ppNewTable, newSize, pOld);
                }
            }
            pResult = TEntry::AllocEntry(arID);
            arFunctor(pResult);
            InsertFresh(ppNewTable, newSize, pResult);
            BSResource::DAP::Deallocate(ppTable);
            TableSize = newSize;
            ppTable = ppNewTable;
            TombstoneCount = 0;
            uint32_t newMax = (newSize * 2) / 3;
            if (newMax < 16) {
                newMax = 16;
            }
            ++Active;
            ++Misses;
            MaxActive = newMax;
            Ctrl.ExchangeRelease(0);
        }
    } while (!pResult);

    return pResult;
}

} // namespace anon
}   // namespace ns_BSResource_REntryCache_Acquire_lambda_c93c53fb

// @f4 0x1407cc7c0  bscore/bstintrusiverbtree.h:45

// In-order successor of a node in a tree whose parent pointer carries a tag bit.
TreeNode* BSTIntrusiveRBTree_Iterate_BGSTerrainVisibilityData(TreeNode* node)
{
    TreeNode* result = 0;
    if (node) {
        if (node->right) {
            TreeNode* right = node->right;
            TreeNode* next = right->left;
            if (next) {
                do {
                    node = next;
                    next = next->left;
                } while (next);
                return node;
            }
            return right;
        }
        TreeNode* parent = (TreeNode*)(node->parentAndColor & ~(uintptr_t)1);
        while (parent && !result) {
            if (parent->left == node) {
                result = parent;
            } else {
                node = parent;
                parent = (TreeNode*)(parent->parentAndColor & ~(uintptr_t)1);
            }
        }
    }
    return result;
}

// @f4 0x1407cc830  bsresource/bsresourceentryqueue.h:275
namespace ns_BSResource_EntryBucketQueue_Process_lambda_6c1d3102 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long milliseconds);

struct QueueNode {
    uint8_t fields[0x18];
    QueueNode* next;
};

struct Owner {
    void* context;
};

struct QueueSlot {
    uint32_t lock;
    uint32_t reserved;
    QueueNode* head;
    QueueNode** tail;
};

struct SlotRing {
    QueueSlot slots[128];
    uint32_t cursor;
};

void BSResource_EntryDBBase_ReleaseEntry_BGSTerrainVisibilityDataDB(void* context, QueueNode* node, uint32_t index);

inline bool TakeHead(QueueSlot* slot, QueueNode*& taken)
{
    QueueNode* head = slot->head;
    if (head == 0) {
        return false;
    }
    taken = head;
    slot->head = head->next;
    head->next = 0;
    return true;
}

// Takes the next slot of a ring and hands each queued node of that slot to a callback.
void BSResource_EntryBucketQueue_Process_lambda_6c1d3102(SlotRing* ring, Owner* aFunctor)
{
    uint32_t index;
    do {
        index = ring->cursor;
    } while (_InterlockedCompareExchange(reinterpret_cast<long*>(&ring->cursor), (index + 1) & 0x7f, index) != static_cast<long>(index));

    QueueSlot* slot = &ring->slots[index];
    QueueNode* node = 0;
    for (;;) {
        uint32_t spins = 0;
        while (_InterlockedCompareExchange(reinterpret_cast<long*>(&slot->lock), 1, 0) != 0) {
            if (spins < 10000) {
                ++spins;
                Sleep(0);
            } else {
                Sleep(1);
            }
        }
        _mm_mfence();
        bool found = TakeHead(slot, node);
        if (found && slot->head == 0) {
            slot->tail = &slot->head;
        }
        _mm_mfence();
        _InterlockedExchange(reinterpret_cast<long*>(&slot->lock), 0);
        if (!found) {
            return;
        }
        BSResource_EntryDBBase_ReleaseEntry_BGSTerrainVisibilityDataDB(aFunctor->context, node, index);
    }
}
}   // namespace ns_BSResource_EntryBucketQueue_Process_lambda_6c1d3102

// @f4 0x1407cc920  bscore/bstintrusiverbtree.h:547
namespace ns_BSTIntrusiveRBTree_RebalanceAfterRemove_BSResource_StreamerTraits_RHandleType_BGSTerrainVisibilityDataDB {
extern void BSTIntrusiveRBTree_Rotate_BGSTerrainVisibilityData_BGSTerrainVisibilityDataDB_64_RightLeft(TreeNode** root, TreeNode* node);
extern void BSTIntrusiveRBTree_Rotate_BGSTerrainVisibilityData_BGSTerrainVisibilityDataDB_64_LeftRight(TreeNode** root, TreeNode* node);

inline void RotateLeft(TreeNode** root, TreeNode* node)
{
    TreeNode* pivot = node->right;
    TreeNode* above = node->GetParent();
    TreeNode* inner = pivot->left;
    pivot->left = node;
    node->SetParent(pivot);
    node->right = inner;
    if (inner)
        inner->SetParent(node);
    if (!above)
        *root = pivot;
    else if (above->left == node)
        above->left = pivot;
    else
        above->right = pivot;
    pivot->SetParent(above);
}

// Rebalances a red-black tree after an erase when the doubly-black node is a left child.
bool BSTIntrusiveRBTree_RebalanceAfterRemove_BSResource_StreamerTraits_RHandleType_BGSTerrainVisibilityDataDB(TreeNode** arpTreeRoot, TreeNode** arpChild, TreeNode** arpParent)
{
    bool done = false;
    TreeNode* sibling = (*arpParent)->right;
    if (sibling->IsRed()) {
        sibling->SetBlack();
        (*arpParent)->SetRed();
        RotateLeft(arpTreeRoot, *arpParent);
        sibling = (*arpParent)->right;
    }
    TreeNode* outer = sibling->right;
    TreeNode* inner = sibling->left;
    if ((!inner || inner->IsBlack()) && (!outer || outer->IsBlack())) {
        sibling->SetRed();
        *arpChild = *arpParent;
        *arpParent = (*arpParent)->GetParent();
    } else {
        if (!outer || outer->IsBlack()) {
            inner->SetBlack();
            sibling->SetRed();
            BSTIntrusiveRBTree_Rotate_BGSTerrainVisibilityData_BGSTerrainVisibilityDataDB_64_RightLeft(arpTreeRoot, sibling);
            sibling = (*arpParent)->right;
        }
        sibling->SetColor((*arpParent)->IsBlack());
        (*arpParent)->SetBlack();
        if (sibling->right)
            sibling->right->SetBlack();
        BSTIntrusiveRBTree_Rotate_BGSTerrainVisibilityData_BGSTerrainVisibilityDataDB_64_LeftRight(arpTreeRoot, *arpParent);
        done = true;
    }
    return done;
}
}   // namespace ns_BSTIntrusiveRBTree_RebalanceAfterRemove_BSResource_StreamerTraits_RHandleType_BGSTerrainVisibilityDataDB

// @f4 0x1407cca60  bscore/bstintrusiverbtree.h:547
extern void BSTIntrusiveRBTree_Rotate_BGSTerrainVisibilityData_BGSTerrainVisibilityDataDB_64_LeftRight(TreeNode** root, TreeNode* node);
extern void BSTIntrusiveRBTree_Rotate_BGSTerrainVisibilityData_BGSTerrainVisibilityDataDB_64_RightLeft(TreeNode** root, TreeNode* node);

inline void RotateRight(TreeNode** root, TreeNode* node)
{
    TreeNode* pivot = node->left;
    TreeNode* above = node->GetParent();
    TreeNode* inner = pivot->right;
    pivot->right = node;
    node->SetParent(pivot);
    node->left = inner;
    if (inner)
        inner->SetParent(node);
    if (!above)
        *root = pivot;
    else if (above->right == node)
        above->right = pivot;
    else
        above->left = pivot;
    pivot->SetParent(above);
}

// Rebalances a red-black tree after an erase when the doubly-black node is a right child.
bool BSTIntrusiveRBTree_RebalanceAfterRemove_BSResource_StreamerTraits_RHandleType_BGSTerrainVisibilityDataDB_2(TreeNode** root, TreeNode** node, TreeNode** parent)
{
    bool done = false;
    TreeNode* sibling = (*parent)->left;
    if (sibling->IsRed()) {
        sibling->SetBlack();
        (*parent)->SetRed();
        RotateRight(root, *parent);
        sibling = (*parent)->left;
    }
    TreeNode* outer = sibling->left;
    TreeNode* inner = sibling->right;
    if ((!inner || inner->IsBlack()) && (!outer || outer->IsBlack())) {
        sibling->SetRed();
        *node = *parent;
        *parent = (*parent)->GetParent();
    } else {
        if (!outer || outer->IsBlack()) {
            inner->SetBlack();
            sibling->SetRed();
            BSTIntrusiveRBTree_Rotate_BGSTerrainVisibilityData_BGSTerrainVisibilityDataDB_64_LeftRight(root, sibling);
            sibling = (*parent)->left;
        }
        sibling->SetColor((*parent)->IsBlack());
        (*parent)->SetBlack();
        if (sibling->left)
            sibling->left->SetBlack();
        BSTIntrusiveRBTree_Rotate_BGSTerrainVisibilityData_BGSTerrainVisibilityDataDB_64_RightLeft(root, *parent);
        done = true;
    }
    return done;
}

// @f4 0x1407ccba0  bscore/bstintrusiverbtree.h:491
bool BSTIntrusiveRBTree_ResolveInsertUpwards_BSResource_StreamerTraits_RHandleType_BGSTerrainVisibilityDataDB(RbTree* self, RbNode** a, RbNode** b, RbNode* node) {
    RbNode* uncle = node->m_right;
    if (uncle != 0 && (unsigned char)(uncle->m_colorByte ^ 1) & 1) {
        (*b)->m_parentColor |= 1;
        uncle->m_parentColor |= 1;
        RbNode* grand = (RbNode*)(node->m_parentColor & ~(unsigned __int64)1);
        *b = grand;
        if (grand == 0)
            return true;
        *a = node;
        node->m_parentColor &= ~(unsigned __int64)1;
        return (*b)->m_color;
    }

    RbNode* n = *b;
    if (*a == n->m_right) {
        RbNode* y = n->m_right;
        RbNode* middle = y->m_left;
        unsigned __int64 parent = n->m_parentColor;
        y->m_left = n;
        n->m_parentColor &= 1;
        n->m_parentColor |= (unsigned __int64)y;
        parent &= ~(unsigned __int64)1;
        n->m_right = middle;
        if (middle != 0) {
            middle->m_parentColor &= 1;
            middle->m_parentColor |= (unsigned __int64)n;
        }
        if (parent == 0)
            self->m_root = y;
        else if (((RbNode*)parent)->m_left == n)
            ((RbNode*)parent)->m_left = y;
        else
            ((RbNode*)parent)->m_right = y;
        y->m_parentColor &= 1;
        y->m_parentColor |= parent;
        RbNode* oldA = *a;
        RbNode* oldB = *b;
        *b = oldA;
        *a = oldB;
    }

    RbNode* top = *b;
    top->m_parentColor |= 1;
    unsigned __int64 parent2 = node->m_parentColor;
    RbNode* l = node->m_left;
    parent2 &= ~(unsigned __int64)1;
    node->m_parentColor = parent2;
    RbNode* lr = l->m_right;
    l->m_right = node;
    node->m_parentColor &= 1;
    node->m_parentColor |= (unsigned __int64)l;
    parent2 &= ~(unsigned __int64)1;
    node->m_left = lr;
    if (lr != 0) {
        lr->m_parentColor &= 1;
        lr->m_parentColor |= (unsigned __int64)node;
    }
    if (parent2 == 0)
        self->m_root = l;
    else if (((RbNode*)parent2)->m_right == node)
        ((RbNode*)parent2)->m_right = l;
    else
        ((RbNode*)parent2)->m_left = l;
    l->m_parentColor &= 1;
    l->m_parentColor |= (unsigned __int64)(RbNode*)parent2;
    return true;
}

// @f4 0x1407cccf0  bscore/bstintrusiverbtree.h:491
bool BSTIntrusiveRBTree_ResolveInsertUpwards_BSResource_StreamerTraits_RHandleType_BGSTerrainVisibilityDataDB_2(RbTree* self, RbNode** a, RbNode** b, RbNode* node) {
    RbNode* uncle = node->m_left;
    if (uncle != 0 && (unsigned char)(uncle->m_colorByte ^ 1) & 1) {
        (*b)->m_parentColor |= 1;
        uncle->m_parentColor |= 1;
        RbNode* grand = (RbNode*)(node->m_parentColor & ~(unsigned __int64)1);
        *b = grand;
        if (grand == 0)
            return true;
        *a = node;
        node->m_parentColor &= ~(unsigned __int64)1;
        return (*b)->m_color;
    }

    RbNode* n = *b;
    if (*a == n->m_left) {
        RbNode* y = n->m_left;
        RbNode* middle = y->m_right;
        unsigned __int64 parent = n->m_parentColor;
        y->m_right = n;
        n->m_parentColor &= 1;
        n->m_parentColor |= (unsigned __int64)y;
        parent &= ~(unsigned __int64)1;
        n->m_left = middle;
        if (middle != 0) {
            middle->m_parentColor &= 1;
            middle->m_parentColor |= (unsigned __int64)n;
        }
        if (parent == 0)
            self->m_root = y;
        else if (((RbNode*)parent)->m_right == n)
            ((RbNode*)parent)->m_right = y;
        else
            ((RbNode*)parent)->m_left = y;
        y->m_parentColor &= 1;
        y->m_parentColor |= parent;
        RbNode* oldA = *a;
        RbNode* oldB = *b;
        *b = oldA;
        *a = oldB;
    }

    RbNode* top = *b;
    top->m_parentColor |= 1;
    unsigned __int64 parent2 = node->m_parentColor;
    RbNode* l = node->m_right;
    parent2 &= ~(unsigned __int64)1;
    node->m_parentColor = parent2;
    RbNode* lr = l->m_left;
    l->m_left = node;
    node->m_parentColor &= 1;
    node->m_parentColor |= (unsigned __int64)l;
    parent2 &= ~(unsigned __int64)1;
    node->m_right = lr;
    if (lr != 0) {
        lr->m_parentColor &= 1;
        lr->m_parentColor |= (unsigned __int64)node;
    }
    if (parent2 == 0)
        self->m_root = l;
    else if (((RbNode*)parent2)->m_left == node)
        ((RbNode*)parent2)->m_left = l;
    else
        ((RbNode*)parent2)->m_right = l;
    l->m_parentColor &= 1;
    l->m_parentColor |= (unsigned __int64)(RbNode*)parent2;
    return true;
}

// @f4 0x1407cce40  bscore/bstintrusiverbtree.h:436
struct TaggedTreeNode {
    uintptr_t unknown00;
    uintptr_t unknown08;
    TaggedTreeNode* left;
    TaggedTreeNode* right;
    uintptr_t unknown20;
    uintptr_t parentAndColor;
};

// src: reasoned name from rotating the right child up while preserving the parent color bit.
void RotateTaggedTreeLeft(TaggedTreeNode*& root, TaggedTreeNode* node)
{
    const uintptr_t colorMask = 1;
    TaggedTreeNode* pivot = node->right;
    TaggedTreeNode* parent = reinterpret_cast<TaggedTreeNode*>(node->parentAndColor & ~colorMask);
    TaggedTreeNode* middle = pivot->left;

    pivot->left = node;
    node->parentAndColor &= colorMask;
    node->parentAndColor |= reinterpret_cast<uintptr_t>(pivot);
    node->right = middle;
    if (middle) {
        middle->parentAndColor &= colorMask;
        middle->parentAndColor |= reinterpret_cast<uintptr_t>(node);
    }

    if (!parent) {
        root = pivot;
    } else if (parent->left == node) {
        parent->left = pivot;
    } else {
        parent->right = pivot;
    }

    pivot->parentAndColor &= colorMask;
    pivot->parentAndColor |= reinterpret_cast<uintptr_t>(parent);
}

// @f4 0x1407cceb0  bscore/bstintrusiverbtree.h:436
namespace ns_BSTIntrusiveRBTree_Rotate_BGSTerrainVisibilityData_BGSTerrainVisibilityDataDB_64_RightLeft {

struct Tree
{
	TreeNode* root;

	void BSTIntrusiveRBTree_Rotate_BGSTerrainVisibilityData_BGSTerrainVisibilityDataDB_64_RightLeft(TreeNode* a_node);
};

void Tree::BSTIntrusiveRBTree_Rotate_BGSTerrainVisibilityData_BGSTerrainVisibilityDataDB_64_RightLeft(TreeNode* apNode)
{
	TreeNode* pivot = apNode->left;
	TreeNode* parent = apNode->GetParent();
	TreeNode* inner = pivot->right;
	pivot->right = apNode;
	apNode->SetParent(pivot);
	apNode->left = inner;
	if (inner)
		inner->SetParent(apNode);
	if (!parent)
		root = pivot;
	else if (parent->right == apNode)
		parent->right = pivot;
	else
		parent->left = pivot;
	pivot->SetParent(parent);
}
}   // namespace ns_BSTIntrusiveRBTree_Rotate_BGSTerrainVisibilityData_BGSTerrainVisibilityDataDB_64_RightLeft

// @f4 0x1407ccf20  bsresource/bsresourcestreamer.h:24
namespace ns_BSResource_StreamRequestGetStreamKey_BGSTerrainVisibilityData {
struct StreamBase
{
    virtual void unknown000();
    virtual void DoOpen();
    virtual void DoClose();
    virtual void* DoGetKey();
};

struct Object
{
    uint8_t unknown000[0x10];
    StreamBase* subObject;
};

void* BSResource_StreamRequestGetStreamKey_BGSTerrainVisibilityData(Object* aEntry)
{
    StreamBase* subObject = aEntry->subObject;
    if (subObject != nullptr)
        return subObject->DoGetKey();
    return nullptr;
}
}   // namespace ns_BSResource_StreamRequestGetStreamKey_BGSTerrainVisibilityData

// @f4 0x1407ccf40  VC/type_traits:1790
// Returns the object it is given unchanged.
void* std_move_BGSTerrainVisibilityData(void* self)
{
    return self;
}

// @f4 0x1407ccf50  bscore/BSTObjectArena.h:145
namespace ns_BSTObjectArena_ctor_BGSTerrainVisibilityData {
void BSTObjectArenaScrapAllocBase_ctor(void*);

struct Object
{
    uint8_t pad0[0x8];
    void* field1;
    void* field2;
    void* field3;
    void* field4;
    void* field5;
    void* field6;
    int32_t field7;
};

void* BSTObjectArena_ctor_BGSTerrainVisibilityData(void* apArg1)
{
    BSTObjectArenaScrapAllocBase_ctor(apArg1);
    Object* obj = static_cast<Object*>(apArg1);
    obj->field3 = nullptr;
    obj->field4 = nullptr;
    obj->field1 = nullptr;
    obj->field2 = (uint8_t*)apArg1 + 8;
    obj->field5 = nullptr;
    obj->field6 = nullptr;
    obj->field7 = 0;
    return apArg1;
}
}   // namespace ns_BSTObjectArena_ctor_BGSTerrainVisibilityData

// @f4 0x1407cd000  bsresource/bsresourceentry.h:140
namespace ns_BSResource_Entry_ctor_BGSTerrainVisibilityData {
void BSResource_EntryBase_ctor_BSResourceEntryDB(void*);

struct Object
{
    uint8_t pad0[0x18];
    void* field1;
    void* field2;
    int32_t field3;
};

void* BSResource_Entry_ctor_BGSTerrainVisibilityData(void* apArg1)
{
    BSResource_EntryBase_ctor_BSResourceEntryDB(apArg1);
    Object* obj = static_cast<Object*>(apArg1);
    obj->field1 = nullptr;
    obj->field2 = nullptr;
    obj->field3 = 0;
    return apArg1;
}
}   // namespace ns_BSResource_Entry_ctor_BGSTerrainVisibilityData

// @f4 0x1407cd060  bsresource/BSResourceEntryDB.h:1385
namespace ns_BSResource_EntryDB_BGSTerrainVisibilityDataDB_DBTraits_ctor {
extern "C" void __fastcall BSResource_IEntryDB_ctor(void* p);
extern "C" void __fastcall BSResource_EntryDBBase_ctor_BGSTerrainVisibilityDataDB(void* p);
extern "C" uint8_t BSResource_EntryDB_BGSTerrainVisibilityDataDB_DBTraits_vftable[];

struct Derived;
extern "C" Derived* BSTSingletonSDMBase_pinstanceS_BGSTerrainVisibilityDataDB;

struct Base0 {
    void* vtbl;
    uint8_t pad[0xf8];
    Base0() { BSResource_IEntryDB_ctor(this); }
};

struct Base1 {
    uint8_t pad[0x3280];
    Base1() { BSResource_EntryDBBase_ctor_BGSTerrainVisibilityDataDB(this); }
};

struct Base2 {
    uint64_t val;
};

struct Derived : public Base0, public Base1, public Base2 {
    // src: reasoned name
    Derived();
};

Derived::Derived() {
    Base2* b = (Base2*)((char*)this + 0x3380);
    BSTSingletonSDMBase_pinstanceS_BGSTerrainVisibilityDataDB = b ? (Derived*)((char*)b - 0x3380) : 0;
    vtbl = BSResource_EntryDB_BGSTerrainVisibilityDataDB_DBTraits_vftable;
}
}   // namespace ns_BSResource_EntryDB_BGSTerrainVisibilityDataDB_DBTraits_ctor

// @f4 0x1407cd0d0  bsresource/BSResourceEntryDB.h:486
namespace ns_BSResource_EntryDBBase_ctor_BGSTerrainVisibilityDataDB {
void* BSResource_DAP_Allocate(uint32_t size);

struct Atomic32
{
    volatile uint32_t v;
    Atomic32& operator=(const Atomic32& o) { v = o.v; return *this; }
};

struct Cell
{
    Cell() throw() : tag(0), next(0), self(&next) {}
    uint32_t tag;
    uint64_t next;
    void* self;
};

struct Sub_BSResource_Streamer_ctor_BGSTerrainVisibilityData
{
    Sub_BSResource_Streamer_ctor_BGSTerrainVisibilityData() throw();
    char storage[0x2500];
};

struct CellArray
{
    CellArray() throw() {}
    Cell cells[128];
};

#pragma pack(push, 4)
struct Pool
{
    Pool* BSResource_EntryDBBase_ctor_BGSTerrainVisibilityDataDB();

    void* head;                     // 0x00
    uint32_t v8;                    // 0x08
    uint8_t flag;                   // 0x0c
    char pad0d[0x80 - 0xd];
    Atomic32 lock;        // 0x80
    char pad84[4];
    void* buffer;                   // 0x88
    uint64_t cap90;                 // 0x90
    uint32_t v98;                   // 0x98
    uint64_t v9c;                   // 0x9c
    char padA4[0x100 - 0xa4];
    Sub_BSResource_Streamer_ctor_BGSTerrainVisibilityData sub;        // 0x100
    CellArray cells;      // 0x2600
    uint32_t tail;                  // 0x3200
};
#pragma pack(pop)

Pool* Pool::BSResource_EntryDBBase_ctor_BGSTerrainVisibilityDataDB()
{
    v8 = 8;
    head = 0;
    flag = 0;
    Atomic32 zeroLock; zeroLock.v = 0;
    lock = zeroLock;
    void* mem = BSResource_DAP_Allocate(0x200);
    cap90 = 0x40;
    v98 = 0;
    buffer = mem;
    v9c = 0x10;
    memset(mem, 0, 0x200);
    sub.Sub_BSResource_Streamer_ctor_BGSTerrainVisibilityData::Sub_BSResource_Streamer_ctor_BGSTerrainVisibilityData();
    cells.CellArray::CellArray();
    tail = 0;
    return this;
}
}   // namespace ns_BSResource_EntryDBBase_ctor_BGSTerrainVisibilityDataDB

// @f4 0x1407cd1b0
// The callee initializes the object in place; this wrapper forwards it and returns the same object.
void BSTLocklessQueue_ObjQueueBase_ctor_BGSTerrainVisibilityData(void* self);

// src: reasoned name — forwards initialization to the callee and returns the same object.
void* InitAndReturnSelf(void* self) {
    BSTLocklessQueue_ObjQueueBase_ctor_BGSTerrainVisibilityData(self);
    return self;
}

// @f4 0x1407cd1d0  bscore/bstlocklessqueue.h:386
namespace ns_BSTLocklessQueue_ObjQueueBase_ctor_BGSTerrainVisibilityData {
namespace BGSTerrainVisibilityDataDB {

struct QueuedEntry {
    int64_t key0;
    int64_t key1;
    uint64_t data[6];

    QueuedEntry() {
        key0 = -1;
        key1 = -1;
        data[0] = 0;
        data[1] = 0;
        data[2] = 0;
        data[3] = 0;
        data[4] = 0;
        data[5] = 0;
    }
};

__declspec(align(64)) struct PtrMultiProdCons {
    QueuedEntry* data[128];
    volatile uint32_t start;
    uint8_t padStart[0x7c];
    volatile uint32_t fetched;
    uint8_t padFetched[0x7c];
    volatile uint32_t end;
    uint8_t padEnd[0x7c];
    volatile uint32_t allocated;
    uint8_t padAllocated[0x7c];

    PtrMultiProdCons() {
        memset(data, 0, sizeof(data));
        start = 0;
        end = 0;
        fetched = 0;
        allocated = 0;
    }
};

struct ObjQueueBase {
    QueuedEntry data[64];
    PtrMultiProdCons queued;
    PtrMultiProdCons free;

    ObjQueueBase();
};

} // namespace BGSTerrainVisibilityDataDB

extern void BSTLocklessQueue_PtrMultiProdCons_Add_BGSTerrainVisibilityData(
    BGSTerrainVisibilityDataDB::PtrMultiProdCons* queue,
    BGSTerrainVisibilityDataDB::QueuedEntry* entry);

// Initializes the lockless entry pool and free queue for terrain visibility data.
// src: RTTI (BSResource_EntryDBBGSTerrainVisibilityDataDB_DBTraitsSingleton)
BGSTerrainVisibilityDataDB::ObjQueueBase::ObjQueueBase() {
    for (uint32_t i = 0; i < 64; ++i) {
        BSTLocklessQueue_PtrMultiProdCons_Add_BGSTerrainVisibilityData(&free, &data[i]);
    }
}
}   // namespace ns_BSTLocklessQueue_ObjQueueBase_ctor_BGSTerrainVisibilityData

// @f4 0x1407cd3e0  bscore/bstlocklessqueue.h:193
namespace ns_BSTLocklessQueue_PtrMultiProdCons_ctor_BGSTerrainVisibilityData {
extern "C" __declspec(dllimport) void* __stdcall memset(void*, int, size_t);

void* BSTLocklessQueue_PtrMultiProdCons_ctor_BGSTerrainVisibilityData(void* apArg1)
{
    memset(apArg1, 0, 0x400);
    *(int*)((uint8_t*)apArg1 + 0x400) = 0;
    *(int*)((uint8_t*)apArg1 + 0x500) = 0;
    *(int*)((uint8_t*)apArg1 + 0x480) = 0;
    *(int*)((uint8_t*)apArg1 + 0x580) = 0;
    return apArg1;
}
}   // namespace ns_BSTLocklessQueue_PtrMultiProdCons_ctor_BGSTerrainVisibilityData

// @f4 0x1407cd420  bsresource/bsresourceentrycache.h:341
namespace ns_BSResource_REntryCache_ctor_BGSTerrainVisibilityData {
// addr: 0x14066f5a0
// src: public symbol (BSResource::REntryCache constructor, DAP allocator, 64 buckets)

void* BSResource_DAP_Allocate(uint32_t size);

// src: reasoned name
struct AtomicValue
{
    AtomicValue(uint32_t v) : value(v) {}
    uint32_t operator=(const AtomicValue& rhs) { value = rhs.value; return value; }

    volatile uint32_t value;
};

// src: reasoned name
struct EntryCache
{
    EntryCache* BSResource_REntryCache_ctor_BGSTerrainVisibilityData();

    AtomicValue lock;     // 0x00
    void* buckets;                  // 0x08
    uint32_t capacity;              // 0x10
    uint32_t tombstones;            // 0x14
    uint32_t count;                 // 0x18
    uint32_t growAt;                // 0x1c
    uint32_t reserved;              // 0x20
};

EntryCache* EntryCache::BSResource_REntryCache_ctor_BGSTerrainVisibilityData()
{
    lock = AtomicValue(0);
    void* mem = BSResource_DAP_Allocate(0x200);
    capacity = 0x40;
    tombstones = 0;
    count = 0;
    buckets = mem;
    growAt = 0x10;
    reserved = 0;
    memset(mem, 0, 0x200);
    return this;
}
}   // namespace ns_BSResource_REntryCache_ctor_BGSTerrainVisibilityData

// @f4 0x1407cd490  bsresource/bsresourcestreamer.h:441
namespace ns_BSResource_Streamer_ctor_BGSTerrainVisibilityData {
extern "C" unsigned char BSResource_Streamer_deadbeef_BGSTerrainVisibilityData[];
void BSTLocklessQueue_ObjQueueBase_ctor_BGSTerrainVisibilityData(void*);
void BSFixedString_ctor(void*);

struct ObjQueueBase
{
    uint8_t data[0x1c00];
    ObjQueueBase()
    {
        BSTLocklessQueue_ObjQueueBase_ctor_BGSTerrainVisibilityData(this);
    }
};

struct BSFixedString
{
    void* data;
    BSFixedString()
    {
        BSFixedString_ctor(this);
    }
};

struct Flag
{
    uint8_t v;
};

struct Entry
{
    Flag m0;
    BSFixedString m8;

    Entry()
        : m0()
        , m8()
    {
    }
};

struct Streamer
{
    uint8_t m0[0x400];
    ObjQueueBase m400;
    Entry m2000[64];
    int m2400;
    uint8_t pad2404[0x3c];
    __int64 m2440;
    __int64 m2448;
    void* m2450;
    void* m2458;
    void* m2460;
    void* m2468;
    void* m2470;
    void* m2478;
    int m2480;
    uint8_t pad2484[0x4];
    void* m2488;
    void* m2490;
    void* m2498;
    int m24a0;

    Streamer();
};

Streamer::Streamer()
    : m400()
{
    m2400 = 0;
    m2450 = 0;
    m2458 = 0;
    m2460 = 0;
    m2468 = 0;
    m2470 = 0;
    m2478 = 0;
    (&m2440)[0] = -1;
    (&m2448)[0] = -1;
    m2480 = 0;
    m2488 = 0;
    m2490 = 0;
    m24a0 = 0;
    (*(void**)&m2440) = 0;
    m2498 = BSResource_Streamer_deadbeef_BGSTerrainVisibilityData;
    (*(void**)&m2448) = 0;
    memset(this, 0, 0x400);
}
}   // namespace ns_BSResource_Streamer_ctor_BGSTerrainVisibilityData

// @f4 0x1407cd580  bsresource/BSResourceEntryDB.h:436
void BSFixedString_ctor_2(void*);

void* BSResource_EntryDBTraits_CArgs_ctor_BGSTerrainVisibilityDataDB_ArgsType(void* apArg1)
{
    void* ptr = reinterpret_cast<uint8_t*>(apArg1) + 8;
    BSFixedString_ctor_2(ptr);
    return apArg1;
}

// @f4 0x1407cd5a0  bsresource/BSResourceEntryDB.h:440
namespace ns_BSResource_EntryDBTraits_CArgs_ctor_BGSTerrainVisibilityDataDB_BGSTerrainVisibilityDataDB {
void BSFixedString_ctor_2(void*, void*);

void* BSResource_EntryDBTraits_CArgs_ctor_BGSTerrainVisibilityDataDB_BGSTerrainVisibilityDataDB(void* apArg1, void* arRhs)
{
    void* ptr1 = reinterpret_cast<uint8_t*>(apArg1) + 8;
    void* ptr2 = reinterpret_cast<uint8_t*>(arRhs) + 8;
    BSFixedString_ctor_2(ptr1, ptr2);
    return apArg1;
}
}   // namespace ns_BSResource_EntryDBTraits_CArgs_ctor_BGSTerrainVisibilityDataDB_BGSTerrainVisibilityDataDB

// @f4 0x1407cd5c0  bsresource/BSResourceEntryDB.h:432
namespace ns_BSResource_EntryDBTraits_CArgs_ctor_BGSTerrainVisibilityDataDB_BGSTerrainVisibilityDataDB_2 {
extern "C" void BSFixedString_ctor(void* string);

// A one-byte flag value.  src: reasoned name
struct ArgsType
{
    uint8_t m_uValue;
};

// src: reasoned name
struct Self
{
    ArgsType    m_kFlag;       // 0x00
    uint8_t m_auGap01[7];
    void*   m_pString;     // 0x08
};

// src: reasoned name — clears the flag and default-constructs the interned string.
Self* BSResource_EntryDBTraits_CArgs_ctor_BGSTerrainVisibilityDataDB_BGSTerrainVisibilityDataDB_2(Self* self)
{
    self->m_kFlag = ArgsType();
    BSFixedString_ctor(&self->m_pString);
    return self;
}
}   // namespace ns_BSResource_EntryDBTraits_CArgs_ctor_BGSTerrainVisibilityDataDB_BGSTerrainVisibilityDataDB_2

// @f4 0x1407cd610  shared/distantterrain/BGSTerrainVisibilityDataDB.cpp:31
void* BSResource_PrepareName(void* apBuffer, int aiSize, const char* apName, const char* apPrefix);

void* BGSTerrainVisibilityDataDB_NameContext_ctor(char* apThis, const char* apName)
{
	*reinterpret_cast<void**>(apThis + 0x108) = BSResource_PrepareName(apThis, 0x104, apName, "vis\\");
	return apThis;
}

// @f4 0x1407cd680  bscore/BSTObjectArena.h:149
namespace ns_BSTObjectArena_dtor_BGSTerrainVisibilityData {
struct QueueBlock {
    void* items[128];
    QueueBlock* next; // +0x400
};

struct BlockQueue;
void BSTObjectArenaScrapAlloc_Deallocate(BlockQueue* queue, QueueBlock* block);
void BSTObjectArenaScrapAllocBase_dtor(BlockQueue* queue);

struct BlockQueue {
    void ReleaseBlock(QueueBlock* block)
    {
        QueueBlock* next = block->next;
        if (block == tail) {
            readBlock = 0;
            cursor = 0;
            tailLink = &head;
            tail = 0;
        } else {
            cursor = (char*)next;
        }
        BSTObjectArenaScrapAlloc_Deallocate(this, block);
        head = next;
    }

    void ReleaseHead()
    {
        QueueBlock* next = head->next;
        if (head == tail) {
            readBlock = 0;
            cursor = 0;
            tailLink = &head;
            tail = 0;
        } else {
            cursor = (char*)next;
        }
        BSTObjectArenaScrapAlloc_Deallocate(this, head);
        head = next;
    }

    void* allocator;        // +0x00
    QueueBlock* head;       // +0x08
    QueueBlock** tailLink;  // +0x10
    QueueBlock* tail;       // +0x18
    QueueBlock* freeBlocks; // +0x20
    void* readBlock;        // +0x28
    char* cursor;           // +0x30
    uint32_t count;         // +0x38
};

void BSTObjectArena_dtor_BGSTerrainVisibilityData(BlockQueue* queue)
{
    while (queue->count) {
        QueueBlock* block = queue->head;
        queue->cursor += 8;
        if (queue->cursor >= (char*)&block->next)
            queue->ReleaseBlock(block);
        --queue->count;
    }
    while (queue->head)
        queue->ReleaseHead();
    queue->tail = 0;
    queue->readBlock = 0;
    queue->cursor = 0;
    queue->tailLink = &queue->head;
    while (queue->freeBlocks) {
        QueueBlock* next = queue->freeBlocks->next;
        BSTObjectArenaScrapAlloc_Deallocate(queue, queue->freeBlocks);
        queue->freeBlocks = next;
    }
    BSTObjectArenaScrapAllocBase_dtor(queue);
}
}   // namespace ns_BSTObjectArena_dtor_BGSTerrainVisibilityData

// @f4 0x1407cd7e0  bsresource/BSResourceEntryDB.h:1388
namespace ns_BSResource_EntryDB_BGSTerrainVisibilityDataDB_DBTraits_dtor {
struct Object;
struct Object2;
struct Object4;

struct Object
{
    void* m0;
    uint8_t pad8[0xf8];
    unsigned char m100;
};

struct Object2
{
    uint8_t pad0[0x80];
    unsigned char m80;
    uint8_t pad81[0x7];
    void* m88;
    uint8_t pad90[0x2478];
    unsigned char m2508;
    uint8_t pad2509[0xf7];
    unsigned char m2600;
};

struct Object4
{
    void* m0;
    void* m8;
};

extern void* BSTSingletonSDMBase_pinstanceS_BGSTerrainVisibilityDataDB;
extern unsigned char BSResource_EntryDB_BGSTerrainVisibilityDataDB_DBTraits_vftable[];
void BSResource_EntryBucketQueue_Process_lambda_6c1d3102(void*, void*);
void BSResource_REntryCache_Clear_BGSTerrainVisibilityData(void*);
void BSResource_EntryDBBase_EmptyLoadQueue_BGSTerrainVisibilityDataDB(void*);
void BSFixedString_dtor(void*);
void BSResource_IEntryDB_dtor(Object*);
void BSResource_DAP_Deallocate(void*);

void BSResource_EntryDB_BGSTerrainVisibilityDataDB_DBTraits_dtor(Object* apArg1)
{
    apArg1->m0 = BSResource_EntryDB_BGSTerrainVisibilityDataDB_DBTraits_vftable;
    Object2* sub2 = (Object2*)&apArg1->m100;
    BSResource_EntryDBBase_EmptyLoadQueue_BGSTerrainVisibilityDataDB(sub2);
    __int64 cur;
    {
        void* tmp;
        tmp = sub2;
        cur = 0x80;
        do
        {
            BSResource_EntryBucketQueue_Process_lambda_6c1d3102(&sub2->m2600, &tmp);
            cur = cur - 1;
        } while ((cur) != 0);
    }
    BSTSingletonSDMBase_pinstanceS_BGSTerrainVisibilityDataDB = (void*)cur;
    int cur3 = (int)cur + 0x3f;
    Object4* cur2 = (Object4*)&sub2->m2508;
    do
    {
        --cur2;
        BSFixedString_dtor(cur2);
        cur3 = cur3 - 1;
    } while ((cur3) >= 0);
    BSResource_REntryCache_Clear_BGSTerrainVisibilityData(&sub2->m80);
    BSResource_DAP_Deallocate(sub2->m88);
    BSResource_IEntryDB_dtor(apArg1);
}
}   // namespace ns_BSResource_EntryDB_BGSTerrainVisibilityDataDB_DBTraits_dtor

// @f4 0x1407cd8a0  bsresource/BSResourceEntryDB.h:488
namespace ns_BSResource_EntryDBBase_dtor_BGSTerrainVisibilityDataDB {
struct Slot
{
    BSFixedString_dtor_ name;       // 0x00
    void* extra;                            // 0x08
};

void BSResource_REntryCache_Clear_BGSTerrainVisibilityData(void* cache) throw();    // REntryCache::Clear
void BSResource_DAP_Deallocate(void* memory) throw();   // DAP::Deallocate

class EntryDB
{
public:
    void BSResource_EntryDBBase_dtor_BGSTerrainVisibilityDataDB() throw();

    char pad00[0x80];
    char cache[8];                          // 0x80
    void* cacheBlock;                       // 0x88
    char pad90[0x2108 - 0x90];
    Slot slots[64];               // 0x2108
};

void EntryDB::BSResource_EntryDBBase_dtor_BGSTerrainVisibilityDataDB() throw()
{
    int i = 63;
    Slot* slot = slots + 64;
    do
    {
        --slot;
        slot->name.~BSFixedString_dtor_();
    } while (--i >= 0);
    BSResource_REntryCache_Clear_BGSTerrainVisibilityData(cache);
    BSResource_DAP_Deallocate(cacheBlock);
}
}   // namespace ns_BSResource_EntryDBBase_dtor_BGSTerrainVisibilityDataDB

// @f4 0x1407cd930  bsresource/bsresourceentrycache.h:346
namespace ns_BSResource_REntryCache_dtor_BGSTerrainVisibilityData {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk8;
};

void BSResource_REntryCache_Clear_BGSTerrainVisibilityData(NiAVObject* object);
void BSResource_DAP_Deallocate(void* unk8);

void BSResource_REntryCache_dtor_BGSTerrainVisibilityData(NiAVObject* object)
{
    BSResource_REntryCache_Clear_BGSTerrainVisibilityData(object);
    BSResource_DAP_Deallocate(object->unk8);
}
}   // namespace ns_BSResource_REntryCache_dtor_BGSTerrainVisibilityData

// @f4 0x1407cd950  bsresource/BSResourceEntryDB.h:351
namespace ns_BSResource_RHandleType_dtor_BGSTerrainVisibilityData {
extern "C" bool BSResource_EntryDBBaseUtil_ReleaseEntryAction(EntryNode* apEntry);
extern "C" void BSResource_EntryQueue_Push_BGSTerrainVisibilityData(void* apQueue, EntryNode* apEntry);

struct QueueSlot {
    EntryNode* pHead;
    EntryNode** ppTail;
    uint64_t uiLock;

    void Push(EntryNode* apEntry) {
        BSResource_EntryQueue_Push_BGSTerrainVisibilityData(this, apEntry);
    }
};

struct BucketQueue {
    QueueSlot Buckets[128];
    volatile uint32_t uiStep;

    __forceinline void Push(EntryNode* apEntry) {
        uint32_t s = uiStep + (128U - 1U);
        Buckets[s & (128U - 1U)].Push(apEntry);
    }
};

struct EntryDBMgr {
    uint64_t aHeader[1248];
    BucketQueue ReleaseQueue;
};

extern "C" EntryDBMgr* BSTSingletonSDMBase_pinstanceS_BGSTerrainVisibilityDataDB;

struct RHandle {
    EntryNode* pEntry;
    ~RHandle();
};

// src: PC_PDB_2019 0x1407cd950
RHandle::~RHandle() {
    EntryNode* entry = pEntry;
    if (entry) {
        EntryDBMgr* db = BSTSingletonSDMBase_pinstanceS_BGSTerrainVisibilityDataDB;
        if (BSResource_EntryDBBaseUtil_ReleaseEntryAction(entry)) {
            db->ReleaseQueue.Push(entry);
        }
    }
}
}   // namespace ns_BSResource_RHandleType_dtor_BGSTerrainVisibilityData

// @f4 0x1407cd9b0  bsresource/bsresourcestreamer.h:449
namespace ns_BSResource_Streamer_dtor_BGSTerrainVisibilityData {
// addr: 0x1407cd9b0
// src: reasoned name (symbol map: ??1BSFixedString@@QEAA@XZ at 0x141b41e60)

struct Self
{
    char pad000[0x2408];
    char m_a2408[0x10];  // 0x2408
};

extern void BSFixedString_dtor(void* p);

void BSResource_Streamer_dtor_BGSTerrainVisibilityData(Self* self)
{
    int i = 0x3f;
    char* p = (char*)self + 0x2408;
    for (; i >= 0; --i)
    {
        p -= 0x10;
        BSFixedString_dtor(p);
    }
}
}   // namespace ns_BSResource_Streamer_dtor_BGSTerrainVisibilityData

// @f4 0x1407cda10  bsresource/BSResourceEntryDB.h:353
namespace ns_BSResource_RHandleType_operator_assign_BGSTerrainVisibilityData {
// src: PC_PDB_2019 0x1407cda10

class BGSTerrainVisibilityData;
namespace BGSTerrainVisibilityDataDB { struct DBTraits {}; }

namespace BSResource {

struct EntryBase {
    uint32_t uiNameFile;
    uint32_t uiNameExt;
    uint32_t uiNameDir;
    uint32_t uiCtrl;
    void* pStream;
};

struct EntryDBBaseUtil {
    static bool ReleaseEntryAction(EntryBase* apEntry);
};

template <class T, class CArgs>
class Entry : public EntryBase {
public:
    Entry* pNext;
    T Data;
    uint32_t UserFlags;
};

template <class EntryT>
class EntryQueue {
public:
    void Push(EntryT* apEntry);
    EntryT* pHead;
    EntryT** ppTail;
    uint64_t uiLock;
};

template <class EntryT, uint32_t N>
struct EntryBucketQueue {
    EntryQueue<EntryT> Buckets[N];
    volatile uint32_t uiStep;

    __forceinline void Push(EntryT* apEntry) {
        uint32_t s = uiStep + (N - 1U);
        Buckets[s & (N - 1U)].Push(apEntry);
    }
};

template <class Traits, class DB>
struct EntryDBTraits {
    struct CArgs {};
};

struct StreamerSlot16 {
    uint64_t aWords[2];
};

class IEntryDB {
public:
    virtual ~IEntryDB();
    StreamerSlot16 aNotifyState[15];
    uint64_t uiNotifyTail;
};

template <class Traits>
class EntryDB : public IEntryDB {
public:
    typedef Entry<BGSTerrainVisibilityData*, typename EntryDBTraits<Traits, EntryDB<Traits> >::CArgs> EntryType;
    StreamerSlot16 aStreamerState[608];
    EntryBucketQueue<EntryType, 128> ReleaseQueue;
};

template <class EntryT, class DB>
class RHandleType {
public:
    mutable EntryT* pEntry;
    RHandleType& operator=(EntryT* apRhs);
    RHandleType& operator=(const RHandleType& arRhs);
};

} // namespace BSResource

extern "C" BSResource::EntryDB<BGSTerrainVisibilityDataDB::DBTraits>* BSTSingletonSDMBase_pinstanceS_BGSTerrainVisibilityDataDB;

namespace BSResource {

template <>
RHandleType<
    Entry<BGSTerrainVisibilityData*, EntryDBTraits<BGSTerrainVisibilityDataDB::DBTraits, EntryDB<BGSTerrainVisibilityDataDB::DBTraits> >::CArgs>,
    EntryDB<BGSTerrainVisibilityDataDB::DBTraits>
>& RHandleType<
    Entry<BGSTerrainVisibilityData*, EntryDBTraits<BGSTerrainVisibilityDataDB::DBTraits, EntryDB<BGSTerrainVisibilityDataDB::DBTraits> >::CArgs>,
    EntryDB<BGSTerrainVisibilityDataDB::DBTraits>
>::operator=(Entry<BGSTerrainVisibilityData*, EntryDBTraits<BGSTerrainVisibilityDataDB::DBTraits, EntryDB<BGSTerrainVisibilityDataDB::DBTraits> >::CArgs>* apRhs) {
    typedef Entry<BGSTerrainVisibilityData*, EntryDBTraits<BGSTerrainVisibilityDataDB::DBTraits, EntryDB<BGSTerrainVisibilityDataDB::DBTraits> >::CArgs> EntryT;
    EntryT* old = pEntry;
    if (apRhs != old) {
        pEntry = apRhs;
        if (old) {
            EntryDB<BGSTerrainVisibilityDataDB::DBTraits>* db = BSTSingletonSDMBase_pinstanceS_BGSTerrainVisibilityDataDB;
            if (EntryDBBaseUtil::ReleaseEntryAction(old)) {
                db->ReleaseQueue.Push(old);
            }
        }
    }
    return *this;
}

} // namespace BSResource
}   // namespace ns_BSResource_RHandleType_operator_assign_BGSTerrainVisibilityData

// @f4 0x1407cda90  bsresource/BSResourceEntryDB.h:444
namespace ns_BSResource_EntryDBTraits_CArgs_operator_assign_BGSTerrainVisibilityDataDB {
void BSFixedString_operator_assign(void*, void*);

void* BSResource_EntryDBTraits_CArgs_operator_assign_BGSTerrainVisibilityDataDB(void* apArg1, void* arRhs)
{
    void* ptr1 = reinterpret_cast<uint8_t*>(apArg1) + 8;
    void* ptr2 = reinterpret_cast<uint8_t*>(arRhs) + 8;
    BSFixedString_operator_assign(ptr1, ptr2);
    return apArg1;
}
}   // namespace ns_BSResource_EntryDBTraits_CArgs_operator_assign_BGSTerrainVisibilityDataDB

// @f4 0x1407cdc10
// Engine globals for the heap hooks and the shared heap state.
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;

void BSResource_EntryDB_BGSTerrainVisibilityDataDB_DBTraits_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* BSResource_EntryDB_scalar_deleting_dtor_BGSTerrainVisibilityDataDB(void* object, uint32_t flags)
{
    BSResource_EntryDB_BGSTerrainVisibilityDataDB_DBTraits_dtor(object);
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}

// @f4 0x1407cdc70
namespace ns_BSResource_EntryDBTraits_CArgs_scalar_deleting_dtor_BGSTerrainVisibilityDataDB {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSFixedString_dtor(void*, int);

void* BSResource_EntryDBTraits_CArgs_scalar_deleting_dtor_BGSTerrainVisibilityDataDB(void* apArg1, int apArg2)
{
    BSFixedString_dtor((char*)apArg1 + 8, apArg2);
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
}   // namespace ns_BSResource_EntryDBTraits_CArgs_scalar_deleting_dtor_BGSTerrainVisibilityDataDB

// @f4 0x1407cdcf0  bsresource/bsresourcestreamer.h:365
namespace ns_BSResource_Streamer_AcquireEntry_BGSTerrainVisibilityData {
struct Node
{
    uint8_t unknown000[0x38];
    void* target;
};

struct Entry
{
    uint8_t unknown000[0x10];
};

struct Storage
{
    uint8_t unknown000[0x2008];
    Entry entries[1];
};

struct Heap
{
    uint8_t unknown000[8];
    uint8_t unknown008;
};

extern "C" void* BSFixedString_operator_assign(void* destination, void* source, Heap* heap);

void* BSResource_Streamer_AcquireEntry_BGSTerrainVisibilityData(uint8_t* begin, uint8_t* apReq, Heap* arArgs)
{
    void* target = ((Node*)apReq)->target;
    BSFixedString_operator_assign(&arArgs->unknown008, &((Storage*)begin)->entries[(uint32_t)((apReq - begin - 0x400) >> 6)], arArgs);
    ((Node*)apReq)->target = nullptr;
    return target;
}
}   // namespace ns_BSResource_Streamer_AcquireEntry_BGSTerrainVisibilityData

// @f4 0x1407cdd40  bsresource/bsresourceentrycache.h:562
static __forceinline long Cas(volatile long* p, volatile long d, volatile long e) {
    return _InterlockedCompareExchange(p, d, e);
}

struct Lock;

extern "C" {
    __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);
    void __fastcall BSResource_REntryCache_AcquireIfExistImpl_BGSTerrainVisibilityData(Lock* self, void* arg);
}

struct Lock {
    VolInt lock;

    __forceinline void LockRead() {
        uint32_t spins = 0;
        int32_t cur = lock.v & 0x7FFFFFFF;
        long prev = Cas(&lock.v, cur + 1, cur);
        while (prev != cur) {
            if (prev < 0) {
                if (spins < 10000) {
                    ++spins;
                    Sleep(0);
                } else {
                    Sleep(1);
                }
                cur = lock.v & 0x7FFFFFFF;
            } else {
                cur = prev & 0x7FFFFFFF;
            }
            prev = Cas(&lock.v, cur + 1, cur);
        }
    }

    // Acquires shared read spin lock, invokes helper, and releases lock.
    // src: PC_PDB_2019 0x1407cdd40
    void WithReadLock(void* arg);
};

void Lock::WithReadLock(void* arg) {
    LockRead();
    BSResource_REntryCache_AcquireIfExistImpl_BGSTerrainVisibilityData(this, arg);
    _InterlockedDecrement(&lock.v);
}

// @f4 0x1407cddf0  bsresource/bsresourceentrycache.h:296
namespace ns_BSResource_REntryCache_AcquireIfExistImpl_BGSTerrainVisibilityData {
struct ID
{
    uint32_t uiFile;    // 00
    uint32_t uiExt;    // 04
    uint32_t uiDir; // 08

    uint64_t Wide() const { return ((uint64_t)uiExt << 32) | uiFile; }
    bool operator==(const ID& a_rhs) const { return (Wide() == a_rhs.Wide()) & (uiDir == a_rhs.uiDir); }
};

struct Entry
{
    ID key;                // 00
    volatile long refCount; // 0C
};

extern Entry BSResource_REntryCache_deadbeef_BGSTerrainVisibilityData;

Entry** BSResource_REntryCache_Search_BGSTerrainVisibilityData(void* a_map, const ID* a_key, Entry* a_sentinel);

Entry* BSResource_REntryCache_AcquireIfExistImpl_BGSTerrainVisibilityData(void* a_map, const ID* arID)
{
    Entry* result = 0;
    Entry** slot = BSResource_REntryCache_Search_BGSTerrainVisibilityData(a_map, arID, &BSResource_REntryCache_deadbeef_BGSTerrainVisibilityData);
    if (slot) {
        Entry* entry = *slot;
        if (entry && entry != &BSResource_REntryCache_deadbeef_BGSTerrainVisibilityData && entry->key == *arID) {
            _InterlockedIncrement(&entry->refCount);
            _mm_mfence();
            result = entry;
        }
    }
    return result;
}
}   // namespace ns_BSResource_REntryCache_AcquireIfExistImpl_BGSTerrainVisibilityData

// @f4 0x1407cde70  bsresource/bsresourceentrycache.h:92
namespace ns_BSResource_REntryCache_AcquireReadCtrl_BGSTerrainVisibilityData {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);

struct BSSafeSleep
{
	unsigned int uiCount;

	void Wait()
	{
		if (uiCount < 10000)
		{
			++uiCount;
			Sleep(0);
		}
		else
			Sleep(1);
	}
};

void BSResource_REntryCache_AcquireReadCtrl_BGSTerrainVisibilityData(Ctrl* apCtrl, BSSafeSleep& arSleeper)
{
	long iExpected = apCtrl->iValue & 0x7fffffff;
	long iOld;
	while ((iOld = apCtrl->CompareExchange(iExpected, iExpected + 1)) != iExpected)
	{
		if (iOld < 0)
		{
			arSleeper.Wait();
			iExpected = apCtrl->iValue;
		}
		else
			iExpected = iOld;
		iExpected &= 0x7fffffff;
	}
}
}   // namespace ns_BSResource_REntryCache_AcquireReadCtrl_BGSTerrainVisibilityData

// @f4 0x1407cdf00  bsresource/bsresourceentrycache.h:167
namespace ns_BSResource_REntryCache_AcquireWriteCtrl_BGSTerrainVisibilityData {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);

struct BSSafeSleep
{
	unsigned int uiCount;

	void Wait()
	{
		if (uiCount < 10000)
		{
			++uiCount;
			Sleep(0);
		}
		else
			Sleep(1);
	}
};

void BSResource_REntryCache_AcquireWriteCtrl_BGSTerrainVisibilityData(Ctrl* apCtrl, BSSafeSleep& arSleeper)
{
	while (apCtrl->CompareExchange(0, 0x80000000) != 0)
		arSleeper.Wait();
	_mm_mfence();
}
}   // namespace ns_BSResource_REntryCache_AcquireWriteCtrl_BGSTerrainVisibilityData

// @f4 0x1407cdf80  bscore/BSTObjectArena.h:176
namespace ns_BSTObjectArena_Add_BGSTerrainVisibilityData {
struct TargetObject
{
    uint8_t unknown000[0x38];
    uint32_t unknown038;
};

struct SourceObject
{
    void* unknown000;
};

struct DestinationObject
{
    void* unknown000;
};

DestinationObject* BSTObjectArena_Reserve_BGSTerrainVisibilityData(TargetObject* object, SourceObject* source);

uint32_t BSTObjectArena_Add_BGSTerrainVisibilityData(TargetObject* object, SourceObject* arElem)
{
    DestinationObject* result = BSTObjectArena_Reserve_BGSTerrainVisibilityData(object, arElem);
    if (result != NULL)
        result->unknown000 = arElem->unknown000;
    return object->unknown038 - 1;
}
}   // namespace ns_BSTObjectArena_Add_BGSTerrainVisibilityData

// @f4 0x1407cdfb0  bscore/bstlocklessqueue.h:218
namespace ns_BSTLocklessQueue_PtrMultiProdCons_Add_BGSTerrainVisibilityData {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long milliseconds);

// Lock-free ring of 128 pointers with separate reserve and publish cursors.
struct LockFreePointerRing {
    void* slots[128];
    char pad400[0x80];
    volatile long readIndex;
    char pad884[0x7c];
    volatile long publishIndex;
    char pad904[0x7c];
    volatile long reserveIndex;
};

// src: reasoned name (reserves a slot, stores the item, then advances the publish cursor over filled slots)
void PushPointer(LockFreePointerRing* ring, void* apElement)
{
    long reserved = ring->reserveIndex;
    for (;;) {
        if (((ring->readIndex ^ (reserved + 1)) & 0x7f) == 0) {
            Sleep(0);
            reserved = ring->reserveIndex;
            continue;
        }
        if (_InterlockedCompareExchange(&ring->reserveIndex, reserved + 1, reserved) == reserved) {
            break;
        }
        reserved = ring->reserveIndex;
    }
    ring->slots[reserved & 0x7f] = apElement;
    long published = ring->publishIndex;
    while (ring->slots[published & 0x7f]) {
        if (ring->publishIndex == ring->reserveIndex) {
            break;
        }
        if (_InterlockedCompareExchange(&ring->publishIndex, published + 1, published) != published) {
            break;
        }
        published = ring->publishIndex;
    }
}
}   // namespace ns_BSTLocklessQueue_PtrMultiProdCons_Add_BGSTerrainVisibilityData

// @f4 0x1407ce0c0  bscore/BSTObjectArena.h:554
inline Cursor EmptyCursor(Container* container)
{
    char* begin = container->field_28;
    if (container->field_18 != 0) {
        char* limit = container->field_18 + 0x400;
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
Cursor* BSTObjectArena_Begin_BGSTerrainVisibilityData(Container* container, Cursor* result)
{
    *result = container->field_30 == container->field_28 ? EmptyCursor(container) : FilledCursor(container);
    return result;
}

// @f4 0x1407ce130  bsresource/BSResourceEntryDB.h:615
namespace ns_BSResource_EntryDBBase_CallFactoryCreate_BGSTerrainVisibilityDataDB {
// The target reference passed by value.  src: reasoned name
struct TargetRef
{
    void* m_pTarget;
};

// Applies the operation to the target.  src: reasoned name
extern "C" void BGSTerrainVisibilityDataDB_DBTraits_Create(void* a1, void* a2, void* a3, void* a4);

// Forwards the operation to the target sub-object.
// src: reasoned name
void BSResource_EntryDBBase_CallFactoryCreate_BGSTerrainVisibilityDataDB(void* self, void* arspCurr, void* apNameText, void* arUserArgs, TargetRef apEntry)
{
    BGSTerrainVisibilityDataDB_DBTraits_Create(arspCurr, apNameText, arUserArgs, (char*)apEntry.m_pTarget + 0x20);
}
}   // namespace ns_BSResource_EntryDBBase_CallFactoryCreate_BGSTerrainVisibilityDataDB

// @f4 0x1407ce170  bsresource/BSResourceEntryDB.h:1227
namespace ns_BSResource_EntryDBBase_CancelEntry_BGSTerrainVisibilityDataDB {
extern "C" int32_t BSResource_EntryDBBaseUtil_TryFailEntryAction(EntryNode* apEntry);
extern "C" void BSResource_EntryQueue_Push_BGSTerrainVisibilityData(void* apQueue, EntryNode* apEntry);

struct QueueSlot {
    EntryNode* pHead;
    EntryNode** ppTail;
    uint64_t uiLock;

    void Push(EntryNode* apEntry) {
        BSResource_EntryQueue_Push_BGSTerrainVisibilityData(this, apEntry);
    }
};

struct BucketQueue {
    QueueSlot Buckets[128];
    volatile uint32_t uiStep;

    __forceinline void Push(EntryNode* apEntry) {
        uint32_t s = uiStep + (128U - 1U);
        Buckets[s & (128U - 1U)].Push(apEntry);
    }
};

struct EntryDBBase {
    uint64_t aHeader[1216];
    BucketQueue CancelQueue;

    void CancelEntry(EntryNode* apEntry);
};

// src: PC_PDB_2019 0x1407ce170
void EntryDBBase::CancelEntry(EntryNode* apEntry) {
    if (BSResource_EntryDBBaseUtil_TryFailEntryAction(apEntry) == 1) {
        CancelQueue.Push(apEntry);
    }
}
}   // namespace ns_BSResource_EntryDBBase_CancelEntry_BGSTerrainVisibilityDataDB

// @f4 0x1407ce1c0  bsresource/BSResourceEntryDB.h:1688
namespace ns_BSResource_EntryDB_BGSTerrainVisibilityDataDB_DBTraits_CancelLoads {
// src: PC_PDB_2019 0x1407ce1c0
namespace BGSTerrainVisibilityDataDB
{
    struct DBTraits;
}

namespace BSResource
{
    class IEntryDB
    {
    public:
        virtual ~IEntryDB();
        virtual void CancelLoads() = 0;
    };

    template <class Traits, class Database>
    struct EntryDBTraits;

    template <class Traits>
    class __declspec(align(256)) EntryDBBase
    {
    protected:
        void EmptyLoadQueue();
    };

    template <class Traits>
    class EntryDB :
        public IEntryDB,
        public EntryDBBase<EntryDBTraits<Traits, EntryDB<Traits> > >
    {
    public:
        virtual void CancelLoads();
    };

    // src: PC_PDB_2019 0x1407ce1c0
    template <>
    void EntryDB<BGSTerrainVisibilityDataDB::DBTraits>::CancelLoads()
    {
        EmptyLoadQueue();
    }
}
}   // namespace ns_BSResource_EntryDB_BGSTerrainVisibilityDataDB_DBTraits_CancelLoads

// @f4 0x1407ce1d0  bscore/BSTObjectArena.h:367
namespace ns_BSTObjectArena_Clear_BGSTerrainVisibilityData {
// One block of the arena: 128 slots, then the link to the next block.
struct ArenaPage
{
    void* slots[128];
    ArenaPage* next;
};

struct ObjectArena
{
    void* unknown00;
    ArenaPage* head;        // 08: oldest block
    ArenaPage** tailLink;   // 10
    ArenaPage* current;     // 18: block being filled
    ArenaPage* freePages;   // 20
    void** writePos;        // 28
    void** readPos;         // 30
    uint32_t count;         // 38
};

void BSTObjectArenaScrapAlloc_Deallocate(ObjectArena* arena, ArenaPage* page);

inline void ReleaseHead(ObjectArena* arena, ArenaPage* page, ArenaPage* next, bool release)
{
    if (page == arena->current) {
        arena->writePos = 0;
        arena->readPos = 0;
        arena->tailLink = &arena->head;
        arena->current = 0;
    } else {
        arena->readPos = next->slots;
    }
    if (release) {
        BSTObjectArenaScrapAlloc_Deallocate(arena, page);
    } else {
        page->next = arena->freePages;
        arena->freePages = arena->head;
    }
    arena->head = next;
}

// Drops every queued slot; blocks are freed when release is set, else kept on the spare list.
void BSTObjectArena_Clear_BGSTerrainVisibilityData(ObjectArena* arena, bool abFreeMemory)
{
    while (arena->count) {
        ArenaPage* page = arena->head;
        ++arena->readPos;
        if (arena->readPos >= page->slots + 128) {
            ArenaPage* next = page->next;
            ReleaseHead(arena, page, next, abFreeMemory);
        }
        --arena->count;
    }
    while (arena->head) {
        ArenaPage* next = arena->head->next;
        ReleaseHead(arena, arena->head, next, abFreeMemory);
    }
    arena->current = 0;
    arena->writePos = 0;
    arena->readPos = 0;
    arena->tailLink = &arena->head;
    if (abFreeMemory) {
    while (arena->freePages) {
        ArenaPage* next = arena->freePages->next;
        BSTObjectArenaScrapAlloc_Deallocate(arena, arena->freePages);
        arena->freePages = next;
    }
    }
}
}   // namespace ns_BSTObjectArena_Clear_BGSTerrainVisibilityData

// @f4 0x1407ce320  bscore/bstlocklessqueue.h:202
namespace ns_BSTLocklessQueue_PtrMultiProdCons_Clear_BGSTerrainVisibilityData {
extern "C" __declspec(dllimport) void* __stdcall memset(void*, int, size_t);

void BSTLocklessQueue_PtrMultiProdCons_Clear_BGSTerrainVisibilityData(void* apArg1)
{
    memset(apArg1, 0, 0x400);
    *(int*)((uint8_t*)apArg1 + 0x400) = 0;
    *(int*)((uint8_t*)apArg1 + 0x500) = 0;
    *(int*)((uint8_t*)apArg1 + 0x480) = 0;
    *(int*)((uint8_t*)apArg1 + 0x580) = 0;
}
}   // namespace ns_BSTLocklessQueue_PtrMultiProdCons_Clear_BGSTerrainVisibilityData

// @f4 0x1407ce360  bsresource/bsresourceentrycache.h:756
namespace ns_BSResource_REntryCache_Clear_BGSTerrainVisibilityData {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);

struct BSSafeSleep
{
	unsigned int uiCount;

	void Wait()
	{
		if (uiCount < 10000)
		{
			++uiCount;
			Sleep(0);
		}
		else
			Sleep(1);
	}
};

struct Ctrl
{
	volatile long iValue;

	long CompareExchange(volatile long aiComparand, volatile long aiExchange)
	{
		return _InterlockedCompareExchange(&iValue, aiExchange, aiComparand);
	}

	long Exchange(volatile long aiValue)
	{
		return _InterlockedExchange(&iValue, aiValue);
	}
};

struct Cache
{
	Ctrl kCtrl;
	void** ppEntries;
	unsigned int uiCount;
	unsigned int uiA;
	unsigned int uiB;

	void AcquireWriteCtrl(BSSafeSleep& arSleep)
	{
		while (kCtrl.CompareExchange(0, 0x80000000) != 0)
			arSleep.Wait();
		_mm_mfence();
	}

	void ReleaseWriteCtrl()
	{
		_mm_mfence();
		kCtrl.Exchange(0);
	}
};

void BSResource_REntryCache_Clear_BGSTerrainVisibilityData(Cache* apThis)
{
	BSSafeSleep kSleep;
	kSleep.uiCount = 0;
	apThis->AcquireWriteCtrl(kSleep);
	for (unsigned int i = 0; i < apThis->uiCount; ++i)
		apThis->ppEntries[i] = 0;
	apThis->uiA = 0;
	apThis->uiB = 0;
	apThis->ReleaseWriteCtrl();
}
}   // namespace ns_BSResource_REntryCache_Clear_BGSTerrainVisibilityData

// @f4 0x1407ce420  bscore/BSTObjectArena.h:346
namespace ns_BSTObjectArena_ClearFront_BGSTerrainVisibilityData {
// BSTObjectArena_ClearFront_BGSTerrainVisibilityData: drops the oldest slot of a pool that keeps its slots in linked blocks of 128. When the first block is
// used up it is unlinked and either given back to the allocator or kept on the free list; the pool starts over
// when that block was also the last. The pool is a private stand-in.

struct SlotPool
{
    void BSTObjectArena_ClearFront_BGSTerrainVisibilityData(bool releaseBlock);

    uint8_t unknown000[8];
    SlotBlock* head;
    SlotBlock** tail;
    SlotBlock* current;
    SlotBlock* freeBlocks;
    void** writeCursor;
    void** readCursor;
    uint32_t count;
};

void BSTObjectArenaScrapAlloc_Deallocate(SlotPool* pool, SlotBlock* block);

void SlotPool::BSTObjectArena_ClearFront_BGSTerrainVisibilityData(bool abFreeMemory)
{
    ++readCursor;
    if (readCursor >= head->slots + 128)
    {
        SlotBlock* next = head->next;
        if (head == current)
        {
            tail = &head;
            writeCursor = 0;
            readCursor = 0;
            current = 0;
        }
        else
        {
            readCursor = next->slots;
        }
        if (abFreeMemory)
        {
            BSTObjectArenaScrapAlloc_Deallocate(this, head);
        }
        else
        {
            head->next = freeBlocks;
            freeBlocks = head;
        }
        head = next;
    }
    --count;
}
}   // namespace ns_BSTObjectArena_ClearFront_BGSTerrainVisibilityData

// @f4 0x1407ce640  bsresource/bsresourceentrycache.h:770
namespace ns_BSResource_REntryCache_Create_BGSTerrainVisibilityData {
struct HeapObject {
    uint8_t field_00[0x18];
    void* field_18;
    void* field_20;
    uint32_t field_28;
};

extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(char* heap, int* state);
void* MemoryManager_Allocate(char* heap, size_t size, uint32_t alignment, bool flag);
void BSResource_EntryBase_ctor_BSResourceEntryDB(HeapObject* object, void* argument);

// Allocates a heap object, initialises its base and clears its trailing fields.
HeapObject* BSResource_REntryCache_Create_BGSTerrainVisibilityData(void* owner, void* arID)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    HeapObject* object = static_cast<HeapObject*>(MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, sizeof(HeapObject), 0, false));
    if (object) {
        BSResource_EntryBase_ctor_BSResourceEntryDB(object, arID);
        object->field_18 = 0;
        object->field_20 = 0;
        object->field_28 = 0;
        return object;
    }
    return 0;
}
}   // namespace ns_BSResource_REntryCache_Create_BGSTerrainVisibilityData

// @f4 0x1407ce6c0  bsresource/BSResourceEntryDB.h:1624
extern "C" void* BSResource_ID_ctor_char_BSResourceID(void* p0);
extern "C" void* BSResource_EntryDBBase_Demand_BGSTerrainVisibilityDataDB_ID_BGSTerrainVisibilityData(void* a0, void* a1, void* a2, void* a3, unsigned char a4, void* a5);

// src: reasoned name
// Forwards to the sub-object at offset 0x100, after a helper call
// resolves an extra operand; byte and stack arguments pass through.
void* forward_to_member(void* a0, void* a1, void* a2, unsigned char a3, void* a4)
{
    void* resolved[2];
    return BSResource_EntryDBBase_Demand_BGSTerrainVisibilityDataDB_ID_BGSTerrainVisibilityData(static_cast<char*>(a0) + 0x100, a1,
                 BSResource_ID_ctor_char_BSResourceID(&resolved[0]), a2, a3, a4);
}

// @f4 0x1407ce730  bsresource/BSResourceEntryDB.h:914
namespace ns_BSResource_EntryDBBase_Demand_BGSTerrainVisibilityDataDB_ID_BGSTerrainVisibilityData {
struct BSResource_EntryDBBase_Demand_BGSTerrainVisibilityDataDB_ID_BGSTerrainVisibilityData_Owner
{
    char  pad00[0x80];
    void* table;
};

void* BSResource_REntryCache_Acquire_BGSTerrainVisibilityData_BGSTerrainVisibilityDataDB(void* table, void* key, void* create);
void* BSResource_REntryCache_AcquireIfExist_BGSTerrainVisibilityData(void* table, void* key);
void* BSResource_REntryCache_Acquire_lambda_c93c53fb(void* table, void* key, void* args);
void  BSResource_REntryCache_NoOpFunctor_BGSTerrainVisibilityData();
void  BSResource_SDirectory2_GetReader(void** name);
bool  BSResource_SDirectory2_Exists(void* name, void* key);
void  BSResource_SDirectory2_HandlePolicy_ReleaseReader(void* name);
void  BSResource_RHandleType_operator_assign_BGSTerrainVisibilityData(void** slot, void* value);
int   BSResource_EntryDBBase_DemandEntry_BGSTerrainVisibilityDataDB(BSResource_EntryDBBase_Demand_BGSTerrainVisibilityDataDB_ID_BGSTerrainVisibilityData_Owner* owner, void* context, void* entry, void** slot, void* extra, bool create);

// Finds (or creates) the entry for key, clears the slot if it already holds it,
// then hands the entry on to the next step.
int BSResource_EntryDBBase_Demand_BGSTerrainVisibilityDataDB_ID_BGSTerrainVisibilityData(BSResource_EntryDBBase_Demand_BGSTerrainVisibilityDataDB_ID_BGSTerrainVisibilityData_Owner* owner, void* apNameText, void* arNameID, void** arResult, bool abCreateIfNotExist, void* arUserArgs)
{
    void* entry;
    if (abCreateIfNotExist)
    {
        entry = BSResource_REntryCache_Acquire_BGSTerrainVisibilityData_BGSTerrainVisibilityDataDB(&owner->table, arNameID, (void*)&BSResource_REntryCache_NoOpFunctor_BGSTerrainVisibilityData);
    }
    else
    {
        entry = BSResource_REntryCache_AcquireIfExist_BGSTerrainVisibilityData(&owner->table, arNameID);
        if (entry)
            goto found;
        void* name;
        BSResource_SDirectory2_GetReader(&name);
        if (BSResource_SDirectory2_Exists(name, arNameID))
        {
            void* args = &name;
            entry = BSResource_REntryCache_Acquire_lambda_c93c53fb(&owner->table, arNameID, &args);
        }
        BSResource_SDirectory2_HandlePolicy_ReleaseReader(name);
    }
    if (!entry)
        return BSResource::EC_NOT_EXIST;
found:
    if (*arResult == entry)
        BSResource_RHandleType_operator_assign_BGSTerrainVisibilityData(arResult, 0);
    return BSResource_EntryDBBase_DemandEntry_BGSTerrainVisibilityDataDB(owner, apNameText, entry, arResult, arUserArgs, abCreateIfNotExist);
}
}   // namespace ns_BSResource_EntryDBBase_Demand_BGSTerrainVisibilityDataDB_ID_BGSTerrainVisibilityData

// @f4 0x1407ce840  bsresource/BSResourceEntryDB.h:1099
namespace ns_BSResource_EntryDBBase_Demand_BGSTerrainVisibilityDataDB_char_BGSTerrainVisibilityData {
struct TempBuffer {
    uint8_t data[0x10];
};

void* BSResource_ID_ctor_char_BSResourceID(TempBuffer* buffer);
void BSResource_EntryDBBase_Demand_BGSTerrainVisibilityDataDB_ID_BGSTerrainVisibilityData(void* target, void* a, void* b, void* c, bool flag, void* extra);

void BSResource_EntryDBBase_Demand_BGSTerrainVisibilityDataDB_char_BGSTerrainVisibilityData(void* target, void* apNameNext, void* arResult, bool abCreateIfNotExist, void* arUserArgs)
{
    TempBuffer buffer;
    BSResource_EntryDBBase_Demand_BGSTerrainVisibilityDataDB_ID_BGSTerrainVisibilityData(target, apNameNext, BSResource_ID_ctor_char_BSResourceID(&buffer), arResult, abCreateIfNotExist, arUserArgs);
}
}   // namespace ns_BSResource_EntryDBBase_Demand_BGSTerrainVisibilityDataDB_char_BGSTerrainVisibilityData

// @f4 0x1407ce8a0  bsresource/BSResourceEntryDB.h:723
namespace ns_BSResource_EntryDBBase_DemandEntry_BGSTerrainVisibilityDataDB {
// Reference-counted object (count word at +0xc, release through slot 0).
struct Stream {
    virtual ~Stream();
    virtual void DoOpen();
    virtual void DoClose();
    virtual void DoGetKey();
    virtual void DoGetInfo();
    virtual void DoClone();
    virtual void DoRead();
    virtual void DoReadAt();
    virtual void DoWrite();
    virtual void DoSeek();
    virtual void DoSetEndOfStream();
    virtual void DoPrefetchAt();
    virtual void DoStartTaggedPrioritizedRead();
    virtual void DoWaitTags();
    virtual void DoPrefetchAll();
    virtual bool Matches(BSFixedString* name);

    uint32_t uiTotalSize;
    uint32_t uiFlags;
};

struct Context {
    uint64_t field_00;
    uint64_t field_08;
    uint64_t field_10;
    uint64_t field_18;
    uint64_t field_20;
    uint64_t field_28;
    uint64_t field_30;
    uint64_t field_38;
};

int BSResource_EntryDBBaseUtil_DemandEntryAction(void* first, const char* name, Context* second, Stream** found, int* state, uint8_t flag);
int BSResource_RHandleType_operator_assign_BGSTerrainVisibilityData(void* owner, Context* second);
void BSFixedString_ctor(BSFixedString* text);
void BSFixedString_dtor(BSFixedString* text);
const char* BSFixedString_QString(BSFixedString* text);
void BGSTerrainVisibilityDataDB_DBTraits_Create(Stream** slot, const char* name, void* extra, void* target);
void BSResource_EntryDBBaseUtil_PostDemandEntryAction(Context* object);

int BSResource_EntryDBBase_DemandEntry_BGSTerrainVisibilityDataDB(void* first, const char* apNameText, Context* apEntry, void* arResult, void* arUserArgs, uint8_t abSearchIfNoStream)
{
    Stream* pcurr = nullptr;
    int eaction = 0;
    int result = BSResource_EntryDBBaseUtil_DemandEntryAction(first, apNameText, apEntry, &pcurr, &eaction, abSearchIfNoStream);
    BSResource_RHandleType_operator_assign_BGSTerrainVisibilityData(arResult, apEntry);
    if (eaction == 1) {
        BSFixedString streamName;
        BSFixedString_ctor(&streamName);
        if (apNameText == nullptr || *apNameText == 0) {
            if (pcurr->Matches(&streamName)) {
                apNameText = BSFixedString_QString(&streamName);
            }
        }
        BGSTerrainVisibilityDataDB_DBTraits_Create(&pcurr, apNameText, arUserArgs, &apEntry->field_20);
        BSResource_EntryDBBaseUtil_PostDemandEntryAction(apEntry);
        BSFixedString_dtor(&streamName);
    }
    Stream* owned = pcurr;
    if (owned) {
        uint32_t current = owned->uiFlags;
        uint32_t seen;
        uint32_t desired;
        do {
            seen = current;
            desired = seen - 0x1000;
            current = static_cast<uint32_t>(_InterlockedCompareExchange(reinterpret_cast<long*>(&owned->uiFlags), desired, seen));
        } while (current != seen);
        if ((desired & 0xfffff000) == 0) {
            delete owned;
        }
    }
    return result;
}
}   // namespace ns_BSResource_EntryDBBase_DemandEntry_BGSTerrainVisibilityDataDB

// @f4 0x1407ce9c0  bsresource/BSResourceEntryDB.h:1371
extern "C" void BSResource_EntryDBBase_PopIfSameOrBetter_BGSTerrainVisibilityDataDB(char*, int, unsigned char);
void BSResource_EntryDB_DoLoadIfSameOrBetter_BGSTerrainVisibilityDataDB(char* self, int a) { BSResource_EntryDBBase_PopIfSameOrBetter_BGSTerrainVisibilityDataDB(self + 0x100, a, 1); }

// @f4 0x1407ce9d0  bsresource/BSResourceEntryDB.h:1369
namespace ns_BSResource_EntryDB_DoMergeLoadsFromTo_BGSTerrainVisibilityDataDB {
struct Object;

struct Object
{
    uint8_t pad0[0x200];
    unsigned char m200; // +0x200
};

void BSResource_Streamer_Reschedule_BGSTerrainVisibilityData(void*);

void BSResource_EntryDB_DoMergeLoadsFromTo_BGSTerrainVisibilityDataDB(Object* apArg1)
{
    BSResource_Streamer_Reschedule_BGSTerrainVisibilityData(&apArg1->m200);
}
}   // namespace ns_BSResource_EntryDB_DoMergeLoadsFromTo_BGSTerrainVisibilityDataDB

// @f4 0x1407ceae0  bsresource/BSResourceEntryDB.h:966
void BSResource_EntryBucketQueue_Process_lambda_6c1d3102(void* owner, void* value);

void BSResource_EntryDBBase_FlushReleaseQueue_BGSTerrainVisibilityDataDB(void* owner)
{
    void* saved = owner;
    BSResource_EntryBucketQueue_Process_lambda_6c1d3102((char*)owner + 0x2600, &saved);
}

// @f4 0x1407ceb00  bsresource/BSResourceEntryDB.h:1700
namespace ns_BSResource_EntryDB_BGSTerrainVisibilityDataDB_DBTraits_FlushReleases_bool {
extern "C" void BSResource_EntryBucketQueue_Process_lambda_6c1d3102(void* target, void** pptr);

struct Inner {
    uint8_t arr[0x2600];
    uint64_t target;
};

struct Obj {
    uint8_t pad00[0x100];
    Inner inner;
};

// Flushes either all staged chunks or a single chunk from the inner buffer to the target sink.
// src: reasoned name
void FlushRange(Obj* self, bool abFullQueue) {
    if (abFullQueue) {
        Inner* p = &self->inner;
        void* ptr = p->arr;
        for (int i = 0; i < 0x80; ++i) {
            BSResource_EntryBucketQueue_Process_lambda_6c1d3102(&p->target, &ptr);
        }
    } else {
        Inner* p = &self->inner;
        void* ptr = p->arr;
        BSResource_EntryBucketQueue_Process_lambda_6c1d3102(&p->target, &ptr);
    }
}
}   // namespace ns_BSResource_EntryDB_BGSTerrainVisibilityDataDB_DBTraits_FlushReleases_bool

// @f4 0x1407ceb80  bsresource/BSResourceEntryDB.h:1691
namespace ns_BSResource_EntryDB_BGSTerrainVisibilityDataDB_DBTraits_FlushReleases {
void BSResource_EntryBucketQueue_Process_lambda_6c1d3102(void* arg0, void* arg1);

void BSResource_EntryDB_BGSTerrainVisibilityDataDB_DBTraits_FlushReleases(void* base)
{
    char* p = (char*)base + 0x100;
    void* local = p;
    BSResource_EntryBucketQueue_Process_lambda_6c1d3102(p + 0x2600, &local);
}
}   // namespace ns_BSResource_EntryDB_BGSTerrainVisibilityDataDB_DBTraits_FlushReleases

// @f4 0x1407cebc0  bsresource/BSResourceEntryDB.h:795
namespace ns_BSResource_EntryDBBase_GetEntry_BGSTerrainVisibilityDataDB {
struct Handle {
    void* value;
};

struct Owner {
    char pad_a[0x80];
    char table;
};

extern void* BSResource_REntryCache_Acquire_BGSTerrainVisibilityData_BGSTerrainVisibilityDataDB(char* table, void* key, void (*callback)());
extern void BSResource_REntryCache_NoOpFunctor_BGSTerrainVisibilityData();
extern void* BSResource_REntryCache_AcquireIfExist_BGSTerrainVisibilityData(char* table, void* key);
extern void BSResource_SDirectory2_GetReader(Handle* handle);
extern bool BSResource_SDirectory2_Exists(void* value, void* key);
extern void* BSResource_REntryCache_Acquire_lambda_c93c53fb(char* table, void* key, Handle** handle);
extern void BSResource_SDirectory2_HandlePolicy_ReleaseReader(void* value);

// Finds or creates an entry and stores it through the output pointer.
bool BSResource_EntryDBBase_GetEntry_BGSTerrainVisibilityDataDB(Owner* owner, void* arNameID, void** output, bool abCreateIfNotExist)
{
    void* entry;
    if (abCreateIfNotExist) {
        entry = BSResource_REntryCache_Acquire_BGSTerrainVisibilityData_BGSTerrainVisibilityDataDB(&owner->table, arNameID, BSResource_REntryCache_NoOpFunctor_BGSTerrainVisibilityData);
    } else {
        entry = BSResource_REntryCache_AcquireIfExist_BGSTerrainVisibilityData(&owner->table, arNameID);
        if (!entry) {
            Handle handle;
            BSResource_SDirectory2_GetReader(&handle);
            if (BSResource_SDirectory2_Exists(handle.value, arNameID)) {
                Handle* createStream = &handle;
                entry = BSResource_REntryCache_Acquire_lambda_c93c53fb(&owner->table, arNameID, &createStream);
            }
            BSResource_SDirectory2_HandlePolicy_ReleaseReader(handle.value);
        }
    }
    *output = entry;
    return entry != 0;
}
}   // namespace ns_BSResource_EntryDBBase_GetEntry_BGSTerrainVisibilityDataDB

// @f4 0x1407cec80  bscore/bstsingleton.h:184
struct Singleton;
struct SingletonSource;
extern Singleton* BSTSingletonSDMBase_pinstanceS_BGSTerrainVisibilityDataDB;
extern SingletonSource BSTSingletonSDMOpStaticBuffer_cBuffer_BGSTerrainVisibilityDataDB;
Singleton* BSResource_EntryDB_BGSTerrainVisibilityDataDB_DBTraits_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDM_InitSDM_BGSTerrainVisibilityDataDB()
{
    if (!BSTSingletonSDMBase_pinstanceS_BGSTerrainVisibilityDataDB)
        BSTSingletonSDMBase_pinstanceS_BGSTerrainVisibilityDataDB = BSResource_EntryDB_BGSTerrainVisibilityDataDB_DBTraits_ctor(&BSTSingletonSDMOpStaticBuffer_cBuffer_BGSTerrainVisibilityDataDB);
}

// @f4 0x1407cecb0  bscore/bstsingleton.h:101
namespace ns_BSTSingletonSDMBase_InitSDM_BGSTerrainVisibilityDataDB {
struct Singleton;
struct SingletonSource;
extern Singleton* BSTSingletonSDMBase_pinstanceS_BGSTerrainVisibilityDataDB;
extern SingletonSource BSTSingletonSDMOpStaticBuffer_cBuffer_BGSTerrainVisibilityDataDB;
Singleton* BSResource_EntryDB_BGSTerrainVisibilityDataDB_DBTraits_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDMBase_InitSDM_BGSTerrainVisibilityDataDB()
{
    if (!BSTSingletonSDMBase_pinstanceS_BGSTerrainVisibilityDataDB)
        BSTSingletonSDMBase_pinstanceS_BGSTerrainVisibilityDataDB = BSResource_EntryDB_BGSTerrainVisibilityDataDB_DBTraits_ctor(&BSTSingletonSDMOpStaticBuffer_cBuffer_BGSTerrainVisibilityDataDB);
}
}   // namespace ns_BSTSingletonSDMBase_InitSDM_BGSTerrainVisibilityDataDB

// @f4 0x1407cece0  bscore/bstintrusiverbtree.h:94
namespace ns_BSTIntrusiveRBTree_Insert_BGSTerrainVisibilityData {
class BGSTerrainVisibilityData;
namespace BGSTerrainVisibilityDataDB { struct DBTraits {}; }

namespace BSResource {
template <class T, class U> class Entry {};
template <class T> class EntryDB {};
template <class T, class U> struct EntryDBTraits { struct CArgs {}; };
template <class T, class U> class RHandleType {};

template <class HandleT, uint32_t N>
struct StreamerTraits {
    struct StreamRequest {
        uint64_t KeyHigh;
        uint64_t KeyLow;
        StreamRequest* pLeft;
        StreamRequest* pRight;
        StreamRequest** ppRoot;
        uint64_t ParentAndBlack;
        StreamRequest** ppTableSlot;
        void* pEntry;
    };

    struct StreamRequestKey {
        const StreamRequest* pReq;

        explicit StreamRequestKey(const StreamRequest* req) : pReq(req) {}

        bool operator<(const StreamRequestKey& o) const {
            return ((pReq->KeyHigh == o.pReq->KeyHigh) & (pReq->KeyLow < o.pReq->KeyLow)) | (pReq->KeyHigh < o.pReq->KeyHigh);
        }

        bool operator>(const StreamRequestKey& o) const {
            return ((pReq->KeyHigh == o.pReq->KeyHigh) & (pReq->KeyLow > o.pReq->KeyLow)) | (pReq->KeyHigh > o.pReq->KeyHigh);
        }
    };

    struct RBTNodeAccess {
        static StreamRequest* GetLeftChild(const StreamRequest* n) { return n->pLeft; }
        static StreamRequest* GetRightChild(const StreamRequest* n) { return n->pRight; }
        static void SetLeftChild(StreamRequest* n, StreamRequest* c) { n->pLeft = c; }
        static void SetRightChild(StreamRequest* n, StreamRequest* c) { n->pRight = c; }
        static StreamRequest* GetParent(const StreamRequest* n) {
            return reinterpret_cast<StreamRequest*>(n->ParentAndBlack & ~static_cast<uintptr_t>(1));
        }
        static bool IsRed(const StreamRequest* n) {
            return (~n->ParentAndBlack & 1) != 0;
        }
        static StreamRequestKey GetKey(const StreamRequest* n);
    };
};
}  // namespace BSResource

typedef BSResource::StreamerTraits<
    BSResource::RHandleType<
        BSResource::Entry<
            BGSTerrainVisibilityData*,
            BSResource::EntryDBTraits<BGSTerrainVisibilityDataDB::DBTraits, BSResource::EntryDB<BGSTerrainVisibilityDataDB::DBTraits> >::CArgs>,
        BSResource::EntryDB<BGSTerrainVisibilityDataDB::DBTraits> >,
    64> TraitsTarget;

extern "C" const TraitsTarget::StreamRequest BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData;

template <>
inline TraitsTarget::StreamRequestKey TraitsTarget::RBTNodeAccess::GetKey(const TraitsTarget::StreamRequest* n) {
    return n ? StreamRequestKey(n) : StreamRequestKey(&BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData);
}

template <class Node, class Key, class Access>
class BSTIntrusiveRBTree : public Access {
    struct LeftRight {};
    struct RightLeft {};

    template <class Dir>
    static bool ResolveInsertUpwards(Node*& arpTreeRoot, Node*& apCurrent, Node*& apParent, Node* apGrandParent);

public:
    static void Insert(Node*& arpTreeRoot, Node* apInsertNode, Node*& arpCurrent);
};


// src: PC_PDB_2019 0x1407cece0
template <>
void BSTIntrusiveRBTree<
    TraitsTarget::StreamRequest,
    TraitsTarget::StreamRequestKey,
    TraitsTarget::RBTNodeAccess>::Insert(
    TraitsTarget::StreamRequest*& arpTreeRoot,
    TraitsTarget::StreamRequest* apInsertNode,
    TraitsTarget::StreamRequest*& arpCurrent) {
    if (!arpTreeRoot) {
        apInsertNode->ParentAndBlack = 1;
        apInsertNode->ppRoot = &arpTreeRoot;
        apInsertNode->pLeft = 0;
        apInsertNode->pRight = 0;
        arpTreeRoot = apInsertNode;
        arpCurrent = apInsertNode;
        return;
    }

    TraitsTarget::StreamRequest* pparent;
    TraitsTarget::StreamRequest* pcurrent = arpTreeRoot;
    const TraitsTarget::StreamRequestKey& insertKey = TraitsTarget::RBTNodeAccess::GetKey(apInsertNode);
    bool found = false;
    do {
        pparent = pcurrent;
        const TraitsTarget::StreamRequestKey& curKey = TraitsTarget::RBTNodeAccess::GetKey(pcurrent);
        if (insertKey < curKey) {
            pcurrent = pcurrent->pLeft;
        } else if (insertKey > curKey) {
            pcurrent = pcurrent->pRight;
        } else {
            arpCurrent = pcurrent;
            found = true;
        }
    } while (pcurrent && !found);

    if (!found) {
        TraitsTarget::StreamRequest* cur = apInsertNode;
        TraitsTarget::StreamRequest* par = pparent;
        apInsertNode->pLeft = 0;
        apInsertNode->pRight = 0;
        apInsertNode->ParentAndBlack = reinterpret_cast<uintptr_t>(par) & ~static_cast<uintptr_t>(1);
        cur->ppRoot = &arpTreeRoot;
        if (insertKey < TraitsTarget::RBTNodeAccess::GetKey(par)) {
            par->pLeft = apInsertNode;
        } else {
            par->pRight = apInsertNode;
        }
        if (TraitsTarget::RBTNodeAccess::IsRed(par)) {
            for (;;) {
                TraitsTarget::StreamRequest* grandParent = TraitsTarget::RBTNodeAccess::GetParent(par);
                bool done = (par == grandParent->pLeft)
                    ? ResolveInsertUpwards<LeftRight>(arpTreeRoot, cur, pparent, grandParent)
                    : ResolveInsertUpwards<RightLeft>(arpTreeRoot, cur, pparent, grandParent);
                if (done) {
                    break;
                }
                par = pparent;
            }
        }
        arpCurrent = apInsertNode;
    }
}
}   // namespace ns_BSTIntrusiveRBTree_Insert_BGSTerrainVisibilityData

// @f4 0x1407ceef0  bscore/bstsingleton.h:197
namespace ns_BSTSingletonSDM_KillSDM_BGSTerrainVisibilityDataDB {
// BSResource::EntryDB<BGSTerrainVisibilityDataDB::DBTraits>: the singleton object (destroyed through its virtual destructor).
class BSResource_EntryDBBGSTerrainVisibilityDataDB_DBTraits {
public:
    virtual ~BSResource_EntryDBBGSTerrainVisibilityDataDB_DBTraits();
};

extern BSResource_EntryDBBGSTerrainVisibilityDataDB_DBTraits* BSTSingletonSDMBase_pinstanceS_BGSTerrainVisibilityDataDB_global;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSResource::EntryDB<BGSTerrainVisibilityDataDB::DBTraits>,BSTSingletonSDMOpStaticBuffer>
struct BSResource_EntryDBBGSTerrainVisibilityDataDB_DBTraitsSingleton {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSResource_EntryDBBGSTerrainVisibilityDataDB_DBTraitsSingleton::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_BGSTerrainVisibilityDataDB_global) {
        BSTSingletonSDMBase_pinstanceS_BGSTerrainVisibilityDataDB_global->~BSResource_EntryDBBGSTerrainVisibilityDataDB_DBTraits();
        BSTSingletonSDMBase_pinstanceS_BGSTerrainVisibilityDataDB_global = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDM_KillSDM_BGSTerrainVisibilityDataDB

// @f4 0x1407cef20  bscore/bstsingleton.h:128
namespace ns_BSTSingletonSDMBase_KillSDM_BGSTerrainVisibilityDataDB {
// BSResource::EntryDB<BGSTerrainVisibilityDataDB::DBTraits>: the singleton object (destroyed through its virtual destructor).
class BSResource_EntryDBBGSTerrainVisibilityDataDB_DBTraits {
public:
    virtual ~BSResource_EntryDBBGSTerrainVisibilityDataDB_DBTraits();
};

extern BSResource_EntryDBBGSTerrainVisibilityDataDB_DBTraits* BSTSingletonSDMBase_pinstanceS_BGSTerrainVisibilityDataDB_global;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSResource::EntryDB<BGSTerrainVisibilityDataDB::DBTraits>,BSTSingletonSDMOpStaticBuffer<BSResource::EntryDB<BGSTerrainVisibilityDataDB::DBTraits>>>>
struct BSResource_EntryDBBGSTerrainVisibilityDataDB_DBTraitsSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSResource_EntryDBBGSTerrainVisibilityDataDB_DBTraitsSDMBase::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_BGSTerrainVisibilityDataDB_global) {
        BSTSingletonSDMBase_pinstanceS_BGSTerrainVisibilityDataDB_global->~BSResource_EntryDBBGSTerrainVisibilityDataDB_DBTraits();
        BSTSingletonSDMBase_pinstanceS_BGSTerrainVisibilityDataDB_global = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDMBase_KillSDM_BGSTerrainVisibilityDataDB

// @f4 0x1407cf0f0  bscore/bstlocklessqueue.h:289
namespace ns_BSTLocklessQueue_PtrMultiProdCons_Next_BGSTerrainVisibilityData {
// Lock-free ring of 128 pointers: reader reserve and publish cursors, writer publish cursor.  src: reasoned (layout from use; push side 0x140186f80)
struct LockFreePointerRing {
    void* slots[128];
    volatile long readReserveIndex;
    char pad804[0x7c];
    volatile long readIndex;
    char pad884[0x7c];
    volatile long publishIndex;
};

// src: reasoned name (reserves the next published slot, takes and clears its item, then advances the read cursor over cleared slots)
void* PopPointer(LockFreePointerRing* ring)
{
    long reserved = ring->readReserveIndex;
    for (;;) {
        if (reserved == ring->publishIndex)
            return 0;
        if (_InterlockedCompareExchange(&ring->readReserveIndex, reserved + 1, reserved) == reserved)
            break;
        reserved = ring->readReserveIndex;
    }
    void* item = ring->slots[reserved & 0x7f];
    ring->slots[reserved & 0x7f] = 0;
    long read = ring->readIndex;
    while (!ring->slots[ring->readIndex & 0x7f]) {
        if (ring->readIndex == ring->readReserveIndex)
            break;
        if (_InterlockedCompareExchange(&ring->readIndex, read + 1, read) != read)
            break;
        read = ring->readIndex;
    }
    return item;
}
}   // namespace ns_BSTLocklessQueue_PtrMultiProdCons_Next_BGSTerrainVisibilityData

// @f4 0x1407cf1a0  bsresource/bsresourceentrycache.h:69
// Empty stub: performs no work and returns to the caller.
void __stdcall BSResource_REntryCache_NoOpFunctor_BGSTerrainVisibilityData() {}

// @f4 0x1407cf1b0  bscore/BSTObjectArena.h:66
void* BSTObjectArena_PageEnd_BGSTerrainVisibilityData(void* rcx)
{
    return (void*)((uintptr_t)rcx + 0x400);
}

// @f4 0x1407cf1c0  bscore/BSTObjectArena.h:68
void* BSTObjectArena_PageEndT_BGSTerrainVisibilityData(void* rcx)
{
    return (void*)((uintptr_t)rcx + 0x400);
}

// @f4 0x1407cf1d0  bsresource/bsresourceentryqueue.h:71
namespace ns_BSResource_EntryQueue_Pop_BGSTerrainVisibilityData {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long milliseconds);

struct QueueNode {
    uint8_t pad[0x18];
    QueueNode* next;
};

struct LockedQueue {
    long lock;
    uint32_t pad_04;
    QueueNode* head;
    QueueNode** tail;
};

// Pops the head of a lock-protected queue into *out; returns whether one was taken.
bool BSResource_EntryQueue_Pop_BGSTerrainVisibilityData(LockedQueue* queue, QueueNode** arpEntry)
{
    unsigned int spins = 0;
    while (_InterlockedCompareExchange(&queue->lock, 1, 0) != 0) {
        if (spins < 10000) {
            ++spins;
            Sleep(0);
        } else {
            Sleep(1);
        }
    }
    _mm_mfence();
    bool popped;
    QueueNode* node = queue->head;
    if (node) {
        *arpEntry = node;
        queue->head = node->next;
        node->next = 0;
        popped = true;
        if (queue->head == 0)
            queue->tail = &queue->head;
    } else {
        popped = false;
    }
    _mm_mfence();
    _InterlockedExchange(&queue->lock, 0);
    return popped;
}
}   // namespace ns_BSResource_EntryQueue_Pop_BGSTerrainVisibilityData

// @f4 0x1407cf6f0  bsresource/bsresourcestreamer.h:273
namespace ns_BSResource_Streamer_PruneHeadProcessed_BGSTerrainVisibilityData {
// src: PC_PDB_2019 0x1407cf6f0

struct TerrainVisibilityEntry {
    uint8_t unk00[0x0c];
    uint32_t flags; // +0x0c
};

struct TerrainStreamRequest {
    uint8_t unk00[0x10];
    TerrainStreamRequest* left;      // +0x10
    TerrainStreamRequest* right;     // +0x18
    uint8_t unk20[0x08];
    uintptr_t parent;                // +0x28
    void** unk30;                    // +0x30
    TerrainVisibilityEntry* pEntry;  // +0x38
};

extern "C" void BSTIntrusiveRBTree_Remove_BGSTerrainVisibilityData(TerrainStreamRequest* pReq);

struct TerrainVisibilityStreamer {
    uint8_t unk00[0x2490];
    TerrainStreamRequest* root; // +0x2490
    void* unk2498;              // +0x2498
    uint32_t count;             // +0x24a0

    TerrainStreamRequest* PruneHeadProcessed(TerrainStreamRequest** ppOut);
};

TerrainStreamRequest* TerrainVisibilityStreamer::PruneHeadProcessed(TerrainStreamRequest** appDeadHead) {
    TerrainStreamRequest* cur = root;
    while (cur != nullptr) {
        if (cur->pEntry != nullptr) {
            uint32_t st = cur->pEntry->flags & 0x70000000u;
            if (st != 0x30000000u && st != 0x40000000u && st != 0x50000000u)
                break;
        }
        TerrainStreamRequest* c = cur;
        TerrainStreamRequest* next = nullptr;
        if (cur->right != nullptr) {
            next = cur->right;
            while (next->left != nullptr) {
                next = next->left;
            }
        } else {
            uintptr_t p = cur->parent & ~uintptr_t(1);
            while (p != 0 && next == nullptr) {
                TerrainStreamRequest* pNode = reinterpret_cast<TerrainStreamRequest*>(p);
                if (pNode->left == c) {
                    next = pNode;
                } else {
                    c = pNode;
                    p = pNode->parent & ~uintptr_t(1);
                }
            }
        }
        if (cur == root) {
            root = next;
        }
        BSTIntrusiveRBTree_Remove_BGSTerrainVisibilityData(cur);
        *cur->unk30 = unk2498;
        cur->unk30 = nullptr;
        --count;
        cur->right = *appDeadHead;
        *appDeadHead = cur;
        cur = next;
    }
    return cur;
}
}   // namespace ns_BSResource_Streamer_PruneHeadProcessed_BGSTerrainVisibilityData

// @f4 0x1407cfa10  bsresource/BSResourceEntryDB.h:549
namespace ns_BSResource_EntryDBBase_QueueToStreamer_BGSTerrainVisibilityDataDB {
// src: PC_PDB_2019 (BSFixedString, reduced)
class BSFixedString
{
public:
    BSFixedString(const char* apString) throw();
    BSFixedString(const BSFixedString& arString) throw();
    ~BSFixedString() throw();

    const char* pData;   // 00
};


namespace BSResource {

// src: PC_PDB_2019 (BSResource::ErrorCode)
enum ErrorCode
{
    RC_OK = 0,
    RC_FAILED = 1,
    RC_QUEUED = 6
};

template <class Traits>
class EntryDB;

// src: PC_PDB_2019 (BSResource::Entry<T, CArgs>, reduced to the state flags)
template <class T, class CArgsT>
class Entry
{
public:
    typedef CArgsT CArgs;

    enum
    {
        STATE_MASK = 0x70000000,
        STATE_LOADED = 0x30000000
    };

    bool IsLoaded() const { return (uiFlags & STATE_MASK) == STATE_LOADED; }

    void* pUnk00;            // 00
    unsigned int uiUnk08;    // 08
    unsigned int uiFlags;    // 0c
};

// src: PC_PDB_2019 (BSResource::EntryDBTraits<Traits, DB>)
template <class Traits, class DB>
struct EntryDBTraits
{
    // src: PC_PDB_2019 (CArgs: the user arguments and the entry name)
    struct CArgs
    {
        CArgs(const BSFixedString& arName, const typename Traits::ArgsType& arUserArgs) :
            UserArgs(arUserArgs),
            Name(arName)
        {
        }

        typename Traits::ArgsType UserArgs;   // 00
        BSFixedString Name;                   // 08
    };

    typedef Entry<typename Traits::T, CArgs> EntryType;
    typedef DB DBType;
    typedef typename Traits::ArgsType UserArgsType;
};

// src: PC_PDB_2019 (BSResource::RHandleType<Entry, DB>)
template <class E, class DB>
class RHandleType
{
public:
    typedef E EntryType;
};

// src: PC_PDB_2019 (BSResource::Streamer<Handle, N>, reduced to Request)
template <class Handle, int N>
class Streamer
{
public:
    typedef typename Handle::EntryType EntryType;

    bool Request(EntryType* apEntry, unsigned int aPriority, const typename EntryType::CArgs& arArgs) throw();
};

// src: PC_PDB_2019 (BSResource::EntryDBBaseUtil)
class EntryDBBaseUtil
{
public:
    void* pUnk00;   // 00
    void* pUnk08;   // 08
};

// src: PC_PDB_2019 (BSResource::EntryDBBase<Traits>, reduced)
template <class DBTraitsT>
struct EntryDBBase : public EntryDBBaseUtil
{
public:
    typedef typename DBTraitsT::EntryType EntryType;
    typedef typename DBTraitsT::CArgs CArgs;

    ErrorCode QueueToStreamer(const char* apNameText, EntryType* apEntry, unsigned int aPriority,
                              const typename DBTraitsT::UserArgsType& arUserArgs);

protected:
    bool PopIfSameOrBetter(unsigned int aPriority, bool abForce) throw();

private:
    bool LoadEntryFromQueue(EntryType* apEntry, const CArgs& arArgs, bool abBlocking) throw();

public:
    void* ECacheData[30];   // 10 (DBTraits base and entry cache, not used here)
    Streamer<RHandleType<EntryType, typename DBTraitsT::DBType>, 64> EStreamer;   // 100
};

}   // namespace BSResource

// src: PC_PDB_2019 (BGSTerrainVisibilityDataDB)
namespace BGSTerrainVisibilityDataDB {

struct DBTraits
{
    typedef BGSTerrainVisibilityData* T;

    struct ArgsType
    {
    };
};

}   // namespace BGSTerrainVisibilityDataDB

namespace BSResource {

template <class Traits>
class EntryDB
{
};

}   // namespace BSResource

typedef BSResource::EntryDBTraits<BGSTerrainVisibilityDataDB::DBTraits,
                                  BSResource::EntryDB<BGSTerrainVisibilityDataDB::DBTraits> > TerrainVisibilityEntryDBTraits;

// src: PC_PDB_2019 0x1407cfa10
// Hands an entry to the streamer; when the streamer is full, drops queued requests of the same or lower priority
// and, if none can be dropped, loads the entry right away.
template <>
BSResource::ErrorCode BSResource::EntryDBBase<TerrainVisibilityEntryDBTraits>::QueueToStreamer(
    const char* apNameText, EntryType* apEntry, unsigned int aPriority,
    const BGSTerrainVisibilityDataDB::DBTraits::ArgsType& arUserArgs)
{
    CArgs cargs(BSFixedString(apNameText), arUserArgs);
    unsigned int popPriority = aPriority ? aPriority - 1 : 0;
    ErrorCode result = RC_QUEUED;
    while (!EStreamer.Request(apEntry, aPriority, cargs)) {
        if (!PopIfSameOrBetter(popPriority, true)) {
            LoadEntryFromQueue(apEntry, cargs, false);
            result = apEntry->IsLoaded() ? RC_OK : RC_FAILED;
            break;
        }
    }
    return result;
}
}   // namespace ns_BSResource_EntryDBBase_QueueToStreamer_BGSTerrainVisibilityDataDB

// @f4 0x1407cfb00  bsresource/BSResourceEntryDB.h:534
namespace ns_BSResource_EntryDBBase_Release_BGSTerrainVisibilityDataDB {
// BSResource::EntryDBBase<...>::Release
// src: PC_PDB_2019
//
// Pushes an entry onto the release queue: the bucket is chosen from the current queue
// count, so the queue fills as a ring. Buckets are 24 bytes and the live count follows
// the array.

struct Entry;

extern "C" bool BSResource_EntryDBBaseUtil_ReleaseEntryAction(Entry *apEntry);
extern "C" void BSResource_EntryQueue_Push_BGSTerrainVisibilityData(void *apBucket, Entry *apEntry);

struct Bucket
{
    char m_pad[0x18];
};

struct EntryBucketQueue
{
    Bucket       m_Buckets[128];         // +0x0000
    unsigned int m_uiCount;             // +0xc00
};

struct EntryDBBase
{
    char             m_pad00[0x2600];
    EntryBucketQueue ReleaseQueue;      // +0x2600

    void Release(Entry *apEntry);
};

void EntryDBBase::Release(Entry *apEntry)
{
    if (!BSResource_EntryDBBaseUtil_ReleaseEntryAction(apEntry))
        return;

    EntryBucketQueue &queue = ReleaseQueue;

    unsigned int a[1];
    a[0] = queue.m_uiCount + 127;

    Bucket *bucket = &queue.m_Buckets[a[0] & 127];
    BSResource_EntryQueue_Push_BGSTerrainVisibilityData(bucket, apEntry);
}
}   // namespace ns_BSResource_EntryDBBase_Release_BGSTerrainVisibilityDataDB

// @f4 0x1407cfb50  bsresource/BSResourceEntryDB.h:315
namespace ns_BSResource_RHandleType_Release_BGSTerrainVisibilityData {
class TESForm;

struct HistoryEntry {
    void* unk00;
    void* unk08;
    void* unk10;

    void BSResource_EntryQueue_Push_BGSTerrainVisibilityData(TESForm* form);
};

// 128-entry ring of history entries followed by the current frame index.
struct HistoryRing {
    HistoryEntry entries[128];
    uint32_t frame;   // +0xC00
};

struct HistoryManager {
    // The ring lives at +0x2700 of the manager.
    HistoryRing& GetRing() { return *reinterpret_cast<HistoryRing*>(reinterpret_cast<uint8_t*>(this) + 0x2700); }
};

extern HistoryManager* BSTSingletonSDMBase_pinstanceS_BGSTerrainVisibilityDataDB;
bool BSResource_EntryDBBaseUtil_ReleaseEntryAction(TESForm* form);

// Records the form in the previous frame's history entry when it qualifies.
void BSResource_RHandleType_Release_BGSTerrainVisibilityData(TESForm* apEntry)
{
    if (apEntry) {
        HistoryManager* manager = BSTSingletonSDMBase_pinstanceS_BGSTerrainVisibilityDataDB;
        if (BSResource_EntryDBBaseUtil_ReleaseEntryAction(apEntry)) {
            HistoryRing& ring = manager->GetRing();
            uint32_t previous = ring.frame + 127;
            const uint32_t* index = &previous;
            ring.entries[*index & 127].BSResource_EntryQueue_Push_BGSTerrainVisibilityData(apEntry);
        }
    }
}
}   // namespace ns_BSResource_RHandleType_Release_BGSTerrainVisibilityData

// @f4 0x1407cfd60  bscore/bstintrusiverbtree.h:204
namespace ns_BSTIntrusiveRBTree_Remove_BGSTerrainVisibilityData {
struct Node;
extern "C" bool BSTIntrusiveRBTree_RebalanceAfterRemove_BSResource_StreamerTraits_RHandleType_BGSTerrainVisibilityDataDB(Node** root, Node** fixNode, Node** fixParent);
extern "C" bool BSTIntrusiveRBTree_RebalanceAfterRemove_BSResource_StreamerTraits_RHandleType_BGSTerrainVisibilityDataDB_2(Node** root, Node** fixNode, Node** fixParent);

struct Node {
    uint8_t pad_0[0x10];
    Node* left;
    Node* right;
    Node** root;
    uintptr_t parentColor;
};

// Unlinks and rebalances a red-black tree node.
// src: reasoned name
void UnlinkRBNode(Node* z) {
    bool isBlack = (z->parentColor & 1) != 0;
    Node** rootPtr = z->root;
    Node* leftNode = z->left;
    Node* y = z;
    Node* fixNode;
    Node* pparent;
    Node* fn;
    Node* fp;
    Node* nRight;

    if (!leftNode) {
        fn = z->right;
        fixNode = fn;
    } else {
        nRight = z->right;
        if (!nRight) {
            fn = leftNode;
            fixNode = fn;
        } else {
            y = nRight;
            while (y->left) {
                y = y->left;
            }
            fn = y->right;
            fixNode = fn;
        }
    }

    if (y == z) {
        fp = (Node*)(z->parentColor & ~(uintptr_t)1);
        pparent = fp;
        if (fn) {
            fn->parentColor &= 1;
            fn->parentColor |= (uintptr_t)fp;
        }
        if (fp) {
            if (z == fp->left) {
                fp->left = fn;
            } else {
                fp->right = fn;
            }
        } else {
            *rootPtr = fn;
        }
    } else {
        leftNode->parentColor &= 1;
        leftNode->parentColor |= (uintptr_t)y;
        y->left = leftNode;
        if (nRight == y) {
            fp = y;
            pparent = fp;
        } else {
            fp = (Node*)(y->parentColor & ~(uintptr_t)1);
            pparent = fp;
            if (fn) {
                fn->parentColor &= 1;
                fn->parentColor |= (uintptr_t)fp;
            }
            fp->left = fn;
            y->right = nRight;
            nRight->parentColor &= 1;
            nRight->parentColor |= (uintptr_t)y;
        }
        Node* zParent = (Node*)(z->parentColor & ~(uintptr_t)1);
        if (zParent) {
            if (z == zParent->left) {
                zParent->left = y;
            } else {
                zParent->right = y;
            }
        } else {
            *rootPtr = y;
        }
        y->parentColor &= 1;
        y->parentColor |= (uintptr_t)zParent;
        bool yBlack = (y->parentColor & 1) != 0;
        if (isBlack) y->parentColor |= 1;
        else y->parentColor &= ~(uintptr_t)1;
        isBlack = yBlack;
    }

    if (isBlack) {
        bool stop = false;
        while (!stop) {
            if (fn == *rootPtr) break;
            if (fn && (fn->parentColor & 1) == 0) break;
            if ((fn == fp->left)
                ? BSTIntrusiveRBTree_RebalanceAfterRemove_BSResource_StreamerTraits_RHandleType_BGSTerrainVisibilityDataDB(rootPtr, &fixNode, &pparent)
                : BSTIntrusiveRBTree_RebalanceAfterRemove_BSResource_StreamerTraits_RHandleType_BGSTerrainVisibilityDataDB_2(rootPtr, &fixNode, &pparent)) {
                fn = fixNode;
                break;
            }
            fn = fixNode;
            fp = pparent;
        }
        if (fn) {
            fn->parentColor |= 1;
        }
    }
}
}   // namespace ns_BSTIntrusiveRBTree_Remove_BGSTerrainVisibilityData

// @f4 0x1407cff00  bscore/BSTObjectArena.h:105
namespace ns_BSTObjectArena_RemoveHeadPage_BGSTerrainVisibilityData {
struct Entry
{
    uint8_t unknown000[0x400];
    Entry* parent;
};

struct List
{
    uint8_t unknown000[0x8];
    Entry* head;
    Entry** headLink;
    Entry* tail;
    Entry* unknown020;
    Entry* unknown028;
    Entry* unknown030;
};

void BSTObjectArenaScrapAlloc_Deallocate(List* list, Entry* entry);

void BSTObjectArena_RemoveHeadPage_BGSTerrainVisibilityData(List* list, bool abFreeMemory)
{
    Entry** headLink = &list->head;
    Entry* head = *headLink;
    Entry* parent = head->parent;
    if (head == list->tail)
    {
        list->headLink = headLink;
        list->unknown028 = NULL;
        list->unknown030 = NULL;
        list->tail = NULL;
    }
    else
    {
        list->unknown030 = parent;
    }
    if (abFreeMemory)
    {
        BSTObjectArenaScrapAlloc_Deallocate(list, head);
        *headLink = parent;
    }
    else
    {
        Entry* stored = list->unknown020;
        head->parent = stored;
        Entry* previousHead = *headLink;
        *headLink = parent;
        list->unknown020 = previousHead;
    }
}
}   // namespace ns_BSTObjectArena_RemoveHeadPage_BGSTerrainVisibilityData

// @f4 0x1407cff80  bsresource/bsresourceentrycache.h:881
namespace ns_BSResource_REntryCache_RemoveTombstones_BGSTerrainVisibilityData {
extern "C" void BSTObjectArenaScrapAllocBase_ctor(void* q);
extern "C" void* BSTObjectArenaScrapAlloc_Allocate(void* q, size_t size);
extern "C" void BSTObjectArena_dtor_BGSTerrainVisibilityData(void* q);
extern "C" uint8_t BSResource_REntryCache_deadbeef_BGSTerrainVisibilityData;

struct Entry {
    uint32_t hash;
};

struct BSTScatterTable {
    uint64_t f00;
    Entry** buckets;
    uint32_t bucketCount;
    uint32_t freeSlots;
    uint32_t count;

    void RehashClearTombstones();
};

struct Page {
    Entry* items[128];
    Page* next;
};

struct Iter {
    Entry** cur;
    Page* page;

    Iter(Entry** c, Page* p) : cur(c), page(p) {}
    bool operator!=(const Iter& o) const { return cur != o.cur; }
    void operator++() {
        ++cur;
        if (cur >= page->items + 128) {
            page = page->next;
            if (page) {
                cur = page->items;
            }
        }
    }
};

struct Alloc {
    uint64_t m_addr;
    Alloc() { BSTObjectArenaScrapAllocBase_ctor(this); }
};

struct ChunkQueue {
    Alloc alloc;
    Page* head;
    Page** tailNext;
    Page* tail;
    Page* freeList;
    Entry** tailEnd;
    Entry** headPtr;
    uint32_t count;

    ChunkQueue()
        : alloc()
        , head(NULL)
        , tailNext(&head)
        , tail(NULL)
        , freeList(NULL)
        , tailEnd(NULL)
        , headPtr(NULL)
        , count(0) {
    }

    ~ChunkQueue() {
        BSTObjectArena_dtor_BGSTerrainVisibilityData(this);
    }

    Entry** AllocSlot() {
        if (!tail || tailEnd == tail->items + 128) {
            Page* page = freeList;
            if (page) {
                freeList = page->next;
            } else {
                page = (Page*)BSTObjectArenaScrapAlloc_Allocate(this, sizeof(Page));
            }
            if (page) {
                page->next = NULL;
                *tailNext = page;
                tailNext = &page->next;
                tail = page;
            } else {
                tail = NULL;
            }
            if (!headPtr) {
                headPtr = (Entry**)tail;
            }
            tailEnd = tail->items;
        }
        ++count;
        return tailEnd++;
    }

    Entry** EndPtr() const {
        Entry** e = tailEnd;
        if (tail && e >= tail->items + 128 && tail->next) {
            e = tail->next->items;
        }
        return e;
    }

    Iter Begin() const {
        return (headPtr == tailEnd)
            ? Iter(EndPtr(), NULL)
            : Iter(head ? headPtr : NULL, head);
    }

    Iter End() const {
        return Iter(EndPtr(), NULL);
    }
};

// Rehashes table buckets to purge tombstone sentinels using a temporary chunk queue.
// src: reasoned name
void BSTScatterTable::RehashClearTombstones() {
    if (count != 0) {
        ChunkQueue arena;
        for (uint32_t i = 0; i < bucketCount; ++i) {
            Entry* const* slot = &buckets[i];
            Entry* e = *slot;
            if (e && e != (Entry*)&BSResource_REntryCache_deadbeef_BGSTerrainVisibilityData) {
                Entry** dst = arena.AllocSlot();
                if (dst) {
                    *dst = *slot;
                }
            }
        }

        memset(buckets, 0, (size_t)bucketCount * 8);
        freeSlots = 0;

        Iter it = arena.Begin();
        Iter end = arena.End();
        while (it != end) {
            Entry* e = *it.cur;
            uint32_t mask = bucketCount - 1;
            Entry** b = buckets;
            uint32_t idx = e->hash & mask;
            uint32_t probes = mask;
            do {
                if (!b[idx]) {
                    b[idx] = e;
                    probes = 1;
                } else {
                    idx = (idx * 5 + 1) & mask;
                }
            } while (--probes != 0);
            ++it;
        }
    } else {
        memset(buckets, 0, (size_t)bucketCount * 8);
        freeSlots = 0;
    }
}
}   // namespace ns_BSResource_REntryCache_RemoveTombstones_BGSTerrainVisibilityData

// @f4 0x1407d0200  bsresource/BSResourceEntryDB.h:1457
namespace ns_BSResource_EntryDB_BGSTerrainVisibilityDataDB_DBTraits_Request {
struct Owner {
    uint8_t unk00[0x100];
    uint8_t inner[8];
};

extern void (*BSResource_IEntryDB_QRequestQueuedCB_instance)();

Token* BSResource_ID_ctor_char_BSResourceID(Token* output);
int BSResource_EntryDBBase_Request_BGSTerrainVisibilityDataDB_ID_BGSTerrainVisibilityData(void* inner, void* first, Token* token, void* second, uint8_t flag, uint32_t count, uint64_t value);

int BSResource_EntryDB_BGSTerrainVisibilityDataDB_DBTraits_Request(Owner* owner, void* apNameText, void* arResult, uint8_t abCreateIfNotExist, uint32_t aPriority, uint64_t aArgs)
{
    Token token;
    int result = BSResource_EntryDBBase_Request_BGSTerrainVisibilityDataDB_ID_BGSTerrainVisibilityData(owner->inner, apNameText, BSResource_ID_ctor_char_BSResourceID(&token), arResult, abCreateIfNotExist, aPriority, aArgs);
    if (result == 6)
        BSResource_IEntryDB_QRequestQueuedCB_instance();
    return result;
}
}   // namespace ns_BSResource_EntryDB_BGSTerrainVisibilityDataDB_DBTraits_Request

// @f4 0x1407d0290  bsresource/BSResourceEntryDB.h:877
namespace ns_BSResource_EntryDBBase_Request_BGSTerrainVisibilityDataDB_ID_BGSTerrainVisibilityData {
struct Container {
    char field_00[0x80];
    char sub_80[1];
};

void* BSResource_REntryCache_Acquire_BGSTerrainVisibilityData_BGSTerrainVisibilityDataDB(void* table, void* key, void* callback);
void* BSResource_REntryCache_Acquire_lambda_c93c53fb(void* table, void* key, void*** ref);
void BSResource_RHandleType_operator_assign_BGSTerrainVisibilityData(void* slot, int value);
void* BSResource_REntryCache_AcquireIfExist_BGSTerrainVisibilityData(void* table, void* key);
int BSResource_EntryDBBase_RequestEntry_BGSTerrainVisibilityDataDB(Container* container, void* arg, void* item, void** slot, int number, void* extra);
void BSResource_SDirectory2_GetReader(void** handle);
void BSResource_SDirectory2_HandlePolicy_ReleaseReader(void* handle);
bool BSResource_SDirectory2_Exists(void* handle, void* key);
void BSResource_REntryCache_NoOpFunctor_BGSTerrainVisibilityData();

// Finds or creates an entry for a key, then hands it on.
int BSResource_EntryDBBase_Request_BGSTerrainVisibilityDataDB_ID_BGSTerrainVisibilityData(Container* container, void* apNameText, void* arNameID, void** arResult, bool abCreateIfNotExist, int aPriority, void* arUserArgs)
{
    void* item;
    if (abCreateIfNotExist) {
        item = BSResource_REntryCache_Acquire_BGSTerrainVisibilityData_BGSTerrainVisibilityDataDB(container->sub_80, arNameID, &BSResource_REntryCache_NoOpFunctor_BGSTerrainVisibilityData);
    } else {
        item = BSResource_REntryCache_AcquireIfExist_BGSTerrainVisibilityData(container->sub_80, arNameID);
        if (!item) {
            void* handle;
            BSResource_SDirectory2_GetReader(&handle);
            if (BSResource_SDirectory2_Exists(handle, arNameID)) {
                void** handleRef = &handle;
                item = BSResource_REntryCache_Acquire_lambda_c93c53fb(container->sub_80, arNameID, &handleRef);
            }
            BSResource_SDirectory2_HandlePolicy_ReleaseReader(handle);
        }
    }
    if (!item)
        return BSResource::EC_NOT_EXIST;
    if (*arResult == item)
        BSResource_RHandleType_operator_assign_BGSTerrainVisibilityData(arResult, 0);
    return BSResource_EntryDBBase_RequestEntry_BGSTerrainVisibilityDataDB(container, apNameText, item, arResult, aPriority, arUserArgs);
}
}   // namespace ns_BSResource_EntryDBBase_Request_BGSTerrainVisibilityDataDB_ID_BGSTerrainVisibilityData

// @f4 0x1407d0390  bsresource/BSResourceEntryDB.h:1020
namespace ns_BSResource_EntryDBBase_Request_BGSTerrainVisibilityDataDB_char_BGSTerrainVisibilityData {
struct Object;

struct Local
{
    uint8_t unknown000[0x10];
};

Local* BSResource_ID_ctor_char_BSResourceID(Local* local);

void BSResource_EntryDBBase_Request_BGSTerrainVisibilityDataDB_ID_BGSTerrainVisibilityData(Object* object, void* source, Local* local, void* context, bool flag, uint32_t value, uint64_t extra);

void BSResource_EntryDBBase_Request_BGSTerrainVisibilityDataDB_char_BGSTerrainVisibilityData(Object* object, void* apNameText, void* arResult, bool abCreateIfNotExist, uint32_t aPriority, uint64_t arUserArgs)
{
    Local local;
    BSResource_EntryDBBase_Request_BGSTerrainVisibilityDataDB_ID_BGSTerrainVisibilityData(object, apNameText, BSResource_ID_ctor_char_BSResourceID(&local), arResult, abCreateIfNotExist, aPriority, arUserArgs);
}
}   // namespace ns_BSResource_EntryDBBase_Request_BGSTerrainVisibilityDataDB_char_BGSTerrainVisibilityData

// @f4 0x1407d0400  bsresource/bsresourcestreamer.h:460
namespace ns_BSResource_Streamer_Request_BGSTerrainVisibilityData {
// Provider with a virtual query in slot 3.
struct StreamBase {
    virtual void slot_0();
    virtual void DoOpen();
    virtual void DoClose();
    virtual uint64_t Query();
};

// Holder of an optional provider at +0x10.
struct Binding {
    uint64_t m_memberPath_m_stringAndFlag;
    uint64_t m_memberClass;
    StreamBase* provider;
};

struct NameSource {
    uint64_t field_00;
    BSFixedString name;
};

struct Element {
    uint64_t field_00;
    BSFixedString name;
};

struct Entry {
    uint64_t key;
    uint64_t value;
    uint64_t field_10;
    uint64_t field_18;
    uint64_t field_20;
    uint64_t field_28;
    uint64_t field_30;
    Binding* binding;
};

struct Table {
    uint64_t field_00;
};

struct Registry {
    uint8_t pad_0000[0x400];
    Entry entries[0x40];
    Table table;
    uint8_t pad_1408[0x1a00 - 0x1408];
    void* pool;
    uint8_t pad_1a08[0x2000 - 0x1a08];
    Element elements[0x48];
    uint32_t counter;
};

Entry* BSTLocklessQueue_PtrMultiProdCons_Next_BGSTerrainVisibilityData(void* pool);
void BSTLocklessQueue_PtrMultiProdCons_Add_BGSTerrainVisibilityData(Table* table, Entry* entry);
void BSFixedString_ctor_2(BSFixedString* destination, const BSFixedString* source);

bool BSResource_Streamer_Request_BGSTerrainVisibilityData(Registry* registry, Binding* apEntry, uint32_t aPriority, NameSource* arArgs)
{
    Entry* entry = BSTLocklessQueue_PtrMultiProdCons_Next_BGSTerrainVisibilityData(&registry->pool);
    if (entry == nullptr) {
        return false;
    }
    Element* element = &registry->elements[static_cast<uint32_t>(entry - registry->entries)];
    if (element != nullptr) {
        BSFixedString_ctor_2(&element->name, &arArgs->name);
    }
    uint32_t serial = static_cast<uint32_t>(_InterlockedExchangeAdd(reinterpret_cast<long*>(&registry->counter), 1)) + 1;
    uint64_t result = apEntry->provider != nullptr ? apEntry->provider->Query() : 0;
    uint64_t key = (static_cast<uint64_t>(aPriority) << 32) | (result >> 32);
    uint64_t value = ((result & 0xffffffff) << 32) | serial;
    entry->binding = apEntry;
    entry->field_30 = 0;
    entry->key = key;
    entry->value = value;
    BSTLocklessQueue_PtrMultiProdCons_Add_BGSTerrainVisibilityData(&registry->table, entry);
    return true;
}
}   // namespace ns_BSResource_Streamer_Request_BGSTerrainVisibilityData

// @f4 0x1407d04f0  bsresource/BSResourceEntryDB.h:696
namespace ns_BSResource_EntryDBBase_RequestEntry_BGSTerrainVisibilityDataDB {
int BSResource_EntryDBBaseUtil_RequestEntryAction(void* object, uint64_t key, int* status, int value);
void BSResource_RHandleType_operator_assign_BGSTerrainVisibilityData(void* other, uint64_t key);
int BSResource_EntryDBBase_QueueToStreamer_BGSTerrainVisibilityDataDB(void* object, void* first, uint64_t key, int value, void* extra);

// Generic: forwards to a helper, then takes the second helper's result when the status is 1.
int BSResource_EntryDBBase_RequestEntry_BGSTerrainVisibilityDataDB(void* object, void* apNameText, uint64_t apEntry, void* arResult, int aPriority, void* arUserArgs) {
    int eaction = 0;
    int result = BSResource_EntryDBBaseUtil_RequestEntryAction(object, apEntry, &eaction, aPriority);
    BSResource_RHandleType_operator_assign_BGSTerrainVisibilityData(arResult, apEntry);
    if (eaction == 1) {
        return BSResource_EntryDBBase_QueueToStreamer_BGSTerrainVisibilityDataDB(object, apNameText, apEntry, aPriority, arUserArgs);
    }
    return result;
}
}   // namespace ns_BSResource_EntryDBBase_RequestEntry_BGSTerrainVisibilityDataDB

// @f4 0x1407d0580  bsresource/bsresourcestreamer.h:478
namespace ns_BSResource_Streamer_Reschedule_BGSTerrainVisibilityData {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long);

namespace TerrainVisibilityStreaming {

enum { RequestCapacity = 64, TableCapacity = 2 * RequestCapacity };

struct ResourceEntry {
    unsigned file, extension, directory;
    volatile unsigned control;
    bool queued() const {
        unsigned state = control & 0x70000000;
        return state != 0x30000000 && state != 0x40000000 && state != 0x50000000;
    }
};

struct StreamRequest {
    uint64_t keyHigh, keyLow;
    unsigned priority() const { return unsigned(keyHigh >> 32); }
    void setPriority(unsigned value) {
        keyHigh = (keyHigh & 0xffffffffULL) | (uint64_t(value) << 32);
    }

    StreamRequest *left, *right, **root;
    uintptr_t parentAndBlack;
    StreamRequest** slot;
    ResourceEntry* entry;

    StreamRequest* parent() const {
        return reinterpret_cast<StreamRequest*>(parentAndBlack & ~uintptr_t(1));
    }
    StreamRequest* successor() {
        StreamRequest* child = this;
        StreamRequest* result = 0;
        if (right) {
            result = right;
            while (result->left) {
                result = result->left;
            }
        } else {
            for (StreamRequest* up = parent(); up && !result;) {
                if (up->left == child) {
                    result = up;
                } else {
                    child = up;
                    up = up->parent();
                }
            }
        }
        return result;
    }
    bool active() const { return entry && entry->queued(); }
};

struct RequestList {
    StreamRequest* head;
    RequestList() : head(0) {}
    void push(StreamRequest* r) {
        StreamRequest* previous = head;
        head = r;
        r->right = previous;
    }
};

struct SpinWait {
    unsigned count;
    SpinWait() : count(0) {}
    void wait() {
        if (count < 10000) {
            ++count;
            Sleep(0);
        } else {
            Sleep(1);
        }
    }
};

struct BSNonReentrantSpinLock {
    long value;
    void acquire() {
        SpinWait spin;
        while (_InterlockedCompareExchange(&value, 1, 0) != 0) {
            spin.wait();
        }
        _mm_mfence();
    }
    void release() {
        _mm_mfence();
        _InterlockedExchange(&value, 0);
    }
};

struct QueueGuard {
    BSNonReentrantSpinLock* lock;
    QueueGuard(BSNonReentrantSpinLock& mutex) : lock(&mutex) { lock->acquire(); }
    void release() {
        if (lock) {
            lock->release();
        }
    }
};

struct IncomingQueue {
    StreamRequest* entries[TableCapacity];
    __declspec(align(128)) volatile unsigned start;
    __declspec(align(128)) volatile unsigned fetched;
    __declspec(align(128)) volatile unsigned end;
    __declspec(align(128)) volatile unsigned allocated;
};

struct StreamRequestKey {
    const StreamRequest* req;
    StreamRequestKey(const StreamRequest* p) : req(p) {}
    bool operator<(const StreamRequestKey& other) const {
        return (req->keyHigh < other.req->keyHigh) |
               ((req->keyHigh == other.req->keyHigh) & (req->keyLow < other.req->keyLow));
    }
};
struct Streamer;
extern StreamRequest BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData;
extern StreamRequest* BSTIntrusiveRBTree_Search_BGSTerrainVisibilityData(StreamRequest*, const StreamRequestKey&);
extern void BSTIntrusiveRBTree_Remove_BGSTerrainVisibilityData(StreamRequest*);
extern void BSTIntrusiveRBTree_Insert_BGSTerrainVisibilityData(StreamRequest**, StreamRequest*, StreamRequest**);
extern StreamRequest* BSTLocklessQueue_PtrMultiProdCons_Next_BGSTerrainVisibilityData(IncomingQueue*);
extern void BSResource_Streamer_ReleaseRequestList_BGSTerrainVisibilityData(Streamer*, StreamRequest**);

struct Streamer {
    StreamRequest* slots[TableCapacity];
    StreamRequest requestPool[RequestCapacity];
    IncomingQueue incoming, freeRequests;
    unsigned char arguments[RequestCapacity][16];
    BSNonReentrantSpinLock lock;
    __declspec(align(64)) StreamRequest searchRequest;
    unsigned idGen;
    StreamRequest *root, *first, *removed;
    unsigned count;

    static StreamRequestKey keyFor(const StreamRequest* node) {
        return node ? StreamRequestKey(node) : StreamRequestKey(&BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData);
    }
    void insert(StreamRequest* item) {
        if (keyFor(item) < keyFor(first)) {
            first = item;
        }
        StreamRequest* result;
        BSTIntrusiveRBTree_Insert_BGSTerrainVisibilityData(&root, item, &result);
    }
    void retire(StreamRequest* item, RequestList& discard) {
        StreamRequest* const& tombstone = removed;
        StreamRequest** slot = item->slot;
        *slot = tombstone;
        StreamRequest* previous = discard.head;
        item->slot = 0;
        --count;
        discard.head = item;
        item->right = previous;
    }
    unsigned findFreeSlot(unsigned probe) const {
        unsigned slot = TableCapacity;
        unsigned remaining = TableCapacity;
        while (slot == TableCapacity) {
            if (!remaining) {
                break;
            }
            if (!slots[probe] || slots[probe] == removed) {
                slot = probe;
            }
            --remaining;
            probe = (5 * probe + 1) & (TableCapacity - 1);
        }
        return slot;
    }
    void indexRequest(StreamRequest* item) {
        unsigned slot =
            findFreeSlot((reinterpret_cast<uintptr_t>(item->entry) >> 4) & (TableCapacity - 1));
        item->slot = &slots[slot];
        *item->slot = item;
        ++count;
    }
};

// src: RTTI and modding community. The BGSTerrainVisibilityDataDB entry database forwards its load-priority
// merge to this streamer.
void BSResource_Streamer_Reschedule_BGSTerrainVisibilityData(Streamer* queue, unsigned aOld, unsigned aNew) {
    RequestList discard;
    {
        QueueGuard guard(queue->lock);
        queue->searchRequest.setPriority(aNew + 1);
        StreamRequest* pending = 0;
        StreamRequest* item = BSTIntrusiveRBTree_Search_BGSTerrainVisibilityData(queue->root, &queue->searchRequest);
        while (item && item->priority() <= aOld) {
            StreamRequest* next = item->successor();
            if (item == queue->first) {
                queue->first = next;
            }
            BSTIntrusiveRBTree_Remove_BGSTerrainVisibilityData(item);
            if (item->active()) {
                item->setPriority(aNew);
                item->right = pending;
                pending = item;
            } else {
                queue->retire(item, discard);
            }
            item = next;
        }
        StreamRequest* node = pending;
        while (node) {
            StreamRequest* next = node->right;
            queue->insert(node);
            node = next;
        }
        while (StreamRequest* entry = BSTLocklessQueue_PtrMultiProdCons_Next_BGSTerrainVisibilityData(&queue->incoming)) {
            _mm_mfence();
            if (entry->active()) {
                unsigned priority = entry->priority();
                if (priority > aNew && priority <= aOld) {
                    entry->setPriority(aNew);
                }
                queue->insert(entry);
                queue->indexRequest(entry);
            } else {
                discard.push(entry);
            }
        }
        guard.release();
    }
    BSResource_Streamer_ReleaseRequestList_BGSTerrainVisibilityData(queue, &discard.head);
}

} // namespace TerrainVisibilityStreaming
}   // namespace ns_BSResource_Streamer_Reschedule_BGSTerrainVisibilityData

// @f4 0x1407d0970  bscore/BSTObjectArena.h:72
namespace ns_BSTObjectArena_Reserve_BGSTerrainVisibilityData {
struct SlotQueue {
    char pad[0x10];
    SlotBlock** linkTail;
    SlotBlock* current;
    SlotBlock* spare;
    void** cursor;
    SlotBlock* first;
    unsigned int count;
};

void* BSTObjectArenaScrapAlloc_Allocate(SlotQueue* queue, unsigned long long size);

void** BSTObjectArena_Reserve_BGSTerrainVisibilityData(SlotQueue* queue)
{
    if (queue->current == 0 || queue->cursor == queue->current->slots + 128) {
        SlotBlock* block = queue->spare;
        if (block != 0) {
            queue->spare = block->next;
        } else {
            block = static_cast<SlotBlock*>(BSTObjectArenaScrapAlloc_Allocate(queue, sizeof(SlotBlock)));
        }
        if (block != 0) {
            block->next = 0;
            *queue->linkTail = block;
            queue->linkTail = &block->next;
        }
        queue->current = block;
        queue->cursor = block->slots;
        if (queue->first == 0) {
            queue->first = block;
        }
    }
    void** slot = queue->cursor;
    ++queue->count;
    queue->cursor = slot + 1;
    return slot;
}
}   // namespace ns_BSTObjectArena_Reserve_BGSTerrainVisibilityData

// @f4 0x1407d0a00  bsresource/bsresourcestreamer.h:325
namespace ns_BSResource_Streamer_ScheduleRequest_BGSTerrainVisibilityData {
// Ordered key of a tree node: compared by major, then by minor.
struct TreeKey
{
    uint64_t major;
    uint64_t minor;
};

struct TreeNode
{
    TreeKey key;
    TreeNode* left;
    TreeNode* right;
    TreeNode* parent;
    int64_t balance;
};

// Shared node used in place of a null node when reading keys.
extern TreeNode BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData;

struct Tree
{
    TreeNode* root;
    TreeNode* first;
    void BSTIntrusiveRBTree_Insert_BGSTerrainVisibilityData(TreeNode* node, TreeNode*& result);
};

struct TreeOwner
{
    void BSResource_Streamer_ScheduleRequest_BGSTerrainVisibilityData(TreeNode* node);
};

struct NodeRef
{
    TreeNode* node;
    NodeRef(TreeNode* n) : node(n) {}
};

inline const TreeKey& KeyOf(TreeNode* node)
{
    const NodeRef& ref = node ? NodeRef(node) : NodeRef(&BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData);
    return ref.node->key;
}

inline bool Less(const TreeKey& lhs, const TreeKey& rhs)
{
    return ((lhs.major == rhs.major) & (lhs.minor < rhs.minor)) | (lhs.major < rhs.major);
}

// Inserts a node into the owner's tree, keeping the cached smallest node up to date.
void TreeOwner::BSResource_Streamer_ScheduleRequest_BGSTerrainVisibilityData(TreeNode* apReq)
{
    TreeNode*& first = *reinterpret_cast<TreeNode**>(reinterpret_cast<char*>(this) + 0x2490);
    if (Less(KeyOf(apReq), KeyOf(first)))
        first = apReq;
    TreeNode* pcurr;
    reinterpret_cast<Tree*>(reinterpret_cast<char*>(this) + 0x2488)->BSTIntrusiveRBTree_Insert_BGSTerrainVisibilityData(apReq, pcurr);
}
}   // namespace ns_BSResource_Streamer_ScheduleRequest_BGSTerrainVisibilityData

// @f4 0x1407d0a90  bsresource/bsresourcestreamer.h:311
namespace ns_BSResource_Streamer_ScheduleRequestList_BGSTerrainVisibilityData {
struct TreeNode {
    uint64_t keyHi;
    uint64_t keyLo;
    void* parent;
    TreeNode* next;
};

struct NodePtr {
    TreeNode* p;
    NodePtr(TreeNode* x) : p(x) {}
    NodePtr(const NodePtr& o) : p(o.p) {}
};

extern TreeNode BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData;
extern "C" void BSTIntrusiveRBTree_Insert_BGSTerrainVisibilityData(void* tree, TreeNode* node, TreeNode** outInserted);

struct Owner {
    uint8_t headerBlock[0x2488];
    void* treeRoot;
    TreeNode* minNode;
};

static inline bool KeyLess(const TreeNode* a, const TreeNode* b) {
    return static_cast<bool>((a->keyHi < b->keyHi) | ((a->keyHi == b->keyHi) & (a->keyLo < b->keyLo)));
}

// src: reasoned name (splice singly-linked node list into intrusive 128-bit key-ordered tree at offset 0x2488)
void SpliceListToTree(Owner* owner, TreeNode** apHead) {
    TreeNode* node = *apHead;
    while (node != 0) {
        TreeNode* next = node->next;
        NodePtr curMin = owner->minNode ? NodePtr(owner->minNode) : NodePtr(&BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData);
        if (KeyLess(node, curMin.p)) {
            owner->minNode = node;
        }
        TreeNode* inserted;
        BSTIntrusiveRBTree_Insert_BGSTerrainVisibilityData(&owner->treeRoot, node, &inserted);
        node = next;
    }
    *apHead = 0;
}
}   // namespace ns_BSResource_Streamer_ScheduleRequestList_BGSTerrainVisibilityData

// @f4 0x1407d0b50  bscore/bstintrusiverbtree.h:349
namespace ns_BSTIntrusiveRBTree_Search_BGSTerrainVisibilityData {
struct TreeKey {
    uint64_t high;
    uint64_t low;
};

inline bool operator<(const TreeKey& x, const TreeKey& y)
{
    bool sameHigh = x.high == y.high;
    bool lowLess = x.low < y.low;
    bool highLess = x.high < y.high;
    return sameHigh & lowLess | highLess;
}

inline bool operator>(const TreeKey& x, const TreeKey& y)
{
    bool sameHigh = x.high == y.high;
    bool lowMore = x.low > y.low;
    bool highMore = x.high > y.high;
    return sameHigh & lowMore | highMore;
}

struct TreeNode {
    TreeKey key;      // +0x00
    TreeNode* left;   // +0x10
    TreeNode* right;  // +0x18
};

extern TreeKey BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData;

struct KeyRef {
    KeyRef(const TreeKey* key) : key(key) {}
    const TreeKey* key;
};

TreeNode* BSTIntrusiveRBTree_Search_BGSTerrainVisibilityData(TreeNode* apTreeRoot, const TreeKey* const& arKey)
{
    TreeNode* result = 0;
    KeyRef best(&BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData);
    while (apTreeRoot) {
        const TreeKey& key = *arKey;
        bool sameHigh = best.key->high == key.high;
        bool sameLow = best.key->low == key.low;
        if (sameHigh & sameLow)
            break;
        const KeyRef& ref = apTreeRoot ? KeyRef(&apTreeRoot->key) : KeyRef(&BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData);
        if (!(*ref.key < key) && *ref.key < *best.key) {
            result = apTreeRoot;
            best = ref;
        }
        if (key < *ref.key)
            apTreeRoot = apTreeRoot->left;
        else if (key > *ref.key)
            apTreeRoot = apTreeRoot->right;
    }
    return result;
}
}   // namespace ns_BSTIntrusiveRBTree_Search_BGSTerrainVisibilityData

// @f4 0x1407d0c80  bsresource/bsresourceentrycache.h:814
namespace ns_BSResource_REntryCache_Search_BGSTerrainVisibilityData {
struct HashKey
{
    unsigned int low;    // 00
    unsigned int high;   // 04
    unsigned int extra;  // 08
};

struct HashTable
{
    void* m_flags;            // 00
    HashKey** entries;      // 08
    unsigned int capacity;  // 10
};

static unsigned long long CombineKey(const HashKey* key)
{
    return ((unsigned long long)key->high << 32) | key->low;
}

HashKey** BSResource_REntryCache_Search_BGSTerrainVisibilityData(HashTable* table, const HashKey* arID, HashKey* apTombstone)
{
    unsigned int probes = table->capacity;
    unsigned int mask = probes - 1;
    HashKey** result = 0;
    unsigned int index = arID->low & mask;
    do {
        HashKey** slot = &table->entries[index];
        HashKey* entry = *slot;
        if (entry == 0) {
            if (result == 0) {
                result = slot;
            }
            probes = 1;
        } else if (entry == apTombstone) {
            if (result == 0) {
                result = slot;
            }
            index = (index * 5 + 1) & mask;
        } else {
            bool sameId = CombineKey(entry) == CombineKey(arID);
            bool sameExtra = entry->extra == arID->extra;
            if (sameId & sameExtra) {
                result = slot;
                probes = 1;
            } else {
                index = (index * 5 + 1) & mask;
            }
        }
    } while (--probes != 0);
    return result;
}
}   // namespace ns_BSResource_REntryCache_Search_BGSTerrainVisibilityData

// @f4 0x1407d0ee0  bsresource/bsresourceentrycache.h:156
namespace ns_BSResource_REntryCache_TryAcquireWriteOrResetCtrl_BGSTerrainVisibilityData {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);

union LockVal {
    volatile long raw;
};

bool BSResource_REntryCache_TryAcquireWriteOrResetCtrl_BGSTerrainVisibilityData(LockVal* lockVal, uint32_t* arSleeper) {
    LockVal desired;
    desired.raw = static_cast<long>(0x80000000u);
    LockVal expected;
    expected.raw = 1;
    bool ok = (_InterlockedCompareExchange(&lockVal->raw, desired.raw, expected.raw) == 1);
    if (!ok) {
        _InterlockedDecrement(&lockVal->raw);
        if (*arSleeper < 10000) {
            ++(*arSleeper);
            Sleep(0);
        } else {
            Sleep(1);
        }
    } else {
        _mm_mfence();
    }
    return ok;
}
}   // namespace ns_BSResource_REntryCache_TryAcquireWriteOrResetCtrl_BGSTerrainVisibilityData

// @f4 0x1407d0fa0  bsresource/bsresourcestreamer.h:352
namespace ns_BSResource_Streamer_UnscheduleRequest_BGSTerrainVisibilityData {
struct Object;

struct Object
{
	char pad00[0x2490];
	unsigned __int64 u2490;
};

unsigned __int64 BSTIntrusiveRBTree_Iterate_BGSTerrainVisibilityData(unsigned __int64);
void BSTIntrusiveRBTree_Remove_BGSTerrainVisibilityData(unsigned __int64);

void BSResource_Streamer_UnscheduleRequest_BGSTerrainVisibilityData(Object* apThis, unsigned __int64 apReq)
{
	if (apReq == apThis->u2490)
	{
	unsigned __int64 bGSTerrainVisibilityData = BSTIntrusiveRBTree_Iterate_BGSTerrainVisibilityData(apReq);
	apThis->u2490 = bGSTerrainVisibilityData;
	}
	BSTIntrusiveRBTree_Remove_BGSTerrainVisibilityData(apReq);
}
}   // namespace ns_BSResource_Streamer_UnscheduleRequest_BGSTerrainVisibilityData

// @f4 0x1407d1010  bsresource/BSResourceEntryDB.h:1377
// Returns the null value.
int32_t BSResource_EntryDB_BGSTerrainVisibilityDataDB_DBTraits_UserFlush()
{
    return 0;
}

// @f4 0x142a67e20  shared/distantterrain/BGSTerrainVisibilityDataDB.cpp:40
namespace ns_init_BGSTerrainVisibilityDataDB_ExtensionID {
extern unsigned char BGSTerrainVisibilityDataDB_ExtensionID[];
void BSResource_ID_ctor_char_BSResourceID(void*, const char*);

void init_BGSTerrainVisibilityDataDB_ExtensionID()
{
    BSResource_ID_ctor_char_BSResourceID(BGSTerrainVisibilityDataDB_ExtensionID, ".vis");
}
}   // namespace ns_init_BGSTerrainVisibilityDataDB_ExtensionID
