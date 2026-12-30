// Functions of game/script/BGSGameVM in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <emmintrin.h>
#include "BSSpinLock.h"
#include <new>
#include <windows.h>
#include <cstdlib>
#include <stdint.h>
#include "BSTArray.h"
#include <stddef.h>
#include "shared/Container.h"
#include "shared/Cursor.h"
#include "shared/HashMap.h"
#include "shared/NodeQueue.h"
#include "shared/QueueNode.h"
#include "shared/ScatterEntry.h"
#include "shared/BSTMessageQueue.h"
#include "enums/BSContainer.h"

// @f4 0x1413838c0  bscore/BSTObjectArena.h:105
namespace ns_BSTObjectArena_RemoveHeadPage_Object {
void BSTObjectArenaScrapAlloc_Deallocate(NodeQueue* queue, QueueNode* node);

// Removes the head node; frees it, or keeps it on the free list for reuse.
void BSTObjectArena_RemoveHeadPage_Object(NodeQueue* queue, bool abFreeMemory)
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
	if (abFreeMemory)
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
}   // namespace ns_BSTObjectArena_RemoveHeadPage_Object

// @f4 0x141383940  bscore/BSTObjectArena.h:105
namespace ns_BSTObjectArena_RemoveHeadPage_ReadableStringTable {
extern "C" void BSTObjectArenaScrapAlloc_Deallocate(void* queue, void* page);

struct Page {
    uint8_t items[0x1010];
    Page* next;
};

struct ChunkQueue {
    uint64_t unk00;
    Page* head;
    Page** tailNext;
    Page* tail;
    Page* freeList;
    uint8_t* headPtr;
    uint8_t* curItem;
    uint32_t count;
};

// src: reasoned name
void PopFrontPage(ChunkQueue* queue, bool abFreeMemory) {
    Page* cur = queue->head;
    Page* next = cur->next;
    if (cur == queue->tail) {
        queue->tailNext = &queue->head;
        queue->headPtr = 0;
        queue->curItem = 0;
        queue->tail = 0;
    } else {
        queue->curItem = next->items;
    }
    if (abFreeMemory) {
        BSTObjectArenaScrapAlloc_Deallocate(queue, cur);
    } else {
        cur->next = queue->freeList;
        queue->freeList = queue->head;
    }
    queue->head = next;
}
}   // namespace ns_BSTObjectArena_RemoveHeadPage_ReadableStringTable

// @f4 0x1413839c0  bscore/BSTScatterTable.h:1159
namespace ns_BSTScatterTableBase_RemoveImpl_ErrorLogger {
void BSCRC32_GenerateCRC_uint64(uint32_t* a_hash, void* a_key, uint32_t a_seed);
bool BSTScatterTableKernel_ConditionalRemoveAt_ErrorLogger(HashMap* a_map, void* a_entries, uint32_t a_hash, void** a_key, bool* a_result);

bool BSTScatterTableBase_RemoveImpl_ErrorLogger(HashMap* a_map, void** aKey)
{
	uint32_t hash;
	bool result;
	BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
	return BSTScatterTableKernel_ConditionalRemoveAt_ErrorLogger(a_map, a_map->entries, hash, aKey, &result);
}
}   // namespace ns_BSTScatterTableBase_RemoveImpl_ErrorLogger

// @f4 0x141383a10  bscore/BSTObjectArena.h:72
namespace ns_BSTObjectArena_Reserve_Object {
// A block of 32 eight-byte slots followed by the link to the next block.
struct SlotBlock
{
    uint64_t slots[32];
    SlotBlock* next;  // 0x100
};

// Grows in fixed blocks; freed blocks are kept on a list for reuse.
struct SlotAllocator
{
    uint8_t unk00[0x10];
    SlotBlock** tailLink;    // 0x10
    SlotBlock* current;      // 0x18
    SlotBlock* freeBlocks;   // 0x20
    uint64_t* cursor;        // 0x28
    SlotBlock* firstBlock;   // 0x30
    uint32_t count;          // 0x38

    uint64_t* BSTObjectArena_Reserve_Object();
};

SlotBlock* BSTObjectArenaScrapAlloc_Allocate(SlotAllocator* allocator, size_t size);

// Hands out the next slot, starting a new (reused or freshly allocated) block when the current one is full.
uint64_t* SlotAllocator::BSTObjectArena_Reserve_Object()
{
    if (!current || cursor == current->slots + 32)
    {
        SlotBlock* block = freeBlocks;
        if (block)
            freeBlocks = block->next;
        else
            block = BSTObjectArenaScrapAlloc_Allocate(this, sizeof(SlotBlock));
        if (block)
        {
            block->next = 0;
            *tailLink = block;
            tailLink = &block->next;
        }
        current = block;
        cursor = block->slots;
        if (!firstBlock)
            firstBlock = block;
    }
    uint64_t* slot = cursor;
    ++count;
    cursor = slot + 1;
    return slot;
}
}   // namespace ns_BSTObjectArena_Reserve_Object

// @f4 0x141383ab0  bscore/BSTScatterTable.h:370
namespace ns_BSTScatterTableKernel_SetAt_BSFixedString_BSScript_ErrorLogger_BSTScatterTableHeapAllocator {
struct ScatterTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    ScatterEntry* chainEnd;
};

extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_BSScript_ErrorLogger(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_uint64(uint32_t* result, uint64_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool BSTScatterTableKernel_SetAt_BSFixedString_BSScript_ErrorLogger_BSTScatterTableHeapAllocator(ScatterTable* table, ScatterEntry* entries, uint32_t auiHashValue, const ScatterEntry* apEntry)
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
            ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_BSScript_ErrorLogger(table, entries);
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
}   // namespace ns_BSTScatterTableKernel_SetAt_BSFixedString_BSScript_ErrorLogger_BSTScatterTableHeapAllocator

// @f4 0x141383c00  bscore/BSTScatterTable.h:1077
namespace ns_BSTScatterTableBase_SetAtImpl_BSFixedString_BSScript_ErrorLogger_BSTScatterTableHeapAllocator {
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_BSFixedString_BSScript_ErrorLogger_NoOpPreviousValueFunctor(HashMap* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash_BSScript_ErrorLogger(HashMap* map);

void BSTScatterTableBase_SetAtImpl_BSFixedString_BSScript_ErrorLogger_BSTScatterTableHeapAllocator(HashMap* map, void** aKey, void** aValue)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_BSFixedString_BSScript_ErrorLogger_NoOpPreviousValueFunctor(map, map->entries, keyHash, aKey, aValue, &result))
        BSTScatterTableBase_Rehash_BSScript_ErrorLogger(map);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSFixedString_BSScript_ErrorLogger_BSTScatterTableHeapAllocator

// @f4 0x141383cc0  game/script/BGSGameVM.cpp:246
namespace ns_BaseCallbackAdapter_StartMultiDispatch {
struct SpinLockGuard {
    explicit SpinLockGuard(BSSpinLock* spinLock) : target(spinLock) { target->Lock(); }
    ~SpinLockGuard() { if (target) target->Unlock(); }
    BSSpinLock* target;
};


void BaseCallbackAdapter_StartMultiDispatch(int64_t self)
{
  uint32_t *value1;

  value1 = (uint32_t *)(self + 0x10);
  SpinLockGuard guard((BSSpinLock *)(value1));
  *(int *)(self + 0x18) = *(int *)(self + 0x18) + 1;

  return;
}
}   // namespace ns_BaseCallbackAdapter_StartMultiDispatch

// @f4 0x141383e10  game/script/BGSGameVM.cpp:200
namespace ns_ScriptFoundCallback_SwapScriptSet {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name) throw();     // BSSpinLock::Lock

// Holds the spin lock for its scope.
struct BSAutoLock
{
    explicit BSAutoLock(BSSpinLock* lock) throw() : lock(lock) { BSSpinLock_Lock(lock, 0); }
    ~BSAutoLock() throw()
    {
        if (lock)
        {
            uint32_t expected = lock->lockCount;
            uint32_t count = expected - 1;
            if (count == 0)
            {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, count, expected);
            }
            else
            {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

    BSSpinLock* lock;
};

struct Data
{
    uint32_t pad00;
    uint32_t a;                 // 0x04
    uint32_t b;                 // 0x08
    uint32_t c;                 // 0x0c
    uint64_t d;                 // 0x10
    uint64_t pad18;
    uint64_t e;                 // 0x20
};

struct Other
{
    uint64_t pad00;
    Data data;        // 0x08
};

template <class T>
static inline void Swap(T& x, T& y)
{
    T tmp = y;
    y = x;
    x = tmp;
}

struct ScriptFoundCallback
{
    uint64_t pad00;
    BSSpinLock lock;            // 0x08
    char pad10[0x18 - 0x10];
    Data data;        // 0x18

    void ScriptFoundCallback_SwapScriptSet(Other* other);
};

void ScriptFoundCallback::ScriptFoundCallback_SwapScriptSet(Other* arkFoundScripts)
{
    BSAutoLock guard(&lock);
    Data* o = arkFoundScripts ? &arkFoundScripts->data : 0;
    Swap(data.a, o->a);
    Swap(data.b, o->b);
    Swap(data.c, o->c);
    Swap(data.d, o->d);
    Swap(data.e, o->e);
}
}   // namespace ns_ScriptFoundCallback_SwapScriptSet

// @f4 0x141383ef0  bssystem/BSTMessageQueue.h:160
namespace ns_BSTCommonMessageQueue_TryPop {
namespace GameScript {
class DelayFunctor;
}

struct BSTSmartPointerIntrusiveRefCount;

template <class T, class RefManager>
class BSTSmartPointer {
public:
    T* pPtr;
};


template <class T>
class BSTCommonMessageQueue : public BSTMessageQueue<T> {
public:
    virtual bool Push(const T& aMessage);
    virtual bool TryPush(const T& aMessage);
    virtual bool Pop(T& aMessage);
    virtual bool TryPop(T& aMessage);
    virtual bool DoTryPush(const T& aMessage) = 0;
    virtual bool DoTryPop(T& aMessage) = 0;

    uint32_t uiLock;
};

// src: PC_PDB_2019 0x141383ef0
template <class T>
bool BSTCommonMessageQueue<T>::TryPop(T& aMessage)
{
    bool result = false;
    bool acquired = _InterlockedCompareExchange((long*)&uiLock, 1, 0) == 0;
    if (acquired) {
        _mm_mfence();
        result = DoTryPop(aMessage);
        _mm_mfence();
        _InterlockedCompareExchange((long*)&uiLock, 0, 1);
    }
    return result;
}

template bool BSTCommonMessageQueue<BSTSmartPointer<GameScript::DelayFunctor, BSTSmartPointerIntrusiveRefCount> >::TryPop(
    BSTSmartPointer<GameScript::DelayFunctor, BSTSmartPointerIntrusiveRefCount>& aMessage);
}   // namespace ns_BSTCommonMessageQueue_TryPop

// @f4 0x141383f50  bssystem/BSTMessageQueue.h:142
namespace ns_BSTCommonMessageQueue_TryPush {
struct BSTSmartPointerIntrusiveRefCount;

template <class T, class RefCount = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
    T* pPtr;
};

namespace GameScript {
class DelayFunctor;
}


template <class T>
class BSTCommonMessageQueue : public BSTMessageQueue<T> {
public:
    virtual bool TryPush(const T& aMessage);

protected:
    virtual bool PushImpl(const T& aMessage);

private:
    bool TryLock() {
        const bool acquired = _InterlockedCompareExchange(&uiLock, 1, 0) == 0;
        if (acquired) {
            _mm_mfence();
        }
        return acquired;
    }

    void Unlock() {
        _mm_mfence();
        _InterlockedCompareExchange(&uiLock, 0, 1);
    }

    unsigned int uiLock;
};

typedef BSTSmartPointer<GameScript::DelayFunctor> DelayFunctorPtr;

// src: PC_PDB_2019 0x141383f50
template <>
bool BSTCommonMessageQueue<DelayFunctorPtr>::TryPush(const DelayFunctorPtr& aMessage) {
    bool pushed = false;
    if (TryLock()) {
        pushed = PushImpl(aMessage);
        Unlock();
    }
    return pushed;
}
}   // namespace ns_BSTCommonMessageQueue_TryPush

// @f4 0x141383fc0  game/script/BGSGameScriptObjectBindPolicy.h:98
namespace ns_GameScript_ObjectBindPolicy_WriteExtraInfo {
// Does nothing (an empty override or callback).
void GameScript_ObjectBindPolicy_WriteExtraInfo()
{
}
}   // namespace ns_GameScript_ObjectBindPolicy_WriteExtraInfo

// @f4 0x141383fd0  VC/functional:239
namespace ns_std_Func_impl_Copy_lambda_6d02d13e {
// vtable of the _Func_impl for this lambda
extern const void* const std_Func_impl_vftable_lambda_6d02d13e;

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

void MemoryManager_UpdateInitState(void* pool, int* initState);
void* MemoryManager_GetThreadScrapHeap(void* pool);
void* ScrapHeap_Allocate(void* scrapHeap, size_t size, size_t alignment);

// The thread scrap-heap STL allocator the function object was built with.
struct ThreadScrapSTLAllocator {
    ThreadScrapSTLAllocator() : unused(0) {}
    void* allocate(size_t size)
    {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return ScrapHeap_Allocate(MemoryManager_GetThreadScrapHeap(MemoryManager_Instance_cbuffer), size, 8);
    }
    volatile uint32_t unused;
};

// The stored function object: the vtable followed by the lambda's one capture.
struct ScriptArrayCallbackImpl1 {
    const void* vtable;
    void* capture0;
    ThreadScrapSTLAllocator allocator;
};

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_6d02d13e57cb3dd99fefd56472403b09>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Copy): copies the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl1* ThreadScrapFunction_6d02d13e_Copy(const ScriptArrayCallbackImpl1* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl1* copy = static_cast<ScriptArrayCallbackImpl1*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl1*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl1)));
    }
    if (copy) {
        copy->vtable = &std_Func_impl_vftable_lambda_6d02d13e;
        copy->capture0 = impl->capture0;
    }
    return copy;
}
}   // namespace ns_std_Func_impl_Copy_lambda_6d02d13e

