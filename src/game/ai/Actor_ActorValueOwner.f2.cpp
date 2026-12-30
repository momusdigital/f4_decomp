// Functions of game/ai/Actor_ActorValueOwner in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "IKeywordFormBase.h"
#include "MagicTarget.h"
#include "BaseFormComponent.h"
#include <math.h>
#include <intrin.h>
#include "NiRefObject.h"
#include "Actor.h"
#include "NiPoint3.h"
#include "BSSpinLock.h"
#include "BSTSingletonImplicit.h"
#include "AIProcess.h"
#include "BSHandleRefObject.h"
#include "BSTEventSink.h"
#include "IAnimationGraphManagerHolder.h"
#include "ACTOR_VALUE_MODIFIER.h"
#include "ActorPackage.h"
#include "BSTEventSource.h"
#include "ActorState.h"
#include "fields/Actor.h"
#include "types/ExtraDataList.h"
#include "types/ActorPackageData.h"
#include "types/MiddleLowProcessData.h"
#include "types/MiddleHighProcessData.h"
#include "types/HighProcessData.h"
#include "types/TESObjectCELL.h"
#include "TESForm.h"
#include "types/TESFullName.h"
#include "types/TESDescription.h"
#include "types/CachedValues.h"
#include "types/BSAnimationGraphEvent.h"
#include "IPostAnimationChannelUpdateFunctor.h"
#include "types/BSMovementDataChangedEvent.h"
#include "types/BSTransformDeltaEvent.h"
#include "types/BSSubGraphActivationUpdate.h"
#include "types/MovementMessageUpdateRequestImmediate.h"
#include "types/BGSLocation.h"
#include "types/ActorMover.h"
#include "types/BGSKeyword.h"
#include "types/CombatController.h"
#include "types/TESFaction.h"
#include "types/TESRace.h"
#include "types/TESPackage.h"
#include "types/bhkCharacterMoveFinishEvent.h"
#include "types/bhkCharacterStateChangeEvent.h"

// @f4 0x140df6270  game/ai/Actor_ActorValueOwner.cpp:1531
namespace ns_Actor_RestoreHealth {
extern float fEssentialCompanionDeathTime_uValue_str;
__int64 BSTSingletonImplicit_ActorValue_QInstance(__int64);
__int64 BSTSingletonImplicit_ActorValue_QInstance(int);
float Actor_GetRestoreActorValueRate(__int64, __int64);
unsigned char Actor_UpdateRegenDelay(__int64, __int64, float);
float AIProcess_GetEssentialDownTimer(__int64);
void AIProcess_SetEssentialDownTimer(__int64, float);

struct Actor {
    virtual void s0(); virtual void s1(); virtual void s2(); virtual void s3();
    virtual void s4(); virtual void s5(); virtual void s6(); virtual void s7();
    virtual void apply(__int64 target, float amount);
};

void Actor_RestoreHealth(__int64 obj, float afSecondsElapsed)
{
    unsigned char flag = Actor_UpdateRegenDelay(obj, *(__int64*)(BSTSingletonImplicit_ActorValue_QInstance(obj) + 0xd8), afSecondsElapsed);
    __int64 ptr = *(__int64 *)&((fields::Actor *)obj)->pCurrentProcess;
    if (ptr != 0) {
        __int64 ptr2 = *(__int64*)(ptr + 0x58);
        if (ptr2 != 0) {
            unsigned int value = ((unsigned int)*(int*)(ptr2 + 0x2c) >> 21) & 1;
            if ((unsigned char)value != 0) {
                if (flag == 0) {
                    __int64 value2 = *(__int64*)(BSTSingletonImplicit_ActorValue_QInstance((int)value) + 0xd8);
                    float f = Actor_GetRestoreActorValueRate(obj, value2);
                    if (!(f <= (float)0))
                        ((Actor*)(obj + 0x58))->apply(value2, f * afSecondsElapsed);
                }
            }
        }
    }
    if (((unsigned int)*(int*)(obj + 0x130) & 1966080) == 917504) {
        if (((unsigned char)((unsigned int)*(int *)&((fields::Actor *)obj)->uiFlags >> 5) & 1) == 0) {
            if (((unsigned char)((unsigned int)*(int *)&((fields::Actor *)obj)->m_uFlags_Flags >> 26) & 1) != 0) {
                if (!(AIProcess_GetEssentialDownTimer(*(__int64 *)&((fields::Actor *)obj)->pCurrentProcess) > (float)0)) {
                    AIProcess_SetEssentialDownTimer(*(__int64 *)&((fields::Actor *)obj)->pCurrentProcess, fEssentialCompanionDeathTime_uValue_str);
                }
            }
        }
    }
}
}   // namespace ns_Actor_RestoreHealth

// @f4 0x140df66c0  game/ai/Actor_ActorValueOwner.cpp:1626
namespace ns_Actor_GetRestoreActorValueRate {
struct ActorValueInfo { int Kind() const { return *reinterpret_cast<const int*>(reinterpret_cast<const char*>(this) + 0x170); } };
struct Values {
    virtual ~Values();
    virtual float Current(ActorValueInfo*) = 0;
    virtual float Maximum(ActorValueInfo*) = 0;
};
struct Actor {
    template<class T> T& Field(size_t offset) { return *reinterpret_cast<T*>(reinterpret_cast<char*>(this) + offset); }
    Values& Statistics() { return Field<Values>(0x58); }
    bool InCombat() {
        typedef bool (*Query)(Actor*);
        return Field<Query*>(0)[0x7f0 / sizeof(Query)](this);
    }
    struct Process {
        unsigned Flags() const { return *reinterpret_cast<const unsigned*>(reinterpret_cast<const char*>(this) + 0x1a0); }
    };
};
struct Registry { ActorValueInfo* entries[92]; };
extern Registry* BSTSingletonImplicit_ActorValue_QInstance();
extern Actor* TESObjectREFR_pPlayerRefr;
extern void* pPlayer_2;
extern float fEssentialNonCombatHealRateBonus_uValue_str, fEssentialDownCombatHealthRegenMult_uValue_str, fBleedoutRate_uValue_str, fCombatActionPointsRegenRateMult_uValue_str, fEssentialNonCombatFatigueRate_uValue_str, fEssentialNonCombatRadsRate_uValue_str, fCombatConditionRegenRateMult_uValue_str;
bool Actor_GetEssential(Actor*, bool);
bool Actor_IsInCombatWithActor(Actor*, void*);
float Actor_GetBleedoutRate(Actor*);
void Actor_SetBleedoutRate(Actor*, float);
void* Actor_GetClass(Actor*);
void* Actor_GetActorBase(Actor*);
float AiFormulas_CalcBleedoutHealth(Values*, void*, void*);
float AiFormulas_AVDeriveRegenRate(Values*, ActorValueInfo*);
void BGSEntryPoint_HandleEntryPoint(int, Actor*, float*);


float Actor_GetRestoreActorValueRate(Actor* actor, ActorValueInfo* requested)
{
    float amount = 0.0f;
    ActorValueInfo* rate = 0;
    ActorValueInfo* multiplier = 0;
    ActorValueInfo* base = requested;
    float combatScale = 1.0f;
    float bonus = 0.0f;
    int entryPoint = 0x9e;
    if (requested == BSTSingletonImplicit_ActorValue_QInstance()->entries[27]) {
        ActorValueInfo* combatAttribute = BSTSingletonImplicit_ActorValue_QInstance()->entries[18];
        combatScale = actor->Statistics().Current(combatAttribute);
        if ((Actor_GetEssential(actor, true) && !actor->InCombat() && actor != TESObjectREFR_pPlayerRefr) && !(static_cast<unsigned char>(actor->Field<unsigned>(0x440) >> 8) & 1))
            bonus = fEssentialNonCombatHealRateBonus_uValue_str;
        unsigned state = (actor->Field<unsigned>(0x130) >> 17) & 15;
        if (state - 7 > 1) rate = BSTSingletonImplicit_ActorValue_QInstance()->entries[84]; else {
            if (combatScale == 0.0f) combatScale = fEssentialDownCombatHealthRegenMult_uValue_str;
            if ((static_cast<unsigned char>(actor->Field<unsigned>(0x43c) >> 5) & 1) ||
                ((static_cast<unsigned char>(actor->Field<unsigned>(0x2d0) >> 26) & 1) && actor->InCombat() && !Actor_IsInCombatWithActor(actor, pPlayer_2))) {
                bonus = 0.0f;
            } else {
                amount = Actor_GetBleedoutRate(actor);
                if (amount == 0.0f) {
                    float divisor = fBleedoutRate_uValue_str;
                    amount = AiFormulas_CalcBleedoutHealth(&actor->Statistics(), Actor_GetActorBase(actor), Actor_GetClass(actor)) / divisor;
                    Actor_SetBleedoutRate(actor, amount);
                }
            }
        }
        entryPoint = 6;
        multiplier = BSTSingletonImplicit_ActorValue_QInstance()->entries[28];
    } else if (requested == BSTSingletonImplicit_ActorValue_QInstance()->entries[1]) {
        rate = BSTSingletonImplicit_ActorValue_QInstance()->entries[85];
        multiplier = BSTSingletonImplicit_ActorValue_QInstance()->entries[86];
        combatScale = fCombatActionPointsRegenRateMult_uValue_str;
    } else if (requested == BSTSingletonImplicit_ActorValue_QInstance()->entries[60]) {
        if ((Actor_GetEssential(actor, true) && !actor->InCombat() && actor != TESObjectREFR_pPlayerRefr)) amount = fEssentialNonCombatFatigueRate_uValue_str;
        else {
            rate = BSTSingletonImplicit_ActorValue_QInstance()->entries[89];
            multiplier = BSTSingletonImplicit_ActorValue_QInstance()->entries[90];
            base = BSTSingletonImplicit_ActorValue_QInstance()->entries[59];
        }
    } else if (requested == BSTSingletonImplicit_ActorValue_QInstance()->entries[58]) {
        if ((Actor_GetEssential(actor, true) && !actor->InCombat() && actor != TESObjectREFR_pPlayerRefr)) amount = fEssentialNonCombatRadsRate_uValue_str;
        else {
            rate = BSTSingletonImplicit_ActorValue_QInstance()->entries[87];
            multiplier = BSTSingletonImplicit_ActorValue_QInstance()->entries[88];
            base = BSTSingletonImplicit_ActorValue_QInstance()->entries[57];
        }
    } else if (requested->Kind() == 5) {
        amount = AiFormulas_AVDeriveRegenRate(actor ? &actor->Statistics() : 0, BSTSingletonImplicit_ActorValue_QInstance()->entries[62]);
        rate = BSTSingletonImplicit_ActorValue_QInstance()->entries[62];
        multiplier = BSTSingletonImplicit_ActorValue_QInstance()->entries[91];
        combatScale = fCombatConditionRegenRateMult_uValue_str;
    }
    if (rate) {
        float percent = actor->Statistics().Current(rate) * 0.01f;
        if (percent > 0.0f && base) amount = actor->Statistics().Maximum(base) * percent;
    }
    if (amount > 0.0f) {
        if (actor->InCombat() && (requested != BSTSingletonImplicit_ActorValue_QInstance()->entries[27] || !(static_cast<unsigned char>(actor->Field<Actor::Process*>(0x418)->Flags() >> 19) & 1)))
            amount *= combatScale;
        if (entryPoint != 0x9e) BGSEntryPoint_HandleEntryPoint(entryPoint, actor, &amount);
        if (multiplier) amount *= actor->Statistics().Current(multiplier) * 0.01f;
    }
    return bonus + amount;
}
}   // namespace ns_Actor_GetRestoreActorValueRate

