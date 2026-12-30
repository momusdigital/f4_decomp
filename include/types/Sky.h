// Sky: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSSimpleList.h"
#include "BSTArray.h"
#include "BSTArray_inst.h"
#include "NiPointer.h"
#include "shared/NiColor.h"
#include "shared/NiColorA.h"
#include "types/SkyEffectController.h"

class Atmosphere;
class BGSLightingTemplate;
class BGSLoadGameBuffer;
class BGSSaveGameBuffer;
class BSFogProperty;
class BSMultiBoundNode;
class Clouds;
class ImageSpaceModifierInstanceForm;
class Moon;
class NiColor;
class NiFogProperty;
class NiNode;
class NiPoint3;
class NiTexture;
class Precipitation;
class ReferenceEffect;
class SkySound;
class Stars;
class Sun;
class TESClimate;
class TESImageSpace;
class TESObjectCELL;
class TESRegion;
class TESWeather;
struct WindUpdateData;

class BGSArtObject;
class BSFixedString;
class Sky
{
public:
    // src: PC_PDB_2019
    enum WeatherStateOperation
    {
        WSO_SAVE,
        WSO_RESTORE,
        WSO_CLEAR,
    };

    // src: PC_PDB_2019
    enum SKY_MODE
    {
        SM_NONE,
        SM_INTERIOR,
        SM_SKYDOME_ONLY,
        SM_FULL,
        SM_COUNT,
    };

    virtual ~Sky();
    BGSLightingTemplate *GetCurrentRoomLightingTemplate() const;
    BGSLightingTemplate *GetPreviousRoomLightingTemplate() const;
    void PerformWeatherStateOp(int);
    static Sky *GetInstance();
    NiNode *GetRoot() const;
    NiFogProperty *GetFog() const;
    void GetWindUpdateData(WindUpdateData &) const;
    float GetVisibilityMult() const;
    void GetGodraysSettings(void *, void *);
    float GetSunsetBegin();
    float GetSunsetEnd();
    float GetSunriseBegin();
    float GetSunriseEnd();
    float GetBeginSunriseColors();
    float GetEndSunsetColors();
    void ForceNextRoom();
    void StartSkyBlend();
    void SetMode(int);
    void Initialize(BSMultiBoundNode *, BSFogProperty *);
    void Update(float);
    void UpdateInterior(float);
    void UpdateWeather();
    void UpdateColors();
    void UpdateFog();
    void UpdateWind();
    void UpdateSound();
    void UpdateAurora();
    void UpdateWindowReflections(float);
    void SetColor(NiColor &, void *, float) const;
    void SetCurrentClimate(TESClimate *, bool);
    void HandleClimateChange();
    void InitMoons();
    void ResetWeather();
    void UpdateHDRValues();
    void UpdateColorsFromTemplate();
    void SetDirectionalAmbientBlend(void *, TESWeather *, TESWeather *, int, int);
    bool IsRaining() const;
    bool IsSnowing() const;
    void GetFogValuesFromTemplate(BGSLightingTemplate *, float &, float &, float &, float &, float &, float &, float &, float &, float &);
    void ReloadAllTextures();
    void Preload(TESObjectCELL *, const NiPoint3 &);
    void ActivateWeatherSounds(const TESWeather *);
    void SaveGame(BGSSaveGameBuffer *);
    void LoadGame(BGSLoadGameBuffer *);
    void UpdateEffects();
    void ClearReferenceEffects();
    void ClearSavedWeatherState();
    void StoreCloudTextures();
    void ClearStoredCloudTextures();
    void ClearWorldMapSkyTextures();
    void ClearSounds(bool);
    void UpdateSkyStaticReferences();
    float GetCurrentWeatherDuration() const;

