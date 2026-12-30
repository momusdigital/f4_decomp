// Functions of bsanimation/BSUniqueBehaviorServer in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <atomic>
#include <cstdint>
#include <intrin.h>
#include <string.h>
#include <stdint.h>
#include "hkPlanarPrelude.h"
#include <Windows.h>
#include "BSScrapArray.h"
#include "BSSpinLock.h"
#include <new>
#include "MemoryManager.h"
#include <emmintrin.h>
#include <xmmintrin.h>
#include "shared/BSFixedStringIBSTCreatorIProcedureEntry.h"
#include "shared/EntryManager.h"
#include "shared/HashMap.h"
#include "shared/HkReferencedObject.h"
#include "shared/ManagedObject.h"
#include "shared/OwnedObject.h"
#include "shared/PoolEntry.h"
#include "shared/PoolOwner.h"
#include "shared/ScatterEntry.h"
#include "shared/ScatterTable.h"
#include "shared/ScatterTableEntry.h"
#include "shared/TableEntry.h"
#include "havok_base.h"
#include "shared/BSTObjectArenaScrapAllocBase.h"
#include "types/ScrapHeap.h"
#include "types/LoadedBehavior.h"
#include "types/BSTObjectArenaScrapAlloc.h"
#include "shared/BSTObjectArenaHeapAlloc.h"
#include "enums/ProcessResult.h"

// @f4 0x141717820  bsanimation/BSUniqueBehaviorServer.cpp:159
namespace ns_UniqueBehaviorServer_InitSDM {
// The engine's thread-local guard word used during initialisation.
extern "C" __declspec(thread) uint32_t etMemContextS;

// Runs the guarded initialisation step.  src: reasoned name
extern "C" void BSTSingletonSDMBase_InitSDM_UniqueBehaviorServerHelper();

// Builds the shared object.  src: reasoned name
extern "C" void* CleanupQueue_ctor_BehaviorGraphQueuePolicy(void* descriptor);

// The lazily created shared object.
// src: shared symbol map
extern "C" void* BSTSingletonSDMBase_pinstanceS_BehaviorGraphQueuePolicy;

// The descriptor handed to the builder.
// src: shared symbol map
extern "C" char BSTSingletonSDMOpStaticBuffer_cBuffer_BehaviorGraphQueuePolicy[];

// Creates the shared object once, under the thread-local guard.
// src: reasoned name
void SharedObject_EnsureCreated()
{
    struct TlsState { uint32_t saved; };
    TlsState state;
    state.saved = etMemContextS;
    etMemContextS = 0x73;

    BSTSingletonSDMBase_InitSDM_UniqueBehaviorServerHelper();

    if (BSTSingletonSDMBase_pinstanceS_BehaviorGraphQueuePolicy == NULL)
        BSTSingletonSDMBase_pinstanceS_BehaviorGraphQueuePolicy = CleanupQueue_ctor_BehaviorGraphQueuePolicy(BSTSingletonSDMOpStaticBuffer_cBuffer_BehaviorGraphQueuePolicy);

    etMemContextS = state.saved;
}
}   // namespace ns_UniqueBehaviorServer_InitSDM

// @f4 0x141717930  bsanimation/BSUniqueBehaviorServer.cpp:174
namespace ns_UniqueBehaviorServer_GetUniqueBehaviors {
// Hands the argument to the manager in BSTSingletonSDMBase_pinstanceS_UniqueBehaviorServerHelper (UniqueBehaviorServerHelper_GetUniqueBehaviors), when it exists, inside the thread's memory
// context 0x73, restoring the previous context afterwards. Real names unknown.

// The thread's current memory context id (a field of the thread-local block).
extern __declspec(thread) uint32_t etMemContextS;

// Sets the thread's memory context for a scope.  Reasoned name.
struct MemoryContextScope
{
    MemoryContextScope(uint32_t context) : saved(etMemContextS) { etMemContextS = context; }
    ~MemoryContextScope() { etMemContextS = saved; }

    uint32_t saved;
};

struct Manager;
extern Manager* BSTSingletonSDMBase_pinstanceS_UniqueBehaviorServerHelper;
void UniqueBehaviorServerHelper_GetUniqueBehaviors(Manager* manager, void* argument) throw();

void Submit(void* arBehaviorToMakeUniqueA)
{
    MemoryContextScope scope(0x73);
    if (BSTSingletonSDMBase_pinstanceS_UniqueBehaviorServerHelper)
        UniqueBehaviorServerHelper_GetUniqueBehaviors(BSTSingletonSDMBase_pinstanceS_UniqueBehaviorServerHelper, arBehaviorToMakeUniqueA);
}
}   // namespace ns_UniqueBehaviorServer_GetUniqueBehaviors

// @f4 0x141717990  bsanimation/BSUniqueBehaviorServer.cpp:182
namespace ns_UniqueBehaviorServer_ReturnBehaviors {
// Hands the argument to the manager in BSTSingletonSDMBase_pinstanceS_UniqueBehaviorServerHelper (UniqueBehaviorServerHelper_ReturnBehaviors), when it exists, inside the thread's memory
// context 0x73, restoring the previous context afterwards. Real names unknown.

// The thread's current memory context id (a field of the thread-local block).
extern __declspec(thread) uint32_t etMemContextS;

// Sets the thread's memory context for a scope.  Reasoned name.
struct MemoryContextScope
{
    MemoryContextScope(uint32_t context) : saved(etMemContextS) { etMemContextS = context; }
    ~MemoryContextScope() { etMemContextS = saved; }

    uint32_t saved;
};

struct Manager;
extern Manager* BSTSingletonSDMBase_pinstanceS_UniqueBehaviorServerHelper;
void UniqueBehaviorServerHelper_ReturnBehaviors(Manager* manager, void* argument) throw();

void Submit(void* arBehaviorToReturnA)
{
    MemoryContextScope scope(0x73);
    if (BSTSingletonSDMBase_pinstanceS_UniqueBehaviorServerHelper)
        UniqueBehaviorServerHelper_ReturnBehaviors(BSTSingletonSDMBase_pinstanceS_UniqueBehaviorServerHelper, arBehaviorToReturnA);
}
}   // namespace ns_UniqueBehaviorServer_ReturnBehaviors

// @f4 0x141717a00  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BSUniqueBehaviorServer_lambda_e8565f38_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* apList, void* apObject, unsigned int auiValue);

bool BSUniqueBehaviorServer_lambda_e8565f38_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_BSAnimationDBData(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_BSUniqueBehaviorServer_lambda_e8565f38_operator_call

// @f4 0x141717a90  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BSUniqueBehaviorServer_lambda_8a847760_operator_call {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

extern EntryManager* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, Entry* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool BSUniqueBehaviorServer_lambda_8a847760_operator_call(void* context, Entry** aHandle)
{
    EntryManager* manager = BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
    Entry* entry = *aHandle;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace ns_BSUniqueBehaviorServer_lambda_8a847760_operator_call

// @f4 0x141717ae0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BSUniqueBehaviorServer_lambda_8a847760_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BSUniqueBehaviorServer_lambda_8a847760_helper_func_cdecl(ManagedObject* const& aHandle)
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
}   // namespace ns_BSUniqueBehaviorServer_lambda_8a847760_helper_func_cdecl

// @f4 0x141717b40  bscore/BSScrapArray.inl:84
void BSTArray_LoadedBehavior_BSScrapArrayAllocator_ctor(void* apThis);

void* BSScrapArray_LoadedBehavior_ctor(void* apThis)
{
	BSTArray_LoadedBehavior_BSScrapArrayAllocator_ctor(apThis);
	return apThis;
}

// @f4 0x141717b60  bscore/BSTArray.inl:121
namespace ns_BSTArray_LoadedBehavior_BSScrapArrayAllocator_ctor {

// BSTSmallArrayHeapAllocatorCore::<unnamed_type_Buffer>  // src: PDB 1.10.155
union SmallArrayBuffer
{
    unsigned char internal[8];
    void* pExternal;
};

// BSTSmallArrayHeapAllocatorCore  // src: PDB 1.10.155
struct SmallArrayCore
{
    uint32_t uiAllocSize : 31;          // src: PDB 1.10.155
    uint32_t uiUsingInternalBuffer : 1; // src: PDB 1.10.155
    SmallArrayBuffer Buffer;
};

// BSTArray<LoadedBehavior, BSTSmallArrayHeapAllocator<8>>  // src: PDB 1.10.155
struct SmallLoadedBehaviorArray
{
    SmallArrayCore core; // 0x00
    BSTArrayBase base;   // 0x10
};

// LoadedBehavior  // src: PDB 1.10.155
class hkbBehaviorGraph;

// BSScrapArrayAllocator  // src: PDB 1.10.155
struct BSScrapArrayAllocator
{
    ScrapHeap* pScrapHeap;
    void* pBuffer;
    uint32_t uiAllocSize;
};

// BSTArray<LoadedBehavior, BSScrapArrayAllocator>  // src: PDB 1.10.155
struct ScrapLoadedBehaviorArray
{
    BSScrapArrayAllocator allocator; // 0x00
    BSTArrayBase base;               // 0x18
};

// BSTArrayAllocatorFunctor<BSScrapArrayAllocator>  // src: PDB 1.10.155
struct ScrapAllocatorFunctor
{
    const void* __vftable;
    BSScrapArrayAllocator* pAllocator;
};

extern "C" {
// BSTArrayBase::IAllocatorFunctor vftable  // src: PDB 1.10.155
extern const unsigned char BSTArrayBase_IAllocatorFunctor_vftable[];
// BSTArrayAllocatorFunctor<BSScrapArrayAllocator> vftable  // src: PDB 1.10.155
extern const unsigned char BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];

// BSTArrayBase::BSTArrayBase  // src: PDB 1.10.155
void BSTArrayBase_ctor(BSTArrayBase* apBase);
// BSTArrayBase::InitialReserve  // src: PDB 1.10.155
void BSTArrayBase_InitialReserve(BSTArrayBase* apBase, ScrapAllocatorFunctor* arFunctor, uint32_t auiReserveSize, uint32_t auiElemSize);
// BSTArrayBase::AddUninitialized  // src: PDB 1.10.155
uint32_t BSTArrayBase_AddUninitialized(BSTArrayBase* apBase, ScrapAllocatorFunctor* arFunctor, uint32_t auiCapacity, uint32_t auiElemSize);
// LoadedBehavior::LoadedBehavior  // src: PDB 1.10.155
void LoadedBehavior_ctor_BSLoadedBehavior_2(LoadedBehavior* apDest, const LoadedBehavior* apSource);
}

// BSTArray<LoadedBehavior,BSScrapArrayAllocator>::BSTArray<...> copy constructor  // src: PDB 1.10.155
ScrapLoadedBehaviorArray* BSTArray_LoadedBehavior_BSScrapArrayAllocator_ctor(ScrapLoadedBehaviorArray* this_, const SmallLoadedBehaviorArray* aCopy)
{
    const LoadedBehavior* pEnd = nullptr;

    this_->allocator.pScrapHeap = nullptr;
    this_->allocator.pBuffer = nullptr;
    this_->allocator.uiAllocSize = 0;
    BSTArrayBase_ctor(&this_->base);

    uint32_t iSize = aCopy->base.size;

    ScrapAllocatorFunctor arFunctor;
    arFunctor.__vftable = BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
    arFunctor.pAllocator = &this_->allocator;
    BSTArrayBase_InitialReserve(&this_->base, &arFunctor, iSize, 8);

    uint32_t count = aCopy->base.size;
    const LoadedBehavior* p_Buffer;
    if (count == 0)
        p_Buffer = nullptr;
    else
        p_Buffer = aCopy->core.uiUsingInternalBuffer
            ? reinterpret_cast<const LoadedBehavior*>(aCopy->core.Buffer.internal)
            : reinterpret_cast<const LoadedBehavior*>(aCopy->core.Buffer.pExternal);

    std::atomic_signal_fence(std::memory_order_seq_cst);

    if (count != 0)
    {
        const LoadedBehavior* pExternal;
        if (aCopy->core.uiUsingInternalBuffer)
            pExternal = reinterpret_cast<const LoadedBehavior*>(aCopy->core.Buffer.internal);
        else
            pExternal = reinterpret_cast<const LoadedBehavior*>(aCopy->core.Buffer.pExternal);
        pEnd = pExternal + count;
    }

    const void* baseVftable = BSTArrayBase_IAllocatorFunctor_vftable;
    for (; p_Buffer != pEnd; ++p_Buffer)
    {
        uint32_t uiAllocSize = this_->allocator.uiAllocSize;
        arFunctor.__vftable = BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
        arFunctor.pAllocator = &this_->allocator;
        uint32_t index = BSTArrayBase_AddUninitialized(&this_->base, &arFunctor, uiAllocSize, 8);
        arFunctor.__vftable = baseVftable;
        if (index != 0xFFFFFFFFu)
        {
            LoadedBehavior* dest = reinterpret_cast<LoadedBehavior*>(this_->allocator.pBuffer) + index;
            if (dest != nullptr)
                LoadedBehavior_ctor_BSLoadedBehavior_2(dest, p_Buffer);
        }
    }
    return this_;
}
}   // namespace ns_BSTArray_LoadedBehavior_BSScrapArrayAllocator_ctor

// @f4 0x141717c70  bscore/BSTArray.inl:629
namespace ns_BSTArray_Add_LoadedBehavior {
struct RefObj {
    void** m_o0;
    long m_o8;
};

struct SmallArray {
    uint32_t m_o0;
    uint32_t m_o4;
    uint64_t m_o8;
    uint32_t m_o10;
};

struct Functor {
    void* m_o0;
    SmallArray* m_o8;
};

extern void* BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_8_vftable;
extern uint32_t __fastcall BSTArrayBase_AddUninitialized(void* a1, void* a2, uint32_t a3, uint32_t a4);
extern void __fastcall BSTArray_ConstructItems_LoadedBehavior_hkRefPtr(void* a1, uint32_t a2, uint32_t a3, RefObj** a4);

uint32_t __fastcall BSTArray_Add_LoadedBehavior(SmallArray* self, RefObj** aP0) {
    Functor functor;
    functor.m_o0 = &BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_8_vftable;
    functor.m_o8 = self;
    uint32_t idx = BSTArrayBase_AddUninitialized(&self->m_o10, &functor, self->m_o0 & 0x7FFFFFFFu, 8);
    if (idx != 0xFFFFFFFF) {
        RefObj* p = *aP0;
        if (p && *reinterpret_cast<uint16_t*>(reinterpret_cast<char*>(p) + 0xA) != 0) {
            long oldVal;
            long newVal;
            do {
                oldVal = p->m_o8;
                newVal = oldVal ^ ((oldVal + 1) ^ oldVal) & 0xFFFF;
            } while (_InterlockedCompareExchange(&p->m_o8, newVal, oldVal) != oldVal);
        }
        RefObj* tmp = *aP0;
        BSTArray_ConstructItems_LoadedBehavior_hkRefPtr(self, idx, 1, &tmp);
    }
    RefObj* p = *aP0;
    if (p && *reinterpret_cast<uint16_t*>(reinterpret_cast<char*>(p) + 0xA) != 0) {
        long oldVal;
        long newVal;
        do {
            oldVal = p->m_o8;
            newVal = oldVal ^ ((oldVal - 1) ^ oldVal) & 0xFFFF;
        } while (_InterlockedCompareExchange(&p->m_o8, newVal, oldVal) != oldVal);
        if (static_cast<uint16_t>(newVal) == 0) {
            reinterpret_cast<void(__fastcall*)(RefObj*)>(p->m_o0[3])(p);
        }
    }
    *aP0 = nullptr;
    return idx;
}
}   // namespace ns_BSTArray_Add_LoadedBehavior

// @f4 0x141717d60  bssystem/IDeferredDeleter.h:479
namespace ns_IDDQueueCollection_AddToQueue_BSTSmartPointerHavokRefCount {
class IDDQueueCollection;
struct Arg2;

class IDDQueueCollection
{

public:
	virtual unsigned char IsDeletingDefferred();
public:
    void AddToQueue(unsigned __int64 auiArg1, Arg2* apArg2);
};

struct Member80_Arg2
{
	char data[0x8];
};

struct Arg2
{
	char pad00[0x80];
	Member80_Arg2 k80;
};

extern __declspec(thread) unsigned int etMemContextS;
void QueueWithOverflow_Push_hkbBehaviorGraph(void*, unsigned __int64);
void CleanupQueue_CleanupNow_BehaviorGraphQueuePolicy(Arg2*, unsigned __int64);

void IDDQueueCollection::AddToQueue(unsigned __int64 aObject, Arg2* aQueue)
{
	unsigned char r0 = IsDeletingDefferred();
	if ((unsigned char)r0)
	{
	unsigned int v0 = etMemContextS;
	etMemContextS = 0x7a;
	QueueWithOverflow_Push_hkbBehaviorGraph(&aQueue->k80, aObject);
	etMemContextS = v0;
	return;
	}
	CleanupQueue_CleanupNow_BehaviorGraphQueuePolicy(aQueue, aObject);
}
}   // namespace ns_IDDQueueCollection_AddToQueue_BSTSmartPointerHavokRefCount

// @f4 0x141717df0  bscore/BSCRC32.h:107
namespace ns_BSCRC32_CRC_hkbBehaviorGraph_BSUniqueBehaviorServer {
extern "C" {
void BSCRC32_GenerateCRC_uint64(uint32_t* out, uint64_t value, uint32_t seed);
}

// BSCRC32_CRC_hkbBehaviorGraph_BSUniqueBehaviorServer: hash a 64-bit value with the supplied seed.
uint32_t BSCRC32_CRC_hkbBehaviorGraph_BSUniqueBehaviorServer(uint64_t* aData, uint32_t aInitialValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aData, aInitialValue);
    return hash;
}
}   // namespace ns_BSCRC32_CRC_hkbBehaviorGraph_BSUniqueBehaviorServer

// @f4 0x141717e10  bscore/BSCRC32.h:96
namespace ns_BSCRC32_CRC_hkbBehaviorGraph_BSIntToType {
struct Key;
struct Context;

// A 32-bit handle.  src: reasoned name
struct Handle {
    uint32_t value;
};

void BSCRC32_GenerateCRC_uint64(Handle* handle, Key* key, int flags);

// Returns the handle for the key.
uint32_t BSCRC32_CRC_hkbBehaviorGraph_BSIntToType(Key** aData, int aInitialValue, Context* context)
{
    Handle uiCRC;
    BSCRC32_GenerateCRC_uint64(&uiCRC, *aData, aInitialValue);
    return uiCRC.value;
}
}   // namespace ns_BSCRC32_CRC_hkbBehaviorGraph_BSIntToType

