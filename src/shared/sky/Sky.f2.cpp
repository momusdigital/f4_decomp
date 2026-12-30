// Functions of shared/sky/Sky in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <math.h>
#include <string.h>
#include "BSSimpleList.h"
#include "MemoryManager.h"
#include "TESObjectREFR.h"
#include "NiRefObject.h"
#include <intrin.h>
#include "NiPoint3.h"
#include "BSTArray.h"
#include "Setting.h"
#include <algorithm>
#include "BSFixedString.h"
#include "NiPointer.h"
#include "NiAVObject.h"
#include "shared/NiColor.h"
#include "shared/NiColorA.h"
#include "shared/BSISoundDescriptor.h"
#include "shared/HandleManager.h"
#include "BSHandleRefObject.h"
#include "BSSoundHandle.h"
#include "types/TESClimate.h"

// @f4 0x14064bf20  shared/sky/Sky.cpp:3199
namespace ns_SkySound_Play {
class BF20SoundObject;
class BF20AudioManager;

// A sound handle as this code uses it: the sound object at +0x10 and its state at +0x18.
struct SkySound {
    char unk00[0x10];             // 00
    BF20SoundObject* pSoundForm;      // 10
    uint32_t eSoundType;               // 18
    void Play(float volume);
};

// The settings that can silence sounds: a count at +0x1E0.
struct BF20SoundSettings {
    char unk000[0x1E0];   // 000
    uint32_t muteCount;   // 1E0
};

extern BF20SoundSettings* BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;  // the sound settings
extern bool TES_bLoadingMenuOpen;                // whether sounds are off

bool BSSoundHandle_IsValid(SkySound* handle);                     // whether the handle's sound is ready
BF20AudioManager* BSAudioManager_QInstance();                               // the audio manager
void BSAudioManager_GetSoundHandle(BF20AudioManager* manager, SkySound* handle, void* source, float delay, uint32_t flags,
                   void* unk);                                   // starts the sound
bool SkySound_HandleCheckTime(SkySound* handle, uint32_t timeout);   // waits for the sound
bool BSSoundHandle_IsPlaying(SkySound* handle);                     // whether the sound is playing
void BSSoundHandle_Play(SkySound* handle);                     // plays the sound
float BSSoundHandle_GetVolume(SkySound* handle);                    // the sound's volume
void BSSoundHandle_SetVolume(SkySound* handle, float volume);       // sets the sound's volume

// src: reasoned name (plays a sound at a volume; the real name is not known yet).
// Unless sounds are muted or off: makes sure the handle's sound is started and playing, then sets its volume when it
// differs by more than 0.01.
void SkySound::Play(float afVol)
{
    if (BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer->muteCount > 0 || TES_bLoadingMenuOpen) {
        return;
    }
    const bool notReady = eSoundType != 3;
    if (pSoundForm && !BSSoundHandle_IsValid(this)) {
        void* source = pSoundForm ? reinterpret_cast<char*>(pSoundForm) + 0x20 : NULL;
        const uint32_t flags = notReady ? 0x800 : 0;
        BSAudioManager_GetSoundHandle(BSAudioManager_QInstance(), this, source, 0.0f, flags, NULL);
    }
    if (!notReady || SkySound_HandleCheckTime(this, 1000)) {
        if (!BSSoundHandle_IsPlaying(this)) {
            BSSoundHandle_Play(this);
        }
    }
    if (fabsf(BSSoundHandle_GetVolume(this) - afVol) > 0.01f) {
        BSSoundHandle_SetVolume(this, afVol);
    }
}
}   // namespace ns_SkySound_Play

// @f4 0x14064cb40  shared/sky/Sky.cpp:1932
namespace ns_Sky_GetGodraysSettings {
// src: PC_PDB_2019 0x14064cb40

// src: PC_PDB_2019 0x14064cb40
class NiColor {
public:
    float r;
    float g;
    float b;

    NiColor() {}
    NiColor(float fR, float fG, float fB) : r(fR), g(fG), b(fB) {}

    NiColor& operator*=(float fScalar) {
        r *= fScalar;
        g *= fScalar;
        b *= fScalar;
        return *this;
    }

    NiColor operator*(float fScalar) const {
        NiColor result = *this;
        result *= fScalar;
        return result;
    }

    NiColor& operator+=(const NiColor& c) {
        r += c.r;
        g += c.g;
        b += c.b;
        return *this;
    }

    static const NiColor BLACK;
};

// src: PC_PDB_2019 0x14064cb40
namespace NVGodrays {
    struct MediumSettings {
        NiColor vScatterAir;
        NiColor vScatterFwd;
        NiColor vScatterBack;
        float fScatterFwdPhase;
        float fScatterBackPhase;
    };

    struct PostprocessSettings {
        float fIntensity;
    };
}

// src: PC_PDB_2019 0x14064cb40
class BGSGodRays {
public:
    struct GodRaysData {
        NiColor ColorAir;
        NiColor ColorBack;
        NiColor ColorFwd;
        float Intensity;
        float ScatterAir;
        float ScatterBack;
        float ScatterFwd;
        float PhaseBack;
        float PhaseFwd;
    };

    void* pVftable;
    uint64_t uiFormFlagsAndID[3];
    GodRaysData Data;
};

// src: PC_PDB_2019 0x14064cb40
class TESClimate {
public:
    uint64_t aBaseFields[16];
    uint8_t ucData[6];
};

// src: PC_PDB_2019 0x14064cb40
class TESWeather {
public:
    enum ColorTime {
        CT_SUNRISE = 0,
        CT_DAY = 1,
        CT_SUNSET = 2,
        CT_NIGHT = 3,
        CT_EARLY_SUNRISE = 4,
        CT_LATE_SUNRISE = 5,
        CT_EARLY_SUNSET = 6,
        CT_LATE_SUNSET = 7,
        CT_COUNT = 8
    };

    uint64_t aHeader[455];
    BGSGodRays* pGodRaysA[8];
};

// src: PC_PDB_2019 0x14064cb40
class TESObjectCELL {
public:
    BGSGodRays* GetGodRays() const;
};

// src: PC_PDB_2019 0x14064cb40
class TES {
public:
    uint64_t aFields[11];
    TESObjectCELL* pInteriorCell;
};

extern "C" {
    extern float Sky_GetSunsetBegin_fcache;
    extern float Sky_GetSunriseEnd_fcache;
    extern const NiColor NiColor_BLACK;
    extern TES* tes_2;
}

// src: PC_PDB_2019 0x14064cb40
void GetTimes(
    float afGameHour,
    TESWeather::ColorTime& aeTime1,
    TESWeather::ColorTime& aeTime2,
    float& afWeight1,
    float& afWeight2,
    float afBeginSunrise,
    float afEndSunrise,
    float afBeginSunset,
    float afEndSunset);

// src: PC_PDB_2019 0x14064cb40
class Sky {
public:
    enum SKY_MODE {
        SM_NONE = 0,
        SM_INTERIOR = 1,
        SM_SKYDOME_ONLY = 2,
        SM_FULL = 3
    };

    uint64_t aHead[8];
    TESClimate* pCurrentClimate;
    TESWeather* pCurrentWeather;
    TESWeather* pLastWeather;
    uint32_t aMid[192];
    float fCurrentGameHour;
    float fLastWeatherUpdate;
    float fCurrentWeatherPct;
    float fLastWindDirection;
    float fLastWindDirectionRange;
    SKY_MODE eMode;
    uint32_t aFlagsGap[9];
    uint32_t uiFlags;

    float GetBeginSunriseColors();
    float GetEndSunsetColors();

    float GetEndSunriseColors() {
        if ((uiFlags & 0x400) && pCurrentClimate) {
            Sky_GetSunriseEnd_fcache = static_cast<float>(pCurrentClimate->ucData[1]) * (1.0f / 6.0f);
            uiFlags &= ~0x400;
        }
        return Sky_GetSunriseEnd_fcache;
    }

    float GetBeginSunsetColors() {
        if ((uiFlags & 0x800) && pCurrentClimate) {
            Sky_GetSunsetBegin_fcache = static_cast<float>(pCurrentClimate->ucData[2]) * (1.0f / 6.0f);
            uiFlags &= ~0x800;
        }
        return Sky_GetSunsetBegin_fcache;
    }

    void GetGodraysSettings(NVGodrays::MediumSettings* apMedium, NVGodrays::PostprocessSettings* apPost);
};

// src: PC_PDB_2019 0x14064cb40
void Sky::GetGodraysSettings(NVGodrays::MediumSettings* apMedium, NVGodrays::PostprocessSettings* apPost) {
    TESWeather::ColorTime timeIdx[2] = { TESWeather::CT_DAY, TESWeather::CT_SUNRISE };
    float fTimeWeights[2] = { 1.0f, 0.0f };

    float fBeginSunset = GetBeginSunsetColors();
    float fEndSunrise = GetEndSunriseColors();
    float fGameHour = fCurrentGameHour;
    GetTimes(
        fGameHour,
        timeIdx[0],
        timeIdx[1],
        fTimeWeights[0],
        fTimeWeights[1],
        GetBeginSunriseColors(),
        fEndSunrise,
        fBeginSunset,
        GetEndSunsetColors());

    TESWeather* pWeathers[2] = { pCurrentWeather, pLastWeather };
    float fWeatherWeights[2] = { fCurrentWeatherPct, 1.0f - fCurrentWeatherPct };
    NiColor kAirColor(0.18f, 0.46f, 1.0f);

    apMedium->vScatterAir = NiColor_BLACK;
    apMedium->vScatterFwd = NiColor_BLACK;
    apMedium->vScatterBack = NiColor_BLACK;
    const uint64_t uZeroPhase = 0;
    memcpy(&apMedium->fScatterFwdPhase, &uZeroPhase, sizeof(uZeroPhase));
    apPost->fIntensity = 0.0f;

    TESObjectCELL* pCell = tes_2->pInteriorCell;
    if (pCell && eMode != SM_FULL) {
        BGSGodRays* pGodRays = pCell->GetGodRays();
        if (pGodRays) {
            apMedium->vScatterAir += kAirColor * pGodRays->Data.ScatterAir;
            apMedium->vScatterFwd += pGodRays->Data.ColorFwd * pGodRays->Data.ScatterFwd;
            apMedium->vScatterBack += pGodRays->Data.ColorBack * pGodRays->Data.ScatterBack;
            apMedium->fScatterFwdPhase += pGodRays->Data.PhaseFwd;
            apMedium->fScatterBackPhase += pGodRays->Data.PhaseBack;
            apPost->fIntensity += pGodRays->Data.Intensity;
        } else {
            apMedium->vScatterAir += NiColor(0.60f, 1.52f, 3.31f);
            apMedium->vScatterFwd += NiColor(2.0f, 2.0f, 2.0f);
            apMedium->vScatterBack += NiColor(1.0f, 1.0f, 1.0f);
            apMedium->fScatterFwdPhase += 0.75f;
            apMedium->fScatterBackPhase += 0.0f;
            apPost->fIntensity += 1.0f;
        }
    } else {
        for (uint32_t i = 0; i < 2; i++) {
            if (pWeathers[i]) {
                for (uint32_t j = 0; j < 2; j++) {
                    float fWeight = fWeatherWeights[i] * fTimeWeights[j];
                    uint32_t uiTime = static_cast<uint32_t>(timeIdx[j]);
                    BGSGodRays* pGodRays = (uiTime < TESWeather::CT_COUNT)
                        ? pWeathers[i]->pGodRaysA[uiTime]
                        : 0;
                    if (pGodRays) {
                        apMedium->vScatterAir += kAirColor * (pGodRays->Data.ScatterAir * fWeight);
                        apMedium->vScatterFwd += pGodRays->Data.ColorFwd * (pGodRays->Data.ScatterFwd * fWeight);
                        apMedium->vScatterBack += pGodRays->Data.ColorBack * (pGodRays->Data.ScatterBack * fWeight);
                        apMedium->fScatterFwdPhase += pGodRays->Data.PhaseFwd * fWeight;
                        apMedium->fScatterBackPhase += pGodRays->Data.PhaseBack * fWeight;
                        apPost->fIntensity += pGodRays->Data.Intensity * fWeight;
                    } else {
                        apMedium->vScatterAir += NiColor(0.60f, 1.52f, 3.31f) * fWeight;
                        apMedium->vScatterFwd += NiColor(2.0f, 2.0f, 2.0f) * fWeight;
                        apMedium->vScatterBack += NiColor(1.0f, 1.0f, 1.0f) * fWeight;
                        apMedium->fScatterFwdPhase += 0.75f * fWeight;
                        apMedium->fScatterBackPhase += 0.0f * fWeight;
                        apPost->fIntensity += 1.0f * fWeight;
                    }
                }
            } else {
                float fWeight = fWeatherWeights[i];
                apMedium->vScatterAir += NiColor(0.60f, 1.52f, 3.31f) * fWeight;
                apMedium->vScatterFwd += NiColor(2.0f, 2.0f, 2.0f) * fWeight;
                apMedium->vScatterBack += NiColor(1.0f, 1.0f, 1.0f) * fWeight;
                apMedium->fScatterFwdPhase += 0.75f * fWeight;
                apMedium->fScatterBackPhase += 0.0f * fWeight;
                apPost->fIntensity += 1.0f * fWeight;
            }
        }
    }
}
}   // namespace ns_Sky_GetGodraysSettings

// @f4 0x14064d320  shared/sky/Sky.cpp:341
namespace ns_Sky_SetMode {
class Sky;
class NiNode;
class BSMultiBoundNode;
class NiTexture;
class BSGeometry;
class NiStream;
class NiCloningProcess;
class NiUpdateData;
class NiCullingProcess;
class NiCollisionObject;
class TESObjectCELL;
class TESClimate;
class TESWeather;
class TESRegion;
class TESImageSpace;
class BGSLightingTemplate;
class ImageSpaceModifierInstanceForm;
class Atmosphere;
class Stars;
class Moon;
class SkySound;
struct NiRTTI;



// src: RTTI
class NiNode : public NiAVObject {};
class BSMultiBoundNode : public NiNode {};



// src: RTTI and the shared scene roots of sky objects
class SkyObject {
public:
    virtual ~SkyObject();
    virtual void Update(Sky* sky, float deltaTime);

protected:
    NiPointer<NiNode> spRoot;
};

// src: RTTI, with reasoned names for the sun geometry and glare
class Sun : public SkyObject {
public:
    NiPointer<NiAVObject> spSun;
    NiPointer<NiAVObject> spGlare;
};

// src: RTTI, with reasoned names for per-layer cloud geometry and textures
class Clouds : public SkyObject {
public:
    enum { CloudLayerCount = 32 };

