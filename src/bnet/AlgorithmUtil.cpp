// Functions of bnet/AlgorithmUtil in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include <algorithm>
#include <utility>
#include <stdint.h>

// @f4 0x1425a8070
extern "C" void std_Lower_bound_StringCountryPair(void* self, void* end, void* r8, uint32_t r9d, uint64_t zero);

extern "C" void bnet_impl_AlgorithmUtil_LowerBound(void* self, void* rdx, uint32_t* r8)
{
    uint64_t count = *reinterpret_cast<uint64_t*>(self);
    uint32_t value = *r8;
    void* end = reinterpret_cast<uint8_t*>(self) + 8 + (count << 4);
    void* start = reinterpret_cast<uint8_t*>(self) + 8;
    std_Lower_bound_StringCountryPair(start, end, rdx, value, 0);
}

// @f4 0x1425a80e0
struct Owner {
    int64_t count;
    void bnet_impl_AlgorithmUtil_Sort(uint8_t* flagPtr);
};

void std_Sort_bnet_StringCountryPair_int64_lambda_57038108(uint8_t* __restrict first, uint8_t* last, int64_t count, uint32_t flag);

void Owner::bnet_impl_AlgorithmUtil_Sort(uint8_t* flagPtr)
{
    int64_t count = this->count;
    uint8_t flag = *flagPtr;
    auto t1 = (uint8_t*)this;
    uint8_t* last = (t1 + (count << 4)) + 8;
    uint8_t* first = 8 + (uint8_t*)this;
    int64_t n = (last - first) >> 4;
    std_Sort_bnet_StringCountryPair_int64_lambda_57038108(first, last, n, flag);
}
