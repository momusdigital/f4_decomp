// Functions of bnet/Observable in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <new>
#include <stdint.h>
#include <intrin.h>
#include <windows.h>
#include <assert.h>
#include <atomic>
#include <algorithm>

// @f4 0x1425adc80
namespace ns_bnet_impl_Observable_bnet_impl_AsyncOperation_bnet_BNetError_Get {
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

class LockedList;

struct ListGuard
{
	ListGuard(LockedList* a_list, SharedLock* a_lock) : list(a_list), lock(a_lock)
	{
		if (lock)
			lock->mutex.bnet_impl_Mutex_lock();
	}

	~ListGuard()
	{
		if (lock)
			lock->mutex.bnet_impl_Mutex_unlock();
	}

	LockedList* list;  // 00
	SharedLock* lock;  // 08
};

class LockedList
{
public:
	ListGuard bnet_impl_Observable_bnet_impl_AsyncOperation_bnet_BNetError_Get();

	uint64_t    unk00;  // 00
	uint64_t    unk08;  // 08
	uint64_t    unk10;  // 10
	SharedLock* lock;   // 18
};

ListGuard LockedList::bnet_impl_Observable_bnet_impl_AsyncOperation_bnet_BNetError_Get()
{
	return ListGuard(this, lock);
}
}   // namespace ns_bnet_impl_Observable_bnet_impl_AsyncOperation_bnet_BNetError_Get

// @f4 0x1425adcc0
namespace ns_bnet_impl_Observable_bnet_impl_AsyncOperation_bnet_BNetError_Get_2 {
// solved-twin starting_draft (f4decomp maintainers), ported by TW-twin-1 (kylechoidev)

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

class LockedList;

struct ListGuard
{
	ListGuard(LockedList* a_list, SharedLock* a_lock) : list(a_list), lock(a_lock)
	{
		if (lock)
			lock->mutex.bnet_impl_Mutex_lock();
	}

	~ListGuard()
	{
		if (lock)
			lock->mutex.bnet_impl_Mutex_unlock();
	}

	LockedList* list;  // 00
	SharedLock* lock;  // 08
};

class LockedList
{
public:
	ListGuard bnet_impl_Observable_bnet_impl_AsyncOperation_bnet_BNetError_Get_2();

	uint64_t    unk00;  // 00
	uint64_t    unk08;  // 08
	uint64_t    unk10;  // 10
	SharedLock* lock;   // 18
};

ListGuard LockedList::bnet_impl_Observable_bnet_impl_AsyncOperation_bnet_BNetError_Get_2()
{
	return ListGuard(this, lock);
}
}   // namespace ns_bnet_impl_Observable_bnet_impl_AsyncOperation_bnet_BNetError_Get_2

// @f4 0x1425fbc90
namespace ns_bnet_impl_Observable_bnet_impl_AsyncOperation_bnet_BNetError_ctor {
extern void* (*bnet_impl_Memory_s_allocator)(unsigned int size);

namespace bnet { enum BNetError { kNoError = 0 }; }

namespace bnet { namespace _impl {

class RefCount
{
public:
    RefCount()
    {
        count = 1;
    }
    virtual ~RefCount();
    std::atomic<long> count;        // 0x08
};

namespace bnet_impl_Mutex_ctor { class Mutex { public: Mutex(); char nativeMutex[0x28]; }; }

class SharedMutex : public RefCount
{
public:
    SharedMutex() {}
    virtual ~SharedMutex();
    bnet_impl_Mutex_ctor::Mutex mutex;  // 0x10
};

class AsyncOperation;

namespace bnet_impl_AsyncOperation_ctor { class ObservableBase { public: ObservableBase(); virtual ~ObservableBase(); void* owner; }; }

template <class T, class E>
class Observable : public bnet_impl_AsyncOperation_ctor::ObservableBase
{
public:
    Observable();
    virtual ~Observable() {}
    void* observer;
    SharedMutex* pMutex;        // 0x18
};

// src: RTTI
template<> Observable<AsyncOperation, BNetError>::Observable()
{
    observer = 0;
    void* memory = bnet_impl_Memory_s_allocator(sizeof(SharedMutex));
    pMutex = ::new (memory) SharedMutex;
}


}}
}   // namespace ns_bnet_impl_Observable_bnet_impl_AsyncOperation_bnet_BNetError_ctor

