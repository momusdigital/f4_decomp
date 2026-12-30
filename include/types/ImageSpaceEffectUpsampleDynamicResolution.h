// ImageSpaceEffectUpsampleDynamicResolution: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "shared/ImageSpaceEffect.h"

class BSTriShape;
class ImageSpaceEffectParam;
class ImageSpaceManager;

class ImageSpaceEffectUpsampleDynamicResolution : public ImageSpaceEffect
{
public:
    virtual ~ImageSpaceEffectUpsampleDynamicResolution();
    virtual void Setup(ImageSpaceManager *, ImageSpaceEffectParam *);
    virtual void Render(BSTriShape *, ImageSpaceEffectParam *);
};   // 0xb0
