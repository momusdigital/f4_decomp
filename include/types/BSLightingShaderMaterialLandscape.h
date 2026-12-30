// BSLightingShaderMaterialLandscape: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "NiPointer.h"
#include "shared/NiColorA.h"
#include "types/BSLightingShaderMaterialBase.h"

class BSShaderMaterial;
class NiTexture;

class BSLightingShaderMaterialLandscape : public BSLightingShaderMaterialBase
{
public:
    virtual ~BSLightingShaderMaterialLandscape();
    virtual BSShaderMaterial *Create() const;
    virtual void CopyMembers(const BSShaderMaterial *);
    virtual unsigned int GetTextures(NiTexture **, unsigned int) const;
    NiTexture *QLandscapeDiffuseTexture(unsigned int) const;
    NiTexture *QLandscapeNormalTexture(unsigned int) const;
    NiTexture *QLandscapeSmoothSpecTexture(unsigned int) const;
    NiTexture *QLandscapeLODBlendTexture() const;
    NiTexture *QLandscapeNoiseTexture() const;
    NiTexture *QLandscapeDetailNormalTexture() const;

    bool bLandscape_WetnessControl_UseScreenSpaceReflections[3];   // 0xc0
    float fLandscape_WetnessControl_SpecScale[3];   // 0xc4
    float fLandscape_WetnessControl_SpecPowerScale[3];   // 0xd0
    float fLandscape_WetnessControl_SpecMin[3];   // 0xdc
    float fLandscape_WetnessControl_EnvMapScale[3];   // 0xe8
    float fLandscape_WetnessControl_FresnelPower[3];   // 0xf4
    float fLandscape_WetnessControl_Metalness[3];   // 0x100
    unsigned int uiNumLandscapeTextures;   // 0x10c
    NiPointer<NiTexture> spLandscapeDiffuseTexture[3];   // 0x110
    NiPointer<NiTexture> spLandscapeNormalTexture[3];   // 0x128
    NiPointer<NiTexture> spLandscapeSmoothSpecTexture[3];   // 0x140
    NiPointer<NiTexture> spLandscapeLODBlendTexture;   // 0x158
    NiPointer<NiTexture> spLandscapeNoiseTexture;   // 0x160
    NiPointer<NiTexture> spLandscapeDetailNormalTexture;   // 0x168
    NiColorA kLandBlendParams;   // 0x170
    float fTerrainTexOffsetX;   // 0x180
    float fTerrainTexOffsetY;   // 0x184
    float fTerrainTexFade;   // 0x188

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    static void InitINISettings();
};   // 0x190
