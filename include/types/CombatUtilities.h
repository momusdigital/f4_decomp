// CombatUtilities: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "shared/BGSObjectInstanceT.h"
#include "shared/TESObjectWEAP.h"

class Actor;
class BGSAttackData;
class BGSExplosion;
class BGSObjectInstance;
class BGSProjectile;
class BGSWorldLocation;
struct BSFastNavmeshEdgeHandle;
class BSPathingLocation;
class CombatRange;
class NiAVObject;
class NiPoint2;
class NiPoint3;
class Projectile;
class TESForm;
class TESObjectREFR;
class bhkPickData;

class BGSEncounterZone;
class CombatUtilities
{
public:
    static void Init();
    static Actor *GetFacingTarget(Actor *, float, BGSAttackData *);
    static bool CalculateAnticipatedMeleeAttackResult(Actor *, Actor *);
    static float GetAttackerTargetExtents(const Actor *, const Actor *);
    static float GetAttackerTargetExtents(const TESObjectREFR *, const TESObjectREFR *);
    static float GetAttackerTargetCollisionExtents(TESObjectREFR *, TESObjectREFR *);
    static float GetWeaponReach(Actor *, const BGSObjectInstanceT<TESObjectWEAP> &);
    static float GetAngleToTarget(Actor *, Actor *, float &);
    static NiPoint3 GetTargetAttackOffset(TESObjectREFR *, int);
    static NiPoint3 GetTargetAttackLocation(TESObjectREFR *, int);
    static NiPoint3 GetAngleToProjectedTarget(NiPoint3, TESObjectREFR *, float, float, int);
    static NiPoint3 GetAngleToProjectedPoint(NiPoint3, NiPoint3);
    static NiPoint3 GetProjectedPointForTarget(NiPoint3, NiPoint3, NiPoint3, float, float, bool);
    static NiPoint3 GetProjectedPointForTarget(NiPoint3, TESObjectREFR *, float, float, int, bool);
    static float CalculateProjectileSpeed(Actor *, BGSProjectile *, const BGSObjectInstance &);
    static float FindAngleOfProjectile(NiPoint3, float, float, bool);
    static float FindAngleOfProjectile(float, float, float, float, bool);
    static float ComputeProjectileTime(BGSProjectile *, NiPoint3, NiPoint3, bool, float);
    static float ComputeProjectileTime(Projectile *, NiPoint3, bool);
    static float ComputeProjectileTime(float, float, float);
    static float GetProjectileMaximumRange(BGSProjectile *, float);
    static bool CalculateProjectileTrajectory(const NiPoint3 &, const NiPoint3 &, float, const NiPoint3 &, float, NiPoint3 &);
    static bool CalculateProjectileTrajectory(const Projectile &, const NiPoint3 &, float, NiPoint3 &);
    static void CalculateProjectileTrajectory(const NiPoint3 &, const NiPoint3 &, float, float, NiPoint3 &);
    static void CalculateProjectileTrajectory(const Projectile &, float, NiPoint3 &);
    static void CalculateClosestProjectileLocation(const Projectile &, const NiPoint3 &, float, NiPoint3 &);
    static bool IsTargetWithinStrikeAngle(Actor *, TESObjectREFR *, const NiPoint3 &, const NiPoint3 &, const NiPoint3 &, BGSAttackData *, float, float *, bool);
    static bool IsTargetWithinStrikeAngle(Actor *, TESObjectREFR *, BGSAttackData *, float, float *, bool);
    static bool IsTargetWithinFiringArc(Actor *, const NiPoint3 &, const NiPoint3 &, float, float);
    static bool CalculateProjectileLOS(Actor *, BGSProjectile *, float, const NiPoint3 &, const NiPoint3 &, NiPoint3 *, TESObjectREFR **, float *);
    static NiAVObject *CalculateProjectileLOS(Actor *, BGSProjectile *, bhkPickData &);
    static unsigned __int64 GetMovementCollisionLayers();
    static bool CalculateMovementLOS(Actor &, const TESObjectREFR &, const NiPoint3 &, const NiPoint3 &, NiPoint3 *, TESObjectREFR **, float *);
    static bool CalculateMovementLOS(Actor &, const NiPoint3 &, const NiPoint3 &, NiPoint3 *, TESObjectREFR **, float *);
    static bool CalculateLOS(Actor *, TESObjectREFR *, const NiPoint3 &, const NiPoint3 &, int);
    static bool CalculateExactLOS(Actor *, TESObjectREFR *, const NiPoint3 &, const NiPoint3 &, int);
    static bool CheckLOS(Actor &, Actor &);
    static bool IsActorUsingUnarmed(Actor *);
    static bool IsActorUsingMelee(Actor *);
    static bool IsActorUsingMagic(Actor *);
    static bool IsActorFightingTarget(Actor *, Actor *);
    static bool IsActorEngagingTarget(Actor *, Actor *);
    static bool IsActorThreateningTarget(Actor *, Actor *);
    static bool CanActorExistInSpace(Actor *, const BGSWorldLocation &);
    static bool IsDangerousExplosion(BGSExplosion *);
    static void CalculateAnticipatedLocationSimple(TESObjectREFR *, float, NiPoint3 &);
    static void CalculateAnticipatedLocation(TESObjectREFR *, float, NiPoint3 &);
    static float CalculateAnticipatedLocationAndHeading(Actor *, float, NiPoint3 &);
    static void CalculateAnticipatedLocationAndAim(Actor *, float, NiPoint3 &, NiPoint3 &, NiPoint2 &);
    static bool GetMatchingEdge(const BSFastNavmeshEdgeHandle &, unsigned char, BSFastNavmeshEdgeHandle &);
    static bool CanTraverseEdge(const BSFastNavmeshEdgeHandle &, unsigned char);
    static bool CheckNavmeshLocation(const BSPathingLocation &, float, unsigned char);
    static bool CheckNavmeshLocation(BSPathingLocation &, float, unsigned char);
    static bool FindValidNavmeshLocation(BSPathingLocation &, float, unsigned char, BSPathingLocation &);
    static bool FindValidNavmeshLocation(BSPathingLocation &, float, unsigned char);
    static bool CheckNavmeshLineOfSight(BSPathingLocation &, const NiPoint3 &, BSPathingLocation &);
    static bool CheckNavmeshLineOfSight(BSPathingLocation &, const NiPoint3 &);
    static bool CheckPathingLineOfSight(BSPathingLocation &, const NiPoint3 &, BSPathingLocation &);
    static bool CheckStraightPath(TESObjectREFR *, const NiPoint3 &, NiPoint3 &, float, float);
    static bool CheckStraightPathFast(TESObjectREFR *, const NiPoint3 &, NiPoint3 &, float, float);
    static bool CheckStraightPathNavmesh(TESObjectREFR *, const NiPoint3 &, NiPoint3 &, float);
    static bool CheckStraightPathNavmeshFast(TESObjectREFR *, const NiPoint3 &, NiPoint3 &, float);
    static bool CheckStraightPathObstacles(TESObjectREFR *, const NiPoint3 &, NiPoint3 &, float, float);
    static float CalculatePathingHeightOffset(const NiPoint3 &, const NiPoint3 &, float, float);
    static float CalculatePathingDistanceSquared(const NiPoint3 &, const NiPoint3 &, float, float);
    static float CalculatePathingDistanceSquared(const Actor *, const NiPoint3 &, float);
    static float CalculateAnticipatedDistanceSquared(TESObjectREFR *, TESObjectREFR *, float);
    static float CalculateDistanceSquared(const NiPoint3 &, const NiPoint3 &);
    static float CalculateDistanceSquared(const TESObjectREFR *, const NiPoint3 &);
    static float CalculateDistanceSquared(const BGSWorldLocation &, const BGSWorldLocation &);
    static float CalculateDistanceSquared(const TESObjectREFR *, const BGSWorldLocation &);
    static float CalculateDistanceSquared(const TESObjectREFR *, const TESObjectREFR *);
    static float CalculateMeleeDistanceSquared(const Actor *, const NiPoint3 &, const Actor *, const NiPoint3 &);
    static float CalculateMeleeDistanceSquared(const Actor *, const Actor *);
    static float CalculateMeleeRange(const Actor *, const Actor *);
    static float CalculateBoundDistanceSquared(const TESObjectREFR &, const NiPoint3 &);
    static float CalculateBoundDistanceSquared(const TESObjectREFR &, const TESObjectREFR &);
    static bool IsActorMovingAway(Actor *, const NiPoint3 &);
    static bool IsActorMovingAway(Actor *, Actor *);
    static bool IsActorMovingToward(Actor *, const NiPoint3 &);
    static bool IsActorMovingToward(Actor *, Actor *);
    static bool IsTargetIncapacitated(Actor *);
    static float CalculateRelativeVelocity(TESObjectREFR *, const NiPoint3 &);
    static float CalculateVelocityAngle(TESObjectREFR *, const NiPoint3 &);
    static float CalculateRelativeDistance(const NiPoint3 &, const NiPoint3 &, const NiPoint3 &);
    static NiPoint3 &CalculateHeadingVector(float, float, const NiPoint3 &, NiPoint3 &);
    static NiPoint3 &CalculateHeadingVector(float, float, NiPoint3 &);
    static NiPoint3 &CalculateHeadingVector(float, NiPoint3 &);
    static void CalculateItemRanges(Actor *, const BGSObjectInstance &, CombatRange &, TESForm *);
    static float CalculateItemMaxRange(Actor *, const BGSObjectInstance &, TESForm *);
    static float CalculateItemAccurateRange(Actor &, TESObjectREFR *, const BGSObjectInstance &, TESForm *);
    static float CalculateItemDPS(Actor *, const BGSObjectInstance &, TESForm *, Actor *);
    static bool IsOffensiveItem(const BGSObjectInstance &);
    static float CalculateAccurateAttackRange(Actor &, TESObjectREFR *);
    static float CalculatePhysicalAttackRange(Actor *, TESObjectREFR *);
    static bool IsInAttackRange(Actor *, TESObjectREFR *, float);
    static float CalculateDesiredAttackRange(Actor *, TESObjectREFR *);
    static float CalculateMovementAngle(const NiPoint3 &, const NiPoint3 &, const NiPoint3 &);
    static bool CheckMovementAngle(float, float);
    static bool CheckMovementAngle(const NiPoint3 &, const NiPoint3 &, const NiPoint3 &, float);
    static bool CheckLocationSide(const NiPoint3 &, const NiPoint3 &, const NiPoint3 &);
    static int GetCombatDirection(float);
    static void GetAimAnglesFromVector(const NiPoint3 &, const NiPoint3 &, float &, float &);
    static void GetAimAnglesFromVector(const NiPoint3 &, float &, float &);
    static bool CheckFiringArc(const NiPoint3 &, const NiPoint3 &, float, float);

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    static float GetForwardExtent(const TESObjectREFR &);
    static float GetForwardCollisionExtent(const TESObjectREFR &);
    static bool CalculateObstacleLOS(const NiPoint3 &, const NiPoint3 &, NiPoint3 *, TESObjectREFR **, float *);
    static bool IsActorUsingRanged(Actor *);
    static bool CanActorExistInTargetSpace(Actor *, Actor *);
    static float CalculateAnticipatedDistance(TESObjectREFR *, TESObjectREFR *, float);
    static float CalculateAnticipatedMeleeDistanceSquared(Actor *, Actor *, float);
    static bool CheckEncounterZoneBoundary(BGSEncounterZone *, BGSEncounterZone *);
    static bool CheckEncounterZoneBoundary(Actor *, BGSEncounterZone *);
    static bool IsSecondaryItem(const BGSObjectInstance &);
    static float CalculateAttackRange(Actor *, TESObjectREFR *);
    static float CalculateMeleeAttackRange(Actor *, TESObjectREFR *);
    static float CalculatePrimaryAttackRange(Actor *, TESObjectREFR *);
    static float CalculateItemAttackRange(Actor *, TESObjectREFR *);
    static bool CheckLocationBetween(const NiPoint3 &, const NiPoint3 &, const NiPoint3 &);
};   // 0x1
