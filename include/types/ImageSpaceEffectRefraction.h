// ImageSpaceEffectRefraction: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "shared/ImageSpaceEffect.h"
#include "types/ImageSpaceTexture.h"

class BSTriShape;
class ImageSpaceEffectParam;
class ImageSpaceManager;

class ImageSpaceEffectRefraction : public ImageSpaceEffect
{
public:
    virtual ~ImageSpaceEffectRefraction();
    virtual void Setup(ImageSpaceManager *, ImageSpaceEffectParam *);
    static void SetActive();
    virtual bool IsActive() const;
    virtual void Render(BSTriShape *, ImageSpaceEffectParam *);
    virtual bool UpdateParams(ImageSpaceEffectParam *);

    ImageSpaceTexture spRefractionNormalBuffer;   // 0xb0
};   // 0xd8
