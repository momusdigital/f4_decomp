// hkbMoveCharacterModifierUtils: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

class hkbGeneratorOutput;
class hkbMoveCharacterModifier;

class hkbMoveCharacterModifierUtils
{
public:
    static void modifyInternal(hkbMoveCharacterModifier &, hkbGeneratorOutput &, float);
};   // 0x1
