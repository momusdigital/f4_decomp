// ActorMover: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

class Actor;
class BSPathingAvoidNodeArray;
class BSPathingLocation;
struct DistanceFromPointToPathInfo;
class NiPoint3;
class TESObjectCELL;
class TESObjectREFR;
class TESWorldSpace;

class ActorMover
{
public:
    virtual ~ActorMover();
    bool SetGoal(TESObjectREFR *, float, BSPathingAvoidNodeArray *);
    bool SetGoal(const NiPoint3 &, TESObjectCELL *, TESWorldSpace *, float, BSPathingAvoidNodeArray *);
    void StopMoving(float);
    void ClearPath();
    void SetLookAtTarget(const float, float, float, float);
    void SetLookAtTarget(const NiPoint3 &, const float, const float, const float, const float);
    void SetLookAtTarget(const NiPoint3 &, float, float, float);
    bool HasLookAtTarget() const;
    void ClearLookAtTarget();
    bool RequestRotateActor(NiPoint3, float);
    bool RequestRotateActor(float, float);
    bool DidPathingFail() const;
    bool IsPathingComplete() const;
    bool IsPathing() const;
    bool IsStopping() const;
    bool GetCurrentGoal(BSPathingLocation &) const;
    bool GetCurrentGoal(NiPoint3 &) const;
    bool ComputeDistanceFromPathAndGoal(const BSPathingLocation &, DistanceFromPointToPathInfo &) const;

    Actor *pActor;   // 0x8

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    bool SetGoalAndAngle(TESObjectREFR *, float, float, BSPathingAvoidNodeArray *);
    bool SetGoalAndAngle(const NiPoint3 &, TESObjectCELL *, TESWorldSpace *, float, float, float, BSPathingAvoidNodeArray *);
    bool IsWaitingOnPath() const;
    bool IsPathValid() const;
};   // 0x10
