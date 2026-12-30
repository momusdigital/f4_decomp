// hknpCollisionDetector: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

struct hknpCdBody;
struct hknpCdBodyBase;
struct hknpCollisionCache;
class hknpCollisionCacheStream;
struct hknpCsContactJacInjector;
class hknpModifierSharedData;
class hknpShape;
class hknpSimulationThreadContext;

class hknpCollisionDetector
{
public:
    virtual ~hknpCollisionDetector();
    virtual void collide(const hknpSimulationThreadContext &, const hknpModifierSharedData &, hknpCdBody *, const hknpShape *, hknpCdBody *, const hknpShape *, hknpCollisionCache *, hknpCsContactJacInjector *);
    virtual void destructCollisionCache(const hknpSimulationThreadContext &, const hknpModifierSharedData &, hknpCollisionCache *, hknpCollisionCacheStream *, hknpCollisionCacheStream *, hknpCdBodyBase *, hknpCdBodyBase *, int);
    virtual void destructAndKillJacobian(const hknpSimulationThreadContext &, const hknpModifierSharedData &, hknpCollisionCache *, hknpCollisionCacheStream *, hknpCollisionCacheStream *, hknpCdBodyBase *, hknpCdBodyBase *, int);

    unsigned int m_useChildCaches;   // 0x8
};   // 0x10
