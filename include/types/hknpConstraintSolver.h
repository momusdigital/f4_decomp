// hknpConstraintSolver: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "havok_base.h"

class hknpCsJacRange;
class hknpCsUint8Writer;
struct hknpIdxRange;
class hknpSimulationThreadContext;
struct hknpSolverStep;
class hknpSolverStepInfo;
class hknpSolverVelocity;

class hknpConstraintSolver : public hkReferencedObject
{
public:
    virtual ~hknpConstraintSolver();
    virtual hknpCsJacRange *allocateTemps(hknpCsJacRange *, hknpCsUint8Writer **);
    virtual const hknpCsJacRange *solveJacobians(const hknpSimulationThreadContext &, const hknpSolverStepInfo &, const hknpSolverStep &, const hknpCsJacRange *, hknpSolverVelocity *, hknpSolverVelocity *, const hknpIdxRange &, const hknpIdxRange &);
};   // 0x10
