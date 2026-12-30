#pragma once
#include "f4_common.h"
#include <intrin.h>
#include <new>
#include "shared/hkRefObj.h"

struct hkbClipTrigger {
    uint8_t unk00[0x8];
    hkRefObj* m_pntr;
};
