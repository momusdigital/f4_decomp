// CombatBehaviorFaceAngle: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "NiPointer.h"
#include "shared/CombatBehaviorAction.h"

class CombatAimController;

class BGSLoadFormBuffer;
class BGSSaveFormBuffer;
class CombatBehaviorFaceAngle : public CombatBehaviorAction
{
public:
    void Update();

    NiPointer<CombatAimController> spAimController;   // 0x0
    float fAngle;   // 0x8

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void SaveGame(BGSSaveFormBuffer *) const;
    void LoadGame(BGSLoadFormBuffer *);
};   // 0x10
