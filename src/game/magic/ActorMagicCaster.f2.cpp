// Functions of game/magic/ActorMagicCaster in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "MagicTarget.h"
#include "TESObjectREFR.h"

// @f4 0x140c52a00  game/magic/ActorMagicCaster.cpp:454
namespace ns_ActorMagicCaster_InterruptCastImpl {
class ActorValueInfo;
class MagicItem;

enum ACTOR_VALUE_MODIFIER { AVM_PERMANENT, AVM_TEMPORARY, AVM_DAMAGE, AVM_COUNT };
enum DEFAULT_OBJECT { DO_COUNT = 0x18a };

class ActorValueOwner
{
public:
    // Slot 6.
    void ModActorValue(ACTOR_VALUE_MODIFIER aeModifier, const ActorValueInfo& arInfo, float afDelta)
    {
        (*reinterpret_cast<void (***)(ActorValueOwner*, ACTOR_VALUE_MODIFIER, const ActorValueInfo&, float)>(this))[6](this, aeModifier, arInfo, afDelta);
    }
};

class Actor
{
public:
    char pad00[0x58];
    ActorValueOwner valueOwner;   // 0x58 (a base of the actor)
};

namespace MagicSystem {
enum CannotCastReason : int;
enum CastingSource { LEFT_HAND, RIGHT_HAND, OTHER, INSTANT, CASTING_SOURCE_COUNT };
}

namespace MagicUtilities {
const ActorValueInfo* GetAssociatedResource(const MagicItem* apSpell, MagicSystem::CastingSource aeSource);
bool UsesResourceWhileCharging(const MagicItem* apSpell, MagicSystem::CastingSource aeSource);
}

namespace SourceActionMap {
bool DoAction(Actor* apCaster, DEFAULT_OBJECT aeAction);
}

// gSourceActionMap from its first eInterruptAction (0xC in) on: a row of four actions for each casting source.
extern const DEFAULT_OBJECT DAT_143786494[][4];

class ActorMagicCaster
{
public:
    enum State { NO_SPELL, REQUEST, CHARGE, READY, CAST, RELEASE, FIND_TARGETS, ERR_SPELL_DISABLED, ERR_ALREADY_CASTING, ERR_CANNOT_CAST };

    enum Flags { DUAL_CAST = 0x1, SKIP_CHECK_CAST = 0x2, START_CLONE_TASK = 0x4, CASTING_ART_ATTACHED = 0x8, CHECK_DEFERRED_INTERRUPT = 0x10, DEFER_INTERRUPT = 0x20 };

    virtual ~ActorMagicCaster();
    virtual void Update(float afDelta);
    virtual void CastSpellImmediate(MagicItem*, bool, TESObjectREFR*, float, bool, float, Actor*);
    virtual MagicTarget* FindTouchTarget();
    virtual void RequestCastImpl();
    virtual bool StartChargeImpl();
    virtual void StartReadyImpl();
    virtual void StartCastImpl();
    virtual void FinishCastImpl();
    virtual void InterruptCastImpl(bool);
    virtual void SpellCast(bool, unsigned int, MagicItem*);
    virtual bool CheckCast(MagicItem*, bool, float*, MagicSystem::CannotCastReason*, bool);
    virtual TESObjectREFR* GetCasterStatsObject() const;
    virtual Actor* GetCasterAsActor() const;   // slot 13

    bool IsFlagSet(unsigned int auiFlag) const { return (uiFlags & auiFlag) != 0; }
    void InterruptCastingAnimation();

    char pad08[0x20];
    MagicItem* pCurrentSpell;                    // 0x28
    State eState;                                // 0x30
    char pad34[0x84];
    Actor* pCasterActor;                         // 0xB8
    char padC0[0x10];
    void (*pfInterruptHandler)(Actor*);          // 0xD0
    char padD8[0x18];
    float fCostCharged;                          // 0xF0
    MagicSystem::CastingSource eCastingSource;   // 0xF4
    unsigned int uiFlags;                        // 0xF8
};

inline void ActorMagicCaster::InterruptCastingAnimation()
{
    const int source = eCastingSource;
    Actor* pactor = GetCasterAsActor();
    if (source != MagicSystem::INSTANT && source != MagicSystem::CASTING_SOURCE_COUNT) {
        DEFAULT_OBJECT eaction = DAT_143786494[source][0];
        if (eaction != DO_COUNT) {
            SourceActionMap::DoAction(pactor, eaction);
        }
    }
}

// src: PC_PDB_2019 0x140c52a00
void ActorMagicCaster::InterruptCastImpl(bool abRefund)
{
    MagicItem* pcurrentSpell = pCurrentSpell;
    if (abRefund && MagicUtilities::UsesResourceWhileCharging(pcurrentSpell, eCastingSource) && 0.0f < fCostCharged) {
        if ((eState >= REQUEST && eState <= CAST) || eState == FIND_TARGETS) {
            const ActorValueInfo* presource = MagicUtilities::GetAssociatedResource(pcurrentSpell, eCastingSource);
            if (presource) {
                Actor* pactor = GetCasterAsActor();
                pactor->valueOwner.ModActorValue(AVM_DAMAGE, *presource, fCostCharged);
            }
        }
    }

    if (!IsFlagSet(CHECK_DEFERRED_INTERRUPT) || IsFlagSet(DEFER_INTERRUPT)) {
        InterruptCastingAnimation();
    } else {
        uiFlags = (uiFlags & ~CHECK_DEFERRED_INTERRUPT) | DEFER_INTERRUPT;
    }

    if (pfInterruptHandler) {
        pfInterruptHandler(pCasterActor);
    }
    uiFlags &= ~(DUAL_CAST | SKIP_CHECK_CAST);
}
}   // namespace ns_ActorMagicCaster_InterruptCastImpl

