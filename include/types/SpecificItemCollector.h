// SpecificItemCollector: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "shared/CFilter.h"
#include "types/hknpClosestHitCollector.h"

class CFilter;
struct hknpCollisionResult;

class SpecificItemCollector : public hknpClosestHitCollector
{
public:
    virtual ~SpecificItemCollector();
    virtual void addHit(const hknpCollisionResult &);
    void Init(CFilter &);

    CFilter iFilter;   // 0x90
    float fMinHitFraction;   // 0x94
};   // 0xa0
