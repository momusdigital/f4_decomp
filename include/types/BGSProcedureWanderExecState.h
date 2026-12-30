// BGSProcedureWanderExecState: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "AITimeStamp.h"
#include "shared/BGSTypedItem.h"
#include "shared/IProcedureTreeExecState.h"

class BGSLoadFormBuffer;
class BGSProcessContext;
class BGSSaveFormBuffer;
class CustomActorPackageData;
class IAIWorldLocation;
class TESObjectREFR;

class BGSProcedureWanderExecState : public BGSTypedItem<BGSProcedureWanderExecState,IProcedureTreeExecState>
{
public:
    virtual ~BGSProcedureWanderExecState();
    void SetTimeRemaining(float);
    void Process(BGSProcessContext &, bool);
    virtual void RecycleChildren();
    void Init(TESObjectREFR *, bool, float, float);
    void Init(const IAIWorldLocation *, bool, float);
    virtual void SaveGame(BGSSaveFormBuffer *, CustomActorPackageData *);
    virtual void LoadGame(BGSLoadFormBuffer *, CustomActorPackageData *);
    void ProcessHigh(BGSProcessContext &, bool);

    const IAIWorldLocation *pLocation;   // 0x8
    AITimeStamp fDelayTimer;   // 0x10
    float fMinDist;   // 0x14
    int FramesWaitedForSuccess;   // 0x18
    __declspec(align(8)) uint8_t spPathRequest[0x8];   // BSTSmartPointer<PathingRequest,BSTSmartPointerIntrusiveRefCount>, 0x20
    bool bPreferredOnly;   // 0x28

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void ProcessLow(BGSProcessContext &, bool);
};   // 0x30
