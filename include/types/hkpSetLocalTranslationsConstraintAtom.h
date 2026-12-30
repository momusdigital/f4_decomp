// hkpSetLocalTranslationsConstraintAtom: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/hkVector4f.h"
#include "types/hkpConstraintAtom.h"

struct hkpConstraintAtom;

struct hkpSetLocalTranslationsConstraintAtom : public hkpConstraintAtom
{
public:
    hkpConstraintAtom *next() const;
    int numSolverResults() const;

    hkVector4f m_translationA;   // 0x10
    hkVector4f m_translationB;   // 0x20
};   // 0x30
