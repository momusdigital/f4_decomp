// Functions of game/magic/MagicUtilities in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "Actor.h"
#include "BSTSingletonImplicit.h"

// @f4 0x140c73730  game/magic/MagicUtilities.cpp:111
namespace ns_MagicUtilities_UsesResourceWhileCharging {
namespace MagicSystem {
enum SpellType {
    SPELL_TYPE_SPELL = 0,
    SPELL_TYPE_LESSER_POWER = 3,
    SPELL_TYPE_POISON = 5,
    SPELL_TYPE_ENCHANTMENT = 6,
    SPELL_TYPE_STAFF_ENCHANTMENT = 12
};

enum CastingType {
    CASTING_TYPE_CONSTANT_EFFECT = 0,
    CASTING_TYPE_FIRE_AND_FORGET = 1
};

enum CastingSource {
    CASTING_SOURCE_LEFT_HAND = 0,
    CASTING_SOURCE_INSTANT = 3
};
}  // namespace MagicSystem

class ActorValueInfo;


class ActorValue : public BSTSingletonImplicit<ActorValue> {
public:
    ActorValueInfo* pUnknown000;
    ActorValueInfo* pUnknown008;
    ActorValueInfo* pUnknown010;
    ActorValueInfo* pUnknown018;
    ActorValueInfo* pUnknown020;
    ActorValueInfo* pUnknown028;
    ActorValueInfo* pUnknown030;
    ActorValueInfo* pUnknown038;
    ActorValueInfo* pUnknown040;
    ActorValueInfo* pUnknown048;
    ActorValueInfo* pUnknown050;
    ActorValueInfo* pUnknown058;
    ActorValueInfo* pUnknown060;
    ActorValueInfo* pUnknown068;
    ActorValueInfo* pUnknown070;
    ActorValueInfo* pUnknown078;
    ActorValueInfo* pUnknown080;
    ActorValueInfo* pUnknown088;
    ActorValueInfo* pUnknown090;
    ActorValueInfo* pUnknown098;
    ActorValueInfo* pUnknown0A0;
    ActorValueInfo* pUnknown0A8;
    ActorValueInfo* pUnknown0B0;
    ActorValueInfo* pUnknown0B8;
    ActorValueInfo* pUnknown0C0;
    ActorValueInfo* pUnknown0C8;
    ActorValueInfo* pUnknown0D0;
    ActorValueInfo* pUnknown0D8;
    ActorValueInfo* pUnknown0E0;
    ActorValueInfo* pUnknown0E8;
    ActorValueInfo* pUnknown0F0;
    ActorValueInfo* pUnknown0F8;
    ActorValueInfo* pUnknown100;
    ActorValueInfo* pUnknown108;
    ActorValueInfo* pUnknown110;
    ActorValueInfo* pUnknown118;
    ActorValueInfo* pUnknown120;
    ActorValueInfo* pUnknown128;
    ActorValueInfo* pUnknown130;
    ActorValueInfo* pUnknown138;
    ActorValueInfo* pUnknown140;
    ActorValueInfo* pUnknown148;
    ActorValueInfo* pUnknown150;
    ActorValueInfo* pUnknown158;
    ActorValueInfo* pUnknown160;
    ActorValueInfo* pUnknown168;
    ActorValueInfo* pUnknown170;
    ActorValueInfo* pUnknown178;
    ActorValueInfo* pUnknown180;
    ActorValueInfo* pUnknown188;
    ActorValueInfo* pUnknown190;
    ActorValueInfo* pUnknown198;
    ActorValueInfo* pUnknown1A0;
    ActorValueInfo* pUnknown1A8;
    ActorValueInfo* pUnknown1B0;
    ActorValueInfo* pUnknown1B8;
    ActorValueInfo* pUnknown1C0;
    ActorValueInfo* pUnknown1C8;
    ActorValueInfo* pUnknown1D0;
    ActorValueInfo* pUnknown1D8;
    ActorValueInfo* pUnknown1E0;
    ActorValueInfo* pUnknown1E8;
    ActorValueInfo* pUnknown1F0;
    ActorValueInfo* pUnknown1F8;
    ActorValueInfo* pUnknown200;
};

class MagicItem {
public:
    virtual ~MagicItem();
    virtual void VirtualSlot001();
    virtual void VirtualSlot002();
    virtual void VirtualSlot003();
    virtual void VirtualSlot004();
    virtual void VirtualSlot005();
    virtual void VirtualSlot006();
    virtual void VirtualSlot007();
    virtual void VirtualSlot008();
    virtual void VirtualSlot009();
    virtual void VirtualSlot010();
    virtual void VirtualSlot011();
    virtual void VirtualSlot012();
    virtual void VirtualSlot013();
    virtual void VirtualSlot014();
    virtual void VirtualSlot015();
    virtual void VirtualSlot016();
    virtual void VirtualSlot017();
    virtual void VirtualSlot018();
    virtual void VirtualSlot019();
    virtual void VirtualSlot020();
    virtual void VirtualSlot021();
    virtual void VirtualSlot022();
    virtual void VirtualSlot023();
    virtual void VirtualSlot024();
    virtual void VirtualSlot025();
    virtual void VirtualSlot026();
    virtual void VirtualSlot027();
    virtual void VirtualSlot028();
    virtual void VirtualSlot029();
    virtual void VirtualSlot030();
    virtual void VirtualSlot031();
    virtual void VirtualSlot032();
    virtual void VirtualSlot033();
    virtual void VirtualSlot034();
    virtual void VirtualSlot035();
    virtual void VirtualSlot036();
    virtual void VirtualSlot037();
    virtual void VirtualSlot038();
    virtual void VirtualSlot039();
    virtual void VirtualSlot040();
    virtual void VirtualSlot041();
    virtual void VirtualSlot042();
    virtual void VirtualSlot043();
    virtual void VirtualSlot044();
    virtual void VirtualSlot045();
    virtual void VirtualSlot046();
    virtual void VirtualSlot047();
    virtual void VirtualSlot048();
    virtual void VirtualSlot049();
    virtual void VirtualSlot050();
    virtual void VirtualSlot051();
    virtual void VirtualSlot052();
    virtual void VirtualSlot053();
    virtual void VirtualSlot054();
    virtual void VirtualSlot055();
    virtual void VirtualSlot056();
    virtual void VirtualSlot057();
    virtual void VirtualSlot058();
    virtual void VirtualSlot059();
    virtual void VirtualSlot060();
    virtual void VirtualSlot061();
    virtual void VirtualSlot062();
    virtual void VirtualSlot063();
    virtual void VirtualSlot064();
    virtual void VirtualSlot065();
    virtual void VirtualSlot066();
    virtual void VirtualSlot067();
    virtual void VirtualSlot068();
    virtual void VirtualSlot069();
    virtual void VirtualSlot070();
    virtual void VirtualSlot071();
    virtual void VirtualSlot072();
    virtual void VirtualSlot073();
    virtual void VirtualSlot074();
    virtual void VirtualSlot075();
    virtual void VirtualSlot076();
    virtual void VirtualSlot077();
    virtual void VirtualSlot078();
    virtual void VirtualSlot079();
    virtual void VirtualSlot080();
    virtual void VirtualSlot081();
    virtual void VirtualSlot082();
    virtual void VirtualSlot083();
    virtual void VirtualSlot084();
    virtual void VirtualSlot085();
    virtual void VirtualSlot086();
    virtual void VirtualSlot087();
    virtual void VirtualSlot088();
    virtual void VirtualSlot089();
    virtual void VirtualSlot090();
    virtual void VirtualSlot091();
    virtual void VirtualSlot092();
    virtual void VirtualSlot093();
    virtual void VirtualSlot094();
    virtual void VirtualSlot095();
    virtual void VirtualSlot096();
    virtual void VirtualSlot097();
    virtual void VirtualSlot098();
    virtual void VirtualSlot099();
    virtual void VirtualSlot100();
    virtual void VirtualSlot101();
    virtual void VirtualSlot102();
    virtual MagicSystem::SpellType GetSpellType() const;
    virtual void VirtualSlot104();
    virtual MagicSystem::CastingType GetCastingType() const;
    virtual void VirtualSlot106();
    virtual void VirtualSlot107();
    virtual void VirtualSlot108();
    virtual void VirtualSlot109();
    virtual void VirtualSlot110();
    virtual void VirtualSlot111();
    virtual void VirtualSlot112();
    virtual void VirtualSlot113();
    virtual void VirtualSlot114();
    virtual void VirtualSlot115();
    virtual void VirtualSlot116();
    virtual void VirtualSlot117();
    virtual void VirtualSlot118();
    virtual void VirtualSlot119();
    virtual float GetChargeTime() const;
};

namespace MagicUtilities {
bool UsesResourceWhileCharging(const MagicItem* apSpell, MagicSystem::CastingSource aeSource);
}

// src: PC_PDB_2019 0x140c73730
bool MagicUtilities::UsesResourceWhileCharging(const MagicItem* apSpell, MagicSystem::CastingSource aeSource) {
    if (!apSpell) {
        return false;
    }
    switch (apSpell->GetSpellType()) {
    case MagicSystem::SPELL_TYPE_SPELL:
    case MagicSystem::SPELL_TYPE_LESSER_POWER:
    case MagicSystem::SPELL_TYPE_POISON:
        return false;
    case MagicSystem::SPELL_TYPE_ENCHANTMENT:
    case MagicSystem::SPELL_TYPE_STAFF_ENCHANTMENT:
        break;
    default:
        return false;
    }
    if (apSpell->GetCastingType() == MagicSystem::CASTING_TYPE_CONSTANT_EFFECT || aeSource == MagicSystem::CASTING_SOURCE_INSTANT) {
        return false;
    }
    ActorValueInfo* pChargeAV;
    if (aeSource == MagicSystem::CASTING_SOURCE_LEFT_HAND) {
        pChargeAV = ActorValue::QInstance().pUnknown120;
    } else {
        pChargeAV = ActorValue::QInstance().pUnknown200;
    }
    if (pChargeAV && apSpell->GetChargeTime() != 0.0f && apSpell->GetCastingType() == MagicSystem::CASTING_TYPE_FIRE_AND_FORGET) {
        return true;
    }
    return false;
}
}   // namespace ns_MagicUtilities_UsesResourceWhileCharging