    NiPointer<BSGeometry> spCloudGeometry[CloudLayerCount];
    NiPointer<NiTexture> spCloudTextures[CloudLayerCount];
    NiPointer<NiTexture> spTransitionTextures[CloudLayerCount];
    NiPointer<NiTexture> spCloudNormalTextures[CloudLayerCount];
    NiPointer<NiTexture> spTransitionNormalTextures[CloudLayerCount];
    bool bTexturesLoaded;
    bool bTransitionActive;
    bool bReloadTextures;
};

// src: RTTI, with reasoned names for precipitation rendering state
class Precipitation {
    friend class Sky;

    virtual ~Precipitation();
    void Update(float deltaTime);

    NiPointer<BSGeometry> spCurrentPrecipitation;
    NiPointer<BSGeometry> spLastPrecipitation;
    NiPointer<NiTexture> spWetnessEnvMap;
    NiPointer<NiTexture> spRainOcclusionMap;
    NiPointer<NiNode> spRainRoot;
    NiPointer<NiNode> spSnowRoot;
    float occlusionTransform[4][4];
    float occlusionBounds[6];
    float fCurrentPrecipitation;
    float fLastPrecipitation;
    float fWetnessUpdateTime;
    float fWetness;
};

// src: reasoned names for cell state associated with an interior transition
class WorldCellState {
public:
    TESObjectCELL* pGridCenterCell;
    TESObjectCELL* pCurrentExteriorCell;
    TESObjectCELL* pPreviousExteriorCell;
    TESObjectCELL* pQueuedCell;
    TESObjectCELL* pTransitionCell;
    TESObjectCELL* pNorthCell;
    TESObjectCELL* pSouthCell;
    TESObjectCELL* pEastCell;
    TESObjectCELL* pWestCell;
    TESObjectCELL* pNorthwestCell;
    TESObjectCELL* pNortheastCell;
    TESObjectCELL* pInteriorCell;
};

// src: RTTI and the texture cleanup method
class BSLensFlareRenderData {
public:
    void ClearTextures();
};

extern WorldCellState* tes_2;
extern BSLensFlareRenderData* BSImagespaceShaderLensFlare_pSolarLensFlare_DO;

// src: PC_PDB_2019 0x14064d320
class Sky {
public:
    // src: reasoned names from the mode transitions
    enum SKY_MODE {
        SKY_MODE_NONE,
        SKY_MODE_INTERIOR,
        SKY_MODE_SKYDOME_ONLY,
        SKY_MODE_FULL,
        SKY_MODE_WORLD_MAP
    };

    virtual ~Sky();
    void SetMode(SKY_MODE aeNewMode);
    void ReloadAllTextures();
    void ClearSounds(bool immediate);
    void ActivateWeatherSounds(const TESWeather* weather);
    void UpdateHDRValues();
    void ClearReferenceEffects();

private:
    NiPointer<BSMultiBoundNode> spRoot;
    NiPointer<NiNode> spMoonsRoot;
    NiPointer<NiNode> spAuroraRoot;
    void* hAurora3d;
    BGSLightingTemplate* pExtLightingOverride;
    unsigned int hCurrentRoom;
    unsigned int hPreviousRoom;
    float fLightingTransition;
    float fLightingTransitionTimer;
    TESClimate* pCurrentClimate;
    TESWeather* pCurrentWeather;
    TESWeather* pLastWeather;
    TESWeather* pDefaultWeather;
    TESWeather* pOverrideWeather;
    TESRegion* pCurrentRegion;
    Atmosphere* pAtmosphere;
    Stars* pStars;
    Sun* pSun;
    Clouds* pClouds;
    Moon* pMasser;
    Moon* pSecunda;
    Precipitation* pPrecip;
    NiColor SkyColor[19];
    NiColor PrevSkyColorA[19];
    NiColor PrevDirAmbColorsA[3][2];
    NiColorA PrevSpecTintFres;
    TESImageSpace* pPrevImageSpace;
    float fPrevFogDistancesA[8];
    float fPrevFogHeight;
    float fPrevFogPower;
    float fPrevFogClamp;
    float fPrevFogHighDensityScale;
    float fLastExtWetness;
    NiColor WaterFogColor;
    NiColor SunSpecularColor;
    float fWindSpeed;
    float fWindAngle;
    float fWindTurbulence;
    float fFogDistances[8];
    float fFogHeight;
    float fFogPower;
    float fFogClamp;
    float fFogHighDensityScale;
    float fCurrentGameHour;
    float fLastWeatherUpdate;
    float fCurrentWeatherPct;
    float fLastWindDirection;
    float fLastWindDirectionRange;
    SKY_MODE eMode;
    BSSimpleList<SkySound*>* pSkySoundList;
    float fFlash;
    uint64_t uiFlashTime;
    unsigned int uiLastMoonPhaseUpdate;
    float fWindowReflectionTimer;
    float fAccelBeginPct;
    unsigned int uiFlags;
};

// src: PC_PDB_2019 0x14064d320
void Sky::SetMode(SKY_MODE aeNewMode)
{
    if (pPrecip) {
        if (tes_2->pInteriorCell && 0.0f == fLastExtWetness) {
            fLastExtWetness = pPrecip->fWetness;
        } else {
            pPrecip->fWetness = fLastExtWetness;
            fLastExtWetness = 0.0f;
        }
    }

    const bool usesSky = aeNewMode == SKY_MODE_SKYDOME_ONLY || aeNewMode == SKY_MODE_FULL;
    if ((eMode == SKY_MODE_NONE || eMode == SKY_MODE_INTERIOR || eMode == SKY_MODE_WORLD_MAP) && usesSky) {
        ReloadAllTextures();
        if (pClouds) {
            pClouds->bReloadTextures = true;
        }
        if (pSun && pSun->spSun) {
            pSun->spSun->SetAppCulled(aeNewMode == SKY_MODE_SKYDOME_ONLY);
        }
    } else if ((eMode == SKY_MODE_SKYDOME_ONLY || eMode == SKY_MODE_FULL || eMode == SKY_MODE_WORLD_MAP) &&
               (aeNewMode == SKY_MODE_NONE || aeNewMode == SKY_MODE_INTERIOR)) {
        eMode = aeNewMode;
        if (pPrecip) {
            pPrecip->Update(0.0f);
        }
        fFlash = 0.0f;
    }

    const unsigned int HideSkyBit = 7; // src: reasoned name from scene culling
    const bool showSky = usesSky && (static_cast<uint8_t>(uiFlags >> HideSkyBit) & 1) == 0;
    if (spRoot) {
        spRoot->SetAppCulled(!showSky);
    }
    if (pSun) {
        pSun->spGlare->SetAppCulled(!showSky);
    }

    if (!showSky && BSImagespaceShaderLensFlare_pSolarLensFlare_DO) {
        BSImagespaceShaderLensFlare_pSolarLensFlare_DO->ClearTextures();
        BSImagespaceShaderLensFlare_pSolarLensFlare_DO = nullptr;
    }

    ClearSounds(false);
    if (usesSky) {
        ActivateWeatherSounds(pCurrentWeather);
        ActivateWeatherSounds(pLastWeather);
    }

    eMode = aeNewMode;
    UpdateHDRValues();
    if (eMode != SKY_MODE_FULL) {
        ClearReferenceEffects();
    }
}
}   // namespace ns_Sky_SetMode

// @f4 0x14064e530  shared/sky/Sky.cpp:2559
namespace ns_Sky_UpdateWeather {
struct Block64 {
    uint64_t q0, q1, q2, q3, q4, q5, q6, q7;
};

struct Block512 {
    Block64 b0, b1, b2, b3, b4, b5, b6, b7;
};

struct TESWeatherList {
    uint64_t m_item;
};

struct TESClimate {
    Block64 unk00;
    uint64_t mNightSky_pAddonsA;
    uint64_t unk48;
    TESWeatherList weatherList;
};

struct TESWeather {
    Block512 unk000;
    Block512 unk200;
    Block512 unk400;
    Block512 unk600;
    Block512 unk800;
    Block64 unkA00;
    uint64_t unkA40;
    uint64_t unkA48;
    uint64_t unkA50;
    uint64_t unkA58;
    uint64_t unkA60;
    uint32_t uiCloudLayerDisabledBits;
    uint8_t unkA6C;
    uint8_t unkA6D;
    uint8_t unkA6E;
    uint8_t transDelta;
    uint32_t unkA70;
    uint8_t unkA74;
    uint8_t unkA75;
    uint8_t unkA76;
    uint8_t weatherFlags;
};

struct TESRegion {
    uint64_t unk00;
};

struct TESRegionListNode {
    TESRegion* region;
    TESRegionListNode* next;
};

struct TESRegionList {
    uint64_t vtbl;
    TESRegionListNode head;
};

struct PauseStateHolder {
    Block512 unk000;
    Block64 unk200;
    Block64 unk240;
    Block64 unk280;
    Block64 unk2C0;
    Block64 unk300;
    uint64_t unk340;
    uint64_t unk348;
    uint64_t unk350;
    uint64_t unk358;
    uint32_t bit0 : 1;
    uint32_t bit1 : 1;

    bool IsBit1() const {
        return bit1 != 0;
    }
};

struct RegionQueryHolder {
    Block64 unk00;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    void* unk58;
};

struct DefaultRegionHolder {
    Block64 unk00;
    uint64_t unk40;
    TESRegion* defaultRegion;
};

struct DataHandlerHolder {
    Block512 unk000;
    Block512 unk200;
    Block512 unk400;
    Block512 unk600;
    Block512 unk800;
    Block512 unkA00;
    Block512 unkC00;
    Block64 unkE00;
    Block64 unkE40;
    Block64 unkE80;
    Block64 unkEC0;
    Block64 unkF00;
    uint64_t unkF40;
    uint64_t unkF48;
    TESRegionList* regionList;
};

struct Sky;

extern PauseStateHolder* pSaveLoadGame;
extern RegionQueryHolder* tes_2;
extern DefaultRegionHolder* BSTSingletonSDMBase_pinstanceS_PlayerRegionState;
extern DataHandlerHolder* BSTSingletonSDMBase_pinstanceS_TESDataHandler;
extern float fWeatherTransMax_uValue_str;
extern float fWeatherTransMin_uValue_str;
extern float fWeatherTransAccel_uValue_str;
extern bool bPrecipitationOcclusion_uValue_str;
extern bool Precipitation_bRainOcclusion;

extern TESWeather* TESForm_GetFormByNumericID(uint32_t formID);
extern void TESRegion_SetCurrentWeather(TESRegion* region, TESWeather* weather);
extern TESWeather* TESRegion_SelectWeather(TESRegion* region);
extern bool TESRegion_UsesWeather(TESRegion* region, TESWeather* weather);
extern TESRegion* TESObjectCELL_GetSkyRegion(void* holder);
extern TESWeather* TESWeatherList_GetRandomWeather(TESWeatherList* list);
extern bool TESWeatherList_UsesWeather(TESWeatherList* list, TESWeather* weather);
extern void Clouds_ClearTransTextures(void* clouds);
extern void Precipitation_ToggleRainOcclusion();
extern void Precipitation_FlushAll(void* precipitation);
extern void Sky_UpdateHDRValues(Sky* sky);
extern void Sky_UpdateSkyStaticReferences(Sky* sky);
extern float Sky_GetCurrentWeatherDuration(Sky* sky);
extern float Sky_GetCurrentWeatherTimeElapsed(Sky* sky);
extern float BSRandom_Float0To1();

class Clouds;
class Precipitation;
struct Sky {
    Block64 unk000;
    TESClimate* currentClimate;
    TESWeather* currentWeather;
    TESWeather* lastWeather;
    TESWeather* defaultWeather;
    TESWeather* overrideWeather;
    TESRegion* currentRegion;
    uint64_t pAtmosphere;
    uint64_t pStars;
    uint64_t pSun;
    Clouds* clouds;
    uint64_t pMasser;
    uint64_t pSecunda;
    Precipitation* precipitation;
    Block512 unk0A8;
    Block64 unk2A8;
    Block64 unk2E8;
    uint64_t unk328;
    uint64_t unk330;
    uint64_t unk338;
    uint64_t unk340;
    uint64_t unk348;
    uint64_t unk350;
    float currentGameHour;
    float lastWeatherUpdate;
    float currentWeatherPct;
    uint32_t fLastWindDirection;
    uint32_t fLastWindDirectionRange;
    uint32_t mode;
    uint64_t pSkySoundList;
    uint64_t unk378;
    uint64_t uiFlashTime;
    uint64_t unk388;
    float weatherPctSave;
    union {
        uint32_t flags;
        struct {
            uint32_t flag0 : 1;
            uint32_t flag1_2 : 2;
            uint32_t flag3 : 1;
            uint32_t flag4 : 1;
            uint32_t flag5_20 : 16;
            uint32_t flag21 : 1;
            uint32_t flag22 : 1;
            uint32_t flag23 : 1;
            uint32_t flag24 : 1;
        };
    };

