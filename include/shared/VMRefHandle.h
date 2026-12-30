#pragma once
#include "f4_common.h"

class TESObjectREFR;

struct VMRefHandle {
    TESObjectREFR* pRef;
    TESObjectREFR* pContainer;
    uint16_t usUniqueID;
};
