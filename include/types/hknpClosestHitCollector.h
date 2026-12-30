// hknpClosestHitCollector: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/hkBool.h"
#include "types/hknpCollisionQueryCollector.h"
#include "types/hknpCollisionResult.h"

struct hknpCollisionResult;

class hknpClosestHitCollector : public hknpCollisionQueryCollector
{
public:
    virtual ~hknpClosestHitCollector();
    virtual void reset();
    virtual bool hasHit() const;
    virtual int getNumHits() const;
    virtual const hknpCollisionResult *getHits() const;
    virtual void addHit(const hknpCollisionResult &);

    hknpCollisionResult m_hit;   // 0x20
    hkBool m_hasHit;   // 0x80
};   // 0x90
