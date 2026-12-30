// CombatTargetReservation: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSTArray.h"
#include "BSTArray_inst.h"

class CombatTargetArc;
class CombatTargetLocation;

class CombatTargetReservation
{
public:
    bool ReserveTarget(CombatTargetLocation *);
    bool UnreserveTarget(CombatTargetLocation *);
    void ReserveArc(CombatTargetLocation *, unsigned int);

    unsigned int uiTargetID;   // 0x0
    BSTArray<CombatTargetArc,BSTArrayHeapAllocator> ArcArray;   // 0x8
};   // 0x20
