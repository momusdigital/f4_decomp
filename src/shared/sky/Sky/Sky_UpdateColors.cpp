#include "NiPointer.h"
#include "f4_common.h"
#include "BSPointerHandle.h"
#include "TESObjectREFR.h"
#include "types/BGSLightingTemplate.h"
#include "types/ExtraDataList.h"
#include "types/TESObjectCELL.h"


class NiColor {
  public:
    NiColor(float fR = 0.0f, float fG = 0.0f, float fB = 0.0f) : r(fR), g(fG), b(fB) {}
    NiColor &operator*=(float fScalar) {
        r *= fScalar;
        g *= fScalar;
        b *= fScalar;
        return *this;
    }
    float r, g, b;
};

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> ObjectRefHandle;


struct HandleEntry {
    uint32_t iHandleEntryBits;
    NiPointer<BSHandleRefObject> spPointer;
};
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

// @f4-second-body 0x14000ac90
bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(const ObjectRefHandle &aHandle, NiPointer<TESObjectREFR> &spSmartPointerOut) {
    const unsigned int iBits = aHandle.iBits;
    if (iBits) {
        const unsigned int iIndex = iBits & 0x1fffff;
        const unsigned int iAge = iBits & 0x3e00000;
        HandleEntry &rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
        BSHandleRefObject *entryObject = rEntry.spPointer;
        spSmartPointerOut = static_cast<TESObjectREFR *>(entryObject);
        if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
            (spSmartPointerOut->m_uiRefCount >> 11) != iIndex) {
            spSmartPointerOut = 0;
        }
    } else {
        spSmartPointerOut = 0;
    }
    return spSmartPointerOut != 0;
}

class TESWeather {
  public:
    enum ColorTime {};
    // Fog has four scale curves. Other sky colors keep their original intensity.
    float GetFogColorScale(int aeColorType, ColorTime aeTime) const {
        unsigned int uiScale = 0;
        switch (aeColorType) {
        case 1:
            break;
        case 12:
            uiScale = 1;
            break;
        case 17:
            uiScale = 2;
            break;
        case 18:
            uiScale = 3;
            break;
        default:
            uiScale = 4;
            break;
        }
        if (uiScale >= 4)
            return 1.0f;
        return FogColorScales[uiScale][aeTime];
    }
    char weatherAndCloudData[0xac8];
    unsigned int uiColorData[19][8];
    float FogColorScales[4][8];
};

class Clouds {
  public:
    char layerGeometry[0x310];
    NiColor pColors[32];
    float fAlpha[32];
    unsigned short usNumLayers;
};

class TES;
extern TES *tes_2;
class TES {
  public:
    char worldState[0x58];
    TESObjectCELL *pInteriorCell;
    static TES *GetSingleton() { return tes_2; }
    TESObjectCELL *GetInteriorCell() const { return pInteriorCell; }
};

extern NiColor NiColor_BLACK; // NiColor::BLACK
extern NiColor BSImagespaceShaderLensFlare_WeatherColor; // the shader manager's color, copied from SkyColor[15]
extern float fWeatherFlashDirectional_uValue_str;   // setting: flash multiplier for the directional color
extern float fWeatherFlashAmbient_uValue_str;   // setting: flash multiplier for the ambient color

class Sky {
  public:
    struct COLOR_BLEND {
        unsigned int uiRGBVal[4];
        float fBlend[4];
    };
    enum SKY_MODE {};

    char sceneRoots[0x28];
    BGSLightingTemplate *pExtLightingOverride;
    ObjectRefHandle hCurrentRoom;
    ObjectRefHandle hPreviousRoom;
    float fLightingTransition;
    char transitionAndClimate[0x48 - 0x3c];
    TESWeather *pCurrentWeather;
    TESWeather *pLastWeather;
    char weatherAndSkyObjects[0x88 - 0x58];
    Clouds *pClouds;
    char moonsAndPrecipitation[0xa8 - 0x90];
    NiColor SkyColor[19];
    char previousLightingAndFog[0x310 - 0x18c];
    NiColor SunSpecularColor;
    char windFogAndTime[0x36c - 0x31c];
    SKY_MODE eMode;
    char skySounds[0x378 - 0x370];
    float fFlash;
    char flashAndMoonTimers[0x394 - 0x37c];
    unsigned int uiFlags;

