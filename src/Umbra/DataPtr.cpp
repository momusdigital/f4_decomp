// Functions of Umbra/DataPtr in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <string.h>
#include <new>
#include "NiExtraData.h"
#include "NiPoint3.h"
#include <stdint.h>
#include <stdlib.h>

// @f4 0x1428a2ec0
namespace ns_Umbra_DataPtr_ctor_uint {
struct Self {
    int value;
};

// src: reasoned - stores a dword and returns the object
Self* Umbra_DataPtr_ctor_uint(Self* self, int value)
{
    self->value = value;
    return self;
}
}   // namespace ns_Umbra_DataPtr_ctor_uint

// @f4 0x1428a2ed0
struct Integer {
    int value;
};

Integer* Umbra_DataPtr_ctor(Integer* integer)
{
    integer->value = 0;
    return integer;
}

// @f4 0x1428a3250
struct Obj {
    int m_value;
};

bool Umbra_DataPtr_operator_not(Obj* self) { return self->m_value == 0; }

// @f4 0x1428a3c90
// Returns base + the offset at the start of the record, or null when the offset is 0.
char* Umbra_DataPtr_getAddr(const uint32_t* record, char* base)
{
    uint32_t offset = *record;
    if (!offset) {
        return 0;
    }
    return base + offset;
}

// @f4 0x1428a3ca0
// Returns base + the offset at the start of the record, or null when the offset is 0.
char* Umbra_DataPtr_getAddr_2(const uint32_t* record, char* base)
{
    uint32_t offset = *record;
    if (!offset) {
        return 0;
    }
    return base + offset;
}

// @f4 0x1428a3cb0
namespace ns_Umbra_DataPtr_getAddrNoCheck {
struct Self {

    unsigned int value;
};

// src: reasoned - widens the dword field and adds the argument
unsigned long long Umbra_DataPtr_getAddrNoCheck(Self* self, unsigned long long other)
{
    return self->value + other;
}
}   // namespace ns_Umbra_DataPtr_getAddrNoCheck
