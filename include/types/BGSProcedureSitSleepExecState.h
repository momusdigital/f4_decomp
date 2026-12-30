// BGSProcedureSitSleepExecState: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "shared/BGSTypedItem.h"
#include "shared/IProcedureTreeExecState.h"

class BGSLoadFormBuffer;
class BGSProcedureActivateExecState;
class BGSProcessContext;
class BGSSaveFormBuffer;
class CustomActorPackageData;
class IAITarget;

class BGSProcedureSitSleepExecState : public BGSTypedItem<BGSProcedureSitSleepExecState,IProcedureTreeExecState>
{
public:
    virtual ~BGSProcedureSitSleepExecState();
    void InitSit(IAITarget *);
    void InitSleep(IAITarget *);
    void SetExternalTarget(IAITarget *);
    void Process(BGSProcessContext &);
    virtual void SaveGame(BGSSaveFormBuffer *, CustomActorPackageData *);
    virtual void LoadGame(BGSLoadFormBuffer *, CustomActorPackageData *);
    virtual void InitLoadGame(BGSLoadFormBuffer *);
    void ProcessHigh(BGSProcessContext &);
    void ProcessLow(BGSProcessContext &);
    void ProcessActivate(BGSProcessContext &);

    IAITarget *pFurniture;   // 0x8
    BGSProcedureActivateExecState *pActivateExecState;   // 0x10
    __declspec(align(8)) uint8_t spPathRequest[0x8];   // BSTSmartPointer<BSPathingRequest,BSTSmartPointerIntrusiveRefCount>, 0x18
    bool bSleep;   // 0x20
    bool bIgnoreReservations;   // 0x21
};   // 0x28
