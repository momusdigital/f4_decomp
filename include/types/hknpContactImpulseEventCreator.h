// hknpContactImpulseEventCreator: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "hknpCollisionTypes.h"

struct hknpCdBodyBase;
struct hknpManifoldCollisionCache;
class hknpModifierSharedData;
class hknpSimulationThreadContext;

class hknpContactImpulseEventCreator : public hknpModifier
{
public:
    virtual ~hknpContactImpulseEventCreator();
    virtual void manifoldDestroyedCallback(const hknpSimulationThreadContext &, const hknpModifierSharedData &, const hknpCdBodyBase &, const hknpCdBodyBase &, hknpManifoldCollisionCache *, int);
};   // 0x8
