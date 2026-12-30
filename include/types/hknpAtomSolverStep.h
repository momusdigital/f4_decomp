// hknpAtomSolverStep: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/hknpSolverStep.h"

struct hknpAtomSolverStep : public hknpSolverStep
{
public:
    __declspec(align(8)) uint8_t m_headerSchema[0x8];   // hkPadSpu<hknpJacobianHeaderSchema const *>, 0x30
};   // 0x40
