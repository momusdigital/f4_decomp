// HUDExplosivesDataModel: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSTEventSink.h"
#include "shared/HUDModes.h"

struct HUDModeEvent;

class HUDExplosivesDataModel : public BSTEventSink<HUDModeEvent>
{
public:
    virtual ~HUDExplosivesDataModel();
    void UpdateHUDModel();

    __declspec(align(8)) uint8_t CurrentExplosiveIndicators[0x30];   // BSTValueEventSource<ExplosiveIndicatorResultEvent>, 0x8
    HUDModes ValidHUDModes;   // 0x38
};   // 0x58
