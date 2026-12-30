// CombatCoverMap: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSReadWriteLock.h"
#include "BSTSingletonSDM.h"

class CombatCoverEdge;
class CombatCoverEdgeSegment;
class CombatCoverLocation;
class CombatCoverSearch;
class CombatCoverSegment;

class CombatCoverMap : public BSTSingletonSDM<CombatCoverMap,BSTSingletonSDMOpStaticBuffer>
{
public:
    bool ReserveCover(CombatCoverLocation *);
    CombatCoverLocation *ReserveCover(const CombatCoverEdge &, const CombatCoverEdgeSegment &, const CombatCoverSearch *, float);
    void UnreserveCover(CombatCoverLocation *);
    void FindUnreservedSegment(const CombatCoverEdge &, float, CombatCoverSegment &) const;
    void ValidateCoverEdges();

    __declspec(align(8)) uint8_t CoverMap[0x30];   // BSTHashMap<unsigned int,CombatCoverReservation *,BSTDefaultScatterTable>, 0x8
    BSReadWriteLock Lock;   // 0x38
};   // 0x40
