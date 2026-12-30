// hkbSceneModifierUtils: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

struct hkbSceneCharacters;
class hkbSceneModifier;

class hkbSceneModifierUtils
{
public:
    static void applySceneModifiers(hkbSceneCharacters &, hkbSceneModifier **, int, float);
};   // 0x1
