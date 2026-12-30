// ImageSpaceEffectModMenu: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "NiPointer.h"
#include "shared/ImageSpaceEffect.h"

class NiTexture;

class ImageSpaceEffectModMenu : public ImageSpaceEffect
{
public:
    virtual ~ImageSpaceEffectModMenu();
    virtual void ReturnTextures();

    NiPointer<NiTexture> spEffectsTexture;   // 0xb0
    NiPointer<NiTexture> spVScanTexture;   // 0xb8
};   // 0xc0
