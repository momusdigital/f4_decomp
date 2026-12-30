// CombatTargetMapUtilities: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "NiPointer.h"

class Actor;
class CombatTargetLocation;

class CombatTargetMapUtilities
{
public:
    static bool ReserveCurrentLocation(Actor *, Actor *, NiPointer<CombatTargetLocation> &);
};   // 0x1