// @f4 0x141384050  VC/functional:239
namespace ns_std_Func_impl_Copy_lambda_f3f42e8e {
// vtable of the _Func_impl for this lambda
extern const void* const std_Func_impl_vftable_lambda_f3f42e8e;

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

void MemoryManager_UpdateInitState(void* pool, int* initState);
void* MemoryManager_GetThreadScrapHeap(void* pool);
void* ScrapHeap_Allocate(void* scrapHeap, size_t size, size_t alignment);

// The thread scrap-heap STL allocator the function object was built with.
struct ThreadScrapSTLAllocator {
    ThreadScrapSTLAllocator() : unused(0) {}
    void* allocate(size_t size)
    {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return ScrapHeap_Allocate(MemoryManager_GetThreadScrapHeap(MemoryManager_Instance_cbuffer), size, 8);
    }
    volatile uint32_t unused;
};

// The stored function object: the vtable followed by the lambda's one capture.
struct ScriptArrayCallbackImpl1 {
    const void* vtable;
    void* capture0;
    ThreadScrapSTLAllocator allocator;
};

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_f3f42e8ea05bba59e9218dd3bb61c98d>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Copy): copies the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl1* ThreadScrapFunction_f3f42e8e_Copy(const ScriptArrayCallbackImpl1* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl1* copy = static_cast<ScriptArrayCallbackImpl1*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl1*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl1)));
    }
    if (copy) {
        copy->vtable = &std_Func_impl_vftable_lambda_f3f42e8e;
        copy->capture0 = impl->capture0;
    }
    return copy;
}
}   // namespace ns_std_Func_impl_Copy_lambda_f3f42e8e

// @f4 0x1413840e0  VC/Memory:1442
namespace ns_std_unique_ptr_Delete_ReadableStringTable {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];

void BSTObjectArena_dtor_ReadableStringTable(void*);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void std_unique_ptr_Delete_BSScript(void* apArg1)
{
    void* arg1 = *(void**)apArg1;
    if (arg1 != 0)
    {
        BSTObjectArena_dtor_ReadableStringTable(arg1);
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, arg1, 0);
    }
}
}   // namespace ns_std_unique_ptr_Delete_ReadableStringTable

// @f4 0x141384150  VC/functional:239
namespace ns_std_Func_impl_Delete_this_lambda_6d02d13e {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_6d02d13e...>, BSTThreadScrapSTLAllocator<void>, ...>,
// virtual slot 4: _Delete_this (VS2012 <functional>: destroy through the virtual destructor, then hand
// the block back to the thread scrap heap).

extern int MemoryManager_Instance_uiinitFence;           // MemoryManager singleton init state
extern char MemoryManager_Instance_cbuffer;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void* MemoryManager_GetThreadScrapHeap(void* manager);
void ScrapHeap_Deallocate(void* heap, void* block);

struct BSTThreadScrapSTLAllocator
{
    BSTThreadScrapSTLAllocator() : state(0) {}
    BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator&) {}
    ~BSTThreadScrapSTLAllocator() {}
    template <class T> void destroy(T* object) { object->~T(); }
    void deallocate(void* block, size_t)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        ScrapHeap_Deallocate(MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer), block);
    }
    int state;   // set by the default constructor; copies leave it unset
};

