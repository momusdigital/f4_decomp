// Functions of bnet/VCCS/Catalog/PageInfo in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <algorithm>
#include <cstring>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <vector>
#include <stdint.h>
#include <xutility>

// @f4 0x142691710
struct Range {
    size_t start;  // 00
    size_t count;  // 08
};

// The last index of the range, or its start when it is empty.
size_t bnet_VCCS_Catalog_PageInfo_GetEndRow(const Range* range)
{
    size_t start = range->start;
    if (range->count) {
        start = start - 1 + range->count;
    }
    return start;
}

// @f4 0x142691750
// Stand-in for the object whose field at +0x08 is handed back.
struct RefTarget {
    void* unk00;    // +0x00
    void* ptr08;    // +0x08
};

void* bnet_VCCS_Catalog_PageInfo_GetPageSize(RefTarget* self)
{
    return self->ptr08;
}

// @f4 0x142691770
struct Object
{
    uint64_t value; // 0x00
};

// Returns the 64-bit field at offset 0x0.
uint64_t bnet_VCCS_Catalog_PageInfo_GetStartRow(const Object* object)
{
    return object->value;
}
