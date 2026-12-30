// BGSStoryManagerTreeForm: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "TESForm.h"

class BGSStoryManagerTreeVisitor;
class TESCondition;

class BGSStoryManagerTreeForm : public TESForm
{
public:
    virtual ~BGSStoryManagerTreeForm();
    virtual unsigned int QChildCount() const;
    virtual BGSStoryManagerTreeForm *GetChild(unsigned int) const;
    virtual TESCondition *QConditions();
    virtual int AcceptVisitor(BGSStoryManagerTreeVisitor &);

    unsigned int iLastVisitorID;   // 0x20
};   // 0x28
