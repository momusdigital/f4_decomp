// ExtraLitWaterRefs: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSExtraData.h"
#include "BSSimpleList.h"
#include "TESObjectREFR.h"

class TESForm;

class BSExtraData;
class TESObjectREFR;
class ExtraLitWaterRefs : public BSExtraData
{
public:
    virtual ~ExtraLitWaterRefs();
    void InitItem(TESForm *);
    void ClearReferenceData();

    BSSimpleList<TESObjectREFR *> RefList;   // 0x18

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void Copy(BSExtraData *);
    void RemoveReference(TESObjectREFR *);
    void AddReference(TESObjectREFR *);
};   // 0x28
