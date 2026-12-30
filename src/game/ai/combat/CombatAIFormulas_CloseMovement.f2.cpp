// Functions of game/ai/combat/CombatAIFormulas_CloseMovement in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <xmmintrin.h>
#include "types/CombatAIFormulas.h"

// @f4 0x14123c2e0  game/ai/combat/CombatAIFormulas_CloseMovement.cpp:153
class TESCombatStyle {
public:
    char pad[0x7c];
    float fAngleFactor;
};

class Actor {
public:
    TESCombatStyle* GetCombatStyle() const;
    char pad[0xd0];
    __m128 location;
};

namespace BSRandom {
    float Float(float arMin, float arMax);
}

float LerpByFactor(float aflValue, float aflMin, float aflMax);
float Actor_GetWidth(Actor* apActor);

extern const float fCombatCircleAngleMax_uValue_str;
extern const float fCombatCircleAngleMin_uValue_str;
extern const float fCombatCircleAnglePlayerMult_uValue_str;
extern const float fCombatCircleMinDistance_uValue_str;
extern const float fCombatCircleMinDistanceWidthMult_uValue_str;
extern Actor* TESObjectREFR_pPlayerRefr;
extern const __m128 DirectX_g_XMInfinity;
extern const float RAD_TO_DEG_CombatAIFormulas_CloseMovement;
extern const float DEG_1_CombatAIFormulas_CloseMovement;


// src: PC_PDB_2019 0x14123c2e0
float CombatAIFormulas::CalcCircleAngle(Actor* apActor, Actor* apTarget)
{
    TESCombatStyle* pCombatStyle = apActor->GetCombatStyle();
    float fRandomLimit = LerpByFactor(pCombatStyle->fAngleFactor, fCombatCircleAngleMin_uValue_str, fCombatCircleAngleMax_uValue_str);
    float fRandomAngle = BSRandom::Float(fCombatCircleAngleMin_uValue_str, fRandomLimit);
    if (apTarget && apTarget == TESObjectREFR_pPlayerRefr)
        fRandomAngle *= fCombatCircleAnglePlayerMult_uValue_str;
    float fMinWidth = fCombatCircleMinDistance_uValue_str;
    float fWidthScale = fCombatCircleMinDistanceWidthMult_uValue_str;

    float fWidth = Actor_GetWidth(apActor) * fWidthScale;
    float fClampedWidth = (fWidth > fMinWidth) ? fWidth : fMinWidth;

    __m128 posA = _mm_load_ps(reinterpret_cast<const float*>(&apActor->location));
    __m128 posB = _mm_load_ps(reinterpret_cast<const float*>(&apTarget->location));
    __m128 delta = _mm_sub_ps(posA, posB);
    __m128 sq = _mm_mul_ps(delta, delta);
    __m128 sh = _mm_shuffle_ps(sq, sq, 0x66);
    sq = _mm_add_ss(sq, sh);
    sh = _mm_shuffle_ps(sh, sh, 0x55);
    sq = _mm_add_ss(sq, sh);
    __m128 distance = _mm_sqrt_ps(_mm_shuffle_ps(sq, sq, 0));
    __m128 limited = _mm_and_ps(_mm_cmpneq_ps(DirectX_g_XMInfinity, distance), distance);
    float fAngle = fClampedWidth / _mm_cvtss_f32(limited);
    fAngle *= RAD_TO_DEG_CombatAIFormulas_CloseMovement;
    fAngle = (fAngle > fRandomAngle) ? fAngle : fRandomAngle;
    float fMaxAngle = fCombatCircleAngleMax_uValue_str;
    fAngle = (fAngle < fMaxAngle) ? fAngle : fMaxAngle;
    return DEG_1_CombatAIFormulas_CloseMovement * fAngle;
}
