// CombatBehaviorTrackTarget: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "NiPointer.h"
#include "shared/CombatBehaviorAction.h"

class BGSLoadFormBuffer;
class BGSSaveFormBuffer;
class CombatTrackTargetAimController;

class CombatBehaviorTrackTarget : public CombatBehaviorAction
{
public:
    void Update();
    void SaveGame(BGSSaveFormBuffer *) const;
    void LoadGame(BGSLoadFormBuffer *);

    NiPointer<CombatTrackTargetAimController> spAimController;   // 0x0
};   // 0x8
