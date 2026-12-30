// Functions of shared/formulas/GamePlayFormulas in the original source (src: PDB 1.10.155).
#include "f4_common.h"

// @f4 0x140663c30  shared/formulas/GamePlayFormulas.cpp:658
namespace ns_GamePlayFormulas_GetActorWalkSpeed {
class ActorValueOwner
{
 public:
    virtual ~ActorValueOwner();
    virtual float GetActorValue(void* value) const;
};

class ActorValueInfo;
class ActorValue
{
 public:
    unsigned char pad00[0x238];
    ActorValueInfo* value;
};

ActorValue& BSTSingletonImplicit_ActorValue_QInstance(void);

extern const float fMoveWeightMax_uValue_str;
extern const float fMoveCharWalkBase_uValue_str;
extern const float fMoveWeightMin_uValue_str;
extern const float real_3f800000;
extern const float fMoveEncumEffect_uValue_str;
extern const float real_3c23d70a;

class GamePlayFormulas
{
 public:
    static float GetActorWalkSpeed(ActorValueOwner* apActor, float afEquippedWeight, bool abSneaking);
};

// src: PC_PDB_2019 0x140663c30
float GamePlayFormulas::GetActorWalkSpeed(ActorValueOwner* apActor, float afEquippedWeight, bool abSneaking)
{
    float maxWeight = fMoveWeightMax_uValue_str;
    float speed = fMoveCharWalkBase_uValue_str;
    float weight = afEquippedWeight;

    if (weight > maxWeight)
        weight = maxWeight;

    float range = maxWeight - fMoveWeightMin_uValue_str;
    float ratio = (fMoveWeightMin_uValue_str + weight) / range;
    speed *= real_3f800000 - ratio * fMoveEncumEffect_uValue_str;

    ActorValue& actorValue = BSTSingletonImplicit_ActorValue_QInstance();
    float value = apActor->GetActorValue(actorValue.value);
    value *= real_3c23d70a;

    if (value > 0.0f)
        speed *= value;

    if (speed < 0.0f)
        return 0.0f;

    return speed;
}
}   // namespace ns_GamePlayFormulas_GetActorWalkSpeed

// @f4 0x140663f00  shared/formulas/GamePlayFormulas.cpp:1029
extern float fEnchantmentPointsMult_uValue_str;
extern float fEnchantmentEffectPointsMult_uValue_str;

float GamePlayFormulas_CalculateEnchantmentCost(float first, float second, float third)
{
    if (first == 0.0f)
        return 0.0f;
    return fEnchantmentPointsMult_uValue_str * second + first + fEnchantmentEffectPointsMult_uValue_str * third;
}

// @f4 0x140664840  shared/formulas/GamePlayFormulas.cpp:1330
// addr: 0x140664840
// src: public symbols, PC_PDB_2019 0x140664840 GamePlayFormulas::GetHackingWordCount
extern uint32_t iHackingMaxWords_uValue_str;   // max hacking words setting
extern uint32_t iHackingMinWords_uValue_str;   // min hacking words setting

uint32_t GamePlayFormulas_GetHackingWordCount(float afPlayerIntelligence) {
    uint32_t maxWords = iHackingMaxWords_uValue_str;
    uint32_t minWords = iHackingMinWords_uValue_str;
    if (maxWords > 20) maxWords = 20;
    if (maxWords < minWords) minWords = maxWords;
    float lo = afPlayerIntelligence > 1.0f ? afPlayerIntelligence : 1.0f;
    float intel = lo < 10.0f ? lo : 10.0f;
    float t = (1.0f - (intel - 1.0f) * 0.11111111f) * (float)(maxWords - minWords);
    int whole = (int)t;
    float rounded = (float)(whole + ((t - (float)whole) >= 0.5f));
    return (uint32_t)rounded + minWords;
}

// @f4 0x140664b80  shared/formulas/GamePlayFormulas.cpp:1077
namespace ns_GamePlayFormulas_GetExperienceReward {
extern "C" void* BSTSingletonImplicit_ActorValue_QInstance();

extern "C" float real_3f800000;
extern "C" uint8_t lambda_1472f570_operator_call_helper[];

struct Cls {
    uint8_t unk00[8];
    float unk08;
};

extern "C" float GamePlayFormulas_GetExperienceReward(int aeActivity, int aeDifficulty, float afXPBase)
{
    float xmm7 = 0.0f;
    float xmm8 = afXPBase;
    if (xmm8 < xmm7) {
        Cls* p = *reinterpret_cast<Cls**>(
            lambda_1472f570_operator_call_helper + static_cast<int64_t>(aeActivity) * 8 + 0x372d270);
        if (p != nullptr) {
            xmm8 = p->unk08;
        }
    }
    void* instance = BSTSingletonImplicit_ActorValue_QInstance();
    float xmm6 = real_3f800000;
    void* rbx = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(instance) + 0xd0);
    void* instance2 = BSTSingletonImplicit_ActorValue_QInstance();
    if (rbx == *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(instance2) + 0xd8)) {
        Cls* p = *reinterpret_cast<Cls**>(
            lambda_1472f570_operator_call_helper + static_cast<int64_t>(aeDifficulty) * 8 + 0x3729f50);
        xmm6 = p->unk08;
    } else {
        void* instance3 = BSTSingletonImplicit_ActorValue_QInstance();
        if (rbx == *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(instance3) + 0xd0)) {
            Cls* p = *reinterpret_cast<Cls**>(
                lambda_1472f570_operator_call_helper + static_cast<int64_t>(aeDifficulty) * 8 + 0x3729f88);
            xmm6 = p->unk08;
        }
    }
    xmm6 = xmm6 * xmm8;
    if (xmm6 < xmm7) {
        return xmm7;
    }
    return xmm6;
}
}   // namespace ns_GamePlayFormulas_GetExperienceReward

// @f4 0x140664d40  shared/formulas/GamePlayFormulas.cpp:1271
namespace ns_GamePlayFormulas_GetDifficultyEffectMultipliers {
struct Item8 {
    uint8_t unk00[8];
    float val8;
};

extern "C" float real_3f800000;
extern "C" Item8* pDiffMultEffectMagnitude[];
extern "C" Item8* pDiffMultEffectDuration[];

// src: PC_PDB_2019 0x140664d40
void target(int32_t aDifficulty, bool aHostile, float* arfMagnitudeMult, float* arfDurationMult) {
    float one = real_3f800000;
    float val82 = pDiffMultEffectMagnitude[aDifficulty]->val8;
    *arfMagnitudeMult = (aHostile && val82 != 0.0f) ? (one / val82) : val82;
    float val83 = pDiffMultEffectDuration[aDifficulty]->val8;
    *arfDurationMult = (aHostile && val83 != 0.0f) ? (one / val83) : val83;
}
}   // namespace ns_GamePlayFormulas_GetDifficultyEffectMultipliers
