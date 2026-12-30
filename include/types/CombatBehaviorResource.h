// CombatBehaviorResource: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSFixedString.h"
#include "BSTArray.h"
#include "BSTArray_inst.h"
#include "NiRefObject.h"

class BGSLoadFormBuffer;
class BGSSaveFormBuffer;
class CombatBehaviorController;
class CombatBehaviorThread;

class BSFixedString;
class CombatBehaviorResource : public NiRefObject
{
public:
    virtual ~CombatBehaviorResource();
    bool AcquireResource(CombatBehaviorThread *, unsigned int, bool);
    void ReleaseResource(CombatBehaviorThread *);
    void FinishReset(CombatBehaviorThread *);
    unsigned int ChangePriority(const CombatBehaviorThread &, unsigned int);
    void ClearOwner(CombatBehaviorThread *);
    void SaveGame(BGSSaveFormBuffer *);
    void LoadGame(BGSLoadFormBuffer *);

    CombatBehaviorController *pController;   // 0x10
    BSFixedString ResourceID;   // 0x18
    CombatBehaviorThread *pOwner;   // 0x20
    BSTArray<CombatBehaviorThread *,BSTArrayHeapAllocator> InterruptedThreadStack;   // 0x28
    __declspec(align(8)) uint8_t ThreadArray[0x18];   // BSTArray<BSTTuple<unsigned int,CombatBehaviorThread *>,BSTArrayHeapAllocator>, 0x40

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void ForceReleaseResource(CombatBehaviorThread *);
    bool ResetResource(CombatBehaviorThread *);
    void SetOwner(CombatBehaviorThread *);
    const BSFixedString &QID() const;
};   // 0x58
