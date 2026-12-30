// CombatNonSupportContactEvent: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "NiPoint3.h"
#include "NiPointer.h"
#include "TESObjectREFR.h"
#include "shared/CombatEventT.h"

class CombatNonSupportContactEvent : public CombatEventT<CombatNonSupportContactEvent>
{
public:
    const NiPointer<TESObjectREFR> &QObstacle() const;

    NiPoint3 ContactPoint;   // 0x0
    NiPointer<TESObjectREFR> spObstacle;   // 0x10
};   // 0x18
