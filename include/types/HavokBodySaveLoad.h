// HavokBodySaveLoad: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "NiPoint3.h"
#include "shared/NiQuaternion.h"

struct HavokBodySaveLoad
{
public:
    NiPoint3 Pos;   // 0x0
    NiQuaternion Rot;   // 0xc
    NiPoint3 LinVel;   // 0x1c
    NiPoint3 AngVel;   // 0x28
    unsigned char cFlags;   // 0x34
    bool bComponentWritten[3];   // 0x35
};   // 0x38
