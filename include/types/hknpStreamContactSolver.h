// hknpStreamContactSolver: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/hknpStreamContactSolverBase.h"

struct hkResult;
class hknpBody;
struct hknpCdBodyBase;
struct hknpCollisionFlags;
struct hknpCsContactJacInjector;
class hknpCsContactJacWriter;
class hknpCsJacRange;
class hknpCsUint8Reader;
class hknpCsUint8Writer;
struct hknpIdxRange;
struct hknpManifold;
struct hknpManifoldCollisionCache;
class hknpMaterial;
class hknpModifierManager;
class hknpMotion;
class hknpSimulationThreadContext;
struct hknpSolverInfo;
struct hknpSolverStep;
class hknpSolverStepInfo;
class hknpSolverVelocity;
struct hknpStreamContactJacobian;

class hknpStreamContactSolver : public hknpStreamContactSolverBase
{
public:
    virtual ~hknpStreamContactSolver();
    static hknpStreamContactJacobian *buildJacobianCacheless(const hknpManifold &, const hknpSolverInfo &, const hknpModifierManager *, float, float, float, hknpCollisionFlags, unsigned short, const hknpBody *, const hknpMotion *, const hknpMaterial *, const hknpBody *, const hknpMotion *, const hknpMaterial *, hknpCsContactJacWriter *);
    static hknpStreamContactJacobian *buildJacobianInplace(const hknpManifold &, const hknpSolverInfo &, const hknpModifierManager *, float, float, float, hknpCollisionFlags, unsigned short, const hknpBody *, const hknpMotion *, const hknpMaterial *, const hknpBody *, const hknpMotion *, const hknpMaterial *, void *);
    static hknpStreamContactJacobian *cloneJacobianIntoStream(const void *, hknpManifoldCollisionCache *, hknpCsUint8Reader *, hknpCsContactJacWriter *, void **);
    static hknpStreamContactJacobian *copyJacobianIntoStream(const void *, hknpManifoldCollisionCache *, int, unsigned char, unsigned char, hknpCsUint8Reader *, hknpCsContactJacWriter *, void **);
    static hkResult reuseJacobian(const hknpSimulationThreadContext *, const hknpSolverInfo &, const void *, hknpManifoldCollisionCache *, const hknpCdBodyBase &, const hknpCdBodyBase &, hknpCsUint8Reader *, hknpCsContactJacInjector *);
    virtual int getContactSolverType();
    virtual void bindInjectors(hknpCsContactJacInjector **, hknpCsContactJacWriter **, int);
    virtual void flushInjectors(hknpCsContactJacInjector **, int);
    virtual void initInjector(hknpCsContactJacInjector *, const hknpMotion *, const hknpBody *, const hknpMotion *, const hknpBody *);
    virtual void injectJacobian(hknpCsContactJacInjector *, unsigned int, const hknpSimulationThreadContext *, const hknpSolverInfo &, const hknpManifoldCollisionCache *, const hknpManifold *, const hknpCdBodyBase &, const hknpCdBodyBase &);
    virtual void initConstants(float, float);
    virtual void resetHintUsingSameBodies(hknpCsContactJacInjector *);
    virtual hknpCsJacRange *allocateTemps(hknpCsJacRange *, hknpCsUint8Writer **);
    virtual const hknpCsJacRange *solveJacobians(const hknpSimulationThreadContext &, const hknpSolverStepInfo &, const hknpSolverStep &, const hknpCsJacRange *, hknpSolverVelocity *, hknpSolverVelocity *, const hknpIdxRange &, const hknpIdxRange &);
};   // 0x10
