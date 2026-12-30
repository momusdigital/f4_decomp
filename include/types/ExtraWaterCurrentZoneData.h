// ExtraWaterCurrentZoneData: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSExtraData.h"
#include "NiPoint3.h"

class BSExtraData;
class TESObjectCELL;

class ExtraWaterCurrentZoneData : public BSExtraData
{
public:
    virtual ~ExtraWaterCurrentZoneData();
    virtual bool CompareImpl(const BSExtraData &) const;

    __declspec(align(8)) uint8_t ReferenceToActionMap[0x30];   // BSTHashMap<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,BSCurrent::Action , 0x18
    void *pCellAction;   // BSCurrent::Action *, 0x48
    TESObjectCELL *pAffectedCell;   // 0x50
    NiPoint3 kAngularVelocity;   // 0x58
    NiPoint3 kLinearVelocity;   // 0x64
};   // 0x70
