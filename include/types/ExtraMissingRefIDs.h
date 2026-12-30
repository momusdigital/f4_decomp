// ExtraMissingRefIDs: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSExtraData.h"

class TESObjectREFR;

class ExtraMissingRefIDs : public BSExtraData
{
public:
    virtual ~ExtraMissingRefIDs();
    void SetEnableParentID(unsigned int);
    TESObjectREFR *GetEnableParentRef() const;
    TESObjectREFR *GetAttachRef() const;

    __declspec(align(8)) uint8_t ActivateParentA[0x18];   // BSTSmallArray<ExtraMissingRefIDs::ActivateParentID,1>, 0x18
    unsigned int uiEnableParentID;   // 0x30
    unsigned int uiAttachRefID;   // 0x34
};   // 0x38
