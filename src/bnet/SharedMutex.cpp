// Functions of bnet/SharedMutex in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <vector>
#include <atomic>
#include <intrin.h>
#include <stdint.h>
#include <algorithm>
#include <cstring>
#include <new>
#include <assert.h>

// @f4 0x1425e9220
namespace ns_bnet_impl_SharedMutex_ctor {
void bnet_impl_Mutex_ctor(void*);

namespace bnet { namespace _impl {

class RefCount {
public:
    RefCount() { count = 1; }
    virtual ~RefCount();
    std::atomic<int32_t> count;
};

class SharedMutex : public RefCount {
public:
    SharedMutex();
    virtual ~SharedMutex();
    char m_state[0x10];
};

} }

bnet::_impl::SharedMutex::SharedMutex()
{
    bnet_impl_Mutex_ctor(m_state);
}
}   // namespace ns_bnet_impl_SharedMutex_ctor

// @f4 0x1425e9730
namespace ns_bnet_impl_SharedMutex_dtor {
void bnet_impl_Mutex_dtor(void* mutex);

namespace bnet {
namespace _impl {

// src: PDB 1.10.155
class RefCount {
public:
    virtual ~RefCount() { _InterlockedOr(&m_refs, 0); }

    volatile long m_refs;   // src: reasoned
};

class SharedMutex : public RefCount {
protected:
    virtual ~SharedMutex();

    char m_mutex[0x10];   // src: reasoned
};

SharedMutex::~SharedMutex()
{
    bnet_impl_Mutex_dtor(m_mutex);
}

}
}
}   // namespace ns_bnet_impl_SharedMutex_dtor

// @f4 0x1425ea050
namespace ns_bnet_impl_SharedMutex_Create {
extern void* (*bnet_impl_Memory_s_allocator)(size_t);
extern void FreeDefaultAlignedAllocation(void*);
extern void bnet_impl_Mutex_ctor(void*);
extern void bnet_impl_Mutex_dtor(void*);
namespace bnet { namespace _impl {
class RefCount {
public:
 long count; unsigned int reserved;
 RefCount(long initial) { _InterlockedExchange(&count,0); _InterlockedExchange(&count,initial); }
 virtual ~RefCount() { _InterlockedOr(&count,0); }
static void operator delete(void* p) { FreeDefaultAlignedAllocation(p); }
};
class MutexStorage { public: unsigned __int64 fields[5]; MutexStorage(){bnet_impl_Mutex_ctor(this);} ~MutexStorage(){bnet_impl_Mutex_dtor(this);} };
class SharedMutex:public RefCount { public: MutexStorage mutex; SharedMutex():RefCount(1),mutex(){} virtual ~SharedMutex(){} };
}}
bnet::_impl::SharedMutex* bnet_impl_SharedMutex_Create() { return ::new(bnet_impl_Memory_s_allocator(sizeof(bnet::_impl::SharedMutex))) bnet::_impl::SharedMutex; }
}   // namespace ns_bnet_impl_SharedMutex_Create
