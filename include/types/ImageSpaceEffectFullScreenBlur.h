// ImageSpaceEffectFullScreenBlur: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "shared/ImageSpaceEffect.h"
#include "types/ImageSpaceTexture.h"

class BSTriShape;
class ImageSpaceEffectParam;
class NiCamera;

class ImageSpaceEffectFullScreenBlur : public ImageSpaceEffect
{
public:
    virtual ~ImageSpaceEffectFullScreenBlur();
    virtual void Render(BSTriShape *, ImageSpaceEffectParam *);
    virtual bool UpdateParams(ImageSpaceEffectParam *);
    virtual void BorrowTextures(ImageSpaceEffectParam *);
    virtual void ReturnTextures();
    static void CheckCamera(NiCamera *);

    ImageSpaceTexture pBufferA[3];   // 0xb0
};   // 0x128
