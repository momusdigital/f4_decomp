// BSLightingShaderMaterialSkinTint: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "shared/NiColorA.h"
#include "types/BSLightingShaderMaterialBase.h"

class BSShaderMaterial;

class BSLightingShaderMaterialSkinTint : public BSLightingShaderMaterialBase
{
public:
    virtual ~BSLightingShaderMaterialSkinTint();
    virtual void CopyMembers(const BSShaderMaterial *);

    NiColorA kTintColor;   // 0xc0
};   // 0xd0
