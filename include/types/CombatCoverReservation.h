// CombatCoverReservation: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSTArray.h"
#include "BSTArray_inst.h"
#include "types/CombatCoverEdge.h"

class CombatCoverEdgeSegment;
class CombatCoverLocation;
class CombatCoverSearch;
class CombatCoverSegment;

class CombatCoverEdge;
class CombatCoverReservation
{
public:
    bool ReserveCover(CombatCoverLocation *);
    CombatCoverLocation *ReserveCover(const CombatCoverEdgeSegment &, const CombatCoverSearch *, float);
    bool UnreserveCover(CombatCoverLocation *);
    void FindUnreservedSegment(float, CombatCoverSegment &) const;
    bool ValidateCoverEdge();
    void ReserveCoverSegment(CombatCoverLocation *, unsigned int, float);
    bool CheckOffset(float, float) const;
    bool FindClosestFreeSegment(const CombatCoverSegment &, float, float, CombatCoverSegment &) const;
    bool FindSegmentIntersection(const CombatCoverSegment &, const CombatCoverSegment &, float, CombatCoverSegment &) const;

    CombatCoverEdge CoverEdge;   // 0x0
    BSTArray<CombatCoverSegment,BSTArrayHeapAllocator> SegmentArray;   // 0x58

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    const CombatCoverEdge &QCoverEdge() const;
};   // 0x70