struct Lambda6d02d13eFuncImpl
{
    virtual Lambda6d02d13eFuncImpl* _Copy(void* where) = 0;
    virtual Lambda6d02d13eFuncImpl* _Move(void* where) = 0;
    virtual int _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~Lambda6d02d13eFuncImpl() {}

    void* callee;
    BSTThreadScrapSTLAllocator allocator;
};

void Lambda6d02d13eFuncImpl::_Delete_this(bool _Deallocate)
{
    BSTThreadScrapSTLAllocator al = allocator;
    al.destroy(this);
    if (_Deallocate)
        al.deallocate(this, 1);
}
}   // namespace ns_std_Func_impl_Delete_this_lambda_6d02d13e

// @f4 0x1413841b0  VC/functional:239
namespace ns_std_Func_impl_Delete_this_lambda_f3f42e8e {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_f3f42e8e...>, BSTThreadScrapSTLAllocator<void>, ...>,
// virtual slot 4: _Delete_this (VS2012 <functional>: destroy through the virtual destructor, then hand
// the block back to the thread scrap heap).

extern int MemoryManager_Instance_uiinitFence;           // MemoryManager singleton init state
extern char MemoryManager_Instance_cbuffer;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void* MemoryManager_GetThreadScrapHeap(void* manager);
void ScrapHeap_Deallocate(void* heap, void* block);

struct BSTThreadScrapSTLAllocator
{
    BSTThreadScrapSTLAllocator() : state(0) {}
    BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator&) {}
    ~BSTThreadScrapSTLAllocator() {}
    template <class T> void destroy(T* object) { object->~T(); }
    void deallocate(void* block, size_t)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        ScrapHeap_Deallocate(MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer), block);
    }
    int state;   // set by the default constructor; copies leave it unset
};

struct Lambdaf3f42e8eFuncImpl
{
    virtual Lambdaf3f42e8eFuncImpl* _Copy(void* where) = 0;
    virtual Lambdaf3f42e8eFuncImpl* _Move(void* where) = 0;
    virtual int _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~Lambdaf3f42e8eFuncImpl() {}

    void* callee;
    BSTThreadScrapSTLAllocator allocator;
};

void Lambdaf3f42e8eFuncImpl::_Delete_this(bool _Deallocate)
{
    BSTThreadScrapSTLAllocator al = allocator;
    al.destroy(this);
    if (_Deallocate)
        al.deallocate(this, 1);
}
}   // namespace ns_std_Func_impl_Delete_this_lambda_f3f42e8e

// @f4 0x141384210  VC/functional:239
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void BGSGameVM_lambda_6d02d13e_operator_call(void*);

void std_Func_impl_Do_call_lambda_6d02d13e(Object* apArg1)
{
    BGSGameVM_lambda_6d02d13e_operator_call(&apArg1->m8);
}

// @f4 0x141384220  VC/functional:239
namespace ns_std_Func_impl_Do_call_lambda_f3f42e8e {
char* BSTObjectArena_Reserve_Object(char*);
void BSScript_Object_IncRef(char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t std_Func_impl_Do_call_lambda_f3f42e8e(char* self, char* _V0)
{
    char* value1 = *reinterpret_cast<char**>((self + 0x8));
    char* value2 = *reinterpret_cast<char**>(_V0);
    char* result3 = BSTObjectArena_Reserve_Object(value1);
    if (result3 != 0) {
        *reinterpret_cast<char**>(result3) = value2;
        if (value2 != 0) {
            BSScript_Object_IncRef(value2);
        }
    }
    return BSContainer::Continue;
}
}   // namespace ns_std_Func_impl_Do_call_lambda_f3f42e8e

// @f4 0x1413842b0  VC/functional:239
namespace ns_std_Func_impl_Get_lambda_6d02d13e {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get_lambda_6d02d13e(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_std_Func_impl_Get_lambda_6d02d13e

// @f4 0x1413842c0  VC/functional:239
namespace ns_std_Func_impl_Get_lambda_f3f42e8e {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get_lambda_f3f42e8e(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_std_Func_impl_Get_lambda_f3f42e8e

// @f4 0x1413842d0  VC/functional:239
namespace ns_std_Func_impl_Move_lambda_6d02d13e {
// vtable of the _Func_impl for this lambda
extern const void* const std_Func_impl_vftable_lambda_6d02d13e;

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

void MemoryManager_UpdateInitState(void* pool, int* initState);
void* MemoryManager_GetThreadScrapHeap(void* pool);
void* ScrapHeap_Allocate(void* scrapHeap, size_t size, size_t alignment);

// The thread scrap-heap STL allocator the function object was built with.
struct ThreadScrapSTLAllocator {
    ThreadScrapSTLAllocator() : unused(0) {}
    void* allocate(size_t size)
    {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return ScrapHeap_Allocate(MemoryManager_GetThreadScrapHeap(MemoryManager_Instance_cbuffer), size, 8);
    }
    volatile uint32_t unused;
};

// The stored function object: the vtable followed by the lambda's one capture.
struct ScriptArrayCallbackImpl1 {
    const void* vtable;
    void* capture0;
    ThreadScrapSTLAllocator allocator;
};

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_6d02d13e57cb3dd99fefd56472403b09>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Move): moves the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl1* ThreadScrapFunction_6d02d13e_Move(const ScriptArrayCallbackImpl1* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl1* copy = static_cast<ScriptArrayCallbackImpl1*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl1*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl1)));
    }
    if (copy) {
        copy->vtable = &std_Func_impl_vftable_lambda_6d02d13e;
        copy->capture0 = impl->capture0;
    }
    return copy;
}
}   // namespace ns_std_Func_impl_Move_lambda_6d02d13e

