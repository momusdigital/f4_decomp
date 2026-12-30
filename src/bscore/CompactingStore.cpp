// Functions of bscore/CompactingStore in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <windows.h>
#include <intrin.h>
#include "BSSpinLock.h"
#include <Windows.h>
#include <new>
#include "MemoryManager.h"
#include <emmintrin.h>
#include "BSNonReentrantSpinLock.h"
#include <stddef.h>
#include <string.h>
#include <stdint.h>
#include <xmmintrin.h>
#include "shared/BlockPool.h"
#include "shared/Container.h"
#include "shared/Cursor.h"
#include "shared/IMemoryStoreBase.h"
#include "shared/NodeQueue.h"
#include "shared/PointerBlockPool.h"
#include "shared/PoolBlock.h"
#include "shared/QueueNode.h"
#include "shared/TwoPointers.h"
#include "shared/RefCounted.h"
#include "shared/BSTObjectArenaScrapAllocBase.h"
#include "types/HeapStats.h"

// @f4 0x141b16bb0  bscore/CompactingStore.cpp:254
namespace ns_CompactingStore_HandleType_Access {
namespace CompactingStore
{
    struct StoreBlock
    {
        char unk00[8];
        long refCount;
    };

    class HandleType;

    class Accessor
    {
    public:
        StoreBlock* pStoreBlock;
        void* pAddress;
    private:
        friend class HandleType;
        static void* BeginStoreBlockAccess(volatile StoreBlock* apBlock);
    };

    class HandleType
    {
    public:
        StoreBlock* pStoreBlock;
        void Access(Accessor& arAccess) const;
    };

    void HandleType::Access(Accessor& arAccess) const
    {
        if (arAccess.pStoreBlock != pStoreBlock)
        {
            if (arAccess.pStoreBlock)
                _InterlockedDecrement(&arAccess.pStoreBlock->refCount);
            StoreBlock* blk = pStoreBlock;
            arAccess.pStoreBlock = blk;
            arAccess.pAddress = blk ? Accessor::BeginStoreBlockAccess(blk) : 0;
        }
    }
}
}   // namespace ns_CompactingStore_HandleType_Access

// @f4 0x141b16c20  bscore/CompactingStore.cpp:168
TwoPointers* CompactingStore_Accessor_ctor(TwoPointers* ptr)
{
    ptr->first = nullptr;
    ptr->second = nullptr;
    return ptr;
}

// @f4 0x141b16c40  bscore/CompactingStore.cpp:176
extern "C" {
    void* CompactingStore_Accessor_BeginStoreBlockAccess(void* param);
}

struct TargetObject {
    void* member_0;
    void* member_8;
};

TargetObject* CompactingStore_Accessor_ctor_StoreBlock(TargetObject* self, void* value) {
    self->member_0 = value;
    self->member_8 = CompactingStore_Accessor_BeginStoreBlockAccess(value);
    return self;
}

// @f4 0x141b16ca0  bscore/CompactingStore.cpp:193
namespace ns_CompactingStore_Accessor_ctor_HandleType {
void* CompactingStore_Accessor_BeginStoreBlockAccess(void* object);

struct Accessor {
    void* pStoreBlock;  // 00
    void* extra;   // 08
};

// src: reasoned; copies the object and derives its companion with CompactingStore_Accessor_BeginStoreBlockAccess (null without one). Name unknown.
Accessor* CompactingStore_Accessor_ctor_HandleType(Accessor* pair, void* const* aRhs)
{
    void* p = *aRhs;
    pair->pStoreBlock = p;
    if (p) {
        pair->extra = CompactingStore_Accessor_BeginStoreBlockAccess(p);
        return pair;
    }
    pair->extra = 0;
    return pair;
}
}   // namespace ns_CompactingStore_Accessor_ctor_HandleType

// @f4 0x141b16ce0  bscore/CompactingStore.cpp:198
// src: reasoned; a held object with a reference count at +8
struct Counted {
    void* vtable;            // 00
    volatile long refCount;  // 08
};

struct Holder {
    Counted* object;  // 00
};

// src: reasoned; drops one reference from the held object when there is one. Name unknown.
void CompactingStore_Accessor_dtor(const Holder* holder)
{
    Counted* object = holder->object;
    if (object) {
        _InterlockedDecrement(&object->refCount);
    }
}

// @f4 0x141b16d00  bscore/CompactingStore.cpp:208
namespace ns_CompactingStore_Accessor_operator_assign {

struct Object
{
    RefCounted* target;
    uint64_t unknown008;
};

Object* CompactingStore_Accessor_operator_assign(Object* object, Object* aRhs)
{
    RefCounted* current = object->target;
    if (aRhs->target != current)
    {
        if (current)
            _InterlockedDecrement(&current->refCount);
        object->target = aRhs->target;
        object->unknown008 = aRhs->unknown008;
        aRhs->target = nullptr;
        aRhs->unknown008 = 0;
    }
    return object;
}
}   // namespace ns_CompactingStore_Accessor_operator_assign

// @f4 0x141b16d40  bscore/CompactingStore.cpp:226
namespace ns_CompactingStore_Accessor_operator_assign_HandleType {
extern "C" void* CompactingStore_Accessor_BeginStoreBlockAccess(void* self);

struct CompactingStore_Accessor_operator_assign_HandleType_RefCounted {
    uint32_t unk00;
    uint32_t unk04;
    volatile long refCount;
    uint32_t unk0c;
};

struct CompactingStore_Accessor_operator_assign_HandleType_Struct {
    CompactingStore_Accessor_operator_assign_HandleType_RefCounted* unk00;
    void* unk08;
};

extern "C" CompactingStore_Accessor_operator_assign_HandleType_Struct* CompactingStore_Accessor_operator_assign_HandleType(CompactingStore_Accessor_operator_assign_HandleType_Struct* self, CompactingStore_Accessor_operator_assign_HandleType_Struct* aRhs)
{
    CompactingStore_Accessor_operator_assign_HandleType_RefCounted* old = self->unk00;
    if (old != aRhs->unk00) {
        if (old != nullptr) {
            _InterlockedDecrement(&old->refCount);
        }
        CompactingStore_Accessor_operator_assign_HandleType_RefCounted* next = aRhs->unk00;
        self->unk00 = next;
        void* result;
        if (next != nullptr) {
            result = CompactingStore_Accessor_BeginStoreBlockAccess(next);
        } else {
            result = nullptr;
        }
        self->unk08 = result;
    }
    return self;
}
}   // namespace ns_CompactingStore_Accessor_operator_assign_HandleType

// @f4 0x141b16d90  bscore/CompactingStore.cpp:241
namespace ns_CompactingStore_Accessor_Replicate {
struct StoreBlock
{
    void*         vtable;
    volatile long refCount; // 0x08
};

void* CompactingStore_Accessor_BeginStoreBlockAccess(StoreBlock* object);

// A handle: the object (counted) and its cached data.
struct Accessor
{
    StoreBlock* object; // 0x00
    void*             data;   // 0x08
};

struct Source
{
    void CompactingStore_Accessor_Replicate(Accessor* handle) const; // assign into the handle

    StoreBlock* object; // 0x00
};

void Source::CompactingStore_Accessor_Replicate(Accessor* arDest) const
{
    if (object != arDest->object)
    {
        if (arDest->object)
        {
            _InterlockedDecrement(&arDest->object->refCount);
        }
        arDest->object = object;
        arDest->data = object ? CompactingStore_Accessor_BeginStoreBlockAccess(object) : NULL;
    }
}
}   // namespace ns_CompactingStore_Accessor_Replicate

// @f4 0x141b16de0  bscore/CompactingStore.cpp:132
namespace ns_CompactingStore_Accessor_BeginStoreBlockAccess {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long milliseconds);

// Back-off between attempts: yields for the first 10000 tries, then sleeps.
struct SpinWait
{
    uint32_t count;

    void Wait()
    {
        if (count < 10000)
        {
            ++count;
            Sleep(0);
        }
        else
        {
            Sleep(1);
        }
    }
};

// Pointer guarded by a reader count (low 31 bits) and a writer bit (bit 31).
struct StoreBlock
{
    void* object;
    uint32_t lockState;

    void* CompactingStore_Accessor_BeginStoreBlockAccess();
};

// Registers one more reader, spinning while a writer holds the lock, and returns the pointer.
void* StoreBlock::CompactingStore_Accessor_BeginStoreBlockAccess()
{
    SpinWait wait = { 0 };
    uint32_t expected = lockState & 0x7FFFFFFF;
    bool acquired = false;
    while (!acquired)
    {
        uint32_t current = _InterlockedCompareExchange(&lockState, expected + 1, expected);
        if (current == expected)
        {
            acquired = true;
        }
        else
        {
            expected = current & 0x7FFFFFFF;
            wait.Wait();
        }
    }
    return object;
}
}   // namespace ns_CompactingStore_Accessor_BeginStoreBlockAccess

// @f4 0x141b16e60  bscore/CompactingStore.cpp:279
namespace ns_CompactingStore_Store_ctor {
struct Store;
struct Object2;

struct Store
{
    void* m0;
    int m8;
    uint8_t padc[0x4];
    Object2* m10;
    void* m18;
    void* m20;
    void* m28;
    void* m30;
    unsigned char m38;
    uint8_t pad39[0x20f];
    void* m248;
    void* m250;
    void* m258;
    void* m260;
    void* m268;
    int m270;
    uint8_t pad274[0x4];
    void* m278;
    int m280;
    uint8_t pad284[0x4];
    void* m288;
    int m290;
    uint8_t pad294[0x4];
    int m298;
};

struct Object2
{
    void* m0;
    void* m8;
    void* m10;
};

extern unsigned char CompactingStore_Store_vftable[];
void IMemoryStoreBase_ctor(void*, void*, void*);
extern "C" void* memset_2(void*, int, uintptr_t);

extern "C" uint32_t (__stdcall *imp_GetCurrentThreadId)();
extern "C" uint32_t (__stdcall *imp_TlsAlloc)();
extern "C" void* (__stdcall *imp_VirtualAlloc)(void*, uintptr_t, uintptr_t, uint32_t);

Store* CompactingStore_Store_ctor(Store* apArg1, void* auiSize, void* auiPrecommit)
{
    void* value3 = auiPrecommit;
    void* value2 = auiSize;
    Store* value1 = apArg1;
    IMemoryStoreBase_ctor(value1, value2, value3);
    int zero = 0;
    *(void**)value1 = CompactingStore_Store_vftable;
    (&value1->m8)[0] = zero;
    (&value1->m10)[0] = (Object2*)(uintptr_t)zero;
    (&value1->m18)[0] = (void*)(uintptr_t)zero;
    (&value1->m20)[0] = (void*)(uintptr_t)zero;
    (&value1->m28)[0] = (void*)(uintptr_t)zero;
    (&value1->m30)[0] = (void*)(uintptr_t)zero;
    (&value1->m248)[0] = (void*)(uintptr_t)zero;
    (&value1->m250)[0] = (void*)(uintptr_t)zero;
    (&value1->m258)[0] = (void*)(uintptr_t)zero;
    (&value1->m260)[0] = (void*)(uintptr_t)zero;
    (&value1->m268)[0] = (void*)(uintptr_t)zero;
    uint32_t currentThreadId = imp_GetCurrentThreadId();
    (&value1->m278)[0] = (void*)(uintptr_t)zero;
    (&value1->m280)[0] = zero;
    (&value1->m288)[0] = (void*)(uintptr_t)zero;
    *(void**)((uint8_t*)value1 + 0x290) = (void*)(uintptr_t)zero;
    (&value1->m270)[0] = (int)currentThreadId;
    uint32_t tlsAlloc = imp_TlsAlloc();
    (&value1->m298)[0] = tlsAlloc;

    uint32_t value6;
    uint32_t value7;
    if ((uint64_t)value2 <= 0x10000)
    {
        value6 = 0x20000;
        value7 = 0x10000;
    }
    else
    {
        value6 = ((uint32_t)(uint64_t)value2 + 0xffff) & 0xffff0000;
        if ((uint64_t)value3 <= 0x10000)
        {
            value7 = 0x10000;
        }
        else
        {
            value7 = ((uint32_t)(uint64_t)value3 + 0xffff) & 0xffff0000;
            value7 = value7 - 0x10000;
        }
    }

    uint32_t value8save = value6;
    void* virtualAlloc = imp_VirtualAlloc(0, value6, 0x2000, 4);
    void* value9 = (uint8_t*)virtualAlloc + value7;
    (&value1->m10)[0] = (Object2*)virtualAlloc;
    (&value1->m20)[0] = value9;
    (&value1->m18)[0] = value9;
    imp_VirtualAlloc(virtualAlloc, value7, 0x1000, 4);

    Object2* value11 = value1->m10;
    void* value12 = (uint8_t*)value11 + value8save;
    (&value1->m28)[0] = value12;
    (&value1->m260)[0] = (uint8_t*)value12 - 0x10;
    void* value13 = (uint8_t*)value12 - 0x10000;
    (&value1->m258)[0] = value13;
    imp_VirtualAlloc(value13, 0x10000, 0x1000, 4);

    Object2* value14 = value1->m10;
    (&value14->m0)[0] = (void*)(uintptr_t)value7;
    (&value14->m10)[0] = value14;
    (&value14->m8)[0] = value14;
    (&value1->m248)[0] = value14;
    (&value1->m30)[0] = value14;
    (&value1->m290)[0] = 1;
    (&value1->m288)[0] = (void*)(uintptr_t)value7;
    memset_2(&value1->m38, 0, 0x210);
    return value1;
}
}   // namespace ns_CompactingStore_Store_ctor

