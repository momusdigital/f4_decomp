// BSLightingShaderMaterial: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/BSLightingShaderMaterialBase.h"

class BSShaderMaterial;

class BSLightingShaderMaterial : public BSLightingShaderMaterialBase
{
public:
    virtual ~BSLightingShaderMaterial();
    virtual BSShaderMaterial *Create() const;

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    static void CreateDefault();
    static void DestroyDefault();
};   // 0xc0
