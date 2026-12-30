// hknpCompositeCollisionDetector: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/hknpCollisionDetector.h"

struct hknpCdBody;
struct hknpCdBodyBase;
class hknpCollideTimers;
struct hknpCollisionCache;
class hknpCollisionCacheStream;
class hknpCollisionCacheWriter;
struct hknpCompositeCollisionCache;
struct hknpCsContactJacInjector;
class hknpInternalCollideSharedData;
struct hknpJacobianConsumer;
class hknpModifierSharedData;
class hknpShape;
class hknpSimulationThreadContext;

class hknpCompositeCollisionDetector : public hknpCollisionDetector
{
public:
    virtual ~hknpCompositeCollisionDetector();
    virtual void collideWithChildren(const hknpSimulationThreadContext &, const hknpInternalCollideSharedData &, hknpCdBody *, const hknpShape *, hknpCdBody *, const hknpShape *, hknpCompositeCollisionCache *, hknpCollisionCacheStream *, hknpCollisionCacheStream *, hknpCollisionCacheWriter *, hknpJacobianConsumer *, hknpCsContactJacInjector *, hknpCollideTimers *);
    virtual void moveAndConsumeChildCachesZeroJacobianPointers(const hknpSimulationThreadContext &, hknpCompositeCollisionCache *, hknpCollisionCacheStream *, hknpCollisionCacheStream *, hknpCollisionCacheWriter *);
    virtual void moveChildCachesWithoutConsuming(const hknpSimulationThreadContext &, hknpCompositeCollisionCache *, hknpCollisionCacheWriter *);
    virtual void destructAndKillJacobian(const hknpSimulationThreadContext &, const hknpModifierSharedData &, hknpCollisionCache *, hknpCollisionCacheStream *, hknpCollisionCacheStream *, hknpCdBodyBase *, hknpCdBodyBase *, int);
    virtual void destructCollisionCache(const hknpSimulationThreadContext &, const hknpModifierSharedData &, hknpCollisionCache *, hknpCollisionCacheStream *, hknpCollisionCacheStream *, hknpCdBodyBase *, hknpCdBodyBase *, int);
};   // 0x10
