// X3DAUDIO_LISTENER: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/_D3DVECTOR.h"

struct X3DAUDIO_CONE;

struct X3DAUDIO_LISTENER
{
public:
    _D3DVECTOR OrientFront;   // 0x0
    _D3DVECTOR OrientTop;   // 0xc
    _D3DVECTOR Position;   // 0x18
    _D3DVECTOR Velocity;   // 0x24
    X3DAUDIO_CONE *pCone;   // 0x30
};   // 0x38