    void UpdateWeather();
};

void Sky::UpdateWeather() {
    if (!currentClimate) {
        return;
    }

    if (overrideWeather) {
        float elapsed = currentGameHour + (currentGameHour < lastWeatherUpdate ? 24.0f : 0.0f) - lastWeatherUpdate;
        if (elapsed > Sky_GetCurrentWeatherDuration(this)) {
            flag21 = 1;
            overrideWeather = nullptr;
        }
    }

    bool shouldUpdate = (overrideWeather == nullptr);
    bool forceRegionUpdate = false;
    if (currentWeather && pSaveLoadGame->IsBit1()) {
        shouldUpdate = false;
        forceRegionUpdate = true;
    }

    TESWeather* nextWeather = nullptr;
    if (shouldUpdate) {
        TESRegion* region = nullptr;
        if (tes_2->unk58) {
            region = TESObjectCELL_GetSkyRegion(tes_2->unk58);
        }
        if (!region) {
            region = BSTSingletonSDMBase_pinstanceS_PlayerRegionState->defaultRegion;
        }

        bool hasCurrentWeather = !region || TESRegion_UsesWeather(region, currentWeather);

        TESRegion* oldRegion = currentRegion;
        if (oldRegion != region || !hasCurrentWeather || flag21) {
            if (region) {
                nextWeather = TESRegion_SelectWeather(region);
                if (currentWeather != nextWeather && hasCurrentWeather) {
                    if (BSRandom_Float0To1() > Sky_GetCurrentWeatherTimeElapsed(this) / Sky_GetCurrentWeatherDuration(this)) {
                        nextWeather = currentWeather;
                    }
                }
            } else if (oldRegion) {
                if (currentWeather != defaultWeather && TESWeatherList_UsesWeather(&currentClimate->weatherList, currentWeather)) {
                    if (BSRandom_Float0To1() > Sky_GetCurrentWeatherTimeElapsed(this) / Sky_GetCurrentWeatherDuration(this)) {
                        defaultWeather = currentWeather;
                    }
                }
                if (!defaultWeather) {
                    defaultWeather = TESWeatherList_GetRandomWeather(&currentClimate->weatherList);
                }
                if (!defaultWeather) {
                    defaultWeather = TESForm_GetFormByNumericID(0x15e);
                }
                nextWeather = defaultWeather;
            }
            currentRegion = region;
        } else if (Sky_GetCurrentWeatherTimeElapsed(this) > Sky_GetCurrentWeatherDuration(this)) {
            if (oldRegion) {
                nextWeather = TESRegion_SelectWeather(oldRegion);
            } else {
                defaultWeather = TESWeatherList_GetRandomWeather(&currentClimate->weatherList);
                if (!defaultWeather) {
                    defaultWeather = TESForm_GetFormByNumericID(0x15e);
                }
                nextWeather = defaultWeather;
            }
        } else if (!oldRegion) {
            if (!defaultWeather) {
                defaultWeather = TESWeatherList_GetRandomWeather(&currentClimate->weatherList);
            }
            if (!defaultWeather) {
                defaultWeather = TESForm_GetFormByNumericID(0x15e);
            }
            nextWeather = defaultWeather;
        }
    } else {
        nextWeather = overrideWeather;
    }

    if (!currentWeather && !nextWeather) {
        if (!defaultWeather) {
            defaultWeather = TESWeatherList_GetRandomWeather(&currentClimate->weatherList);
        }
        if (!defaultWeather) {
            defaultWeather = TESForm_GetFormByNumericID(0x15e);
        }
        nextWeather = defaultWeather;
    }

    bool notifyRegions = forceRegionUpdate;
    if (nextWeather && (!lastWeather || flag4) && nextWeather != currentWeather) {
        if (!(flags & 0x1000010u) && mode != 1 && mode != 2) {
            lastWeather = currentWeather;
        } else {
            lastWeather = nullptr;
            if (precipitation) {
                Precipitation_FlushAll(precipitation);
            }
            if (clouds) {
                Clouds_ClearTransTextures(clouds);
            }
        }
        currentWeather = nextWeather;
        if (!pSaveLoadGame->IsBit1()) {
            lastWeatherUpdate = currentGameHour;
        }
        flag0 = 1;
        flag22 = 0;
        notifyRegions = true;
    } else {
        flag0 = 0;
    }

    if (notifyRegions) {
        TESRegionList* list = BSTSingletonSDMBase_pinstanceS_TESDataHandler->regionList;
        if (list) {
            for (TESRegionListNode* node = &list->head; node && node->region; node = node->next) {
                TESRegion_SetCurrentWeather(node->region, currentWeather);
            }
        }
    }

    if (!currentWeather) {
        currentWeatherPct = 0.0f;
    } else if (!lastWeather) {
        currentWeatherPct = 1.0f;
    } else {
        float elapsed = currentGameHour + (currentGameHour < lastWeatherUpdate ? 24.0f : 0.0f) - lastWeatherUpdate;
        float transDuration = (static_cast<float>(currentWeather->transDelta) / 255.0f) * (fWeatherTransMax_uValue_str - fWeatherTransMin_uValue_str) + fWeatherTransMin_uValue_str;
        currentWeatherPct = elapsed / transDuration;
    }

    if (flags & 8u) {
        currentWeatherPct = (currentWeatherPct - weatherPctSave) * (fWeatherTransAccel_uValue_str + 1.0f) + weatherPctSave;
    }

    if (currentWeatherPct > 1.0f) {
        flags &= ~8u;
        lastWeather = nullptr;
        currentWeatherPct = 1.0f;
        weatherPctSave = 0.0f;
    }

    Sky_UpdateSkyStaticReferences(this);

    if (currentWeather && lastWeather) {
        flags |= 0x400000u;
    } else {
        flags &= ~0x400000u;
    }

    bool rainOcclusion = bPrecipitationOcclusion_uValue_str && currentWeather && (currentWeather->weatherFlags & 0x40u);
    if (rainOcclusion != Precipitation_bRainOcclusion) {
        Precipitation_ToggleRainOcclusion();
    }

    Sky_UpdateHDRValues(this);
    flags &= ~0x1200010u;
}
}   // namespace ns_Sky_UpdateWeather

// @f4 0x14064f950  shared/sky/Sky.cpp:1571
#pragma push_macro("INTERIOR_CELL")
namespace ns_Sky_UpdateFog {
class BGSLightingTemplate;
class TESObjectCELL;

struct TESWeatherFog {
  float fDayNear;
  float fDayFar;
  float fNightNear;
  float fNightFar;
  float fDayPower;
  float fNightPower;
  float fDayClamp;
  float fNightClamp;
  float fDayNearHeightMid;
  float fDayNearHeightRange;
  float fNightNearHeightMid;
  float fNightNearHeightRange;
  float fDayHighDensityScale;
  float fNightHighDensityScale;
  float fDayFarHeightMid;
  float fDayFarHeightRange;
  float fNightFarHeightMid;
  float fNightFarHeightRange;
};

class TESWeather {
public:
  char pad000[0xa80];
  TESWeatherFog FogData;
};

class Sky;
extern BGSLightingTemplate *Sky_GetCurrentRoomLightingTemplate(const Sky *self);
extern BGSLightingTemplate *Sky_GetPreviousRoomLightingTemplate(const Sky *self);
extern float Sky_GetBeginSunriseColors(Sky *self);
extern float Sky_GetSunriseEnd(Sky *self);
extern float Sky_GetSunsetBegin(Sky *self);
extern float Sky_GetEndSunsetColors(Sky *self);
extern float TESObjectCELL_GetDataFogFarPlane(TESObjectCELL *self);
extern float TESObjectCELL_GetDataFogNearPlane(TESObjectCELL *self);
extern float TESObjectCELL_GetDataFogHeightMid(TESObjectCELL *self);
extern float TESObjectCELL_GetDataFogHeightRange(TESObjectCELL *self);
extern float TESObjectCELL_GetDataFogFarHeightMid(TESObjectCELL *self);
extern float TESObjectCELL_GetDataFogFarHeightRange(TESObjectCELL *self);
extern float TESObjectCELL_GetDataFogPower(TESObjectCELL *self);
extern float TESObjectCELL_GetDataFogClamp(TESObjectCELL *self);
extern float TESObjectCELL_GetDataFogHighDensityScale(TESObjectCELL *self);
extern float BGSLightingTemplate_GetDataFogFarPlane(BGSLightingTemplate *self);
extern float BGSLightingTemplate_GetDataFogNearPlane(BGSLightingTemplate *self);
extern float BGSLightingTemplate_GetDataFogHeightMid(BGSLightingTemplate *self);
extern float BGSLightingTemplate_GetDataFogHeightRange(BGSLightingTemplate *self);
extern float BGSLightingTemplate_GetDataFogFarHeightMid(BGSLightingTemplate *self);
extern float BGSLightingTemplate_GetDataFogFarHeightRange(BGSLightingTemplate *self);
extern float BGSLightingTemplate_GetDataFogPower(BGSLightingTemplate *self);
extern float BGSLightingTemplate_GetDataFogClamp(BGSLightingTemplate *self);
extern float BGSLightingTemplate_GetDataFogHighDensityScale(BGSLightingTemplate *self);
extern void Sky_UpdateFogFromTemplate(Sky *self);

class TES;
extern TES *tes_2;
class TES {
public:
  char pad00[0x58];
  TESObjectCELL *pInteriorCell;
  static TES *GetSingleton() { return tes_2; }
  TESObjectCELL *GetInteriorCell() const { return pInteriorCell; }
};

#define INTERIOR_CELL TES::GetSingleton()->GetInteriorCell()
class Main {
public:
  virtual void Unk00();
  virtual void ProcessEvent();
  virtual void GetRTTI();
  virtual void Unk03();
  virtual void Unk04();
  virtual void IsSwitchNode();
  virtual void IsFadeNode();
  virtual void IsMultiBoundNode();
  virtual void IsGeometry();
  virtual void IsTriStrips();
  virtual void IsTriShape();
  virtual void IsDynamicTriShape();
  virtual void IsSegmentedTriShape();
  virtual void IsSubIndexTriShape();
  virtual void IsNiGeometry();
  virtual void IsNiTriBasedGeom();
  virtual void IsNiTriShape();
  virtual void IsParticlesGeom();
  virtual void IsParticleSystem();
  virtual void IsLinesGeom();
  virtual void IsLight();
  virtual void IsBhkNiCollisionObject();
  virtual void IsBhkBlendCollisionObject();
  virtual void IsBhkRigidBody();
  virtual void IsBhkLimitedHingeConstraint();
  virtual void IsbhkNPCollisionObject();
  virtual void CreateClone();
  virtual void LoadBinary();
  virtual void LinkObject();
  virtual void RegisterStreamables();
  virtual void SaveBinary();
  virtual void IsEqual();
  virtual void ProcessClone();
  virtual void PostLinkObject();
  virtual void StreamCanSkip();
  virtual void GetStreamableRTTI();
  virtual void GetBlockAllocationSize();
  virtual void GetGroup();
  virtual void SetGroup();
  virtual void IsNiControllerManager();
  virtual void UpdateControllers();
  virtual void PerformOp();
  virtual void AttachProperty();
  virtual void SetMaterialNeedsUpdate();
  virtual void SetDefaultMaterialNeedsUpdateFlag();
  virtual void SetAppCulled();
  virtual void GetObjectByName();
  virtual void SetSelectiveUpdateFlags();
  virtual void UpdateDownwardPass();
  virtual void UpdateSelectedDownwardPass();
  virtual void UpdateRigidDownwardPass();
  virtual void UpdateWorldBound();
  virtual void UpdateWorldData();
  virtual void UpdateTransformAndBounds();
  virtual void UpdateTransforms();
  virtual void PreAttachUpdate();
  virtual void PostAttachUpdate();
  virtual void OnVisible();
  virtual void AttachChild();
  virtual void InsertChildAt();
  virtual void Unk3c();
  virtual void Unk3d();
  virtual void Unk3e();
  virtual void Unk3f();
  virtual void Unk40();
  virtual void Unk41();
  virtual void UpdateUpwardPass();
  virtual float GetFarClip();
};
extern Main *Main_spWorldRoot;
extern bool BGSTerrainManager_bEnabled;
extern float BSSceneGraph_fNearDistance_uValue_str;

class Sky {
public:
  char pad000[0x28];
  BGSLightingTemplate *pExtLightingOverride;
  char pad030[0x18];
  TESWeather *pCurrentWeather;
  TESWeather *pLastWeather;
  char pad058[0x328 - 0x58];
  float fFogDistances[8];
  float fFogHeight;
  float fFogPower;
  float fFogClamp;
  float fFogHighDensityScale;
  float fCurrentGameHour;
  float fLastWeatherUpdate;
  float fCurrentWeatherPct;
  float fLastWindDirection;
  float fLastWindDirectionRange;
  int eMode;
  char pad370[0x394 - 0x370];
  unsigned uiFlags;

