// hknpCollisionDispatcher: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "hknpCollisionTypes.h"

class hknpBody;
class hknpCollisionCacheWriter;
class hknpWorld;
class hknpCollisionDispatcher
{
public:
    hknpCollisionFlags m_keyframeCacheCreationMask;   // 0x0
    void *m_dispatchTable[5][5];   // function *, 0x8

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void createCollisionCache(int, int, const hknpWorld &, const hknpBody &, const hknpBody &, hknpCollisionCacheWriter *) const;
};   // 0xd0
