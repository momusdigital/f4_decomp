// hknpCollidePipeline: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

class hknpCdPairWriter;
class hknpCollideTimers;
class hknpCollisionCacheConsumer;
class hknpCollisionCacheStream;
class hknpCollisionCacheWriter;
struct hknpCsContactJacInjector;
class hknpInternalCollideSharedData;
class hknpSimulationThreadContext;

class hknpCollidePipeline
{
public:
    static void mergeAndCollide2Streams(const hknpSimulationThreadContext &, const hknpInternalCollideSharedData &, int, hknpCollisionCacheConsumer &, hknpCollisionCacheStream &, hknpCollisionCacheStream *, hknpCollisionCacheConsumer *, hknpCollisionCacheStream *, hknpCollisionCacheStream *, hknpCollisionCacheWriter &, hknpCollisionCacheWriter &, hknpCollisionCacheWriter *, hknpCollisionCacheWriter *, hknpCollisionCacheWriter *, hknpCollisionCacheWriter *, hknpCdPairWriter &, hknpCsContactJacInjector *, hknpCsContactJacInjector *, hknpCsContactJacInjector *, hknpCollideTimers *);
};   // 0x1
