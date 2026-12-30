// hkpWrappedConstraintData: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/hkpConstraintData.h"

class hkBool;
class hkpConstraintData;

class hkpWrappedConstraintData : public hkpConstraintData
{
public:
    virtual ~hkpWrappedConstraintData();
    virtual const hkpConstraintData *getWrappedConstraintData() const;
    virtual hkpConstraintData *accessWrappedConstraintData();
    virtual hkpWrappedConstraintData *deepClone() const;
    virtual hkBool isValid() const;
    void SetWrappedConstraintData(hkpConstraintData *);

    __declspec(align(8)) uint8_t m_constraintData[0x8];   // hkRefPtr<hkpConstraintData>, 0x18
};   // 0x20
