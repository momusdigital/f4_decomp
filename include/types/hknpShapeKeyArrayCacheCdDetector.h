// hknpShapeKeyArrayCacheCdDetector: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/hknpCollisionDetector.h"

struct hknpCdBodyBase;
struct hknpCollisionCache;
class hknpCollisionCacheStream;
class hknpModifierSharedData;
class hknpSimulationThreadContext;

class hknpShapeKeyArrayCacheCdDetector : public hknpCollisionDetector
{
public:
    virtual ~hknpShapeKeyArrayCacheCdDetector();
    virtual void destructCollisionCache(const hknpSimulationThreadContext &, const hknpModifierSharedData &, hknpCollisionCache *, hknpCollisionCacheStream *, hknpCollisionCacheStream *, hknpCdBodyBase *, hknpCdBodyBase *, int);
    virtual void destructAndKillJacobian(const hknpSimulationThreadContext &, const hknpModifierSharedData &, hknpCollisionCache *, hknpCollisionCacheStream *, hknpCollisionCacheStream *, hknpCdBodyBase *, hknpCdBodyBase *, int);
};   // 0x10
