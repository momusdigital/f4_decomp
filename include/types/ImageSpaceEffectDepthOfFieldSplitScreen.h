// ImageSpaceEffectDepthOfFieldSplitScreen: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/ImageSpaceEffectOption.h"
#include "types/ImageSpaceTexture.h"

class ImageSpaceEffectParam;

class ImageSpaceEffectDepthOfFieldSplitScreen : public ImageSpaceEffectOption
{
public:
    virtual ~ImageSpaceEffectDepthOfFieldSplitScreen();
    virtual bool SetRenderStates(ImageSpaceEffectParam *);
    virtual bool RestoreRenderStates(ImageSpaceEffectParam *);
    virtual void BorrowTextures(ImageSpaceEffectParam *);
    virtual void ReturnTextures();
    void DoStandard();

    ImageSpaceTexture MaskBuffer;   // 0xc8
    ImageSpaceTexture pBufferA[5];   // 0xf0
};   // 0x1b8