// @f4 0x141717e30  bscore/BSTScatterTable.h:606
namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_hkbBehaviorGraph_AlwaysMatchFunctor {
// Bucket of a scatter table keyed by an 8-byte value.
struct ScatterTableEntry64 {
    uint64_t key;
    uint64_t value;
    ScatterTableEntry64* next;
};

// Scatter table header; the entry storage is passed separately.
struct ScatterTable64 {
    uint32_t pad00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t pad0C;
    ScatterTableEntry64* sentinel;
};

// src: reasoned name; BSTScatterTable-style remove: unlinks the entry with the key from its chain.
bool ScatterTable64_Remove(ScatterTable64* table, ScatterTableEntry64* apTable, uint32_t auiHashValue, const uint64_t* arKey)
{
    bool removed = false;
    if (apTable) {
        ScatterTableEntry64* entry = &apTable[auiHashValue & (table->capacity - 1)];
        if (entry->next) {
            ScatterTableEntry64* prev = 0;
            do {
                if (entry->key == *arKey) {
                    ScatterTableEntry64* next = entry->next;
                    removed = true;
                    if (next == table->sentinel) {
                        if (prev) {
                            prev->next = table->sentinel;
                        }
                        entry->next = 0;
                    } else {
                        entry->next = 0;
                        memcpy_s(entry, sizeof(ScatterTableEntry64), next, sizeof(ScatterTableEntry64));
                        next->next = 0;
                    }
                    ++table->freeCount;
                } else {
                    prev = entry;
                    entry = entry->next;
                }
            } while (!removed && entry != table->sentinel);
        }
    }
    return removed;
}
}   // namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_hkbBehaviorGraph_AlwaysMatchFunctor

// @f4 0x141717f00  bscore/BSTScatterTable.h:606
namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_UniqueBehaviorServerHelper {
struct Bucket
{
    void* key;
    void* value;
    Bucket* next;
};

struct PointerTable
{
    uint32_t allocationFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeHint;
    Bucket* chainEnd;

    bool BSTScatterTableKernel_ConditionalRemoveAt_UniqueBehaviorServerHelper(Bucket* buckets, uint32_t hash, void* const& key);
};

bool PointerTable::BSTScatterTableKernel_ConditionalRemoveAt_UniqueBehaviorServerHelper(Bucket* apTable, uint32_t auiHashValue, void* const& arKey)
{
    bool removed = false;
    if (apTable)
    {
        Bucket* current = apTable + (size_t(capacity - 1) & auiHashValue);
        if (current->next)
        {
            void* lookupKey = arKey;
            Bucket* previous = 0;
            do
            {
                if (current->key == lookupKey)
                {
                    Bucket* end = chainEnd;
                    Bucket* next = current->next;
                    removed = true;
                    if (next == end)
                    {
                        if (previous)
                            previous->next = end;
                        current->next = 0;
                    }
                    else
                    {
                        current->next = 0;
                        memcpy_s(current, sizeof(Bucket), next, sizeof(Bucket));
                        next->next = 0;
                    }
                    ++freeCount;
                }
                else
                {
                    previous = current;
                    current = current->next;
                }
            } while (!removed && current != chainEnd);
        }
    }
    return removed;
}
}   // namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_UniqueBehaviorServerHelper

// @f4 0x141718020  bscore/BSTArray.inl:1352
namespace ns_BSTArray_ConstructItems_hkRefPtr_hkbBehaviorGraph {

struct RefSlot {
    hkReferencedObject* object;
};

void LoadedBehavior_ctor_hkbBehaviorGraph(RefSlot* slot, hkReferencedObject* object);

// A small array block: inline storage when the top capacity bit is set.
struct SmallRefArray {
    RefSlot* GetData() { return (capacity & 0x80000000) != 0 ? reinterpret_cast<RefSlot*>(&heap) : heap; }

    uint32_t capacity;
    uint32_t unk04;
    RefSlot* heap;
};

// Fills count slots from index with object, then drops the caller's reference.
void BSTArray_ConstructItems_LoadedBehavior_hkRefPtr(SmallRefArray* array, uint32_t aiStartIndex, uint32_t aiCount, hkReferencedObject** aP0) {
    RefSlot* slot = &array->GetData()[aiStartIndex];
    if (aiCount) {
        size_t remaining = aiCount;
        do {
            if (slot) {
                LoadedBehavior_ctor_hkbBehaviorGraph(slot, *aP0);
            }
            ++slot;
        } while (--remaining);
    }
    if (*aP0) {
        (*aP0)->removeReference();
    }
    *aP0 = 0;
}
}   // namespace ns_BSTArray_ConstructItems_hkRefPtr_hkbBehaviorGraph

// @f4 0x1417180d0  bscore/BSTScatterTable.h:342
namespace ns_BSTScatterTableKernel_GetAt_BSUniqueBehaviorServer {
struct Node {
    uint64_t key;
    uint64_t val;
    Node* next;
};

struct Map {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t unk08;
    Node* end;