// @f4 0x141b17010  bscore/CompactingStore.cpp:338
namespace ns_CompactingStore_Store_dtor {
extern "C" void* CompactingStore_Store_vftable;
extern "C" void* imp_VirtualFree;
extern "C" void* imp_TlsFree;
extern "C" void IMemoryStoreBase_dtor(void* self);

struct Store {
    void* vtable;
    uint64_t unk08;
    void* unk10;
    uint8_t unk18[0x280];
    uint32_t tlsIndex;
};

extern "C" void CompactingStore_Store_dtor(Store* self)
{
    typedef int (__stdcall *VirtualFree_t)(void*, size_t, uint32_t);
    typedef int (__stdcall *TlsFree_t)(uint32_t);
    self->vtable = &CompactingStore_Store_vftable;
    reinterpret_cast<VirtualFree_t>(imp_VirtualFree)(self->unk10, 0, 0x8000);
    reinterpret_cast<TlsFree_t>(imp_TlsFree)(self->tlsIndex);
    IMemoryStoreBase_dtor(self);
}
}   // namespace ns_CompactingStore_Store_dtor

// @f4 0x141b175f0  bscore/CompactingStore.cpp:1388
namespace ns_CompactingStore_Store_Deallocate {
struct Task {
    uint64_t unk00;
    long refCount;
};

struct AllocHeader {
    uint64_t info;
    uint64_t unk08;
};

struct Store {
    uint64_t unk00;
    uint32_t lockWord;
    uint32_t unk0c;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unka0;
    uint64_t unka8;
    uint64_t unkb0;
    uint64_t unkb8;
    uint64_t unkc0;
    uint64_t unkc8;
    uint64_t unkd0;
    uint64_t unkd8;
    uint64_t unke0;
    uint64_t unke8;
    uint64_t unkf0;
    uint64_t unkf8;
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
    uint32_t threadId;
    uint32_t unk274;
    uint32_t unk278;
    uint32_t unk27c;
    uint32_t unk280;
    uint32_t unk284;
    uint32_t unk288;
    uint32_t unk28c;
    uint32_t unk290;
    uint32_t unk294;
    uint32_t tlsIndex;
    void Deallocate(void* arg, bool flag, Task** outPtr);
};

extern uint8_t CompactingStore_NoopMoveCallback_instance;
extern long CompactingStore_uiWantFree;

extern void* imp_TlsGetValue;
extern void* imp_Sleep;
extern void* imp_GetCurrentThreadId;

uint8_t* CompactingStore_Accessor_BeginStoreBlockAccess(Task* task);
Task** BSTObjectArena_Reserve_CompactingStore(void* tlsValue);
void CompactingStore_Store_DeallocateBlock(Store* self, void* arg, bool flag, void* task);

static inline void* callTlsGetValue(unsigned long index)
{
    typedef void* (__stdcall *Fn)(unsigned long);
    return ((Fn)imp_TlsGetValue)(index);
}

static inline void callSleep(unsigned long ms)
{
    typedef void (__stdcall *Fn)(unsigned long);
    ((Fn)imp_Sleep)(ms);
}

static inline unsigned long callGetCurrentThreadId()
{
    typedef unsigned long (__stdcall *Fn)();
    return ((Fn)imp_GetCurrentThreadId)();
}

// src: PC_PDB_2019 0x141b175f0
void Store::Deallocate(void* apTrack, bool abTrack, Task** arHandle)
{
    void* tlsValue = callTlsGetValue(tlsIndex);
    if (tlsValue != 0) {
        Task* task = *arHandle;
        if (task != 0) {
            uint8_t* data = CompactingStore_Accessor_BeginStoreBlockAccess(task);
            AllocHeader* header = (AllocHeader*)data - 1;
            uint64_t info = header->info;
            if ((info & 2) != 0) {
                uint32_t offset = ((uint32_t)info & ~3u) - 0x18;
                *(void**)&data[offset] = &CompactingStore_NoopMoveCallback_instance;
            }
            Task** slot = BSTObjectArena_Reserve_CompactingStore(tlsValue);
            if (slot != 0)
                *slot = *arHandle;
            *arHandle = 0;
            _InterlockedDecrement(&task->refCount);
        }
    } else {
        void* task = *arHandle;
        _InterlockedIncrement(&CompactingStore_uiWantFree);
        long* lockPtr = (long*)&lockWord;
        uint32_t spinCount = 0;
        while (_InterlockedCompareExchange(lockPtr, 1, 0) != 0) {
            if (spinCount < 10000) {
                ++spinCount;
                callSleep(0);
            } else {
                callSleep(1);
            }
        }
        _mm_mfence();
        threadId = callGetCurrentThreadId();
        *arHandle = 0;
        CompactingStore_Store_DeallocateBlock(this, apTrack, abTrack, task);
        threadId = 0;
        _InterlockedDecrement(&CompactingStore_uiWantFree);
        if (lockPtr != 0) {
            _mm_mfence();
            _InterlockedExchange(lockPtr, 0);
        }
    }
}
}   // namespace ns_CompactingStore_Store_Deallocate

// @f4 0x141b17730  bscore/CompactingStore.cpp:1425
namespace ns_CompactingStore_Store_BeginBatchDeallocate {
extern "C" __declspec(dllimport) int __stdcall TlsSetValue(unsigned long index, void* value);

struct Store
{
    char pad000[0x298];
    uint32_t tlsIndex;      // 0x298
};

struct BatchDeallocateOperation
{
    char pad00[0x40];
    Store* owner; // 0x40
    void* target;           // 0x48
    uint8_t flag;           // 0x50
};

int CompactingStore_Store_BeginBatchDeallocate(Store* owner, void* apTrack, bool abTrack, BatchDeallocateOperation* arBatch)
{
    arBatch->target = apTrack;
    arBatch->owner = owner;
    arBatch->flag = abTrack;
    return TlsSetValue(owner->tlsIndex, arBatch);
}
}   // namespace ns_CompactingStore_Store_BeginBatchDeallocate

// @f4 0x141b17760  bscore/CompactingStore.cpp:1447
namespace ns_CompactingStore_Store_FlushBatchDeallocates {

namespace CompactingStore
{
    class BlockHeader;
    class FreeBlock;
    class StoreBlock;

    // Pointers waiting to be freed, kept in fixed blocks of 32 slots; emptied blocks go to a free list.
    class BatchDeallocateOperation
    {
    public:
        struct Block
        {
            void* items[32];
            Block* next;
        };

        void ReleaseHeadBlock()
        {
            Block* next = head->next;
            if (head == tail)
            {
                writePos = 0;
                readPos = 0;
                tailLink = &head;
                tail = 0;
            }
            else
            {
                readPos = next->items;
            }
            head->next = freeBlocks;
            freeBlocks = head;
            head = next;
        }

        void PopFront()
        {
            *readPos = 0;
            ++readPos;
            if (readPos >= head->items + 32)
                ReleaseHeadBlock();
            --count;
        }

        uint64_t unk00;
        Block* head;
        Block** tailLink;
        Block* tail;
        Block* freeBlocks;
        void** writePos;
        void** readPos;
        uint32_t count;
    };

    class Store
    {
    public:
        virtual ~Store();

        void FlushBatchDeallocates();

    private:
        void ProcessBatchDeallocate(BatchDeallocateOperation& arOperation);

    public:
        BSNonReentrantSpinLock Lock;
        void* pAllocBase;
        void* pAllocEndMin;
        void* pAllocEnd;
        void* pStoreEnd;
        BlockHeader* pLastBlock;
        FreeBlock* pSmallFreeA[66];
        FreeBlock* pCurrentFree;
        FreeBlock* pNextMerge;
        StoreBlock* pStoreBlockMin;
        StoreBlock* pNextStoreBlock;
        StoreBlock* pFreeStoreBlockList;
        unsigned int CurrentThread;
        unsigned __int64 uiAllocated;
        unsigned int uiNumAllocatedBlocks;
        unsigned __int64 uiFree;
        unsigned int uiNumFreeBlocks;
        unsigned int uiCompacted;
        unsigned int uiBatchDeallocateTlsSlot;
    };
}

// src: PC_PDB_2019 0x141b17760
void CompactingStore::Store::FlushBatchDeallocates()
{
    BatchDeallocateOperation* operation = (BatchDeallocateOperation*)TlsGetValue(uiBatchDeallocateTlsSlot);
    if (operation)
    {
        ProcessBatchDeallocate(*operation);
        while (operation->count)
            operation->PopFront();
        while (operation->head)
            operation->ReleaseHeadBlock();
        operation->tailLink = &operation->head;
        operation->tail = 0;
        operation->writePos = 0;
        operation->readPos = 0;
    }
}
}   // namespace ns_CompactingStore_Store_FlushBatchDeallocates

// @f4 0x141b17870  bscore/CompactingStore.cpp:1500
namespace ns_CompactingStore_Store_AllocateAlignPinned {
class IMemoryTracker;

namespace CompactingStore
{
	struct StoreBlock;
	class MoveCallback;

	class HandleType
	{
	public:
		StoreBlock* pStoreBlock;
	};

	class Store
	{
	public:
		// Q14: noalias stands in for AllocateAlign's body, which the original unit compiled in this same file; with it in view the compiler sees the handle's address is not kept, so the final call stays a tail jump.
		__declspec(noalias) bool AllocateAlign(IMemoryTracker* apTrack, bool abTrack, HandleType& arResult, unsigned __int64 auiSize, unsigned __int64 auiAlignment, MoveCallback* apCallback, bool abMustSucceed, bool abAllowExtend);
		void RequestFullCompact();
		void* AllocateAlignPinned(IMemoryTracker* apTrack, bool abTrack, unsigned __int64 auiSize, unsigned __int64 auiAlignment);
	};

	class Accessor
	{
		friend class Store;

	private:
		// Pointer to volatile, as in the original's decorated name.
		static void* BeginStoreBlockAccess(volatile StoreBlock* apBlock);
	};
}

// src: PC_PDB_2019 0x141b17870
// Allocates a pinned block: on success the store is compacted and the block is opened for access.
void* CompactingStore::Store::AllocateAlignPinned(IMemoryTracker* apTrack, bool abTrack, unsigned __int64 auiSize, unsigned __int64 auiAlignment)
{
	HandleType hresult;
	hresult.pStoreBlock = nullptr;
	void* pResult = nullptr;  // Q14: one result and a single return; two returns place the handle's zero store differently.
	if (AllocateAlign(apTrack, abTrack, hresult, auiSize, auiAlignment, nullptr, true, true))
	{
		RequestFullCompact();
		pResult = Accessor::BeginStoreBlockAccess(hresult.pStoreBlock);
	}
	return pResult;
}
}   // namespace ns_CompactingStore_Store_AllocateAlignPinned

// @f4 0x141b178e0  bscore/CompactingStore.cpp:1516
namespace ns_CompactingStore_Store_DeallocatePinned {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long);
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

struct SpinWait
{
    unsigned int count;
    SpinWait() : count(0) {}
    void Wait()
    {
        if (count < 10000) {
            ++count;
            Sleep(0);
        } else {
            Sleep(1);
        }
    }
};

struct BSNonReentrantSpinLock
{
    volatile long lLock;

    void Lock()
    {
        SpinWait spin;
        while (_InterlockedCompareExchange(&lLock, 1, 0) != 0)
            spin.Wait();
        _mm_mfence();
    }
    void Unlock()
    {
        _mm_mfence();
        _InterlockedExchange(&lLock, 0);
    }
};

class IMemoryTracker;

namespace CompactingStore {

struct StoreBlock
{
    char pad00[8];
    volatile long uiPinCount;       // 0x08
};

class Store
{
public:
    void DeallocatePinned(IMemoryTracker* apTrack, bool abTrack, void* apPtr);

