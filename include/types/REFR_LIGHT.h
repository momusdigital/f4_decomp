// REFR_LIGHT: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "NiPointer.h"

class BSLight;
class NiLight;

struct REFR_LIGHT
{
public:
    NiPointer<NiLight> spLight;   // 0x0
    NiPointer<BSLight> spBSLight;   // 0x8
    float fWantDimmer;   // 0x10
};   // 0x18
