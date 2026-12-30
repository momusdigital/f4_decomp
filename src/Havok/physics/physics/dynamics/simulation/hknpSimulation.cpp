// Functions of Havok/physics/physics/dynamics/simulation/hknpSimulation in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <cstdint>
#include <new>
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include "hknpCollisionTypes.h"

// @f4 0x1418f9610  Havok/physics/physics/dynamics/simulation/hknpSimulation.cpp:89
class hknpWorld;
class hknpCollisionCacheStream;

// src: PC_PDB_2019 (hkBlockStream<T>)
template <class T>
class hkBlockStream {
public:
    uint8_t m_data[256];
};

// src: PC_PDB_2019 (hknpSimulation), 8 bytes
class hknpSimulation {
public:
    static void checkConsistencyOfCacheStream(hknpWorld* world, int checkFlags,
                                              hkBlockStream<hknpCollisionCache>& cacheStream,
                                              hknpCollisionCacheStream& childCacheStream,
                                              bool allowUnusedData);
};

// src: PC_PDB_2019 0x1418f9610
void hknpSimulation::checkConsistencyOfCacheStream(hknpWorld* world, int checkFlags,
                                                   hkBlockStream<hknpCollisionCache>& cacheStream,
                                                   hknpCollisionCacheStream& childCacheStream,
                                                   bool grid)
{
}

// @f4 0x1418f9620  Havok/physics/physics/dynamics/simulation/hknpSimulation.cpp:167
void hknpSimulation_checkConsistencyOfCacheStream()
{
}