    virtual void Slot0();
    BSNonReentrantSpinLock Lock;    // 0x08
    char pad0c[0x270 - 0x0c];
    uint32_t CurrentThread;         // 0x270

private:
    void DeallocateBlock(IMemoryTracker* apTrack, bool abTrack, StoreBlock* apBlock) throw();
};

// src: PC_PDB_2019 0x141b178e0
void Store::DeallocatePinned(IMemoryTracker* apTrack, bool abTrack, void* apPtr)
{
    if (apPtr)
    {
        BSAutoLock<BSNonReentrantSpinLock> kAutoLock(Lock);
        CurrentThread = GetCurrentThreadId();
        StoreBlock* block = ((StoreBlock**)apPtr)[-1];
        _InterlockedDecrement(&block->uiPinCount);
        DeallocateBlock(apTrack, abTrack, block);
        CurrentThread = 0;
    }
}

}
}   // namespace ns_CompactingStore_Store_DeallocatePinned

// @f4 0x141b179b0  bscore/CompactingStore.cpp:987
namespace ns_CompactingStore_Store_RequestDecommit {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

struct Store
{
    void CompactingStore_Store_RequestDecommit(bool flush);
    void CompactingStore_Store_RequestCompact(uint64_t size);
    void CompactingStore_Store_TryDecommit();

    char pad00[8];
    volatile long lock;     // 0x08
    char pad0c[4];
    uint64_t start;         // 0x10
    uint64_t base;          // 0x18
    uint64_t top;           // 0x20
    char pad28[0x230];
    uint64_t limit;         // 0x258
    char pad260[0x10];
    uint32_t owner;         // 0x270
    char pad274[0x14];
    uint64_t committed;     // 0x288
};

void Store::CompactingStore_Store_RequestDecommit(bool abAlwaysCompact)
{
    bool locked = _InterlockedCompareExchange(&lock, 1, 0) == 0;
    if (locked)
    {
        _mm_mfence();
        owner = GetCurrentThreadId();
        if (committed >= 0x10000 && top > base)
        {
            CompactingStore_Store_RequestCompact(limit - start);
            CompactingStore_Store_TryDecommit();
        }
        else if (abAlwaysCompact)
            CompactingStore_Store_RequestCompact(limit - start);
        owner = 0;
        _mm_mfence();
        _InterlockedExchange(&lock, 0);
    }
}
}   // namespace ns_CompactingStore_Store_RequestDecommit

// @f4 0x141b17a50  bscore/CompactingStore.cpp:1030
namespace ns_CompactingStore_Store_RequestFullCompact {
// Blocks the calling thread for the given number of milliseconds.  src: Win32
extern "C" __declspec(dllimport) void __stdcall Sleep(uint32_t milliseconds);

// The id of the calling thread.  src: Win32
extern "C" __declspec(dllimport) uint32_t __stdcall GetCurrentThreadId();

// Runs the locked update step of the object.  src: reasoned name
extern "C" void CompactingStore_Store_RequestCompact(void* self, uint64_t value);

// A one-word busy flag.  src: reasoned name
struct BusyFlag {
    volatile long flag;  // 0x00
};

// The object guarded by the busy flag.  src: reasoned name
struct GuardedObject {
    uint8_t pad00[0x08];
    BusyFlag lock;        // 0x08
    uint8_t pad0c[0x04];
    uint64_t field10;     // 0x10
    uint8_t pad18[0x240];
    uint64_t field258;    // 0x258
    uint8_t pad260[0x10];
    uint32_t threadId;    // 0x270
};

// Takes the busy flag, updates the object on the current thread and releases it.
// src: reasoned name
void GuardedObject_Update(GuardedObject* self)
{
    BusyFlag* lock = &self->lock;
    uint32_t spin = 0;

    if (_InterlockedCompareExchange(&lock->flag, 1, 0) != 0) {
        do {
            if (spin < 0x2710) {
                ++spin;
                Sleep(0);
            } else {
                Sleep(1);
            }
        } while (_InterlockedCompareExchange(&lock->flag, 1, 0) != 0);
    }
    _mm_mfence();

    self->threadId = GetCurrentThreadId();
    CompactingStore_Store_RequestCompact(self, self->field258 - self->field10);
    self->threadId = 0;

    if (lock != NULL) {
        _mm_mfence();
        _InterlockedExchange(&lock->flag, 0);
    }
}
}   // namespace ns_CompactingStore_Store_RequestFullCompact

// @f4 0x141b17b00  bscore/CompactingStore.cpp:1039
namespace ns_CompactingStore_Store_RequestCompactForSize {
extern "C" unsigned long (__stdcall* imp_GetCurrentThreadId)();
extern "C" void CompactingStore_Store_RequestCompact(void* self, void* ptr);

struct Store {
    uint8_t unk00[8];
    volatile long lock;
    uint8_t unk0c[0x264];
    uint32_t threadId;
    uint8_t unk274[0x14];
    uint64_t unk288;
};

extern "C" void CompactingStore_Store_RequestCompactForSize(Store* self, uint64_t* auiSize)
{
    uint64_t* rdi = reinterpret_cast<uint64_t*>(reinterpret_cast<uint8_t*>(auiSize) + 0x10);
    if (self->unk288 < reinterpret_cast<uint64_t>(rdi)) {
        return;
    }
    long expected = 0;
    uint8_t ok = (_InterlockedCompareExchange(&self->lock, 1, expected) == 0);
    if (!ok) {
        return;
    }
    _mm_mfence();
    self->threadId = imp_GetCurrentThreadId();
    CompactingStore_Store_RequestCompact(self, rdi);
    self->threadId = 0;
    _mm_mfence();
    _InterlockedExchange(&self->lock, 0);
}
}   // namespace ns_CompactingStore_Store_RequestCompactForSize

// @f4 0x141b17b70  bscore/CompactingStore.cpp:1008
namespace ns_CompactingStore_Store_RequestStepMerge {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

struct FreeBlock
{
    char pad00[0x10];
    FreeBlock* next;   // 0x10
};

struct Store
{
    void CompactingStore_Store_RequestStepMerge();
    void CompactingStore_Store_MergeFrom(FreeBlock* node);
    void CompactingStore_Store_TryDecommit();

    char pad00[8];
    volatile long lock;     // 0x08
    char pad0c[0x23c];
    FreeBlock* head;   // 0x248
    FreeBlock* current;    // 0x250
    char pad258[0x18];
    uint32_t owner;         // 0x270
};

void Store::CompactingStore_Store_RequestStepMerge()
{
    bool locked = _InterlockedCompareExchange(&lock, 1, 0) == 0;
    if (locked)
    {
        _mm_mfence();
        owner = GetCurrentThreadId();
        FreeBlock* node = current;
        if (!node)
            node = head;
        if (node)
        {
            CompactingStore_Store_MergeFrom(node);
            node = node->next;
        }
        current = node;
        CompactingStore_Store_TryDecommit();
        owner = 0;
        _mm_mfence();
        _InterlockedExchange(&lock, 0);
    }
}
}   // namespace ns_CompactingStore_Store_RequestStepMerge

// @f4 0x141b17c00  bscore/CompactingStore.cpp:1533
namespace ns_CompactingStore_Store_QSizePinned {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId(void);
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);


// CompactingStore::Store  src: PDB 1.10.155
struct Store {
    unsigned char pad0[8];
    BSNonReentrantSpinLock Lock;  // 0x08
    unsigned char pad1[0x264];
    unsigned int CurrentThread;   // 0x270
    unsigned __int64 QSizePinned(unsigned int* apPtr);
};

// CompactingStore::Store::QSizePinned  src: PDB 1.10.155
unsigned __int64 Store::QSizePinned(unsigned int* apPtr)
{
    unsigned __int64 result = 0;
    if (apPtr != nullptr)
    {
        BSNonReentrantSpinLock* lock = &Lock;
        for (unsigned int spinCount = 0;
             _InterlockedCompareExchange((long*)&lock->uiLock, 1, 0) != 0; )
        {
            if (spinCount < 0x2710)
            {
                ++spinCount;
                Sleep(0);
            }
            else
                Sleep(1);
        }
        _mm_mfence();
        CurrentThread = (unsigned int)GetCurrentThreadId();
        result = apPtr[-4] & 0xFFFFFFFCu;
        CurrentThread = 0;
        if (lock != nullptr)
        {
            _mm_mfence();
            _InterlockedExchange((long*)&lock->uiLock, 0);
        }
    }
    return result;
}
}   // namespace ns_CompactingStore_Store_QSizePinned

// @f4 0x141b17cc0  bscore/CompactingStore.cpp:1556
namespace ns_CompactingStore_Store_Size {
// CompactingStore::Store keeps its entries in a compacted block. A reference
// holds a pointer to an entry's data; the entry's leading qword lies 0x10
// bytes before that data pointer. This accessor returns that leading qword.
class CompactingStore {
public:
    class Store {
    public:
        void* Size(void* ref);
    };
};

void* CompactingStore::Store::Size(void* apBlock)
{
    char* entry = *static_cast<char**>(apBlock);
    return *reinterpret_cast<void**>(entry - 0x10);
}
}   // namespace ns_CompactingStore_Store_Size

// @f4 0x141b17cd0  bscore/CompactingStore.cpp:1563
namespace ns_CompactingStore_Store_GetMemoryStats {
struct MemoryStats
{
    const char* name;
    uint64_t uiUsedSize;
    uint64_t uiCommittedSize;
    uint64_t uiReservedSize;
    uint32_t uiOverhead;
    uint32_t unk24;
    uint64_t uiFreeSize;
};

struct Store
{
    uint8_t unk00[0x10];
    uint32_t unk10;
    uint8_t unk14[0xc];
    uint32_t unk20;
    uint8_t unk24[0x4];
    uint32_t unk28;
    uint8_t unk2c[0x22c];
    uint32_t unk258;
    uint8_t unk25c[0x1c];
    uint32_t unk278;
    uint32_t unk27c;
    uint32_t unk280;
    uint32_t unk284;
    uint32_t unk288;
};

extern const char cstoreName_CompactingStore[];

void CompactingStore_Store_GetMemoryStats(Store* store, MemoryStats* apStats)
{
    apStats->name = cstoreName_CompactingStore;

    uint32_t used = store->unk28 - store->unk258;
    used = (used + 0xffff) & 0xffff0000;
    used += store->unk20;
    used -= store->unk10;
    apStats->uiCommittedSize = used;

    apStats->uiFreeSize = store->unk288;

    uint32_t total = (store->unk280 << 4) + store->unk278;
    apStats->uiUsedSize = total;

    apStats->uiReservedSize = store->unk28 - store->unk10;

    apStats->uiOverhead = 0x2a0;
}
}   // namespace ns_CompactingStore_Store_GetMemoryStats

// @f4 0x141b17d30  bscore/CompactingStore.cpp:1580
namespace ns_CompactingStore_Store_GetHeapStats {

namespace CompactingStore
{
    struct BlockHeader;
    struct FreeBlock;
    struct StoreBlock;

    class Store : public IMemoryStoreBase
    {
    public:
        void GetHeapStats(HeapStats* apStats, bool abFullBlockInfo);

    private:
        BSNonReentrantSpinLock Lock;
        void* pAllocBase;
        void* pAllocEndMin;
        void* pAllocEnd;
        void* pStoreEnd;
        BlockHeader* pLastBlock;
        FreeBlock* pSmallFreeA[66];
        FreeBlock* pCurrentFree;
        FreeBlock* pNextMerge;
        StoreBlock* pStoreBlockMin;
        StoreBlock* pNextStoreBlock;
        StoreBlock* pFreeStoreBlockList;
        unsigned int CurrentThread;
        uint64_t uiAllocated;
        unsigned int uiNumAllocatedBlocks;
        uint64_t uiFree;
        unsigned int uiNumFreeBlocks;
        unsigned int uiCompacted;
        unsigned int uiBatchDeallocateTlsSlot;
    };
}

extern const char cstoreName_CompactingStore_2[]; // cstoreName

// src: PC_PDB_2019 0x141b17d30
void CompactingStore::Store::GetHeapStats(HeapStats* apStats, bool abFullBlockInfo)
{
    unsigned int storeBlockBytes = (static_cast<unsigned int>(reinterpret_cast<char*>(pStoreEnd) - reinterpret_cast<char*>(pStoreBlockMin)) + 0xffff) & 0xffff0000;
    uint64_t committedBytes = storeBlockBytes + reinterpret_cast<uintptr_t>(pAllocEnd) - reinterpret_cast<uintptr_t>(pAllocBase); // Q14: the committed byte count, kept for the bytes (362 B with it, 362 B without but the bytes differ; the PDB lists no such local)
    uint64_t allocated = uiAllocated;
    uint64_t freeBytes = uiFree;
    unsigned int blocks = uiNumFreeBlocks + uiNumAllocatedBlocks; // Q14: the total block count, kept for the bytes (362 B with it, 362 B without but the bytes differ; the PDB lists no such local)

    apStats->pHeapName = cstoreName_CompactingStore_2;
    apStats->MemHeapSize = static_cast<unsigned int>(reinterpret_cast<char*>(pStoreEnd) - static_cast<char*>(pAllocBase));
    apStats->MemHeapCommitted = static_cast<unsigned int>(committedBytes);
    apStats->iMemAllocatedToBlocks = static_cast<int>(allocated + freeBytes);
    apStats->iNumBlocks = static_cast<int>(blocks);
    apStats->iNumFreeBlocks = static_cast<int>(uiNumFreeBlocks);
    apStats->iHeapOverhead = sizeof(Store);
    uint64_t blockOverhead = static_cast<uint64_t>(uiNumFreeBlocks) * 24 + (static_cast<uint64_t>(uiNumAllocatedBlocks) << 5);
    apStats->iSmallestFreeBlock = 0xfffffff;
    apStats->iLargestFreeBlock = 0;
    apStats->iBlockOverhead = blockOverhead;
    apStats->iFreeListOverhead = static_cast<uint64_t>(storeBlockBytes) - blockOverhead;
    apStats->iMemFreeInBlocks = static_cast<int>(freeBytes);
    apStats->iMemUsedInBlocks = static_cast<int>(allocated);

    if (!abFullBlockInfo)
        return;

    bool locked = _InterlockedCompareExchange(&Lock.uiLock, 1, 0) == 0;
    if (locked)
        _mm_mfence();
    else if (CurrentThread != GetCurrentThreadId())
        return;

    apStats->iMemFreeInBlocks = 0;
    apStats->iMemUsedInBlocks = 0;
    if (!locked)
        return;

    char* end = static_cast<char*>(pAllocEnd);
    for (char* block = static_cast<char*>(pAllocBase); block < end; )
    {
        uint64_t header = *reinterpret_cast<uint64_t*>(block);
        unsigned int size = static_cast<unsigned int>(header) & ~3u;
        apStats->iMemUsedInBlocks += size;
        if (!(header & 1))
        {
            if (size < static_cast<unsigned int>(apStats->iSmallestFreeBlock))
                apStats->iSmallestFreeBlock = size;
            if (size > static_cast<unsigned int>(apStats->iLargestFreeBlock))
                apStats->iLargestFreeBlock = size;
        }
        block += size;
    }
    _mm_mfence();
    _InterlockedExchange(&Lock.uiLock, 0);
}
}   // namespace ns_CompactingStore_Store_GetHeapStats

