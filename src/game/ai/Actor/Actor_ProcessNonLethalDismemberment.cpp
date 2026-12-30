#include "f4_common.h"
#include "IKeywordFormBase.h"
#include "BSFixedString.h"
#include "NiRefObject.h"
#include "TESForm.h"
#include "BSHandleRefObject.h"
#include "shared/BGSLocalizedString.h"

class ActorValueInfo;
class BGSAction;

enum ACTOR_VALUE_MODIFIER
{
    kDamage = 2 // src: reasoned from the actor value modifier argument
};

// src: PC_PDB_2019 vtable and the actor value calls
class ActorValueOwner
{
public:
    virtual ~ActorValueOwner();
    virtual float GetActorValue(const ActorValueInfo& value) const;
    virtual float GetPermanentActorValue(const ActorValueInfo& value) const;
    virtual float GetBaseActorValue(const ActorValueInfo& value) const;
    virtual void SetBaseActorValue(const ActorValueInfo& value, float amount);
    virtual void ModBaseActorValue(const ActorValueInfo& value, float amount);
    virtual void ModActorValue(ACTOR_VALUE_MODIFIER modifier, const ActorValueInfo& value, float amount);
};

class IAnimationGraphManagerHolder { public: virtual ~IAnimationGraphManagerHolder(); };
struct BSActiveGraphIfInactiveEvent;
struct BSAnimationGraphEvent;
namespace BGSInventoryListEvent { struct Event; }
template <class Event>
class BSTEventSink { public: virtual ~BSTEventSink(); };

