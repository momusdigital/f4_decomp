// Functions of bnet/FreeLessHeap in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <windows.h>
#include <intrin.h>
#include <stdint.h>
#include <vector>
#include <assert.h>
#include <string.h>
#include <stddef.h>

// @f4 0x1426436e0
namespace ns_bnet_FreeLessHeap_ctor {
extern "C" void* (*bnet_impl_Memory_s_allocator)(void*);

struct HeapBase {
    HeapBase() {}
    virtual ~HeapBase();
};

struct FreeLessHeap : HeapBase {
    virtual ~FreeLessHeap();
    void* heap;
    void* source;
    void* current;

    // src: PC_PDB_2019 0x1426436e0
    FreeLessHeap(void* allocator);
};

FreeLessHeap::FreeLessHeap(void* allocator)
{
    void* result = bnet_impl_Memory_s_allocator(allocator);
    heap = result;
    source = allocator;
    current = result;
}
}   // namespace ns_bnet_FreeLessHeap_ctor

// @f4 0x142643740
namespace ns_bnet_FreeLessHeap_dtor {
// Memory free callback used by the Bethesda.net heap objects.
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void*);

namespace bnet {

// src: PDB 1.10.155
class IHeap {
public:
    virtual ~IHeap() {}
};

// src: PDB 1.10.155
class FreeLessHeap : public IHeap {
public:
    virtual ~FreeLessHeap();

private:
    void* m_memory;
};

// src: PDB 1.10.155  ??1FreeLessHeap@bnet@@UEAA@XZ
FreeLessHeap::~FreeLessHeap()
{
    ns_bnet_FreeLessHeap_dtor::bnet_impl_detail_ToValue_ctor_helper(m_memory);
}

} // namespace bnet
}   // namespace ns_bnet_FreeLessHeap_dtor

// @f4 0x142643860
extern uint64_t (*bnet_impl_Memory_s_allocator)(uint64_t, uint64_t, uint64_t, uint64_t);

uint64_t bnet_FreeLessHeap_Allocate(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x18);
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg1 + 0x10);
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
    if (!(value1 + arg2 <= (value2 + value3))) {
        return bnet_impl_Memory_s_allocator(arg2, arg2, value1 + arg2, value1);
    }
    *reinterpret_cast<uint64_t*>(arg1 + 0x18) = value1 + arg2;
    return value1;
}

// @f4 0x1426438a0
extern uint64_t (*bnet_impl_detail_ToValue_ctor_helper)(uint64_t, uint64_t, uint64_t);

void bnet_FreeLessHeap_Deallocate(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
    if (arg2 < value1) {
        bnet_impl_detail_ToValue_ctor_helper(arg2, arg2, value1);
        return;
    }
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg1 + 0x10);
    if (arg2 < (value2 + value1)) {
        return;
    }
    bnet_impl_detail_ToValue_ctor_helper(arg2, arg2, value1);
    return;
}
