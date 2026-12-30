// CombatCoverUtilities: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSTArray.h"
#include "BSTArray_inst.h"
#include "NiPoint3.h"

class AITimeStamp;
class Actor;
class ActorStance;
class BSNavmesh;
class BSPathingLocation;
class CombatCoverEdge;
class CombatCoverEdgeSegment;
class CombatCoverLocation;
class CombatCoverSearch;
class CombatCoverSearchData;
class CombatCoverSegment;
class CombatNavmeshCoverEdge;
class CombatNavmeshSearchNode;
class NiPoint3;

class CombatCoverUtilities
{
public:
    static bool CheckCover(const CombatCoverEdge &, const CombatCoverEdgeSegment &, const NiPoint3 &, unsigned int, const NiPoint3 &);
    static bool CheckCover(const CombatNavmeshSearchNode &, CombatCoverSearch *);
    static bool CheckCoverEdges(const CombatNavmeshSearchNode &, CombatCoverSearch *);
    static CombatCoverLocation *CheckCoverLocation(const CombatCoverEdge &, const CombatCoverEdgeSegment &, float, CombatCoverSearch *);
    static bool CheckCoverLocation(const CombatNavmeshSearchNode &, CombatCoverSearch *);
    static bool CheckCoverAngle(const CombatCoverEdge &, const NiPoint3 &, const NiPoint3 &, bool, unsigned int, float);
    static bool CheckCoverEdge(const CombatNavmeshCoverEdge &, CombatCoverSearch *);
    static bool CheckCoverEdge(const CombatCoverEdge &);
    static bool FixCoverEdge(CombatCoverEdge &);
    static float CalculateReservationWidth(float);
    static float CalculateCoverAttackOffset(const CombatCoverEdge &, const CombatCoverEdgeSegment &, const NiPoint3 &, float, unsigned int, float, float, const NiPoint3 &);
    static unsigned short GetCoverIndex(const CombatCoverEdge &, float);
    static void GetCoverHeight(const CombatCoverEdge &, float, float, unsigned char &, unsigned char &);
    static unsigned char GetCoverHeight(const CombatCoverEdge &, float);
    static void GetConnectedCoverHeight(const CombatCoverEdge &, float, const CombatCoverEdge &, float, unsigned int, unsigned char &, unsigned char &);
    static unsigned int GetCoverOffsetDirection(float);
    static bool GetCoverOffsetEdge(float);
    static bool CheckLedgeCover(const CombatCoverEdge &, const NiPoint3 &, const NiPoint3 &, float);
    static float CalculateLedgeCoverDistance(const CombatCoverEdge &, float, const NiPoint3 &, float);
    static void UpdateCoverLocation(Actor &, CombatCoverLocation &);
    static float CalculateCoverLocations(const CombatCoverEdge &, const CombatCoverEdgeSegment &, const CombatCoverSearchData &, float, NiPoint3 &, NiPoint3 &);
    static void CalculateCoverLocations(Actor &, const CombatCoverLocation &, const ActorStance &, const NiPoint3 &, float &, float &, NiPoint3 &, NiPoint3 &);
    static bool CheckCoverEdgeSegment(const CombatCoverEdge &, const CombatCoverEdgeSegment &, CombatCoverSearch *);
    static void ClipCoverSegment(const CombatCoverEdge &, float, unsigned char, CombatCoverSegment &);
    static void AdjustCoverLocations(const CombatCoverEdgeSegment &, const CombatCoverSearchData &, NiPoint3 &, NiPoint3 &);
    static bool CheckThreatLOS(BSPathingLocation &, const BSTArray<NiPoint3,BSTArrayHeapAllocator> &);
    static bool CheckThreatLOS(BSPathingLocation &, const NiPoint3 &);
    static AITimeStamp GetDynamicCoverUpdateTimeStamp(const BSNavmesh *, unsigned short);

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    static void SetCoverOffsetData(float &, unsigned int, bool);
};   // 0x1