// @f4 0x140c73880  game/magic/MagicUtilities.cpp:119
namespace ns_MagicUtilities_UsesResourceOnRelease {
namespace MagicSystem {
enum SpellType {
    SPELL_TYPE_SPELL = 0,
    SPELL_TYPE_LESSER_POWER = 3,
    SPELL_TYPE_POISON = 5,
    SPELL_TYPE_ENCHANTMENT = 6,
    SPELL_TYPE_STAFF_ENCHANTMENT = 12
};

enum CastingType {
    CASTING_TYPE_CONSTANT_EFFECT = 0,
    CASTING_TYPE_FIRE_AND_FORGET = 1
};

enum CastingSource {
    CASTING_SOURCE_LEFT_HAND = 0,
    CASTING_SOURCE_INSTANT = 3
};
}  // namespace MagicSystem

class ActorValueInfo;


class ActorValue : public BSTSingletonImplicit<ActorValue> {
public:
    ActorValueInfo* pUnknown000;
    ActorValueInfo* pUnknown008;
    ActorValueInfo* pUnknown010;
    ActorValueInfo* pUnknown018;
    ActorValueInfo* pUnknown020;
    ActorValueInfo* pUnknown028;
    ActorValueInfo* pUnknown030;
    ActorValueInfo* pUnknown038;
    ActorValueInfo* pUnknown040;
    ActorValueInfo* pUnknown048;
    ActorValueInfo* pUnknown050;
    ActorValueInfo* pUnknown058;
    ActorValueInfo* pUnknown060;
    ActorValueInfo* pUnknown068;
    ActorValueInfo* pUnknown070;
    ActorValueInfo* pUnknown078;
    ActorValueInfo* pUnknown080;
    ActorValueInfo* pUnknown088;
    ActorValueInfo* pUnknown090;
    ActorValueInfo* pUnknown098;
    ActorValueInfo* pUnknown0A0;
    ActorValueInfo* pUnknown0A8;
    ActorValueInfo* pUnknown0B0;
    ActorValueInfo* pUnknown0B8;
    ActorValueInfo* pUnknown0C0;
    ActorValueInfo* pUnknown0C8;
    ActorValueInfo* pUnknown0D0;
    ActorValueInfo* pUnknown0D8;
    ActorValueInfo* pUnknown0E0;
    ActorValueInfo* pUnknown0E8;
    ActorValueInfo* pUnknown0F0;
    ActorValueInfo* pUnknown0F8;
    ActorValueInfo* pUnknown100;
    ActorValueInfo* pUnknown108;
    ActorValueInfo* pUnknown110;
    ActorValueInfo* pUnknown118;
    ActorValueInfo* pUnknown120;
    ActorValueInfo* pUnknown128;
    ActorValueInfo* pUnknown130;
    ActorValueInfo* pUnknown138;
    ActorValueInfo* pUnknown140;
    ActorValueInfo* pUnknown148;
    ActorValueInfo* pUnknown150;
    ActorValueInfo* pUnknown158;
    ActorValueInfo* pUnknown160;
    ActorValueInfo* pUnknown168;
    ActorValueInfo* pUnknown170;
    ActorValueInfo* pUnknown178;
    ActorValueInfo* pUnknown180;
    ActorValueInfo* pUnknown188;
    ActorValueInfo* pUnknown190;
    ActorValueInfo* pUnknown198;
    ActorValueInfo* pUnknown1A0;
    ActorValueInfo* pUnknown1A8;
    ActorValueInfo* pUnknown1B0;
    ActorValueInfo* pUnknown1B8;
    ActorValueInfo* pUnknown1C0;
    ActorValueInfo* pUnknown1C8;
    ActorValueInfo* pUnknown1D0;
    ActorValueInfo* pUnknown1D8;
    ActorValueInfo* pUnknown1E0;
    ActorValueInfo* pUnknown1E8;
    ActorValueInfo* pUnknown1F0;
    ActorValueInfo* pUnknown1F8;
    ActorValueInfo* pUnknown200;
};

class MagicItem {
public:
    virtual ~MagicItem();
    virtual void VirtualSlot001();
    virtual void VirtualSlot002();
    virtual void VirtualSlot003();
    virtual void VirtualSlot004();
    virtual void VirtualSlot005();
    virtual void VirtualSlot006();
    virtual void VirtualSlot007();
    virtual void VirtualSlot008();
    virtual void VirtualSlot009();
    virtual void VirtualSlot010();
    virtual void VirtualSlot011();
    virtual void VirtualSlot012();
    virtual void VirtualSlot013();
    virtual void VirtualSlot014();
    virtual void VirtualSlot015();
    virtual void VirtualSlot016();
    virtual void VirtualSlot017();
    virtual void VirtualSlot018();
    virtual void VirtualSlot019();
    virtual void VirtualSlot020();
    virtual void VirtualSlot021();
    virtual void VirtualSlot022();
    virtual void VirtualSlot023();
    virtual void VirtualSlot024();
    virtual void VirtualSlot025();
    virtual void VirtualSlot026();
    virtual void VirtualSlot027();
    virtual void VirtualSlot028();
    virtual void VirtualSlot029();
    virtual void VirtualSlot030();
    virtual void VirtualSlot031();
    virtual void VirtualSlot032();
    virtual void VirtualSlot033();
    virtual void VirtualSlot034();
    virtual void VirtualSlot035();
    virtual void VirtualSlot036();
    virtual void VirtualSlot037();
    virtual void VirtualSlot038();
    virtual void VirtualSlot039();
    virtual void VirtualSlot040();
    virtual void VirtualSlot041();
    virtual void VirtualSlot042();
    virtual void VirtualSlot043();
    virtual void VirtualSlot044();
    virtual void VirtualSlot045();
    virtual void VirtualSlot046();
    virtual void VirtualSlot047();
    virtual void VirtualSlot048();
    virtual void VirtualSlot049();
    virtual void VirtualSlot050();
    virtual void VirtualSlot051();
    virtual void VirtualSlot052();
    virtual void VirtualSlot053();
    virtual void VirtualSlot054();
    virtual void VirtualSlot055();
    virtual void VirtualSlot056();
    virtual void VirtualSlot057();
    virtual void VirtualSlot058();
    virtual void VirtualSlot059();
    virtual void VirtualSlot060();
    virtual void VirtualSlot061();
    virtual void VirtualSlot062();
    virtual void VirtualSlot063();
    virtual void VirtualSlot064();
    virtual void VirtualSlot065();
    virtual void VirtualSlot066();
    virtual void VirtualSlot067();
    virtual void VirtualSlot068();
    virtual void VirtualSlot069();
    virtual void VirtualSlot070();
    virtual void VirtualSlot071();
    virtual void VirtualSlot072();
    virtual void VirtualSlot073();
    virtual void VirtualSlot074();
    virtual void VirtualSlot075();
    virtual void VirtualSlot076();
    virtual void VirtualSlot077();
    virtual void VirtualSlot078();
    virtual void VirtualSlot079();
    virtual void VirtualSlot080();
    virtual void VirtualSlot081();
    virtual void VirtualSlot082();
    virtual void VirtualSlot083();
    virtual void VirtualSlot084();
    virtual void VirtualSlot085();
    virtual void VirtualSlot086();
    virtual void VirtualSlot087();
    virtual void VirtualSlot088();
    virtual void VirtualSlot089();
    virtual void VirtualSlot090();
    virtual void VirtualSlot091();
    virtual void VirtualSlot092();
    virtual void VirtualSlot093();
    virtual void VirtualSlot094();
    virtual void VirtualSlot095();
    virtual void VirtualSlot096();
    virtual void VirtualSlot097();
    virtual void VirtualSlot098();
    virtual void VirtualSlot099();
    virtual void VirtualSlot100();
    virtual void VirtualSlot101();
    virtual void VirtualSlot102();
    virtual MagicSystem::SpellType GetSpellType() const;
    virtual void VirtualSlot104();
    virtual MagicSystem::CastingType GetCastingType() const;
    virtual void VirtualSlot106();
    virtual void VirtualSlot107();
    virtual void VirtualSlot108();
    virtual void VirtualSlot109();
    virtual void VirtualSlot110();
    virtual void VirtualSlot111();
    virtual void VirtualSlot112();
    virtual void VirtualSlot113();
    virtual void VirtualSlot114();
    virtual void VirtualSlot115();
    virtual void VirtualSlot116();
    virtual void VirtualSlot117();
    virtual void VirtualSlot118();
    virtual void VirtualSlot119();
    virtual float GetChargeTime() const;
};

namespace MagicUtilities {
bool UsesResourceOnRelease(const MagicItem* apSpell, MagicSystem::CastingSource aeSource);
}

// src: PC_PDB_2019 0x140c73880
bool MagicUtilities::UsesResourceOnRelease(const MagicItem* apSpell, MagicSystem::CastingSource aeSource) {
    if (!apSpell) {
        return false;
    }
    switch (apSpell->GetSpellType()) {
    case MagicSystem::SPELL_TYPE_SPELL:
    case MagicSystem::SPELL_TYPE_LESSER_POWER:
    case MagicSystem::SPELL_TYPE_POISON:
        return false;
    case MagicSystem::SPELL_TYPE_ENCHANTMENT:
    case MagicSystem::SPELL_TYPE_STAFF_ENCHANTMENT:
        break;
    default:
        return false;
    }
    if (apSpell->GetCastingType() == MagicSystem::CASTING_TYPE_CONSTANT_EFFECT || aeSource == MagicSystem::CASTING_SOURCE_INSTANT) {
        return false;
    }
    ActorValueInfo* pChargeAV;
    if (aeSource == MagicSystem::CASTING_SOURCE_LEFT_HAND) {
        pChargeAV = ActorValue::QInstance().pUnknown120;
    } else {
        pChargeAV = ActorValue::QInstance().pUnknown200;
    }
    if (pChargeAV && apSpell->GetChargeTime() == 0.0f && apSpell->GetCastingType() == MagicSystem::CASTING_TYPE_FIRE_AND_FORGET) {
        return true;
    }
    return false;
}
}   // namespace ns_MagicUtilities_UsesResourceOnRelease

