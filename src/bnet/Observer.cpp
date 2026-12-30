// Functions of bnet/Observer in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <new>
#include <stdint.h>
#include <intrin.h>
#include <windows.h>
#include <algorithm>
#include <atomic>
#include "shared/RefBase.h"

// @f4 0x1425ad960
struct Mutex
{
	void bnet_impl_Mutex_lock();  // lock
	void bnet_impl_Mutex_unlock();  // unlock
};

class SharedLock
{
public:
	virtual void Destroy(uint32_t a_flags);  // 00

	long     refCount;  // 08
	uint32_t pad0C;     // 0C
	Mutex    mutex;     // 10
};

typedef void (*FreeFunc)(void* a_memory);
extern FreeFunc bnet_impl_detail_ToValue_ctor_helper;

struct ScopedSharedLock
{
	explicit ScopedSharedLock(SharedLock* a_lock) : lock(a_lock)
	{
		if (lock) {
			_InterlockedExchangeAdd(&lock->refCount, 1);
			lock->mutex.bnet_impl_Mutex_lock();
		}
	}

	~ScopedSharedLock()
	{
		if (lock) {
			lock->mutex.bnet_impl_Mutex_unlock();
			if (_InterlockedDecrement(&lock->refCount) <= 0) {
				lock->Destroy(0);
				bnet_impl_detail_ToValue_ctor_helper(lock);
			}
		}
	}

	SharedLock* lock;
};

struct NodeList;

struct ListEntry
{
	uint64_t  unk00;  // 00
	uint64_t  unk08;  // 08
	NodeList* list;   // 10
};

struct NodeList
{
	NodeList* bnet_impl_Observer_ctor(NodeList& a_rhs);

	ListEntry*  head;  // 00
	ListEntry*  tail;  // 08
	SharedLock* lock;  // 10
};

NodeList* NodeList::bnet_impl_Observer_ctor(NodeList& a_rhs)
{
	ScopedSharedLock guard(a_rhs.lock);
	lock = a_rhs.lock;
	head = a_rhs.head;
	tail = a_rhs.tail;
	if (head)
		head->list = this;
	a_rhs.head = 0;
	a_rhs.lock = 0;
	return this;
}

// @f4 0x1425adb40
namespace ns_bnet_impl_Observer_operator_assign {
extern "C" void bnet_impl_Mutex_lock(void* lock);
extern "C" void bnet_impl_Mutex_unlock(void* lock);

namespace bnet {

enum BNetError {
    kBNetErrorOk = 0
};

namespace _impl {

class AsyncOperation;

template <class T, class E>
class Observable {
public:
    uint64_t unk00;
    uint64_t unk08;
    uint64_t mutex;

    void Lock() {
        bnet_impl_Mutex_lock(&mutex);
    }

    void Unlock() {
        bnet_impl_Mutex_unlock(&mutex);
    }
};

struct ObserverNode {
    uint64_t unk00;
    uint64_t unk08;
    void* owner;
};

template <class ObservableType>
struct ObservableLock {
    ObservableType* obs;

    explicit ObservableLock(ObservableType* o) : obs(o) {
        if (obs != 0) {
            obs->Lock();
        }
    }

    ~ObservableLock() {
        if (obs != 0) {
            obs->Unlock();
        }
    }
};

template <class ObservableType>
class Observer {
public:
    ObserverNode* node;
    uint64_t unk08;
    ObservableType* observable;

    void Release();
    Observer& bnet_impl_Observer_operator_assign(Observer& other);
};

template <>
Observer<Observable<AsyncOperation, BNetError> >&
Observer<Observable<AsyncOperation, BNetError> >::bnet_impl_Observer_operator_assign(
    Observer<Observable<AsyncOperation, BNetError> >& other) {
    Release();
    ObservableLock<Observable<AsyncOperation, BNetError> > lock(other.observable);
    observable = other.observable;
    node = other.node;
    unk08 = other.unk08;
    if (node != 0) {
        node->owner = this;
    }
    other.node = 0;
    other.observable = 0;
    return *this;
}

} // namespace _impl
} // namespace bnet
}   // namespace ns_bnet_impl_Observer_operator_assign

// @f4 0x1425add00
namespace ns_bnet_impl_Observer_Get {
struct LockState
{
    uint32_t m_state;

    void bnet_impl_Mutex_lock();
    void bnet_impl_Mutex_unlock();
};


struct SharedState : RefBase, LockState
{
};

// bnet::_impl::LockedPtr<AsyncOperation, SharedMutex>, named after its destructor.
struct bnet_impl_LockedPtr_bnet_impl_AsyncOperation_bnet_impl_SharedMutex_dtor
{
    void* m_target;
    SharedState* m_shared;

    bnet_impl_LockedPtr_bnet_impl_AsyncOperation_bnet_impl_SharedMutex_dtor() : m_target(0), m_shared(0) {}
    ~bnet_impl_LockedPtr_bnet_impl_AsyncOperation_bnet_impl_SharedMutex_dtor();
};

struct TargetObject
{
    uint64_t m_vtable;
    uint64_t m_reserved08;
    uint64_t m_reserved10;
    SharedState* m_shared;

