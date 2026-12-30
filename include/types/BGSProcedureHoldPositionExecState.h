// BGSProcedureHoldPositionExecState: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "shared/BGSTypedItem.h"
#include "shared/IProcedureTreeExecState.h"

class BGSLoadFormBuffer;
class BGSSaveFormBuffer;
class CustomActorPackageData;
class IAIWorldLocation;

class BGSProcedureHoldPositionExecState : public BGSTypedItem<BGSProcedureHoldPositionExecState,IProcedureTreeExecState>
{
public:
    virtual ~BGSProcedureHoldPositionExecState();
    virtual void SaveGame(BGSSaveFormBuffer *, CustomActorPackageData *);
    virtual void LoadGame(BGSLoadFormBuffer *, CustomActorPackageData *);

    const IAIWorldLocation *pHoldLocation;   // 0x8
    const IAIWorldLocation *pHoldPreferredLocation;   // 0x10
    const IAIWorldLocation *pHoldUntilEngagedLocation;   // 0x18
};   // 0x20