    NiPointer<BSMultiBoundNode> spRoot;   // 0x8
    NiPointer<NiNode> spMoonsRoot;   // 0x10
    NiPointer<NiNode> spAuroraRoot;   // 0x18
    __declspec(align(8)) uint8_t hAurora3d[0x8];   // BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSMo, 0x20
    BGSLightingTemplate *pExtLightingOverride;   // 0x28
    __declspec(align(4)) uint8_t hCurrentRoom[0x4];   // BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >, 0x30
    __declspec(align(4)) uint8_t hPreviousRoom[0x4];   // BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >, 0x34
    float fLightingTransition;   // 0x38
    float fLightingTransitionTimer;   // 0x3c
    TESClimate *pCurrentClimate;   // 0x40
    TESWeather *pCurrentWeather;   // 0x48
    TESWeather *pLastWeather;   // 0x50
    TESWeather *pDefaultWeather;   // 0x58
    TESWeather *pOverrideWeather;   // 0x60
    TESRegion *pCurrentRegion;   // 0x68
    Atmosphere *pAtmosphere;   // 0x70
    Stars *pStars;   // 0x78
    Sun *pSun;   // 0x80
    Clouds *pClouds;   // 0x88
    Moon *pMasser;   // 0x90
    Moon *pSecunda;   // 0x98
    Precipitation *pPrecip;   // 0xa0
    NiColor SkyColor[19];   // 0xa8
    NiColor PrevSkyColorA[19];   // 0x18c
    NiColor PrevDirAmbColorsA[3][2];   // 0x270
    NiColorA PrevSpecTintFres;   // 0x2b8
    TESImageSpace *pPrevImageSpace;   // 0x2c8
    float fPrevFogDistancesA[8];   // 0x2d0
    float fPrevFogHeight;   // 0x2f0
    float fPrevFogPower;   // 0x2f4
    float fPrevFogClamp;   // 0x2f8
    float fPrevFogHighDensityScale;   // 0x2fc
    float fLastExtWetness;   // 0x300
    NiColor WaterFogColor;   // 0x304
    NiColor SunSpecularColor;   // 0x310
    float fWindSpeed;   // 0x31c
    float fWindAngle;   // 0x320
    float fWindTurbulence;   // 0x324
    float fFogDistances[8];   // 0x328
    float fFogHeight;   // 0x348
    float fFogPower;   // 0x34c
    float fFogClamp;   // 0x350
    float fFogHighDensityScale;   // 0x354
    float fCurrentGameHour;   // 0x358
    float fLastWeatherUpdate;   // 0x35c
    float fCurrentWeatherPct;   // 0x360
    float fLastWindDirection;   // 0x364
    float fLastWindDirectionRange;   // 0x368
    int eMode;   // 0x36c
    BSSimpleList<SkySound *> *pSkySoundList;   // 0x370
    float fFlash;   // 0x378
    unsigned __int64 uiFlashTime;   // 0x380
    unsigned int uiLastMoonPhaseUpdate;   // 0x388
    float fWindowReflectionTimer;   // 0x38c
    float fAccelBeginPct;   // 0x390
    unsigned int uiFlags;   // 0x394
    ImageSpaceModifierInstanceForm *pCurrentWeatherImageSpaceMod;   // 0x398
    ImageSpaceModifierInstanceForm *pCurrentWeatherImageSpaceMod2;   // 0x3a0
    ImageSpaceModifierInstanceForm *pLastWeatherImageSpaceMod;   // 0x3a8
    ImageSpaceModifierInstanceForm *pLastWeatherImageSpaceMod2;   // 0x3b0
    NiColor DirectionalAmbientColorsA[3][2];   // 0x3b8
    NiColor AmbientSpecularTint;   // 0x400
    float fAmbientSpecularFresnel;   // 0x40c
    float fAuroraInStart;   // 0x410
    float fAuroraIn;   // 0x414
    float fAuroraOutStart;   // 0x418
    float fAuroraOut;   // 0x41c
    NiPointer<ReferenceEffect> spCurrentReferenceEffect;   // 0x420
    NiPointer<ReferenceEffect> spLastReferenceEffect;   // 0x428
    SkyEffectController EffectController;   // 0x430
    BSTArray<NiPointer<NiTexture>,BSTArrayHeapAllocator> StoredCloudTexturesA;   // 0x438
    BSTArray<NiPointer<NiTexture>,BSTArrayHeapAllocator> StoredWorldMapCloudTexturesA;   // 0x450
    __declspec(align(8)) uint8_t SkyStaticRefDataA[0x18];   // BSTArray<Sky::SkyStaticRefData,BSTArrayHeapAllocator>, 0x468

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void DeleteInstance();
    void SetWetnessEnvMap(const BSFixedString &) const;
    Stars *GetStars() const;
    Sun *GetSun() const;
    Clouds *GetClouds() const;
    const NiColor &GetSkyStaticColor() const;
    float GetWindSpeed() const;
    float GetWindAngle() const;
    bool GetHideSky() const;
    void SkipWeatherTransition();
    void InvalidateCachedValues();
    void SetWeatherExternal(TESWeather *, bool, bool);
    void ForceWeather(TESWeather *, bool);
    void ReleaseWeatherOverride();
    TESWeather *DetermineDefaultWeather(bool);
    void UpdateFogFromTemplate();
    TESWeather *FindWeatherOfType(unsigned int) const;
    void GetDirectionalAmbientColorsFromTemplate(BGSLightingTemplate *, BGSLightingTemplate *, float, void *, NiColor &, float &);
    static TESRegion *GetRegionForWeather();
    void UnloadAllTextures();
    void StopPlayingAllWeatherSounds();
    void FinishLoadGame(BGSLoadGameBuffer *);
    void Revert(BGSLoadGameBuffer *);
    static void RemoveReferenceEffect(ReferenceEffect *);
    static BGSArtObject *GetCurrentEffectArt();
    static bool ReferenceEffectRotatesWithCamera();
    void PreloadWorldMapSkyTextures();
    float GetCurrentWeatherTimeElapsed() const;
};   // 0x480
