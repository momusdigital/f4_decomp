// CombatBehavior: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/CombatBehaviorAccessors.h"

class BGSLoadFormBuffer;
class BGSSaveFormBuffer;
class CombatBehaviorThread;

class CombatBehavior : public CombatBehaviorAccessors
{
public:
    void Enter();
    void Exit();
    void Update();
    void Abort();
    void SaveGame(BGSSaveFormBuffer *) const;
    void LoadGame(BGSLoadFormBuffer *);
    bool CheckTargetChanged();
    CombatBehaviorThread *CreateChildThread(unsigned int, bool) const;
    void StartChildThread(CombatBehaviorThread *, unsigned int, bool) const;
};   // 0x1
