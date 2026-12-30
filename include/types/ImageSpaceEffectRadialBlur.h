// ImageSpaceEffectRadialBlur: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "shared/ImageSpaceEffect.h"

class ImageSpaceEffectParam;
class ImageSpaceManager;

class NiBound;
class NiPoint2;
class ImageSpaceEffectRadialBlur : public ImageSpaceEffect
{
public:
    virtual ~ImageSpaceEffectRadialBlur();
    virtual void Setup(ImageSpaceManager *, ImageSpaceEffectParam *);

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    static void GetBoundParams(const NiBound &, NiPoint2 &, float &);
};   // 0xb0
