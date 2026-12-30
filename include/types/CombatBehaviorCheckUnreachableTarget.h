// CombatBehaviorCheckUnreachableTarget: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "AITimer.h"
#include "NiPointer.h"
#include "shared/CombatBehaviorAction.h"
#include "shared/CombatBehaviorEventSink.h"

class BGSLoadFormBuffer;
class BGSSaveFormBuffer;
class CombatAreaChangedEvent;
class CombatPath;
class CombatUnreachableTargetAddedEvent;

class CombatBehaviorCheckUnreachableTarget : public CombatBehaviorAction, public CombatBehaviorEventSink<CombatBehaviorCheckUnreachableTarget,CombatUnreachableTargetAddedEvent const >, public CombatBehaviorEventSink<CombatBehaviorCheckUnreachableTarget,CombatAreaChangedEvent const >
{
public:
    void Enter();
    void Update();
    void ProcessEvent(const CombatAreaChangedEvent &);
    void ProcessEvent(const CombatUnreachableTargetAddedEvent &);
    void SaveGame(BGSSaveFormBuffer *) const;
    void LoadGame(BGSLoadFormBuffer *);

    __declspec(align(8)) uint8_t UnreachableTargetMap[0x30];   // BSTHashMap<BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >,AITimeStamp,BSTDefaultScat, 0x8
    NiPointer<CombatPath> spPath;   // 0x38
    AITimer WaitTimer;   // 0x40
    __declspec(align(4)) uint8_t hCurrentTarget[0x4];   // BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >, 0x48
};   // 0x50
