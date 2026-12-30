// ExtraActivateText: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSExtraData.h"

class BGSMessage;
class BSExtraData;

class ExtraActivateText : public BSExtraData
{
public:
    virtual ~ExtraActivateText();
    virtual bool CompareImpl(const BSExtraData &) const;

    BGSMessage *pActivateText;   // 0x18
};   // 0x20
