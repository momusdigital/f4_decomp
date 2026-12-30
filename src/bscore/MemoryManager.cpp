// Functions of bscore/MemoryManager in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include "BSSpinLock.h"
#include <intrin.h>
#include <stdint.h>
#include <malloc.h>
#include <string.h>
#include <windows.h>
#include <stdlib.h>
#include <cctype>
#include <ctype.h>
#include <cstdint>
#include "shared/BSTArrayIterator.h"

// @f4 0x141b0de20  bscore/MemoryManager.cpp:99
namespace ns_MemoryManagement_RegisterSink {
struct Object;
struct Owner;
Owner* BSTSingletonImplicit_MemoryManagement_PMPEventSource_QInstance(Object* object);
void BSTEventSource_MemoryManagement_PMPEvent_RegisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void MemoryManagement_RegisterSink(Object* apSink)
{
    BSTEventSource_MemoryManagement_PMPEvent_RegisterSink(BSTSingletonImplicit_MemoryManagement_PMPEventSource_QInstance(apSink), apSink);
}
}   // namespace ns_MemoryManagement_RegisterSink

// @f4 0x141b0de50  bscore/MemoryManager.cpp:103
namespace ns_MemoryManagement_UnregisterSink {
struct Object;
struct Owner;
Owner* BSTSingletonImplicit_MemoryManagement_PMPEventSource_QInstance(Object* object);
void BSTEventSource_MemoryManagement_PMPEvent_UnregisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void MemoryManagement_UnregisterSink(Object* apSink)
{
    BSTEventSource_MemoryManagement_PMPEvent_UnregisterSink(BSTSingletonImplicit_MemoryManagement_PMPEventSource_QInstance(apSink), apSink);
}
}   // namespace ns_MemoryManagement_UnregisterSink

// @f4 0x141b0de80  bscore/MemoryManager.cpp:524
namespace ns_MemoryManager_dtor {
// MemoryManager destructor: destroys the global store, its two owned stores and every heap, frees the heap tables
// and clears the heap map.

// Destroys the global store; the 2019 PC symbols give only a folded, unverified name for this address.
void BSThreadEvent_KillSDM();

// A heap or store owned by the memory manager.  src: reasoned name
class Store
{
public:
    virtual ~Store();
};

// src: PC_PDB_2019 (class name)
class MemoryManager
{
public:
    ~MemoryManager();

    // src: PC_PDB_2019 0x1400048a0
    static MemoryManager& Instance();

    bool initialized;               // src: reasoned name
    uint16_t heapCount;             // src: reasoned name
    uint16_t blockHeapCount;        // src: reasoned name
    Store** heaps;          // src: reasoned name
    void* pAllowOtherContextAllocs;
    void* heapMap[127];             // src: reasoned name
    uint64_t pThreadScrapHeap;
    Store** blockHeaps;     // src: reasoned name
    uint64_t pBigAllocHeap;
    uint64_t pEmergencyHeap;
    Store* pSmallBlockAllocator;
    Store* pCompactingStore;
};

// src: PC_PDB_2019 0x140003ec0
void FreeUnalignedMemory(MemoryManager* manager, void* block);

// src: PC_PDB_2019 0x141b0de80
MemoryManager::~MemoryManager()
{
    BSThreadEvent_KillSDM();
    if (pCompactingStore) {
        pCompactingStore->~Store();
        pCompactingStore = 0;
    }
    if (pSmallBlockAllocator) {
        pSmallBlockAllocator->~Store();
        pSmallBlockAllocator = 0;
    }
    if (heaps) {
        while (heapCount > 0) {
            Store* heap = heaps[heapCount - 1];
            heaps[heapCount - 1] = 0;
            --heapCount;
            delete heap;
        }
        Store** heapTable = heaps;
        FreeUnalignedMemory(&MemoryManager::Instance(), heapTable);
    }
    memset(heapMap, 0, sizeof(heapMap));
    initialized = false;
    if (pAllowOtherContextAllocs) {
        FreeUnalignedMemory(&MemoryManager::Instance(), pAllowOtherContextAllocs);
    }
    if (blockHeaps) {
        for (uint16_t i = 0; i < blockHeapCount - 1; ++i) {
            delete blockHeaps[i];
            blockHeaps[i] = 0;
        }
        Store** blockHeapTable = blockHeaps;
        FreeUnalignedMemory(&MemoryManager::Instance(), blockHeapTable);
    }
}
}   // namespace ns_MemoryManager_dtor

// @f4 0x141b0dff0  bscore/MemoryManager.cpp:1217
namespace ns_MemoryManager_AllocateCompactable {
extern __declspec(thread) bool ThreadLocalSettings_bAllowCleanCompactingStoreST;

bool CompactingStore_Store_AllocateAlign(void* stream, uint64_t unk1, uint64_t unk2, void* target, uint64_t offset, uint64_t size, void* context, bool retry, bool force);
void CompactingStore_Store_FlushBatchDeallocates(void* stream);
void CompactingStore_Store_RequestCompactForSize(void* stream, uint64_t end);
void BSSmallBlockAllocator_RequestDecommit(void* owner);

struct MemoryManager
{
    uint64_t unk000;
    uint64_t unk008;
    uint64_t unk010;
    uint64_t unk018;
    uint64_t unk020;
    void* unk028;
    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t unk060;
    uint64_t unk068;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t unk080;
    uint64_t unk088;
    uint64_t unk090;
    uint64_t unk098;
    uint64_t unk0a0;
    uint64_t unk0a8;
    uint64_t unk0b0;
    uint64_t unk0b8;
    uint64_t unk0c0;
    uint64_t unk0c8;
    uint64_t unk0d0;
    uint64_t unk0d8;
    uint64_t unk0e0;
    uint64_t unk0e8;
    uint64_t unk0f0;
    uint64_t unk0f8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
    uint64_t unk198;
    uint64_t unk1a0;
    uint64_t unk1a8;
    uint64_t unk1b0;
    uint64_t unk1b8;
    uint64_t unk1c0;
    uint64_t unk1c8;
    uint64_t unk1d0;
    uint64_t unk1d8;
    uint64_t unk1e0;
    uint64_t unk1e8;
    uint64_t unk1f0;
    uint64_t unk1f8;
    uint64_t unk200;
    uint64_t unk208;
    uint64_t unk210;
    uint64_t unk218;
    uint64_t unk220;
    uint64_t unk228;
    uint64_t unk230;
    uint64_t unk238;
    uint64_t unk240;
    uint64_t unk248;
    uint64_t unk250;
    uint64_t unk258;
    uint64_t unk260;
    uint64_t unk268;
    uint64_t unk270;
    uint64_t unk278;
    uint64_t unk280;
    uint64_t unk288;
    uint64_t unk290;
    uint64_t unk298;
    uint64_t unk2a0;
    uint64_t unk2a8;
    uint64_t unk2b0;
    uint64_t unk2b8;
    uint64_t unk2c0;
    uint64_t unk2c8;
    uint64_t unk2d0;
    uint64_t unk2d8;
    uint64_t unk2e0;
    uint64_t unk2e8;
    uint64_t unk2f0;
    uint64_t unk2f8;
    uint64_t unk300;
    uint64_t unk308;
    uint64_t unk310;
    uint64_t unk318;
    uint64_t unk320;
    uint64_t unk328;
    uint64_t unk330;
    uint64_t unk338;
    uint64_t unk340;
    uint64_t unk348;
    uint64_t unk350;
    uint64_t unk358;
    uint64_t unk360;
    uint64_t unk368;
    uint64_t unk370;
    uint64_t unk378;
    uint64_t unk380;
    uint64_t unk388;
    uint64_t unk390;
    uint64_t unk398;
    uint64_t unk3a0;
    uint64_t unk3a8;
    uint64_t unk3b0;
    uint64_t unk3b8;
    uint64_t unk3c0;
    uint64_t unk3c8;
    uint64_t unk3d0;
    uint64_t unk3d8;
    uint64_t unk3e0;
    uint64_t unk3e8;
    uint64_t unk3f0;
    uint64_t unk3f8;
    uint64_t unk400;
    uint64_t unk408;
    uint64_t unk410;
    uint64_t unk418;
    uint64_t unk420;
    uint64_t unk428;
    void* unk430;
    void* unk438;

