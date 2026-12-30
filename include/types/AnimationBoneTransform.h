// AnimationBoneTransform: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "NiPoint3.h"
#include "shared/NiQuaternion.h"

struct AnimationBoneTransform
{
public:
    NiQuaternion Rotation;   // 0x0
    NiPoint3 Translation;   // 0x10
};   // 0x1c
