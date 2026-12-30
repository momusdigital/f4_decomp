// SCRIPT_EFFECT_DATA: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

struct SCRIPT_EFFECT_DATA
{
public:
    bool m_bScriptEffectStart;   // 0x0
    bool m_bScriptEffectFinish;   // 0x1
    float m_fSecondsElapsed;   // 0x4
};   // 0x8
