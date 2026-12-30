// hknpJacobianHeaderSchema: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

class hknpConstraint;
class hkpSolverResults;

class hknpJacobianHeaderSchema
{
public:
    void initHeader(hkpSolverResults *, int, hknpConstraint *);

    unsigned char m_typeLittleEndian;   // 0x0
    unsigned char m_solverResultStriding;   // 0x1
    uint8_t m_flags[0x1];   // hkFlags<enum hknpConstraint::FlagsEnum,unsigned char>, 0x2
    unsigned char m_typeBigEndian;   // 0x3
    __declspec(align(4)) uint8_t m_bodyASolverIndex[0x4];   // hkHandle<unsigned int,2147483647,hknpSolverIdDiscriminant>, 0x4
    __declspec(align(4)) uint8_t m_bodyBSolverIndex[0x4];   // hkHandle<unsigned int,2147483647,hknpSolverIdDiscriminant>, 0x8
    unsigned char m_cellIndexA;   // 0xc
    unsigned char m_cellIndexB;   // 0xd
    unsigned char m_isLinkFlipped;   // 0xe
    unsigned char m_schemaSizeDiv16;   // 0xf
    hkpSolverResults *m_solverResultInMainMemory;   // 0x10
    __declspec(align(4)) uint8_t m_constraintId[0x4];   // hkHandle<unsigned int,2147483647,hknpConstraintIdDiscriminant>, 0x18
    uint8_t m_immediateConstraintId[0x2];   // hkHandle<unsigned short,65535,hknpImmediateConstraintIdDiscriminant>, 0x1c
};   // 0x20
