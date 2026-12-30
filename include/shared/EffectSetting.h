#pragma once
#include "f4_common.h"

class EffectSetting {
public:
    unsigned char precedingData[0x70];
    struct EffectSettingData {
        unsigned char precedingArchetype[0x60];
        int archetype;
    } data;
};
