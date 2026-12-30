// hknpCachedVertexReader: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/hkBool.h"

class hkSimdFloat32;
struct hknpCdBody;
class hknpCollisionCacheConsumer;
class hknpModifierSharedData;
class hknpSignedDistanceFieldChildCollisionCache;
class hknpSimulationThreadContext;

class hknpCachedVertexReader
{
public:
    void readContactPointCache(const hknpSimulationThreadContext &, const hknpModifierSharedData &, hknpCdBody *, hknpCdBody *, unsigned short, unsigned short, hkSimdFloat32 &, hkSimdFloat32 &, hkSimdFloat32 &);
    void consumeRemaining(const hknpSimulationThreadContext &, const hknpModifierSharedData &, hknpCdBody *, hknpCdBody *, unsigned short);

    hknpSignedDistanceFieldChildCollisionCache *m_currentCache;   // 0x0
    hkBool m_cacheWasCopied;   // 0x8
    int m_nextVertexIndex;   // 0xc
    hknpCollisionCacheConsumer *m_srcChildCacheConsumer;   // 0x10
};   // 0x18
