// BGSProcedureTravelExecState: class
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
class IPackageDataAIWorldLocationHandle;

class BGSProcedureTravelExecState : public BGSTypedItem<BGSProcedureTravelExecState,IProcedureTreeExecState>
{
public:
    virtual ~BGSProcedureTravelExecState();
    void Init(const IAIWorldLocation *);
    void Process(BGSProcessContext &, bool);
    virtual void SaveGame(BGSSaveFormBuffer *, CustomActorPackageData *);
    virtual void LoadGame(BGSLoadFormBuffer *, CustomActorPackageData *);
    void ProcessHigh(BGSProcessContext &, bool);
    void ProcessNonHighFlight(BGSProcessContext &);
    void ProcessMiddleHigh(BGSProcessContext &, bool);
    void ProcessLow(BGSProcessContext &, bool);
    void UpdateActorSpeed(BGSProcessContext &, float);
    bool GetUseSoftRadius() const;

    const IAIWorldLocation *pDestination;   // 0x8
    const IPackageDataAIWorldLocationHandle *pPackLocData;   // 0x10
    __declspec(align(8)) uint8_t spRequest[0x8];   // BSTSmartPointer<PathingRequest,BSTSmartPointerIntrusiveRefCount>, 0x18
    bool bNewPackage;   // 0x20
    bool bDoneClothesChange;   // 0x21
    bool bPreferPreferredPath;   // 0x22
    bool bAtDestination;   // 0x23
    bool bForceSoftRadius;   // 0x24
    bool bForceHardRadius;   // 0x25
    bool bIgnoreHeading;   // 0x26
    bool bSearchForLandingSite;   // 0x27
    bool bAllowWarpingInDialogue;   // 0x28
    bool bTriggeredLandingProcedure;   // 0x29
};   // 0x30
