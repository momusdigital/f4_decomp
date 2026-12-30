// BGSInventoryListEvent
// src: PC_PDB_2019
#pragma once

namespace BGSInventoryListEvent
{
    enum Type : unsigned short
    {
        AddStack,
        ChangedStack,
        AddNewItem,
        RemoveItem,
        Clear,
        UpdateWeight,
    };
}
