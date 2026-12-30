#include "f4_common.h"
#include "Actor.h"
#include "NiRefObject.h"
#include "NiPointer.h"
#include "shared/CombatBlackboardKey.h"

enum COMBAT_STANCE
{
    COMBAT_STANCE_NONE = 0,
    COMBAT_STANCE_NORMAL = 1,
    COMBAT_STANCE_CROUCH = 2,
    COMBAT_STANCE_COVER = 3,
    COMBAT_STANCE_IDLE = 4,
    COMBAT_STANCE_COVER_IDLE = 5
};

enum ACTOR_STANCE
{
    STANCE_NONE = 0,
    STANCE_SNEAKING = 1,
    STANCE_COVER_VERY_LOW = 2,
    STANCE_COVER_LOW = 3,
    STANCE_COVER_MID = 4,
    STANCE_COVER_HIGH = 5
};

class CombatCoverLocation : public NiRefObject
{
public:
    uintptr_t unk10;
    uintptr_t unk18;
    uintptr_t unk20;
    uintptr_t unk28;
    uintptr_t unk30;
    uintptr_t unk38;
    uintptr_t unk40;
    uintptr_t unk48;
    uintptr_t unk50;
    uintptr_t unk58;
    uintptr_t unk60;
    uintptr_t unk68;
    uintptr_t unk70;
    uintptr_t unk78;
    uintptr_t unk80;
    uintptr_t unk88;
    uintptr_t unk90;
    uintptr_t unk98;
    uintptr_t unkA0;
    ACTOR_STANCE eActorStance;
    unsigned int uiFlags;
};



class CombatBlackboard
{
public:
    template <class T>
    __declspec(noalias) bool Get(const CombatBlackboardKey<T>& arKey, T& arValue) const; // Q14: match LTCG interprocedural non-escape of spcoverLocation

    template <class T>
    void Remove(const CombatBlackboardKey<T>& arKey);
};

class CombatController
{
public:
    void ForceStance(COMBAT_STANCE aeStance);

    uintptr_t unk00;
    uintptr_t unk08;
    uintptr_t unk10;
    uintptr_t unk18;
    uintptr_t unk20;
    uintptr_t unk28;
    uintptr_t unk30;
    uintptr_t unk38;
    uintptr_t unk40;
    uintptr_t unk48;
    uintptr_t unk50;
    CombatBlackboard* pCombatBlackboard;
    uintptr_t unk60;
    uintptr_t unk68;
    unsigned int hLastTarget_iBits;
    COMBAT_STANCE eCurrentStance;
};

extern CombatBlackboardKey<NiPointer<CombatCoverLocation> > CombatCurrentCoverLocationKey;
bool CombatController_ChangeStance(CombatController* apController, COMBAT_STANCE aeStance);
bool Actor_ExitCover(Actor* apActor);

namespace CombatCoverActorUtilities
{
// src: PC_PDB_2019 0x141010fa0
void ExitCoverLocation(Actor* apActor)
{
    CombatController* pCombatController = apActor->pCombatController;
    NiPointer<CombatCoverLocation> spcoverLocation;
    if (pCombatController && (pCombatController->eCurrentStance == COMBAT_STANCE_COVER ||
                              pCombatController->eCurrentStance == COMBAT_STANCE_COVER_IDLE))
    {
        if (pCombatController->pCombatBlackboard->Get(CombatCurrentCoverLocationKey, spcoverLocation))
        {
            spcoverLocation->uiFlags &= ~0x2000u;
            pCombatController->pCombatBlackboard->Remove(CombatCurrentCoverLocationKey);
            pCombatController->ForceStance(COMBAT_STANCE_NORMAL);
            *reinterpret_cast<unsigned int*>(apActor->m_uFlags) &= ~0x10u;

            ACTOR_STANCE eStance = spcoverLocation->eActorStance;
            if (eStance >= STANCE_COVER_VERY_LOW && eStance <= STANCE_COVER_HIGH)
            {
                Actor_ExitCover(apActor);
                apActor->uiFlags &= ~0x100000u;
            }
            else if (eStance == STANCE_SNEAKING && apActor->nStance == STANCE_SNEAKING)
            {
                pCombatController->ForceStance(COMBAT_STANCE_CROUCH);
                CombatController_ChangeStance(pCombatController, COMBAT_STANCE_NORMAL);
            }
        }
    }
}
}
