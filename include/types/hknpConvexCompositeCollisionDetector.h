// hknpConvexCompositeCollisionDetector: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/hknpCompositeCollisionDetector.h"

class hkAabb;
struct hknpAabbQuery;
struct hknpCdBody;
class hknpCollideTimers;
class hknpCollisionCacheConsumer;
class hknpCollisionCacheStream;
class hknpCollisionCacheWriter;
struct hknpCollisionQueryContext;
struct hknpCollisionShapeKeyArrayCache;
struct hknpCompositeCollisionCache;
struct hknpCsContactJacInjector;
struct hknpCvxCompositeKeysTimers;
class hknpInternalCollideSharedData;
struct hknpJacobianConsumer;
struct hknpManifold;
struct hknpQueryAabbTimers;
struct hknpQueryFilterData;
struct hknpReuseContactCacheTimers;
class hknpShape;
struct hknpShapeQueryInfo;
class hknpSimulationThreadContext;
struct hknpSolverInfo;

class hknpConvexCompositeCollisionDetector : public hknpCompositeCollisionDetector
{
public:
    virtual ~hknpConvexCompositeCollisionDetector();
    static unsigned short getMaximumLinearTim(const hknpSolverInfo *, const hknpCdBody *, const hknpCdBody *);
    static int queryAabbWithNmp(hknpCollisionQueryContext *, const hknpAabbQuery &, const hknpShapeQueryInfo &, const hknpShape &, const hknpShapeQueryInfo &, const hknpQueryFilterData &, void *, hkAabb *, hknpQueryAabbTimers *);
    static void collideConvexWithCompositeKeys(const hknpSimulationThreadContext &, const hknpInternalCollideSharedData &, const hknpCdBody &, hknpCdBody *, const unsigned int *, int, int, hknpCollisionShapeKeyArrayCache *, hknpCollisionCacheConsumer *, hknpCollisionCacheWriter *, hknpManifold *, hknpJacobianConsumer *, hknpCsContactJacInjector *, unsigned short *, unsigned int *, hknpCvxCompositeKeysTimers *);
    static void reuseConvexWithComposite(const hknpSimulationThreadContext &, const hknpInternalCollideSharedData &, const hknpCdBody &, hknpCdBody *, int, hknpCollisionCacheConsumer *, hknpCollisionCacheWriter *, hknpJacobianConsumer *, hknpCsContactJacInjector *, hknpReuseContactCacheTimers *);
    virtual void collideWithChildren(const hknpSimulationThreadContext &, const hknpInternalCollideSharedData &, hknpCdBody *, const hknpShape *, hknpCdBody *, const hknpShape *, hknpCompositeCollisionCache *, hknpCollisionCacheStream *, hknpCollisionCacheStream *, hknpCollisionCacheWriter *, hknpJacobianConsumer *, hknpCsContactJacInjector *, hknpCollideTimers *);
};   // 0x10
