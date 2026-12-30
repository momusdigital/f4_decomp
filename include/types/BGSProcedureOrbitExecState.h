// BGSProcedureOrbitExecState: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "shared/BGSTypedItem.h"
#include "shared/IProcedureTreeExecState.h"

class BGSLoadFormBuffer;
class BGSProcedureCleanUpContext;
class CustomActorPackageData;
class IAIWorldLocation;

class BGSProcedureOrbitExecState : public BGSTypedItem<BGSProcedureOrbitExecState,IProcedureTreeExecState>
{
public:
    virtual ~BGSProcedureOrbitExecState();
    virtual void LoadGame(BGSLoadFormBuffer *, CustomActorPackageData *);
    virtual void InitLoadGame(BGSLoadFormBuffer *);
    virtual void CleanUp(BGSProcedureCleanUpContext &);

    const IAIWorldLocation *pTargetLocation;   // 0x8
    __declspec(align(8)) uint8_t spPathRequest[0x8];   // BSTSmartPointer<PathingRequest,BSTSmartPointerIntrusiveRefCount>, 0x10
    bool bInitInFlight;   // 0x18
    bool bHasPathingRequest;   // 0x19
};   // 0x20
