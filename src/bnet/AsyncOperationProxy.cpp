// Functions of bnet/AsyncOperationProxy in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <new>
#include <stdint.h>
#include <intrin.h>
#include <windows.h>
#include "shared/RefBase.h"

// @f4 0x1425ada40
namespace ns_bnet_AsyncOperationProxy_ctor {
struct TargetObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    void* unk18;
};

extern "C" {
    void bnet_impl_Observer_ctor(TargetObject* self);
}

TargetObject* bnet_AsyncOperationProxy_ctor(TargetObject* self, TargetObject* source) {
    bnet_impl_Observer_ctor(self);
    self->unk18 = source->unk18;
    return self;
}
}   // namespace ns_bnet_AsyncOperationProxy_ctor

// @f4 0x1425ada70
namespace ns_bnet_AsyncOperationProxy_ctor_Observable {
// src: reasoned name 0x1425ada70 (no symbol or RTTI names it)
// Binds a handle to its source: the handle shares the source's reference-counted block, takes a reference on it,
// and caches the data of the locked source.

struct SharedBlock;
void bnet_impl_Mutex_unlock(void* apLock);   // leaves the block's critical section

struct Handle;

struct Source
{
    void* pVTable;           // +00 (not used here)
    void* pData;             // +08 the value a handle caches
    Handle* pHandle;         // +10
    SharedBlock* pBlock;     // +18
};

struct SharedBlock
{
    void* pOwner;               // +00 (not used here)
    volatile long iRefCount;    // +08
    void* pLock;                // +10 the block's critical section starts here
};

// The source, locked through a handle; unlocks the block when it goes out of scope.
struct LockedRef
{
    Source* pSource;         // +00
    SharedBlock* pBlock;     // +08

    ~LockedRef()
    {
        if (pBlock)
            bnet_impl_Mutex_unlock(&pBlock->pLock);
    }
};

// One counted reference on a source's shared block.
struct SharedRef
{
    SharedRef(Handle* apHandle, Source* apSource)
    {
        pBlock = apSource->pBlock;
        apSource->pHandle = apHandle;
        _InterlockedExchangeAdd(&pBlock->iRefCount, 1);
    }
    ~SharedRef();

    SharedBlock* pBlock;
};

// The part of the handle that is destroyed when reading the value fails.
struct HandleBase
{
    HandleBase(Handle* apHandle, Source* apSource)
        : pSource(apSource), kShared(apHandle, apSource)
    {
    }
    ~HandleBase();

    Source* pSource;         // 0x00
    void* pNext;             // 0x08
    SharedRef kShared;       // 0x10
};

struct Handle : HandleBase
{
    Handle(Source* apSource);

    LockedRef bnet_impl_Observer_Get();

    void* pValue;            // 0x18
};

Handle::Handle(Source* apSource)
    : HandleBase(this, apSource), pValue(apSource ? bnet_impl_Observer_Get().pSource->pData : 0)
{
}
}   // namespace ns_bnet_AsyncOperationProxy_ctor_Observable

// @f4 0x1425adae0
struct Ptr
{
    Ptr() throw() : p(0) {}
    void* p;
};

struct Obj_bnet_AsyncOperationProxy_ctor_2
{
    Obj_bnet_AsyncOperationProxy_ctor_2() throw();

    Ptr a;    // 0x00
    uint64_t pad;       // 0x08
    Ptr b;    // 0x10
    int64_t c;          // 0x18
};

Obj_bnet_AsyncOperationProxy_ctor_2::Obj_bnet_AsyncOperationProxy_ctor_2() throw() : c(-1)
{
}

// @f4 0x1425adbc0
namespace ns_bnet_AsyncOperationProxy_operator_assign {
struct TargetObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    void* unk18;
};

extern "C" {
    void bnet_impl_Observer_operator_assign(TargetObject* self);
}

TargetObject* bnet_AsyncOperationProxy_operator_assign(TargetObject* self, TargetObject* source) {
    bnet_impl_Observer_operator_assign(self);
    self->unk18 = source->unk18;
    return self;
}
}   // namespace ns_bnet_AsyncOperationProxy_operator_assign