// @f4 0x140c73f10  game/magic/MagicUtilities.cpp:212
typedef BSTArray<BSTSmartPointer<ActiveEffect, BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator> ActiveEffectArray;

// src: PC_PDB_2019 list type and array base, with the traversal depth inferred from its use.
class ActiveEffectList : public ActiveEffectArray
{
public:
    unsigned char traversalDepth;
};

// src: PC_PDB_2019 traversal specialization.
struct CountActorValueEffects
{
    const ActorValueInfo& arInfo;
    bool found;
};

// src: MagicTarget virtual interface through the active effect list accessor.
struct MagicTargetListAccess
{
    virtual ~MagicTargetListAccess();
    virtual bool AddTarget(MagicTarget::AddTargetData&);
    virtual TESObjectREFR* GetTargetStatsObject();
    virtual bool MagicTargetIsActor();
    virtual bool ActorCanUseMagic();
    virtual void InvalidateCommandedActorEffect(ActiveEffect*);
    virtual void OnEffectListChanged();
    virtual ActiveEffectList* GetActiveEffectList() const;

    bool HasActorValueEffect(const ActorValueInfo& info);
};

Modifiers* Actor_GetModifiers(Actor* actor, const ActorValueInfo& arInfo);
void BSTArray_ForEach_CountActorValueEffects(ActiveEffectArray* effects, CountActorValueEffects& visitor);

