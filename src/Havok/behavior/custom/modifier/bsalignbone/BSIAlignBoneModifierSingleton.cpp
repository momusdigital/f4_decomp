// Functions of Havok/behavior/custom/modifier/bsalignbone/BSIAlignBoneModifierSingleton in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <xmmintrin.h>
#include <intrin.h>
#include <stdint.h>
#include "hkPlanarPrelude.h"
#include "BSTArray.h"
#include "shared/DispatchObject.h"

// @f4 0x141720f10  Havok/behavior/custom/modifier/bsalignbone/BSIAlignBoneModifierSingleton.cpp:23
extern const char BSIAlignBoneModifierSingleton_vftable[];

DispatchObject* BSIAlignBoneModifierSingleton_ctor(DispatchObject* self)
{
    self->dispatch = BSIAlignBoneModifierSingleton_vftable;
    return self;
}

// @f4 0x141720f30  Havok/behavior/custom/modifier/bsalignbone/BSIAlignBoneModifierSingleton.cpp:30
namespace ns_BSIAlignBoneModifierSingleton_dtor {
struct BSIAlignBoneModifierSingleton {
    char* vptr;               // 0x00
};

// src: reasoned - constructor/destructor step that installs a vtable
extern "C" char BSIAlignBoneModifierSingleton_vftable;

void BSIAlignBoneModifierSingleton_dtor(BSIAlignBoneModifierSingleton* self)
{
    self->vptr = &BSIAlignBoneModifierSingleton_vftable;
}
}   // namespace ns_BSIAlignBoneModifierSingleton_dtor

// @f4 0x141720f40
void BSIAlignBoneModifierSingleton_dtor(void* apArg1, int apArg2);
void FreeDefaultAlignedAllocation(void* apArg1);

void* BSIAlignBoneModifierSingleton_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSIAlignBoneModifierSingleton_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        FreeDefaultAlignedAllocation(apArg1);
    }
    return apArg1;
}