    bool BSTScatterTableKernel_GetAt_BSUniqueBehaviorServer(Node* buckets, uint32_t hash, const uint64_t* key, uint64_t* outVal);
};

bool Map::BSTScatterTableKernel_GetAt_BSUniqueBehaviorServer(Node* apTable, uint32_t auiHashValue, const uint64_t* aKey, uint64_t* aValue) {
    Node* found = 0;
    if (apTable) {
        Node* nd = &apTable[(capacity - 1) & auiHashValue];
        if (nd && nd->next) {
            do {
                if (nd->key == *aKey) {
                    found = nd;
                    break;
                }
                nd = nd->next;
            } while (nd && nd != end);
        }
    }
    bool ok = (found != 0);
    if (ok) {
        *aValue = found->val;
    }
    return ok;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BSUniqueBehaviorServer

// @f4 0x141718140  bscore/BSTScatterTable.h:342
namespace ns_BSTScatterTableKernel_GetAt_BSUniqueBehaviorServer_2 {
struct TableEntry {
    void* key;
    uint32_t value;
    TableEntry* next;
};

struct Table {
    uint32_t field_00;
    uint32_t size;
    uint64_t field_08;
    TableEntry* end;
};

// Looks up a key in a chained table and copies the found value out.
bool BSTScatterTableKernel_GetAt_BSUniqueBehaviorServer_2(Table* table, TableEntry* apTable, uint32_t auiHashValue, void** aKey, uint32_t* aValue)
{
    TableEntry* found = 0;
    if (apTable) {
        TableEntry* node = &apTable[(table->size - 1) & auiHashValue];
        if (node && node->next) {
            do {
                if (node->key == *aKey) {
                    found = node;
                    break;
                }
                node = node->next;
            } while (node && node != table->end);
        }
    }
    bool hit = found != 0;
    if (hit) {
        *aValue = found->value;
    }
    return hit;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BSUniqueBehaviorServer_2

// @f4 0x1417181b0  bscore/BSTScatterTable.h:962
namespace ns_BSTScatterTableBase_KillTable_hkbBehaviorGraph_BSTScatterTableHeapAllocator {
struct PoolAllocator;

extern int MemoryManager_Instance_uiinitFence;
extern PoolAllocator MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(PoolAllocator* allocator, int* state);
void MemoryManager_Deallocate(PoolAllocator* allocator, void* block, int flags);

void BSTScatterTableBase_KillTable_hkbBehaviorGraph_BSTScatterTableHeapAllocator(PoolOwner* owner, void (*aFunctor)(PoolEntry*, void*), bool abFreeMemory)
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
}   // namespace ns_BSTScatterTableBase_KillTable_hkbBehaviorGraph_BSTScatterTableHeapAllocator

// @f4 0x141718270  bscore/BSTScatterTable.h:962
namespace ns_BSTScatterTableBase_KillTable_UniqueBehaviorServerHelper {
struct PoolAllocator;

extern int MemoryManager_Instance_uiinitFence;
extern PoolAllocator MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(PoolAllocator* allocator, int* state);
void MemoryManager_Deallocate(PoolAllocator* allocator, void* block, int flags);

void BSTScatterTableBase_KillTable_UniqueBehaviorServerHelper(PoolOwner* owner, void (*aFunctor)(PoolEntry*, void*), bool abFreeMemory)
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
}   // namespace ns_BSTScatterTableBase_KillTable_UniqueBehaviorServerHelper

// @f4 0x141718330  bscore/BSTScatterTable.h:438
namespace ns_BSTScatterTableKernel_SetAt_hkbBehaviorGraph_NoOpPreviousValueFunctor {
struct BSTScatterTable;

extern "C" ScatterTableEntry* BSTScatterTableKernel_GetNewEntry_hkbBehaviorGraph_BSTScatterTableHeapAllocator(BSTScatterTable* table, ScatterTableEntry* entries);
extern "C" void               BSCRC32_GenerateCRC_uint64(uint32_t* outHash, uint64_t key, uint32_t seed);

struct BSTScatterTable {
    uint32_t           flagsOrReserved;
    uint32_t           capacity;
    uint32_t           freeCount;
    uint32_t           lastFreeIndex;
    ScatterTableEntry* sentinel;

    // BSTScatterTable<uint64_t, uint64_t>::InsertEntry instantiation; exact owner unverified
    bool BSTScatterTableKernel_SetAt_hkbBehaviorGraph_NoOpPreviousValueFunctor(
        ScatterTableEntry* entries,
        uint32_t           hash,
        const uint64_t*    key,
        const uint64_t*    value);
};

bool BSTScatterTable::BSTScatterTableKernel_SetAt_hkbBehaviorGraph_NoOpPreviousValueFunctor(
    ScatterTableEntry* entries,
    uint32_t           auiHashValue,
    const uint64_t*    aKey,
    const uint64_t*    aValue) {
    bool result = false;
    if (entries) {
        ScatterTableEntry* entry = &entries[auiHashValue & (capacity - 1)];
        if (!entry->next) {
            entry->Set(*aKey, *aValue, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterTableEntry* cur = entry;
            do {
                if (cur->key == *aKey) {
                    cur->value = *aValue;
                    result     = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);

            if (!result) {
                ScatterTableEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_hkbBehaviorGraph_BSTScatterTableHeapAllocator(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC_uint64(&existingHash, entry->key, 0);
                    ScatterTableEntry* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        freeEntry->Set(*aKey, *aValue, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(
                            freeEntry,
                            sizeof(ScatterTableEntry),
                            entry,
                            sizeof(ScatterTableEntry));
                        home->next = freeEntry;
                        entry->Set(*aKey, *aValue, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_hkbBehaviorGraph_NoOpPreviousValueFunctor

// @f4 0x1417184a0  bscore/BSTScatterTable.h:438
namespace ns_BSTScatterTableKernel_SetAt_BSUniqueBehaviorServer {
struct HashEntry
{
    uint64_t key;
    uint32_t value;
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

extern HashEntry* BSTScatterTableKernel_GetNewEntry_UniqueBehaviorServerHelper(HashTable* table, HashEntry* entries);
extern void BSCRC32_GenerateCRC_uint64(uint32_t* result, uint64_t key, uint32_t seed);

inline void Construct(HashEntry* entry, const uint64_t* key, const uint32_t* value, HashEntry* next)
{
    entry->key = *key;
    entry->value = *value;
    entry->next = next;
}

inline HashEntry* Find(HashTable* table, HashEntry* start, const uint64_t* key)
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
bool BSTScatterTableKernel_SetAt_BSUniqueBehaviorServer(HashTable* table, HashEntry* entries, uint32_t auiHashValue, const uint64_t* aKey, const uint32_t* aValue)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(auiHashValue) & (table->capacity - 1)];
        if (!bucket->next) {
            Construct(bucket, aKey, aValue, table->chainEnd);
            --table->freeCount;
            inserted = true;
        } else {
            HashEntry* found = Find(table, bucket, aKey);
            if (found) {
                found->value = *aValue;
                inserted = true;
            } else {
                HashEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_UniqueBehaviorServerHelper(table, entries);
                if (freeEntry) {
                    uint32_t residentHash;
                    BSCRC32_GenerateCRC_uint64(&residentHash, bucket->key, 0);
                    HashEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
                    if (bucket == home) {
                        Construct(freeEntry, aKey, aValue, bucket->next);
                        bucket->next = freeEntry;
                    } else {
                        while (home->next != bucket) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                        home->next = freeEntry;
                        Construct(bucket, aKey, aValue, table->chainEnd);
                    }
                    inserted = true;
                }
            }
        }
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BSUniqueBehaviorServer

// @f4 0x141718610  bscore/BSTScatterTable.h:1058
void BSTScatterTableBase_Rehash_hkbBehaviorGraph_BSTScatterTableHeapAllocator(ScatterTable* table);
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t mode);
bool BSTScatterTableKernel_SetAt_hkbBehaviorGraph_NoOpPreviousValueFunctor(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void BSTScatterTableBase_SetAtImpl_hkbBehaviorGraph_BSTScatterTableKernel(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_hkbBehaviorGraph_NoOpPreviousValueFunctor(table, table->entries, keyHash, key, value, extra)) {
        BSTScatterTableBase_Rehash_hkbBehaviorGraph_BSTScatterTableHeapAllocator(table);
    }
}

// @f4 0x1417186a0  bscore/BSTScatterTable.h:1058
namespace ns_BSTScatterTableBase_SetAtImpl_BSUniqueBehaviorServer {
void BSTScatterTableBase_Rehash_UniqueBehaviorServerHelper(ScatterTable* table);
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t mode);
bool BSTScatterTableKernel_SetAt_BSUniqueBehaviorServer(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void BSTScatterTableBase_SetAtImpl_BSUniqueBehaviorServer(ScatterTable* table, const uint64_t* aKey, uint64_t aValue, uint64_t arPreviousValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_BSUniqueBehaviorServer(table, table->entries, keyHash, aKey, aValue, arPreviousValue)) {
        BSTScatterTableBase_Rehash_UniqueBehaviorServerHelper(table);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSUniqueBehaviorServer

// @f4 0x141718a60  bssystem/IDeferredDeleter.h:513
namespace ns_CleanupQueue_ctor_BehaviorGraphQueuePolicy {
// addr: 0x140d261c0
// src: PC_PDB_2019 0x140d261c0
// src: public symbol name, PC_PDB_2019 0x140d261c0
// CleanupQueue<AnimationQueuePolicy,DoNothingCleanupPolicy,DoNothingProcessPolicy,DoNothingPostCleanupPolicy>::CleanupQueue

extern const void* const IGCQueue_vftable;   // IGCQueue vftable
extern const void* const CleanupQueue_vftable_BehaviorGraphQueuePolicy;   // CleanupQueue vftable
extern void* BSTSingletonSDMBase_pinstanceS_BehaviorGraphQueuePolicy;               // singleton instance
extern void* BSTSingletonExplicit_IDDQueueCollection_QinstancePtr_pInstanceS;               // queue collection

struct ItemQueue { char data[0xe00]; };
void BSTLocklessQueue_ObjQueueBase_ctor_BSTSmartPointerHavokRefCount(ItemQueue* queue);
void IDDQueueCollection_RegisterQueue(void* collection, void* queue);

struct SingletonBase { char pad[0x78]; };

struct OverflowList
{
    void* head;
    void* tail;
    uint64_t a;
    uint64_t b;
    uint64_t c;
    uint64_t d;
    uint32_t count;

    void Init()
    {
        head = 0;
        tail = this;
        a = 0;
        b = 0;
        c = 0;
        d = 0;
        count = 0;
    }
};

struct QueueWithOverflow
{
    ItemQueue itemQueue;
    union
    {
        struct
        {
            volatile uint32_t lockA;
            volatile uint32_t lockB;
        };
        volatile uint64_t lockAll;
    };
    OverflowList overflow;

    void Init()
    {
        BSTLocklessQueue_ObjQueueBase_ctor_BSTSmartPointerHavokRefCount(&itemQueue);
        lockA = 0;
        lockB = 0;
        lockAll;
        overflow.Init();
    }
};

struct LocalCleanupQueue
{
    const void* vtable;
    SingletonBase singleton;
    QueueWithOverflow queue;

    LocalCleanupQueue* CleanupQueue_ctor_BehaviorGraphQueuePolicy();
};

LocalCleanupQueue* LocalCleanupQueue::CleanupQueue_ctor_BehaviorGraphQueuePolicy()
{
    vtable = &IGCQueue_vftable;
    SingletonBase* base = &singleton;
    BSTSingletonSDMBase_pinstanceS_BehaviorGraphQueuePolicy = base ? (LocalCleanupQueue*)((char*)base - 8) : 0;
    vtable = &CleanupQueue_vftable_BehaviorGraphQueuePolicy;
    queue.Init();
    if (BSTSingletonExplicit_IDDQueueCollection_QinstancePtr_pInstanceS)
        IDDQueueCollection_RegisterQueue(BSTSingletonExplicit_IDDQueueCollection_QinstancePtr_pInstanceS, this);
    return this;
}
}   // namespace ns_CleanupQueue_ctor_BehaviorGraphQueuePolicy

// @f4 0x141718b10
namespace ns_BSTLocklessQueue_ObjMultiProdCons_ctor_BSTSmartPointerHavokRefCount {
void BSTLocklessQueue_ObjQueueBase_ctor_BSTSmartPointerHavokRefCount(void* apThis);

void* BSTLocklessQueue_ObjMultiProdCons_ctor_BSTSmartPointerHavokRefCount(void* apThis)
{
	BSTLocklessQueue_ObjQueueBase_ctor_BSTSmartPointerHavokRefCount(apThis);
	return apThis;
}
}   // namespace ns_BSTLocklessQueue_ObjMultiProdCons_ctor_BSTSmartPointerHavokRefCount

// @f4 0x141718b30  bscore/bstlocklessqueue.h:386
namespace ns_BSTLocklessQueue_ObjQueueBase_ctor_BSTSmartPointerHavokRefCount {
struct BehaviorGraphQueueItem {
    void* object;

    BehaviorGraphQueueItem() : object(0) {}
};

struct BehaviorGraphPointerQueue {
    BehaviorGraphQueueItem* entries[128];
    __declspec(align(128)) volatile unsigned int start;
    __declspec(align(128)) volatile unsigned int fetched;
    __declspec(align(128)) volatile unsigned int end;
    __declspec(align(128)) volatile unsigned int allocated;

    BehaviorGraphPointerQueue() {
        memset(entries, 0, sizeof(entries));
        start = 0;
        end = 0;
        fetched = 0;
        allocated = 0;
    }
};

extern void BSTLocklessQueue_PtrMultiProdCons_Add_BSTSmartPointerHavokRefCount(BehaviorGraphPointerQueue* queue, BehaviorGraphQueueItem* item);

// src: Reasoned from the BehaviorGraphQueuePolicy caller and the BSTLocklessQueue object layout.
struct BehaviorGraphObjectQueue {
    BehaviorGraphQueueItem data[64];
    BehaviorGraphPointerQueue queued;
    BehaviorGraphPointerQueue free;

    BehaviorGraphObjectQueue();
};

BehaviorGraphObjectQueue::BehaviorGraphObjectQueue() {
    for (unsigned int i = 0; i != 64; ++i)
        BSTLocklessQueue_PtrMultiProdCons_Add_BSTSmartPointerHavokRefCount(&free, &data[i]);
}
}   // namespace ns_BSTLocklessQueue_ObjQueueBase_ctor_BSTSmartPointerHavokRefCount

// @f4 0x141718d40  bscore/bstlocklessqueue.h:193
namespace ns_BSTLocklessQueue_PtrMultiProdCons_ctor_BSTSmartPointerHavokRefCount {
extern "C" __declspec(dllimport) void* __stdcall memset(void*, int, size_t);

void* BSTLocklessQueue_PtrMultiProdCons_ctor_BSTSmartPointerHavokRefCount(void* apArg1)
{
    memset(apArg1, 0, 0x400);
    *(int*)((uint8_t*)apArg1 + 0x400) = 0;
    *(int*)((uint8_t*)apArg1 + 0x500) = 0;
    *(int*)((uint8_t*)apArg1 + 0x480) = 0;
    *(int*)((uint8_t*)apArg1 + 0x580) = 0;
    return apArg1;
}
}   // namespace ns_BSTLocklessQueue_PtrMultiProdCons_ctor_BSTSmartPointerHavokRefCount

// @f4 0x141718d80  bssystem/IDeferredDeleter.h:261
namespace ns_QueueWithOverflow_ctor_hkbBehaviorGraph {
extern "C" void __fastcall BSTLocklessQueue_ObjQueueBase_ctor_BSTSmartPointerHavokRefCount(void* self);

struct Base {
    Base() { BSTLocklessQueue_ObjQueueBase_ctor_BSTSmartPointerHavokRefCount(this); }
    uint8_t pad[0xe00];
};

struct Lock {
    volatile uint32_t threadId;
    volatile uint32_t lockCount;
    Lock() : threadId(0), lockCount(0) {}
};

struct Sub {
    uint64_t f0;
    void* f8;
    uint64_t f10;
    uint64_t f18;
    uint64_t f20;
    uint64_t f28;
    uint32_t f30;
    Sub() : f0(0), f8(this), f10(0), f18(0), f20(0), f28(0), f30(0) {}
};


class Cls : public Base {
public:
    // src: reasoned name
    Cls();
private:
    Lock lock_;
    Sub sub_;
};


// Initializes base state, lock header, and intrusive sub-table.
Cls::Cls() : Base(), lock_(), sub_() {}
}   // namespace ns_QueueWithOverflow_ctor_hkbBehaviorGraph

// @f4 0x141718e90
void BSTArray_LoadedBehavior_BSScrapArrayAllocator_Clear(void*, unsigned char);
void BSTArrayBase_dtor(void*);

void BSScrapArray_LoadedBehavior_dtor(void* apArg1)
{
    BSTArray_LoadedBehavior_BSScrapArrayAllocator_Clear(apArg1, 1);
    BSTArrayBase_dtor(reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(apArg1) + 0x18));
}

// @f4 0x141718eb0  bscore/BSTArray.inl:155
namespace ns_BSTArray_LoadedBehavior_BSScrapArrayAllocator_dtor {
void BSTArray_LoadedBehavior_BSScrapArrayAllocator_Clear(void*, unsigned char);
void BSTArrayBase_dtor(void*);

void BSTArray_LoadedBehavior_BSScrapArrayAllocator_dtor(void* apArg1)
{
    BSTArray_LoadedBehavior_BSScrapArrayAllocator_Clear(apArg1, 1);
    BSTArrayBase_dtor(reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(apArg1) + 0x18));
}
}   // namespace ns_BSTArray_LoadedBehavior_BSScrapArrayAllocator_dtor

// @f4 0x141718f30  bscore/BSTObjectArena.h:149
namespace ns_BSTObjectArena_dtor_BSTSmartPointerHavokRefCount {
// src: PC_PDB_2019 0x141718f30

class hkbBehaviorGraph : public hkReferencedObject {};
struct BSTSmartPointerHavokRefCount {
    __forceinline static void Release(hkReferencedObject* p) {
        p->removeReference();
    }
};

template <class T, class RefCount>
class BSTSmartPointer {
public:
    T* ptr;
    __forceinline ~BSTSmartPointer() {
        if (ptr) {
            RefCount::Release(ptr);
        }
    }
};




template <uint32_t Align>
struct BSTObjectArenaScrapAlignAlloc : public BSTObjectArenaScrapAllocBase {
    __forceinline void Deallocate(void* apMemory) const {
        pScrapHeap->Deallocate(apMemory);
    }
};


template <class T, class AllocT, uint32_t PageCount>
class BSTObjectArena : public AllocT {
public:
    static const size_t BufferSizeC = PageCount * sizeof(T);

    struct Page {
        char cBuffer[BufferSizeC];
        Page* pNext;
    };

    Page* pHead;
    Page** ppTail;
    Page* pCurr;
    Page* pAvail;
    char* pCurrAddPos;
    char* pCurrHeadPos;
    uint32_t Size;

    __forceinline void FreeHeadPage(bool abFreeMemory) {
        Page* next = pHead->pNext;
        if (pHead == pCurr) {
            pCurrAddPos = 0;
            pCurrHeadPos = 0;
            ppTail = &pHead;
            pCurr = 0;
        } else {
            pCurrHeadPos = next->cBuffer;
        }
        if (abFreeMemory) {
            this->Deallocate(pHead);
        } else {
            pHead->pNext = pAvail;
            pAvail = pHead;
        }
        pHead = next;
    }

    __forceinline void PopFront(bool abFreeMemory = false) {
        reinterpret_cast<T*>(pCurrHeadPos)->~T();
        pCurrHeadPos += sizeof(T);
        char* endBuf = pHead->cBuffer + BufferSizeC;
        if (pCurrHeadPos >= endBuf) {
            FreeHeadPage(abFreeMemory);
        }
        --Size;
    }

    __forceinline void ClearImpl(bool abFreeMemory) {
        while (Size != 0) {
            PopFront(abFreeMemory);
        }
        while (pHead != 0) {
            FreeHeadPage(abFreeMemory);
        }
        ppTail = &pHead;
        pCurr = 0;
        pCurrAddPos = 0;
        pCurrHeadPos = 0;
        if (abFreeMemory) {
            while (pAvail != 0) {
                Page* next = pAvail->pNext;
                this->Deallocate(pAvail);
                pAvail = next;
            }
        }
    }

    void Clear(bool abFreeMemory = false);

    __forceinline char* ObtainAddPosition() {
        if (!pCurr || pCurrAddPos == pCurr->cBuffer + BufferSizeC) {
            Page* page = pAvail;
            if (page) {
                pAvail = page->pNext;
            } else {
                page = (this->Allocate(sizeof(Page)));
            }
            if (page) {
                page->pNext = 0;
                *ppTail = page;
                ppTail = &page->pNext;
            } else {
                page = 0;
            }
            pCurr = page;
            pCurrAddPos = page;
            if (!pCurrHeadPos) {
                pCurrHeadPos = page;
            }
        }
        char* pos = pCurrAddPos;
        ++Size;
        pCurrAddPos = pos + sizeof(T);
        return pos;
    }

    __forceinline void AddInline(const T& arItem) {
        char* pos = ObtainAddPosition();
        if (pos) {
            ::new (pos) T(arItem);
        }
    }

    ~BSTObjectArena();
};

template <>
BSTObjectArena<BSTSmartPointer<hkbBehaviorGraph, BSTSmartPointerHavokRefCount>, BSTObjectArenaHeapAlloc, 256>::~BSTObjectArena() {
    ClearImpl(true);
}
}   // namespace ns_BSTObjectArena_dtor_BSTSmartPointerHavokRefCount

// @f4 0x141719090  bscore/BSTScatterTable.h:1024
namespace ns_BSTScatterTableBase_dtor_hkbBehaviorGraph_BSTScatterTableHeapAllocator {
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

void BSTScatterTableKernel_NoOpFunctor_hkbBehaviorGraph_BSTScatterTableHeapAllocator(Entry* entry, void** owner);
extern char MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* heap, uint32_t* flags);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t flags);

// Releases every entry that still holds data, frees the entry storage and resets the collection.
void BSTScatterTableBase_dtor_hkbBehaviorGraph_BSTScatterTableHeapAllocator(Collection* object)
{
    Entry* entry = object->entries;
    if (entry) {
        uint32_t count = object->size;
        while (count-- != 0) {
            if (entry->data) {
                BSTScatterTableKernel_NoOpFunctor_hkbBehaviorGraph_BSTScatterTableHeapAllocator(entry, &entry->owner);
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
}   // namespace ns_BSTScatterTableBase_dtor_hkbBehaviorGraph_BSTScatterTableHeapAllocator

// @f4 0x141719150  bscore/BSTScatterTable.h:1024
namespace ns_BSTScatterTableBase_dtor_UniqueBehaviorServerHelper {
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

void BSTScatterTableKernel_NoOpFunctor_UniqueBehaviorServerHelper(Entry* entry, void** owner);
extern char MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* heap, uint32_t* flags);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t flags);

// Releases every entry that still holds data, frees the entry storage and resets the collection.
void BSTScatterTableBase_dtor_UniqueBehaviorServerHelper(Collection* object)
{
    Entry* entry = object->entries;
    if (entry) {
        uint32_t count = object->size;
        while (count-- != 0) {
            if (entry->data) {
                BSTScatterTableKernel_NoOpFunctor_UniqueBehaviorServerHelper(entry, &entry->owner);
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
}   // namespace ns_BSTScatterTableBase_dtor_UniqueBehaviorServerHelper

// @f4 0x141719440
namespace ns_QueueWithOverflow_dtor_hkbBehaviorGraph {
// QueueWithOverflow_dtor_hkbBehaviorGraph: runs BSTObjectArena_dtor_BSTSmartPointerHavokRefCount on its part at +0xE08, then BSTLocklessQueue_ObjQueueBase_dtor_BSTSmartPointerHavokRefCount on itself.
// src: reasoned (name unknown)
struct Inner {
    uint64_t unk00;  // 00

    void BSTObjectArena_dtor_BSTSmartPointerHavokRefCount();
};

struct Object {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint64_t unkB8;  // B8
    uint64_t unkC0;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    uint64_t unkE0;  // E0
    uint64_t unkE8;  // E8
    uint64_t unkF0;  // F0
    uint64_t unkF8;  // F8
    uint64_t unk100;  // 100
    uint64_t unk108;  // 108
    uint64_t unk110;  // 110
    uint64_t unk118;  // 118
    uint64_t unk120;  // 120
    uint64_t unk128;  // 128
    uint64_t unk130;  // 130
    uint64_t unk138;  // 138
    uint64_t unk140;  // 140
    uint64_t unk148;  // 148
    uint64_t unk150;  // 150
    uint64_t unk158;  // 158
    uint64_t unk160;  // 160
    uint64_t unk168;  // 168
    uint64_t unk170;  // 170
    uint64_t unk178;  // 178
    uint64_t unk180;  // 180
    uint64_t unk188;  // 188
    uint64_t unk190;  // 190
    uint64_t unk198;  // 198
    uint64_t unk1A0;  // 1A0
    uint64_t unk1A8;  // 1A8
    uint64_t unk1B0;  // 1B0
    uint64_t unk1B8;  // 1B8
    uint64_t unk1C0;  // 1C0
    uint64_t unk1C8;  // 1C8
    uint64_t unk1D0;  // 1D0
    uint64_t unk1D8;  // 1D8
    uint64_t unk1E0;  // 1E0
    uint64_t unk1E8;  // 1E8
    uint64_t unk1F0;  // 1F0
    uint64_t unk1F8;  // 1F8
    uint64_t unk200;  // 200
    uint64_t unk208;  // 208
    uint64_t unk210;  // 210
    uint64_t unk218;  // 218
    uint64_t unk220;  // 220
    uint64_t unk228;  // 228
    uint64_t unk230;  // 230
    uint64_t unk238;  // 238
    uint64_t unk240;  // 240
    uint64_t unk248;  // 248
    uint64_t unk250;  // 250
    uint64_t unk258;  // 258
    uint64_t unk260;  // 260
    uint64_t unk268;  // 268
    uint64_t unk270;  // 270
    uint64_t unk278;  // 278
    uint64_t unk280;  // 280
    uint64_t unk288;  // 288
    uint64_t unk290;  // 290
    uint64_t unk298;  // 298
    uint64_t unk2A0;  // 2A0
    uint64_t unk2A8;  // 2A8
    uint64_t unk2B0;  // 2B0
    uint64_t unk2B8;  // 2B8
    uint64_t unk2C0;  // 2C0
    uint64_t unk2C8;  // 2C8
    uint64_t unk2D0;  // 2D0
    uint64_t unk2D8;  // 2D8
    uint64_t unk2E0;  // 2E0
    uint64_t unk2E8;  // 2E8
    uint64_t unk2F0;  // 2F0
    uint64_t unk2F8;  // 2F8
    uint64_t unk300;  // 300
    uint64_t unk308;  // 308
    uint64_t unk310;  // 310
    uint64_t unk318;  // 318
    uint64_t unk320;  // 320
    uint64_t unk328;  // 328
    uint64_t unk330;  // 330
    uint64_t unk338;  // 338
    uint64_t unk340;  // 340
    uint64_t unk348;  // 348
    uint64_t unk350;  // 350
    uint64_t unk358;  // 358
    uint64_t unk360;  // 360
    uint64_t unk368;  // 368
    uint64_t unk370;  // 370
    uint64_t unk378;  // 378
    uint64_t unk380;  // 380
    uint64_t unk388;  // 388
    uint64_t unk390;  // 390
    uint64_t unk398;  // 398
    uint64_t unk3A0;  // 3A0
    uint64_t unk3A8;  // 3A8
    uint64_t unk3B0;  // 3B0
    uint64_t unk3B8;  // 3B8
    uint64_t unk3C0;  // 3C0
    uint64_t unk3C8;  // 3C8
    uint64_t unk3D0;  // 3D0
    uint64_t unk3D8;  // 3D8
    uint64_t unk3E0;  // 3E0
    uint64_t unk3E8;  // 3E8
    uint64_t unk3F0;  // 3F0
    uint64_t unk3F8;  // 3F8
    uint64_t unk400;  // 400
    uint64_t unk408;  // 408
    uint64_t unk410;  // 410
    uint64_t unk418;  // 418
    uint64_t unk420;  // 420
    uint64_t unk428;  // 428
    uint64_t unk430;  // 430
    uint64_t unk438;  // 438
    uint64_t unk440;  // 440
    uint64_t unk448;  // 448
    uint64_t unk450;  // 450
    uint64_t unk458;  // 458
    uint64_t unk460;  // 460
    uint64_t unk468;  // 468
    uint64_t unk470;  // 470
    uint64_t unk478;  // 478
    uint64_t unk480;  // 480
    uint64_t unk488;  // 488
    uint64_t unk490;  // 490
    uint64_t unk498;  // 498
    uint64_t unk4A0;  // 4A0
    uint64_t unk4A8;  // 4A8
    uint64_t unk4B0;  // 4B0
    uint64_t unk4B8;  // 4B8
    uint64_t unk4C0;  // 4C0
    uint64_t unk4C8;  // 4C8
    uint64_t unk4D0;  // 4D0
    uint64_t unk4D8;  // 4D8
    uint64_t unk4E0;  // 4E0
    uint64_t unk4E8;  // 4E8
    uint64_t unk4F0;  // 4F0
    uint64_t unk4F8;  // 4F8
    uint64_t unk500;  // 500
    uint64_t unk508;  // 508
    uint64_t unk510;  // 510
    uint64_t unk518;  // 518
    uint64_t unk520;  // 520
    uint64_t unk528;  // 528
    uint64_t unk530;  // 530
    uint64_t unk538;  // 538
    uint64_t unk540;  // 540
    uint64_t unk548;  // 548
    uint64_t unk550;  // 550
    uint64_t unk558;  // 558
    uint64_t unk560;  // 560
    uint64_t unk568;  // 568
    uint64_t unk570;  // 570
    uint64_t unk578;  // 578
    uint64_t unk580;  // 580
    uint64_t unk588;  // 588
    uint64_t unk590;  // 590
    uint64_t unk598;  // 598
    uint64_t unk5A0;  // 5A0
    uint64_t unk5A8;  // 5A8
    uint64_t unk5B0;  // 5B0
    uint64_t unk5B8;  // 5B8
    uint64_t unk5C0;  // 5C0
    uint64_t unk5C8;  // 5C8
    uint64_t unk5D0;  // 5D0
    uint64_t unk5D8;  // 5D8
    uint64_t unk5E0;  // 5E0
    uint64_t unk5E8;  // 5E8
    uint64_t unk5F0;  // 5F0
    uint64_t unk5F8;  // 5F8
    uint64_t unk600;  // 600
    uint64_t unk608;  // 608
    uint64_t unk610;  // 610
    uint64_t unk618;  // 618
    uint64_t unk620;  // 620
    uint64_t unk628;  // 628
    uint64_t unk630;  // 630
    uint64_t unk638;  // 638
    uint64_t unk640;  // 640
    uint64_t unk648;  // 648
    uint64_t unk650;  // 650
    uint64_t unk658;  // 658
    uint64_t unk660;  // 660
    uint64_t unk668;  // 668
    uint64_t unk670;  // 670
    uint64_t unk678;  // 678
    uint64_t unk680;  // 680
    uint64_t unk688;  // 688
    uint64_t unk690;  // 690
    uint64_t unk698;  // 698
    uint64_t unk6A0;  // 6A0
    uint64_t unk6A8;  // 6A8
    uint64_t unk6B0;  // 6B0
    uint64_t unk6B8;  // 6B8
    uint64_t unk6C0;  // 6C0
    uint64_t unk6C8;  // 6C8
    uint64_t unk6D0;  // 6D0
    uint64_t unk6D8;  // 6D8
    uint64_t unk6E0;  // 6E0
    uint64_t unk6E8;  // 6E8
    uint64_t unk6F0;  // 6F0
    uint64_t unk6F8;  // 6F8
    uint64_t unk700;  // 700
    uint64_t unk708;  // 708
    uint64_t unk710;  // 710
    uint64_t unk718;  // 718
    uint64_t unk720;  // 720
    uint64_t unk728;  // 728
    uint64_t unk730;  // 730
    uint64_t unk738;  // 738
    uint64_t unk740;  // 740
    uint64_t unk748;  // 748
    uint64_t unk750;  // 750
    uint64_t unk758;  // 758
    uint64_t unk760;  // 760
    uint64_t unk768;  // 768
    uint64_t unk770;  // 770
    uint64_t unk778;  // 778
    uint64_t unk780;  // 780
    uint64_t unk788;  // 788
    uint64_t unk790;  // 790
    uint64_t unk798;  // 798
    uint64_t unk7A0;  // 7A0
    uint64_t unk7A8;  // 7A8
    uint64_t unk7B0;  // 7B0
    uint64_t unk7B8;  // 7B8
    uint64_t unk7C0;  // 7C0
    uint64_t unk7C8;  // 7C8
    uint64_t unk7D0;  // 7D0
    uint64_t unk7D8;  // 7D8
    uint64_t unk7E0;  // 7E0
    uint64_t unk7E8;  // 7E8
    uint64_t unk7F0;  // 7F0
    uint64_t unk7F8;  // 7F8
    uint64_t unk800;  // 800
    uint64_t unk808;  // 808
    uint64_t unk810;  // 810
    uint64_t unk818;  // 818
    uint64_t unk820;  // 820
    uint64_t unk828;  // 828
    uint64_t unk830;  // 830
    uint64_t unk838;  // 838
    uint64_t unk840;  // 840
    uint64_t unk848;  // 848
    uint64_t unk850;  // 850
    uint64_t unk858;  // 858
    uint64_t unk860;  // 860
    uint64_t unk868;  // 868
    uint64_t unk870;  // 870
    uint64_t unk878;  // 878
    uint64_t unk880;  // 880
    uint64_t unk888;  // 888
    uint64_t unk890;  // 890
    uint64_t unk898;  // 898
    uint64_t unk8A0;  // 8A0
    uint64_t unk8A8;  // 8A8
    uint64_t unk8B0;  // 8B0
    uint64_t unk8B8;  // 8B8
    uint64_t unk8C0;  // 8C0
    uint64_t unk8C8;  // 8C8
    uint64_t unk8D0;  // 8D0
    uint64_t unk8D8;  // 8D8
    uint64_t unk8E0;  // 8E0
    uint64_t unk8E8;  // 8E8
    uint64_t unk8F0;  // 8F0
    uint64_t unk8F8;  // 8F8
    uint64_t unk900;  // 900
    uint64_t unk908;  // 908
    uint64_t unk910;  // 910
    uint64_t unk918;  // 918
    uint64_t unk920;  // 920
    uint64_t unk928;  // 928
    uint64_t unk930;  // 930
    uint64_t unk938;  // 938
    uint64_t unk940;  // 940
    uint64_t unk948;  // 948
    uint64_t unk950;  // 950
    uint64_t unk958;  // 958
    uint64_t unk960;  // 960
    uint64_t unk968;  // 968
    uint64_t unk970;  // 970
    uint64_t unk978;  // 978
    uint64_t unk980;  // 980
    uint64_t unk988;  // 988
    uint64_t unk990;  // 990
    uint64_t unk998;  // 998
    uint64_t unk9A0;  // 9A0
    uint64_t unk9A8;  // 9A8
    uint64_t unk9B0;  // 9B0
    uint64_t unk9B8;  // 9B8
    uint64_t unk9C0;  // 9C0
    uint64_t unk9C8;  // 9C8
    uint64_t unk9D0;  // 9D0
    uint64_t unk9D8;  // 9D8
    uint64_t unk9E0;  // 9E0
    uint64_t unk9E8;  // 9E8
    uint64_t unk9F0;  // 9F0
    uint64_t unk9F8;  // 9F8
    uint64_t unkA00;  // A00
    uint64_t unkA08;  // A08
    uint64_t unkA10;  // A10
    uint64_t unkA18;  // A18
    uint64_t unkA20;  // A20
    uint64_t unkA28;  // A28
    uint64_t unkA30;  // A30
    uint64_t unkA38;  // A38
    uint64_t unkA40;  // A40
    uint64_t unkA48;  // A48
    uint64_t unkA50;  // A50
    uint64_t unkA58;  // A58
    uint64_t unkA60;  // A60
    uint64_t unkA68;  // A68
    uint64_t unkA70;  // A70
    uint64_t unkA78;  // A78
    uint64_t unkA80;  // A80
    uint64_t unkA88;  // A88
    uint64_t unkA90;  // A90
    uint64_t unkA98;  // A98
    uint64_t unkAA0;  // AA0
    uint64_t unkAA8;  // AA8
    uint64_t unkAB0;  // AB0
    uint64_t unkAB8;  // AB8
    uint64_t unkAC0;  // AC0
    uint64_t unkAC8;  // AC8
    uint64_t unkAD0;  // AD0
    uint64_t unkAD8;  // AD8
    uint64_t unkAE0;  // AE0
    uint64_t unkAE8;  // AE8
    uint64_t unkAF0;  // AF0
    uint64_t unkAF8;  // AF8
    uint64_t unkB00;  // B00
    uint64_t unkB08;  // B08
    uint64_t unkB10;  // B10
    uint64_t unkB18;  // B18
    uint64_t unkB20;  // B20
    uint64_t unkB28;  // B28
    uint64_t unkB30;  // B30
    uint64_t unkB38;  // B38
    uint64_t unkB40;  // B40
    uint64_t unkB48;  // B48
    uint64_t unkB50;  // B50
    uint64_t unkB58;  // B58
    uint64_t unkB60;  // B60
    uint64_t unkB68;  // B68
    uint64_t unkB70;  // B70
    uint64_t unkB78;  // B78
    uint64_t unkB80;  // B80
    uint64_t unkB88;  // B88
    uint64_t unkB90;  // B90
    uint64_t unkB98;  // B98
    uint64_t unkBA0;  // BA0
    uint64_t unkBA8;  // BA8
    uint64_t unkBB0;  // BB0
    uint64_t unkBB8;  // BB8
    uint64_t unkBC0;  // BC0
    uint64_t unkBC8;  // BC8
    uint64_t unkBD0;  // BD0
    uint64_t unkBD8;  // BD8
    uint64_t unkBE0;  // BE0
    uint64_t unkBE8;  // BE8
    uint64_t unkBF0;  // BF0
    uint64_t unkBF8;  // BF8
    uint64_t unkC00;  // C00
    uint64_t unkC08;  // C08
    uint64_t unkC10;  // C10
    uint64_t unkC18;  // C18
    uint64_t unkC20;  // C20
    uint64_t unkC28;  // C28
    uint64_t unkC30;  // C30
    uint64_t unkC38;  // C38
    uint64_t unkC40;  // C40
    uint64_t unkC48;  // C48
    uint64_t unkC50;  // C50
    uint64_t unkC58;  // C58
    uint64_t unkC60;  // C60
    uint64_t unkC68;  // C68
    uint64_t unkC70;  // C70
    uint64_t unkC78;  // C78
    uint64_t unkC80;  // C80
    uint64_t unkC88;  // C88
    uint64_t unkC90;  // C90
    uint64_t unkC98;  // C98
    uint64_t unkCA0;  // CA0
    uint64_t unkCA8;  // CA8
    uint64_t unkCB0;  // CB0
    uint64_t unkCB8;  // CB8
    uint64_t unkCC0;  // CC0
    uint64_t unkCC8;  // CC8
    uint64_t unkCD0;  // CD0
    uint64_t unkCD8;  // CD8
    uint64_t unkCE0;  // CE0
    uint64_t unkCE8;  // CE8
    uint64_t unkCF0;  // CF0
    uint64_t unkCF8;  // CF8
    uint64_t unkD00;  // D00
    uint64_t unkD08;  // D08
    uint64_t unkD10;  // D10
    uint64_t unkD18;  // D18
    uint64_t unkD20;  // D20
    uint64_t unkD28;  // D28
    uint64_t unkD30;  // D30
    uint64_t unkD38;  // D38
    uint64_t unkD40;  // D40
    uint64_t unkD48;  // D48
    uint64_t unkD50;  // D50
    uint64_t unkD58;  // D58
    uint64_t unkD60;  // D60
    uint64_t unkD68;  // D68
    uint64_t unkD70;  // D70
    uint64_t unkD78;  // D78
    uint64_t unkD80;  // D80
    uint64_t unkD88;  // D88
    uint64_t unkD90;  // D90
    uint64_t unkD98;  // D98
    uint64_t unkDA0;  // DA0
    uint64_t unkDA8;  // DA8
    uint64_t unkDB0;  // DB0
    uint64_t unkDB8;  // DB8
    uint64_t unkDC0;  // DC0
    uint64_t unkDC8;  // DC8
    uint64_t unkDD0;  // DD0
    uint64_t unkDD8;  // DD8
    uint64_t unkDE0;  // DE0
    uint64_t unkDE8;  // DE8
    uint64_t unkDF0;  // DF0
    uint64_t unkDF8;  // DF8
    uint64_t unkE00;  // E00
    Inner part;  // E08

    void BSTLocklessQueue_ObjQueueBase_dtor_BSTSmartPointerHavokRefCount();
    void QueueWithOverflow_dtor_hkbBehaviorGraph();
};

void Object::QueueWithOverflow_dtor_hkbBehaviorGraph()
{
    part.BSTObjectArena_dtor_BSTSmartPointerHavokRefCount();
    BSTLocklessQueue_ObjQueueBase_dtor_BSTSmartPointerHavokRefCount();
}
}   // namespace ns_QueueWithOverflow_dtor_hkbBehaviorGraph

// @f4 0x141719470  bsanimation/BSUniqueBehaviorServer.cpp:41
namespace ns_UniqueBehaviorServerHelper_dtor {
struct UniqueBehaviorServerHelper;

struct Member18_Object
{
	char data[0x30];
};

struct Member48_Object
{
	char data[0x8];
};

struct UniqueBehaviorServerHelper
{
	char pad00[0x18];
	Member18_Object k18;
	Member48_Object k48;
};

extern unsigned __int64 BSTSingletonSDMBase_pinstanceS_UniqueBehaviorServerHelper;
unsigned __int64 BSTScatterTableBase_dtor_hkbBehaviorGraph_BSTScatterTableHeapAllocator(void*);
unsigned __int64 BSTScatterTableBase_dtor_UniqueBehaviorServerHelper(void*);

void UniqueBehaviorServerHelper_dtor(UniqueBehaviorServerHelper* apThis)
{
	unsigned __int64 k482 = BSTScatterTableBase_dtor_hkbBehaviorGraph_BSTScatterTableHeapAllocator(&apThis->k48);
	unsigned __int64 v0 = k482;
	unsigned __int64 k182 = BSTScatterTableBase_dtor_UniqueBehaviorServerHelper(&apThis->k18);
	unsigned __int64 v1 = k182;
	BSTSingletonSDMBase_pinstanceS_UniqueBehaviorServerHelper = 0;
}
}   // namespace ns_UniqueBehaviorServerHelper_dtor

// @f4 0x141719530
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_hkbBehaviorGraph_BSTScatterTableDefaultKVStorage {
extern int MemoryManager_Instance_uiinitFence;
extern uint64_t MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(uint64_t* heap, int* state);
void MemoryManager_Deallocate(uint64_t* heap, OwnedObject* object, int mode);

void* BSTScatterTableEntry_scalar_deleting_dtor_hkbBehaviorGraph_BSTScatterTableDefaultKVStorage(OwnedObject* object, uint32_t flags)
{
    object->payload = 0;

    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_hkbBehaviorGraph_BSTScatterTableDefaultKVStorage

// @f4 0x141719580
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_UniqueBehaviorServerHelper {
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

void* BSTScatterTableEntry_scalar_deleting_dtor_UniqueBehaviorServerHelper(void** self, uint32_t flags) {
    self[2] = nullptr;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_UniqueBehaviorServerHelper

// @f4 0x1417195d0
namespace ns_BSTSmartPointer_scalar_deleting_dtor_hkbBehaviorGraph {
// Reference-counted object: vtable at +0, the 32-bit reference word at +8. Its low half is the count, its high
// half is a flag word (non-zero when the object takes part in counting).
union RefWord {
    uint32_t word;
    struct {
        uint16_t count;
        uint16_t flags;
    } half;
};

struct RefCountedObject {
    void (**vtable)(RefCountedObject*);
    RefWord refs;
};

// Deferred-release manager and its one-time initialisation word.
extern char MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(void* manager, uint32_t* initState);
void MemoryManager_Deallocate(void* manager, void* slot, int deferred);

// Drops the reference held by the slot; the slot itself is returned. With bit 0 of flag set, the slot is also
// handed to the deferred-release manager.
RefCountedObject** BSTSmartPointer_scalar_deleting_dtor_hkbBehaviorGraph(RefCountedObject** slot, int flag) {
    RefCountedObject* obj = *slot;
    if (obj && obj->refs.half.flags) {
        uint32_t old;
        uint32_t desired;
        do {
            old = obj->refs.word;
            desired = old ^ (((old - 1) ^ old) & 0xffff);
        } while ((uint32_t)_InterlockedCompareExchange((long*)&obj->refs.word, desired, old) != old);
        if ((uint16_t)desired == 0) {
            obj->vtable[3](obj);
        }
    }
    if (flag & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, slot, 0);
    }
    return slot;
}
}   // namespace ns_BSTSmartPointer_scalar_deleting_dtor_hkbBehaviorGraph

// @f4 0x141719670
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void CleanupQueue_dtor_BehaviorGraphQueuePolicy(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CleanupQueue_scalar_deleting_dtor_BehaviorGraphQueuePolicy(void* apArg1, int apArg2)
{
    CleanupQueue_dtor_BehaviorGraphQueuePolicy(apArg1, apArg2);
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

// @f4 0x1417196d0
namespace ns_UniqueBehaviorServerHelper_scalar_deleting_dtor {
extern "C" void BSTScatterTableBase_dtor_hkbBehaviorGraph_BSTScatterTableHeapAllocator(void* self);
extern "C" void BSTScatterTableBase_dtor_UniqueBehaviorServerHelper(void* self);
extern "C" void MemoryManager_UpdateInitState(void* self, void* a);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" void* BSTSingletonSDMBase_pinstanceS_UniqueBehaviorServerHelper;
extern "C" int MemoryManager_Instance_uiinitFence;
extern "C" char MemoryManager_Instance_cbuffer;

extern "C" void* UniqueBehaviorServerHelper_scalar_deleting_dtor(void* self, int flags)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self);
    BSTScatterTableBase_dtor_hkbBehaviorGraph_BSTScatterTableHeapAllocator(p + 0x48);
    BSTScatterTableBase_dtor_UniqueBehaviorServerHelper(p + 0x18);
    BSTSingletonSDMBase_pinstanceS_UniqueBehaviorServerHelper = nullptr;
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, self, false);
    }
    return self;
}
}   // namespace ns_UniqueBehaviorServerHelper_scalar_deleting_dtor

// @f4 0x1417197c0  bscore/BSTObjectArena.h:176
namespace ns_BSTObjectArena_Add_BSTSmartPointerHavokRefCount {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0; // +0x0
};

struct Object2
{
    void* m0; // +0x0
};

struct Object3
{
    uint8_t pad0[0x30];
    int m30; // +0x30
};

Object2* BSTObjectArena_Reserve_BSTSmartPointerHavokRefCount(void*, void*);

static inline void HkAddReference(void* p)
{
    HkReferencedObject* o = (HkReferencedObject*)p;
    if (((o->m8 >> 16) & 0xffff) != 0)
    {
        long* word = (long*)&o->m8;
        long oldVal, newVal;
        do
        {
            oldVal = *word;
            newVal = (oldVal & 0xffff0000) | ((oldVal + 1) & 0xffff);
        } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
    }
}

int BSTObjectArena_Add_BSTSmartPointerHavokRefCount(Object3* apArg1, Object* arElem)
{
    Object2* result = (Object2*)(BSTObjectArena_Reserve_BSTSmartPointerHavokRefCount(apArg1, arElem));
    if (result != 0)
    {
        result->m0 = arElem->m0;
        if (arElem->m0 != 0)
        {
            HkAddReference(arElem->m0);
        }
    }
    return apArg1->m30 - 1;
}
}   // namespace ns_BSTObjectArena_Add_BSTSmartPointerHavokRefCount

// @f4 0x141719830  bssystem/IDeferredDeleter.h:541
namespace ns_CleanupQueue_Add_BehaviorGraphQueuePolicy {
// The per-thread allocation context id.  src: reasoned name
extern __declspec(thread) uint32_t etMemContextS;

// src: reasoned name
struct Member {
    char unknown000[1];
};

// src: reasoned name
struct Owner {
    char unknown000[0x80];
    Member member;

    void CleanupQueue_Add_BehaviorGraphQueuePolicy(void* arg);
};

void QueueWithOverflow_Push_hkbBehaviorGraph(Member* member, void* arg);

// Forwards to the member with the thread context set to 0x7a, restoring it afterwards.
void Owner::CleanupQueue_Add_BehaviorGraphQueuePolicy(void* aItem)
{
    uint32_t saved = etMemContextS;
    etMemContextS = 0x7a;
    QueueWithOverflow_Push_hkbBehaviorGraph(&member, aItem);
    etMemContextS = saved;
}
}   // namespace ns_CleanupQueue_Add_BehaviorGraphQueuePolicy

// @f4 0x141719880  bscore/bstlocklessqueue.h:218
namespace ns_BSTLocklessQueue_PtrMultiProdCons_Add_BSTSmartPointerHavokRefCount {
struct LockFreeQueue {
    void* items[0x80];
    volatile long readHead;
    uint32_t pad00;
    uint64_t gap1_00;
    uint64_t gap1_01;
    uint64_t gap1_02;
    uint64_t gap1_03;
    uint64_t gap1_04;
    uint64_t gap1_05;
    uint64_t gap1_06;
    uint64_t gap1_07;
    uint64_t gap1_08;
    uint64_t gap1_09;
    uint64_t gap1_10;
    uint64_t gap1_11;
    uint64_t gap1_12;
    uint64_t gap1_13;
    uint64_t gap1_14;
    volatile long readTail;
    uint32_t pad01;
    uint64_t gap2_00;
    uint64_t gap2_01;
    uint64_t gap2_02;
    uint64_t gap2_03;
    uint64_t gap2_04;
    uint64_t gap2_05;
    uint64_t gap2_06;
    uint64_t gap2_07;
    uint64_t gap2_08;
    uint64_t gap2_09;
    uint64_t gap2_10;
    uint64_t gap2_11;
    uint64_t gap2_12;
    uint64_t gap2_13;
    uint64_t gap2_14;
    volatile long writeTail;
    uint32_t pad02;
    uint64_t gap3_00;
    uint64_t gap3_01;
    uint64_t gap3_02;
    uint64_t gap3_03;
    uint64_t gap3_04;
    uint64_t gap3_05;
    uint64_t gap3_06;
    uint64_t gap3_07;
    uint64_t gap3_08;
    uint64_t gap3_09;
    uint64_t gap3_10;
    uint64_t gap3_11;
    uint64_t gap3_12;
    uint64_t gap3_13;
    uint64_t gap3_14;
    volatile long writeHead;

    void BSTLocklessQueue_PtrMultiProdCons_Add_BSTSmartPointerHavokRefCount(void* item);
};

// Pushes an item into a lock-free ring buffer and advances the write tail.
// src: reasoned name
void LockFreeQueue::BSTLocklessQueue_PtrMultiProdCons_Add_BSTSmartPointerHavokRefCount(void* apElement) {
    long head;
    for (head = writeHead; ; head = writeHead) {
        if (((readTail ^ (head + 1)) & 0x7f) == 0) {
            Sleep(0);
        } else if (_InterlockedCompareExchange(&writeHead, head + 1, head) == head) {
            break;
        }
    }
    items[head & 0x7f] = apElement;
    long tail = writeTail;
    if (items[tail & 0x7f]) {
        do {
            if (writeTail == writeHead) {
                break;
            }
            if (_InterlockedCompareExchange(&writeTail, tail + 1, tail) != tail) {
                break;
            }
            tail = writeTail;
        } while (items[tail & 0x7f]);
    }
}
}   // namespace ns_BSTLocklessQueue_PtrMultiProdCons_Add_BSTSmartPointerHavokRefCount

// @f4 0x141719940  bscore/BSTArray.inl:731
namespace ns_BSTArray_LoadedBehavior_BSScrapArrayAllocator_AddUninitialized {

// An array of 8-byte items grown on demand; the element count lives in its base.
class ItemArray : public BSScrapArrayAllocator
{
public:
    BSTArrayBase base;  // 0x18
};

// Adds one uninitialised element and returns its index.
uint32_t BSTArray_LoadedBehavior_BSScrapArrayAllocator_AddUninitialized(ItemArray* array)
{
    uint32_t capacity = array->capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(array);
    return array->base.AddUninitialized(functor, capacity, sizeof(void*));
}
}   // namespace ns_BSTArray_LoadedBehavior_BSScrapArrayAllocator_AddUninitialized

// @f4 0x141719980  bscore/bstlocklessqueue.h:358
namespace ns_BSTLocklessQueue_ObjQueueBase_AllocAndProduce_BSTSmartPointerHavokRefCount {
struct Context {
    void* field000;
    void* field008;
    void* field010;
    void* field018;
    void* field020;
    void* field028;
    void* field030;
    void* field038;
    void* field040;
    void* field048;
    void* field050;
    void* field058;
    void* field060;
    void* field068;
    void* field070;
    void* field078;
    void* field080;
    void* field088;
    void* field090;
    void* field098;
    void* field0A0;
    void* field0A8;
    void* field0B0;
    void* field0B8;
    void* field0C0;
    void* field0C8;
    void* field0D0;
    void* field0D8;
    void* field0E0;
    void* field0E8;
    void* field0F0;
    void* field0F8;
    void* field100;
    void* field108;
    void* field110;
    void* field118;
    void* field120;
    void* field128;
    void* field130;
    void* field138;
    void* field140;
    void* field148;
    void* field150;
    void* field158;
    void* field160;
    void* field168;
    void* field170;
    void* field178;
    void* field180;
    void* field188;
    void* field190;
    void* field198;
    void* field1A0;
    void* field1A8;
    void* field1B0;
    void* field1B8;
    void* field1C0;
    void* field1C8;
    void* field1D0;
    void* field1D8;
    void* field1E0;
    void* field1E8;
    void* field1F0;
    void* field1F8;
    void* collection;
    void* field208;
    void* field210;
    void* field218;
    void* field220;
    void* field228;
    void* field230;
    void* field238;
    void* field240;
    void* field248;
    void* field250;
    void* field258;
    void* field260;
    void* field268;
    void* field270;
    void* field278;
    void* field280;
    void* field288;
    void* field290;
    void* field298;
    void* field2A0;
    void* field2A8;
    void* field2B0;
    void* field2B8;
    void* field2C0;
    void* field2C8;
    void* field2D0;
    void* field2D8;
    void* field2E0;
    void* field2E8;
    void* field2F0;
    void* field2F8;
    void* field300;
    void* field308;
    void* field310;
    void* field318;
    void* field320;
    void* field328;
    void* field330;
    void* field338;
    void* field340;
    void* field348;
    void* field350;
    void* field358;
    void* field360;
    void* field368;
    void* field370;
    void* field378;
    void* field380;
    void* field388;
    void* field390;
    void* field398;
    void* field3A0;
    void* field3A8;
    void* field3B0;
    void* field3B8;
    void* field3C0;
    void* field3C8;
    void* field3D0;
    void* field3D8;
    void* field3E0;
    void* field3E8;
    void* field3F0;
    void* field3F8;
    void* field400;
    void* field408;
    void* field410;
    void* field418;
    void* field420;
    void* field428;
    void* field430;
    void* field438;
    void* field440;
    void* field448;
    void* field450;
    void* field458;
    void* field460;
    void* field468;
    void* field470;
    void* field478;
    void* field480;
    void* field488;
    void* field490;
    void* field498;
    void* field4A0;
    void* field4A8;
    void* field4B0;
    void* field4B8;
    void* field4C0;
    void* field4C8;
    void* field4D0;
    void* field4D8;
    void* field4E0;
    void* field4E8;
    void* field4F0;
    void* field4F8;
    void* field500;
    void* field508;
    void* field510;
    void* field518;
    void* field520;
    void* field528;
    void* field530;
    void* field538;
    void* field540;
    void* field548;
    void* field550;
    void* field558;
    void* field560;
    void* field568;
    void* field570;
    void* field578;
    void* field580;
    void* field588;
    void* field590;
    void* field598;
    void* field5A0;
    void* field5A8;
    void* field5B0;
    void* field5B8;
    void* field5C0;
    void* field5C8;
    void* field5D0;
    void* field5D8;
    void* field5E0;
    void* field5E8;
    void* field5F0;
    void* field5F8;
    void* field600;
    void* field608;
    void* field610;
    void* field618;
    void* field620;
    void* field628;
    void* field630;
    void* field638;
    void* field640;
    void* field648;
    void* field650;
    void* field658;
    void* field660;
    void* field668;
    void* field670;
    void* field678;
    void* field680;
    void* field688;
    void* field690;
    void* field698;
    void* field6A0;
    void* field6A8;
    void* field6B0;
    void* field6B8;
    void* field6C0;
    void* field6C8;
    void* field6D0;
    void* field6D8;
    void* field6E0;
    void* field6E8;
    void* field6F0;
    void* field6F8;
    void* field700;
    void* field708;
    void* field710;
    void* field718;
    void* field720;
    void* field728;
    void* field730;
    void* field738;
    void* field740;
    void* field748;
    void* field750;
    void* field758;
    void* field760;
    void* field768;
    void* field770;
    void* field778;
    void* field780;
    void* field788;
    void* field790;
    void* field798;
    void* field7A0;
    void* field7A8;
    void* field7B0;
    void* field7B8;
    void* field7C0;
    void* field7C8;
    void* field7D0;
    void* field7D8;
    void* field7E0;
    void* field7E8;
    void* field7F0;
    void* field7F8;
    void* pool;
};
void* BSTLocklessQueue_PtrMultiProdCons_Next_BSTSmartPointerHavokRefCount(void*);
void BSTSmartPointer_operator_assign_hkbBehaviorGraph(void*, void*);
void BSTLocklessQueue_PtrMultiProdCons_Add_BSTSmartPointerHavokRefCount(void*, void*);
bool BSTLocklessQueue_ObjQueueBase_AllocAndProduce_BSTSmartPointerHavokRefCount(Context* context, void* apObj)
{
    void* item = BSTLocklessQueue_PtrMultiProdCons_Next_BSTSmartPointerHavokRefCount(&context->pool);
    if (!item)
        return false;
    BSTSmartPointer_operator_assign_hkbBehaviorGraph(item, apObj);
    BSTLocklessQueue_PtrMultiProdCons_Add_BSTSmartPointerHavokRefCount(&context->collection, item);
    return true;
}
}   // namespace ns_BSTLocklessQueue_ObjQueueBase_AllocAndProduce_BSTSmartPointerHavokRefCount

// @f4 0x141719a00  bscore/BSTScatterTable.h:1665
namespace ns_BSTScatterTableHeapAllocator_Allocate_hkbBehaviorGraph_BSTScatterTableDefaultKVStorage {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_hkbBehaviorGraph_BSTScatterTableDefaultKVStorage(ArrayAllocator*, uint32_t auiCount)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    const size_t elementSize = 24;
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, auiCount * elementSize, 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_hkbBehaviorGraph_BSTScatterTableDefaultKVStorage

// @f4 0x141719a50  bscore/BSTScatterTable.h:1665
namespace ns_BSTScatterTableHeapAllocator_Allocate_UniqueBehaviorServerHelper {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_UniqueBehaviorServerHelper(ArrayAllocator*, uint32_t auiCount)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    const size_t elementSize = 24;
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, auiCount * elementSize, 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_UniqueBehaviorServerHelper

// @f4 0x141719aa0  bssystem/IDeferredDeleter.h:634
namespace ns_CleanupQueue_CleanNextItem_BehaviorGraphQueuePolicy {
// src: PC_PDB_2019 0x141719aa0

class hkbBehaviorGraph;

class BSTSmartPointerHavokRefCount {};

union RefCountWord {
    uint32_t value;
    struct Halves {
        uint16_t count;
        uint16_t lockFlag;
    } halves;
};

typedef volatile long InterlockedLong;

class hkbBehaviorGraphImpl {
public:
    void** vtable;
    RefCountWord refCount;
};

template <class T, class Policy>
struct BSTSmartPointer {
    T* pPtr;

    void release()
    {
        hkbBehaviorGraphImpl* graph = reinterpret_cast<hkbBehaviorGraphImpl*>(pPtr);
        if (graph != 0 && graph->refCount.halves.lockFlag != 0) {
            uint32_t newCount = 0;
            for (;;) {
                const uint32_t oldCount = graph->refCount.value;
                newCount = (((oldCount - 1) ^ oldCount) & 0xffffu) ^ oldCount;
                if (_InterlockedCompareExchange(&graph->refCount.value,
                                                static_cast<long>(newCount), static_cast<long>(oldCount))
                    == static_cast<long>(oldCount))
                    break;
            }
            if ((newCount & 0xffffu) == 0) {
                typedef void(__fastcall* DestroyFn)(hkbBehaviorGraphImpl*);
                hkbBehaviorGraphImpl* target = reinterpret_cast<hkbBehaviorGraphImpl*>(pPtr);
                (reinterpret_cast<DestroyFn>(target->vtable[3]))(target);
            }
        }
    }
};

template <class T, size_t N>
struct QueueWithOverflow {};

class CleanupQueue {
public:
    uint8_t padding[128];
    QueueWithOverflow<BSTSmartPointer<hkbBehaviorGraph, BSTSmartPointerHavokRefCount>, 64> ItemQueue;

    bool CleanNextItem();
};

bool QueueWithOverflow_Pop_hkbBehaviorGraph(void* queue, void* item);

// src: PC_PDB_2019 0x141719aa0
bool CleanupQueue_CleanNextItem_BehaviorGraphQueuePolicy(CleanupQueue* self)
{
    BSTSmartPointer<hkbBehaviorGraph, BSTSmartPointerHavokRefCount> topItem;
    topItem.pPtr = 0;
    const bool popped = QueueWithOverflow_Pop_hkbBehaviorGraph(&self->ItemQueue, &topItem);
    topItem.release();
    return popped;
}
}   // namespace ns_CleanupQueue_CleanNextItem_BehaviorGraphQueuePolicy

// @f4 0x141719b30  bssystem/IDeferredDeleter.h:553
namespace ns_CleanupQueue_CleanupNow_BehaviorGraphQueuePolicy {
extern __declspec(thread) uint32_t etMemContextS;   // thread memory context

class hkReferencedObject
{
public:
    virtual void v0();
    virtual void v1();
    virtual void getClassType();
    virtual void Destroy();

    union
    {
        volatile long state;        // 0x08
        struct
        {
            uint16_t count;
            uint16_t extra;
        };
    };

    void AddRef() throw()
    {
        if (extra)
        {
            long old, desired;
            do
            {
                old = state;
                desired = old ^ (((old + 1) ^ old) & 0xffff);
            } while (_InterlockedCompareExchange(&state, desired, old) != old);
        }
    }

    void Release() throw()
    {
        if (extra)
        {
            long old, desired;
            do
            {
                old = state;
                desired = old ^ (((old - 1) ^ old) & 0xffff);
            } while (_InterlockedCompareExchange(&state, desired, old) != old);
            if ((desired & 0xffff) == 0)
                Destroy();
        }
    }
};

struct ScopedMemoryContext
{
    explicit ScopedMemoryContext(uint32_t context) throw() : saved(etMemContextS) { etMemContextS = context; }
    ~ScopedMemoryContext() throw() { etMemContextS = saved; }

    uint32_t saved;
};

struct Owner
{
    void CleanupQueue_CleanupNow_BehaviorGraphQueuePolicy(hkReferencedObject** handle);
};

void Owner::CleanupQueue_CleanupNow_BehaviorGraphQueuePolicy(hkReferencedObject** aItem)
{
    ScopedMemoryContext scope(0x7a);
    hkReferencedObject* p = *aItem;
    if (p)
    {
        p->AddRef();
        p->Release();
    }
}
}   // namespace ns_CleanupQueue_CleanupNow_BehaviorGraphQueuePolicy

// @f4 0x141719bd0  bscore/BSTArray.inl:1188
namespace ns_BSTArray_LoadedBehavior_BSScrapArrayAllocator_Clear {
struct LoadedBehavior
{
    virtual void vf0();
    virtual void vf1();
    virtual void getClassType();
    virtual void deleteThisReferencedObject();
    uint16_t refCountLo;
    uint16_t refCountHi;
};


extern "C" void BSScrapArrayAllocator_Deallocate(BSScrapArrayAllocator* allocator);

static inline void ReleaseLoadedBehavior(LoadedBehavior* behavior)
{
    if (behavior->refCountHi != 0)
    {
        long* count = (long*)&behavior->refCountLo;
        long oldValue;
        long newValue;
        do
        {
            oldValue = *count;
            newValue = (oldValue & 0xffff0000) | ((oldValue - 1) & 0xffff);
        } while (_InterlockedCompareExchange(count, newValue, oldValue) != oldValue);
        if ((newValue & 0xffff) == 0)
        {
            behavior->deleteThisReferencedObject();
        }
    }
}

struct LoadedBehaviorScrapArray
{
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;
};

// src: PC_PDB_2019 0x141719bd0
void Clear(LoadedBehaviorScrapArray* array, bool abFreeMemory)
{
    LoadedBehavior** entry = static_cast<LoadedBehavior**>(array->allocator.data);
    if (entry)
    {
        if (array->base.size)
        {
            uint64_t remaining = array->base.size;
            do
            {
                LoadedBehavior* behavior = *entry;
                if (behavior)
                    ReleaseLoadedBehavior(behavior);
                ++entry;
            } while (--remaining);
        }
        if (abFreeMemory)
            BSScrapArrayAllocator_Deallocate(&array->allocator);
        array->base.size = 0;
    }
}
}   // namespace ns_BSTArray_LoadedBehavior_BSScrapArrayAllocator_Clear

// @f4 0x141719c80  bscore/BSTObjectArena.h:367
namespace ns_BSTObjectArena_Clear_BSTSmartPointerHavokRefCount {
// src: PC_PDB_2019 0x141719c80

class hkbBehaviorGraph : public hkReferencedObject {};
struct BSTSmartPointerHavokRefCount {
    __forceinline static void Release(hkReferencedObject* p) {
        p->removeReference();
    }
};

template <class T, class RefCount>
class BSTSmartPointer {
public:
    T* ptr;
    __forceinline ~BSTSmartPointer() {
        if (ptr) {
            RefCount::Release(ptr);
        }
    }
};




template <uint32_t Align>
struct BSTObjectArenaScrapAlignAlloc : public BSTObjectArenaScrapAllocBase {
    __forceinline void Deallocate(void* apMemory) const {
        pScrapHeap->Deallocate(apMemory);
    }
};


template <class T, class AllocT, uint32_t PageCount>
class BSTObjectArena : public AllocT {
public:
    static const size_t BufferSizeC = PageCount * sizeof(T);

    struct Page {
        char cBuffer[BufferSizeC];
        Page* pNext;
    };

    Page* pHead;
    Page** ppTail;
    Page* pCurr;
    Page* pAvail;
    char* pCurrAddPos;
    char* pCurrHeadPos;
    uint32_t Size;

    __forceinline void FreeHeadPage(bool abFreeMemory) {
        Page* next = pHead->pNext;
        if (pHead == pCurr) {
            pCurrAddPos = 0;
            pCurrHeadPos = 0;
            ppTail = &pHead;
            pCurr = 0;
        } else {
            pCurrHeadPos = next->cBuffer;
        }
        if (abFreeMemory) {
            this->Deallocate(pHead);
        } else {
            pHead->pNext = pAvail;
            pAvail = pHead;
        }
        pHead = next;
    }

    __forceinline void PopFront(bool abFreeMemory = false) {
        reinterpret_cast<T*>(pCurrHeadPos)->~T();
        pCurrHeadPos += sizeof(T);
        char* endBuf = pHead->cBuffer + BufferSizeC;
        if (pCurrHeadPos >= endBuf) {
            FreeHeadPage(abFreeMemory);
        }
        --Size;
    }

    __forceinline void ClearImpl(bool abFreeMemory) {
        while (Size != 0) {
            PopFront(abFreeMemory);
        }
        while (pHead != 0) {
            FreeHeadPage(abFreeMemory);
        }
        ppTail = &pHead;
        pCurr = 0;
        pCurrAddPos = 0;
        pCurrHeadPos = 0;
        if (abFreeMemory) {
            while (pAvail != 0) {
                Page* next = pAvail->pNext;
                this->Deallocate(pAvail);
                pAvail = next;
            }
        }
    }

    void Clear(bool abFreeMemory = false);

    __forceinline char* ObtainAddPosition() {
        if (!pCurr || pCurrAddPos == pCurr->cBuffer + BufferSizeC) {
            Page* page = pAvail;
            if (page) {
                pAvail = page->pNext;
            } else {
                page = (this->Allocate(sizeof(Page)));
            }
            if (page) {
                page->pNext = 0;
                *ppTail = page;
                ppTail = &page->pNext;
            } else {
                page = 0;
            }
            pCurr = page;
            pCurrAddPos = page;
            if (!pCurrHeadPos) {
                pCurrHeadPos = page;
            }
        }
        char* pos = pCurrAddPos;
        ++Size;
        pCurrAddPos = pos + sizeof(T);
        return pos;
    }

    __forceinline void AddInline(const T& arItem) {
        char* pos = ObtainAddPosition();
        if (pos) {
            ::new (pos) T(arItem);
        }
    }

    ~BSTObjectArena();
};

template <>
void BSTObjectArena<BSTSmartPointer<hkbBehaviorGraph, BSTSmartPointerHavokRefCount>, BSTObjectArenaHeapAlloc, 256>::Clear(bool abFreeMemory) {
    ClearImpl(abFreeMemory);
}
}   // namespace ns_BSTObjectArena_Clear_BSTSmartPointerHavokRefCount

// @f4 0x141719e10  bscore/bstlocklessqueue.h:202
extern "C" __declspec(dllimport) void* __stdcall memset(void*, int, size_t);

void BSTLocklessQueue_PtrMultiProdCons_Clear_BSTSmartPointerHavokRefCount(void* apArg1)
{
    memset(apArg1, 0, 0x400);
    *(int*)((uint8_t*)apArg1 + 0x400) = 0;
    *(int*)((uint8_t*)apArg1 + 0x500) = 0;
    *(int*)((uint8_t*)apArg1 + 0x480) = 0;
    *(int*)((uint8_t*)apArg1 + 0x580) = 0;
}

// @f4 0x141719e50  bscore/BSTObjectArena.h:346
namespace ns_BSTObjectArena_ClearFront_BSTSmartPointerHavokRefCount {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    Object3* m0; // +0x0
    uint8_t pad8[0x20];
    Object2* m28; // +0x28
    int m30; // +0x30
};

struct Object2
{
    void* m0; // +0x0
};

struct Object3
{
    uint8_t pad0[0x800];
    unsigned char m800; // +0x800
};

void* BSTObjectArena_RemoveHeadPage_BSTSmartPointerHavokRefCount(Object*, int);

static inline void HkRemoveReference(void* p)
{
    HkReferencedObject* o = (HkReferencedObject*)p;
    if (((o->m8 >> 16) & 0xffff) != 0)
    {
        long* word = (long*)&o->m8;
        long oldVal, newVal;
        do
        {
            oldVal = *word;
            newVal = (oldVal & 0xffff0000) | ((oldVal - 1) & 0xffff);
        } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
        if ((newVal & 0xffff) == 0)
        {
            o->vf3();
        }
    }
}

void BSTObjectArena_ClearFront_BSTSmartPointerHavokRefCount(Object* apArg1, unsigned char abFreeMemory)
{
    if (apArg1->m28->m0 != 0)
    {
        HkRemoveReference(apArg1->m28->m0);
    }
    Object3* value = apArg1->m0;
    (*(__int64*)&apArg1->m28) += 8;
    if (apArg1->m28 >= (void*)&value->m800)
    {
        BSTObjectArena_RemoveHeadPage_BSTSmartPointerHavokRefCount(apArg1, abFreeMemory);
    }
    --apArg1->m30;
}
}   // namespace ns_BSTObjectArena_ClearFront_BSTSmartPointerHavokRefCount

// @f4 0x141719fb0  bscore/BSTScatterTable.h:1666
namespace ns_BSTScatterTableHeapAllocator_Deallocate_hkbBehaviorGraph_BSTScatterTableDefaultKVStorage {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_hkbBehaviorGraph_BSTScatterTableDefaultKVStorage(void*, void* apBlock)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, apBlock, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_hkbBehaviorGraph_BSTScatterTableDefaultKVStorage

// @f4 0x141719ff0  bscore/BSTScatterTable.h:1666
namespace ns_BSTScatterTableHeapAllocator_Deallocate_UniqueBehaviorServerHelper {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_UniqueBehaviorServerHelper(void*, void* apBlock)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, apBlock, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_UniqueBehaviorServerHelper

// @f4 0x14171a040  bscore/bstsingleton.h:225
namespace ns_BSTSingletonSDMOpStaticBuffer_UniqueBehaviorServerHelper_Destroy {
struct UniqueBehaviorServerHelper;

struct Member18_Object
{
	char data[0x30];
};

struct Member48_Object
{
	char data[0x8];
};

struct UniqueBehaviorServerHelper
{
	char pad00[0x18];
	Member18_Object k18;
	Member48_Object k48;
};

extern unsigned __int64 BSTSingletonSDMBase_pinstanceS_UniqueBehaviorServerHelper;
unsigned __int64 BSTScatterTableBase_dtor_hkbBehaviorGraph_BSTScatterTableHeapAllocator(void*);
unsigned __int64 BSTScatterTableBase_dtor_UniqueBehaviorServerHelper(void*);

void BSTSingletonSDMOpStaticBuffer_UniqueBehaviorServerHelper_Destroy(UniqueBehaviorServerHelper* apPtr)
{
	unsigned __int64 k482 = BSTScatterTableBase_dtor_hkbBehaviorGraph_BSTScatterTableHeapAllocator(&apPtr->k48);
	unsigned __int64 v0 = k482;
	unsigned __int64 k182 = BSTScatterTableBase_dtor_UniqueBehaviorServerHelper(&apPtr->k18);
	unsigned __int64 v1 = k182;
	BSTSingletonSDMBase_pinstanceS_UniqueBehaviorServerHelper = 0;
}
}   // namespace ns_BSTSingletonSDMOpStaticBuffer_UniqueBehaviorServerHelper_Destroy

// @f4 0x14171a090  bscore/BSTArray.inl:1452
namespace ns_BSTArray_LoadedBehavior_BSScrapArrayAllocator_DestructItems {

// An hkArray of hkRefPtr<T> (data pointer at +8).  src: reasoned
struct hkRefPtrArray {
    void* unk00;
    hkReferencedObject** data;
};

// src: reasoned name (drops the references of count pointers from start, as their destructors do)
void DestructReferences(hkRefPtrArray* array, unsigned int aiStartIndex, unsigned int aiCount)
{
    hkReferencedObject** pointers = array->data + aiStartIndex;
    for (unsigned int i = 0; i < aiCount; i++) {
        if (pointers[i])
            pointers[i]->removeReference();
    }
}
}   // namespace ns_BSTArray_LoadedBehavior_BSScrapArrayAllocator_DestructItems

// @f4 0x14171a140  bscore/BSTScatterTable.h:301
namespace ns_BSTScatterTableKernel_GetAt_BSUniqueBehaviorServer_3 {
struct HashTable {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t m_next;
    TableEntry* sentinel;

    TableEntry* BSTScatterTableKernel_GetAt_BSUniqueBehaviorServer_3(TableEntry* table, uint32_t hash, const uint64_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::BSTScatterTableKernel_GetAt_BSUniqueBehaviorServer_3(TableEntry* apTable, uint32_t aHashValue, const uint64_t& aKey) const {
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
}   // namespace ns_BSTScatterTableKernel_GetAt_BSUniqueBehaviorServer_3

// @f4 0x14171a1a0  bscore/BSTScatterTable.h:301
namespace ns_BSTScatterTableKernel_GetAt_BSUniqueBehaviorServer_4 {
struct HashTable {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t m_next;
    TableEntry* sentinel;

    TableEntry* BSTScatterTableKernel_GetAt_BSUniqueBehaviorServer_4(TableEntry* table, uint32_t hash, const uint64_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::BSTScatterTableKernel_GetAt_BSUniqueBehaviorServer_4(TableEntry* apTable, uint32_t aHashValue, const uint64_t& aKey) const {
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
}   // namespace ns_BSTScatterTableKernel_GetAt_BSUniqueBehaviorServer_4

// @f4 0x14171a200  bscore/BSTScatterTable.h:1133
namespace ns_BSTScatterTableBase_GetAtImpl_hkbBehaviorGraph_BSTScatterTableHeapAllocator {
void BSCRC32_GenerateCRC_uint64(uint32_t *hash, const void *key, uint32_t unk);

// One chained entry of the map: the key, the value and the next entry.
struct HashEntry {
    const void *key;    // +0x00
    uint64_t value;     // +0x08
    HashEntry *next;    // +0x10
};

// The map: a bucket array of chained entries plus the end marker it stops at.
struct HashTable {
    uint32_t unk000;      // +0x00
    uint32_t mask;        // +0x04
    uint32_t unk008;      // +0x08
    uint32_t unk00c;      // +0x0c
    HashEntry *end;       // +0x10
    uint64_t unk018;      // +0x18
    HashEntry *buckets;   // +0x20
};

bool BSTScatterTableBase_GetAtImpl_hkbBehaviorGraph_BSTScatterTableHeapAllocator(HashTable *table, const void **aKey, uint64_t *aValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);

    HashEntry *found = 0;
    HashEntry *buckets = table->buckets;
    if (buckets) {
        uint64_t index = (table->mask - 1) & (uint64_t)hash;
        HashEntry *entry = &buckets[index];
        if (entry && entry->next) {
            do {
                if (entry->key == *aKey) {
                    found = entry;
                    break;
                }
                entry = entry->next;
                if (!entry)
                    break;
            } while (entry != table->end);
        }
    }

    bool result = found != 0;
    if (result)
        *aValue = found->value;

    return result;
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_hkbBehaviorGraph_BSTScatterTableHeapAllocator

// @f4 0x14171a2a0  bscore/BSTScatterTable.h:1133
namespace ns_BSTScatterTableBase_GetAtImpl_UniqueBehaviorServerHelper {
extern "C" {
void BSCRC32_GenerateCRC_uint64(uint32_t* outHash, uint64_t key, uint32_t seed);
}

bool BSTScatterTableBase_GetAtImpl_UniqueBehaviorServerHelper(uint8_t* self, const uint64_t* aKey, uint32_t* aValue) {
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    uint8_t* table = *reinterpret_cast<uint8_t**>(self + 0x20);
    uint8_t* found = nullptr;
    if (table != nullptr) {
        uint32_t cap = *reinterpret_cast<const uint32_t*>(self + 4);
        uint8_t* cur = table + static_cast<uint64_t>(hash & (cap - 1)) * 0x18;
        if (cur != nullptr && *reinterpret_cast<void* const*>(cur + 0x10) != nullptr) {
            uint64_t key = *aKey;
            do {
                if (*reinterpret_cast<const uint64_t*>(cur) == key) {
                    found = cur;
                    break;
                }
                cur = *reinterpret_cast<uint8_t* const*>(cur + 0x10);
            } while (cur != nullptr && cur != *reinterpret_cast<uint8_t* const*>(self + 0x10));
        }
    }
    bool ok = (found != nullptr);
    if (ok) {
        *aValue = *reinterpret_cast<const uint32_t*>(found + 8);
    }
    return ok;
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_UniqueBehaviorServerHelper

// @f4 0x14171a340  bssystem/IDeferredDeleter.h:579
namespace ns_CleanupQueue_GetName_BehaviorGraphQueuePolicy {
// Returns the string "DeferredDeleter:hkbBehaviorGraph".  src: STRING "DeferredDeleter:hkbBehaviorGraph"
const char* GetDeferredDeleterHkbBehaviorGraphName()
{
    return "DeferredDeleter:hkbBehaviorGraph";
}
}   // namespace ns_CleanupQueue_GetName_BehaviorGraphQueuePolicy

// @f4 0x14171a350  bscore/BSTScatterTable.h:236
// BSTScatterTableEntry<hkbBehaviorGraph*, hkbBehaviorGraph*>: one slot of the hash table.
struct HkbBehaviorGraphHkbBehaviorGraphEntry {
    void* key;
    void* value;
    HkbBehaviorGraphHkbBehaviorGraphEntry* next;
};

// BSTScatterTableKernel for keys hkbBehaviorGraph* and values hkbBehaviorGraph*: the counts of a hash table.
struct HkbBehaviorGraphHkbBehaviorGraphEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    HkbBehaviorGraphHkbBehaviorGraphEntry* GetNewEntry(HkbBehaviorGraphHkbBehaviorGraphEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
HkbBehaviorGraphHkbBehaviorGraphEntry* HkbBehaviorGraphHkbBehaviorGraphEntryKernel::GetNewEntry(HkbBehaviorGraphHkbBehaviorGraphEntry* entries)
{
    HkbBehaviorGraphHkbBehaviorGraphEntry* entry = nullptr;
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

// @f4 0x14171a3b0  bscore/BSTScatterTable.h:236
namespace ns_BSTScatterTableKernel_GetNewEntry_UniqueBehaviorServerHelper {
// The same machine code as BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,IBSTCreator<IProcedure>*,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTStaticHashMapBase<BSFixedString,IBSTCreator<IProcedure>*,256,BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<BSFixedString,IBSTCreator<IProcedure>*,BSTScatterTableDefaultKVStorage>>,256>>::GetNewEntry(BSTScatterTableEntry<BSFixedString,IBSTCreator<IProcedure>*,BSTScatterTableDefaultKVStorage>*) (0x140011ca0); the declarations below are named after that copy's types.

// BSTScatterTableKernel for keys BSFixedString and values IBSTCreator<IProcedure>*: the counts of a hash table.
struct BSFixedStringIBSTCreatorIProcedureEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BSFixedStringIBSTCreatorIProcedureEntry* BSTScatterTableKernel_GetNewEntry_UniqueBehaviorServerHelper(BSFixedStringIBSTCreatorIProcedureEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BSFixedStringIBSTCreatorIProcedureEntry* BSFixedStringIBSTCreatorIProcedureEntryKernel::BSTScatterTableKernel_GetNewEntry_UniqueBehaviorServerHelper(BSFixedStringIBSTCreatorIProcedureEntry* apTable)
{
    BSFixedStringIBSTCreatorIProcedureEntry* entry = nullptr;
    if (freeCount) {
        uint32_t mask = capacity - 1;
        do {
            freeIndex = (freeIndex - 1) & mask;
            if (!apTable[freeIndex].next) {
                entry = &apTable[freeIndex];
            }
        } while (!entry);
        --freeCount;
    }
    return entry;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_UniqueBehaviorServerHelper

// @f4 0x14171a940  bssystem/IDeferredDeleter.h:586
// CleanupQueue<BehaviorGraphQueuePolicy,DoNothingCleanupPolicy,DoNothingProcessPolicy,DoNothingPostCleanupPolicy>::HasItems
// src: PDB 1.10.155
struct BehaviorGraphCleanupQueue {
    unsigned char ignored[0x680];
    unsigned int uiQueueStart;                // 0x680  src: PDB 1.10.155
    unsigned char ignored684[0x780 - 0x684];
    unsigned int uiQueueEnd;                  // 0x780  src: PDB 1.10.155
    unsigned char ignored784[0xeb8 - 0x784];
    unsigned int overflowSize;                // 0xeb8  src: PDB 1.10.155

    bool HasItems();  // src: PDB 1.10.155
};

bool BehaviorGraphCleanupQueue::HasItems() {
    struct RawIndices { unsigned int end; unsigned int start; };
    RawIndices raw = { uiQueueEnd, uiQueueStart };
    signed int start = (signed int)(raw.start & 0x7F);
    signed int end = (signed int)(raw.end & 0x7F);
    signed int count;
    if (end >= start)
        count = end - start;
    else
        count = end - start + 128;
    const bool hasItems = count > 0;
    if (!hasItems) {
        const bool hasOverflow = overflowSize != 0;
        if (!hasOverflow)
            return hasItems != hasOverflow;
    }
    return true;
}

// @f4 0x14171a980  bssystem/IDeferredDeleter.h:410
// Always false (a trivial override).
bool DoNothingProcessPolicy_BehaviorGraphQueuePolicy_HasItems()
{
    return false;
}

// @f4 0x14171a990  bssystem/IDeferredDeleter.h:326
namespace ns_QueueWithOverflow_HasItems_BSTSmartPointerHavokRefCount {
// src: REASONED reports whether either the ring or deferred storage has pending entries.
bool HasRingEntries128WithPendingAtE38(const int* fields) {
    const int to = fields[448];
    const int from = fields[384];
    const int count = (to & 127) >= (from & 127) ? ((to & 127) - (from & 127)) : ((to & 127) - (from & 127) + 128);
    bool present = count > 0;
    if (!present) {
        present = fields[910] != 0;
    }
    return present;
}
}   // namespace ns_QueueWithOverflow_HasItems_BSTSmartPointerHavokRefCount

// @f4 0x14171a9d0  bscore/BSTScatterTable.h:1634
namespace ns_BSTScatterTableDefaultHashPolicy_hkbBehaviorGraph_Hash {
struct Key;
struct Context;

// A 32-bit handle.  src: reasoned name
struct Handle {
    uint32_t value;
};

void BSCRC32_GenerateCRC_uint64(Handle* handle, Key* key, int flags);

// Returns the handle for the key.
uint32_t BSTScatterTableDefaultHashPolicy_hkbBehaviorGraph_Hash(Context* context, Key** aKey)
{
    Handle handle;
    BSCRC32_GenerateCRC_uint64(&handle, *aKey, 0);
    return handle.value;
}
}   // namespace ns_BSTScatterTableDefaultHashPolicy_hkbBehaviorGraph_Hash

// @f4 0x14171aa90  bscore/bstsingleton.h:184
namespace ns_BSTSingletonSDM_InitSDM_BehaviorGraphQueuePolicy {
extern unsigned char BSTSingletonSDMOpStaticBuffer_cBuffer_BehaviorGraphQueuePolicy[];
extern void* BSTSingletonSDMBase_pinstanceS_BehaviorGraphQueuePolicy;
void* CleanupQueue_ctor_BehaviorGraphQueuePolicy(void*);

void BSTSingletonSDM_InitSDM_BehaviorGraphQueuePolicy()
{
    if (BSTSingletonSDMBase_pinstanceS_BehaviorGraphQueuePolicy == 0)
    {
        BSTSingletonSDMBase_pinstanceS_BehaviorGraphQueuePolicy = CleanupQueue_ctor_BehaviorGraphQueuePolicy(BSTSingletonSDMOpStaticBuffer_cBuffer_BehaviorGraphQueuePolicy);
    }
}
}   // namespace ns_BSTSingletonSDM_InitSDM_BehaviorGraphQueuePolicy

// @f4 0x14171aad0  bscore/bstsingleton.h:101
namespace ns_BSTSingletonSDMBase_InitSDM_BehaviorGraphQueuePolicy {
extern unsigned char BSTSingletonSDMOpStaticBuffer_cBuffer_BehaviorGraphQueuePolicy[];
extern void* BSTSingletonSDMBase_pinstanceS_BehaviorGraphQueuePolicy;
void* CleanupQueue_ctor_BehaviorGraphQueuePolicy(void*);

void BSTSingletonSDMBase_InitSDM_BehaviorGraphQueuePolicy()
{
    if (BSTSingletonSDMBase_pinstanceS_BehaviorGraphQueuePolicy == 0)
    {
        BSTSingletonSDMBase_pinstanceS_BehaviorGraphQueuePolicy = CleanupQueue_ctor_BehaviorGraphQueuePolicy(BSTSingletonSDMOpStaticBuffer_cBuffer_BehaviorGraphQueuePolicy);
    }
}
}   // namespace ns_BSTSingletonSDMBase_InitSDM_BehaviorGraphQueuePolicy

// @f4 0x14171ab00  bscore/bstsingleton.h:101
namespace ns_BSTSingletonSDMBase_InitSDM_UniqueBehaviorServerHelper {
union SingletonState
{
    volatile uint64_t whole;
    struct
    {
        volatile uint32_t low;
        volatile uint32_t high;
    } parts;
};

extern void* BSTSingletonSDMBase_pinstanceS_UniqueBehaviorServerHelper;
extern unsigned char BSTSingletonSDMOpStaticBuffer_UniqueBehaviorServerHelper_QBuffer_cBuffer[];
extern SingletonState cBuffer_4_BSUniqueBehaviorServer;
extern volatile uint32_t cBuffer_8_BSUniqueBehaviorServer;
extern void* cBuffer_28_BSUniqueBehaviorServer;
extern void* cBuffer_40_BSUniqueBehaviorServer;
extern uint32_t cBuffer_36_BSUniqueBehaviorServer;
extern void* cBuffer_56_BSUniqueBehaviorServer;
extern void* cBuffer_76_BSUniqueBehaviorServer;
extern uint32_t cBuffer_84;
extern void* cBuffer_88;
extern void* cBuffer_104;
extern unsigned char BSTScatterTableKernel_deadbeef_UniqueBehaviorServerHelper[];
extern unsigned char BSTScatterTableKernel_deadbeef_hkbBehaviorGraph_BSTScatterTableHeapAllocator[];

void BSTSingletonSDMBase_InitSDM_UniqueBehaviorServerHelper(void)
{
    if (BSTSingletonSDMBase_pinstanceS_UniqueBehaviorServerHelper != 0)
        return;

    void* instance = &BSTSingletonSDMOpStaticBuffer_UniqueBehaviorServerHelper_QBuffer_cBuffer;
    BSTSingletonSDMBase_pinstanceS_UniqueBehaviorServerHelper = instance;
    cBuffer_4_BSUniqueBehaviorServer.parts.low = 0;
    cBuffer_8_BSUniqueBehaviorServer = 0;
    uint64_t dead = cBuffer_4_BSUniqueBehaviorServer.whole;
    (void)dead;
    uint64_t firstTable = (uint64_t)&BSTScatterTableKernel_deadbeef_UniqueBehaviorServerHelper;
    cBuffer_28_BSUniqueBehaviorServer = 0;
    cBuffer_40_BSUniqueBehaviorServer = (void*)firstTable;
    uint64_t secondTable = (uint64_t)&BSTScatterTableKernel_deadbeef_hkbBehaviorGraph_BSTScatterTableHeapAllocator;
    cBuffer_36_BSUniqueBehaviorServer = 0;
    cBuffer_56_BSUniqueBehaviorServer = 0;
    cBuffer_76_BSUniqueBehaviorServer = 0;
    cBuffer_84 = 0;
    cBuffer_88 = (void*)secondTable;
    cBuffer_104 = 0;
    BSTSingletonSDMBase_pinstanceS_UniqueBehaviorServerHelper = instance;
}
}   // namespace ns_BSTSingletonSDMBase_InitSDM_UniqueBehaviorServerHelper

// @f4 0x14171ab80  bscore/BSTArray.inl:1486
namespace ns_BSTArray_LoadedBehavior_BSScrapArrayAllocator_InitialReserve {
// Reserve the first block through the allocator functor.
bool BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t itemSize);

// A BSScrapArray of pointers: the allocator, then the element count.
struct ScrapPointerArray {
    BSScrapArrayAllocator allocator;  // 00
    BSTArrayBase base;                // 18

    bool BSTArray_LoadedBehavior_BSScrapArrayAllocator_InitialReserve(uint32_t capacity);
};

// Reserve room for `capacity` pointers.
bool ScrapPointerArray::BSTArray_LoadedBehavior_BSScrapArrayAllocator_InitialReserve(uint32_t aiReserveSize)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
    return BSTArrayBase_InitialReserve(&base, functor, aiReserveSize, sizeof(void*));
}
}   // namespace ns_BSTArray_LoadedBehavior_BSScrapArrayAllocator_InitialReserve

// @f4 0x14171ac00  bssystem/IDeferredDeleter.h:595
namespace ns_CleanupQueue_ItemCount_BehaviorGraphQueuePolicy {
// A ring buffer of 128 entries.  src: reasoned name
struct Owner {
    char unknown000[0x680];
    uint32_t tail;
    char unknown684[0xfc];
    uint32_t head;
    char unknown784[0x734];
    int base;

    int CleanupQueue_ItemCount_BehaviorGraphQueuePolicy() const;
};

// The base plus the number of entries queued between tail and head.
int Owner::CleanupQueue_ItemCount_BehaviorGraphQueuePolicy() const
{
    int h = head;
    int t = tail;
    return base + ((h & 0x7f) >= (t & 0x7f) ? (h & 0x7f) - (t & 0x7f)
                                            : (h & 0x7f) - (t & 0x7f) + 0x80);
}
}   // namespace ns_CleanupQueue_ItemCount_BehaviorGraphQueuePolicy

// @f4 0x14171ac30  bssystem/IDeferredDeleter.h:414
// src: reasoned; a stub that reports no value.
int DoNothingProcessPolicy_BehaviorGraphQueuePolicy_ItemCount()
{
    return 0;
}

// @f4 0x14171ac40  bssystem/IDeferredDeleter.h:338
namespace ns_QueueWithOverflow_ItemCount_BSTSmartPointerHavokRefCount {
// A 128-entry ring buffer.  src: reasoned name
struct Owner {
    char unknown000[0x600];
    uint32_t tail;
    char unknown_mid[0xfc];
    uint32_t head;
    char unknown_end[0x734];
    int base;

    int QueueWithOverflow_ItemCount_BSTSmartPointerHavokRefCount() const;
};

// The base plus the number of entries queued between head and tail.
int Owner::QueueWithOverflow_ItemCount_BSTSmartPointerHavokRefCount() const
{
    int h = head;
    int t = tail;
    return base + ((h & 0x7f) >= (t & 0x7f) ? (h & 0x7f) - (t & 0x7f)
                                            : (h & 0x7f) - (t & 0x7f) + 0x80);
}
}   // namespace ns_QueueWithOverflow_ItemCount_BSTSmartPointerHavokRefCount

// @f4 0x14171ac70  bscore/bstsingleton.h:197
namespace ns_BSTSingletonSDM_KillSDM_BehaviorGraphQueuePolicy {
class SharedObjectForShutdown {
public:
    virtual void Destroy(bool releaseStorage);
};
extern SharedObjectForShutdown* BSTSingletonSDMBase_pinstanceS_BehaviorGraphQueuePolicy;

// src: REASONED; Runs the virtual destructor and clears the static pointer.
void BSTSingletonSDM_KillSDM_BehaviorGraphQueuePolicy() {
    if (BSTSingletonSDMBase_pinstanceS_BehaviorGraphQueuePolicy) {
        BSTSingletonSDMBase_pinstanceS_BehaviorGraphQueuePolicy->Destroy(false);
        BSTSingletonSDMBase_pinstanceS_BehaviorGraphQueuePolicy = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDM_KillSDM_BehaviorGraphQueuePolicy

// @f4 0x14171aca0  bscore/bstsingleton.h:197
namespace ns_BSTSingletonSDM_KillSDM_UniqueBehaviorServerHelper {
// A managed array block owned by the global registry.  The two release
// routines clear the slot count, the entry data and the backing store.
struct ManagedArray {
    uint32_t field00;
    uint32_t count;
    uint8_t  field08[0x18];
    void*    data;
    uint8_t  field28[8];
};

// The global registry holds two such blocks, reached at +0x18 and +0x48.
struct GlobalRegistry {
    uint8_t      field00[0x18];
    ManagedArray entries;
    ManagedArray misc;
};

extern GlobalRegistry* BSTSingletonSDMBase_pinstanceS_UniqueBehaviorServerHelper;

void BSTScatterTableBase_dtor_hkbBehaviorGraph_BSTScatterTableHeapAllocator(ManagedArray* block);
void BSTScatterTableBase_dtor_UniqueBehaviorServerHelper(ManagedArray* block);

// Drops the two managed blocks of the global registry and clears the pointer.
// src: reasoned name (global teardown / reset)
void BSTSingletonSDM_KillSDM_UniqueBehaviorServerHelper()
{
    GlobalRegistry* registry = BSTSingletonSDMBase_pinstanceS_UniqueBehaviorServerHelper;
    if (registry) {
        BSTScatterTableBase_dtor_hkbBehaviorGraph_BSTScatterTableHeapAllocator(&registry->misc);
        BSTScatterTableBase_dtor_UniqueBehaviorServerHelper(&registry->entries);
        BSTSingletonSDMBase_pinstanceS_UniqueBehaviorServerHelper = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDM_KillSDM_UniqueBehaviorServerHelper

// @f4 0x14171ace0  bscore/bstsingleton.h:128
namespace ns_BSTSingletonSDMBase_KillSDM_BehaviorGraphQueuePolicy {
// CleanupQueue<`anonymous_namespace'::BehaviorGraphQueuePolicy,DoNothingCleanupPolicy,DoNothingProcessPolicy,DoNothingPostCleanupPolicy>: the singleton object (destroyed through its virtual destructor).
class CleanupQueueAnonymous_namespace_BehaviorGraphQueuePolicyDoNothingCleanupPolicyDoNothingProcessPolicyDoNothingPostCleanupPolicy {
public:
    virtual ~CleanupQueueAnonymous_namespace_BehaviorGraphQueuePolicyDoNothingCleanupPolicyDoNothingProcessPolicyDoNothingPostCleanupPolicy();
};

extern CleanupQueueAnonymous_namespace_BehaviorGraphQueuePolicyDoNothingCleanupPolicyDoNothingProcessPolicyDoNothingPostCleanupPolicy* BSTSingletonSDMBase_pinstanceS_BehaviorGraphQueuePolicy_global;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<CleanupQueue<`anonymous_namespace'::BehaviorGraphQueuePolicy,DoNothingCleanupPolicy,DoNothingProcessPolicy,DoNothingPostCleanupPolicy>,BSTSingletonSDMOpStaticBuffer<CleanupQueue<`anonymous_namespace'::BehaviorGraphQueuePolicy,DoNothingCleanupPolicy,DoNothingProcessPolicy,DoNothingPostCleanupPolicy>>>>
struct CleanupQueueAnonymous_namespace_BehaviorGraphQueuePolicyDoNothingCleanupPolicyDoNothingProcessPolicyDoNothingPostCleanupPolicySDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void CleanupQueueAnonymous_namespace_BehaviorGraphQueuePolicyDoNothingCleanupPolicyDoNothingProcessPolicyDoNothingPostCleanupPolicySDMBase::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_BehaviorGraphQueuePolicy_global) {
        BSTSingletonSDMBase_pinstanceS_BehaviorGraphQueuePolicy_global->~CleanupQueueAnonymous_namespace_BehaviorGraphQueuePolicyDoNothingCleanupPolicyDoNothingProcessPolicyDoNothingPostCleanupPolicy();
        BSTSingletonSDMBase_pinstanceS_BehaviorGraphQueuePolicy_global = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDMBase_KillSDM_BehaviorGraphQueuePolicy

// @f4 0x14171ad10  bscore/bstsingleton.h:128
namespace ns_BSTSingletonSDMBase_KillSDM_UniqueBehaviorServerHelper {
struct Manager {
    char unk00[0x18];
    char first[0x30];   // 18
    char second[8];     // 48
};

extern Manager* BSTSingletonSDMBase_pinstanceS_UniqueBehaviorServerHelper;

void BSTScatterTableBase_dtor_hkbBehaviorGraph_BSTScatterTableHeapAllocator(void* part);
void BSTScatterTableBase_dtor_UniqueBehaviorServerHelper(void* part);

// src: reasoned; tears down the global manager two parts and clears the global. Name unknown.
void BSTSingletonSDMBase_KillSDM_UniqueBehaviorServerHelper()
{
    Manager* manager = BSTSingletonSDMBase_pinstanceS_UniqueBehaviorServerHelper;
    if (manager) {
        BSTScatterTableBase_dtor_hkbBehaviorGraph_BSTScatterTableHeapAllocator(manager->second);
        BSTScatterTableBase_dtor_UniqueBehaviorServerHelper(manager->first);
        BSTSingletonSDMBase_pinstanceS_UniqueBehaviorServerHelper = 0;
    }
}
}   // namespace ns_BSTSingletonSDMBase_KillSDM_UniqueBehaviorServerHelper

// @f4 0x14171ad50  bscore/bstlocklessqueue.h:289
namespace ns_BSTLocklessQueue_PtrMultiProdCons_Next_BSTSmartPointerHavokRefCount {
// Lock-free bounded ring queue: claim a slot at the head index with a CAS,
// detach the entry, then advance the reclaim index while released slots are empty.
// src: reasoned name
struct RingQueue {
    void* slots[128];
    volatile long head;
    char pad1[124];
    volatile long reclaim;
    char pad2[124];
    volatile long tail;
};

void* RingQueuePop(RingQueue* q)
{
    long head = q->head;
    long tail = q->tail;
    for (;;) {
        if (head == tail)
            return nullptr;
        if (_InterlockedCompareExchange(&q->head, head + 1, head) == head)
            break;
        head = q->head;
        tail = q->tail;
    }

    void** slot = q->slots + ((unsigned long)head & 0x7f);
    void* item = *slot;
    *slot = nullptr;

    long n = q->reclaim;
    for (;;) {
        if (q->slots[q->reclaim & 0x7f] != nullptr)
            break;
        if (q->reclaim == q->head)
            break;
        if (_InterlockedCompareExchange(&q->reclaim, n + 1, n) != n)
            break;
        n = q->reclaim;
    }
    return item;
}
}   // namespace ns_BSTLocklessQueue_PtrMultiProdCons_Next_BSTSmartPointerHavokRefCount

// @f4 0x14171ae00  bscore/BSTScatterTable.h:148
namespace ns_BSTScatterTableKernel_NoOpFunctor_hkbBehaviorGraph_BSTScatterTableHeapAllocator {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_hkbBehaviorGraph_BSTScatterTableHeapAllocator()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_hkbBehaviorGraph_BSTScatterTableHeapAllocator

// @f4 0x14171ae10  bscore/BSTScatterTable.h:148
namespace ns_BSTScatterTableKernel_NoOpFunctor_UniqueBehaviorServerHelper {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_UniqueBehaviorServerHelper()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_UniqueBehaviorServerHelper

// @f4 0x14171ae20  bscore/BSTObjectArena.h:66
namespace ns_BSTObjectArena_PageEnd_hkbBehaviorGraph {
struct Obj { char m_pad[1]; };
Obj* BSTObjectArena_PageEnd_hkbBehaviorGraph(Obj* apPage) { return (Obj*)(apPage + 0x800); }
}   // namespace ns_BSTObjectArena_PageEnd_hkbBehaviorGraph

// @f4 0x14171ae30  bssystem/IDeferredDeleter.h:426
namespace ns_DoNothingPostCleanupPolicy_BehaviorGraphQueuePolicy_Pop {
// Always false (a trivial override).
bool DoNothingPostCleanupPolicy_BehaviorGraphQueuePolicy_Pop()
{
    return false;
}
}   // namespace ns_DoNothingPostCleanupPolicy_BehaviorGraphQueuePolicy_Pop

// @f4 0x14171ae40  bssystem/IDeferredDeleter.h:294
namespace ns_QueueWithOverflow_Pop_hkbBehaviorGraph {
class hkbBehaviorGraph : public hkReferencedObject {
};

struct BSTSmartPointerHavokRefCount {
    static void Acquire(hkbBehaviorGraph *p) throw() { p->addReference(); }
    static void Release(hkbBehaviorGraph *p) throw() {
        if (p) p->removeReference();
    }
};

template <class T, class RefCount>
class BSTSmartPointer {
public:
    ~BSTSmartPointer() throw() { RefCount::Release(_ptr); }
    const BSTSmartPointer &operator=(const BSTSmartPointer &aRhs) throw();
    BSTSmartPointer &operator=(T *apRhs) throw() {
        if (_ptr != apRhs) {
            T *old = _ptr;
            if (apRhs) RefCount::Acquire(apRhs);
            _ptr = apRhs;
            RefCount::Release(old);
        }
        return *this;
    }
    T *_ptr;
};

typedef BSTSmartPointer<hkbBehaviorGraph, BSTSmartPointerHavokRefCount> GraphPtr;


template <class T, class Alloc, unsigned N>
class BSTObjectArena : public Alloc {
public:
    struct Page {
        T items[N];
        Page *next;
    };
    Page *head;
    Page **nextLink;
    Page *tail;
    Page *freePages;
    T *pEnd;
    T *pBegin;
    unsigned size;
    char pad[0x78 - 0x34];

    __forceinline void PopFront() throw() {
        pBegin->~T();
        ++pBegin;
        if (pBegin >= head->items + N) {
            Page *n = head->next;
            if (head == tail) {
                pEnd = 0;
                pBegin = 0;
                nextLink = &head;
                tail = 0;
            } else {
                pBegin = reinterpret_cast<T *>(n);
            }
            this->Deallocate(head);
            head = n;
        }
        --size;
    }
};

namespace BSTLocklessQueue {
template <class T, unsigned N, unsigned M>
class PtrMultiProdCons {
public:
    T *Next() throw();
    void Add(T *apElement) throw();
    char storage[0x600];
};

template <class T, unsigned N, unsigned M>
class ObjMultiProdCons {
public:
    char items[N * sizeof(T)];
    PtrMultiProdCons<T, N * 2, M> Queue;
    PtrMultiProdCons<T, N * 2, M> FreeQueue;

    __forceinline bool Pop(T &arItem) throw() {
        T *p = Queue.Next();
        if (p) {
            arItem = *p;
            *p = 0;
            FreeQueue.Add(p);
            return true;
        }
        return false;
    }
};
}

template <class T, unsigned N>
class QueueWithOverflow {
public:
    BSTLocklessQueue::ObjMultiProdCons<T, N, 0> ItemQueue;
    BSSpinLock OverflowLock;
    BSTObjectArena<T, BSTObjectArenaHeapAlloc, 256> OverflowA;

    bool Pop(T &arItem) throw();
};

// src: PC_PDB_2019 0x14171ae40
template <>
bool QueueWithOverflow<GraphPtr, 64>::Pop(GraphPtr &arItem) throw() {
    bool popped = false;
    if (ItemQueue.Pop(arItem)) {
        popped = true;
    } else {
        BSAutoLock<BSSpinLock> guard(OverflowLock);
        if (OverflowA.size) {
            arItem = *OverflowA.pBegin;
            OverflowA.PopFront();
            popped = true;
        }
    }
    return popped;
}
}   // namespace ns_QueueWithOverflow_Pop_hkbBehaviorGraph

// @f4 0x14171aff0  bssystem/IDeferredDeleter.h:610
extern __declspec(thread) volatile int etMemContextS;

// src: reasoned; touches the thread-local value (reads it and writes it back), a second copy. Name unknown.
void CleanupQueue_PostCleanup_BehaviorGraphQueuePolicy()
{
    etMemContextS = etMemContextS;
}

// @f4 0x14171b010  bssystem/IDeferredDeleter.h:622
namespace ns_CleanupQueue_ProcessNextItem_BehaviorGraphQueuePolicy {
// Always false (a trivial override).
bool CleanupQueue_ProcessNextItem_BehaviorGraphQueuePolicy()
{
    return false;
}
}   // namespace ns_CleanupQueue_ProcessNextItem_BehaviorGraphQueuePolicy

// @f4 0x14171b020  bssystem/IDeferredDeleter.h:398
namespace ns_DoNothingProcessPolicy_BehaviorGraphQueuePolicy_ProcessNow {
void BSTSmartPointer_operator_assign_hkbBehaviorGraph(void*);

int DoNothingProcessPolicy_BehaviorGraphQueuePolicy_ProcessNow(void*, void*, void* arProcessedItem)
{
    BSTSmartPointer_operator_assign_hkbBehaviorGraph(arProcessedItem);
    return Success;
}
}   // namespace ns_DoNothingProcessPolicy_BehaviorGraphQueuePolicy_ProcessNow

// @f4 0x14171b050  bssystem/IDeferredDeleter.h:567
namespace ns_CleanupQueue_PumpQueue_BehaviorGraphQueuePolicy {
extern __declspec(thread) int etMemContextS;
unsigned char CleanupQueue_CleanNextItem_BehaviorGraphQueuePolicy(void*);
bool CleanupQueue_PumpQueue_BehaviorGraphQueuePolicy(void* object)
{
    int saved = etMemContextS;
    etMemContextS = 0x7a;
    unsigned char value = CleanupQueue_CleanNextItem_BehaviorGraphQueuePolicy(object);
    etMemContextS = saved;
    return value != 0;
}
}   // namespace ns_CleanupQueue_PumpQueue_BehaviorGraphQueuePolicy

// @f4 0x14171b0c0  bssystem/IDeferredDeleter.h:275
namespace ns_QueueWithOverflow_Push_hkbBehaviorGraph {
extern "C" void* BSTLocklessQueue_PtrMultiProdCons_Next_BSTSmartPointerHavokRefCount(void* self);
extern "C" void* BSTSmartPointer_operator_assign_hkbBehaviorGraph(void* self, const void* other);
extern "C" void BSTLocklessQueue_PtrMultiProdCons_Add_BSTSmartPointerHavokRefCount(void* self, void* item);
extern "C" void BSTObjectArena_Add_BSTSmartPointerHavokRefCount(void* self, void* item);
extern "C" void BSSpinLock_Lock(void* self, int a);

struct Cls {
    uint8_t unk00[0x200];
    uint8_t unk200[0x600];
    uint8_t unk800[0x600];
    uint8_t unk_e00[8];
    uint8_t unk_e08[8];
};

struct RefCounted {
    uint32_t unk00;
    volatile long refCount;
};

extern "C" void QueueWithOverflow_Push_hkbBehaviorGraph(Cls* self, void* aItem)
{
    void* item = BSTLocklessQueue_PtrMultiProdCons_Next_BSTSmartPointerHavokRefCount(self->unk800);
    if (item != nullptr) {
        BSTSmartPointer_operator_assign_hkbBehaviorGraph(item, aItem);
        BSTLocklessQueue_PtrMultiProdCons_Add_BSTSmartPointerHavokRefCount(self->unk200, item);
        return;
    }
    RefCounted* rc = reinterpret_cast<RefCounted*>(self->unk_e00);
    BSSpinLock_Lock(rc, 0);
    BSTObjectArena_Add_BSTSmartPointerHavokRefCount(self->unk_e08, aItem);
    if (rc != nullptr) {
        long old = rc->refCount;
        long val = old - 1;
        if (val == 0) {
            rc->unk00 = 0;
            _mm_mfence();
            _InterlockedCompareExchange(&rc->refCount, 0, old);
        } else {
            _InterlockedDecrement(&rc->refCount);
        }
    }
}
}   // namespace ns_QueueWithOverflow_Push_hkbBehaviorGraph

// @f4 0x14171b2e0  bssystem/IDeferredDeleter.h:603
// Returns the fixed value 0x40; what the value means is not known yet.
int CleanupQueue_QueueSize_BehaviorGraphQueuePolicy()
{
    return 0x40;
}

// @f4 0x14171b2f0  bssystem/IDeferredDeleter.h:418
int DoNothingProcessPolicy_BehaviorGraphQueuePolicy_QueueSize()
{
    return 0;
}

// @f4 0x14171b300  bscore/BSTScatterTable.h:916
namespace ns_BSTScatterTableBase_Rehash_hkbBehaviorGraph_BSTScatterTableHeapAllocator {
struct ScatterEntry
{
	void* key;
	void* value;
	ScatterEntry* next;
};

struct ScatterTable
{
	uint32_t unk00;
	uint32_t capacity;
	uint32_t freeCount;
	uint32_t freeOffset;
	ScatterEntry* sentinel;
	void* unk18;
	ScatterEntry* entries;
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, void* key, uint32_t seed);
void BSTScatterTableKernel_SetAt_hkbBehaviorGraph_BSTScatterTableHeapAllocator(ScatterTable* table, ScatterEntry* entries, uint32_t hash, ScatterEntry* entry);

// Doubles the table (8 entries when empty) and re-inserts every used entry.
void BSTScatterTableBase_Rehash_hkbBehaviorGraph_BSTScatterTableHeapAllocator(ScatterTable* table)
{
	uint32_t oldCapacity = table->capacity;
	ScatterEntry* oldEntries = table->entries;
	uint32_t newCapacity = oldCapacity ? oldCapacity * 2 : 8;
	if (MemoryManager_Instance_uiinitFence != 2)
		MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	ScatterEntry* entries = static_cast<ScatterEntry*>(
		MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, newCapacity * sizeof(ScatterEntry), 0, false));
	table->capacity = newCapacity;
	table->freeCount = newCapacity;
	table->entries = entries;
	table->freeOffset = newCapacity;
	if (entries)
	{
		ScatterEntry* slot = entries;
		for (uint32_t n = newCapacity; n != 0; --n)
		{
			slot->next = NULL;
			++slot;
		}
	}
	if (!oldEntries)
		return;
	ScatterEntry* entry = oldEntries;
	uint32_t remaining = oldCapacity;
	while (remaining)
	{
		--remaining;
		if (entry->next)
		{
			uint32_t hash;
			BSCRC32_GenerateCRC_uint64(&hash, entry->key, 0);
			BSTScatterTableKernel_SetAt_hkbBehaviorGraph_BSTScatterTableHeapAllocator(table, table->entries, hash, entry);
		}
		++entry;
	}
	if (MemoryManager_Instance_uiinitFence != 2)
		MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, oldEntries, false);
}
}   // namespace ns_BSTScatterTableBase_Rehash_hkbBehaviorGraph_BSTScatterTableHeapAllocator

// @f4 0x14171b410  bscore/BSTScatterTable.h:916
namespace ns_BSTScatterTableBase_Rehash_UniqueBehaviorServerHelper {
struct ScatterEntry
{
	void* key;
	void* value;
	ScatterEntry* next;
};

struct ScatterTable
{
	uint32_t unk00;
	uint32_t capacity;
	uint32_t freeCount;
	uint32_t freeOffset;
	ScatterEntry* sentinel;
	void* unk18;
	ScatterEntry* entries;
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, void* key, uint32_t seed);
void BSTScatterTableKernel_SetAt_BSUniqueBehaviorServer_2(ScatterTable* table, ScatterEntry* entries, uint32_t hash, ScatterEntry* entry);

// Doubles the table (8 entries when empty) and re-inserts every used entry.
void BSTScatterTableBase_Rehash_UniqueBehaviorServerHelper(ScatterTable* table)
{
	uint32_t oldCapacity = table->capacity;
	ScatterEntry* oldEntries = table->entries;
	uint32_t newCapacity = oldCapacity ? oldCapacity * 2 : 8;
	if (MemoryManager_Instance_uiinitFence != 2)
		MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	ScatterEntry* entries = static_cast<ScatterEntry*>(
		MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, newCapacity * sizeof(ScatterEntry), 0, false));
	table->capacity = newCapacity;
	table->freeCount = newCapacity;
	table->entries = entries;
	table->freeOffset = newCapacity;
	if (entries)
	{
		ScatterEntry* slot = entries;
		for (uint32_t n = newCapacity; n != 0; --n)
		{
			slot->next = NULL;
			++slot;
		}
	}
	if (!oldEntries)
		return;
	ScatterEntry* entry = oldEntries;
	uint32_t remaining = oldCapacity;
	while (remaining)
	{
		--remaining;
		if (entry->next)
		{
			uint32_t hash;
			BSCRC32_GenerateCRC_uint64(&hash, entry->key, 0);
			BSTScatterTableKernel_SetAt_BSUniqueBehaviorServer_2(table, table->entries, hash, entry);
		}
		++entry;
	}
	if (MemoryManager_Instance_uiinitFence != 2)
		MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, oldEntries, false);
}
}   // namespace ns_BSTScatterTableBase_Rehash_UniqueBehaviorServerHelper

// @f4 0x14171b520  bscore/bsthashmap.h:238
namespace ns_BSTHashMapBase_Remove_hkbBehaviorGraph_BSTDefaultScatterTable {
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
void BSTScatterTableKernel_ConditionalRemoveAt_hkbBehaviorGraph_AlwaysMatchFunctor(UnkTable* table, void* entries, uint32_t hash, uint64_t* key, bool* result);

void BSTHashMapBase_Remove_hkbBehaviorGraph_BSTDefaultScatterTable(UnkOwner* owner, uint64_t* aKey)
{
    UnkTable* table = &owner->table;
    uint32_t hash;
    bool result;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    BSTScatterTableKernel_ConditionalRemoveAt_hkbBehaviorGraph_AlwaysMatchFunctor(table, table->unk20, hash, aKey, &result);
}
}   // namespace ns_BSTHashMapBase_Remove_hkbBehaviorGraph_BSTDefaultScatterTable

// @f4 0x14171b570  bscore/bsthashmap.h:238
namespace ns_BSTHashMapBase_Remove_UniqueBehaviorServerHelper {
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
void BSTScatterTableKernel_ConditionalRemoveAt_UniqueBehaviorServerHelper(UnkTable* table, void* entries, uint32_t hash, uint64_t* key, bool* result);

void BSTHashMapBase_Remove_UniqueBehaviorServerHelper(UnkOwner* owner, uint64_t* aKey)
{
    UnkTable* table = &owner->table;
    uint32_t hash;
    bool result;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    BSTScatterTableKernel_ConditionalRemoveAt_UniqueBehaviorServerHelper(table, table->unk20, hash, aKey, &result);
}
}   // namespace ns_BSTHashMapBase_Remove_UniqueBehaviorServerHelper

// @f4 0x14171b5c0  bscore/BSTScatterTable.h:691
namespace ns_BSTScatterTableKernel_Remove_hkbBehaviorGraph_BSTScatterTableDefaultKVStorage {
uintptr_t BSTScatterTableKernel_ConditionalRemoveAt_hkbBehaviorGraph_AlwaysMatchFunctor(void* self, void* a, void* b, void* c, void* scratch);

uintptr_t BSTScatterTableKernel_Remove_hkbBehaviorGraph_BSTScatterTableDefaultKVStorage(void* self, void* apTable, void* auiHashValue, void* aKey)
{
    uintptr_t functor[1];
    return BSTScatterTableKernel_ConditionalRemoveAt_hkbBehaviorGraph_AlwaysMatchFunctor(self, apTable, auiHashValue, aKey, functor);
}
}   // namespace ns_BSTScatterTableKernel_Remove_hkbBehaviorGraph_BSTScatterTableDefaultKVStorage

// @f4 0x14171b5e0  bscore/BSTScatterTable.h:691
namespace ns_BSTScatterTableKernel_Remove_UniqueBehaviorServerHelper {
uintptr_t BSTScatterTableKernel_ConditionalRemoveAt_UniqueBehaviorServerHelper(void* self, void* a, void* b, void* c, void* scratch);

uintptr_t BSTScatterTableKernel_Remove_UniqueBehaviorServerHelper(void* self, void* apTable, void* auiHashValue, void* aKey)
{
    uintptr_t functor[1];
    return BSTScatterTableKernel_ConditionalRemoveAt_UniqueBehaviorServerHelper(self, apTable, auiHashValue, aKey, functor);
}
}   // namespace ns_BSTScatterTableKernel_Remove_UniqueBehaviorServerHelper

// @f4 0x14171b600  bscore/BSTObjectArena.h:105
namespace ns_BSTObjectArena_RemoveHeadPage_BSTSmartPointerHavokRefCount {
struct QueuePage2048 {
    void* entries[256];
    QueuePage2048* next;
};

struct PagedPointerQueue2048 {
    QueuePage2048* first;
    QueuePage2048** tailLink;
    QueuePage2048* last;
    QueuePage2048* recycled;
    void** writeCursor;
    QueuePage2048* readPage;
};

void BSTObjectArenaHeapAlloc_Deallocate(PagedPointerQueue2048* queue, QueuePage2048* page);

// src: reasoned name from unlinking the first page and freeing or recycling it.
void DiscardFrontQueuePage2048(PagedPointerQueue2048* queue, bool abFreeMemory)
{
    QueuePage2048* page = queue->first;
    QueuePage2048* next = page->next;
    if (page == queue->last) {
        queue->tailLink = &queue->first;
        queue->writeCursor = nullptr;
        queue->readPage = nullptr;
        queue->last = nullptr;
    } else {
        queue->readPage = next;
    }

    if (abFreeMemory) {
        BSTObjectArenaHeapAlloc_Deallocate(queue, page);
        queue->first = next;
    } else {
        page->next = queue->recycled;
        QueuePage2048* recycledPage = queue->first;
        queue->first = next;
        queue->recycled = recycledPage;
    }
}
}   // namespace ns_BSTObjectArena_RemoveHeadPage_BSTSmartPointerHavokRefCount

// @f4 0x14171b680  bscore/BSTScatterTable.h:1159
void BSCRC32_GenerateCRC_uint64(uint32_t* a_hash, void* a_key, uint32_t a_seed);
bool BSTScatterTableKernel_ConditionalRemoveAt_hkbBehaviorGraph_AlwaysMatchFunctor(HashMap* a_map, void* a_entries, uint32_t a_hash, void** a_key, bool* a_result);

bool BSTScatterTableBase_RemoveImpl_hkbBehaviorGraph_BSTScatterTableDefaultKVStorage(HashMap* a_map, void** a_key)
{
	uint32_t hash;
	bool result;
	BSCRC32_GenerateCRC_uint64(&hash, *a_key, 0);
	return BSTScatterTableKernel_ConditionalRemoveAt_hkbBehaviorGraph_AlwaysMatchFunctor(a_map, a_map->entries, hash, a_key, &result);
}

// @f4 0x14171b6d0  bscore/BSTScatterTable.h:1159
namespace ns_BSTScatterTableBase_RemoveImpl_UniqueBehaviorServerHelper {
struct KeyEntry;

// The key comparison handed to the removal helper; it holds no state.
struct KeyCompare
{
};

// A hash table keyed by pointers.
struct PointerTable
{
    uint32_t unk00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeOffset;
    KeyEntry* sentinel;
    uint64_t unk18;
    KeyEntry* entries;

    bool BSTScatterTableBase_RemoveImpl_UniqueBehaviorServerHelper(void* const& key);
};

void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t data, uint32_t seed);
bool BSTScatterTableKernel_ConditionalRemoveAt_UniqueBehaviorServerHelper(PointerTable* table, KeyEntry* entries, uint32_t hash, void* const& key, KeyCompare* compare);

// Removes the entry for key; returns whether one was found.
bool PointerTable::BSTScatterTableBase_RemoveImpl_UniqueBehaviorServerHelper(void* const& aKey)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, reinterpret_cast<uint64_t>(aKey), 0);
    KeyCompare compare;
    return BSTScatterTableKernel_ConditionalRemoveAt_UniqueBehaviorServerHelper(this, entries, hash, aKey, &compare);
}
}   // namespace ns_BSTScatterTableBase_RemoveImpl_UniqueBehaviorServerHelper

// @f4 0x14171b720  bscore/BSTObjectArena.h:72
namespace ns_BSTObjectArena_Reserve_BSTSmartPointerHavokRefCount {
extern "C" void* BSTObjectArenaHeapAlloc_Allocate(void*, uint32_t sz);
struct Block {
    char data[0x800];
    Block* next;
};
struct Queue {
    Block* head;
    Block** tailLink;
    Block* tail;
    Block* freeList;
    char* cur;
    char* first;
    uint32_t count;
};
void* BSTObjectArena_Reserve_BSTSmartPointerHavokRefCount(Queue* q) {
    Block* t = q->tail;
    if (!t || q->cur == (char*)t + 0x800) {
        Block* blk = q->freeList;
        if (blk) {
            q->freeList = blk->next;
        } else {
            blk = (Block*)BSTObjectArenaHeapAlloc_Allocate(q, 0x808);
        }
        if (blk) {
            blk->next = 0;
            *q->tailLink = blk;
            q->tailLink = &blk->next;
        }
        q->tail = blk;
        q->cur = (char*)blk;
        if (!q->first) {
            q->first = (char*)blk;
        }
    }
    void* slot = q->cur;
    q->count++;
    q->cur += 0x8;
    return slot;
}
}   // namespace ns_BSTObjectArena_Reserve_BSTSmartPointerHavokRefCount

// @f4 0x14171bcc0  bscore/BSTScatterTable.h:370
namespace ns_BSTScatterTableKernel_SetAt_hkbBehaviorGraph_BSTScatterTableHeapAllocator {
struct ScatterTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    ScatterEntry* chainEnd;
};

extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_hkbBehaviorGraph_BSTScatterTableHeapAllocator(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_uint64(uint32_t* result, uint64_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool BSTScatterTableKernel_SetAt_hkbBehaviorGraph_BSTScatterTableHeapAllocator(ScatterTable* table, ScatterEntry* entries, uint32_t auiHashValue, const ScatterEntry* apEntry)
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
            ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_hkbBehaviorGraph_BSTScatterTableHeapAllocator(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC_uint64(&residentHash, bucket->key, 0);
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
}   // namespace ns_BSTScatterTableKernel_SetAt_hkbBehaviorGraph_BSTScatterTableHeapAllocator

// @f4 0x14171be10  bscore/BSTScatterTable.h:370
namespace ns_BSTScatterTableKernel_SetAt_BSUniqueBehaviorServer_2 {
struct ScatterTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    ScatterEntry* chainEnd;
};

extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_UniqueBehaviorServerHelper(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_uint64(uint32_t* result, uint64_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool BSTScatterTableKernel_SetAt_BSUniqueBehaviorServer_2(ScatterTable* table, ScatterEntry* entries, uint32_t auiHashValue, const ScatterEntry* apEntry)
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
            ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_UniqueBehaviorServerHelper(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC_uint64(&residentHash, bucket->key, 0);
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
}   // namespace ns_BSTScatterTableKernel_SetAt_BSUniqueBehaviorServer_2

// @f4 0x14171bf60  bscore/BSTScatterTable.h:1077
namespace ns_BSTScatterTableBase_SetAtImpl_hkbBehaviorGraph_BSTScatterTableHeapAllocator {
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_hkbBehaviorGraph_NoOpPreviousValueFunctor(HashMap* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash_hkbBehaviorGraph_BSTScatterTableHeapAllocator(HashMap* map);

void BSTScatterTableBase_SetAtImpl_hkbBehaviorGraph_BSTScatterTableHeapAllocator(HashMap* map, void** aKey, void** aValue)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_hkbBehaviorGraph_NoOpPreviousValueFunctor(map, map->entries, keyHash, aKey, aValue, &result))
        BSTScatterTableBase_Rehash_hkbBehaviorGraph_BSTScatterTableHeapAllocator(map);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_hkbBehaviorGraph_BSTScatterTableHeapAllocator

// @f4 0x14171bff0  bscore/BSTScatterTable.h:1077
namespace ns_BSTScatterTableBase_SetAtImpl_BSUniqueBehaviorServer_2 {
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_BSUniqueBehaviorServer(HashMap* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash_UniqueBehaviorServerHelper(HashMap* map);

void BSTScatterTableBase_SetAtImpl_BSUniqueBehaviorServer_2(HashMap* map, void** aKey, void** aValue)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_BSUniqueBehaviorServer(map, map->entries, keyHash, aKey, aValue, &result))
        BSTScatterTableBase_Rehash_UniqueBehaviorServerHelper(map);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSUniqueBehaviorServer_2

// @f4 0x142ae1270  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSUniqueBehaviorServer {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSUniqueBehaviorServer();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSUniqueBehaviorServer()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSUniqueBehaviorServer);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSUniqueBehaviorServer

// @f4 0x142ae1280  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_BSUniqueBehaviorServer[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_BSUniqueBehaviorServer()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_BSUniqueBehaviorServer, 0);
}

// @f4 0x142bfc9b0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSUniqueBehaviorServer {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSUniqueBehaviorServer()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSUniqueBehaviorServer
