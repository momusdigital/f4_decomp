// ImageSpaceEffectVatsTarget: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "NiPointer.h"
#include "shared/ImageSpaceEffect.h"

class ImageSpaceEffectParam;
class ImageSpaceManager;
class NiColor;
class NiTexture;

class ImageSpaceEffectVatsTarget : public ImageSpaceEffect
{
public:
    virtual ~ImageSpaceEffectVatsTarget();
    virtual void Setup(ImageSpaceManager *, ImageSpaceEffectParam *);
    virtual void ReturnTextures();
    static void SetVatsEffectColor(const NiColor &);
    static void SetOverrideColor(float, float, float);

    NiPointer<NiTexture> spEffectsTexture;   // 0xb0
    NiPointer<NiTexture> spVScanTexture;   // 0xb8

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    static void ClearOverrideColor();
};   // 0xc0
