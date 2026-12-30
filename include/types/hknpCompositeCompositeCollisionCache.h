// hknpCompositeCompositeCollisionCache: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/hknpCompositeCollisionCache.h"

class hknpBody;
class hknpCollisionCacheWriter;
class hknpWorld;

struct hknpCompositeCompositeCollisionCache : public hknpCompositeCollisionCache
{
public:
    static void construct(const hknpWorld &, const hknpBody &, const hknpBody &, hknpCollisionCacheWriter *);
    void init();
    void resetCollisionCacheImpl();
};   // 0x50
