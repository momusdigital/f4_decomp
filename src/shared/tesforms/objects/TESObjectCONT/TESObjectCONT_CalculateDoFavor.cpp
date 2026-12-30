#include "f4_common.h"
#include "Actor.h"
#include "types/BGSDialogueBranch.h"
#include "types/REFR_LOCK.h"
#include "TESObjectREFR.h"

class AIProcess;
enum COMMAND_REFUSAL_TYPE {};
enum DIALOGUE_SUBTYPE {};
enum DIALOGUE_TYPE {};
class TESObjectCONT;
class AIProcess {
public:
    void SetPCapLineFired(bool);
    bool ProcessGreet(::Actor *, ::DIALOGUE_TYPE, ::DIALOGUE_SUBTYPE, ::TESObjectREFR *, ::BGSDialogueBranch *, bool, bool, bool, bool);
};
class TESObjectCONT {
public:
    virtual ::COMMAND_REFUSAL_TYPE CalculateDoFavor(::Actor * apActor, bool abOwned, ::TESObjectREFR * apItemActivated, float afMoralityMult) const;
};

extern uint8_t * pPlayer_2;

// src: PC_PDB_2019 0x14033a080
::COMMAND_REFUSAL_TYPE TESObjectCONT::CalculateDoFavor(::Actor * apActor, bool abOwned, ::TESObjectREFR * apItemActivated, float afMoralityMult) const
{
    uint8_t *self = (uint8_t *)this;
    uint8_t * a1 = (uint8_t *)apActor;
    uint8_t * a3 = (uint8_t *)apItemActivated;
    bool v1;
    uint8_t *v2;

    v2 = ((uint8_t *)(((::TESObjectREFR *)(a3))->GetLock()));
    if ((abOwned) && (2.0f < afMoralityMult)) {
        ((::AIProcess *)(*(uint8_t **)(a1 + 0x300)))->ProcessGreet((::Actor *)(a1), (::DIALOGUE_TYPE)(4), (::DIALOGUE_SUBTYPE)(0x16), (::TESObjectREFR *)(pPlayer_2), (::BGSDialogueBranch *)((uint8_t *)0x0), false, false, true, false);
        return (::COMMAND_REFUSAL_TYPE)(3);
    }
    if ((v2 != (uint8_t *)0x0) && (((uint8_t)v2[0x10] & 1) != 0)) {
        v1 = ((::TESObjectREFR *)(a3))->IsAnOwner((::Actor const *)(a1), true, true);
        if (!v1) {
            ((::AIProcess *)(*(uint8_t **)(a1 + 0x300)))->ProcessGreet((::Actor *)(a1), (::DIALOGUE_TYPE)(4), (::DIALOGUE_SUBTYPE)(0x14), (::TESObjectREFR *)(pPlayer_2), (::BGSDialogueBranch *)((uint8_t *)0x0), v1, v1, true, v1);
            ((::AIProcess *)(*(uint8_t **)(a1 + 0x300)))->SetPCapLineFired(false);
            return (::COMMAND_REFUSAL_TYPE)(2);
        }
    }
    return (::COMMAND_REFUSAL_TYPE)(0);
}