    int32_t MemoryManager_ProcessMemoryProblem(void* source, int32_t previous, bool* handled, uint64_t offset);
    bool MemoryManager_AllocateCompactable(void* target, uint64_t offset, uint64_t size, void* context, bool retry, bool force);
};

bool MemoryManager::MemoryManager_AllocateCompactable(void* arResult, uint64_t auiSize, uint64_t auiAlignment, void* apCallback, bool abMustSucceed, bool abCompactBeforeExtend)
{
    bool ok = false;
    if (unk438)
    {
        int32_t result = 0;
        bool ballowSystemAlloc = false;
        bool reopened = false;
        while (!(ok = CompactingStore_Store_AllocateAlign(unk438, 0, 0, arResult, (uint32_t)auiSize, (uint32_t)auiAlignment, apCallback, abMustSucceed, abCompactBeforeExtend)) && abMustSucceed)
        {
            if (reopened)
            {
                ThreadLocalSettings_bAllowCleanCompactingStoreST = false;
                CompactingStore_Store_FlushBatchDeallocates(unk438);
                result = MemoryManager_ProcessMemoryProblem(unk028, result, &ballowSystemAlloc, auiSize);
                ThreadLocalSettings_bAllowCleanCompactingStoreST = true;
            }
            else
            {
                if (unk430)
                    BSSmallBlockAllocator_RequestDecommit(unk430);
                CompactingStore_Store_FlushBatchDeallocates(unk438);
                CompactingStore_Store_RequestCompactForSize(unk438, auiSize + auiAlignment);
                reopened = abCompactBeforeExtend;
                abCompactBeforeExtend = true;
            }
        }
    }
    return ok;
}
}   // namespace ns_MemoryManager_AllocateCompactable

// @f4 0x141b0e1e0  bscore/MemoryManager.cpp:1279
namespace ns_MemoryManager_BeginBatchDeallocateCompactable {
// src: reasoned layout: a handler at +0x438
struct MemoryManager {
    char unk000[0x438];
    void* handler;  // 438
    void BeginBatchDeallocateCompactable(void* value) const;
};

void CompactingStore_Store_BeginBatchDeallocate(void* handler, void* a, void* b, void* value);

// src: reasoned; CompactingStore_Store_BeginBatchDeallocate on the handler (two null arguments, then the value) when there is one. Name unknown.
void MemoryManager::BeginBatchDeallocateCompactable(void* arBatch) const
{
    void* handler = this->handler;
    if (handler) {
        CompactingStore_Store_BeginBatchDeallocate(handler, 0, 0, arBatch);
    }
}
}   // namespace ns_MemoryManager_BeginBatchDeallocateCompactable

// @f4 0x141b0e210  bscore/MemoryManager.cpp:1302
namespace ns_MemoryManager_AllocateCompactablePinned {
struct IMemoryHeap;
struct IMemoryTracker;
namespace CompactingStore
{
    struct Store;
}

extern void* CompactingStore_Store_AllocateAlignPinned(CompactingStore::Store* store, IMemoryTracker* tracker, bool allowSystemAlloc,
                           unsigned __int64 size, unsigned __int64 alignment);
extern unsigned int MemoryManager_ProcessMemoryProblem(class MemoryManager* manager, IMemoryHeap* heap, int flags, bool* allowSystemAlloc,
                                  unsigned __int64 size);

class MemoryManager
{
public:
    void* AllocateCompactablePinned(unsigned __int64 auiSize, unsigned __int64 auiAlignment);
    uint8_t unk00[0x28];
    IMemoryHeap* unk28;
    uint8_t unk30[0x408];
    CompactingStore::Store* pCompactingStore;
};

// src: PC_PDB_2019 0x141b0e210
void* MemoryManager::AllocateCompactablePinned(unsigned __int64 auiSize, unsigned __int64 auiAlignment)
{
    void* result = nullptr;
    unsigned int hint = 0;
    if (pCompactingStore) {
        bool ballowSystemAlloc = false;
        result = CompactingStore_Store_AllocateAlignPinned(pCompactingStore, nullptr, false, (unsigned int)auiSize, (unsigned int)auiAlignment);
        while (!result) {
            hint = MemoryManager_ProcessMemoryProblem(this, unk28, hint, &ballowSystemAlloc, auiSize);
            result = CompactingStore_Store_AllocateAlignPinned(pCompactingStore, nullptr, false, (unsigned int)auiSize, (unsigned int)auiAlignment);
        }
    }
    return result;
}
}   // namespace ns_MemoryManager_AllocateCompactablePinned

// @f4 0x141b0e2f0  bscore/MemoryManager.cpp:607
namespace ns_MemoryManager_SetExternalHavokAllocator {
class IMemoryHeap;
struct MemoryManager {
    char m_pad_0x0[0x440];
    void* m_value;
    void SetExternalHavokAllocator(IMemoryHeap* v);
};

void MemoryManager::SetExternalHavokAllocator(IMemoryHeap* apAllocator) { m_value = apAllocator; }
}   // namespace ns_MemoryManager_SetExternalHavokAllocator

// @f4 0x141b0e300  bscore/MemoryManager.cpp:613
namespace ns_MemoryManager_GetExternalHavokAllocatorStats {
class IMemoryHeap {
public:
    virtual void Slot00();
    virtual void Size();
    virtual void GetMemoryStats(void** result);
};

// src: reasoned layout: a provider at +0x440
struct MemoryManager {
    char unk000[0x440];
    IMemoryHeap* provider;  // 440
    void GetExternalHavokAllocatorStats(void** result) const;
};

// src: reasoned; asks the provider (slot 2) for *result, or stores null without one. Name unknown.
void MemoryManager::GetExternalHavokAllocatorStats(void** apStats) const
{
    IMemoryHeap* provider = this->provider;
    if (provider) {
        provider->GetMemoryStats(apStats);
        return;
    }
    *apStats = 0;
}
}   // namespace ns_MemoryManager_GetExternalHavokAllocatorStats

// @f4 0x141b0e330  bscore/MemoryManager.cpp:625
namespace ns_MemoryManager_QExternalHavokAllocator {
class IMemoryHeap;
struct MemoryManager {
    char m_pad_0x0[0x440];
    void* m_value;
    void* QExternalHavokAllocator();
};

void* MemoryManager::QExternalHavokAllocator() { return m_value; }
}   // namespace ns_MemoryManager_QExternalHavokAllocator

// @f4 0x141b0e340  bscore/MemoryManager.cpp:682
namespace ns_MemoryManager_CleanPools {
struct Part;
void BSSmallBlockAllocator_RequestDecommit(Part* part);

// An object with an optional part at +0x430.  src: reasoned name
struct MemoryManager {
    char unknown000[0x430];
    Part* part;

    void MemoryManager_CleanPools();
};

// Hands the part on when there is one.
void MemoryManager::MemoryManager_CleanPools()
{
    if (part)
        BSSmallBlockAllocator_RequestDecommit(part);
}
}   // namespace ns_MemoryManager_CleanPools

// @f4 0x141b0e360  bscore/MemoryManager.cpp:712
namespace ns_MemoryManager_CleanCompactingStore {
extern __declspec(thread) bool ThreadLocalSettings_bAllowCleanCompactingStoreST;  // per-thread flag

struct Store
{
	void CompactingStore_Store_FlushBatchDeallocates();
	void CompactingStore_Store_RequestDecommit(bool a_flag);
};

// src: reasoned - forwards to the implementation at +0x438; the second step only on threads with the flag set.
struct MemoryManager
{
	void MemoryManager_CleanCompactingStore(bool a_flag);

	uint8_t   unk000[0x438];
	Store* impl;  // 438
};

void MemoryManager::MemoryManager_CleanCompactingStore(bool abAlwaysCompact)
{
	if (impl) {
		impl->CompactingStore_Store_FlushBatchDeallocates();
		if (ThreadLocalSettings_bAllowCleanCompactingStoreST)
			impl->CompactingStore_Store_RequestDecommit(abAlwaysCompact);
	}
}
}   // namespace ns_MemoryManager_CleanCompactingStore

// @f4 0x141b0e3d0  bscore/MemoryManager.cpp:726
namespace ns_MemoryManager_CompactCompactingStore {
void CompactingStore_Store_FlushBatchDeallocates(void* session);
void CompactingStore_Store_RequestFullCompact(void* session);

struct MemoryManager {
    char unk000[0x438];
    void* pCompactingStore;  // 438
    void CompactCompactingStore() const;
};

// src: reasoned; CompactingStore_Store_FlushBatchDeallocates then CompactingStore_Store_RequestFullCompact on the session when there is one. Name unknown.
void MemoryManager::CompactCompactingStore() const
{
    if (pCompactingStore) {
        CompactingStore_Store_FlushBatchDeallocates(pCompactingStore);
        CompactingStore_Store_RequestFullCompact(pCompactingStore);
    }
}
}   // namespace ns_MemoryManager_CompactCompactingStore

// @f4 0x141b0e410  bscore/MemoryManager.cpp:737
namespace ns_MemoryManager_StepCompactingStoreMerge {
void CompactingStore_Store_FlushBatchDeallocates(void* session);
void CompactingStore_Store_RequestStepMerge(void* session);

struct MemoryManager {
    char unk000[0x438];
    void* session;  // 438
    void StepCompactingStoreMerge() const;
};

// src: reasoned; CompactingStore_Store_FlushBatchDeallocates then CompactingStore_Store_RequestStepMerge on the session when there is one. Name unknown.
void MemoryManager::StepCompactingStoreMerge() const
{
    if (session) {
        CompactingStore_Store_FlushBatchDeallocates(session);
        CompactingStore_Store_RequestStepMerge(session);
    }
}
}   // namespace ns_MemoryManager_StepCompactingStoreMerge

