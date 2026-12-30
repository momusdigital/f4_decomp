// Functions of bshavok/bhkCharacterStateFlying in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include <xmmintrin.h>
#include "types/hknpCharacterState.h"

// @f4 0x141e14db0  bshavok/bhkCharacterStateFlying.cpp:14
class bhkCharacterStateFlying;

unsigned int bhkCharacterStateFlying_getType(const bhkCharacterStateFlying*)
{
    return hknpCharacterState::HK_CHARACTER_FLYING;
}

// @f4 0x141e14dc0  bshavok/bhkCharacterStateFlying.cpp:23
class bhkCharacterStateFlying;

// src: RTTI (slot 9 of bhkCharacterStateFlying's vtable); the function's name is not known. It does nothing (an empty virtual function).
void bhkCharacterStateFlying_Update(bhkCharacterStateFlying* object)
{
}
