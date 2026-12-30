// hknpHybridBroadPhaseUtils: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

struct hkAabb16;
class hkIntSpaceUtil;
class hkTransformf;
class hkVector4f;
struct hkcdRay;
class hknpBody;
struct hknpBodyId;
struct hknpClosestPointsQuery;
class hknpCollisionQueryCollector;
struct hknpPointQuery;
struct hknpShapeCastQuery;
struct hknpThreadContext;
class hknpWorld;

class hknpHybridBroadPhaseUtils
{
public:
    static void build(void *, hknpBody *, hknpBodyId *, int);
    static void addBody(void *, hknpBodyId, hknpBody *);
    static void removeBody(void *, hknpBodyId, hknpBody *);
    static void addBodyBatch(void *, unsigned char, const hknpBodyId *, int, hknpBody *);
    static void removeBodyBatch(void *, const hknpBodyId *, int, hknpBody *);
    static void update(hknpThreadContext *, void *, hknpBody *, hkAabb16 *, bool, const int);
    static void buildInternal(void *, unsigned int, hkAabb16 &, hknpBody *, hknpBodyId *, int);
    static void buildLeaf(void *, unsigned int, hknpBody *, hknpBodyId *, int);
    static void castShape(void *, unsigned int, const hkcdRay &, const hkVector4f &, const hknpShapeCastQuery &, const hkTransformf &, const hknpBody *, const hknpWorld &, hknpCollisionQueryCollector *, hknpCollisionQueryCollector *);
    static void queryPoint(void *, unsigned int, const hknpPointQuery &, const hknpBody *, const hknpWorld &, const hkIntSpaceUtil &, hknpCollisionQueryCollector *);
    static void getClosestPoints(void *, unsigned int, const hkVector4f &, const hkVector4f &, const hknpClosestPointsQuery &, const hkTransformf &, const hknpBody *, const hknpWorld &, const hkIntSpaceUtil &, hknpCollisionQueryCollector *);
    static void insertToLeaf(hknpBodyId *, int, hknpBody *, void *, unsigned int);
    static void removeFromLeaf(hknpBodyId *, int, hknpBody *, void *, unsigned int);
    static void cleanupLeaf(void *, unsigned int);
};   // 0x1
