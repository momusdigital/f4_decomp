// hknpBreakableConstraintData: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/hkpWrappedConstraintData.h"

class hkpWrappedConstraintData;

class hknpBreakableConstraintData : public hkpWrappedConstraintData
{
public:
    virtual ~hknpBreakableConstraintData();
    float getBreakingThreshold() const;
    void setBreakingThreshold(float);
    virtual int getType() const;
    virtual hkpWrappedConstraintData *deepClone() const;

    float m_threshold;   // 0x20
};   // 0x28
