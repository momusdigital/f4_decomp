// hkbFootIkSceneModifier: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/hkbSceneModifier.h"

struct hkbSceneCharacters;

class hkbFootIkSceneModifier : public hkbSceneModifier
{
public:
    virtual ~hkbFootIkSceneModifier();
    virtual void modify(hkbSceneCharacters &, float);
};   // 0x10
