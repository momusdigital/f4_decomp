// Functions of bnet/UserQueue in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include <stdint.h>

// @f4 0x1425afcf0
extern "C" void bnet_detail_Composite_dtor(void*);
extern "C" const unsigned char bnet_IProducerConsumerQueue_bnet_UniquePtr_bnet_Job_vftable[];

namespace bnet_ProducerConsumerQueue_QueueInternal_ThreadSafe_dtor_Job {
struct JobSlot {
    unsigned char data[0x40];
    ~JobSlot();
};
}

struct Base {
    unsigned char pad[0xe8];
    ~Base() { bnet_detail_Composite_dtor(this); }
};

struct VftBase {
    const unsigned char* vftable;
    ~VftBase() { vftable = bnet_IProducerConsumerQueue_bnet_UniquePtr_bnet_Job_vftable; }
};

struct JobQueue : VftBase {
    unsigned __int64 unk08;
    bnet_ProducerConsumerQueue_QueueInternal_ThreadSafe_dtor_Job::JobSlot jobs[2];
    ~JobQueue() {}
};

struct UserQueue : Base {
    JobQueue queue;
    ~UserQueue() {}
};

// src: PDB 1.10.155 bnet::UserQueue::~UserQueue
void bnet_UserQueue_dtor(UserQueue* self)
{
    self->~UserQueue();
}

// @f4 0x1425f9c90
extern void* bnet_UserQueue_vftable_Job[];
extern void* bnet_UserQueue_vftable_IJobCollection[];
void bnet_Composite_bnet_ta_ThreadSafe_ctor(void* apThis);

void** bnet_UserQueue_ctor(void** apThis)
{
	bnet_Composite_bnet_ta_ThreadSafe_ctor(apThis);
	apThis[0] = bnet_UserQueue_vftable_Job;
	apThis[3] = bnet_UserQueue_vftable_IJobCollection;
	return apThis;
}
