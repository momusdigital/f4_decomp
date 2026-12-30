// BGSProcedureFindExecState: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "shared/BGSTypedItem.h"
#include "shared/IProcedureTreeExecState.h"

class BGSLoadFormBuffer;
class BGSSaveFormBuffer;
class CustomActorPackageData;
class IAIWorldLocation;

class BGSProcedureFindExecState : public BGSTypedItem<BGSProcedureFindExecState,IProcedureTreeExecState>
{
public:
    virtual ~BGSProcedureFindExecState();
    virtual void SaveGame(BGSSaveFormBuffer *, CustomActorPackageData *);
    virtual void LoadGame(BGSLoadFormBuffer *, CustomActorPackageData *);

    const IAIWorldLocation *pLocation;   // 0x8
    float fRepeatSearchDelay;   // 0x10
    bool bInitializing;   // 0x14
};   // 0x18
