// BSLightingShaderMaterialBase: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSNonReentrantSpinLock.h"
#include "NiPointer.h"
#include "shared/NiColor.h"
#include "types/BSShaderMaterial.h"

class BSLightingShaderMaterialEnvmap;
class BSShaderData;
class BSShaderMaterial;
class BSShaderProperty;
class BSTextureSet;
class NiStream;
class NiTexture;

class BSLightingShaderMaterialBase : public BSShaderMaterial
{
public:
    virtual ~BSLightingShaderMaterialBase();
    virtual const BSLightingShaderMaterialEnvmap *IsLightingShaderMaterialEnvmap() const;
    virtual void ClearTextures();
    virtual unsigned int GetTextures(NiTexture **, unsigned int) const;
    virtual void SaveBinary(NiStream &);
    virtual void LoadBinary(NiStream &);
    virtual void OnPrefetchTextures(void *, const BSTextureSet *) const;
    virtual void OnLoadTextureSet(const BSTextureSet *);
    virtual void OnLoadTextureSet(const BSTextureSet *, void *);
    virtual void DoReceiveValuesFromRootMaterial(const BSShaderData &);
    virtual void CopyMembers(const BSShaderMaterial *);
    virtual unsigned int ComputeCRC32(unsigned int, bool) const;
    virtual BSShaderMaterial *Create() const;
    virtual void ReceiveValuesFromRootMaterial(BSShaderProperty *);
    void LoadTextureSet(const char *, BSTextureSet *, bool);
    static BSLightingShaderMaterialBase *CreateOnScrapHeap(unsigned int);
    NiTexture *QDiffuseTexture() const;
    NiTexture *QNormalTexture() const;
    NiTexture *QSmoothnessSpecMaskTexture() const;
    NiTexture *QLookupTexture() const;
    void LoadBaseTextures(const BSTextureSet *, void *);
    void LoadBaseTextures(const BSTextureSet *);

    NiColor kSpecularColor;   // 0x38
    NiPointer<NiTexture> spDiffuseTexture;   // 0x48
    NiPointer<NiTexture> spNormalTexture;   // 0x50
    NiPointer<NiTexture> spRimSoftLightingTexture;   // 0x58
    NiPointer<NiTexture> spSmoothnessSpecMaskTexture;   // 0x60
    NiPointer<NiTexture> spLookupTexture;   // 0x68
    int eTextureClampMode;   // 0x70
    NiPointer<BSTextureSet> spTextureSet;   // 0x78
    float fMaterialAlpha;   // 0x80
    float fRefractionPower;   // 0x84
    float fSmoothness;   // 0x88
    float fSpecularColorScale;   // 0x8c
    float fFresnelPower;   // 0x90
    float fWetnessControl_SpecScale;   // 0x94
    float fWetnessControl_SpecPowerScale;   // 0x98
    float fWetnessControl_SpecMin;   // 0x9c
    float fWetnessControl_EnvMapScale;   // 0xa0
    float fWetnessControl_FresnelPower;   // 0xa4
    float fWetnessControl_Metalness;   // 0xa8
    float fSubSurfaceLightRolloff;   // 0xac
    float fRimLightPower;   // 0xb0
    float fBackLightPower;   // 0xb4
    float fLookupScale;   // 0xb8
    BSNonReentrantSpinLock LoadTextureSetLock;   // 0xbc

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    NiTexture *QRimLightingTexture() const;
    NiTexture *QSoftLightingTexture() const;
    void PrefetchBaseTextures(void *, const BSTextureSet *) const;
    bool IsBaseCopy(const BSLightingShaderMaterialBase *) const;
};   // 0xc0
