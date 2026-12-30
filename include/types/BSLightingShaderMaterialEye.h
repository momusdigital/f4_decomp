// BSLightingShaderMaterialEye: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "NiPoint3.h"
#include "NiPointer.h"
#include "types/BSLightingShaderMaterialBase.h"

class BSShaderMaterial;
class NiTexture;

class BSLightingShaderMaterialEye : public BSLightingShaderMaterialBase
{
public:
    virtual ~BSLightingShaderMaterialEye();
    virtual void CopyMembers(const BSShaderMaterial *);
    virtual unsigned int ComputeCRC32(unsigned int, bool) const;

    NiPointer<NiTexture> spEnvTexture;   // 0xc0
    NiPointer<NiTexture> spEnvMaskTexture;   // 0xc8
    NiPoint3 kEyeCenter[2];   // 0xd0
    float fEnvmapScale;   // 0xe8
};   // 0xf0
