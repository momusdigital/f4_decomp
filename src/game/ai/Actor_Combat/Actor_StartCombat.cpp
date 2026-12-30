#include "Actor.h"
#include "AIProcess.h"
#include "BSSpinLock.h"
#include "types/BGSAction.h"
#include "types/TESFaction.h"
#include "types/CombatGroup.h"
#include "types/PlayerCamera.h"
#include "types/CombatManager.h"
#include "types/MenuTopicManager.h"

class PlayerCharacter;
class TESPackage;
class BGSScene;
class BGSDefaultObjectManager;
class CombatController;

enum ACTOR_ASSISTANCE : int;
enum ACTOR_CONFIDENCE : int;
enum SIT_SLEEP_STATE : int;
enum ACTOR_ACTION_TYPE : int;

extern bool AIProcess_GetArrested(AIProcess const *self);
extern float Actor_GetSpeedMult(Actor const *self);
extern float TESObjectREFR_GetDistanceSqFromReference(TESObjectREFR const *self, class TESObjectREFR const *apRef, bool abDisabled,
                           bool abSameSpace, bool abDiffZHeight);
extern float Actor_GetReach(Actor const *self);
extern bool PlayerCamera_QCameraEquals(PlayerCamera const *self, unsigned int auiState);
extern void PlayerCharacter_StopDialogueCamera(PlayerCharacter *self, bool abConsiderResume, bool abSwitchingTo1stP);
extern class TESFaction *Actor_GetCrimeTrackingFaction(Actor const *self);
extern bool CombatGroup_GetCombatGroupIsAggressor(CombatGroup const *self);
extern bool Actor_IsAngryWithPlayer(Actor *self);
extern bool Actor_IsPlayerResistingArrest(Actor *self);
extern bool TESFaction_GetPCAnEnemy(TESFaction *self);
extern bool Actor_GetShouldAttackActor(Actor *self, class Actor *apActor, char acAttacked);
extern bool AIProcess_GetIsAggressor(AIProcess const *self);
extern void AIProcess_SetIsAggressor(AIProcess *self, bool abFlag);
extern void Actor_EquipBestWeapon(Actor *self);
extern class Actor *PlayerCharacter_GetActorDoingPlayerCommand(PlayerCharacter *self);
extern void Actor_SetCommandState(Actor *self, bool abFlag, bool abWorkShopCommandMode);
extern void PlayerCharacter_SetActorDoingPlayerCommand(PlayerCharacter *self, class Actor *apActor);
extern ACTOR_ASSISTANCE Actor_GetActorAggression(Actor *self);
extern ACTOR_CONFIDENCE Actor_GetActorConfidence(Actor *self);
extern void AIProcess_StartCombatFleePackage(AIProcess *self, class Actor *apActor, class Actor *apTarget);
extern void Actor_EndInterruptPackage(Actor *self, bool bNotRunOnceDialogue);
extern class TESPackage *AIProcess_GetRunOncePackage_AIProcess_MiddleHigh_2(AIProcess *self);
extern bool Actor_IsIgnoringCombat(Actor const *self);
extern void AIProcess_ClearRunOncePackage(AIProcess *self, class Actor &arActor);
extern void AIProcess_ClearFurniture(AIProcess *self, class Actor &arActor, SIT_SLEEP_STATE aNewState);
extern bool CombatManager_AddGroupMember(CombatManager *self, class Actor *apActor, class CombatGroup *apGroup);
extern bool CombatManager_AddCombatant(CombatManager *self, class Actor *apActor, class Actor *apTarget);
extern void BGSScene_EvaluateOutsideActorAction(BGSScene *self, class TESObjectREFR const *apRef, ACTOR_ACTION_TYPE aeAction,
                          bool abActionDone);
extern void MenuTopicManager_SpeakerShutMenu(MenuTopicManager *self, class TESObjectREFR *apRef, class BGSScene *apCurrentScene,
                          bool abShutMenu);
extern void AIProcess_ClearProcedureHeadTrackTarget(AIProcess *self, class Actor *apForActor, bool abHoldDefault);
extern class BGSDefaultObjectManager &BSTSingletonImplicit_BGSDefaultObjectManager_QInstance();
extern bool Actor_PerformAction_BGSAction(Actor *self, class BGSAction *apAction, class TESObjectREFR *apTarget);
extern void CombatController_AddTarget(CombatController *self, class Actor *apTarget);
extern void Actor_DropDogItems(Actor *self);