// @f4 0x140df7080  game/ai/Actor_ActorValueOwner.cpp:1768
struct VObject {
    virtual void Unk_00();
    virtual void Unk_01();
    virtual void Unk_02();
    virtual void Unk_03();
    virtual void Unk_04();
    virtual void Unk_05();
    virtual void Unk_06();
    virtual float Unk_07(int, __int64);
};
typedef void (*Callback)(__int64, int, __int64, float);

void Actor_RestoreActorValue(__int64 obj, __int64 obj2, float x)
{
    float f;
    f = x;
    if (!(f <= (float)0)) {
        if (((VObject*)obj)->Unk_07(2, obj2) < (float)0) goto done;
    }
    if (((unsigned char)((unsigned int)*(int*)(obj2 + 0x16c) >> 26) & 1) == 0) return;
    f = -(float)fabsf(f);
    done:
    ((Callback)*(__int64*)((char*)*(__int64*)obj + 0x30))(obj, 2, obj2, f);
    return;
}

// @f4 0x140df7140  game/ai/Actor_ActorValueOwner.cpp:433
namespace ns_Actor_ModActorValue_Actor_ActorValueOwner_2 {
enum ACTOR_VALUE_MODIFIER {
    AVM_PERMANENT,
    AVM_TEMPORARY,
    AVM_DAMAGE
};

class ActorValueInfo {
public:
    char formData[0x16c];
    uint32_t flags;

    bool DamageCanBePositive() const { return (flags >> 26) & 1; }
};

struct Modifiers {
    bool GetAllZero() const;

    float values[3];
};

class ActorValueStorage {
public:
    const Modifiers* GetModifiers(const ActorValueInfo& value) const;
    Modifiers* AddModifiers(const ActorValueInfo& value);
    void DeleteModifiers(const ActorValueInfo& value);
};

class ModActorValueFunctor {
public:
    Modifiers* modifiers;
    ACTOR_VALUE_MODIFIER type;
    float value;
};


class ActorValue : public BSTSingletonImplicit<ActorValue> {
public:
    char otherValues[0xd8];
    ActorValueInfo* health;
};

class Actor {
public:
    void ModActorValue(ACTOR_VALUE_MODIFIER type, const ActorValueInfo& value, float amount, Actor* source);

protected:
    Modifiers* GetLocalModifiers(const ActorValueInfo& value) const;
    template <class Functor>
    void AlterActorValue(const ActorValueInfo& value, Functor& change, Actor* source);

private:
    struct VTable {
        void* formAndReferenceMethods[0x110];
        void (*OnHealthDamage)(Actor*, Actor*, float);
        void* actorMethods[0x20];
        float (*AdjustDamageModifier)(Actor*, const ActorValueInfo&, float);
    };

    const VTable* vtable;
    char actorData[0x330];
    ActorValueStorage actorValues;
};

// src: PC_PDB_2019 0x140df7140
void Actor::ModActorValue(ACTOR_VALUE_MODIFIER aeModifier, const ActorValueInfo& arInfo, float afDelta, Actor* apSource)
{
    Modifiers* local = GetLocalModifiers(arInfo);
    Modifiers* modifiers = local ? local : const_cast<Modifiers*>(actorValues.GetModifiers(arInfo));
    if (!modifiers && afDelta != 0.0f) {
        local = GetLocalModifiers(arInfo);
        modifiers = local ? local : actorValues.AddModifiers(arInfo);
    }
    if (!modifiers) {
        return;
    }

    if (aeModifier == AVM_DAMAGE) {
        afDelta = vtable->AdjustDamageModifier(this, arInfo, afDelta);
    }
    float total = afDelta + modifiers->values[aeModifier];
    if (aeModifier == AVM_DAMAGE) {
        if (arInfo.DamageCanBePositive()) {
            if (total >= 0.0f) {
                goto checkEpsilon;
            }
            goto clampModifier;
        }
        if (total > 0.0f) {
            goto clampModifier;
        }
    }
checkEpsilon:
    if (total != 0.0f && !(fabsf(total) > 0.0001f)) {
    clampModifier:
        total = 0.0f;
    }

    ModActorValueFunctor procedure = {modifiers, aeModifier, total};
    AlterActorValue(arInfo, procedure, apSource);
    if (&arInfo == ActorValue::QInstance().health && afDelta < 0.0f) {
        vtable->OnHealthDamage(this, apSource, afDelta);
    }
    if (modifiers->GetAllZero() && !GetLocalModifiers(arInfo)) {
        actorValues.DeleteModifiers(arInfo);
    }
}
}   // namespace ns_Actor_ModActorValue_Actor_ActorValueOwner_2

