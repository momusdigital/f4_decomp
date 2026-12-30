// BSLightingShaderMaterialSnow: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "shared/NiColorA.h"
#include "types/BSLightingShaderMaterialBase.h"

class BSShaderMaterial;
class NiStream;

class BSLightingShaderMaterialSnow : public BSLightingShaderMaterialBase
{
public:
    virtual ~BSLightingShaderMaterialSnow();
    virtual BSShaderMaterial *Create() const;
    virtual void CopyMembers(const BSShaderMaterial *);
    virtual void LoadBinary(NiStream &);

    NiColorA kSparkleParams;   // 0xc0
};   // 0xd0
