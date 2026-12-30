// hknpMalleableConstraintData: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/hkBool.h"
#include "types/hknpBridgeConstraintAtom.h"
#include "types/hkpWrappedConstraintData.h"

class hkpConstraintQueryIn;
class hkpConstraintQueryOut;
class hkpWrappedConstraintData;

class hknpMalleableConstraintData : public hkpWrappedConstraintData
{
public:
    virtual ~hknpMalleableConstraintData();
    float getStrength() const;
    virtual void buildJacobian(const hkpConstraintQueryIn &, hkpConstraintQueryOut &);
    virtual hkpWrappedConstraintData *deepClone() const;

    hknpBridgeConstraintAtom m_atom;   // 0x20
    hkBool m_wantsRuntime;   // 0x38
    float m_strength;   // 0x3c

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void setStrength(float);
};   // 0x40