// The caller passes only the template scene and tests the byte result.
extern bool BGSScene_QPlayerDialogueScene(const BGSScene *);
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> RefHandle;
// The handle getter takes the reference first and returns its output buffer.
extern RefHandle *TESObjectREFR_GetHandle(TESObjectREFR *self, RefHandle *out);
class TESPackage {
public:
    char prefix[0x24];
    signed char type;
};
static inline bool GetFlag(unsigned flags, unsigned bit) {
    return ((flags >> bit) & 1) != 0;
}
class CombatController {
public:
    char prefix[0x6c];
    RefHandle hTarget;
};
class TESRace {
public:
    char prefix[0x1d8];
    unsigned flags;
};
class BGSScene {
public:
    char data[0x28];
    unsigned flags;
    char state[0x84];
    BGSScene *pTemplateScene;
    unsigned runtimeFlags;
};
struct ActorMethods {
    void *prefix[0x5c];
    BGSScene *(*GetCurrentScene)(const Actor *);
    void *beforeDead[0xc0 - 0x5d];
    bool (*IsDead)(const Actor *, bool);
    void *beforeGroup[0xf2 - 0xc1];
    CombatGroup *(*GetCombatGroup)(const Actor *);
    void *beforeInCombat[0xfe - 0xf3];
    bool (*IsInCombat)(const Actor *);
};
static inline const ActorMethods *Methods(const Actor *actor) {
    return *reinterpret_cast<const ActorMethods *const *>(actor);
}
class PlayerCharacter : public Actor {};
class BGSDefaultObjectManager {
public:
    char prefix[0x4c8];
    BGSAction *combatAction;
};
extern Actor *TESObjectREFR_pPlayerRefr;
extern PlayerCharacter *pPlayer_2;
extern PlayerCamera *BSTSingletonSDMBase_pinstanceS_PlayerCamera;
extern CombatManager *BSTSingletonSDMBase_pinstanceS_CombatManager;
extern MenuTopicManager *BSTSingletonSDMBase_pinstanceS_MenuTopicManager;
extern BSSpinLock StartCombatSpinLock;
extern __declspec(thread) unsigned etMemContextS;

static inline ActorPackage *ActivePackage(AIProcess *p) {
    return p->CurrentPackage.pPackage ? &p->CurrentPackage : 0;
}
static inline bool IsNewTarget(Actor *target, RefHandle current) {
    RefHandle handle;
    return !(*TESObjectREFR_GetHandle(target, &handle) == current);
}

struct MemoryContext {
    unsigned saved;
    explicit MemoryContext(unsigned id) : saved(etMemContextS) { etMemContextS = id; }
    ~MemoryContext() { etMemContextS = saved; }
};

