// CombatPathStateChangeEvent: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "shared/CombatEventT.h"

class Actor;
class CombatPath;

class CombatPathStateChangeEvent : public CombatEventT<CombatPathStateChangeEvent>
{
public:
    Actor *pAttacker;   // 0x0
    CombatPath *pPath;   // 0x8
    unsigned int uiOldState;   // 0x10
    unsigned int uiNewState;   // 0x14

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    Actor *QAttacker() const;
};   // 0x18
