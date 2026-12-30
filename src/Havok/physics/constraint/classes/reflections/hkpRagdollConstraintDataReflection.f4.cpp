// Functions of Havok/physics/constraint/classes/reflections/hkpRagdollConstraintDataReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x141df0140  Havok/physics/constraint/data/ragdoll/hkpRagdollConstraintData.inl:96


class hkpConstraintData
{
public:
    hkpConstraintData(hkFinishLoadedObjectFlag f);
    virtual ~hkpConstraintData();

    char pad08[0x20 - 8];
};

class hkpRagdollConstraintData : public hkpConstraintData
{
public:
    hkpRagdollConstraintData(hkFinishLoadedObjectFlag f);
    void setConeLimitStabilization(hkBool enable);

    struct Atoms
    {
        Atoms(hkFinishLoadedObjectFlag f);
        char pad00[0x156 - 0x20];
        char m_coneLimitStabilization;      // 0x156
        char pad157[0x180 - 0x157];
    };

    Atoms m_atoms;      // 0x20
};

// src: PC_PDB_2019 0x141df0140
hkpRagdollConstraintData::hkpRagdollConstraintData(hkFinishLoadedObjectFlag f)
    : hkpConstraintData(f), m_atoms(f)
{
    if (f.m_finishing && m_atoms.m_coneLimitStabilization)
        setConeLimitStabilization(true);
}
