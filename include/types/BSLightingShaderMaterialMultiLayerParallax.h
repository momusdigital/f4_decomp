// BSLightingShaderMaterialMultiLayerParallax: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "NiPointer.h"
#include "types/BSLightingShaderMaterialBase.h"

class BSShaderMaterial;
class BSTextureSet;
class NiStream;
class NiTexture;

class BSLightingShaderMaterialMultiLayerParallax : public BSLightingShaderMaterialBase
{
public:
    virtual ~BSLightingShaderMaterialMultiLayerParallax();
    virtual void CopyMembers(const BSShaderMaterial *);
    virtual unsigned int ComputeCRC32(unsigned int, bool) const;
    virtual void SaveBinary(NiStream &);
    virtual void OnPrefetchTextures(void *, const BSTextureSet *) const;
    virtual void OnLoadTextureSet(const BSTextureSet *, void *);
    virtual void OnLoadTextureSet(const BSTextureSet *);

    NiPointer<NiTexture> spLayerTexture;   // 0xc0
    NiPointer<NiTexture> spEnvTexture;   // 0xc8
    NiPointer<NiTexture> spEnvMaskTexture;   // 0xd0
    float fParallaxLayerThickness;   // 0xd8
    float fParallaxRefractionScale;   // 0xdc
    float fParallaxInnerLayerUScale;   // 0xe0
    float fParallaxInnerLayerVScale;   // 0xe4
    float fEnvmapScale;   // 0xe8
};   // 0xf0
