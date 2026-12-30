// Functions of shared/sky/Sky in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BaseFormComponent.h"
#include "BSReadWriteLock.h"
#include <new>
#include <stdlib.h>
#include <string.h>
#include "NiPointer.h"
#include "types/BGSLensFlare.h"
#include "types/ImageSpaceBaseData.h"
#include "types/BSLensFlareRenderData.h"
#include "TESForm.h"

// @f4 0x140651d00  shared/sky/Sky.cpp:3652
// src: PC_PDB_2019 0x140651d00 (function name, parameter and locals)
// src: PDB 1.10.155 (class, struct, enumeration, member, method and parameter names and the layouts of the stand-in
// types; untouched ranges are gaps named by their offset)

namespace BSStringPool
{
    class Entry;
}

class TESWeather;
class TESImageSpace;
class NiTexture;

namespace BSGraphics
{
    class Texture;
}



// src: PC_PDB_2019 0x141b41d40 (the constructor from a C string and its parameter), 0x141b41e60 (the destructor),
// 0x141b41fc0 (move assignment and its parameter), 0x141b41ed0 (copy assignment and its parameter); src: PDB 1.10.155
// (member, QEmptyString with its local empty). A private stand-in (flag-only): QEmptyString is defined below as the
// game inlines it here, with its guard and empty written as placeholders at their addresses.
class BSFixedString
{
public:
    BSFixedString(const char* apString);
    ~BSFixedString();

    BSFixedString& operator=(BSFixedString&& aRhs);
    BSFixedString& operator=(const BSFixedString& aRhs);

    static const BSFixedString& QEmptyString();

    BSStringPool::Entry* pData;
};

extern unsigned int BSFixedString_QEmptyString_local_static_guard;    // QEmptyString's guard bit (src: PDB 1.10.155)
extern BSFixedString BSFixedString_QEmptyString_empty;   // QEmptyString's empty (src: PDB 1.10.155)
void atexit_BSFixedString_QEmptyString_empty();                 // the atexit destructor for QEmptyString's empty

// src: PDB 1.10.155 (QEmptyString and its local empty)
// The function-local static of BSFixedString::QEmptyString, which the game inlines here, written out as the compiler
// generates it (guard bit, construction, registration).
inline const BSFixedString& BSFixedString::QEmptyString()
{
    if ((BSFixedString_QEmptyString_local_static_guard & 1) == 0)
    {
        BSFixedString_QEmptyString_local_static_guard |= 1;
        new (&BSFixedString_QEmptyString_empty) BSFixedString("");
        atexit(atexit_BSFixedString_QEmptyString_empty);
    }
    return BSFixedString_QEmptyString_empty;
}


// src: PDB 1.10.155 (members, the size, 0x70)
struct ImageSpaceLUTData
{
    ImageSpaceLUTData();

    BSFixedString pFilenameA[4];
    float fWeightA[4];
    NiPointer<NiTexture> spTextureA[4];
    BSGraphics::Texture* pTextureA[4];
};



// src: PDB 1.10.155 (base, members, the size, 0x90)
class TESImageSpace : public TESForm
{
public:
    // src: PC_PDB_2019 0x140399c70 (GetImagespaceLUTTexture)
    BSFixedString GetImagespaceLUTTexture() const;

    ImageSpaceBaseData Data;               // 20
    uint8_t unknown078[0x10];               // the LUT texture, untouched here
    NiPointer<NiTexture> spLutTexture;      // 88
};

// src: PDB 1.10.155 (base, enumeration, members, the size, 0xfc8)
class TESWeather : public TESForm
{
public:
    enum ColorTime
    {
        SUNRISE = 0,
        DAY = 1,
        SUNSET = 2,
        NIGHT = 3,
        EARLY_SUNRISE = 4,
        LATE_SUNRISE = 5,
        EARLY_SUNSET = 6,
        LATE_SUNSET = 7,
        NUM_TIMES = 8,
        OLD_NUM_TIMES = 4
    };

    // src: PC_PDB_2019 0x140658340 (GetImageSpace and its parameter)
    TESImageSpace* GetImageSpace(unsigned int auiTime) const;

