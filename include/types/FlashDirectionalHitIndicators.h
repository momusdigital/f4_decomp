// FlashDirectionalHitIndicators: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/HUDComponentBase.h"

class HUDDirectionalHitIndicatorDataArray;

class FlashDirectionalHitIndicators : public HUDComponentBase
{
public:
    virtual ~FlashDirectionalHitIndicators();
    void ProcessActiveDirectionalHits(const HUDDirectionalHitIndicatorDataArray &);

    __declspec(align(8)) uint8_t DirectionalHitIndicatorsA[0x18];   // BSTArray<std::unique_ptr<FlashDirectionalHitIndicators::SingleDirectionalHitIndicator,std:, 0xf8
};   // 0x110
