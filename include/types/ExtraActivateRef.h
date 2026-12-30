// ExtraActivateRef: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSExtraData.h"
#include "BSSimpleList.h"

class BSExtraData;
struct REF_ACTIVATE_DATA;
class TESObjectREFR;

class ExtraActivateRef : public BSExtraData
{
public:
    virtual ~ExtraActivateRef();
    void Copy(BSExtraData *);
    const REF_ACTIVATE_DATA *GetData(TESObjectREFR *) const;
    REF_ACTIVATE_DATA *GetData(TESObjectREFR *);
    virtual bool CompareImpl(const BSExtraData &) const;

    unsigned char cActivateFlags;   // 0x18
    BSSimpleList<REF_ACTIVATE_DATA *> ParentList;   // 0x20
};   // 0x30
