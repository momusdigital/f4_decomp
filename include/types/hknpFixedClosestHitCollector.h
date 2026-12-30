// hknpFixedClosestHitCollector: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/hknpCollisionQueryCollector.h"

struct hknpCollisionResult;

class hknpFixedClosestHitCollector : public hknpCollisionQueryCollector
{
public:
    virtual ~hknpFixedClosestHitCollector();
    virtual bool hasHit() const;
    virtual int getNumHits() const;
    virtual const hknpCollisionResult *getHits() const;
    virtual void reset();
    virtual void addHit(const hknpCollisionResult &);

    __declspec(align(8)) uint8_t Results[0x10];   // hkArray<hknpCollisionResult,hkContainerHeapAllocator>, 0x20
    int iLargestFractionIdx;   // 0x30
};   // 0x40
