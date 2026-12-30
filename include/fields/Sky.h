#pragma once
// The members of Sky by offset, its base classes' and nested members' included (src: PDB 1.10.155). For code that only has the address
// of an object: it says which member is meant, and leaves the class itself to the headers that define it.
namespace fields {
struct Sky
{
    char pad00[0x8];
    void *spRoot_m_pObject;   // 0x08
    void *spMoonsRoot_m_pObject;   // 0x10
    void *spAuroraRoot_m_pObject;   // 0x18
    void *hAurora3d_pEntry;   // 0x20
    void *pExtLightingOverride;   // 0x28
    unsigned int hCurrentRoom_iBits;   // 0x30
    unsigned int hPreviousRoom_iBits;   // 0x34
    float fLightingTransition;   // 0x38
    float fLightingTransitionTimer;   // 0x3c
    void *pCurrentClimate;   // 0x40
    void *pCurrentWeather;   // 0x48
    void *pLastWeather;   // 0x50
    void *pDefaultWeather;   // 0x58
    void *pOverrideWeather;   // 0x60
    void *pCurrentRegion;   // 0x68
    void *pAtmosphere;   // 0x70
    void *pStars;   // 0x78
    void *pSun;   // 0x80
    void *pClouds;   // 0x88
    void *pMasser;   // 0x90
    void *pSecunda;   // 0x98
    void *pPrecip;   // 0xa0
    char pada8[0x210];
    float PrevSpecTintFres_r;   // 0x2b8
    float PrevSpecTintFres_g;   // 0x2bc
    float PrevSpecTintFres_b;   // 0x2c0
    float PrevSpecTintFres_a;   // 0x2c4
    void *pPrevImageSpace;   // 0x2c8
    char pad2d0[0x20];
    float fPrevFogHeight;   // 0x2f0
    float fPrevFogPower;   // 0x2f4
    float fPrevFogClamp;   // 0x2f8
    float fPrevFogHighDensityScale;   // 0x2fc
    float fLastExtWetness;   // 0x300
    float WaterFogColor_r;   // 0x304
    float WaterFogColor_g;   // 0x308
    float WaterFogColor_b;   // 0x30c
    float SunSpecularColor_r;   // 0x310
    float SunSpecularColor_g;   // 0x314
    float SunSpecularColor_b;   // 0x318
    float fWindSpeed;   // 0x31c
    float fWindAngle;   // 0x320
    float fWindTurbulence;   // 0x324
    char pad328[0x20];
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
    void *pSkySoundList;   // 0x370
    float fFlash;   // 0x378
    char pad37c[0x4];
    unsigned __int64 uiFlashTime;   // 0x380
    unsigned int uiLastMoonPhaseUpdate;   // 0x388
    float fWindowReflectionTimer;   // 0x38c
    float fAccelBeginPct;   // 0x390
    unsigned int uiFlags;   // 0x394
    void *pCurrentWeatherImageSpaceMod;   // 0x398
    void *pCurrentWeatherImageSpaceMod2;   // 0x3a0
    void *pLastWeatherImageSpaceMod;   // 0x3a8
    void *pLastWeatherImageSpaceMod2;   // 0x3b0
    char pad3b8[0x48];
    float AmbientSpecularTint_r;   // 0x400
    float AmbientSpecularTint_g;   // 0x404
    float AmbientSpecularTint_b;   // 0x408
    float fAmbientSpecularFresnel;   // 0x40c
    float fAuroraInStart;   // 0x410
    float fAuroraIn;   // 0x414
    float fAuroraOutStart;   // 0x418
    float fAuroraOut;   // 0x41c
    void *spCurrentReferenceEffect_m_pObject;   // 0x420
    void *spLastReferenceEffect_m_pObject;   // 0x428
    char pad430[0x8];
    void *StoredCloudTexturesA_pBuffer;   // 0x438
    unsigned int StoredCloudTexturesA_iAllocSize;   // 0x440
    char pad444[0x4];
    unsigned int StoredCloudTexturesA_iSize;   // 0x448
    char pad44c[0x4];
    void *StoredWorldMapCloudTexturesA_pBuffer;   // 0x450
    unsigned int StoredWorldMapCloudTexturesA_iAllocSize;   // 0x458
    char pad45c[0x4];
    unsigned int StoredWorldMapCloudTexturesA_iSize;   // 0x460
    char pad464[0x4];
    void *SkyStaticRefDataA_pBuffer;   // 0x468
    unsigned int SkyStaticRefDataA_iAllocSize;   // 0x470
    char pad474[0x4];
    unsigned int SkyStaticRefDataA_iSize;   // 0x478
    char pad47c[0x4];
};
}
