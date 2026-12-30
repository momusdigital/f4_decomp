// Functions of bsmenu/BSScaleformFileOpener in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include "BSFixedString.h"
#include <atomic>
#include <new>
#include "Setting.h"
#include <string.h>
#include <stddef.h>
#include <cstring>
#include <windows.h>
#include "MemoryManager.h"
#include <stdarg.h>
#include "BSTArray.h"
#include "shared/Ctrl.h"
#include "shared/DispatchObject.h"
#include "shared/EntryNode.h"
#include "shared/SlotBlock.h"
#include "shared/StreamRequest.h"
#include "shared/StreamRequestKey.h"
#include "shared/VolInt.h"
#include "NiPointer.h"
#include "types/BSTObjectArenaScrapAlloc.h"

// @f4 0x142114650  bsmenu/BSScaleformFileOpener.cpp:139
extern "C" void* Scaleform_RefCountImplCore_vftable;
extern "C" void* BSScaleformFileOpener_vftable;
extern "C" uint32_t GFx_Compile_with_SF_BUILD_DEBUG;

struct Cls {
    void* vtable;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
};

extern "C" Cls* BSScaleformFileOpener_ctor(Cls* self)
{
    void* vt1 = &Scaleform_RefCountImplCore_vftable;
    void* vt2 = &BSScaleformFileOpener_vftable;
    self->unk10 = 0xc;
    self->vtable = vt1;
    std::atomic_signal_fence(std::memory_order_seq_cst);
    self->unk08 = 1;
    GFx_Compile_with_SF_BUILD_DEBUG = 0;
    self->vtable = vt2;
    return self;
}

// @f4 0x142114690  bsmenu/BSScaleformFileOpener.cpp:143
namespace ns_BSScaleformFileOpener_dtor {
extern const char Scaleform_GFx_State_vftable[];
void Scaleform_RefCountImplCore_dtor(DispatchObject* self);

void BSScaleformFileOpener_dtor(DispatchObject* self)
{
    self->dispatch = Scaleform_GFx_State_vftable;
    Scaleform_RefCountImplCore_dtor(self);
}
}   // namespace ns_BSScaleformFileOpener_dtor

// @f4 0x1421146b0  bsmenu/BSScaleformFileOpener.cpp:152
namespace ns_BSScaleformFileOpener_OpenFile {
struct BSScaleformFileOpener;

struct BSScaleformFileOpener
{
    virtual void vf0();
    virtual void OpenFile();
    virtual void GetFileModifyTime();
    virtual void OpenFileEx(void*, int, int, int);
};

extern __declspec(thread) int etMemContextS;

void BSScaleformFileOpener_OpenFile(BSScaleformFileOpener* apArg1, void* purl, int flags, int mode)
{
    int value = etMemContextS;
    etMemContextS = 0x43;
    apArg1->OpenFileEx(purl, 0, flags, mode);
    etMemContextS = value;
}
}   // namespace ns_BSScaleformFileOpener_OpenFile

// @f4 0x142114710  bsmenu/BSScaleformFileOpener.cpp:158
namespace ns_BSScaleformFileOpener_GetFileModifyTime {
// BGSActionData virtual slot 2: returns zero.
class BGSActionData {
public:
    virtual int BSScaleformFileOpener_GetFileModifyTime();
};

int BGSActionData::BSScaleformFileOpener_GetFileModifyTime() {
    return 0;
}
}   // namespace ns_BSScaleformFileOpener_GetFileModifyTime

// @f4 0x142114aa0  bsmenu/BSScaleformFileOpener.cpp:205
namespace ns_BSScaleformFileOpener_InitSDM {
extern __declspec(thread) uint32_t etMemContextS;   // thread memory context

// Sets the thread's memory context for its scope.
struct ScopedMemoryContext
{
    explicit ScopedMemoryContext(uint32_t context) throw() : saved(etMemContextS) { etMemContextS = context; }
    ~ScopedMemoryContext() throw() { etMemContextS = saved; }

    uint32_t saved;
};

namespace BSResource
{
    class Location;
    class IEntryDB
    {
    public:
        virtual void v0();
    };

    void GetLocationRoot(Location*& arpRoot, bool abCreate) throw();
    void RegisterDBForExtension(unsigned int auiExt, IEntryDB* apDB) throw();

    template <class Traits>
    class EntryDB : public IEntryDB
    {
    public:
        EntryDB() throw();
        char pad[0xf8];
        Location* pRoot;            // 0x100
    };
}

namespace ScaleformFile { struct DBTraits; }

extern BSResource::EntryDB<ScaleformFile::DBTraits>* BSTSingletonSDMBase_pinstanceS_ScaleformFile;   // EntryDB<DBTraits>::pinstance
extern char BSTSingletonSDMOpStaticBuffer_cBuffer_ScaleformFile[0x108];                                    // cBuffer
extern unsigned int SWFExt_uiExt;
extern unsigned int GFXExt_uiExt;

class BSScaleformFileOpener
{
public:
    static void InitSDM();
};

// src: PC_PDB_2019 0x142114aa0
void BSScaleformFileOpener::InitSDM()
{
    ScopedMemoryContext memoryContext(0x44);
    BSResource::Location* proot = 0;
    BSResource::GetLocationRoot(proot, false);
    if (!BSTSingletonSDMBase_pinstanceS_ScaleformFile)
        BSTSingletonSDMBase_pinstanceS_ScaleformFile = new (BSTSingletonSDMOpStaticBuffer_cBuffer_ScaleformFile) BSResource::EntryDB<ScaleformFile::DBTraits>();
    BSTSingletonSDMBase_pinstanceS_ScaleformFile->pRoot = proot;
    BSResource::RegisterDBForExtension(SWFExt_uiExt, BSTSingletonSDMBase_pinstanceS_ScaleformFile);
    BSResource::RegisterDBForExtension(GFXExt_uiExt, BSTSingletonSDMBase_pinstanceS_ScaleformFile);
}
}   // namespace ns_BSScaleformFileOpener_InitSDM

// @f4 0x142114b50  bsmenu/BSScaleformFileOpener.cpp:218
namespace ns_BSScaleformFileOpener_FlushReleases {
extern __declspec(thread) int etMemContextS;
extern void* BSTSingletonSDMBase_pinstanceS_ScaleformFile;
void BSResource_EntryDB_ScaleformFile_DBTraits_FlushReleases(void*, int);

void BSScaleformFileOpener_FlushReleases(bool abAllBuckets)
{
    int value = etMemContextS;
    etMemContextS = 0x43;
    BSResource_EntryDB_ScaleformFile_DBTraits_FlushReleases(BSTSingletonSDMBase_pinstanceS_ScaleformFile, abAllBuckets);
    etMemContextS = value;
}
}   // namespace ns_BSScaleformFileOpener_FlushReleases

// @f4 0x142114ba0  bsmenu/BSScaleformFileOpener.cpp:225
namespace ns_BSScaleformFileOpener_KillSDM {
// Extension ids registered for the Scaleform file database.
extern uint32_t GFXExt_uiExt;
extern uint32_t SWFExt_uiExt;
// The Scaleform file database instance.
extern uint8_t* BSTSingletonSDMBase_pinstanceS_ScaleformFile;

struct IEntryDB;

bool BSResource_UnregisterDBExtension(uint32_t extensionId, IEntryDB*& removedDatabase);
void BSResource_EntryBucketQueue_Process_ScaleformFile(void* bucketQueue, uint8_t** releaseContext);

struct AllocationContextScope
{
    uint32_t previous;
    void Enter(uint32_t context)
    {
        previous = etMemContextS;
        etMemContextS = context;
    }
    void Leave() { etMemContextS = previous; }
};

// Unregisters the Scaleform file database and flushes its pending entry queue.
void BSScaleformFileOpener_KillSDM()
{
    IEntryDB* pDB;
    BSResource_UnregisterDBExtension(GFXExt_uiExt, pDB);
    BSResource_UnregisterDBExtension(SWFExt_uiExt, pDB);

    AllocationContextScope scope;
    scope.Enter(0x43);
    uint8_t* database = BSTSingletonSDMBase_pinstanceS_ScaleformFile + 0x100;
    void* bucketQueue = database + 0x880;
    for (size_t pass = 2; pass != 0; --pass)
        BSResource_EntryBucketQueue_Process_ScaleformFile(bucketQueue, &database);
    scope.Leave();
}
}   // namespace ns_BSScaleformFileOpener_KillSDM

// @f4 0x142114c40  bsmenu/BSScaleformFileOpener.cpp:199
namespace ns_BSScaleformFileOpener_ExistsIn {
extern uint64_t BSTSingletonSDMBase_pinstanceS_ScaleformFile;
extern void BSResource_IEntryDB_ExistsIn(uint64_t, uint64_t);
extern uint64_t BSResource_ID_ctor_char_BSResourceID(uint64_t, uint64_t);

void BSScaleformFileOpener_ExistsIn(uint64_t apFilePath)
{
  uint64_t value1;
  uint64_t bSResourceID;
  uint8_t buffer18 [16];

  value1 = BSTSingletonSDMBase_pinstanceS_ScaleformFile;
  bSResourceID = BSResource_ID_ctor_char_BSResourceID((uint64_t)(buffer18), (uint64_t)(apFilePath));
  BSResource_IEntryDB_ExistsIn((uint64_t)(value1), (uint64_t)(bSResourceID));
  return;
}
}   // namespace ns_BSScaleformFileOpener_ExistsIn

