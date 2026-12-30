// CombatAIFormulas: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "shared/BGSObjectInstanceT.h"
#include "shared/TESObjectWEAP.h"

class Actor;
class ActorValueInfo;
class BGSAttackData;
class BGSEquipIndex;
class CombatRange;
class MagicItem;
class NiPoint3;
class TESObjectREFR;

class CombatAIFormulas
{
public:
    static float CalcDefensiveMultOffset(Actor *);
    static float CalcModifiedOffensiveMult(Actor *);
    static float CalcGroupOffensiveMult(const Actor *);
    static void CalcAdvanceRanges(Actor *, Actor *, CombatRange &);
    static float CalcFallbackChance(Actor *);
    static float CalcFallbackDistance(Actor *);
    static float CalcFallbackWaitTime(Actor *);
    static float CalcCircleChance(Actor *);
    static float CalcCircleAngle(Actor *, Actor *);
    static float CalcFlankDistance(Actor *, Actor *);
    static float CalcDistractChance(Actor *, Actor *);
    static float CalcDistractDistance(Actor *, Actor *);
    static unsigned int CalcThrowMaxTargets(Actor *);
    static float CalcRelentDistance(Actor *, Actor *);
    static float CalcGoCloseIfNotHittingDistance(Actor *, Actor *);
    static float CalcCrouchTime(Actor *);
    static void CalcOptimalRanges(Actor *, const NiPoint3 &, CombatRange &);
    static void CalcActiveOptimalRanges(Actor *, const NiPoint3 &, CombatRange &);
    static float CalcOptimalMaxRange(Actor &, const NiPoint3 &);
    static float CalcFindAttackLocationSearchDistance(Actor *);
    static void CalcCoverRanges(Actor *, const NiPoint3 &, CombatRange &);
    static float CalcCoverSearchDistance(Actor *);
    static float CalcCoverWaitTime(Actor *);
    static float CalcCoverAttackTime(Actor *);
    static float CalcCoverAttackStopChance(Actor *);
    static float CalcCoverBlindFireChance(Actor *);
    static float CalcCoverBlindFireTime();
    static float CalcCoverChangeCoverChance();
    static float CalcCoverPairedRushChance(Actor *);
    static float CalcOrbitTime(Actor *);
    static float CalcGroundAttackTime(Actor *);
    static float CalcPerchAttackTime(Actor *);
    static float CalcMeleeAttackChance(Actor *, Actor *);
    static float CalcAttackChance(Actor *, Actor *, BGSAttackData *);
    static float CalcMeleeRetargetAttackChance(Actor *);
    static float CalcBlockAttackChance(Actor *);
    static float CalcBlockChance(Actor *);
    static float CalcBlockStartDistance(Actor *, Actor *);
    static float CalcBlockStopDistance(Actor *, Actor *);
    static float CalcBlockTime(Actor *);
    static float CalcRangedModifiedOffensiveMult(Actor &);
    static float CalcRangedBowAttackHoldTime(Actor *, Actor *);
    static float CalcRangedGunFireWaitTime(Actor *, const BGSObjectInstanceT<TESObjectWEAP> &);
    static float CalcRangedGunSuppressionFireWaitTime(Actor *, const BGSObjectInstanceT<TESObjectWEAP> &);
    static float CalcRangedGunBurstFireTime(Actor *, Actor *, const BGSObjectInstanceT<TESObjectWEAP> &);
    static float CalcRangedGunSuppressionBurstFireTime(Actor *, Actor *, const BGSObjectInstanceT<TESObjectWEAP> &);
    static float CalcRangedGunCooldownTime(Actor *, const BGSObjectInstanceT<TESObjectWEAP> &);
    static float CalcRangedGunRecoil(Actor *, const BGSObjectInstanceT<TESObjectWEAP> &);
    static float CalcRangedGunAccurateRange(Actor &, TESObjectREFR *, const BGSObjectInstanceT<TESObjectWEAP> &);
    static float CalcTimeUntilReload(Actor *, const BGSObjectInstanceT<TESObjectWEAP> &, BGSEquipIndex);
    static float CalcTimeUntilReload(Actor *);
    static float CalcCastOffensiveImmediateMagicChance(Actor *);
    static float CalcCastOffensiveImmediateMagicHoldTime(Actor *, Actor *);
    static float CalcCastOffensiveConcentrationMagicChance(Actor *);
    static float CalcCastOffensiveConcentrationMagicCastTime(Actor *, const MagicItem *);
    static float CalcCastOffensiveConcentrationMagicWaitTime(Actor *, const MagicItem *);
    static float CalcRestorePercentage(Actor *, const ActorValueInfo *);
    static float CalcRestoreRestrictTime(const ActorValueInfo *);
    static float CalcDetectionRange(Actor &, Actor &);
    static float CalcMinimumRange(Actor *);
    static float CalcOptimalRangeMult(Actor *);
    static void CalcEffectiveDistance(Actor *, Actor *, float &, float &);
    static float CalcDesiredRangeScoreMult(Actor *);
    static void CalcAcquireObjectRanges(Actor *, Actor *, CombatRange &);
    static float CalcPathRefLocationUpdateTime(Actor *, TESObjectREFR *);
    static float CalcEvadeChance(Actor *);
    static float Interpolate(float, float, float, float, float, float, float);
    static float Interpolate(float, float, float, float);
    static float Interpolate(float, float, float, float, float);
    static float Interpolate(float, float, float);
    static float Approach(float, float, float);

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    static float CalcOffensiveMult(Actor *);
    static float CalcDefensiveMult(Actor *);
    static float CalcOffensiveMultOffset(Actor *);
    static float CalcModifiedOffensiveMultOffset(Actor *);
    static float CalcModifiedDefensiveMultOffset(Actor *);
    static float CalcBackoffChance();
    static float CalcCircleDistantChance(Actor *);
    static float CalcStalkTime(Actor *);
    static float CalcChargeDistance(Actor *, Actor *);
    static float CalcFlipThrowProbability(Actor *);
    static float CalcSprintChargeProbability(Actor *);
    static float CalcSideswipeProbability(Actor *);
    static float CalcDisengageProbability(Actor *);
    static float CalcRangedMovementWaitTime(Actor *);
    static float CalcStrafeDistance(Actor *);
    static float CalcStrafeChance(Actor *, Actor *);
    static float CalcStrafeDelayTime(Actor *);
    static float CalcAdjustRangeChance(Actor *);
    static float CalcAdjustRangeDelayTime(Actor *);
    static float CalcCrouchChance(Actor *);
    static void CalcActiveCoverRanges(Actor *, const NiPoint3 &, CombatRange &);
    static float CalcCoverChangeStanceChance();
    static float CalcCoverChangePositionChance();
    static float CalcCoverAdvanceChance(Actor *);
    static float CalcCoverFlankChance(Actor *);
    static float CalcDiveBombChance(Actor *);
    static float CalcHoverChance(Actor *);
    static float CalcHoverTime(Actor *);
    static float CalcHoverStrafeTime(Actor *);
    static float CalcGroundAttackChance(Actor *);
    static float CalcPerchAttackChance(Actor *);
    static float CalcFlyingAttackChance(Actor *);
    static float CalcSpecialAttackChance(Actor *);
    static float CalcBlockThreatChance(Actor *);
    static float CalcBashChance(Actor *, Actor *);
    static float CalcOffensiveBashChance(Actor *, Actor *);
    static float CalcBashChanceMult(Actor *, Actor *);
    static float CalcParryChance(Actor *);
    static float CalcRangedBowAttackChance(Actor *);
    static float CalcRangedGunAttackChance(Actor *);
    static float CalcRangedGunReloadBehindCoverChance(Actor *);
    static float CalcRangedThrowChance(Actor *);
    static float CalcRangedGrenadeThrowChance(Actor *);
    static float CalcAvoidThreatChance(Actor *);
    static float CalcDodgeChance(Actor *);
    static float CalcSearchStartWaitTime(Actor *, Actor *);
};   // 0x1
