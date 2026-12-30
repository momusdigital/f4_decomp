// BGSProcedureTreeConditionalItem: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "shared/IProcedureTreeItem.h"
#include "shared/TESCondition.h"

class IProcedureTreeItem;
class TESFile;
class TESForm;

class BGSProcedureTreeConditionalItem : public IProcedureTreeItem
{
public:
    virtual ~BGSProcedureTreeConditionalItem();
    virtual void Copy(const IProcedureTreeItem *, TESForm *);
    virtual void Load(TESFile *);

    TESCondition Condition;   // 0x8
};   // 0x10
