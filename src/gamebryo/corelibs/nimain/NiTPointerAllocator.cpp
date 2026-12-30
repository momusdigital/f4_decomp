// Functions of gamebryo/corelibs/nimain/NiTPointerAllocator in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiObject.h"
#include <intrin.h>
#include <stddef.h>
#include <stdint.h>
#include <xmmintrin.h>

// @f4 0x141bb7450  gamebryo/corelibs/nimain/NiTPointerAllocator.cpp:46
namespace ns_BSPointerAllocator_Allocate {
uint64_t BSSmallBlockAllocatorUtil_TLockingUserPool_Allocate_BSPointerAllocatorPageAllocator(uint64_t, uint64_t, uint64_t, uint64_t);

extern uint64_t pAlloc;

uint64_t BSPointerAllocator_Allocate(uint64_t self, uint64_t arg2, uint64_t arg3, uint64_t arg4)
{
    const uint64_t value1 = pAlloc;
    const uint64_t bSPointerAllocatorPageAllocator = BSSmallBlockAllocatorUtil_TLockingUserPool_Allocate_BSPointerAllocatorPageAllocator(value1, arg2, arg3, arg4);
    *reinterpret_cast<uint64_t*>(bSPointerAllocatorPageAllocator) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint64_t*>(bSPointerAllocatorPageAllocator + 0x8) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint64_t*>(bSPointerAllocatorPageAllocator + 0x10) = static_cast<uint64_t>(0);
    return bSPointerAllocatorPageAllocator;
}
}   // namespace ns_BSPointerAllocator_Allocate

// @f4 0x141bb7480  gamebryo/corelibs/nimain/NiTPointerAllocator.cpp:56
extern void* pAlloc;

void BSSmallBlockAllocatorUtil_TLockingUserPool_Deallocate_BSPointerAllocatorPageAllocator(void* arg);

void BSPointerAllocator_Deallocate()
{
    BSSmallBlockAllocatorUtil_TLockingUserPool_Deallocate_BSPointerAllocatorPageAllocator(pAlloc);
}

// @f4 0x141bb74a0  gamebryo/corelibs/nimain/NiTPointerAllocator.cpp:64
namespace ns_BSPointerAllocator_SDMInit {
extern int MemoryManager_Instance_uiinitFence;
extern int allocInstance_56;
extern unsigned char BSSmallBlockAllocatorUtil_TLockingUserPool_vftable_BSPointerAllocatorPageAllocator[];
extern unsigned char MemoryManager_Instance_cbuffer[];
extern void* cbuffer_1072;
extern void* pAlloc;
extern void* allocInstance;
void MemoryManager_UpdateInitState(void*, void*);
void BSSmallBlockAllocatorUtil_UserPoolBase_ctor(void*, void*, int, int);

void* BSPointerAllocator_SDMInit()
{
    if (MemoryManager_Instance_uiinitFence != 2)
    {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    BSSmallBlockAllocatorUtil_UserPoolBase_ctor(&allocInstance, cbuffer_1072, 0 + 0x18, 0);
    allocInstance_56 = 0;
    allocInstance = BSSmallBlockAllocatorUtil_TLockingUserPool_vftable_BSPointerAllocatorPageAllocator;
    pAlloc = &allocInstance;
    return BSSmallBlockAllocatorUtil_TLockingUserPool_vftable_BSPointerAllocatorPageAllocator;
}
}   // namespace ns_BSPointerAllocator_SDMInit

// @f4 0x141bb7510  gamebryo/corelibs/nimain/NiTPointerAllocator.cpp:71
namespace ns_BSPointerAllocator_SDMShutdown {
class DispatchSlots141bb7510 {
public:

