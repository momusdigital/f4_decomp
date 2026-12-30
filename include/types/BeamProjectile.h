// BeamProjectile: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSTEventSink.h"
#include "BSTEventSource.h"
#include "types/Projectile.h"
#include "types/ProjectileLaunchData.h"
#include "types/bhkCollisionQueryResultHandle.h"

class BSProceduralGeomEvent;
struct BeamProjectileImpactEvent;
class NiAVObject;

class BeamProjectile : public Projectile, public BSTEventSource<BeamProjectileImpactEvent>, public BSTEventSink<BSProceduralGeomEvent>
{
public:
    virtual ~BeamProjectile();
    virtual void UpdateImpl(float);
    virtual void InitializeImpl();
    virtual void Process3D();
    virtual bool RunTargetPick();
    void ScaleBeam3D(NiAVObject *);
    float FindBeamLength(NiAVObject *);

    ProjectileLaunchData LaunchData;   // 0x2d0
    bhkCollisionQueryResultHandle hCastResult;   // 0x370
    float fBaseModelLength;   // 0x378
    bool bTransformSet;   // 0x37c
    bool bQueueUncull;   // 0x37d
    bool bDealtDamage;   // 0x37e

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    bool GetCastResultValid() const;
};   // 0x380
