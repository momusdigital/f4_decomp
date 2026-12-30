// hknpTriggerCollisionCache: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "hknpCollisionTypes.h"

class hknpBody;
class hknpCollisionCacheWriter;
class hknpWorld;

struct hknpTriggerCollisionCache : public hknpCollisionCache
{
public:
    static void construct(const hknpWorld &, const hknpBody &, const hknpBody &, hknpCollisionCacheWriter *);
    unsigned char getState() const;
    void setState(unsigned char);
};   // 0x10
