// BGSProcedurePlayIdleExecState: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSTEventSink.h"
#include "BSTEventSource.h"
#include "shared/BGSTypedItem.h"
#include "shared/IProcedureTreeExecState.h"

class BGSSaveFormBuffer;
class CustomActorPackageData;
class TESIdleForm;
struct TESPickNewIdleEvent;

class BGSProcedurePlayIdleExecState : public BGSTypedItem<BGSProcedurePlayIdleExecState,IProcedureTreeExecState>, public BSTEventSink<TESPickNewIdleEvent>
{
public:
    virtual ~BGSProcedurePlayIdleExecState();
    virtual int ProcessEvent(const TESPickNewIdleEvent &, BSTEventSource<TESPickNewIdleEvent> *);
    virtual void SaveGame(BGSSaveFormBuffer *, CustomActorPackageData *);

    __declspec(align(4)) uint8_t hActorRef[0x4];   // BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >, 0x10
    const TESIdleForm *pCurrentIdle;   // 0x18
    unsigned int uiIdlesPlayed;   // 0x20
};   // 0x28
