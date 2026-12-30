// ExtraInstanceData: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSExtraData.h"

class TESBoundObject;

class ExtraInstanceData : public BSExtraData
{
public:
    virtual ~ExtraInstanceData();

    const TESBoundObject *pBase;   // 0x18
    __declspec(align(8)) uint8_t spData[0x8];   // BSTSmartPointer<TBO_InstanceData,BSTSmartPointerIntrusiveRefCount>, 0x20
};   // 0x28
