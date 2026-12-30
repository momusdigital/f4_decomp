// hknpBuildConstraintJacobiansTask: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/hkTask.h"

class hknpBuildConstraintJacobiansTask : public hkTask
{
public:
    virtual ~hknpBuildConstraintJacobiansTask();
    virtual void process();

    int m_inputType;   // 0x10
    __declspec(align(8)) uint8_t m_simulationContext[0x8];   // hknpSimulationContext &, 0x18
    void *m_constraintStates;   // const hknpConstraintAtomSolverSetup::ConstraintStates *, 0x20
    void *m_constraintGroups;   // const hknpConstraintAtomSolverSetup::ConstraintGroups *, 0x28
    unsigned int m_currentGroupIndex;   // 0x30
    __declspec(align(8)) uint8_t m_solverData[0x8];   // hkPadSpu<hknpSolverData * *>, 0x38
};   // 0x40
