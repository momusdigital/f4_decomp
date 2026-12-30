// ExtraLastFinishedSequence: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSExtraData.h"
#include "BSFixedString.h"

class BSExtraData;

class ExtraLastFinishedSequence : public BSExtraData
{
public:
    virtual ~ExtraLastFinishedSequence();
    void ReplaceSequenceName(const char *);
    virtual bool CompareImpl(const BSExtraData &) const;

    BSFixedString LastSequenceName;   // 0x18
};   // 0x20
