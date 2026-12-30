// BGSProcedureEatExecState: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "shared/BGSTypedItem.h"
#include "shared/IProcedureTreeExecState.h"

class BGSLoadFormBuffer;
class BGSProcessContext;
class CustomActorPackageData;
class TESBoundObject;

class BGSProcedureEatExecState : public BGSTypedItem<BGSProcedureEatExecState,IProcedureTreeExecState>
{
public:
    virtual ~BGSProcedureEatExecState();
    void Init(bool);
    void Process(BGSProcessContext &);
    virtual void LoadGame(BGSLoadFormBuffer *, CustomActorPackageData *);
    virtual void InitLoadGame(BGSLoadFormBuffer *);
    void ProcessHigh(BGSProcessContext &);

    TESBoundObject *pTargetFoodObject;   // 0x8
    unsigned int uiTargetFoodType;   // 0x10
    bool bAteRealFood;   // 0x14
    bool bCreateFakeFood;   // 0x15
};   // 0x18
