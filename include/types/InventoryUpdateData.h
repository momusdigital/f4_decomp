// InventoryUpdateData: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/IUIMessageData.h"

class TESBoundObject;

class InventoryUpdateData : public IUIMessageData
{
public:
    virtual ~InventoryUpdateData();

    __declspec(align(4)) uint8_t hInventoryRef[0x4];   // BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >, 0x18
    const TESBoundObject *pUpdateObj;   // 0x20
};   // 0x28
