// CombatPathUtilities: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

class Actor;
class BSPathingAvoidNode;
class BSPathingLocation;
class BSPathingSolution;
class CombatPath;
class CombatPathingSolution;
class NiPoint3;

class CombatPathUtilities
{
public:
    static BSPathingSolution *BuildStraightPath(const BSPathingLocation &, const BSPathingLocation &);
    static BSPathingSolution *BuildStraightPath(Actor *, const NiPoint3 &);
    static unsigned int GetGoalIndex(const CombatPath *);
    static CombatPath *GetChildPath(const CombatPath *);
    static BSPathingAvoidNode CreateActorAvoidNode(const Actor &, float);
    static float CalculateFollowDistance(const Actor &, const Actor &, float);
    static bool GetCurrentPath(Actor &, CombatPathingSolution &);
    static bool CheckLocationNearPath(const CombatPathingSolution &, BSPathingLocation &, float, NiPoint3 &);
    static bool CheckLocationNearPath(const CombatPathingSolution &, BSPathingLocation &, float);
    static bool CheckLocationNearPath(const CombatPathingSolution &, const BSPathingLocation &, float, NiPoint3 &);
    static bool CheckLocationNearPath(const CombatPathingSolution &, const BSPathingLocation &, float);

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    static void StartFollowingPath(Actor *, CombatPath *);
    static unsigned int GetStartIndex(const CombatPath *);
    static int GetCurrentSpeed(Actor *);
    static int GetDesiredSpeed(Actor *);
    static int GetSpeed(float);
};   // 0x1
