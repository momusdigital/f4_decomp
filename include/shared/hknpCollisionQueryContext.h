#pragma once
#include "f4_common.h"

class hknpTriangleShape;

class hknpWorld;
struct hknpCollisionQueryContext {
    const void* m_dispatcher;
    const void* m_shapeTagCodec;
    hknpTriangleShape* m_queryTriangle;
    hknpTriangleShape* m_targetTriangle;
    uint32_t m_externallyAllocatedTriangles;

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void initializeFromWorld(hknpWorld *);
};
