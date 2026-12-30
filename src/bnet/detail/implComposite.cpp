// Functions of bnet/detail/implComposite in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include <stdint.h>
#include <type_traits>
#include <algorithm>
#include <cstring>
#include <intrin.h>
#include <windows.h>
#include <assert.h>
#include <atomic>
#include "BSSpinLock.h"

// @f4 0x1425af980
void bnet_detail_Composite_dtor();

void bnet_detail_implComposite_bnet_ta_ThreadSafe_dtor(void)
{
    bnet_detail_Composite_dtor();
    return;
}

// @f4 0x1425f96e0
namespace ns_bnet_detail_implComposite_bnet_ta_ThreadSafe_ctor {
namespace bnet {

namespace ta {
struct ThreadSafe;
}

class Job
{
public:
    virtual ~Job();

    Job* volatile m_next;          // 08, cleared with xchg by the ctor
    volatile long m_state;         // 10
    volatile long m_refCount;      // 14
};

class IJobCollection
{
public:
    virtual ~IJobCollection();
};

namespace _detail {
// bnet::_detail::Composite (src: RTTI ??_7Composite@_detail@bnet@@), built by the unbound constructor at this address
namespace bnet_detail_Composite_ctor {
class Composite : public Job, public IJobCollection
{
public:
    Composite();
    virtual ~Composite();

    char m_children[0xe0 - 0x20];  // 20, first four pointers zeroed by the ctor
};
}
}

// member at 0xe0, built by the unbound constructor at this address
namespace bnet_impl_WinSRWMutex_ctor {
struct JobList
{
    JobList();
    ~JobList();
};
}

namespace _detail {

template<class Policy>
class implComposite : public bnet_detail_Composite_ctor::Composite
{
public:
    implComposite();

    bnet_impl_WinSRWMutex_ctor::JobList m_jobs;
};

// src: RTTI ??_7?$implComposite@UThreadSafe@ta@bnet@@@_detail@bnet@@6BJob@2@@
template<>
implComposite<ta::ThreadSafe>::implComposite()
{
}

} // namespace _detail
} // namespace bnet
}   // namespace ns_bnet_detail_implComposite_bnet_ta_ThreadSafe_ctor

// @f4 0x1425faa50
namespace ns_bnet_detail_implComposite_bnet_ta_ThreadSafe_ClearCompletedJobs {
__declspec(noalias) void bnet_detail_implComposite_bnet_ta_ThreadSafe_JobLock(void*, void* __restrict);
void bnet_detail_Composite_ClearCompletedJobs(void*);
void bnet_impl_WinSRWMutex_unlock(void*);

struct LockGuard
{
    void* mLock;

    LockGuard(void* owner) { bnet_detail_implComposite_bnet_ta_ThreadSafe_JobLock(owner, &mLock); }
    ~LockGuard() { if (mLock != 0) bnet_impl_WinSRWMutex_unlock(mLock); }
};

void bnet_detail_implComposite_bnet_ta_ThreadSafe_ClearCompletedJobs(void* apArg1)
{
    LockGuard guard(apArg1);
    bnet_detail_Composite_ClearCompletedJobs(apArg1);
}
}   // namespace ns_bnet_detail_implComposite_bnet_ta_ThreadSafe_ClearCompletedJobs

// @f4 0x1425fab80
namespace ns_bnet_detail_implComposite_bnet_ta_ThreadSafe_DoAbort {
__declspec(noalias) void bnet_detail_implComposite_bnet_ta_ThreadSafe_JobLock(void* self, void* __restrict out);
void bnet_detail_Composite_DoAbort(void* self);
void bnet_impl_WinSRWMutex_unlock(void* lock);

struct Guard {
    void* state;
    Guard(void* self) { bnet_detail_implComposite_bnet_ta_ThreadSafe_JobLock(self, &state); }
    ~Guard() { if (state) bnet_impl_WinSRWMutex_unlock(state); }
};

void bnet_detail_implComposite_bnet_ta_ThreadSafe_DoAbort(void* self)
{
    Guard guard(self);
    bnet_detail_Composite_DoAbort(self);
}
}   // namespace ns_bnet_detail_implComposite_bnet_ta_ThreadSafe_DoAbort

// @f4 0x1425fabc0
namespace ns_bnet_detail_implComposite_bnet_ta_ThreadSafe_DoIsCompleted {
void bnet_detail_implComposite_bnet_ta_ThreadSafe_JobSharedLock(const void* self, void* lock);
bool bnet_detail_Composite_DoIsCompleted(const void* self);
void bnet_impl_WinSRWMutex_unlock_shared(void* lockPtr);

namespace bnet {
    namespace ta {
        struct ThreadSafe {};
    }

    namespace _detail {
        struct ScopedLock {
            void* ptr;
            ScopedLock(const void* owner) {
                bnet_detail_implComposite_bnet_ta_ThreadSafe_JobSharedLock(owner, this);
            }
            ~ScopedLock() {
                if (ptr != nullptr) {
                    bnet_impl_WinSRWMutex_unlock_shared(ptr);
                }
            }
        };

