// hknpNarrowPhaseWriters: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

struct hknpNarrowPhaseWriters
{
public:
    __declspec(align(8)) uint8_t m_cacheWriter[0x28];   // hknpCollisionCacheWriter, 0x0
    __declspec(align(8)) uint8_t m_childCacheWriter[0x28];   // hknpCollisionCacheWriter, 0x28
    __declspec(align(8)) uint8_t m_inactiveCacheWriter[0x28];   // hknpCollisionCacheWriter, 0x50
    __declspec(align(8)) uint8_t m_inactiveChildCacheWriter[0x28];   // hknpCollisionCacheWriter, 0x78
    __declspec(align(8)) uint8_t m_movingJacobianWriter[0x30];   // hknpCsContactJacWriter, 0xa0
    __declspec(align(8)) uint8_t m_fixedJacobianWriter[0x30];   // hknpCsContactJacWriter, 0xd0
    __declspec(align(8)) uint8_t m_activePairWriter[0x28];   // hknpCdPairWriter, 0x100
    __declspec(align(8)) uint8_t m_crossGridCacheWriter[0x28];   // hknpCollisionCacheWriter, 0x128
    __declspec(align(8)) uint8_t m_crossGridChildCacheWriter[0x28];   // hknpCollisionCacheWriter, 0x150
    __declspec(align(8)) uint8_t m_crossGridJacobianWriter[0x30];   // hknpCsContactJacWriter, 0x178
};   // 0x1a8
