#pragma once
#include "f4_common.h"
#include "shared/BGSAimModelData.h"

class BGSAimModel
{
public:
    char m_formPad[0x20];   // TESForm base
    BGSAimModelData data;   // +0x20
};
