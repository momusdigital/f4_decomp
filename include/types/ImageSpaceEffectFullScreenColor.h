// ImageSpaceEffectFullScreenColor: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "shared/ImageSpaceEffect.h"

class ImageSpaceEffectParam;
class ImageSpaceManager;

class ImageSpaceEffectFullScreenColor : public ImageSpaceEffect
{
public:
    virtual ~ImageSpaceEffectFullScreenColor();
    virtual void Setup(ImageSpaceManager *, ImageSpaceEffectParam *);
    virtual void ReturnTextures();
};   // 0xb0