    bool TestFlag(unsigned int uiBit) const { return (uiFlags >> uiBit) & 1; }
    void UpdateColors();
};

extern BGSLightingTemplate *Sky_GetCurrentRoomLightingTemplate(const Sky *self); // Sky::GetCurrentRoomLightingTemplate
extern BGSLightingTemplate *Sky_GetPreviousRoomLightingTemplate(const Sky *self); // Sky::GetPreviousRoomLightingTemplate
extern void TESObjectCELL_GetDataDirectionalColor(TESObjectCELL *self, NiColor &acolColor);
extern void TESObjectCELL_GetDataAmbientColor(TESObjectCELL *self, NiColor &acolColor);
extern void TESObjectCELL_GetDataFogNearColor(TESObjectCELL *self, NiColor &acolColor);
extern void TESObjectCELL_GetDataFogFarColor(TESObjectCELL *self, NiColor &acolColor);
extern void TESObjectCELL_GetDataFogHighNearColor(TESObjectCELL *self, NiColor &acolColor);
extern void TESObjectCELL_GetDataFogHighFarColor(TESObjectCELL *self, NiColor &acolColor);
extern void TESObjectCELL_GetDataDirectionalAmbientColors_NiColor(const TESObjectCELL *self, NiColor (*aDAColors)[2], NiColor &arAmbSpecTint,
                          float &arFresnel);
extern void Sky_GetColorsFromTemplate(Sky *self, BGSLightingTemplate *apTemplate, NiColor &arDirColor,
                          NiColor &arAmbientColor, NiColor &arFogColorNear, NiColor &arFogColorFar,
                          NiColor &arFogColorHighNear, NiColor &arFogColorHighFar);
extern void Sky_UpdateColorsFromTemplate(Sky *self); // Sky::UpdateColorsFromTemplate
extern void Sky_GetDirectionalAmbientColorsFromTemplate(Sky *self, BGSLightingTemplate *apTemplate0, BGSLightingTemplate *apTemplate1,
                          float afBlend, NiColor (*aColors)[2], NiColor &arSpecularTint,
                          float &arSpecularFresnel);
extern void BSShaderManager_SetDirectionalAmbientColors(const NiColor (*aColorA)[2], const NiColor &arSpecularTint, float afFresnelTerm);
extern void Sky_FillColorBlend(Sky *self, Sky::COLOR_BLEND &aColorBlend, TESWeather::ColorTime &aeTime1,
                          TESWeather::ColorTime &aeTime2);
extern void Sky_SetColor(const Sky *self, NiColor &aColor, Sky::COLOR_BLEND *apColorBlend, float afAddFlash);
extern unsigned int TESWeather_GetCloudColor(const TESWeather *self, unsigned int auiLayer,
                                  TESWeather::ColorTime aeColorTime);
extern float TESWeather_GetCloudAlpha(const TESWeather *self, unsigned int auiLayer, TESWeather::ColorTime aeColorTime);
extern BGSLightingTemplate *ExtraDataList_GetRoomLightingTemplate(const ExtraDataList *self);
extern void BGSLightingTemplate_GetDataDirectionalColor(BGSLightingTemplate *self, NiColor &acolColor);
extern void BGSLightingTemplate_GetDataAmbientColor(BGSLightingTemplate *self, NiColor &acolColor);
extern void BGSLightingTemplate_GetDataFogColorNear(BGSLightingTemplate *self, NiColor &acolColor);
extern void BGSLightingTemplate_GetDataFogColorFar(BGSLightingTemplate *self, NiColor &acolColor);
extern void BGSLightingTemplate_GetDataFogColorHighNear(BGSLightingTemplate *self, NiColor &acolColor);
extern void BGSLightingTemplate_GetDataFogColorHighFar(BGSLightingTemplate *self, NiColor &acolColor);
extern void Sky_SetDirectionalAmbientBlend(Sky *self, Sky::COLOR_BLEND *apColorBlend, TESWeather *apCurrentWeather,
                          TESWeather *apLastWeather, TESWeather::ColorTime aeTime1,
                          TESWeather::ColorTime aeTime2);