    uint8_t unknown020[0xdd8];
    TESImageSpace* pImageSpace[8];          // df8
    uint8_t unknown0e38[0x170];
    BGSLensFlare* pSunGlareLensFlare;       // fa8
    uint8_t unknown0fb0[0x18];
};

// src: PC_PDB_2019 0x140656340 (GetTimes and its parameters)
// @f4-second-body 0x140656340
void GetTimes(float afGameHour, TESWeather::ColorTime& aeTime1, TESWeather::ColorTime& aeTime2, float& afWeight1, float& afWeight2,
              float afSunriseBegin, float afSunriseEnd, float afSunsetBegin, float afSunsetEnd)
{
    if (afSunriseBegin < afGameHour && afGameHour < afSunriseEnd)
    {
        float fDiff = (afSunriseEnd - afSunriseBegin) * 0.5f;
        float fQuarterDiff = fDiff * 0.5f;
        float fMid = afSunriseBegin + fDiff;
        float fThreeQuarter = fMid + fQuarterDiff;
        float fQuarter = afSunriseBegin + fQuarterDiff;

        if (afGameHour < fQuarter)
        {
            aeTime1 = TESWeather::NIGHT;
            aeTime2 = TESWeather::EARLY_SUNRISE;
            afWeight1 = (fQuarter - afGameHour) / fQuarterDiff;
        }
        else if (afGameHour < fMid)
        {
            aeTime1 = TESWeather::EARLY_SUNRISE;
            aeTime2 = TESWeather::SUNRISE;
            afWeight1 = (fMid - afGameHour) / fQuarterDiff;
        }
        else if (afGameHour < fThreeQuarter)
        {
            aeTime1 = TESWeather::SUNRISE;
            aeTime2 = TESWeather::LATE_SUNRISE;
            afWeight1 = (fThreeQuarter - afGameHour) / fQuarterDiff;
        }
        else
        {
            aeTime1 = TESWeather::LATE_SUNRISE;
            aeTime2 = TESWeather::DAY;
            afWeight1 = (afSunriseEnd - afGameHour) / fQuarterDiff;
        }
    }
    else if (afSunriseEnd <= afGameHour && afGameHour <= afSunsetBegin)
    {
        aeTime1 = TESWeather::DAY;
        aeTime2 = TESWeather::DAY;
        afWeight1 = 1.0f;
    }
    else if (afSunsetBegin < afGameHour && afGameHour < afSunsetEnd)
    {
        float fDiff = (afSunsetEnd - afSunsetBegin) * 0.5f;
        float fQuarterDiff = fDiff * 0.5f;
        float fMid = afSunsetBegin + fDiff;
        float fThreeQuarter = fMid + fQuarterDiff;
        float fQuarter = afSunsetBegin + fQuarterDiff;

        if (afGameHour < fQuarter)
        {
            aeTime1 = TESWeather::DAY;
            aeTime2 = TESWeather::EARLY_SUNSET;
            afWeight1 = (fQuarter - afGameHour) / fQuarterDiff;
        }
        else if (afGameHour < fMid)
        {
            aeTime1 = TESWeather::EARLY_SUNSET;
            aeTime2 = TESWeather::SUNSET;
            afWeight1 = (fMid - afGameHour) / fQuarterDiff;
        }
        else if (afGameHour < fThreeQuarter)
        {
            aeTime1 = TESWeather::SUNSET;
            aeTime2 = TESWeather::LATE_SUNSET;
            afWeight1 = (fThreeQuarter - afGameHour) / fQuarterDiff;
        }
        else
        {
            aeTime1 = TESWeather::LATE_SUNSET;
            aeTime2 = TESWeather::NIGHT;
            afWeight1 = (afSunsetEnd - afGameHour) / fQuarterDiff;
        }
    }
    else
    {
        aeTime1 = TESWeather::NIGHT;
        aeTime2 = TESWeather::NIGHT;
        afWeight1 = 1.0f;
    }

    afWeight2 = 1.0f - afWeight1;
}

extern BSReadWriteLock ImageSpaceManager_kBaseDataLock;            // ImageSpaceManager::kBaseDataLock (src: PDB 1.10.155)
extern ImageSpaceBaseData TESWeather_kImageSpaceBaseData;         // TESWeather::kImageSpaceBaseData (src: PDB 1.10.155)
extern ImageSpaceLUTData TESWeather_kImageSpaceLUTData;          // TESWeather::kImageSpaceLUTData (src: PDB 1.10.155)
extern BSLensFlareRenderData* BSImagespaceShaderLensFlare_pSolarLensFlare_DO;     // BSImagespaceShaderLensFlare::pSolarLensFlare_DO (src: PDB 1.10.155)

