// HUDActorValueMeterBase: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSFixedString.h"
#include "types/BSGFxShaderFXTarget.h"
#include "types/HUDMeter.h"

class ActorValueInfo;
class HUDDataBase;

class HUDActorValueMeterBase : public HUDMeter
{
public:
    virtual ~HUDActorValueMeterBase();
    virtual void OnBeginFlashingMeter();
    virtual void OnFinishedFlashingMeter();
    virtual const ActorValueInfo *GetValueInfo() const;
    virtual bool CanPlaySoundEffects() const;
    virtual float CalculatePercent();
    void BeginFlashingMeterBar();
    virtual bool ProcessHUDMessage(const HUDDataBase &);

    BSGFxShaderFXTarget MeterBarInternal_mc;   // 0x330
    BSFixedString BarFlashStartSound;   // 0x3e0
    BSFixedString BarFlashedBrightSound;   // 0x3e8
    BSFixedString BarFlashedDarkSound;   // 0x3f0
    const ActorValueInfo *pActorValue;   // 0x3f8
    bool MeterBarFlashing;   // 0x400
};   // 0x408
