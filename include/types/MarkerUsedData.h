// MarkerUsedData: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "AITimeStamp.h"

struct MarkerUsedData
{
public:
    __declspec(align(4)) uint8_t hActorinMarker[0x4];   // BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >, 0x0
    unsigned int uiMarkerId;   // 0x4
    AITimeStamp Expiration;   // 0x8
};   // 0xc
