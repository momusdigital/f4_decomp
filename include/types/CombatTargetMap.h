// CombatTargetMap: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSReadWriteLock.h"
#include "BSTSingletonSDM.h"

class CombatTargetLocation;

class CombatTargetMap : public BSTSingletonSDM<CombatTargetMap,BSTSingletonSDMOpStaticBuffer>
{
public:
    bool ReserveTarget(CombatTargetLocation *);
    void UnreserveTarget(CombatTargetLocation *);

    __declspec(align(8)) uint8_t ReservationMap[0x30];   // BSTHashMap<unsigned int,CombatTargetReservation *,BSTDefaultScatterTable>, 0x8
    BSReadWriteLock Lock;   // 0x38
};   // 0x40
