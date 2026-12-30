// HUDCompassDirectionMarker: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "shared/BSGFxDisplayObject.h"
#include "types/HUDCompassMarkerBase.h"

class HUDCompassDirectionMarker : public HUDCompassMarkerBase
{
public:
    virtual ~HUDCompassDirectionMarker();

    BSGFxDisplayObject Direction_tf;   // 0xb8
    float fHeading;   // 0x108
};   // 0x110
