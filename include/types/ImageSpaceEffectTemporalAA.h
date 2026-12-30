// ImageSpaceEffectTemporalAA: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "shared/ImageSpaceEffect.h"

class BSTriShape;
class ImageSpaceEffectParam;

class ImageSpaceEffectTemporalAA : public ImageSpaceEffect
{
public:
    virtual ~ImageSpaceEffectTemporalAA();
    virtual bool UpdateParams(ImageSpaceEffectParam *);
    virtual void Render(BSTriShape *, ImageSpaceEffectParam *);

    float PreviousInvTexSizeX;   // 0xb0
    float PreviousInvTexSizeY;   // 0xb4
    float PreviousDynamicWidthRatio;   // 0xb8
    float PreviousDynamicHeightRatio;   // 0xbc
};   // 0xc0