// @f4 0x141b17ea0  bscore/CompactingStore.cpp:1550
struct Pool {
    char unk000[0x28];
    const char* end;     // 28
    char unk030[0x228];
    const char* base;    // 258
};

// src: reasoned; true when the address is a 16-byte-aligned block inside the pool. Name unknown.
bool CompactingStore_Store_ContainsBlockImpl(const Pool* pool, const char* address)
{
    const char* base = pool->base;
    return ((unsigned char)((unsigned char)(unsigned long long)address - (unsigned char)(unsigned long long)base) & 0xf) == 0
        && address >= base && address < pool->end;
}

// @f4 0x141b17ed0  bscore/CompactingStore.cpp:875
namespace ns_CompactingStore_Store_RequestCompact {
extern int CompactingStore_uiWantFree;

namespace CompactingStore {

struct BlockHeader;
struct FreeBlock;

class Store : public IMemoryStoreBase
{
public:
    uint64_t RequestCompact(uint64_t auiAmount);

private:
    uint64_t MergeFrom(FreeBlock* apBlock);
    uint64_t PushFree(FreeBlock*& apBlock, bool abFlag);
    uint64_t UpdateFree(FreeBlock*& apBlock);
    BlockHeader* MergeBlockList(FreeBlock*& apList, BlockHeader* apPrev);

    char pad08[0x30 - 0x08];
    BlockHeader* pLastBlock;            // 0x30
    FreeBlock* pSmallFreeA[66];         // 0x38
    FreeBlock* pCurrentFree;            // 0x248
    char pad250[0x290 - 0x250];
    uint32_t uiNumFreeBlocks;           // 0x290
    uint32_t uiCompacted;               // 0x294
};

// src: PC_PDB_2019 0x141b17ed0
uint64_t Store::RequestCompact(uint64_t auiAmount)
{
    uint64_t result = 0;
    if (uiCompacted < 1 && uiNumFreeBlocks > 1)
    {
        BlockHeader* block = pLastBlock;
        for (uint32_t i = 0; i < 66; ++i)
            block = MergeBlockList(pSmallFreeA[i], block);
        block = MergeBlockList(pCurrentFree, block);
        if (block != pLastBlock)
        {
            FreeBlock* pgap = (FreeBlock*)block;
            uint64_t status = PushFree(pgap, true);
            do
            {
                if (CompactingStore_uiWantFree)
                {
                    status = 0;
                }
                else if (status)
                {
                    if (!(status & 1))
                    {
                        uint64_t merged = MergeFrom(pgap);
                        if (merged >= auiAmount)
                        {
                            status = 0;
                            result = merged;
                        }
                        else
                        {
                            status = PushFree(pgap, true);
                        }
                    }
                    else
                    {
                        status = UpdateFree(pgap);
                    }
                }
            } while (pgap && status);
        }
        ++uiCompacted;
    }
    return result;
}

}
}   // namespace ns_CompactingStore_Store_RequestCompact

// @f4 0x141b17fe0  bscore/CompactingStore.cpp:941
namespace ns_CompactingStore_Store_TryDecommit {
extern "C" __declspec(dllimport) int VirtualFree(void* address, size_t size, uint32_t type);

struct Store
{
    void CompactingStore_Store_TryDecommit();
    void CompactingStore_Store_RemoveFreeBlock(uint64_t* block, uint64_t size);
    void CompactingStore_Store_InsertFreeBlock(uint64_t* block, uint64_t size);

    char pad00[0x18];
    uint64_t base;          // 0x18
    uint64_t top;           // 0x20
    char pad28[8];
    uint64_t* lastBlock;    // 0x30
    char pad38[0x220];
    uint64_t limit;         // 0x258
    char pad260[0x28];
    uint64_t committed;     // 0x288
};

void Store::CompactingStore_Store_TryDecommit()
{
    uint64_t* block = lastBlock;
    if (!block)
        return;
    uint64_t size = *block;
    if (size & 1)
        return;
    uint64_t end = (top + 0xffff) & 0xffff0000ULL;
    if (end > limit)
        return;
    uint64_t blockEnd = (uint64_t)block + 0x18;
    uint64_t start = base;
    uint64_t aligned = (blockEnd + 0xffff) & 0xffff0000ULL;
    if (aligned > start)
        start = aligned;
    if (start >= blockEnd && start < end)
    {
        uint64_t length = end - start;
        if (length != 0)
        {
            CompactingStore_Store_RemoveFreeBlock(block, size);
            committed -= length;
            size -= length;
            top = start;
            VirtualFree((void*)start, length, 0x4000);
            *block = size;
            CompactingStore_Store_InsertFreeBlock(block, size);
        }
    }
}
}   // namespace ns_CompactingStore_Store_TryDecommit

// @f4 0x141b18290  bscore/CompactingStore.cpp:1341
namespace ns_CompactingStore_Store_DeallocateBlock {
struct FreeBlock
{
    union {
        uint32_t size;
        uint64_t aligned;
    };
    FreeBlock* prev;
    FreeBlock* next;
};

struct StoreBlock
{
    uint8_t* userData;
    uint32_t marker;
    uint32_t unk0c;
};

struct Store
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    FreeBlock* freeLists[66];
    FreeBlock* overflowList;
    uint64_t unk250;
    uint64_t unk258;
    uint64_t unk260;
    StoreBlock* pendingHead;
    uint64_t unk270;
    uint64_t availableBytes;
    uint32_t activeCount;
    uint32_t unk284;
    uint64_t allocatedBytes;
    uint32_t freeCount;
    uint32_t lastCounter;
    void DeallocateBlock(void* unused1, void* unused2, StoreBlock* handle);
};

void CompactingStore_Store_MergeFrom(Store* manager, FreeBlock* header);
void CompactingStore_Store_TryDecommit(Store* manager);

void Store::DeallocateBlock(void* apTrack, void* abTrack, StoreBlock* apStoreBlock)
{
    if (!apStoreBlock)
        return;

    uint8_t* userData = apStoreBlock->userData;
    FreeBlock* header = (FreeBlock*)((uint64_t*)userData - 2);
    uint32_t size = header->size & 0xfffffffc;
    uint32_t units = (uint32_t)(((uint64_t)size + 7) / 8);
    header->aligned = size;
    allocatedBytes += size;
    uint32_t index = units - 1;

    FreeBlock** bucket;
    if (index < 66)
        bucket = &freeLists[index];
    else
        bucket = &overflowList;

    if (*bucket) {
        header->next = *bucket;
        header->prev = (*bucket)->prev;
        (*bucket)->prev->next = header;
        (*bucket)->prev = header;
    } else {
        header->prev = header;
        header->next = header;
    }
    *bucket = header;

    ++freeCount;
    availableBytes -= size;
    --activeCount;
    CompactingStore_Store_MergeFrom(this, header);
    CompactingStore_Store_TryDecommit(this);

    apStoreBlock->marker = 0xffffffff;
    apStoreBlock->userData = (uint8_t*)pendingHead;
    pendingHead = apStoreBlock;
    lastCounter = 0;
}
}   // namespace ns_CompactingStore_Store_DeallocateBlock

// @f4 0x141b18380  bscore/CompactingStore.cpp:434
namespace ns_CompactingStore_Store_RemoveFreeBlock {
// src: reasoned
namespace CompactingStore {
struct FreeBlock {
    unsigned __int64 uiSize;
    FreeBlock* pPrev;
    FreeBlock* pNext;
};
struct BlockHeader { unsigned __int64 uiSize; };
class Store {
public:
    char pad0[56];
    FreeBlock* pSmallFreeA[66];
    FreeBlock* pCurrentFree;
    FreeBlock* pNextMerge;
    char pad1[56];
    unsigned int uiNumFreeBlocks;
    void RemoveFreeBlock(BlockHeader* apFreeBlock, unsigned __int64 auiSize);
};
}

void CompactingStore::Store::RemoveFreeBlock(BlockHeader* apFreeBlock, unsigned __int64 auiSize) {
    FreeBlock* pBlock = (FreeBlock*)apFreeBlock;
    unsigned int idx = (unsigned int)((auiSize + 7) >> 3) - 1;
    FreeBlock** ppHead;
    if (idx < 66)
        ppHead = &pSmallFreeA[idx];
    else
        ppHead = &pCurrentFree;
    if (pBlock->pNext == pBlock) {
        *ppHead = 0;
    } else {
        pBlock->pNext->pPrev = pBlock->pPrev;
        pBlock->pPrev->pNext = pBlock->pNext;
        if (*ppHead == pBlock)
            *ppHead = pBlock->pNext;
        pBlock->pNext = (FreeBlock*)0xdecafbad;
        pBlock->pPrev = (FreeBlock*)0xdecafbad;
    }
    --uiNumFreeBlocks;
    if (pBlock == pNextMerge)
        pNextMerge = pCurrentFree;
}
}   // namespace ns_CompactingStore_Store_RemoveFreeBlock

// @f4 0x141b18410  bscore/CompactingStore.cpp:467
struct FreeNode {
    void* unk0;
    FreeNode* prev;
    FreeNode* next;
};

struct FreeBins {
    char unk0[0x38];
    FreeNode* bins[0x42];
    FreeNode* largeBin;
    char unk250[0x40];
    unsigned int count;
};

void __fastcall LocalFn(FreeBins* self, FreeNode* node, unsigned long long size) {
    unsigned long long idx = (size + 7) >> 3;
    unsigned int b = (unsigned int)idx - 1;
    FreeNode** headPtr = (b < 0x42) ? &self->bins[b] : &self->largeBin;
    FreeNode* head = *headPtr;
    if (head) {
        node->next = head;
        node->prev = (*headPtr)->prev;
        (*headPtr)->prev->next = node;
        (*headPtr)->prev = node;
        *headPtr = node;
        ++self->count;
    } else {
        node->prev = node;
        node->next = node;
        *headPtr = node;
        ++self->count;
    }
}

// @f4 0x141b18620  bscore/CompactingStore.cpp:1439
namespace ns_CompactingStore_Store_EndBatchDeallocate {
extern "C" __declspec(dllimport) int __stdcall TlsSetValue(unsigned long index, void* value);

void CompactingStore_Store_ProcessBatchDeallocate(void* store);

struct Store {
    char unk000[0x298];
    unsigned long tlsIndex;  // 298
    int EndBatchDeallocate();
};

// src: Windows import (TlsSetValue); CompactingStore_Store_ProcessBatchDeallocate, then clears this thread slot. Name unknown.
int Store::EndBatchDeallocate()
{
    CompactingStore_Store_ProcessBatchDeallocate(this);
    return TlsSetValue(tlsIndex, 0);
}
}   // namespace ns_CompactingStore_Store_EndBatchDeallocate

// @f4 0x141b18670  bscore/CompactingStore.cpp:1103
namespace ns_CompactingStore_Store_GetBestScoredBlockFromList {
namespace CompactingStore
{
    struct FreeBlock
    {
        unsigned __int64 uiSize;
        FreeBlock* pLeft;
        FreeBlock* pRight;
    };

