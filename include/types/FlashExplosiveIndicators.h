// FlashExplosiveIndicators: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/HUDComponentBase.h"

class HUDExplosiveIndicatorDataArray;

class FlashExplosiveIndicators : public HUDComponentBase
{
public:
    virtual ~FlashExplosiveIndicators();
    void ProcessActiveExplosives(const HUDExplosiveIndicatorDataArray &);

    __declspec(align(8)) uint8_t ExplosiveIndicatorsA[0x18];   // BSTArray<std::unique_ptr<FlashExplosiveIndicators::SingleExplosiveIndicator,std::default_d, 0xf8
};   // 0x110
