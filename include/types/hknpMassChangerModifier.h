// hknpMassChangerModifier: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "hknpCollisionTypes.h"

struct hknpCdBody;
struct hknpManifold;
class hknpModifierSharedData;
class hknpSimulationThreadContext;

class hknpMassChangerModifier : public hknpModifier
{
public:
    virtual ~hknpMassChangerModifier();
    virtual int getEnabledFunctions();
    virtual void manifoldProcessCallback(const hknpSimulationThreadContext &, const hknpModifierSharedData &, const hknpCdBody &, const hknpCdBody &, hknpManifold *);
};   // 0x8
