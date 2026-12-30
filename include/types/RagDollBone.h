// RagDollBone: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "NiPoint3.h"

struct RagDollBone
{
public:
    char iBoneID;   // 0x0
    NiPoint3 BonePos;   // 0x4
    NiPoint3 BoneRot;   // 0x10
};   // 0x1c
