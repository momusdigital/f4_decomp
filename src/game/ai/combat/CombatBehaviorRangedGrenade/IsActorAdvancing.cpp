#include "f4_common.h"
#include "Actor.h"
#include "Setting.h"
#include "types/CombatInventory.h"

extern SettingT<GameSettingCollection> fCombatRangedGrenadeThrowMinimumRange;


class CombatController
{
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48;
    CombatInventory* ranges;   // 0x50
};

bool IsActorAdvancing(Actor* apActor)
{
    const CombatInventory* const ranges = apActor->pCombatController->ranges;
    const float minimumRange = fCombatRangedGrenadeThrowMinimumRange.Float();
    const float range = ranges->fMaximumOffensiveRange > minimumRange ? ranges->fMaximumOffensiveRange : minimumRange;
    return !(range >= ranges->fEffectiveDistanceMin);
}
