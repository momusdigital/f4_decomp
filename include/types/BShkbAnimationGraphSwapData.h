// BShkbAnimationGraphSwapData: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

struct BShkbAnimationGraphSwapData
{
public:
    __declspec(align(8)) uint8_t SubBehaviorA[0x18];   // BSTArray<`anonymous namespace'::BehaviorGraphSwapData,BSTArrayHeapAllocator>, 0x0
    __declspec(align(8)) uint8_t spSwapStateMachineClone[0x8];   // hkRefPtr<hkbStateMachine>, 0x18
    __declspec(align(8)) uint8_t spLocalBehavior[0x8];   // hkRefPtr<hkbBehaviorGraph>, 0x20
    __declspec(align(8)) uint8_t rInstanceDataLock[0x8];   // BSSpinLock &, 0x28
};   // 0x30
