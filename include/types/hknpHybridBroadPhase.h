// hknpHybridBroadPhase: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "shared/hknpBroadPhase.h"
#include "types/hkBool.h"

struct hkAabb16;
class hkIntSpaceUtil;
class hkRotationf;
class hkTransformf;
class hknpBody;
struct hknpBodyId;
struct hknpClosestPointsQuery;
class hknpCollisionQueryCollector;
class hknpHybridBroadPhaseTaskContext;
struct hknpPointQuery;
struct hknpRayCastQuery;
struct hknpShapeCastQuery;
class hknpSimulationThreadContext;
class hknpWorld;

class hknpHybridBroadPhase : public hknpBroadPhase
{
public:
    virtual ~hknpHybridBroadPhase();
    void checkConsistency();
    virtual void addBodies(const hknpBodyId *, int, hknpBody *);
    virtual void removeBodies(const hknpBodyId *, int, hknpBody *);
    virtual void markBodiesDirty(hknpBodyId *, int);
    virtual void update(hknpBody *, int);
    virtual void optimize(hknpBody *);
    virtual void getExtents(hkAabb16 &) const;
    virtual void findAllPairs(const hknpSimulationThreadContext &, void *);
    virtual void findNewPairs(const hknpSimulationThreadContext &, hknpBody *, const hkAabb16 *, void *);
    virtual void castRay(const hknpRayCastQuery &, const hknpBody *, const hknpWorld &, const hkIntSpaceUtil &, hknpCollisionQueryCollector *) const;
    virtual void castShape(const hknpShapeCastQuery &, const hkRotationf &, const hknpBody *, const hknpWorld &, const hkIntSpaceUtil &, hknpCollisionQueryCollector *, hknpCollisionQueryCollector *) const;
    virtual void queryPoint(const hknpPointQuery &, const hknpBody *, const hknpWorld &, const hkIntSpaceUtil &, hknpCollisionQueryCollector *) const;
    virtual void getClosestPoints(const hknpClosestPointsQuery &, const hkTransformf &, const hknpBody *, const hknpWorld &, const hkIntSpaceUtil &, hknpCollisionQueryCollector *) const;
    void updateDirtyBodies(hknpBody *);
    void updateVolatileTree(hknpBody *, int);
    void updateNonVolatileTree(hknpBody *, int, bool);

    __declspec(align(8)) uint8_t m_broadPhaseConfig[0x8];   // hkRefPtr<hknpBroadPhaseConfig const >, 0x8
    void *m_trees[8];   // hknpHybridAabbTree<unsigned int,unsigned int,hkAabb16> *, 0x10
    hkBool m_isTreeVolatile[8];   // 0x50
    hkBool m_isTreeDirty[8];   // 0x58
    int m_numLayers;   // 0x60
    __declspec(align(8)) uint8_t m_collideTreePairs[0x10];   // hkArray<int,hkContainerHeapAllocator>, 0x68
    __declspec(align(8)) uint8_t m_dirtyBodies[0x18];   // hkBitField, 0x78
    unsigned int m_minDirtyBodiesBit;   // 0x90
    unsigned int m_maxDirtyBodiesBit;   // 0x94
    hknpHybridBroadPhaseTaskContext *m_taskContext;   // 0x98
};   // 0xa0
