#include "f4_common.h"
#include "Actor.h"
#include "types/CombatState.h"
#include "types/CombatController.h"



class PlayerCharacter : public Actor
{
public:
    uint8_t unk490[0x720 - 0x490];
    NiPoint3 BulletAutoAim;   // +0x720
};

class CombatPositionMap
{
protected:
    bool CalculateLOFLocation(Actor* apActor, NiPoint3& arLOFLocation) const;
};

extern Actor* TESObjectREFR_pPlayerRefr;
extern PlayerCharacter* pPlayer_2;

// src: PC_PDB_2019 0x1408c19b0
bool CombatPositionMap::CalculateLOFLocation(Actor* apActor, NiPoint3& arLOFLocation) const
{
    bool found = true;
    if (apActor == TESObjectREFR_pPlayerRefr && static_cast<int>(apActor->nWeaponState) >= 3)
    {
        arLOFLocation = pPlayer_2->BulletAutoAim;
    }
    else if (!apActor->pCombatController ||
             !apActor->pCombatController->pCombatState->GetTargetLastVisibleLocation(arLOFLocation))
    {
        found = false;
    }
    return found;
}
