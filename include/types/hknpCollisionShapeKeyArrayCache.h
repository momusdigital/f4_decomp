// hknpCollisionShapeKeyArrayCache: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "hknpCollisionTypes.h"

class hknpCollisionCacheWriter;

struct hknpCollisionShapeKeyArrayCache : public hknpCollisionCache
{
public:
    static hknpCollisionShapeKeyArrayCache *construct(const unsigned int *, int, hknpCollisionCacheWriter *);

    int m_capacity;   // 0x10
    int m_numKeys;   // 0x14
    unsigned int m_firstKey;   // 0x18
};   // 0x1c