// @f4 0x141384350  VC/functional:239
namespace ns_std_Func_impl_Move_lambda_f3f42e8e {
// vtable of the _Func_impl for this lambda
extern const void* const std_Func_impl_vftable_lambda_f3f42e8e;

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

void MemoryManager_UpdateInitState(void* pool, int* initState);
void* MemoryManager_GetThreadScrapHeap(void* pool);
void* ScrapHeap_Allocate(void* scrapHeap, size_t size, size_t alignment);

// The thread scrap-heap STL allocator the function object was built with.
struct ThreadScrapSTLAllocator {
    ThreadScrapSTLAllocator() : unused(0) {}
    void* allocate(size_t size)
    {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return ScrapHeap_Allocate(MemoryManager_GetThreadScrapHeap(MemoryManager_Instance_cbuffer), size, 8);
    }
    volatile uint32_t unused;
};

// The stored function object: the vtable followed by the lambda's one capture.
struct ScriptArrayCallbackImpl1 {
    const void* vtable;
    void* capture0;
    ThreadScrapSTLAllocator allocator;
};

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_f3f42e8ea05bba59e9218dd3bb61c98d>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Move): moves the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl1* ThreadScrapFunction_f3f42e8e_Move(const ScriptArrayCallbackImpl1* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl1* copy = static_cast<ScriptArrayCallbackImpl1*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl1*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl1)));
    }
    if (copy) {
        copy->vtable = &std_Func_impl_vftable_lambda_f3f42e8e;
        copy->capture0 = impl->capture0;
    }
    return copy;
}
}   // namespace ns_std_Func_impl_Move_lambda_f3f42e8e

// @f4 0x1413843d0  VC/functional:239
// src: reasoned name

extern unsigned char lambda_6d02d13e_RTTI_Type_Descriptor[];

void* std_Func_impl_Target_type_lambda_6d02d13e()
{
    return lambda_6d02d13e_RTTI_Type_Descriptor;
}

// @f4 0x1413843e0  VC/functional:239
namespace ns_std_Func_impl_Target_type_lambda_f3f42e8e {
// src: reasoned name

extern unsigned char lambda_f3f42e8e_RTTI_Type_Descriptor[];

void* std_Func_impl_Target_type_lambda_f3f42e8e()
{
    return lambda_f3f42e8e_RTTI_Type_Descriptor;
}
}   // namespace ns_std_Func_impl_Target_type_lambda_f3f42e8e

// @f4 0x1413843f0  bscore/bstscrapstlallocator.h:105
namespace ns_BSTThreadScrapSTLAllocator_allocate_lambda_6d02d13e {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void* ScrapHeap_Allocate(ScrapHeap* heap, size_t bytes, uint32_t alignment);

void* BSTThreadScrapSTLAllocator_allocate_lambda_6d02d13e(ScrapAllocator*, size_t aiCount)
{
    const size_t bytes = aiCount * 24;
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    return ScrapHeap_Allocate(heap, bytes, 8);
}
}   // namespace ns_BSTThreadScrapSTLAllocator_allocate_lambda_6d02d13e

// @f4 0x141384440  bscore/bstscrapstlallocator.h:105
namespace ns_BSTThreadScrapSTLAllocator_allocate_lambda_f3f42e8e {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void* ScrapHeap_Allocate(ScrapHeap* heap, size_t bytes, uint32_t alignment);

void* BSTThreadScrapSTLAllocator_allocate_lambda_f3f42e8e(ScrapAllocator*, size_t aiCount)
{
    const size_t bytes = aiCount * 24;
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    return ScrapHeap_Allocate(heap, bytes, 8);
}
}   // namespace ns_BSTThreadScrapSTLAllocator_allocate_lambda_f3f42e8e

// @f4 0x1413844b0  bscore/BSTObjectArena.h:555
namespace ns_BSTObjectArena_begin_Object {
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
Cursor* BSTObjectArena_begin_BSScript(Container* container, Cursor* result)
{
    *result = container->field_30 == container->field_28 ? EmptyCursor(container) : FilledCursor(container);
    return result;
}
}   // namespace ns_BSTObjectArena_begin_Object

// @f4 0x141384520  bscore/bstscrapstlallocator.h:114
namespace ns_BSTThreadScrapSTLAllocator_deallocate_lambda_6d02d13e {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void ScrapHeap_Deallocate(ScrapHeap* heap, void* block);

void BSTThreadScrapSTLAllocator_deallocate_lambda_6d02d13e(ScrapAllocator*, void* apPointer)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    ScrapHeap_Deallocate(heap, apPointer);
}
}   // namespace ns_BSTThreadScrapSTLAllocator_deallocate_lambda_6d02d13e

// @f4 0x141384570  bscore/bstscrapstlallocator.h:114
namespace ns_BSTThreadScrapSTLAllocator_deallocate_lambda_f3f42e8e {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void ScrapHeap_Deallocate(ScrapHeap* heap, void* block);

void BSTThreadScrapSTLAllocator_deallocate_lambda_f3f42e8e(ScrapAllocator*, void* apPointer)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    ScrapHeap_Deallocate(heap, apPointer);
}
}   // namespace ns_BSTThreadScrapSTLAllocator_deallocate_lambda_f3f42e8e

// @f4 0x1413846a0  VC/Memory:1432
struct Deletable
{
	virtual void* Dtor(unsigned int auiFlags);
};

void std_unique_ptr_reset_BaseCallbackAdapter(Deletable** apThis, Deletable* apObject)
{
	if (apObject != *apThis)
	{
		if (*apThis)
			(*apThis)->Dtor(1);
		*apThis = apObject;
	}
}

// @f4 0x142ad5340  bsmain/bspointerhandlemanager.h:615
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSGameVM {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSGameVM();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSGameVM() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSGameVM);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSGameVM

