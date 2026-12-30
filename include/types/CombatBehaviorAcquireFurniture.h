// CombatBehaviorAcquireFurniture: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "NiPointer.h"
#include "shared/CombatBehaviorAction.h"
#include "types/CombatAcquireObject.h"

class BGSLoadFormBuffer;
class CombatAimController;
class CombatPath;

class BGSSaveFormBuffer;
class CombatBehaviorAcquireFurniture : public CombatBehaviorAction
{
public:
    void Enter();
    void Update();
    void LoadGame(BGSLoadFormBuffer *);

    NiPointer<CombatPath> spPath;   // 0x0
    NiPointer<CombatAimController> spAimController;   // 0x8
    CombatAcquireObject Furniture;   // 0x10

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void SaveGame(BGSSaveFormBuffer *) const;
};   // 0x40
