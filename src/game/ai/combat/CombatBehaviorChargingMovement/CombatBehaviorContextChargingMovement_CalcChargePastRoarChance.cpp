#include "f4_common.h"
#include "Setting.h"

class GameSettingCollection;
extern SettingT<GameSettingCollection> fCombatChargingChargePastRoarChance;
extern float AITimer_fTimer;   // the present time

class CombatBehaviorContextChargingMovement
{
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    float roarAllowedTime;   // 0x40
    float CalcRoarChance() const;
};

// src: reasoned name (the chance of the combat behavior tree node "Potential Roar (Before Charge)"; reads fCombatChargingChargePastRoarChance)
float CombatBehaviorContextChargingMovement::CalcRoarChance() const
{
    if (!(roarAllowedTime - AITimer_fTimer > 0.0f))
        return fCombatChargingChargePastRoarChance.Float();
    return 0.0f;
}
