// CombatBehaviorResetResource: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "NiPointer.h"
#include "shared/CombatBehaviorAction.h"
#include "types/CombatBehaviorResource.h"

class BGSLoadFormBuffer;
class BGSSaveFormBuffer;

class CombatBehaviorResetResource : public CombatBehaviorAction
{
public:
    void Enter();
    void Update();
    void SaveGame(BGSSaveFormBuffer *) const;
    void LoadGame(BGSLoadFormBuffer *);

    NiPointer<CombatBehaviorResource> spResource;   // 0x0
};   // 0x8
