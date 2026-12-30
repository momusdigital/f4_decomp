#pragma once
// The members of HUDActionPointMeter by offset, its base classes' and nested members' included (src: PDB 1.10.155). For code that only has the address
// of an object: it says which member is meant, and leaves the class itself to the headers that define it.
namespace fields {
struct HUDActionPointMeter
{
    char pad00[0x8];
    void *pObjectInterface;   // 0x08
    int Type;   // 0x10
    char pad14[0xc];
    unsigned __int64 DataAux;   // 0x20
    void *pFunctionsA_pBuffer;   // 0x28
    unsigned int pFunctionsA_iAllocSize;   // 0x30
    char pad34[0x4];
    unsigned int pFunctionsA_iSize;   // 0x38
    char pad3c[0x4];
    void *pParentDisplayObject;   // 0x40
    float InitialState_OriginalWidth;   // 0x48
    float InitialState_OriginalHeight;   // 0x4c
    char pad50[0x8];
    float ShaderFX_BackgroundQuad_m_left;   // 0x58
    float ShaderFX_BackgroundQuad_m_right;   // 0x5c
    float ShaderFX_BackgroundQuad_m_top;   // 0x60
    float ShaderFX_BackgroundQuad_m_bottom;   // 0x64
    float ShaderFX_BackgroundColor_r;   // 0x68
    float ShaderFX_BackgroundColor_g;   // 0x6c
    float ShaderFX_BackgroundColor_b;   // 0x70
    float ShaderFX_BackgroundColor_a;   // 0x74
    float ShaderFX_ColorMultipliers_r;   // 0x78
    float ShaderFX_ColorMultipliers_g;   // 0x7c
    float ShaderFX_ColorMultipliers_b;   // 0x80
    float ShaderFX_ColorMultipliers_a;   // 0x84
    float ShaderFX_ColorBrightness;   // 0x88
    int ShaderFX_EnabledStates;   // 0x8c
    void *ShaderFXObjectsA_pBuffer;   // 0x90
    unsigned int ShaderFXObjectsA_iAllocSize;   // 0x98
    char pad9c[0x4];
    unsigned int ShaderFXObjectsA_iSize;   // 0xa0
    char pada4[0x4];
    int eHUDColorType;   // 0xa8
    int eBackgroundColorType;   // 0xac
    unsigned __int64 FadeOutTimer_StartTime;   // 0xb0
    unsigned __int64 FadeOutTimer_EndTime;   // 0xb8
    bool FadeOutTimer_IsActive;   // 0xc0
    char padc1[0x7];
    void *ValidHUDModes_ValidHUDModesA_pBuffer;   // 0xc8
    unsigned int ValidHUDModes_ValidHUDModesA_iAllocSize;   // 0xd0
    char padd4[0x4];
    unsigned int ValidHUDModes_ValidHUDModesA_iSize;   // 0xd8
    char paddc[0x4];
    int ValidHUDModes_ePowerArmorHUDVisibilityRule;   // 0xe0
    bool ValidHUDModes_bCanBeVisible;   // 0xe4
    char pade5[0x3];
    float fFadePerSecond;   // 0xe8
    int eFadeState;   // 0xec
    bool bFlashElementsRegistered;   // 0xf0
    bool bWidgetDisplayEnabled;   // 0xf1
    bool DisplayWarningColor;   // 0xf2
    char padf3[0xd];
    void *DisplayText_pObjectInterface;   // 0x100
    int DisplayText_Type;   // 0x108
    char pad10c[0xc];
    unsigned __int64 DisplayText_DataAux;   // 0x118
    void *DisplayText_pFunctionsA_pBuffer;   // 0x120
    unsigned int DisplayText_pFunctionsA_iAllocSize;   // 0x128
    char pad12c[0x4];
    unsigned int DisplayText_pFunctionsA_iSize;   // 0x130
    char pad134[0x4];
    void *DisplayText_pParentDisplayObject;   // 0x138
    float DisplayText_InitialState_OriginalWidth;   // 0x140
    float DisplayText_InitialState_OriginalHeight;   // 0x144
    char pad148[0x8];
    float DisplayText_ShaderFX_BackgroundQuad_m_left;   // 0x150
    float DisplayText_ShaderFX_BackgroundQuad_m_right;   // 0x154
    float DisplayText_ShaderFX_BackgroundQuad_m_top;   // 0x158
    float DisplayText_ShaderFX_BackgroundQuad_m_bottom;   // 0x15c
    float DisplayText_ShaderFX_BackgroundColor_r;   // 0x160
    float DisplayText_ShaderFX_BackgroundColor_g;   // 0x164
    float DisplayText_ShaderFX_BackgroundColor_b;   // 0x168
    float DisplayText_ShaderFX_BackgroundColor_a;   // 0x16c
    float DisplayText_ShaderFX_ColorMultipliers_r;   // 0x170
    float DisplayText_ShaderFX_ColorMultipliers_g;   // 0x174
    float DisplayText_ShaderFX_ColorMultipliers_b;   // 0x178
    float DisplayText_ShaderFX_ColorMultipliers_a;   // 0x17c
    float DisplayText_ShaderFX_ColorBrightness;   // 0x180
    int DisplayText_ShaderFX_EnabledStates;   // 0x184
    void *DisplayText_ShaderFXObjectsA_pBuffer;   // 0x188
    unsigned int DisplayText_ShaderFXObjectsA_iAllocSize;   // 0x190
    char pad194[0x4];
    unsigned int DisplayText_ShaderFXObjectsA_iSize;   // 0x198
    char pad19c[0x4];
    int DisplayText_eHUDColorType;   // 0x1a0
    int DisplayText_eBackgroundColorType;   // 0x1a4
    char pad1a8[0x8];
    void *BarMC_pObjectInterface;   // 0x1b0
    int BarMC_Type;   // 0x1b8
    char pad1bc[0xc];
    unsigned __int64 BarMC_DataAux;   // 0x1c8
    void *BarMC_pFunctionsA_pBuffer;   // 0x1d0
    unsigned int BarMC_pFunctionsA_iAllocSize;   // 0x1d8
    char pad1dc[0x4];
    unsigned int BarMC_pFunctionsA_iSize;   // 0x1e0
    char pad1e4[0x4];
    void *BarMC_pParentDisplayObject;   // 0x1e8
    float BarMC_InitialState_OriginalWidth;   // 0x1f0
    float BarMC_InitialState_OriginalHeight;   // 0x1f4
    char pad1f8[0x8];
    float BarMC_ShaderFX_BackgroundQuad_m_left;   // 0x200
    float BarMC_ShaderFX_BackgroundQuad_m_right;   // 0x204
    float BarMC_ShaderFX_BackgroundQuad_m_top;   // 0x208
    float BarMC_ShaderFX_BackgroundQuad_m_bottom;   // 0x20c
    float BarMC_ShaderFX_BackgroundColor_r;   // 0x210
    float BarMC_ShaderFX_BackgroundColor_g;   // 0x214
    float BarMC_ShaderFX_BackgroundColor_b;   // 0x218
    float BarMC_ShaderFX_BackgroundColor_a;   // 0x21c
    float BarMC_ShaderFX_ColorMultipliers_r;   // 0x220
    float BarMC_ShaderFX_ColorMultipliers_g;   // 0x224
    float BarMC_ShaderFX_ColorMultipliers_b;   // 0x228
    float BarMC_ShaderFX_ColorMultipliers_a;   // 0x22c
    float BarMC_ShaderFX_ColorBrightness;   // 0x230
    int BarMC_ShaderFX_EnabledStates;   // 0x234
    void *BarMC_ShaderFXObjectsA_pBuffer;   // 0x238
    unsigned int BarMC_ShaderFXObjectsA_iAllocSize;   // 0x240
    char pad244[0x4];
    unsigned int BarMC_ShaderFXObjectsA_iSize;   // 0x248
    char pad24c[0x4];
    int BarMC_eHUDColorType;   // 0x250
    int BarMC_eBackgroundColorType;   // 0x254
    char pad258[0x8];
    void *BracketMC_pObjectInterface;   // 0x260
    int BracketMC_Type;   // 0x268
    char pad26c[0xc];
    unsigned __int64 BracketMC_DataAux;   // 0x278
    void *BracketMC_pFunctionsA_pBuffer;   // 0x280
    unsigned int BracketMC_pFunctionsA_iAllocSize;   // 0x288
    char pad28c[0x4];
    unsigned int BracketMC_pFunctionsA_iSize;   // 0x290
    char pad294[0x4];
    void *BracketMC_pParentDisplayObject;   // 0x298
    float BracketMC_InitialState_OriginalWidth;   // 0x2a0
    float BracketMC_InitialState_OriginalHeight;   // 0x2a4
    char pad2a8[0x8];
    float BracketMC_ShaderFX_BackgroundQuad_m_left;   // 0x2b0
    float BracketMC_ShaderFX_BackgroundQuad_m_right;   // 0x2b4
    float BracketMC_ShaderFX_BackgroundQuad_m_top;   // 0x2b8
    float BracketMC_ShaderFX_BackgroundQuad_m_bottom;   // 0x2bc
    float BracketMC_ShaderFX_BackgroundColor_r;   // 0x2c0
    float BracketMC_ShaderFX_BackgroundColor_g;   // 0x2c4
    float BracketMC_ShaderFX_BackgroundColor_b;   // 0x2c8
    float BracketMC_ShaderFX_BackgroundColor_a;   // 0x2cc
    float BracketMC_ShaderFX_ColorMultipliers_r;   // 0x2d0
    float BracketMC_ShaderFX_ColorMultipliers_g;   // 0x2d4
    float BracketMC_ShaderFX_ColorMultipliers_b;   // 0x2d8
    float BracketMC_ShaderFX_ColorMultipliers_a;   // 0x2dc
    float BracketMC_ShaderFX_ColorBrightness;   // 0x2e0
    int BracketMC_ShaderFX_EnabledStates;   // 0x2e4
    void *BracketMC_ShaderFXObjectsA_pBuffer;   // 0x2e8
    unsigned int BracketMC_ShaderFXObjectsA_iAllocSize;   // 0x2f0
    char pad2f4[0x4];
    unsigned int BracketMC_ShaderFXObjectsA_iSize;   // 0x2f8
    char pad2fc[0x4];
    int BracketMC_eHUDColorType;   // 0x300
    int BracketMC_eBackgroundColorType;   // 0x304
    void *OptionalBarMC__Myptr;   // 0x308
    char pad310[0x8];
    bool CurrentLabelText_hasValue;   // 0x318
    char pad319[0x7];
    float fOldPercent;   // 0x320
    unsigned int uiDisplayTime;   // 0x324
    int eHUDMeterType;   // 0x328
    bool bForceVisible;   // 0x32c
    char pad32d[0xb];
    void *MeterBarInternal_mc_pObjectInterface;   // 0x338
    int MeterBarInternal_mc_Type;   // 0x340
    char pad344[0xc];
    unsigned __int64 MeterBarInternal_mc_DataAux;   // 0x350
    void *MeterBarInternal_mc_pFunctionsA_pBuffer;   // 0x358
    unsigned int MeterBarInternal_mc_pFunctionsA_iAllocSize;   // 0x360
    char pad364[0x4];
    unsigned int MeterBarInternal_mc_pFunctionsA_iSize;   // 0x368
    char pad36c[0x4];
    void *MeterBarInternal_mc_pParentDisplayObject;   // 0x370
    float MeterBarInternal_mc_InitialState_OriginalWidth;   // 0x378
    float MeterBarInternal_mc_InitialState_OriginalHeight;   // 0x37c
    char pad380[0x8];
    float MeterBarInternal_mc_ShaderFX_BackgroundQuad_m_left;   // 0x388
    float MeterBarInternal_mc_ShaderFX_BackgroundQuad_m_right;   // 0x38c
    float MeterBarInternal_mc_ShaderFX_BackgroundQuad_m_top;   // 0x390
    float MeterBarInternal_mc_ShaderFX_BackgroundQuad_m_bottom;   // 0x394
    float MeterBarInternal_mc_ShaderFX_BackgroundColor_r;   // 0x398
    float MeterBarInternal_mc_ShaderFX_BackgroundColor_g;   // 0x39c
    float MeterBarInternal_mc_ShaderFX_BackgroundColor_b;   // 0x3a0
    float MeterBarInternal_mc_ShaderFX_BackgroundColor_a;   // 0x3a4
    float MeterBarInternal_mc_ShaderFX_ColorMultipliers_r;   // 0x3a8
    float MeterBarInternal_mc_ShaderFX_ColorMultipliers_g;   // 0x3ac
    float MeterBarInternal_mc_ShaderFX_ColorMultipliers_b;   // 0x3b0
    float MeterBarInternal_mc_ShaderFX_ColorMultipliers_a;   // 0x3b4
    float MeterBarInternal_mc_ShaderFX_ColorBrightness;   // 0x3b8
    int MeterBarInternal_mc_ShaderFX_EnabledStates;   // 0x3bc
    void *MeterBarInternal_mc_ShaderFXObjectsA_pBuffer;   // 0x3c0
    unsigned int MeterBarInternal_mc_ShaderFXObjectsA_iAllocSize;   // 0x3c8
    char pad3cc[0x4];
    unsigned int MeterBarInternal_mc_ShaderFXObjectsA_iSize;   // 0x3d0
    char pad3d4[0x4];
    int MeterBarInternal_mc_eHUDColorType;   // 0x3d8
    int MeterBarInternal_mc_eBackgroundColorType;   // 0x3dc
    void *BarFlashStartSound_pData;   // 0x3e0
    void *BarFlashedBrightSound_pData;   // 0x3e8
    void *BarFlashedDarkSound_pData;   // 0x3f0
    void *pActorValue;   // 0x3f8
    bool MeterBarFlashing;   // 0x400
    char pad401[0x18];
    bool ShowingWideSubtitle_EventDataStruct_OptionalValue_hasValue;   // 0x419
    bool ShowingWideSubtitle_EventDataStruct_EventReceived;   // 0x41a
    char pad41b[0x1];
    unsigned int ShowingWideSubtitle_DataLock_OwningThread;   // 0x41c
    unsigned int ShowingWideSubtitle_DataLock_uiLockCount;   // 0x420
    char pad424[0xc];
    void *ActionPointSegments_mc_pObjectInterface;   // 0x430
    int ActionPointSegments_mc_Type;   // 0x438
    char pad43c[0xc];
    unsigned __int64 ActionPointSegments_mc_DataAux;   // 0x448
    void *ActionPointSegments_mc_pFunctionsA_pBuffer;   // 0x450
    unsigned int ActionPointSegments_mc_pFunctionsA_iAllocSize;   // 0x458
    char pad45c[0x4];
    unsigned int ActionPointSegments_mc_pFunctionsA_iSize;   // 0x460
    char pad464[0x4];
    void *ActionPointSegments_mc_pParentDisplayObject;   // 0x468
    float ActionPointSegments_mc_InitialState_OriginalWidth;   // 0x470
    float ActionPointSegments_mc_InitialState_OriginalHeight;   // 0x474
    char pad478[0x8];
    float ActionPointSegments_mc_ShaderFX_BackgroundQuad_m_left;   // 0x480
    float ActionPointSegments_mc_ShaderFX_BackgroundQuad_m_right;   // 0x484
    float ActionPointSegments_mc_ShaderFX_BackgroundQuad_m_top;   // 0x488
    float ActionPointSegments_mc_ShaderFX_BackgroundQuad_m_bottom;   // 0x48c
    float ActionPointSegments_mc_ShaderFX_BackgroundColor_r;   // 0x490
    float ActionPointSegments_mc_ShaderFX_BackgroundColor_g;   // 0x494
    float ActionPointSegments_mc_ShaderFX_BackgroundColor_b;   // 0x498
    float ActionPointSegments_mc_ShaderFX_BackgroundColor_a;   // 0x49c
    float ActionPointSegments_mc_ShaderFX_ColorMultipliers_r;   // 0x4a0
    float ActionPointSegments_mc_ShaderFX_ColorMultipliers_g;   // 0x4a4
    float ActionPointSegments_mc_ShaderFX_ColorMultipliers_b;   // 0x4a8
    float ActionPointSegments_mc_ShaderFX_ColorMultipliers_a;   // 0x4ac
    float ActionPointSegments_mc_ShaderFX_ColorBrightness;   // 0x4b0
    int ActionPointSegments_mc_ShaderFX_EnabledStates;   // 0x4b4
    void *ActionPointSegments_mc_ShaderFXObjectsA_pBuffer;   // 0x4b8
    unsigned int ActionPointSegments_mc_ShaderFXObjectsA_iAllocSize;   // 0x4c0
    char pad4c4[0x4];
    unsigned int ActionPointSegments_mc_ShaderFXObjectsA_iSize;   // 0x4c8
    char pad4cc[0x4];
    int ActionPointSegments_mc_eHUDColorType;   // 0x4d0
    int ActionPointSegments_mc_eBackgroundColorType;   // 0x4d4
    bool SuppressLowAPSoundEffect;   // 0x4d8
    char pad4d9[0x7];
};
}
