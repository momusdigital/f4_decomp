#pragma once
#include "f4_common.h"

class TESCameraState {
public:
    virtual ~TESCameraState();

    uint64_t uiUnk08;    // 0x8
    uint64_t uiUnk10;    // 0x10
    uint64_t uiUnk18;    // 0x18
    unsigned int uiId;   // 0x20
    unsigned int uiUnk24;   // 0x24
    uint64_t uiUnk28;    // 0x28
    uint64_t uiUnk30;    // 0x30
    uint64_t uiUnk38;    // 0x38
    uint64_t uiUnk40;    // 0x40
    uint64_t uiUnk48;    // 0x48
    uint64_t uiUnk50;    // 0x50
    uint64_t uiUnk58;    // 0x58
    float fUnk60;        // 0x60
};