    class Store
    {
    public:
        FreeBlock* GetBestScoredBlockFromList(
            FreeBlock* apList,
            unsigned int auiSize,
            unsigned int auiAlignment,
            unsigned int auiAlignPadMask,
            unsigned int auiAlignMask,
            unsigned __int64& aruiResultAddr,
            unsigned __int64& aruiEndAddr,
            unsigned __int64& aruiTrailerAddr,
            unsigned __int64& aruiLeaderSize,
            unsigned __int64& aruiBlockToUseSize);
    };
}

// src: PC_PDB_2019 0x141b18670
CompactingStore::FreeBlock* CompactingStore::Store::GetBestScoredBlockFromList(
    CompactingStore::FreeBlock* apList,
    unsigned int auiSize,
    unsigned int auiAlignment,
    unsigned int auiAlignPadMask,
    unsigned int auiAlignMask,
    unsigned __int64& aruiResultAddr,
    unsigned __int64& aruiEndAddr,
    unsigned __int64& aruiTrailerAddr,
    unsigned __int64& aruiLeaderSize,
    unsigned __int64& aruiBlockToUseSize)
{
    FreeBlock* best = 0;

    if (apList != 0)
    {
        unsigned __int64 bestStart = 0, bestLeader = 0, bestAligned = 0, bestEnd = 0, bestScore = 0;
        unsigned int score = auiSize;
        unsigned __int64 maxScore = 0xffffffff;

        FreeBlock* node = apList;
        do
        {
            unsigned __int64 start = node->uiSize;
            unsigned int aligned = ((unsigned int)node + (auiAlignPadMask + 0x10)) & auiAlignMask;
            unsigned __int64 blockEnd = start + (unsigned __int64)node;
            aligned -= 0x10;
            unsigned __int64 leader = (unsigned __int64)aligned - (unsigned __int64)node;
            if (leader - 1 <= 0x17)
            {
                aligned += auiAlignment;
                leader += auiAlignment;
            }
            score += aligned;
            if (score <= blockEnd && (leader - score + blockEnd) < maxScore)
            {
                best = node;
                bestStart = start;
                bestLeader = leader;
                bestAligned = aligned;
                bestEnd = blockEnd;
                bestScore = score;
            }
            node = node->pRight;
            score = auiSize;
        } while (node != apList);

        aruiBlockToUseSize = bestStart;
        aruiLeaderSize = bestLeader;
        aruiResultAddr = bestAligned;
        aruiEndAddr = bestEnd;
        aruiTrailerAddr = bestScore;
    }

    return best;
}
}   // namespace ns_CompactingStore_Store_GetBestScoredBlockFromList

// @f4 0x141b187a0  bscore/CompactingStore.cpp:495
namespace ns_CompactingStore_Store_MergeFrom {
namespace CompactingStore {
struct BlockHeader;
struct StoreBlock;
struct FreeBlock {
    size_t uiSize;
    FreeBlock* pPrev;
    FreeBlock* pNext;

    FreeBlock* Advance(size_t count) {
        return reinterpret_cast<FreeBlock*>(reinterpret_cast<char*>(this) + count);
    }
};
class IMemoryStoreBase {
public:
    virtual ~IMemoryStoreBase();
};
class Store : public IMemoryStoreBase {
    void* Lock;
    void* pAllocBase;
    void* pAllocEndMin;
    FreeBlock* pAllocEnd;
    void* pStoreEnd;
    FreeBlock* pLastBlock;
    FreeBlock* pSmallFreeA[66];
    FreeBlock* pCurrentFree;
    FreeBlock* pNextMerge;
    StoreBlock* pStoreBlockMin;
    StoreBlock* pNextStoreBlock;
    StoreBlock* pFreeStoreBlockList;
    unsigned CurrentThread;
    unsigned __int64 uiAllocated;
    unsigned uiNumAllocatedBlocks;
    unsigned __int64 uiFree;
    unsigned uiNumFreeBlocks;

    __forceinline FreeBlock*& FreeList(size_t length) {
        unsigned index = unsigned((length + 7) / 8) - 1;
        return index < 66 ? pSmallFreeA[index] : pCurrentFree;
    }
    __forceinline void RemoveFree(FreeBlock* block, size_t length) {
        FreeBlock*& head = FreeList(length);
        if (block->pNext == block)
            head = 0;
        else {
            block->pNext->pPrev = block->pPrev;
            block->pPrev->pNext = block->pNext;
            if (head == block)
                head = block->pNext;
            block->pPrev = block->pNext = reinterpret_cast<FreeBlock*>(0xdecafbadU);
        }
        if (block == pNextMerge)
            pNextMerge = pCurrentFree;
        --uiNumFreeBlocks;
    }
    __forceinline void AddFree(FreeBlock* block, size_t length) {
        FreeBlock*& head = FreeList(length);
        if (head) {
            block->pNext = head;
            block->pPrev = head->pPrev;
            head->pPrev->pNext = block;
            head->pPrev = block;
        } else {
            block->pNext = block->pPrev = block;
        }
        head = block;
        ++uiNumFreeBlocks;
    }
    size_t MergeFrom(FreeBlock* apFreeBlock);
};

// src: PC_PDB_2019 0x141b187a0
size_t Store::MergeFrom(FreeBlock* apFreeBlock)
{
    size_t size = apFreeBlock->uiSize;
    FreeBlock* last = apFreeBlock;
    FreeBlock* adjacent = apFreeBlock->Advance(size);
    size_t length;
    if (adjacent < pAllocEnd && !((length = adjacent->uiSize) & 1)) {
        RemoveFree(apFreeBlock, size);
        do {
            last = adjacent;
            RemoveFree(adjacent, length);
            size += length;
            adjacent = adjacent->Advance(length);
        } while (adjacent < pAllocEnd && !((length = adjacent->uiSize) & 1));
        apFreeBlock->uiSize = size;
        AddFree(apFreeBlock, size);
    }
    if (last == pLastBlock)
        pLastBlock = apFreeBlock;
    return size;
}
}
}   // namespace ns_CompactingStore_Store_MergeFrom

// @f4 0x141b18980  bscore/CompactingStore.cpp:580
namespace ns_CompactingStore_Store_PushFree {
namespace CompactingStore
{
struct BlockHeader
{
    uint64_t uiUnknown00;  // meaning unknown
};

struct FreeBlock : public BlockHeader
{
    FreeBlock* pLeft;
    FreeBlock* pRight;
};

// the block's owner, held through the handle: the data pointer, then flags
// (bits 23..30 alignment mask, bit 31 locked while the data moves)
struct StoreBlock
{
    void* pUnknown00;  // meaning unknown
    unsigned int uiUnknown08;  // meaning unknown
};

// Allocated block header (reasoned name), followed by its payload.
struct AllocatedBlock : public BlockHeader
{
    StoreBlock* pUnknown08;  // meaning unknown
};

// kept in the last qword of a block flagged 2
class MoveCallback
{
public:
    virtual void UnknownVirtual00(void* apDest, void* apSource, uint64_t auiSize);
};

// @f4-second-body 0x141b19660
inline void ExecuteMove(void* apDest, void* apSource, uint64_t auiHeader)
{
    size_t uiDataSize = (auiHeader & ~3u) - sizeof(AllocatedBlock);
    if (auiHeader & 2)
    {
        size_t uiMoveSize = uiDataSize - sizeof(MoveCallback*);
        MoveCallback* pCallback = *(MoveCallback**)((char*)apSource + uiMoveSize);
        pCallback->UnknownVirtual00(apDest, apSource, uiMoveSize);
        *(MoveCallback**)((char*)apDest + uiMoveSize) = pCallback;
    }
    else
    {
        memmove_s(apDest, uiDataSize, apSource, uiDataSize);
    }
}

// src: PC_PDB_2019 (CompactingStore::Store)
class Store : public IMemoryStoreBase
{
private:
    // @f4-second-body 0x141b18380
    void RemoveFreeBlock(BlockHeader* apBlock, uint64_t auiSize)
    {
        FreeBlock* pBlock = static_cast<FreeBlock*>(apBlock);
        unsigned int uiIndex = (unsigned int)((auiSize + 7) >> 3) - 1;
        FreeBlock*& rpList = uiIndex < 66 ? pSmallFreeA[uiIndex] : pCurrentFree;
        if (pBlock->pRight == pBlock)
        {
            rpList = 0;
        }
        else
        {
            pBlock->pRight->pLeft = pBlock->pLeft;
            pBlock->pLeft->pRight = pBlock->pRight;
            if (rpList == pBlock)
                rpList = pBlock->pRight;
            pBlock->pRight = (FreeBlock*)0xdecafbad;
            pBlock->pLeft = (FreeBlock*)0xdecafbad;
        }
        if (apBlock == pNextMerge)
            pNextMerge = pCurrentFree;
        --uiNumFreeBlocks;
    }

    // @f4-second-body 0x141b18410
    void InsertFreeBlock(BlockHeader* apBlock, uint64_t auiSize)
    {
        FreeBlock* pBlock = static_cast<FreeBlock*>(apBlock);
        unsigned int uiIndex = (unsigned int)((auiSize + 7) >> 3) - 1;
        FreeBlock*& rpList = uiIndex < 66 ? pSmallFreeA[uiIndex] : pCurrentFree;
        if (rpList)
        {
            pBlock->pRight = rpList;
            pBlock->pLeft = rpList->pLeft;
            rpList->pLeft->pRight = pBlock;
            rpList->pLeft = pBlock;
            rpList = pBlock;
            ++uiNumFreeBlocks;
        }
        else
        {
            pBlock->pLeft = pBlock;
            pBlock->pRight = pBlock;
            rpList = pBlock;
            ++uiNumFreeBlocks;
        }
    }

    uint64_t PushFree(FreeBlock*& arpFreeBlock, bool abAllowAlignPad);

public:
    BSNonReentrantSpinLock Lock;
    void* pAllocBase;
    void* pAllocEndMin;
    void* pAllocEnd;
    void* pStoreEnd;
    BlockHeader* pLastBlock;
    FreeBlock* pSmallFreeA[66];
    FreeBlock* pCurrentFree;
    FreeBlock* pNextMerge;
    StoreBlock* pStoreBlockMin;
    StoreBlock* pNextStoreBlock;
    StoreBlock* pFreeStoreBlockList;
    unsigned int CurrentThread;
    uint64_t uiAllocated;
    unsigned int uiNumAllocatedBlocks;
    uint64_t uiFree;
    unsigned int uiNumFreeBlocks;
};

// src: PC_PDB_2019 0x141b18980
uint64_t Store::PushFree(FreeBlock*& arpFreeBlock, bool abAllowAlignPad)
{
    FreeBlock* pBlock = arpFreeBlock;
    uint64_t uiSize = pBlock->uiUnknown00;
    unsigned int uiPasses = abAllowAlignPad + 1;
    uint64_t uiHeader = 0;
    bool bAlignPad = false;
    for (;;)
    {
        BlockHeader* pNext = (BlockHeader*)((char*)pBlock + uiSize);
        bool bContinue;
        if (pNext < pAllocEnd)
        {
            do
            {
                bContinue = false;
                uiHeader = pNext->uiUnknown00;
                if (uiHeader & 1)
                {
                    StoreBlock* pStoreBlock = static_cast<AllocatedBlock*>(pNext)->pUnknown08;
                    uint64_t uiRemaining = uiSize;
                    unsigned int uiFlags = pStoreBlock->uiUnknown08 & 0x7f800000;
                    unsigned int uiAlignMask = uiFlags >> 23;
                    unsigned int uiAlign = uiAlignMask + 1;
                    AllocatedBlock* pNewHeader = (AllocatedBlock*)(((uint64_t)pBlock + sizeof(AllocatedBlock) + uiAlignMask) & (0 - uiAlign)) - 1;
                    uint64_t uiNewSize = (char*)pNewHeader - (char*)pBlock;
                    bool bFits;
                    if (bAlignPad)
                    {
                        if (uiNewSize == 0)
                        {
                            bFits = true;
                        }
                        else
                        {
                            if (uiNewSize < sizeof(FreeBlock))
                            {
                                uiNewSize += uiAlign;
                                pNewHeader = (AllocatedBlock*)((char*)pNewHeader + uiAlign);
                            }
                            uiRemaining -= uiNewSize;
                            bFits = uiRemaining <= uiSize && uiRemaining >= sizeof(FreeBlock);
                        }
                    }
                    else
                    {
                        bFits = uiNewSize == 0;
                    }
                    if (bFits && _InterlockedCompareExchange((long*)&pStoreBlock->uiUnknown08, uiFlags | 0x80000000, uiFlags) == (long)uiFlags)
                    {
                        FreeBlock* pNewBlock = 0;
                        char* pNewData = (char*)pNewHeader + sizeof(AllocatedBlock);
                        RemoveFreeBlock(pBlock, uiSize);
                        if (uiNewSize)
                        {
                            pBlock->uiUnknown00 = uiNewSize;
                            InsertFreeBlock(pBlock, uiNewSize);
                            pNewBlock = pBlock;
                            uiSize = uiRemaining;
                        }
                        _mm_mfence();
                        ExecuteMove(pNewData, static_cast<AllocatedBlock*>(pNext) + 1, uiHeader);
                        uint64_t uiBlockSize = uiHeader & ~3u;
                        pNewHeader->pUnknown08 = pStoreBlock;
                        pNewHeader->uiUnknown00 = uiHeader;
                        pStoreBlock->pUnknown00 = pNewData;
                        pBlock = (FreeBlock*)((char*)pNewHeader + uiBlockSize);
                        pBlock->uiUnknown00 = uiSize;
                        InsertFreeBlock(pBlock, uiSize);
                        _mm_mfence();
                        pStoreBlock->uiUnknown08 = uiFlags;
                        if (pNext == pLastBlock)
                            pLastBlock = pBlock;
                        if (uiNewSize > uiSize)
                        {
                            pBlock = pNewBlock;
                            pNext = pNewHeader;
                        }
                        else
                        {
                            bContinue = true;
                            pNext = (BlockHeader*)((char*)pBlock + uiSize);
                            uiHeader = 0;
                        }
                    }
                }
            } while (pNext < pAllocEnd && bContinue);
        }
        if (--uiPasses == 0 || !(uiHeader & 1))
            break;
        bAlignPad = true;
    }
    arpFreeBlock = pBlock;
    return uiHeader;
}
} // namespace CompactingStore
}   // namespace ns_CompactingStore_Store_PushFree

