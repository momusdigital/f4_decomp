// ImageSpaceEffectPipboyScreen: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "NiPointer.h"
#include "shared/ImageSpaceEffect.h"

class ImageSpaceEffectParam;
class ImageSpaceManager;
class NiTexture;

class ImageSpaceEffectPipboyScreen : public ImageSpaceEffect
{
public:
    virtual ~ImageSpaceEffectPipboyScreen();
    virtual void Setup(ImageSpaceManager *, ImageSpaceEffectParam *);
    virtual bool UpdateParams(ImageSpaceEffectParam *);
    virtual void ReturnTextures();

    NiPointer<NiTexture> spScanlineTexture;   // 0xb0
    NiPointer<NiTexture> spVScanTexture;   // 0xb8
};   // 0xc0