// @f4 0x141b0e570  bscore/MemoryManager.cpp:1613
namespace ns_MemoryManager_GetHeapStats {
class IMemoryHeap {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual void ReservedSlot9() = 0;
    virtual void ReservedSlot10() = 0;
    virtual void ReservedSlot11() = 0;
    virtual uint64_t GetHeapStats(uint64_t) = 0;
};

uint8_t MemoryManager_GetHeapStats(uint64_t self, uint64_t auiIndex, uint64_t abFullBlockInfo, uint64_t apStats)
{
    const uint16_t value1 = *reinterpret_cast<const uint16_t*>(self + 0x2);
    if (!(static_cast<uint32_t>(auiIndex) >= static_cast<uint32_t>(value1))) {
        const uint64_t value2 = *reinterpret_cast<const uint64_t*>(self + 0x8);
        const uint64_t value3 = *reinterpret_cast<const uint64_t*>(value2 + (static_cast<uint64_t>(static_cast<uint32_t>(auiIndex)) * 8));
        if (!(value3 == 0)) {
            const uint64_t value4 = *reinterpret_cast<const uint64_t*>(value3);
            const uint64_t callResult1 = reinterpret_cast<IMemoryHeap*>(value3)->GetHeapStats(apStats);
            return 1;
        }
        return 0;
    }
    const uint16_t value2 = *reinterpret_cast<const uint16_t*>(self + 0x4);
    if (!((static_cast<uint32_t>(auiIndex) - static_cast<uint32_t>(value1)) >= static_cast<uint32_t>(value2))) {
        const uint64_t value3 = *reinterpret_cast<const uint64_t*>(self + 0x418);
        const uint64_t value4 = *reinterpret_cast<const uint64_t*>(value3 + (static_cast<uint64_t>((static_cast<uint32_t>(auiIndex) - static_cast<uint32_t>(value1))) * 8));
        if (!(value4 == 0)) {
            const uint64_t value5 = *reinterpret_cast<const uint64_t*>(value4);
            const uint64_t callResult1 = reinterpret_cast<IMemoryHeap*>(value4)->GetHeapStats(apStats);
            return 1;
        }
        return 0;
    }
    return 0;
}
}   // namespace ns_MemoryManager_GetHeapStats

// @f4 0x141b0e5c0  bscore/MemoryManager.cpp:1626
namespace ns_MemoryManager_GetPhysicalHeapStats {
struct HeapStats;
class IMemoryHeap {
public:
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
    virtual void Handle(void* data, void* extra);
};

struct MemoryManager {
    bool MemoryManager_GetPhysicalHeapStats(uint32_t index, void* extra, HeapStats* data);

    uint16_t unk00;
    uint16_t localCount;
    uint16_t globalCount;
    uint16_t pad06;
    IMemoryHeap** local;
    uint8_t unk10[0x408];
    IMemoryHeap** global;
};

// Dispatches data to the handler at index.
bool MemoryManager::MemoryManager_GetPhysicalHeapStats(uint32_t auiPhysicalHeapIndex, void* abFullBlockInfo, HeapStats* apStats) {
    uint32_t base = localCount;
    uint32_t slot = base + auiPhysicalHeapIndex;
    IMemoryHeap* handler;
    if (slot < base) {
        handler = local[slot];
    } else {
        slot -= base;
        if (slot >= globalCount) {
            return false;
        }
        handler = global[slot];
    }
    if (handler) {
        handler->Handle(apStats, abFullBlockInfo);
        return true;
    }
    return false;
}
}   // namespace ns_MemoryManager_GetPhysicalHeapStats

// @f4 0x141b0e610  bscore/MemoryManager.cpp:1633
namespace ns_MemoryManager_GetDefaultHeapStats {
class IMemoryHeap {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual void ReservedSlot9() = 0;
    virtual void ReservedSlot10() = 0;
    virtual void ReservedSlot11() = 0;
    virtual uint64_t GetHeapStats(uint64_t) = 0;
};

uint8_t MemoryManager_GetDefaultHeapStats(uint64_t self, uint64_t auiDefaultHeapIndex, uint64_t abFullBlockInfo, uint64_t apStats)
{
    const uint16_t value1 = *reinterpret_cast<const uint16_t*>(self + 0x2);
    if (!(static_cast<uint32_t>(auiDefaultHeapIndex) >= static_cast<uint32_t>(value1))) {
        const uint64_t value2 = *reinterpret_cast<const uint64_t*>(self + 0x8);
        const uint64_t value3 = *reinterpret_cast<const uint64_t*>(value2 + (static_cast<uint64_t>(static_cast<uint32_t>(auiDefaultHeapIndex)) * 8));
        if (!(value3 == 0)) {
            const uint64_t value4 = *reinterpret_cast<const uint64_t*>(value3);
            const uint64_t callResult1 = reinterpret_cast<IMemoryHeap*>(value3)->GetHeapStats(apStats);
            return 1;
        }
        return 0;
    }
    const uint16_t value2 = *reinterpret_cast<const uint16_t*>(self + 0x4);
    if (!((static_cast<uint32_t>(auiDefaultHeapIndex) - static_cast<uint32_t>(value1)) >= static_cast<uint32_t>(value2))) {
        const uint64_t value3 = *reinterpret_cast<const uint64_t*>(self + 0x418);
        const uint64_t value4 = *reinterpret_cast<const uint64_t*>(value3 + (static_cast<uint64_t>((static_cast<uint32_t>(auiDefaultHeapIndex) - static_cast<uint32_t>(value1))) * 8));
        if (!(value4 == 0)) {
            const uint64_t value5 = *reinterpret_cast<const uint64_t*>(value4);
            const uint64_t callResult1 = reinterpret_cast<IMemoryHeap*>(value4)->GetHeapStats(apStats);
            return 1;
        }
        return 0;
    }
    return 0;
}
}   // namespace ns_MemoryManager_GetDefaultHeapStats

// @f4 0x141b0e660  bscore/MemoryManager.cpp:1642
namespace ns_MemoryManager_GetCompactingStoreHeapStats {
struct HeapStats;
void CompactingStore_Store_GetHeapStats(void* session, void* value, bool flag);

struct MemoryManager {
    char unk000[0x438];
    void* pCompactingStore;  // 438
    bool GetCompactingStoreHeapStats(bool flag, HeapStats* value) const;
};

// src: reasoned; CompactingStore_Store_GetHeapStats on the session with the value and flag; true when there is a session. Name unknown.
bool MemoryManager::GetCompactingStoreHeapStats(bool abFullBlockInfo, HeapStats* apStats) const
{
    void* session = pCompactingStore;
    bool ok = session != 0;
    if (ok) {
        CompactingStore_Store_GetHeapStats(session, apStats, abFullBlockInfo);
    }
    return ok;
}
}   // namespace ns_MemoryManager_GetCompactingStoreHeapStats

// @f4 0x141b0e6a0  bscore/MemoryManager.cpp:1653
namespace ns_MemoryManager_GetCompactingStoreMemoryStats {
class Store {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02(void** result);
};

struct MemoryManager {
    char unk000[0x438];
    Store* session;  // 438
    bool GetCompactingStoreMemoryStats(void** result) const;
};

// src: reasoned; asks the session (slot 2) for *result, or stores null; true when there is a session. Name unknown.
bool MemoryManager::GetCompactingStoreMemoryStats(void** apStats) const
{
    Store* session = this->session;
    bool ok = session != 0;
    if (ok) {
        session->Slot02(apStats);
    } else {
        *apStats = 0;
    }
    return ok;
}
}   // namespace ns_MemoryManager_GetCompactingStoreMemoryStats

// @f4 0x141b0e700  bscore/MemoryManager.cpp:1667
// An object with an optional array at +0x430.  src: reasoned name
struct Holder {
    char pad00[0x430];  // +0x000
    void* array;        // +0x430
};

// Returns the number of entries in the array.  src: reasoned name
extern "C" uint32_t BSSmallBlockAllocator_QTotalPools(void* array);

// Reports whether the index is inside the holder's array.  src: reasoned name
bool IsValidIndex(Holder* self, uint32_t index)
{
    void* array = self->array;
    if (array != NULL && index < BSSmallBlockAllocator_QTotalPools(array))
        return true;

    return false;
}

// @f4 0x141b0e7a0  bscore/MemoryManager.cpp:1761
namespace ns_MemoryManager_GetPoolContextInfo {
class MemoryManager;
extern "C" void* __cdecl memset(void* destination, int value, unsigned long long size);

// src: reasoned; clears the 0x1fc-byte block and returns false. Name unknown.
bool MemoryManager_GetPoolContextInfo(const MemoryManager* unused0, void* auiPoolIndex, void* apInfoDest)
{
    memset(apInfoDest, 0, 0x1fc);
    return false;
}
}   // namespace ns_MemoryManager_GetPoolContextInfo

// @f4 0x141b0e7d0  bscore/MemoryManager.cpp:1507
namespace ns_MemoryManager_Size {
// src: PC_PDB_2019 (IMemoryHeap: the size query is its second virtual)
class IMemoryHeap {
public:
    virtual ~IMemoryHeap();
    virtual size_t Size(const void* apPtr) const;
};

// src: PC_PDB_2019 (BSSmallBlockAllocator: the size query is its second virtual)
class BSSmallBlockAllocator {
public:
    virtual ~BSSmallBlockAllocator();
    virtual size_t Size(const void* apPtr) const;

