// BGSProcedureLockUnlockExecState: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "shared/BGSTypedItem.h"
#include "shared/IProcedureTreeExecState.h"

class BGSLoadFormBuffer;
class BGSProcessContext;
class BGSSaveFormBuffer;
class CustomActorPackageData;
class IAIWorldLocation;

class BGSProcedureLockUnlockExecState : public BGSTypedItem<BGSProcedureLockUnlockExecState,IProcedureTreeExecState>
{
public:
    virtual ~BGSProcedureLockUnlockExecState();
    void Process(BGSProcessContext &);
    virtual void SaveGame(BGSSaveFormBuffer *, CustomActorPackageData *);
    virtual void LoadGame(BGSLoadFormBuffer *, CustomActorPackageData *);

    const IAIWorldLocation *pLocation;   // 0x8
    bool bLock;   // 0x10
    bool bDone;   // 0x11
    bool bWarnBeforeLocking;   // 0x12
};   // 0x18
