// Functions of bnet/ProducerConsumerQueue/QueueInternal in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <windows.h>
#include <assert.h>
#include <atomic>
#include <new>
#include <intrin.h>
#include <algorithm>
#include "BSSpinLock.h"

// @f4 0x1425fbec0
namespace ns_bnet_ProducerConsumerQueue_QueueInternal_ctor {
// Same code as 0x1418f09f0 (matched). Original name unknown.

struct Object;

struct Object
{
    void* m0;
    void* m8;
    void* m10;
};

Object* bnet_ProducerConsumerQueue_QueueInternal_ctor(Object* apArg1)
{
    apArg1->m0 = 0;
    apArg1->m8 = 0;
    apArg1->m10 = 0;
    return apArg1;
}
}   // namespace ns_bnet_ProducerConsumerQueue_QueueInternal_ctor

// @f4 0x1425fc150
// Same code as 0x14019c020 (matched). Original name unknown.
void std_vector_Tidy_Job();

void bnet_ProducerConsumerQueue_QueueInternal_dtor(void)
{
    std_vector_Tidy_Job();
    return;
}

// @f4 0x1425fc920
extern "C" void std_vector_Reserve_Job(void* self, int32_t flag);

struct Container {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
};

extern "C" void bnet_ProducerConsumerQueue_QueueInternal_Enqueue(Container* self, uint64_t param)
{
    uint64_t end = self->unk08;
    uint64_t ptr;

    if (param < end && self->unk00 <= param) {
        ptr = param - self->unk00;
        if (end == self->unk10) {
            std_vector_Reserve_Job(self, 1);
        }
        ptr = (ptr & 0xFFFFFFFFFFFFFFF0ULL) + self->unk00;
    } else {
        if (end == self->unk10) {
            std_vector_Reserve_Job(self, 1);
        }
        ptr = param;
    }

    uint64_t dst = self->unk08;
    if (dst != 0) {
        *(uint64_t*)dst = *(uint64_t*)ptr;
        *(uint64_t*)(dst + 8) = *(uint64_t*)(ptr + 8);
        *(uint64_t*)ptr = 0;
        *(uint64_t*)(ptr + 8) = 0;
    }
    self->unk08 += 0x10;
}

// @f4 0x1425fcbb0
namespace ns_bnet_ProducerConsumerQueue_QueueInternal_IsEmpty {
struct Object
{
    bool bnet_ProducerConsumerQueue_QueueInternal_IsEmpty() const;

    void* first; // 0x00
    void* last; // 0x08
};

// Whether the range is empty.
bool Object::bnet_ProducerConsumerQueue_QueueInternal_IsEmpty() const
{
    return first == last;
}
}   // namespace ns_bnet_ProducerConsumerQueue_QueueInternal_IsEmpty

// @f4 0x1425fcf10
namespace ns_bnet_ProducerConsumerQueue_QueueInternal_Size {
struct Object;

struct Object
{
	unsigned __int64 u0;
	unsigned __int64 u8;
};

unsigned __int64 bnet_ProducerConsumerQueue_QueueInternal_Size(Object* apThis)
{

	return (__int64)(apThis->u8 - apThis->u0) >> 4;
}
}   // namespace ns_bnet_ProducerConsumerQueue_QueueInternal_Size
