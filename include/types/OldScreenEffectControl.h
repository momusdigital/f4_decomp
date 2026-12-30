// OldScreenEffectControl: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "NiPoint2.h"

class OldScreenEffectControl
{
public:
    void SetFlickerDelay(float, float);
    void SetFlickerDuration(float, float);

    NiPoint2 UVOffset;   // 0x0
    float fBurstAmount;   // 0x8
    float fBrightness;   // 0xc
    float fVScanState;   // 0x10
    float fVScanRate;   // 0x14
    float fPulseIntensity;   // 0x18
    float fPulseRate;   // 0x1c
    float fFlickerMinDelay;   // 0x20
    float fFlickerMaxDelay;   // 0x24
    float fFlickerMinDuration;   // 0x28
    float fFlickerMaxDuration;   // 0x2c
    float fFlickerFrequency;   // 0x30
    float fFlickerBrightness;   // 0x34
    float fVScanDelayMin;   // 0x38
    float fVScanDelayMax;   // 0x3c
    bool bDoScanlines;   // 0x40
    float fBurstState;   // 0x44
    float fBurstFadeRate;   // 0x48
    float fShudderState;   // 0x4c
    float fVScanDelay;   // 0x50
    float fFlickerDelay;   // 0x54
    float fVHoldState;   // 0x58
    float fShudderScale;   // 0x5c
    float fShudderLength;   // 0x60
    float fVHoldRate;   // 0x64
    float fTime;   // 0x68
    bool bFlickering;   // 0x6c

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    const float QBurstAmount();
    const float QBrightness();
    void Update();
};   // 0x70
