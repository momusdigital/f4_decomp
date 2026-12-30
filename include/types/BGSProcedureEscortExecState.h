// BGSProcedureEscortExecState: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "AITimeStamp.h"
#include "shared/BGSTypedItem.h"
#include "shared/IProcedureTreeExecState.h"
#include "types/BGSDeferredPathHelper.h"

class BGSLoadFormBuffer;
class BGSProcedureCleanUpContext;
class BGSSaveFormBuffer;
class CustomActorPackageData;
class IAIWorldLocation;

class BGSProcedureEscortExecState : public BGSTypedItem<BGSProcedureEscortExecState,IProcedureTreeExecState>
{
public:
    virtual ~BGSProcedureEscortExecState();
    virtual void SaveGame(BGSSaveFormBuffer *, CustomActorPackageData *);
    virtual void LoadGame(BGSLoadFormBuffer *, CustomActorPackageData *);
    virtual void InitLoadGame(BGSLoadFormBuffer *);
    virtual void CleanUp(BGSProcedureCleanUpContext &);

    const IAIWorldLocation *pDestination;   // 0x8
    __declspec(align(8)) uint8_t EscortedActorsA[0x18];   // BSTArray<BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >,BSTArrayHeapAllocator>, 0x10
    __declspec(align(8)) uint8_t spPathRequest[0x8];   // BSTSmartPointer<PathingRequest,BSTSmartPointerIntrusiveRefCount>, 0x28
    BGSDeferredPathHelper DeferredPathHelper;   // 0x30
    __declspec(align(8)) uint8_t spMeToGoalRequest[0x8];   // BSTSmartPointer<BSPathingRequest,BSTSmartPointerIntrusiveRefCount>, 0x48
    __declspec(align(8)) uint8_t spEscortedToGoalRequest[0x8];   // BSTSmartPointer<BSPathingRequest,BSTSmartPointerIntrusiveRefCount>, 0x50
    __declspec(align(8)) uint8_t spMeToGoalMessageQueue[0x8];   // BSTSmartPointer<BSActorPathingMessageQueue,BSTSmartPointerIntrusiveRefCount>, 0x58
    __declspec(align(8)) uint8_t spEscortedToGoalMessageQueue[0x8];   // BSTSmartPointer<BSActorPathingMessageQueue,BSTSmartPointerIntrusiveRefCount>, 0x60
    float fStartStopDelay;   // 0x68
    AITimeStamp WaitEventTime;   // 0x6c
    float fDistEscorterToGoal;   // 0x70
    float fDistEscortedToGoal;   // 0x74
    bool bInitialized;   // 0x78
    bool bPreferPreferredPath;   // 0x79
    bool bWaitingForEscortedActors;   // 0x7a
    bool bEscorterArrived;   // 0x7b
    bool bSucceeded;   // 0x7c
};   // 0x80
