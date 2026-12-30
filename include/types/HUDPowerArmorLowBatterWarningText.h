// HUDPowerArmorLowBatterWarningText: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSTEventSink.h"
#include "BSTEventSource.h"
#include "shared/BSGFxDisplayObject.h"
#include "types/HUDComponentBase.h"

struct PowerArmorLightData;

class HUDPowerArmorLowBatterWarningText : public HUDComponentBase, public BSTEventSink<PowerArmorLightData>
{
public:
    virtual ~HUDPowerArmorLowBatterWarningText();
    virtual void UpdateDisplayObject();
    virtual int ProcessEvent(const PowerArmorLightData &, BSTEventSource<PowerArmorLightData> *);

    BSGFxDisplayObject WarningText_mc;   // 0x100
    bool bShown;   // 0x150
};   // 0x158
