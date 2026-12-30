// hknpSignedDistanceFieldCollisionDetector: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/hknpCompositeCollisionDetector.h"

struct hknpCdBody;
class hknpCollideTimers;
class hknpCollisionCacheStream;
class hknpCollisionCacheWriter;
struct hknpCompositeCollisionCache;
struct hknpCsContactJacInjector;
class hknpInternalCollideSharedData;
struct hknpJacobianConsumer;
class hknpShape;
class hknpSimulationThreadContext;

class hknpSignedDistanceFieldCollisionDetector : public hknpCompositeCollisionDetector
{
public:
    virtual ~hknpSignedDistanceFieldCollisionDetector();
    virtual void collideWithChildren(const hknpSimulationThreadContext &, const hknpInternalCollideSharedData &, hknpCdBody *, const hknpShape *, hknpCdBody *, const hknpShape *, hknpCompositeCollisionCache *, hknpCollisionCacheStream *, hknpCollisionCacheStream *, hknpCollisionCacheWriter *, hknpJacobianConsumer *, hknpCsContactJacInjector *, hknpCollideTimers *);
};   // 0x10
