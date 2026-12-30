// Functions of bnet/AsyncOperation in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include <algorithm>
#include <atomic>
#include "BSSpinLock.h"
#include <stdexcept>
#include <bitset>
#include <memory>

// @f4 0x1425fc030
namespace ns_bnet_impl_AsyncOperation_dtor {
// BSTArrayBase::IAllocatorFunctor constructor. // src: RTTI (vtable ??_7IAllocatorFunctor@BSTArrayBase@@6B@)

extern "C" {
    extern char bnet_impl_AsyncOperation_vftable[];
}

void bnet_impl_AsyncOperation_dtor(void* self)
{
    *(void**)self = bnet_impl_AsyncOperation_vftable;
}
}   // namespace ns_bnet_impl_AsyncOperation_dtor

// @f4 0x14264b970
extern unsigned char bnet_impl_AsyncOperation_vftable[];
extern std::atomic<uint64_t> bnet_OperationIdProvider_s_nextId;

uint64_t bnet_impl_AsyncOperation_ctor(uint64_t arg1)
{
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(bnet_impl_AsyncOperation_vftable);
    const uint64_t atomicValue2 = static_cast<uint64_t>((&bnet_OperationIdProvider_s_nextId)->fetch_add(static_cast<uint64_t>(1)));
    *reinterpret_cast<uint64_t*>(arg1 + 0x8) = atomicValue2;
    return arg1;
}
