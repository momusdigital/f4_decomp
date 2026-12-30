#pragma once
#include "f4_common.h"

struct EntryManager {
    char pad000[0x100];
    char pending[1];  // 100
};
