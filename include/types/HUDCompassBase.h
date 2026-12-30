// HUDCompassBase: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/BSGFxShaderFXTarget.h"
#include "types/HUDComponentBase.h"

class HUDCompassBase : public HUDComponentBase
{
public:
    virtual ~HUDCompassBase();
    void ProcessCompassMarkerFunctor();
    void UpdateCompassDirection();

    BSGFxShaderFXTarget CompassBar_mc;   // 0xf8
    BSGFxShaderFXTarget CompassBGHolder_mc;   // 0x1a8
    BSGFxShaderFXTarget QuestMask_mc;   // 0x258
    BSGFxShaderFXTarget QuestMarkerHolder_mc;   // 0x308
    __declspec(align(8)) uint8_t QuestMarkersA[0x18];   // BSTArray<std::unique_ptr<HUDCompassMarker,std::default_delete<HUDCompassMarker> >,BSTArray, 0x3b8
    BSGFxShaderFXTarget OtherMask_mc;   // 0x3d0
    BSGFxShaderFXTarget OtherMarkerHolder_mc;   // 0x480
    __declspec(align(8)) uint8_t OtherMarkersA[0x18];   // BSTArray<std::unique_ptr<HUDCompassMarker,std::default_delete<HUDCompassMarker> >,BSTArray, 0x530
    __declspec(align(8)) uint8_t DirectionMarkersA[0x18];   // BSTArray<std::unique_ptr<HUDCompassDirectionMarker,std::default_delete<HUDCompassDirection, 0x548
    float fCompassRadius;   // 0x560
    float fCompassDirection;   // 0x564
};   // 0x568
