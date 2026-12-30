// BGSProcedureKeepAnEyeOnExecState: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "shared/BGSTypedItem.h"
#include "shared/IProcedureTreeExecState.h"

class BGSLoadFormBuffer;
class BGSSaveFormBuffer;
class CustomActorPackageData;
class IAIWorldLocation;

class BGSProcedureKeepAnEyeOnExecState : public BGSTypedItem<BGSProcedureKeepAnEyeOnExecState,IProcedureTreeExecState>
{
public:
    virtual ~BGSProcedureKeepAnEyeOnExecState();
    virtual void SaveGame(BGSSaveFormBuffer *, CustomActorPackageData *);
    virtual void LoadGame(BGSLoadFormBuffer *, CustomActorPackageData *);

    const IAIWorldLocation *pObservationLoc;   // 0x8
    const IAIWorldLocation *pEndPursuitLoc;   // 0x10
};   // 0x18