// @f4 0x140df7350  game/ai/Actor_ActorValueOwner.cpp:180
namespace ns_Actor_HandleActorValueModified {
struct ActorValueInfo;
struct Actor;

struct ActorValueChangedEvent
{
    ActorValueInfo const* info;
    Actor* actor;
};

struct LocalActor
{
    uint8_t pad00[0x60];
    uint8_t eventSource[0xb0];
    uint8_t pad110[0x1f0];
    AIProcess* process;
};

struct LocalActorValueInfo
{
    uint8_t pad00[0x16c];
    uint32_t flags;
    uint32_t valueType;
};

float Actor_GetDamagedActorValueRegenDelay(Actor* actor, ActorValueInfo const& info);
float AIProcess_GetRegenDelay(AIProcess* process, ActorValueInfo const& info);
void AIProcess_SetRegenDelay(AIProcess* process, ActorValueInfo const& info, float delay);
void ActorValueInfo_CallModifiedCallback(ActorValueInfo const& info, Actor* actor, float originalValue, float delta, Actor* source);
void MagicTarget_AdjustResistedEffects(void* magicTarget, ActorValueInfo const& info);
void BSTEventSource_ActorValueEvents_ActorValueChangedEvent_Notify(void* eventSource, ActorValueChangedEvent const& event);

struct Actor
{
    void HandleActorValueModified(ActorValueInfo const& arInfo, float afOriginalValue, float afDelta, Actor* apSource);
};

// src: PC_PDB_2019 0x140df7350
void Actor::HandleActorValueModified(ActorValueInfo const& arInfo, float afOriginalValue, float afDelta, Actor* apSource)
{
    float delay = Actor_GetDamagedActorValueRegenDelay(this, arInfo);
    LocalActorValueInfo* info = (LocalActorValueInfo*)&arInfo;
    bool positive = ((info->flags >> 26) & 1) != 0;
    bool shouldUpdate;
    if (positive)
        shouldUpdate = afDelta > 0.0f;
    else
        shouldUpdate = afDelta < 0.0f;

    LocalActor* actor = (LocalActor*)this;
    if (actor->process && shouldUpdate)
    {
        float current = AIProcess_GetRegenDelay(actor->process, arInfo);
        if (current < delay)
            AIProcess_SetRegenDelay(actor->process, arInfo, delay);
    }

    ActorValueInfo_CallModifiedCallback(arInfo, this, afOriginalValue, afDelta, apSource);

    if (info->valueType == 4)
        MagicTarget_AdjustResistedEffects(actor->pad110, arInfo);

    ActorValueChangedEvent event;
    event.info = &arInfo;
    event.actor = this;
    BSTEventSource_ActorValueEvents_ActorValueChangedEvent_Notify(actor->eventSource, event);
}
}   // namespace ns_Actor_HandleActorValueModified

// @f4 0x140df76c0  game/ai/Actor_ActorValueOwner.cpp:2086
namespace ns_Actor_GetMobilityCrippled {
class Actor;


// src: PC_PDB_2019 (class name)
class ActorValueInfo;

// src: PC_PDB_2019 (class name).  GetActorValue is the second virtual.
class ActorValueOwner {
public:
    virtual ~ActorValueOwner();
    virtual float GetActorValue(const ActorValueInfo& akInfo) const;
};

// src: PC_PDB_2019 (class name).  Reasoned layout: the left and right mobility condition values.
class ActorValue {
public:
    uint8_t pad000[0x128];
    ActorValueInfo* pLeftMobilityCondition;   // 128
    uint8_t pad130[0x208 - 0x130];
    ActorValueInfo* pRightMobilityCondition;  // 208
};


// src: PC_PDB_2019 (namespace and function names)
namespace PowerArmor {
    unsigned char GetMobilityCrippled(const Actor& arActor);
}

// src: PC_PDB_2019 (class and member names).  Reasoned layout.
class Actor {
public:
    unsigned char GetMobilityCrippled() const;

    uint8_t pad000[0x58];
    ActorValueOwner kActorValueOwner;  // 58
    uint8_t pad060[0x100 - 0x60];
    ExtraDataList* pExtraList;         // 100
};

// src: PC_PDB_2019 0x140df76c0
unsigned char Actor::GetMobilityCrippled() const
{
    unsigned char ucCrippled = 0;
    if (pExtraList->GetPowerArmorRace())
        return PowerArmor::GetMobilityCrippled(*this);
    const ActorValueInfo& kLeft = *BSTSingletonImplicit<ActorValue>::QInstance().pLeftMobilityCondition;
    if (kActorValueOwner.GetActorValue(kLeft) <= 0.0f)
        ++ucCrippled;
    const ActorValueInfo& kRight = *BSTSingletonImplicit<ActorValue>::QInstance().pRightMobilityCondition;
    if (kActorValueOwner.GetActorValue(kRight) <= 0.0f)
        return ++ucCrippled;
    return ucCrippled;
}
}   // namespace ns_Actor_GetMobilityCrippled

// @f4 0x140df7870  game/ai/Actor_ActorValueOwner.cpp:2143
namespace ns_Actor_IsCrippled_ActorValueInfo {
// src: PC_PDB_2019 0x140df7870
// True when the limb AV is empty and ignore-crippled-limbs is zero.

class ActorValueInfo;

class ActorValue {
public:
	uint8_t _pad[248];
	ActorValueInfo* pIGNORE_CRIPPLED_LIMBS;
};


struct ActorValueOwner_vtbl {
	void* slot0;
	float (*GetValue)(void* self, const ActorValueInfo* apActorValue);
};

class ActorValueOwner {
public:
	ActorValueOwner_vtbl* __vftable;
};

class Actor {
public:
	uint8_t _pad[0x58];
	ActorValueOwner actorValueOwner;

	bool IsCrippled(const ActorValueInfo* apActorValue) const;
};

bool Actor::IsCrippled(const ActorValueInfo* apActorValue) const
{
	if (apActorValue) {
		const ActorValueOwner* owner = &actorValueOwner;
		float value = owner->__vftable->GetValue((void*)owner, apActorValue);
		if (!(value > 0.0f)) {
			ActorValue& av = BSTSingletonImplicit<ActorValue>::QInstance();
			float ignoreValue = owner->__vftable->GetValue((void*)owner, av.pIGNORE_CRIPPLED_LIMBS);
			if (ignoreValue == 0.0f) {
				return true;
			}
		}
		return false;
	}
	return false;
}
}   // namespace ns_Actor_IsCrippled_ActorValueInfo

// @f4 0x140df78f0  game/ai/Actor_ActorValueOwner.cpp:748
namespace ns_Actor_CarryWeightModifiedCallback {
// src: PC_PDB_2019 0x140df78f0
class ActorValueInfo;

struct Settings
{
    char pad[0x360];
    unsigned int uiFlags; // +0x360
    bool IsFlag1() const { return (uiFlags >> 1) & 1; }
};
extern Settings* pSaveLoadGame;

class TESObjectREFR
{
public:
    float GetWeightInContainer();
};

class Actor : public TESObjectREFR
{
public:
    void ForceUpdateCachedMovementType();
    void NotifyOfActorValueChanged(const ActorValueInfo& arInfo);
    static void CarryWeightModifiedCallback(Actor* apActor, const ActorValueInfo& arInfo, float afOriginalValue, float afDelta, Actor*);
};

class PlayerCharacter : public Actor
{
public:
    void CheckOverEncumbered(bool abForce);
};

extern Actor* TESObjectREFR_pPlayerRefr;           // the player as an Actor
extern PlayerCharacter* pPlayer_2; // PlayerCharacter singleton

void Actor::CarryWeightModifiedCallback(Actor* apActor, const ActorValueInfo& arInfo, float afOriginalValue, float afDelta, Actor*)
{
    if (!pSaveLoadGame->IsFlag1())
        apActor->ForceUpdateCachedMovementType();
    if (apActor == TESObjectREFR_pPlayerRefr && afDelta < 0.0f)
    {
        unsigned int uiWeight = (unsigned int)pPlayer_2->GetWeightInContainer();
        if (uiWeight <= (unsigned int)afOriginalValue && uiWeight > (unsigned int)(afOriginalValue + afDelta))
            pPlayer_2->CheckOverEncumbered(true);
    }
    apActor->NotifyOfActorValueChanged(arInfo);
}
}   // namespace ns_Actor_CarryWeightModifiedCallback