    virtual uint64_t Invoke(uint32_t, uint64_t, uint64_t) = 0;
};

extern uint64_t pAlloc;

uint64_t BSPointerAllocator_SDMShutdown(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4)
{
    const uint64_t value1 = pAlloc;
    const uint64_t value2 = reinterpret_cast<DispatchSlots141bb7510*>(value1)->Invoke(0, arg3, arg4);
    pAlloc = 0;
    return value2;
}
}   // namespace ns_BSPointerAllocator_SDMShutdown

// @f4 0x141bb7540  bscore/BSSmallBlockAllocator.h:409
namespace ns_BSSmallBlockAllocatorUtil_TLockingUserPool_ctor_BSPointerAllocatorPageAllocator {
// src: RTTI (??_7?$TLockingUserPool@$0BI@UBSPointerAllocatorPageAllocator@?A0x79735cb7@@VBSNonReentrantSpinLock@@@BSSmallBlockAllocatorUtil@@6B@
// at BSSmallBlockAllocatorUtil_TLockingUserPool_vftable_BSPointerAllocatorPageAllocator, the vtable installed here).
extern const void* const BSSmallBlockAllocatorUtil_TLockingUserPool_vftable_BSPointerAllocatorPageAllocator;

// BSSmallBlockAllocatorUtil::UserPoolBase: the untyped part of a small-block pool, built by BSSmallBlockAllocatorUtil_UserPoolBase_ctor.
struct SmallBlockUserPoolBase
{
	const void* const* m_vtable;  // 00
	void* m_unk08;                // 08
	void* m_unk10;                // 10
	void* m_unk18;                // 18
	uint32_t m_unk20;             // 20
	uint32_t m_elementSize;       // 24
	void* m_owner;                // 28
	uint32_t m_flags;             // 30
};

// BSNonReentrantSpinLock: one 32-bit lock word.
struct BSNonReentrantSpinLock
{
	uint32_t m_lock;              // 00

	BSNonReentrantSpinLock& operator=(uint32_t a_value) { m_lock = a_value; return *this; }
};

void BSSmallBlockAllocatorUtil_UserPoolBase_ctor(SmallBlockUserPoolBase* a_pool, void* a_owner, uint32_t a_elementSize, uint32_t a_flags);

// TLockingUserPool<0x18, BSPointerAllocatorPageAllocator (anonymous namespace), BSNonReentrantSpinLock>: the pool with its lock.
struct LockingUserPool_141bb7540 : SmallBlockUserPoolBase
{
	BSNonReentrantSpinLock m_lock;  // 38

