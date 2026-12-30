// Functions of gamebryo/corelibs/nimain/NiRefObject in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stddef.h>
#include <stdint.h>
#include <string.h>
#include <intrin.h>

// @f4 0x141b94970  gamebryo/corelibs/nimain/NiRefObject.cpp:43
// Deletes a reference-counted object (its scalar deleting destructor, when there is an object).
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.

// src: RTTI (NiRefObject); slots 00-01 and the count after CommonLibF4 NiRefObject.h
class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void NiRefObject_DeleteThis();   // NiRefObject::DeleteThis (src: CommonLibF4 NiRefObject.h, slot 01)

    uint32_t refCount;   // 008
};

void NiRefObject::NiRefObject_DeleteThis()
{
    delete this;
}