// @f4 0x140df7d80  game/ai/Actor_ActorValueOwner.cpp:1412
namespace ns_Actor_FatigueModifiedCallback {
class ActorValueInfo;


// The ActorValue singleton holds one ActorValueInfo pointer per actor value.
class ActorValue : public BSTSingletonImplicit<ActorValue>
{
public:
    ActorValueInfo* pABSORB_CHANCE;
    ActorValueInfo* pACTION_POINTS;
    ActorValueInfo* pAGGRESSION;
    ActorValueInfo* pAGILITY;
    ActorValueInfo* pAIM_STABILITY;
    ActorValueInfo* pALCHEMY;
    ActorValueInfo* pANIMATION_MULT;
    ActorValueInfo* pARMOR_PERKS;
    ActorValueInfo* pASSISTANCE;
    ActorValueInfo* pATTACK_DAMAGE_MULT;
    ActorValueInfo* pBLINDNESS;
    ActorValueInfo* pBLOCK;
    ActorValueInfo* pBLOODY_MESS;
    ActorValueInfo* pBOW_SPEED_BONUS;
    ActorValueInfo* pBOW_STAGGER_BONUS;
    ActorValueInfo* pBRAIN_CONDITION;
    ActorValueInfo* pCARRY_WEIGHT;
    ActorValueInfo* pCHARISMA;
    ActorValueInfo* pCOMBAT_HEALTH_REGEN_MULT;
    ActorValueInfo* pCONFIDENCE;
    ActorValueInfo* pCRITICAL_CHANCE;
    ActorValueInfo* pDAMAGE_RESISTANCE;
    ActorValueInfo* pDEAFNESS;
    ActorValueInfo* pENCHANTING;
    ActorValueInfo* pENDURANCE;
    ActorValueInfo* pENDURANCE_CONDITION;
    ActorValueInfo* pEXPERIENCE;
    ActorValueInfo* pHEALTH;
    ActorValueInfo* pHEAL_RATE_MULT;
    ActorValueInfo* pIDLE_CHATTER_TIME_MIN;
    ActorValueInfo* pIDLE_CHATTER_TIME_MAX;
    ActorValueInfo* pIGNORE_CRIPPLED_LIMBS;
    ActorValueInfo* pINTELLIGENCE;
    ActorValueInfo* pINVISIBILITY;
    ActorValueInfo* pKARMA;
    ActorValueInfo* pLEFT_ATTACK_CONDITION;
    ActorValueInfo* pLEFT_ITEM_CHARGE;
    ActorValueInfo* pLEFT_MOBILITY_CONDITION;
    ActorValueInfo* pLEFT_WEAPON_SPEED_MULT;
    ActorValueInfo* pLOCKPICKING;
    ActorValueInfo* pLUCK;
    ActorValueInfo* pMASS;
    ActorValueInfo* pMELEE_DAMAGE;
    ActorValueInfo* pMORALITY;
    ActorValueInfo* pMOVEMENT_NOISE_MULT;
    ActorValueInfo* pNIGHT_EYE_BONUS;
    ActorValueInfo* pPERCEPTION;
    ActorValueInfo* pPERCEPTION_CONDITION;
    ActorValueInfo* pPICKPOCKET;
    ActorValueInfo* pPOISON_RESISTANCE;
    ActorValueInfo* pPOWER_ARMOR_BATTERY;
    ActorValueInfo* pPOWER_ARMOR_HEAD_CONDITION;
    ActorValueInfo* pPOWER_ARMOR_TORSO_CONDITION;
    ActorValueInfo* pPOWER_ARMOR_LEFT_ARM_CONDITION;
    ActorValueInfo* pPOWER_ARMOR_RIGHT_ARM_CONDITION;
    ActorValueInfo* pPOWER_ARMOR_LEFT_LEG_CONDITION;
    ActorValueInfo* pPOWER_ARMOR_RIGHT_LEG_CONDITION;
    ActorValueInfo* pRAD_HEALTH_MAX;
    ActorValueInfo* pRADS;
    ActorValueInfo* pFATIGUE_AP_MAX;
};


class TESFile;
class TESFileContainer
{
public:
    TESFile** pFiles;  // name is a guess
};

class TESForm : public BaseFormComponent
{
public:
    TESFileContainer SourceFiles;
    unsigned int iFormFlags;
    unsigned int iFormID;
    unsigned short sInGameFormFlags;
    unsigned char cFormType;
};





class ActorValueOwner
{
public:
    virtual ~ActorValueOwner();
    virtual float GetActorValue(const ActorValueInfo& arInfo) const;  // parameter name is a guess
};

class BSActiveGraphIfInactiveEvent;
class BSAnimationGraphEvent;
namespace BGSInventoryListEvent { class Event; }
class TESObjectREFR : public TESForm,
                      public BSHandleRefObject,
                      public BSTEventSink<BSActiveGraphIfInactiveEvent>,
                      public BSTEventSink<BSAnimationGraphEvent>,
                      public BSTEventSink<BGSInventoryListEvent::Event>,
                      public IAnimationGraphManagerHolder,
                      public IKeywordFormBase,
                      public ActorValueOwner
{};

enum ACTOR_VALUE_MODIFIER { kDamage = 2 };  // enumerator name is a guess
class Actor : public TESObjectREFR
{
public:
    static void FatigueModifiedCallback(Actor*, const ActorValueInfo&, float, float, Actor*);
    void ModActorValue(ACTOR_VALUE_MODIFIER, const ActorValueInfo&, float, Actor*);
protected:
    static void CheckActorValueDamaged(Actor*, const ActorValueInfo&, float, float);
};

class BGSEntryPoint
{
public:
    enum ENTRY_POINT { kFatigueToAP = 0x9d };  // name guessed
    static bool HandleEntryPoint(ENTRY_POINT, Actor*, ...);
};

// src: PC_PDB_2019 0x140df7d80
void Actor::FatigueModifiedCallback(Actor* apActor, const ActorValueInfo& arInfo,
    float afOriginalValue, float afDelta, Actor* apActorSource)
{
    CheckActorValueDamaged(apActor, arInfo, afOriginalValue, afDelta);
    if (afDelta > 0.0f)
    {
        float ffatigueToAPMult = 0.0f;
        BGSEntryPoint::HandleEntryPoint(BGSEntryPoint::kFatigueToAP, apActor, &ffatigueToAPMult);
        if (ffatigueToAPMult != 0.0f)
        {
            const ActorValueInfo& actionPoints = *ActorValue::QInstance().pACTION_POINTS;
            apActor->ModActorValue(kDamage, actionPoints, ffatigueToAPMult * afDelta, apActor);
        }
    }

    const ActorValueInfo& fatigueAPMax = *ActorValue::QInstance().pFATIGUE_AP_MAX;
    float maxAP = apActor->GetActorValue(fatigueAPMax);
    const ActorValueInfo& actionPoints = *ActorValue::QInstance().pACTION_POINTS;
    float currentAP = apActor->GetActorValue(actionPoints);
    if (currentAP > maxAP)
    {
        const ActorValueInfo& value = *ActorValue::QInstance().pACTION_POINTS;
        apActor->ModActorValue(kDamage, value, maxAP - currentAP, apActorSource);
    }
}
}   // namespace ns_Actor_FatigueModifiedCallback

// @f4 0x140df7e70  game/ai/Actor_ActorValueOwner.cpp:1447
namespace ns_Actor_RadsModifiedCallback {
class ActorValueInfo;

class ActorValueOwner {
public:
    virtual ~ActorValueOwner();
    virtual float GetActorValue(const ActorValueInfo& value) const;
};


class ActorValue : public BSTSingletonImplicit<ActorValue> {
public:
    static const ActorValueInfo& GetHealth() { return *QInstance().health; }
    static const ActorValueInfo& GetRadHealthMax() { return *QInstance().radHealthMax; }

private:
    char precedingHealth[0xd8];
    ActorValueInfo* health;
    char precedingRadHealthMax[0x1c8 - 0xe0];
    ActorValueInfo* radHealthMax;
};

class Actor;

class BGSEntryPoint {
public:
    enum ENTRY_POINT { kSetRadsToHealthMult = 0x65 };
    static bool HandleEntryPoint(ENTRY_POINT entryPoint, Actor* actor, ...);
};

enum ACTOR_VALUE_MODIFIER { kDamage = 2 };

class Actor {
public:
    static void RadsModifiedCallback(Actor* actor, const ActorValueInfo& value, float oldValue, float delta,
                                     Actor* source);
    void ModActorValue(ACTOR_VALUE_MODIFIER modifier, const ActorValueInfo& value, float delta, Actor* source);

protected:
    static void CheckActorValueDamaged(Actor* actor, const ActorValueInfo& value, float oldValue, float delta);

private:
    struct VirtualFunctions {
        void (*precedingFunctions[0x880 / sizeof(void*)])();
        void (*killIfHealthDepleted)(Actor* actor, Actor* source, float excessDamage);
    };

