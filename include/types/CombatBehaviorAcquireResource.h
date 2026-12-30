// CombatBehaviorAcquireResource: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "NiPointer.h"
#include "types/CombatBehaviorBranch.h"

class BGSLoadFormBuffer;
class CombatBehaviorResource;
class CombatBehaviorThread;

class BGSSaveFormBuffer;
class CombatBehaviorAcquireResource : public CombatBehaviorBranch
{
public:
    void Enter();
    void Update();
    void LoadGame(BGSLoadFormBuffer *);

    NiPointer<CombatBehaviorResource> spResource;   // 0x0
    unsigned int uiPriority;   // 0x8
    __declspec(align(4)) uint8_t Flags[0x4];   // CombatFlagsT<int>, 0xc
    CombatBehaviorThread *pChildThread;   // 0x10

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void Abort();
    void SaveGame(BGSSaveFormBuffer *) const;
};   // 0x18
