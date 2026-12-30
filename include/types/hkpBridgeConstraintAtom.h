// hkpBridgeConstraintAtom: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/hkpConstraintAtom.h"

class hkpConstraintData;

struct hkpBridgeConstraintAtom : public hkpConstraintAtom
{
public:
    void init(hkpConstraintData *);

    void *m_buildJacobianFunc;   // function *, 0x8
    hkpConstraintData *m_constraintData;   // 0x10
    unsigned char m_padding[4];   // 0x18
};   // 0x20