  bool TestFlag(unsigned bit) const { return (uiFlags >> bit) & 1; }
  void UpdateFog();
};

// src: PC_PDB_2019 0x14064f950
void Sky::UpdateFog() {
  if (pCurrentWeather && eMode == 3) {
    if (Sky_GetCurrentRoomLightingTemplate(this) || Sky_GetPreviousRoomLightingTemplate(this) || TestFlag(23)) {
      Sky_UpdateFogFromTemplate(this);
    } else {
      float fsunriseBegin = Sky_GetBeginSunriseColors(this);
      float fsunriseEnd = Sky_GetSunriseEnd(this);
      float fsunsetBegin = Sky_GetSunsetBegin(this);
      float fsunsetEnd = Sky_GetEndSunsetColors(this);
      float fhour = fCurrentGameHour;
      float fday;
      if (fsunriseBegin < fhour && fhour < fsunriseEnd)
        fday = (fhour - fsunriseBegin) / (fsunriseEnd - fsunriseBegin);
      else if (fsunriseEnd <= fhour && fhour <= fsunsetBegin)
        fday = 1.0f;
      else if (fsunsetBegin < fhour && fhour < fsunsetEnd)
        fday = (fsunsetEnd - fhour) / (fsunsetEnd - fsunsetBegin);
      else
        fday = 0.0f;
      float fnight = 1.0f - fday;
      fFogDistances[0] = fnight * pCurrentWeather->FogData.fNightNear + fday * pCurrentWeather->FogData.fDayNear;
      fFogDistances[1] = fnight * pCurrentWeather->FogData.fNightFar + fday * pCurrentWeather->FogData.fDayFar;
      fFogDistances[4] =
          fnight * pCurrentWeather->FogData.fNightNearHeightMid + fday * pCurrentWeather->FogData.fDayNearHeightMid;
      fFogDistances[5] = fnight * pCurrentWeather->FogData.fNightNearHeightRange +
                         fday * pCurrentWeather->FogData.fDayNearHeightRange;
      fFogDistances[6] =
          fnight * pCurrentWeather->FogData.fNightFarHeightMid + fday * pCurrentWeather->FogData.fDayFarHeightMid;
      fFogDistances[7] = fnight * pCurrentWeather->FogData.fNightFarHeightRange +
                         fday * pCurrentWeather->FogData.fDayFarHeightRange;
      fFogPower = fnight * pCurrentWeather->FogData.fNightPower + fday * pCurrentWeather->FogData.fDayPower;
      fFogClamp = fnight * pCurrentWeather->FogData.fNightClamp + fday * pCurrentWeather->FogData.fDayClamp;
      fFogHighDensityScale = fnight * pCurrentWeather->FogData.fNightHighDensityScale +
                             fday * pCurrentWeather->FogData.fDayHighDensityScale;
      if (pLastWeather) {
        fFogDistances[0] *= fCurrentWeatherPct;
        fFogDistances[0] +=
            (fnight * pLastWeather->FogData.fNightNear + fday * pLastWeather->FogData.fDayNear) *
            (1.0f - fCurrentWeatherPct);
        fFogDistances[1] *= fCurrentWeatherPct;
        fFogDistances[1] += (fnight * pLastWeather->FogData.fNightFar + fday * pLastWeather->FogData.fDayFar) *
                            (1.0f - fCurrentWeatherPct);
        fFogDistances[4] *= fCurrentWeatherPct;
        fFogDistances[4] += (fnight * pLastWeather->FogData.fNightNearHeightMid +
                             fday * pLastWeather->FogData.fDayNearHeightMid) *
                            (1.0f - fCurrentWeatherPct);
        fFogDistances[5] *= fCurrentWeatherPct;
        fFogDistances[5] += (fnight * pLastWeather->FogData.fNightNearHeightRange +
                             fday * pLastWeather->FogData.fDayNearHeightRange) *
                            (1.0f - fCurrentWeatherPct);
        fFogDistances[6] *= fCurrentWeatherPct;
        fFogDistances[6] += (fnight * pLastWeather->FogData.fNightFarHeightMid +
                             fday * pLastWeather->FogData.fDayFarHeightMid) *
                            (1.0f - fCurrentWeatherPct);
        fFogDistances[7] *= fCurrentWeatherPct;
        fFogDistances[7] += (fnight * pLastWeather->FogData.fNightFarHeightRange +
                             fday * pLastWeather->FogData.fDayFarHeightRange) *
                            (1.0f - fCurrentWeatherPct);
        fFogPower *= fCurrentWeatherPct;
        fFogPower += (fnight * pLastWeather->FogData.fNightPower + fday * pLastWeather->FogData.fDayPower) *
                     (1.0f - fCurrentWeatherPct);
        fFogClamp *= fCurrentWeatherPct;
        fFogClamp += (fnight * pLastWeather->FogData.fNightClamp + fday * pLastWeather->FogData.fDayClamp) *
                     (1.0f - fCurrentWeatherPct);
        fFogHighDensityScale *= fCurrentWeatherPct;
        fFogHighDensityScale += (fnight * pLastWeather->FogData.fNightHighDensityScale +
                                 fday * pLastWeather->FogData.fDayHighDensityScale) *
                                (1.0f - fCurrentWeatherPct);
      }
    }
  } else if (eMode == 1 || eMode == 2) {
    if (Sky_GetCurrentRoomLightingTemplate(this) || Sky_GetPreviousRoomLightingTemplate(this) || TestFlag(23)) {
      Sky_UpdateFogFromTemplate(this);
    } else if (tes_2 && tes_2->pInteriorCell) {
      float ffar = TESObjectCELL_GetDataFogFarPlane(INTERIOR_CELL);
      if (!(ffar > 0.0f) || ffar > 163840.0f)
        ffar = 163840.0f;
      float fnear = TESObjectCELL_GetDataFogNearPlane(INTERIOR_CELL);
      if (!(fnear > 0.0f) || fnear > ffar)
        fnear = ffar * 0.17000002f;
      fFogDistances[0] = fnear;
      fFogDistances[1] = ffar;
      fFogDistances[4] = TESObjectCELL_GetDataFogHeightMid(INTERIOR_CELL);
      fFogDistances[5] = TESObjectCELL_GetDataFogHeightRange(INTERIOR_CELL);
      fFogDistances[6] = TESObjectCELL_GetDataFogFarHeightMid(INTERIOR_CELL);
      fFogDistances[7] = TESObjectCELL_GetDataFogFarHeightRange(INTERIOR_CELL);
      fFogPower = TESObjectCELL_GetDataFogPower(INTERIOR_CELL);
      fFogClamp = TESObjectCELL_GetDataFogClamp(INTERIOR_CELL);
      fFogHighDensityScale = TESObjectCELL_GetDataFogHighDensityScale(INTERIOR_CELL);
    } else if (pExtLightingOverride) {
      float ffar = BGSLightingTemplate_GetDataFogFarPlane(pExtLightingOverride);
      if (!(ffar > 0.0f) || ffar > 163840.0f)
        ffar = 163840.0f;
      float fnear = BGSLightingTemplate_GetDataFogNearPlane(pExtLightingOverride);
      if (!(fnear > 0.0f) || fnear > ffar)
        fnear = ffar * 0.17000002f;
      fFogDistances[0] = fnear;
      fFogDistances[1] = ffar;
      fFogDistances[4] = BGSLightingTemplate_GetDataFogHeightMid(pExtLightingOverride);
      fFogDistances[5] = BGSLightingTemplate_GetDataFogHeightRange(pExtLightingOverride);
      fFogDistances[6] = BGSLightingTemplate_GetDataFogFarHeightMid(pExtLightingOverride);
      fFogDistances[7] = BGSLightingTemplate_GetDataFogFarHeightRange(pExtLightingOverride);
      fFogPower = BGSLightingTemplate_GetDataFogPower(pExtLightingOverride);
      fFogClamp = BGSLightingTemplate_GetDataFogClamp(pExtLightingOverride);
      fFogHighDensityScale = BGSLightingTemplate_GetDataFogHighDensityScale(pExtLightingOverride);
    }
  } else {
    fFogDistances[0] = 163840.0f;
    fFogDistances[1] = 163841.0f;
    fFogDistances[4] = 0.0f;
    fFogDistances[5] = 20000.0f;
    fFogDistances[6] = 0.0f;
    fFogDistances[7] = 20000.0f;
    fFogPower = 1.0f;
    fFogClamp = 1.0f;
    fFogHighDensityScale = 1.0f;
  }
  if (!BGSTerrainManager_bEnabled) {
    float ffarClip = Main_spWorldRoot->GetFarClip();
    float fminDistance = BSSceneGraph_fNearDistance_uValue_str;
    fFogDistances[0] = fFogDistances[0] - (fFogDistances[1] - ffarClip) / (fFogDistances[1] - fminDistance) *
                                              (fFogDistances[0] - fminDistance);
    fFogDistances[1] = ffarClip;
    fFogDistances[0] = ffarClip < fFogDistances[0] ? ffarClip : fFogDistances[0];
  }
}
}   // namespace ns_Sky_UpdateFog
#pragma pop_macro("INTERIOR_CELL")

// @f4 0x140650190  shared/sky/Sky.cpp:1770
namespace ns_Sky_UpdateWind {
struct TESWeather {
  unsigned char weatherData[0xa6c];
  unsigned char speed;
  unsigned char weatherSettings[0x10];
  unsigned char direction, directionRange, turbulence;
};
struct Sky {
  unsigned char sceneAndClimate[0x48];
  TESWeather *currentWeather, *lastWeather;
  unsigned char skyLighting[0x31c - 0x58];
  float windSpeed, windAngle, windTurbulence;
  float fogDistances[8], fogHeight, fogPower, fogClamp, fogHighDensityScale;
  float currentGameHour, lastWeatherUpdate, currentWeatherPct;
  float lastWindDirection, lastWindDirectionRange;
  unsigned mode;
  unsigned char skySoundAndFlash[0x394 - 0x370];
  unsigned flags;
  void UpdateWind();
};
struct WeatherUpdateState {
  unsigned char state[0x360];
  unsigned flags;
};
extern WeatherUpdateState *pSaveLoadGame;
extern float fWindHighestFrequency_uValue_str, fWindLowestFrequency_uValue_str, fWindSpeedLowestLowMultiplier_uValue_str, fWindSpeedHighestHighMultiplier_uValue_str;
extern float BSShaderManager_fWindMagnitude, BSShaderManager_fWindFrequency, BSShaderManager_fWindMinSpeed, BSShaderManager_fWindMaxSpeed,
    BSShaderManager_fWindAngle;
extern const float TWOPI_Sky, DEG_TO_RAD_Sky;
extern float BSRandom_Float(float low, float high);

// src: Sky weather and wind fields in the public class layout.
void Sky::UpdateWind() {
  if (!currentWeather || mode != 3)
    return;
  float oldSpeed = windSpeed;
  windSpeed = currentWeather->speed / 255.0f;
  if (lastWeather) {
    windSpeed *= currentWeatherPct;
    windSpeed += (lastWeather->speed / 255.0f) * (1.0f - currentWeatherPct);
  }
  if (oldSpeed != windSpeed) {
    flags |= 0x100000;
    BSShaderManager_fWindMagnitude = windSpeed;
  }
  float oldTurbulence = windTurbulence;
  windTurbulence = currentWeather->turbulence / 255.0f;
  if (lastWeather) {
    windTurbulence *= currentWeatherPct;
    windTurbulence +=
        (lastWeather->turbulence / 255.0f) * (1.0f - currentWeatherPct);
  }
  if (oldTurbulence != windTurbulence || oldSpeed != windSpeed) {
    flags |= 0x100000;
    BSShaderManager_fWindFrequency = (1.0f - windTurbulence) * fWindLowestFrequency_uValue_str +
                    windTurbulence * fWindHighestFrequency_uValue_str;
    BSShaderManager_fWindMinSpeed =
        ((1.0f - windTurbulence) + windTurbulence * fWindSpeedLowestLowMultiplier_uValue_str) * windSpeed;
    BSShaderManager_fWindMaxSpeed =
        ((1.0f - windTurbulence) + windTurbulence * fWindSpeedHighestHighMultiplier_uValue_str) * windSpeed;
  }
  float direction = currentWeather->direction / 255.0f * 360.0f;
  float range = currentWeather->directionRange / 255.0f * 180.0f;
  if (((flags & 3) > 0) ||
      (static_cast<unsigned char>(pSaveLoadGame->flags >> 1) & 1) ||
      direction != lastWindDirection || range != lastWindDirectionRange) {
    lastWindDirection = direction;
    lastWindDirectionRange = range;
    float offset = range * 0.5f;
    if (offset > 0.0f) {
      float deviation = offset;
      float low = direction - offset, high = direction + offset;
      for (int sample = 0; sample < 4; ++sample) {
        float change = BSRandom_Float(low, high) - direction;
        float absolute = fabsf(change);
        if (absolute < deviation) {
          deviation = absolute;
          offset = change;
        }
      }
    } else {
      offset = 0.0f;
    }
    float angle = (direction + offset) * DEG_TO_RAD_Sky;
    if (angle >= TWOPI_Sky)
      angle -= TWOPI_Sky;
    else if (angle < 0.0f)
      angle += TWOPI_Sky;
    flags |= 0x100000;
    windAngle = angle;
    BSShaderManager_fWindAngle = windAngle;
  }
}
}   // namespace ns_Sky_UpdateWind

// @f4 0x140650510  shared/sky/Sky.cpp:2747
namespace ns_Sky_UpdateSound {
class MagicItem;
class TESBoundObject;

void TESObjectREFR_QuickRelease_MagicItem(TESObjectREFR*, MagicItem*, TESObjectREFR*, TESBoundObject*);

class TESWeather {
public:
    enum SpellContext { kLightning };

    MagicItem* CheckApplySpell(SpellContext, float) const;

    uint8_t pad00[0xa72];
    uint8_t soundFadeIn;
    uint8_t soundFadeOut;
    uint8_t lightningFadeIn;
    uint8_t lightningFadeOut;
    uint8_t lightningFrequency;
};


class SkySound : public BSSoundHandle {
public:
    void Play(float);

