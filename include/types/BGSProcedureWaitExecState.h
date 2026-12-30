// BGSProcedureWaitExecState: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "shared/BGSTypedItem.h"
#include "shared/IProcedureTreeExecState.h"

class BGSLoadFormBuffer;

class BGSProcedureWaitExecState : public BGSTypedItem<BGSProcedureWaitExecState,IProcedureTreeExecState>
{
public:
    virtual ~BGSProcedureWaitExecState();
    virtual void RecycleChildren();
    virtual void InitLoadGame(BGSLoadFormBuffer *);

    float fDelayTimer;   // 0x8
};   // 0x10