// Keep the room alive until its lighting template has been read.
static inline BGSLightingTemplate *GetRoomLightingTemplate(const ObjectRefHandle &ahRoom) {
    NiPointer<TESObjectREFR> spRoom;
    BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(ahRoom, spRoom);
    return spRoom ? ExtraDataList_GetRoomLightingTemplate(spRoom->spExtraList.pPtr) : 0;
}

// Keep both pairs of weights while the packed colors change for each layer.
struct BlendWeights {
    float lastSecond, lastFirst, currentSecond, currentFirst;
};
static __forceinline BlendWeights GetWeights(const Sky::COLOR_BLEND &cb) {
    BlendWeights weights;
    weights.lastSecond = cb.fBlend[3];
    weights.lastFirst = cb.fBlend[2];
    weights.currentSecond = cb.fBlend[1];
    weights.currentFirst = cb.fBlend[0];
    return weights;
}

// src: PC_PDB_2019 0x14064ea90
void Sky::UpdateColors() {
    if (eMode == 0) {
        SkyColor[4] = NiColor(0.95f, 0.85f, 0.85f);
        SkyColor[3] = NiColor(0.35f, 0.35f, 0.43f);
        if (pClouds) {
            for (int i = 0; i < pClouds->usNumLayers; ++i) {
                pClouds->pColors[i] = NiColor(0.1f, 0.1f, 0.1f);
                pClouds->fAlpha[i] = 1.0f;
            }
        }
        SunSpecularColor = NiColor_BLACK;
        SkyColor[8] = SunSpecularColor;
        SkyColor[5] = SunSpecularColor;
        SkyColor[0] = SunSpecularColor;
        SkyColor[12] = SunSpecularColor;
        SkyColor[1] = SunSpecularColor;
        SkyColor[7] = SunSpecularColor;
        SkyColor[18] = SunSpecularColor;
        SkyColor[17] = SunSpecularColor;
        SkyColor[9] = SkyColor[4];
    } else if (eMode == 1) {
        NiColor directionalambient[3][2];
        NiColor ambientspecular;
        float ffresnel = 1.0f;
        if (Sky_GetCurrentRoomLightingTemplate(this) || Sky_GetPreviousRoomLightingTemplate(this) || TestFlag(23)) {
            Sky_UpdateColorsFromTemplate(this);
            Sky_GetDirectionalAmbientColorsFromTemplate(this, Sky_GetCurrentRoomLightingTemplate(this), Sky_GetPreviousRoomLightingTemplate(this), fLightingTransition, directionalambient,
                          ambientspecular, ffresnel);
            BSShaderManager_SetDirectionalAmbientColors(directionalambient, ambientspecular, ffresnel);
        } else if (TES::GetSingleton() && TES::GetSingleton()->GetInteriorCell()) {
            TESObjectCELL_GetDataDirectionalColor(TES::GetSingleton()->GetInteriorCell(), SkyColor[4]);
            TESObjectCELL_GetDataAmbientColor(TES::GetSingleton()->GetInteriorCell(), SkyColor[3]);
            TESObjectCELL_GetDataFogNearColor(TES::GetSingleton()->GetInteriorCell(), SkyColor[1]);
            TESObjectCELL_GetDataFogFarColor(TES::GetSingleton()->GetInteriorCell(), SkyColor[12]);
            TESObjectCELL_GetDataFogHighNearColor(TES::GetSingleton()->GetInteriorCell(), SkyColor[17]);
            TESObjectCELL_GetDataFogHighFarColor(TES::GetSingleton()->GetInteriorCell(), SkyColor[18]);
            TESObjectCELL_GetDataDirectionalAmbientColors_NiColor(TES::GetSingleton()->GetInteriorCell(), directionalambient, ambientspecular, ffresnel);
            BSShaderManager_SetDirectionalAmbientColors(directionalambient, ambientspecular, ffresnel);
        } else if (pExtLightingOverride) {
            Sky_GetColorsFromTemplate(this, pExtLightingOverride, SkyColor[4], SkyColor[3], SkyColor[1], SkyColor[12],
                          SkyColor[17], SkyColor[18]);
            Sky_GetDirectionalAmbientColorsFromTemplate(this, pExtLightingOverride, 0, 0.0f, directionalambient, ambientspecular, ffresnel);
            BSShaderManager_SetDirectionalAmbientColors(directionalambient, ambientspecular, ffresnel);
        }
        SunSpecularColor = SkyColor[12];
        SkyColor[8] = SkyColor[12];
        SkyColor[5] = SkyColor[12];
        SkyColor[0] = SkyColor[12];
        SkyColor[7] = SkyColor[12];
        if (pClouds) {
            for (int i = 0; i < pClouds->usNumLayers; ++i) {
                pClouds->pColors[i] = SkyColor[12];
                pClouds->fAlpha[i] = 1.0f;
            }
        }
        SkyColor[9] = SkyColor[4];
    } else {
        COLOR_BLEND cb;
        TESWeather::ColorTime aeTime1;
        TESWeather::ColorTime aeTime2;
        Sky_FillColorBlend(this, cb, aeTime1, aeTime2);
        const BlendWeights weights = GetWeights(cb);
        for (int i = 0; i < 19; ++i) {
            TESWeather::ColorTime first, second;
            TESWeather *current = pCurrentWeather;
            TESWeather *last = pLastWeather;
            if (current) {
                first = aeTime1;
                second = aeTime2;
                cb.uiRGBVal[0] = current->uiColorData[i][first];
                cb.uiRGBVal[1] = current->uiColorData[i][second];
                if (last) {
                    cb.uiRGBVal[2] = last->uiColorData[i][first];
                    cb.uiRGBVal[3] = last->uiColorData[i][second];
                } else {
                    cb.uiRGBVal[2] = 0;
                    cb.uiRGBVal[3] = 0;
                }
            } else {
                first = aeTime1;
                second = aeTime2;
            }
            float fflash = 0.0f;
            if (!last) {
                if (i == 4)
                    fflash = fWeatherFlashDirectional_uValue_str * fFlash;
                else if (i == 3)
                    fflash = fWeatherFlashAmbient_uValue_str * fFlash;
            }
            Sky_SetColor(this, SkyColor[i], &cb, fflash);
            if (i == 1 || i == 12 || i == 17 || i == 18) {
                float fCurrent1 = pCurrentWeather->GetFogColorScale(i, first);
                float fCurrent2 = pCurrentWeather->GetFogColorScale(i, second);
                float fLast1 = 0.0f;
                float fLast2 = 0.0f;
                if (pLastWeather) {
                    fLast1 = pLastWeather->GetFogColorScale(i, first);
                    fLast2 = pLastWeather->GetFogColorScale(i, second);
                }
                SkyColor[i] *= weights.currentFirst * fCurrent1 + weights.currentSecond * fCurrent2 +
                               weights.lastFirst * fLast1 + weights.lastSecond * fLast2;
            }
        }
        if (pClouds) {
            for (int i = 0; i < pClouds->usNumLayers; ++i) {
                TESWeather *current = pCurrentWeather;
                TESWeather *last = pLastWeather;
                float falpha = 1.0f;
                if (current) {
                    cb.uiRGBVal[0] = TESWeather_GetCloudColor(current, i, aeTime1);
                    cb.uiRGBVal[1] = TESWeather_GetCloudColor(current, i, aeTime2);
                    falpha = TESWeather_GetCloudAlpha(current, i, aeTime1) * weights.currentFirst;
                    falpha += TESWeather_GetCloudAlpha(current, i, aeTime2) * weights.currentSecond;
                    if (last) {
                        // Use the other weather when a cloud layer has no color at this time.
                        unsigned lastFirst = TESWeather_GetCloudColor(last, i, aeTime1);
                        unsigned lastSecond = cb.uiRGBVal[3] = TESWeather_GetCloudColor(last, i, aeTime2);
                        falpha += TESWeather_GetCloudAlpha(last, i, aeTime1) * weights.lastFirst;
                        falpha += TESWeather_GetCloudAlpha(last, i, aeTime2) * weights.lastSecond;

                        unsigned firstColor = cb.uiRGBVal[0];
                        unsigned secondColor = cb.uiRGBVal[1];
                        if (!firstColor)
                            firstColor = lastFirst;
                        if (!secondColor)
                            secondColor = lastSecond;
                        if (!lastFirst)
                            lastFirst = firstColor;
                        cb.uiRGBVal[2] = lastFirst;

                        // Q14: Keep both current colors live through the final fallback.
                        if (lastSecond) {
                            cb.uiRGBVal[0] = firstColor;
                            cb.uiRGBVal[1] = secondColor;
                        } else {
                            cb.uiRGBVal[0] = firstColor;
                            cb.uiRGBVal[3] = cb.uiRGBVal[1] = secondColor;
                        }
                    } else {
                        cb.uiRGBVal[2] = 0;
                        cb.uiRGBVal[3] = 0;
                    }
                }
                float fflash = 0.0f;
                if (!pLastWeather && i == 0)
                    fflash = fFlash;
                NiColor kcolor;
                Sky_SetColor(this, kcolor, &cb, fflash);
                pClouds->pColors[i] = kcolor;
                pClouds->fAlpha[i] = falpha;
            }
        }
        NiColor directionalambient[3][2];
        NiColor ambientspecular;
        float ffresnel = 1.0f;
        SunSpecularColor = SkyColor[4];
        if (GetRoomLightingTemplate(hCurrentRoom) || GetRoomLightingTemplate(hPreviousRoom) || TestFlag(23)) {
            Sky_UpdateColorsFromTemplate(this);
            Sky_GetDirectionalAmbientColorsFromTemplate(this, GetRoomLightingTemplate(hCurrentRoom), GetRoomLightingTemplate(hPreviousRoom),
                          fLightingTransition, directionalambient, ambientspecular, ffresnel);
            BSShaderManager_SetDirectionalAmbientColors(directionalambient, ambientspecular, ffresnel);
        } else if ((eMode == 2 && TES::GetSingleton()->GetInteriorCell()) || pExtLightingOverride) {
            if (pExtLightingOverride) {
                BGSLightingTemplate_GetDataDirectionalColor(pExtLightingOverride, SkyColor[4]);
                BGSLightingTemplate_GetDataAmbientColor(pExtLightingOverride, SkyColor[3]);
                BGSLightingTemplate_GetDataFogColorNear(pExtLightingOverride, SkyColor[1]);
                BGSLightingTemplate_GetDataFogColorFar(pExtLightingOverride, SkyColor[12]);
                BGSLightingTemplate_GetDataFogColorHighNear(pExtLightingOverride, SkyColor[17]);
                BGSLightingTemplate_GetDataFogColorHighFar(pExtLightingOverride, SkyColor[18]);
                Sky_GetDirectionalAmbientColorsFromTemplate(this, pExtLightingOverride, 0, 0.0f, directionalambient, ambientspecular, ffresnel);
            } else {
                TESObjectCELL_GetDataDirectionalColor(TES::GetSingleton()->GetInteriorCell(), SkyColor[4]);
                TESObjectCELL_GetDataAmbientColor(TES::GetSingleton()->GetInteriorCell(), SkyColor[3]);
                TESObjectCELL_GetDataFogNearColor(TES::GetSingleton()->GetInteriorCell(), SkyColor[1]);
                TESObjectCELL_GetDataFogFarColor(TES::GetSingleton()->GetInteriorCell(), SkyColor[12]);
                TESObjectCELL_GetDataFogHighNearColor(TES::GetSingleton()->GetInteriorCell(), SkyColor[17]);
                TESObjectCELL_GetDataFogHighFarColor(TES::GetSingleton()->GetInteriorCell(), SkyColor[18]);
                TESObjectCELL_GetDataDirectionalAmbientColors_NiColor(TES::GetSingleton()->GetInteriorCell(), directionalambient, ambientspecular,
                              ffresnel);
            }
            SkyColor[9] = SkyColor[4];
            BSShaderManager_SetDirectionalAmbientColors(directionalambient, ambientspecular, ffresnel);
        } else if (eMode == 3) {
            Sky_SetDirectionalAmbientBlend(this, &cb, pCurrentWeather, pLastWeather, aeTime1, aeTime2);
        }
    }
    BSImagespaceShaderLensFlare_WeatherColor = SkyColor[15];
}