	LockingUserPool_141bb7540* BSSmallBlockAllocatorUtil_TLockingUserPool_ctor_BSPointerAllocatorPageAllocator(void* a_owner, uint32_t a_flags);
};

// The constructor: builds the base for 0x18-byte elements, installs this class's vtable and clears the lock.
LockingUserPool_141bb7540* LockingUserPool_141bb7540::BSSmallBlockAllocatorUtil_TLockingUserPool_ctor_BSPointerAllocatorPageAllocator(void* apOwner, uint32_t aInitialReserve)
{
	BSSmallBlockAllocatorUtil_UserPoolBase_ctor(this, apOwner, 0x18, aInitialReserve);
	m_vtable = &BSSmallBlockAllocatorUtil_TLockingUserPool_vftable_BSPointerAllocatorPageAllocator;
	m_lock = 0;
	return this;
}
}   // namespace ns_BSSmallBlockAllocatorUtil_TLockingUserPool_ctor_BSPointerAllocatorPageAllocator

// @f4 0x141bb7590
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSSmallBlockAllocatorUtil_UserPoolBase_dtor(void*, int);

void* BSSmallBlockAllocatorUtil_TLockingUserPool_scalar_deleting_dtor_BSPointerAllocatorPageAllocator(void* apArg1, int apArg2)
{
    BSSmallBlockAllocatorUtil_UserPoolBase_dtor(apArg1, apArg2);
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

// @f4 0x141bb75f0  bscore/BSSmallBlockAllocator.h:412
namespace ns_BSSmallBlockAllocatorUtil_TLockingUserPool_Allocate_BSPointerAllocatorPageAllocator {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long milliseconds);

namespace BSSmallBlockAllocatorUtil
{
    struct UserPoolBase
    {
        char pad00[0x28];
        void* freeList;
    };

    struct BSPointerAllocatorPageAllocator;

    template <typename Allocator>
    struct ExternalAllocHelper
    {
    };

    struct BSNonReentrantSpinLock
    {
        long value;
    };

    template <unsigned int BlockSize, typename Allocator, typename Lock>
    struct TLockingUserPool : UserPoolBase, ExternalAllocHelper<Allocator>
    {
        Lock MyLock;
        void* Allocate();
    };
}

extern "C" void* BSSmallBlockAllocatorUtil_UserPoolBase_BaseAllocate(void* pool);
extern "C" void* BSSmallBlockAllocatorUtil_ExternalAllocHelper_ExternalAlloc_BSPointerAllocatorPageAllocator(void* lock, void* storage);

struct SpinGuard
{
    SpinGuard(void* lock) : lock(lock)
    {
        uint32_t spins = 0;
        while (_InterlockedCompareExchange((long*)lock, 1, 0) != 0) {
            if (spins < 10000) {
                ++spins;
                Sleep(0);
            } else {
                Sleep(1);
            }
        }
        _mm_mfence();
    }
    ~SpinGuard()
    {
        if (lock) {
            _mm_mfence();
            _InterlockedExchange((long*)lock, 0);
        }
    }
    void* lock;
};

// src: PC_PDB_2019 0x141bb75f0
void* BSSmallBlockAllocatorUtil::TLockingUserPool<24, BSSmallBlockAllocatorUtil::BSPointerAllocatorPageAllocator, BSSmallBlockAllocatorUtil::BSNonReentrantSpinLock>::Allocate()
{
    void* lock = (uint8_t*)this + 0x38;
    SpinGuard guard(lock);
    if (*(void**)((uint8_t*)this + 0x28))
        return BSSmallBlockAllocatorUtil_UserPoolBase_BaseAllocate(this);
    return BSSmallBlockAllocatorUtil_ExternalAllocHelper_ExternalAlloc_BSPointerAllocatorPageAllocator(lock, (uint8_t*)this + 8);
}
}   // namespace ns_BSSmallBlockAllocatorUtil_TLockingUserPool_Allocate_BSPointerAllocatorPageAllocator

// @f4 0x141bb76a0  bscore/BSSmallBlockAllocator.h:419
namespace ns_BSSmallBlockAllocatorUtil_TLockingUserPool_Deallocate_BSPointerAllocatorPageAllocator {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long milliseconds);

struct SpinGuardedQueue {
    void* vtable;
    char pending[0x20];
    void* activeList;
    char pad30[0x8];
    long lock;
};

void BSSmallBlockAllocatorUtil_UserPoolBase_BaseDeallocate(SpinGuardedQueue* queue, void* item) throw();
void BSSmallBlockAllocatorUtil_ExternalAllocHelper_ExternalDealloc_BSPointerAllocatorPageAllocator(long* lock, void* item, void* pending) throw();

struct SpinGuard {
    SpinGuard(long* lock) : lock(lock)
    {
        uint32_t spins = 0;
        while (_InterlockedCompareExchange(lock, 1, 0) != 0) {
            if (spins < 10000) {
                ++spins;
                Sleep(0);
            } else {
                Sleep(1);
            }
        }
        _mm_mfence();
    }
    ~SpinGuard()
    {
        if (lock) {
            _mm_mfence();
            _InterlockedExchange(lock, 0);
        }
    }
    long* lock;
};

// src: reasoned name (adds the item under the queue's lock, to the active list when there is one)
void AddQueuedItem(SpinGuardedQueue* queue, void* apPtr)
{
    long* lock = &queue->lock;
    SpinGuard guard(lock);
    if (queue->activeList)
        BSSmallBlockAllocatorUtil_UserPoolBase_BaseDeallocate(queue, apPtr);
    else
        BSSmallBlockAllocatorUtil_ExternalAllocHelper_ExternalDealloc_BSPointerAllocatorPageAllocator(lock, apPtr, queue->pending);
}
}   // namespace ns_BSSmallBlockAllocatorUtil_TLockingUserPool_Deallocate_BSPointerAllocatorPageAllocator

