// hkbFootIkControlsModifierUtils: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

class hkbFootIkControlsModifier;
class hkbGeneratorOutput;

class hkbFootIkControlsModifierUtils
{
public:
    static void modifyInternal(hkbFootIkControlsModifier &, hkbGeneratorOutput &, void *, int);
    static void setLegOutputProperties(hkbFootIkControlsModifier &, void *, int);
};   // 0x1