// src: PC_PDB_2019 inheritance and vtable size, with unresolved slots retained
class TESObjectREFR : public TESForm,
                      public BSHandleRefObject,
                      public BSTEventSink<BSActiveGraphIfInactiveEvent>,
                      public BSTEventSink<BSAnimationGraphEvent>,
                      public BSTEventSink<BGSInventoryListEvent::Event>,
                      public IAnimationGraphManagerHolder,
                      public IKeywordFormBase,
                      public ActorValueOwner
{
public:
    virtual void UnresolvedSlot74();
    virtual void UnresolvedSlot75();
    virtual void UnresolvedSlot76();
    virtual void UnresolvedSlot77();
    virtual void UnresolvedSlot78();
    virtual void UnresolvedSlot79();
    virtual void UnresolvedSlot80();
    virtual void UnresolvedSlot81();
    virtual void UnresolvedSlot82();
    virtual void UnresolvedSlot83();
    virtual void UnresolvedSlot84();
    virtual void UnresolvedSlot85();
    virtual void UnresolvedSlot86();
    virtual void UnresolvedSlot87();
    virtual void UnresolvedSlot88();
    virtual void UnresolvedSlot89();
    virtual bool IsDismembermentExempt() const; // src: reasoned from the dismemberment exclusion
    virtual void UnresolvedSlot91();
    virtual void UnresolvedSlot92();
    virtual void UnresolvedSlot93();
    virtual void UnresolvedSlot94();
    virtual void UnresolvedSlot95();
    virtual void UnresolvedSlot96();
    virtual void UnresolvedSlot97();
    virtual void UnresolvedSlot98();
    virtual void UnresolvedSlot99();
    virtual void UnresolvedSlot100();
    virtual void UnresolvedSlot101();
    virtual void UnresolvedSlot102();
    virtual void UnresolvedSlot103();
    virtual void UnresolvedSlot104();
    virtual void UnresolvedSlot105();
    virtual void UnresolvedSlot106();
    virtual void UnresolvedSlot107();
    virtual void UnresolvedSlot108();
    virtual void UnresolvedSlot109();
    virtual void UnresolvedSlot110();
    virtual void UnresolvedSlot111();
    virtual void UnresolvedSlot112();
    virtual void UnresolvedSlot113();
    virtual void UnresolvedSlot114();
    virtual void UnresolvedSlot115();
    virtual void UnresolvedSlot116();
    virtual void UnresolvedSlot117();
    virtual void UnresolvedSlot118();
    virtual void UnresolvedSlot119();
    virtual void UnresolvedSlot120();
    virtual void UnresolvedSlot121();
    virtual void UnresolvedSlot122();
    virtual void UnresolvedSlot123();
    virtual void UnresolvedSlot124();
    virtual void UnresolvedSlot125();
    virtual void UnresolvedSlot126();
    virtual void UnresolvedSlot127();
    virtual void UnresolvedSlot128();
    virtual void UnresolvedSlot129();
    virtual void UnresolvedSlot130();
    virtual void UnresolvedSlot131();
    virtual void UnresolvedSlot132();
    virtual void UnresolvedSlot133();
    virtual void UnresolvedSlot134();
    virtual void UnresolvedSlot135();
    virtual void UnresolvedSlot136();
    virtual void UnresolvedSlot137();
    virtual void UnresolvedSlot138();
    virtual void UnresolvedSlot139();
    virtual void UnresolvedSlot140();
    virtual void UnresolvedSlot141();
    virtual void UnresolvedSlot142();
    virtual void UnresolvedSlot143();
    virtual void UnresolvedSlot144();
    virtual void UnresolvedSlot145();
    virtual void UnresolvedSlot146();
    virtual void UnresolvedSlot147();
    virtual void UnresolvedSlot148();
    virtual void UnresolvedSlot149();
    virtual void UnresolvedSlot150();
    virtual void UnresolvedSlot151();
    virtual void UnresolvedSlot152();
    virtual void UnresolvedSlot153();
    virtual void UnresolvedSlot154();
    virtual void UnresolvedSlot155();
    virtual void UnresolvedSlot156();
    virtual void UnresolvedSlot157();
    virtual void UnresolvedSlot158();
    virtual void UnresolvedSlot159();
    virtual void UnresolvedSlot160();
    virtual void UnresolvedSlot161();
    virtual void UnresolvedSlot162();
    virtual void UnresolvedSlot163();
    virtual void UnresolvedSlot164();
    virtual void UnresolvedSlot165();
    virtual void UnresolvedSlot166();
    virtual void UnresolvedSlot167();
    virtual void UnresolvedSlot168();
    virtual void UnresolvedSlot169();
    virtual void UnresolvedSlot170();
    virtual void UnresolvedSlot171();
    virtual void UnresolvedSlot172();
    virtual void UnresolvedSlot173();
    virtual void UnresolvedSlot174();
    virtual void UnresolvedSlot175();
    virtual void UnresolvedSlot176();
    virtual void UnresolvedSlot177();
    virtual void UnresolvedSlot178();
    virtual void UnresolvedSlot179();
    virtual void UnresolvedSlot180();
    virtual void UnresolvedSlot181();
    virtual void UnresolvedSlot182();
    virtual void UnresolvedSlot183();
    virtual void UnresolvedSlot184();
    virtual void UnresolvedSlot185();
    virtual void UnresolvedSlot186();
    virtual void UnresolvedSlot187();
    virtual void UnresolvedSlot188();
    virtual void UnresolvedSlot189();
    virtual void UnresolvedSlot190();
    virtual void UnresolvedSlot191();
    virtual bool IsDead(bool countEssentialDown) const; // src: PC_PDB_2019 0x14040f520
    virtual void UnresolvedSlot193();
    virtual void UnresolvedSlot194();
    virtual void UnresolvedSlot195();
    virtual void UnresolvedSlot196();
    virtual void UnresolvedSlot197();

private:
    uint64_t unresolved60;
    uint64_t unresolved68;
    uint64_t unresolved70;
    uint64_t unresolved78;
    uint64_t unresolved80;
    uint64_t unresolved88;
    uint64_t unresolved90;
    uint64_t unresolved98;
    uint64_t unresolvedA0;
    uint64_t unresolvedA8;
    uint64_t unresolvedB0;
    uint64_t unresolvedB8;
    uint64_t unresolvedC0;
    uint64_t unresolvedC8;
    uint64_t unresolvedD0;
    uint64_t unresolvedD8;
    uint64_t unresolvedE0;
    uint64_t unresolvedE8;
    uint64_t unresolvedF0;
    uint64_t unresolvedF8;
    uint64_t unresolved100;
    uint64_t unresolved108;

};

