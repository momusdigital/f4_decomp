// Functions of Havok/behavior/custom/modifier/bspassbytargettrigger/BSIPassByTargetTriggerModifierSingleton in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include "hkPlanarPrelude.h"
#include "shared/DispatchObject.h"

// @f4 0x1417398d0  Havok/behavior/custom/modifier/bspassbytargettrigger/BSIPassByTargetTriggerModifierSingleton.cpp:22
extern const char BSIPassByTargetTriggerModifierSingleton_vftable[];

DispatchObject* BSIPassByTargetTriggerModifierSingleton_ctor(DispatchObject* self)
{
    self->dispatch = BSIPassByTargetTriggerModifierSingleton_vftable;
    return self;
}

// @f4 0x1417398f0  Havok/behavior/custom/modifier/bspassbytargettrigger/BSIPassByTargetTriggerModifierSingleton.cpp:27
namespace ns_BSIPassByTargetTriggerModifierSingleton_dtor {
struct BSIPassByTargetTriggerModifierSingleton {
    char* vptr;               // 0x00
};

// src: reasoned - constructor/destructor step that installs a vtable
extern "C" char BSIPassByTargetTriggerModifierSingleton_vftable;

void BSIPassByTargetTriggerModifierSingleton_dtor(BSIPassByTargetTriggerModifierSingleton* self)
{
    self->vptr = &BSIPassByTargetTriggerModifierSingleton_vftable;
}
}   // namespace ns_BSIPassByTargetTriggerModifierSingleton_dtor

// @f4 0x141739900
void BSIPassByTargetTriggerModifierSingleton_dtor(void* apArg1, int apArg2);
void FreeDefaultAlignedAllocation(void* apArg1);

void* BSIPassByTargetTriggerModifierSingleton_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSIPassByTargetTriggerModifierSingleton_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        FreeDefaultAlignedAllocation(apArg1);
    }
    return apArg1;
}