// src: reasoned name for the temporary actor value modifier.
const ACTOR_VALUE_MODIFIER kTemporaryModifier = AVM_TEMPORARY;

// src: PC_PDB_2019 traversal result type. This visitor continues the traversal.
namespace BSContainer
{
    enum ForEachResult { kStop, kContinue };
}

// src: Actor's reference and magic target base order.
struct ActorMagicTargetDispatch : TESObjectREFR, MagicTargetListAccess
{
};

// src: reasoned name for the active effect visitor query.
inline bool MagicTargetListAccess::HasActorValueEffect(const ActorValueInfo& info)
{
    CountActorValueEffects visitor = { info, false };
    ActiveEffectList* effects = GetActiveEffectList();
    if (!effects) {
        return false;
    }
    ++effects->traversalDepth;
    BSTArray_ForEach_CountActorValueEffects(effects, visitor);
    --effects->traversalDepth;
    return visitor.found;
}

// src: PC_PDB_2019 0x140c73f10
struct lambda_676bdbe26358cb721b8ba65552e2eb11
{
    Actor& actor;
    BSContainer::ForEachResult operator()(const ActorValueInfo& arInfo) const;
};

BSContainer::ForEachResult lambda_676bdbe26358cb721b8ba65552e2eb11::operator()(const ActorValueInfo& arInfo) const
{
    Modifiers* modifiers = Actor_GetModifiers(&actor, arInfo);
    if (!modifiers || 0.0f == modifiers->fModifiers[kTemporaryModifier]) {
        return BSContainer::kContinue;
    }

    if (reinterpret_cast<ActorMagicTargetDispatch&>(actor).HasActorValueEffect(arInfo)) {
        return BSContainer::kContinue;
    }
    actor.ModActorValue(kTemporaryModifier, arInfo, -modifiers->fModifiers[kTemporaryModifier]);
    return BSContainer::kContinue;
}
