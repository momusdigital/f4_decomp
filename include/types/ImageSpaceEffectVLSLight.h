// ImageSpaceEffectVLSLight: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "NiPoint4.h"
#include "NiPointer.h"
#include "shared/ImageSpaceEffect.h"

class BSShadowFrustumLight;
class BSTriShape;
class ImageSpaceEffectParam;
class NiTexture;

class ImageSpaceEffectVLSLight : public ImageSpaceEffect
{
public:
    virtual ~ImageSpaceEffectVLSLight();
    virtual void Render(BSTriShape *, ImageSpaceEffectParam *);
    static void SetNewFrame();

    NiPointer<NiTexture> spNoiseLUT;   // 0xb0
    BSShadowFrustumLight *pLight;   // 0xb8
    NiPoint4 LightCenter;   // 0xc0
    NiPoint4 LightPosition;   // 0xd0
    NiPoint4 GlobalViewOrigin;   // 0xe0
    NiPoint4 LightRightDir;   // 0xf0
    NiPoint4 LightSpecularScale;   // 0x100
    NiPoint4 LightSpotDir;   // 0x110
    NiPoint4 VLSNumSamplesZFarZNearZScale;   // 0x120
    NiPoint4 LocalToLightS;   // 0x130
    NiPoint4 LocalToLightT;   // 0x140
    NiPoint4 LocalToLightR;   // 0x150
    NiPoint4 LocalToLightQ;   // 0x160
    NiPoint4 VLSAttenuationScale;   // 0x170
    NiPoint4 WorldToLightS;   // 0x180
    NiPoint4 WorldToLightT;   // 0x190
    NiPoint4 WorldToLightR;   // 0x1a0
    NiPoint4 WorldToLightQ;   // 0x1b0
    NiPoint4 LightColor;   // 0x1c0
    NiPoint4 LightScreenPos_NumSlices_NumSamplesPerSlice;   // 0x1d0
    NiPoint4 IsLightOnScreen;   // 0x1e0
};   // 0x1f0
