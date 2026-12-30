// bhkCollisionQueryResult: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

class hknpAllHitsCollector;
class hknpClosestHitCollector;
struct hknpCollisionResult;

struct bhkCollisionQueryResult
{
public:
    bool HasHit() const;
    unsigned int GetHitCount() const;
    bool FillCollector(hknpClosestHitCollector &) const;
    bool FillCollector(hknpAllHitsCollector &) const;

    const hknpCollisionResult *pCollisionResultA;   // 0x0
    unsigned int uiResultSize;   // 0x8
    int eQueryType;   // 0xc
};   // 0x10
