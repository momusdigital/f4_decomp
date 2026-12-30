// hknpCollisionCacheManager: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

class hkThreadLocalBlockStreamAllocator;
class hknpSimulationThreadContext;

class hknpCollisionCacheManager
{
public:
    void clear(hkThreadLocalBlockStreamAllocator *);
    void sortNewCaches(const hknpSimulationThreadContext &);

    __declspec(align(8)) uint8_t m_cacheStream[0x100];   // hknpCollisionCacheStream, 0x0
    __declspec(align(8)) uint8_t m_childCacheStream[0x100];   // hknpCollisionCacheStream, 0x100
    __declspec(align(8)) uint8_t m_mergeCacheStream[0x100];   // hknpCollisionCacheStream, 0x200
    __declspec(align(8)) uint8_t m_mergeChildCacheStream[0x100];   // hknpCollisionCacheStream, 0x300
    __declspec(align(8)) uint8_t m_newCacheStream[0x100];   // hknpCollisionCacheStream, 0x400
    __declspec(align(8)) uint8_t m_newChildCacheStream[0x100];   // hknpCollisionCacheStream, 0x500
    __declspec(align(8)) uint8_t m_inactiveCacheStream[0x100];   // hknpCollisionCacheStream, 0x600
    __declspec(align(8)) uint8_t m_inactiveChildCacheStream[0x100];   // hknpCollisionCacheStream, 0x700
    __declspec(align(8)) uint8_t m_newUserCacheStream[0x100];   // hknpCollisionCacheStream, 0x800
    __declspec(align(8)) uint8_t m_newUserChildCacheStream[0x100];   // hknpCollisionCacheStream, 0x900
    __declspec(align(8)) uint8_t m_crossGridCacheStream[0x100];   // hknpCollisionCacheStream, 0xa00
    __declspec(align(8)) uint8_t m_crossGridChildCacheStream[0x100];   // hknpCollisionCacheStream, 0xb00
    __declspec(align(8)) uint8_t m_forcedNewBodyPairs[0x10];   // hkArray<hknpBodyIdPair,hkContainerHeapAllocator>, 0xc00
    __declspec(align(8)) uint8_t m_cacheGrid[0x10];   // hknpGrid<hkBlockStreamBase::Range>, 0xc10
    __declspec(align(8)) uint8_t m_mergeCacheGrid[0x10];   // hknpGrid<hkBlockStreamBase::Range>, 0xc20
    __declspec(align(8)) uint8_t m_inactiveCacheGrid[0x10];   // hknpGrid<hkBlockStreamBase::Range>, 0xc30
};   // 0xc40