// @f4 0x142ad5370  bsmain/bspointerhandlemanager.h:614
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_BGSGameVM {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_BGSGameVM()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_BGSGameVM

// @f4 0x142ad5380  bscore/bstsingleton.h:138
extern float Scaleform_Render_Matrix3x4_float_Identity[3][4];

// src: reasoned name (static initializer: zero a global 3x4 float matrix, then set its diagonal to 1)
void InitIdentityMatrix()
{
    for (int row = 0; row < 3; ++row)
        for (int col = 0; col < 4; ++col)
            Scaleform_Render_Matrix3x4_float_Identity[row][col] = 0.0f;
    Scaleform_Render_Matrix3x4_float_Identity[0][0] = 1.0f;
    Scaleform_Render_Matrix3x4_float_Identity[1][1] = 1.0f;
    Scaleform_Render_Matrix3x4_float_Identity[2][2] = 1.0f;
}

// @f4 0x142ad53d0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSGameVM {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSGameVM();

void init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSGameVM()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSGameVM);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSGameVM

// @f4 0x142ad53e0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BGSGameVM {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BGSGameVM();

void init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BGSGameVM()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BGSGameVM);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BGSGameVM

// @f4 0x142ad53f0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSGameVM {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSGameVM();

void init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSGameVM()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSGameVM);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSGameVM

// @f4 0x142ad5400  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BGSGameVM {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BGSGameVM();

void init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BGSGameVM()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BGSGameVM);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BGSGameVM

// @f4 0x142ad5410  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSGameVM {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSGameVM();

void init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSGameVM()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSGameVM);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSGameVM

// @f4 0x142ad5420  bscore/bscoremath.h:47
namespace ns_init_DEG_15_BGSGameVM {
extern float DEG_1_BGSGameVM;
extern float DEG_15_BGSGameVM;

// Derives one global setting from another at startup.
void init_DEG_15_BGSGameVM()
{
    DEG_15_BGSGameVM = DEG_1_BGSGameVM * 15.0f;
}
}   // namespace ns_init_DEG_15_BGSGameVM

// @f4 0x142ad5440  bscore/bscoremath.h:44
namespace ns_init_DEG_1_BGSGameVM {
extern float DEG_TO_RAD_BGSGameVM;
extern float DEG_1_BGSGameVM;

void init_DEG_1_BGSGameVM()
{
    DEG_1_BGSGameVM = DEG_TO_RAD_BGSGameVM;
}
}   // namespace ns_init_DEG_1_BGSGameVM

// @f4 0x142ad5460  bsanimation/BSSubGraphDataTypes.h:71
namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_BGSGameVM {
extern unsigned char EmptyIdentifierSC_BGSGameVM[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_BGSGameVM()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_BGSGameVM, 0);
}
}   // namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_BGSGameVM

// @f4 0x142ad5470  game/script/BGSGameVM.cpp:166
extern unsigned char ScriptExtIDC[];
void BSResource_ID_ctor_char_BSResourceID(void*, const char*);

void init_ScriptExtIDC()
{
    BSResource_ID_ctor_char_BSResourceID(ScriptExtIDC, ".pex");
}

