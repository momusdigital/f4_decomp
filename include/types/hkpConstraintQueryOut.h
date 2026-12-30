// hkpConstraintQueryOut: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

class hkpConstraintQueryOut
{
public:
    __declspec(align(8)) uint8_t m_jacobianSchemas[0x8];   // hkPadSpu<hkpJacobianSchema *>, 0x0
    __declspec(align(8)) uint8_t m_constraintRuntime[0x8];   // hkPadSpu<hkpConstraintRuntime *>, 0x8
    __declspec(align(8)) uint8_t m_constraintRuntimeInMainMemory[0x8];   // hkPadSpu<void *>, 0x10
};   // 0x18
