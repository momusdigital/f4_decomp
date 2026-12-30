// hknpFlippedShapeCastQueryCollector: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/hkVector4f.h"
#include "types/hknpCollisionQueryCollector.h"

class hknpCollisionQueryCollector;
struct hknpCollisionResult;

class hknpFlippedShapeCastQueryCollector : public hknpCollisionQueryCollector
{
public:
    virtual ~hknpFlippedShapeCastQueryCollector();
    virtual void reset();
    virtual bool hasHit() const;
    virtual int getNumHits() const;
    virtual const hknpCollisionResult *getHits() const;
    virtual void addHit(const hknpCollisionResult &);

    hkVector4f m_castDirectionWS;   // 0x20
    hknpCollisionQueryCollector *m_childCollector;   // 0x30
};   // 0x40