// Actor::StartCombat receives the actor first. The shared class lacks this member.
// src: PC_PDB_2019 0x140dfed60
bool StartCombat(Actor *actor, Actor *apTarget, Actor *apAlly) {
    MemoryContext context(0x71);
    if (actor == TESObjectREFR_pPlayerRefr || actor->nLifeState == 6 || actor->nLifeState == 3 || apTarget == actor ||
        Methods(actor)->IsDead(actor, true) || GetFlag(*reinterpret_cast<const unsigned *>(actor->m_uFlags), 11) ||
        AIProcess_GetArrested(actor->pCurrentProcess) || (apTarget && Methods(apTarget)->IsDead(apTarget, false))) {
        return false;
    }
    if (Actor_GetSpeedMult(actor) == 0.0f) {
        float distance = TESObjectREFR_GetDistanceSqFromReference(actor, apTarget, false, false, true);
        float reach = Actor_GetReach(actor) * 1.25f;
        if (distance > reach * reach) {
            return false;
        }
    }
    BSAutoLock<BSSpinLock> lock(StartCombatSpinLock);
    if (apTarget && apTarget == TESObjectREFR_pPlayerRefr && PlayerCamera_QCameraEquals(BSTSingletonSDMBase_pinstanceS_PlayerCamera, 12))
        PlayerCharacter_StopDialogueCamera(pPlayer_2, false, false);
    bool success = true;
    CombatGroup *group = apAlly ? Methods(apAlly)->GetCombatGroup(apAlly) : 0;
    if (!actor->pCombatController) {
        TESFaction *faction = Actor_GetCrimeTrackingFaction(actor);
        if (group)
            AIProcess_SetIsAggressor(actor->pCurrentProcess, CombatGroup_GetCombatGroupIsAggressor(group));
        else if (apTarget && !GetFlag(apTarget->uiFlags, 15)) {
            if ((apTarget == pPlayer_2 && !Actor_IsAngryWithPlayer(actor) && !Actor_IsPlayerResistingArrest(actor) &&
                 (!faction || !TESFaction_GetPCAnEnemy(faction)) && Actor_GetShouldAttackActor(actor, pPlayer_2, -1)) ||
                (apTarget != pPlayer_2 && apTarget->pCurrentProcess &&
                 !AIProcess_GetIsAggressor(apTarget->pCurrentProcess) && !Actor_GetShouldAttackActor(apTarget, actor, -1)))
                AIProcess_SetIsAggressor(actor->pCurrentProcess, true);
        }
        // The process checks its package form before the actor tests the package flags.
        ActorPackage *package = ActivePackage(actor->pCurrentProcess);
        if (actor->pCurrentProcess->CurrentPackage.pPackage) {
            if (package && GetFlag(package->iModifiedPackageFlag, 21) &&
                !GetFlag(package->iModifiedPackageFlag, 20))
                Actor_EquipBestWeapon(actor);
        }
        if (apTarget && apTarget == TESObjectREFR_pPlayerRefr && PlayerCharacter_GetActorDoingPlayerCommand(pPlayer_2) == actor) {
            Actor_SetCommandState(actor, false, false);
            PlayerCharacter_SetActorDoingPlayerCommand(pPlayer_2, 0);
        }
        if (GetFlag(actor->pRace->flags, 1) && !Actor_GetActorAggression(actor) && !Actor_GetActorConfidence(actor) && apTarget)
            AIProcess_StartCombatFleePackage(actor->pCurrentProcess, actor, apTarget);
        else {
            Actor_EndInterruptPackage(actor, false);
            TESPackage *active = AIProcess_GetRunOncePackage_AIProcess_MiddleHigh_2(actor->pCurrentProcess);
            int type = active ? active->type : -1;
            if (!Actor_IsIgnoringCombat(actor) || (type != 26 && type != 39))
                AIProcess_ClearRunOncePackage(actor->pCurrentProcess, *actor);
            if (!Actor_IsIgnoringCombat(actor) && type != 39)
                AIProcess_ClearFurniture(actor->pCurrentProcess, *actor, SIT_SLEEP_STATE(9));
            if (group)
                success = CombatManager_AddGroupMember(BSTSingletonSDMBase_pinstanceS_CombatManager, actor, group);
            else if (apTarget)
                success = CombatManager_AddCombatant(BSTSingletonSDMBase_pinstanceS_CombatManager, actor, apTarget);
            if (Methods(actor)->IsInCombat(actor) && !Actor_IsIgnoringCombat(actor)) {
                BGSScene *scene = Methods(actor)->GetCurrentScene(actor);
                if (scene) {
                    BGSScene_EvaluateOutsideActorAction(scene, actor, ACTOR_ACTION_TYPE(1), false);
                    if ((scene->pTemplateScene ? BGSScene_QPlayerDialogueScene(scene->pTemplateScene)
                                               : GetFlag(scene->runtimeFlags, 5)) &&
                        GetFlag(scene->flags, 2))
                        MenuTopicManager_SpeakerShutMenu(BSTSingletonSDMBase_pinstanceS_MenuTopicManager, actor, scene, true);
                }
                AIProcess_ClearProcedureHeadTrackTarget(actor->pCurrentProcess, actor, false);
                Actor_PerformAction_BGSAction(actor, BSTSingletonImplicit_BGSDefaultObjectManager_QInstance().combatAction, 0);
            }
        }
    } else if (apTarget && IsNewTarget(apTarget, actor->pCombatController->hTarget)) {
        CombatController_AddTarget(actor->pCombatController, apTarget);
    } else if (group)
        CombatManager_AddGroupMember(BSTSingletonSDMBase_pinstanceS_CombatManager, actor, group);
    if (success)
        Actor_DropDogItems(actor);
    return success;
}
