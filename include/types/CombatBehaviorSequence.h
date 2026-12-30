// CombatBehaviorSequence: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "shared/CombatBehaviorNode.h"

class BGSLoadFormBuffer;
class BGSSaveFormBuffer;

class CombatBehaviorSequence : public CombatBehaviorNode
{
public:
    void Enter();
    void Update();
    void SaveGame(BGSSaveFormBuffer *) const;
    void LoadGame(BGSLoadFormBuffer *);

    unsigned int uiCurrentChild;   // 0x0
};   // 0x4
