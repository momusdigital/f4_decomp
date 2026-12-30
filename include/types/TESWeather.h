// TESWeather: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSTArray.h"
#include "BSTArray_inst.h"
#include "TESForm.h"
#include "types/BGSDirectionalAmbientLightingColors.h"
#include "types/TESModel.h"
#include "types/TESTexture1024.h"

class BGSGodRays;
class BGSLensFlare;
class BGSReferenceEffect;
class BGSShaderParticleGeometryData;
class MagicItem;
class NiPoint2;
class TESFile;
class TESImageSpace;
class TESObjectSTAT;

class TESWeather : public TESForm
{
public:
    virtual ~TESWeather();
    MagicItem *CheckApplySpell(int, float) const;
    TESImageSpace *GetImageSpace(unsigned int) const;
    void GetCloudLayerSpeed(unsigned int, NiPoint2 *, float, float) const;
    float GetFogColorScale(int, int);
    unsigned int GetCloudColor(unsigned int, int) const;
    float GetCloudAlpha(unsigned int, int) const;
    bool IsPleasant() const;
    bool IsCloudy() const;
    virtual bool Load(TESFile *);
    virtual void InitItemImpl();
    virtual void InitializeData();
    virtual void ClearData();

    int eContext;   // 0x20
    TESTexture1024 cloudTexture[32];   // 0x28
    unsigned char ucCloudLayerSpeedY[32];   // 0x228
    unsigned char ucCloudLayerSpeedX[32];   // 0x248
    unsigned int uiCloudColorData[32][8];   // 0x268
    float fCloudAlpha[32][8];   // 0x668
    unsigned int uiCloudLayerDisabledBits;   // 0xa68
    unsigned char ucWeatherData[20];   // 0xa6c
    float fFogData[18];   // 0xa80
    unsigned int uiColorData[19][8];   // 0xac8
    float FogColorScales[4][8];   // 0xd28
    __declspec(align(8)) uint8_t WeatherSpellData[0x20];   // TESWeather::SpellData[32], 0xda8
    __declspec(align(8)) uint8_t soundList[0x10];   // TESWeather::WeatherSoundList, 0xdc8
    BSTArray<TESObjectSTAT *,BSTArrayHeapAllocator> SkyStaticsA;   // 0xdd8
    unsigned int uiNumCloudLayers;   // 0xdf0
    TESImageSpace *pImageSpace[8];   // 0xdf8
    BGSGodRays *pGodRaysA[8];   // 0xe38
    BGSDirectionalAmbientLightingColors DirectionalAmbientLightingColors[8];   // 0xe78
    TESModel Aurora;   // 0xf78
    BGSLensFlare *pSunGlareLensFlare;   // 0xfa8
    float fVolatilityMult;   // 0xfb0
    float fVisibilityMult;   // 0xfb4
    BGSShaderParticleGeometryData *pPrecipitationData;   // 0xfb8
    BGSReferenceEffect *pReferenceEffect;   // 0xfc0

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    float GetFogData(int) const;
    BGSGodRays *GetGodRays(unsigned int) const;
    unsigned int GetColor(int, int) const;
    void SetCloudColor(unsigned int, int, unsigned int);
    bool QAurora() const;
    void MakeDefault();
};   // 0xfc8