    TESWeather* weather;
    BSISoundDescriptor* descriptor;
    uint32_t kind;
    uint32_t nextPlayTick : 31;
    uint32_t markedForRemoval : 1;
};

typedef BSSimpleList<SkySound*> SkySoundList;

struct WeatherSoundState {
    uint8_t pad00[0x360];
    uint32_t flags;
    bool IsWeatherAudio() const { return (flags >> 1) & 1; }
};

class Sky {
public:
    void UpdateSound();
    void ActivateWeatherSounds(const TESWeather*);

private:
    uint8_t pad00[0x48];
    TESWeather* pCurrentWeather;
    TESWeather* pLastWeather;
    uint8_t pad58[0x308];
    float fCurrentWeatherPct;
    uint8_t pad364[8];
    uint32_t eMode;
    SkySoundList* pSkySoundList;
    float fFlash;
    uint64_t uiFlashTime;
    uint8_t pad388[12];
    uint32_t uiFlags;
};

namespace BSRandom {
    unsigned int UnsignedInt(unsigned int);
}

uint8_t BSSoundHandle_IsValid(BSSoundHandle*);
void BSSoundHandle_Stop(BSSoundHandle*);
__declspec(noalias) void BSSimpleList_SkySound_dtor(SkySoundList*);
extern "C" __declspec(dllimport) uint64_t __stdcall GetTickCount64();

extern const float real_3f800000;
extern const float real_3a83126f;
extern const float real_3b808081;
extern const float real_3f7fbe77;
extern uint8_t SkySound_ucThunderCount;
extern bool bCleanList;
extern WeatherSoundState* pSaveLoadGame;
extern TESObjectREFR* pPlayer_2;
extern uint64_t appTimer_uiLastTime;

// src: PC_PDB_2019 0x140650510
void Sky::UpdateSound()
{
    SkySoundList* link = pSkySoundList;

    if (bCleanList) {
        SkySoundList* memKept = static_cast<SkySoundList*>(
            MemoryManager::Instance().Allocate(sizeof(SkySoundList), 0, false));
        SkySoundList* kept;
        if (memKept) {
            memKept->m_item = 0;
            memKept->m_pkNext = 0;
            kept = memKept;
        } else {
            kept = 0;
        }

        SkySoundList oldHandleList;
        oldHandleList.m_item = 0;
        oldHandleList.m_pkNext = 0;

        for (; link && link->m_item; link = link->m_pkNext) {
            SkySound* sound = link->m_item;
            if (sound->markedForRemoval > 0) {
                if (sound->kind == 3)
                    --SkySound_ucThunderCount;
                sound->Release(true);
                MemoryManager::Instance().Deallocate(sound, false);
            } else {
                if (kept->m_item) {
                    SkySoundList* memDisp = static_cast<SkySoundList*>(
                        MemoryManager::Instance().Allocate(sizeof(SkySoundList), 0, false));
                    SkySoundList* displaced;
                    if (memDisp) {
                        SkySound* prevItem = kept->m_item;
                        memDisp->m_pkNext = 0;
                        memDisp->m_item = prevItem;
                        displaced = memDisp;
                    } else {
                        displaced = 0;
                    }
                    displaced->m_pkNext = kept->m_pkNext;
                    kept->m_pkNext = displaced;
                }
                kept->m_item = sound;
            }
        }

        for (link = &oldHandleList; link && link->m_item;) {
            SkySound* sound = link->m_item;
            link = link->m_pkNext;
            if (BSSoundHandle_IsValid(sound)) {
                bool found = false;
                SkySoundList* candidate = kept;
                do {
                    if (!candidate || !candidate->m_item)
                        break;
                    if (candidate->m_item->descriptor == sound->descriptor)
                        found = true;
                    candidate = candidate->m_pkNext;
                } while (!found);
                if (found)
                    continue;
                sound->Release(true);
            }
            MemoryManager::Instance().Deallocate(sound, false);
        }

        SkySoundList* head;
        do {
            head = pSkySoundList;
            oldHandleList.m_item = 0;
            while (head->m_pkNext) {
                SkySoundList* next = head->m_pkNext->m_pkNext;
                head->m_pkNext->m_pkNext = 0;
                SkySoundList* removed = head->m_pkNext;
                if (removed) {
                    BSSimpleList_SkySound_dtor(removed);
                    MemoryManager::Instance().Deallocate(removed, false);
                }
                head->m_pkNext = next;
            }
            head->m_item = 0;
        } while (head->m_item);

        SkySoundList* previousList = pSkySoundList;
        if (previousList) {
            BSSimpleList_SkySound_dtor(previousList);
            MemoryManager::Instance().Deallocate(previousList, false);
        }

        pSkySoundList = kept;
        link = kept;
        bCleanList = false;
        BSSimpleList_SkySound_dtor(&oldHandleList);
     }

    if ((uiFlags & 3u) > 0 || pSaveLoadGame->IsWeatherAudio())
        ActivateWeatherSounds(pCurrentWeather);

    if (link) {
        const float fullVolume = real_3f800000;
        const float fadeOutOffset = real_3a83126f;
        const float fadeScale = real_3b808081;
        const float fadeMultiplier = real_3f7fbe77;

        do {
            SkySound* sound = link->m_item;
            if (!sound)
                break;
            if (!BSSoundHandle_IsValid(sound))
                continue;

            if (eMode - 2u <= 1u) {
                TESWeather* weather = sound->weather;
                TESWeather* current = pCurrentWeather;
                if (weather == current || weather == pLastWeather) {
                    if (sound->kind == 3) {
                        if (!sound->IsPlaying()) {
                            const uint32_t tick = static_cast<uint32_t>(GetTickCount64());
                            if (tick > sound->nextPlayTick) {
                                sound->nextPlayTick = tick + 30u;
                                const uint32_t roll = BSRandom::UnsignedInt(0xffffffffu);
                                const uint32_t interval =
                                    static_cast<uint32_t>(SkySound_ucThunderCount) *
                                    static_cast<uint32_t>(sound->weather->lightningFrequency);
                                if (roll % interval == 0) {
                                    float volume;
                                    if (sound->weather == pCurrentWeather) {
                                        const float start = static_cast<float>(pCurrentWeather->lightningFadeIn)
                                            * fadeScale * fadeMultiplier;
                                        const float pct = fCurrentWeatherPct;
                                        if (!(pct >= start))
                                            continue;
                                        volume = (pct - start) / (fullVolume - start);
                                    } else {
                                        const float pct = fCurrentWeatherPct;
                                        const float end = static_cast<float>(pLastWeather->lightningFadeOut)
                                            * fadeScale * fadeMultiplier + fadeOutOffset;
                                        if (pct >= end)
                                            continue;
                                        volume = fullVolume - pct / end;
                                    }

                                    if (volume != 0.0f) {
                                        sound->Play(volume);
                                        fFlash = volume;
                                        uiFlashTime = appTimer_uiLastTime;
                                        MagicItem* spell = pCurrentWeather->CheckApplySpell(
                                            TESWeather::kLightning, volume);
                                        if (spell) {
                                            TESObjectREFR* target = pPlayer_2;
                                            TESObjectREFR_QuickRelease_MagicItem(target, spell, target, 0);
                                        }
                                    }
                                }
                            }
                        }
                    } else {
                        float volume;
                        float otherVolume;

                        if (sound->kind == 1) {
                            const float start = static_cast<float>(current->soundFadeIn)
                                * fadeScale * fadeMultiplier;
                            const float end = pLastWeather
                                ? static_cast<float>(pLastWeather->soundFadeOut)
                                    * fadeScale * fadeMultiplier + fadeOutOffset
                                : 0.0f;

                            if (weather == current) {
                                const float pct = fCurrentWeatherPct;
                                if (!(pct >= start))
                                    volume = 0.0f;
                                else
                                    volume = (pct - start) / (fullVolume - start);
                                if (!(pct >= end))
                                    otherVolume = fullVolume - pct / end;
                                else
                                    otherVolume = 0.0f;
                            } else {
                                const float pct = fCurrentWeatherPct;
                                if (!(pct >= end))
                                    volume = fullVolume - pct / end;
                                else
                                    volume = 0.0f;
                                if (!(pct >= start))
                                    otherVolume = 0.0f;
                                else
                                    otherVolume = (pct - start) / (fullVolume - start);
                            }
                        } else if (weather == current) {
                            volume = fCurrentWeatherPct;
                            otherVolume = fullVolume - volume;
                        } else {
                            otherVolume = fCurrentWeatherPct;
                            volume = fullVolume - otherVolume;
                        }

                        TESWeather* otherWeather = weather == current ? pLastWeather : current;
                        bool found = false;
                        for (SkySoundList* candidate = pSkySoundList;
                             candidate && candidate->m_item; candidate = candidate->m_pkNext) {
                            if (candidate->m_item->descriptor == sound->descriptor &&
                                candidate->m_item->weather == otherWeather) {
                                found = true;
                                break;
                            }
                        }
                        if (!found || volume >= otherVolume)
                            sound->Play(volume);
                    }
                    continue;
                }
            }

            if (sound->IsPlaying()) {
                TESWeather* otherWeather = pCurrentWeather;
                if (sound->weather == otherWeather)
                    otherWeather = pLastWeather;

                bool found = false;
                for (SkySoundList* candidate = pSkySoundList;
                     candidate && candidate->m_item; candidate = candidate->m_pkNext) {
                    if (candidate->m_item->descriptor == sound->descriptor &&
                        candidate->m_item->weather == otherWeather) {
                        found = true;
                        break;
                    }
                }
                if (!found)
                    BSSoundHandle_Stop(sound);
            }

            sound->markedForRemoval = 1;
            bCleanList = true;
        } while ((link = link->m_pkNext) != 0);
    }
}
}   // namespace ns_Sky_UpdateSound

