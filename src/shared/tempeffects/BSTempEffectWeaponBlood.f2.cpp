// Functions of shared/tempeffects/BSTempEffectWeaponBlood in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "types/TESObjectCELL.h"
#include "NiAVObject.h"
#include "types/BSTempEffectWeaponBlood.h"

// @f4 0x1407392b0  shared/tempeffects/BSTempEffectWeaponBlood.cpp:133
namespace ns_BSTempEffectWeaponBlood_SetBlood {
extern const float real_3f800000;
extern const float fWeaponBloodLifetime_uValue_str;
extern const float fWeaponBloodFalloffThreshold_uValue_str;
extern const float fWeaponBloodAlphaToRGBScale_uValue_str;

struct FadeTarget;
void BSShaderUtil_SetWeaponBloodAmount(FadeTarget* target, float value);
void BSEffectShader_SetBloodParams(float a, float b);

struct BSTempEffectWeaponBlood {
    void BSTempEffectWeaponBlood_SetBlood(float value, bool force);

    uint8_t unk00[0x10];
    float fLifetime;
    uint8_t unk14[0xc];
    float fAge;
    uint8_t unk24[0xc];
    FadeTarget* spWeapon;
    float fBloodAmount;
};

// Sets the fade amount (clamped to 0..1).
void BSTempEffectWeaponBlood::BSTempEffectWeaponBlood_SetBlood(float afStrength, bool abResetLifetime) {
    if (afStrength > real_3f800000) {
        afStrength = real_3f800000;
    } else if (!(afStrength >= 0.0f)) {
        afStrength = 0.0f;
    }
    if (abResetLifetime || afStrength < fBloodAmount) {
        fBloodAmount = afStrength;
        BSShaderUtil_SetWeaponBloodAmount(spWeapon, afStrength);
    }
    BSEffectShader_SetBloodParams(fWeaponBloodFalloffThreshold_uValue_str, fWeaponBloodAlphaToRGBScale_uValue_str);
    if (abResetLifetime) {
        fLifetime = fWeaponBloodLifetime_uValue_str + fAge;
    }
}
}   // namespace ns_BSTempEffectWeaponBlood_SetBlood

// @f4 0x140739330  shared/tempeffects/BSTempEffectWeaponBlood.cpp:150
namespace ns_BSTempEffectWeaponBlood_AddBlood {
extern "C" void BSShaderUtil_SetWeaponBloodAmount(void* self, float amount);
extern "C" void BSEffectShader_SetBloodParams(float a, float b);
extern "C" float real_3f800000;
extern "C" float fWeaponBloodAlphaToRGBScale_uValue_str;
extern "C" float fWeaponBloodFalloffThreshold_uValue_str;
extern "C" float fWeaponBloodLifetime_uValue_str;


extern "C" void BSTempEffectWeaponBlood_AddBlood(BSTempEffectWeaponBlood* self, float afAmount)
{
    float v = afAmount + self->fBloodAmount;
    float one = real_3f800000;
    if (v > one) {
        v = one;
    } else if (v < 0.0f) {
        v = 0.0f;
    }
    self->fBloodAmount = v;
    BSShaderUtil_SetWeaponBloodAmount(self->spWeapon, v);
    BSEffectShader_SetBloodParams(fWeaponBloodFalloffThreshold_uValue_str, fWeaponBloodAlphaToRGBScale_uValue_str);
    self->fLifetime = fWeaponBloodLifetime_uValue_str + self->fAge;
}
}   // namespace ns_BSTempEffectWeaponBlood_AddBlood

// @f4 0x140739410  shared/tempeffects/BSTempEffectWeaponBlood.cpp:161
namespace ns_BSTempEffectWeaponBlood_Update {
extern const float real_3f800000;
extern unsigned char BSTempEffectWeaponBlood_EffectMap_at_8[];
extern unsigned __int64 BSTempEffectWeaponBlood_EffectMap_pTable;
extern float fWeaponBloodFadeDuration_uValue_str;
extern float fWeaponBloodFalloffThreshold_uValue_str;
extern float fWeaponBloodAlphaToRGBScale_uValue_str;

extern char BSTempEffect_Update(void* pEffect, float fDelta);
extern void BSEffectShader_SetBloodParams(float fFalloff, float fScale);
extern void BSCRC32_GenerateCRC_uint64(unsigned int* pCRC, unsigned __int64 key, int iZero);
extern void BSShaderUtil_SetWeaponBloodAmount(void* pWeapon, float fAmount);
extern void BSTScatterTableKernel_ConditionalRemoveAt_BSTempEffectWeaponBlood(unsigned char* pTable, unsigned __int64 pData, unsigned int uCRC, void** ppKey, void* pFunctor);

struct NiObjectBase {
    void* pVftable;
    unsigned int nRefCount;
    unsigned int nReserved;
};

struct BSTempEffect {
    NiObjectBase base;
    float fLifetime;          // 0x10
    TESObjectCELL* pCell;              // 0x18
    float fAge;               // 0x20
    bool bInitialized;        // 0x24
    unsigned char pad1[3];
    unsigned int uiEffectID;  // 0x28
    unsigned int pad2;        // 0x2c
};


// BSTempEffectWeaponBlood::Update  // src: PDB 1.10.155
char BSTempEffectWeaponBlood_Update(BSTempEffectWeaponBlood* pThis, float afTimeDelta)
{
    char bResult = BSTempEffect_Update(pThis, afTimeDelta);
    BSEffectShader_SetBloodParams(fWeaponBloodFalloffThreshold_uValue_str, fWeaponBloodAlphaToRGBScale_uValue_str);

    if (!bResult) {
        float fDiff = pThis->fAge - pThis->fLifetime;
        float fFade = fWeaponBloodFadeDuration_uValue_str;
        if (fDiff <= fFade) {
            float fAlpha = (fFade - fDiff) / fFade;
            float fBound = real_3f800000;
            if (fAlpha > fBound || (fBound = 0.0f, fAlpha < fBound))
                fAlpha = fBound;

            if (fAlpha < pThis->fBloodAmount) {
                void* pWeapon = pThis->spWeapon;
                pThis->fBloodAmount = fAlpha;
                BSShaderUtil_SetWeaponBloodAmount(pWeapon, fAlpha);
            }

            BSEffectShader_SetBloodParams(fWeaponBloodFalloffThreshold_uValue_str, fWeaponBloodAlphaToRGBScale_uValue_str);
            return 1;
        }

        void* arKey = pThis->spWeapon;
        unsigned int aiCRC;
        BSCRC32_GenerateCRC_uint64(&aiCRC, (unsigned __int64)arKey, 0);

        char arFunctor;
        BSTScatterTableKernel_ConditionalRemoveAt_BSTempEffectWeaponBlood(BSTempEffectWeaponBlood_EffectMap_at_8, BSTempEffectWeaponBlood_EffectMap_pTable, aiCRC, &arKey, &arFunctor);
    }

    return bResult;
}
}   // namespace ns_BSTempEffectWeaponBlood_Update
