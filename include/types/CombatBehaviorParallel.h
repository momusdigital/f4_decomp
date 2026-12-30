// CombatBehaviorParallel: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSTArray.h"
#include "BSTArray_inst.h"
#include "shared/CombatBehaviorNode.h"

class BGSLoadFormBuffer;
class CombatBehaviorThread;

class BGSSaveFormBuffer;
class CombatBehaviorParallel : public CombatBehaviorNode
{
public:
    void Enter();
    void Update();
    void Abort();
    void LoadGame(BGSLoadFormBuffer *);

    BSTArray<CombatBehaviorThread *,BSTArrayHeapAllocator> ChildThreadArray;   // 0x0
    __declspec(align(4)) uint8_t Flags[0x4];   // CombatFlagsT<int>, 0x18

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void SaveGame(BGSSaveFormBuffer *) const;
};   // 0x20
