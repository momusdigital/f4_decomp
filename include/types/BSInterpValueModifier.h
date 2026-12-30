// BSInterpValueModifier: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/hkbModifier.h"

class hkbContext;

class BSInterpValueModifier : public hkbModifier
{
public:
    virtual ~BSInterpValueModifier();
    virtual void activate(const hkbContext &);
    virtual void update(const hkbContext &, float);

    float m_source;   // 0x58
    float m_target;   // 0x5c
    float m_result;   // 0x60
    float m_gain;   // 0x64
    float m_timeStep;   // 0x68
};   // 0x70
