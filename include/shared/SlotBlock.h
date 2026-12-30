#pragma once
#include "f4_common.h"

struct SlotBlock {
    void* slots[128];
    SlotBlock* next;
};
