// BGSProcedureSayExecState: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "shared/BGSTypedItem.h"
#include "shared/IProcedureTreeExecState.h"

class BGSLoadFormBuffer;

class BGSProcedureSayExecState : public BGSTypedItem<BGSProcedureSayExecState,IProcedureTreeExecState>
{
public:
    virtual ~BGSProcedureSayExecState();
    virtual void RecycleChildren();
    virtual void InitLoadGame(BGSLoadFormBuffer *);

    bool bBeganSpeaking;   // 0x8
};   // 0x10
