// Functions of game/ai/PlayerCharacter in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <math.h>
#include "NiAVObject.h"

// @f4 0x140eb0b60  game/ai/PlayerCharacter.cpp:10393
namespace ns_PlayerCharacter_PlayImpactBasedHitShader {
class TESImageSpaceModifier;
class ImageSpaceModifierInstanceForm;

struct __declspec(align(16)) NiPoint3A
{
    __m128 m128;

    NiPoint3A operator-(const NiPoint3A& arRhs) const
    {
        NiPoint3A kRes;
        kRes.m128 = _mm_sub_ps(m128, arRhs.m128);
        return kRes;
    }

    float Length() const
    {
        float fx = m128.m128_f32[0];
        float fy = m128.m128_f32[1];
        float fz = m128.m128_f32[2];
        return sqrtf(fx * fx + fy * fy + fz * fz);
    }
};

struct Block64
{
    uint64_t q0;
    uint64_t q1;
    uint64_t q2;
    uint64_t q3;
    uint64_t q4;
    uint64_t q5;
    uint64_t q6;
    uint64_t q7;
};

struct TESObjectREFRVtable
{
    void* apFuncs[140];
    NiAVObject* (*Get3D)(const class TESObjectREFR*);
};

class TESObjectREFR
{
public:
    NiAVObject* Get3D() const { return pVtable->Get3D(this); }

    TESObjectREFRVtable* pVtable;
    uint64_t q08;
    uint64_t q10;
    uint64_t q18;
    uint64_t q20;
    uint64_t q28;
    uint64_t q30;
    uint64_t q38;
    Block64 b40;
    Block64 b80;
    float fAngleX;
    float fAngleY;
    float fAngleZ;
    uint32_t uiPadCC;
    NiPoint3A kLocation;
};

class PlayerCharacter : public TESObjectREFR
{
public:
    void PlayImpactBasedHitShader(TESObjectREFR* apRef);
};

struct CameraStateGlobal
{
    Block64 b00;
    int32_t iCameraMode;
};

extern CameraStateGlobal* BSTSingletonSDMBase_pinstanceS_VATS;

namespace GamePlayFormulas
{
    float CalcImpactShaderAmount(float afDistance);
}

class TESImageSpaceModifier
{
public:
    static TESImageSpaceModifier* GetGetHit();
};

class ImageSpaceModifierInstanceForm
{
public:
    static ImageSpaceModifierInstanceForm* Trigger(TESImageSpaceModifier* apMod, float afStrength, NiAVObject* apTarget);
};

// src: PC_PDB_2019 0x140eb0b60
void PlayerCharacter::PlayImpactBasedHitShader(TESObjectREFR* apRef)
{
    if (apRef && apRef->Get3D())
    {
        float fAmount = GamePlayFormulas::CalcImpactShaderAmount((apRef->kLocation - kLocation).Length());
        if (fAmount > 0.0f && BSTSingletonSDMBase_pinstanceS_VATS->iCameraMode == 0)
        {
            NiAVObject* pTarget = apRef->Get3D();
            ImageSpaceModifierInstanceForm::Trigger(TESImageSpaceModifier::GetGetHit(), fAmount, pTarget);
        }
    }
}
}   // namespace ns_PlayerCharacter_PlayImpactBasedHitShader