    bnet_impl_LockedPtr_bnet_impl_AsyncOperation_bnet_impl_SharedMutex_dtor bnet_impl_Observable_bnet_impl_AsyncOperation_bnet_BNetError_Get();
};

struct SharedLockGuard
{
    SharedState* m_shared;

    explicit SharedLockGuard(SharedState* shared) : m_shared(shared)
    {
        if (m_shared)
        {
            m_shared->bnet_impl_Mutex_lock();
        }
    }

    ~SharedLockGuard()
    {
        if (m_shared)
        {
            m_shared->bnet_impl_Mutex_unlock();
        }
    }
};

// bnet::_impl::Observer of an asynchronous operation.
struct LocalObserver
{
    TargetObject* m_target;
    uint64_t m_reserved08;
    SharedState* m_shared;

    bool IsValid() const
    {
        if (!m_shared)
        {
            return false;
        }
        SharedLockGuard guard(m_shared);
        return m_target != 0;
    }

    bnet_impl_LockedPtr_bnet_impl_AsyncOperation_bnet_impl_SharedMutex_dtor Get();
};

// src: PDB 1.10.155 0x1425add00
bnet_impl_LockedPtr_bnet_impl_AsyncOperation_bnet_impl_SharedMutex_dtor LocalObserver::Get()
{
    if (!m_shared)
    {
        return bnet_impl_LockedPtr_bnet_impl_AsyncOperation_bnet_impl_SharedMutex_dtor();
    }

    SharedLockGuard outerGuard(m_shared);
    if (IsValid())
    {
        return m_target->bnet_impl_Observable_bnet_impl_AsyncOperation_bnet_BNetError_Get();
    }
    return bnet_impl_LockedPtr_bnet_impl_AsyncOperation_bnet_impl_SharedMutex_dtor();
}
}   // namespace ns_bnet_impl_Observer_Get

// @f4 0x1425addc0
namespace ns_bnet_impl_Observer_Get_2 {
struct LockState
{
    uint32_t m_state;

    void bnet_impl_Mutex_lock();
    void bnet_impl_Mutex_unlock();
};


struct SharedState : RefBase, LockState
{
};

// bnet::_impl::ConstLockedPtr<AsyncOperation, SharedMutex>, named after its destructor.
struct bnet_impl_ConstLockedPtr_dtor
{
    void* m_target;
    SharedState* m_shared;

    bnet_impl_ConstLockedPtr_dtor() : m_target(0), m_shared(0) {}
    ~bnet_impl_ConstLockedPtr_dtor();
};

struct TargetObject
{
    uint64_t m_vtable;
    uint64_t m_reserved08;
    uint64_t m_reserved10;
    SharedState* m_shared;

    bnet_impl_ConstLockedPtr_dtor bnet_impl_Observable_bnet_impl_AsyncOperation_bnet_BNetError_Get_2();
};

struct SharedLockGuard
{
    SharedState* m_shared;

    explicit SharedLockGuard(SharedState* shared) : m_shared(shared)
    {
        if (m_shared)
        {
            m_shared->bnet_impl_Mutex_lock();
        }
    }

    ~SharedLockGuard()
    {
        if (m_shared)
        {
            m_shared->bnet_impl_Mutex_unlock();
        }
    }
};

// bnet::_impl::Observer of an asynchronous operation.
struct LocalObserver
{
    TargetObject* m_target;
    uint64_t m_reserved08;
    SharedState* m_shared;

    bool IsValid() const
    {
        if (!m_shared)
        {
            return false;
        }
        SharedLockGuard guard(m_shared);
        return m_target != 0;
    }

    bnet_impl_ConstLockedPtr_dtor Get() const;
};

// src: PDB 1.10.155 0x1425addc0
bnet_impl_ConstLockedPtr_dtor LocalObserver::Get() const
{
    if (!m_shared)
    {
        return bnet_impl_ConstLockedPtr_dtor();
    }

    SharedLockGuard outerGuard(m_shared);
    if (IsValid())
    {
        return m_target->bnet_impl_Observable_bnet_impl_AsyncOperation_bnet_BNetError_Get_2();
    }
    return bnet_impl_ConstLockedPtr_dtor();
}
}   // namespace ns_bnet_impl_Observer_Get_2

// @f4 0x1425adf00
namespace ns_bnet_impl_Observer_GetTerminationState {
// A lock of the network library; acquiring and releasing are out of line
class BnetLock
{
};

void bnet_impl_Mutex_lock(BnetLock* apLock);
void bnet_impl_Mutex_unlock(BnetLock* apLock);

extern "C" __declspec(dllimport) void _wassert(const wchar_t* apExpression, const wchar_t* apFile, unsigned int auiLine);

// The subject an observer watches; its lock is at 0x10
class Subject
{
public:
    void* unk00;   // 0x00
    void* unk08;   // 0x08
    BnetLock lock;   // 0x10
};

// A non-owning reference to a subject
template <class T>
class SubjectPtr
{
public:
    SubjectPtr(T* apSubject) : m_pSubject(apSubject) {}
    operator bool() const { return m_pSubject != 0; }
    T* operator->() const { return m_pSubject; }

