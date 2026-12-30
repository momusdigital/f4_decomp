#pragma once
// The members of HUDLocationText by offset, its base classes' and nested members' included (src: PDB 1.10.155). For code that only has the address
// of an object: it says which member is meant, and leaves the class itself to the headers that define it.
namespace fields {
struct HUDLocationText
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
    char padf3[0x5];
    float LocationTextDisplayTimer_TimeRemaining;   // 0xf8
    float LocationTextDisplayTimer_CountdownDuration;   // 0xfc
    bool LocationTextDisplayTimer_IsActive;   // 0x100
    char pad101[0x7];
    void *MostRecentLocationText_pData;   // 0x108
    void *ThrottleA_pHead;   // 0x110
    void *ThrottleA_ppTail;   // 0x118
    void *ThrottleA_pCurr;   // 0x120
    void *ThrottleA_pAvail;   // 0x128
    void *ThrottleA_pCurrAddPos;   // 0x130
    void *ThrottleA_pCurrHeadPos;   // 0x138
    unsigned int ThrottleA_Size;   // 0x140
    char pad144[0x4];
};
}