// @f4 0x1425adc40
namespace ns_bnet_AsyncOperationProxy_Cancel {
// No symbol or RTTI names this function: it takes the locked handle a shared holder hands out
// (bnet_impl_Observer_Get: lock taken on the holder's mutex), runs the held object's first virtual
// function if there is one, and lets the handle unlock the mutex again.

struct Mutex;
void bnet_impl_Mutex_lock(Mutex* apMutex);   // EnterCriticalSection wrapper
void bnet_impl_Mutex_unlock(Mutex* apMutex);   // LeaveCriticalSection wrapper

struct Mutex
{
    void* pDebugInfo;
    void Unlock() { bnet_impl_Mutex_unlock(this); }
};

class Runnable
{
public:
    virtual void Run() = 0;
};

struct LockedHolder
{
    Runnable* pObject;    // 00
    void* pReserved;      // 08
    Mutex kMutex;         // 10
};

struct LockedRef
{
    Runnable* pObject;       // 00
    LockedHolder* pHolder;   // 08

    ~LockedRef()
    {
        if (pHolder)
            pHolder->kMutex.Unlock();
    }
};

struct Owner
{
    LockedRef bnet_impl_Observer_Get();
    void bnet_AsyncOperationProxy_Cancel();
};

void Owner::bnet_AsyncOperationProxy_Cancel()
{
    LockedRef kRef = bnet_impl_Observer_Get();
    if (kRef.pObject)
        kRef.pObject->Run();
}
}   // namespace ns_bnet_AsyncOperationProxy_Cancel

// @f4 0x1425ade90
namespace ns_bnet_AsyncOperationProxy_GetProgress {
extern const float real_3f800000;
extern "C" void bnet_impl_Mutex_unlock(void* apLock);

struct CallbackObj
{
    virtual void VFunc00();
    virtual float VFunc08();
};

struct LockOwner
{
    uint8_t aPad00[0x10];
    uint8_t aLock[8];
};

struct LockedCallback
{
    CallbackObj* pCallback;
    LockOwner* pOwner;

    ~LockedCallback()
    {
        if (pOwner)
            bnet_impl_Mutex_unlock(pOwner->aLock);
    }
};

struct CallbackHolder
{
    LockedCallback bnet_impl_Observer_Get_2();
    float bnet_AsyncOperationProxy_GetProgress();
};

float CallbackHolder::bnet_AsyncOperationProxy_GetProgress()
{
    {
        LockedCallback kLocked = bnet_impl_Observer_Get_2();
        if (kLocked.pCallback)
            return kLocked.pCallback->VFunc08();
    }
    return real_3f800000;
}
}   // namespace ns_bnet_AsyncOperationProxy_GetProgress

// @f4 0x1425adf80
struct LockState
{
    uint32_t m_state;

    void bnet_impl_Mutex_lock();
    void bnet_impl_Mutex_unlock();
};


struct SharedState : RefBase, LockState
{
};

struct SharedLockGuard
{
    SharedState* m_shared;

    explicit SharedLockGuard(SharedState* shared) : m_shared(shared)
    {
        if (m_shared)
            m_shared->bnet_impl_Mutex_lock();
    }

    ~SharedLockGuard()
    {
        if (m_shared)
            m_shared->bnet_impl_Mutex_unlock();
    }
};

struct AsyncOperationProxy
{
    void* m_observable;
    uint64_t m_reserved08;
    SharedState* m_shared;

    bool IsValid() const
    {
        if (!m_shared)
            return false;
        SharedLockGuard guard(m_shared);
        return m_observable != 0;
    }

    uint64_t* bnet_impl_Observer_GetTerminationState();
    uint64_t GetTerminationState();
};

uint64_t AsyncOperationProxy::GetTerminationState()
{
    if (IsValid())
        return 0x1000000000006ULL;
    return *bnet_impl_Observer_GetTerminationState();
}