// @f4 0x141b18cd0  bscore/CompactingStore.cpp:723
namespace ns_CompactingStore_Store_UpdateFree {
namespace CompactingStore
{
    const unsigned int BLOCK_ALLOCATED = 1;
    const unsigned int BLOCK_HAS_MOVER = 2;
    const unsigned int BLOCK_SIZE_MASK = 0xFFFFFFFC;
    const unsigned int ACCESS_ALIGN_MASK = 0x7F800000;
    const unsigned int ACCESS_ALIGN_SHIFT = 23;
    const unsigned int ACCESS_LOCKED = 0x80000000;

    struct StoreBlock
    {
        void* pAddress;
        volatile unsigned int uiAccessFlags;
    };

    struct BlockHeader
    {
        unsigned __int64 uiSize;
    };

    struct AllocatedBlock : public BlockHeader
    {
        StoreBlock* pOwner;
    };

    struct FreeBlock : public BlockHeader
    {
        FreeBlock* pLeft;
        FreeBlock* pRight;
    };

    class Mover
    {
    public:
        virtual void Move(void* apDest, const void* apSource, unsigned __int64 auiSize) = 0;
    };

    class Store
    {
    public:
        unsigned __int64 UpdateFree(FreeBlock*& arpFreeBlock);

    private:
        void RemoveFreeBlock(BlockHeader* apBlock, unsigned __int64 auiSize);
        void InsertFreeBlock(BlockHeader* apBlock, unsigned __int64 auiSize);
        unsigned __int64 PushFree(FreeBlock*& arpFreeBlock, bool abMerge);

        void* pVTable;
        void* Lock;
        void* pAllocBase;
        void* pAllocEndMin;
        void* pAllocEnd;
    };

    static __forceinline BlockHeader* NextBlock(BlockHeader* apBlock, unsigned __int64 auiHeader)
    {
        return reinterpret_cast<BlockHeader*>(reinterpret_cast<char*>(apBlock) + (auiHeader & BLOCK_SIZE_MASK));
    }

    // src: PC_PDB_2019 0x141b18cd0
    unsigned __int64 Store::UpdateFree(FreeBlock*& arpFreeBlock)
    {
        FreeBlock* pFree = arpFreeBlock;
        unsigned int uiFreeSize = static_cast<unsigned int>(pFree->uiSize & BLOCK_SIZE_MASK);
        BlockHeader* pNext = reinterpret_cast<BlockHeader*>(reinterpret_cast<char*>(pFree) + uiFreeSize);
        BlockHeader* pBlock = NextBlock(pNext, pNext->uiSize);
        BlockHeader* pFound = 0;
        unsigned __int64 uiFoundSize = 0;

        if (pBlock < pAllocEnd)
        {
            do
            {
                unsigned __int64 uiHeader = pBlock->uiSize;
                if (uiHeader & BLOCK_ALLOCATED)
                {
                    StoreBlock* pOwner = static_cast<AllocatedBlock*>(pBlock)->pOwner;
                    unsigned int uiAccess = pOwner->uiAccessFlags & ACCESS_ALIGN_MASK;
                    unsigned int uiAlign = uiAccess >> ACCESS_ALIGN_SHIFT;
                    AllocatedBlock* pMoved = reinterpret_cast<AllocatedBlock*>(
                        ((reinterpret_cast<unsigned __int64>(reinterpret_cast<AllocatedBlock*>(pFree) + 1) + uiAlign) &
                         (0xFFFFFFFF - uiAlign)) -
                        sizeof(AllocatedBlock));
                    if (pMoved == static_cast<BlockHeader*>(pFree))
                    {
                        unsigned int uiRemaining = uiFreeSize - (static_cast<unsigned int>(uiHeader) & BLOCK_SIZE_MASK);
                        if (uiRemaining <= uiFreeSize && (uiRemaining == 0 || uiRemaining >= sizeof(FreeBlock)) &&
                            static_cast<unsigned int>(_InterlockedCompareExchange(
                                (&pOwner->uiAccessFlags),
                                static_cast<long>(uiAccess | ACCESS_LOCKED), static_cast<long>(uiAccess))) == uiAccess)
                        {
                            void* pDest = pMoved + 1;
                            RemoveFreeBlock(pFree, uiFreeSize);
                            uiFreeSize = uiRemaining;
                            _mm_mfence();

                            unsigned __int64 uiBlockSize = uiHeader & BLOCK_SIZE_MASK;
                            unsigned __int64 uiDataSize = uiBlockSize - sizeof(AllocatedBlock);
                            if (uiHeader & BLOCK_HAS_MOVER)
                            {
                                unsigned __int64 uiMoveSize = uiDataSize - sizeof(Mover*);
                                void* pSource = static_cast<AllocatedBlock*>(pBlock) + 1;
                                Mover* pMover = *reinterpret_cast<Mover**>(static_cast<char*>(pSource) + uiMoveSize);
                                pMover->Move(pDest, pSource, uiMoveSize);
                                *reinterpret_cast<Mover**>(static_cast<char*>(pDest) + uiMoveSize) = pMover;
                            }
                            else
                            {
                                memmove_s(pDest, uiDataSize, static_cast<AllocatedBlock*>(pBlock) + 1, uiDataSize);
                            }
                            pMoved->uiSize = uiHeader;
                            pMoved->pOwner = pOwner;
                            pOwner->pAddress = pDest;

                            pBlock->uiSize = uiBlockSize;
                            InsertFreeBlock(pBlock, uiBlockSize);
                            _mm_mfence();
                            pOwner->uiAccessFlags = uiAccess;

                            if (uiRemaining)
                            {
                                pFree = reinterpret_cast<FreeBlock*>(reinterpret_cast<char*>(pMoved) + uiBlockSize);
                                pFree->uiSize = uiRemaining;
                                InsertFreeBlock(pFree, uiRemaining);
                                FreeBlock* ppushFree = pFree;
                                unsigned __int64 uiPushSize = PushFree(ppushFree, false);
                                if (ppushFree != pFree)
                                {
                                    pFound = ppushFree;
                                    uiFoundSize = uiPushSize;
                                    pFree = 0;
                                }
                            }
                            else
                            {
                                pFree = 0;
                            }
                            if (pBlock < pFound)
                            {
                                pFound = pBlock;
                                uiFoundSize = uiBlockSize;
                            }
                        }
                    }
                }
                else if (!pFound)
                {
                    pFound = pBlock;
                    uiFoundSize = uiHeader;
                }
                pBlock = NextBlock(pBlock, uiHeader);
            } while (pFree && pBlock < pAllocEnd);

            if (!uiFreeSize)
            {
                while (!pFound && pBlock < pAllocEnd)
                {
                    unsigned __int64 uiHeader = pBlock->uiSize;
                    if (!(uiHeader & BLOCK_ALLOCATED))
                    {
                        pFound = pBlock;
                        uiFoundSize = uiHeader;
                    }
                    else
                    {
                        pBlock = NextBlock(pBlock, uiHeader);
                    }
                }
            }
        }
        arpFreeBlock = static_cast<FreeBlock*>(pFound);
        return uiFoundSize;
    }
}
}   // namespace ns_CompactingStore_Store_UpdateFree

// @f4 0x141b18f80  bscore/CompactingStore.cpp:540
struct HeapBlock {
    size_t size;
    HeapBlock *previous;
    HeapBlock *next;

    HeapBlock *advance(size_t count) {
        return reinterpret_cast<HeapBlock *>(reinterpret_cast<char *>(this) + count);
    }
};
struct CompactHeap {
    void *heapInfo[4];
    HeapBlock *end;
    void *storage;
    HeapBlock *last;
    HeapBlock *bins[66];
    HeapBlock *large;
    HeapBlock *cursor;
    size_t stats[7];
    unsigned freeCount;

    HeapBlock *&bin(size_t length) {
        unsigned index = unsigned((length + 7) / 8) - 1;
        return index < 66 ? bins[index] : large;
    }
    void remove(HeapBlock *block, size_t length) {
        HeapBlock *&head = bin(length);
        if (block->next == block)
            head = 0;
        else {
            block->next->previous = block->previous;
            block->previous->next = block->next;
            if (head == block)
                head = block->next;
            block->previous = block->next = reinterpret_cast<HeapBlock *>(0xdecafbadU);
        }
        if (block == cursor)
            cursor = large;
        --freeCount;
    }
    void insert(HeapBlock *block, size_t length) {
        HeapBlock *&head = bin(length);
        if (head) {
            block->next = head;
            block->previous = head->previous;
            head->previous->next = block;
            head->previous = block;
        } else {
            block->next = block->previous = block;
        }
        head = block;
        ++freeCount;
    }
    size_t coalesce(HeapBlock *block, HeapBlock *&last) {
        size_t size = block->size;
        last = block;
        HeapBlock *adjacent = block->advance(size);
        size_t length;
        if (adjacent < end && !((length = adjacent->size) & 1)) {
            remove(block, size);
            do {
                last = adjacent;
                remove(adjacent, length);
                size += length;
                adjacent = adjacent->advance(length);
            } while (adjacent < end && !((length = adjacent->size) & 1));
            block->size = size;
            insert(block, size);
        }
        return size;
    }
};

HeapBlock *CompactingStore_Store_MergeBlockList(CompactHeap *heap, HeapBlock *&head, HeapBlock *limit) {
    HeapBlock *result = limit;
    HeapBlock *start = head;
    HeapBlock *block = start;
    while (block) {
        if (block < limit)
            result = block;
        const size_t originalSize = block->size;
        HeapBlock *nextInBin = block->next;
        HeapBlock *last;
        size_t size = heap->coalesce(block, last);
        if (last == heap->last)
            heap->last = block;
        if (size > originalSize) {
            start = block = head;
        } else {
            if (nextInBin == start)
                break;
            block = nextInBin;
        }
    }
    return result;
}