// @f4 0x140c53360  game/magic/ActorMagicCaster.cpp:966
namespace ns_ActorMagicCaster_CheckCast {
struct ActorValueInfo;
struct EffectItem;

struct ActorValueOwner
{
    float GetValue(ActorValueInfo* value)
    {
        typedef float (*Getter)(ActorValueOwner*, ActorValueInfo*);
        Getter** table = reinterpret_cast<Getter**>(this);
        return (*table)[0x8 / sizeof(Getter)](this, value);
    }
    float GetBaseValue(ActorValueInfo* value)
    {
        typedef float (*Getter)(ActorValueOwner*, ActorValueInfo*);
        Getter** table = reinterpret_cast<Getter**>(this);
        return (*table)[0x18 / sizeof(Getter)](this, value);
    }
};

struct ActorHeader
{
    uint8_t data[0x58];
};

struct Actor : ActorHeader, ActorValueOwner
{
};

struct MagicItem
{
    uint8_t header[0x98];
    EffectItem** listOfEffects_pBuffer;
    uint64_t unknownA0;
    uint32_t listOfEffects_iSize;

    int32_t State()
    {
        typedef int32_t (*Getter)(MagicItem*);
        Getter** table = reinterpret_cast<Getter**>(this);
        return (*table)[0x338 / sizeof(Getter)](this);
    }
    int32_t Mode()
    {
        typedef int32_t (*Getter)(MagicItem*);
        Getter** table = reinterpret_cast<Getter**>(this);
        return (*table)[0x348 / sizeof(Getter)](this);
    }
    bool IsLocked()
    {
        typedef bool (*Getter)(MagicItem*);
        Getter** table = reinterpret_cast<Getter**>(this);
        return (*table)[0x388 / sizeof(Getter)](this);
    }
};

struct EffectSetting
{
    uint8_t header[0xd0];
    uint32_t data_eArchetype;
    uint8_t unknownD4[0x20];
    uint32_t data_eDelivery;
};

struct EffectItem
{
    uint64_t unknown00;
    uint64_t unknown08;
    EffectSetting* pEffectSetting;
};

struct Settings
{
    uint8_t header[0x28];
    ActorValueInfo* value;
};

struct ActorMagicCaster
{
    void* vtable;
    uint8_t unknown08[0x20];
    MagicItem* defaultReference;
    int32_t requirementType;
    uint8_t unknown34[0x84];
    Actor* actor;
    uint8_t unknownC0[0x34];
    uint32_t slot;
    uint32_t flags;

    bool IsInactive() const { return (flags >> 1) & 1; }

    bool UsesBonus()
    {
        typedef bool (*Getter)(ActorMagicCaster*);
        Getter** table = reinterpret_cast<Getter**>(this);
        return (*table)[0xb8 / sizeof(Getter)](this);
    }

