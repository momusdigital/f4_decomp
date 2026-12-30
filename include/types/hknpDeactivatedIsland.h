// hknpDeactivatedIsland: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/hkBool.h"

class hknpDeactivatedIsland
{
public:
    void deleteAllCaches();

    __declspec(align(8)) uint8_t m_inactiveCaches[0x10];   // hknpCollisionCacheRange, 0x0
    __declspec(align(8)) uint8_t m_inactiveChildCaches[0x10];   // hknpCollisionCacheRange, 0x10
    __declspec(align(8)) uint8_t m_bodyIds[0x10];   // hkArray<hknpBodyId,hkContainerHeapAllocator>, 0x20
    __declspec(align(8)) uint8_t m_activationListeners[0x10];   // hkArray<hknpDeactivatedIsland::ActivationInfo,hkContainerHeapAllocator>, 0x30
    __declspec(align(8)) uint8_t m_bodyPairsWithoutCache[0x10];   // hkArray<hknpBodyIdPair,hkContainerHeapAllocator>, 0x40
    uint8_t m_islandId[0x2];   // hkHandle<unsigned short,65535,hknpIslandIdDiscriminant>, 0x50
    uint8_t m_nextConnectedIslandId[0x2];   // hkHandle<unsigned short,65535,hknpIslandIdDiscriminant>, 0x52
    uint8_t m_headConnectedIslandId[0x2];   // hkHandle<unsigned short,65535,hknpIslandIdDiscriminant>, 0x54
    unsigned short m_garbageIndex;   // 0x56
    hkBool m_useExclusiveCacheRanges;   // 0x58
    hkBool m_isMarkedForActivation;   // 0x59
};   // 0x60
