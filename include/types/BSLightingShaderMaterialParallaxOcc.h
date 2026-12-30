// BSLightingShaderMaterialParallaxOcc: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "NiPointer.h"
#include "types/BSLightingShaderMaterialBase.h"

class BSShaderMaterial;
class NiTexture;

class BSLightingShaderMaterialParallaxOcc : public BSLightingShaderMaterialBase
{
public:
    virtual ~BSLightingShaderMaterialParallaxOcc();
    virtual void CopyMembers(const BSShaderMaterial *);
    NiTexture *QHeightTexture() const;

    NiPointer<NiTexture> spHeightTexture;   // 0xc0
    float fParallaxOccMaxPasses;   // 0xc8
    float fParallaxOccScale;   // 0xcc
};   // 0xd0
