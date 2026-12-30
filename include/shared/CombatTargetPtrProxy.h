#pragma once
#include "f4_common.h"

// Built by CombatAimController::GetTarget; CombatTargetPtr's constructor reads it.
class CombatTargetPtrProxy
{
public:
    void* pUnknown00;      // 0x00 meaning unknown
    uint32_t uiHandle;     // 0x08 target handle (name is a guess)
    void* pUnknown10;      // 0x10 meaning unknown
    uint32_t uiUnknown18;  // 0x18 meaning unknown
};
