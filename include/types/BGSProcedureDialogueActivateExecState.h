// BGSProcedureDialogueActivateExecState: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "shared/BGSTypedItem.h"
#include "shared/IProcedureTreeExecState.h"
#include "types/BGSTopicSubtypeUnion.h"

class BGSLoadFormBuffer;
class BGSProcedureCleanUpContext;
class BGSProcedureDialogueExecState;
class BGSProcessContext;
class BGSSaveFormBuffer;
class CustomActorPackageData;
class IAIWorldLocation;

class BGSProcedureDialogueActivateExecState : public BGSTypedItem<BGSProcedureDialogueActivateExecState,IProcedureTreeExecState>
{
public:
    virtual ~BGSProcedureDialogueActivateExecState();
    virtual void RecycleChildren();
    virtual void CleanUp(BGSProcedureCleanUpContext &);
    void Process(BGSProcessContext &);
    virtual void SaveGame(BGSSaveFormBuffer *, CustomActorPackageData *);
    virtual void LoadGame(BGSLoadFormBuffer *, CustomActorPackageData *);
    void ProcessHigh(BGSProcessContext &);
    void ProcessLow(BGSProcessContext &);

    const IAIWorldLocation *pWaitLocation;   // 0x8
    const IAIWorldLocation *pTargetTriggerLocation;   // 0x10
    __declspec(align(8)) uint8_t spPathRequest[0x8];   // BSTSmartPointer<BSPathingRequest,BSTSmartPointerIntrusiveRefCount>, 0x18
    __declspec(align(4)) uint8_t hActorToSpeakTo[0x4];   // BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >, 0x20
    float fEventWaitTimer;   // 0x24
    BGSTopicSubtypeUnion TopicSelection;   // 0x28
    BGSProcedureDialogueExecState *pDialogueExecState;   // 0x30
    bool bHeadTrackTarget;   // 0x38
    bool bSceneRequested;   // 0x39
    bool bScenePlaying;   // 0x3a
};   // 0x40
