// ImageSpaceEffectGetHit: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "shared/ImageSpaceEffect.h"
#include "types/ImageSpaceTexture.h"

class ImageSpaceEffectParam;

class ImageSpaceEffectGetHit : public ImageSpaceEffect
{
public:
    virtual ~ImageSpaceEffectGetHit();
    virtual bool UpdateParams(ImageSpaceEffectParam *);

    float *pfData;   // 0xb0
    ImageSpaceTexture pBufferA[2];   // 0xb8
};   // 0x108
