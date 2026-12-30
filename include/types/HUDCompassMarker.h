// HUDCompassMarker: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/BSFixedStringCS.h"
#include "types/HUDCompassMarkerBase.h"
#include "types/HUDMarkerData.h"

class HUDMarkerData;

class HUDCompassMarker : public HUDCompassMarkerBase
{
public:
    virtual ~HUDCompassMarker();
    void SetCompassMarkerData(const HUDMarkerData &);
    void SetCompassMarkerDataInvalid();

    HUDMarkerData CompassMarkerData;   // 0xb8
    BSFixedStringCS MajorFrameLabel;   // 0xf0
    BSFixedStringCS MinorFrameLabel;   // 0xf8
    __declspec(align(8)) uint8_t spLocationIcon_mc[0x8];   // std::unique_ptr<BSGFxDisplayObject,std::default_delete<BSGFxDisplayObject> >, 0x100
    __declspec(align(8)) uint8_t spMarkerShape_mc[0x8];   // std::unique_ptr<BSGFxDisplayObject,std::default_delete<BSGFxDisplayObject> >, 0x108
    float MarkerDistanceSqr;   // 0x110
    int eMapMarkerType;   // 0x114
};   // 0x118
