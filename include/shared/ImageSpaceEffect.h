#pragma once
#include "f4_common.h"
#include "shared/NiTArray.h"
#include "shared/NiTMallocInterface.h"

class ImageSpaceTexture;

class ImageSpaceEffectParam;
class ImageSpaceEffect {
public:
    virtual ~ImageSpaceEffect();
    uint8_t unk120;
    uint8_t unk121[0x37];
    NiTArray<ImageSpaceTexture*, NiTMallocInterface<ImageSpaceTexture*> > textures;
    uint8_t unk170[0x50];
    uint8_t unk1c0;
    uint8_t unk1c1[0x07];

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void AcquireRenderTargets();
    void ReleaseRenderTargets();
    void SetActive(bool);
    void SetDynamicResolution(bool);
    void ApplyEffectTextures(int);
    void SetEffectCount(int);
    void SetEffect(int, ImageSpaceEffect *, ImageSpaceEffectParam *, int, int, int, int);
    void SetEffect(int, ImageSpaceEffect *, ImageSpaceEffectParam *, int, int, int);
    void SetEffect(int, ImageSpaceEffect *, ImageSpaceEffectParam *, int, int);
    void SetEffect(int, ImageSpaceEffect *, ImageSpaceEffectParam *, int);
    void SetEffectInputs(int, int, int, int, int, int, int, int, int, int, int, int, int);
    void SetEffectInputs(int, int, int, int, int, int, int, int, int, int, int);
    void SetEffectInputs(int, int, int, int, int, int, int, int, int);
    void SetEffectInputs(int, int, int, int, int, int, int);
    void SetEffectInputs(int, int, int, int, int);
    void SetEffectInputs(int, int, int);
    void SetTexture(int, ImageSpaceTexture *, int);

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    bool UseDynamicResolution();
    void SetVSTexture(int, ImageSpaceTexture *, int);
};
