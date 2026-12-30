// BGSProcedureHoverExecState: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "shared/BGSTypedItem.h"
#include "shared/IProcedureTreeExecState.h"

class BGSLoadFormBuffer;
class BGSProcedureCleanUpContext;
class BGSSaveFormBuffer;
class CustomActorPackageData;
class IAIWorldLocation;

class BGSProcedureHoverExecState : public BGSTypedItem<BGSProcedureHoverExecState,IProcedureTreeExecState>
{
public:
    virtual ~BGSProcedureHoverExecState();
    virtual void CleanUp(BGSProcedureCleanUpContext &);
    virtual void SaveGame(BGSSaveFormBuffer *, CustomActorPackageData *);
    virtual void LoadGame(BGSLoadFormBuffer *, CustomActorPackageData *);
    virtual void InitLoadGame(BGSLoadFormBuffer *);

    const IAIWorldLocation *pTargetLocation;   // 0x8
    __declspec(align(8)) uint8_t spPathRequest[0x8];   // BSTSmartPointer<PathingRequest,BSTSmartPointerIntrusiveRefCount>, 0x10
    bool bHasPathingRequest;   // 0x18
};   // 0x20
