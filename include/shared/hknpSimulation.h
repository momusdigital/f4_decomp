#pragma once
#include "f4_common.h"

class hknpCollisionCacheStream;
class hknpWorld;
class hknpSimulation
{
public:
    virtual ~hknpSimulation();

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    static void checkConsistencyOfCacheStream(hknpWorld *, int, hknpCollisionCacheStream &);
};
