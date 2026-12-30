// hknpCollisionQueryCollector: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "havok_base.h"
#include "types/hkSimdFloat32.h"

class hkSimdFloat32;
struct hknpCollisionResult;

class hknpCollisionQueryCollector : public hkBaseObject
{
public:
    virtual ~hknpCollisionQueryCollector();
    virtual void reset();
    virtual void addHit(const hknpCollisionResult &);
    virtual bool hasHit() const;
    virtual int getNumHits() const;
    virtual const hknpCollisionResult *getHits() const;
    const hkSimdFloat32 &getEarlyOutThreshold() const;

    int m_hints;   // 0x8
    hkSimdFloat32 m_earlyOutThreshold;   // 0x10
};   // 0x20
