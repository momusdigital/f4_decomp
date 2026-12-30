// BSGetTimeStepModifier: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/hkbModifier.h"

class hkbContext;

class BSGetTimeStepModifier : public hkbModifier
{
public:
    virtual ~BSGetTimeStepModifier();
    virtual void update(const hkbContext &, float);

    float m_timeStep;   // 0x58
};   // 0x60
