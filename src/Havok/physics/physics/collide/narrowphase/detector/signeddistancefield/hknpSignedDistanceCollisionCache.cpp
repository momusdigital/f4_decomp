// Functions of Havok/physics/physics/collide/narrowphase/detector/signeddistancefield/hknpSignedDistanceCollisionCache in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "hkAabb16.h"
#include "hknpSolverInfo.h"
#include "havok_base.h"
#include <intrin.h>
#include <xmmintrin.h>
#include <type_traits>
#include "hknpCollisionTypes.h"

// @f4 0x1418eb9f0  Havok/physics/physics/collide/narrowphase/detector/signeddistancefield/hknpSignedDistanceCollisionCache.cpp:18
// hknpSignedDistanceFieldCollisionCache::construct: takes one 0x50-byte cache from the collision-cache block stream,
// clears it with five 16-byte zero stores, stores the body ids and the cache header, and advances the stream writer.

// The 16-byte zero vector (hkVector4f::getZero()'s storage).
extern const __m128 g_vectorfConstants_2_m128_f32_0;

class hknpWorld;
class hknpSignedDistanceFieldCollisionCache;

// hkTransformf (64 bytes) comes from the shared hkPlanarPrelude.h.



namespace hkBlockStreamBase
{
class Writer
{
public:
    void* m_blockAllocator;        // 0x00
    void* m_currentBlock;          // 0x08 Block*
    int m_currentBlockOffset;      // 0x10
    int m_currentBlockEntryCount;  // 0x14

protected:
    void* allocateAndAccessNewBlock();
    friend class hknpSignedDistanceFieldCollisionCache;
};
}

struct hknpCollisionCacheWriter
{
    hkBlockStreamBase::Writer m_writer;
};

class hknpSignedDistanceFieldCollisionCache
{
public:
    static void construct(hknpWorld const& world, hknpBody const& bodyA, hknpBody const& bodyB, hknpCollisionCacheWriter* cacheWriterInOut);
};

// src: PC_PDB_2019 0x1418eb9f0
void hknpSignedDistanceFieldCollisionCache::construct(hknpWorld const& world, hknpBody const& bodyA, hknpBody const& bodyB, hknpCollisionCacheWriter* cacheWriterInOut)
{
    hkBlockStreamBase::Writer* writer = &cacheWriterInOut->m_writer;
    int offset = writer->m_currentBlockOffset;
    int nextOffset = offset + 0x50;
    void* __restrict dst;
    if (nextOffset <= 0xfe0)
        dst = (unsigned char*)writer->m_currentBlock + 0x20 + offset;
    else
        dst = writer->allocateAndAccessNewBlock();

    __m128 zero = g_vectorfConstants_2_m128_f32_0;
    _mm_store_ps((float*)dst, zero);
    _mm_store_ps((float*)((unsigned char*)dst + 0x10), zero);
    _mm_store_ps((float*)((unsigned char*)dst + 0x20), zero);
    _mm_store_ps((float*)((unsigned char*)dst + 0x30), zero);
    _mm_store_ps((float*)((unsigned char*)dst + 0x40), zero);
    *(unsigned int*)dst = bodyA.m_id.m_value;
    *(unsigned int*)((unsigned char*)dst + 8) = 0x505;
    *(unsigned int*)((unsigned char*)dst + 0xc) = 0;
    unsigned int idB = bodyB.m_id.m_value;
    writer->m_currentBlockOffset += 0x50;
    ++writer->m_currentBlockEntryCount;
    unsigned int* pB = (unsigned int*)dst + 1;
    *pB = idB;
    *(void**)((unsigned char*)dst + 0x20) = 0;
    *(unsigned int*)((unsigned char*)dst + 0x2c) = 0;
}
