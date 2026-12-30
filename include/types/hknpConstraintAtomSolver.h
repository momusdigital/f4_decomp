// hknpConstraintAtomSolver: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/hknpConstraintSolver.h"

class hknpCdPairWriter;
class hknpCsAtomJacRange;
class hknpCsAtomJacWriter;
class hknpCsJacRange;
class hknpCsUint8Writer;
struct hknpIdxRange;
class hknpSimulationThreadContext;
struct hknpSolverInfo;
struct hknpSolverStep;
class hknpSolverStepInfo;
class hknpSolverSumVelocity;
class hknpSolverVelocity;

class hknpConstraintAtomSolver : public hknpConstraintSolver
{
public:
    virtual ~hknpConstraintAtomSolver();
    void setupConstraints(hknpSimulationThreadContext *, hknpCsAtomJacWriter &, hknpCsUint8Writer &, hknpCdPairWriter *);
    virtual const hknpCsJacRange *solveJacobians(const hknpSimulationThreadContext &, const hknpSolverStepInfo &, const hknpSolverStep &, const hknpCsJacRange *, hknpSolverVelocity *, hknpSolverVelocity *, const hknpIdxRange &, const hknpIdxRange &);
    static void solveJacobiansImpl(const hknpSimulationThreadContext *, const hknpSolverInfo &, const hknpSolverStep &, const hknpCsAtomJacRange *, void *, const hknpSolverSumVelocity *, hknpSolverVelocity *, const hknpSolverSumVelocity *, hknpSolverVelocity *);
};   // 0x10
