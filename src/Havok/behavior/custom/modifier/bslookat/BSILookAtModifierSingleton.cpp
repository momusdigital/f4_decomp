// Functions of Havok/behavior/custom/modifier/bslookat/BSILookAtModifierSingleton in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <xmmintrin.h>
#include <intrin.h>
#include <stdint.h>
#include "hkPlanarPrelude.h"
#include "BSTArray.h"
#include "shared/DispatchObject.h"

// @f4 0x141720f70  Havok/behavior/custom/modifier/bslookat/BSILookAtModifierSingleton.cpp:22
extern const char BSILookAtModifierSingleton_vftable[];

DispatchObject* BSILookAtModifierSingleton_ctor(DispatchObject* self)
{
    self->dispatch = BSILookAtModifierSingleton_vftable;
    return self;
}

// @f4 0x141720f90  Havok/behavior/custom/modifier/bslookat/BSILookAtModifierSingleton.cpp:27
namespace ns_BSILookAtModifierSingleton_dtor {
struct BSILookAtModifierSingleton {
    char* vptr;               // 0x00
};

// src: reasoned - constructor/destructor step that installs a vtable
extern "C" char BSILookAtModifierSingleton_vftable;

void BSILookAtModifierSingleton_dtor(BSILookAtModifierSingleton* self)
{
    self->vptr = &BSILookAtModifierSingleton_vftable;
}
}   // namespace ns_BSILookAtModifierSingleton_dtor

// @f4 0x141720fa0
void BSILookAtModifierSingleton_dtor(void* apArg1, int apArg2);
void FreeDefaultAlignedAllocation(void* apArg1);

void* BSILookAtModifierSingleton_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSILookAtModifierSingleton_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        FreeDefaultAlignedAllocation(apArg1);
    }
    return apArg1;
}