// @f4 0x1425fbf40
namespace ns_bnet_impl_Observable_bnet_impl_AsyncOperation_bnet_BNetError_dtor {
namespace bnet { enum BNetError { kNoError = 0 }; }

namespace bnet { namespace _impl {

class AsyncOperation
{
public:
    virtual ~AsyncOperation() {}
    void* pad08;
};

template <class T, class E>
class Observable;

}}

void bnet_impl_Observable_bnet_impl_AsyncOperation_bnet_BNetError_Destroy(void* self);

namespace bnet { namespace _impl {

template <class T, class E>
class Observable : public T
{
public:
    virtual ~Observable() { bnet_impl_Observable_bnet_impl_AsyncOperation_bnet_BNetError_Destroy(this); }
    void bnet_impl_Observable_bnet_impl_AsyncOperation_bnet_BNetError_dtor();
    void* node;                 // 0x10
    void* shared;               // 0x18
    void* value;                // 0x20
};

template <>
void Observable<AsyncOperation, BNetError>::bnet_impl_Observable_bnet_impl_AsyncOperation_bnet_BNetError_dtor()
{
    this->Observable<AsyncOperation, BNetError>::~Observable();
}

}}
}   // namespace ns_bnet_impl_Observable_bnet_impl_AsyncOperation_bnet_BNetError_dtor

// @f4 0x1425fc630
namespace ns_bnet_impl_Observable_bnet_impl_AsyncOperation_bnet_BNetError_Destroy {
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void*);

void bnet_impl_Mutex_lock(void* lock);
void bnet_impl_Mutex_unlock(void* lock);

struct Shared
{
    virtual void Destroy(int flags);
    int refCount;               // 0x08
    uint8_t pad0c[4];
    uint8_t lock[8];            // 0x10
};

struct Node
{
    void* next;                 // 0x00
    void* value;                // 0x08
    Shared* guard;    // 0x10
};

struct Obj
{
    uint8_t pad00[0x10];
    Node* node;       // 0x10
    Shared* shared;   // 0x18
    void* value;                // 0x20

    void bnet_impl_Observable_bnet_impl_AsyncOperation_bnet_BNetError_Destroy();
};

struct Lock
{
    Shared* s;
    explicit Lock(Shared* p) : s(p) { bnet_impl_Mutex_lock(s->lock); }
    ~Lock() { bnet_impl_Mutex_unlock(s->lock); }
};

void Obj::bnet_impl_Observable_bnet_impl_AsyncOperation_bnet_BNetError_Destroy()
{
    if (shared)
    {
        {
            Lock outer(shared);
            Node* n = node;
            if (n)
            {
                Shared* g = n->guard;
                if (g)
                    bnet_impl_Mutex_lock(g->lock);
                n->value = value;
                n->next = 0;
                if (g)
                    bnet_impl_Mutex_unlock(g->lock);
            }
        }
        Shared* r = shared;
        if (_InterlockedDecrement((long*)&r->refCount) <= 0 && r)
        {
            r->Destroy(0);
            bnet_impl_detail_ToValue_ctor_helper(r);
        }
        shared = 0;
    }
}
}   // namespace ns_bnet_impl_Observable_bnet_impl_AsyncOperation_bnet_BNetError_Destroy

// @f4 0x1425fcf20
void bnet_impl_Observable_bnet_impl_AsyncOperation_bnet_BNetError_Destroy();

void bnet_impl_Observable_StartDestruction(void)
{
    bnet_impl_Observable_bnet_impl_AsyncOperation_bnet_BNetError_Destroy();
    return;
}
