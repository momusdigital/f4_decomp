// hknpFlippedGetClosestPointsQueryCollector: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/hknpCollisionQueryCollector.h"

class hknpCollisionQueryCollector;
struct hknpCollisionResult;

class hknpFlippedGetClosestPointsQueryCollector : public hknpCollisionQueryCollector
{
public:
    virtual ~hknpFlippedGetClosestPointsQueryCollector();
    virtual void reset();
    virtual bool hasHit() const;
    virtual int getNumHits() const;
    virtual const hknpCollisionResult *getHits() const;
    virtual void addHit(const hknpCollisionResult &);

    hknpCollisionQueryCollector *m_childCollector;   // 0x20
};   // 0x30
