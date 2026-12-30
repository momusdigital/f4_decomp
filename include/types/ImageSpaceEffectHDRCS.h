// ImageSpaceEffectHDRCS: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "shared/ImageSpaceEffect.h"

class BSTriShape;
class ImageSpaceEffectParam;

class ImageSpaceEffectHDRCS : public ImageSpaceEffect
{
public:
    virtual ~ImageSpaceEffectHDRCS();
    virtual void Render(BSTriShape *, ImageSpaceEffectParam *);
    virtual bool UpdateParams(ImageSpaceEffectParam *);

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    static void ClearAdaptedLight();
};   // 0xb0
