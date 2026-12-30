// TESTrapHitEvent: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/TESTriggerEvent.h"
#include "types/hkVector4f.h"

struct TESTrapHitEvent : public TESTriggerEvent
{
public:
    int eEventType;   // 0x10
    hkVector4f trapVelocity;   // 0x20
    hkVector4f trapLocation;   // 0x30
    unsigned int eMaterial;   // 0x40
    int eMotionType;   // 0x44
    bool bInitialHit;   // 0x48
};   // 0x50
