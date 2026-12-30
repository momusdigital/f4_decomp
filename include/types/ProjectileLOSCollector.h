// ProjectileLOSCollector: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/hknpClosestHitCollector.h"

class hknpBSWorld;
struct hknpCollisionResult;

class ProjectileLOSCollector : public hknpClosestHitCollector
{
public:
    virtual ~ProjectileLOSCollector();
    virtual void addHit(const hknpCollisionResult &);

    const hknpBSWorld *pWorld;   // 0x90
    float fProjectileForce;   // 0x98
};   // 0xa0
