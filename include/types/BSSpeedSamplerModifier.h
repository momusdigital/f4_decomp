// BSSpeedSamplerModifier: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/hkbModifier.h"

class hkbContext;

class BSSpeedSamplerModifier : public hkbModifier
{
public:
    virtual ~BSSpeedSamplerModifier();
    virtual void update(const hkbContext &, float);

    int m_state;   // 0x58
    float m_direction;   // 0x5c
    float m_goalSpeed;   // 0x60
    float m_speedOut;   // 0x64
};   // 0x68
