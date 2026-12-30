// hknpConstraint: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "hknpCollisionTypes.h"

struct hknpBodyId;
struct hkpConstraintAtom;
class hkpConstraintData;
struct hkpConstraintRuntime;

class hkClass;
class hknpConstraint
{
public:
    void initImmediate(hknpBodyId, hknpBodyId, hkpConstraintData *);
    bool isValid() const;
    unsigned int isEnabled() const;
    unsigned int isImmediate() const;
    void _initCommon(hknpBodyId, hknpBodyId, hkpConstraintData *);

    hknpBodyId m_bodyIdA;   // 0x0
    hknpBodyId m_bodyIdB;   // 0x4
    __declspec(align(8)) uint8_t m_data[0x8];   // hkRefPtr<hkpConstraintData>, 0x8
    __declspec(align(4)) uint8_t m_id[0x4];   // hkHandle<unsigned int,2147483647,hknpConstraintIdDiscriminant>, 0x10
    uint8_t m_immediateId[0x2];   // hkHandle<unsigned short,65535,hknpImmediateConstraintIdDiscriminant>, 0x14
    uint8_t m_flags[0x1];   // hkFlags<enum hknpConstraint::FlagsEnum,unsigned char>, 0x16
    uint8_t m_type[0x1];   // hkEnum<enum hkpConstraintData::ConstraintType,unsigned char>, 0x17
    const hkpConstraintAtom *m_atoms;   // 0x18
    unsigned short m_sizeOfAtoms;   // 0x20
    unsigned short m_sizeOfSchemas;   // 0x22
    unsigned char m_numSolverResults;   // 0x24
    unsigned char m_numSolverElemTemps;   // 0x25
    unsigned short m_runtimeSize;   // 0x26
    hkpConstraintRuntime *m_runtime;   // 0x28
    unsigned __int64 m_userData;   // 0x30

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    static const hkClass &staticClass();
};   // 0x38
