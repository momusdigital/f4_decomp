// CombatFormulas: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "shared/BGSObjectInstanceT.h"
#include "shared/TESObjectWEAP.h"

class Actor;
class ActorValueInfo;
class ActorValueOwner;
class BGSAttackData;
class BGSBodyPart;
class BGSEquipIndex;
class BGSExplosion;
class BGSObjectInstance;
class HitData;
class TESAmmo;
class TESCombatStyle;
class TESForm;
class TESObjectREFR;
class TESObjectWEAP;

class CombatFormulas
{
public:
    static float GetDamageSkillMultiplier(const ActorValueOwner *, float);
    static float CalcWeaponDamage(TESForm *, TESForm *, const BGSObjectInstanceT<TESObjectWEAP> &, const TESAmmo *);
    static float CalcWeaponDamage(const TESForm *, void *, const TESAmmo *, float, float);
    static float CalcWeaponDamage(const TESForm *, void *, float, float);
    static float CalcWeaponAttacksPerSecond(TESForm *, const BGSObjectInstanceT<TESObjectWEAP> &);
    static float CalcWeaponAccuracy(const BGSObjectInstanceT<TESObjectWEAP> &, Actor *);
    static float CalcCombatWeaponDPS(TESForm *, TESForm *, const BGSObjectInstanceT<TESObjectWEAP> &, const TESAmmo *, TESCombatStyle *);
    static float CalcWeaponAnimationSpeed(const Actor *, const BGSObjectInstanceT<TESObjectWEAP> &, BGSEquipIndex);
    static float CalcResistedPercentage(const ActorValueInfo &, float, float);
    static float CalcBashDamage(ActorValueOwner *, const BGSObjectInstance &);
    static float CalcBlock(float, float, float, bool, bool, bool);
    static float CalcWeaponReach(float);
    static int CalcAttackStagger(ActorValueOwner *, ActorValueOwner *, const BGSObjectInstance &);
    static int CalcExplosionStagger(ActorValueOwner *, BGSExplosion *, float);
    static int CalcStagger(ActorValueOwner *, ActorValueOwner *, int);
    static float CalcAttackActionPointsDrain(ActorValueOwner *, BGSAttackData *, const BGSObjectInstanceT<TESObjectWEAP> &);
    static float CalcBlockActionPointsDrain(const HitData &);
    static bool CheckKnockdown(ActorValueOwner *, int);
    static float GetKnockbackSpeed(ActorValueOwner *, int);
    static float GetRandomBetween(float, float);
    static float GetArrowWeaponSpeedMult(float);
    static float GetDeathForce(float, bool);
    static void CheckDismemberOrExplode(Actor *, const BGSObjectInstanceT<TESObjectWEAP> &, int, int, int, bool, float, bool &, bool &);
    static float CalcExplosionPower(float, float, float);
    static float CalcExplosionPowerDistance(float, float, float);
    static float CalcExplosionDamageDistance(float, float, float, float);
    static float GetGrenadeBounceTime(ActorValueOwner *);
    static bool GetVATSKillCamera(unsigned short, unsigned short);
    static int GetScreenSplatterCount(float);
    static float CalcTargetedLimbDamage(Actor &, const BGSBodyPart &, float, void *);
    static float GetVATSChanceToHit(TESObjectREFR &, BGSObjectInstanceT<TESObjectWEAP>, const BGSBodyPart *, float);
    static float CalculateActorAimStability(const Actor &);
    static float CalculateAimModelWobble(Actor &);
    static float CalculateAimCrippleWobble(const Actor &);
    static bool IsConditionCrippled(const Actor &, const ActorValueInfo &);
    static unsigned int GetNumCrippledAttackConditions(const Actor &);
    static float CalcWeaponRangeDamageMult(Actor *, const BGSObjectInstanceT<TESObjectWEAP> &, float);
    static float CalcScopeSteadyActionPointDrain(Actor &, float);
    static float GetWeaponDisplayDamage(const BGSObjectInstanceT<TESObjectWEAP> &, const TESAmmo *, float);
    static float GetWeaponDisplayRange(const BGSObjectInstanceT<TESObjectWEAP> &);
    static float GetWeaponDisplayRateOfFire(const TESObjectWEAP &, void *);
    static float GetWeaponDisplayAccuracy(const BGSObjectInstanceT<TESObjectWEAP> &, Actor *);

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    static float CalcWeaponDamagePerSecond(TESForm *, TESForm *, const BGSObjectInstanceT<TESObjectWEAP> &, const TESAmmo *);
    static float CalcArmorSkillFactor(const ActorValueOwner *, float);
    static float GetArrowGravity(float, float, int);
    static float CalcArrowPower(float, float);
    static float GetArrowPowerSpeedMult(float);
    static float GetInitialTargetValue(float, float, float, float, float);
    static float GetBaseChanceToHitFromSize(float);
    static float CalculateActorAccuracyMult(const Actor &);
    static unsigned int GetNumCrippledForCondition(const Actor &, const ActorValueInfo &);
    static void CalcWeaponRanges(Actor *, const BGSObjectInstanceT<TESObjectWEAP> &, float &, float &);
};   // 0x1