// @f4 0x142ad55b0  bshavok/bhkconvert.h:58
namespace ns_init_bhkConvert_fBS2HkScaleSC_BGSGameVM {
extern float fHk2BSScaleSC_BGSGameVM;
extern float fBS2HkScaleSC_BGSGameVM;

// Derives one global setting from another at startup.
void init_bhkConvert_fBS2HkScaleSC_BGSGameVM()
{
    fBS2HkScaleSC_BGSGameVM = 1.0f / fHk2BSScaleSC_BGSGameVM;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_BGSGameVM

// @f4 0x142ad55d0  bspathfinding/MovementDefines.h:247
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_BGSGameVM {
extern float DEG_15_BGSGameVM;
extern float fMaxAngleToConsiderForwardC_BGSGameVM;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_BGSGameVM()
{
    fMaxAngleToConsiderForwardC_BGSGameVM = DEG_15_BGSGameVM;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_BGSGameVM

// @f4 0x142ad55f0  bspathfinding/MovementDefines.h:205
namespace ns_init_Movement_Constants_fSmallAngleS_BGSGameVM {
extern float DEG_1_BGSGameVM;
extern float fSmallAngleS_BGSGameVM;

void init_Movement_Constants_fSmallAngleS_BGSGameVM()
{
    fSmallAngleS_BGSGameVM = DEG_1_BGSGameVM;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_BGSGameVM

// @f4 0x142ad5610  bspathfinding/MovementDefines.h:208
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_BGSGameVM {
extern float DEG_1_BGSGameVM;
extern float fSmallAngleSpeedS_BGSGameVM;

void init_Movement_Constants_fSmallAngleSpeedS_BGSGameVM()
{
    fSmallAngleSpeedS_BGSGameVM = DEG_1_BGSGameVM;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_BGSGameVM

// @f4 0x142ad5900  bsscript/bsscriptconstants.h:46
namespace ns_init_BSScript_Constants_sBaseObjectNameC_BGSGameVM {
class BSFixedString;
extern BSFixedString sBaseObjectNameC_BGSGameVM;

void BSFixedString_ctor_char(BSFixedString* string, const char* value);
void atexit_BSScript_Constants_sBaseObjectNameC_BGSGameVM();
int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sBaseObjectNameC_BGSGameVM()
{
    BSFixedString_ctor_char(&sBaseObjectNameC_BGSGameVM, "ScriptObject");
    atexit_atonexit(atexit_BSScript_Constants_sBaseObjectNameC_BGSGameVM);
}
}   // namespace ns_init_BSScript_Constants_sBaseObjectNameC_BGSGameVM

// @f4 0x142ad5930  bsscript/bsscriptconstants.h:42
namespace ns_init_BSScript_Constants_sEmptyStateNameC_BGSGameVM {
extern unsigned char str_empty[];
extern unsigned char sEmptyStateNameC_BGSGameVM[];
void BSFixedString_ctor_char(void*, void*);
void atexit_atonexit(void (*)());
void atexit_BSScript_Constants_sEmptyStateNameC_BGSGameVM();

void init_BSScript_Constants_sEmptyStateNameC_BGSGameVM()
{
    BSFixedString_ctor_char(sEmptyStateNameC_BGSGameVM, str_empty);
    atexit_atonexit(atexit_BSScript_Constants_sEmptyStateNameC_BGSGameVM);
}
}   // namespace ns_init_BSScript_Constants_sEmptyStateNameC_BGSGameVM

// @f4 0x142ad5960  game/script/BGSGameVM.cpp:107
class BSFixedString;
extern BSFixedString sQuestScriptC;

void BSFixedString_ctor_char(BSFixedString* string, const char* value);
void atexit_sQuestScriptC();
int atexit_atonexit(void (*cleanup)());

void init_sQuestScriptC()
{
    BSFixedString_ctor_char(&sQuestScriptC, "Quest");
    atexit_atonexit(atexit_sQuestScriptC);
}

// @f4 0x142ad5990  bsscript/bsscriptconstants.h:45
namespace ns_init_BSScript_Constants_sSelfVarNameC_BGSGameVM {
class BSFixedString;
extern BSFixedString sSelfVarNameC_BGSGameVM;

void BSFixedString_ctor_char(BSFixedString* string, const char* value);
void atexit_BSScript_Constants_sSelfVarNameC_BGSGameVM();
int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sSelfVarNameC_BGSGameVM()
{
    BSFixedString_ctor_char(&sSelfVarNameC_BGSGameVM, "self");
    atexit_atonexit(atexit_BSScript_Constants_sSelfVarNameC_BGSGameVM);
}
}   // namespace ns_init_BSScript_Constants_sSelfVarNameC_BGSGameVM

// @f4 0x142ad59c0  game/script/BGSGameVM.cpp:108
namespace ns_init_sSetStageFuncC {
class BSFixedString;
extern BSFixedString sSetStageFuncC;

void BSFixedString_ctor_char(BSFixedString* string, const char* value);
void atexit_sSetStageFuncC();
int atexit_atonexit(void (*cleanup)());

void init_sSetStageFuncC()
{
    BSFixedString_ctor_char(&sSetStageFuncC, "SetCurrentStageID");
    atexit_atonexit(atexit_sSetStageFuncC);
}
}   // namespace ns_init_sSetStageFuncC

// @f4 0x142ad59f0  bsscript/bsscriptconstants.h:44
namespace ns_init_BSScript_Constants_sStateVarNameC_BGSGameVM {
class BSFixedString;
extern BSFixedString sStateVarNameC_BGSGameVM;

void BSFixedString_ctor_char(BSFixedString* string, const char* value);
void atexit_BSScript_Constants_sStateVarNameC_BGSGameVM();
int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sStateVarNameC_BGSGameVM()
{
    BSFixedString_ctor_char(&sStateVarNameC_BGSGameVM, "::State");
    atexit_atonexit(atexit_BSScript_Constants_sStateVarNameC_BGSGameVM);
}
}   // namespace ns_init_BSScript_Constants_sStateVarNameC_BGSGameVM

// @f4 0x142ad5a20  bsscript/bsscriptconstants.h:43
namespace ns_init_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSGameVM {
extern unsigned char str_empty[];
extern unsigned char sUngroupedPropertyGroupNameC_BGSGameVM[];
void BSFixedString_ctor_char(void*, void*);
void atexit_atonexit(void (*)());
void atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSGameVM();

void init_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSGameVM()
{
    BSFixedString_ctor_char(sUngroupedPropertyGroupNameC_BGSGameVM, str_empty);
    atexit_atonexit(atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSGameVM);
}
}   // namespace ns_init_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSGameVM

// @f4 0x142ad5a50  game/script/BGSGameScriptUtils.h:49
namespace ns_init_ScriptShared_sUserFlagConditional_BGSGameVM {
class BSFixedString;
extern BSFixedString sUserFlagConditional_BGSGameVM;

void BSFixedString_ctor_char(BSFixedString* string, const char* value);
void atexit_ScriptShared_sUserFlagConditional_BGSGameVM();
int atexit_atonexit(void (*cleanup)());

void init_ScriptShared_sUserFlagConditional_BGSGameVM()
{
    BSFixedString_ctor_char(&sUserFlagConditional_BGSGameVM, "conditional");
    atexit_atonexit(atexit_ScriptShared_sUserFlagConditional_BGSGameVM);
}
}   // namespace ns_init_ScriptShared_sUserFlagConditional_BGSGameVM

// @f4 0x142ad5a80  bshavok/bhkconvert.h:61
namespace ns_init_bhkConvert_vBS2HkScaleSC_BGSGameVM {
extern float fBS2HkScaleSC_BGSGameVM;
extern float vBS2HkScaleSC_BGSGameVM;
extern float vBS2HkScaleSC_m128_f32_1_BGSGameVM;
extern float vBS2HkScaleSC_m128_f32_2_BGSGameVM;

void init_bhkConvert_vBS2HkScaleSC_BGSGameVM()
{
	vBS2HkScaleSC_BGSGameVM = fBS2HkScaleSC_BGSGameVM;
	vBS2HkScaleSC_m128_f32_1_BGSGameVM = fBS2HkScaleSC_BGSGameVM;
	vBS2HkScaleSC_m128_f32_2_BGSGameVM = fBS2HkScaleSC_BGSGameVM;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_BGSGameVM

// @f4 0x142ad5ab0  bshavok/bhkconvert.h:55
namespace ns_init_bhkConvert_vHk2BSScaleSC_BGSGameVM {
extern float fHk2BSScaleSC_BGSGameVM;
extern float vHk2BSScaleSC_BGSGameVM;
extern float vHk2BSScaleSC_m128_f32_1_BGSGameVM;
extern float vHk2BSScaleSC_m128_f32_2_BGSGameVM;

void init_bhkConvert_vHk2BSScaleSC_BGSGameVM()
{
	vHk2BSScaleSC_BGSGameVM = fHk2BSScaleSC_BGSGameVM;
	vHk2BSScaleSC_m128_f32_1_BGSGameVM = fHk2BSScaleSC_BGSGameVM;
	vHk2BSScaleSC_m128_f32_2_BGSGameVM = fHk2BSScaleSC_BGSGameVM;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_BGSGameVM

// @f4 0x142bf7ec0
namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSGameVM {
// An entry of the slot array released by this routine.  src: reasoned name from the
// layout decoded at the call site (16-byte stride, leading object pointer).
struct LockSlot {
    struct NiRefObject* object;   // +0
    uint64_t reserved;         // +8
};

// An object whose reference/lock count is released.  src: reasoned name; the second
// virtual slot is invoked when the decremented count reaches a 0x400 boundary.
struct NiRefObject {
    virtual void notifyA() = 0;                  // vtable slot 0
    virtual void notifyB() = 0;                  // vtable slot 1
    volatile long lockCount;                     // +8
};

// One-past-the-end marker of the slot array walked backwards by the cleanup loop.
extern LockSlot BSTSingletonSDMBase_pinstanceS_Pathing;

// src: reasoned name - releases the lock count held on every populated slot.
void ReleaseAllSlotLocks()
{
    int i = 0x1fffff;
    LockSlot* slot = &BSTSingletonSDMBase_pinstanceS_Pathing;
    for (; i >= 0; --i) {
        LockSlot* cur = --slot;
        NiRefObject* obj = cur->object;
        if (obj) {
            if ((_InterlockedDecrement(&obj->lockCount) & 0x3ff) == 0)
                obj->notifyB();
        }
    }
}
}   // namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSGameVM

// @f4 0x142bf7f20
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSGameVM {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSGameVM()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSGameVM

// @f4 0x142bf7f30
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BGSGameVM {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BGSGameVM()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BGSGameVM

// @f4 0x142bf7f40
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSGameVM {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSGameVM()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSGameVM

// @f4 0x142bf7f50
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BGSGameVM {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BGSGameVM()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BGSGameVM

// @f4 0x142bf7f60
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSGameVM {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSGameVM()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSGameVM

// @f4 0x142bf81f0
namespace ns_atexit_BSTSingletonImplicit_instance_ScriptFoundCallback {
extern "C" void* ScriptFoundCallback_vftable;
extern "C" void* BSResource_ArchiveFoundStreamCB_vftable;
extern "C" void* BSTSingletonImplicit_ScriptFoundCallback_QInstance_instance;
extern "C" void* instance_at_18;
extern "C" void BSTScatterTableBase_dtor_BSFixedString_BSTSetKeyValuePolicy(void* self);

extern "C" void atexit_BSTSingletonImplicit_instance_ScriptFoundCallback()
{
    BSTSingletonImplicit_ScriptFoundCallback_QInstance_instance = &ScriptFoundCallback_vftable;
    BSTScatterTableBase_dtor_BSFixedString_BSTSetKeyValuePolicy(&instance_at_18);
    BSTSingletonImplicit_ScriptFoundCallback_QInstance_instance = &BSResource_ArchiveFoundStreamCB_vftable;
}
}   // namespace ns_atexit_BSTSingletonImplicit_instance_ScriptFoundCallback

// @f4 0x142bf8230
namespace ns_atexit_BSScript_Constants_sBaseObjectNameC_BGSGameVM {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sBaseObjectNameC_BGSGameVM;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sBaseObjectNameC_BGSGameVM() { BSFixedString_dtor(&sBaseObjectNameC_BGSGameVM); }
}   // namespace ns_atexit_BSScript_Constants_sBaseObjectNameC_BGSGameVM

// @f4 0x142bf8240
namespace ns_atexit_BSScript_Constants_sEmptyStateNameC_BGSGameVM {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sEmptyStateNameC_BGSGameVM;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sEmptyStateNameC_BGSGameVM() { BSFixedString_dtor(&sEmptyStateNameC_BGSGameVM); }
}   // namespace ns_atexit_BSScript_Constants_sEmptyStateNameC_BGSGameVM

// @f4 0x142bf8250
namespace ns_atexit_sQuestScriptC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sQuestScriptC;
void BSFixedString_dtor(void *object);

void atexit_sQuestScriptC() { BSFixedString_dtor(&sQuestScriptC); }
}   // namespace ns_atexit_sQuestScriptC

// @f4 0x142bf8260
namespace ns_atexit_BSScript_Constants_sSelfVarNameC_BGSGameVM {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sSelfVarNameC_BGSGameVM;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sSelfVarNameC_BGSGameVM() { BSFixedString_dtor(&sSelfVarNameC_BGSGameVM); }
}   // namespace ns_atexit_BSScript_Constants_sSelfVarNameC_BGSGameVM

// @f4 0x142bf8270
namespace ns_atexit_sSetStageFuncC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sSetStageFuncC;
void BSFixedString_dtor(void *object);

void atexit_sSetStageFuncC() { BSFixedString_dtor(&sSetStageFuncC); }
}   // namespace ns_atexit_sSetStageFuncC

// @f4 0x142bf8280
namespace ns_atexit_BSScript_Constants_sStateVarNameC_BGSGameVM {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sStateVarNameC_BGSGameVM;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sStateVarNameC_BGSGameVM() { BSFixedString_dtor(&sStateVarNameC_BGSGameVM); }
}   // namespace ns_atexit_BSScript_Constants_sStateVarNameC_BGSGameVM

// @f4 0x142bf8290
namespace ns_atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSGameVM {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sUngroupedPropertyGroupNameC_BGSGameVM;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSGameVM() { BSFixedString_dtor(&sUngroupedPropertyGroupNameC_BGSGameVM); }
}   // namespace ns_atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSGameVM

// @f4 0x142bf82a0
namespace ns_atexit_ScriptShared_sUserFlagConditional_BGSGameVM {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sUserFlagConditional_BGSGameVM;
void BSFixedString_dtor(void *object);

void atexit_ScriptShared_sUserFlagConditional_BGSGameVM() { BSFixedString_dtor(&sUserFlagConditional_BGSGameVM); }
}   // namespace ns_atexit_ScriptShared_sUserFlagConditional_BGSGameVM