// @f4 0x141b192e0  bscore/CompactingStore.cpp:376
namespace ns_CompactingStore_Store_QBlockIsValid {
unsigned char CompactingStore_Store_QBlockIsValid(__int64 self, __int64 apBlock)
{
    __int64 v1002;
    __int64 v1003;
    __int64 v1004;
    __int64 v1005;
    unsigned int v1006;
    unsigned char v1007;
    __int64 v1008;
    __int64 v1009;
    __int64 v1010;
    __int64 v1011;
    __int64 v1012;
    __int64 v1013;
    __int64 v1014;
    __int64 v1015;
    __int64 v1016;
    __int64 v1017;
    __int64 v1018;
    __int64 v1019;
    unsigned char v1020;
    unsigned char v1021;
    unsigned char t1;
    unsigned char t5;
    unsigned char t13;
    unsigned char t23;
    unsigned char t25;
    v1002 = (__int64)(*(__int64*)((char*)((__int64)(apBlock))));
    t1 = (unsigned char)((unsigned char)(v1002) & (unsigned char)1);
    if (t1 != (unsigned char)0) {
        if ((unsigned __int64)((__int64)(apBlock)) < (unsigned __int64)*(__int64*)((char*)((__int64)(self)) + 16)) goto LocalL;
        v1003 = (__int64)(*(__int64*)((char*)((__int64)(self)) + 32));
        if ((unsigned __int64)((__int64)(apBlock)) > (unsigned __int64)(v1003)) goto LocalL;
        v1004 = (__int64)(*(__int64*)((char*)((__int64)(apBlock)) + 8));
        v1005 = (__int64)(*(__int64*)((char*)((__int64)(self)) + 600));
        v1006 = (unsigned int)((unsigned char)(v1004));
        v1007 = (unsigned char)((unsigned char)(v1006) - (unsigned char)(v1005));
        t5 = (unsigned char)(v1007 & (unsigned char)15);
        if (t5 != (unsigned char)0) goto LocalL;
        if ((unsigned __int64)(v1004) < (unsigned __int64)(v1005)) goto LocalL;
        if ((unsigned __int64)(v1004) >= (unsigned __int64)*(__int64*)((char*)((__int64)(self)) + 40)) goto LocalL;
        v1008 = (__int64)(*(__int64*)((char*)(v1004)));
        v1009 = (__int64)(v1008 - (__int64)16);
        if (v1009 != (__int64)(apBlock)) goto LocalL;
        v1010 = (unsigned int)((int)(-4));
        v1011 = (__int64)(v1002 & v1010);
        v1012 = (__int64)(v1011 + (__int64)(apBlock));
        if ((unsigned __int64)(v1012) > (unsigned __int64)(v1003)) goto LocalL;
    } else {
        v1013 = (__int64)(*(__int64*)((char*)((__int64)(self)) + 16));
        if ((unsigned __int64)((__int64)(apBlock)) < (unsigned __int64)(v1013)) goto LocalL;
        v1014 = (__int64)(*(__int64*)((char*)((__int64)(self)) + 32));
        if ((unsigned __int64)((__int64)(apBlock)) > (unsigned __int64)(v1014)) goto LocalL;
        t13 = (unsigned char)((unsigned char)(v1002) & (unsigned char)3);
        if (t13 != (unsigned char)0) goto LocalL;
        if ((unsigned __int64)(v1002) < (unsigned __int64)24) goto LocalL;
        if ((unsigned __int64)(v1002) > (unsigned __int64)*(__int64*)((char*)((__int64)(self)) + 648)) goto LocalL;
        v1015 = (__int64)(*(__int64*)((char*)((__int64)(apBlock)) + 16));
        if ((unsigned __int64)(v1015) < (unsigned __int64)(v1013)) goto LocalL;
        if ((unsigned __int64)(v1015) > (unsigned __int64)(v1014)) goto LocalL;
        v1016 = (__int64)(*(__int64*)((char*)((__int64)(apBlock)) + 8));
        if ((unsigned __int64)(v1016) < (unsigned __int64)(v1013)) goto LocalL;
        if ((unsigned __int64)(v1016) > (unsigned __int64)(v1014)) goto LocalL;
        if ((__int64)*(__int64*)((char*)(v1015) + 8) != (__int64)(apBlock)) goto LocalL;
        if ((__int64)*(__int64*)((char*)(v1016) + 16) != (__int64)(apBlock)) goto LocalL;
        t23 = (unsigned char)((unsigned char)*(unsigned char*)((char*)(v1016)) & (unsigned char)1);
        if (t23 != (unsigned char)0) goto LocalL;
        t25 = (unsigned char)((unsigned char)*(unsigned char*)((char*)(v1015)) & (unsigned char)1);
        if (t25 != (unsigned char)0) goto LocalL;
        v1017 = (unsigned int)((int)(-4));
        v1018 = (__int64)(v1002 & v1017);
        v1019 = (__int64)(v1018 + (__int64)(apBlock));
        if ((unsigned __int64)(v1019) > (unsigned __int64)(v1014)) goto LocalL;
    }
    v1020 = (unsigned char)((unsigned char)1);
    return (unsigned char)(v1020);
    LocalL:;
    v1021 = (unsigned char)((unsigned char)0);
    return (unsigned char)(v1021);
}
}   // namespace ns_CompactingStore_Store_QBlockIsValid

// @f4 0x141b193c0  bscore/CompactingStore.cpp:383
namespace ns_CompactingStore_Store_QNextBlockIsValid {
// src: reasoned (a heap block: its size in the header word, the low two bits are flags)
struct BlockHeader
{
    uint32_t sizeAndFlags; // 0x00
};

// src: reasoned
struct Store
{
    bool CompactingStore_Store_QNextBlockIsValid(BlockHeader* block);
    bool CompactingStore_Store_QBlockIsValid(BlockHeader* block);

    uint8_t          unk00[0x20];
    BlockHeader* end; // 0x20
};

// Whether the block after this one is the end of the heap, or passes the check.
bool Store::CompactingStore_Store_QNextBlockIsValid(BlockHeader* apBlock)
{
    BlockHeader* next = reinterpret_cast<BlockHeader*>(reinterpret_cast<uint8_t*>(apBlock) + (apBlock->sizeAndFlags & ~3u));
    if (next == end || CompactingStore_Store_QBlockIsValid(next))
        return true;
    return false;
}
}   // namespace ns_CompactingStore_Store_QNextBlockIsValid

// @f4 0x141b19420  bscore/CompactingStore.cpp:1833
namespace ns_CompactingStore_Store_ValidateBlocks {


struct CompactingStoreBlockHeader {
    uint64_t size;
    uint64_t prev;
    uint64_t next;
};

struct CompactingStoreFreeBlock {
    uint64_t fields[3];
};

struct CompactingStoreStoreBlock {
    uint64_t fields[3];
};

struct CompactingStoreStore {
    IMemoryStoreBase base;
    BSNonReentrantSpinLock Lock;
    void* pAllocBase;
    void* pAllocEndMin;
    void* pAllocEnd;
    void* pStoreEnd;
    CompactingStoreBlockHeader* pLastBlock;
    CompactingStoreFreeBlock* pSmallFreeA[66];
    CompactingStoreFreeBlock* pCurrentFree;
    CompactingStoreFreeBlock* pNextMerge;
    CompactingStoreStoreBlock* pStoreBlockMin;
    CompactingStoreStoreBlock* pNextStoreBlock;
    CompactingStoreStoreBlock* pFreeStoreBlockList;
    uint32_t CurrentThread;
    uint32_t pad274;
    uint64_t uiAllocated;
    uint32_t uiNumAllocatedBlocks;
    uint32_t pad284;
    uint64_t uiFree;
    uint32_t uiNumFreeBlocks;
    uint32_t uiCompacted;
    uint32_t uiBatchDeallocateTlsSlot;
};

namespace CompactingStore {

class Store {
public:
    void ValidateBlocks() const;
};

}

extern const char str_invalid_block_0x_p_prev_0x_p[];

int BSprintf(const char* format, ...);

// src: PC_PDB_2019 0x141b19420
void CompactingStore::Store::ValidateBlocks() const
{
    const CompactingStoreStore* store = (const CompactingStoreStore*)this;

    CompactingStoreBlockHeader* current = (CompactingStoreBlockHeader*)store->pAllocBase;
    CompactingStoreBlockHeader* end = (CompactingStoreBlockHeader*)store->pAllocEnd;
    CompactingStoreBlockHeader* previous = 0;
    uint64_t alignMask = 0xfffffffcu;

    while (current < end) {
        uint64_t size = current->size;
        bool valid;

        if (size & 1) {
            uint64_t owner;
            uint64_t base;
            valid = current >= store->pAllocBase
                 && current <= store->pAllocEnd
                 && ((owner = (uint64_t)current->prev, base = (uint64_t)store->pStoreBlockMin),
                     (((uint8_t)(owner - base)) & 0xf) == 0)
                 && owner >= base
                 && owner < (uint64_t)store->pStoreEnd
                 && ((CompactingStoreBlockHeader*)owner)->size - 0x10 == (uint64_t)current
                 && (uint8_t*)current + (size & alignMask) <= store->pAllocEnd;
        }
        else {
            valid = current >= store->pAllocBase
                 && current <= store->pAllocEnd
                 && (size & 3) == 0
                 && size >= 0x18
                 && size <= store->uiFree
                 && current->next >= (uint64_t)store->pAllocBase
                 && current->next <= (uint64_t)store->pAllocEnd
                 && current->prev >= (uint64_t)store->pAllocBase
                 && current->prev <= (uint64_t)store->pAllocEnd
                 && ((CompactingStoreBlockHeader*)current->next)->prev == (uint64_t)current
                 && ((CompactingStoreBlockHeader*)current->prev)->next == (uint64_t)current
                 && (((CompactingStoreBlockHeader*)current->prev)->size & 1) == 0
                 && (((CompactingStoreBlockHeader*)current->next)->size & 1) == 0
                 && (uint8_t*)current + (size & alignMask) <= store->pAllocEnd;
        }

        if (!valid)
            BSprintf(str_invalid_block_0x_p_prev_0x_p, current, previous);

        size &= alignMask;
        previous = current;
        current = (CompactingStoreBlockHeader*)((uint8_t*)current + size);
    }
}
}   // namespace ns_CompactingStore_Store_ValidateBlocks

// @f4 0x141b19570  bscore/CompactingStore.cpp:1857
namespace ns_CompactingStore_BatchDeallocateOperation_ctor {
// src: PC_PDB_2019 0x141b19570


class CompactingStore;
class IMemoryTracker;

// The handle arena kept by a batch-deallocate operation.  Its fields form a
// small intrusive list headed by the node at offset eight.
class BatchDeallocateHandleArena : public BSTObjectArenaScrapAllocBase {
public:
    BatchDeallocateHandleArena()
        : node(nullptr),
          head(&node),
          tail(nullptr),
          field20(nullptr),
          field28(nullptr),
          field30(nullptr),
          count(0) {}

    void* node;         // +0x08
    void* head;         // +0x10
    void* tail;         // +0x18
    void* field20;      // +0x20
    void* field28;      // +0x28
    void* field30;      // +0x30
    uint32_t count;     // +0x38
};

class CompactingStore {
public:
    class BatchDeallocateOperation {
    public:
        BatchDeallocateOperation();  // src: PC_PDB_2019 0x141b19570

        BatchDeallocateHandleArena HandleArena;  // +0x00
        CompactingStore* pStore;                 // +0x40
        IMemoryTracker* pTrack;                  // +0x48
        bool bTrack;                             // +0x50
    };
};

CompactingStore::BatchDeallocateOperation::BatchDeallocateOperation()
    : HandleArena(), pStore(nullptr), pTrack(nullptr), bTrack(false) {}
}   // namespace ns_CompactingStore_BatchDeallocateOperation_ctor

// @f4 0x141b195c0  bscore/CompactingStore.cpp:1861
namespace ns_CompactingStore_BatchDeallocateOperation_dtor {
// Kernel32 thread-local slot store (the SDK headers are not part of this build).
extern "C" __declspec(dllimport) int __stdcall TlsSetValue(unsigned long index, void* value);

struct BatchDeallocateOperation;

// Registry of threads: the thread-local slot that points at the calling thread's record.
struct Store
{
    uint8_t unk000[0x298];
    unsigned long tlsSlot;  // 0x298
};

// Per-thread record linked to its registry.
struct BatchDeallocateOperation
{
    uint8_t unk00[0x40];
    Store* pStore;  // 0x40

    void CompactingStore_BatchDeallocateOperation_dtor();
};

void CompactingStore_Store_ProcessBatchDeallocate(Store* registry, BatchDeallocateOperation* record);
void BSTObjectArena_dtor_CompactingStore(BatchDeallocateOperation* record);

// Unregisters the record from its registry and clears the thread's slot, then finishes the teardown.
void BatchDeallocateOperation::CompactingStore_BatchDeallocateOperation_dtor()
{
    Store* owner = pStore;
    if (owner)
    {
        CompactingStore_Store_ProcessBatchDeallocate(owner, this);
        TlsSetValue(owner->tlsSlot, 0);
    }
    BSTObjectArena_dtor_CompactingStore(this);
}
}   // namespace ns_CompactingStore_BatchDeallocateOperation_dtor

// @f4 0x141b19660  bscore/CompactingStore.cpp:99
namespace ns_CompactingStore_ExecuteMove {
// src: PC_PDB_2019 0x141b19660
// Moves one compacting-store allocation. The size word carries flags in its low two bits; the block has a 16-byte
// header. Blocks with a move callback (flag 2) keep the callback pointer in their last 8 bytes: the callback moves the
// payload and the pointer is carried over to the new place. Plain blocks are moved with memmove_s.

namespace CompactingStore
{
    // src: RTTI (CompactingStore::MoveCallback)
    class MoveCallback
    {
    public:
        virtual void Move(void* apDest, void* apSrc, size_t auiSize) = 0;
        virtual ~MoveCallback();
    };

