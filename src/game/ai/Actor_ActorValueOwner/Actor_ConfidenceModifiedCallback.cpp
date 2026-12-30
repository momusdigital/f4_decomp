#include "f4_common.h"
#include "types/CombatState.h"

class CombatController
{
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38, unk40;
    CombatState* ratings;     // 0x48
};

#include "Actor.h"

class ActorValueInfo;

// Actor value callback: stores the new value in the combat data of an actor that is in combat.
void Actor_ConfidenceModifiedCallback(Actor* apActor, const ActorValueInfo&, float afOriginalValue, float afDelta)
{
    if (apActor && afDelta != 0.0f && apActor->pCombatController)
    {
        CombatState* ratings = apActor->pCombatController->ratings;
        ratings->cStartingConfidence = ratings->cCurrentConfidence = static_cast<uint8_t>(afOriginalValue + afDelta);
    }
}
