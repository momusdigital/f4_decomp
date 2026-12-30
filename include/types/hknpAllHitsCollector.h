// hknpAllHitsCollector: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/hknpCollisionQueryCollector.h"

struct hknpCollisionResult;

class hknpAllHitsCollector : public hknpCollisionQueryCollector
{
public:
    virtual ~hknpAllHitsCollector();
    void sortHits();
    virtual void reset();
    virtual bool hasHit() const;
    virtual int getNumHits() const;
    virtual const hknpCollisionResult *getHits() const;
    virtual void addHit(const hknpCollisionResult &);

    __declspec(align(8)) uint8_t m_hits[0x3d0];   // hkInplaceArray<hknpCollisionResult,10,hkContainerHeapAllocator>, 0x20
};   // 0x3f0
