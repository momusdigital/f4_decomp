// IDLE_ANIM_ROOT: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSFixedString.h"

class IDLE_ANIM_ROOT
{
public:
    __declspec(align(8)) uint8_t ActionAnimA[0x20];   // NiFormArray, 0x0
    __declspec(align(8)) uint8_t LooseAnimA[0x20];   // NiFormArray, 0x20
    BSFixedString BehaviorGraphName;   // 0x40
};   // 0x48
