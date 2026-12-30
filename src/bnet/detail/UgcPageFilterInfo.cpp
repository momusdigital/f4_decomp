// Functions of bnet/detail/UgcPageFilterInfo in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <stdio.h>
#include <algorithm>

// @f4 0x1426b5330
struct ValuePair {
    uint32_t first;
    uint32_t second;
    uint32_t bnet_detail_UgcPageFilterInfo_GetOrder() const;
};

uint32_t ValuePair::bnet_detail_UgcPageFilterInfo_GetOrder() const
{
    return second;
}

// @f4 0x1426b5340
namespace ns_bnet_detail_UgcPageFilterInfo_GetPage {
struct Object
{
    uint8_t unk00[0x8];
    uint32_t value; // 0x08
};

// Returns the 32-bit field at offset 0x8.
uint32_t bnet_detail_UgcPageFilterInfo_GetPage(const Object* object)
{
    return object->value;
}
}   // namespace ns_bnet_detail_UgcPageFilterInfo_GetPage

// @f4 0x1426b5350
namespace ns_bnet_detail_UgcPageFilterInfo_GetResultCount {
struct Object
{
    uint8_t unk00[0xC];
    uint32_t value; // 0x0C
};

// Returns the 32-bit field at offset 0xC.
uint32_t bnet_detail_UgcPageFilterInfo_GetResultCount(const Object* object)
{
    return object->value;
}
}   // namespace ns_bnet_detail_UgcPageFilterInfo_GetResultCount

// @f4 0x1426b5360
// Stand-in for the owner class until include/ defines it.
struct Owner {
    int value;
};

// Returns the object's value field.
int bnet_detail_UgcPageFilterInfo_GetSort(Owner* self) { return self->value; }
