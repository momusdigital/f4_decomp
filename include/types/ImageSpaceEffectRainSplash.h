// ImageSpaceEffectRainSplash: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/ImageSpaceEffectOption.h"
#include <xmmintrin.h>

class BSTriShape;
class ImageSpaceEffectParam;
class ImageSpaceManager;

class ImageSpaceEffectRainSplash : public ImageSpaceEffectOption
{
public:
    virtual ~ImageSpaceEffectRainSplash();
    virtual void Setup(ImageSpaceManager *, ImageSpaceEffectParam *);
    virtual void Render(BSTriShape *, ImageSpaceEffectParam *);

    __declspec(align(8)) uint8_t SplashSizes[0x18];   // BSTArray<BSTArray<ImageSpaceEffectRainSplash::SplashSize,BSTArrayHeapAllocator>,BSTArrayHe, 0xc8
    __m128 RainDir;   // 0xe0
    unsigned int NextSlot;   // 0xf0
};   // 0x100
