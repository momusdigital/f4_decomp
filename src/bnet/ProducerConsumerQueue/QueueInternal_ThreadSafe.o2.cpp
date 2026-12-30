// Functions of bnet/ProducerConsumerQueue/QueueInternal_ThreadSafe in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include <stdint.h>
#include <intrin.h>
#include <winsock2.h>
#include <memory>
#include <vector>
#include <string.h>

// @f4 0x1425afd50
namespace ns_bnet_ProducerConsumerQueue_QueueInternal_ThreadSafe_dtor_Job {
struct Object {
    uint8_t pad0[0x28];
    uintptr_t vtable;
};

void std_vector_Tidy_Job(Object* obj);
void bnet_impl_Mutex_dtor(Object* obj);

void bnet_ProducerConsumerQueue_QueueInternal_ThreadSafe_dtor_Job(Object* obj)
{
    std_vector_Tidy_Job(reinterpret_cast<Object*>(reinterpret_cast<uintptr_t>(obj) + 0x28));
    bnet_impl_Mutex_dtor(obj);
}
}   // namespace ns_bnet_ProducerConsumerQueue_QueueInternal_ThreadSafe_dtor_Job

// @f4 0x1425f2650
namespace ns_bnet_ProducerConsumerQueue_QueueInternal_ThreadSafe_dtor_BaseCallback {
struct Object {
    uint8_t pad0[0x28];
    uintptr_t vtable;
};

void std_vector_Tidy_BaseCallback(Object* obj);
void bnet_impl_Mutex_dtor(Object* obj);

void bnet_ProducerConsumerQueue_QueueInternal_ThreadSafe_dtor_BaseCallback(Object* obj)
{
    std_vector_Tidy_BaseCallback(reinterpret_cast<Object*>(reinterpret_cast<uintptr_t>(obj) + 0x28));
    bnet_impl_Mutex_dtor(obj);
}
}   // namespace ns_bnet_ProducerConsumerQueue_QueueInternal_ThreadSafe_dtor_BaseCallback