// src: PC_PDB_2019 base classes and the actor life-state comparison
class MagicTarget
{
public:
    virtual ~MagicTarget();

private:
    uint64_t unresolved08;
    uint64_t unresolved10;

};


class ActorState
{
public:
    virtual ~ActorState();

protected:
    enum
    {
        kLifeStateMask = 0x1e00000,
        kEssentialDown = 7 << 21
    };

    uint32_t actorState;
    uint32_t actorStateFlags;
};

namespace BGSBodyPartDefs
{
    // src: PC_PDB_2019 BGSBodyPart member layout
    struct HitReactionData
    {
        uint64_t unresolved00;
        uint64_t unresolved08;
        uint64_t unresolved10;
        uint64_t unresolved18;
        uint64_t unresolved20;
    };
}


class TESModel : public BaseFormComponent
{
    BSFixedString model;
    uint64_t unresolved10;
    uint64_t unresolved18;
    uint64_t unresolved20;
    uint64_t unresolved28;
};

// src: PC_PDB_2019 member layout and the body part actor value lookup
class BGSBodyPart
{
public:
    struct PART_DATA
    {
        uint64_t unresolved00;
        uint64_t unresolved08;
        uint64_t unresolved10;
        uint64_t unresolved18;
        uint64_t unresolved20;
        uint64_t unresolved28;
        uint64_t unresolved30;
        uint64_t unresolved38;
        uint64_t unresolved40;
        uint64_t unresolved48;
        uint64_t unresolved50;
        uint64_t unresolved58;
        uint64_t unresolved60;
        uint64_t unresolved68;
        uint64_t unresolved70;
        uint64_t unresolved78;

        ActorValueInfo* pActorValue;
    };

    BSFixedString NodeName;
    BSFixedString TargetName;
    BSFixedString HitReactionVariablePrefix;
    BGSBodyPartDefs::HitReactionData RuntimeHitReactionData;
    BGSLocalizedString PartName;
    BSFixedString GoreObjectName;
    TESModel ExplosionSpecialDebris;
    PART_DATA Data;

    ActorValueInfo* GetActorValue() const { return Data.pActorValue; }   // src: reasoned name (the part's actor value)
};

// src: PC_PDB_2019 0x14006b1f0
template <class T>
class BSTSingletonImplicit
{
public:
    static T& QInstance();
};

