// hknpSoftContactModifier: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "hknpCollisionTypes.h"

struct hknpCdBody;
struct hknpCdBodyBase;
struct hknpContactJacobian;
struct hknpManifold;
struct hknpManifoldCollisionCache;
class hknpModifierSharedData;
class hknpSimulationThreadContext;
struct hknpSolverInfo;
struct hknpStreamContactJacobian;

class hknpSoftContactModifier : public hknpModifier
{
public:
    virtual ~hknpSoftContactModifier();
    virtual void manifoldCreatedCallback(const hknpSimulationThreadContext &, const hknpModifierSharedData &, const hknpCdBody &, const hknpCdBody &, void *);
    virtual void manifoldProcessCallback(const hknpSimulationThreadContext &, const hknpModifierSharedData &, const hknpCdBody &, const hknpCdBody &, hknpManifold *);
    virtual void postContactJacobianReused(const hknpSimulationThreadContext &, const hknpSolverInfo &, const hknpCdBodyBase &, const hknpCdBodyBase &, hknpManifoldCollisionCache *, hknpStreamContactJacobian *);
    virtual void postContactJacobianSetup(const hknpSimulationThreadContext &, const hknpSolverInfo &, const hknpCdBodyBase &, const hknpCdBodyBase &, const hknpManifoldCollisionCache *, const hknpManifold *, hknpContactJacobian *, int);
};   // 0x8
