// ImageSpaceEffectWaterDisplacement: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "NiPointer.h"
#include "shared/ImageSpaceEffect.h"

class BSTriShape;
class ImageSpaceEffectParam;

class ImageSpaceEffectWaterDisplacement : public ImageSpaceEffect
{
public:
    virtual ~ImageSpaceEffectWaterDisplacement();
    virtual void Render(BSTriShape *, ImageSpaceEffectParam *);
    virtual void Shutdown();

    NiPointer<BSTriShape> spPartialScreenTriShape;   // 0xb0
    float fTime;   // 0xb8
    float fLastTime;   // 0xbc
    float fTimeBetweenRipples;   // 0xc0
    float fTimeFromLastRipple;   // 0xc4
    float fTimeBetweenSimulations;   // 0xc8
    float fTimeFromLastSimulation;   // 0xcc
};   // 0xd0