// @f4 0x140650bf0  shared/sky/Sky.cpp:3007
namespace ns_Sky_UpdateAurora {
class NiObject : public NiRefObject {
};

class NiAVObject : public NiObject {
};

class NiNode : public NiAVObject {
public:
    virtual void GetRTTI();
    virtual void Unk_03();
    virtual void Unk_04();
    virtual void IsSwitchNode();
    virtual void IsFadeNode();
    virtual void IsMultiBoundNode();
    virtual void IsGeometry();
    virtual void IsTriStrips();
    virtual void IsTriShape();
    virtual void IsDynamicTriShape();
    virtual void IsSegmentedTriShape();
    virtual void IsSubIndexTriShape();
    virtual void IsNiGeometry();
    virtual void IsNiTriBasedGeom();
    virtual void IsNiTriShape();
    virtual void IsParticlesGeom();
    virtual void IsParticleSystem();
    virtual void IsLinesGeom();
    virtual void IsLight();
    virtual void IsBhkNiCollisionObject();
    virtual void IsBhkBlendCollisionObject();
    virtual void IsBhkRigidBody();
    virtual void IsBhkLimitedHingeConstraint();
    virtual void IsbhkNPCollisionObject();
    virtual void CreateClone();
    virtual void LoadBinary();
    virtual void LinkObject();
    virtual void RegisterStreamables();
    virtual void SaveBinary();
    virtual void IsEqual();
    virtual void ProcessClone();
    virtual void PostLinkObject();
    virtual void StreamCanSkip();
    virtual void GetStreamableRTTI();
    virtual void GetBlockAllocationSize();
    virtual void GetGroup();
    virtual void SetGroup();
    virtual void IsNiControllerManager();
    virtual void UpdateControllers();
    virtual void PerformOp();
    virtual void AttachProperty();
    virtual void SetMaterialNeedsUpdate();
    virtual void SetDefaultMaterialNeedsUpdateFlag();
    virtual void SetAppCulled();
    virtual void GetObjectByName();
    virtual void SetSelectiveUpdateFlags();
    virtual void UpdateDownwardPass();
    virtual void UpdateSelectedDownwardPass();
    virtual void UpdateRigidDownwardPass();
    virtual void UpdateWorldBound();
    virtual void UpdateWorldData();
    virtual void UpdateTransformAndBounds();
    virtual void UpdateTransforms();
    virtual void PreAttachUpdate();
    virtual void PostAttachUpdate();
    virtual void OnVisible();
    virtual void AttachChild(NiAVObject* apChild, bool abFirstAvail);   // +0x1d0
    virtual void InsertChildAt();
    virtual void Unk_3c();
    virtual void DetachChild(NiAVObject* apChild);                     // +0x1e8
};

class BSMultiBoundNode : public NiNode {
};

template <class T>
class NiPointer {
public:
    __forceinline NiPointer& operator=(T* apObject)
    {
        T* pOld = m_pObject;
        if (pOld != apObject) {
            if (apObject)
                apObject->IncRefCount();
            m_pObject = apObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

class BSShaderProperty {
public:
    enum EShaderPropertyFlag {
        kSkinned = 0x1f,
        kTempRefraction = 0x20,
        kZBufferTest = 0x2d,
        kNone = 0x40
    };
    static bool SetFlagRecurse(NiAVObject* apObject, EShaderPropertyFlag aeFlag, bool abValue, bool abRecurseChildren, EShaderPropertyFlag aeSkipFlag);
};

class BSEffectShaderProperty {
public:
    static void SetBaseColorAlphaRecurse(NiAVObject* apObject, float afAlpha);
};

class TESModel {
public:
    virtual ~TESModel();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void Unk_05();
    virtual void Unk_06();
    virtual const char* GetModel();

    const char* QModel() { return GetModel(); }

    BSFixedString cModel;
};

class TESWeather {
public:
    char pad_0000[0xa77];
    uint8_t cFlags;
    char pad_0a78[0x500];
    TESModel Aurora;
};

namespace BSModelDB {
    struct DBTraits {
        struct ArgsType {
            ArgsType() : uiLODFadeMult(0), uiLoadLevel(0), bPrepareAfterLoad(true), bFaceGenModel(false), bUseErrorMarker(true),
                         bPerformProcess(true), bCreateFadeNode(false), bLoadTextures(true) {}

            uint32_t uiLODFadeMult;
            uint32_t uiLoadLevel;
            uint8_t bPrepareAfterLoad : 1;
            uint8_t bFaceGenModel : 1;
            uint8_t bUseErrorMarker : 1;
            uint8_t bPerformProcess : 1;
            uint8_t bCreateFadeNode : 1;
            uint8_t bLoadTextures : 1;
        };
    };
}

namespace BSResource {
    enum ErrorCode {
        kNone = 0
    };

    template <class Traits>
    class EntryDB;

    template <class Traits, class DB>
    class EntryDBTraits {
    public:
        struct CArgs;
    };

    template <class T, class Args>
    class Entry {
    public:
        bool IsLoaded() const
        {
            uint32_t uiState = uiCtrl & 0x70000000;
            return uiState == 0x30000000 || uiState == 0x40000000;
        }

        char pad_00[0xc];
        volatile uint32_t uiCtrl;
        char pad_10[0x10];
        T Data;
    };

    template <class EntryT, class DB>
    class RHandleType {
    public:
        RHandleType& operator=(EntryT* apEntry);

        EntryT* pEntry;
    };
}

typedef BSResource::Entry<NiPointer<NiNode>, BSResource::EntryDBTraits<BSModelDB::DBTraits, BSResource::EntryDB<BSModelDB::DBTraits> >::CArgs> ModelEntry;
typedef BSResource::RHandleType<ModelEntry, BSResource::EntryDB<BSModelDB::DBTraits> > ModelHandle;

namespace BSModelDB {
    BSResource::ErrorCode Request(const char* apFilename, ModelHandle& arHandle, const DBTraits::ArgsType& arArgs, unsigned int auiPriority);
}

inline const char* GetModelOf(TESWeather* apWeather) { return apWeather->Aurora.GetModel(); }

class Sky {
public:
    virtual ~Sky();

    void UpdateAurora();

    NiPointer<BSMultiBoundNode> spRoot;      // 0x08
    NiPointer<NiNode> spMoonsRoot;           // 0x10
    NiPointer<NiNode> spAuroraRoot;          // 0x18
    ModelHandle hAurora3d;                   // 0x20
    char pad_028[0x20];
    TESWeather* pCurrentWeather;             // 0x48
    TESWeather* pLastWeather;                // 0x50
    char pad_058[0x300];
    float fCurrentGameHour;                  // 0x358
    float fLastWeatherUpdate;                // 0x35c
    float fCurrentWeatherPct;                // 0x360
    char pad_364[0xac];
    float fAuroraInStart;                    // 0x410
    float fAuroraIn;                         // 0x414
    float fAuroraOutStart;                   // 0x418
    float fAuroraOut;                        // 0x41c
};

inline float ClampOpacity(float afValue, float afMin, float afMax)
{
    if (afValue > afMin) {
        if (!(afValue < afMax))
            return afMax;
    } else
        afValue = afMin;
    return afValue;
}

// src: PC_PDB_2019 (Sky::UpdateAurora, Shared/Sky/Sky.cpp)
void Sky::UpdateAurora()
{
    bool bCurrentHasAurora = pCurrentWeather->Aurora.cModel.QLength() != 0;
    bool bLastHasAurora = pLastWeather && pLastWeather->Aurora.cModel.QLength() != 0;
    bool bVisible = false;
    bool bSameAurora = bCurrentHasAurora && bLastHasAurora && pCurrentWeather->Aurora.QModel() == pLastWeather->Aurora.QModel();
    if (bCurrentHasAurora || bLastHasAurora) {
        const char* pModel = (bCurrentHasAurora ? pCurrentWeather : pLastWeather)->Aurora.GetModel();
        float fBlend = 1.0f;
        if (pLastWeather) {
            if (bCurrentHasAurora) {
                if (!bSameAurora)
                    fBlend = fCurrentWeatherPct;
            } else
                fBlend = 1.0f - fCurrentWeatherPct;
        }
        float fOpacity = 1.0f;
        if (!(pCurrentWeather->cFlags & 0x10)) {
            float fHour = fCurrentGameHour;
            if (!(fHour >= fAuroraInStart) && !(fHour <= fAuroraOut))
                fOpacity = 0.0f;
            else if (!(fHour > fAuroraIn) && !(fHour < fAuroraOutStart)) {
                if (!(fHour <= fAuroraInStart) && !(fHour >= fAuroraIn))
                    fOpacity = ClampOpacity((fHour - fAuroraInStart) / (fAuroraIn - fAuroraInStart), 0.0f, 1.0f);
                else
                    fOpacity = ClampOpacity((fHour - fAuroraOut) / (fAuroraOutStart - fAuroraOut), 0.0f, 1.0f);
            }
        }
        fOpacity *= fBlend;
        if (fOpacity > 0.0f) {
            bVisible = true;
            BSEffectShaderProperty::SetBaseColorAlphaRecurse(spAuroraRoot, fOpacity);
        }
        if (!spAuroraRoot && bVisible) {
            if (!hAurora3d.pEntry) {
                BSModelDB::DBTraits::ArgsType args;
                BSModelDB::Request(pModel, hAurora3d, args, 1);
            }
            if (hAurora3d.pEntry && hAurora3d.pEntry->IsLoaded()) {
                NiNode* pAurora = hAurora3d.pEntry->Data;
                if (pAurora) {
                    pAurora->IncRefCount();
                    spAuroraRoot = pAurora;
                    spRoot->AttachChild(spAuroraRoot, true);
                    BSShaderProperty::SetFlagRecurse(pAurora, BSShaderProperty::kSkinned, true, false, BSShaderProperty::kNone);
                    BSShaderProperty::SetFlagRecurse(pAurora, BSShaderProperty::kTempRefraction, false, false, BSShaderProperty::kNone);
                    BSShaderProperty::SetFlagRecurse(pAurora, BSShaderProperty::kZBufferTest, true, false, BSShaderProperty::kNone);
                    BSEffectShaderProperty::SetBaseColorAlphaRecurse(spAuroraRoot, fOpacity);
                    hAurora3d = 0;
                    pAurora->DecRefCount();
                }
            }
        }
    }
    if (!bVisible) {
        if (spAuroraRoot)
            spRoot->DetachChild(spAuroraRoot);
        spAuroraRoot = 0;
        hAurora3d = 0;
    }
}
}   // namespace ns_Sky_UpdateAurora

// @f4 0x1406510f0  shared/sky/Sky.cpp:2169
namespace ns_Sky_SetColor {
// src: PC_PDB_2019 (NiColor: r, g, b)
class NiColor
{
public:
    NiColor(float fR = 0.0f, float fG = 0.0f, float fB = 0.0f) { r = fR; g = fG; b = fB; }
    void Clamp();

    float r;
    float g;
    float b;
};

void ColorRGBtoCIELab(const NiColor& arRGB, NiColor& arLab);
void ColorCIELabToRGB(const NiColor& arLab, NiColor& arRGB);

// src: reasoned name (a packed RGBA color: one byte per channel)
struct ColorRGBA
{
    unsigned char r;
    unsigned char g;
    unsigned char b;
    unsigned char a;
};

class TESWeather
{
public:
    unsigned char unknown000[0xa78];
    ColorRGBA kLightningColor;   // +0xa78 (reasoned name: the color the lightning flash is clamped to)
};


// src: PC_PDB_2019 (class Sky, 1152 bytes; only the members used here are named)
class Sky
{
public:
    // src: PC_PDB_2019 (Sky::COLOR_BLEND, 32 bytes)
    struct COLOR_BLEND
    {
        unsigned int uiRGBVal[4];
        float fBlend[4];
    };

    virtual ~Sky();

    void SetColor(NiColor& aColor, COLOR_BLEND* apColorBlend, float afAddFlash) const;

    unsigned char unknown008[0x40 - 0x8];
    TESClimate* pCurrentClimate;   // +0x40
    TESWeather* pCurrentWeather;   // +0x48
};

// src: reasoned name (one packed color to a 0..1 NiColor)
inline NiColor ToNiColor(const unsigned int& auiRGBVal)
{
    const unsigned char* pChannels = reinterpret_cast<const unsigned char*>(&auiRGBVal);
    const float fScale = 1.0f / 255.0f;
    return NiColor(pChannels[0] * fScale, pChannels[1] * fScale, pChannels[2] * fScale);
}

// src: PC_PDB_2019 0x1406510f0
void Sky::SetColor(NiColor& aColor, COLOR_BLEND* apColorBlend, float afAddFlash) const
{
    NiColor cie0;
    NiColor cie1;
    NiColor cie2;
    NiColor cie3;
    // Q14: the RGB inputs and the blended sum each live in their own block, so the sum reuses a dead input's stack slot
    // as in the game.
    {
        NiColor c0 = ToNiColor(apColorBlend->uiRGBVal[0]);
        NiColor c1 = ToNiColor(apColorBlend->uiRGBVal[1]);
        NiColor c2 = ToNiColor(apColorBlend->uiRGBVal[2]);
        NiColor c3 = ToNiColor(apColorBlend->uiRGBVal[3]);
        ColorRGBtoCIELab(c0, cie0);
        ColorRGBtoCIELab(c1, cie1);
        ColorRGBtoCIELab(c2, cie2);
        ColorRGBtoCIELab(c3, cie3);
    }
    {
        NiColor ciesum;
        ciesum.r = cie0.r * apColorBlend->fBlend[0] + cie1.r * apColorBlend->fBlend[1] + cie2.r * apColorBlend->fBlend[2] + cie3.r * apColorBlend->fBlend[3];
        ciesum.g = cie0.g * apColorBlend->fBlend[0] + cie1.g * apColorBlend->fBlend[1] + cie2.g * apColorBlend->fBlend[2] + cie3.g * apColorBlend->fBlend[3];
        ciesum.b = cie0.b * apColorBlend->fBlend[0] + cie1.b * apColorBlend->fBlend[1] + cie2.b * apColorBlend->fBlend[2] + cie3.b * apColorBlend->fBlend[3];
        ColorCIELabToRGB(ciesum, aColor);
    }

    if (aColor.r < 0.0f)
        aColor.r = 0.0f;
    if (aColor.g < 0.0f)
        aColor.g = 0.0f;
    if (aColor.b < 0.0f)
        aColor.b = 0.0f;
    aColor.Clamp();

    if (afAddFlash > 1.0f)
        afAddFlash = 1.0f;
    if (afAddFlash > 0.0f)
    {
        aColor.r += afAddFlash;
        aColor.g += afAddFlash;
        aColor.b += afAddFlash;
        if (pCurrentWeather)
        {
            const float fScale = 1.0f / 255.0f;
            const float fMaxR = pCurrentWeather->kLightningColor.r * fScale;
            if (aColor.r > fMaxR)
                aColor.r = fMaxR;
            else if (aColor.r < 0.0f)
                aColor.r = 0.0f;
            const float fMaxG = pCurrentWeather->kLightningColor.g * fScale;
            if (aColor.g > fMaxG)
                aColor.g = fMaxG;
            else if (aColor.g < 0.0f)
                aColor.g = 0.0f;
            const float fMaxB = pCurrentWeather->kLightningColor.b * fScale;
            if (aColor.b > fMaxB)
                aColor.b = fMaxB;
            else if (aColor.b < 0.0f)
                aColor.b = 0.0f;
            return;
        }
    }
    aColor.Clamp();
}
}   // namespace ns_Sky_SetColor

// @f4 0x1406523f0  shared/sky/Sky.cpp:3814
namespace ns_Sky_UpdateColorsFromTemplate {
// src: PC_PDB_2019 0x1406523f0

// src: PC_PDB_2019 0x1406523f0
struct NiColor {
    float r;
    float g;
    float b;

    NiColor() {}
    NiColor(float fR, float fG, float fB) : r(fR), g(fG), b(fB) {}

    NiColor operator+(const NiColor& c) const {
        NiColor result = *this;
        result.r += c.r;
        result.g += c.g;
        result.b += c.b;
        return result;
    }

    NiColor operator-(const NiColor& c) const {
        NiColor result = *this;
        result.r -= c.r;
        result.g -= c.g;
        result.b -= c.b;
        return result;
    }

    NiColor operator*(float fScalar) const {
        NiColor result = *this;
        result.r *= fScalar;
        result.g *= fScalar;
        result.b *= fScalar;
        return result;
    }
};

extern "C" {
    extern const NiColor NiColor_BLACK;
}

// src: PC_PDB_2019 0x1406523f0
class BGSLightingTemplate;

// src: PC_PDB_2019 0x1406523f0
class Sky {
public:
    uint64_t aHead[7];
    float fLightingTransition;
    float fLightingTransitionTimer;
    uint64_t aPreSkyColors[13];
    NiColor SkyColor[19];
    NiColor PrevSkyColorA[19];
    uint32_t aPostPrev[73];
    uint32_t uiFlags;

protected:
    BGSLightingTemplate* GetCurrentRoomLightingTemplate() const;
    BGSLightingTemplate* GetPreviousRoomLightingTemplate() const;

public:
    void GetLightingColors(
        BGSLightingTemplate* apTemplate,
        NiColor& arDirCol,
        NiColor& arAmbCol,
        NiColor& arFogColNear,
        NiColor& arFogColFar,
        NiColor& arFogColHighNear,
        NiColor& arFogColHighFar);

    void UpdateColorsFromTemplate();
};

// src: PC_PDB_2019 0x1406523f0
void Sky::UpdateColorsFromTemplate() {
    if (fLightingTransition > 0.0f) {
        NiColor kdircol0 = NiColor_BLACK;
        NiColor kdircol1 = NiColor_BLACK;
        NiColor kambcol0 = NiColor_BLACK;
        NiColor kambcol1 = NiColor_BLACK;
        NiColor kfogcolnear0 = NiColor_BLACK;
        NiColor kfogcolnear1 = NiColor_BLACK;
        NiColor kfogcolfar0 = NiColor_BLACK;
        NiColor kfogcolfar1 = NiColor_BLACK;
        NiColor kfogcolhighnear0 = NiColor_BLACK;
        NiColor kfogcolhighnear1 = NiColor_BLACK;
        NiColor kfogcolhighfar0 = NiColor_BLACK;
        NiColor kfogcolhighfar1 = NiColor_BLACK;

        GetLightingColors(
            GetCurrentRoomLightingTemplate(),
            kdircol1,
            kambcol1,
            kfogcolnear1,
            kfogcolfar1,
            kfogcolhighnear1,
            kfogcolhighfar1);

        bool bUsePrev = (uiFlags & 0x800000) != 0;
        if (bUsePrev) {
            kdircol0 = PrevSkyColorA[4];
            kambcol0 = PrevSkyColorA[3];
            kfogcolnear0 = PrevSkyColorA[1];
            kfogcolfar0 = PrevSkyColorA[12];
            kfogcolhighnear0 = PrevSkyColorA[17];
            kfogcolhighfar0 = PrevSkyColorA[18];
        } else {
            GetLightingColors(
                GetPreviousRoomLightingTemplate(),
                kdircol0,
                kambcol0,
                kfogcolnear0,
                kfogcolfar0,
                kfogcolhighnear0,
                kfogcolhighfar0);
        }

        SkyColor[4] = kdircol0 + (kdircol1 - kdircol0) * fLightingTransition;
        SkyColor[3] = kambcol0 + (kambcol1 - kambcol0) * fLightingTransition;
        SkyColor[1] = kfogcolnear0 + (kfogcolnear1 - kfogcolnear0) * fLightingTransition;
        SkyColor[12] = kfogcolfar0 + (kfogcolfar1 - kfogcolfar0) * fLightingTransition;
        SkyColor[17] = kfogcolhighnear0 + (kfogcolhighnear1 - kfogcolhighnear0) * fLightingTransition;
        SkyColor[18] = kfogcolhighfar0 + (kfogcolhighfar1 - kfogcolhighfar0) * fLightingTransition;
    } else {
        GetLightingColors(
            GetCurrentRoomLightingTemplate(),
            SkyColor[4],
            SkyColor[3],
            SkyColor[1],
            SkyColor[12],
            SkyColor[17],
            SkyColor[18]);
    }
    SkyColor[9] = SkyColor[4];
}
}   // namespace ns_Sky_UpdateColorsFromTemplate

// @f4 0x140655280  shared/sky/Sky.cpp:3986
namespace ns_Sky_UpdateEffects {
struct MagicItem;
struct TESWeather {
  char weatherState[0xa7b];
  unsigned char fadeIn, fadeOut;
  char visualSettings[0xdb8 - 0xa7d];
  MagicItem *spell;
};
struct SkyEffectController;
struct ReferenceEffect;
struct EffectMethods {
  void (*destroy)(ReferenceEffect *);
  void (*deleteThis)(ReferenceEffect *);
  void *entries[42];
  ReferenceEffect *(*asModel)(ReferenceEffect *);
  void (*setActive)(ReferenceEffect *, bool);
};
struct ReferenceEffect {
  EffectMethods *methods;
  long m_uiRefCount;
  char state[0x24];
  SkyEffectController *pController;
  void release() {
    const unsigned newCount = _InterlockedDecrement(&m_uiRefCount);
    if (newCount == 0)
      methods->deleteThis(this);
  }
};
struct EffectPtr {
  ReferenceEffect *p;
  void clear() {
    if (p) {
      ReferenceEffect *old = p;
      p = 0;
      old->release();
    }
  }
  void set(const EffectPtr &rhs) {
    ReferenceEffect *old = p;
    ReferenceEffect *value = rhs.p;
    if (old != value) {
      if (value)
        _InterlockedIncrement(&value->m_uiRefCount);
      p = value;
      if (old)
        old->release();
    }
  }
};
struct SkyEffectController {
  struct Methods {
    void *entries[12];
    void *(*getEffect)(SkyEffectController *);
  } *methods;
};
class Player {
public:
  char reference[0x110];
  char magicTarget;
};
extern Player *pPlayer_2;
extern unsigned BSUntypedPointerHandle_21_5_hNull;
extern bool Sky_EffectsEnabled;
extern bool MagicTarget_IsSpellTarget(void *, MagicItem *);
extern void TESObjectREFR_QuickRelease_MagicItem(Player *, MagicItem *, Player *, void *);
struct ActorHandle {
  unsigned value;
  ActorHandle(unsigned n) : value(n) {}
  ActorHandle(const ActorHandle &h) : value(h.value) {}
};
extern bool MagicTarget_Dispel_BSPointerHandle(void *, const MagicItem *, ActorHandle, void *);
extern void ReferenceEffect_InstantiateHitEffects(SkyEffectController &, BSSimpleList<ReferenceEffect *> *);
extern void *NiPointer_ReferenceEffect_operator_assign_Sky_2(EffectPtr *, ReferenceEffect *);
extern void BSSimpleList_ReferenceEffect_dtor(BSSimpleList<ReferenceEffect *> *);
struct Sky {
  char skyState[0x48];
  TESWeather *pCurrentWeather, *pLastWeather;
  char skyColors[0x360 - 0x58];
  float fCurrentWeatherPct;
  char timing[8];
  unsigned eMode;
  char modeState[0x394 - 0x370];
  unsigned uiFlags;
  char extraState[0x420 - 0x398];
  EffectPtr spCurrentReferenceEffect, spLastReferenceEffect;
  SkyEffectController EffectController;
  void UpdateEffects();
};
// src: PC_PDB_2019 0x140655280
void Sky::UpdateEffects() {
  if (eMode != 3)
    return;
  if ((uiFlags & 3) > 0) {
    if (spLastReferenceEffect.p) {
      spLastReferenceEffect.p->pController = 0;
      spLastReferenceEffect.clear();
    }
    spLastReferenceEffect.set(spCurrentReferenceEffect);
    spCurrentReferenceEffect.clear();
    if (pCurrentWeather) {
      MagicItem *spell = pCurrentWeather->spell;
      if (spell && !MagicTarget_IsSpellTarget(&pPlayer_2->magicTarget, spell))
        TESObjectREFR_QuickRelease_MagicItem(pPlayer_2, spell, pPlayer_2, 0);
    }
    if (pLastWeather) {
      MagicItem *spell = pLastWeather->spell;
      if (spell && MagicTarget_IsSpellTarget(&pPlayer_2->magicTarget, spell))
        MagicTarget_Dispel_BSPointerHandle(&pPlayer_2->magicTarget, spell,
                      ActorHandle(BSUntypedPointerHandle_21_5_hNull), 0);
    }
  }
  if (!spCurrentReferenceEffect.p && pCurrentWeather &&
      EffectController.methods->getEffect(&EffectController) &&
      pCurrentWeather->fadeIn * (1.f / 255.f) <= fCurrentWeatherPct) {
    BSSimpleList<ReferenceEffect *> TmpList;
    TmpList.m_item = 0;
    TmpList.m_pkNext = 0;
    ReferenceEffect_InstantiateHitEffects(EffectController, &TmpList);
    NiPointer_ReferenceEffect_operator_assign_Sky_2(&spCurrentReferenceEffect, TmpList.m_item);
    BSSimpleList_ReferenceEffect_dtor(&TmpList);
  }
  if (spLastReferenceEffect.p &&
      (pLastWeather ? pLastWeather->fadeOut * (1.f / 255.f) : -1.f) <=
          fCurrentWeatherPct) {
    spLastReferenceEffect.p->pController = 0;
    spLastReferenceEffect.clear();
  }
  if (spCurrentReferenceEffect.p) {
    ReferenceEffect *model = spCurrentReferenceEffect.p->methods->asModel(
        spCurrentReferenceEffect.p);
    if (model)
      model->methods->setActive(model, !Sky_EffectsEnabled);
  }
  if (spLastReferenceEffect.p) {
    ReferenceEffect *model =
        spLastReferenceEffect.p->methods->asModel(spLastReferenceEffect.p);
    if (model)
      model->methods->setActive(model, !Sky_EffectsEnabled);
  }
}
}   // namespace ns_Sky_UpdateEffects

// @f4 0x140655f60  shared/sky/Sky.cpp:4220
namespace ns_Sky_UpdateSkyStaticReference {
class NiAVObject {
public:
    virtual void VirtualFunction000();
    virtual void VirtualFunction001();
    virtual void VirtualFunction002();
    virtual void VirtualFunction003();
    virtual void VirtualFunction004();
    virtual void VirtualFunction005();
    virtual void VirtualFunction006();
    virtual void VirtualFunction007();
    virtual void VirtualFunction008();
    virtual void VirtualFunction009();
    virtual void VirtualFunction010();
    virtual void VirtualFunction011();
    virtual void VirtualFunction012();
    virtual void VirtualFunction013();
    virtual void VirtualFunction014();
    virtual void VirtualFunction015();
    virtual void VirtualFunction016();
    virtual void VirtualFunction017();
    virtual void VirtualFunction018();
    virtual void VirtualFunction019();
    virtual void VirtualFunction020();
    virtual void VirtualFunction021();
    virtual void VirtualFunction022();
    virtual void VirtualFunction023();
    virtual void VirtualFunction024();
    virtual void VirtualFunction025();
    virtual void VirtualFunction026();
    virtual void VirtualFunction027();
    virtual void VirtualFunction028();
    virtual void VirtualFunction029();
    virtual void VirtualFunction030();
    virtual void VirtualFunction031();
    virtual void VirtualFunction032();
    virtual void VirtualFunction033();
    virtual void VirtualFunction034();
    virtual void VirtualFunction035();
    virtual void VirtualFunction036();
    virtual void VirtualFunction037();
    virtual void VirtualFunction038();
    virtual void VirtualFunction039();
    virtual void VirtualFunction040();
    virtual void VirtualFunction041();
    virtual void VirtualFunction042();
    virtual void VirtualFunction043();
    virtual void VirtualFunction044();
    virtual void SetAppCulled(bool culled);
};

class __declspec(align(16)) NiPoint3A : public NiPoint3 {
};

class TESBoundObject;
class TESObjectSTAT;

namespace BSContainer {
enum ForEachResult {
    FER_STOP = 0,
    FER_CONTINUE = 1
};
}

class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    long m_uiRefCount;
};


template <class T>
class NiPointer {
public:
    NiPointer() : m_pObject(0) {}
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

class TESForm {
public:
    virtual void VirtualFunction000();

    char pad08[0x0c];
    uint32_t formID;
    char pad18[0x08];
};

struct OBJ_REFR {
    NiPoint3A angle;
    NiPoint3A location;
    TESBoundObject* objectReference;
};

class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
    virtual void VirtualFunction001();
    virtual void VirtualFunction002();
    virtual void VirtualFunction003();
    virtual void VirtualFunction004();
    virtual void VirtualFunction005();
    virtual void VirtualFunction006();
    virtual void VirtualFunction007();
    virtual void VirtualFunction008();
    virtual void VirtualFunction009();
    virtual void VirtualFunction010();
    virtual void VirtualFunction011();
    virtual void VirtualFunction012();
    virtual void VirtualFunction013();
    virtual void VirtualFunction014();
    virtual void VirtualFunction015();
    virtual void VirtualFunction016();
    virtual void VirtualFunction017();
    virtual void VirtualFunction018();
    virtual void VirtualFunction019();
    virtual void VirtualFunction020();
    virtual void VirtualFunction021();
    virtual void VirtualFunction022();
    virtual void VirtualFunction023();
    virtual void VirtualFunction024();
    virtual void VirtualFunction025();
    virtual void VirtualFunction026();
    virtual void VirtualFunction027();
    virtual void VirtualFunction028();
    virtual void VirtualFunction029();
    virtual void VirtualFunction030();
    virtual void VirtualFunction031();
    virtual void VirtualFunction032();
    virtual void VirtualFunction033();
    virtual void VirtualFunction034();
    virtual void VirtualFunction035();
    virtual void VirtualFunction036();
    virtual void VirtualFunction037();
    virtual void VirtualFunction038();
    virtual void VirtualFunction039();
    virtual void VirtualFunction040();
    virtual void VirtualFunction041();
    virtual void VirtualFunction042();
    virtual void VirtualFunction043();
    virtual void VirtualFunction044();
    virtual void VirtualFunction045();
    virtual void VirtualFunction046();
    virtual void VirtualFunction047();
    virtual void VirtualFunction048();
    virtual void VirtualFunction049();
    virtual void VirtualFunction050();
    virtual void VirtualFunction051();
    virtual void VirtualFunction052();
    virtual void VirtualFunction053();
    virtual void VirtualFunction054();
    virtual void VirtualFunction055();
    virtual void VirtualFunction056();
    virtual void VirtualFunction057();
    virtual void VirtualFunction058();
    virtual void VirtualFunction059();
    virtual void VirtualFunction060();
    virtual void VirtualFunction061();
    virtual void VirtualFunction062();
    virtual void VirtualFunction063();
    virtual void VirtualFunction064();
    virtual void VirtualFunction065();
    virtual void VirtualFunction066();
    virtual void VirtualFunction067();
    virtual void VirtualFunction068();
    virtual void VirtualFunction069();
    virtual void VirtualFunction070();
    virtual void VirtualFunction071();
    virtual void VirtualFunction072();
    virtual void VirtualFunction073();
    virtual void VirtualFunction074();
    virtual void VirtualFunction075();
    virtual void VirtualFunction076();
    virtual void VirtualFunction077();
    virtual void VirtualFunction078();
    virtual void VirtualFunction079();
    virtual void VirtualFunction080();
    virtual void VirtualFunction081();
    virtual void VirtualFunction082();
    virtual void VirtualFunction083();
    virtual void VirtualFunction084();
    virtual void VirtualFunction085();
    virtual void VirtualFunction086();
    virtual void VirtualFunction087();
    virtual void VirtualFunction088();
    virtual void VirtualFunction089();
    virtual void VirtualFunction090();
    virtual void VirtualFunction091();
    virtual void VirtualFunction092();
    virtual void VirtualFunction093();
    virtual void VirtualFunction094();
    virtual void VirtualFunction095();
    virtual void VirtualFunction096();
    virtual void VirtualFunction097();
    virtual void VirtualFunction098();
    virtual void VirtualFunction099();
    virtual void VirtualFunction100();
    virtual void VirtualFunction101();
    virtual void VirtualFunction102();
    virtual void VirtualFunction103();
    virtual void VirtualFunction104();
    virtual void VirtualFunction105();
    virtual void VirtualFunction106();
    virtual void VirtualFunction107();
    virtual void VirtualFunction108();
    virtual void VirtualFunction109();
    virtual void VirtualFunction110();
    virtual void VirtualFunction111();
    virtual void VirtualFunction112();
    virtual void VirtualFunction113();
    virtual void VirtualFunction114();
    virtual void VirtualFunction115();
    virtual void VirtualFunction116();
    virtual void VirtualFunction117();
    virtual void VirtualFunction118();
    virtual void VirtualFunction119();
    virtual void VirtualFunction120();
    virtual void VirtualFunction121();
    virtual void VirtualFunction122();
    virtual void VirtualFunction123();
    virtual void VirtualFunction124();
    virtual void VirtualFunction125();
    virtual void VirtualFunction126();
    virtual void VirtualFunction127();
    virtual void VirtualFunction128();
    virtual void VirtualFunction129();
    virtual void VirtualFunction130();
    virtual void VirtualFunction131();
    virtual void VirtualFunction132();
    virtual void VirtualFunction133();
    virtual void VirtualFunction134();
    virtual void VirtualFunction135();
    virtual void VirtualFunction136();
    virtual void VirtualFunction137();
    virtual void VirtualFunction138();
    virtual void VirtualFunction139();
    virtual NiAVObject* Get3D() const;

    char pad30[0x90];
    OBJ_REFR data;
};

class Actor : public TESObjectREFR {
};

class PlayerCharacter : public Actor {
};

extern PlayerCharacter* pPlayer_2;

template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle {
public:
    uint32_t iBits;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {
public:
};

template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    __declspec(noalias) static bool GetSmartPointer(const BSPointerHandle<T>& handle, NiPointer<T>& pointer);
};

template <class T>
class BSTArrayIterator {
public:
    BSTArrayIterator(T* item) : pItem(item) {}
    T& operator*() const { return *pItem; }
    BSTArrayIterator& operator++()
    {
        ++pItem;
        return *this;
    }
    bool operator!=(const BSTArrayIterator& other) const { return pItem != other.pItem; }

    T* pItem;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    typedef BSTArrayIterator<T> iterator;

    iterator begin()
    {
        T* first = nullptr;
        if (size) {
            first = static_cast<T*>(this->data);
        }
        return iterator(first);
    }

    iterator end() { return iterator(!size ? nullptr : static_cast<T*>(this->data) + size); }

    template <class F>
    BSContainer::ForEachResult ForEach(F& functor)
    {
        for (T& item : *this) {
            if (functor(item) != BSContainer::FER_CONTINUE) {
                return BSContainer::FER_STOP;
            }
        }
        return BSContainer::FER_CONTINUE;
    }
};

class TESWeather {
public:
    struct SkyStaticFunctor {
        virtual BSContainer::ForEachResult operator()(TESObjectSTAT* stat) = 0;
    };

    void ForEachSkyStatic(SkyStaticFunctor& functor) { skyStatics.ForEach(functor); }

    char pad000[0xdd8];
    BSTArray<TESObjectSTAT*, BSTArrayHeapAllocator> skyStatics;
};

class SkyStaticFindFunctor : public TESWeather::SkyStaticFunctor {
public:
    SkyStaticFindFunctor(TESBoundObject* object) : pObject(object), bFound(false) {}
    virtual BSContainer::ForEachResult operator()(TESObjectSTAT* stat);

    TESBoundObject* pObject;
    bool bFound;
};

class BSShaderUtil {
public:
    static void SetMaterialAlpha(NiAVObject* object, float alpha, bool recurse);
};

extern SettingT<INISettingCollection> fSkyStaticFadeStart;
extern SettingT<INISettingCollection> fSkyStaticFadeLength;

class Sky {
public:
    class SkyStaticRefData {
    public:
        BSPointerHandle<TESObjectREFR> hRef;
        bool bInCurrentWeather : 1;
        bool bInLastWeather : 1;
    };

    bool GetFlag(uint32_t bit) const { return ((uiFlags >> bit) & 1) != 0; }
    bool UpdateSkyStaticReference(SkyStaticRefData& data);

    char pad000[0x48];
    TESWeather* pCurrentWeather;
    TESWeather* pLastWeather;
    char pad058[0x360 - 0x58];
    float fCurrentWeatherPct;
    char pad364[0x394 - 0x364];
    uint32_t uiFlags;
};

// src: PC_PDB_2019 0x140655f60
bool Sky::UpdateSkyStaticReference(SkyStaticRefData& data)
{
    bool bResult = false;
    BSPointerHandle<TESObjectREFR> hRef = data.hRef;
    NiPointer<TESObjectREFR> spskyStaticRef;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(hRef, spskyStaticRef);
    if (spskyStaticRef && spskyStaticRef->Get3D()) {
        SkyStaticFindFunctor findMe(spskyStaticRef->data.objectReference);
        float fCurrentAlpha = 0.0f;
        float fLastAlpha = 0.0f;
        if (pCurrentWeather) {
            if (GetFlag(22)) {
                findMe.bFound = data.bInCurrentWeather;
            } else {
                pCurrentWeather->ForEachSkyStatic(findMe);
                if (findMe.bFound) {
                    data.bInCurrentWeather = true;
                } else {
                    data.bInCurrentWeather = false;
                }
            }
            if (findMe.bFound) {
                fCurrentAlpha = 1.0f;
                findMe.bFound = false;
            }
        } else {
            data.bInCurrentWeather = false;
        }
        if (pLastWeather) {
            if (GetFlag(22)) {
                findMe.bFound = data.bInLastWeather;
            } else {
                pLastWeather->ForEachSkyStatic(findMe);
                if (findMe.bFound) {
                    data.bInLastWeather = true;
                } else {
                    data.bInLastWeather = false;
                }
            }
            if (findMe.bFound) {
                fLastAlpha = 1.0f;
            }
        } else {
            data.bInLastWeather = false;
        }
        float fAlpha = (1.0f - fCurrentWeatherPct) * fLastAlpha + fCurrentWeatherPct * fCurrentAlpha;
        float fDeltaY = spskyStaticRef->data.location.y - pPlayer_2->data.location.y;
        float fDeltaX = spskyStaticRef->data.location.x - pPlayer_2->data.location.x;
        float fDistanceSquared = fDeltaY * fDeltaY;
        fDistanceSquared += fDeltaX * fDeltaX;
        float fDistance = sqrtf(fDistanceSquared);
        float fFadeStart = fSkyStaticFadeStart.uValue.f;
        if (fDistance < fFadeStart) {
            float fFadeLength = fSkyStaticFadeLength.uValue.f;
            float fFade = fDistance - (fFadeStart - fFadeLength);
            fFade = fFade > 0.0f ? fFade : 0.0f;
            fAlpha *= fFade / fFadeLength;
        }
        if (!GetFlag(22) || (fAlpha > 0.0f && fAlpha < 1.0f)) {
            BSShaderUtil::SetMaterialAlpha(spskyStaticRef->Get3D(), fAlpha, false);
        }
        spskyStaticRef->Get3D()->SetAppCulled(fAlpha < 0.01f);
        bResult = true;
    }
    if (spskyStaticRef.m_pObject) {
        spskyStaticRef.m_pObject->DecRefCount();
    }
    return bResult;
}
}   // namespace ns_Sky_UpdateSkyStaticReference

// @f4 0x140656270  shared/sky/Sky.cpp:2532
namespace ns_Sky_GetCurrentWeatherDuration {
// src: PC_PDB_2019 0x140656270
// Shared/Sky/Sky.cpp

class TESClimate;
class TESWeather;

class Sky
{
public:
    float GetCurrentWeatherDuration() const;

