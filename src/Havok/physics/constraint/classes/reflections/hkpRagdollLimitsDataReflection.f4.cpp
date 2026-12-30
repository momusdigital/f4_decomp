// Functions of Havok/physics/constraint/classes/reflections/hkpRagdollLimitsDataReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include "hkPlanarPrelude.h"

// @f4 0x141df3050  Havok/physics/constraint/data/ragdolllimits/hkpRagdollLimitsData.inl:101


class hkpConstraintData
{
public:
    hkpConstraintData(hkFinishLoadedObjectFlag f);
    virtual ~hkpConstraintData();

    char pad08[0x20 - 8];
};

// src: PC_PDB_2019 0x141df3050
class hkpRagdollLimitsData : public hkpConstraintData
{
public:
    hkpRagdollLimitsData(hkFinishLoadedObjectFlag f);
    void setConeLimitStabilization(hkBool enable);

    char pad020[0xb6 - 0x20];
    char m_coneLimitStabilization;      // 0xb6 placeholder
    char pad0b7[0xf0 - 0xb7];
};

hkpRagdollLimitsData::hkpRagdollLimitsData(hkFinishLoadedObjectFlag f)
    : hkpConstraintData(f)
{
    if (f.m_finishing && m_coneLimitStabilization)
        setConeLimitStabilization(true);
}