// @f4 0x141bb7750  bscore/BSSmallBlockAllocator.h:128
namespace ns_BSSmallBlockAllocatorUtil_ExternalAllocHelper_ExternalAlloc_BSPointerAllocatorPageAllocator {
struct Entry
{
    uint8_t unknown000[0x1a];
    uint16_t unknown01a;
};

struct Object
{
    Entry* unknown000;
    Entry* unknown008;
    uint32_t unknown010;
};

struct Buffer
{
    uint8_t unknown000[0x1fe0];
    Entry unknown1fe0;
};

Buffer* NiMalloc_uint64(uint32_t size);
void* BSSmallBlockAllocatorUtil_Pool_AddPageExternal(void* object, void* buffer);
int BSSmallBlockAllocatorUtil_Pool_AllocateFromPage(void* object, void* target);

int BSSmallBlockAllocatorUtil_ExternalAllocHelper_ExternalAlloc_BSPointerAllocatorPageAllocator(Object* object, Object* arPool)
{
    Entry* target;
    if (arPool->unknown010 != 0)
    {
        target = arPool->unknown008;
        if (target == nullptr || target->unknown01a == 0)
            target = arPool->unknown000;
    }
    else
    {
        Buffer* buffer = NiMalloc_uint64(0x2000);
        target = &buffer->unknown1fe0;
        BSSmallBlockAllocatorUtil_Pool_AddPageExternal(arPool, target);
    }
    if (target)
        return BSSmallBlockAllocatorUtil_Pool_AllocateFromPage(arPool, target);
    return 0;
}
}   // namespace ns_BSSmallBlockAllocatorUtil_ExternalAllocHelper_ExternalAlloc_BSPointerAllocatorPageAllocator

// @f4 0x141bb77c0  bscore/BSSmallBlockAllocator.h:165
namespace ns_BSSmallBlockAllocatorUtil_ExternalAllocHelper_ExternalDealloc_BSPointerAllocatorPageAllocator {
// BSSmallBlockAllocatorUtil::ExternalAllocHelper<`anonymous namespace'::BSPointerAllocatorPageAllocator>::ExternalDealloc
// src: PC_PDB_2019 0x141bb77c0
void NiFree(void* apMem);

namespace BSSmallBlockAllocatorUtil {

struct BlockPage
{
    char* QBlockStartAddressExternal();
    BlockPage* pPrev;
    BlockPage* pNext; // +0x08
};

struct Pool
{
    bool DeallocateToPage(BlockPage* apPage, void* apPtr);
    void RemovePage(BlockPage* apPage);
    BlockPage* pPageList; // +0x00
    char pad08[0x18];
};

template <class PageAllocator> class ExternalAllocHelper
{
public:
    bool ExternalDealloc(void* apPtr, Pool& arPool);
};

}

namespace {
class BSPointerAllocatorPageAllocator {};
}

template <>
bool BSSmallBlockAllocatorUtil::ExternalAllocHelper<BSPointerAllocatorPageAllocator>::ExternalDealloc(void* apPtr, Pool& arPool)
{
    BlockPage* pFirst = arPool.pPageList;
    if (pFirst)
    {
        BlockPage* pPage = pFirst;
        do
        {
            char* pStart = pPage->QBlockStartAddressExternal();
            if (apPtr >= pStart && apPtr < pStart + 0x2000)
            {
                if (arPool.DeallocateToPage(pPage, apPtr))
                {
                    arPool.RemovePage(pPage);
                    NiFree(pPage->QBlockStartAddressExternal());
                }
                return true;
            }
            pPage = pPage->pNext;
        } while (pPage != pFirst);
        return false;
    }
    return false;
}
}   // namespace ns_BSSmallBlockAllocatorUtil_ExternalAllocHelper_ExternalDealloc_BSPointerAllocatorPageAllocator

// @f4 0x142aef3a0  gamebryo/corelibs/nimain/NiTPointerAllocator.cpp:23
extern uint32_t NiTAbstractPoolAllocator_unsigned_int64_ms_kSpinLock_uiLockCount;

void init_NiTAbstractPoolAllocator_unsigned_int64_ms_kSpinLock()
{
    NiTAbstractPoolAllocator_unsigned_int64_ms_kSpinLock_uiLockCount = 0;
}