    uint8_t unk00[0x40];          // 0x00
    TESClimate* pCurrentClimate;  // 0x40
    TESWeather* pCurrentWeather;  // 0x48
};

class TESClimate
{
public:
    uint8_t unk00[0x84];  // 0x00
    uint8_t unk84;        // 0x84
};

class TESWeather
{
public:
    uint8_t unk00[0xFB0];  // 0x00
    float fVolatilityMult;          // 0xFB0
};

extern const float fWeatherDurationMax_uValue_str;  // 23.0f
extern const float fWeatherDurationMin_uValue_str;  // 1.0f
extern const float real_3b808081;  // 1/255

float Sky::GetCurrentWeatherDuration() const
{
    float fResult = 0.1f;
    if (pCurrentClimate && pCurrentWeather)
    {
        float fWeatherPct = (float)pCurrentClimate->unk84 * pCurrentWeather->fVolatilityMult;
        if (fWeatherPct > 255.0f)
            fWeatherPct = 255.0f;
        else if (fWeatherPct < 0.0f)
            fWeatherPct = 0.0f;

        fResult = (fWeatherDurationMax_uValue_str - fWeatherDurationMin_uValue_str) * (255.0f - fWeatherPct) * real_3b808081 + fWeatherDurationMin_uValue_str;
    }

    if (fResult < 0.1f)
        return 0.1f;
    return fResult;
}
}   // namespace ns_Sky_GetCurrentWeatherDuration

// @f4 0x140656300  shared/sky/Sky.cpp:2551
namespace ns_Sky_GetCurrentWeatherTimeElapsed {
// Hours in a day.
extern const float real_41c00000;

// Start and end hour of a daily window.
struct HourWindow {
    float startHour;   // 0x00
    float endHour;     // 0x04
};

struct Sky {
    const HourWindow& GetWindow() const { return *reinterpret_cast<const HourWindow*>(reinterpret_cast<const uint8_t*>(this) + 0x358); }

