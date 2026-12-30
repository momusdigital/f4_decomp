// CombatBehaviorSearchInvestigateDoor: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "AITimer.h"
#include "NiPointer.h"
#include "shared/CombatBehaviorAction.h"

class CombatPath;

class BGSLoadFormBuffer;
class BGSSaveFormBuffer;
class CombatBehaviorSearchInvestigateDoor : public CombatBehaviorAction
{
public:
    void Enter();
    void Update();
    void Exit();

    NiPointer<CombatPath> spPath;   // 0x0
    __declspec(align(4)) uint8_t hSearchDoor[0x4];   // BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >, 0x8
    AITimer FadeTimer;   // 0xc

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void SaveGame(BGSSaveFormBuffer *) const;
    void LoadGame(BGSLoadFormBuffer *);
};   // 0x18
