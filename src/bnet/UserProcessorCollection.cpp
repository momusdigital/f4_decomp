// Functions of bnet/UserProcessorCollection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include <stdint.h>
#include <type_traits>
#include <algorithm>
#include <cstring>
#include <intrin.h>
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <memory>
#include <windows.h>
#include <bitset>
#include <atomic>
#include <vector>
#include <chrono>

// @f4 0x1425afc90
namespace ns_bnet_UserProcessorCollection_dtor {
// src: reasoned name 0x1425afc90

namespace bnet {
class Job;

template <typename T>
class UniquePtr {
};

template <typename T>
class IProducerConsumerQueue {
public:
    virtual ~IProducerConsumerQueue() {}
};
}

struct _bnet_ProducerConsumerQueue_QueueInternal_ThreadSafe_dtor_Job {
    uint8_t pad[0x40];
    ~_bnet_ProducerConsumerQueue_QueueInternal_ThreadSafe_dtor_Job();
};

class JobQueueImpl : public bnet::IProducerConsumerQueue<bnet::UniquePtr<bnet::Job>> {
public:
    uint64_t pad_08;
    _bnet_ProducerConsumerQueue_QueueInternal_ThreadSafe_dtor_Job m_buffers[2];
};

class _bnet_detail_Composite_dtor {
public:
    uint8_t pad[0xe8];
    ~_bnet_detail_Composite_dtor();
};

// the worker with nothing of its own to destroy
class JobWorker : public _bnet_detail_Composite_dtor {
public:
    ~JobWorker() {}
};

class JobQueueHolder : public JobWorker {
public:
    JobQueueImpl m_queue;

    ~JobQueueHolder();
};

JobQueueHolder::~JobQueueHolder()
{
}
}   // namespace ns_bnet_UserProcessorCollection_dtor

// @f4 0x1425f9c60
extern void* bnet_UserProcessorCollection_vftable_Job[];
extern void* bnet_UserProcessorCollection_vftable_IJobCollection[];
void bnet_Composite_bnet_ta_ThreadSafe_ctor(void* apThis);

void** bnet_UserProcessorCollection_ctor(void** apThis)
{
	bnet_Composite_bnet_ta_ThreadSafe_ctor(apThis);
	apThis[0] = bnet_UserProcessorCollection_vftable_Job;
	apThis[3] = bnet_UserProcessorCollection_vftable_IJobCollection;
	return apThis;
}

// @f4 0x1425fa2c0
namespace ns_bnet_UserProcessorCollection_AddUser {
extern void* (*bnet_impl_Memory_s_allocator)(size_t uiSize);

namespace bnet
{
class Job;
class Network;
class UserProcessor;

// src: reasoned from bnet_impl_UniquePtrFactory_Create_bnet_UserProcessor (builds {object, deleter}), from the destructor bnet_UniquePtr_bnet_UserProcessor_dtor that the unwind
// code of this function calls (it tests the deleter, then empties the pointer) and from bnet::Network::Pick, which
// empties an element of a UniquePtr array field by field. The owning pointer, 0x10 bytes: the object at +0, the
// deleter function at +8.
template <class T>
class UniquePtr
{
public:
    UniquePtr() : m_ptr(nullptr), m_deleter(nullptr) {}
    UniquePtr(T* apPtr, void (*apDeleter)(T*)) : m_ptr(apPtr), m_deleter(apDeleter) {}

    // A copy of a non-const pointer hands the object over: the copy owns it from then on and the source is left
    // empty, as a queue entry moved out by Network::Pick is
    // Q14: the argument of IJobCollection::Submit is such a copy of the local pointer, which leaves it empty
    UniquePtr(UniquePtr& arOther) : m_ptr(arOther.m_ptr), m_deleter(arOther.m_deleter)
    {
        arOther.m_ptr = nullptr;
        arOther.m_deleter = nullptr;
    }

    ~UniquePtr()
    {
        if (m_deleter)
        {
            m_deleter(m_ptr);
            m_ptr = nullptr;
        }
    }

    T* Get() const { return m_ptr; }

private:
    T* m_ptr;
    void (*m_deleter)(T*);
};

// src: RTTI. The primary base of the flows and processors: 0x18 bytes; the IJobCollection subobject of a processor
// follows it at +0x18
class Job
{
public:
    virtual ~Job();

