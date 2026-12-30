// BGSProcedureSandboxExecState: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "AITimeStamp.h"
#include "BSTArray.h"
#include "BSTArray_inst.h"
#include "shared/BGSTypedItem.h"
#include "shared/IProcedureTreeExecState.h"

class Actor;
class BGSLoadFormBuffer;
class BGSProcessContext;
class BGSSaveFormBuffer;
class CustomActorPackageData;
class IAIWorldLocation;
class IProcedureTreeExecState;
class PackageTarget;
class SandBoxTarget;
class SandboxFurnitureInfo;
class TESObjectREFR;
class TESQuest;

class BGSProcedureSandboxExecState : public BGSTypedItem<BGSProcedureSandboxExecState,IProcedureTreeExecState>
{
public:
    virtual ~BGSProcedureSandboxExecState();
    virtual void RecycleChildren();
    void Process(BGSProcessContext &);
    void ProcessHigh(BGSProcessContext &);
    void ProcessLow(BGSProcessContext &);
    bool MoveToNextLocation(Actor &);
    bool IsActivityFinished(bool *);
    bool IsActivityActive() const;
    void SetUpNextActivity();
    bool UpdateIsActorAtLocation(Actor &);
    bool ForgetTargetAndPickProcedure(BGSProcessContext &, Actor &);
    unsigned int PickProcedure(BGSProcessContext &, Actor &, bool, unsigned int, bool);
    unsigned int SelectNextProcedure(Actor &) const;
    bool ShouldPickNewProcedure(Actor *);
    static bool EvaluateReferenceforUse(TESObjectREFR *, __int64);
    virtual void SaveGame(BGSSaveFormBuffer *, CustomActorPackageData *);
    virtual void InitLoadGame(BGSLoadFormBuffer *);
    bool GenerateAndSubmitPathRequestToRandomFurniture(Actor *);
    void ReleaseReservations();
    void ScanWorld(Actor &, TESQuest *, bool);

    int eState;   // 0x8
    BSTArray<SandBoxTarget,BSTArrayHeapAllocator> PotentialTargets;   // 0x10
    BSTArray<SandboxFurnitureInfo,BSTArrayHeapAllocator> PotentialFurnitures;   // 0x28
    const IAIWorldLocation *pLocation;   // 0x40
    const PackageTarget *pAllowedTargets;   // 0x48
    __declspec(align(8)) uint8_t spPathRequest[0x8];   // BSTSmartPointer<BSPathingRequest,BSTSmartPointerIntrusiveRefCount>, 0x50
    __declspec(align(8)) uint8_t spPathToFurnitureQueue[0x8];   // BSTSmartPointer<BSActorPathingMessageQueue,BSTSmartPointerIntrusiveRefCount>, 0x58
    int iNumPendingPathRequests;   // 0x60
    unsigned int uiBitFlag;   // 0x64
    int eProcedure;   // 0x68
    IProcedureTreeExecState *pProcedureExecState;   // 0x70
    __declspec(align(8)) uint8_t TargetWrapper[0x20];   // BGSPackageDataRef, 0x78
    float fProcedureDuration;   // 0x98
    float fLastTimeChanged;   // 0x9c
    AITimeStamp NextTimeToChangeLocations;   // 0xa0
    AITimeStamp NextTimeToScanWorld;   // 0xa4
    AITimeStamp AtLocationLongEnough;   // 0xa8
    int iIdleMarkers;   // 0xac
    float HeightUp;   // 0xb0
    float HeightDown;   // 0xb4
    __declspec(align(4)) uint8_t hCurrentTargetObject[0x4];   // BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >, 0xb8
    unsigned char cCurrentTargetMarker;   // 0xbc
    __declspec(align(4)) uint8_t hPrevTargetObject[0x4];   // BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >, 0xc0
    unsigned int iActivityStartDay;   // 0xc4
    float fActivityStartHour;   // 0xc8
    float fActivityDuration;   // 0xcc
    float fEnergy;   // 0xd0
    float fMinWanderDist;   // 0xd4
    int eActivity;   // 0xd8
    unsigned char ucProcedureWeight[7];   // 0xdc
    bool bStarted;   // 0xe3
    bool bShouldPickNewProcedure;   // 0xe4
    bool bChair;   // 0xe5
    bool bBed;   // 0xe6
    bool bWanderPreferred;   // 0xe7
    bool bMightHaveNextLocation;   // 0xe8
    bool bReservationWasStolen;   // 0xe9
    bool bUseOwnedOnly;   // 0xea
    bool bSceneFiller;   // 0xeb

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    int GetSandboxProcedure() const;
    bool QUseOwnedOnly() const;
};   // 0xf0
