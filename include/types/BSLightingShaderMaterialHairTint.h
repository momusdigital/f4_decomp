// BSLightingShaderMaterialHairTint: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "shared/NiColor.h"
#include "types/BSLightingShaderMaterialBase.h"

class BSShaderMaterial;
class NiStream;

class BSLightingShaderMaterialHairTint : public BSLightingShaderMaterialBase
{
public:
    virtual ~BSLightingShaderMaterialHairTint();
    virtual void CopyMembers(const BSShaderMaterial *);
    virtual unsigned int ComputeCRC32(unsigned int, bool) const;
    virtual void SaveBinary(NiStream &);
    virtual void LoadBinary(NiStream &);

    NiColor kTintColor;   // 0xc0
};   // 0xd0