    void* unk08;
    void* unk10;
};

// src: RTTI. A collection of jobs. Its first slot queues a job (0x1425ecd40): it hands the owning pointer, taken
// by value, to the third slot of the object that the collection's Job slot 8 returns, then destroys the emptied
// argument
class IJobCollection
{
public:
    virtual void Submit(UniquePtr<UserProcessor> aProcessor);
};

// src: RTTI. Job at +0, IJobCollection at +0x18 (the constructor bnet_UserProcessor_ctor stores both vtables); 0x1b8 bytes.
// The second constructor parameter points at the network pointer, which is kept at +0x1a8
class UserProcessor : public Job, public IJobCollection
{
public:
    UserProcessor(void* apUser, void* const* appNetwork);

    std::aligned_storage<0x178 - 0x20, 8>::type unk020;
    std::aligned_storage<0x188 - 0x178, 8>::type unk178; // built by bnet_UserProvider_ctor_User from apUser
    std::aligned_storage<0x190 - 0x188, 8>::type unk188; // built by bnet_impl_WinSRWMutex_ctor
    void* unk190;
    bool unk198;
    void* unk1a0;
    Network* unk1a8; // *appNetwork
    std::aligned_storage<0x1b8 - 0x1b0, 8>::type unk1b0;
};

// src: reasoned. bnet::Network (RTTI) holds the UserProcessorCollection at +0x1a950: bnet_InternalBNet_AddUser adds 0x1a950
// to the network pointer that the global bnet_g_bnet holds. The slot at +0x15d8 receives the job collection of
// the processor being added
class Network
{
public:
    std::aligned_storage<0x15d8, 8>::type unk000;
    IJobCollection* unk15d8;
};

// src: reasoned from the first parameter: an object whose first field is the network the processor works for
class User
{
public:
    Network* m_network;
};

// src: RTTI (??_7UserProcessorCollection@bnet@@6BJob@1@@ and ...IJobCollection@1@@): Job at +0, IJobCollection at
// +0x18
class UserProcessorCollection : public Job, public IJobCollection
{
public:
    void bnet_UserProcessorCollection_AddUser(User* apUser, Network* const* appNetwork);
};
}

// src: reasoned from its body: calls the processor's first virtual slot with 0 and frees the memory
void bnet_impl_Memory_Deleter_bnet_UserProcessor(bnet::UserProcessor* apProcessor);

// src: reasoned from its body: wraps a processor in the owning pointer with the deleter bnet_impl_Memory_Deleter_bnet_UserProcessor.
// Q14: defined here as the game's own function rather than only declared: with its body in the file the call
// stays a call and the local pointer keeps its value across the store through the network
bnet::UniquePtr<bnet::UserProcessor> bnet_impl_UniquePtrFactory_Create_bnet_UserProcessor(bnet::UserProcessor* apProcessor)
{
    return bnet::UniquePtr<bnet::UserProcessor>(apProcessor, &bnet_impl_Memory_Deleter_bnet_UserProcessor);
}

// src: reasoned: creates the user's processor, publishes its job collection in the network's slot and queues the
// processor on this collection
void bnet::UserProcessorCollection::bnet_UserProcessorCollection_AddUser(User* apUser, Network* const* appNetwork)
{
    UniquePtr<UserProcessor> pOwned = bnet_impl_UniquePtrFactory_Create_bnet_UserProcessor(
        new (bnet_impl_Memory_s_allocator(sizeof(UserProcessor))) UserProcessor(apUser, reinterpret_cast<void* const*>(appNetwork)));
    apUser->m_network->unk15d8 = pOwned.Get();
    Submit(pOwned);
}
}   // namespace ns_bnet_UserProcessorCollection_AddUser

// @f4 0x14264a830
struct Guard;
struct Record { unsigned __int64 field00; unsigned __int64 field08; unsigned int field10; long count; };
extern void bnet_detail_implComposite_bnet_ta_ThreadSafe_JobSharedLock(Record*,Guard*);
extern bool bnet_detail_Composite_DoIsCompleted(Record*);
extern void bnet_impl_WinSRWMutex_unlock_shared(void*);
struct Guard { void* lock; Guard(Record* object) { bnet_detail_implComposite_bnet_ta_ThreadSafe_JobSharedLock(object,this); } ~Guard() { if(lock) bnet_impl_WinSRWMutex_unlock_shared(lock); } };
bool bnet_JobProcessorCollection_DoIsCompleted(Record* object) {
 bool result;
 { Guard guard(object); result=bnet_detail_Composite_DoIsCompleted(object); }
 return result && _InterlockedOr(&object->count,0) != 0;
}
