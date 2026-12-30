#include "Actor.h"
#include "ActorValue.h"

class TESNPC;
class TESBoundObject : public TESForm {};

// The keyword interface dispatches HasKeyword through slot 1.
struct KeywordTable {
    void *destructor;
    bool (*HasKeyword)(const IKeywordFormBase *, const BGSKeyword *, const void *);
};

static inline bool HasKeyword(const IKeywordFormBase &form, const BGSKeyword *keyword) {
    return (*reinterpret_cast<const KeywordTable *const *>(&form))->HasKeyword(&form, keyword, 0);
}

// The primary reference table dispatches IsDead through slot 192.
struct ReferenceTable {
    void *priorMethods[192];
    bool (*IsDead)(const TESObjectREFR *, bool);
};

static inline bool IsDead(const TESObjectREFR *ref) {
    return (*reinterpret_cast<const ReferenceTable *const *>(ref))->IsDead(ref, false);
}

static inline bool IsDown(const Actor *actor) {
    return actor->nLifeState == 7 || actor->nLifeState == 8;
}

static inline bool HasFlag(const Actor *actor, unsigned bit) {
    return (static_cast<unsigned char>(actor->uiFlags >> bit) & 1) != 0;
}

enum COMMAND_TYPE {
    NoCommand = 0,
    CommandActor = 1,
    CommandWait = 2,
    CommandMove = 3,
    CommandAttack = 4,
    CommandActivate = 5,
    CommandTake = 6,
    CommandFollow = 7,
    CommandHeal = 9,
    CommandWorkshop = 10,
    CommandMount = 11,
    CommandArmor = 12
};
class PlayerCharacter : public Actor {
  public:
    bool CloseEnoughForPlayerToActivate(const TESObjectREFR *) const;
    COMMAND_TYPE EvaluateForCommandType(Actor *apActor, TESObjectREFR *apTarget) const;
};
// Member calls pass the process, actor or NPC as the first argument.
#define GetCommandWorkShopState AIProcess_GetCommandWorkShopState
#define GetPipboyLightOverrideKeyword PowerArmor_GetFurnitureKeyword
#define GetCanDoFavor Actor_GetCanDoFavor
#define GetActorCommandWorkshopState Actor_GetCommandState
#define IsFollowing Actor_IsFollowing_2
#define GetNPC Actor_GetNPC
#define ComputePlayerOnElevatorOverridePackage TESNPC_ComputeFollowerCommandPackage
#define GetPackageSetAsPcurrent Actor_GetPackageSetAsPcurrent
#define GetShouldAttackActor Actor_GetShouldAttackActor
#define SeatAvailableOnMount Actor_SeatAvailableOnMount
#define PlayerCanCommandHealTarget ActorUtils_PlayerCanCommandHealTarget
#define playerCharacter pPlayer_2
#define workshopKeyword WorkShopObject_DO_pForm

extern bool GetCommandWorkShopState(const AIProcess *);
extern BGSKeyword *GetPipboyLightOverrideKeyword();
extern bool GetCanDoFavor(const Actor *, bool);
extern bool GetActorCommandWorkshopState(Actor *);
extern bool IsFollowing(Actor *, Actor *);
extern TESNPC *GetNPC(const Actor *);
extern TESPackage *ComputePlayerOnElevatorOverridePackage(TESNPC *, Actor *);
extern TESPackage *GetPackageSetAsPcurrent(Actor *);
extern bool GetShouldAttackActor(Actor *, Actor *, char);
extern bool SeatAvailableOnMount(const Actor *, const Actor *);
extern bool PlayerCanCommandHealTarget(const Actor &);
extern PlayerCharacter *playerCharacter;
extern BGSKeyword *workshopKeyword;
enum BaseFormType {
    Activator = 27,
    Armor = 29,
    Book,
    Container,
    Door,
    Ingredient,
    Light,
    Misc,
    Flora = 41,
    Furniture,
    Weapon,
    Ammo,
    NPC,
    Alchemy = 48,
    Note = 50,
    Projectile,
    Terminal = 55
};
// src: PC_PDB_2019 0x140eb6490
COMMAND_TYPE
PlayerCharacter::EvaluateForCommandType(Actor *apActor, TESObjectREFR *apTarget) const {
    COMMAND_TYPE selected;
    COMMAND_TYPE result = CommandMove;
    bool workshop =
        apActor && apActor->pCurrentProcess && GetCommandWorkShopState(apActor->pCurrentProcess);
    bool closeEnough = CloseEnoughForPlayerToActivate(apTarget);
    if (apTarget) {
        switch (apTarget->data.pObjectReference->cFormType) {
        case Activator:
        case Flora:
            if (!workshop) {
                result = closeEnough ? NoCommand : CommandActivate;
                break;
            }
            result = HasKeyword(*apTarget, workshopKeyword) ? CommandWorkshop : NoCommand;
            break;
        case Armor:
        case Book:
        case Container:
        case Ingredient:
        case Light:
        case Misc:
        case Weapon:
        case Ammo:
        case Alchemy:
        case Note:
        case Projectile:
            if (workshop)
                result = CommandWorkshop;
            else
                result = CommandTake;
            break;
        case Door:
        case Furniture:
        case Terminal:
            if (workshop) {
                if (HasKeyword(*apTarget, workshopKeyword))
                    result = CommandWorkshop;
            } else if (closeEnough)
                result = NoCommand;
            else {
                BGSKeyword *keyword = GetPipboyLightOverrideKeyword();
                result = HasKeyword(*apTarget, keyword) ? CommandArmor : CommandActivate;
            }
            break;
        case NPC: {
            Actor *target = apTarget->cFormType == 65 ? static_cast<Actor *>(apTarget) : 0;
            if (workshop)
                result = NoCommand;
            else if (target) {
                bool targetDown = IsDown(target);
                bool actorDown = apActor && IsDown(apActor);
                if (targetDown || actorDown) {
                    if ((apActor == apTarget || !apActor) && PlayerCanCommandHealTarget(*target)) {
                        selected = CommandHeal;
                        // Healing bypasses both command restrictions.
                        goto done;
                    }
                    result = NoCommand;
                } else if (!apActor && GetCanDoFavor(target, false))
                    result = CommandActor;
                else if (apTarget == apActor) {
                    if (!GetActorCommandWorkshopState(target))
                        result = CommandActor;
                    else {
                        ActorValueInfo *waiting = ActorValue::QInstance().pWAITING_FOR_PLAYER;
                        if (target->GetActorValue(*waiting) < 1.0f &&
                            (IsFollowing(target, playerCharacter) ||
                             GetPackageSetAsPcurrent(target) ==
                                 ComputePlayerOnElevatorOverridePackage(GetNPC(target), target)))
                            result = CommandFollow;
                        else
                            result = CommandWait;
                    }
                } else if (!apActor || closeEnough)
                    result = NoCommand;
                else if (IsDead(target))
                    result = CommandTake;
                else if (GetShouldAttackActor(target, playerCharacter, -1))
                    result = CommandAttack;
                else if (HasFlag(target, 1) && SeatAvailableOnMount(this, target))
                    result = CommandMount;
                else
                    result = CommandActivate;
            }
            break;
        }
        default:
            if (workshop)
                result = HasKeyword(*apTarget, workshopKeyword) ? CommandWorkshop : NoCommand;
            break;
        }
    }
    if (!workshop && (HasFlag(playerCharacter, 31) || (apActor && HasFlag(apActor, 31))))
        selected = NoCommand;
    else
        selected = result;
done:
    return selected;
}
