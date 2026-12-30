#include "f4_common.h"
#include "Setting.h"

class GameSettingCollection;
extern SettingT<GameSettingCollection> fCombatChargingAllowDisengageDelay;
extern float AITimer_fTimer;   // the present time

class CombatBehaviorContextChargingMovement
{
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    float AllowChargeRoar_fTimeStamp;
    float disengageAllowedTime;   // 0x44
    void DelayDisengage();
};

// src: reasoned name (starts the wait given by the setting fCombatChargingAllowDisengageDelay)
void CombatBehaviorContextChargingMovement::DelayDisengage()
{
    disengageAllowedTime = fCombatChargingAllowDisengageDelay.Float() + AITimer_fTimer;
}
