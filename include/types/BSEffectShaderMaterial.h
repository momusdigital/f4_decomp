// BSEffectShaderMaterial: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSFixedString.h"
#include "NiPointer.h"
#include "shared/NiColorA.h"
#include "types/BSShaderMaterial.h"

class NiTexture;

class BSEffectShaderMaterial : public BSShaderMaterial
{
public:
    virtual ~BSEffectShaderMaterial();
    void LoadTextures(bool);

    NiColorA kFalloffData;   // 0x38
    NiColorA kBaseColor;   // 0x48
    NiPointer<NiTexture> spBaseTexture;   // 0x58
    NiPointer<NiTexture> spGrayscaleTexture;   // 0x60
    NiPointer<NiTexture> spEnvMap;   // 0x68
    NiPointer<NiTexture> spEnvMapMask;   // 0x70
    NiPointer<NiTexture> spNormalMap;   // 0x78
    float fSoftFalloffDepth;   // 0x80
    float fBaseColorScale;   // 0x84
    BSFixedString strTextureFilename;   // 0x88
    BSFixedString strGrayscaleTextureFilename;   // 0x90
    BSFixedString strEnvmapFilename;   // 0x98
    BSFixedString strEnvmapMaskFilename;   // 0xa0
    BSFixedString strNormalFilename;   // 0xa8
    float fEnvmapScale;   // 0xb0
    unsigned char ucTextureClampMode;   // 0xb4
    unsigned char ucLightingInfluence;   // 0xb5
    unsigned char ucEnvmapMinLOD;   // 0xb6

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    float GetLightingInfluence() const;
    static void CreateDefault();
    static void DestroyDefault();
};   // 0xb8
