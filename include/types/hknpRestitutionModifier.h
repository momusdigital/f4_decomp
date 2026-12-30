// hknpRestitutionModifier: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "hknpCollisionTypes.h"

struct hknpCdBodyBase;
struct hknpContactJacobian;
struct hknpManifold;
struct hknpManifoldCollisionCache;
class hknpSimulationThreadContext;
struct hknpSolverInfo;

class hknpRestitutionModifier : public hknpModifier
{
public:
    virtual ~hknpRestitutionModifier();
    virtual int getEnabledFunctions();
    virtual void postContactJacobianSetup(const hknpSimulationThreadContext &, const hknpSolverInfo &, const hknpCdBodyBase &, const hknpCdBodyBase &, const hknpManifoldCollisionCache *, const hknpManifold *, hknpContactJacobian *, int);
};   // 0x8
