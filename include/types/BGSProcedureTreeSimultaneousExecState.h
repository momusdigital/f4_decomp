// BGSProcedureTreeSimultaneousExecState: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "shared/BGSTypedItem.h"
#include "shared/IProcedureTreeExecState.h"

class BGSTopicSubtypeUnion;
class IAIWorldLocation;

class BGSProcedureTreeSimultaneousExecState : public BGSTypedItem<BGSProcedureTreeSimultaneousExecState,IProcedureTreeExecState>
{
public:
    virtual ~BGSProcedureTreeSimultaneousExecState();
    virtual void RecycleChildren();
    virtual const BGSTopicSubtypeUnion *GetDialogueTopicSelection() const;
    virtual const IAIWorldLocation *GetHoldPositionLocation() const;

    __declspec(align(8)) uint8_t ChildInfoA[0x18];   // BSTArray<BGSProcedureTreeSimultaneousExecState::ChildInfo,BSTArrayHeapAllocator>, 0x8
};   // 0x20
