#define BSFIXEDSTRING_SPECIAL_MEMBERS
#include "AIProcess.h"
#include "Actor.h"
#include "BSFixedString.h"
#include "Setting.h"
#include "SEX.h"
#include "types/Crime.h"
#include "types/TESAIForm.h"
#include "types/PACKAGE_DATA.h"
#include "types/TESPackage.h"
#include "types/HighProcessData.h"

enum ACTOR_ASSISTANCE : int;
enum FIGHT_REACTION : int;
class TESActorBase;
// The primary virtual call at slot 254 tests combat state.
struct ActorVTable
{
    void* precedingActorMethods[254];
    bool (*IsInCombat)(const Actor*);
};
static inline bool TestFlag(unsigned flags, unsigned bit)
{
    return ((flags >> bit) & 1) != 0;
}
class PlayerCharacter : public Actor
{
  public:
    char playerState[0xcf8 - sizeof(Actor)];
    Crime* pResistArrestCrime;
    char arrestState[0xdfc - 0xd00];
    unsigned char : 7;
    unsigned char bEscaping : 1;
};
class TESActorBase
{
  public:
    char baseComponents[0xf8];
    TESAIForm ai;
};
// Actor and process calls pass the receiver first. Both shared classes omit these methods.
extern class TESPackage* AIProcess_GetRunOncePackage_AIProcess_MiddleHigh_2(AIProcess* self);                // AIProcess::GetRunOncePackage
extern ACTOR_ASSISTANCE Actor_GetActorAggression(Actor* self);                     // Actor::GetActorAssistance
extern FIGHT_REACTION Actor_GetFactionFightReaction(Actor* self, class Actor* apActor); // Actor::GetFactionFightReaction
extern bool Actor_IsAlarmed(Actor* self);                                 // Actor::IsAlarmed
extern bool Actor_IsPlayerResistingArrest(Actor* self);                                 // Actor::IsPlayerResistingArrest
extern void Actor_InitiateAlarm(Actor* self, class Crime* apCrime, int aiProcedureIndex, bool abSendAlarm,
                          class Actor* apActor); // Actor::InitiateAlarm
extern bool AIProcess_EnterCombat_MiddleHigh(AIProcess* self, class Actor* apActor, class Actor* apTarget,
                          class Actor* apAlly); // AIProcess::EnterCombat_MiddleHigh
extern void AIProcess_ProcessRemoveWorn(AIProcess* self, class Actor* apActor,
                          bool abInterateIndex);                    // AIProcess::ProcessRemoveWorn
extern bool Actor_IsInCombatWithActor(Actor const* self, class Actor* apActor); // Actor::IsInCombatWithActor
extern class TESActorBase* Actor_GetActorBase(Actor const* self);        // Actor::GetActorBase
extern void Actor_SetAngryAtPlayer(Actor* self, bool abFlag);                // Actor::SetAngryAtPlayer
extern bool AIProcess_StopCurrentIdle(AIProcess* self, class Actor& arActor, bool abInstant,
                          bool abKillFlavor); // AIProcess::StopCurrentIdle
extern SEX Actor_GetSex(Actor const* self);  // Actor::GetSex
extern int BSsprintf_char_uint64(char* apDest, unsigned __int64 auiSize, char const* apFormat, ...); // BSsprintf
extern bool AIProcess_TransitionToExpression(AIProcess* self, class Actor& arActor,
                          class BSFixedString const& arExpression); // AIProcess::TransitionToExpression
extern bool AIProcess_EnterCombat_Low(AIProcess* self, Actor* apActor, Actor* apTarget, Actor* apAlly); // EnterCombat_Low
extern PlayerCharacter* pPlayer_2;
extern Actor* TESObjectREFR_pPlayerRefr;
extern const char* sexName_1;
extern SettingT<GameSettingCollection> fReEquipArmorTime;
// The shared class omits this method. The first argument supplies both process levels.
// src: PC_PDB_2019 0x140e3b430
bool EnterCombat(AIProcess* self, Actor* apActor, Actor* apTarget, Actor* apAlly)
{
    bool entered = false;
    if (self->pHigh)
    {
        TESPackage* package = AIProcess_GetRunOncePackage_AIProcess_MiddleHigh_2(self);
        ACTOR_ASSISTANCE assistance = Actor_GetActorAggression(apActor);
        FIGHT_REACTION reaction = Actor_GetFactionFightReaction(apActor, apTarget);
        bool inCombat = (*reinterpret_cast<ActorVTable**>(apActor))->IsInCombat(apActor);
        if (!(apTarget && TestFlag(apTarget->uiFlags, 15)) && apTarget == pPlayer_2 &&
            TestFlag(*reinterpret_cast<const unsigned*>(apActor->m_uFlags), 30) && Actor_IsAlarmed(apActor) &&
            !(pPlayer_2 == apTarget && (Actor_IsPlayerResistingArrest(apActor) || pPlayer_2->bEscaping)) &&
            !(assistance >= 1 && reaction == 1))
        {
            if (!Actor_IsAlarmed(apActor) && pPlayer_2->pResistArrestCrime)
                Actor_InitiateAlarm(apActor, pPlayer_2->pResistArrestCrime, 0, true, 0);
        }
        else
        {
            entered = package && package->PackData.cPackType == 16
                          ? false
                          : AIProcess_EnterCombat_MiddleHigh(self, apActor, apTarget, apAlly);
            if (self->pHigh->bUnequippedArmorToSwim)
            {
                AIProcess_ProcessRemoveWorn(self, apActor, false);
                self->pHigh->bUnequippedArmorToSwim = false;
                self->pHigh->fReEquipArmorTimer = fReEquipArmorTime.uValue.f;
            }
            if (entered)
            {
                bool againstPlayer = false;
                if (apTarget)
                    againstPlayer = apTarget == TESObjectREFR_pPlayerRefr;
                else if (apAlly)
                    againstPlayer = Actor_IsInCombatWithActor(apAlly, pPlayer_2);
                if (againstPlayer && Actor_GetActorBase(apActor)->ai.HasAnAggroRadius())
                    Actor_SetAngryAtPlayer(apActor, true);
                if (!inCombat)
                    AIProcess_StopCurrentIdle(self, *apActor, false, true);
                BSFixedString sCombatAnger("CombatAnger");
                bool changed = false;
                if (Actor_GetSex(apActor) == 1)
                {
                    char buffer[256];
                    BSsprintf_char_uint64(buffer, sizeof(buffer), "%s%s", sexName_1, sCombatAnger.QString());
                    changed = AIProcess_TransitionToExpression(self, *apActor, BSFixedString(buffer));
                }
                if (!changed)
                    AIProcess_TransitionToExpression(self, *apActor, sCombatAnger);
            }
        }
    }
    else if (self->pMiddleHigh)
        entered = AIProcess_EnterCombat_MiddleHigh(self, apActor, apTarget, apAlly);
    else
        entered = AIProcess_EnterCombat_Low(self, apActor, apTarget, apAlly);
    return entered;
}
