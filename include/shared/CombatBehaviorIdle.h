#pragma once
#include "f4_common.h"

// A behavior that waits.  src: RTTI (name); layout src: reasoned (8 bytes)
class BGSLoadFormBuffer;
class BGSSaveFormBuffer;
class CombatBehaviorIdle {
public:
    CombatBehaviorIdle(float duration = 0.25f) { CombatBehaviorIdle_ctor(duration); }

    // CombatBehaviorIdle::CombatBehaviorIdle(float)  // src: modding community (Buffout 4 PDB)
    CombatBehaviorIdle* CombatBehaviorIdle_ctor(float duration);

    uint8_t data[8];

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void Enter();
    void Update();
    void SaveGame(BGSSaveFormBuffer *) const;
    void LoadGame(BGSLoadFormBuffer *);
};