        template <class T>
        class implComposite {
        public:
            virtual void v0() = 0;
            virtual void v1() = 0;
            virtual void v2() = 0;
            virtual void v3() = 0;
            virtual void v4() = 0;
            // src: RTTI (virtual slot 5 on bnet::_detail::implComposite<bnet::ta::ThreadSafe>)
            virtual bool DoIsCompleted();
        };

        template <class T>
        bool implComposite<T>::DoIsCompleted() {
            ScopedLock lock(this);
            return bnet_detail_Composite_DoIsCompleted(this);
        }
    }
}

template bool bnet::_detail::implComposite<bnet::ta::ThreadSafe>::DoIsCompleted();
}   // namespace ns_bnet_detail_implComposite_bnet_ta_ThreadSafe_DoIsCompleted

// @f4 0x1425fad00
namespace ns_bnet_detail_implComposite_bnet_ta_ThreadSafe_DoPump {
__declspec(noalias) void bnet_detail_implComposite_bnet_ta_ThreadSafe_JobLock(void* self, void* __restrict out);
unsigned int bnet_detail_Composite_DoPump(void* self);
void bnet_impl_WinSRWMutex_unlock(void* lock);

struct Guard {
    void* state;
    Guard(void* self) { bnet_detail_implComposite_bnet_ta_ThreadSafe_JobLock(self, &state); }
    ~Guard() { if (state) bnet_impl_WinSRWMutex_unlock(state); }
};

void bnet_detail_implComposite_bnet_ta_ThreadSafe_DoPump(void* self)
{
    Guard guard(self);
    bnet_detail_Composite_DoPump(self);
}
}   // namespace ns_bnet_detail_implComposite_bnet_ta_ThreadSafe_DoPump

// @f4 0x1425faee0
namespace ns_bnet_detail_implComposite_bnet_ta_ThreadSafe_JobLock {
extern "C" void bnet_impl_WinSRWMutex_lock(void* apLock);

struct Mutex { char pad00[8]; };
struct Holder { char pad00[0xe0]; Mutex lock; };
struct Result { Mutex* ptr; };

struct ZeroLocal { volatile int value; char pad[12]; };

// src: PDB 1.10.155
Result* bnet_detail_implComposite_bnet_ta_ThreadSafe_JobLock(Holder* self, Result* out)
{
    Mutex* lock = &self->lock;
    ZeroLocal zero;
    zero.value = 0;
    out->ptr = lock;
    if (lock != 0)
        bnet_impl_WinSRWMutex_lock(lock);
    return out;
}
}   // namespace ns_bnet_detail_implComposite_bnet_ta_ThreadSafe_JobLock

// @f4 0x1425faf10
namespace ns_bnet_detail_implComposite_bnet_ta_ThreadSafe_JobSharedLock {
extern "C" void bnet_impl_WinSRWMutex_lock_shared(void* apLock);

struct Mutex { char pad00[8]; };
struct Holder { char pad00[0xe0]; Mutex lock; };
struct Result { Mutex* ptr; };

struct ZeroLocal { volatile int value; char pad[12]; };

// src: PDB 1.10.155
Result* bnet_detail_implComposite_bnet_ta_ThreadSafe_JobSharedLock(Holder* self, Result* out)
{
    Mutex* lock = &self->lock;
    ZeroLocal zero;
    zero.value = 0;
    out->ptr = lock;
    if (lock != 0)
        bnet_impl_WinSRWMutex_lock_shared(lock);
    return out;
}
}   // namespace ns_bnet_detail_implComposite_bnet_ta_ThreadSafe_JobSharedLock

// @f4 0x1425fbdb0
extern void* bnet_detail_implComposite_bnet_ta_NonThreadSafe_vftable_Job[];
extern void* bnet_detail_implComposite_bnet_ta_NonThreadSafe_vftable_IJobCollection[];
void bnet_detail_Composite_ctor(void* apThis);

void** bnet_detail_implComposite_bnet_ta_NonThreadSafe_ctor(void** apThis)
{
	bnet_detail_Composite_ctor(apThis);
	apThis[0] = bnet_detail_implComposite_bnet_ta_NonThreadSafe_vftable_Job;
	apThis[3] = bnet_detail_implComposite_bnet_ta_NonThreadSafe_vftable_IJobCollection;
	return apThis;
}

// @f4 0x1425fc020
namespace ns_bnet_detail_implComposite_bnet_ta_NonThreadSafe_dtor {
namespace bnet { namespace _detail {
struct Composite {
    virtual ~Composite();
};
} }

// src: reasoned tail-call wrapper for bnet::_detail::Composite::~Composite
void __cdecl CompositeDestructorThunk(bnet::_detail::Composite* composite)
{
    composite->bnet::_detail::Composite::~Composite();
}
}   // namespace ns_bnet_detail_implComposite_bnet_ta_NonThreadSafe_dtor