    const VirtualFunctions* virtualFunctions;
    char precedingActorValueOwner[0x58 - sizeof(VirtualFunctions*)];
    ActorValueOwner actorValueOwner;
};

class PlayerCharacter : public Actor {
public:
    void UpdatePipboyRadNeedle();
};

extern "C" Actor* TESObjectREFR_pPlayerRefr;
extern "C" PlayerCharacter* pPlayer_2;

// src: PC_PDB_2019 0x140df7e70
void Actor::RadsModifiedCallback(Actor* apActor, const ActorValueInfo& arInfo, float afOriginalValue, float delta, Actor* apActorSource)
{
    CheckActorValueDamaged(apActor, arInfo, afOriginalValue, delta);
    if (apActor == TESObjectREFR_pPlayerRefr) {
        pPlayer_2->UpdatePipboyRadNeedle();
    }

    if (delta > 0.0f) {
        float multiplier = 0.0f;
        BGSEntryPoint::HandleEntryPoint(BGSEntryPoint::kSetRadsToHealthMult, apActor, &multiplier);
        if (multiplier != 0.0f) {
            apActor->ModActorValue(kDamage, ActorValue::GetHealth(), multiplier * delta, apActor);
        }
    }

    const float maximum = apActor->actorValueOwner.GetActorValue(ActorValue::GetRadHealthMax());
    const float health = apActor->actorValueOwner.GetActorValue(ActorValue::GetHealth());
    if (health > maximum) {
        const ActorValueInfo& healthValue = ActorValue::GetHealth();
        const float adjustment = maximum - health;
        apActor->ModActorValue(kDamage, healthValue, adjustment, apActorSource);
    } else if (health < 0.0f) {
        apActor->virtualFunctions->killIfHealthDepleted(apActor, apActorSource, -health);
    }
}
}   // namespace ns_Actor_RadsModifiedCallback

// @f4 0x140df8180  game/ai/Actor_ActorValueOwner.cpp:1864
namespace ns_Actor_ParalysisModifiedCallback {
class ActorValueInfo;
class Actor
{
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38, unk40, unk48, unk50, unk58;
    uint64_t unk60, unk68, unk70, unk78, unk80, unk88, unk90, unk98, unka0, unka8, unkb0, unkb8;
    uint64_t unkc0, unkc8, unkd0, unkd8, unke0, unke8, unkf0, unkf8, unk100, unk108, unk110, unk118;
    uint64_t unk120, unk128, unk130, unk138, unk140, unk148, unk150, unk158, unk160, unk168, unk170, unk178;
    uint64_t unk180, unk188, unk190, unk198, unk1a0, unk1a8, unk1b0, unk1b8, unk1c0, unk1c8, unk1d0, unk1d8;
    uint64_t unk1e0, unk1e8, unk1f0, unk1f8, unk200, unk208, unk210, unk218, unk220, unk228, unk230, unk238;
    uint64_t unk240, unk248, unk250, unk258, unk260, unk268, unk270, unk278, unk280, unk288, unk290, unk298;
    uint64_t unk2a0, unk2a8, unk2b0, unk2b8, unk2c0, unk2c8;
    unsigned int updateFlags;       // 0x2d0
};

// Actor value callback: sets the highest update flag of the actor when the value leaves zero, clears it when it returns.
void Actor_ParalysisModifiedCallback(Actor* apActor, const ActorValueInfo&, float afOriginalValue, float afDelta)
{
    if (afOriginalValue == 0.0f)
    {
        if (afDelta != 0.0f)
            apActor->updateFlags |= 0x80000000;
    }
    else if (afOriginalValue + afDelta == 0.0f)
    {
        apActor->updateFlags &= 0x7fffffff;
    }
}
}   // namespace ns_Actor_ParalysisModifiedCallback

// @f4 0x140df81e0  game/ai/Actor_ActorValueOwner.cpp:1882
class ActorValueInfo;


// Actor value callback: bit 1 of the magic target flags is set while the value is not zero.
void Actor_InvisibilityModifiedCallback(Actor* actor, const ActorValueInfo&, float oldValue, float change)
{
    if (actor && change != 0.0f)
    {
        if (oldValue == 0.0f)
            actor->ucFlags |= 2;
        else if (oldValue == -change)
            actor->ucFlags &= ~2;
    }
}

// @f4 0x140df8260  game/ai/Actor_ActorValueOwner.cpp:1917
void Actor_ResetArmorRating(void* a, void* b, void* c, float d);
struct Inner { void** a; };
struct Outer { Inner* inner; };
void BSTArray_ForEach_lambda_9e2b9b08(void* list, Outer* f);
extern char* BSTSingletonSDMBase_pinstanceS_ProcessLists;

void Actor_DamageResistanceModifiedCallback(void* a, void* b, void* c, float d)
{
	if (a && d != 0.0f) {
		Actor_ResetArmorRating(a, b, c, d);
		Inner inner;
		inner.a = &a;
		Outer outer;
		outer.inner = &inner;
		BSTArray_ForEach_lambda_9e2b9b08(BSTSingletonSDMBase_pinstanceS_ProcessLists + 0x40, &outer);
	}
}

// @f4 0x140df8360  game/ai/Actor_ActorValueOwner.cpp:1963
class ActorValueInfo;


// Actor value callback: flight is blocked while the value is above zero.
void Actor_BlockFlyingModifiedCallback(Actor* actor, const ActorValueInfo&, float oldValue, float change)
{
    if (oldValue == 0.0f && change > 0.0f)
        actor->bFlightBlocked = true;
    else if (oldValue > 0.0f && oldValue + change <= 0.0f)
        actor->bFlightBlocked = false;
}

// @f4 0x140df90e0  game/ai/Actor_ActorValueOwner.cpp:144
namespace ns_Actor_GetDamagedActorValueRegenDelay {
// src: PC_PDB_2019 0x140df90e0
extern float fDamagedAVRegenDelay_uValue_str; // default damaged regen delay setting value
extern float fDamagedConditionRegenDelay_uValue_str;
extern float fDamagedHealthRegenDelay_uValue_str;
extern float fDamagedAPRegenDelay_uValue_str;
extern float fDamagedStaminaRegenDelay_uValue_str;
extern float fDamagedRadsRegenDelay_uValue_str;

class ActorValueInfo
{
public:
    char pad[0x170];
    unsigned int eType;   // +0x170
};


class ActorValue
{
public:
    char pad00[8];
    ActorValueInfo* pAV008;   // +0x08
    char pad10[0x80];
    ActorValueInfo* pAV090;   // +0x90
    char pad98[0x40];
    ActorValueInfo* pAV0d8;   // +0xd8
    char pade0[0xf0];
    ActorValueInfo* pAV1d0;   // +0x1d0
    char pad1d8[0x68];
    ActorValueInfo* pAV240;   // +0x240
};

class ActorValueOwner
{
public:
    virtual void Fn00();
    virtual float GetActorValue(const ActorValueInfo& arInfo) const; // slot 1
};

class Actor
{
public:
    float GetDamagedActorValueRegenDelay(const ActorValueInfo& arInfo) const;
    char pad00[0x58];
    ActorValueOwner kValues;  // +0x58
};

float Actor::GetDamagedActorValueRegenDelay(const ActorValueInfo& arInfo) const
{
    float fDelay = fDamagedAVRegenDelay_uValue_str;
    if (arInfo.eType == 5)
        return fDamagedConditionRegenDelay_uValue_str;
    if (&arInfo == BSTSingletonImplicit<ActorValue>::QInstance().pAV0d8)
    {
        const ActorValueInfo* pHealth = BSTSingletonImplicit<ActorValue>::QInstance().pAV090;
        if (kValues.GetActorValue(*pHealth) == 0.0f)
            return fDamagedHealthRegenDelay_uValue_str;
        return 0.0f;
    }
    if (&arInfo == BSTSingletonImplicit<ActorValue>::QInstance().pAV008)
        return fDamagedAPRegenDelay_uValue_str;
    if (&arInfo == BSTSingletonImplicit<ActorValue>::QInstance().pAV240)
        return fDamagedStaminaRegenDelay_uValue_str;
    if (&arInfo == BSTSingletonImplicit<ActorValue>::QInstance().pAV1d0)
        return fDamagedRadsRegenDelay_uValue_str;
    return fDelay;
}
}   // namespace ns_Actor_GetDamagedActorValueRegenDelay