    // src: BSSmallBlockAllocator::QBlockInStore
    bool QBlockInStore(const void* apPtr) const;
};

namespace CompactingStore {
// The compacting store: the pinned block range sits at 0x10..0x20.
class Store {
public:
    // src: CompactingStore::Store::QSizePinned
    size_t QSizePinned(const void* apPtr) const;

    uint8_t unk00[0x10];
    const void* pPinnedBegin;   // 10
    uint8_t unk18[8];
    const void* pPinnedEnd;     // 20
};
}  // namespace CompactingStore

// Address handed out for zero-byte allocations; it flips between two values each time it is handed out.
extern void* pZeroAddress;

inline void* NextZeroAddress()
{
    void* address = pZeroAddress;
    pZeroAddress = (void*)((uintptr_t)pZeroAddress ^ 0x10);
    return address;
}

// src: PC_PDB_2019 (layout, 0x480 bytes)
class MemoryManager {
public:
    size_t Size(const void* apPtr) const;

    // src: MemoryManager::GetHeapForPointer
    IMemoryHeap* GetHeapForPointer(const void* apPtr) const;
    // src: MemoryManager::GetHeapForPhysicalPointer
    IMemoryHeap* MemoryManager_GetHeapForPhysicalPointer(const void* apPtr) const;

    uint8_t unk000[0x430];
    BSSmallBlockAllocator* pSmallBlockAllocator;   // 430
    CompactingStore::Store* pCompactingStore;      // 438
    uint8_t unk440[0x40];
};

// Size of the block at apPtr: asks the small block allocator, the compacting store, then the heap or physical
// heap that owns the pointer; the zero-size addresses are 0 bytes and anything else came from the CRT.
// src: PC_PDB_2019 0x141b0e7d0
size_t MemoryManager::Size(const void* apPtr) const
{
    if (pSmallBlockAllocator && pSmallBlockAllocator->QBlockInStore(apPtr))
        return pSmallBlockAllocator->Size(apPtr);
    if (pCompactingStore && apPtr >= pCompactingStore->pPinnedBegin && apPtr <= pCompactingStore->pPinnedEnd)
        return pCompactingStore->QSizePinned(apPtr);
    IMemoryHeap* heap = GetHeapForPointer(apPtr);
    if (heap)
        return heap->Size(apPtr);
    heap = MemoryManager_GetHeapForPhysicalPointer(apPtr);
    if (heap)
        return heap->Size(apPtr);
    if (apPtr == NextZeroAddress() || apPtr == NextZeroAddress())
        return 0;
    return _msize((void*)apPtr);
}
}   // namespace ns_MemoryManager_Size

// @f4 0x141b0e8e0  bscore/MemoryManager.cpp:1809
namespace ns_MemoryManager_OutputDebugInfo {
// Stub that always reports zero.
int MemoryManager_OutputDebugInfo() { return 0; }
}   // namespace ns_MemoryManager_OutputDebugInfo

// @f4 0x141b0e8f0  bscore/MemoryManager.cpp:2386
int MemoryManager_GetMemoryInThreadStacks()
{
    return 0;
}

// @f4 0x141b0e900  bscore/MemoryManager.cpp:2530
namespace ns_MemoryManager_SetReallocOnCrossPageBoundary {
extern __declspec(thread) uint8_t ThreadLocalSettings_bReallocOnCrossPageBoundaryST;
extern __declspec(thread) uint32_t ThreadLocalSettings_uiReallocOnCrossPageBoundaryPaddingST;

void MemoryManager_SetReallocOnCrossPageBoundary(uint64_t abReallocOnCrossPageBoundary, uint64_t auiReallocOnCrossPageBoundaryPadding)
{
    ThreadLocalSettings_bReallocOnCrossPageBoundaryST = static_cast<uint8_t>(abReallocOnCrossPageBoundary);
    ThreadLocalSettings_uiReallocOnCrossPageBoundaryPaddingST = static_cast<uint32_t>(auiReallocOnCrossPageBoundaryPadding);
}
}   // namespace ns_MemoryManager_SetReallocOnCrossPageBoundary

// @f4 0x141b0e930  bscore/MemoryManager.cpp:2536
extern __declspec(thread) bool ThreadLocalSettings_bEnableFailedAllocST;

// src: reasoned; sets the thread-local flag and returns its previous value. Name unknown.
bool MemoryManager_EnableFailedAlloc(bool value)
{
    bool previous = ThreadLocalSettings_bEnableFailedAllocST;
    ThreadLocalSettings_bEnableFailedAllocST = value;
    return previous;
}

// @f4 0x141b0e960  bscore/MemoryManager.cpp:1602
namespace ns_MemoryManager_GetHeapByIndex {
class IMemoryHeap;
struct MemoryManager {
    unsigned short unk00;     // 00
    unsigned short local;     // 02
    unsigned short remote;    // 04
    unsigned short unk06;     // 06
    void** localItems;        // 08
    char unk010[0x408];
    void** remoteItems;       // 418
    void* GetHeapByIndex(unsigned int i) const;
};

// src: reasoned; item i from the first list, then from the second, or null past both. Name unknown.
void* MemoryManager::GetHeapByIndex(unsigned int aiIndex) const
{
    if (aiIndex < local) {
        return localItems[aiIndex];
    }
    aiIndex -= local;
    if (aiIndex < remote) {
        return remoteItems[aiIndex];
    }
    return 0;
}
}   // namespace ns_MemoryManager_GetHeapByIndex

// @f4 0x141b0e9a0  bscore/MemoryManager.cpp:1572
namespace ns_MemoryManager_GetHeapForPointer {
// src: PC_PDB_2019 0x141b0e9a0
// Finds the heap that owns a pointer by asking each registered heap in turn.

class IMemoryHeap
{
public:
    virtual void v00();
    virtual void Size();
    virtual void GetMemoryStats();
    virtual void ContainsBlockImpl();
    virtual void AllocateAlignImpl();
    virtual void DeallocateAlignImpl();
    virtual void TryAllocateImpl();
    virtual void GetName();
    virtual void Allocate();
    virtual void Deallocate();
    virtual bool PointerInHeap(const void* apMem) const;
};

class MemoryManager
{
public:
    IMemoryHeap* GetHeapForPointer(const void* apMem) const;

    bool bInitialized;
    uint8_t unk01;
    uint16_t usNumHeaps;
    uint32_t unk04;
    IMemoryHeap** ppHeaps;
};

IMemoryHeap* MemoryManager::GetHeapForPointer(const void* apMem) const
{
    IMemoryHeap* pHeap = 0;
    for (uint16_t i = 0; i < usNumHeaps && !pHeap; ++i)
    {
        IMemoryHeap* pCandidate = ppHeaps[i];
        if (pCandidate->PointerInHeap(apMem))
            pHeap = pCandidate;
    }
    return pHeap;
}
}   // namespace ns_MemoryManager_GetHeapForPointer

// @f4 0x141b0ea30  bscore/MemoryManager.cpp:1590
namespace ns_MemoryManager_GetHeapForPhysicalPointer {
class IMemoryHeap
{
public:
    virtual void Slot0();
    virtual void Size();
    virtual void GetMemoryStats();
    virtual void ContainsBlockImpl();
    virtual void AllocateAlignImpl();
    virtual void DeallocateAlignImpl();
    virtual void TryAllocateImpl();
    virtual void GetName();
    virtual void Allocate();
    virtual void Deallocate();
    virtual bool Matches(void* key);    // 0x50
};

struct MemoryManager
{
    char pad00[4];
    uint16_t count;                     // 0x04
    char pad06[0x412];
    IMemoryHeap** items;             // 0x418
    IMemoryHeap* GetHeapForPhysicalPointer(void* key) const;
};

IMemoryHeap*MemoryManager::GetHeapForPhysicalPointer(void* apMem) const
{
    IMemoryHeap* result = 0;
    for (uint16_t i = 0; i < count; ++i)
    {
        if (result)
            break;
        if (items[i]->Matches(apMem))
            result = items[i];
    }
    return result;
}
}   // namespace ns_MemoryManager_GetHeapForPhysicalPointer

// @f4 0x141b0ec90  bscore/MemoryManager.cpp:2479
namespace ns_MemoryManager_AutoScrapBuffer_ctor {
extern uintptr_t pZeroAddress;

// A scrap buffer handle: the buffer it holds.  src: modding community (CommonLibF4 MemoryManager::AutoScrapBuffer)
class AutoScrapBuffer {
public:
    AutoScrapBuffer();

    void* ptr;
};

// Takes the current scrap buffer and flips the shared selector to the other one.  src: modding community (CommonLibF4 + Address Library, AutoScrapBuffer::Ctor)
AutoScrapBuffer::AutoScrapBuffer()
{
    void* current = reinterpret_cast<void*>(pZeroAddress);
    pZeroAddress ^= 0x10;
    ptr = current;
}
}   // namespace ns_MemoryManager_AutoScrapBuffer_ctor

