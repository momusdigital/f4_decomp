// Functions of bnet/StringCountryPair in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include <utility>

// @f4 0x1425a90d0
struct Object
{
    Object* bnet_StringCountryPair_ctor(void* pointer, uint32_t value);

    void* pointer; // 0x00
    uint32_t value; // 0x08
};

// Constructor.
Object* Object::bnet_StringCountryPair_ctor(void* pointer, uint32_t value)
{
    this->pointer = pointer;
    this->value = value;
    return this;
}
