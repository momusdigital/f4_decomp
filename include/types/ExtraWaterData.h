// ExtraWaterData: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSExtraData.h"

class BSExtraData;

class ExtraWaterData : public BSExtraData
{
public:
    virtual ~ExtraWaterData();
    virtual bool CompareImpl(const BSExtraData &) const;

    __declspec(align(8)) uint8_t spWater[0x8];   // BSTSmartPointer<BGSWaterCollisionManager::BGSWaterUpdateI,BSTSmartPointerIntrusiveRefCount, 0x18
    void *pCurrentArray;   // BSCurrent::ActionArray *, 0x20
};   // 0x28