// @f4 0x140df9200  game/ai/Actor_ActorValueOwner.cpp:611
namespace ns_Actor_CheckClampDamageModifier {
class ActorValueInfo {
public:
  char definition[0x16c];
  unsigned uFlags;
  bool flag(unsigned bit) const { return ((uFlags >> bit) & 1) != 0; }
};
class ActorValue {
public:
  ActorValueInfo *pABSORB_CHANCE, *pACTION_POINTS;
  char values[0xd8 - 16];
  ActorValueInfo *pHEALTH;
  char limbValues[0x1c8 - 0xe0];
  ActorValueInfo *pRAD_HEALTH_MAX, *pFatigue, *pFATIGUE_AP_MAX;
  char resistance[0x270 - 0x1e0];
  ActorValueInfo *pWARD_POWER;
};
extern ActorValue &BSTSingletonImplicit_ActorValue_QInstance();
class ActorValueOwner {
public:
  virtual ~ActorValueOwner();
  virtual float GetValue(const ActorValueInfo &) const;
  virtual float GetPermanentValue(const ActorValueInfo &) const;
  virtual void SetBase();
  virtual void Modify();
  virtual void Restore();
  virtual void Set();
  virtual float GetModifier(unsigned, const ActorValueInfo &) const;
};
class Actor;
extern bool Actor_GetEssential(const Actor *, bool);
extern bool Actor_IsImmobile(const Actor *);
extern float AIProcess_GetEssentialDownTimer(AIProcess *);
extern void Actor_SetEssentialDown(Actor *, bool);
extern Actor *TESObjectREFR_pPlayerRefr;
extern float fEssentialNPCMinimumHealth_uValue_str;
class Actor {
public:
  struct Methods {
    void *actorMethods[254];
    bool (*inBleedout)(Actor *);
  };
  char reference[0x58 - 8];
  ActorValueOwner values;
  char aiState[0x300 - 0x60];
  AIProcess *pCurrentProcess;
  char processState[0x43c - 0x308];
  unsigned uiFlags;
  bool hasFlag(unsigned bit) const { return ((uiFlags >> bit) & 1) != 0; }

protected:
  virtual float CheckClampDamageModifier(const ActorValueInfo &, float);
};
// src: PC_PDB_2019 0x140df9200
float Actor::CheckClampDamageModifier(const ActorValueInfo &arInfo,
                                      float afDelta) {
  const float origDelta = afDelta;
  float clamped = afDelta;
  if (origDelta < 0 && arInfo.flag(25)) {
    float current = values.GetModifier(1, arInfo);
    current += values.GetPermanentValue(arInfo);
    float available = values.GetModifier(2, arInfo) + current;
    if (available < -clamped) {
      clamped = -available;
      if (arInfo.flag(20))
        clamped += 1;
    } else if (arInfo.flag(20) && available + origDelta < 1)
      clamped += available + origDelta;
  }
  afDelta = clamped;
  if (Actor_GetEssential(this, true) && &arInfo == BSTSingletonImplicit_ActorValue_QInstance().pHEALTH &&
      origDelta < 0) {
    ActorValueInfo *hpInfo = BSTSingletonImplicit_ActorValue_QInstance().pHEALTH;
    float hp = values.GetValue(*hpInfo);
    if (hp + origDelta < fEssentialNPCMinimumHealth_uValue_str) {
      if (hp > fEssentialNPCMinimumHealth_uValue_str)
        afDelta = -(hp - fEssentialNPCMinimumHealth_uValue_str);
      else if (!(*reinterpret_cast<Methods *const *>(this))->inBleedout(this) &&
               this != TESObjectREFR_pPlayerRefr && !Actor_IsImmobile(this) && !hasFlag(5) &&
               pCurrentProcess && AIProcess_GetEssentialDownTimer(pCurrentProcess) <= 0) {
        Actor_SetEssentialDown(this, false);
        afDelta = 0;
      } else
        afDelta = -0.001f;
    }
  }
  if (&arInfo == BSTSingletonImplicit_ActorValue_QInstance().pHEALTH && origDelta > 0) {
    ActorValueInfo *hpInfo = BSTSingletonImplicit_ActorValue_QInstance().pHEALTH;
    float hp = values.GetValue(*hpInfo);
    ActorValueInfo *limitInfo = BSTSingletonImplicit_ActorValue_QInstance().pRAD_HEALTH_MAX;
    float limit = values.GetValue(*limitInfo);
    if (hp + afDelta > limit)
      afDelta = limit - hp;
  }
  if (&arInfo == BSTSingletonImplicit_ActorValue_QInstance().pACTION_POINTS && origDelta > 0) {
    ActorValueInfo *apInfo = BSTSingletonImplicit_ActorValue_QInstance().pACTION_POINTS;
    float ap = values.GetValue(*apInfo);
    ActorValueInfo *limitInfo = BSTSingletonImplicit_ActorValue_QInstance().pFATIGUE_AP_MAX;
    float limit = values.GetValue(*limitInfo);
    if (ap + afDelta > limit)
      afDelta = limit - ap;
  }
  return afDelta;
}
}   // namespace ns_Actor_CheckClampDamageModifier

// @f4 0x140df9500  game/ai/Actor_ActorValueOwner.cpp:841
namespace ns_Actor_CheckActorValueDamaged_float {

class ActorValueInfo {
public:
    bool IsDamageInverted() const { return (uFlags >> 26) & 1; }

private:
    char precedingFields[0x16c];
    unsigned int uFlags;
};

enum ACTOR_VALUE_MODIFIER { kPermanentModifier, kTemporaryModifier };

class ActorValueOwner {
public:
    virtual ~ActorValueOwner();
    virtual float GetActorValue(const ActorValueInfo&) const;
    virtual float GetPermanentActorValue(const ActorValueInfo&) const;
    virtual float GetBaseActorValue(const ActorValueInfo&) const;
    virtual void SetBaseActorValue(const ActorValueInfo&, float);
    virtual void ModBaseActorValue(const ActorValueInfo&, float);
    virtual void ModActorValue(ACTOR_VALUE_MODIFIER, const ActorValueInfo&, float);
    virtual float GetActorValueModifier(ACTOR_VALUE_MODIFIER, const ActorValueInfo&) const;
};

class TESObjectREFRPrimary {
public:
    virtual ~TESObjectREFRPrimary();

private:
    char precedingFields[0x50];
};

class TESObjectREFR : public TESObjectREFRPrimary, public ActorValueOwner {
    char referenceFields[0xb0];
};

class Actor : public TESObjectREFR {
protected:
    static void CheckActorValueDamaged(Actor*, const ActorValueInfo&, float, float);
    float GetUncachedPermanentActorValue(const ActorValueInfo&) const;

private:
    char precedingProcessFields[0x1f0];
    AIProcess* pCurrentProcess;
};

class PlayerCharacter : public Actor {
public:
    void HandleAttributeDamaged(const ActorValueInfo&, float);
};

extern "C" Actor* TESObjectREFR_pPlayerRefr;
extern "C" PlayerCharacter* pPlayer_2;
extern "C" void SetCachedValueFlag(Actor*, const ActorValueInfo&, bool);

// src: PC_PDB_2019 0x140df9500
void Actor::CheckActorValueDamaged(Actor* apActor, const ActorValueInfo& arInfo, float afOriginalValue, float afDelta)
{
    if (apActor) {
        if (apActor->pCurrentProcess) {
            const float newValue = afOriginalValue + afDelta;
            float undamagedValue = apActor->GetActorValueModifier(kTemporaryModifier, arInfo);
            undamagedValue += apActor->GetUncachedPermanentActorValue(arInfo);
            bool damaged = !(afDelta >= 0.0f) && !(newValue >= undamagedValue);
            bool restored = afDelta > 0.0f && !(newValue < undamagedValue);
            if (arInfo.IsDamageInverted()) {
                damaged = afDelta > 0.0f && newValue > undamagedValue;
                restored = !(afDelta >= 0.0f) && newValue == undamagedValue;
            }
            if (damaged) {
                SetCachedValueFlag(apActor, arInfo, true);
                if (apActor == TESObjectREFR_pPlayerRefr && undamagedValue > 0.0f) {
                    pPlayer_2->HandleAttributeDamaged(arInfo, newValue / undamagedValue);
                }
            } else if (restored) {
                SetCachedValueFlag(apActor, arInfo, false);
            }
        }
    }
}
}   // namespace ns_Actor_CheckActorValueDamaged_float

// @f4 0x140dfa1f0  game/ai/Actor_ActorValueOwner.cpp:2128
struct Iface58 {
    virtual void v00();
    virtual float Check(void* obj);
};

struct Owner {
    uint8_t pad00[0x58];
    Iface58 iface;
};

