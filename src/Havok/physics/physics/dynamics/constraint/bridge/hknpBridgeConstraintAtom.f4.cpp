// Functions of Havok/physics/physics/dynamics/constraint/bridge/hknpBridgeConstraintAtom in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <xmmintrin.h>
#include <intrin.h>
#include <new>
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x141f93440  Havok/physics/physics/dynamics/constraint/bridge/hknpBridgeConstraintAtom.cpp:38
namespace ns_hknpMalleableConstraintData_ctor_hkFinishLoadedObjectFlag {
// src: PC_PDB_2019 0x141f93440


class hkBool
{
public:
    char m_bool;
};

class hkpConstraintData
{
public:
    virtual ~hkpConstraintData();

    int m_unk08;
    int m_unk0C;
    int m_unk10;
    int m_unk14;
    int m_unk18;
    int m_unk1C;
};

class hkpWrappedConstraintData : public hkpConstraintData
{
public:
    hkpWrappedConstraintData(hkFinishLoadedObjectFlag f);
};

class hknpBridgeConstraintAtom
{
public:
    void init(hkpConstraintData* data, bool wantsRuntime);

    int m_unk00;
    int m_unk04;
    int m_unk08;
    int m_unk0C;
    int m_unk10;
    int m_unk14;
};

class hknpMalleableConstraintData : public hkpWrappedConstraintData
{
public:
    hknpMalleableConstraintData(hkFinishLoadedObjectFlag f);

    hknpBridgeConstraintAtom m_atom;  // 0x20
    hkBool m_wantsRuntime;            // 0x38
    float m_strength;                 // 0x3C
};

hknpMalleableConstraintData::hknpMalleableConstraintData(hkFinishLoadedObjectFlag f)
    : hkpWrappedConstraintData(f)
{
    if (f.m_finishing)
        m_atom.init(this, m_wantsRuntime.m_bool != 0);
}
}   // namespace ns_hknpMalleableConstraintData_ctor_hkFinishLoadedObjectFlag
