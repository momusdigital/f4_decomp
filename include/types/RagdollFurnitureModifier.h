// RagdollFurnitureModifier: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSTSingletonSDM.h"
#include "hknpCollisionTypes.h"

class NiAVObject;
struct hknpCdBody;
struct hknpManifold;
class hknpModifierSharedData;
class hknpSimulationThreadContext;

class RagdollFurnitureModifier : public hknpModifier, public BSTSingletonSDM<RagdollFurnitureModifier,BSTSingletonSDMOpStaticBuffer>
{
public:
    virtual ~RagdollFurnitureModifier();
    virtual int getEnabledFunctions();
    virtual void manifoldProcessCallback(const hknpSimulationThreadContext &, const hknpModifierSharedData &, const hknpCdBody &, const hknpCdBody &, hknpManifold *);
    void SetRagdollInFurnitureForScene(NiAVObject &, bool);
};   // 0x10
