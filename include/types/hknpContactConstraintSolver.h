// hknpContactConstraintSolver: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/hknpConstraintSolver.h"

class hknpBody;
struct hknpCdBodyBase;
struct hknpCsContactJacInjector;
class hknpCsContactJacWriter;
struct hknpManifold;
struct hknpManifoldCollisionCache;
class hknpMotion;
class hknpSimulationThreadContext;
struct hknpSolverInfo;

class hknpContactConstraintSolver : public hknpConstraintSolver
{
public:
    virtual ~hknpContactConstraintSolver();
    virtual int getContactSolverType();
    virtual void createInjectors(int, hknpCsContactJacInjector **);
    virtual void destroyInjectors(hknpCsContactJacInjector **, int);
    virtual void bindInjectors(hknpCsContactJacInjector **, hknpCsContactJacWriter **, int);
    virtual void flushInjectors(hknpCsContactJacInjector **, int);
    virtual void initInjector(hknpCsContactJacInjector *, const hknpMotion *, const hknpBody *, const hknpMotion *, const hknpBody *);
    virtual void setMergeFriction(hknpCsContactJacInjector *, unsigned int);
    virtual void injectJacobian(hknpCsContactJacInjector *, unsigned int, const hknpSimulationThreadContext *, const hknpSolverInfo &, const hknpManifoldCollisionCache *, const hknpManifold *, const hknpCdBodyBase &, const hknpCdBodyBase &);
    virtual void initConstants(float, float);
    virtual void hintUsingSameBodies(hknpCsContactJacInjector *);
    virtual void resetHintUsingSameBodies(hknpCsContactJacInjector *);
    virtual void moveCrossGridRanges();
    virtual void copyCrossGridJacobians();
};   // 0x10
