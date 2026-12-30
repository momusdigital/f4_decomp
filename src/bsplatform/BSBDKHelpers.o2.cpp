// Functions of bsplatform/BSBDKHelpers in the original source (src: PDB 1.10.155).
#define _VARIADIC_MAX 10
#include "f4_common.h"
#include <algorithm>
#include <stdarg.h>
#include <string.h>

// @f4 0x1425a7f00
struct Entry {
    uint64_t first;
    uint64_t second;
};

struct Container {
    uint64_t count;
    Entry items[1];
};

void std_Sort_bnet_StringCountryPair_int64_lambda_57038108(Entry* begin, Entry* end, int64_t count, int32_t flag);

void std_Sort_bnet_StringCountryPair_int64_lambda_57038108_caller(Container* self)
{
    uint64_t count = self->count;
    Entry* end = (Entry*)((uint8_t*)self + 8) + count;
    self = (Container*)((uint8_t*)self + 8);
    std_Sort_bnet_StringCountryPair_int64_lambda_57038108((Entry*)self, end, end - (Entry*)self, 0);
}

// @f4 0x1425a7f30
int bnet_impl_StringUtil_Compare_char(const void* first, const void* second);

// Answers whether the first held value orders before the second (bnet_impl_StringUtil_Compare_char is negative).
bool bnet_impl_StringUtil_Compare_caller(void* const* first, void* const* second)
{
    return bnet_impl_StringUtil_Compare_char(*first, *second) < 0;
}
