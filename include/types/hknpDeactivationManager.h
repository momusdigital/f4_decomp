// hknpDeactivationManager: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

struct hknpBodyId;
class hknpCollisionCacheStream;
class hknpDeactivatedIsland;
class hknpSimulationThreadContext;
class hknpWorld;

class hknpDeactivationManager
{
public:
    void addBodyLink(hknpBodyId, hknpBodyId);
    void removeBodyLink(hknpBodyId, hknpBodyId);
    void setBodyDeactivation(hknpBodyId, bool);
    void deactivateIsland(const hknpSimulationThreadContext &, hknpDeactivatedIsland *);
    void clearAndTrackIslandForDeactivatingCaches();
    void markBodyForActivation(hknpBodyId);
    void forceIslandOfBodyToDeactivate(hknpBodyId);
    void removeInvalidBodiesScheduledForDeactivation();
    void removeInvalidBodiesFromNewActivatedBodiesList();
    void markIslandsForActivationFromNewPairs(void *);
    bool isNewlyDeactivatedIslandScheduledForActivation();
    void activateMarkedIslands(bool);
    void moveActivatedCaches(const hknpSimulationThreadContext &, hknpCollisionCacheStream *, hknpCollisionCacheStream *, void *, void *);
    void garbageCollectInactiveCaches(const hknpSimulationThreadContext &, hknpCollisionCacheStream *, hknpCollisionCacheStream *, bool);
    void garbageCollectAllInactiveCaches(const hknpSimulationThreadContext &, hknpCollisionCacheStream *, hknpCollisionCacheStream *);
    int addInactiveBody(hknpBodyId);
    void sortIslandsMarkedForActivation();

    hknpWorld *m_world;   // 0x0
    __declspec(align(8)) uint8_t m_deactivationStates[0x10];   // hkArray<hknpDeactivationState,hkContainerHeapAllocator>, 0x8
    __declspec(align(8)) uint8_t m_deactivatedIslands[0x10];   // hkArray<hknpDeactivatedIsland *,hkContainerHeapAllocator>, 0x18
    __declspec(align(8)) uint8_t m_freeIslandIds[0x10];   // hkArray<hkHandle<unsigned short,65535,hknpIslandIdDiscriminant>,hkContainerHeapAllocator>, 0x28
    __declspec(align(8)) uint8_t m_bodyLinks[0x10];   // hkPointerMap<unsigned __int64,int,hkContainerHeapAllocator>, 0x38
    __declspec(align(8)) uint8_t m_bodiesMarkedForDeactivation[0x10];   // hkArray<hknpBodyId,hkContainerHeapAllocator>, 0x48
    __declspec(align(8)) uint8_t m_islandsMarkedForActivation[0x10];   // hkArray<hkHandle<unsigned short,65535,hknpIslandIdDiscriminant>,hkContainerHeapAllocator>, 0x58
    __declspec(align(8)) uint8_t m_newlyDeactivatedIslands[0x10];   // hkArray<hknpDeactivatedIsland *,hkContainerHeapAllocator>, 0x68
    __declspec(align(8)) uint8_t m_inactiveIslands[0x10];   // hkArray<hkHandle<unsigned short,65535,hknpIslandIdDiscriminant>,hkContainerHeapAllocator>, 0x78
    int m_totalGarbage;   // 0x88
    int m_garbageIterator;   // 0x8c
    int m_garbageIteratorEnd;   // 0x90
    int m_largeIslandSize;   // 0x94
    __declspec(align(8)) uint8_t m_newActivatedBodyIds[0x10];   // hkArray<hknpBodyId,hkContainerHeapAllocator>, 0x98
    __declspec(align(8)) uint8_t m_activatedBodyPairsWithoutCache[0x10];   // hkArray<hknpBodyIdPair,hkContainerHeapAllocator>, 0xa8
    __declspec(align(8)) uint8_t m_newActivatedCacheRanges[0x10];   // hkArray<hknpCollisionCacheRange,hkContainerHeapAllocator>, 0xb8

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void initDeactivationManager(hknpWorld *);
    void reserveNumMotions(int);
};   // 0xc8