// src: PDB 1.10.155 (the destructor, the constructor, members at their offsets, static members, the size, 0x480;
// gaps named by their offset for the members this function does not touch)
class Sky
{
public:
    enum SKY_MODE
    {
        SM_NONE = 0,
        SM_INTERIOR = 1,
        SM_SKYDOME_ONLY = 2,
        SM_FULL = 3,
        SM_COUNT = 4
    };

    Sky();

    virtual ~Sky();

    // src: PC_PDB_2019 0x140658090 (GetBeginSunriseColors)
    float GetBeginSunriseColors();
    // src: PC_PDB_2019 0x140648aa0 (GetSunriseEnd)
    float GetSunriseEnd();
    // src: PC_PDB_2019 0x140648af0 (GetSunsetBegin)
    float GetSunsetBegin();
    // src: PC_PDB_2019 0x140658210 (GetEndSunsetColors)
    float GetEndSunsetColors();
    void UpdateHDRValues();

    static Sky* pInstance;
    static bool EffectsEnabled;

    uint8_t unknown008[0x40];
    TESWeather* pCurrentWeather;      // 48
    TESWeather* pLastWeather;         // 50
    uint8_t unknown058[0x300];
    float fCurrentGameHour;           // 358
    uint8_t unknown35c[0x4];
    float fCurrentWeatherPct;         // 360
    uint8_t unknown364[0x8];
    SKY_MODE eMode;                   // 36c
    uint8_t unknown370[0x110];
};

