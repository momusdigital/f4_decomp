// ImageSpaceEffectDepthOfField: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/ImageSpaceEffectOption.h"
#include "types/ImageSpaceTexture.h"

class ImageSpaceEffectParam;
class ImageSpaceManager;

class ImageSpaceEffectDepthOfField : public ImageSpaceEffectOption
{
public:
    virtual ~ImageSpaceEffectDepthOfField();
    virtual void Setup(ImageSpaceManager *, ImageSpaceEffectParam *);
    virtual bool IsActive() const;
    virtual void ReturnTextures();
    void DoStandard();
    void DoFog();

    ImageSpaceTexture MaskBuffer;   // 0xc8
    ImageSpaceTexture pBufferA[3];   // 0xf0
    bool UseFog;   // 0x168

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    bool DoDepth() const;
};   // 0x170
