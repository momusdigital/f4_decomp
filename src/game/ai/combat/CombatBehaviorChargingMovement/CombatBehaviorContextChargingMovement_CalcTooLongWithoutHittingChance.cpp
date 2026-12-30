#include "f4_common.h"
#include "Setting.h"

class GameSettingCollection;
extern SettingT<GameSettingCollection> fCombatChargingGoCloseIfNotHittingTime;

class CombatBehaviorContextChargingMovement
{
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48;
    float timeWithoutHit;   // 0x50
    bool bKeepTryingToFlipThrow;
    float CalcGoCloseChance() const;
};

// src: reasoned name (the chance of the combat behavior tree node "Charging Close Movement (Too Long Without Hitting Target)"; reads fCombatChargingGoCloseIfNotHittingTime)
float CombatBehaviorContextChargingMovement::CalcGoCloseChance() const
{
    if (bKeepTryingToFlipThrow || fCombatChargingGoCloseIfNotHittingTime.Float() > timeWithoutHit)
        return 0.0f;
    return 1.0f;
}