// @f4 0x141b0ecc0  bscore/MemoryManager.cpp:2488
namespace ns_MemoryManager_AutoScrapBuffer_ctor_uint64 {
extern uintptr_t pZeroAddress;
extern "C" void* MemoryManager_Instance(void);
extern "C" void* MemoryManager_GetThreadScrapHeap(void*);
extern "C" void* ScrapHeap_Allocate(void*, uint64_t, uint64_t);

struct AutoScrapBuffer
{
    void* pPtr;
};

AutoScrapBuffer* MemoryManager_AutoScrapBuffer_ctor_uint64(AutoScrapBuffer* result, uint64_t auiSize, uint64_t auiAlignment)
{
    if (auiSize == 0)
    {
        uintptr_t newValue = pZeroAddress ^ 0x10;
        uintptr_t oldValue = pZeroAddress;
        pZeroAddress = newValue;
        result->pPtr = (void*)oldValue;
        return result;
    }

    void* memoryManager = MemoryManager_Instance();
    void* scrapHeap = MemoryManager_GetThreadScrapHeap(memoryManager);
    result->pPtr = ScrapHeap_Allocate(scrapHeap, auiSize, auiAlignment);
    return result;
}
}   // namespace ns_MemoryManager_AutoScrapBuffer_ctor_uint64

// @f4 0x141b0ed40  bscore/MemoryManager.cpp:2492
namespace ns_MemoryManager_AutoScrapBuffer_dtor {
extern uintptr_t pZeroAddress;
void* MemoryManager_Instance();
void* MemoryManager_GetThreadScrapHeap(void* owner);
void ScrapHeap_Deallocate(void* table, uintptr_t value);

// src: reasoned name (releases a non-sentinel entry through the global table)
void MemoryManager_AutoScrapBuffer_dtor(uintptr_t* entry)
{
    uintptr_t value = *entry;
    bool isEmpty = value == (pZeroAddress ^ 0x10);
    bool isSentinel = value == pZeroAddress;
    if (!(isEmpty | isSentinel))
        ScrapHeap_Deallocate(MemoryManager_GetThreadScrapHeap(MemoryManager_Instance()), value);
}
}   // namespace ns_MemoryManager_AutoScrapBuffer_dtor

// @f4 0x141b0edb0  bscore/MemoryManager.cpp:668
namespace ns_MemoryManager_CreatePoolStore {
struct MemoryManager;

struct MemoryManager
{
	char pad00[0x430];
	unsigned __int64 u430;
    void CreatePoolStore();
};

extern char cpoolStoreBuffer[];
unsigned __int64 BSSmallBlockAllocator_ctor(void*);

void MemoryManager::CreatePoolStore()
{
	unsigned __int64 r0 = BSSmallBlockAllocator_ctor(cpoolStoreBuffer);
	unsigned __int64 v0 = r0;
	u430 = v0;
}
}   // namespace ns_MemoryManager_CreatePoolStore

// @f4 0x141b0ede0  bscore/MemoryManager.cpp:703
namespace ns_MemoryManager_CreateCompactingStore {
extern char ccompactingStoreBuffer;

void* CompactingStore_Store_ctor(void* manager, unsigned long long a, unsigned long long b);

struct MemoryManager {
    char unk000[0x438];
    void* session;  // 438
    void CreateCompactingStore(unsigned int a, unsigned int b);
};

// src: reasoned; creates the session through the global manager (CompactingStore_Store_ctor with the two widened values). Name unknown.
void MemoryManager::CreateCompactingStore(unsigned int auiSize, unsigned int auiInitialCommit)
{
    session = CompactingStore_Store_ctor(&ccompactingStoreBuffer, auiSize, auiInitialCommit);
}
}   // namespace ns_MemoryManager_CreateCompactingStore

// @f4 0x141b0ef50  bscore/MemoryManager.cpp:474
namespace ns_MemoryManager_Initialize {
struct MemoryManager;

struct MemoryManager
{
    int8_t bInitialized; // +0x0
    __forceinline MemoryManager& operator=(const MemoryManager& rhs_) { bInitialized = (&rhs_.bInitialized)[0]; return *this; }
    ~MemoryManager() throw() {}
    __forceinline MemoryManager(const MemoryManager& rhs_) { bInitialized = (&rhs_.bInitialized)[0]; }
    MemoryManager() {}
    void Initialize();
};

extern __declspec(thread) volatile uint32_t etMemContextS;
void MemoryManager_SpecifyPools(void*);
void MemoryManager_SpecifyMemoryLayout(void*);

void MemoryManager::Initialize()
{
    MemoryManager_SpecifyMemoryLayout(this);
    (&bInitialized)[0] = 1;
    MemoryManager_SpecifyPools(this);
    etMemContextS = etMemContextS;
}
}   // namespace ns_MemoryManager_Initialize

// @f4 0x141b0f230  bscore/MemoryManager.cpp:1179
namespace ns_MemoryManager_Reallocate_uint {
class MemoryManager
{
public:
    void* Allocate(size_t size, uint32_t alignment, bool aligned);
    void Deallocate(void* memory, bool aligned);
    size_t Size(const void* memory) const;

protected:
    void* Reallocate(void* memory, size_t size, uint32_t alignment, bool aligned);
};

// src: PC_PDB_2019 0x141b0f230
void* MemoryManager::Reallocate(void* apOldMem, size_t auiNewSize, uint32_t auiAlignment, bool abAlignmentRequired)
{
    void* newMemory = 0;
    if (auiNewSize) {
        newMemory = Allocate(auiNewSize, auiAlignment, abAlignmentRequired);
        if (apOldMem) {
            if (newMemory) {
                size_t oldSize = Size(apOldMem);
                memcpy_s(newMemory, auiNewSize, apOldMem, oldSize < auiNewSize ? oldSize : auiNewSize);
            }
            Deallocate(apOldMem, abAlignmentRequired);
        }
    }
    return newMemory;
}
}   // namespace ns_MemoryManager_Reallocate_uint

// @f4 0x141b0f2e0  bscore/MemoryManager.cpp:1080
// src: PC_PDB_2019 0x141b0f2e0
// MemoryManager layout from the PC development-build symbols (fields used here).
class BSSmallBlockAllocator;
class MemoryManager {
    bool bInitialized;                    // 0x000
    unsigned char pad01[0x27];            // 0x001
    void* pAllowOtherContextAllocs;       // 0x028
    unsigned char pad30[0x400];           // 0x030
    BSSmallBlockAllocator* pSmallBlockAllocator;           // 0x430
    void* pCompactingStore;               // 0x438

protected:
    void Deallocate(void* apMem, bool abAlignmentRequired);
};

struct AllocRange {
    uint64_t unk00;
    uint64_t unk08;
    uintptr_t low;
    uintptr_t unk18;
    uintptr_t high;
};

struct HeapInterface {
    virtual void unk00() = 0;
    virtual void unk08() = 0;
    virtual void unk10() = 0;
    virtual void unk18() = 0;
    virtual void unk20() = 0;
    virtual void release(void** out) = 0;
};

extern "C" {
extern uint64_t pZeroAddress;
extern void (*imp_free)(void* ptr);
extern void (*imp_aligned_free)(void* ptr);
void CompactingStore_Store_DeallocatePinned(AllocRange* allocator, uint32_t first, uint32_t second, void* ptr);
bool BSSmallBlockAllocator_QBlockInStore(void* sub);
HeapInterface* MemoryManager_GetHeapForPointer(MemoryManager* manager, void* ptr);
}

static inline void releasePointer(void* ptr, bool aligned)
{
    if (aligned)
        imp_aligned_free(ptr);
    else
        imp_free(ptr);
}

void MemoryManager::Deallocate(void* apMem, bool abAlignmentRequired)
{
    if (apMem == 0)
        return;

    if (bInitialized == 0) {
        releasePointer(apMem, abAlignmentRequired);
        return;
    }

    AllocRange* allocator = (AllocRange*)pCompactingStore;
    if (allocator != 0 && (uintptr_t)apMem >= allocator->low && (uintptr_t)apMem <= allocator->high) {
        CompactingStore_Store_DeallocatePinned(allocator, 0, 0, apMem);
        return;
    }

    if (pAllowOtherContextAllocs == 0) {
        releasePointer(apMem, abAlignmentRequired);
        return;
    }

    if (pSmallBlockAllocator != 0) {
        if (BSSmallBlockAllocator_QBlockInStore(pSmallBlockAllocator)) {
            ((HeapInterface*)pSmallBlockAllocator)->release(&apMem);
            return;
        }
    }

    HeapInterface* other = MemoryManager_GetHeapForPointer(this, apMem);
    if (other != 0) {
        other->release(&apMem);
        return;
    }

    bool bZero = (uintptr_t)apMem == (pZeroAddress ^ 0x10);
    bZero |= (uintptr_t)apMem == pZeroAddress;
    if (bZero)
        return;

    releasePointer(apMem, abAlignmentRequired);
}

