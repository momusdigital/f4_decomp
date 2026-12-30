// hkbHandIkSceneModifier: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/hkbSceneModifier.h"

struct hkbSceneCharacters;

class hkbHandIkSceneModifier : public hkbSceneModifier
{
public:
    virtual ~hkbHandIkSceneModifier();
    virtual void modify(hkbSceneCharacters &, float);
};   // 0x10
