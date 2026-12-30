// hknpStreamContactSolverBase: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/hknpContactConstraintSolver.h"
#include "types/hknpStreamContactSolverTypes.h"

class hknpStreamContactSolverBase : public hknpStreamContactSolverTypes, public hknpContactConstraintSolver
{
public:
    virtual ~hknpStreamContactSolverBase();
    virtual void buildJacobianV();
};   // 0x10
