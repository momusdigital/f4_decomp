// BSLightingShaderMaterialFace: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "NiPointer.h"
#include "types/BSLightingShaderMaterialBase.h"

class NiTexture;

class BSLightingShaderMaterialFace : public BSLightingShaderMaterialBase
{
public:
    virtual ~BSLightingShaderMaterialFace();
    NiTexture *QWrinkleTexture() const;

    NiPointer<NiTexture> spWrinklesTexture;   // 0xc0
};   // 0xc8
