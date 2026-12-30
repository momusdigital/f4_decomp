// Functions of bsanimation/BSSubGraphDataTypes in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <string>
#include <vector>
#include <ostream>
#include "shared/Pointer.h"

// @f4 0x1414a5ba0  bsanimation/BSSubGraphDataTypes.cpp:15
Pointer* SubgraphHandle_ctor_BSSubGraphDataTypes(Pointer* ptr)
{
    ptr->ptr = nullptr;
    return ptr;
}

// @f4 0x1414a5bc0  bsanimation/BSSubGraphDataTypes.cpp:20
void* SubgraphHandle_ctor_uint64(void** self, void* aulHandle) { *self = aulHandle; return self; }

// @f4 0x1414a5bd0  bsanimation/BSSubGraphDataTypes.cpp:24
Pointer* SubgraphIdentifier_ctor_BSSubGraphDataTypes(Pointer* ptr)
{
    ptr->ptr = nullptr;
    return ptr;
}

// @f4 0x1414a5bf0  bsanimation/BSSubGraphDataTypes.cpp:29
unsigned __int64* SubgraphIdentifier_ctor_uint64(unsigned __int64* destination, unsigned __int64 aulIdentifier)
{
    *destination = aulIdentifier;
    return destination;
}