void Sky::UpdateHDRValues()
{
    ImageSpaceManager_kBaseDataLock.LockForWrite();

    if (eMode != SM_INTERIOR && eMode != SM_SKYDOME_ONLY)
    {
        if (eMode == SM_NONE)
        {
            TESImageSpace* pDefaultImageSpace =
                dynamic_cast<TESImageSpace*>(TESForm::GetFormByNumericID(0x167));
            if (pDefaultImageSpace)
                TESWeather_kImageSpaceBaseData = pDefaultImageSpace->Data;
        }
        else
        {
        bool bSunriseOrSunset = false;
        float fBeginSunriseColors = GetBeginSunriseColors();
        float fSunriseEnd = GetSunriseEnd();
        float fSunsetBegin = GetSunsetBegin();
        float fEndSunsetColors = GetEndSunsetColors();

        if (fBeginSunriseColors < fCurrentGameHour && fCurrentGameHour < fSunriseEnd)
            bSunriseOrSunset = true;
        else if (fSunriseEnd <= fCurrentGameHour && fCurrentGameHour <= fSunsetBegin)
        {
        }
        else if (fSunsetBegin < fCurrentGameHour && fCurrentGameHour < fEndSunsetColors)
            bSunriseOrSunset = true;

        TESWeather::ColorTime imagespaceTime1 = TESWeather::DAY;
        TESWeather::ColorTime imagespaceTime2 = TESWeather::DAY;
        float fimagespaceWeight1 = 1.0f;
        float fimagespaceWeight2 = 0.0f;

        GetTimes(fCurrentGameHour, imagespaceTime1, imagespaceTime2, fimagespaceWeight1, fimagespaceWeight2,
                 GetBeginSunriseColors(), GetSunriseEnd(), GetSunsetBegin(), GetEndSunsetColors());

        memset((void*)&TESWeather_kImageSpaceBaseData, 0, sizeof(ImageSpaceBaseData));


        unsigned int uiLUTIndex = 0;
        TESImageSpace* pImageSpace = pCurrentWeather ? pCurrentWeather->GetImageSpace(imagespaceTime1) : 0;
        if (!pImageSpace)
            pImageSpace = dynamic_cast<TESImageSpace*>(TESForm::GetFormByNumericID(0x167));
        if (pImageSpace)
        {
            ImageSpaceBaseData::WeightedAdd(TESWeather_kImageSpaceBaseData, pImageSpace->Data, fimagespaceWeight1 * fCurrentWeatherPct);
            TESWeather_kImageSpaceLUTData.fWeightA[0] = fimagespaceWeight1 * fCurrentWeatherPct;
            TESWeather_kImageSpaceLUTData.pFilenameA[0] = pImageSpace->GetImagespaceLUTTexture();
            uiLUTIndex = 1;
        }


        if (fimagespaceWeight2 > 0.0f)
        {
            TESImageSpace* pImageSpace = pCurrentWeather ? pCurrentWeather->GetImageSpace(imagespaceTime2) : 0;
            if (!pImageSpace)
                pImageSpace = dynamic_cast<TESImageSpace*>(TESForm::GetFormByNumericID(0x167));
            if (pImageSpace)
            {
                ImageSpaceBaseData::WeightedAdd(TESWeather_kImageSpaceBaseData, pImageSpace->Data, fimagespaceWeight2 * fCurrentWeatherPct);
                TESWeather_kImageSpaceLUTData.fWeightA[uiLUTIndex] = fimagespaceWeight2 * fCurrentWeatherPct;
                TESWeather_kImageSpaceLUTData.pFilenameA[uiLUTIndex] = pImageSpace->GetImagespaceLUTTexture();
                ++uiLUTIndex;
            }
        }

        if (pLastWeather && fCurrentWeatherPct < 1.0f)
        {
            TESImageSpace* pImageSpace = pLastWeather->GetImageSpace(imagespaceTime1);
            if (!pImageSpace)
                pImageSpace = dynamic_cast<TESImageSpace*>(TESForm::GetFormByNumericID(0x167));
            if (pImageSpace)
            {
                ImageSpaceBaseData::WeightedAdd(TESWeather_kImageSpaceBaseData, pImageSpace->Data,
                                                (1.0f - fCurrentWeatherPct) * fimagespaceWeight1);
                TESWeather_kImageSpaceLUTData.fWeightA[uiLUTIndex] = (1.0f - fCurrentWeatherPct) * fimagespaceWeight1;
                TESWeather_kImageSpaceLUTData.pFilenameA[uiLUTIndex] = pImageSpace->GetImagespaceLUTTexture();
                ++uiLUTIndex;
            }

            if (bSunriseOrSunset)
            {
                TESImageSpace* pImageSpace = pLastWeather->GetImageSpace(imagespaceTime2);
                if (!pImageSpace)
                    pImageSpace = dynamic_cast<TESImageSpace*>(TESForm::GetFormByNumericID(0x167));
                if (pImageSpace)
                {
                    ImageSpaceBaseData::WeightedAdd(TESWeather_kImageSpaceBaseData, pImageSpace->Data,
                                                    (1.0f - fCurrentWeatherPct) * fimagespaceWeight2);
                    TESWeather_kImageSpaceLUTData.fWeightA[uiLUTIndex] = (1.0f - fCurrentWeatherPct) * fimagespaceWeight2;
                    TESWeather_kImageSpaceLUTData.pFilenameA[uiLUTIndex] = pImageSpace->GetImagespaceLUTTexture();
                    ++uiLUTIndex;
                }
            }
        }

        while (uiLUTIndex < 4)
        {
            TESWeather_kImageSpaceLUTData.fWeightA[uiLUTIndex] = 0.0f;
            TESWeather_kImageSpaceLUTData.pFilenameA[uiLUTIndex] = BSFixedString::QEmptyString();
            ++uiLUTIndex;
        }

        if (pCurrentWeather)
        {
            BSLensFlareRenderData* pLensFlareRenderData = 0;
            if (pCurrentWeather->pSunGlareLensFlare)
                pLensFlareRenderData = pCurrentWeather->pSunGlareLensFlare;
            if (pLensFlareRenderData != BSImagespaceShaderLensFlare_pSolarLensFlare_DO)
            {
                if (BSImagespaceShaderLensFlare_pSolarLensFlare_DO)
                    BSImagespaceShaderLensFlare_pSolarLensFlare_DO->ClearTextures();
                BSImagespaceShaderLensFlare_pSolarLensFlare_DO = pLensFlareRenderData;
                if (pLensFlareRenderData)
                    pLensFlareRenderData->LoadTextures();
            }
        }
        }
    }

    ImageSpaceManager_kBaseDataLock.UnlockWrite();
}
