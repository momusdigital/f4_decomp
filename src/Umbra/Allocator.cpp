// Functions of Umbra/Allocator in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <string.h>
#include <new>
#include "NiExtraData.h"
#include "NiPoint3.h"
#include <stdint.h>
#include <stdlib.h>

// @f4 0x1428a2e90
namespace ns_Umbra_Allocator_ctor {
struct Obj {
    void* m_value;
};

extern "C" char Umbra_Allocator_vftable;
Obj* Umbra_Allocator_ctor(Obj* self) { self->m_value = &Umbra_Allocator_vftable; return self; }
}   // namespace ns_Umbra_Allocator_ctor

// @f4 0x1428a3110
// BSTArrayBase::IAllocatorFunctor constructor. // src: RTTI (vtable ??_7IAllocatorFunctor@BSTArrayBase@@6B@)

extern "C" {
    extern char Umbra_Allocator_vftable[];
}

void Umbra_Allocator_dtor(void* self)
{
    *(void**)self = Umbra_Allocator_vftable;
}
