// BGSProcedureDialogueExecState: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "shared/BGSTypedItem.h"
#include "shared/IProcedureTreeExecState.h"
#include "types/BGSTopicSubtypeUnion.h"

class BGSLoadFormBuffer;
class BGSProcessContext;
class BGSSaveFormBuffer;
class CustomActorPackageData;

class BGSProcedureDialogueExecState : public BGSTypedItem<BGSProcedureDialogueExecState,IProcedureTreeExecState>
{
public:
    virtual ~BGSProcedureDialogueExecState();
    virtual void RecycleChildren();
    virtual void SaveGame(BGSSaveFormBuffer *, CustomActorPackageData *);
    virtual void InitLoadGame(BGSLoadFormBuffer *);
    void ProcessHigh(BGSProcessContext &);
    void ProcessLow(BGSProcessContext &);

    float fEventWaitTimer;   // 0x8
    __declspec(align(4)) uint8_t hInitiatingActor[0x4];   // BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >, 0xc
    __declspec(align(4)) uint8_t hTargetActor[0x4];   // BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >, 0x10
    BGSTopicSubtypeUnion TopicSelection;   // 0x14
    bool bCompleted;   // 0x1c

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void Process(BGSProcessContext &);
};   // 0x20
