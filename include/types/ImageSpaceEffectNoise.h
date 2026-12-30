// ImageSpaceEffectNoise: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "shared/ImageSpaceEffect.h"
#include "types/ImageSpaceTexture.h"

class BSTriShape;
class ImageSpaceEffectParam;
class ImageSpaceManager;

class ImageSpaceEffectNoise : public ImageSpaceEffect
{
public:
    virtual ~ImageSpaceEffectNoise();
    virtual void Setup(ImageSpaceManager *, ImageSpaceEffectParam *);
    virtual void Render(BSTriShape *, ImageSpaceEffectParam *);
    virtual void Shutdown();
    void InitializeUtilityBuffers();
    float ImprovedNoise2(float, float, const unsigned int, const unsigned int, const bool, const bool);
    float ImprovedNoise3(float, float, float, const unsigned int, const unsigned int, const unsigned int, const bool, const bool, const bool);

    ImageSpaceTexture pNoiseMap;   // 0xb0
    ImageSpaceTexture pTexBuffer;   // 0xd8
    ImageSpaceTexture pPermutedTex2D;   // 0x100
    ImageSpaceTexture pPermutedGradientTex;   // 0x128
    unsigned char p[512];   // 0x150
    float fTexRatio0[4];   // 0x350
    float fTexRatio1[4];   // 0x360
    bool bIsLoaded;   // 0x370

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    bool IsLoaded();
    float Bias(const float, const float);
    float Gain(const float, const float);
};   // 0x378
