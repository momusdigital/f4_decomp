// hknpConvexConvexCollisionDetector: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/hknpCollisionDetector.h"

class hkMonitorStream;
struct hknpCdBody;
struct hknpCdBodyBase;
class hknpCollideTimers;
struct hknpCollisionCache;
class hknpCollisionCacheStream;
struct hknpCsContactJacInjector;
struct hknpGskCollisionCache;
struct hknpJacobianConsumer;
class hknpModifierSharedData;
class hknpSimulationThreadContext;

class hknpConvexConvexCollisionDetector : public hknpCollisionDetector
{
public:
    virtual ~hknpConvexConvexCollisionDetector();
    static void collideConvexConvex(const hknpSimulationThreadContext &, const hknpModifierSharedData &, hkMonitorStream *, const hknpCdBody &, hknpCdBody &, hknpGskCollisionCache *, hknpGskCollisionCache *, hknpJacobianConsumer *, hknpCsContactJacInjector *, hknpCollideTimers *);
    virtual void destructAndKillJacobian(const hknpSimulationThreadContext &, const hknpModifierSharedData &, hknpCollisionCache *, hknpCollisionCacheStream *, hknpCollisionCacheStream *, hknpCdBodyBase *, hknpCdBodyBase *, int);
    virtual void destructCollisionCache(const hknpSimulationThreadContext &, const hknpModifierSharedData &, hknpCollisionCache *, hknpCollisionCacheStream *, hknpCollisionCacheStream *, hknpCdBodyBase *, hknpCdBodyBase *, int);
};   // 0x10
