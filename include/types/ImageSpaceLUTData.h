// ImageSpaceLUTData: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSFixedString.h"
#include "NiPointer.h"

class NiTexture;

struct ImageSpaceLUTData
{
public:
    BSFixedString pFilenameA[4];   // 0x0
    float fWeightA[4];   // 0x20
    NiPointer<NiTexture> spTextureA[4];   // 0x30
    void *pTextureA[4];   // BSGraphics::Texture *, 0x50
};   // 0x70