struct Target {
    uint8_t pad00[0x100];
    void* obj100;
};

struct CheckFunctor {
    bool* flag;
    Owner* owner;
};

extern "C" bool Actor_ActorValueOwner_lambda_2ce5df49_operator_call(CheckFunctor* self, const Target* target) {
    void* obj = target->obj100;
    *self->flag = obj && self->owner->iface.Check(obj) <= 0.0f;
    return !*self->flag;
}

// @f4 0x140dfa9b0  game/ai/Actor_ActorValueOwner.cpp:215
namespace ns_Actor_AlterActorValue_ModActorValueFunctor {
class Actor;
class ActorValueInfo;
class CachedActorValues;
extern "C" void CachedValues_SetActorValueDirty(CachedActorValues*, const ActorValueInfo&);
extern "C" void CachedValues_SetPermanentActorValueDirty(CachedActorValues*, const ActorValueInfo&);

class ActorValueInfo {
public:
    bool CachesBaseValue() const { return flags.cacheBase; }
    bool CachesCurrentValue() const { return flags.cacheCurrent; }
    unsigned GetDependentCount() const { return dependentCount; }
    const ActorValueInfo* GetDependent(unsigned index) const
    {
        return index < dependentCount ? dependents[index] : 0;
    }

private:
    char beforeDependents[0x78];
    ActorValueInfo* dependents[30];
    char beforeFlags[4];
    struct {
        unsigned other : 4;
        unsigned cacheBase : 1;
        unsigned cacheCurrent : 1;
    } flags;
    char beforeDependentCount[4];
    unsigned dependentCount;
};

class ActorValueOwner {
public:
    virtual ~ActorValueOwner();
    virtual float GetActorValue(const ActorValueInfo&) const;
};

class TESObjectREFRPrimary {
public:
    virtual ~TESObjectREFRPrimary();

private:
    char beforeActorValueOwner[0x50];
};

class TESObjectREFR : public TESObjectREFRPrimary, public ActorValueOwner {};

class AIProcess {
    char beforeCachedValues[0x58];

public:
    CachedActorValues* cachedValues;
};

class ActorValueStorage {
public:
    void RemoveBaseActorValue(const ActorValueInfo&);
};


class ModActorValueFunctor {
public:
    float operator()()
    {
        const float oldValue = modifiers[modifier];
        modifiers[modifier] = newValue;
        return newValue - oldValue;
    }

private:
    float* modifiers;
    ACTOR_VALUE_MODIFIER modifier;
    float newValue;
};

namespace ActorUtils {
bool CanAlterActorValue(Actor&, const ActorValueInfo&);
}

class Actor : public TESObjectREFR {
public:
    void HandleActorValueModified(const ActorValueInfo&, float, float, Actor*);

protected:
    template <class Functor> void AlterActorValue(const ActorValueInfo&, Functor&, Actor*);

private:
    void InvalidateCachedActorValue(const ActorValueInfo& info)
    {
        if (currentProcess && currentProcess->cachedValues) {
            if (info.CachesBaseValue())
                CachedValues_SetActorValueDirty(currentProcess->cachedValues, info);
            if (info.CachesCurrentValue())
                CachedValues_SetPermanentActorValueDirty(currentProcess->cachedValues, info);
        }
    }

    char beforeProcess[0x2a0];
    AIProcess* currentProcess;
    char beforeActorValueStorage[0x30];
    ActorValueStorage actorValueStorage;
};

// src: PC_PDB_2019 0x140dfa9b0
template <>
void Actor::AlterActorValue<ModActorValueFunctor>(const ActorValueInfo& info, ModActorValueFunctor& modify, Actor* source)
{
    if (ActorUtils::CanAlterActorValue(*this, info)) {
        const float previousValue = GetActorValue(info);
        const float delta = modify();
        InvalidateCachedActorValue(info);
        for (unsigned index = 0; index < info.GetDependentCount(); ++index) {
            if (const ActorValueInfo* dependent = info.GetDependent(index)) {
                InvalidateCachedActorValue(*dependent);
                actorValueStorage.RemoveBaseActorValue(*dependent);
            }
        }
        if (delta != 0.0f)
            HandleActorValueModified(info, previousValue, delta, source);
    }
}
}   // namespace ns_Actor_AlterActorValue_ModActorValueFunctor

// @f4 0x140dfab30  game/ai/Actor_ActorValueOwner.cpp:215
namespace ns_Actor_AlterActorValue_ModBaseActorValueFunctor {
// Only the members this function needs; layouts and names from the PC_PDB_2019 pack types.
// Base classes are declared so that the fields read here sit at their real offsets.

class Actor;
class ActorValueInfo;

class TESFileArray;




class ActorValueInfo : public TESForm, public TESFullName, public TESDescription
{
public:
    uint64_t uiUnknown48;   // pModifiedCallback (std::function) storage, not used here
    uint64_t uiUnknown50;   // meaning unknown
    uint64_t uiUnknown58;   // meaning unknown
    uint64_t uiUnknown60;   // meaning unknown
    uint64_t uiUnknown68;   // cFormEditorID (BSStringT) data, not used here
    uint64_t uiUnknown70;   // cFormEditorID length fields, not used here
    const ActorValueInfo* pDependentActorValues[15];  // +78 (fixed array in the pdb)
    uint64_t uiUnknownF0;   // pDerivationFunction (std::function) storage, not used here
    uint64_t uiUnknownF8;   // meaning unknown
    uint64_t uiUnknown100;  // meaning unknown
    uint64_t uiUnknown108;  // meaning unknown
    const char* sEnumNames[10];               // +110 (fixed array in the pdb)
    const char* strAbbreviation;              // +160 BGSLocalizedString
    int iOldActorValue;                       // +168
    unsigned int uFlags;                      // +16C
    unsigned int eAVType;                     // +170 ActorValue::AVType
    unsigned int uiNumDependentActorValues;   // +174
    unsigned int uiEnumCount;                 // +178
    int iFullCacheIndex;                      // +17C
    int iPermanentCacheIndex;                 // +180

    // Names are guesses: flag 0x10 pairs with iFullCacheIndex, flag 0x20 with iPermanentCacheIndex.
    bool IsFullCached() const { return (uFlags & 0x10) != 0; }
    bool IsPermanentCached() const { return (uFlags & 0x20) != 0; }
};

class ModBaseActorValueFunctor
{
public:
    float operator()();

