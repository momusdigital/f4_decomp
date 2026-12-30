#pragma once
#include "f4_common.h"

// Private stand-ins until include/ has the types; the effect data after CommonLibF4 TESForms.h.
struct EffectSettingData
{
    bool IsFlagSet(uint32_t bit) const { return ((flags >> bit) & 1) != 0; }

    uint32_t flags;
};
