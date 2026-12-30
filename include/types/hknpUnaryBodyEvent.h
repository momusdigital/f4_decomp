// hknpUnaryBodyEvent: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "hknpCollisionTypes.h"
#include "types/hknpEvent.h"

struct hknpUnaryBodyEvent : public hknpEvent
{
public:
    hknpBodyId m_bodyId;   // 0x8
};   // 0xc
