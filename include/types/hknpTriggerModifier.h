// hknpTriggerModifier: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "hknpCollisionTypes.h"

struct hknpCdBody;
struct hknpCdBodyBase;
struct hknpManifold;
struct hknpManifoldCollisionCache;
class hknpModifierSharedData;
class hknpSimulationThreadContext;

class hknpTriggerModifier : public hknpModifier
{
public:
    virtual ~hknpTriggerModifier();
    virtual int getEnabledFunctions();
    virtual void manifoldCreatedCallback(const hknpSimulationThreadContext &, const hknpModifierSharedData &, const hknpCdBody &, const hknpCdBody &, void *);
    virtual void manifoldProcessCallback(const hknpSimulationThreadContext &, const hknpModifierSharedData &, const hknpCdBody &, const hknpCdBody &, hknpManifold *);
    virtual void manifoldDestroyedCallback(const hknpSimulationThreadContext &, const hknpModifierSharedData &, const hknpCdBodyBase &, const hknpCdBodyBase &, hknpManifoldCollisionCache *, int);
};   // 0x8
