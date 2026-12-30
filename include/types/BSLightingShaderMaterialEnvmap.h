// BSLightingShaderMaterialEnvmap: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "NiPointer.h"
#include "types/BSLightingShaderMaterialBase.h"

class BSShaderMaterial;
class BSTextureSet;
class NiTexture;

class BSLightingShaderMaterialEnvmap : public BSLightingShaderMaterialBase
{
public:
    virtual ~BSLightingShaderMaterialEnvmap();
    virtual BSShaderMaterial *Create() const;
    virtual void CopyMembers(const BSShaderMaterial *);
    virtual unsigned int ComputeCRC32(unsigned int, bool) const;
    virtual void OnLoadTextureSet(const BSTextureSet *, void *);
    virtual void OnLoadTextureSet(const BSTextureSet *);

    NiPointer<NiTexture> spEnvTexture;   // 0xc0
    NiPointer<NiTexture> spEnvMaskTexture;   // 0xc8
    float fEnvmapScale;   // 0xd0
    bool bUseScreenSpaceReflections;   // 0xd4
    bool bWetnessControl_UseScreenSpaceReflections;   // 0xd5

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    NiTexture *QEnvTexture() const;
};   // 0xd8
