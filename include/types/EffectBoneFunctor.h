// EffectBoneFunctor: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

struct EffectBoneFunctor
{
public:
    __declspec(align(8)) uint8_t rTerrainAdjustmentsA[0x8];   // BSTArray<BSTerrainEffect::BoneAdjustment,BSTArrayHeapAllocator> &, 0x0
    __declspec(align(8)) uint8_t rDynamicAdjustmentsA[0x8];   // BSTArray<BSTerrainEffect::BoneAdjustment,BSTArrayHeapAllocator> &, 0x8
};   // 0x10