// src: reasoned from the paired dismemberment checks and actor value lookups
class ActorValue : public BSTSingletonImplicit<ActorValue>
{
public:
    ActorValueInfo* unresolved00;
    ActorValueInfo* unresolved08;
    ActorValueInfo* unresolved10;
    ActorValueInfo* unresolved18;
    ActorValueInfo* unresolved20;
    ActorValueInfo* unresolved28;
    ActorValueInfo* unresolved30;
    ActorValueInfo* unresolved38;
    ActorValueInfo* unresolved40;
    ActorValueInfo* unresolved48;
    ActorValueInfo* unresolved50;
    ActorValueInfo* unresolved58;
    ActorValueInfo* unresolved60;
    ActorValueInfo* unresolved68;
    ActorValueInfo* unresolved70;
    ActorValueInfo* unresolved78;
    ActorValueInfo* unresolved80;
    ActorValueInfo* unresolved88;
    ActorValueInfo* unresolved90;
    ActorValueInfo* unresolved98;
    ActorValueInfo* unresolvedA0;
    ActorValueInfo* unresolvedA8;
    ActorValueInfo* unresolvedB0;
    ActorValueInfo* unresolvedB8;
    ActorValueInfo* unresolvedC0;
    ActorValueInfo* unresolvedC8;
    ActorValueInfo* unresolvedD0;
    ActorValueInfo* unresolvedD8;
    ActorValueInfo* unresolvedE0;
    ActorValueInfo* unresolvedE8;
    ActorValueInfo* unresolvedF0;
    ActorValueInfo* unresolvedF8;
    ActorValueInfo* unresolved100;
    ActorValueInfo* unresolved108;
    ActorValueInfo* unresolved110;
    ActorValueInfo* pArmCondition;
    ActorValueInfo* unresolved120;
    ActorValueInfo* pLegCondition;
    ActorValueInfo* unresolved130;
    ActorValueInfo* unresolved138;
    ActorValueInfo* unresolved140;
    ActorValueInfo* unresolved148;
    ActorValueInfo* unresolved150;
    ActorValueInfo* unresolved158;
    ActorValueInfo* unresolved160;
    ActorValueInfo* unresolved168;
    ActorValueInfo* unresolved170;
    ActorValueInfo* unresolved178;
    ActorValueInfo* unresolved180;
    ActorValueInfo* unresolved188;
    ActorValueInfo* unresolved190;
    ActorValueInfo* unresolved198;
    ActorValueInfo* unresolved1A0;
    ActorValueInfo* unresolved1A8;
    ActorValueInfo* unresolved1B0;
    ActorValueInfo* unresolved1B8;
    ActorValueInfo* unresolved1C0;
    ActorValueInfo* unresolved1C8;
    ActorValueInfo* unresolved1D0;
    ActorValueInfo* unresolved1D8;
    ActorValueInfo* unresolved1E0;
    ActorValueInfo* unresolved1E8;
    ActorValueInfo* unresolved1F0;
    ActorValueInfo* pAlternateArmCondition;
    ActorValueInfo* unresolved200;
    ActorValueInfo* pAlternateLegCondition;

};

// src: PC_PDB_2019 Actor base layout and member declarations
class Actor : public TESObjectREFR, public MagicTarget, public ActorState
{
public:
    void ProcessNonLethalDismemberment(BGSBodyPart* apBodyPart);
    bool PerformAction(BGSAction* action, TESObjectREFR* target);
    void DropAddOnObjects();
};

namespace ActorUtils
{
    // src: PC_PDB_2019 0x140ca6590
    void UnequipItems(Actor& actor, const ActorValueInfo& value);
}

extern BGSAction* ActionLegsCritical_pForm;

// src: PC_PDB_2019 0x140d9e520
void Actor::ProcessNonLethalDismemberment(BGSBodyPart* apBodyPart)
{
    const ActorValueInfo* partValue = apBodyPart ? apBodyPart->GetActorValue() : nullptr;
    if (!partValue)
        return;

    if (IsDead(false))
        return;
    if (IsDismembermentExempt())
        return;

    if ((partValue == ActorValue::QInstance().pLegCondition ||
         partValue == ActorValue::QInstance().pAlternateLegCondition) &&
        (actorState & kLifeStateMask) != kEssentialDown)
    {
        PerformAction(ActionLegsCritical_pForm, nullptr);

        // Q14: the game reads each condition value twice (once per argument) before either call.
        const ActorValueInfo& legValue = *ActorValue::QInstance().pLegCondition;
        const ActorValueInfo& legDamage = *ActorValue::QInstance().pLegCondition;
        ModActorValue(kDamage, legDamage, -GetActorValue(legValue));
        const ActorValueInfo& alternateValue = *ActorValue::QInstance().pAlternateLegCondition;
        const ActorValueInfo& alternateDamage = *ActorValue::QInstance().pAlternateLegCondition;
        ModActorValue(kDamage, alternateDamage, -GetActorValue(alternateValue));
        return;
    }

    if (partValue == ActorValue::QInstance().pArmCondition ||
        partValue == ActorValue::QInstance().pAlternateArmCondition)
    {
        if (partValue == ActorValue::QInstance().pAlternateArmCondition)
            DropAddOnObjects();
        ActorUtils::UnequipItems(*this, *partValue);
    }
}
