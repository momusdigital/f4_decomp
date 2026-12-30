// Functions of Havok/behavior/custom/modifier/bsdirectat/BSIDirectAtModifierSingleton in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include "hkPlanarPrelude.h"
#include "shared/DispatchObject.h"

// @f4 0x141739870  Havok/behavior/custom/modifier/bsdirectat/BSIDirectAtModifierSingleton.cpp:22
extern const char BSIDirectAtModifierSingleton_vftable[];

DispatchObject* BSIDirectAtModifierSingleton_ctor(DispatchObject* self)
{
    self->dispatch = BSIDirectAtModifierSingleton_vftable;
    return self;
}

// @f4 0x141739890  Havok/behavior/custom/modifier/bsdirectat/BSIDirectAtModifierSingleton.cpp:27
namespace ns_BSIDirectAtModifierSingleton_dtor {
struct BSIDirectAtModifierSingleton {
    char* vptr;               // 0x00
};

// src: reasoned - constructor/destructor step that installs a vtable
extern "C" char BSIDirectAtModifierSingleton_vftable;

void BSIDirectAtModifierSingleton_dtor(BSIDirectAtModifierSingleton* self)
{
    self->vptr = &BSIDirectAtModifierSingleton_vftable;
}
}   // namespace ns_BSIDirectAtModifierSingleton_dtor

// @f4 0x1417398a0
void BSIDirectAtModifierSingleton_dtor(void* apArg1, int apArg2);
void FreeDefaultAlignedAllocation(void* apArg1);

void* BSIDirectAtModifierSingleton_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSIDirectAtModifierSingleton_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        FreeDefaultAlignedAllocation(apArg1);
    }
    return apArg1;
}
