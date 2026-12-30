#pragma once
#include "f4_common.h"

struct BSTScatterTable {
    uint8_t pad[0x618];
    void* entries;
};
