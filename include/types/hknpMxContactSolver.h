// hknpMxContactSolver: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/hknpContactConstraintSolver.h"

class hknpBody;
struct hknpCdBodyBase;
struct hknpCsContactJacInjector;
class hknpCsContactJacRange;
class hknpCsJacRange;
class hknpCsUint8Writer;
struct hknpIdxRange;
struct hknpManifold;
struct hknpManifoldCollisionCache;
class hknpMotion;
class hknpSimulationThreadContext;
struct hknpSolverInfo;
struct hknpSolverStep;
class hknpSolverStepInfo;
class hknpSolverVelocity;

class hknpMxContactSolver : public hknpContactConstraintSolver
{
public:
    virtual ~hknpMxContactSolver();
    static void stepJacobianBatch(const hknpSimulationThreadContext &, const hknpSolverInfo *, const hknpSolverStep &, hknpSolverVelocity *, hknpSolverVelocity *, const hknpCsContactJacRange *, void *);
    virtual void flushInjectors(hknpCsContactJacInjector **, int);
    virtual void initInjector(hknpCsContactJacInjector *, const hknpMotion *, const hknpBody *, const hknpMotion *, const hknpBody *);
    virtual void injectJacobian(hknpCsContactJacInjector *, unsigned int, const hknpSimulationThreadContext *, const hknpSolverInfo &, const hknpManifoldCollisionCache *, const hknpManifold *, const hknpCdBodyBase &, const hknpCdBodyBase &);
    virtual hknpCsJacRange *allocateTemps(hknpCsJacRange *, hknpCsUint8Writer **);
    virtual const hknpCsJacRange *solveJacobians(const hknpSimulationThreadContext &, const hknpSolverStepInfo &, const hknpSolverStep &, const hknpCsJacRange *, hknpSolverVelocity *, hknpSolverVelocity *, const hknpIdxRange &, const hknpIdxRange &);
};   // 0x10
