// IDLE_REPLAY_DELAY: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

class TESIdleForm;

struct IDLE_REPLAY_DELAY
{
public:
    const TESIdleForm *pIdleForm;   // 0x0
    float fDelay;   // 0x8
};   // 0x10