// @f4 0x142114cc0  bsresource/bsresourceentrycache.h:415
namespace ns_BSResource_REntryCache_Acquire_ScaleformFile_FileData {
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

extern uint32_t BSResource_REntryCache_deadbeef_ScaleformFile;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;

extern BSResource::Entry* BSResource_REntryCache_Create_ScaleformFile(void* self, const BSResource::LocalID& arID);
extern void BSResource_REntryCache_RemoveTombstones_ScaleformFile(void* self);
extern BSResource::Entry** BSResource_REntryCache_Search_ScaleformFile(void* self, const BSResource::LocalID& arID, void* sentinel);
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
// src: PC_PDB_2019 0x142114cc0
Entry* REntryCache::Acquire(const LocalID& arID, void (&arFunctor)(const Entry&)) {
    Entry* pEntry = 0;
    struct { uint32_t n; } uiSpins = { 0 };

    do {
        LockRead(uiSpins.n);
        Entry** ppSlot = BSResource_REntryCache_Search_ScaleformFile(this, arID, &BSResource_REntryCache_deadbeef_ScaleformFile);
        if (ppSlot) {
            Entry* pFound = *ppSlot;
            uint32_t bTombstone = (pFound == (Entry*)&BSResource_REntryCache_deadbeef_ScaleformFile);
            if (!bTombstone && pFound) {
                _InterlockedIncrement(&pFound->refCount);
                pEntry = pFound;
                _mm_mfence();
                _InterlockedDecrement(&lock);
                continue;
            }
            if (uiCount + 1 < uiGrowThreshold) {
                if (UpgradeToWrite(uiSpins.n)) {
                    pEntry = BSResource_REntryCache_Create_ScaleformFile(this, arID);
                    arFunctor(*pEntry);
                    if (uiCapacity > 0x20 && uiTombstones > (uiCapacity >> 1)) {
                        BSResource_REntryCache_RemoveTombstones_ScaleformFile(this);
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
                if (e && e != (Entry*)&BSResource_REntryCache_deadbeef_ScaleformFile) {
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
}   // namespace ns_BSResource_REntryCache_Acquire_ScaleformFile_FileData

// @f4 0x142115050  bsresource/bsresourceentrycache.h:415
namespace ns_BSResource_REntryCache_Acquire_lambda_7706abfa {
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


namespace ScaleformFile { struct FileData; struct DBTraits {}; }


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
    void RemoveTombstones();

public:
    TEntry* Create(const ID& arID);
};

} // namespace BSResource

typedef BSResource::EntryCacheTraits<
    ScaleformFile::FileData*,
    BSResource::EntryDBTraits<ScaleformFile::DBTraits, BSResource::EntryDB<ScaleformFile::DBTraits> >::CArgs,
    BSResource::DAP,
    64> CacheTraits;

extern "C" CacheTraits::TEntry BSResource_REntryCache_deadbeef_ScaleformFile;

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

// src: PC_PDB_2019 0x142115050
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

        TEntry** ppSlot = Search(arID, &BSResource_REntryCache_deadbeef_ScaleformFile);
        if (ppSlot) {
            TEntry* pFound = *ppSlot;
            uint32_t isTombstone = (pFound == &BSResource_REntryCache_deadbeef_ScaleformFile);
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
                        RemoveTombstones();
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
                if (pOld && pOld != &BSResource_REntryCache_deadbeef_ScaleformFile) {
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
}   // namespace ns_BSResource_REntryCache_Acquire_lambda_7706abfa

// @f4 0x142115410  bscore/bstintrusiverbtree.h:45
namespace ns_BSTIntrusiveRBTree_Iterate_ScaleformFile {
namespace ScaleformFile { struct FileData {}; struct DBTraits {}; }
namespace BSResource {
template<class T> class EntryDB {};
template<class T, class D> struct EntryDBTraits { struct CArgs {}; };
template<class T, class Args> class Entry {};
template<class T1, class T2> class RHandleType {};
template<class H, unsigned int N> struct StreamerTraits {
  struct StreamRequest {
    void* m_pad00;
    void* m_pad08;
    StreamRequest* m_left;    // 0x10
    StreamRequest* m_right;   // 0x18
    void* m_pad20;
    StreamRequest* m_parent;  // 0x28 (color bit in low bit)
  };
  struct StreamRequestKey {};
  struct RBTNodeAccess {};
};
}

template<class K, class V, class A> class BSTIntrusiveRBTree {
  struct LeftRight {};
  template<class Op> static K* Iterate(K* apNode);
public:
  struct Force { static K* (*get())(K*) { return &BSTIntrusiveRBTree::Iterate<LeftRight>; } };
};

// src: PC_PDB_2019 0x142115410
template<class K, class V, class A>
template<class Op>
K* BSTIntrusiveRBTree<K, V, A>::Iterate(K* apNode)
{
    K* succ = 0;
    if (apNode)
    {
        K* right = apNode->m_right;
        if (right)
        {
            succ = right;
            K* n = right->m_left;
            while (n)
            {
                succ = n;
                n = n->m_left;
            }
        }
        else
        {
            K* p = (K*)((uintptr_t)apNode->m_parent & ~(uintptr_t)1);
            while (p && !succ)
            {
                if (p->m_left == apNode)
                    succ = p;
                else
                {
                    apNode = p;
                    p = (K*)((uintptr_t)p->m_parent & ~(uintptr_t)1);
                }
            }
        }
    }
    return succ;
}

typedef BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<ScaleformFile::FileData*, BSResource::EntryDBTraits<ScaleformFile::DBTraits, BSResource::EntryDB<ScaleformFile::DBTraits> >::CArgs>, BSResource::EntryDB<ScaleformFile::DBTraits> >, 2> ST;
typedef BSTIntrusiveRBTree<ST::StreamRequest, ST::StreamRequestKey, ST::RBTNodeAccess> TREE;

ST::StreamRequest* (*forceIter)(ST::StreamRequest*) = TREE::Force::get();
}   // namespace ns_BSTIntrusiveRBTree_Iterate_ScaleformFile

// @f4 0x142115480  bsresource/bsresourceentryqueue.h:275
namespace ns_BSResource_EntryBucketQueue_Process_ScaleformFile {
// addr: 0x140d54b60
// src: PC_PDB_2019 0x140d54b60
// src: public symbol name, PC_PDB_2019 0x140d54b60

extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);

// src: PC_PDB_2019 (BSNonReentrantSpinLock)
class LocalBSNonReentrantSpinLock
{
public:
    void Lock()
    {
        unsigned int uiSpinCount = 0;
        while (_InterlockedCompareExchange(&iLock, 1, 0) != 0)
        {
            if (uiSpinCount < 10000)
            {
                ++uiSpinCount;
                Sleep(0);
            }
            else
            {
                Sleep(1);
            }
        }
        _mm_mfence();
    }

    void Unlock()
    {
        _mm_mfence();
        _InterlockedExchange(&iLock, 0);
    }

    volatile long iLock;
};

// BSResource::Entry
struct LocalEntry
{
    uint8_t pad00[0x18];
    LocalEntry* pNext;
};

// BSResource::EntryDBBase
class LocalEntryDBBase
{
public:
    // ReleaseEntry
    void BSResource_EntryDBBase_ReleaseEntry_ScaleformFile(LocalEntry* apEntry, uint32_t auiBucket);
};

// lambda capturing the database
struct Functor
{
    LocalEntryDBBase* pDB;

    void operator()(LocalEntry* apEntry, uint32_t auiBucket) const
    {
        pDB->BSResource_EntryDBBase_ReleaseEntry_ScaleformFile(apEntry, auiBucket);
    }
};

// BSResource::EntryQueue
struct LocalEntryQueue
{
    LocalBSNonReentrantSpinLock kLock;
    LocalEntry* pHead;
    LocalEntry** ppTail;

    bool Pop(LocalEntry*& arpEntry)
    {
        kLock.Lock();
        bool bResult;
        LocalEntry* pEntry = pHead;
        if (pEntry)
        {
            arpEntry = pEntry;
            pHead = pEntry->pNext;
            pEntry->pNext = 0;
            bResult = true;
            if (!pHead)
                ppTail = &pHead;
        }
        else
            bResult = false;
        kLock.Unlock();
        return bResult;
    }
};

// BSResource::EntryBucketQueue
class LocalEntryBucketQueue
{
public:
    void BSResource_EntryBucketQueue_Process_ScaleformFile(const Functor& aFunctor);

    LocalEntryQueue kQueues[2];
    volatile long uiCurrent;
};

void LocalEntryBucketQueue::BSResource_EntryBucketQueue_Process_ScaleformFile(const Functor& aFunctor)
{
    uint32_t uiBucket;
    do
    {
        uiBucket = uiCurrent;
    } while ((uint32_t)_InterlockedCompareExchange(&uiCurrent, (uiBucket - 1) & 1, uiBucket) != uiBucket);

    LocalEntryQueue& kQueue = kQueues[uiBucket];
    LocalEntry* pEntry = 0;
    while (kQueue.Pop(pEntry))
        aFunctor(pEntry, uiBucket);
}
}   // namespace ns_BSResource_EntryBucketQueue_Process_ScaleformFile

// @f4 0x142115570  bscore/bstintrusiverbtree.h:547
namespace ns_BSTIntrusiveRBTree_RebalanceAfterRemove_ScaleformFile_FileData_2_LeftRight {
class RBNodeLocal;

extern "C" {
void __fastcall BSTIntrusiveRBTree_Rotate_ScaleformFile_FileData_2_LeftRight(RBNodeLocal** ppRoot, RBNodeLocal* pNode);
void __fastcall BSTIntrusiveRBTree_Rotate_ScaleformFile_FileData_2_RightLeft(RBNodeLocal** ppRoot, RBNodeLocal* pNode);
}

class RBNodeLocal {
public:
    uint8_t pad00[0x10];
    RBNodeLocal* pLeftChild;
    RBNodeLocal* pRightChild;
    uint64_t pad20;
    uint64_t uiParentPtrAndBlackBit;

    __forceinline bool IsBlack() const { return (uiParentPtrAndBlackBit & 1ULL) != 0; }
    __forceinline bool IsRed() const { return !(uiParentPtrAndBlackBit & 1ULL); }
    __forceinline void SetBlack() { uiParentPtrAndBlackBit |= 1ULL; }
    __forceinline void SetRed() { uiParentPtrAndBlackBit &= ~1ULL; }
    __forceinline void SetBlack(bool abBlack) {
        uiParentPtrAndBlackBit = abBlack ? (uiParentPtrAndBlackBit | 1ULL) : (uiParentPtrAndBlackBit & ~1ULL);
    }
    __forceinline RBNodeLocal* GetParent() const {
        return reinterpret_cast<RBNodeLocal*>(uiParentPtrAndBlackBit & ~1ULL);
    }
    __forceinline void SetParent(RBNodeLocal* apParent) {
        uiParentPtrAndBlackBit &= 1ULL;
        uiParentPtrAndBlackBit |= reinterpret_cast<uint64_t>(apParent);
    }
};

struct DirLR {
    static __forceinline RBNodeLocal*& Left(RBNodeLocal* n) { return n->pLeftChild; }
    static __forceinline RBNodeLocal*& Right(RBNodeLocal* n) { return n->pRightChild; }
};

struct DirRL {
    static __forceinline RBNodeLocal*& Left(RBNodeLocal* n) { return n->pRightChild; }
    static __forceinline RBNodeLocal*& Right(RBNodeLocal* n) { return n->pLeftChild; }
};

template <typename Dir>
static __forceinline void RotateInline(RBNodeLocal*& arpTreeRoot, RBNodeLocal* apNode) {
    RBNodeLocal* pPivot = Dir::Right(apNode);
    RBNodeLocal* pParent = apNode->GetParent();
    RBNodeLocal* pSub = Dir::Left(pPivot);
    Dir::Left(pPivot) = apNode;
    apNode->SetParent(pPivot);
    Dir::Right(apNode) = pSub;
    if (pSub) {
        pSub->SetParent(apNode);
    }
    if (!pParent) {
        arpTreeRoot = pPivot;
    } else if (Dir::Left(pParent) == apNode) {
        Dir::Left(pParent) = pPivot;
    } else {
        Dir::Right(pParent) = pPivot;
    }
    pPivot->SetParent(pParent);
}

// src: PC_PDB_2019 0x142115570
bool BSTIntrusiveRBTree_RebalanceAfterRemove_ScaleformFile_FileData_2_LeftRight(RBNodeLocal*& arpTreeRoot, RBNodeLocal*& arpChild, RBNodeLocal*& arpParent) {
    RBNodeLocal* pSibling = DirLR::Right(arpParent);
    if (pSibling->IsRed()) {
        pSibling->SetBlack();
        arpParent->SetRed();
        RotateInline<DirLR>(arpTreeRoot, arpParent);
        pSibling = DirLR::Right(arpParent);
    }
    RBNodeLocal* pNear = DirLR::Left(pSibling);
    RBNodeLocal* pFar = DirLR::Right(pSibling);
    bool bDone = false;
    if ((!pNear || pNear->IsBlack()) && (!pFar || pFar->IsBlack())) {
        pSibling->SetRed();
        arpChild = arpParent;
        arpParent = arpParent->GetParent();
    } else {
        if (!pFar || pFar->IsBlack()) {
            pNear->SetBlack();
            pSibling->SetBlack(false);
            BSTIntrusiveRBTree_Rotate_ScaleformFile_FileData_2_RightLeft(&arpTreeRoot, pSibling);
            pSibling = DirLR::Right(arpParent);
        }
        pSibling->SetBlack(arpParent->IsBlack());
        arpParent->SetBlack();
        if (DirLR::Right(pSibling)) {
            DirLR::Right(pSibling)->SetBlack();
        }
        BSTIntrusiveRBTree_Rotate_ScaleformFile_FileData_2_LeftRight(&arpTreeRoot, arpParent);
        bDone = true;
    }
    return bDone;
}
}   // namespace ns_BSTIntrusiveRBTree_RebalanceAfterRemove_ScaleformFile_FileData_2_LeftRight

// @f4 0x1421156b0  bscore/bstintrusiverbtree.h:547
namespace ns_BSTIntrusiveRBTree_RebalanceAfterRemove_ScaleformFile_FileData_2_RightLeft {
class RBNodeLocal;

extern "C" {
void __fastcall BSTIntrusiveRBTree_Rotate_ScaleformFile_FileData_2_RightLeft(RBNodeLocal** ppRoot, RBNodeLocal* pNode);
void __fastcall BSTIntrusiveRBTree_Rotate_ScaleformFile_FileData_2_LeftRight(RBNodeLocal** ppRoot, RBNodeLocal* pNode);
}

class RBNodeLocal {
public:
    uint8_t pad00[0x10];
    RBNodeLocal* pLeftChild;
    RBNodeLocal* pRightChild;
    uint64_t pad20;
    uint64_t uiParentPtrAndBlackBit;

    __forceinline bool IsBlack() const { return (uiParentPtrAndBlackBit & 1ULL) != 0; }
    __forceinline bool IsRed() const { return !(uiParentPtrAndBlackBit & 1ULL); }
    __forceinline void SetBlack() { uiParentPtrAndBlackBit |= 1ULL; }
    __forceinline void SetRed() { uiParentPtrAndBlackBit &= ~1ULL; }
    __forceinline void SetBlack(bool abBlack) {
        uiParentPtrAndBlackBit = abBlack ? (uiParentPtrAndBlackBit | 1ULL) : (uiParentPtrAndBlackBit & ~1ULL);
    }
    __forceinline RBNodeLocal* GetParent() const {
        return reinterpret_cast<RBNodeLocal*>(uiParentPtrAndBlackBit & ~1ULL);
    }
    __forceinline void SetParent(RBNodeLocal* apParent) {
        uiParentPtrAndBlackBit &= 1ULL;
        uiParentPtrAndBlackBit |= reinterpret_cast<uint64_t>(apParent);
    }
};

struct DirLR {
    static __forceinline RBNodeLocal*& Left(RBNodeLocal* n) { return n->pLeftChild; }
    static __forceinline RBNodeLocal*& Right(RBNodeLocal* n) { return n->pRightChild; }
};

struct DirRL {
    static __forceinline RBNodeLocal*& Left(RBNodeLocal* n) { return n->pRightChild; }
    static __forceinline RBNodeLocal*& Right(RBNodeLocal* n) { return n->pLeftChild; }
};

template <typename Dir>
static __forceinline void RotateInline(RBNodeLocal*& arpTreeRoot, RBNodeLocal* apNode) {
    RBNodeLocal* pPivot = Dir::Right(apNode);
    RBNodeLocal* pParent = apNode->GetParent();
    RBNodeLocal* pSub = Dir::Left(pPivot);
    Dir::Left(pPivot) = apNode;
    apNode->SetParent(pPivot);
    Dir::Right(apNode) = pSub;
    if (pSub) {
        pSub->SetParent(apNode);
    }
    if (!pParent) {
        arpTreeRoot = pPivot;
    } else if (Dir::Left(pParent) == apNode) {
        Dir::Left(pParent) = pPivot;
    } else {
        Dir::Right(pParent) = pPivot;
    }
    pPivot->SetParent(pParent);
}

// src: PC_PDB_2019 0x1421156b0
bool BSTIntrusiveRBTree_RebalanceAfterRemove_ScaleformFile_FileData_2_RightLeft(RBNodeLocal*& arpTreeRoot, RBNodeLocal*& arpChild, RBNodeLocal*& arpParent) {
    RBNodeLocal* pSibling = DirRL::Right(arpParent);
    if (pSibling->IsRed()) {
        pSibling->SetBlack();
        arpParent->SetRed();
        RotateInline<DirRL>(arpTreeRoot, arpParent);
        pSibling = DirRL::Right(arpParent);
    }
    RBNodeLocal* pNear = DirRL::Left(pSibling);
    RBNodeLocal* pFar = DirRL::Right(pSibling);
    bool bDone = false;
    if ((!pNear || pNear->IsBlack()) && (!pFar || pFar->IsBlack())) {
        pSibling->SetRed();
        arpChild = arpParent;
        arpParent = arpParent->GetParent();
    } else {
        if (!pFar || pFar->IsBlack()) {
            pNear->SetBlack();
            pSibling->SetBlack(false);
            BSTIntrusiveRBTree_Rotate_ScaleformFile_FileData_2_LeftRight(&arpTreeRoot, pSibling);
            pSibling = DirRL::Right(arpParent);
        }
        pSibling->SetBlack(arpParent->IsBlack());
        arpParent->SetBlack();
        if (DirRL::Right(pSibling)) {
            DirRL::Right(pSibling)->SetBlack();
        }
        BSTIntrusiveRBTree_Rotate_ScaleformFile_FileData_2_RightLeft(&arpTreeRoot, arpParent);
        bDone = true;
    }
    return bDone;
}
}   // namespace ns_BSTIntrusiveRBTree_RebalanceAfterRemove_ScaleformFile_FileData_2_RightLeft

// @f4 0x1421157f0  bscore/bstintrusiverbtree.h:491
namespace ns_BSTIntrusiveRBTree_ResolveInsertUpwards_ScaleformFile_FileData_2_LeftRight {
// src: PC_PDB_2019 0x1421157f0

struct RBNode {
    uint8_t unk00[0x10];
    RBNode* left;
    RBNode* right;
    uint8_t unk20[8];
    union {
        uint64_t parentAndColor;
        uint8_t colorBit : 1;
    };

    inline RBNode* parent() const {
        return (RBNode*)(parentAndColor & ~1ULL);
    }
    inline void setParent(RBNode* p) {
        parentAndColor = (parentAndColor & 1ULL) | (uint64_t)p;
    }
    inline bool isBlack() const {
        return colorBit;
    }
    inline bool isRed() const {
        return ((~(uint8_t)parentAndColor) & 1) != 0;
    }
    inline void setBlack() {
        parentAndColor |= 1ULL;
    }
    inline void setRed() {
        parentAndColor &= ~1ULL;
    }
};

bool target(RBNode** arpTreeRoot, RBNode** apNode, RBNode** apParent, RBNode* apGrandparent) {
    RBNode* uncle = apGrandparent->right;
    if (uncle && uncle->isRed()) {
        (*apParent)->setBlack();
        uncle->setBlack();
        RBNode* ggp = apGrandparent->parent();
        *apParent = ggp;
        if (!ggp) {
            return true;
        }
        *apNode = apGrandparent;
        apGrandparent->setRed();
        return (*apParent)->isBlack();
    }

    RBNode* p = *apParent;
    RBNode* r = p->right;
    if (*apNode == r) {
        RBNode* rl = r->left;
        RBNode* pParent = p->parent();
        r->left = p;
        p->setParent(r);
        p->right = rl;
        if (rl) {
            rl->setParent(p);
        }
        if (!pParent) {
            *arpTreeRoot = r;
        } else if (pParent->left == p) {
            pParent->left = r;
        } else {
            pParent->right = r;
        }
        r->setParent(pParent);
        RBNode* oldCur = *apNode;
        RBNode* oldPar = *apParent;
        *apParent = oldCur;
        *apNode = oldPar;
    }

    (*apParent)->setBlack();
    uint64_t rawGgp = apGrandparent->parentAndColor & ~1ULL;
    apGrandparent->parentAndColor = rawGgp;
    RBNode* gpLeft = apGrandparent->left;
    RBNode* gpLeftRight = gpLeft->right;
    gpLeft->right = apGrandparent;
    apGrandparent->setParent(gpLeft);
    RBNode* ggp = (RBNode*)(rawGgp & ~1ULL);
    apGrandparent->left = gpLeftRight;
    if (gpLeftRight) {
        gpLeftRight->setParent(apGrandparent);
    }
    if (!ggp) {
        *arpTreeRoot = gpLeft;
    } else if (ggp->right == apGrandparent) {
        ggp->right = gpLeft;
    } else {
        ggp->left = gpLeft;
    }
    gpLeft->setParent(ggp);
    return true;
}
}   // namespace ns_BSTIntrusiveRBTree_ResolveInsertUpwards_ScaleformFile_FileData_2_LeftRight

// @f4 0x142115940  bscore/bstintrusiverbtree.h:491
namespace ns_BSTIntrusiveRBTree_ResolveInsertUpwards_ScaleformFile_FileData_2_RightLeft {
// src: PC_PDB_2019 0x142115940

struct RBNode {
    uint8_t unk00[0x10];
    RBNode* left;
    RBNode* right;
    uint8_t unk20[8];
    union {
        uint64_t parentAndColor;
        uint8_t colorBit : 1;
    };

    inline RBNode* parent() const {
        return (RBNode*)(parentAndColor & ~1ULL);
    }
    inline void setParent(RBNode* p) {
        parentAndColor = (parentAndColor & 1ULL) | (uint64_t)p;
    }
    inline bool isBlack() const {
        return colorBit;
    }
    inline bool isRed() const {
        return ((~(uint8_t)parentAndColor) & 1) != 0;
    }
    inline void setBlack() {
        parentAndColor |= 1ULL;
    }
    inline void setRed() {
        parentAndColor &= ~1ULL;
    }
};

bool target(RBNode** arpTreeRoot, RBNode** apNode, RBNode** apParent, RBNode* apGrandparent) {
    RBNode* uncle = apGrandparent->left;
    if (uncle && uncle->isRed()) {
        (*apParent)->setBlack();
        uncle->setBlack();
        RBNode* ggp = apGrandparent->parent();
        *apParent = ggp;
        if (!ggp) {
            return true;
        }
        *apNode = apGrandparent;
        apGrandparent->setRed();
        return (*apParent)->isBlack();
    }

    RBNode* p = *apParent;
    RBNode* l = p->left;
    if (*apNode == l) {
        RBNode* lr = l->right;
        RBNode* pParent = p->parent();
        l->right = p;
        p->setParent(l);
        p->left = lr;
        if (lr) {
            lr->setParent(p);
        }
        if (!pParent) {
            *arpTreeRoot = l;
        } else if (pParent->right == p) {
            pParent->right = l;
        } else {
            pParent->left = l;
        }
        l->setParent(pParent);
        RBNode* oldCur = *apNode;
        RBNode* oldPar = *apParent;
        *apParent = oldCur;
        *apNode = oldPar;
    }

    (*apParent)->setBlack();
    uint64_t rawGgp = apGrandparent->parentAndColor & ~1ULL;
    apGrandparent->parentAndColor = rawGgp;
    RBNode* gpRight = apGrandparent->right;
    RBNode* gpRightLeft = gpRight->left;
    gpRight->left = apGrandparent;
    apGrandparent->setParent(gpRight);
    RBNode* ggp = (RBNode*)(rawGgp & ~1ULL);
    apGrandparent->right = gpRightLeft;
    if (gpRightLeft) {
        gpRightLeft->setParent(apGrandparent);
    }
    if (!ggp) {
        *arpTreeRoot = gpRight;
    } else if (ggp->left == apGrandparent) {
        ggp->left = gpRight;
    } else {
        ggp->right = gpRight;
    }
    gpRight->setParent(ggp);
    return true;
}
}   // namespace ns_BSTIntrusiveRBTree_ResolveInsertUpwards_ScaleformFile_FileData_2_RightLeft

// @f4 0x142115a90  bscore/bstintrusiverbtree.h:436
namespace ns_BSTIntrusiveRBTree_Rotate_ScaleformFile_FileData_2_LeftRight {
// src: PC_PDB_2019 0x142115a90
// Right rotation of a red-black tree about a_node: the parent pointer shares its word with the colour bit (bit 0).
struct TreeNode
{
	void* pChange;
	void* RefCount;
	TreeNode* right;
	TreeNode* left;
	void* pParent;
	uintptr_t parentAndColor;

	TreeNode* GetParent() const { return reinterpret_cast<TreeNode*>(parentAndColor & ~static_cast<uintptr_t>(1)); }
	void SetParent(TreeNode* a_parent)
	{
		parentAndColor &= 1;
		parentAndColor |= reinterpret_cast<uintptr_t>(a_parent);
	}
};

struct Tree
{
	TreeNode* root;

	void BSTIntrusiveRBTree_Rotate_ScaleformFile_FileData_2_LeftRight(TreeNode* a_node);
};

void Tree::BSTIntrusiveRBTree_Rotate_ScaleformFile_FileData_2_LeftRight(TreeNode* apNode)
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
}   // namespace ns_BSTIntrusiveRBTree_Rotate_ScaleformFile_FileData_2_LeftRight

// @f4 0x142115b00  bscore/bstintrusiverbtree.h:436
namespace ns_BSTIntrusiveRBTree_Rotate_ScaleformFile_FileData_2_RightLeft {
struct StreamRequestNode
{
    int unk00;                    // 0x00
    int unk04;                    // 0x04
    int unk08;                    // 0x08
    int unk0c;                    // 0x0c
    StreamRequestNode* m_right;   // 0x10
    StreamRequestNode* m_left;    // 0x18
    int unk20;                    // 0x20
    int unk24;                    // 0x24
    StreamRequestNode* m_parent;  // 0x28
};

// src: PC_PDB_2019 0x142115b00 (BSTIntrusiveRBTree Rotate RightLeft)
void BSTIntrusiveRBTree_Rotate_ScaleformFile_FileData_2_RightLeft(StreamRequestNode** arpTreeRoot, StreamRequestNode* apNode)
{
    StreamRequestNode* pRight = apNode->m_right;
    StreamRequestNode* pParent = (StreamRequestNode*)((unsigned __int64)apNode->m_parent & ~(unsigned __int64)1);
    StreamRequestNode* pLeft = pRight->m_left;

    pRight->m_left = apNode;
    apNode->m_parent = (StreamRequestNode*)(((unsigned __int64)apNode->m_parent & 1) | (unsigned __int64)pRight);
    apNode->m_right = pLeft;

    if (pLeft)
    {
        pLeft->m_parent = (StreamRequestNode*)(((unsigned __int64)pLeft->m_parent & 1) | (unsigned __int64)apNode);
    }

    if (pParent == 0)
    {
        *arpTreeRoot = pRight;
    }
    else if (pParent->m_left == apNode)
    {
        pParent->m_left = pRight;
    }
    else
    {
        pParent->m_right = pRight;
    }

    pRight->m_parent = (StreamRequestNode*)(((unsigned __int64)pRight->m_parent & 1) | (unsigned __int64)pParent);
}
}   // namespace ns_BSTIntrusiveRBTree_Rotate_ScaleformFile_FileData_2_RightLeft

// @f4 0x142115ca0  bscore/BSTObjectArena.h:145
namespace ns_BSTObjectArena_ctor_ScaleformFile {
extern void BSTObjectArenaScrapAllocBase_ctor(void);

int64_t BSTObjectArena_ctor_ScaleformFile(int64_t self)
{
  BSTObjectArenaScrapAllocBase_ctor();
  *(uint64_t *)(self + 0x18) = 0;
  *(uint64_t *)(self + 0x20) = 0;
  *(uint64_t *)(self + 8) = 0;
  *(uint64_t **)(self + 0x10) = (uint64_t *)(self + 8);
  *(uint64_t *)(self + 0x28) = 0;
  *(uint64_t *)(self + 0x30) = 0;
  *(uint32_t *)(self + 0x38) = 0;
  return self;
}
}   // namespace ns_BSTObjectArena_ctor_ScaleformFile

// @f4 0x142115d50  bsresource/bsresourceentry.h:140
namespace ns_BSResource_Entry_ctor_ScaleformFile {
struct Object;

struct Object
{
    uint8_t pad0[0x18];
    void* m18; // +0x18
    void* m20; // +0x20
    int m28; // +0x28
};

void BSResource_EntryBase_ctor_BSResourceEntryDB(void*);

void* BSResource_Entry_ctor_ScaleformFile(Object* apArg1)
{
    BSResource_EntryBase_ctor_BSResourceEntryDB(apArg1);
    apArg1->m18 = 0;
    apArg1->m20 = 0;
    apArg1->m28 = 0;
    return apArg1;
}
}   // namespace ns_BSResource_Entry_ctor_ScaleformFile

// @f4 0x142115db0  bsresource/BSResourceEntryDB.h:1385
namespace ns_BSResource_EntryDB_ScaleformFile_DBTraits_ctor {
extern const void* const BSResource_EntryDB_ScaleformFile_DBTraits_vftable[];

struct FileEntryDB
{
    const void* const* vtable;
    uint8_t unk08[0xf8];
    uint64_t unk100;
    uint8_t unk108[0x8f8];
    uint64_t unkA00;
};

extern FileEntryDB* BSTSingletonSDMBase_pinstanceS_ScaleformFile;

void BSResource_IEntryDB_ctor(FileEntryDB* object);
void BSResource_EntryDBBase_ctor_ScaleformFile(void* object);

FileEntryDB* BSResource_EntryDB_ScaleformFile_DBTraits_ctor(FileEntryDB* object)
{
    BSResource_IEntryDB_ctor(object);
    BSResource_EntryDBBase_ctor_ScaleformFile(&object->unk100);
    uint64_t* tail = &object->unkA00;
    BSTSingletonSDMBase_pinstanceS_ScaleformFile = tail ? (FileEntryDB*)((uint8_t*)tail - 0xa00) : 0;
    object->vtable = BSResource_EntryDB_ScaleformFile_DBTraits_vftable;
    return object;
}
}   // namespace ns_BSResource_EntryDB_ScaleformFile_DBTraits_ctor

// @f4 0x142115e20  bsresource/BSResourceEntryDB.h:486
namespace ns_BSResource_EntryDBBase_ctor_ScaleformFile {
class ScaleformFile {public:struct FileData;struct DBTraits {};};
template<class T> struct BSTAtomicValue {T Value; BSTAtomicValue(T value):Value(value) {} operator T()const{return Value;} };
struct BSNonReentrantSpinLock {unsigned int value;BSNonReentrantSpinLock():value(0){}};
namespace BSResource {
class Location;
struct EntryDBBaseUtil {Location* pRootLocation;unsigned int ResourcePriorityBase;bool bAllowDeadLoadSkipping;EntryDBBaseUtil():pRootLocation(0),ResourcePriorityBase(8),bAllowDeadLoadSkipping(false){}};
template<class T> class EntryDB;
template<class T,class DB> struct EntryDBTraits {struct CArgs;};
template<class T,class Args> class Entry;
template<class E,class DB> class RHandleType;
struct DAP {static void* Allocate(unsigned int);};
template<class T,class Args,class Alloc,unsigned int Count> struct EntryCacheTraits {typedef Entry<T,Args> EntryType;};
template<class Traits> class __declspec(align(128)) REntryCache {
public:
// bsresource/bsresourceentrycache.h:64 PC_PDB_2019 measured Ctrl type
 BSTAtomicValue<volatile unsigned int> Ctrl;typename Traits::EntryType** ppTable;unsigned int TableSize,TombstoneCount,Active,MaxActive,Misses;
 REntryCache():Ctrl(0) { ppTable=static_cast<typename Traits::EntryType**>(DAP::Allocate(64*sizeof(void*)));TableSize=64;TombstoneCount=0;Active=0;MaxActive=16;Misses=0;std::memset(ppTable,0,64*sizeof(void*));}
};
template<class Handle,unsigned int N> class __declspec(align(128)) Streamer {unsigned char storage[1920];public:Streamer();};
template<class E> struct EntryQueue {BSNonReentrantSpinLock Lock;E* pHead;E** ppTail;EntryQueue():pHead(0),ppTail(&pHead){}};
template<class E,unsigned int N> struct EntryBucketQueue {EntryQueue<E> Buckets[N];/* bsresource/bsresourceentryqueue.h:228 PC_PDB_2019 */ volatile unsigned int uiStep;EntryBucketQueue() {uiStep=0;} ~EntryBucketQueue();};
template<class Traits> struct EntryDBBase;
template<class T,class DB> struct __declspec(align(128)) EntryDBBase<EntryDBTraits<T,DB>>:EntryDBBaseUtil,T {
 typedef typename EntryDBTraits<T,DB>::CArgs Args;
 REntryCache<EntryCacheTraits<ScaleformFile::FileData*,Args,DAP,64>> ECache;
 Streamer<RHandleType<Entry<ScaleformFile::FileData*,Args>,DB>,2> EStreamer;
 EntryBucketQueue<Entry<ScaleformFile::FileData*,Args>,2> ReleaseQueue;
 EntryDBBase();
};
// src: PC_PDB_2019 0x142115e20
template<> EntryDBBase<EntryDBTraits<ScaleformFile::DBTraits,EntryDB<ScaleformFile::DBTraits>>>::EntryDBBase() {}
}

}   // namespace ns_BSResource_EntryDBBase_ctor_ScaleformFile

// @f4 0x142115f00
void BSTLocklessQueue_ObjQueueBase_ctor_ScaleformFile(void*);

void* BSTLocklessQueue_ObjMultiProdCons_ctor_ScaleformFile(void* apArg1)
{
    BSTLocklessQueue_ObjQueueBase_ctor_ScaleformFile(apArg1);
    return apArg1;
}

// @f4 0x142115f20  bscore/bstlocklessqueue.h:386
namespace ns_BSTLocklessQueue_ObjQueueBase_ctor_ScaleformFile {
namespace ScaleformFile {
struct FileData;
struct DBTraits;
}  // namespace ScaleformFile
namespace BSResource {
template <class Traits>
class EntryDB;
template <class Traits, class DB>
struct EntryDBTraits {
    struct CArgs;
};
template <class Data, class Args>
class Entry;
template <class E, class DB>
class RHandleType;
template <class Handle, uint32_t N>
struct StreamerTraits {
    struct StreamRequest {
        StreamRequest() {
            KeyHigh = ~0ULL;
            KeyLow = ~0ULL;
            pLeft = 0;
            pRight = 0;
            ppRoot = 0;
            ParentAndBlack = 0;
            ppTableSlot = 0;
            pEntry = 0;
        }
        uint64_t KeyHigh;
        uint64_t KeyLow;
        StreamRequest* pLeft;
        StreamRequest* pRight;
        StreamRequest** ppRoot;
        uint64_t ParentAndBlack;
        StreamRequest** ppTableSlot;
        void* pEntry;
    };
};
}  // namespace BSResource
namespace BSTLocklessQueue {

template <class T, uint32_t CAPACITY, uint32_t UNKNOWN>
class PtrMultiProdCons {
public:
    PtrMultiProdCons() {
        memset(QueueA, 0, sizeof(QueueA));
        uiQueueStart = 0;
        uiQueueEnd = 0;
        uiQueueFetched = 0;
        uiQueueAlloced = 0;
    }
    void Add(T* apObj);

    T* QueueA[CAPACITY];
    __declspec(align(128)) volatile uint32_t uiQueueStart;
    __declspec(align(128)) volatile uint32_t uiQueueFetched;
    __declspec(align(128)) volatile uint32_t uiQueueEnd;
    __declspec(align(128)) volatile uint32_t uiQueueAlloced;
};

template <class T, uint32_t CAPACITY>
class PtrSingleProdCons {
public:
    PtrSingleProdCons() {
        memset(QueueA, 0, sizeof(QueueA));
        uiQueueStart = 0;
        uiQueueEnd = 0;
    }
    void Add(T* apObj);

    T* QueueA[CAPACITY];
    __declspec(align(128)) volatile uint32_t uiQueueStart;
    __declspec(align(128)) volatile uint32_t uiQueueEnd;
};

template <class QueueContainer, class T, uint32_t COUNT, uint32_t UNKNOWN>
class ObjQueueBase {
private:
    ObjQueueBase();

public:
    T ObjectA[COUNT];
    QueueContainer Queued;
    QueueContainer Free;
};

// src: PC_PDB_2019 0x142115f20
template <>
ObjQueueBase<
    PtrMultiProdCons<BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<ScaleformFile::FileData*, BSResource::EntryDBTraits<ScaleformFile::DBTraits, BSResource::EntryDB<ScaleformFile::DBTraits> >::CArgs>, BSResource::EntryDB<ScaleformFile::DBTraits> >, 2>::StreamRequest, 4, 0>,
    BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<ScaleformFile::FileData*, BSResource::EntryDBTraits<ScaleformFile::DBTraits, BSResource::EntryDB<ScaleformFile::DBTraits> >::CArgs>, BSResource::EntryDB<ScaleformFile::DBTraits> >, 2>::StreamRequest,
    2,
    0>::ObjQueueBase() {
    for (uint32_t i = 0; i < 2; ++i) {
        Free.Add(&ObjectA[i]);
    }
}

}  // namespace BSTLocklessQueue
}   // namespace ns_BSTLocklessQueue_ObjQueueBase_ctor_ScaleformFile

// @f4 0x142116170  bsresource/bsresourceentrycache.h:341
namespace ns_BSResource_REntryCache_ctor_ScaleformFile {
namespace ScaleformFile
{
    struct FileData;
    struct DBTraits;
}

namespace BSResource
{
    struct DAP
    {
        static void* Allocate(unsigned int aSize);
    };

    template <class T>
    class EntryDB
    {
    };

    template <class T, class U>
    struct EntryDBTraits
    {
        struct CArgs
        {
        };
    };

    template <class TData, class TArgs, class TAlloc, unsigned int N>
    struct EntryCacheTraits
    {
    };

    struct CacheLock
    {
        volatile uint32_t lockWord;
        uint32_t operator=(const CacheLock& other)
        {
            lockWord = other.lockWord;
            return lockWord;
        }
    };

    template <class TTraits>
    class REntryCache
    {
    public:
        CacheLock m_lock;
        uint32_t m_pad04;
        void* m_entries;
        uint32_t m_capacity;
        uint32_t m_used;
        uint32_t m_freeCount;
        uint32_t m_bucketCount;
        uint32_t m_bucketMask;

        REntryCache();
    };

    // src: PC_PDB_2019 0x142116170
    template <>
    REntryCache<EntryCacheTraits<ScaleformFile::FileData*, EntryDBTraits<ScaleformFile::DBTraits, EntryDB<ScaleformFile::DBTraits> >::CArgs, DAP, 64> >::REntryCache()
    {
        CacheLock zero = { 0 };
        m_lock = zero;
        void* entries = DAP::Allocate(0x200);
        m_capacity = 0x40;
        m_used = 0;
        m_freeCount = 0;
        m_entries = entries;
        m_bucketCount = 0x10;
        m_bucketMask = 0;
        memset(entries, 0, 0x200);
    }
}
}   // namespace ns_BSResource_REntryCache_ctor_ScaleformFile

// @f4 0x142116320  bsmenu/BSScaleformFileOpener.cpp:67
namespace ns_ScaleformFile_DBTraits_ArgsType_ctor_char {
void BSFixedString_ctor_char(void*);

void* ScaleformFile_DBTraits_ArgsType_ctor_char(void* apArg1)
{
    BSFixedString_ctor_char(apArg1);
    return apArg1;
}
}   // namespace ns_ScaleformFile_DBTraits_ArgsType_ctor_char

// @f4 0x142116340  bsmenu/BSScaleformFileOpener.cpp:62
namespace ns_ScaleformFile_DBTraits_ArgsType_ctor_BSScaleformFileOpener {
void BSFixedString_ctor(void*);

void* ScaleformFile_DBTraits_ArgsType_ctor_BSScaleformFileOpener(void* apArg1)
{
    BSFixedString_ctor(apArg1);
    return apArg1;
}
}   // namespace ns_ScaleformFile_DBTraits_ArgsType_ctor_BSScaleformFileOpener

// @f4 0x142116360  bsresource/BSResourceEntryDB.h:432
namespace ns_BSResource_EntryDBTraits_CArgs_ctor_ScaleformFile {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void BSFixedString_ctor(void*);

void* BSResource_EntryDBTraits_CArgs_ctor_ScaleformFile(Object* apArg1)
{
    BSFixedString_ctor(apArg1);
    BSFixedString_ctor(&apArg1->m8);
    return apArg1;
}
}   // namespace ns_BSResource_EntryDBTraits_CArgs_ctor_ScaleformFile

// @f4 0x1421163a0  bsmenu/BSScaleformFileOpener.cpp:32
namespace ns_ScaleformFile_FileData_ctor {
struct FileData;

struct FileData
{
    int m0; // +0x0
    uint8_t pad4[0x4];
    unsigned char m8; // +0x8
};

void BSFixedString_ctor_2(void*, void*, void*);

FileData* ScaleformFile_FileData_ctor(FileData* apArg1, unsigned int auiFileSize, void* arTextName)
{
    apArg1->m0 = auiFileSize;
    BSFixedString_ctor_2(&apArg1->m8, arTextName, arTextName);
    return apArg1;
}
}   // namespace ns_ScaleformFile_FileData_ctor

// @f4 0x1421164e0  bsmenu/BSScaleformFileOpener.cpp:128
namespace ns_ScaleformFile_MemoryFile_ctor {
extern "C" {
char* BSFixedString_QString(void* str);
void Scaleform_MemoryFile_ctor_char(void* self, const char* name, const unsigned char* data, int size);
extern char ScaleformFile_MemoryFile_vftable;
}

struct EntryInfo
{
    int count;
    int reserved;
    char name[8];
    unsigned char data[1];
};

struct HandleNode
{
    char pad[0x20];
    EntryInfo* info;
};

struct Handle
{
    HandleNode* node;
};

struct MemoryFile
{
    void* vptr;
    char base[0x28];
    HandleNode* handle;
};

MemoryFile* ScaleformFile_MemoryFile_ctor(MemoryFile* self, Handle* arHandle)
{
    HandleNode* node = arHandle->node;
    EntryInfo* info = node->info;
    const unsigned char* data;
    if (info->count != 0)
        data = (const unsigned char*)info + 0x10;
    else
        data = 0;
    char* name = BSFixedString_QString(info->name);
    Scaleform_MemoryFile_ctor_char(self, name, data, node->info->count);
    self->vptr = &ScaleformFile_MemoryFile_vftable;
    HandleNode* moved = arHandle->node;
    arHandle->node = 0;
    self->handle = moved;
    return self;
}
}   // namespace ns_ScaleformFile_MemoryFile_ctor

// @f4 0x1421165d0  bscore/BSTObjectArena.h:149
namespace ns_BSTObjectArena_dtor_ScaleformFile {
extern "C" void BSTObjectArenaScrapAlloc_Deallocate(void* alloc, void* page);
extern "C" void BSTObjectArenaScrapAllocBase_dtor(void* q);

struct Page {
    uint64_t items[128];
    Page* next;
};

struct Arena {
    void* alloc;
    Page* head;
    Page** tailNext;
    Page* tail;
    Page* freeList;
    uint64_t* headPtr;
    uint64_t* curItem;
    uint32_t count;

    void PopFrontPage(Page* cur, Page* next) {
        if (cur == tail) {
            headPtr = NULL;
            curItem = NULL;
            tailNext = &head;
            tail = NULL;
        } else {
            curItem = next->items;
        }
        BSTObjectArenaScrapAlloc_Deallocate(this, cur);
        head = next;
    }

    ~Arena();
};

// Drains remaining uint64 items and releases active and free-list pages.
// src: PC_PDB_2019 0x1421165d0
Arena::~Arena() {
    while (count != 0) {
        Page* cur = head;
        ++curItem;
        if (curItem >= &cur->items[128]) {
            PopFrontPage(cur, cur->next);
        }
        --count;
    }
    while (head != NULL) {
        PopFrontPage(head, head->next);
    }
    tail = NULL;
    headPtr = NULL;
    curItem = NULL;
    tailNext = &head;
    while (freeList != NULL) {
        Page* next = freeList->next;
        BSTObjectArenaScrapAlloc_Deallocate(this, freeList);
        freeList = next;
    }
    BSTObjectArenaScrapAllocBase_dtor(this);
}
}   // namespace ns_BSTObjectArena_dtor_ScaleformFile

// @f4 0x142116740  bsresource/BSResourceEntryDB.h:1388
namespace ns_BSResource_EntryDB_ScaleformFile_DBTraits_dtor {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    void* m0;
    uint8_t pad8[0xf8];
    unsigned char m100;
};

struct Object2
{
    uint8_t pad0[0x880];
    unsigned char m880;
};

struct Object3
{
    uint8_t pad0[0x80];
    unsigned char m80;
    uint8_t pad81[0x7];
    void* m88;
    uint8_t pad90[0x690];
    unsigned char m720;
};

struct Object4
{
    void* m0;
    void* m8;
};

extern __int64 BSTSingletonSDMBase_pinstanceS_ScaleformFile;
extern unsigned char BSResource_EntryDB_ScaleformFile_DBTraits_vftable[];
void BSFixedString_dtor(void*);
void BSResource_IEntryDB_dtor(Object*);
void BSResource_DAP_Deallocate(void*);
void BSResource_EntryBucketQueue_Process_ScaleformFile(void*, void*);
void BSResource_REntryCache_Clear_ScaleformFile(void*);
void BSResource_EntryDBBase_EmptyLoadQueue_ScaleformFile(void*);

void BSResource_EntryDB_ScaleformFile_DBTraits_dtor(Object* apArg1)
{
    apArg1->m0 = BSResource_EntryDB_ScaleformFile_DBTraits_vftable;
    BSResource_EntryDBBase_EmptyLoadQueue_ScaleformFile(&apArg1->m100);
    Object3* sub2 = (Object3*)&apArg1->m100;
    __int64 cur;
    {
        void* tmp;
        tmp = sub2;
        cur = 2;
        do
        {
            Object2* sub = (Object2*)sub2;
            BSResource_EntryBucketQueue_Process_ScaleformFile(&sub->m880, &tmp);
            cur = cur - 1;
        } while ((cur) != 0);
    }
    BSTSingletonSDMBase_pinstanceS_ScaleformFile = cur;
    Object4* cur2 = (Object4*)&sub2->m720;
    int cur3 = 1;
    do
    {
        --cur2;
        BSFixedString_dtor(&cur2->m8);
        BSFixedString_dtor(cur2);
        cur3 = cur3 - 1;
    } while ((cur3) >= 0);
    BSResource_REntryCache_Clear_ScaleformFile(&sub2->m80);
    BSResource_DAP_Deallocate(sub2->m88);
    BSResource_IEntryDB_dtor(apArg1);
}
}   // namespace ns_BSResource_EntryDB_ScaleformFile_DBTraits_dtor

// @f4 0x142116800  bsresource/BSResourceEntryDB.h:488
namespace ns_BSResource_EntryDBBase_dtor_ScaleformFile {
struct StringPair;

struct FixedStringHandle;
void BSFixedString_dtor(StringPair*);
void BSResource_REntryCache_Clear_ScaleformFile(void* obj);
void BSResource_DAP_Deallocate(void* ptr);

struct Object {
    uint8_t unk000[0x80];
    uint8_t unk080[0x08];
    void* unk088;
    uint8_t unk090[0x690];
    uint8_t unk720[0x10];
};

void BSResource_EntryDBBase_dtor_ScaleformFile(Object* self)
{
    char* cursor = (char*)self + 0x720;
    int i = 1;
    do {
        cursor -= 0x10;
        BSFixedString_dtor((StringPair*)((FixedStringHandle*)(cursor + 8)));
        BSFixedString_dtor((StringPair*)(cursor));
        --i;
    } while (i >= 0);
    BSResource_REntryCache_Clear_ScaleformFile((char*)self + 0x80);
    BSResource_DAP_Deallocate(self->unk088);
}
}   // namespace ns_BSResource_EntryDBBase_dtor_ScaleformFile

// @f4 0x142116890  bsresource/bsresourceentrycache.h:346
namespace ns_BSResource_REntryCache_dtor_ScaleformFile {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    void* m8; // +0x8
};

void BSResource_DAP_Deallocate(void*);
void BSResource_REntryCache_Clear_ScaleformFile(void*);

void BSResource_REntryCache_dtor_ScaleformFile(Object* apArg1)
{
    BSResource_REntryCache_Clear_ScaleformFile(apArg1);
    BSResource_DAP_Deallocate(apArg1->m8);
}
}   // namespace ns_BSResource_REntryCache_dtor_ScaleformFile

// @f4 0x1421168b0  bsresource/BSResourceEntryDB.h:351
namespace ns_BSResource_RHandleType_dtor_ScaleformFile {
extern "C" bool BSResource_EntryDBBaseUtil_ReleaseEntryAction(EntryNode* apEntry);
extern "C" void BSResource_EntryQueue_Push_ScaleformFile(void* apQueue, EntryNode* apEntry);

struct QueueSlot {
    EntryNode* pHead;
    EntryNode** ppTail;
    uint64_t uiLock;

    void Push(EntryNode* apEntry) {
        BSResource_EntryQueue_Push_ScaleformFile(this, apEntry);
    }
};

struct BucketQueue {
    QueueSlot Buckets[2];
    volatile uint32_t uiStep;

    __forceinline void Push(EntryNode* apEntry) {
        uint32_t s = uiStep + (2U - 1U);
        Buckets[s & (2U - 1U)].Push(apEntry);
    }
};

struct EntryDBMgr {
    uint64_t aHeader[304];
    BucketQueue ReleaseQueue;
};

extern "C" EntryDBMgr* BSTSingletonSDMBase_pinstanceS_ScaleformFile;

struct RHandle {
    EntryNode* pEntry;
    ~RHandle();
};

// src: PC_PDB_2019 0x1421168b0
RHandle::~RHandle() {
    EntryNode* entry = pEntry;
    if (entry) {
        EntryDBMgr* db = BSTSingletonSDMBase_pinstanceS_ScaleformFile;
        if (BSResource_EntryDBBaseUtil_ReleaseEntryAction(entry)) {
            db->ReleaseQueue.Push(entry);
        }
    }
}
}   // namespace ns_BSResource_RHandleType_dtor_ScaleformFile

// @f4 0x142116920  bsresource/bsresourcestreamer.h:449
namespace ns_BSResource_Streamer_dtor_ScaleformFile {
struct StringPair;
void BSFixedString_dtor(StringPair* str);

struct LargeObject {
    uint64_t unk000[196];
};

void BSResource_Streamer_dtor_ScaleformFile(LargeObject* self)
{
    char* cursor = (char*)self + 0x620;
    int i = 1;
    do {
        cursor -= 0x10;
        BSFixedString_dtor((StringPair*)(cursor + 8));
        BSFixedString_dtor((StringPair*)cursor);
        --i;
    } while (i >= 0);
}
}   // namespace ns_BSResource_Streamer_dtor_ScaleformFile

// @f4 0x142116980  bsresource/BSResourceEntryDB.h:442
namespace ns_BSResource_EntryDBTraits_CArgs_dtor_ScaleformFile {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void BSFixedString_dtor(void*);

void BSResource_EntryDBTraits_CArgs_dtor_ScaleformFile(Object* apArg1)
{
    BSFixedString_dtor(&apArg1->m8);
    BSFixedString_dtor(apArg1);
}
}   // namespace ns_BSResource_EntryDBTraits_CArgs_dtor_ScaleformFile

// @f4 0x1421169e0
namespace ns_Scaleform_MemoryFile_dtor {
struct RefCountedBlock
{
    uint64_t unk00;
    uint64_t unk08;
};

struct MemoryFile
{
    uint8_t unk00[0x10];
    uint64_t block;
};

struct MemoryHeap
{
    virtual void unk00();
    virtual void CreateArena();
    virtual void DestroyArena();
    virtual void ArenaIsEmpty();
    virtual void CreateHeap();
    virtual void SetLimitHandler();
    virtual void SetLimit();
    virtual void AddRef();
    virtual void Release();
    virtual void unk48();
    virtual void unk50();
    virtual void Realloc();
    virtual void Free(void* block);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

void Scaleform_RefCountImplCore_dtor(MemoryFile* owner);

void Scaleform_MemoryFile_dtor(MemoryFile* owner)
{
    RefCountedBlock* block = (RefCountedBlock*)(owner->block & 0xfffffffffffffffcu);
    if (_InterlockedDecrement((long*)&block->unk08) == 0)
        Scaleform_Memory_pGlobalHeap->Free(block);
    Scaleform_RefCountImplCore_dtor(owner);
}
}   // namespace ns_Scaleform_MemoryFile_dtor

// @f4 0x142116a20  bsmenu/BSScaleformFileOpener.cpp:130
namespace ns_ScaleformFile_MemoryFile_dtor {
struct MemoryHeap {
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
    virtual void s10();
    virtual void s11();
    virtual void s12(__int64);
};

extern unsigned char ScaleformFile_MemoryFile_vftable[];
extern unsigned char Scaleform_Memory_pGlobalHeap[];
extern unsigned char BSTSingletonSDMBase_pinstanceS_ScaleformFile[];
bool BSResource_EntryDBBaseUtil_ReleaseEntryAction(__int64);
void Scaleform_RefCountImplCore_dtor(__int64);
void BSResource_EntryQueue_Push_ScaleformFile(__int64, __int64);

void ScaleformFile_MemoryFile_dtor(__int64 self)
{
    __int64 v1004;
    __int64 v1005;
    __int64 v1006;
    __int64 v1007;
    __int64 v1008;
    unsigned char releaseEntryAction;
    unsigned int v1022;
    __int64 v1023;
    unsigned int v1024;
    __int64 v1025;
    __int64 v1026;
    __int64 v1027;
    __int64 v1028;
    __int64 v1043;
    __int64 v1045;
    __int64 v1046;

    __int64 v1061;
    __int64 t4;
    __int64 t5;
    __int64 t8;
    __int64 t10;
    v1004 = (__int64)(*(__int64*)((char*)((__int64)(self)) + 48));
    v1005 = (__int64)((__int64)ScaleformFile_MemoryFile_vftable);
    v1006 = (__int64)((__int64)(self));
    *(__int64*)((char*)((__int64)(self))) = (__int64)(v1005);
    if (v1004 != (__int64)0) {
        v1007 = (__int64)(v1004);
        v1008 = (__int64)((__int64)(*(__int64*)BSTSingletonSDMBase_pinstanceS_ScaleformFile));
        releaseEntryAction = (unsigned char)BSResource_EntryDBBaseUtil_ReleaseEntryAction((__int64)(v1007));
        if (releaseEntryAction != (unsigned char)0) {
            v1022 = (unsigned int)(*(int*)((char*)(v1008) + 2480));
            v1023 = (__int64)(v1004);
            v1024 = (unsigned int)(v1022 + (unsigned int)1);
            v1025 = (unsigned int)(v1024 & (unsigned int)1);
            t4 = (__int64)(v1025 << (int)1);
            v1026 = (__int64)(v1025 + t4);
            v1027 = (__int64)(v1026 + (__int64)304);
            t5 = (__int64)(v1027 << (int)3);
            v1028 = (__int64)(v1008 + t5);
            BSResource_EntryQueue_Push_ScaleformFile((__int64)(v1028), (__int64)(v1023));
        }
    }
    v1043 = (__int64)(*(__int64*)((char*)(v1006) + 16));
    v1045 = (__int64)(v1043 & (__int64)(-4));
    t8 = (__int64)((__int64)&*(int*)((char*)(v1045) + 8));
    t10 = (int)_InterlockedDecrement((long*)(t8));
    if (t10 == (int)0) {
        v1046 = (__int64)((__int64)(*(__int64*)Scaleform_Memory_pGlobalHeap));
        __assume(v1046 != 0);
        ((MemoryHeap*)(v1046))->s12((__int64)(v1045));
    }
    v1061 = (__int64)(v1006);
    Scaleform_RefCountImplCore_dtor((__int64)(v1061));
    return;
}
}   // namespace ns_ScaleformFile_MemoryFile_dtor

// @f4 0x142116ac0  bsmenu/BSScaleformFileOpener.cpp:47
namespace ns_ScaleformFile_FileData_operator_new {
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_Allocate(uint64_t, uint64_t, uint64_t, uint64_t);
extern void MemoryManager_UpdateInitState(uint64_t, uint64_t);

void ScaleformFile_FileData_operator_new(int64_t auiObjectSize,uint32_t auiBufferSize)
{
  if (MemoryManager_Instance_uiinitFence != 2) {
    MemoryManager_UpdateInitState((uint64_t)(MemoryManager_Instance_cbuffer), (uint64_t)(&MemoryManager_Instance_uiinitFence));
  }
  MemoryManager_Allocate((uint64_t)(MemoryManager_Instance_cbuffer), (uint64_t)(auiObjectSize + (uint64_t)auiBufferSize), (uint64_t)(0), (uint64_t)(0));
  return;
}
}   // namespace ns_ScaleformFile_FileData_operator_new

// @f4 0x142116b10  bsresource/BSResourceEntryDB.h:353
namespace ns_BSResource_RHandleType_operator_assign_ScaleformFile {
// src: PC_PDB_2019 0x142116b10

namespace ScaleformFile { struct FileData; struct DBTraits {}; }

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
    typedef Entry<ScaleformFile::FileData*, typename EntryDBTraits<Traits, EntryDB<Traits> >::CArgs> EntryType;
    StreamerSlot16 aStreamerState[136];
    EntryBucketQueue<EntryType, 2> ReleaseQueue;
};

template <class EntryT, class DB>
class RHandleType {
public:
    mutable EntryT* pEntry;
    RHandleType& operator=(EntryT* apRhs);
    RHandleType& operator=(const RHandleType& arRhs);
};

} // namespace BSResource

extern "C" BSResource::EntryDB<ScaleformFile::DBTraits>* BSTSingletonSDMBase_pinstanceS_ScaleformFile;

namespace BSResource {

template <>
RHandleType<
    Entry<ScaleformFile::FileData*, EntryDBTraits<ScaleformFile::DBTraits, EntryDB<ScaleformFile::DBTraits> >::CArgs>,
    EntryDB<ScaleformFile::DBTraits>
>& RHandleType<
    Entry<ScaleformFile::FileData*, EntryDBTraits<ScaleformFile::DBTraits, EntryDB<ScaleformFile::DBTraits> >::CArgs>,
    EntryDB<ScaleformFile::DBTraits>
>::operator=(Entry<ScaleformFile::FileData*, EntryDBTraits<ScaleformFile::DBTraits, EntryDB<ScaleformFile::DBTraits> >::CArgs>* apRhs) {
    typedef Entry<ScaleformFile::FileData*, EntryDBTraits<ScaleformFile::DBTraits, EntryDB<ScaleformFile::DBTraits> >::CArgs> EntryT;
    EntryT* old = pEntry;
    if (apRhs != old) {
        pEntry = apRhs;
        if (old) {
            EntryDB<ScaleformFile::DBTraits>* db = BSTSingletonSDMBase_pinstanceS_ScaleformFile;
            if (EntryDBBaseUtil::ReleaseEntryAction(old)) {
                db->ReleaseQueue.Push(old);
            }
        }
    }
    return *this;
}

} // namespace BSResource
}   // namespace ns_BSResource_RHandleType_operator_assign_ScaleformFile

// @f4 0x142116b90
namespace ns_ScaleformFile_DBTraits_ArgsType_operator_assign {
void BSFixedString_operator_assign(void*);

void* ScaleformFile_DBTraits_ArgsType_operator_assign(void* apArg1)
{
    BSFixedString_operator_assign(apArg1);
    return apArg1;
}
}   // namespace ns_ScaleformFile_DBTraits_ArgsType_operator_assign

// @f4 0x142116bb0  bsresource/BSResourceEntryDB.h:444
namespace ns_BSResource_EntryDBTraits_CArgs_operator_assign_ScaleformFile {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

struct Object2
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void BSFixedString_operator_assign(void*, void*);

void* BSResource_EntryDBTraits_CArgs_operator_assign_ScaleformFile(Object2* apArg1, Object* arRhs)
{
    BSFixedString_operator_assign(apArg1, arRhs);
    BSFixedString_operator_assign(&apArg1->m8, &arRhs->m8);
    return apArg1;
}
}   // namespace ns_BSResource_EntryDBTraits_CArgs_operator_assign_ScaleformFile

// @f4 0x142116d50
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSResource_EntryBase_dtor(void*, int);

void* BSResource_Entry_scalar_deleting_dtor_ScaleformFile(void* apArg1, int apArg2)
{
    BSResource_EntryBase_dtor(apArg1, apArg2);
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

// @f4 0x142116db0
namespace ns_BSResource_EntryDB_ScaleformFile_DBTraits_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSResource_EntryDB_ScaleformFile_DBTraits_dtor(void*, int);

void* BSResource_EntryDB_ScaleformFile_DBTraits_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSResource_EntryDB_ScaleformFile_DBTraits_dtor(apArg1, apArg2);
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
}   // namespace ns_BSResource_EntryDB_ScaleformFile_DBTraits_scalar_deleting_dtor

// @f4 0x142116e10
namespace ns_Scaleform_RefCountBase_Scaleform_File_2_scalar_deleting_dtor {
struct MemoryHeap;

struct MemoryHeap
{
    virtual void vf0();
    virtual void CreateArena();
    virtual void DestroyArena();
    virtual void ArenaIsEmpty();
    virtual void CreateHeap();
    virtual void SetLimitHandler();
    virtual void SetLimit();
    virtual void AddRef();
    virtual void Release();
    virtual void vf9();
    virtual void vf10();
    virtual void Realloc();
    virtual void Free(void*);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
void Scaleform_RefCountImplCore_dtor(void*, int);

void* Scaleform_RefCountBase_Scaleform_File_2_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    Scaleform_RefCountImplCore_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->Free(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_RefCountBase_Scaleform_File_2_scalar_deleting_dtor

// @f4 0x142116e50
namespace ns_BSScaleformFileOpener_scalar_deleting_dtor {
struct BSScaleformFileOpener;
struct MemoryHeap;

struct BSScaleformFileOpener
{
    void* m0; // +0x0
};

struct MemoryHeap
{
    virtual void vf0();
    virtual void CreateArena();
    virtual void DestroyArena();
    virtual void ArenaIsEmpty();
    virtual void CreateHeap();
    virtual void SetLimitHandler();
    virtual void SetLimit();
    virtual void AddRef();
    virtual void Release();
    virtual void vf9();
    virtual void vf10();
    virtual void Realloc();
    virtual void Free(void*);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
extern unsigned char Scaleform_GFx_State_vftable[];
void Scaleform_RefCountImplCore_dtor(BSScaleformFileOpener*, int);

void* BSScaleformFileOpener_scalar_deleting_dtor(BSScaleformFileOpener* apArg1, int apArg2)
{
    apArg1->m0 = Scaleform_GFx_State_vftable;
    Scaleform_RefCountImplCore_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->Free(apArg1);
    }
    return apArg1;
}
}   // namespace ns_BSScaleformFileOpener_scalar_deleting_dtor

// @f4 0x142116ea0
namespace ns_BSResource_EntryDBTraits_CArgs_scalar_deleting_dtor_ScaleformFile {
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(void* manager, int* state);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

// src: symbol map (??1BSFixedString@@QEAA@XZ)
class BSFixedString
{
public:
    ~BSFixedString() throw();
    const char* data;
};

class CArgs
{
public:
    static void operator delete(void* memory)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, false);
    }

    void* BSResource_EntryDBTraits_CArgs_scalar_deleting_dtor_ScaleformFile(uint32_t flags);

    BSFixedString UserArgs;   // 0x00
    BSFixedString NameText;   // 0x08
};

void* CArgs::BSResource_EntryDBTraits_CArgs_scalar_deleting_dtor_ScaleformFile(uint32_t flags)
{
    this->CArgs::~CArgs();
    if (flags & 1)
        operator delete(this);
    return this;
}
}   // namespace ns_BSResource_EntryDBTraits_CArgs_scalar_deleting_dtor_ScaleformFile

// @f4 0x142116f10
namespace ns_Scaleform_File_scalar_deleting_dtor {
struct MemoryHeap;

struct MemoryHeap
{
    virtual void vf0();
    virtual void CreateArena();
    virtual void DestroyArena();
    virtual void ArenaIsEmpty();
    virtual void CreateHeap();
    virtual void SetLimitHandler();
    virtual void SetLimit();
    virtual void AddRef();
    virtual void Release();
    virtual void vf9();
    virtual void vf10();
    virtual void Realloc();
    virtual void Free(void*);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
void Scaleform_RefCountImplCore_dtor(void*, int);

void* Scaleform_File_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    Scaleform_RefCountImplCore_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->Free(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_File_scalar_deleting_dtor

// @f4 0x142116f50
namespace ns_ScaleformFile_FileData_scalar_deleting_dtor {
// The owner whose second word is initialized by the reset call.
struct FileData
{
    uint64_t tag;    // 0x00
    uint64_t body;   // 0x08
};

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;

void BSFixedString_dtor(void*);
void MemoryManager_UpdateInitState(void*, int*);
void MemoryManager_Deallocate(void*, void*, bool);

// Resets the block and, when asked to, runs the release pass.
void* ScaleformFile_FileData_scalar_deleting_dtor(FileData* owner, int flags)
{
    BSFixedString_dtor(&owner->body);

    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, owner, 0);
    }
    return owner;
}
}   // namespace ns_ScaleformFile_FileData_scalar_deleting_dtor

// @f4 0x142116fb0
namespace ns_Scaleform_GFx_FileOpener_scalar_deleting_dtor {
struct FileOpener;
struct MemoryHeap;

struct FileOpener
{
    void* m0; // +0x0
};

struct MemoryHeap
{
    virtual void vf0();
    virtual void CreateArena();
    virtual void DestroyArena();
    virtual void ArenaIsEmpty();
    virtual void CreateHeap();
    virtual void SetLimitHandler();
    virtual void SetLimit();
    virtual void AddRef();
    virtual void Release();
    virtual void vf9();
    virtual void vf10();
    virtual void Realloc();
    virtual void Free(void*);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
extern unsigned char Scaleform_GFx_State_vftable[];
void Scaleform_RefCountImplCore_dtor(FileOpener*, int);

void* Scaleform_GFx_FileOpener_scalar_deleting_dtor(FileOpener* apArg1, int apArg2)
{
    apArg1->m0 = Scaleform_GFx_State_vftable;
    Scaleform_RefCountImplCore_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->Free(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_FileOpener_scalar_deleting_dtor

// @f4 0x142117000
namespace ns_Scaleform_GFx_FileOpenerBase_scalar_deleting_dtor {
struct FileOpenerBase;
struct MemoryHeap;

struct FileOpenerBase
{
    void* m0; // +0x0
};

struct MemoryHeap
{
    virtual void vf0();
    virtual void CreateArena();
    virtual void DestroyArena();
    virtual void ArenaIsEmpty();
    virtual void CreateHeap();
    virtual void SetLimitHandler();
    virtual void SetLimit();
    virtual void AddRef();
    virtual void Release();
    virtual void vf9();
    virtual void vf10();
    virtual void Realloc();
    virtual void Free(void*);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
extern unsigned char Scaleform_GFx_State_vftable[];
void Scaleform_RefCountImplCore_dtor(FileOpenerBase*, int);

void* Scaleform_GFx_FileOpenerBase_scalar_deleting_dtor(FileOpenerBase* apArg1, int apArg2)
{
    apArg1->m0 = Scaleform_GFx_State_vftable;
    Scaleform_RefCountImplCore_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->Free(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_FileOpenerBase_scalar_deleting_dtor

// @f4 0x142117050
namespace ns_Scaleform_MemoryFile_scalar_deleting_dtor {
struct Object;
struct Owner;

struct RefObj
{
    uint64_t unk00;
    long refCount;
};

struct MemoryHeap
{
    virtual void unk00();
    virtual void CreateArena();
    virtual void DestroyArena();
    virtual void ArenaIsEmpty();
    virtual void CreateHeap();
    virtual void SetLimitHandler();
    virtual void SetLimit();
    virtual void AddRef();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual void Realloc();
    virtual void Release(void* object);
};

struct MemoryFile
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t object;
};

extern Object* Scaleform_Memory_pGlobalHeap;
void Scaleform_RefCountImplCore_dtor(Owner*);

MemoryFile* Scaleform_MemoryFile_scalar_deleting_dtor(MemoryFile* ptr, uint32_t flags)
{
    RefObj* object = (RefObj*)(ptr->object & 0xfffffffffffffffc);
    if (_InterlockedDecrement(&object->refCount) == 0)
    {
        MemoryHeap* manager = (*reinterpret_cast<MemoryHeap**>(&Scaleform_Memory_pGlobalHeap));
        manager->Release(object);
    }

    Scaleform_RefCountImplCore_dtor(reinterpret_cast<Owner*>(ptr));

    if (flags & 1)
    {
        MemoryHeap* manager = (*reinterpret_cast<MemoryHeap**>(&Scaleform_Memory_pGlobalHeap));
        manager->Release(ptr);
    }

    return ptr;
}
}   // namespace ns_Scaleform_MemoryFile_scalar_deleting_dtor

// @f4 0x1421170b0
namespace ns_ScaleformFile_MemoryFile_scalar_deleting_dtor {
struct MemoryHeap;

struct MemoryHeap
{
    virtual void vf0();
    virtual void CreateArena();
    virtual void DestroyArena();
    virtual void ArenaIsEmpty();
    virtual void CreateHeap();
    virtual void SetLimitHandler();
    virtual void SetLimit();
    virtual void AddRef();
    virtual void Release();
    virtual void vf9();
    virtual void vf10();
    virtual void Realloc();
    virtual void Free(void*);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
void ScaleformFile_MemoryFile_dtor(void*, int);

void* ScaleformFile_MemoryFile_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    ScaleformFile_MemoryFile_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->Free(apArg1);
    }
    return apArg1;
}
}   // namespace ns_ScaleformFile_MemoryFile_scalar_deleting_dtor

// @f4 0x142117110  bsresource/bsresourcestreamer.h:365
namespace ns_BSResource_Streamer_AcquireEntry_ScaleformFile {
extern void BSFixedString_operator_assign(uint64_t, uint64_t);

uint64_t BSResource_Streamer_AcquireEntry_ScaleformFile(int64_t self,int64_t apReq,int64_t arArgs)
{
  uint64_t value1;

  value1 = *(uint64_t *)(apReq + 0x38);
  self = (((((apReq - self) + -0x80) >> 6) & 0xffffffffU) + 0x60) * 0x10 + self;
  BSFixedString_operator_assign((uint64_t)(arArgs), (uint64_t)(self));
  BSFixedString_operator_assign((uint64_t)(arArgs + 8), (uint64_t)(self + 8));
  *(uint64_t *)(apReq + 0x38) = 0;
  return value1;
}
}   // namespace ns_BSResource_Streamer_AcquireEntry_ScaleformFile

// @f4 0x142117180  bsresource/bsresourceentrycache.h:562
namespace ns_BSResource_REntryCache_AcquireIfExist_ScaleformFile {
static __forceinline long Cas(volatile long* p, volatile long d, volatile long e) {
    return _InterlockedCompareExchange(p, d, e);
}

struct Lock;

extern "C" {
    __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);
    void __fastcall BSResource_REntryCache_AcquireIfExistImpl_ScaleformFile(Lock* self, void* arg);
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
    // src: PC_PDB_2019 0x142117180
    void WithReadLock(void* arg);
};

void Lock::WithReadLock(void* arID) {
    LockRead();
    BSResource_REntryCache_AcquireIfExistImpl_ScaleformFile(this, arID);
    _InterlockedDecrement(&lock.v);
}
}   // namespace ns_BSResource_REntryCache_AcquireIfExist_ScaleformFile

// @f4 0x142117230  bsresource/bsresourceentrycache.h:296
namespace ns_BSResource_REntryCache_AcquireIfExistImpl_ScaleformFile {
struct ID
{
    uint32_t lo;    // 00
    uint32_t hi;    // 04
    uint32_t extra; // 08

    uint64_t Wide() const { return ((uint64_t)hi << 32) | lo; }
    bool operator==(const ID& a_rhs) const { return (Wide() == a_rhs.Wide()) & (extra == a_rhs.extra); }
};

struct Entry
{
    ID key;                // 00
    volatile long refCount; // 0C
};

extern Entry BSResource_REntryCache_deadbeef_ScaleformFile;

Entry** BSResource_REntryCache_Search_ScaleformFile(void* a_map, const ID* a_key, Entry* a_sentinel);

Entry* BSResource_REntryCache_AcquireIfExistImpl_ScaleformFile(void* a_map, const ID* arID)
{
    Entry* result = 0;
    Entry** slot = BSResource_REntryCache_Search_ScaleformFile(a_map, arID, &BSResource_REntryCache_deadbeef_ScaleformFile);
    if (slot) {
        Entry* entry = *slot;
        if (entry && entry != &BSResource_REntryCache_deadbeef_ScaleformFile && entry->key == *arID) {
            _InterlockedIncrement(&entry->refCount);
            _mm_mfence();
            result = entry;
        }
    }
    return result;
}
}   // namespace ns_BSResource_REntryCache_AcquireIfExistImpl_ScaleformFile

// @f4 0x1421172b0  bsresource/bsresourceentrycache.h:92
namespace ns_BSResource_REntryCache_AcquireReadCtrl_ScaleformFile {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);

typedef volatile long BSAtomicLong;
typedef volatile uint32_t BSAtomicUInt32;

template <class T>
class BSTAtomicValue {
public:
    T Value;

    __forceinline uint32_t CAS(T auiExpect, T auiNew)
    {
        return static_cast<uint32_t>(_InterlockedCompareExchange(
            reinterpret_cast<BSAtomicLong*>(&Value),
            static_cast<long>(auiNew),
            static_cast<long>(auiExpect)));
    }
};

class BSSafeSleep {
public:
    uint32_t uiCounter;

    __forceinline void SafeSleep()
    {
        if (uiCounter < 10000) {
            ++uiCounter;
            ::Sleep(0);
            std::atomic_signal_fence(std::memory_order_seq_cst);
        } else {
            ::Sleep(1);
        }
    }
};

namespace BSResource {

struct EntryCacheTraits {};

template <class Traits>
class REntryCache {
public:
    static const uint32_t COUNT_MASK = 0x7fffffffu;
    BSTAtomicValue<BSAtomicUInt32> Ctrl;

private:
    void AcquireReadCtrl(BSSafeSleep& arSleeper);
};

// src: PC_PDB_2019 0x1421172b0
template <>
void REntryCache<EntryCacheTraits>::AcquireReadCtrl(BSSafeSleep& arSleeper)
{
    uint32_t val = Ctrl.Value;
    for (;;) {
        val &= COUNT_MASK;
        uint32_t prev = Ctrl.CAS(val, val + 1);
        if (prev == val) {
            return;
        }
        if (static_cast<int32_t>(prev) < 0) {
            arSleeper.SafeSleep();
            val = Ctrl.Value;
        } else {
            std::atomic_signal_fence(std::memory_order_seq_cst);
            val = prev;
        }
    }
}

} // namespace BSResource
}   // namespace ns_BSResource_REntryCache_AcquireReadCtrl_ScaleformFile

// @f4 0x142117340  bsresource/bsresourceentrycache.h:167
namespace ns_BSResource_REntryCache_AcquireWriteCtrl_ScaleformFile {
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

void BSResource_REntryCache_AcquireWriteCtrl_ScaleformFile(Ctrl* apCtrl, BSSafeSleep& arSleeper)
{
	while (apCtrl->CompareExchange(0, 0x80000000) != 0)
		arSleeper.Wait();
	_mm_mfence();
}
}   // namespace ns_BSResource_REntryCache_AcquireWriteCtrl_ScaleformFile

// @f4 0x1421173c0  bscore/BSTObjectArena.h:176
namespace ns_BSTObjectArena_Add_ScaleformFile {
namespace ScaleformFile {
struct FileData;
struct DBTraits;
}  // namespace ScaleformFile

namespace BSResource {
template <class DB>
class EntryDB;

template <class DBT, class DB>
struct EntryDBTraits {
    struct CArgs {
    };
};

template <class ElemT, class ArgsT>
class Entry;
}  // namespace BSResource


template <class T, class Alloc, unsigned int PageSize>
class BSTObjectArena {
public:
    unsigned int Add(T const& arElem);

private:
    void* Reserve();
};

typedef BSResource::Entry<
    ScaleformFile::FileData*,
    BSResource::EntryDBTraits<ScaleformFile::DBTraits,
                              BSResource::EntryDB<ScaleformFile::DBTraits> >::CArgs>
    ArenaEntry;

// src: PC_PDB_2019 0x1421173c0
template <>
unsigned int BSTObjectArena<ArenaEntry*, BSTObjectArenaScrapAlloc, 128>::Add(
    ArenaEntry* const& arElem) {
    void* slot = this->Reserve();
    if (slot) {
        *static_cast<ArenaEntry**>(slot) = arElem;
    }
    unsigned int& count =
        *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 0x38);
    return count - 1;
}
}   // namespace ns_BSTObjectArena_Add_ScaleformFile

// @f4 0x1421173f0  bscore/bstlocklessqueue.h:218
namespace ns_BSTLocklessQueue_PtrMultiProdCons_Add_ScaleformFile {
struct StreamRequest;

// BSTLocklessQueue::PtrMultiProdCons<StreamRequest, 4, 0> (PC_PDB_2019): a ring of 4 pointers with
// cache-line separated cursors.
class StreamRequestQueue {
public:
    enum {
        kSize = 4,
        kMask = kSize - 1,
    };

    // BSTLocklessQueue::PtrMultiProdCons<...StreamRequest, 4, 0>::Add (PC_PDB_2019)
    void BSTLocklessQueue_PtrMultiProdCons_Add_ScaleformFile(StreamRequest* apElement);

    StreamRequest* QueueA[kSize];
    uint8_t padQueue[0x80 - kSize * sizeof(StreamRequest*)];
    volatile long uiQueueStart;
    uint8_t pad10004[0x80 - 4];
    volatile long uiQueueFetched;
    uint8_t pad10084[0x80 - 4];
    volatile long uiQueueEnd;
    uint8_t pad10104[0x80 - 4];
    volatile long uiQueueAlloced;
    uint8_t pad10184[0x80 - 4];
};

void StreamRequestQueue::BSTLocklessQueue_PtrMultiProdCons_Add_ScaleformFile(StreamRequest* apElement)
{
    // Reserve a slot; wait while the ring is full.
    unsigned int alloced = uiQueueAlloced;
    for (;;) {
        unsigned int next = alloced + 1;
        if (((uiQueueFetched ^ next) & kMask) == 0) {
            Sleep(0);
            alloced = uiQueueAlloced;
            continue;
        }
        if (static_cast<unsigned int>(_InterlockedCompareExchange(&uiQueueAlloced, next, alloced)) == alloced) {
            break;
        }
        alloced = uiQueueAlloced;
    }
    QueueA[alloced & kMask] = apElement;

    // Publish every filled slot from the current end on.
    unsigned int end = uiQueueEnd;
    while (QueueA[end & kMask]) {
        if (static_cast<unsigned int>(uiQueueEnd) == static_cast<unsigned int>(uiQueueAlloced)) {
            break;
        }
        if (static_cast<unsigned int>(_InterlockedCompareExchange(&uiQueueEnd, end + 1, end)) != end) {
            break;
        }
        end = uiQueueEnd;
    }
}
}   // namespace ns_BSTLocklessQueue_PtrMultiProdCons_Add_ScaleformFile

// @f4 0x1421174f0  bscore/BSTObjectArena.h:554
namespace ns_BSTObjectArena_Begin_ScaleformFile {
struct ScaleformFileData;
struct ScaleformDBTraits;
struct ScaleformEntryDB;
struct BSTObjectArenaScrapAlloc;

namespace BSResource {

template <typename T>
struct EntryDB;

template <typename Traits, typename DB>
struct EntryDBTraits {
    struct CArgs;
};

template <typename T, typename Args>
struct Entry;

}

namespace ScaleformFile {

struct DBTraits;

}

struct ScaleformArenaIterator {
    ScaleformArenaIterator(uint8_t* position, void* owner) : position(position), owner(owner) {}
    ScaleformArenaIterator(const ScaleformArenaIterator& other) : position(other.position), owner(other.owner) {}

    uint8_t* position;
    void* owner;
};

struct ScaleformArena {
    ScaleformArenaIterator Begin() const;

    uint8_t pad00[0x8];
    void* owner;
    uint8_t pad10[0x8];
    void* firstBlock;
    uint8_t pad20[0x8];
    uint8_t* head;
    uint8_t* tail;

    uint8_t* GetStart() const
    {
        uint8_t* position = head;
        if (firstBlock) {
            uint8_t** link = reinterpret_cast<uint8_t**>(reinterpret_cast<uint8_t*>(firstBlock) + 0x400);
            if (position >= reinterpret_cast<uint8_t*>(link) && *link)
                position = *link;
        }
        return position;
    }
};

// src: PC_PDB_2019 0x1421174f0
ScaleformArenaIterator ScaleformArena::Begin() const
{
    return tail == head ? ScaleformArenaIterator(GetStart(), 0)
                        : ScaleformArenaIterator(owner ? tail : 0, owner);
}
}   // namespace ns_BSTObjectArena_Begin_ScaleformFile

// @f4 0x142117560  Scaleform/src/kernel/SF_File.h:481
namespace ns_Scaleform_MemoryFile_BytesAvailable {
namespace Scaleform {

class String {
public:
    char* ptr;
};

class MemoryFile {
public:
    // src: PC_PDB_2019 0x142117560
    virtual int BytesAvailable();

    int unk08;
    String FilePath;
    const unsigned char* FileData;
    int FileSize;
    int FileIndex;
    bool Valid;
};

int MemoryFile::BytesAvailable() {
    return FileSize - FileIndex;
}

} // namespace Scaleform
}   // namespace ns_Scaleform_MemoryFile_BytesAvailable

// @f4 0x142117570  bsresource/BSResourceEntryDB.h:615
namespace ns_BSResource_EntryDBBase_CallFactoryCreate_ScaleformFile {
// src: PC_PDB_2019 0x142117570

struct BSTSmartPointerIntrusiveRefCount {};

namespace BSResource
{
    class Stream;
}

template <class T, class RefCount>
class BSTSmartPointer
{
public:
    T* pPtr;
};

namespace ScaleformFile
{
    struct FileData;

    struct DBTraits
    {
        struct ArgsType
        {
            char* RealPath;
        };

        static void Create(
            BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount>& arspCurr,
            char const* apNameText,
            ArgsType const& arUserArgs,
            FileData*& apData);
    };
}

struct BSIntToType0 {};

struct ScaleformEntry
{
    int unk00;
    int unk04;
    int unk08;
    int unk0C;
    int unk10;
    int unk14;
    int unk18;
    int unk1C;
    ScaleformFile::FileData* pData;
};

struct EntryDBBaseStandIn
{
    void BSResource_EntryDBBase_CallFactoryCreate_ScaleformFile(
        BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount>& arspCurr,
        char const* apNameText,
        ScaleformFile::DBTraits::ArgsType const& arUserArgs,
        ScaleformEntry* apEntry,
        BSIntToType0);
};

void EntryDBBaseStandIn::BSResource_EntryDBBase_CallFactoryCreate_ScaleformFile(
    BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount>& arspCurr,
    char const* apNameText,
    ScaleformFile::DBTraits::ArgsType const& arUserArgs,
    ScaleformEntry* apEntry,
    BSIntToType0)
{
    ScaleformFile::DBTraits::Create(arspCurr, apNameText, arUserArgs, apEntry->pData);
}
}   // namespace ns_BSResource_EntryDBBase_CallFactoryCreate_ScaleformFile

// @f4 0x1421175b0  bsresource/BSResourceEntryDB.h:1227
namespace ns_BSResource_EntryDBBase_CancelEntry_ScaleformFile {
extern "C" int32_t BSResource_EntryDBBaseUtil_TryFailEntryAction(EntryNode* apEntry);
extern "C" void BSResource_EntryQueue_Push_ScaleformFile(void* apQueue, EntryNode* apEntry);

struct QueueSlot {
    EntryNode* pHead;
    EntryNode** ppTail;
    uint64_t uiLock;

    void Push(EntryNode* apEntry) {
        BSResource_EntryQueue_Push_ScaleformFile(this, apEntry);
    }
};

struct BucketQueue {
    QueueSlot Buckets[2];
    volatile uint32_t uiStep;

    __forceinline void Push(EntryNode* apEntry) {
        uint32_t s = uiStep + 1U;
        Buckets[s & 1U].Push(apEntry);
    }
};

struct EntryDBBase {
    uint64_t aHeader[272];
    BucketQueue Queue;

    void CancelEntry(EntryNode* apEntry);
};

// src: PC_PDB_2019 0x1421175b0
void EntryDBBase::CancelEntry(EntryNode* apEntry) {
    if (BSResource_EntryDBBaseUtil_TryFailEntryAction(apEntry) == 1) {
        Queue.Push(apEntry);
    }
}
}   // namespace ns_BSResource_EntryDBBase_CancelEntry_ScaleformFile

// @f4 0x142117600  bsresource/BSResourceEntryDB.h:1688
namespace ns_BSResource_EntryDB_ScaleformFile_DBTraits_CancelLoads {
struct Object;

struct Object
{
    uint8_t pad0[0x100];
    unsigned char m100; // +0x100
};

void BSResource_EntryDBBase_EmptyLoadQueue_ScaleformFile(void*);

void BSResource_EntryDB_ScaleformFile_DBTraits_CancelLoads(Object* apArg1)
{
    BSResource_EntryDBBase_EmptyLoadQueue_ScaleformFile(&apArg1->m100);
}
}   // namespace ns_BSResource_EntryDB_ScaleformFile_DBTraits_CancelLoads

// @f4 0x142117610  Scaleform/src/kernel/SF_File.h:503
namespace ns_Scaleform_MemoryFile_ChangeSize {
namespace Scaleform {
class MemoryFile { public: unsigned __int64 baseFile[3]; int size; virtual bool ChangeSize(int newSize); };
// src: PC_PDB_2019 0x142117610
bool MemoryFile::ChangeSize(int newSize) { size = newSize; return true; }
}
}   // namespace ns_Scaleform_MemoryFile_ChangeSize

// @f4 0x142117620  bscore/BSTObjectArena.h:367
namespace ns_BSTObjectArena_Clear_ScaleformFile {
extern "C" void BSTObjectArenaScrapAlloc_Deallocate(void* alloc, void* page);

struct Item {
    uint32_t data[2];
};

struct Page {
    Item items[128];
    Page* next;
};

struct ChunkQueue {
    void* alloc;
    Page* head;
    Page** tailNext;
    Page* tail;
    Page* freeList;
    Item* headPtr;
    Item* curItem;
    uint32_t count;

    void PopFrontPage(Page* cur, Page* next, bool freePages) {
        if (cur == tail) {
            headPtr = NULL;
            curItem = NULL;
            tailNext = &head;
            tail = NULL;
        } else {
            curItem = next->items;
        }
        if (freePages) {
            BSTObjectArenaScrapAlloc_Deallocate(this, cur);
        } else {
            cur->next = freeList;
            freeList = head;
        }
        head = next;
    }

    void Clear(bool freePages);
};

// Clears all active arena entries and either returns pages to free list or frees them.
// src: PC_PDB_2019 0x142117620
void ChunkQueue::Clear(bool abFreeMemory) {
    while (count != 0) {
        Page* cur = head;
        ++curItem;
        if (curItem >= &cur->items[128]) {
            PopFrontPage(cur, cur->next, abFreeMemory);
        }
        --count;
    }
    while (head != NULL) {
        PopFrontPage(head, head->next, abFreeMemory);
    }
    tail = NULL;
    headPtr = NULL;
    curItem = NULL;
    tailNext = &head;
    if (abFreeMemory) {
        while (freeList != NULL) {
            Page* next = freeList->next;
            BSTObjectArenaScrapAlloc_Deallocate(this, freeList);
            freeList = next;
        }
    }
}
}   // namespace ns_BSTObjectArena_Clear_ScaleformFile

// @f4 0x1421177a0  bsresource/bsresourceentrycache.h:756
namespace ns_BSResource_REntryCache_Clear_ScaleformFile {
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

void BSResource_REntryCache_Clear_ScaleformFile(Cache* apThis)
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
}   // namespace ns_BSResource_REntryCache_Clear_ScaleformFile

// @f4 0x142117860  bscore/BSTObjectArena.h:346
namespace ns_BSTObjectArena_ClearFront_ScaleformFile {
// BSTObjectArena_ClearFront_ScaleformFile: drops the oldest slot of a pool that keeps its slots in linked blocks of 128. When the first block is
// used up it is unlinked and either given back to the allocator or kept on the free list; the pool starts over
// when that block was also the last. The pool is a private stand-in.

struct SlotPool
{
    void BSTObjectArena_ClearFront_ScaleformFile(bool releaseBlock);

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

void SlotPool::BSTObjectArena_ClearFront_ScaleformFile(bool abFreeMemory)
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
}   // namespace ns_BSTObjectArena_ClearFront_ScaleformFile

// @f4 0x1421178f0  Scaleform/src/kernel/SF_File.h:436
namespace ns_Scaleform_MemoryFile_Close {
namespace Scaleform {

class MemoryFile {
public:
    // src: PC_PDB_2019 0x1421178f0
    virtual bool Close();

private:
    // Scaleform::File base (16 bytes; vtable pointer supplied by the compiler)
    int   unk08;
    int   unk0C;

    // Scaleform::MemoryFile fields
    void* FilePath_10;
    const unsigned char* FileData_18;
    int   FileSize_20;
    int   FileIndex_24;
    bool  Valid_28;
};

bool MemoryFile::Close()
{
    Valid_28 = false;
    return false;
}

} // namespace Scaleform
}   // namespace ns_Scaleform_MemoryFile_Close

// @f4 0x142117900  bscore/bstlocklessqueue.h:355
namespace ns_BSTLocklessQueue_ObjQueueBase_Consume {
struct Object;

struct Object
{
    uint8_t pad0[0x80];
    unsigned char m80; // +0x80
};

void BSTLocklessQueue_PtrMultiProdCons_Next_ScaleformFile(void*);

void BSTLocklessQueue_ObjQueueBase_Consume(Object* apArg1)
{
    BSTLocklessQueue_PtrMultiProdCons_Next_ScaleformFile(&apArg1->m80);
}
}   // namespace ns_BSTLocklessQueue_ObjQueueBase_Consume

// @f4 0x142117a70  Scaleform/src/kernel/SF_File.h:442
namespace ns_Scaleform_MemoryFile_CopyFromStream {
// BGSActionData virtual slot 2: returns zero.
class BGSActionData {
public:
    virtual int Scaleform_MemoryFile_CopyFromStream();
};

int BGSActionData::Scaleform_MemoryFile_CopyFromStream() {
    return 0;
}
}   // namespace ns_Scaleform_MemoryFile_CopyFromStream

// @f4 0x142117a80  bscore/bstsingleton.h:217
namespace ns_BSTSingletonSDMOpStaticBuffer_Create_BSResource {
extern unsigned char BSTSingletonSDMOpStaticBuffer_cBuffer_ScaleformFile[];
void BSResource_EntryDB_ScaleformFile_DBTraits_ctor(void*);

void BSTSingletonSDMOpStaticBuffer_Create_BSResource()
{
    BSResource_EntryDB_ScaleformFile_DBTraits_ctor(BSTSingletonSDMOpStaticBuffer_cBuffer_ScaleformFile);
}
}   // namespace ns_BSTSingletonSDMOpStaticBuffer_Create_BSResource

// @f4 0x142117a90  bsresource/bsresourceentrycache.h:770
namespace ns_BSResource_REntryCache_Create_ScaleformFile {
extern char MemoryManager_Instance_cbuffer;      // the memory manager
extern int MemoryManager_Instance_uiinitFence;       // its initialization state (2 = ready)

void MemoryManager_UpdateInitState(void* manager, int* state) throw();

namespace ScaleformFile
{
    struct FileData;
    struct DBTraits;
}

namespace BSResource
{
    struct ID { char data[12]; };
    struct DAP {};

    template <class T>
    class EntryDB {};

    template <class T, class DB>
    struct EntryDBTraits
    {
        struct CArgs {};
    };

    template <class T, class CArgs, class A, int N>
    struct EntryCacheTraits {};

    // base of every cache entry; its constructor is at 0x141b6cfb0
    struct BSResource_EntryBase_ctor_BSResourceEntryDB_
    {
        BSResource_EntryBase_ctor_BSResourceEntryDB_(const ID& id) throw();
        char data[0x18];
    };

    template <class T, class CArgs>
    class Entry : public BSResource_EntryBase_ctor_BSResourceEntryDB_
    {
    public:
        Entry(const ID& id) throw() : BSResource_EntryBase_ctor_BSResourceEntryDB_(id), pData(0), pExtra(0), uiState(0) {}

        static void* operator new(size_t size) throw()
        {
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            return ((MemoryManager*)&MemoryManager_Instance_cbuffer)->Allocate(size, 0, false);
        }

        void* pData;
        void* pExtra;
        uint32_t uiState;
    };

    template <class Traits>
    class REntryCache;

    template <class T, class CArgs, class A, int N>
    class REntryCache<EntryCacheTraits<T, CArgs, A, N> >
    {
    public:
        Entry<T, CArgs>* Create(const ID& arID);
    };

    typedef EntryDBTraits<ScaleformFile::DBTraits, EntryDB<ScaleformFile::DBTraits> >::CArgs FileCArgs;
    typedef Entry<ScaleformFile::FileData*, FileCArgs> FileEntry;
    typedef REntryCache<EntryCacheTraits<ScaleformFile::FileData*, FileCArgs, DAP, 64> > FileCache;

    // src: PC_PDB_2019 0x142117a90
    template <>
    FileEntry* FileCache::Create(const ID& arID)
    {
        return new FileEntry(arID);
    }
}
}   // namespace ns_BSResource_REntryCache_Create_ScaleformFile

// @f4 0x142117c60  bsresource/BSResourceEntryDB.h:1604
namespace ns_BSResource_EntryDB_ScaleformFile_DBTraits_Demand {
// src: PC_PDB_2019 0x142117c60

namespace ScaleformFile
{
    struct FileData;

    class DBTraits
    {
    public:
        struct ArgsType
        {
            void* RealPath;   // BSFixedString
        };
    };
}

namespace BSResource
{
    enum ErrorCode
    {
        ERROR_NONE = 0
    };
}

struct EntryDBBase
{
    char data[1];
};

extern BSResource::ErrorCode BSResource_EntryDBBase_Demand_ScaleformFile(EntryDBBase* self,
                                           const char* apName,
                                           const void* arNameID,
                                           void* arResult,
                                           bool abCreateIfNotExist,
                                           const ScaleformFile::DBTraits::ArgsType& aArgs);

namespace BSResource
{
    struct ID
    {
        unsigned char pad00[8];
        unsigned int uiDir;
    };

    template <class Traits>
    class EntryDB;

    template <class Traits, class DB>
    struct EntryDBTraits
    {
        struct CArgs
        {
            char data[1];
        };
    };

    template <class Item, class CArgs>
    struct Entry;

    template <class EntryType, class DB>
    class RHandleType;

    template <class Traits>
    class EntryDB
    {
    public:
        ErrorCode Demand(const ID& arNameID,
                         RHandleType<Entry<ScaleformFile::FileData*,
                                           typename EntryDBTraits<Traits, EntryDB<Traits> >::CArgs>,
                                     EntryDB<Traits> >& arResult,
                         bool abCreateIfNotExist,
                         const typename Traits::ArgsType& aArgs);

        char pad00[0x100];
        EntryDBBase base;   // 0x100
    };

    template <class Traits>
    ErrorCode EntryDB<Traits>::Demand(const ID& arNameID,
                                      RHandleType<Entry<ScaleformFile::FileData*,
                                                        typename EntryDBTraits<Traits, EntryDB<Traits> >::CArgs>,
                                                  EntryDB<Traits> >& arResult,
                                      bool abCreateIfNotExist,
                                      const typename Traits::ArgsType& aArgs)
    {
        return BSResource_EntryDBBase_Demand_ScaleformFile(&base, 0, &arNameID, &arResult, abCreateIfNotExist, aArgs);
    }

    template class EntryDB<ScaleformFile::DBTraits>;
}
}   // namespace ns_BSResource_EntryDB_ScaleformFile_DBTraits_Demand

// @f4 0x142117c90  bsresource/BSResourceEntryDB.h:914
namespace ns_BSResource_EntryDBBase_Demand_ScaleformFile_char_ID_FileData {
// src: PC_PDB_2019 0x142117c90
// BSResource::EntryDBBase<...>::Demand for ScaleformFile DB entries.

namespace ScaleformFile {
    struct FileData;
    struct DBTraits {
        struct ArgsType { void* RealPath; };
    };
}

namespace BSResource {
    struct ID { unsigned char data[12]; };
    enum ErrorCode { kError_None = 0, kError_Missing = 1 };
    template<class T> class EntryDB;
    template<class Traits, class DB> struct EntryDBTraits { struct CArgs {}; };
    template<class Data, class Args> class Entry { public: Data* data; };
    template<class E, class DB> class RHandleType { public: E* handle; };
    struct REntryCache {};
}

typedef BSResource::EntryDBTraits<ScaleformFile::DBTraits, BSResource::EntryDB<ScaleformFile::DBTraits> > SFDBTraits;
typedef BSResource::Entry<ScaleformFile::FileData*, SFDBTraits::CArgs> SFEntry;
typedef BSResource::RHandleType<SFEntry, BSResource::EntryDB<ScaleformFile::DBTraits> > SFHandle;

struct Cursor;
struct Reader { Cursor* cursor; };
struct OnCreate { Reader* reader; };

extern "C" {
    void BSResource_SDirectory2_HandlePolicy_ReleaseReader(Cursor* cursor);
    void BSResource_SDirectory2_GetReader(Reader* result);
    bool BSResource_SDirectory2_Exists(Cursor& cursor, const BSResource::ID& id);
    SFEntry* BSResource_REntryCache_Acquire_ScaleformFile_FileData(BSResource::REntryCache* cache, const BSResource::ID& id, void (*functor)(const SFEntry&));
    SFEntry* BSResource_REntryCache_AcquireIfExist_ScaleformFile(BSResource::REntryCache* cache, const BSResource::ID& id);
    SFEntry* BSResource_REntryCache_Acquire_lambda_7706abfa(BSResource::REntryCache* cache, const BSResource::ID& id, OnCreate* lambda);
    void BSResource_RHandleType_operator_assign_ScaleformFile(void* handle, SFEntry* entry);
    BSResource::ErrorCode BSResource_EntryDBBase_DemandEntry_ScaleformFile(void* self, const char* name, SFEntry* entry, void* handle, const ScaleformFile::DBTraits::ArgsType& args, bool create);
    void BSResource_REntryCache_NoOpFunctor_ScaleformFile(const SFEntry& entry);
}

namespace BSResource {

template<class Traits>
struct EntryDBBase {
    char reserved[0x80];
    REntryCache ECache;

private:
    ErrorCode Demand(char const* apNameText, ID const& arNameID, SFHandle& arResult,
                     bool abCreateIfNotExist, ScaleformFile::DBTraits::ArgsType const& arUserArgs);
};

template<class Traits>
ErrorCode EntryDBBase<Traits>::Demand(char const* apNameText, ID const& arNameID, SFHandle& arResult,
                                       bool abCreateIfNotExist, ScaleformFile::DBTraits::ArgsType const& arUserArgs)
{
    SFEntry* entry;
    if (abCreateIfNotExist) {
        entry = BSResource_REntryCache_Acquire_ScaleformFile_FileData(&ECache, arNameID, BSResource_REntryCache_NoOpFunctor_ScaleformFile);
    } else {
        entry = BSResource_REntryCache_AcquireIfExist_ScaleformFile(&ECache, arNameID);
        if (!entry) {
            Reader reader;
            BSResource_SDirectory2_GetReader(&reader);
            if (BSResource_SDirectory2_Exists(*reader.cursor, arNameID)) {
                OnCreate onCreate = { &reader };
                entry = BSResource_REntryCache_Acquire_lambda_7706abfa(&ECache, arNameID, &onCreate);
            }
            BSResource_SDirectory2_HandlePolicy_ReleaseReader(reader.cursor);
        }
    }
    if (!entry) return kError_Missing;
    if (arResult.handle == entry)
        BSResource_RHandleType_operator_assign_ScaleformFile(&arResult, nullptr);
    return BSResource_EntryDBBase_DemandEntry_ScaleformFile(this, apNameText, entry, &arResult, arUserArgs, abCreateIfNotExist);
}

} // namespace BSResource

template struct BSResource::EntryDBBase<SFDBTraits>;
}   // namespace ns_BSResource_EntryDBBase_Demand_ScaleformFile_char_ID_FileData

// @f4 0x142117da0  bsresource/BSResourceEntryDB.h:1078
namespace ns_BSResource_EntryDBBase_Demand_ScaleformFile_ID_FileData_ArgsType {
namespace BSResource {
enum ErrorCode { RC_OK };
struct ID { uint32_t file, ext, dir; };
template <class T, class CA> class Entry {};
template <class T, class DB> class RHandleType {};
template <class Traits> class EntryDB {};
template <class Traits, class DB> struct EntryDBTraits { struct CArgs {}; };
}
namespace ScaleformFile {
struct FileData;
struct DBTraits { struct ArgsType {}; };
}
namespace BSResource {
template <class T>
class EntryDBBase {
public:
    ErrorCode Demand(const ID& arID, RHandleType<Entry<ScaleformFile::FileData*, typename T::CArgs>, EntryDB<ScaleformFile::DBTraits> >& arHandle, bool abBlocking, const ScaleformFile::DBTraits::ArgsType& arArgs);
private:
    ErrorCode Demand(const char* apName, const ID& arID, RHandleType<Entry<ScaleformFile::FileData*, typename T::CArgs>, EntryDB<ScaleformFile::DBTraits> >& arHandle, bool abBlocking, const ScaleformFile::DBTraits::ArgsType& arArgs);
};
}
typedef BSResource::EntryDBTraits<ScaleformFile::DBTraits, BSResource::EntryDB<ScaleformFile::DBTraits> > SFTraits;
typedef BSResource::RHandleType<BSResource::Entry<ScaleformFile::FileData*, SFTraits::CArgs>, BSResource::EntryDB<ScaleformFile::DBTraits> > SFHandle;

// src: PC_PDB_2019 0x142117da0
template <>
BSResource::ErrorCode BSResource::EntryDBBase<SFTraits>::Demand(const ID& arNameID, SFHandle& arResult, bool abCreateIfNotExist, const ScaleformFile::DBTraits::ArgsType& arUserArgs) {
    return Demand(0, arNameID, arResult, abCreateIfNotExist, arUserArgs);
}
}   // namespace ns_BSResource_EntryDBBase_Demand_ScaleformFile_ID_FileData_ArgsType

// @f4 0x142117dd0  bsresource/BSResourceEntryDB.h:723
namespace ns_BSResource_EntryDBBase_DemandEntry_ScaleformFile {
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
int BSResource_RHandleType_operator_assign_ScaleformFile(void* owner, Context* second);
void BSFixedString_ctor(BSFixedString* text);
void BSFixedString_dtor(BSFixedString* text);
const char* BSFixedString_QString(BSFixedString* text);
void ScaleformFile_DBTraits_Create(Stream** slot, const char* name, void* extra, void* target);
void BSResource_EntryDBBaseUtil_PostDemandEntryAction(Context* object);

int BSResource_EntryDBBase_DemandEntry_TRI(void* first, const char* apNameText, Context* apEntry, void* arResult, void* arUserArgs, uint8_t abSearchIfNoStream)
{
    Stream* pcurr = nullptr;
    int eaction = 0;
    int result = BSResource_EntryDBBaseUtil_DemandEntryAction(first, apNameText, apEntry, &pcurr, &eaction, abSearchIfNoStream);
    BSResource_RHandleType_operator_assign_ScaleformFile(arResult, apEntry);
    if (eaction == 1) {
        BSFixedString streamName;
        BSFixedString_ctor(&streamName);
        if (apNameText == nullptr || *apNameText == 0) {
            if (pcurr->Matches(&streamName)) {
                apNameText = BSFixedString_QString(&streamName);
            }
        }
        ScaleformFile_DBTraits_Create(&pcurr, apNameText, arUserArgs, &apEntry->field_20);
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
            current = static_cast<uint32_t>(_InterlockedCompareExchange(&owned->uiFlags, desired, seen));
        } while (current != seen);
        if ((desired & 0xfffff000) == 0) {
            delete owned;
        }
    }
    return result;
}
}   // namespace ns_BSResource_EntryDBBase_DemandEntry_ScaleformFile

// @f4 0x142117ee0  bsresource/bsresourceentrycache.h:796
namespace ns_BSResource_REntryCache_Destroy_ScaleformFile {
// Allocator instance used for the block and the lock word that guards it.
extern uint8_t MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void BSResource_EntryBase_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* lockState);
void MemoryManager_Deallocate(void* allocator, void* object, bool aligned);

// Runs the finaliser and hands the block to the default allocator.
void BSResource_REntryCache_Destroy_ScaleformFile(void* unused, void* apEntry)
{
    if (apEntry == nullptr)
        return;

    BSResource_EntryBase_dtor(apEntry);

    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, apEntry, false);
}
}   // namespace ns_BSResource_REntryCache_Destroy_ScaleformFile

// @f4 0x142117f30  bsmenu/BSScaleformFileOpener.cpp:107
namespace ns_ScaleformFile_DBTraits_Destroy {
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_Deallocate(uint64_t, uint64_t, uint64_t);
extern void MemoryManager_UpdateInitState(uint64_t, uint64_t);
extern void BSFixedString_dtor(uint64_t);
extern uint64_t ScaleformFile_FileData_QEmptyFileData(void);

void ScaleformFile_DBTraits_Destroy(int64_t *arpData)
{
  int64_t value1;
  int64_t emptyFileData;

  value1 = *arpData;
  *arpData = 0;
  emptyFileData = ScaleformFile_FileData_QEmptyFileData();
  if (value1 == emptyFileData) {
    return;
  }
  if (value1 != 0) {
    BSFixedString_dtor((uint64_t)(value1 + 8));
  }
  if (MemoryManager_Instance_uiinitFence != 2) {
    MemoryManager_UpdateInitState((uint64_t)(MemoryManager_Instance_cbuffer), (uint64_t)(&MemoryManager_Instance_uiinitFence));
  }
  MemoryManager_Deallocate((uint64_t)(MemoryManager_Instance_cbuffer), (uint64_t)(value1), (uint64_t)(0));
  return;
}
}   // namespace ns_ScaleformFile_DBTraits_Destroy

// @f4 0x142117fa0  bsresource/BSResourceEntryDB.h:1371
namespace ns_BSResource_EntryDB_ScaleformFile_DBTraits_DoLoadIfSameOrBetter {
struct Object;

struct Object
{
    uint8_t pad0[0x100];
    unsigned char m100; // +0x100
};

void BSResource_EntryDBBase_PopIfSameOrBetter_ScaleformFile(void*, void*, unsigned char);

void BSResource_EntryDB_ScaleformFile_DBTraits_DoLoadIfSameOrBetter(Object* apArg1, void* aPriority)
{
    BSResource_EntryDBBase_PopIfSameOrBetter_ScaleformFile(&apArg1->m100, aPriority, 1);
}
}   // namespace ns_BSResource_EntryDB_ScaleformFile_DBTraits_DoLoadIfSameOrBetter

// @f4 0x142117fb0  bsresource/BSResourceEntryDB.h:1369
namespace ns_BSResource_EntryDB_ScaleformFile_DBTraits_DoMergeLoadsFromTo {
struct Object;

struct Object
{
    uint8_t pad0[0x200];
    unsigned char m200; // +0x200
};

void BSResource_Streamer_Reschedule_ScaleformFile(void*);

void BSResource_EntryDB_ScaleformFile_DBTraits_DoMergeLoadsFromTo(Object* apArg1)
{
    BSResource_Streamer_Reschedule_ScaleformFile(&apArg1->m200);
}
}   // namespace ns_BSResource_EntryDB_ScaleformFile_DBTraits_DoMergeLoadsFromTo

// @f4 0x1421180c0  Scaleform/src/kernel/SF_File.h:426
// Constant affirmative answer for the interior-cell world location query.
bool Scaleform_MemoryFile_Flush()
{
    return true;
}

// @f4 0x1421180d0  bsresource/BSResourceEntryDB.h:966
namespace ns_BSResource_EntryDBBase_FlushReleaseQueue_ScaleformFile {
struct Object;

struct Object
{
    uint8_t pad0[0x880];
    unsigned char m880; // +0x880
};

void BSResource_EntryBucketQueue_Process_ScaleformFile(void*, void*);

void BSResource_EntryDBBase_FlushReleaseQueue_ScaleformFile(Object* apArg1)
{
    void* tmp;
    tmp = apArg1;
    BSResource_EntryBucketQueue_Process_ScaleformFile(&apArg1->m880, &tmp);
}
}   // namespace ns_BSResource_EntryDBBase_FlushReleaseQueue_ScaleformFile

// @f4 0x1421180f0  bsresource/BSResourceEntryDB.h:1700
namespace ns_BSResource_EntryDB_ScaleformFile_DBTraits_FlushReleases_bool {
void BSResource_EntryBucketQueue_Process_ScaleformFile(void* target, void** source);

void BSResource_EntryDB_ScaleformFile_DBTraits_FlushReleases(char* base, bool abFullQueue)
{
    if (abFullQueue)
    {
        char* target = base + 0x100;
        void* source = target;
        for (int i = 0; i < 2; ++i)
            BSResource_EntryBucketQueue_Process_ScaleformFile(target + 0x880, &source);
    }
    else
    {
        base += 0x100;
        void* source = base;
        BSResource_EntryBucketQueue_Process_ScaleformFile(base + 0x880, &source);
    }
}
}   // namespace ns_BSResource_EntryDB_ScaleformFile_DBTraits_FlushReleases_bool

// @f4 0x142118170  bsresource/BSResourceEntryDB.h:1691
namespace ns_BSResource_EntryDB_ScaleformFile_DBTraits_FlushReleases_BSScaleformFileOpener {
namespace BSResource
{
namespace ScaleformFile
{
struct DBTraits;
}

struct ReleaseRef
{
    void* pObject;                          // +0x00
};

void BSResource_EntryBucketQueue_Process_ScaleformFile(void* pObject, ReleaseRef* pRef);

template <class Traits>
class EntryDB
{
public:
    virtual void FlushReleases();

    unsigned char m_pad_0008[0xf8];         // +0x000
    void* m_releaseList;                    // +0x100
    unsigned char m_pad_0108[0x878];        // +0x108
    void* m_db;                             // +0x980
};

// src: PC_PDB_2019 0x142118170
template <class Traits>
void EntryDB<Traits>::FlushReleases()
{
    ReleaseRef ref;
    ref.pObject = &m_releaseList;
    BSResource_EntryBucketQueue_Process_ScaleformFile(static_cast<char*>(ref.pObject) + 0x880, &ref);
}

template class EntryDB<ScaleformFile::DBTraits>;
}
}   // namespace ns_BSResource_EntryDB_ScaleformFile_DBTraits_FlushReleases_BSScaleformFileOpener

// @f4 0x1421181b0  bsresource/BSResourceEntryDB.h:795
namespace ns_BSResource_EntryDBBase_GetEntry_ScaleformFile {
typedef uint64_t vfunc_t(...);

void BSResource_SDirectory2_HandlePolicy_ReleaseReader(uint8_t *);
uint8_t * BSResource_SDirectory2_GetReader(uint8_t *);
bool BSResource_SDirectory2_Exists(uint8_t *, uint8_t *);
uint8_t * BSResource_REntryCache_Acquire_ScaleformFile_FileData(uint8_t *, uint8_t *, vfunc_t *);
uint64_t BSResource_REntryCache_Acquire_lambda_7706abfa(uint8_t *, uint8_t *, uint8_t * * *);
uint8_t * BSResource_REntryCache_AcquireIfExist_ScaleformFile(uint8_t *, uint8_t *);
void BSResource_REntryCache_NoOpFunctor_ScaleformFile(uint8_t *);

bool BSResource_EntryDBBase_GetEntry_ScaleformFile(uint8_t *self,uint8_t *arNameID, uint8_t **arpEntry,bool abCreateIfNotExist)
{
    bool exists;
    uint8_t *v2;
    uint8_t *hr;
    uint8_t **createStream [2];

    if (abCreateIfNotExist) {
        v2 = BSResource_REntryCache_Acquire_ScaleformFile_FileData ((uint8_t *)(self + 0x80),arNameID,(vfunc_t (__cdecl *))(BSResource_REntryCache_NoOpFunctor_ScaleformFile));
    }
    else {
        v2 = BSResource_REntryCache_AcquireIfExist_ScaleformFile((uint8_t *)(self + 0x80),arNameID);
        if (v2 == (uint8_t *)0x0) {
            BSResource_SDirectory2_GetReader((uint8_t *)&hr);
            exists = BSResource_SDirectory2_Exists(hr,arNameID);
            if (exists) {
                createStream[0] = &hr;
                v2 = (uint8_t *)BSResource_REntryCache_Acquire_lambda_7706abfa((uint8_t *)(self + 0x80),arNameID,createStream);
            }
            BSResource_SDirectory2_HandlePolicy_ReleaseReader(hr);
        }
    }
    *arpEntry = v2;
    return v2 != (uint8_t *)0x0;
}
}   // namespace ns_BSResource_EntryDBBase_GetEntry_ScaleformFile

// @f4 0x142118260  Scaleform/src/kernel/SF_File.h:427
namespace ns_Scaleform_MemoryFile_GetErrorCode {
// BGSActionData virtual slot 2: returns zero.
class BGSActionData {
public:
    virtual int Scaleform_MemoryFile_GetErrorCode();
};

int BGSActionData::Scaleform_MemoryFile_GetErrorCode() {
    return 0;
}
}   // namespace ns_Scaleform_MemoryFile_GetErrorCode

// @f4 0x142118270  Scaleform/src/kernel/SF_File.h:421
namespace ns_Scaleform_MemoryFile_GetFilePath {
namespace Scaleform
{
class MemoryHeap;

// Header of the character data a string points at.
struct StringData
{
    int RefCount;   // 0x00
    int Size;       // 0x04
    int Length;     // 0x08
    char Data[1];   // 0x0c
};

// Reference-counted string: the two low bits of the pointer carry its flags.
class String
{
public:
    const char* ToCStr() const
    {
        return &((StringData*)(m_ptr & ~(size_t)3))->Data[0];
    }

    size_t m_ptr;   // 0x00
};

// Base of every file object.
class File
{
public:
    virtual ~File();

    MemoryHeap* pHeap;   // 0x08
};

// File held entirely in memory.
class MemoryFile : public File
{
public:
    virtual const char* GetFilePath();

    String FilePath;                // 0x10
    const unsigned char* FileData;  // 0x18
    int FileSize;                   // 0x20
    int FileIndex;                  // 0x24
    bool Valid;                     // 0x28
};
}

// src: PC_PDB_2019 0x142118270
const char* Scaleform::MemoryFile::GetFilePath()
{
    return FilePath.ToCStr();
}
}   // namespace ns_Scaleform_MemoryFile_GetFilePath

// @f4 0x142118280  Scaleform/src/kernel/SF_File.h:432
namespace ns_Scaleform_MemoryFile_GetLength {
// src: PC_PDB_2019 0x142118280
namespace Scaleform {
class MemoryFile {
public:
    virtual int GetLength();
};
}

int Scaleform::MemoryFile::GetLength()
{
    return *reinterpret_cast<const int*>(reinterpret_cast<const char*>(this) + 0x20);
}
}   // namespace ns_Scaleform_MemoryFile_GetLength

// @f4 0x142118290  bscore/bstintrusiverbtree.h:381
void BSTIntrusiveRBTree_Iterate_ScaleformFile();

void BSTIntrusiveRBTree_GetSuccessor_ScaleformFile(void)
{
    BSTIntrusiveRBTree_Iterate_ScaleformFile();
    return;
}

// @f4 0x1421182a0  bscore/bstsingleton.h:184
namespace ns_BSTSingletonSDM_InitSDM_ScaleformFile {
extern unsigned char BSTSingletonSDMOpStaticBuffer_cBuffer_ScaleformFile[];
extern void* BSTSingletonSDMBase_pinstanceS_ScaleformFile;
void* BSResource_EntryDB_ScaleformFile_DBTraits_ctor(void*);

void BSTSingletonSDM_InitSDM_ScaleformFile()
{
    if (BSTSingletonSDMBase_pinstanceS_ScaleformFile == 0)
    {
        BSTSingletonSDMBase_pinstanceS_ScaleformFile = BSResource_EntryDB_ScaleformFile_DBTraits_ctor(BSTSingletonSDMOpStaticBuffer_cBuffer_ScaleformFile);
    }
}
}   // namespace ns_BSTSingletonSDM_InitSDM_ScaleformFile

// @f4 0x1421182d0  bscore/bstsingleton.h:101
namespace ns_BSTSingletonSDMBase_InitSDM_ScaleformFile {
extern unsigned char BSTSingletonSDMOpStaticBuffer_cBuffer_ScaleformFile[];
extern void* BSTSingletonSDMBase_pinstanceS_ScaleformFile;
void* BSResource_EntryDB_ScaleformFile_DBTraits_ctor(void*);

void BSTSingletonSDMBase_InitSDM_ScaleformFile()
{
    if (BSTSingletonSDMBase_pinstanceS_ScaleformFile == 0)
    {
        BSTSingletonSDMBase_pinstanceS_ScaleformFile = BSResource_EntryDB_ScaleformFile_DBTraits_ctor(BSTSingletonSDMOpStaticBuffer_cBuffer_ScaleformFile);
    }
}
}   // namespace ns_BSTSingletonSDMBase_InitSDM_ScaleformFile

// @f4 0x142118300  bscore/bstintrusiverbtree.h:94
namespace ns_BSTIntrusiveRBTree_Insert_ScaleformFile {
namespace ScaleformFile { struct FileData; struct DBTraits {}; }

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
            ScaleformFile::FileData*,
            BSResource::EntryDBTraits<ScaleformFile::DBTraits, BSResource::EntryDB<ScaleformFile::DBTraits> >::CArgs>,
        BSResource::EntryDB<ScaleformFile::DBTraits> >,
    2> Traits;

extern "C" const Traits::StreamRequest BSResource_StreamerTraits_MaxKeyValue_ScaleformFile;

template <>
inline Traits::StreamRequestKey Traits::RBTNodeAccess::GetKey(const Traits::StreamRequest* n) {
    return n ? StreamRequestKey(n) : StreamRequestKey(&BSResource_StreamerTraits_MaxKeyValue_ScaleformFile);
}

template <class Node, class Key, class Access>
class BSTIntrusiveRBTree {
    struct LeftRight {};
    struct RightLeft {};

    template <class Dir>
    static bool ResolveInsertUpwards(Node*& arpTreeRoot, Node*& apCurrent, Node*& apParent, Node* apGrandParent);

public:
    static void Insert(Node*& arpTreeRoot, Node* apInsertNode, Node*& arpCurrent);
};

// src: PC_PDB_2019 0x142118300
template <>
void BSTIntrusiveRBTree<
    Traits::StreamRequest,
    Traits::StreamRequestKey,
    Traits::RBTNodeAccess>::Insert(
    Traits::StreamRequest*& arpTreeRoot,
    Traits::StreamRequest* apInsertNode,
    Traits::StreamRequest*& arpCurrent) {
    if (!arpTreeRoot) {
        apInsertNode->ParentAndBlack = 1;
        apInsertNode->ppRoot = &arpTreeRoot;
        apInsertNode->pLeft = 0;
        apInsertNode->pRight = 0;
        arpTreeRoot = apInsertNode;
        arpCurrent = apInsertNode;
        return;
    }

    Traits::StreamRequest* pparent;
    Traits::StreamRequest* pcurrent = arpTreeRoot;
    const Traits::StreamRequestKey& insertKey = Traits::RBTNodeAccess::GetKey(apInsertNode);
    bool found = false;
    do {
        pparent = pcurrent;
        const Traits::StreamRequestKey& curKey = Traits::RBTNodeAccess::GetKey(pcurrent);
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
        Traits::StreamRequest* cur = apInsertNode;
        Traits::StreamRequest* par = pparent;
        apInsertNode->pLeft = 0;
        apInsertNode->pRight = 0;
        apInsertNode->ParentAndBlack = reinterpret_cast<uintptr_t>(par) & ~static_cast<uintptr_t>(1);
        cur->ppRoot = &arpTreeRoot;
        if (insertKey < Traits::RBTNodeAccess::GetKey(par)) {
            par->pLeft = apInsertNode;
        } else {
            par->pRight = apInsertNode;
        }
        if (Traits::RBTNodeAccess::IsRed(par)) {
            for (;;) {
                Traits::StreamRequest* grandParent = Traits::RBTNodeAccess::GetParent(par);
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
}   // namespace ns_BSTIntrusiveRBTree_Insert_ScaleformFile

// @f4 0x142118510  bsmenu/BSScaleformFileOpener.cpp:103
namespace ns_ScaleformFile_DBTraits_IsReleasable {
// Constant affirmative answer for the interior-cell world location query.
bool ScaleformFile_DBTraits_IsReleasable()
{
    return true;
}
}   // namespace ns_ScaleformFile_DBTraits_IsReleasable

// @f4 0x142118520  Scaleform/src/kernel/SF_File.h:423
namespace ns_Scaleform_MemoryFile_IsValid {
struct MemoryFile
{
    char pad[40];
    unsigned char f;
    unsigned char Scaleform_MemoryFile_IsValid();
};

unsigned char MemoryFile::Scaleform_MemoryFile_IsValid()
{
    return f;
}
}   // namespace ns_Scaleform_MemoryFile_IsValid

// @f4 0x142118530  Scaleform/src/kernel/SF_File.h:424
// BGSAIWorldLocation virtual slot 20: the base location always reports false.
bool Scaleform_MemoryFile_IsWritable()
{
    return false;
}

// @f4 0x142118540  Scaleform/src/kernel/SF_File.h:433
namespace ns_Scaleform_MemoryFile_LGetLength {
struct MemoryFile
{
    char pad[32];
    int FileIndex;
};

__int64 Scaleform_MemoryFile_LGetLength(MemoryFile* p)
{
    return p->FileIndex;
}
}   // namespace ns_Scaleform_MemoryFile_LGetLength

// @f4 0x142118550  Scaleform/src/kernel/SF_File.h:498
namespace ns_Scaleform_MemoryFile_LSeek {
typedef uint64_t (*Callback0R)(void);

int64_t Scaleform_MemoryFile_LSeek(int64_t *self)
{
  int value1;

  value1 = (int32_t)(((Callback0R)(*(uint64_t *)(*self + 0x70)))());
  return (int64_t)value1;
}
}   // namespace ns_Scaleform_MemoryFile_LSeek

// @f4 0x142118570  Scaleform/src/kernel/SF_File.h:430
namespace ns_Scaleform_MemoryFile_LTell {
struct MemoryFile
{
    char pad[36];
    int f;
    __int64 Scaleform_MemoryFile_LTell();
};

__int64 MemoryFile::Scaleform_MemoryFile_LTell()
{
    return f;
}
}   // namespace ns_Scaleform_MemoryFile_LTell

// @f4 0x142118720  bscore/bstlocklessqueue.h:289
namespace ns_BSTLocklessQueue_PtrMultiProdCons_Next_ScaleformFile {
// src: PC_PDB_2019 0x142118720 (BSTLocklessQueue::PtrMultiProdCons<StreamRequest,4,0>::Next, BSMenu/BSScaleformFileOpener.cpp):
// takes the next pointer off a fixed ring shared by several producers and consumers, then moves the release index past
// every slot consumers have already emptied.

namespace ScaleformFile
{
	struct FileData;
	struct DBTraits;
}

namespace BSResource
{
	template <class Traits>
	class EntryDB;

	template <class Traits, class DB>
	struct EntryDBTraits
	{
		struct CArgs;
	};

	template <class T, class Args>
	class Entry;

	template <class E, class DB>
	class RHandleType;

	template <class Handle, int N>
	class StreamerTraits
	{
	public:
		struct StreamRequest;
	};
}

namespace BSTLocklessQueue
{
	// src: PC_PDB_2019 (BSTLocklessQueue::PtrMultiProdCons<T, SIZE, ...>): ring of SIZE pointers; each index has its own
	// cache line
	template <class T, int SIZE, int FLAGS>
	class PtrMultiProdCons
	{
	public:
		T* Next();

		T* Buffer[SIZE];                                       // 00
		__declspec(align(128)) volatile long iConsumeIndex;    // 80
		__declspec(align(128)) volatile long iReleaseIndex;    // 100
		__declspec(align(128)) volatile long iProduceIndex;    // 180
	};

	template <class T, int SIZE, int FLAGS>
	T* PtrMultiProdCons<T, SIZE, FLAGS>::Next()
	{
		long index = iConsumeIndex;
		while (index != iProduceIndex)
		{
			if (_InterlockedCompareExchange(&iConsumeIndex, index + 1, index) == index)
			{
				T* pItem = Buffer[index & (SIZE - 1)];
				Buffer[index & (SIZE - 1)] = 0;

				for (long release = iReleaseIndex; Buffer[iReleaseIndex & (SIZE - 1)] == 0; release = iReleaseIndex)
				{
					if (iReleaseIndex == iConsumeIndex)
						break;
					if (_InterlockedCompareExchange(&iReleaseIndex, release + 1, release) != release)
						break;
				}
				return pItem;
			}
			index = iConsumeIndex;
		}
		return 0;
	}
}

typedef BSResource::EntryDB<ScaleformFile::DBTraits> ScaleformFileDB;
typedef BSResource::Entry<ScaleformFile::FileData*, BSResource::EntryDBTraits<ScaleformFile::DBTraits, ScaleformFileDB>::CArgs> ScaleformFileEntry;
typedef BSResource::StreamerTraits<BSResource::RHandleType<ScaleformFileEntry, ScaleformFileDB>, 2>::StreamRequest ScaleformFileStreamRequest;

template ScaleformFileStreamRequest* BSTLocklessQueue::PtrMultiProdCons<ScaleformFileStreamRequest, 4, 0>::Next();
}   // namespace ns_BSTLocklessQueue_PtrMultiProdCons_Next_ScaleformFile

// @f4 0x1421187d0  bsresource/bsresourceentrycache.h:69
namespace ns_BSResource_REntryCache_NoOpFunctor_ScaleformFile {
// Empty stub: returns immediately without touching any state.
void BSResource_REntryCache_NoOpFunctor_ScaleformFile() {
}
}   // namespace ns_BSResource_REntryCache_NoOpFunctor_ScaleformFile

// @f4 0x1421187e0  bscore/BSTObjectArena.h:66
namespace ns_BSTObjectArena_PageEnd_ScaleformFile {
struct Object;

struct Object
{
    uint8_t pad0[0x400];
    unsigned char m400; // +0x400
};


void* BSTObjectArena_PageEnd_ScaleformFile(Object* apPage)
{
    return &apPage->m400;
}
}   // namespace ns_BSTObjectArena_PageEnd_ScaleformFile

// @f4 0x1421187f0  bscore/BSTObjectArena.h:68
namespace ns_BSTObjectArena_PageEndT_ScaleformFile {
struct Object;

struct Object
{
    uint8_t pad0[0x400];
    unsigned char m400; // +0x400
};


void* BSTObjectArena_PageEndT_ScaleformFile(Object* apPage)
{
    return &apPage->m400;
}
}   // namespace ns_BSTObjectArena_PageEndT_ScaleformFile

// @f4 0x142118800  bsresource/bsresourceentryqueue.h:71
namespace ns_BSResource_EntryQueue_Pop_ScaleformFile {
// BSResource::EntryQueue<BSResource::Entry<ScaleformFile::FileData*, ...::CArgs> >::Pop
// src: PC_PDB_2019 0x142118800
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long milliseconds);

namespace BSResource {

struct LocalEntry
{
    char pad[0x18];
    LocalEntry* pNext;
};

struct LocalEntryQueue
{
    volatile long lLock;
    int pad04;
    LocalEntry* pHead;
    LocalEntry** ppTail;

    bool BSResource_EntryQueue_Pop_ScaleformFile(LocalEntry*& apEntry);
};

bool LocalEntryQueue::BSResource_EntryQueue_Pop_ScaleformFile(LocalEntry*& arpEntry)
{
    unsigned int spins = 0;
    while (_InterlockedCompareExchange(&lLock, 1, 0) != 0)
    {
        if (spins < 10000)
        {
            ++spins;
            Sleep(0);
        }
        else
        {
            Sleep(1);
        }
    }
    _mm_mfence();
    bool bResult;
    LocalEntry* pEntry = pHead;
    if (pEntry)
    {
        arpEntry = pEntry;
        pHead = pEntry->pNext;
        pEntry->pNext = 0;
        bResult = true;
        if (!pHead)
            ppTail = &pHead;
    }
    else
    {
        bResult = false;
    }
    _mm_mfence();
    _InterlockedExchange(&lLock, 0);
    return bResult;
}

}
}   // namespace ns_BSResource_EntryQueue_Pop_ScaleformFile

// @f4 0x142118d30  bsresource/bsresourcestreamer.h:273
namespace ns_BSResource_Streamer_PruneHeadProcessed_ScaleformFile {
// src: PC_PDB_2019 0x142118d30

namespace ScaleformFile {
struct FileData {};
struct DBTraits {};
}

namespace BSResource {
template <class T> class EntryDB {};
template <class T, class U> class Entry {};
template <class T, class U> struct EntryDBTraits { struct CArgs {}; };
template <class T, class DB> class RHandleType {};

template <class Handle, int N>
struct StreamerTraits {
    struct HandleObj {
        uint8_t unk00[0xc];
        uint32_t flags;
    };
    struct StreamRequest {
        uint8_t unk00[0x10];
        StreamRequest* left;
        StreamRequest* right;
        uint8_t unk20[8];
        uint64_t parentAndColor;
        StreamRequest** prevPtr;
        HandleObj* handle;

        inline StreamRequest* parent() const {
            return (StreamRequest*)(parentAndColor & ~1ULL);
        }
    };
    struct StreamRequestKey {};
    struct RBTNodeAccess {};
};
}

template <class T, class K, class A>
class BSTIntrusiveRBTree {
public:
    static void Remove(T* node);
};

typedef BSResource::StreamerTraits<
    BSResource::RHandleType<
        BSResource::Entry<ScaleformFile::FileData*, BSResource::EntryDBTraits<ScaleformFile::DBTraits, BSResource::EntryDB<ScaleformFile::DBTraits> >::CArgs>,
        BSResource::EntryDB<ScaleformFile::DBTraits> >,
    2> TraitsType;

typedef TraitsType::StreamRequest Req;
typedef BSTIntrusiveRBTree<Req, TraitsType::StreamRequestKey, TraitsType::RBTNodeAccess> TreeType;

struct StreamerObj {
    uint8_t unk00[0x710];
    Req* head;
    Req* freeList;
    uint32_t count;
};

Req* target(StreamerObj* self, Req** appDeadHead) {
    Req* cur = self->head;
    while (cur) {
        TraitsType::HandleObj* h = cur->handle;
        if (h) {
            uint32_t st = h->flags & 0x70000000u;
            if (st != 0x30000000u && st != 0x40000000u && st != 0x50000000u) {
                break;
            }
        }
        Req* c = cur;
        Req* next = 0;
        if (cur->right) {
            next = cur->right;
            while (next->left) {
                next = next->left;
            }
        } else {
            Req* p = c->parent();
            while (p && !next) {
                if (p->left == c) {
                    next = p;
                } else {
                    c = p;
                    p = p->parent();
                }
            }
        }
        if (cur == self->head) {
            self->head = next;
        }
        TreeType::Remove(cur);
        *cur->prevPtr = self->freeList;
        cur->prevPtr = 0;
        --self->count;
        cur->right = *appDeadHead;
        *appDeadHead = cur;
        cur = next;
    }
    return cur;
}
}   // namespace ns_BSResource_Streamer_PruneHeadProcessed_ScaleformFile

// @f4 0x142118e80  bsresource/bsresourceentryqueue.h:47
namespace ns_BSResource_EntryQueue_Push_ScaleformFile {
// BSResource::EntryQueue<BSResource::Entry<ScaleformFile::FileData*, ...::CArgs> >::Push
// src: PC_PDB_2019 0x142118e80
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long milliseconds);

namespace BSResource {

struct BSSpinLock
{
    volatile long lLock;
};

struct LocalEntry
{
    char pad[0x18];
    LocalEntry* pNext;
};

struct LocalEntryQueue
{
    volatile long lLock;
    int pad04;
    LocalEntry* pHead;
    LocalEntry** ppTail;

    void BSResource_EntryQueue_Push_ScaleformFile(LocalEntry* apEntry);
};

void LocalEntryQueue::BSResource_EntryQueue_Push_ScaleformFile(LocalEntry* apEntry)
{
    if (apEntry)
    {
        unsigned int spins = 0;
        while (_InterlockedCompareExchange(&lLock, 1, 0) != 0)
        {
            if (spins < 10000)
            {
                ++spins;
                Sleep(0);
            }
            else
            {
                Sleep(1);
            }
        }
        _mm_mfence();
        *ppTail = apEntry;
        ppTail = &apEntry->pNext;
        _mm_mfence();
        _InterlockedExchange(&lLock, 0);
    }
}

}
}   // namespace ns_BSResource_EntryQueue_Push_ScaleformFile

// @f4 0x142118f70  bsmenu/BSScaleformFileOpener.cpp:44
namespace ns_ScaleformFile_FileData_QEmptyFileData {
extern int BSFixedString_QEmptyString_local_static_guard;
extern int ScaleformFile_FileData_QEmptyFileData_instance;
extern int ScaleformFile_FileData_QEmptyFileData_local_static_guard;
extern unsigned char str_empty[];
extern unsigned char BSFixedString_QEmptyString_empty[];
extern unsigned char instance_TextName_pData[];
void BSFixedString_ctor_char(void*, void*);
void BSFixedString_ctor_2(void*, void*);
void atexit_atonexit(void (*)());
void atexit_BSFixedString_QEmptyString_empty();
void atexit_ScaleformFile_FileData_QEmptyFileData_instance();

void* ScaleformFile_FileData_QEmptyFileData()
{
    if ((ScaleformFile_FileData_QEmptyFileData_local_static_guard & 1) == 0)
    {
        ScaleformFile_FileData_QEmptyFileData_local_static_guard = ScaleformFile_FileData_QEmptyFileData_local_static_guard | 1;
        if ((BSFixedString_QEmptyString_local_static_guard & 1) == 0)
        {
            BSFixedString_QEmptyString_local_static_guard = BSFixedString_QEmptyString_local_static_guard | 1;
            BSFixedString_ctor_char(BSFixedString_QEmptyString_empty, str_empty);
            atexit_atonexit(atexit_BSFixedString_QEmptyString_empty);
        }
        ScaleformFile_FileData_QEmptyFileData_instance = 0;
        BSFixedString_ctor_2(instance_TextName_pData, BSFixedString_QEmptyString_empty);
        atexit_atonexit(atexit_ScaleformFile_FileData_QEmptyFileData_instance);
    }
    return &ScaleformFile_FileData_QEmptyFileData_instance;
}
}   // namespace ns_ScaleformFile_FileData_QEmptyFileData

// @f4 0x1421191c0  Scaleform/src/kernel/SF_File.h:452
namespace ns_Scaleform_MemoryFile_Read {
struct MemoryFile {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    char* data;
    uint32_t capacity;
    uint32_t position;
};

int Scaleform_MemoryFile_Read(MemoryFile* self, void* pbufer, int numBytes)
{
    int position = self->position;
    int capacity = self->capacity;
    int available = capacity - position;

    if (position + numBytes > capacity)
        numBytes = available;

    if (numBytes > 0) {
        memcpy(pbufer, self->data + position, numBytes);
        self->position += numBytes;
    }

    return numBytes;
}
}   // namespace ns_Scaleform_MemoryFile_Read

// @f4 0x142119210  bsresource/BSResourceEntryDB.h:534
namespace ns_BSResource_EntryDBBase_Release_ScaleformFile {
extern "C" bool BSResource_EntryDBBaseUtil_ReleaseEntryAction(EntryNode* apEntry);
extern "C" void BSResource_EntryQueue_Push_ScaleformFile(void* apQueue, EntryNode* apEntry);

struct QueueSlot {
    EntryNode* pHead;
    EntryNode** ppTail;
    uint64_t uiLock;

    void Push(EntryNode* apEntry) {
        BSResource_EntryQueue_Push_ScaleformFile(this, apEntry);
    }
};

struct BucketQueue {
    QueueSlot Buckets[2];
    volatile uint32_t uiStep;

    __forceinline void Push(EntryNode* apEntry) {
        uint32_t s = uiStep + 1U;
        Buckets[s & 1U].Push(apEntry);
    }
};

struct EntryDBBase {
    uint64_t aHeader[272];
    BucketQueue Queue;

    void Release(EntryNode* apEntry);
};

// src: PC_PDB_2019 0x142119210
void EntryDBBase::Release(EntryNode* apEntry) {
    if (BSResource_EntryDBBaseUtil_ReleaseEntryAction(apEntry)) {
        Queue.Push(apEntry);
    }
}
}   // namespace ns_BSResource_EntryDBBase_Release_ScaleformFile

// @f4 0x142119260  bsresource/BSResourceEntryDB.h:315
namespace ns_BSResource_RHandleType_Release_ScaleformFile {
extern "C" bool BSResource_EntryDBBaseUtil_ReleaseEntryAction(EntryNode* apEntry);
extern "C" void BSResource_EntryQueue_Push_ScaleformFile(void* apQueue, EntryNode* apEntry);

struct QueueSlot {
    EntryNode* pHead;
    EntryNode** ppTail;
    uint64_t uiLock;

    void Push(EntryNode* apEntry) {
        BSResource_EntryQueue_Push_ScaleformFile(this, apEntry);
    }
};

struct BucketQueue {
    QueueSlot Buckets[2];
    volatile uint32_t uiStep;

    __forceinline void Push(EntryNode* apEntry) {
        uint32_t s = uiStep + (2U - 1U);
        Buckets[s & (2U - 1U)].Push(apEntry);
    }
};

struct EntryDBMgr {
    uint64_t aHeader[304];
    BucketQueue ReleaseQueue;
};

extern "C" EntryDBMgr* BSTSingletonSDMBase_pinstanceS_ScaleformFile;

// src: PC_PDB_2019 0x142119260
void ReleaseHandle(EntryNode* apEntry) {
    if (apEntry) {
        EntryDBMgr* db = BSTSingletonSDMBase_pinstanceS_ScaleformFile;
        if (BSResource_EntryDBBaseUtil_ReleaseEntryAction(apEntry)) {
            db->ReleaseQueue.Push(apEntry);
        }
    }
}
}   // namespace ns_BSResource_RHandleType_Release_ScaleformFile

// @f4 0x1421192b0  bsresource/BSResourceEntryDB.h:588
namespace ns_BSResource_EntryDBBase_ReleaseEntry_ScaleformFile {
extern "C" {
extern char BSResource_REntryCache_deadbeef_ScaleformFile;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
bool __fastcall ScaleformFile_DBTraits_IsReleasable(void* entry, void* data);
void* __fastcall ScaleformFile_FileData_QEmptyFileData();
void __fastcall BSFixedString_dtor(void* str);
void __fastcall BSResource_EntryBase_dtor(void* entry);
void __fastcall MemoryManager_UpdateInitState(void* mgr, uint32_t* state);
void __fastcall MemoryManager_Deallocate(void* mgr, void* ptr, bool aligned);
void __fastcall BSResource_EntryQueue_Push_ScaleformFile(void* queue, void* entry);
}

namespace BSResource {

struct VolInt {
    volatile long v;
    explicit VolInt(long x) : v(x) {}
};

struct Entry {
    uint32_t uiHash;
    uint32_t pad04[2];
    VolInt uiState;
    uint8_t pad10[0x10];
    void* pData;
};

struct Queue {
    uint8_t pad00[0x18];
};

struct EntryDBBase {
    uint8_t pad00[0x80];
    VolInt kLock;
    uint32_t pad84;
    Entry** ppTable;
    uint32_t uiCapacity;
    uint32_t uiTombstones;
    uint32_t uiCount;
    uint8_t pad9c[0x7e4];
    Queue aQueues[0x2];

    void ReleaseEntry(Entry* apEntry, uint32_t auiSlot);
};

// Releases a resource cache entry or defers it to a release queue if locked.
// src: PC_PDB_2019 0x1421192b0
void EntryDBBase::ReleaseEntry(Entry* apEntry, uint32_t auiStep) {
    VolInt desired((long)0x80000000);
    VolInt expected(0);
    uint32_t res = 1;
    if (_InterlockedCompareExchange(&kLock.v, desired.v, expected.v) == 0) {
        _mm_mfence();
        res = 2;
        if (ScaleformFile_DBTraits_IsReleasable(apEntry, &apEntry->pData)) {
            VolInt des2((long)0x70000000);
            VolInt exp2((long)0x40000000);
            if (_InterlockedCompareExchange(&apEntry->uiState.v, des2.v, exp2.v) == 0x40000000) {
                uint32_t cap = uiCapacity;
                uint32_t mask = cap - 1;
                uint32_t idx = apEntry->uiHash & mask;
                Entry** table = ppTable;
                res = 3;
                uint32_t rem = cap;
                do {
                    Entry* cur = table[idx];
                    if (cur == apEntry) {
                        table[idx] = reinterpret_cast<Entry*>(&BSResource_REntryCache_deadbeef_ScaleformFile);
                        ++uiTombstones;
                        --uiCount;
                        res = 0;
                        break;
                    }
                    if (cur == 0) {
                        rem = 1;
                    } else {
                        idx = (idx * 5 + 1) & mask;
                    }
                } while (--rem != 0);
            }
        }
        _mm_mfence();
        VolInt zero(0);
        _InterlockedExchange(&kLock.v, zero.v);
    }

    if (res == 0 || res == 3) {
        void* pData = apEntry->pData;
        apEntry->pData = 0;
        if (pData != ScaleformFile_FileData_QEmptyFileData()) {
            if (pData) {
                BSFixedString_dtor(static_cast<uint8_t*>(pData) + 8);
            }
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, pData, false);
        }
        BSResource_EntryBase_dtor(apEntry);
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apEntry, false);
    } else {
        BSResource_EntryQueue_Push_ScaleformFile(&aQueues[(auiStep - 1) & 0x1], apEntry);
    }
}

} // namespace BSResource
}   // namespace ns_BSResource_EntryDBBase_ReleaseEntry_ScaleformFile

// @f4 0x142119650  bscore/bstintrusiverbtree.h:204
namespace ns_BSTIntrusiveRBTree_Remove_ScaleformFile {
struct Node;
extern "C" bool BSTIntrusiveRBTree_RebalanceAfterRemove_ScaleformFile_FileData_2_LeftRight(Node** root, Node** fixNode, Node** fixParent);
extern "C" bool BSTIntrusiveRBTree_RebalanceAfterRemove_ScaleformFile_FileData_2_RightLeft(Node** root, Node** fixNode, Node** fixParent);

struct Node {
    uint8_t pad_0[0x10];
    Node* left;
    Node* right;
    Node** root;
    uintptr_t parentColor;
};

// Unlinks and rebalances a red-black tree node.
// src: PC_PDB_2019 0x142119650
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
                ? BSTIntrusiveRBTree_RebalanceAfterRemove_ScaleformFile_FileData_2_LeftRight(rootPtr, &fixNode, &pparent)
                : BSTIntrusiveRBTree_RebalanceAfterRemove_ScaleformFile_FileData_2_RightLeft(rootPtr, &fixNode, &pparent)) {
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
}   // namespace ns_BSTIntrusiveRBTree_Remove_ScaleformFile

// @f4 0x1421197f0  bscore/BSTObjectArena.h:105
namespace ns_BSTObjectArena_RemoveHeadPage_ScaleformFile {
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

void BSTObjectArena_RemoveHeadPage_ScaleformFile(List* list, bool abFreeMemory)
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
}   // namespace ns_BSTObjectArena_RemoveHeadPage_ScaleformFile

// @f4 0x142119870  bsresource/bsresourceentrycache.h:881
namespace ns_BSResource_REntryCache_RemoveTombstones_ScaleformFile {
extern "C" void BSTObjectArenaScrapAllocBase_ctor(void* q);
extern "C" void* BSTObjectArenaScrapAlloc_Allocate(void* q, size_t size);
extern "C" void BSTObjectArena_dtor_ScaleformFile(void* q);
extern "C" uint8_t BSResource_REntryCache_deadbeef_ScaleformFile_address;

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
        BSTObjectArena_dtor_ScaleformFile(this);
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
// src: PC_PDB_2019 0x142119870
void BSTScatterTable::RehashClearTombstones() {
    if (count != 0) {
        ChunkQueue arena;
        for (uint32_t i = 0; i < bucketCount; ++i) {
            Entry* const* slot = &buckets[i];
            Entry* e = *slot;
            if (e && e != (Entry*)&BSResource_REntryCache_deadbeef_ScaleformFile_address) {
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
}   // namespace ns_BSResource_REntryCache_RemoveTombstones_ScaleformFile

// @f4 0x142119af0  bsresource/bsresourcestreamer.h:478
namespace ns_BSResource_Streamer_Reschedule_ScaleformFile {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long);

namespace CombinedCellGeometryStreaming {

enum { RequestCapacity = 2, TableCapacity = 2 * RequestCapacity };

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
extern StreamRequest BSResource_StreamerTraits_MaxKeyValue_ScaleformFile;
extern StreamRequest* BSTIntrusiveRBTree_Search_ScaleformFile(StreamRequest*, const StreamRequestKey&);
extern void BSTIntrusiveRBTree_Remove_ScaleformFile(StreamRequest*);
extern void BSTIntrusiveRBTree_Insert_ScaleformFile(StreamRequest**, StreamRequest*, StreamRequest**);
extern StreamRequest* BSTLocklessQueue_PtrMultiProdCons_Next_ScaleformFile(IncomingQueue*);
extern void BSResource_Streamer_ReleaseRequestList_ScaleformFile(Streamer*, StreamRequest**);

struct Streamer {
    StreamRequest* slots[TableCapacity];
    __declspec(align(128)) StreamRequest requestPool[RequestCapacity];
    IncomingQueue incoming, freeRequests;
    unsigned char arguments[RequestCapacity][16];
    __declspec(align(128)) BSNonReentrantSpinLock lock;
    __declspec(align(64)) StreamRequest searchRequest;
    unsigned idGen;
    StreamRequest *root, *first, *removed;
    unsigned count;

    static StreamRequestKey keyFor(const StreamRequest* node) {
        return node ? StreamRequestKey(node) : StreamRequestKey(&BSResource_StreamerTraits_MaxKeyValue_ScaleformFile);
    }
    void insert(StreamRequest* item) {
        if (keyFor(item) < keyFor(first)) {
            first = item;
        }
        StreamRequest* result;
        BSTIntrusiveRBTree_Insert_ScaleformFile(&root, item, &result);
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

// src: RTTI and modding community. The BGSCombinedCellGeometryDB entry database forwards its load-priority
// merge to this streamer.
void BSResource_Streamer_Reschedule_ScaleformFile(Streamer* queue, unsigned aOld, unsigned aNew) {
    RequestList discard;
    {
        QueueGuard guard(queue->lock);
        queue->searchRequest.setPriority(aNew + 1);
        StreamRequest* pending = 0;
        StreamRequest* item = BSTIntrusiveRBTree_Search_ScaleformFile(queue->root, &queue->searchRequest);
        while (item && item->priority() <= aOld) {
            StreamRequest* next = item->successor();
            if (item == queue->first) {
                queue->first = next;
            }
            BSTIntrusiveRBTree_Remove_ScaleformFile(item);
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
        while (StreamRequest* entry = BSTLocklessQueue_PtrMultiProdCons_Next_ScaleformFile(&queue->incoming)) {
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
    BSResource_Streamer_ReleaseRequestList_ScaleformFile(queue, &discard.head);
}

} // namespace CombinedCellGeometryStreaming
}   // namespace ns_BSResource_Streamer_Reschedule_ScaleformFile

// @f4 0x142119ed0  bscore/BSTObjectArena.h:72
namespace ns_BSTObjectArena_Reserve_ScaleformFile {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;
struct Object7;

struct Object
{
    uint8_t pad0[0x10];
    Object6* m10; // +0x10
    Object2* m18; // +0x18
    Object3* m20; // +0x20
    Object7* m28; // +0x28
    void* m30; // +0x30
    int m38; // +0x38
};

struct Object2
{
    uint8_t pad0[0x400];
    unsigned char m400; // +0x400
};

struct Object3
{
    uint8_t pad0[0x400];
    void* m400; // +0x400
};

struct Object4
{
    uint8_t pad0[0x400];
    unsigned char m400; // +0x400
};

struct Object5
{
    void* m0; // +0x0
};

struct Object6
{
    void* m0; // +0x0
};

struct Object7
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void* BSTObjectArenaScrapAlloc_Allocate(Object*, int, void*);

void* BSTObjectArena_Reserve_ScaleformFile(Object* apArg1)
{
    void* value;
    void* result;
    Object5* sub;
    void* value6;
    Object7* value8;
    if (apArg1->m18 != 0)
    {
        if (apArg1->m28 != (void*)&apArg1->m18->m400)
        {
            goto L_72;
        }
    }
    Object4* value3;
    void* value4;
    if (apArg1->m20 != 0)
    {
        value = apArg1->m20;
        apArg1->m20 = (Object3*)apArg1->m20->m400;
        value3 = (Object4*)value;
        value4 = apArg1->m20->m400;
    }
    else
    {
        result = BSTObjectArenaScrapAlloc_Allocate(apArg1, 0x408, apArg1->m20);
        value3 = (Object4*)result;
        value4 = result;
    }
    if (value3 != 0)
    {
        sub = (Object5*)&value3->m400;
        sub->m0 = 0;
        value6 = apArg1->m10;
        apArg1->m10->m0 = value3;
        apArg1->m10 = (Object6*)sub;
    }
    apArg1->m18 = (Object2*)value3;
    apArg1->m28 = (Object7*)value3;
    if (apArg1->m30 == 0)
    {
        apArg1->m30 = value3;
    }
    L_72: ;
    value8 = apArg1->m28;
    ++apArg1->m38;
    apArg1->m28 = (Object7*)&value8->m8;
    return value8;
}
}   // namespace ns_BSTObjectArena_Reserve_ScaleformFile

// @f4 0x142119f60  bsresource/bsresourcestreamer.h:325
namespace ns_BSResource_Streamer_ScheduleRequest_ScaleformFile {
// addr: 0x1400f31f0
// src: PC_PDB_2019 0x1400f31f0
// src: public symbol name, PC_PDB_2019 0x1400f31f0

// request used as the key when a null request is compared
extern StreamRequest BSResource_StreamerTraits_MaxKeyValue_ScaleformFile;

// BSTIntrusiveRBTree::Insert
void BSTIntrusiveRBTree_Insert_ScaleformFile(StreamRequest*& aprRoot, StreamRequest* apNode, StreamRequest*& aprCurr);

// resource streamer with 1024 request slots
struct Streamer
{
    uint8_t pad00000[0x708];
    StreamRequest* pRoot;
    StreamRequest* pFirst;

    static const StreamRequestKey& GetKey(StreamRequest* apReq)
    {
        const StreamRequestKey& kKey = apReq ? StreamRequestKey(apReq) : StreamRequestKey(&BSResource_StreamerTraits_MaxKeyValue_ScaleformFile);
        const StreamRequestKey* pKey = &kKey;
        return *pKey;
    }

    // ScheduleRequest
    void BSResource_Streamer_ScheduleRequest_ScaleformFile(StreamRequest* apReq);
};

void Streamer::BSResource_Streamer_ScheduleRequest_ScaleformFile(StreamRequest* apReq)
{
    StreamRequest* pcurr;
    if (GetKey(apReq) < GetKey(pFirst))
        pFirst = apReq;
    BSTIntrusiveRBTree_Insert_ScaleformFile(pRoot, apReq, pcurr);
}
}   // namespace ns_BSResource_Streamer_ScheduleRequest_ScaleformFile

// @f4 0x142119ff0  bsresource/bsresourcestreamer.h:311
namespace ns_BSResource_Streamer_ScheduleRequestList_ScaleformFile {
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

extern TreeNode BSResource_StreamerTraits_MaxKeyValue_ScaleformFile;
extern "C" void BSTIntrusiveRBTree_Insert_ScaleformFile(void* tree, TreeNode* node, TreeNode** outInserted);

struct Owner {
    uint8_t headerBlock[0x708];
    void* treeRoot;
    TreeNode* minNode;
};

static inline bool KeyLess(const TreeNode* a, const TreeNode* b) {
    return static_cast<bool>((a->keyHi < b->keyHi) | ((a->keyHi == b->keyHi) & (a->keyLo < b->keyLo)));
}

// src: reasoned name (splice singly-linked node list into intrusive 128-bit key-ordered tree at offset 0x708)
void SpliceListToTree(Owner* owner, TreeNode** apHead) {
    TreeNode* node = *apHead;
    while (node != 0) {
        TreeNode* next = node->next;
        NodePtr curMin = owner->minNode ? NodePtr(owner->minNode) : NodePtr(&BSResource_StreamerTraits_MaxKeyValue_ScaleformFile);
        if (KeyLess(node, curMin.p)) {
            owner->minNode = node;
        }
        TreeNode* inserted;
        BSTIntrusiveRBTree_Insert_ScaleformFile(&owner->treeRoot, node, &inserted);
        node = next;
    }
    *apHead = 0;
}
}   // namespace ns_BSResource_Streamer_ScheduleRequestList_ScaleformFile

// @f4 0x14211a0b0  bscore/bstintrusiverbtree.h:349
namespace ns_BSTIntrusiveRBTree_Search_ScaleformFile {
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

extern TreeKey BSResource_StreamerTraits_MaxKeyValue_ScaleformFile;

struct KeyRef {
    KeyRef(const TreeKey* key) : key(key) {}
    const TreeKey* key;
};

TreeNode* BSTIntrusiveRBTree_Search_LipSynchAnim(TreeNode* apTreeRoot, const TreeKey* const& arKey)
{
    TreeNode* result = 0;
    KeyRef best(&BSResource_StreamerTraits_MaxKeyValue_ScaleformFile);
    while (apTreeRoot) {
        const TreeKey& key = *arKey;
        bool sameHigh = best.key->high == key.high;
        bool sameLow = best.key->low == key.low;
        if (sameHigh & sameLow)
            break;
        const KeyRef& ref = apTreeRoot ? KeyRef(&apTreeRoot->key) : KeyRef(&BSResource_StreamerTraits_MaxKeyValue_ScaleformFile);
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
}   // namespace ns_BSTIntrusiveRBTree_Search_ScaleformFile

// @f4 0x14211a1e0  bsresource/bsresourceentrycache.h:814
namespace ns_BSResource_REntryCache_Search_ScaleformFile {
namespace BSResource {

struct ID {
    uint32_t file;
    uint32_t ext;
    uint32_t dir;

    uint64_t FileID() const {
        return (static_cast<uint64_t>(ext) << 32) | file;
    }

    bool operator==(const ID& rhs) const {
        return (FileID() == rhs.FileID()) & (dir == rhs.dir);
    }
};

struct CacheEntry {
    ID id;
};

struct EntryCache {
    uint64_t reserved00;
    CacheEntry** entries;
    uint32_t capacity;

    CacheEntry** BSResource_REntryCache_Search_ScaleformFile(const ID& arID, const CacheEntry* const apTombstone) const;
};

CacheEntry** EntryCache::BSResource_REntryCache_Search_ScaleformFile(const ID& arID, const CacheEntry* const apTombstone) const
{
    CacheEntry** result = 0;
    uint32_t remaining = capacity;
    uint32_t mask = remaining - 1;
    uint32_t index = arID.file & mask;
    do {
        CacheEntry** slot = &entries[index];
        CacheEntry* entry = *slot;
        if (!entry) {
            if (!result) {
                result = slot;
            }
            remaining = 1;
        } else if (entry == apTombstone) {
            if (!result) {
                result = slot;
            }
            index = (index * 5 + 1) & mask;
        } else if (entry->id == arID) {
            result = slot;
            remaining = 1;
        } else {
            index = (index * 5 + 1) & mask;
        }
    } while (--remaining != 0);
    return result;
}

}
}   // namespace ns_BSResource_REntryCache_Search_ScaleformFile

// @f4 0x14211a2a0  Scaleform/src/kernel/SF_File.h:486
namespace ns_Scaleform_MemoryFile_Seek {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

struct MemoryFile
{
    uint8_t unknown000[0x20];
    int currentPosition;
    int seekPosition;
};

int Scaleform_MemoryFile_Seek(MemoryFile* object, int offset, int origin)
{
    switch (origin)
    {
    case 0:
        object->seekPosition = offset;
        return offset;
    case 1:
        object->seekPosition += offset;
        break;
    case 2:
        object->seekPosition = object->currentPosition - offset;
        return object->seekPosition;
    }
    return object->seekPosition;
}
}   // namespace ns_Scaleform_MemoryFile_Seek

// @f4 0x14211a2d0  Scaleform/src/kernel/SF_File.h:190
namespace ns_Scaleform_File_SeekToBegin {
struct File;

struct File
{
    virtual void vf0();
    virtual void GetFilePath();
    virtual void IsValid();
    virtual void IsWritable();
    virtual void Tell();
    virtual void LTell();
    virtual void GetLength();
    virtual void LGetLength();
    virtual void GetErrorCode();
    virtual void Write();
    virtual void Read();
    virtual void SkipBytes();
    virtual void BytesAvailable();
    virtual void Flush();
    virtual void Seek(int, int);
};


void Scaleform_File_SeekToBegin(File* apArg1)
{
    apArg1->Seek(0, 0);
}
}   // namespace ns_Scaleform_File_SeekToBegin

// @f4 0x14211a2e0  bsresource/bsresourcestreamer.h:131
struct FlagHolder {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t uiFlags;   // 28
};

// Sets or clears bit 0 of the 64-bit flags at +0x28
void BSResource_StreamerTraits_RBTNodeAccess_SetBlack(FlagHolder* apObj, bool abSet) {
    if (abSet)
        apObj->uiFlags |= 1;
    else
        apObj->uiFlags &= ~static_cast<uint64_t>(1);
}

// @f4 0x14211a2f0  bsresource/bsresourcestreamer.h:147
namespace ns_BSResource_StreamerTraits_RBTNodeAccess_SetLeftChild {
struct Obj
{
    char pad[16];
    __int64 f;
};

void BSResource_StreamerTraits_RBTNodeAccess_SetLeftChild(Obj* apReq, __int64 apChild)
{
    apReq->f = apChild;
}
}   // namespace ns_BSResource_StreamerTraits_RBTNodeAccess_SetLeftChild

// @f4 0x14211a300  bscore/bstintrusiverbtree.h:30
namespace ns_BSTIntrusiveRBTree_LeftRight_SetOtherSide_ScaleformFile {
// Object that keeps a reference-counted pointer at 0x18; the leading fields are not known yet.
class RefPtrHandle {
public:
    void BSTIntrusiveRBTree_LeftRight_SetOtherSide_ScaleformFile(void* object);

    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
};

// Stores the object pointer without taking a reference.
void RefPtrHandle::BSTIntrusiveRBTree_LeftRight_SetOtherSide_ScaleformFile(void* apChild) {
    unk18 = apChild;
}
}   // namespace ns_BSTIntrusiveRBTree_LeftRight_SetOtherSide_ScaleformFile

// @f4 0x14211a310  bscore/bstintrusiverbtree.h:38
namespace ns_BSTIntrusiveRBTree_RightLeft_SetOtherSide_ScaleformFile {
// src: PC_PDB_2019 0x14211a310
// RightLeft helper: relink the parent's "other" side to the given child.
struct StreamRequest
{
    void* pLeft;   // 0x00
    void* pRight;  // 0x08
    void* pOther;  // 0x10
};

void BSTIntrusiveRBTree_RightLeft_SetOtherSide_ScaleformFile(StreamRequest* apParent, StreamRequest* apChild)
{
    apParent->pOther = apChild;
}
}   // namespace ns_BSTIntrusiveRBTree_RightLeft_SetOtherSide_ScaleformFile

// @f4 0x14211a320  bsresource/bsresourcestreamer.h:137
namespace ns_BSResource_StreamerTraits_RBTNodeAccess_SetParent_ScaleformFile {
// src: PC_PDB_2019 0x14211a320
struct StreamRequest {
    uintptr_t unk00;
    uintptr_t unk08;
    uintptr_t unk10;
    uintptr_t unk18;
    uintptr_t unk20;
    uintptr_t parentAndFlag; // +0x28
};

void BSResource_StreamerTraits_RBTNodeAccess_SetParent_ScaleformFile(StreamRequest* apReq, StreamRequest* apParent)
{
    apReq->parentAndFlag &= 1;
    apReq->parentAndFlag |= reinterpret_cast<uintptr_t>(apParent);
}
}   // namespace ns_BSResource_StreamerTraits_RBTNodeAccess_SetParent_ScaleformFile

// @f4 0x14211a330  bsresource/bsresourcestreamer.h:55
namespace ns_BSResource_StreamerTraits_StreamRequest_SetPriority_ScaleformFile {
// src: PC_PDB_2019 0x14211a330
//
// StreamRequest::SetPriority: the priority fills the high half of the request's
// 64-bit id/priority word, and the low half is set to all ones.

namespace ScaleformFile
{
struct FileData;
struct DBTraits;
}

namespace BSResource
{
template <class Traits>
class EntryDB
{
};

template <class Traits, class TDB>
struct EntryDBTraits
{
	struct CArgs
	{
	};
};

template <class T, class Args, class TDB>
class Entry
{
};

template <class T, int N>
class RHandleType
{
};

template <class T, int N>
class StreamerTraits
{
public:
	class StreamRequest
	{
	public:
		void SetPriority(unsigned int aPriority);

		unsigned __int64 m_priority;   // +0
	};
};
}

void BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<ScaleformFile::FileData*, BSResource::EntryDBTraits<ScaleformFile::DBTraits, BSResource::EntryDB<ScaleformFile::DBTraits> >::CArgs, BSResource::EntryDB<ScaleformFile::DBTraits> >, 2>, 2>::StreamRequest::SetPriority(unsigned int aPriority)
{
	m_priority = (m_priority & 0xFFFFFFFFull) | ((unsigned __int64)aPriority << 32);
}
}   // namespace ns_BSResource_StreamerTraits_StreamRequest_SetPriority_ScaleformFile

// @f4 0x14211a350  bsresource/bsresourcestreamer.h:133
// src: REASONED 0x14211a350
//
// Sets or clears bit 0 of the 64-bit word at +0x28 according to the argument.
// Nothing in the executable names the class or the flag, so both are named for
// what the code does.

class FlagWord
{
public:
	void SetFlag(bool a_bValue);

private:
	unsigned char      m_reserved[0x28];
	unsigned long long m_flags;        // +0x28
};

void FlagWord::SetFlag(bool a_bValue)
{
	if (a_bValue)
		m_flags &= ~1ull;
	else
		m_flags |= 1ull;
}

// @f4 0x14211a360  bsresource/bsresourcestreamer.h:149
namespace ns_BSResource_StreamerTraits_RBTNodeAccess_SetRightChild_ScaleformFile {
// Object that keeps a reference-counted pointer at 0x18; the leading fields are not known yet.
class RefPtrHandle {
public:
    void BSResource_StreamerTraits_RBTNodeAccess_SetRightChild_ScaleformFile(void* object);

    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
};

// Stores the object pointer without taking a reference.
void RefPtrHandle::BSResource_StreamerTraits_RBTNodeAccess_SetRightChild_ScaleformFile(void* apChild) {
    unk18 = apChild;
}
}   // namespace ns_BSResource_StreamerTraits_RBTNodeAccess_SetRightChild_ScaleformFile

// @f4 0x14211a370  bsresource/BSResourceEntryDB.h:1198
namespace ns_BSResource_EntryDBBase_SetRootLocation {
struct Obj
{
    __int64 f;
    void BSResource_EntryDBBase_SetRootLocation(__int64 v);
};

void Obj::BSResource_EntryDBBase_SetRootLocation(__int64 apRootLocation)
{
    f = apRootLocation;
}
}   // namespace ns_BSResource_EntryDBBase_SetRootLocation

// @f4 0x14211a380  bsresource/bsresourcestreamer.h:153
namespace ns_BSResource_StreamerTraits_RBTNodeAccess_SetRootPtr_ScaleformFile {
struct Obj
{
    char pad[32];
    __int64 f;
};

void BSResource_StreamerTraits_RBTNodeAccess_SetRootPtr_ScaleformFile(Obj* apReq, __int64 appRoot)
{
    apReq->f = appRoot;
}
}   // namespace ns_BSResource_StreamerTraits_RBTNodeAccess_SetRootPtr_ScaleformFile

// @f4 0x14211a390  bscore/bstintrusiverbtree.h:29
namespace ns_BSTIntrusiveRBTree_LeftRight_SetThisSide_ScaleformFile {
struct Obj
{
    char pad[16];
    __int64 f;
};

void BSTIntrusiveRBTree_LeftRight_SetThisSide_ScaleformFile(Obj* apParent, __int64 apChild)
{
    apParent->f = apChild;
}
}   // namespace ns_BSTIntrusiveRBTree_LeftRight_SetThisSide_ScaleformFile

// @f4 0x14211a3a0  bscore/bstintrusiverbtree.h:37
namespace ns_BSTIntrusiveRBTree_RightLeft_SetThisSide_ScaleformFile {
// Object that keeps a reference-counted pointer at 0x18; the leading fields are not known yet.
class RefPtrHandle {
public:
    void BSTIntrusiveRBTree_RightLeft_SetThisSide_ScaleformFile(void* object);

    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
};

// Stores the object pointer without taking a reference.
void RefPtrHandle::BSTIntrusiveRBTree_RightLeft_SetThisSide_ScaleformFile(void* apChild) {
    unk18 = apChild;
}
}   // namespace ns_BSTIntrusiveRBTree_RightLeft_SetThisSide_ScaleformFile

// @f4 0x14211a3b0  Scaleform/src/kernel/SF_File.h:469
struct BufferState {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint32_t capacity;
    uint32_t size;
};

uint32_t Scaleform_MemoryFile_SkipBytes(BufferState* state, uint32_t count)
{
    uint32_t size = state->size;
    uint32_t capacity = state->capacity;

    if ((int)(size + count) > (int)capacity)
        count = capacity - size;

    state->size = size + count;
    return count;
}

// @f4 0x14211a3e0  bscore/bstlocklessqueue.h:215
// Empty stub: returns immediately without touching any state.
void BSTLocklessQueue_PtrMultiProdCons_Sync_ScaleformFile() {
}

// @f4 0x14211a3f0  bsresource/bsresourcestreamer.h:191
struct StreamEntry
{
    uint8_t unknown000[0x30];
    StreamEntry** slot;
    uint64_t unknown038;
};

struct StreamSlotArray
{
    StreamEntry* slots[4];
    uint8_t unknown020[0x6f8];
    StreamEntry* sentinel;
    uint32_t count;
};

void BSResource_Streamer_TableInsert_ScaleformFile(StreamSlotArray* object, StreamEntry* entry)
{
    uint32_t chosen = 4;
    uint32_t index = (uint32_t)(entry->unknown038 >> 4) & 3;
    uint32_t remaining = 4;
    while (chosen == 4 && remaining != 0)
    {
        StreamEntry* current = object->slots[index];
        if (current == NULL || current == object->sentinel)
            chosen = index;
        index = (index + 1) & 3;
        --remaining;
    }
    StreamEntry** slot = &object->slots[chosen];
    entry->slot = slot;
    *slot = entry;
    ++object->count;
}

// @f4 0x14211a450  bsresource/bsresourcestreamer.h:211
void BSResource_Streamer_TableRemove_ScaleformFile(int64_t self,int64_t apReq)
{
  **(uint64_t **)(apReq + 0x30) = *(uint64_t *)(self + 0x718);
  *(uint64_t *)(apReq + 0x30) = 0;
  *(int *)(self + 0x720) = *(int *)(self + 0x720) + -1;
  return;
}

// @f4 0x14211a470  Scaleform/src/kernel/SF_File.h:429
namespace ns_Scaleform_MemoryFile_Tell {
// src: PC_PDB_2019 0x14211a470
namespace Scaleform {
class MemoryFile {
public:
    virtual int Tell();
};
}

int Scaleform::MemoryFile::Tell()
{
    return *reinterpret_cast<const int*>(reinterpret_cast<const char*>(this) + 0x24);
}
}   // namespace ns_Scaleform_MemoryFile_Tell

// @f4 0x14211a480  bsresource/bsresourceentrycache.h:156
namespace ns_BSResource_REntryCache_TryAcquireWriteOrResetCtrl_ScaleformFile {
// solved-twin starting_draft (f4decomp maintainers), ported by TW-twin-1 (kylechoidev)

extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);

union LockVal {
    volatile long raw;
};

bool BSResource_REntryCache_TryAcquireWriteOrResetCtrl_ScaleformFile(LockVal* lockVal, uint32_t* arSleeper) {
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
}   // namespace ns_BSResource_REntryCache_TryAcquireWriteOrResetCtrl_ScaleformFile

// @f4 0x14211a540  bsresource/bsresourcestreamer.h:352
namespace ns_BSResource_Streamer_UnscheduleRequest_ScaleformFile {
struct Object;

struct Object
{
    uint8_t pad0[0x710];
    void* m710; // +0x710
};

void* BSTIntrusiveRBTree_Iterate_ScaleformFile(void*, void*);
void BSTIntrusiveRBTree_Remove_ScaleformFile(void*);

void BSResource_Streamer_UnscheduleRequest_ScaleformFile(Object* apArg1, void* apReq)
{
    if (apReq == apArg1->m710)
    {
        apArg1->m710 = BSTIntrusiveRBTree_Iterate_ScaleformFile(apReq, apReq);
    }
    BSTIntrusiveRBTree_Remove_ScaleformFile(apReq);
}
}   // namespace ns_BSResource_Streamer_UnscheduleRequest_ScaleformFile

// @f4 0x14211a5b0  bsresource/BSResourceEntryDB.h:1377
namespace ns_BSResource_EntryDB_ScaleformFile_DBTraits_UserFlush {
// BGSActionData virtual slot 2: returns zero.
class BGSActionData {
public:
    virtual int BSResource_EntryDB_ScaleformFile_DBTraits_UserFlush();
};

int BGSActionData::BSResource_EntryDB_ScaleformFile_DBTraits_UserFlush() {
    return 0;
}
}   // namespace ns_BSResource_EntryDB_ScaleformFile_DBTraits_UserFlush

// @f4 0x14211a5c0  Scaleform/src/kernel/SF_File.h:447
namespace ns_Scaleform_MemoryFile_Write {
// BGSActionData virtual slot 2: returns zero.
class BGSActionData {
public:
    virtual int Scaleform_MemoryFile_Write();
};

int BGSActionData::Scaleform_MemoryFile_Write() {
    return 0;
}
}   // namespace ns_Scaleform_MemoryFile_Write

// @f4 0x142b15b50  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_ScaleformFile {
void atexit_BSResource_StreamerTraits_MaxKeyValue_ScaleformFile();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_ScaleformFile()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_ScaleformFile);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_ScaleformFile

// @f4 0x142b15b60  bsmenu/BSScaleformFileOpener.cpp:135
namespace ns_init_ScaleformFile_GFXExt {
extern unsigned char GFXExt[];
void BSResource_ID_ctor_char_BSResourceID(void*, const char*);

void init_ScaleformFile_GFXExt()
{
    BSResource_ID_ctor_char_BSResourceID(GFXExt, ".gfx");
}
}   // namespace ns_init_ScaleformFile_GFXExt

// @f4 0x142b15b80  bsmenu/BSScaleformFileOpener.cpp:134
namespace ns_init_ScaleformFile_SWFExt {
struct FixedString;
extern FixedString SWFExt;

FixedString* BSResource_ID_ctor_char_BSResourceID(FixedString* string, const char* text);

void init_ScaleformFile_SWFExt()
{
    BSResource_ID_ctor_char_BSResourceID(&SWFExt, ".swf");
}
}   // namespace ns_init_ScaleformFile_SWFExt

// @f4 0x142c01560
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_ScaleformFile {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_ScaleformFile()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_ScaleformFile

// @f4 0x142c01570
namespace ns_atexit_ScaleformFile_FileData_QEmptyFileData_instance {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char instance_TextName_pData;
void BSFixedString_dtor(void *object);

void atexit_ScaleformFile_FileData_QEmptyFileData_instance() { BSFixedString_dtor(&instance_TextName_pData); }
}   // namespace ns_atexit_ScaleformFile_FileData_QEmptyFileData_instance
