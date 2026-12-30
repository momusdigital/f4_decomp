// hknpAabbQueryUtil: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

class hknpBody;
class hknpCollisionQueryCollector;
struct hknpQueryFilterData;

struct hknpAabbQueryUtil
{
public:
    static void addHit(const hknpBody *, const hknpBody *, unsigned int, hknpCollisionQueryCollector *);
    static void addHit(const hknpBody *, const hknpQueryFilterData &, const hknpBody *, unsigned int, const hknpQueryFilterData &, hknpCollisionQueryCollector *);
    static void addHit(const hknpBody *, const hknpBody *, unsigned int, void *);
    static void addHit(const hknpBody *, const hknpQueryFilterData &, const hknpBody *, unsigned int, const hknpQueryFilterData &, void *);
};   // 0x1
