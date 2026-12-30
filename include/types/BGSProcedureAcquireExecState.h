// BGSProcedureAcquireExecState: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "shared/BGSTypedItem.h"
#include "shared/IProcedureTreeExecState.h"

class AITargetContext;
class BGSProcedureActivateExecState;
class BGSSaveFormBuffer;
class CustomActorPackageData;
class IAITarget;
class TESBoundObject;

class BGSProcedureAcquireExecState : public BGSTypedItem<BGSProcedureAcquireExecState,IProcedureTreeExecState>
{
public:
    virtual ~BGSProcedureAcquireExecState();
    bool SetTargetIfValid(IAITarget &, AITargetContext &, bool, bool, bool);
    virtual void SaveGame(BGSSaveFormBuffer *, CustomActorPackageData *);

    unsigned int uiAcquireCount;   // 0x8
    __declspec(align(4)) uint8_t hAcquireRef[0x4];   // BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >, 0xc
    unsigned int uiAcquireType;   // 0x10
    TESBoundObject *pAcquireObject;   // 0x18
    BGSProcedureActivateExecState *pActivateExecState;   // 0x20
    __declspec(align(8)) uint8_t TargetWrapper[0x20];   // BGSPackageDataRef, 0x28
};   // 0x48
