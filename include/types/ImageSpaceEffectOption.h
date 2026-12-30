// ImageSpaceEffectOption: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "shared/ImageSpaceEffect.h"
#include "shared/NiTPrimitiveArray.h"

class BSTriShape;
class ImageSpaceEffectParam;

class ImageSpaceEffectOption : public ImageSpaceEffect
{
public:
    virtual ~ImageSpaceEffectOption();
    virtual void Render(BSTriShape *, ImageSpaceEffectParam *);

    NiTPrimitiveArray<bool> pEffectOn;   // 0xb0
};   // 0xc8