// @f4 0x141b0f450  bscore/MemoryManager.cpp:336
namespace ns_MemoryManager_UpdateInitState {
extern __declspec(thread) uint32_t uiisInitingThread;
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long milliseconds);

void MemoryManager_ctor(void* object);

// One-time initialization guarded by state (0 = not started, 1 = running, 2 = done).
void MemoryManager_UpdateInitState(void* apInstanceBuffer, volatile long* apuiInitFence)
{
    if (uiisInitingThread == 0)
    {
        if (_InterlockedCompareExchange(apuiInitFence, 1, 0) == 0)
        {
            uiisInitingThread = 1;
            if (apInstanceBuffer)
                MemoryManager_ctor(apInstanceBuffer);
            _mm_mfence();
            *apuiInitFence = 2;
        }
        else
        {
            uint32_t spin = 0;
            while (*apuiInitFence == 1)
            {
                if (spin < 10000)
                {
                    ++spin;
                    Sleep(0);
                }
                else
                    Sleep(1);
            }
        }
    }
}
}   // namespace ns_MemoryManager_UpdateInitState

// @f4 0x141b0f500  bscore/MemoryManager.cpp:54
// The destructor of IMemoryManagerFile: an empty body, so it only sets the class's own vtable.  src: RTTI (the vtable it stores)

// src: RTTI
class IMemoryManagerFile {
public:
    virtual ~IMemoryManagerFile();
};

IMemoryManagerFile::~IMemoryManagerFile()
{
}

// @f4 0x141b0f520  bscore/MemoryManager.cpp:55
namespace ns_IMemoryManagerFileFactory_dtor {
struct IMemoryManagerFileFactory;

struct IMemoryManagerFileFactory
{
	void** pVtable;
};

extern unsigned __int64 BSTSingletonExplicit_IMemoryManagerFileFactory_QinstancePtr_pInstanceS;
extern void* IMemoryManagerFileFactory_vftable[];

void IMemoryManagerFileFactory_dtor(IMemoryManagerFileFactory* apThis)
{
	apThis->pVtable = IMemoryManagerFileFactory_vftable;
	BSTSingletonExplicit_IMemoryManagerFileFactory_QinstancePtr_pInstanceS = 0;
}
}   // namespace ns_IMemoryManagerFileFactory_dtor

// @f4 0x141b0f540  bscore/MemoryManager.cpp:306
namespace ns_SetupZeroReturns {
extern char zeroReturns;
extern void* pZeroAddress;

// src: reasoned; points the global at its default block. Name unknown.
void SetupZeroReturns()
{
    pZeroAddress = &zeroReturns;
}
}   // namespace ns_SetupZeroReturns

// @f4 0x141b0f560  bscore/MemoryManager.cpp:314
namespace ns_AllocZero {
extern uint64_t pZeroAddress;

// Toggle bit 4 of the flags; returns the old flags.
uint64_t AllocZero()
{
    uint64_t flags = pZeroAddress;
    pZeroAddress ^= 0x10;
    return flags;
}
}   // namespace ns_AllocZero

// @f4 0x141b0f580  bscore/MemoryManager.cpp:323
namespace ns_IsZeroAlloc {
extern void* pZeroAddress;

// src: reasoned; 1 when the pointer is the global block or its bit-4 twin. Name unknown.
int IsZeroAlloc(void* apMem)
{
    return (apMem == (void*)((unsigned long long)pZeroAddress ^ 0x10)) | (apMem == pZeroAddress);
}
}   // namespace ns_IsZeroAlloc

// @f4 0x141b0f5b0  bscore/bscoremath.inl:170
// Atomically replaces the value when it equals the expected one; returns the previous value.
int64_t BSAtomicCompareExchange_MemoryManager_ThreadScrapHeap(volatile int64_t* value, int64_t expected, int64_t replacement)
{
    return _InterlockedCompareExchange64(value, replacement, expected);
}

// @f4 0x141b0f5c0  bscore/bscoremath.inl:165
// Atomically replaces the value when it equals the expected one; returns the previous value.
int64_t BSAtomicCompareExchange_MemoryManager_ThreadScrapHeap_BSIntToType(volatile int64_t* value, int64_t expected, int64_t replacement)
{
    return _InterlockedCompareExchange64(value, replacement, expected);
}

// @f4 0x141b0f5d0  bscore/BSTArray.inl:1352
namespace ns_BSTArray_ConstructItems_MemoryManagement {
// Fills count consecutive pointer slots of an array's heap block, starting at index, with a copy of *value.

void BSTArray_ConstructItems_MemoryManagement(BSTArrayHeapAllocator* block, uint32_t aiStartIndex, uint32_t aiCount, void* const* aP0)
{
    void** slot = static_cast<void**>(block->data) + aiStartIndex;
    if (aiCount != 0)
    {
        uint64_t remaining = aiCount;
        do
        {
            new (slot) void*(*aP0);
            ++slot;
        } while (--remaining != 0);
    }
}
}   // namespace ns_BSTArray_ConstructItems_MemoryManagement

// @f4 0x141b0f600  bscore/bstarrayalg.h:197
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t Find_MemoryManagement_PMPEvent_ArrayEqualFunctor(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}

