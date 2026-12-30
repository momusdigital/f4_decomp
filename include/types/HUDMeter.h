// HUDMeter: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/HUDMeterBase.h"

class HUDDataBase;

class HUDMeter : public HUDMeterBase
{
public:
    virtual ~HUDMeter();
    virtual void SetPercent(bool);
    virtual void SetForceVisible(bool);
    virtual float CalculatePercent();
    virtual void UpdateDisplayObject();
    virtual bool ProcessHUDMessage(const HUDDataBase &);

    float fOldPercent;   // 0x320
    unsigned int uiDisplayTime;   // 0x324
    int eHUDMeterType;   // 0x328
    bool bForceVisible;   // 0x32c
};   // 0x330
