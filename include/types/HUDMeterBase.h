// HUDMeterBase: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "shared/BSTOptional.h"
#include "types/BSFixedStringCS.h"
#include "types/BSGFxShaderFXTarget.h"
#include "types/HUDComponentBase.h"

class HUDMeterBase : public HUDComponentBase
{
public:
    virtual ~HUDMeterBase();
    void SetMeterPercent(float);
    void SetBackgroundPercent(float);
    void SetLabel(const char *, bool);
    void SetMeterFlashing(bool);

    BSGFxShaderFXTarget DisplayText;   // 0xf8
    BSGFxShaderFXTarget BarMC;   // 0x1a8
    BSGFxShaderFXTarget BracketMC;   // 0x258
    __declspec(align(8)) uint8_t OptionalBarMC[0x8];   // std::unique_ptr<BSGFxShaderFXTarget,std::default_delete<BSGFxShaderFXTarget> >, 0x308
    BSTOptional<BSFixedStringCS> CurrentLabelText;   // 0x310
};   // 0x320