// @f4 0x141b0f650  bscore/bstarrayalg.h:220
namespace ns_Find_BSTEventSink_MemoryManagement_PMPEvent {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t Find_BSTEventSink_MemoryManagement_PMPEvent(PointerArray* arArray, void* const& arValue)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < arArray->size && index == -1; ++i) {
        if (arArray->elements[i] == arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTEventSink_MemoryManagement_PMPEvent

// @f4 0x141b0f6a0  bscore/bstarrayalg.h:305
namespace ns_IsInArray_MemoryManagement_PMPEvent_ArrayEqualFunctor {
struct BSTEventSinkMemoryManagement_PMPEvent;  // BSTEventSink<MemoryManagement::PMPEvent>

// BSTArray<BSTEventSink<MemoryManagement::PMPEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkMemoryManagement_PMPEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<MemoryManagement::PMPEvent>*, BSTEventSink<MemoryManagement::PMPEvent>*>: tells whether two items are the same.
struct BSTEventSinkMemoryManagement_PMPEventEqualFunctor {
    bool operator()(const BSTEventSinkMemoryManagement_PMPEvent* a, const BSTEventSinkMemoryManagement_PMPEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray(BSTEventSinkMemoryManagement_PMPEventPtrArray& arArray, BSTEventSinkMemoryManagement_PMPEvent*& arValue, BSTEventSinkMemoryManagement_PMPEventEqualFunctor& arFunctor)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (arFunctor(static_cast<BSTEventSinkMemoryManagement_PMPEvent**>(arArray.data)[i], arValue)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_MemoryManagement_PMPEvent_ArrayEqualFunctor

// @f4 0x141b0f700  bscore/bstarrayalg.h:310
namespace ns_IsInArray_BSTEventSink_MemoryManagement_PMPEvent {
struct HeapPointerStorage
{
    void** entries;
    uint32_t capacity;
};

struct PointerArray
{
    HeapPointerStorage storage;
    uint32_t count;

    bool IsInArray_MemoryManagement(void* const& value) const;
};

bool PointerArray::IsInArray_MemoryManagement(void* const& arValue) const
{
    int32_t foundIndex = -1;
    uint32_t index = 0;
    if (count)
    {
        size_t byteOffset = 0;
        do
        {
            if (foundIndex != -1)
                break;
            const uint8_t* data = reinterpret_cast<const uint8_t*>(storage.entries);
            if (*reinterpret_cast<void* const*>(data + byteOffset) == arValue)
                foundIndex = index;
            ++index;
            byteOffset += sizeof(void*);
        } while (index < count);
    }
    return foundIndex != -1;
}
}   // namespace ns_IsInArray_BSTEventSink_MemoryManagement_PMPEvent

// @f4 0x141b0f760  bscore/BSTArray.inl:43
namespace ns_BSTArray_ctor_MemoryManagement {
extern "C" {
void BSTArrayHeapAllocator_ctor(void* self);
void BSTArrayBase_ctor(void* self);
}

// BSTArray_ctor_MemoryManagement: construct the array allocator and base, then return it.
void* BSTArray_ctor_MemoryManagement(void* array)
{
    BSTArrayHeapAllocator_ctor(array);
    BSTArrayBase_ctor((char*)array + 0x10);
    return array;
}
}   // namespace ns_BSTArray_ctor_MemoryManagement

// @f4 0x141b0f7a0  bscore/bstevent.h:126
namespace ns_BSTEventSource_MemoryManagement_PMPEvent_ctor {
// The array halves' constructors.  src: BSTArray.h note
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);

// A heap array: the block, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;

    Array()
    {
        BSTArrayHeapAllocator_ctor(&heap);
        BSTArrayBase_ctor(&base);
    }
};

// A spin lock whose fields are shared between threads.  src: modding community (BSSpinLock)
struct Lock {
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;

    Lock() : owningThread(0), lockCount(0) {}
};

// Three lists behind one lock.  src: reasoned name
struct LockedLists141B0F7A0 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists141B0F7A0();
};

// Starts unlocked with empty lists.
LockedLists141B0F7A0::LockedLists141B0F7A0() : flag(false)
{
}
}   // namespace ns_BSTEventSource_MemoryManagement_PMPEvent_ctor

// @f4 0x141b0f820  bscore/MemoryManager.h:100
struct Self {
    int value;
};

// src: reasoned - stores a dword and returns the object
Self* MemoryManagement_PMPEvent_ctor(Self* self, int value)
{
    self->value = value;
    return self;
}

// @f4 0x141b0f830  bscore/MemoryManager.cpp:94
namespace ns_MemoryManagement_PMPEventSource_ctor {
// MemoryManagement_PMPEventSource_ctor: a constructor: a free spin lock, three empty arrays and a cleared flag; returns the object.
// src: reasoned (name unknown; BSTArray and BSSpinLock from the shared headers)

void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* a_allocator);  // BSTArrayHeapAllocator's constructor
void BSTArrayBase_ctor(BSTArrayBase* a_base);                 // BSTArrayBase's constructor

// One BSTArray: its heap block, then its count.
struct Array {
    Array()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
    }
    ~Array();

    BSTArrayHeapAllocator allocator;  // 00
    BSTArrayBase          base;       // 10
};

// The engine's spin lock as this code sees it: both fields are written one at a time.
struct BSSpinLock {
    union {
        struct {
            volatile uint32_t owningThread;  // 00
            volatile uint32_t lockCount;     // 04
        };
        volatile uint64_t state;  // 00, both fields at once
    };
};

struct PMPEventSource {
    PMPEventSource* MemoryManagement_PMPEventSource_ctor();

    BSSpinLock  lock;    // 00
    Array first;   // 08
    Array second;  // 20
    Array third;   // 38
    bool            flag;    // 50
};

PMPEventSource* PMPEventSource::MemoryManagement_PMPEventSource_ctor()
{
    lock.owningThread = 0;
    lock.lockCount = 0;
    lock.state;  // read back once
    first.Array::Array();
    second.Array::Array();
    third.Array::Array();
    flag = false;
    return this;
}
}   // namespace ns_MemoryManagement_PMPEventSource_ctor

// @f4 0x141b0f8a0  bscore/MemoryManager.cpp:279
namespace ns_MemoryManager_ThreadScrapHeap_ctor {
extern "C" uint32_t ScrapHeap_QMaxMemory();
extern "C" void ScrapHeap_ctor(void* self, uint32_t id, uint32_t flags);
extern "C" __declspec(dllimport) uint32_t __stdcall GetCurrentThreadId();

struct ThreadScrapHeap {
    uint8_t unk00[0x90];
    uint64_t pNext;
    uint32_t OwningThread;
};

extern "C" ThreadScrapHeap* MemoryManager_ThreadScrapHeap_ctor(ThreadScrapHeap* self)
{
    uint32_t id = ScrapHeap_QMaxMemory();
    ScrapHeap_ctor(self, id, 0x20000);
    self->pNext = 0;
    self->OwningThread = GetCurrentThreadId();
    return self;
}
}   // namespace ns_MemoryManager_ThreadScrapHeap_ctor

// @f4 0x141b0f8e0  bscore/BSTArray.inl:155
namespace ns_BSTArray_dtor_MemoryManagement {
struct BSTEventSinkMemoryManagement_PMPEvent;  // BSTEventSink<MemoryManagement::PMPEvent>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<MemoryManagement::PMPEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkMemoryManagement_PMPEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_MemoryManagement();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkMemoryManagement_PMPEventPtrArray::BSTArray_dtor_MemoryManagement()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_dtor_MemoryManagement

// @f4 0x141b0f940
namespace ns_BSTEventSource_MemoryManagement_PMPEvent_dtor {
struct ArrayStorage {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct Object {
    void* vtable;
    ArrayStorage first;
    ArrayStorage second;
    ArrayStorage third;
};

void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Destroys the three arrays of the object, last member first.
void BSTEventSource_MemoryManagement_PMPEvent_dtor(Object* object) {
    {
        ArrayStorage& array = object->third;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->second;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->first;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }
}
}   // namespace ns_BSTEventSource_MemoryManagement_PMPEvent_dtor

// @f4 0x141b0fa50  bscore/BSTArray.inl:584
namespace ns_BSTArray_Add_MemoryManagement {
struct BSTEventSinkMemoryManagement_PMPEvent;  // BSTEventSink<MemoryManagement::PMPEvent>

// BSTArray<BSTEventSink<MemoryManagement::PMPEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkMemoryManagement_PMPEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(BSTEventSinkMemoryManagement_PMPEvent* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkMemoryManagement_PMPEventPtrArray::Add(BSTEventSinkMemoryManagement_PMPEvent* const& aValue)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkMemoryManagement_PMPEvent*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkMemoryManagement_PMPEvent**>(data)[index]) BSTEventSinkMemoryManagement_PMPEvent*(aValue);
    }
    return index;
}
}   // namespace ns_BSTArray_Add_MemoryManagement

// @f4 0x141b0fab0  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_MemoryManagement {
struct BSTEventSinkMemoryManagement_PMPEvent;  // BSTEventSink<MemoryManagement::PMPEvent>

// BSTArray<BSTEventSink<MemoryManagement::PMPEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkMemoryManagement_PMPEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkMemoryManagement_PMPEventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkMemoryManagement_PMPEvent*));
}
}   // namespace ns_BSTArray_AddUninitialized_MemoryManagement

// @f4 0x141b0fb00  bscore/BSTArray.inl:1188
namespace ns_BSTArray_Clear_MemoryManagement {
struct BSTEventSinkMemoryManagement_PMPEvent;  // BSTEventSink<MemoryManagement::PMPEvent>

// BSTArray<BSTEventSink<MemoryManagement::PMPEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkMemoryManagement_PMPEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkMemoryManagement_PMPEventPtrArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_Clear_MemoryManagement

// @f4 0x141b0fb30  bscore/IMemoryStore.h:243
class Allocator {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05(void** pointer);
};

// src: reasoned; frees *pointer through the allocator (slot 5) and clears it. Name unknown.
void IMemoryStore_DeallocateAlign(Allocator* allocator, void* unused1, void* unused2, void** pointer)
{
    allocator->Slot05(pointer);
    *pointer = 0;
}

// @f4 0x141b0fb60  bscore/BSTArray.inl:1478
namespace ns_BSTArray_MoveItems_MemoryManagement {
struct BSTEventSinkMemoryManagement_PMPEvent;  // BSTEventSink<MemoryManagement::PMPEvent>

// BSTArray<BSTEventSink<MemoryManagement::PMPEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkMemoryManagement_PMPEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkMemoryManagement_PMPEventPtrArray::MoveItems(uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    BSTArrayBase::MoveItems(data, aiDestIndex, aiSrcIndex, aiCount, sizeof(BSTEventSinkMemoryManagement_PMPEvent*));
}
}   // namespace ns_BSTArray_MoveItems_MemoryManagement

