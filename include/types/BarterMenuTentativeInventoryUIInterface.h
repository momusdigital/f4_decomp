// BarterMenuTentativeInventoryUIInterface: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/InventoryUserUIInterface.h"

class BGSInventoryItem;

class BarterMenuTentativeInventoryUIInterface : public InventoryUserUIInterface
{
public:
    bool RemoveEntry(const BGSInventoryItem &, unsigned int);
};   // 0x80