    float Sky_GetCurrentWeatherTimeElapsed() const;
};

// Hours from the end hour to the start hour, wrapping past midnight.
float Sky::Sky_GetCurrentWeatherTimeElapsed() const
{
    const HourWindow& window = GetWindow();
    float wrap = window.startHour < window.endHour ? real_41c00000 : 0.0f;
    return window.startHour + wrap - window.endHour;
}
}   // namespace ns_Sky_GetCurrentWeatherTimeElapsed

// @f4 0x140656340  shared/sky/Sky.cpp:1384
namespace ns_GetTimes {
// src: PC_PDB_2019 0x140656340
class TESWeather {
public:
	enum ColorTime {
		kTime0 = 0,
		kTime1 = 1,
		kTime2 = 2,
		kTime3 = 3,
		kTime4 = 4,
		kTime5 = 5,
		kTime6 = 6,
		kTime7 = 7
	};
};

void GetTimes(float afGameHour, TESWeather::ColorTime& aeTime1, TESWeather::ColorTime& aeTime2, float& afWeight1, float& afWeight2, float afSunriseBegin, float afSunriseEnd, float afSunsetBegin, float afSunsetEnd)
{
	if (!(afSunriseBegin >= afGameHour) && !(afGameHour >= afSunriseEnd)) {
		float half = (afSunriseEnd - afSunriseBegin) * 0.5f;
		float quarter = half * 0.5f;
		float mid = half + afSunriseBegin;
		float third = mid + quarter;
		float first = quarter + afSunriseBegin;
		if (afGameHour < first) {
			aeTime1 = TESWeather::kTime3;
			aeTime2 = TESWeather::kTime4;
			afWeight1 = (first - afGameHour) / quarter;
		} else if (afGameHour < mid) {
			aeTime1 = TESWeather::kTime4;
			aeTime2 = TESWeather::kTime0;
			afWeight1 = (mid - afGameHour) / quarter;
		} else if (afGameHour < third) {
			aeTime1 = TESWeather::kTime0;
			aeTime2 = TESWeather::kTime5;
			afWeight1 = (third - afGameHour) / quarter;
		} else {
			aeTime1 = TESWeather::kTime5;
			aeTime2 = TESWeather::kTime1;
			afWeight1 = (afSunriseEnd - afGameHour) / quarter;
		}
	} else if (!(afSunriseEnd > afGameHour) && !(afGameHour > afSunsetBegin)) {
		aeTime1 = TESWeather::kTime1;
		aeTime2 = TESWeather::kTime1;
		afWeight1 = 1.0f;
	} else if (!(afSunsetBegin >= afGameHour) && !(afGameHour >= afSunsetEnd)) {
		float half = (afSunsetEnd - afSunsetBegin) * 0.5f;
		float quarter = half * 0.5f;
		float mid = half + afSunsetBegin;
		float third = mid + quarter;
		float first = quarter + afSunsetBegin;
		if (afGameHour < first) {
			aeTime1 = TESWeather::kTime1;
			aeTime2 = TESWeather::kTime6;
			afWeight1 = (first - afGameHour) / quarter;
		} else if (afGameHour < mid) {
			aeTime1 = TESWeather::kTime6;
			aeTime2 = TESWeather::kTime2;
			afWeight1 = (mid - afGameHour) / quarter;
		} else if (afGameHour < third) {
			aeTime1 = TESWeather::kTime2;
			aeTime2 = TESWeather::kTime7;
			afWeight1 = (third - afGameHour) / quarter;
		} else {
			aeTime1 = TESWeather::kTime7;
			aeTime2 = TESWeather::kTime3;
			afWeight1 = (afSunsetEnd - afGameHour) / quarter;
		}
	} else {
		aeTime1 = TESWeather::kTime3;
		aeTime2 = TESWeather::kTime3;
		afWeight1 = 1.0f;
	}
	afWeight2 = 1.0f - afWeight1;
}
}   // namespace ns_GetTimes

// @f4 0x140657890  shared/sky/Sky.cpp:2105
namespace ns_ColorCIELabToRGB {
extern "C" float powf(float, float);

struct LabColor {
    float lightness, a, b;
};

struct RGBColor {
    float red, green, blue;
};

// src: REASONED from the CIELAB inverse transfer, D65 white point and sRGB transfer
void ConvertLabToRGB(const LabColor& cielch, RGBColor& aOut) {
    float y = (cielch.lightness + 16.0f) / 116.0f;
    float x = cielch.a / 500.0f + y;
    float z = y - cielch.b / 200.0f;

    y = y * y * y > 0.008856f ? y * y * y : (y - 16.0f / 116.0f) / 7.787f;
    x = x * x * x > 0.008856 ? x * x * x : (x - 16.0f / 116.0f) / 7.787f;
    z = z * z * z > 0.008856 ? z * z * z : (z - 16.0f / 116.0f) / 7.787f;
    x = 95.047f * x / 100.0f;
    y = 100.0f * y / 100.0f;
    z = 108.883f * z / 100.0f;

    float r = x * 3.2406f - y * 1.5372f - z * 0.4986f;
    float g = y * 1.8758f - x * 0.9689f + z * 0.0415f;
    float b = x * 0.0557f - y * 0.2040f + z * 1.0570f;

    r = r > 0.0031308f ? 1.055f * powf(r, 1.0f / 2.4f) - 0.055f : 12.92f * r;
    g = g > 0.0031308f ? 1.055f * powf(g, 1.0f / 2.4f) - 0.055f : 12.92f * g;
    b = b > 0.0031308f ? 1.055f * powf(b, 1.0f / 2.4f) - 0.055f : 12.92f * b;
    aOut.red = r;
    aOut.green = g;
    aOut.blue = b;
}
}   // namespace ns_ColorCIELabToRGB

// @f4 0x140657ad0  shared/sky/Sky.cpp:2034
namespace ns_ColorRGBtoCIELab {
extern "C" float powf(float, float);

struct ColorRGB {
    float red, green, blue;
};

struct NiColor {
    float lightness, a, b;
};

void ColorRGBtoCIELab(const ColorRGB& rgb, NiColor& aOut) {
    float r = rgb.red;
    float g = rgb.green;
    float b = rgb.blue;
    r = r > 0.04045f ? powf((r + 0.055f) / 1.055f, 2.4f) : r / 12.92f;
    g = g > 0.04045f ? powf((g + 0.055f) / 1.055f, 2.4f) : g / 12.92f;
    b = b > 0.04045f ? powf((b + 0.055f) / 1.055f, 2.4f) : b / 12.92f;
    r *= 100.0f;
    g *= 100.0f;
    b *= 100.0f;

    float x = (r * 0.4124f + g * 0.3576f + b * 0.1805f) / 95.047f;
    float y = (r * 0.2126f + g * 0.7152f + b * 0.0722f) / 100.0f;
    float z = (r * 0.0193f + g * 0.1192f + b * 0.9505f) / 108.883f;
    x = x > 0.008856f ? powf(x, 1.0f / 3.0f) : 7.787f * x + 16.0f / 116.0f;
    y = y > 0.008856f ? powf(y, 1.0f / 3.0f) : 7.787f * y + 16.0f / 116.0f;
    z = z > 0.008856f ? powf(z, 1.0f / 3.0f) : 7.787f * z + 16.0f / 116.0f;
    aOut.lightness = 116.0f * y - 16.0f;
    aOut.a = 500.0f * (x - y);
    aOut.b = 200.0f * (y - z);
}
}   // namespace ns_ColorRGBtoCIELab

// @f4 0x140658090  shared/sky/Sky.h:762
namespace ns_Sky_GetBeginSunriseColors {
extern float real_3e2aaaab;
extern float Sky_fDaytimeColorExtension_uValue_str;
extern float Sky_GetSunriseBegin_fcache;
extern float Sky_GetBeginSunriseColors_fcache;

struct TESClimate
{
    char pad[0x80];
    uint8_t value;   // 0x80
};

struct Sky
{
    char pad0[0x40];
    TESClimate* source;   // 0x40
    char pad1[0x394 - 0x48];
    uint32_t flags;             // 0x394

    float Sky_GetBeginSunriseColors();
};

float Sky::Sky_GetBeginSunriseColors()
{
    if (flags & 0x2000)
    {
        if ((flags & 0x200) && source)
        {
            Sky_GetSunriseBegin_fcache = (float)source->value * real_3e2aaaab;
            flags &= ~0x200;
        }
        float t = Sky_GetSunriseBegin_fcache - Sky_fDaytimeColorExtension_uValue_str;
        if (t < 0.0f)
        {
            Sky_GetBeginSunriseColors_fcache = 0.0f;
            flags &= ~0x2000;
            return Sky_GetBeginSunriseColors_fcache;
        }
        Sky_GetBeginSunriseColors_fcache = t;
        flags &= ~0x2000;
    }
    return Sky_GetBeginSunriseColors_fcache;
}
}   // namespace ns_Sky_GetBeginSunriseColors
