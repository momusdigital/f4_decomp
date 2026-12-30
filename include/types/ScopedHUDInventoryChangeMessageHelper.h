// ScopedHUDInventoryChangeMessageHelper: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

class ExtraDataList;
class TESBoundObject;

class ScopedHUDInventoryChangeMessageHelper
{
public:
    void HandleRemoveFromStack(const ExtraDataList &, unsigned int);

    TESBoundObject *pBoundObject;   // 0x0
    __declspec(align(8)) uint8_t RemoveItemDataA[0x70];   // BSTSmallArray<HUDInventoryChangeMessageEvent,4>, 0x8
};   // 0x78
