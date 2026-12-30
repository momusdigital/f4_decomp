// BGSProcedureUseIdleMarkerExecState: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "AITimeStamp.h"
#include "BSTEventSink.h"
#include "BSTEventSource.h"
#include "shared/BGSTypedItem.h"
#include "shared/IProcedureTreeExecState.h"

class BGSLoadFormBuffer;
class BGSProcessContext;
class BGSSaveFormBuffer;
class CustomActorPackageData;
class TESIdleForm;
struct TESPickNewIdleEvent;

class BGSProcedureUseIdleMarkerExecState : public BGSTypedItem<BGSProcedureUseIdleMarkerExecState,IProcedureTreeExecState>, public BSTEventSink<TESPickNewIdleEvent>
{
public:
    virtual ~BGSProcedureUseIdleMarkerExecState();
    void Process(BGSProcessContext &);
    virtual void RecycleChildren();
    virtual int ProcessEvent(const TESPickNewIdleEvent &, BSTEventSource<TESPickNewIdleEvent> *);
    virtual void SaveGame(BGSSaveFormBuffer *, CustomActorPackageData *);
    virtual void LoadGame(BGSLoadFormBuffer *, CustomActorPackageData *);
    virtual void InitLoadGame(BGSLoadFormBuffer *);
    void ProcessHigh(BGSProcessContext &);
    void ProcessLow(BGSProcessContext &);
    void StartMoving(BGSProcessContext &);
    void UpdateMovingToTarget(BGSProcessContext &);
    void UpdateAtTarget(BGSProcessContext &);

    bool bNewPackage;   // 0x10
    __declspec(align(4)) uint8_t hActorRef[0x4];   // BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >, 0x14
    __declspec(align(4)) uint8_t hTarget[0x4];   // BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >, 0x18
    TESIdleForm *pCurrentIdle;   // 0x20
    int iPackageIdleNumber;   // 0x28
    __declspec(align(8)) uint8_t spPathRequest[0x8];   // BSTSmartPointer<PathingRequest,BSTSmartPointerIntrusiveRefCount>, 0x30
    AITimeStamp AllowIdleTimer;   // 0x38
    int PathingFailedCounter;   // 0x3c
    bool bSkipMovement;   // 0x40
};   // 0x48
