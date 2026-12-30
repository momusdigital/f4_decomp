// CompanionWarpUtil: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

class Actor;
class NiPoint3A;

class CompanionWarpUtil
{
public:
    void Initialize(unsigned int, float, unsigned int, bool);
    bool UpdateTrackerAndCheckIfReadyToRun();
    bool ProcessPathFailureWarpRequest(const Actor &, const Actor &, NiPoint3A &, bool);
    bool ProcessPathFailureWarpRequest(const Actor &, const Actor &, float, bool);
    bool CheckDistancesWarpRequest(const Actor &, const Actor &, bool);
    float CalculatePathToStraightLineRatio(const Actor &, const NiPoint3A &, float *, float *);
    bool IsInAirCheck(const Actor &, const Actor &) const;
    bool CheckTargetCellForFollowerWarping(const Actor &, const Actor &);
    bool ProcessWarpRequestInternal(const Actor &, const Actor &, NiPoint3A &, bool);
    bool ProcessWarpRequestUsingPathInternal(const Actor &, const Actor &, const float, bool);
    bool CheckIsOutOfLos(const Actor &);
    bool CheckSphereOutOfLos(const NiPoint3A &, float);

    float PathToStraightLineFailRatio;   // 0x0
    unsigned short FailCount;   // 0x4
    unsigned short FailThreshold;   // 0x6
    unsigned short FramesToSkip;   // 0x8
    unsigned short FramesToWaitAfterWarp;   // 0xa

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void ClearFailCount();
    float GetDistanceToCurrentGoal(const Actor &);
};   // 0xc