    bool CheckCast(MagicItem* reference, bool useBonus, float* value, uint32_t* reason, bool useBase);
};

extern Actor* TESObjectREFR_pPlayerRefr;

bool PlayerCharacter_IsGodMode();
ActorValueInfo* MagicUtilities_GetAssociatedResource(MagicItem* reference, uint32_t slot);
float MagicItem_GetCost(MagicItem* reference, Actor* actor);
float MagicFormulas_CalcDualCastCost(ActorValueOwner* owner, float value);
bool MagicUtilities_UsesResourceWhileCasting(MagicItem* reference, uint32_t slot);
bool MagicUtilities_UsesResourceOnRelease(MagicItem* reference, uint32_t slot);
bool ActiveEffectFactory_CheckCast(ActorMagicCaster* caster, MagicItem* reference, EffectItem* entry, uint32_t* reason);
uint8_t Actor_WhoIsCasting(Actor* actor);
bool EffectArchetypes_IsFlagSet(uint32_t flags, uint32_t mask);
uint32_t MagicUtilities_GetAssociatedResourceReason(MagicItem* reference, uint32_t slot);
bool Actor_IsInCastPowerList(Actor* actor, MagicItem* reference);
Settings* BSTSingletonImplicit_ActorValue_QInstance();
float MagicFormulas_GetWortcraftEffectStrength(float scalar);

bool ActorMagicCaster::CheckCast(MagicItem* apSpell, bool abDualCast, float* afEffectStrength, uint32_t* apReason, bool abUseBaseMagicka)
{
    bool result = true;
    if (!IsInactive()) {
        if (apReason)
            *apReason = 0;
        if (!apSpell && !defaultReference) {
            result = false;
        } else {
            const bool unrestricted = actor == TESObjectREFR_pPlayerRefr && PlayerCharacter_IsGodMode();
            MagicItem* target = apSpell;
            if (!apSpell) {
                target = defaultReference;
                abDualCast = UsesBonus();
            }

            float required = 0.0f;
            ActorValueInfo* actorValue = MagicUtilities_GetAssociatedResource(target, slot);
            if (actorValue) {
                required = MagicItem_GetCost(target, actor);
                if (abDualCast)
                    required = MagicFormulas_CalcDualCastCost(actor, required);
            }

            bool meetsValue = true;
            if (!unrestricted && target) {
                const int32_t type = requirementType;
                if (type >= 0) {
                    bool applies = false;
                    switch (type) {
                    case 0:
                    case 1:
                        applies = actorValue != 0;
                        break;
                    case 4:
                        applies = MagicUtilities_UsesResourceWhileCasting(target, slot);
                        break;
                    case 5:
                        applies = MagicUtilities_UsesResourceOnRelease(target, slot);
                        break;
                    }
                    if (applies && actorValue && required != 0.0f) {
                        const float current = abUseBaseMagicka ? actor->GetBaseValue(actorValue) : actor->GetValue(actorValue);
                        if (target->Mode() == 2)
                            meetsValue = current > 0.0f;
                        else
                            meetsValue = current >= required;
                    }
                }
            }

            const bool scan = !target || target->State() != 6 || target->Mode() != 0;
            bool blocked = false;
            bool failed = false;
            if (scan) {
                uint32_t uieffectReason = 0;
                for (uint32_t i = 0; i < target->listOfEffects_iSize && !blocked; ++i) {
                    EffectItem* entry = target->listOfEffects_pBuffer[i];
                    if (!ActiveEffectFactory_CheckCast(this, apSpell, entry, &uieffectReason)) {
                        failed = true;
                        if (apReason)
                            *apReason = uieffectReason;
                        break;
                    }
                    if (entry) {
                        const uint8_t mask = Actor_WhoIsCasting(actor);
                        EffectSetting* entryTarget = entry->pEffectSetting;
                        if (entryTarget->data_eDelivery == 0 && EffectArchetypes_IsFlagSet(entryTarget->data_eArchetype, 0x20))
                        {
                            const uint8_t bit = static_cast<uint8_t>(1 << slot);
                            blocked = (mask & static_cast<uint8_t>(~bit)) != 0;
                        }
                    }
                }
            }

            if (apReason) {
                if (!meetsValue)
                    *apReason = MagicUtilities_GetAssociatedResourceReason(target, slot);
                else if (blocked)
                    *apReason = 4;
            }

            if (failed) {
                result = false;
            } else {
                switch (target->State()) {
                case 2:
                    if (!unrestricted && Actor_IsInCastPowerList(actor, target)) {
                        if (apReason)
                            *apReason = 2;
                        result = false;
                        break;
                    }
                case 3:
                    if (!unrestricted && Actor_IsInCastPowerList(actor, target)) {
                        result = false;
                        break;
                    }
                case 0:
                    result = unrestricted || (meetsValue && !blocked);
                    break;
                case 5:
                case 12:
                    result = unrestricted || (meetsValue && !blocked);
                    break;
                case 13:
                    result = unrestricted || !blocked;
                    break;
                case 8:
                    if (target->IsLocked()) {
                        *afEffectStrength = 0.0f;
                    } else {
                        const float strength = actor->GetValue(BSTSingletonImplicit_ActorValue_QInstance()->value);
                        if (afEffectStrength)
                            *afEffectStrength = MagicFormulas_GetWortcraftEffectStrength(strength);
                    }
                    result = true;
                    break;
                case 6:
                case 7:
                    result = true;
                    break;
                }
            }
        }
    }
    return result;
}
}   // namespace ns_ActorMagicCaster_CheckCast
