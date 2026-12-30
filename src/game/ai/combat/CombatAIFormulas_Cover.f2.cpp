// Functions of game/ai/combat/CombatAIFormulas_Cover in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <xmmintrin.h>
#include "types/CombatInventory.h"
#include "types/CombatController.h"
#include "shared/CombatRange.h"
#include "Actor.h"
#include "AITimeStamp.h"
#include "types/CombatState.h"

// @f4 0x14123cc10  game/ai/combat/CombatAIFormulas_Cover.cpp:84
extern const float fCombatCoverActiveRangeMultMax_uValue_str;
extern const float fCombatCoverActiveRangeOffsetMax_uValue_str;
extern const float fCombatCoverActiveRangeMultMin_uValue_str;
extern const float fCombatCoverActiveRangeOffsetMin_uValue_str;
extern const float fCombatCoverMinimumActiveRange_uValue_str;





void CombatAIFormulas_CalcActiveOptimalRanges(Actor* source, void* context, CombatRange* values);

// Maps the source's two values to a range: the upper end is clamped to [0, limit], the lower end to [minimum, upper].
void CombatAIFormulas_CalcActiveCoverRanges(Actor* source, void* arTargetLocation, CombatRange& arCoverRange)
{
    if (source->pCombatController) {
        CombatRange values = {0.0f, 0.0f};
        CombatAIFormulas_CalcActiveOptimalRanges(source, arTargetLocation, &values);
        float limit = source->pCombatController->pCombatInventory->fMaxRange;
        float upper = values.fMaxRange * fCombatCoverActiveRangeMultMax_uValue_str + fCombatCoverActiveRangeOffsetMax_uValue_str;
        upper = upper > 0.0f ? upper : 0.0f;
        upper = upper < limit ? upper : limit;
        arCoverRange.fMaxRange = upper;
        float lower = values.fMinRange * fCombatCoverActiveRangeMultMin_uValue_str + fCombatCoverActiveRangeOffsetMin_uValue_str;
        lower = lower > fCombatCoverMinimumActiveRange_uValue_str ? lower : fCombatCoverMinimumActiveRange_uValue_str;
        lower = lower < upper ? lower : upper;
        arCoverRange.fMinRange = lower;
    }
}

// @f4 0x14123cea0  game/ai/combat/CombatAIFormulas_Cover.cpp:167
// Computes a value from CombatAIFormulas_CalcDefensiveMultOffset, reshapes it with CombatAIFormulas_Interpolate_3 and three settings, and scales it down when
// the linked record's timestamp (+0x328 -> +0x48 -> +0x5c) is more recent than a settings window. Real name unknown.

extern float fCombatCoverBlindFireChanceMin_uValue_str;   // setting
extern float fCombatCoverBlindFireChanceMid_uValue_str;   // setting
extern float fCombatCoverBlindFireChanceMax_uValue_str;   // setting
extern float fCombatCoverBlindFireChanceBonusLastAttackedTime_uValue_str;   // recent window
extern float fCombatCoverBlindFireChanceBonusMult_uValue_str;   // recent multiplier
extern float AITimer_fTimer;   // current game time



struct TimedLink
{
    char unk00[0x48];
    CombatState* record;  // 48
};

float CombatAIFormulas_Interpolate_3(float value, float a, float b, float c);

struct Scored
{
    float CombatAIFormulas_CalcDefensiveMultOffset();
    float CombatAIFormulas_CalcCoverBlindFireChance();

    char unk000[0x328];
    TimedLink* link;      // 328
};

float Scored::CombatAIFormulas_CalcCoverBlindFireChance()
{
    float result = CombatAIFormulas_Interpolate_3(CombatAIFormulas_CalcDefensiveMultOffset(), fCombatCoverBlindFireChanceMin_uValue_str, fCombatCoverBlindFireChanceMid_uValue_str, fCombatCoverBlindFireChanceMax_uValue_str);
    if (link) {
        AITimeStamp stamp = link->record->fLastAttackedTimeStamp;
        if (AITimer_fTimer - stamp.fTimeStamp < fCombatCoverBlindFireChanceBonusLastAttackedTime_uValue_str)
            result *= fCombatCoverBlindFireChanceBonusMult_uValue_str;
    }
    return result;
}