    void ExecuteMove(void* apDest, void* apSrc, unsigned __int64 auiSizeFlags);
}

void CompactingStore::ExecuteMove(void* apDest, void* apSrc, unsigned __int64 auiSizeFlags)
{
    size_t uiSize = (auiSizeFlags & ~3u) - 0x10;
    if (auiSizeFlags & 2)
    {
        size_t uiPayload = uiSize - 8;
        MoveCallback* pCallback = *(MoveCallback**)((char*)apSrc + uiPayload);
        pCallback->Move(apDest, apSrc, uiPayload);
        *(MoveCallback**)((char*)apDest + uiPayload) = pCallback;
    }
    else
    {
        memmove_s(apDest, uiSize, apSrc, uiSize);
    }
}
}   // namespace ns_CompactingStore_ExecuteMove

// @f4 0x141b196d0  bscore/BSTObjectArena.h:145
namespace ns_BSTObjectArena_ctor_CompactingStore {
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

void* BSTObjectArena_ctor_CompactingStore(void* apArg1)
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
}   // namespace ns_BSTObjectArena_ctor_CompactingStore

// @f4 0x141b197a0  bscore/BSTObjectArena.h:149
namespace ns_BSTObjectArena_dtor_CompactingStore {
extern "C" void BSTObjectArenaScrapAlloc_Deallocate(void* q, void* page);
extern "C" void BSTObjectArenaScrapAllocBase_dtor(void* q);

struct Item {
    void* ptr;

    ~Item() {
        ptr = NULL;
    }
};

struct Page {
    Item items[32];
    Page* next;
};

struct ChunkQueue {
    uint64_t unk00;
    Page* head;
    Page** tailNext;
    Page* tail;
    Page* freeList;
    Item* headPtr;
    Item* curItem;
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

    ~ChunkQueue();
};

// Clears queued pointer slots and frees all active and free-list pages.
// src: reasoned name
ChunkQueue::~ChunkQueue() {
    while (count != 0) {
        curItem->~Item();
        Page* cur = head;
        ++curItem;
        if (curItem >= &cur->items[32]) {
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
}   // namespace ns_BSTObjectArena_dtor_CompactingStore

// @f4 0x141b19970  bscore/CompactingStore.cpp:119
// Does nothing (an empty override or callback).
void CompactingStore_NoopMoveCallback_operator_call()
{
}

// @f4 0x141b19980
namespace ns_CompactingStore_HandleType_scalar_deleting_dtor {
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" void* MemoryManager_Instance_cbuffer;

struct HandleType {
    void* pStoreBlock;
};

extern "C" HandleType* CompactingStore_HandleType_scalar_deleting_dtor(HandleType* self, uint8_t flags)
{
    self->pStoreBlock = nullptr;
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2U) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, self, false);
    }
    return self;
}
}   // namespace ns_CompactingStore_HandleType_scalar_deleting_dtor

// @f4 0x141b199d0
namespace ns_CompactingStore_MoveCallback_scalar_deleting_dtor {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t CompactingStore_MoveCallback_vftable[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* CompactingStore_MoveCallback_scalar_deleting_dtor(void** self, uint32_t flags) {
    *self = CompactingStore_MoveCallback_vftable;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_CompactingStore_MoveCallback_scalar_deleting_dtor

// @f4 0x141b19a20
namespace ns_CompactingStore_NoopMoveCallback_scalar_deleting_dtor {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t CompactingStore_MoveCallback_vftable[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* CompactingStore_NoopMoveCallback_scalar_deleting_dtor(void** self, uint32_t flags) {
    *self = CompactingStore_MoveCallback_vftable;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_CompactingStore_NoopMoveCallback_scalar_deleting_dtor

// @f4 0x141b19a70
namespace ns_CompactingStore_Store_scalar_deleting_dtor {
extern "C" __declspec(dllimport) int __stdcall VirtualFree(void* address, size_t size, unsigned long freeType);
extern "C" __declspec(dllimport) int __stdcall TlsFree(unsigned long index);

struct MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

// The engine's heap, set up on first use.
inline MemoryManager* GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return &MemoryManager_Instance_cbuffer;
}

class StoreBase;
void IMemoryStoreBase_dtor(StoreBase* store) throw();

// The base of the store.  Its own destructor is out of line in the game; here it is the one call.
class __declspec(novtable) StoreBase {
public:
    virtual ~StoreBase() throw() { IMemoryStoreBase_dtor(this); }

    uint64_t unk08;
};

class CompactingStore {
public:
    // The memory store behind a compacting heap: one reserved address range and a thread-local slot.  src: RTTI
    class Store : public StoreBase {
    public:
        enum { ReleaseRange = 0x8000 };

        Store();

        // Gives back the address range and the thread-local slot.
        virtual ~Store() throw()
        {
            VirtualFree(range, 0, ReleaseRange);
            TlsFree(tlsIndex);
        }

        void operator delete(void* block) { MemoryManager_Deallocate(GetMemoryManager(), block, false); }

        void* range;
        uint64_t unk18;
        uint64_t unk20;
        uint64_t unk28;
        uint64_t unk30;
        uint64_t unk38;
        uint64_t unk40;
        uint64_t unk48;
        uint64_t unk50;
        uint64_t unk58;
        uint64_t unk60;
        uint64_t unk68;
        uint64_t unk70;
        uint64_t unk78;
        uint64_t unk80;
        uint64_t unk88;
        uint64_t unk90;
        uint64_t unk98;
        uint64_t unkA0;
        uint64_t unkA8;
        uint64_t unkB0;
        uint64_t unkB8;
        uint64_t unkC0;
        uint64_t unkC8;
        uint64_t unkD0;
        uint64_t unkD8;
        uint64_t unkE0;
        uint64_t unkE8;
        uint64_t unkF0;
        uint64_t unkF8;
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
        uint64_t unk1A0;
        uint64_t unk1A8;
        uint64_t unk1B0;
        uint64_t unk1B8;
        uint64_t unk1C0;
        uint64_t unk1C8;
        uint64_t unk1D0;
        uint64_t unk1D8;
        uint64_t unk1E0;
        uint64_t unk1E8;
        uint64_t unk1F0;
        uint64_t unk1F8;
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
        uint32_t tlsIndex;
    };
};

// The destructor above is virtual, so deleting a store goes through the function the compiler writes for it:
// destroy, then free when asked to.  That function is the one at this address.  Nothing else in this file uses the
// class, so the template below exists only to have the class's virtual functions emitted; it is not game code.
template <class Tag>
void EmitStore()
{
    CompactingStore::Store store;
}

template void EmitStore<int>();
}   // namespace ns_CompactingStore_Store_scalar_deleting_dtor

// @f4 0x141b19af0  bscore/BSTObjectArena.h:176
namespace ns_BSTObjectArena_Add_CompactingStore {
void** BSTObjectArena_Reserve_CompactingStore(PointerBlockPool* pool);

// Stores the pointer in a fresh slot and returns the slot's index.
uint32_t BSTObjectArena_Add_CompactingStore(PointerBlockPool* pool, void* const* arElem)
{
    void** slot = BSTObjectArena_Reserve_CompactingStore(pool);
    if (slot)
        *slot = *arElem;
    return pool->count - 1;
}
}   // namespace ns_BSTObjectArena_Add_CompactingStore

// @f4 0x141b19b80  bscore/BSTObjectArena.h:554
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
Cursor* BSTObjectArena_Begin_CompactingStore(Container* container, Cursor* result)
{
    *result = container->field_30 == container->field_28 ? EmptyCursor(container) : FilledCursor(container);
    return result;
}

// @f4 0x141b19bf0  bscore/BSTObjectArena.h:367
namespace ns_BSTObjectArena_Clear_CompactingStore {
extern "C" void BSTObjectArenaScrapAlloc_Deallocate(void* q, void* page);

struct Page {
    uint64_t items[32];
    Page* next;
};

struct ChunkQueue {
    uint64_t unk00;
    Page* head;
    Page** tailNext;
    Page* tail;
    Page* freeList;
    uint64_t* headPtr;
    uint64_t* curItem;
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

// Clears queued uint64 items and optionally releases active and free-list pages.
// src: reasoned name
void ChunkQueue::Clear(bool abFreeMemory) {
    while (count != 0) {
        *curItem = 0;
        Page* cur = head;
        ++curItem;
        if (curItem >= &cur->items[32]) {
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
}   // namespace ns_BSTObjectArena_Clear_CompactingStore

// @f4 0x141b19d40  bscore/BSTObjectArena.h:346
namespace ns_BSTObjectArena_ClearFront_CompactingStore {
extern "C" void BSTObjectArena_RemoveHeadPage_CompactingStore(void* self);

struct Cls {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t* unk30;
    uint32_t unk38;
};

extern "C" void BSTObjectArena_ClearFront_CompactingStore(Cls* self)
{
    *self->unk30 = 0;
    uint64_t limit = self->unk08 + 0x100;
    self->unk30 = self->unk30 + 1;
    if (self->unk30 >= reinterpret_cast<uint64_t*>(limit)) {
        BSTObjectArena_RemoveHeadPage_CompactingStore(self);
    }
    --self->unk38;
}
}   // namespace ns_BSTObjectArena_ClearFront_CompactingStore

// @f4 0x141b19e00  bscore/BSTObjectArena.h:105
void BSTObjectArenaScrapAlloc_Deallocate(NodeQueue* queue, QueueNode* node);

// Removes the head node; frees it, or keeps it on the free list for reuse.
void BSTObjectArena_RemoveHeadPage_CompactingStore(NodeQueue* queue, bool release)
{
	QueueNode* node = queue->head;
	QueueNode* next = node->next;
	if (node == queue->tail)
	{
		queue->tailLink = &queue->head;
		queue->unk28 = NULL;
		queue->cursor = NULL;
		queue->tail = NULL;
	}
	else
	{
		queue->cursor = next;
	}
	if (release)
	{
		BSTObjectArenaScrapAlloc_Deallocate(queue, node);
		queue->head = next;
	}
	else
	{
		node->next = queue->freeList;
		QueueNode* reused = queue->head;
		queue->head = next;
		queue->freeList = reused;
	}
}

// @f4 0x141b19e80  bscore/BSTObjectArena.h:72
namespace ns_BSTObjectArena_Reserve_CompactingStore {
void* BSTObjectArenaScrapAlloc_Allocate(BlockPool* pool, size_t size);

void** BSTObjectArena_Reserve_CompactingStore(BlockPool* pool)
{
    if (!pool->current || pool->cursor == pool->current->items + 32) {
        PoolBlock* block = pool->freeList;
        if (block) {
            pool->freeList = block->next;
        } else {
            block = (PoolBlock*)BSTObjectArenaScrapAlloc_Allocate(pool, sizeof(PoolBlock));
        }
        if (block) {
            block->next = 0;
            *pool->tailLink = block;
            pool->tailLink = &block->next;
        }
        pool->current = block;
        pool->cursor = block->items;
        if (!pool->first) {
            pool->first = block;
        }
    }
    void** slot = pool->cursor;
    ++pool->count;
    pool->cursor = slot + 1;
    return slot;
}
}   // namespace ns_BSTObjectArena_Reserve_CompactingStore

// @f4 0x142aece10  bscore/CompactingStore.cpp:122
namespace ns_init_CompactingStore_NoopMoveCallback_instance {
void atexit_CompactingStore_NoopMoveCallback_instance();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object CompactingStore_NoopMoveCallback_instance is statically initialised with the CompactingStore::NoopMoveCallback vtable)
// Registers the exit-time destructor of that CompactingStore::NoopMoveCallback object.
int RegisterExitDestructor_CompactingStore_NoopMoveCallback()
{
    return atexit_atonexit(atexit_CompactingStore_NoopMoveCallback_instance);
}
}   // namespace ns_init_CompactingStore_NoopMoveCallback_instance

// @f4 0x142aece20  bscore/CompactingStore.cpp:68
namespace ns_init_CompactingStore_NullAccessor {
void atexit_CompactingStore_NullAccessor();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_Generic_object is statically initialised with the std::_Generic_error_category vtable)
// Registers the exit-time destructor of that std::_Generic_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Generic_error_category()
{
    return atexit_atonexit(atexit_CompactingStore_NullAccessor);
}
}   // namespace ns_init_CompactingStore_NullAccessor

// @f4 0x142bfd3b0
namespace ns_atexit_CompactingStore_NoopMoveCallback_instance {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char CompactingStore_MoveCallback_vftable;
extern void* CompactingStore_NoopMoveCallback_instance;

void atexit_CompactingStore_NoopMoveCallback_instance()
{
    CompactingStore_NoopMoveCallback_instance = &CompactingStore_MoveCallback_vftable;
}
}   // namespace ns_atexit_CompactingStore_NoopMoveCallback_instance

// @f4 0x142bfd3c0
namespace ns_atexit_CompactingStore_NullAccessor {
struct Record { unsigned char unknown[8]; volatile long refs; };
extern Record* CompactingStore_NullAccessor;

void atexit_CompactingStore_NullAccessor()
{
    Record* object = CompactingStore_NullAccessor;
    if (object)
        _InterlockedDecrement(&object->refs);
}
}   // namespace ns_atexit_CompactingStore_NullAccessor
