// BGSProcedurePatrolExecState: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "shared/BGSTypedItem.h"
#include "shared/IProcedureTreeExecState.h"

class BGSLoadFormBuffer;
class BGSProcedureSitSleepExecState;
class BGSProcedureUseIdleMarkerExecState;
class CustomActorPackageData;
class PatrolActorPackageData;

class BGSProcedurePatrolExecState : public BGSTypedItem<BGSProcedurePatrolExecState,IProcedureTreeExecState>
{
public:
    virtual ~BGSProcedurePatrolExecState();
    virtual void LoadGame(BGSLoadFormBuffer *, CustomActorPackageData *);
    float GetPatrolPointRadius() const;

    float fStandardPatrolPointRadius;   // 0x8
    PatrolActorPackageData *pPatrolData;   // 0x10
    BGSProcedureUseIdleMarkerExecState *pUseIdleMarkerExecState;   // 0x18
    BGSProcedureSitSleepExecState *pSitSleepExecState;   // 0x20
    __declspec(align(8)) uint8_t FurnTarget[0x20];   // BGSPackageDataRef, 0x28
    __declspec(align(8)) uint8_t spPathRequest[0x8];   // BSTSmartPointer<PathingRequest,BSTSmartPointerIntrusiveRefCount>, 0x48
    __declspec(align(8)) uint8_t spNextPathRequest[0x8];   // BSTSmartPointer<PathingRequest,BSTSmartPointerIntrusiveRefCount>, 0x50
    __declspec(align(8)) uint8_t spNextPath[0x8];   // BSTSmartPointer<BSPathingSolution,BSTSmartPointerIntrusiveRefCount>, 0x58
    __declspec(align(8)) uint8_t spToOneAheadMarkerPathRequest[0x8];   // BSTSmartPointer<PathingRequest,BSTSmartPointerIntrusiveRefCount>, 0x60
    __declspec(align(8)) uint8_t spOneToTwoAheadMarkerPathRequest[0x8];   // BSTSmartPointer<PathingRequest,BSTSmartPointerIntrusiveRefCount>, 0x68
    __declspec(align(8)) uint8_t spBuildingNextPathQueue[0x8];   // BSTSmartPointer<BSActorPathingMessageQueue,BSTSmartPointerIntrusiveRefCount>, 0x70
    bool bPathThroughMarker;   // 0x78
    bool bCompleted;   // 0x79
    bool bInitInFlight;   // 0x7a
};   // 0x80
