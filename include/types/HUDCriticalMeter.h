// HUDCriticalMeter: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/BSGFxShaderFXTarget.h"
#include "types/HUDMeter.h"

class HUDCriticalMeter : public HUDMeter
{
public:
    virtual ~HUDCriticalMeter();
    virtual void SetForceVisible(bool);
    virtual float CalculatePercent();
    virtual void SetPercent(bool);

    BSGFxShaderFXTarget CritMeterStars_mc;   // 0x330
};   // 0x3e0
