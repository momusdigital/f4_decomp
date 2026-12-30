// BSLightingShaderMaterialLODLandscape: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "NiPointer.h"
#include "types/BSLightingShaderMaterialBase.h"

class BSShaderMaterial;
class NiTexture;

class BSLightingShaderMaterialLODLandscape : public BSLightingShaderMaterialBase
{
public:
    virtual ~BSLightingShaderMaterialLODLandscape();
    virtual BSShaderMaterial *Create() const;
    virtual void CopyMembers(const BSShaderMaterial *);
    NiTexture *QLandscapeNoiseTexture() const;
    NiTexture *QLandscapeDetailNormalTexture() const;

    NiPointer<NiTexture> spParentDiffuseTexture;   // 0xc0
    NiPointer<NiTexture> spParentNormalTexture;   // 0xc8
    NiPointer<NiTexture> spLandscapeNoiseTexture;   // 0xd0
    NiPointer<NiTexture> spLandscapeDetailNormalTexture;   // 0xd8
    float fTerrainTexOffsetX;   // 0xe0
    float fTerrainTexOffsetY;   // 0xe4
    float fTerrainTexFade;   // 0xe8
};   // 0xf0
