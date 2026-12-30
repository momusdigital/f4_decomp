// BSLightingShaderMaterialDismemberment: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "NiPointer.h"
#include "types/BSLightingShaderMaterialBase.h"

class BSShaderMaterial;
class BSTextureSet;
class NiStream;
class NiTexture;

class BSLightingShaderMaterialDismemberment : public BSLightingShaderMaterialBase
{
public:
    virtual ~BSLightingShaderMaterialDismemberment();
    virtual BSShaderMaterial *Create() const;
    virtual void CopyMembers(const BSShaderMaterial *);
    virtual unsigned int ComputeCRC32(unsigned int, bool) const;
    virtual void ClearTextures();
    virtual unsigned int GetTextures(NiTexture **, unsigned int) const;
    virtual unsigned int GetFeature() const;
    virtual void SaveBinary(NiStream &);
    virtual void LoadBinary(NiStream &);
    virtual void OnPrefetchTextures(void *, const BSTextureSet *) const;
    virtual void OnLoadTextureSet(const BSTextureSet *, void *);
    virtual void OnLoadTextureSet(const BSTextureSet *);

    NiPointer<NiTexture> spDisplacementTexture;   // 0xc0
};   // 0xc8