// @f4 0x141b0fb90  bscore/bstevent.h:207
namespace ns_BSTEventSource_MemoryManagement_PMPEvent_Notify {
void BSSpinLock_Lock(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

template <class T>
inline T Min(T a, T b) { return a < b ? a : b; }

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
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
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

class UnknownEvent;
class Unknown;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink {
public:
    virtual ~UnknownSink();
    virtual int ProcessEvent(const UnknownEvent* event, Unknown* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink*> sinks;
    BSTArray<UnknownSink*> pendingRegisters;
    BSTArray<UnknownSink*> pendingUnregisters;
    int8_t notifying;

    void BSTEventSource_MemoryManagement_PMPEvent_Notify(const UnknownEvent* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown::BSTEventSource_MemoryManagement_PMPEvent_Notify(const UnknownEvent* arEvent)
{
    BSSpinLock_Lock(&lock, nullptr);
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
            if (sink->ProcessEvent(arEvent, this)) {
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
}   // namespace ns_BSTEventSource_MemoryManagement_PMPEvent_Notify

// @f4 0x141b0ff10  bscore/bstsingleton.h:412
namespace ns_BSTSingletonImplicit_MemoryManagement_PMPEventSource_QInstance {
// src: PC_PDB_2019 0x141b0ff10

extern uint32_t BSTSingletonImplicit_initBarrier_MemoryManagement;
extern uint32_t BSTSingletonImplicit_local_static_guard_MemoryManagement;
void atexit_BSTSingletonImplicit_instance_MemoryManagement();

namespace MemoryManagement {
class PMPEventSource {
public:
    union { volatile uint32_t m_src[2]; volatile uint64_t m_srcQ; };
    BSTArrayHeapAllocator m_allocator1;
    BSTArrayBase m_array1;
    BSTArrayHeapAllocator m_allocator2;
    BSTArrayBase m_array2;
    BSTArrayHeapAllocator m_allocator3;
    BSTArrayBase m_array3;
    uint32_t m_pad;
    uint8_t m_bRegistered;
};
}

using MemoryManagement::PMPEventSource;

extern PMPEventSource BSTSingletonImplicit_MemoryManagement_PMPEventSource_QInstance_instance_src;

void BSTArrayHeapAllocator_ctor(void* array);
void BSTArrayBase_ctor(void* array);


template <class T> class BSTSingletonImplicit;

template <>
class BSTSingletonImplicit<PMPEventSource>
{
public:
    static PMPEventSource& QInstance();
};

PMPEventSource& BSTSingletonImplicit<PMPEventSource>::QInstance()
{
    uint32_t state = BSTSingletonImplicit_initBarrier_MemoryManagement;
    if (state != 2)
    {
        state = (uint32_t)_InterlockedCompareExchange((long*)&BSTSingletonImplicit_initBarrier_MemoryManagement, 1, 0);
        if (state == 1)
        {
            uint32_t spinCount = 0;
            for (;;)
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
                uint32_t observed = BSTSingletonImplicit_initBarrier_MemoryManagement;
                state = observed;
                if (observed != 1)
                    break;
            }
        }
    }

    if ((BSTSingletonImplicit_local_static_guard_MemoryManagement & 1) == 0)
    {
        uint32_t flags = BSTSingletonImplicit_local_static_guard_MemoryManagement | 1;
        BSTSingletonImplicit_MemoryManagement_PMPEventSource_QInstance_instance_src.m_src[0] = 0;
        void* alloc1 = &BSTSingletonImplicit_MemoryManagement_PMPEventSource_QInstance_instance_src.m_allocator1;
        BSTSingletonImplicit_local_static_guard_MemoryManagement = flags;
        BSTSingletonImplicit_MemoryManagement_PMPEventSource_QInstance_instance_src.m_src[1] = 0;
        uint64_t source = BSTSingletonImplicit_MemoryManagement_PMPEventSource_QInstance_instance_src.m_srcQ;
        (void)source;
        BSTArrayHeapAllocator_ctor(&BSTSingletonImplicit_MemoryManagement_PMPEventSource_QInstance_instance_src.m_allocator1);
        BSTArrayBase_ctor(&BSTSingletonImplicit_MemoryManagement_PMPEventSource_QInstance_instance_src.m_array1);
        BSTArrayHeapAllocator_ctor(&BSTSingletonImplicit_MemoryManagement_PMPEventSource_QInstance_instance_src.m_allocator2);
        BSTArrayBase_ctor(&BSTSingletonImplicit_MemoryManagement_PMPEventSource_QInstance_instance_src.m_array2);
        BSTArrayHeapAllocator_ctor(&BSTSingletonImplicit_MemoryManagement_PMPEventSource_QInstance_instance_src.m_allocator3);
        BSTArrayBase_ctor(&BSTSingletonImplicit_MemoryManagement_PMPEventSource_QInstance_instance_src.m_array3);
        BSTSingletonImplicit_MemoryManagement_PMPEventSource_QInstance_instance_src.m_bRegistered = 0;
        atexit(atexit_BSTSingletonImplicit_instance_MemoryManagement);
    }

    PMPEventSource& result = BSTSingletonImplicit_MemoryManagement_PMPEventSource_QInstance_instance_src;
    if (state == 0)
    {
        _mm_mfence();
        BSTSingletonImplicit_initBarrier_MemoryManagement = 2;
    }
    return result;
}
}   // namespace ns_BSTSingletonImplicit_MemoryManagement_PMPEventSource_QInstance

// @f4 0x141b10040  bscore/bstevent.h:131
namespace ns_BSTEventSource_MemoryManagement_PMPEvent_RegisterSink {
struct PointerArray
{
	BSTArrayHeapAllocator allocator;
	BSTArrayBase base;

	__forceinline uint32_t Find(void* item) const
	{
		uint32_t index = 0xFFFFFFFF;
		for (uint32_t i = 0; i < base.size && index == 0xFFFFFFFF; ++i)
		{
			if (static_cast<void**>(allocator.data)[i] == item)
				index = i;
		}
		return index;
	}

	__forceinline void PushBack(void* item)
	{
		BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
		uint32_t index = base.AddUninitialized(functor, allocator.capacity, sizeof(void*));
		if (index != 0xFFFFFFFF)
			new (&static_cast<void**>(allocator.data)[index]) void*(item);
	}

	__forceinline void AddUnique(void* item)
	{
		if (Find(item) == 0xFFFFFFFF)
			PushBack(item);
	}

	__forceinline void RemoveAt(uint32_t index)
	{
		uint32_t size = base.size;
		uint32_t after = size - index - 1;
		uint32_t count = after < 1 ? after : 1;
		base.MoveItems(allocator.data, index, size - count, count, sizeof(void*));
		--base.size;
	}
};

void BSSpinLock_Lock(BSSpinLock* lock, uint32_t pauseCount);

struct RegistrationLists
{
	BSSpinLock lock;
	PointerArray inactive;
	PointerArray active;
	PointerArray pending;
	uint8_t useActive;
};

// Registers item in the active or inactive list (once) and drops it from the pending list.
void BSTEventSource_MemoryManagement_PMPEvent_RegisterSink(RegistrationLists* lists, void* pSink)
{
	if (!pSink)
		return;
	BSSpinLock_Lock(&lists->lock, 0);
	if (lists->useActive > 0)
		lists->active.AddUnique(pSink);
	else
		lists->inactive.AddUnique(pSink);
	uint32_t index = lists->pending.Find(pSink);
	if (index != 0xFFFFFFFF)
		lists->pending.RemoveAt(index);
	lists->lock.Unlock();
}
}   // namespace ns_BSTEventSource_MemoryManagement_PMPEvent_RegisterSink

// @f4 0x141b101f0  bscore/BSTArray.inl:1146
namespace ns_BSTArray_RemoveFast_MemoryManagement {
void BSTArray_RemoveFast_MemoryManagement(void* storage, uint32_t aiIndex, uint32_t aiHowMany)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - aiIndex - aiHowMany;
    const uint32_t moved = remaining < aiHowMany ? remaining : aiHowMany;
    array->elements.MoveItems(array->allocator.data, aiIndex, array->elements.size - moved,
                              moved, 8);
    array->elements.size -= aiHowMany;
}
}   // namespace ns_BSTArray_RemoveFast_MemoryManagement

// @f4 0x141b10260  bscore/bstevent.h:166
namespace ns_BSTEventSource_MemoryManagement_PMPEvent_UnregisterSink {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);

// A BSTArray of pointers: heap block, then the count.
struct SinkArray : BSTArrayHeapAllocator, BSTArrayBase
{
    uint32_t Find(void* item) const
    {
        uint32_t index = 0xFFFFFFFF;
        for (uint32_t i = 0; i < size && index == 0xFFFFFFFF; ++i)
        {
            if (static_cast<void**>(data)[i] == item)
                index = i;
        }
        return index;
    }

    void RemoveAt(uint32_t index)
    {
        uint32_t after = size - index - 1;
        uint32_t count = after < 1 ? after : 1;
        MoveItems(data, index, size - count, count, sizeof(void*));
        --size;
    }
};

// Event source: lock, the sinks, sinks added and removed while an event is being sent, and the "sending" flag.
struct EventSinkLists
{
    BSSpinLock lock;
    SinkArray sinks;
    SinkArray pendingRegisters;
    SinkArray pendingUnregisters;
    uint8_t notifying;
};

void BSTArray_RemoveFast_MemoryManagement(SinkArray* list, uint32_t index, uint32_t count);

// Removes a sink (or queues the removal while an event is being sent) and drops it from the pending additions.
void BSTEventSource_MemoryManagement_PMPEvent_UnregisterSink(EventSinkLists* source, void* pSink)
{
    if (!pSink)
        return;
    BSSpinLock_Lock(&source->lock, 0);
    if (source->notifying > 0)
    {
        SinkArray* list = &source->pendingUnregisters;
        if (source->pendingUnregisters.Find(pSink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = pSink;
            }
        }
    }
    else
    {
        SinkArray* list = &source->sinks;
        uint32_t found = list->Find(pSink);
        if (found != 0xFFFFFFFF)
            BSTArray_RemoveFast_MemoryManagement(list, found, 1);
    }
    uint32_t index = source->pendingRegisters.Find(pSink);
    if (index != 0xFFFFFFFF)
        source->pendingRegisters.RemoveAt(index);
    source->lock.Unlock();
}
}   // namespace ns_BSTEventSource_MemoryManagement_PMPEvent_UnregisterSink

// @f4 0x142bfd390
namespace ns_atexit_BSTSingletonImplicit_instance_MemoryManagement {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BSTSingletonImplicit_MemoryManagement_PMPEventSource_QInstance_instance;
void BSTEventSource_MemoryManagement_PMPEvent_dtor(void *object);

void atexit_BSTSingletonImplicit_instance_MemoryManagement() { BSTEventSource_MemoryManagement_PMPEvent_dtor(&BSTSingletonImplicit_MemoryManagement_PMPEventSource_QInstance_instance); }
}   // namespace ns_atexit_BSTSingletonImplicit_instance_MemoryManagement
