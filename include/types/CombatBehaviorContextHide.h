// CombatBehaviorContextHide: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/BGSWorldLocation.h"
#include "types/CombatBehaviorContextFlee.h"

class BGSLoadFormBuffer;
class BGSSaveFormBuffer;
class CombatBehaviorContextHide : public CombatBehaviorContextFlee
{
public:
    void Enter();
    void Update();

    BGSWorldLocation UnreachableTargetWorldLoc;   // 0x0
    float fUnreachableTargetDistance;   // 0x18

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void SaveGame(BGSSaveFormBuffer *) const;
    void LoadGame(BGSLoadFormBuffer *);
};   // 0x20
