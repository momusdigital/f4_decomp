#pragma once
#include "f4_common.h"

struct InvInterfaceStateChangeEvent {
    InvInterfaceStateChangeEvent(int aeChange, unsigned int auiIndex) : eChange(aeChange), uiIndex(auiIndex) {}
    int eChange;
    unsigned int uiIndex;
};
