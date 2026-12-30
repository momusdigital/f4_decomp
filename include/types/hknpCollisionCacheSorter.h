// hknpCollisionCacheSorter: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

class hknpCollisionCacheStream;
class hknpDeactivatedIsland;
class hknpModifierSharedData;
class hknpSimulationThreadContext;

class hknpCollisionCacheSorter
{
public:
    static void sortCaches(const hknpSimulationThreadContext &, hknpCollisionCacheStream *, hknpCollisionCacheStream *, void *, void *);
    static void deactivateCache(const hknpSimulationThreadContext &, const hknpModifierSharedData &, hknpCollisionCacheStream &, hknpCollisionCacheStream &, hknpDeactivatedIsland **, int, hknpCollisionCacheStream &, hknpCollisionCacheStream &);
    static void deactivateCache(const hknpSimulationThreadContext &, const hknpModifierSharedData &, void **, int, hknpDeactivatedIsland **, int, hknpCollisionCacheStream &, hknpCollisionCacheStream &, hknpCollisionCacheStream &);
};   // 0x1
