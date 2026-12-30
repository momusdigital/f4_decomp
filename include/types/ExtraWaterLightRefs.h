// ExtraWaterLightRefs: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSExtraData.h"
#include "BSSimpleList.h"
#include "TESObjectREFR.h"

class BSExtraData;
class TESObjectREFR;

class ExtraWaterLightRefs : public BSExtraData
{
public:
    virtual ~ExtraWaterLightRefs();
    void ClearReferenceData();
    void AddReference(TESObjectREFR *);
    virtual bool CompareImpl(const BSExtraData &) const;

    BSSimpleList<TESObjectREFR *> RefList;   // 0x18

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void Copy(BSExtraData *);
    void RemoveReference(TESObjectREFR *);
};   // 0x28
