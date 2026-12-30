// BSLightingShaderMaterialParallax: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "NiPointer.h"
#include "types/BSLightingShaderMaterialBase.h"

class BSShaderMaterial;
class NiTexture;

class BSLightingShaderMaterialParallax : public BSLightingShaderMaterialBase
{
public:
    virtual ~BSLightingShaderMaterialParallax();
    virtual void CopyMembers(const BSShaderMaterial *);

    NiPointer<NiTexture> spHeightTexture;   // 0xc0
};   // 0xc8
