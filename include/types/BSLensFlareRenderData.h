// BSLensFlareRenderData: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include "BSTArray_inst.h"
#include "NiPointer.h"

class BSLensFlareSpriteRenderData;

class BSLensFlareRenderData
{
public:
    void LoadTextures();
    void ClearTextures();

    float FadeDistRadiusScale;   // 0x0
    float ColorInfluence;   // 0x4
    BSTArray<NiPointer<BSLensFlareSpriteRenderData>,BSTArrayHeapAllocator> Sprites;   // 0x8
    BSSpinLock Lock;   // 0x20
    unsigned int uiRefCount;   // 0x28
};   // 0x30
