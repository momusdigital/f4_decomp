// BGSActionData: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/ActionInput.h"
#include "types/ActionOutput.h"

class BGSActionData : public ActionInput, public ActionOutput
{
public:
    virtual ~BGSActionData();
    virtual BGSActionData *CreateCopy() const;
    virtual bool DoIt();
    void CopyTo(BGSActionData &) const;
    bool QOnlyGet();
    bool QOnlyRun();
    void OnlyGet();
    void OnlyRun();
    void ClearGetRun();

    unsigned int uiFlags;   // 0x58
};   // 0x60
