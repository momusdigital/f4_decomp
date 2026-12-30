// Functions of game/script/bindings/BGSTESObjectCELLBindings in the original source (src: PDB 1.10.155).
#include "f4_common.h"

// @f4 0x1413f7d20  game/script/bindings/BGSTESObjectCELLBindings.cpp:132
// The lower-bound setter.  src: traced callee
extern "C" void TESObjectCELL_SetDataFogNearPlane(void* a3, float f);

// The upper-bound setter.  src: traced callee
extern "C" void TESObjectCELL_SetDataFogFarPlane(void* a3, float f);

// Stores the ordered pair of the two floats on the object.  src: reasoned name
void GameScript_mem_Cell_SetFogPlanes(void* apVM, float auiStackID, void* apSelf, float arg1, float arg2)
{
    float lo = arg1 < arg2 ? arg1 : arg2;
    float hi = arg1 > arg2 ? arg1 : arg2;

    TESObjectCELL_SetDataFogNearPlane(apSelf, lo);
    TESObjectCELL_SetDataFogFarPlane(apSelf, hi);
}