    T* m_pSubject;
};

// An observer: alive while its first field is set, attached to one subject
class Observer
{
public:
    bool IsAlive() const { return unk00 != 0; }

    void* unk00;   // 0x00
    void* unk08;   // 0x08
    Subject* pSubject;   // 0x10
};

// While the subject exists, the observer must not be alive any more.
void** bnet_impl_Observer_GetTerminationState(Observer* apObserver)
{
    SubjectPtr<Subject> subject(apObserver->pSubject);
    if (subject)
    {
        bnet_impl_Mutex_lock(&subject->lock);
        const bool bAlive = apObserver->IsAlive();
        bnet_impl_Mutex_unlock(&subject->lock);
        if (bAlive)
        {
            _wassert(L"!IsAlive()", L"c:\\projects\\tools\\bethesdanet\\current\\bnet-sdk-cpp\\include\\impl\\../impl/pattern/Observer.h", 0x82);
        }
    }
    return &apObserver->unk08;
}
}   // namespace ns_bnet_impl_Observer_GetTerminationState

// @f4 0x1425adff0
namespace ns_bnet_impl_Observer_IsAlive {
// Both thunks end in `jmp [__imp_...]`: the game calls EnterCriticalSection and LeaveCriticalSection through the
// linker's import stubs, not through the IAT slots, so they are declared by address.
void bnet_impl_Mutex_lock(CRITICAL_SECTION* section);   // EnterCriticalSection
void bnet_impl_Mutex_unlock(CRITICAL_SECTION* section);   // LeaveCriticalSection

// src: RTTI ??_R0?AVSharedMutex@_impl@bnet@@@8, vtable 0x14304b690. A reference-counted object of 0x38 bytes that an
// observable shares with its observers: vftable (+0x00), reference count (+0x08) and the critical section (+0x10),
// which the constructor (0x1425e9220) initialises with a spin count of 100 and the destructor (0x1425e9730) deletes.
namespace bnet { namespace _impl {
class SharedMutex
{
public:
    void* vftable;                        // +0x00
    unsigned int m_refCount;              // +0x08
    CRITICAL_SECTION m_criticalSection;   // +0x10
};
} }

// The observer of bnet's observable/observer pair, as far as this function reads it (no RTTI; the shared map names its
// constructor Handle::Handle(Source*) at 0x1425ada70): the observed object (+0x00; the Release of a sibling instance,
// 0x142597100, clears it under the shared mutex and then drops the mutex), an unknown pointer (+0x08) and that mutex
// (+0x10).
class ObservableObserver
{
public:
    bool bnet_impl_Observer_IsAlive() const;

    void* m_pObservable;                        // +0x00
    void* unk08;                                // +0x08
    bnet::_impl::SharedMutex* m_pSharedMutex;   // +0x10
};

// True while the observer still refers to its observable. The reference is read under the shared mutex because Release
// clears it under the same mutex; an observer without a mutex has nothing to lock (and no reference either).
bool ObservableObserver::bnet_impl_Observer_IsAlive() const
{
    bnet::_impl::SharedMutex* mutex = m_pSharedMutex;
    if (!mutex)
        return false;
    bnet_impl_Mutex_lock(&mutex->m_criticalSection);
    bool attached;
    // Q14: both arms assign the same value; kept as a branch, it leaves the mutex pointer in a volatile register and
    // the section's address in a callee-saved one across the two calls, as in the game
    if (m_pSharedMutex != nullptr)
        attached = m_pObservable != nullptr;
    else
        attached = m_pObservable != nullptr;
    bnet_impl_Mutex_unlock(&mutex->m_criticalSection);
    return attached;
}
}   // namespace ns_bnet_impl_Observer_IsAlive

// @f4 0x1425fcc60
namespace ns_bnet_impl_Observer_OnObservableDestruction {
extern "C" void bnet_impl_Mutex_lock(void* self);
extern "C" void bnet_impl_Mutex_unlock(void* self);

struct Cls {
    void* unk00;
    void* unk08;
};

extern "C" void bnet_impl_Observer_OnObservableDestruction(Cls* self, void** src)
{
    void* rbx = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(self) + 0x10);
    if (rbx != nullptr) {
        bnet_impl_Mutex_lock(reinterpret_cast<uint8_t*>(rbx) + 0x10);
    }
    void* rax = *src;
    self->unk00 = nullptr;
    self->unk08 = rax;
    if (rbx != nullptr) {
        bnet_impl_Mutex_unlock(reinterpret_cast<uint8_t*>(rbx) + 0x10);
    }
}
}   // namespace ns_bnet_impl_Observer_OnObservableDestruction
