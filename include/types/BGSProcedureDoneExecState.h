// BGSProcedureDoneExecState: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "shared/BGSTypedItem.h"
#include "shared/IProcedureTreeExecState.h"

class BGSProcedureCleanUpContext;

class BGSProcedureDoneExecState : public BGSTypedItem<BGSProcedureDoneExecState,IProcedureTreeExecState>
{
public:
    virtual ~BGSProcedureDoneExecState();
    virtual void CleanUp(BGSProcedureCleanUpContext &);
    virtual void RecycleChildren();
};   // 0x8
