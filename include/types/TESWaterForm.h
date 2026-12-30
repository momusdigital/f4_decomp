// TESWaterForm: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "NiPoint3.h"
#include "NiPointer.h"
#include "TESForm.h"
#include "shared/NiColorA.h"
#include "types/TESFullName.h"
#include "types/TESTexture.h"
#include "types/WaterShaderData.h"

class BGSMaterialType;
class BGSSoundDescriptorForm;
class BSWaterShaderMaterial;
class NiTexture;
class SpellItem;
class TESImageSpace;
class TESObjectACTI;

class TESWaterForm : public TESForm, public TESFullName
{
public:
    virtual ~TESWaterForm();
    virtual void InitializeData();
    bool GetSoundDirectional() const;
    void SetNoiseTextureName(unsigned int, const char *);
    TESObjectACTI *GetProceduralWater();
    TESObjectACTI *GetPlaceableLODWater();
    void UpdateWaterMaterial(BSWaterShaderMaterial *) const;
    void SetWaterMaterial(BSWaterShaderMaterial *);

    bool bNeedUpdate;   // 0x30
    NiColorA fTexScroll0;   // 0x34
    NiColorA fTexScroll1;   // 0x44
    NiColorA fTexScroll2;   // 0x54
    TESTexture NoiseTexture0;   // 0x68
    TESTexture NoiseTexture1;   // 0x78
    TESTexture NoiseTexture2;   // 0x88
    unsigned char cAlpha;   // 0x98
    unsigned char cFlags;   // 0x99
    BGSMaterialType *pMaterialType;   // 0xa0
    BGSSoundDescriptorForm *pWaterSound;   // 0xa8
    WaterShaderData Data;   // 0xb0
    TESWaterForm *pWaterWeatherControl[3];   // 0x180
    int iCurrentTextureSelect01;   // 0x198
    int iCurrentTextureSelect02;   // 0x19c
    unsigned int fFrequencyX;   // 0x1a0
    unsigned int fFrequencyY;   // 0x1a4
    int iOctaves;   // 0x1a8
    float fAmplitude;   // 0x1ac
    float fLacunarity;   // 0x1b0
    float fBias;   // 0x1b4
    float fGain;   // 0x1b8
    SpellItem *pConsumeSpell;   // 0x1c0
    SpellItem *pContactSpell;   // 0x1c8
    NiPointer<NiTexture> spNoiseTexture0;   // 0x1d0
    NiPointer<NiTexture> spNoiseTexture1;   // 0x1d8
    NiPointer<NiTexture> spNoiseTexture2;   // 0x1e0
    TESObjectACTI *pPlaceableAutoWater;   // 0x1e8
    TESObjectACTI *pPlaceableLODWater;   // 0x1f0
    BSWaterShaderMaterial *pWaterShaderMaterial;   // 0x1f8
    bool bResetNoiseTextures;   // 0x200
    TESImageSpace *pImageSpace;   // 0x208
    NiPoint3 kLinearVelocity;   // 0x210
    NiPoint3 kAngularVelocity;   // 0x21c

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void InitSpellItem(SpellItem **);
    unsigned int GetNoiseTextureNameLength(unsigned int);
    const char *GetNoiseTextureName(unsigned int);
    float QUnderwaterFogAmount() const;
    float QUnderwaterFogDistNear() const;
    float QUnderwaterFogDistFar() const;
    float QNoiseWindDirection0() const;
    float QNoiseWindDirection1() const;
    float QNoiseWindDirection2() const;
    float QNoiseWindSpeed0() const;
    float QNoiseWindSpeed1() const;
    float QNoiseWindSpeed2() const;
    BGSSoundDescriptorForm *QWaterSound() const;
    bool QResetNoiseTextures() const;
    void TryReleaseWaterMaterial();
    BSWaterShaderMaterial *QWaterMaterial();
};   // 0x228
