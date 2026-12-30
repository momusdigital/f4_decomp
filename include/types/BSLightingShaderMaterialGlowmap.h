// BSLightingShaderMaterialGlowmap: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "NiPointer.h"
#include "types/BSLightingShaderMaterialBase.h"

class NiTexture;

class BSLightingShaderMaterialGlowmap : public BSLightingShaderMaterialBase
{
public:
    virtual ~BSLightingShaderMaterialGlowmap();

    NiPointer<NiTexture> spGlowTexture;   // 0xc0

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    NiTexture *QGlowTexture() const;
};   // 0xc8
