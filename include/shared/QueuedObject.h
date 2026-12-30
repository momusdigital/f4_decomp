#pragma once
#include "f4_common.h"

// The object whose state is tested.  src: reasoned name
struct QueuedObject {
    uint8_t m_pad00[0x0c];
    uint32_t m_uFlags0c;   // +0x0c
};