    Actor* pOwner;                // +00
    const ActorValueInfo* pInfo;  // +08
    float fDelta;                 // +10
};


// Both named CachedValues::SetPermanentActorValueDirty in the 2019 symbols; not bound in the symbol map.
void CachedValues_SetActorValueDirty(CachedValues* pCachedValues, const ActorValueInfo& arInfo);
void CachedValues_SetPermanentActorValueDirty(CachedValues* pCachedValues, const ActorValueInfo& arInfo);



class ActorValueStorage
{
public:
    void RemoveBaseActorValue(const ActorValueInfo& arInfo);
};






class ActorValueOwner
{
public:
    virtual ~ActorValueOwner();
    virtual float GetActorValue(const ActorValueInfo& arInfo) const;
};

class BSActiveGraphIfInactiveEvent;
namespace BGSInventoryListEvent { class Event; }
namespace ActorValueEvents { class ActorValueChangedEvent; }

class TESObjectREFR : public TESForm,
                      public BSHandleRefObject,
                      public BSTEventSink<BSActiveGraphIfInactiveEvent>,
                      public BSTEventSink<BSAnimationGraphEvent>,
                      public BSTEventSink<BGSInventoryListEvent::Event>,
                      public IAnimationGraphManagerHolder,
                      public IKeywordFormBase,
                      public ActorValueOwner,
                      public BSTEventSource<ActorValueEvents::ActorValueChangedEvent>
{
public:
    TESObjectCELL* pParentCell;  // +B8
    uint64_t uiUnknownC0;   // meaning unknown
    uint64_t uiUnknownC8;   // meaning unknown
    uint64_t uiUnknownD0;   // meaning unknown
    uint64_t uiUnknownD8;   // meaning unknown
    uint64_t uiUnknownE0;   // meaning unknown
    uint64_t uiUnknownE8;   // meaning unknown
    uint64_t uiUnknownF0;   // meaning unknown
    uint64_t uiUnknownF8;   // meaning unknown
    uint64_t uiUnknown100;  // meaning unknown
    uint64_t uiUnknown108;  // meaning unknown
};




class bhkNonSupportContactEvent;
namespace PerkValueEvents { class PerkValueChangedEvent; class PerkEntryUpdatedEvent; }
class ActorCPMEvent;
class MovementControllerNPC;

namespace ActorUtils
{
    bool CanAlterActorValue(Actor& arActor, const ActorValueInfo& arInfo);
}

class Actor : public TESObjectREFR,
              public MagicTarget,
              public ActorState,
              public BSTEventSink<BSMovementDataChangedEvent>,
              public BSTEventSink<BSTransformDeltaEvent>,
              public BSTEventSink<BSSubGraphActivationUpdate>,
              public BSTEventSink<bhkCharacterMoveFinishEvent>,
              public BSTEventSink<bhkNonSupportContactEvent>,
              public BSTEventSink<bhkCharacterStateChangeEvent>,
              public IPostAnimationChannelUpdateFunctor,
              public BSTEventSource<MovementMessageUpdateRequestImmediate>,
              public BSTEventSource<PerkValueEvents::PerkValueChangedEvent>,
              public BSTEventSource<PerkValueEvents::PerkEntryUpdatedEvent>,
              public BSTEventSource<ActorCPMEvent>
{
public:
    void HandleActorValueModified(const ActorValueInfo& arInfo, float afOldValue, float afDelta, Actor* apSource);

protected:
    template <class FUNCTOR>
    void AlterActorValue(const ActorValueInfo& arInfo, FUNCTOR& functor, Actor* apSource);

public:
    unsigned int m_uFlags;                        // +2D0 NiTFlags<unsigned int, Actor>
    float fUpdateTargetTimer;                     // +2D4
    NiPoint3 EditorLocCoord;                      // +2D8
    NiPoint3 EditorLocRot;                        // +2E4
    TESForm* pEditorLocForm;                      // +2F0
    BGSLocation* pEditorLocation;                 // +2F8
    AIProcess* pCurrentProcess;                   // +300
    ActorMover* pActorMover;                      // +308
    BGSKeyword* pSpeakingAnimArchType;            // +310
    MovementControllerNPC* spMovementController;  // +318 BSTSmartPointer
    TESPackage* pInitialPackage;                  // +320
    CombatController* pCombatController;          // +328
    TESFaction* pVendorFaction;                   // +330
    ActorValueStorage AVStorage;                  // +338
};

// src: PC_PDB_2019 0x140dfab30
template <class FUNCTOR>
void Actor::AlterActorValue(const ActorValueInfo& arInfo, FUNCTOR& functor, Actor* apSource)
{
    if (!ActorUtils::CanAlterActorValue(*this, arInfo))
        return;

    float fOldValue = GetActorValue(arInfo);
    float fDelta = functor();

    if (pCurrentProcess && pCurrentProcess->pCachedValues)
    {
        if (arInfo.IsFullCached())
            CachedValues_SetActorValueDirty(pCurrentProcess->pCachedValues, arInfo);
        if (arInfo.IsPermanentCached())
            CachedValues_SetPermanentActorValueDirty(pCurrentProcess->pCachedValues, arInfo);
    }

    for (unsigned int i = 0; i < arInfo.uiNumDependentActorValues; ++i)
    {
        const ActorValueInfo* pDependent = i < arInfo.uiNumDependentActorValues ? arInfo.pDependentActorValues[i] : 0;
        if (pDependent)
        {
            if (pCurrentProcess && pCurrentProcess->pCachedValues)
            {
                if (pDependent->IsFullCached())
                    CachedValues_SetActorValueDirty(pCurrentProcess->pCachedValues, *pDependent);
                if (pDependent->IsPermanentCached())
                    CachedValues_SetPermanentActorValueDirty(pCurrentProcess->pCachedValues, *pDependent);
            }
            AVStorage.RemoveBaseActorValue(*pDependent);
        }
    }

    if (fDelta != 0.0f)
        HandleActorValueModified(arInfo, fOldValue, fDelta, apSource);
}

template void Actor::AlterActorValue<ModBaseActorValueFunctor>(const ActorValueInfo& arInfo,
                                                                ModBaseActorValueFunctor& functor, Actor* apSource);
}   // namespace ns_Actor_AlterActorValue_ModBaseActorValueFunctor

// @f4 0x140dfaca0  game/ai/Actor_ActorValueOwner.cpp:215
namespace ns_Actor_AlterActorValue_SetBaseActorValueFunctor {
class Actor;
class ActorValueInfo {
public:
  char pad0[0x78];
  ActorValueInfo *pDependentActorValues[15];
  char padF0[0x16c - 0xf0];
  unsigned uiFlags;
  unsigned uiPad170;
  unsigned uiNumDependentActorValues;

  bool GetPermanentDirtyA() const throw() { return (uiFlags >> 4) & 1; }
  bool GetPermanentDirtyB() const throw() { return (uiFlags >> 5) & 1; }
  ActorValueInfo *GetDependentActorValue(unsigned i) const throw() {
    return i < uiNumDependentActorValues ? pDependentActorValues[i] : 0;
  }
};
class ActorValueStorage {
public:
  bool GetBaseValueAt(const ActorValueInfo &arInfo, float &arResult) const throw();
  void SetBaseActorValue(const ActorValueInfo &arInfo, float afValue) throw();
  void RemoveBaseActorValue(const ActorValueInfo &arInfo) throw();
};
extern void CachedValues_SetActorValueDirty(CachedValues *self, const ActorValueInfo &arInfo) throw();
extern void CachedValues_SetPermanentActorValueDirty(CachedValues *self, const ActorValueInfo &arInfo) throw();
class ActorValueOwner {
public:
  virtual ~ActorValueOwner();
  virtual float GetActorValue(const ActorValueInfo &arInfo);
};
class TESObjectREFRBase {
public:
  virtual ~TESObjectREFRBase();
  char pad8[0x50];
};
namespace ActorUtils {
bool CanAlterActorValue(Actor &arActor, const ActorValueInfo &arInfo) throw();
}
class Actor : public TESObjectREFRBase, public ActorValueOwner {
public:
  char pad60[0x300 - 0x60];
  AIProcess *pCurrentProcess;
  char pad308[0x338 - 0x308];
  ActorValueStorage AVStorage;

  void HandleActorValueModified(const ActorValueInfo &arInfo,
                                float afOriginalValue, float afDelta,
                                Actor *apSource) throw();
  void SetPermanentActorValueDirty(const ActorValueInfo &arInfo) throw() {
    if (pCurrentProcess && pCurrentProcess->pCachedValues) {
      if (arInfo.GetPermanentDirtyA())
        CachedValues_SetActorValueDirty(pCurrentProcess->pCachedValues, arInfo);
      if (arInfo.GetPermanentDirtyB())
        CachedValues_SetPermanentActorValueDirty(pCurrentProcess->pCachedValues, arInfo);
    }
  }

protected:
  template <class T>
  void AlterActorValue(const ActorValueInfo &arInfo, T &functor,
                       Actor *apSource);
};
class SetBaseActorValueFunctor {
public:
  Actor *pActor;
  const ActorValueInfo *pInfo;
  float fValue;

  float operator()() const throw() {
    float fOldValue = 0.0f;
    pActor->AVStorage.GetBaseValueAt(*pInfo, fOldValue);
    pActor->AVStorage.SetBaseActorValue(*pInfo, fValue);
    return fValue - fOldValue;
  }
};

// src: PC_PDB_2019 0x140dfaca0
template <class T>
void Actor::AlterActorValue(const ActorValueInfo &arInfo, T &functor,
                            Actor *apSource) {
  if (!ActorUtils::CanAlterActorValue(*this, arInfo))
    return;
  float fOriginalValue = GetActorValue(arInfo);
  float fDelta = functor();
  SetPermanentActorValueDirty(arInfo);
  for (unsigned i = 0; i < arInfo.uiNumDependentActorValues; ++i) {
    ActorValueInfo *pDependent = arInfo.GetDependentActorValue(i);
    if (pDependent) {
      SetPermanentActorValueDirty(*pDependent);
      AVStorage.RemoveBaseActorValue(*pDependent);
    }
  }
  if (fDelta != 0.0f)
    HandleActorValueModified(arInfo, fOriginalValue, fDelta, apSource);
}
template void Actor::AlterActorValue<SetBaseActorValueFunctor>(
    const ActorValueInfo &, SetBaseActorValueFunctor &, Actor *);
}   // namespace ns_Actor_AlterActorValue_SetBaseActorValueFunctor
