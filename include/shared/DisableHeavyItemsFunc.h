#pragma once
#include "f4_common.h"

// Tells whether an item is too heavy for the side it would go to.  src: PC_PDB_2019 (class name); layout src:
// reasoned (the weights and capacities of the container and the player)
class BGSInventoryItem;
class DisableHeavyItemsFunc {
public:
    float containerWeight;                   // +00
    float containerCapacity;                 // +04
    float playerWeight;                      // +08
    float playerCapacity;                    // +0C

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    bool IsItemTooHeavy(const BGSInventoryItem &, unsigned int, unsigned int, unsigned int &, bool) const;
};
