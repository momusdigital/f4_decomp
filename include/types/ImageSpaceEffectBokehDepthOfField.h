// ImageSpaceEffectBokehDepthOfField: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/ImageSpaceEffectOption.h"

class BSTriShape;
class ImageSpaceEffectParam;

class ImageSpaceEffectBokehDepthOfField : public ImageSpaceEffectOption
{
public:
    virtual ~ImageSpaceEffectBokehDepthOfField();
    virtual void Render(BSTriShape *, ImageSpaceEffectParam *);
};   // 0xc8
