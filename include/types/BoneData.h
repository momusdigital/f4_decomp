// BoneData: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "NiMatrix3.h"
#include "NiPoint3.h"

struct BoneData
{
public:
    NiMatrix3 kLocalBoneRotation;   // 0x0
    NiPoint3 kWorldBoneDir;   // 0x30
    unsigned int uiParentWorldBoneRotationIndex;   // 0x3c
};   // 0x40
