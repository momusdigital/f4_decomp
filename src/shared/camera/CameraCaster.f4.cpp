// Functions of shared/camera/CameraCaster in the original source (src: PDB 1.10.155).
#define HKVOLATILE_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "NiAVObject.h"
#include "NiPoint3.h"
#include "NiTransform.h"
#include "Actor.h"
#include "AIProcess.h"
#include "Setting.h"
#include "hknpCollisionTypes.h"
#include "hkcdRay.h"
#include "shared/hknpCollisionQueryContext.h"
#include "types/hkRefCountedProperties.h"

// @f4 0x140823860  shared/camera/CameraCaster.cpp:356
#pragma push_macro("HKVOLATILE_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_CameraCaster_KeepOutOfCharacter {
#define HKVOLATILE_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS

static __forceinline void f4_copyTrans64(NiTransform& d, const NiTransform& s)
{
    __m128 v0 = _mm_load_ps((const float*)&s.m_Rotate.m_pEntry[0]);
    __m128 v1 = _mm_load_ps((const float*)&s.m_Rotate.m_pEntry[1]);
    __m128 v2 = _mm_load_ps((const float*)&s.m_Rotate.m_pEntry[2]);
    __m128 v3 = _mm_load_ps((const float*)&s.m_Translate);
    _mm_store_ps((float*)&d.m_Rotate.m_pEntry[0], v0);
    _mm_store_ps((float*)&d.m_Rotate.m_pEntry[1], v1);
    _mm_store_ps((float*)&d.m_Rotate.m_pEntry[2], v2);
    _mm_store_ps((float*)&d.m_Translate, v3);
}

// Private stand-ins for the engine and hknp types the camera query touches (layouts from the 2019 PDB).
class hknpCollisionFilter;
class hknpShapeKeyMask;
class hknpShapeTagCodec;
class hknpTriangleShape;
class hknpCollisionQueryDispatcherBase;
class hknpCollisionQueryCollector;

// Per-thread Havok timer stream (hkMonitorStream::m_instance is a thread-local slot).
extern unsigned long hkMonitorStream_m_instance;

class hkMonitorStream
{
public:
    struct TimerCommand
    {
        __forceinline void setTime() { m_time0 = (hkUint32)__rdtsc(); }

        const char* m_commandAndMonitor;
        hkUint32 m_time0;
        hkUint32 m_time1;
    };

    static __forceinline hkMonitorStream* getInstancePtr() { return (hkMonitorStream*)TlsGetValue(hkMonitorStream_m_instance); }
    __forceinline hkBool32 memoryAvailable() const { return m_end < m_capacityMinus16; }
    __forceinline char* getEnd() const { return m_end; }
    __forceinline void setEnd(char* end) { m_end = end; }

    char* m_start;
    char* m_end;
    char* m_capacity;
    char* m_capacityMinus16;
};

// Scoped timer: begins a "Tt" block on construction and closes it with "Et" on destruction.
class hkTimeBlock
{
public:
    __forceinline hkTimeBlock(const char* name) : m_stream(hkMonitorStream::getInstancePtr())
    {
        if (m_stream->memoryAvailable())
        {
            hkMonitorStream::TimerCommand* h = (hkMonitorStream::TimerCommand*)m_stream->getEnd();
            h->m_commandAndMonitor = name;
            h->setTime();
            m_stream->setEnd((char*)(h + 1));
        }
    }
    __forceinline ~hkTimeBlock()
    {
        if (m_stream->memoryAvailable())
        {
            hkMonitorStream::TimerCommand* h = (hkMonitorStream::TimerCommand*)m_stream->getEnd();
            h->m_commandAndMonitor = "Et";
            h->setTime();
            m_stream->setEnd((char*)(h + 1));
        }
    }
    hkMonitorStream* m_stream;
};

class hknpShape : public hkReferencedObject
{
public:
    hknpShape(hkReal radius)
    {
        m_properties = 0;
        m_flags = 0x111;
        m_numShapeKeyBits = 0;
        m_dispatchType = 1;
        m_userData = 0;
        m_convexRadius = radius;
    }

    hkUint16 m_flags;
    hkUint8 m_numShapeKeyBits;
    hkUint8 m_dispatchType;
    hkReal m_convexRadius;
    hkUint64 m_userData;
    hkRefCountedProperties* m_properties;
    void* m_unk28;
};

class hknpConvexShape : public hknpShape
{
public:
    hknpConvexShape(hkReal radius) : hknpShape(radius)
    {
        m_verticesOffset = 0x10;
        m_numVertices = 4;
    }

    hkUint16 m_numVertices;
    hkUint16 m_verticesOffset;
    hkUint32 m_unk34;
    hkUint64 m_unk38;
};

class hknpSphereShape : public hknpConvexShape
{
public:
    virtual ~hknpSphereShape();

    hknpSphereShape(hkVector4fParameter center, hkReal radius) : hknpConvexShape(radius)
    {
        m_inlineVertices[0] = center;
        m_inlineVertices[1] = center;
        m_inlineVertices[2] = center;
        m_inlineVertices[3] = center;
        m_inlineVertices[0].setInt24W(0);
        m_inlineVertices[1].setInt24W(0);
        m_inlineVertices[2].setInt24W(0);
        m_inlineVertices[3].setInt24W(0);
    }

    hkVector4f m_inlineVertices[4];
};

struct hknpCollisionQueryContext
{
    hknpCollisionQueryContext();
    ~hknpCollisionQueryContext()
    {
        if (!m_externallyAllocatedTriangles)
        {
            m_queryTriangle->removeReference();
            m_targetTriangle->removeReference();
        }
    }

    const hknpCollisionQueryDispatcherBase* m_dispatcher;
    const hknpShapeTagCodec* m_shapeTagCodec;
    hkReferencedObject* m_queryTriangle;
    hkReferencedObject* m_targetTriangle;
    unsigned int m_externallyAllocatedTriangles;
};

struct hknpQueryFilterData
{
    hknpQueryFilterData() : m_materialId(0xffff), m_collisionFilterInfo(0), m_userData(0) {}

    hkUint16 m_materialId;
    hkUint32 m_collisionFilterInfo;
    hkUint64 m_userData;
};

struct hknpShapeKeyPath
{
    hknpShapeKeyPath() : m_key(0xffffffff), m_size(0) {}

    hkUint32 m_key;
    int m_size;
};

struct hkConvexRadius
{
    hkConvexRadius() : m_value(0.0f) {}
    hkConvexRadius& operator=(float f) { m_value = f; return *this; }
    operator float() const { return m_value; }
    float m_value;
};

struct hknpShapeQueryInfo
{
    hknpShapeQueryInfo()
    {
        m_body = 0;
        m_rootShape = 0;
        m_parentShape = 0;
        m_shapeToWorld = 0;
        m_shapeKeyMask = 0;
        m_shapeConvexRadius = 0.0f;
        m_shapeIsScaled = 0;
        m_shapeScaleMode = 0;
        m_shapeScale = hkVector4f(1.0f, 1.0f, 1.0f, 1.0f);
        m_shapeScaleOffset.setZero();
    }

    hknpShapeQueryInfo(const hknpShapeQueryInfo& o)
    {
        m_shapeScale = o.m_shapeScale;
        m_shapeKeyPath = o.m_shapeKeyPath;
        m_body = o.m_body;
        m_shapeScaleOffset = o.m_shapeScaleOffset;
        m_shapeConvexRadius = o.m_shapeConvexRadius;
        m_rootShape = o.m_rootShape;
        m_parentShape = o.m_parentShape;
        m_shapeToWorld = o.m_shapeToWorld;
        m_shapeKeyMask = o.m_shapeKeyMask;
        m_shapeIsScaled = o.m_shapeIsScaled;
        m_shapeScaleMode = o.m_shapeScaleMode;
    }
    hknpShapeQueryInfo(const hknpShapeQueryInfo& o, const hkTransformf* p)
    {
        m_shapeScale = o.m_shapeScale;
        m_shapeKeyPath = o.m_shapeKeyPath;
        m_body = o.m_body;
        m_shapeScaleOffset = o.m_shapeScaleOffset;
        m_shapeToWorld = p;
        m_shapeConvexRadius = o.m_shapeConvexRadius;
        m_rootShape = o.m_rootShape;
        m_parentShape = o.m_parentShape;
        m_shapeKeyMask = o.m_shapeKeyMask;
        m_shapeIsScaled = o.m_shapeIsScaled;
        m_shapeScaleMode = o.m_shapeScaleMode;
    }

    const hknpBody* m_body;
    const hknpShape* m_rootShape;
    const hknpShape* m_parentShape;
    hknpShapeKeyPath m_shapeKeyPath;
    const hkTransformf* m_shapeToWorld;
    const hknpShapeKeyMask* m_shapeKeyMask;
    hkConvexRadius m_shapeConvexRadius;
    unsigned int m_shapeIsScaled;
    unsigned int m_shapeScaleMode;
    hkVector4f m_shapeScale;
    hkVector4f m_shapeScaleOffset;
};

struct hknpCollisionQuery
{
    hknpCollisionQuery() { m_filter = 0; m_levelOfDetail = 0; }

    const hknpCollisionFilter* m_filter;
    hknpQueryFilterData m_filterData;
    hkPadSpu<hkUint8> m_levelOfDetail;
};

struct hknpClosestPointsQuery : hknpCollisionQuery
{
    hknpClosestPointsQuery(const hknpShape& shape, float maxDistance) : m_shape(&shape), m_maxDistance(maxDistance), m_body(0) {}

    const hknpShape* m_shape;
    hkPadSpu<float> m_maxDistance;
    const hknpBody* m_body;
};

struct hknpShapeCastQuery;

struct hknpCollisionResult
{
    struct BodyInfo
    {
        void reset()
        {
            m_bodyId = 0x7fffffff;
            m_shapeKey = 0xffffffff;
            m_shapeMaterialId = 0xffff;
            m_shapeCollisionFilterInfo = 0;
            m_shapeUserData = 0;
        }

        hkUint32 m_bodyId;
        hkUint16 m_shapeMaterialId;
        hkUint32 m_shapeKey;
        hkUint32 m_shapeCollisionFilterInfo;
        hkUint64 m_shapeUserData;
    };

    void clear()
    {
        m_queryType = 0;
        m_position.setZero();
        m_normal.setZero();
        m_fraction = 3.40282e+38f;
        m_queryBodyInfo.reset();
        m_hitBodyInfo.reset();
        m_hitResult = 0;
    }

    hkVector4f m_position;
    hkVector4f m_normal;
    hkPadSpu<hkReal> m_fraction;
    BodyInfo m_queryBodyInfo;
    BodyInfo m_hitBodyInfo;
    int m_queryType;
    hkPadSpu<hkUint32> m_hitResult;
};

class hknpCollisionQueryCollector : public hkBaseObject
{
public:
    hknpCollisionQueryCollector() : m_hints(0) {}
    virtual void reset() { m_earlyOutHitFraction = hkSimdReal::getConstant<HK_QUADREAL_HIGH>(); }

    hkUint32 m_hints;
    hkSimdReal m_earlyOutHitFraction;
};

class hknpClosestHitCollector : public hknpCollisionQueryCollector
{
public:
    hknpClosestHitCollector() { reset(); }
    virtual void reset()
    {
        hknpCollisionQueryCollector::reset();
        m_hit.clear();
        m_hasHit = false;
    }
    virtual void addHit(const hknpCollisionResult& hit);
    virtual bool hasHit() const;

    hknpCollisionResult m_hit;
    hkBool m_hasHit;
};

typedef void (*ClosestPointsFunc)(hknpCollisionQueryContext* queryContext, const hknpClosestPointsQuery& query,
    const hknpShapeQueryInfo& queryShapeInfo, const hknpShape* targetShape,
    const hknpQueryFilterData& targetShapeFilterData, const hknpShapeQueryInfo& targetShapeInfo,
    const hkTransformf& queryToTarget, bool queryAndTargetSwapped, hknpCollisionQueryCollector* collector);

typedef void (*ShapeCastFunc)(hknpCollisionQueryContext* queryContext, const hknpShapeCastQuery& query,
    const hknpShapeQueryInfo& queryShapeInfo, const hknpShape* targetShape,
    const hknpQueryFilterData& targetShapeFilterData, const hknpShapeQueryInfo& targetShapeInfo,
    const hkTransformf& queryToTarget, bool queryAndTargetSwapped, hknpCollisionQueryCollector* hitCollector,
    hknpCollisionQueryCollector* startPointCollector);

namespace anon
{
    namespace hknpClosestPointFuncs
    {
        void convexVsConvex(hknpCollisionQueryContext* queryContext, const hknpClosestPointsQuery& query,
            const hknpShapeQueryInfo& queryShapeInfo, const hknpShape* targetShape,
            const hknpQueryFilterData& targetShapeFilterData, const hknpShapeQueryInfo& targetShapeInfo,
            const hkTransformf& queryToTarget, bool queryAndTargetSwapped, hknpCollisionQueryCollector* collector);
    }
}

void notImplementedClosestPoints_CameraCaster(hknpCollisionQueryContext* queryContext, const hknpClosestPointsQuery& query,
    const hknpShapeQueryInfo& queryShapeInfo, const hknpShape* targetShape,
    const hknpQueryFilterData& targetShapeFilterData, const hknpShapeQueryInfo& targetShapeInfo,
    const hkTransformf& queryToTarget, bool queryAndTargetSwapped, hknpCollisionQueryCollector* collector);
void nopClosestPoints_CameraCaster(hknpCollisionQueryContext*, const hknpClosestPointsQuery&, const hknpShapeQueryInfo&, const hknpShape*,
    const hknpQueryFilterData&, const hknpShapeQueryInfo&, const hkTransformf&, bool, hknpCollisionQueryCollector*);
void hknpClosestPointFuncs_convexVsCompressedMesh_CameraCaster(hknpCollisionQueryContext*, const hknpClosestPointsQuery&, const hknpShapeQueryInfo&, const hknpShape*,
    const hknpQueryFilterData&, const hknpShapeQueryInfo&, const hkTransformf&, bool, hknpCollisionQueryCollector*);
void hknpClosestPointFuncs_convexVsExternMesh_CameraCaster(hknpCollisionQueryContext*, const hknpClosestPointsQuery&, const hknpShapeQueryInfo&, const hknpShape*,
    const hknpQueryFilterData&, const hknpShapeQueryInfo&, const hkTransformf&, bool, hknpCollisionQueryCollector*);
void hknpClosestPointFuncs_convexVsHeightField_CameraCaster(hknpCollisionQueryContext*, const hknpClosestPointsQuery&, const hknpShapeQueryInfo&, const hknpShape*,
    const hknpQueryFilterData&, const hknpShapeQueryInfo&, const hkTransformf&, bool, hknpCollisionQueryCollector*);
void hknpClosestPointFuncs_convexVsStaticCompound_CameraCaster(hknpCollisionQueryContext*, const hknpClosestPointsQuery&, const hknpShapeQueryInfo&, const hknpShape*,
    const hknpQueryFilterData&, const hknpShapeQueryInfo&, const hkTransformf&, bool, hknpCollisionQueryCollector*);
void hknpClosestPointFuncs_convexVsDynamicCompound_CameraCaster(hknpCollisionQueryContext*, const hknpClosestPointsQuery&, const hknpShapeQueryInfo&, const hknpShape*,
    const hknpQueryFilterData&, const hknpShapeQueryInfo&, const hkTransformf&, bool, hknpCollisionQueryCollector*);
void hknpClosestPointFuncs_compressedMeshVsCompressedMesh_CameraCaster(hknpCollisionQueryContext*, const hknpClosestPointsQuery&, const hknpShapeQueryInfo&, const hknpShape*,
    const hknpQueryFilterData&, const hknpShapeQueryInfo&, const hkTransformf&, bool, hknpCollisionQueryCollector*);
void hknpClosestPointFuncs_heightFieldVsCompressedMesh_CameraCaster(hknpCollisionQueryContext*, const hknpClosestPointsQuery&, const hknpShapeQueryInfo&, const hknpShape*,
    const hknpQueryFilterData&, const hknpShapeQueryInfo&, const hkTransformf&, bool, hknpCollisionQueryCollector*);
void hknpClosestPointFuncs_heightFieldVsHeightfield_CameraCaster(hknpCollisionQueryContext*, const hknpClosestPointsQuery&, const hknpShapeQueryInfo&, const hknpShape*,
    const hknpQueryFilterData&, const hknpShapeQueryInfo&, const hkTransformf&, bool, hknpCollisionQueryCollector*);
void hknpClosestPointFuncs_externMeshVsShape_CameraCaster(hknpCollisionQueryContext*, const hknpClosestPointsQuery&, const hknpShapeQueryInfo&, const hknpShape*,
    const hknpQueryFilterData&, const hknpShapeQueryInfo&, const hkTransformf&, bool, hknpCollisionQueryCollector*);
void hknpClosestPointFuncs_compoundVsShape_CameraCaster(hknpCollisionQueryContext*, const hknpClosestPointsQuery&, const hknpShapeQueryInfo&, const hknpShape*,
    const hknpQueryFilterData&, const hknpShapeQueryInfo&, const hkTransformf&, bool, hknpCollisionQueryCollector*);
void hknpClosestPointFuncs_compoundVsCompound_CameraCaster(hknpCollisionQueryContext*, const hknpClosestPointsQuery&, const hknpShapeQueryInfo&, const hknpShape*,
    const hknpQueryFilterData&, const hknpShapeQueryInfo&, const hkTransformf&, bool, hknpCollisionQueryCollector*);
void hknpClosestPointFuncs_getClosestPointsFlipped_compoundVsShape_CameraCaster(hknpCollisionQueryContext*, const hknpClosestPointsQuery&, const hknpShapeQueryInfo&, const hknpShape*,
    const hknpQueryFilterData&, const hknpShapeQueryInfo&, const hkTransformf&, bool, hknpCollisionQueryCollector*);
void hknpClosestPointFuncs_getClosestPointsFlipped_convexVsCompressedMesh_CameraCaster(hknpCollisionQueryContext*, const hknpClosestPointsQuery&, const hknpShapeQueryInfo&, const hknpShape*,
    const hknpQueryFilterData&, const hknpShapeQueryInfo&, const hkTransformf&, bool, hknpCollisionQueryCollector*);
void hknpClosestPointFuncs_getClosestPointsFlipped_convexVsDynamicCompound_CameraCaster(hknpCollisionQueryContext*, const hknpClosestPointsQuery&, const hknpShapeQueryInfo&, const hknpShape*,
    const hknpQueryFilterData&, const hknpShapeQueryInfo&, const hkTransformf&, bool, hknpCollisionQueryCollector*);
void hknpClosestPointFuncs_getClosestPointsFlipped_convexVsExternMesh_CameraCaster(hknpCollisionQueryContext*, const hknpClosestPointsQuery&, const hknpShapeQueryInfo&, const hknpShape*,
    const hknpQueryFilterData&, const hknpShapeQueryInfo&, const hkTransformf&, bool, hknpCollisionQueryCollector*);
void hknpClosestPointFuncs_getClosestPointsFlipped_convexVsHeightField_CameraCaster(hknpCollisionQueryContext*, const hknpClosestPointsQuery&, const hknpShapeQueryInfo&, const hknpShape*,
    const hknpQueryFilterData&, const hknpShapeQueryInfo&, const hkTransformf&, bool, hknpCollisionQueryCollector*);
void hknpClosestPointFuncs_getClosestPointsFlipped_convexVsStaticCompound_CameraCaster(hknpCollisionQueryContext*, const hknpClosestPointsQuery&, const hknpShapeQueryInfo&, const hknpShape*,
    const hknpQueryFilterData&, const hknpShapeQueryInfo&, const hkTransformf&, bool, hknpCollisionQueryCollector*);
void hknpClosestPointFuncs_getClosestPointsFlipped_externMeshVsShape_CameraCaster(hknpCollisionQueryContext*, const hknpClosestPointsQuery&, const hknpShapeQueryInfo&, const hknpShape*,
    const hknpQueryFilterData&, const hknpShapeQueryInfo&, const hkTransformf&, bool, hknpCollisionQueryCollector*);
void hknpClosestPointFuncs_getClosestPointsFlipped_heightFieldVsCompressedMesh_CameraCaster(hknpCollisionQueryContext*, const hknpClosestPointsQuery&, const hknpShapeQueryInfo&, const hknpShape*,
    const hknpQueryFilterData&, const hknpShapeQueryInfo&, const hkTransformf&, bool, hknpCollisionQueryCollector*);
void unwrapLodShapeClosestPointsFunc_0_CameraCaster(hknpCollisionQueryContext*, const hknpClosestPointsQuery&, const hknpShapeQueryInfo&, const hknpShape*,
    const hknpQueryFilterData&, const hknpShapeQueryInfo&, const hkTransformf&, bool, hknpCollisionQueryCollector*);
void unwrapLodShapeClosestPointsFunc_1_CameraCaster(hknpCollisionQueryContext*, const hknpClosestPointsQuery&, const hknpShapeQueryInfo&, const hknpShape*,
    const hknpQueryFilterData&, const hknpShapeQueryInfo&, const hkTransformf&, bool, hknpCollisionQueryCollector*);
void unwrapLodShapeClosestPointsFunc_2_CameraCaster(hknpCollisionQueryContext*, const hknpClosestPointsQuery&, const hknpShapeQueryInfo&, const hknpShape*,
    const hknpQueryFilterData&, const hknpShapeQueryInfo&, const hkTransformf&, bool, hknpCollisionQueryCollector*);
void unwrapMaskedShapeClosestPointsFunc_0_CameraCaster(hknpCollisionQueryContext*, const hknpClosestPointsQuery&, const hknpShapeQueryInfo&, const hknpShape*,
    const hknpQueryFilterData&, const hknpShapeQueryInfo&, const hkTransformf&, bool, hknpCollisionQueryCollector*);
void unwrapMaskedShapeClosestPointsFunc_1_CameraCaster(hknpCollisionQueryContext*, const hknpClosestPointsQuery&, const hknpShapeQueryInfo&, const hknpShape*,
    const hknpQueryFilterData&, const hknpShapeQueryInfo&, const hkTransformf&, bool, hknpCollisionQueryCollector*);
void unwrapMaskedShapeClosestPointsFunc_2_CameraCaster(hknpCollisionQueryContext*, const hknpClosestPointsQuery&, const hknpShapeQueryInfo&, const hknpShape*,
    const hknpQueryFilterData&, const hknpShapeQueryInfo&, const hkTransformf&, bool, hknpCollisionQueryCollector*);
void unwrapScaledConvexShapeClosestPointsFunc_0_CameraCaster(hknpCollisionQueryContext*, const hknpClosestPointsQuery&, const hknpShapeQueryInfo&, const hknpShape*,
    const hknpQueryFilterData&, const hknpShapeQueryInfo&, const hkTransformf&, bool, hknpCollisionQueryCollector*);
void unwrapScaledConvexShapeClosestPointsFunc_1_CameraCaster(hknpCollisionQueryContext*, const hknpClosestPointsQuery&, const hknpShapeQueryInfo&, const hknpShape*,
    const hknpQueryFilterData&, const hknpShapeQueryInfo&, const hkTransformf&, bool, hknpCollisionQueryCollector*);
void unwrapScaledConvexShapeClosestPointsFunc_2_CameraCaster(hknpCollisionQueryContext*, const hknpClosestPointsQuery&, const hknpShapeQueryInfo&, const hknpShape*,
    const hknpQueryFilterData&, const hknpShapeQueryInfo&, const hkTransformf&, bool, hknpCollisionQueryCollector*);

void notImplementedShapeCast_CameraCaster(hknpCollisionQueryContext*, const hknpShapeCastQuery&, const hknpShapeQueryInfo&, const hknpShape*,
    const hknpQueryFilterData&, const hknpShapeQueryInfo&, const hkTransformf&, bool, hknpCollisionQueryCollector*, hknpCollisionQueryCollector*);
void nopShapeCast_CameraCaster(hknpCollisionQueryContext*, const hknpShapeCastQuery&, const hknpShapeQueryInfo&, const hknpShape*,
    const hknpQueryFilterData&, const hknpShapeQueryInfo&, const hkTransformf&, bool, hknpCollisionQueryCollector*, hknpCollisionQueryCollector*);
void hknpCastShapeFuncs_castShapeConvex_CameraCaster(hknpCollisionQueryContext*, const hknpShapeCastQuery&, const hknpShapeQueryInfo&, const hknpShape*,
    const hknpQueryFilterData&, const hknpShapeQueryInfo&, const hkTransformf&, bool, hknpCollisionQueryCollector*, hknpCollisionQueryCollector*);
void hknpCastShapeFuncs_castShapeFunc_hknpHeightFieldShape_CameraCaster(hknpCollisionQueryContext*, const hknpShapeCastQuery&, const hknpShapeQueryInfo&, const hknpShape*,
    const hknpQueryFilterData&, const hknpShapeQueryInfo&, const hkTransformf&, bool, hknpCollisionQueryCollector*, hknpCollisionQueryCollector*);
void hknpCastShapeFuncs_shapeCastFlipped_hknpHeightFieldShape_CameraCaster(hknpCollisionQueryContext*, const hknpShapeCastQuery&, const hknpShapeQueryInfo&, const hknpShape*,
    const hknpQueryFilterData&, const hknpShapeQueryInfo&, const hkTransformf&, bool, hknpCollisionQueryCollector*, hknpCollisionQueryCollector*);
void hknpCastShapeFuncs_castShapeFunc_hknpCompressedMeshShape_CameraCaster(hknpCollisionQueryContext*, const hknpShapeCastQuery&, const hknpShapeQueryInfo&, const hknpShape*,
    const hknpQueryFilterData&, const hknpShapeQueryInfo&, const hkTransformf&, bool, hknpCollisionQueryCollector*, hknpCollisionQueryCollector*);
void hknpCastShapeFuncs_shapeCastFlipped_hknpCompressedMeshShape_CameraCaster(hknpCollisionQueryContext*, const hknpShapeCastQuery&, const hknpShapeQueryInfo&, const hknpShape*,
    const hknpQueryFilterData&, const hknpShapeQueryInfo&, const hkTransformf&, bool, hknpCollisionQueryCollector*, hknpCollisionQueryCollector*);
void hknpCastShapeFuncs_castShapeFunc_hknpExternMeshShape_CameraCaster(hknpCollisionQueryContext*, const hknpShapeCastQuery&, const hknpShapeQueryInfo&, const hknpShape*,
    const hknpQueryFilterData&, const hknpShapeQueryInfo&, const hkTransformf&, bool, hknpCollisionQueryCollector*, hknpCollisionQueryCollector*);
void hknpCastShapeFuncs_shapeCastFlipped_hknpExternMeshShape_CameraCaster(hknpCollisionQueryContext*, const hknpShapeCastQuery&, const hknpShapeQueryInfo&, const hknpShape*,
    const hknpQueryFilterData&, const hknpShapeQueryInfo&, const hkTransformf&, bool, hknpCollisionQueryCollector*, hknpCollisionQueryCollector*);
void hknpCastShapeFuncs_castShapeFunc_hknpStaticCompoundShape_CameraCaster(hknpCollisionQueryContext*, const hknpShapeCastQuery&, const hknpShapeQueryInfo&, const hknpShape*,
    const hknpQueryFilterData&, const hknpShapeQueryInfo&, const hkTransformf&, bool, hknpCollisionQueryCollector*, hknpCollisionQueryCollector*);
void hknpCastShapeFuncs_shapeCastFlipped_hknpStaticCompoundShape_CameraCaster(hknpCollisionQueryContext*, const hknpShapeCastQuery&, const hknpShapeQueryInfo&, const hknpShape*,
    const hknpQueryFilterData&, const hknpShapeQueryInfo&, const hkTransformf&, bool, hknpCollisionQueryCollector*, hknpCollisionQueryCollector*);
void hknpCastShapeFuncs_castShapeFunc_hknpDynamicCompoundShape_CameraCaster(hknpCollisionQueryContext*, const hknpShapeCastQuery&, const hknpShapeQueryInfo&, const hknpShape*,
    const hknpQueryFilterData&, const hknpShapeQueryInfo&, const hkTransformf&, bool, hknpCollisionQueryCollector*, hknpCollisionQueryCollector*);
void hknpCastShapeFuncs_shapeCastFlipped_hknpDynamicCompoundShape_CameraCaster(hknpCollisionQueryContext*, const hknpShapeCastQuery&, const hknpShapeQueryInfo&, const hknpShape*,
    const hknpQueryFilterData&, const hknpShapeQueryInfo&, const hkTransformf&, bool, hknpCollisionQueryCollector*, hknpCollisionQueryCollector*);
void unwrapMaskedShapeShapeCastFunc_0_CameraCaster(hknpCollisionQueryContext*, const hknpShapeCastQuery&, const hknpShapeQueryInfo&, const hknpShape*,
    const hknpQueryFilterData&, const hknpShapeQueryInfo&, const hkTransformf&, bool, hknpCollisionQueryCollector*, hknpCollisionQueryCollector*);
void unwrapMaskedShapeShapeCastFunc_1_CameraCaster(hknpCollisionQueryContext*, const hknpShapeCastQuery&, const hknpShapeQueryInfo&, const hknpShape*,
    const hknpQueryFilterData&, const hknpShapeQueryInfo&, const hkTransformf&, bool, hknpCollisionQueryCollector*, hknpCollisionQueryCollector*);
void unwrapMaskedShapeShapeCastFunc_2_CameraCaster(hknpCollisionQueryContext*, const hknpShapeCastQuery&, const hknpShapeQueryInfo&, const hknpShape*,
    const hknpQueryFilterData&, const hknpShapeQueryInfo&, const hkTransformf&, bool, hknpCollisionQueryCollector*, hknpCollisionQueryCollector*);
void unwrapLodShapeShapeCastFunc_0_CameraCaster(hknpCollisionQueryContext*, const hknpShapeCastQuery&, const hknpShapeQueryInfo&, const hknpShape*,
    const hknpQueryFilterData&, const hknpShapeQueryInfo&, const hkTransformf&, bool, hknpCollisionQueryCollector*, hknpCollisionQueryCollector*);
void unwrapLodShapeShapeCastFunc_1_CameraCaster(hknpCollisionQueryContext*, const hknpShapeCastQuery&, const hknpShapeQueryInfo&, const hknpShape*,
    const hknpQueryFilterData&, const hknpShapeQueryInfo&, const hkTransformf&, bool, hknpCollisionQueryCollector*, hknpCollisionQueryCollector*);
void unwrapLodShapeShapeCastFunc_2_CameraCaster(hknpCollisionQueryContext*, const hknpShapeCastQuery&, const hknpShapeQueryInfo&, const hknpShape*,
    const hknpQueryFilterData&, const hknpShapeQueryInfo&, const hkTransformf&, bool, hknpCollisionQueryCollector*, hknpCollisionQueryCollector*);
void unwrapScaledConvexShapeShapeCastFunc_0_CameraCaster(hknpCollisionQueryContext*, const hknpShapeCastQuery&, const hknpShapeQueryInfo&, const hknpShape*,
    const hknpQueryFilterData&, const hknpShapeQueryInfo&, const hkTransformf&, bool, hknpCollisionQueryCollector*, hknpCollisionQueryCollector*);
void unwrapScaledConvexShapeShapeCastFunc_1_CameraCaster(hknpCollisionQueryContext*, const hknpShapeCastQuery&, const hknpShapeQueryInfo&, const hknpShape*,
    const hknpQueryFilterData&, const hknpShapeQueryInfo&, const hkTransformf&, bool, hknpCollisionQueryCollector*, hknpCollisionQueryCollector*);
void unwrapScaledConvexShapeShapeCastFunc_2_CameraCaster(hknpCollisionQueryContext*, const hknpShapeCastQuery&, const hknpShapeQueryInfo&, const hknpShape*,
    const hknpQueryFilterData&, const hknpShapeQueryInfo&, const hkTransformf&, bool, hknpCollisionQueryCollector*, hknpCollisionQueryCollector*);

class hknpCollisionQueryDispatcherBase
{
public:
    enum { NUM_SHAPE_TYPES = 20, NUM_DISPATCH_TYPES = 11 };
    enum DispatchType { NONE = 0, CONVEX = 1, COMPRESSED_MESH = 2, EXTERN_MESH = 3, STATIC_COMPOUND = 4,
        DYNAMIC_COMPOUND = 5, HEIGHT_FIELD = 6, LOD = 7, MASKED = 8, SCALED_CONVEX = 9, USER = 10 };

    void getClosestPoints(hknpCollisionQueryContext* queryContext, const hknpClosestPointsQuery& query,
        const hknpShapeQueryInfo& queryShapeInfo, const hknpShape* targetShape,
        const hknpQueryFilterData& targetShapeFilterData, const hknpShapeQueryInfo& targetShapeInfo,
        const hkTransformf& queryToTarget, bool queryAndTargetSwapped, hknpCollisionQueryCollector* collector) const;

    int m_shapeTypeToDispatchType[NUM_SHAPE_TYPES];
    ClosestPointsFunc m_closestPointsFuncs[NUM_DISPATCH_TYPES][NUM_DISPATCH_TYPES];
    ShapeCastFunc m_shapeCastFuncs[NUM_DISPATCH_TYPES][NUM_DISPATCH_TYPES];
};

// Q14: the dispatch type of each shape type, as the Havok dispatcher's inline constructor maps them
inline int getDispatchType(int shapeType)
{
    switch (shapeType)
    {
    case 15: return 0;
    case 0: case 1: case 2: case 3: case 4: return 1;
    case 5: return 2;
    case 6: return 3;
    case 7: return 4;
    case 8: return 5;
    case 9: case 10: return 6;
    case 16: case 17: case 18: case 19: return 10;
    case 14: return 7;
    case 12: case 13: return 8;
    case 11: return 9;
    default: return 11;
    }
}

// Q14: the Havok collision query dispatcher with its function tables, filled by its constructor (out of line at
// 0x140236e50 in another unit, inline here); a type pair is set up only when both of its dispatch types are enabled
class hknpCollisionQueryDispatcher : public hknpCollisionQueryDispatcherBase
{
public:
    static bool isEnabled(hkUint32 enabledTypes, hkUint32 typeBits) { return (enabledTypes & typeBits) == typeBits; }

    __forceinline hknpCollisionQueryDispatcher(hkUint32 enabledTypes = 0xffffffff)
    {
        for (int i = 0; i < NUM_SHAPE_TYPES; i++)
        {
            int type;
            switch (i)
            {
            case 15: type = NONE; break;
            case 0: case 1: case 2: case 3: case 4: type = CONVEX; break;
            case 5: type = COMPRESSED_MESH; break;
            case 6: type = EXTERN_MESH; break;
            case 7: type = STATIC_COMPOUND; break;
            case 8: type = DYNAMIC_COMPOUND; break;
            case 9: case 10: type = HEIGHT_FIELD; break;
            case 16: case 17: case 18: case 19: type = USER; break;
            case 14: type = LOD; break;
            case 12: case 13: type = MASKED; break;
            case 11: type = SCALED_CONVEX; break;
            default: type = NUM_DISPATCH_TYPES; break;
            }
            m_shapeTypeToDispatchType[i] = type;
        }

        for (int i = 0; i < NUM_DISPATCH_TYPES; i++)
        {
            for (int j = 0; j < NUM_DISPATCH_TYPES; j++)
            {
                if (isEnabled(enabledTypes, (1u << i) | (1u << j)))
                    m_closestPointsFuncs[i][j] = notImplementedClosestPoints_CameraCaster;
            }
            m_closestPointsFuncs[i][NONE] = nopClosestPoints_CameraCaster;
            m_closestPointsFuncs[NONE][i] = nopClosestPoints_CameraCaster;
        }
        if (isEnabled(enabledTypes, 1 << CONVEX))
        {
            m_closestPointsFuncs[CONVEX][CONVEX] = anon::hknpClosestPointFuncs::convexVsConvex;
        }
        if (isEnabled(enabledTypes, (1 << CONVEX) | (1 << COMPRESSED_MESH)))
        {
            m_closestPointsFuncs[CONVEX][COMPRESSED_MESH] = hknpClosestPointFuncs_convexVsCompressedMesh_CameraCaster;
            m_closestPointsFuncs[COMPRESSED_MESH][CONVEX] = hknpClosestPointFuncs_getClosestPointsFlipped_convexVsCompressedMesh_CameraCaster;
        }
        if (isEnabled(enabledTypes, (1 << CONVEX) | (1 << EXTERN_MESH)))
        {
            m_closestPointsFuncs[CONVEX][EXTERN_MESH] = hknpClosestPointFuncs_convexVsExternMesh_CameraCaster;
            m_closestPointsFuncs[EXTERN_MESH][CONVEX] = hknpClosestPointFuncs_getClosestPointsFlipped_convexVsExternMesh_CameraCaster;
        }
        if (isEnabled(enabledTypes, (1 << CONVEX) | (1 << STATIC_COMPOUND)))
        {
            m_closestPointsFuncs[CONVEX][STATIC_COMPOUND] = hknpClosestPointFuncs_convexVsStaticCompound_CameraCaster;
            m_closestPointsFuncs[STATIC_COMPOUND][CONVEX] = hknpClosestPointFuncs_getClosestPointsFlipped_convexVsStaticCompound_CameraCaster;
        }
        if (isEnabled(enabledTypes, (1 << CONVEX) | (1 << DYNAMIC_COMPOUND)))
        {
            m_closestPointsFuncs[CONVEX][DYNAMIC_COMPOUND] = hknpClosestPointFuncs_convexVsDynamicCompound_CameraCaster;
            m_closestPointsFuncs[DYNAMIC_COMPOUND][CONVEX] = hknpClosestPointFuncs_getClosestPointsFlipped_convexVsDynamicCompound_CameraCaster;
        }
        if (isEnabled(enabledTypes, (1 << CONVEX) | (1 << HEIGHT_FIELD)))
        {
            m_closestPointsFuncs[CONVEX][HEIGHT_FIELD] = hknpClosestPointFuncs_convexVsHeightField_CameraCaster;
            m_closestPointsFuncs[HEIGHT_FIELD][CONVEX] = hknpClosestPointFuncs_getClosestPointsFlipped_convexVsHeightField_CameraCaster;
        }
        if (isEnabled(enabledTypes, 1 << COMPRESSED_MESH))
        {
            m_closestPointsFuncs[COMPRESSED_MESH][COMPRESSED_MESH] = hknpClosestPointFuncs_compressedMeshVsCompressedMesh_CameraCaster;
        }
        if (isEnabled(enabledTypes, (1 << COMPRESSED_MESH) | (1 << HEIGHT_FIELD)))
        {
            m_closestPointsFuncs[HEIGHT_FIELD][COMPRESSED_MESH] = hknpClosestPointFuncs_heightFieldVsCompressedMesh_CameraCaster;
            m_closestPointsFuncs[COMPRESSED_MESH][HEIGHT_FIELD] = hknpClosestPointFuncs_getClosestPointsFlipped_heightFieldVsCompressedMesh_CameraCaster;
        }
        if (isEnabled(enabledTypes, 1 << HEIGHT_FIELD))
        {
            m_closestPointsFuncs[HEIGHT_FIELD][HEIGHT_FIELD] = hknpClosestPointFuncs_heightFieldVsHeightfield_CameraCaster;
        }
        if (isEnabled(enabledTypes, 1 << EXTERN_MESH))
        {
            m_closestPointsFuncs[EXTERN_MESH][EXTERN_MESH] = hknpClosestPointFuncs_externMeshVsShape_CameraCaster;
        }
        if (isEnabled(enabledTypes, (1 << COMPRESSED_MESH) | (1 << EXTERN_MESH)))
        {
            m_closestPointsFuncs[EXTERN_MESH][COMPRESSED_MESH] = hknpClosestPointFuncs_externMeshVsShape_CameraCaster;
            m_closestPointsFuncs[COMPRESSED_MESH][EXTERN_MESH] = hknpClosestPointFuncs_getClosestPointsFlipped_externMeshVsShape_CameraCaster;
        }
        if (isEnabled(enabledTypes, (1 << EXTERN_MESH) | (1 << HEIGHT_FIELD)))
        {
            m_closestPointsFuncs[EXTERN_MESH][HEIGHT_FIELD] = hknpClosestPointFuncs_externMeshVsShape_CameraCaster;
            m_closestPointsFuncs[HEIGHT_FIELD][EXTERN_MESH] = hknpClosestPointFuncs_getClosestPointsFlipped_externMeshVsShape_CameraCaster;
        }
        if (isEnabled(enabledTypes, (1 << COMPRESSED_MESH) | (1 << STATIC_COMPOUND)))
        {
            m_closestPointsFuncs[STATIC_COMPOUND][COMPRESSED_MESH] = hknpClosestPointFuncs_compoundVsShape_CameraCaster;
            m_closestPointsFuncs[COMPRESSED_MESH][STATIC_COMPOUND] = hknpClosestPointFuncs_getClosestPointsFlipped_compoundVsShape_CameraCaster;
        }
        if (isEnabled(enabledTypes, (1 << EXTERN_MESH) | (1 << STATIC_COMPOUND)))
        {
            m_closestPointsFuncs[STATIC_COMPOUND][EXTERN_MESH] = hknpClosestPointFuncs_compoundVsShape_CameraCaster;
            m_closestPointsFuncs[EXTERN_MESH][STATIC_COMPOUND] = hknpClosestPointFuncs_getClosestPointsFlipped_compoundVsShape_CameraCaster;
        }
        if (isEnabled(enabledTypes, (1 << STATIC_COMPOUND) | (1 << HEIGHT_FIELD)))
        {
            m_closestPointsFuncs[STATIC_COMPOUND][HEIGHT_FIELD] = hknpClosestPointFuncs_compoundVsShape_CameraCaster;
            m_closestPointsFuncs[HEIGHT_FIELD][STATIC_COMPOUND] = hknpClosestPointFuncs_getClosestPointsFlipped_compoundVsShape_CameraCaster;
        }
        if (isEnabled(enabledTypes, 1 << STATIC_COMPOUND))
        {
            m_closestPointsFuncs[STATIC_COMPOUND][STATIC_COMPOUND] = hknpClosestPointFuncs_compoundVsCompound_CameraCaster;
        }
        if (isEnabled(enabledTypes, (1 << STATIC_COMPOUND) | (1 << DYNAMIC_COMPOUND)))
        {
            m_closestPointsFuncs[STATIC_COMPOUND][DYNAMIC_COMPOUND] = hknpClosestPointFuncs_compoundVsCompound_CameraCaster;
        }
        if (isEnabled(enabledTypes, (1 << COMPRESSED_MESH) | (1 << DYNAMIC_COMPOUND)))
        {
            m_closestPointsFuncs[DYNAMIC_COMPOUND][COMPRESSED_MESH] = hknpClosestPointFuncs_compoundVsShape_CameraCaster;
            m_closestPointsFuncs[COMPRESSED_MESH][DYNAMIC_COMPOUND] = hknpClosestPointFuncs_getClosestPointsFlipped_compoundVsShape_CameraCaster;
        }
        if (isEnabled(enabledTypes, (1 << EXTERN_MESH) | (1 << DYNAMIC_COMPOUND)))
        {
            m_closestPointsFuncs[DYNAMIC_COMPOUND][EXTERN_MESH] = hknpClosestPointFuncs_compoundVsShape_CameraCaster;
            m_closestPointsFuncs[EXTERN_MESH][DYNAMIC_COMPOUND] = hknpClosestPointFuncs_getClosestPointsFlipped_compoundVsShape_CameraCaster;
        }
        if (isEnabled(enabledTypes, (1 << STATIC_COMPOUND) | (1 << DYNAMIC_COMPOUND)))
        {
            m_closestPointsFuncs[DYNAMIC_COMPOUND][STATIC_COMPOUND] = hknpClosestPointFuncs_compoundVsCompound_CameraCaster;
        }
        if (isEnabled(enabledTypes, 1 << DYNAMIC_COMPOUND))
        {
            m_closestPointsFuncs[DYNAMIC_COMPOUND][DYNAMIC_COMPOUND] = hknpClosestPointFuncs_compoundVsCompound_CameraCaster;
        }
        if (isEnabled(enabledTypes, (1 << DYNAMIC_COMPOUND) | (1 << HEIGHT_FIELD)))
        {
            m_closestPointsFuncs[DYNAMIC_COMPOUND][HEIGHT_FIELD] = hknpClosestPointFuncs_compoundVsShape_CameraCaster;
            m_closestPointsFuncs[HEIGHT_FIELD][DYNAMIC_COMPOUND] = hknpClosestPointFuncs_getClosestPointsFlipped_compoundVsShape_CameraCaster;
        }
        for (int i = 0; i < NUM_DISPATCH_TYPES; i++)
        {
            if (isEnabled(enabledTypes, (1 << i) | (1 << MASKED)))
            {
                m_closestPointsFuncs[MASKED][i] = unwrapMaskedShapeClosestPointsFunc_0_CameraCaster;
                m_closestPointsFuncs[i][MASKED] = unwrapMaskedShapeClosestPointsFunc_1_CameraCaster;
            }
            if (isEnabled(enabledTypes, (1 << i) | (1 << LOD)))
            {
                m_closestPointsFuncs[LOD][i] = unwrapLodShapeClosestPointsFunc_0_CameraCaster;
                m_closestPointsFuncs[i][LOD] = unwrapLodShapeClosestPointsFunc_1_CameraCaster;
            }
            if (isEnabled(enabledTypes, (1 << i) | (1 << SCALED_CONVEX)))
            {
                m_closestPointsFuncs[SCALED_CONVEX][i] = unwrapScaledConvexShapeClosestPointsFunc_0_CameraCaster;
                m_closestPointsFuncs[i][SCALED_CONVEX] = unwrapScaledConvexShapeClosestPointsFunc_1_CameraCaster;
            }
        }
        if (isEnabled(enabledTypes, 1 << MASKED))
        {
            m_closestPointsFuncs[MASKED][MASKED] = unwrapMaskedShapeClosestPointsFunc_2_CameraCaster;
        }
        if (isEnabled(enabledTypes, 1 << LOD))
        {
            m_closestPointsFuncs[LOD][LOD] = unwrapLodShapeClosestPointsFunc_2_CameraCaster;
        }
        if (isEnabled(enabledTypes, 1 << SCALED_CONVEX))
        {
            m_closestPointsFuncs[SCALED_CONVEX][SCALED_CONVEX] = unwrapScaledConvexShapeClosestPointsFunc_2_CameraCaster;
        }

        for (int i = 0; i < NUM_DISPATCH_TYPES; i++)
        {
            for (int j = 0; j < NUM_DISPATCH_TYPES; j++)
            {
                if (isEnabled(enabledTypes, (1u << i) | (1u << j)))
                    m_shapeCastFuncs[i][j] = notImplementedShapeCast_CameraCaster;
            }
            m_shapeCastFuncs[i][NONE] = nopShapeCast_CameraCaster;
            m_shapeCastFuncs[NONE][i] = nopShapeCast_CameraCaster;
        }
        if (isEnabled(enabledTypes, 1 << CONVEX))
        {
            m_shapeCastFuncs[CONVEX][CONVEX] = hknpCastShapeFuncs_castShapeConvex_CameraCaster;
        }
        if (isEnabled(enabledTypes, 1 << HEIGHT_FIELD))
        {
            for (int i = 0; i < USER; i++)
            {
                if (i == CONVEX && isEnabled(enabledTypes, (1 << CONVEX) | (1 << HEIGHT_FIELD)))
                {
                    m_shapeCastFuncs[HEIGHT_FIELD][CONVEX] = hknpCastShapeFuncs_shapeCastFlipped_hknpHeightFieldShape_CameraCaster;
                }
                if (isEnabled(enabledTypes, (1 << i) | (1 << HEIGHT_FIELD)))
                {
                    m_shapeCastFuncs[i][HEIGHT_FIELD] = hknpCastShapeFuncs_castShapeFunc_hknpHeightFieldShape_CameraCaster;
                }
            }
        }
        if (isEnabled(enabledTypes, 1 << COMPRESSED_MESH))
        {
            for (int i = 0; i < USER; i++)
            {
                if (i == CONVEX && isEnabled(enabledTypes, (1 << CONVEX) | (1 << COMPRESSED_MESH)))
                {
                    m_shapeCastFuncs[COMPRESSED_MESH][CONVEX] = hknpCastShapeFuncs_shapeCastFlipped_hknpCompressedMeshShape_CameraCaster;
                }
                if (isEnabled(enabledTypes, (1 << i) | (1 << COMPRESSED_MESH)))
                {
                    m_shapeCastFuncs[i][COMPRESSED_MESH] = hknpCastShapeFuncs_castShapeFunc_hknpCompressedMeshShape_CameraCaster;
                }
            }
        }
        if (isEnabled(enabledTypes, 1 << EXTERN_MESH))
        {
            for (int i = 0; i < USER; i++)
            {
                if (i == CONVEX && isEnabled(enabledTypes, (1 << CONVEX) | (1 << EXTERN_MESH)))
                {
                    m_shapeCastFuncs[EXTERN_MESH][CONVEX] = hknpCastShapeFuncs_shapeCastFlipped_hknpExternMeshShape_CameraCaster;
                }
                if (isEnabled(enabledTypes, (1 << i) | (1 << EXTERN_MESH)))
                {
                    m_shapeCastFuncs[i][EXTERN_MESH] = hknpCastShapeFuncs_castShapeFunc_hknpExternMeshShape_CameraCaster;
                }
            }
        }
        if (isEnabled(enabledTypes, 1 << STATIC_COMPOUND))
        {
            for (int i = 0; i < USER; i++)
            {
                if (i == CONVEX && isEnabled(enabledTypes, (1 << CONVEX) | (1 << STATIC_COMPOUND)))
                {
                    m_shapeCastFuncs[STATIC_COMPOUND][CONVEX] = hknpCastShapeFuncs_shapeCastFlipped_hknpStaticCompoundShape_CameraCaster;
                }
                if (isEnabled(enabledTypes, (1 << i) | (1 << STATIC_COMPOUND)))
                {
                    m_shapeCastFuncs[i][STATIC_COMPOUND] = hknpCastShapeFuncs_castShapeFunc_hknpStaticCompoundShape_CameraCaster;
                }
            }
        }
        if (isEnabled(enabledTypes, 1 << DYNAMIC_COMPOUND))
        {
            for (int i = 0; i < USER; i++)
            {
                if (i == CONVEX && isEnabled(enabledTypes, (1 << CONVEX) | (1 << DYNAMIC_COMPOUND)))
                {
                    m_shapeCastFuncs[DYNAMIC_COMPOUND][CONVEX] = hknpCastShapeFuncs_shapeCastFlipped_hknpDynamicCompoundShape_CameraCaster;
                }
                if (isEnabled(enabledTypes, (1 << i) | (1 << DYNAMIC_COMPOUND)))
                {
                    m_shapeCastFuncs[i][DYNAMIC_COMPOUND] = hknpCastShapeFuncs_castShapeFunc_hknpDynamicCompoundShape_CameraCaster;
                }
            }
        }
        for (int i = 0; i < NUM_DISPATCH_TYPES; i++)
        {
            if (isEnabled(enabledTypes, (1 << i) | (1 << MASKED)))
            {
                m_shapeCastFuncs[MASKED][i] = unwrapMaskedShapeShapeCastFunc_0_CameraCaster;
                m_shapeCastFuncs[i][MASKED] = unwrapMaskedShapeShapeCastFunc_1_CameraCaster;
            }
            if (isEnabled(enabledTypes, (1 << i) | (1 << LOD)))
            {
                m_shapeCastFuncs[LOD][i] = unwrapLodShapeShapeCastFunc_0_CameraCaster;
                m_shapeCastFuncs[i][LOD] = unwrapLodShapeShapeCastFunc_1_CameraCaster;
            }
            if (isEnabled(enabledTypes, (1 << i) | (1 << SCALED_CONVEX)))
            {
                m_shapeCastFuncs[SCALED_CONVEX][i] = unwrapScaledConvexShapeShapeCastFunc_0_CameraCaster;
                m_shapeCastFuncs[i][SCALED_CONVEX] = unwrapScaledConvexShapeShapeCastFunc_1_CameraCaster;
            }
        }
        if (isEnabled(enabledTypes, 1 << MASKED))
        {
            m_shapeCastFuncs[MASKED][MASKED] = unwrapMaskedShapeShapeCastFunc_2_CameraCaster;
        }
        if (isEnabled(enabledTypes, 1 << LOD))
        {
            m_shapeCastFuncs[LOD][LOD] = unwrapLodShapeShapeCastFunc_2_CameraCaster;
        }
        if (isEnabled(enabledTypes, 1 << SCALED_CONVEX))
        {
            m_shapeCastFuncs[SCALED_CONVEX][SCALED_CONVEX] = unwrapScaledConvexShapeShapeCastFunc_2_CameraCaster;
        }
    }
};

class bhkCharacterController
{
public:
    virtual ~bhkCharacterController();
    virtual void vf01(); virtual void vf02(); virtual void vf03(); virtual void vf04(); virtual void vf05(); virtual void vf06(); virtual void vf07(); virtual void vf08(); virtual void vf09(); virtual void vf0a(); virtual void vf0b(); virtual void vf0c(); virtual void vf0d(); virtual void vf0e(); virtual void vf0f(); virtual void vf10(); virtual void vf11(); virtual void vf12(); virtual void vf13(); virtual void vf14(); virtual void vf15(); virtual void vf16(); virtual void vf17(); virtual void vf18(); virtual void vf19(); virtual void vf1a(); virtual void vf1b(); virtual void vf1c(); virtual void vf1d(); virtual void vf1e(); virtual void vf1f(); virtual void vf20(); virtual void vf21(); virtual void vf22(); virtual void vf23(); virtual void vf24(); virtual void vf25(); virtual void vf26(); virtual void vf27(); virtual void vf28(); virtual void vf29(); virtual void vf2a(); virtual void vf2b(); virtual void vf2c(); virtual void vf2d(); virtual void vf2e(); virtual void vf2f(); virtual void vf30(); virtual void vf31(); virtual void vf32();
    virtual void GetPositionImpl(hkVector4f& arPos, bool abApplyCenterOffset) const;   // 0x198
    virtual void vf34(); virtual void vf35(); virtual void vf36();
    virtual void GetTransformImpl(hkTransformf& arTransform) const;                    // 0x1b8
    virtual void vf38(); virtual void vf39(); virtual void vf3a(); virtual void vf3b(); virtual void vf3c(); virtual void vf3d(); virtual void vf3e(); virtual void vf3f();
    virtual void* GetCharacterProxy() const;                                            // 0x200

    hknpShape* GetShape() const;

    hkUint64 unk008; hkUint64 unk010; hkUint64 unk018; hkUint64 unk020; hkUint64 unk028; hkUint64 unk030; hkUint64 unk038;
    hkUint64 unk040; hkUint64 unk048; hkUint64 unk050; hkUint64 unk058; hkUint64 unk060; hkUint64 unk068; hkUint64 unk070; hkUint64 unk078;
    hkUint64 unk080; hkUint64 unk088; hkUint64 unk090; hkUint64 unk098; hkUint64 unk0a0; hkUint64 unk0a8; hkUint64 unk0b0; hkUint64 unk0b8;
    hkUint64 unk0c0; hkUint64 unk0c8; hkUint64 unk0d0; hkUint64 unk0d8; hkUint64 unk0e0; hkUint64 unk0e8; hkUint64 unk0f0; hkUint64 unk0f8;
    hkUint64 unk100; hkUint64 unk108; hkUint64 unk110; hkUint64 unk118; hkUint64 unk120; hkUint64 unk128; hkUint64 unk130; hkUint64 unk138;
    hkUint64 unk140; hkUint64 unk148; hkUint64 unk150; hkUint64 unk158; hkUint64 unk160; hkUint64 unk168; hkUint64 unk170; hkUint64 unk178;
    hkUint64 unk180; hkUint64 unk188; hkUint64 unk190; hkUint64 unk198; hkUint64 unk1a0; hkUint64 unk1a8; hkUint64 unk1b0; hkUint64 unk1b8;
    hkUint64 unk1c0; hkUint64 unk1c8; hkUint64 unk1d0; hkUint64 unk1d8; hkUint64 unk1e0; hkUint64 unk1e8; hkUint64 unk1f0; hkUint64 unk1f8;
    hkUint64 unk200; hkUint64 unk208; hkUint64 unk210; hkUint64 unk218; hkUint64 unk220; hkUint64 unk228; hkUint64 unk230; hkUint64 unk238;
    hkUint64 unk240; hkUint64 unk248; hkUint64 unk250; hkUint64 unk258; hkUint64 unk260; hkUint64 unk268; hkUint64 unk270; hkUint64 unk278;
    hkUint64 unk280; hkUint64 unk288; hkUint64 unk290; hkUint64 unk298; hkUint64 unk2a0; hkUint64 unk2a8; hkUint64 unk2b0; hkUint64 unk2b8;
    hkUint64 unk2c0; hkUint64 unk2c8; hkUint64 unk2d0; hkUint64 unk2d8; hkUint64 unk2e0; hkUint64 unk2e8; hkUint64 unk2f0; hkUint64 unk2f8;
    hkUint32 uiFlagsLow : 11;   // 0x300
    hkUint32 bNoCollision : 1;
    hkUint32 uiFlagsHigh : 20;
};

// Q14: the reference's virtual interface up to its 3D accessor (slot 0x458)
class TESObjectREFR
{
public:
    virtual ~TESObjectREFR();
    virtual void GetFormComponentType(); virtual void InitializeDataComponent(); virtual void ClearDataComponent(); virtual void InitComponent(); virtual void vf05(); virtual void vf06(); virtual void InitializeData(); virtual void ClearData(); virtual void Load(); virtual void LoadPartial(); virtual void LoadEdit(); virtual void CreateDuplicateForm(); virtual void AddChange(); virtual void RemoveChange(); virtual void FindInFileFast(); virtual void CheckSaveGame(); virtual void SaveGame(); virtual void LoadGame(); virtual void InitLoadGame(); virtual void FinishLoadGame(); virtual void Revert(); virtual void InitItemImpl(); virtual void GetRevertFile(); virtual void GetDescriptionOwnerFile(); virtual void GetSavedFormType(); virtual void GetFormDetailedString(); virtual void GetKnown(); virtual void GetRandomAnim(); virtual void GetPlayable(); virtual void IsHeadingMarker(); virtual void IsHeadtrackMarker(); virtual void GetDangerous(); virtual void QHasCurrents(); virtual void GetObstacle(); virtual void QIsLODLandObject(); virtual void GetOnLocalMap(); virtual void GetMustUpdate(); virtual void SetOnLocalMap(); virtual void GetIgnoredBySandbox(); virtual void SetDelete(); virtual void SetAltered(); virtual void SaveObjectBound(); virtual void LoadObjectBound(); virtual void SavePreviewTransform(); virtual void LoadPreviewTransform(); virtual void IsBoundObject(); virtual void IsObject(); virtual void IsMagicItem(); virtual void IsWater(); virtual void vf32(); virtual void vf33(); virtual void GetRefCount(); virtual void GetTextForParsedSubTag(); virtual void Copy(); virtual void BelongsInGroup(); virtual void CreateGroupData(); virtual void GetFormEditorIDLength(); virtual void GetFormEditorID(); virtual void SetFormEditorID(); virtual void IsParentForm(); virtual void IsParentFormTree(); virtual void IsFormTypeChild(); virtual void LoopingActivate(); virtual void Activate(); virtual void SetFormID(); virtual void GetObjectTypeName(); virtual void QAvailableInGame(); virtual void GetObjectTemplate(); virtual void GetPreviewTransform(); virtual void GetSoundTagComponent(); virtual void GetFilledSlots(); virtual void GetFilledSlotsImpl(); virtual void GetDesirability(); virtual void Predestroy(); virtual void PreModelLoaderQueueing(); virtual void vf4c(); virtual void vf4d(); virtual void IsTalking(); virtual void ForceEditorLocation(); virtual void Update3DPosition(); virtual void UpdateSoundCallBack(); virtual void SetDialoguewithPlayer(); virtual void AddDynamicIdleCRC(); virtual void GetPreviousDynamicIdleCRCS(); virtual void GetFullLODRef(); virtual void SetFullLODRef(); virtual void GetSequencer(); virtual void QCanUpdateSync(); virtual void GetAllowPromoteToPersistent(); virtual void DoesFloat(); virtual void CheckForCurrentAliasPackage(); virtual void GetCurrentScene(); virtual void SetCurrentScene(); virtual void UpdateInDialogue(); virtual void GetExclusiveBranch(); virtual void SetExclusiveBranch(); virtual void StopCurrentDialogue(); virtual void FadeCurrentDialogue(); virtual void PauseCurrentDialogue(); virtual void ResumeCurrentDialogue(); virtual void SetActorCause(); virtual void GetActorCause(); virtual void GetActorWidthOrRefDiameter(); virtual void GetActorHeightOrRefBound(); virtual void GetStartingAngle(); virtual void GetStartingLocation(); virtual void SetStartingPosition(); virtual void UpdateRefLight(); virtual void RemoveItem(); virtual void AddWornOutfitImpl(); virtual void AddWornItem(); virtual void vf70(); virtual void vf71(); virtual void SetEquipStateLocked(); virtual void SendContainerChangedEvent(); virtual void UnequipArmorFromSlot(); virtual void RemoveAllObjectsWorn(); virtual void PostRemoveWornObject(); virtual void Set3DUpdateFlag(); virtual void ClearAll3DUpdateFlags(); virtual void AdjustItemWeight(); virtual void AddObjecttoContainer(); virtual void GetLookingAtLocation(); virtual void GetMagicCaster(); virtual void GetMagicTarget(); virtual void IsChild(); virtual void GetTemplateActorBase(); virtual void SetTemplateActorBase(); virtual void GetFaceNodeSkinned(); virtual void GetFaceNode(); virtual void ClampToGround(); virtual void DetachHavok(); virtual void InitHavok(); virtual void Load3D(); virtual void Release3DRelatedData(); virtual void Set3D(); virtual void ShouldBackgroundClone(); virtual void IsReadyForAttach();
    virtual NiAVObject* Get3D(bool abFirstPerson) const;   // 0x458
};

class PlayerCamera
{
public:
    NiPoint3 Get3rdPersonRootOffset() const;   // Get3rdPersonRootOffset
};

bhkCharacterController* Actor_GetCharController(const Actor* apActor);   // Actor::GetCharController
NiAVObject* AIProcess_GetHeadNode(AIProcess* apProcess);                // AIProcess::GetTorsoNode
NiPoint3 Get3rdPersonRootOffset(const PlayerCamera* apCamera);           // PlayerCamera::Get3rdPersonRootOffset

extern Actor* pPlayer_2;            // the player
extern PlayerCamera* BSTSingletonSDMBase_pinstanceS_PlayerCamera;     // PlayerCamera::pinstanceS
extern const float fBS2HkScaleSC_CameraCaster;       // fBS2HkScaleSC
extern const float fCameraCasterFadeSittingRadius_uValue_str;       // the torso keep-out radius

namespace CameraCaster
{
    bool KeepOutOfCharacter(Actor* apActor, NiPoint3& arPoint, float afRadius, float afScaleOffset);
}

// src: PC_PDB_2019 0x140823860
bool CameraCaster::KeepOutOfCharacter(Actor* apActor, NiPoint3& arPoint, float afRadius, float afScaleOffset)
{
    bool bResult = false;

    bhkCharacterController* pController = Actor_GetCharController(apActor);
    if (!pController)
    {
        pController = Actor_GetCharController(pPlayer_2);
        if (!pController)
            return bResult;
    }

    if ((bool)pController->bNoCollision && apActor->pCurrentProcess && AIProcess_GetHeadNode(apActor->pCurrentProcess))
    {
        NiPoint3 kDiff = arPoint - AIProcess_GetHeadNode(apActor->pCurrentProcess)->m_kWorld.m_Translate;
        if (kDiff.Dot(kDiff) < fCameraCasterFadeSittingRadius_uValue_str * fCameraCasterFadeSittingRadius_uValue_str)
            bResult = true;
        return bResult;
    }

    hkVector4f controllerPos;
    hkVector4f cameraPos;
    NiTransform localTrans;
    NiAVObject* p3D = apActor ? reinterpret_cast<TESObjectREFR*>(apActor)->Get3D(false) : 0;
    if (p3D)
    {
        NiPoint3 rootOffset = BSTSingletonSDMBase_pinstanceS_PlayerCamera->Get3rdPersonRootOffset();
        f4_copyTrans64(localTrans, p3D->m_kLocal);
        NiPoint3 kRot = localTrans.m_Rotate * rootOffset;
        NiPoint3 kCamera(arPoint.x, arPoint.y, arPoint.z);
        kCamera -= kRot;
        kCamera *= fBS2HkScaleSC_CameraCaster;
        cameraPos(0) = kCamera.x;
        cameraPos(1) = kCamera.y;
        cameraPos(2) = kCamera.z;
    }
    else
    {
        cameraPos(0) = fBS2HkScaleSC_CameraCaster * arPoint.x;
        cameraPos(1) = fBS2HkScaleSC_CameraCaster * arPoint.y;
        cameraPos(2) = fBS2HkScaleSC_CameraCaster * arPoint.z;
    }
    cameraPos(3) = 0.0f;

    pController->GetPositionImpl(controllerPos, false);
    if (pController->GetCharacterProxy())
    {
        __declspec(align(16)) hkUint8 shapeBuffer[0x100];
        hknpSphereShape* pShape = new (shapeBuffer) hknpSphereShape(hkVector4f::getConstant<HK_QUADREAL_0>(), afRadius);
        pShape->setMemorySizeAndFlags(0);

        hkTransformf sphereTransform;
        sphereTransform.getRotation().setIdentity();
        sphereTransform.setTranslation(cameraPos);

        hknpCollisionQueryDispatcher dispatcher;
        hknpCollisionQueryContext queryContext;
        queryContext.m_dispatcher = &dispatcher;

        hknpShapeQueryInfo queryShapeInfo;
        hknpClosestPointsQuery query(*pShape, 0.0f);

        const hknpShape* pTargetShape = pController->GetShape();
        hknpQueryFilterData targetShapeFilterData;
        hkTransformf targetShapeTransf;
        pController->GetTransformImpl(targetShapeTransf);

        hknpShapeQueryInfo targetShapeInfo;
        hknpClosestHitCollector col;
        {
            hkTimeBlock timer("TtGetClosestPoints");

const hknpShapeQueryInfo& q0 = queryShapeInfo;
const hknpShapeQueryInfo& q1 = q0;
const hknpShapeQueryInfo& q2 = q1;
const hknpShapeQueryInfo& q3 = q2;
const hknpShapeQueryInfo& q4 = q3;
            hknpShapeQueryInfo queryInfo(q4, &sphereTransform);
            queryInfo.m_shapeConvexRadius = query.m_shape->m_convexRadius;

const hknpShapeQueryInfo& t0 = targetShapeInfo;
const hknpShapeQueryInfo& t1 = t0;
const hknpShapeQueryInfo& t2 = t1;
const hknpShapeQueryInfo& t3 = t2;
const hknpShapeQueryInfo& t4 = t3;
            hknpShapeQueryInfo targetInfo(t4, &targetShapeTransf);
            targetInfo.m_shapeConvexRadius = pTargetShape->m_convexRadius;

            hkTransformf queryToTarget;
            queryToTarget._setMulInverseMul(targetShapeTransf, sphereTransform);

            hkSimdReal maxDistance;
            maxDistance.setFromFloat(query.m_maxDistance);
            col.m_earlyOutHitFraction.setMin(col.m_earlyOutHitFraction, maxDistance);

            queryContext.m_dispatcher->getClosestPoints(&queryContext, query, queryInfo, pTargetShape,
                targetShapeFilterData, targetInfo, queryToTarget, false, &col);
        }
        bResult = col.m_hasHit;
    }
    return bResult;
}
}   // namespace ns_CameraCaster_KeepOutOfCharacter
#pragma pop_macro("HKVOLATILE_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")

// @f4 0x140827b60  Havok/physics/physics/collide/query/dispatcher/hknpCollisionQueryDispatcher.inl:723
namespace ns_hknpCastShapeFuncs_shapeCastFlipped_hknpCompressedMeshShape_CameraCaster {
// The flipped shape cast for compressed mesh shapes: the unit's shapeCastFlipped template for castShapeFunc over
// hknpCompressedMeshShape (src: PC_PDB_2019 0x14022fcb0). It sits in an anonymous namespace, so it keeps its FUN_ name.
// It casts the target shape against the query shape instead, then flips the hits back for the caller's collectors.

class hknpCollisionFilter;
struct hknpCollisionResult;


// Private stand-ins until include/ has these types.
// src: PDB 1.10.155 (member layout)
struct hknpMaterialIdBaseDiscriminant {};

struct hknpQueryFilterData
{
    hknpMaterialId m_materialId;
    hkPadSpu<unsigned int> m_collisionFilterInfo;
    hkPadSpu<unsigned __int64> m_userData;
};

struct hknpCollisionQuery
{
    hkPadSpu<hknpCollisionFilter*> m_filter;
    hknpQueryFilterData m_filterData;
    unsigned char m_levelOfDetail;
};

struct hknpShapeCastQuery : public hknpCollisionQuery
{
    hkPadSpu<const hknpShape*> m_shape;
    hkcdRay m_ray;
    hkPadSpu<float> m_accuracy;
    hkPadSpu<float> m_startTolerance;
    hkPadSpu<float> m_hitTolerance;
    hkPadSpu<const hknpBody*> m_body;
};

struct hknpShapeQueryInfo
{
    hkPadSpu<const hknpBody*> m_body;
    uint8_t unknown008[0x18];
    hkPadSpu<const hkTransformf*> m_shapeToWorld;
    uint8_t unknown028[0x38];
};


class hknpCollisionQueryCollector : public hkBaseObject
{
public:
    hknpCollisionQueryCollector() : m_hints(0) { m_earlyOutThreshold = hkSimdFloat32::getConstant<HK_QUADREAL_HIGH>(); }
    virtual ~hknpCollisionQueryCollector() {}
    virtual void reset() = 0;
    virtual void addHit(const hknpCollisionResult& hit) = 0;
    virtual bool hasHit() const = 0;
    virtual int getNumHits() const = 0;
    virtual const hknpCollisionResult* getHits() const = 0;

    int m_hints;
    hkSimdFloat32 m_earlyOutThreshold;
};

class hknpFlippedShapeCastQueryCollector : public hknpCollisionQueryCollector
{
public:
    hknpFlippedShapeCastQueryCollector(const hkVector4f& castDirectionWS, hknpCollisionQueryCollector* childCollector)
    {
        m_castDirectionWS = castDirectionWS;
        m_childCollector = childCollector;
        m_hints = m_childCollector->m_hints;
        m_earlyOutThreshold = m_childCollector->m_earlyOutThreshold;
    }
    virtual void reset();
    virtual bool hasHit() const;
    virtual int getNumHits() const;
    virtual const hknpCollisionResult* getHits() const;
    virtual void addHit(const hknpCollisionResult& hit);

    hkVector4f m_castDirectionWS;
    hknpCollisionQueryCollector* m_childCollector;
};

class hknpFlippedGetClosestPointsQueryCollector : public hknpCollisionQueryCollector
{
public:
    hknpFlippedGetClosestPointsQueryCollector(hknpCollisionQueryCollector* childCollector)
    {
        m_childCollector = childCollector;
        m_hints = m_childCollector->m_hints;
        m_earlyOutThreshold = m_childCollector->m_earlyOutThreshold;
    }
    virtual void reset();
    virtual bool hasHit() const;
    virtual int getNumHits() const;
    virtual const hknpCollisionResult* getHits() const;
    virtual void addHit(const hknpCollisionResult& hit);

    hknpCollisionQueryCollector* m_childCollector;
};

// src: Havok 2014.1.0 SDK, Common/Base/Algorithm/Sort/hkSort.h
namespace hkAlgorithm
{
    template <typename T>
    inline void swap(T& x, T& y)
    {
        T t(x);
        x = y;
        y = t;
    }
}

class hknpCompressedMeshShape
{
public:
    static void castShapeImpl(hknpCollisionQueryContext* queryContext, const hknpShapeCastQuery& query,
        const hknpShapeQueryInfo& queryShapeInfo, const hknpShape* targetShape,
        const hknpQueryFilterData& targetShapeFilterData, const hknpShapeQueryInfo& targetShapeInfo,
        bool queryAndTargetSwapped, hknpCollisionQueryCollector* collector, hknpCollisionQueryCollector* startCollector);
};

void hknpCastShapeFuncs_shapeCastFlipped_hknpCompressedMeshShape_CameraCaster(hknpCollisionQueryContext* queryContext, const hknpShapeCastQuery& query,
    const hknpShapeQueryInfo& queryShapeInfo, const hknpShape* targetShape,
    const hknpQueryFilterData& targetShapeFilterData, const hknpShapeQueryInfo& targetShapeInfo,
    const hkTransformf& queryToTarget, bool queryAndTargetSwapped, hknpCollisionQueryCollector* collector,
    hknpCollisionQueryCollector* startCollector)
{
    hkVector4f flippedDirection;
    flippedDirection._setRotatedInverseDir(queryToTarget.getRotation(), query.m_ray.m_direction);
    flippedDirection.setNeg<3>(flippedDirection);

    hknpShapeCastQuery flippedQuery = query;
    flippedQuery.m_filterData = targetShapeFilterData;
    flippedQuery.m_ray.m_direction = flippedDirection;
    flippedQuery.m_shape = targetShape;
    flippedQuery.m_body = targetShapeInfo.m_body;

    hknpQueryFilterData flippedTargetShapeFilterData = query.m_filterData;

    hkAlgorithm::swap(queryContext->m_queryTriangle, queryContext->m_targetTriangle);

    hkVector4f castDirectionWS;
    castDirectionWS.setRotatedDir(targetShapeInfo.m_shapeToWorld->getRotation(), query.m_ray.m_direction);
    hknpFlippedShapeCastQueryCollector flipBackCollector(castDirectionWS, collector);

    if (startCollector)
    {
        hknpFlippedGetClosestPointsQueryCollector flipBackStartCollector(startCollector);
        hknpCompressedMeshShape::castShapeImpl(queryContext, flippedQuery, targetShapeInfo, query.m_shape,
            flippedTargetShapeFilterData, queryShapeInfo, !queryAndTargetSwapped, &flipBackCollector,
            &flipBackStartCollector);
    }
    else
    {
        hknpCompressedMeshShape::castShapeImpl(queryContext, flippedQuery, targetShapeInfo, query.m_shape,
            flippedTargetShapeFilterData, queryShapeInfo, !queryAndTargetSwapped, &flipBackCollector, 0);
    }

    hkAlgorithm::swap(queryContext->m_queryTriangle, queryContext->m_targetTriangle);
}
}   // namespace ns_hknpCastShapeFuncs_shapeCastFlipped_hknpCompressedMeshShape_CameraCaster

// @f4 0x140827d80  Havok/physics/physics/collide/query/dispatcher/hknpCollisionQueryDispatcher.inl:723
namespace ns_hknpCastShapeFuncs_shapeCastFlipped_hknpDynamicCompoundShape_CameraCaster {
class hknpCollisionFilter;
class hknpCollisionQueryDispatcherBase;
class hknpShape;
class hknpShapeKeyMask;
class hknpShapeTagCodec;
class hknpTriangleShape;
struct hknpCollisionResult;

struct hknpCollisionQueryContext
{
    const hknpCollisionQueryDispatcherBase* m_dispatcher;
    const hknpShapeTagCodec* m_shapeTagCodec;
    hknpTriangleShape* m_queryTriangle;
    hknpTriangleShape* m_targetTriangle;
    unsigned int m_externallyAllocatedTriangles;
};


struct hknpQueryFilterData
{
    hknpMaterialId m_materialId;
    hkPadSpu<unsigned int> m_collisionFilterInfo;
    hkPadSpu<hkUint64> m_userData;
};

struct hknpShapeQueryInfo
{
    hkPadSpu<const hknpBody*> m_body;
    hkPadSpu<const hknpShape*> m_rootShape;
    hkPadSpu<const hknpShape*> m_parentShape;
    hkUint32 m_shapeKeyPath;
    hkPadSpu<const hkTransformf*> m_shapeToWorld;
    hkPadSpu<const hknpShapeKeyMask*> m_shapeKeyMask;
    hkPadSpu<float> m_shapeConvexRadius;
    hkPadSpu<unsigned int> m_shapeIsScaled;
    hkPadSpu<unsigned int> m_shapeScaleMode;
    hkVector4f m_shapeScale;
    hkVector4f m_shapeScaleOffset;
};

struct hknpCollisionQuery
{
    hkPadSpu<const hknpCollisionFilter*> m_filter;
    hknpQueryFilterData m_filterData;
    hkPadSpu<hkUint8> m_levelOfDetail;
};


struct hknpShapeCastQuery : hknpCollisionQuery
{
    hkPadSpu<const hknpShape*> m_shape;
    hkcdRay m_ray;
    hkPadSpu<float> m_accuracy;
    hkPadSpu<float> m_startTolerance;
    hkPadSpu<float> m_hitTolerance;
    hkPadSpu<const hknpBody*> m_body;
};

class hknpCollisionQueryCollector
{
public:
    hknpCollisionQueryCollector() : m_hints(0)
    {
        m_earlyOutHitFraction = hkSimdFloat32::getConstant<HK_QUADREAL_HIGH>();
    }

    virtual ~hknpCollisionQueryCollector() {}
    virtual void reset() = 0;
    virtual void addHit(const hknpCollisionResult& hit) = 0;
    virtual bool hasHit() const = 0;
    virtual int getNumHits() const = 0;
    virtual const hknpCollisionResult* getHits() const = 0;

    unsigned int m_hints;
    hkSimdFloat32 m_earlyOutHitFraction;
};

class hknpFlippedShapeCastQueryCollector : public hknpCollisionQueryCollector
{
public:
    hknpFlippedShapeCastQueryCollector(hkVector4fParameter castDirectionWS, hknpCollisionQueryCollector* childCollector)
        : m_castDirectionWS(castDirectionWS), m_childCollector(childCollector)
    {
        m_hints = m_childCollector->m_hints;
        m_earlyOutHitFraction = m_childCollector->m_earlyOutHitFraction;
    }

    virtual void reset();
    virtual void addHit(const hknpCollisionResult& hit);
    virtual bool hasHit() const;
    virtual int getNumHits() const;
    virtual const hknpCollisionResult* getHits() const;

    hkVector4f m_castDirectionWS;
    hknpCollisionQueryCollector* m_childCollector;
};

class hknpFlippedGetClosestPointsQueryCollector : public hknpCollisionQueryCollector
{
public:
    hknpFlippedGetClosestPointsQueryCollector(hknpCollisionQueryCollector* childCollector)
        : m_childCollector(childCollector)
    {
        m_hints = m_childCollector->m_hints;
        m_earlyOutHitFraction = m_childCollector->m_earlyOutHitFraction;
    }

    virtual void reset();
    virtual void addHit(const hknpCollisionResult& hit);
    virtual bool hasHit() const;
    virtual int getNumHits() const;
    virtual const hknpCollisionResult* getHits() const;

    hknpCollisionQueryCollector* m_childCollector;
};

class hknpDynamicCompoundShape
{
public:
    static void castShapeImpl(hknpCollisionQueryContext* queryContext, const hknpShapeCastQuery& query,
        const hknpShapeQueryInfo& queryShapeInfo, const hknpShape* targetShape,
        const hknpQueryFilterData& targetShapeFilterData, const hknpShapeQueryInfo& targetShapeInfo,
        bool queryAndTargetSwapped, hknpCollisionQueryCollector* collector,
        hknpCollisionQueryCollector* startCollector);
};

namespace
{
namespace hknpCastShapeFuncs
{
typedef void (*ShapeCastFunc)(hknpCollisionQueryContext* queryContext, const hknpShapeCastQuery& query,
    const hknpShapeQueryInfo& queryShapeInfo, const hknpShape* targetShape,
    const hknpQueryFilterData& targetShapeFilterData, const hknpShapeQueryInfo& targetShapeInfo,
    const hkTransformf& queryToTarget, bool queryAndTargetSwapped, hknpCollisionQueryCollector* collector,
    hknpCollisionQueryCollector* startCollector);

template <class SHAPE>
void castShapeFunc(hknpCollisionQueryContext* queryContext, const hknpShapeCastQuery& query,
    const hknpShapeQueryInfo& queryShapeInfo, const hknpShape* targetShape,
    const hknpQueryFilterData& targetShapeFilterData, const hknpShapeQueryInfo& targetShapeInfo,
    const hkTransformf& queryToTarget, bool queryAndTargetSwapped, hknpCollisionQueryCollector* collector,
    hknpCollisionQueryCollector* startCollector)
{
    SHAPE::castShapeImpl(queryContext, query, queryShapeInfo, targetShape, targetShapeFilterData, targetShapeInfo,
        queryAndTargetSwapped, collector, startCollector);
}

// src: PC_PDB_2019 0x140827d80
template <ShapeCastFunc FUNC>
void shapeCastFlipped(hknpCollisionQueryContext* queryContext, const hknpShapeCastQuery& query,
    const hknpShapeQueryInfo& queryShapeInfo, const hknpShape* targetShape,
    const hknpQueryFilterData& targetShapeFilterData, const hknpShapeQueryInfo& targetShapeInfo,
    const hkTransformf& queryToTarget, bool queryAndTargetSwapped, hknpCollisionQueryCollector* collector,
    hknpCollisionQueryCollector* startCollector)
{
    hkVector4f flippedDirection;
    flippedDirection._setRotatedInverseDir(queryToTarget.getRotation(), query.m_ray.m_direction);
    hknpShapeCastQuery flippedQuery = query;
    flippedQuery.m_filterData = targetShapeFilterData;
    flippedQuery.m_ray.m_direction.setNeg<3>(flippedDirection);
    flippedQuery.m_shape = targetShape;
    flippedQuery.m_body = targetShapeInfo.m_body;
    hknpQueryFilterData flippedTargetShapeFilterData = query.m_filterData;
    hkMath::swap(queryContext->m_queryTriangle, queryContext->m_targetTriangle);
    hkVector4f castDirectionWS;
    castDirectionWS.setRotatedDir(targetShapeInfo.m_shapeToWorld->getRotation(), query.m_ray.m_direction);
    hknpFlippedShapeCastQueryCollector flipBackCollector(castDirectionWS, collector);
    if (startCollector)
    {
        hknpFlippedGetClosestPointsQueryCollector flipBackStartCollector(startCollector);
        FUNC(queryContext, flippedQuery, targetShapeInfo, query.m_shape, flippedTargetShapeFilterData, queryShapeInfo,
            queryToTarget, !queryAndTargetSwapped, &flipBackCollector, &flipBackStartCollector);
    }
    else
    {
        FUNC(queryContext, flippedQuery, targetShapeInfo, query.m_shape, flippedTargetShapeFilterData, queryShapeInfo,
            queryToTarget, !queryAndTargetSwapped, &flipBackCollector, nullptr);
    }
    hkMath::swap(queryContext->m_queryTriangle, queryContext->m_targetTriangle);
}

template void shapeCastFlipped<&castShapeFunc<hknpDynamicCompoundShape> >(hknpCollisionQueryContext*,
    const hknpShapeCastQuery&, const hknpShapeQueryInfo&, const hknpShape*, const hknpQueryFilterData&,
    const hknpShapeQueryInfo&, const hkTransformf&, bool, hknpCollisionQueryCollector*,
    hknpCollisionQueryCollector*);
}
}
}   // namespace ns_hknpCastShapeFuncs_shapeCastFlipped_hknpDynamicCompoundShape_CameraCaster

// @f4 0x140827fa0  Havok/physics/physics/collide/query/dispatcher/hknpCollisionQueryDispatcher.inl:723
namespace ns_hknpCastShapeFuncs_shapeCastFlipped_hknpExternMeshShape_CameraCaster {
class hknpCollisionFilter;
class hknpCollisionQueryDispatcherBase;
class hknpShape;
class hknpShapeKeyMask;
class hknpShapeTagCodec;
class hknpTriangleShape;
struct hknpCollisionResult;

struct hknpCollisionQueryContext
{
    const hknpCollisionQueryDispatcherBase* m_dispatcher;
    const hknpShapeTagCodec* m_shapeTagCodec;
    hknpTriangleShape* m_queryTriangle;
    hknpTriangleShape* m_targetTriangle;
    unsigned int m_externallyAllocatedTriangles;
};


struct hknpQueryFilterData
{
    hknpMaterialId m_materialId;
    hkPadSpu<unsigned int> m_collisionFilterInfo;
    hkPadSpu<hkUint64> m_userData;
};

struct hknpShapeQueryInfo
{
    hkPadSpu<const hknpBody*> m_body;
    hkPadSpu<const hknpShape*> m_rootShape;
    hkPadSpu<const hknpShape*> m_parentShape;
    hkUint32 m_shapeKeyPath;
    hkPadSpu<const hkTransformf*> m_shapeToWorld;
    hkPadSpu<const hknpShapeKeyMask*> m_shapeKeyMask;
    hkPadSpu<float> m_shapeConvexRadius;
    hkPadSpu<unsigned int> m_shapeIsScaled;
    hkPadSpu<unsigned int> m_shapeScaleMode;
    hkVector4f m_shapeScale;
    hkVector4f m_shapeScaleOffset;
};

struct hknpCollisionQuery
{
    hkPadSpu<const hknpCollisionFilter*> m_filter;
    hknpQueryFilterData m_filterData;
    hkPadSpu<hkUint8> m_levelOfDetail;
};


struct hknpShapeCastQuery : hknpCollisionQuery
{
    hkPadSpu<const hknpShape*> m_shape;
    hkcdRay m_ray;
    hkPadSpu<float> m_accuracy;
    hkPadSpu<float> m_startTolerance;
    hkPadSpu<float> m_hitTolerance;
    hkPadSpu<const hknpBody*> m_body;
};

class hknpCollisionQueryCollector
{
public:
    hknpCollisionQueryCollector() : m_hints(0)
    {
        m_earlyOutHitFraction = hkSimdFloat32::getConstant<HK_QUADREAL_HIGH>();
    }

    virtual ~hknpCollisionQueryCollector() {}
    virtual void reset() = 0;
    virtual void addHit(const hknpCollisionResult& hit) = 0;
    virtual bool hasHit() const = 0;
    virtual int getNumHits() const = 0;
    virtual const hknpCollisionResult* getHits() const = 0;

    unsigned int m_hints;
    hkSimdFloat32 m_earlyOutHitFraction;
};

class hknpFlippedShapeCastQueryCollector : public hknpCollisionQueryCollector
{
public:
    hknpFlippedShapeCastQueryCollector(hkVector4fParameter castDirectionWS, hknpCollisionQueryCollector* childCollector)
        : m_castDirectionWS(castDirectionWS), m_childCollector(childCollector)
    {
        m_hints = m_childCollector->m_hints;
        m_earlyOutHitFraction = m_childCollector->m_earlyOutHitFraction;
    }

    virtual void reset();
    virtual void addHit(const hknpCollisionResult& hit);
    virtual bool hasHit() const;
    virtual int getNumHits() const;
    virtual const hknpCollisionResult* getHits() const;

    hkVector4f m_castDirectionWS;
    hknpCollisionQueryCollector* m_childCollector;
};

class hknpFlippedGetClosestPointsQueryCollector : public hknpCollisionQueryCollector
{
public:
    hknpFlippedGetClosestPointsQueryCollector(hknpCollisionQueryCollector* childCollector)
        : m_childCollector(childCollector)
    {
        m_hints = m_childCollector->m_hints;
        m_earlyOutHitFraction = m_childCollector->m_earlyOutHitFraction;
    }

    virtual void reset();
    virtual void addHit(const hknpCollisionResult& hit);
    virtual bool hasHit() const;
    virtual int getNumHits() const;
    virtual const hknpCollisionResult* getHits() const;

    hknpCollisionQueryCollector* m_childCollector;
};

class hknpExternMeshShape
{
public:
    static void castShapeImpl(hknpCollisionQueryContext* queryContext, const hknpShapeCastQuery& query,
        const hknpShapeQueryInfo& queryShapeInfo, const hknpShape* targetShape,
        const hknpQueryFilterData& targetShapeFilterData, const hknpShapeQueryInfo& targetShapeInfo,
        bool queryAndTargetSwapped, hknpCollisionQueryCollector* collector,
        hknpCollisionQueryCollector* startCollector);
};

namespace
{
namespace hknpCastShapeFuncs
{
typedef void (*ShapeCastFunc)(hknpCollisionQueryContext* queryContext, const hknpShapeCastQuery& query,
    const hknpShapeQueryInfo& queryShapeInfo, const hknpShape* targetShape,
    const hknpQueryFilterData& targetShapeFilterData, const hknpShapeQueryInfo& targetShapeInfo,
    const hkTransformf& queryToTarget, bool queryAndTargetSwapped, hknpCollisionQueryCollector* collector,
    hknpCollisionQueryCollector* startCollector);

template <class SHAPE>
void castShapeFunc(hknpCollisionQueryContext* queryContext, const hknpShapeCastQuery& query,
    const hknpShapeQueryInfo& queryShapeInfo, const hknpShape* targetShape,
    const hknpQueryFilterData& targetShapeFilterData, const hknpShapeQueryInfo& targetShapeInfo,
    const hkTransformf& queryToTarget, bool queryAndTargetSwapped, hknpCollisionQueryCollector* collector,
    hknpCollisionQueryCollector* startCollector)
{
    SHAPE::castShapeImpl(queryContext, query, queryShapeInfo, targetShape, targetShapeFilterData, targetShapeInfo,
        queryAndTargetSwapped, collector, startCollector);
}

// src: PC_PDB_2019 0x140827fa0
template <ShapeCastFunc FUNC>
void shapeCastFlipped(hknpCollisionQueryContext* queryContext, const hknpShapeCastQuery& query,
    const hknpShapeQueryInfo& queryShapeInfo, const hknpShape* targetShape,
    const hknpQueryFilterData& targetShapeFilterData, const hknpShapeQueryInfo& targetShapeInfo,
    const hkTransformf& queryToTarget, bool queryAndTargetSwapped, hknpCollisionQueryCollector* collector,
    hknpCollisionQueryCollector* startCollector)
{
    hkVector4f flippedDirection;
    flippedDirection._setRotatedInverseDir(queryToTarget.getRotation(), query.m_ray.m_direction);
    hknpShapeCastQuery flippedQuery = query;
    flippedQuery.m_filterData = targetShapeFilterData;
    flippedQuery.m_ray.m_direction.setNeg<3>(flippedDirection);
    flippedQuery.m_shape = targetShape;
    flippedQuery.m_body = targetShapeInfo.m_body;
    hknpQueryFilterData flippedTargetShapeFilterData = query.m_filterData;
    hkMath::swap(queryContext->m_queryTriangle, queryContext->m_targetTriangle);
    hkVector4f castDirectionWS;
    castDirectionWS.setRotatedDir(targetShapeInfo.m_shapeToWorld->getRotation(), query.m_ray.m_direction);
    hknpFlippedShapeCastQueryCollector flipBackCollector(castDirectionWS, collector);
    if (startCollector)
    {
        hknpFlippedGetClosestPointsQueryCollector flipBackStartCollector(startCollector);
        FUNC(queryContext, flippedQuery, targetShapeInfo, query.m_shape, flippedTargetShapeFilterData, queryShapeInfo,
            queryToTarget, !queryAndTargetSwapped, &flipBackCollector, &flipBackStartCollector);
    }
    else
    {
        FUNC(queryContext, flippedQuery, targetShapeInfo, query.m_shape, flippedTargetShapeFilterData, queryShapeInfo,
            queryToTarget, !queryAndTargetSwapped, &flipBackCollector, nullptr);
    }
    hkMath::swap(queryContext->m_queryTriangle, queryContext->m_targetTriangle);
}

template void shapeCastFlipped<&castShapeFunc<hknpExternMeshShape> >(hknpCollisionQueryContext*,
    const hknpShapeCastQuery&, const hknpShapeQueryInfo&, const hknpShape*, const hknpQueryFilterData&,
    const hknpShapeQueryInfo&, const hkTransformf&, bool, hknpCollisionQueryCollector*,
    hknpCollisionQueryCollector*);
}
}
}   // namespace ns_hknpCastShapeFuncs_shapeCastFlipped_hknpExternMeshShape_CameraCaster

// @f4 0x1408281c0  Havok/physics/physics/collide/query/dispatcher/hknpCollisionQueryDispatcher.inl:723
namespace ns_hknpCastShapeFuncs_shapeCastFlipped_hknpHeightFieldShape_CameraCaster {
class hknpCollisionFilter;
class hknpCollisionQueryDispatcherBase;
class hknpShape;
class hknpShapeKeyMask;
class hknpShapeTagCodec;
class hknpTriangleShape;
struct hknpCollisionResult;

struct hknpCollisionQueryContext
{
    const hknpCollisionQueryDispatcherBase* m_dispatcher;
    const hknpShapeTagCodec* m_shapeTagCodec;
    hknpTriangleShape* m_queryTriangle;
    hknpTriangleShape* m_targetTriangle;
    unsigned int m_externallyAllocatedTriangles;
};


struct hknpQueryFilterData
{
    hknpMaterialId m_materialId;
    hkPadSpu<unsigned int> m_collisionFilterInfo;
    hkPadSpu<hkUint64> m_userData;
};

struct hknpShapeQueryInfo
{
    hkPadSpu<const hknpBody*> m_body;
    hkPadSpu<const hknpShape*> m_rootShape;
    hkPadSpu<const hknpShape*> m_parentShape;
    hkUint32 m_shapeKeyPath;
    hkPadSpu<const hkTransformf*> m_shapeToWorld;
    hkPadSpu<const hknpShapeKeyMask*> m_shapeKeyMask;
    hkPadSpu<float> m_shapeConvexRadius;
    hkPadSpu<unsigned int> m_shapeIsScaled;
    hkPadSpu<unsigned int> m_shapeScaleMode;
    hkVector4f m_shapeScale;
    hkVector4f m_shapeScaleOffset;
};

struct hknpCollisionQuery
{
    hkPadSpu<const hknpCollisionFilter*> m_filter;
    hknpQueryFilterData m_filterData;
    hkPadSpu<hkUint8> m_levelOfDetail;
};


struct hknpShapeCastQuery : hknpCollisionQuery
{
    hkPadSpu<const hknpShape*> m_shape;
    hkcdRay m_ray;
    hkPadSpu<float> m_accuracy;
    hkPadSpu<float> m_startTolerance;
    hkPadSpu<float> m_hitTolerance;
    hkPadSpu<const hknpBody*> m_body;
};

class hknpCollisionQueryCollector
{
public:
    hknpCollisionQueryCollector() : m_hints(0)
    {
        m_earlyOutHitFraction = hkSimdFloat32::getConstant<HK_QUADREAL_HIGH>();
    }

    virtual ~hknpCollisionQueryCollector() {}
    virtual void reset() = 0;
    virtual void addHit(const hknpCollisionResult& hit) = 0;
    virtual bool hasHit() const = 0;
    virtual int getNumHits() const = 0;
    virtual const hknpCollisionResult* getHits() const = 0;

    unsigned int m_hints;
    hkSimdFloat32 m_earlyOutHitFraction;
};

class hknpFlippedShapeCastQueryCollector : public hknpCollisionQueryCollector
{
public:
    hknpFlippedShapeCastQueryCollector(hkVector4fParameter castDirectionWS, hknpCollisionQueryCollector* childCollector)
        : m_castDirectionWS(castDirectionWS), m_childCollector(childCollector)
    {
        m_hints = m_childCollector->m_hints;
        m_earlyOutHitFraction = m_childCollector->m_earlyOutHitFraction;
    }

    virtual void reset();
    virtual void addHit(const hknpCollisionResult& hit);
    virtual bool hasHit() const;
    virtual int getNumHits() const;
    virtual const hknpCollisionResult* getHits() const;

    hkVector4f m_castDirectionWS;
    hknpCollisionQueryCollector* m_childCollector;
};

class hknpFlippedGetClosestPointsQueryCollector : public hknpCollisionQueryCollector
{
public:
    hknpFlippedGetClosestPointsQueryCollector(hknpCollisionQueryCollector* childCollector)
        : m_childCollector(childCollector)
    {
        m_hints = m_childCollector->m_hints;
        m_earlyOutHitFraction = m_childCollector->m_earlyOutHitFraction;
    }

    virtual void reset();
    virtual void addHit(const hknpCollisionResult& hit);
    virtual bool hasHit() const;
    virtual int getNumHits() const;
    virtual const hknpCollisionResult* getHits() const;

    hknpCollisionQueryCollector* m_childCollector;
};

class hknpHeightFieldShape
{
public:
    static void castShapeImpl(hknpCollisionQueryContext* queryContext, const hknpShapeCastQuery& query,
        const hknpShapeQueryInfo& queryShapeInfo, const hknpShape* targetShape,
        const hknpQueryFilterData& targetShapeFilterData, const hknpShapeQueryInfo& targetShapeInfo,
        bool queryAndTargetSwapped, hknpCollisionQueryCollector* collector,
        hknpCollisionQueryCollector* startCollector);
};

namespace
{
namespace hknpCastShapeFuncs
{
typedef void (*ShapeCastFunc)(hknpCollisionQueryContext* queryContext, const hknpShapeCastQuery& query,
    const hknpShapeQueryInfo& queryShapeInfo, const hknpShape* targetShape,
    const hknpQueryFilterData& targetShapeFilterData, const hknpShapeQueryInfo& targetShapeInfo,
    const hkTransformf& queryToTarget, bool queryAndTargetSwapped, hknpCollisionQueryCollector* collector,
    hknpCollisionQueryCollector* startCollector);

template <class SHAPE>
void castShapeFunc(hknpCollisionQueryContext* queryContext, const hknpShapeCastQuery& query,
    const hknpShapeQueryInfo& queryShapeInfo, const hknpShape* targetShape,
    const hknpQueryFilterData& targetShapeFilterData, const hknpShapeQueryInfo& targetShapeInfo,
    const hkTransformf& queryToTarget, bool queryAndTargetSwapped, hknpCollisionQueryCollector* collector,
    hknpCollisionQueryCollector* startCollector)
{
    SHAPE::castShapeImpl(queryContext, query, queryShapeInfo, targetShape, targetShapeFilterData, targetShapeInfo,
        queryAndTargetSwapped, collector, startCollector);
}

// src: PC_PDB_2019 0x1408281c0
template <ShapeCastFunc FUNC>
void shapeCastFlipped(hknpCollisionQueryContext* queryContext, const hknpShapeCastQuery& query,
    const hknpShapeQueryInfo& queryShapeInfo, const hknpShape* targetShape,
    const hknpQueryFilterData& targetShapeFilterData, const hknpShapeQueryInfo& targetShapeInfo,
    const hkTransformf& queryToTarget, bool queryAndTargetSwapped, hknpCollisionQueryCollector* collector,
    hknpCollisionQueryCollector* startCollector)
{
    hkVector4f flippedDirection;
    flippedDirection._setRotatedInverseDir(queryToTarget.getRotation(), query.m_ray.m_direction);
    hknpShapeCastQuery flippedQuery = query;
    flippedQuery.m_filterData = targetShapeFilterData;
    flippedQuery.m_ray.m_direction.setNeg<3>(flippedDirection);
    flippedQuery.m_shape = targetShape;
    flippedQuery.m_body = targetShapeInfo.m_body;
    hknpQueryFilterData flippedTargetShapeFilterData = query.m_filterData;
    hkMath::swap(queryContext->m_queryTriangle, queryContext->m_targetTriangle);
    hkVector4f castDirectionWS;
    castDirectionWS.setRotatedDir(targetShapeInfo.m_shapeToWorld->getRotation(), query.m_ray.m_direction);
    hknpFlippedShapeCastQueryCollector flipBackCollector(castDirectionWS, collector);
    if (startCollector)
    {
        hknpFlippedGetClosestPointsQueryCollector flipBackStartCollector(startCollector);
        FUNC(queryContext, flippedQuery, targetShapeInfo, query.m_shape, flippedTargetShapeFilterData, queryShapeInfo,
            queryToTarget, !queryAndTargetSwapped, &flipBackCollector, &flipBackStartCollector);
    }
    else
    {
        FUNC(queryContext, flippedQuery, targetShapeInfo, query.m_shape, flippedTargetShapeFilterData, queryShapeInfo,
            queryToTarget, !queryAndTargetSwapped, &flipBackCollector, nullptr);
    }
    hkMath::swap(queryContext->m_queryTriangle, queryContext->m_targetTriangle);
}

template void shapeCastFlipped<&castShapeFunc<hknpHeightFieldShape> >(hknpCollisionQueryContext*,
    const hknpShapeCastQuery&, const hknpShapeQueryInfo&, const hknpShape*, const hknpQueryFilterData&,
    const hknpShapeQueryInfo&, const hkTransformf&, bool, hknpCollisionQueryCollector*,
    hknpCollisionQueryCollector*);
}
}
}   // namespace ns_hknpCastShapeFuncs_shapeCastFlipped_hknpHeightFieldShape_CameraCaster

// @f4 0x1408283e0  Havok/physics/physics/collide/query/dispatcher/hknpCollisionQueryDispatcher.inl:723
namespace ns_hknpCastShapeFuncs_shapeCastFlipped_hknpStaticCompoundShape_CameraCaster {
class hknpCollisionFilter;
class hknpCollisionQueryDispatcherBase;
class hknpShape;
class hknpShapeKeyMask;
class hknpShapeTagCodec;
class hknpTriangleShape;
struct hknpCollisionResult;

struct hknpCollisionQueryContext
{
    const hknpCollisionQueryDispatcherBase* m_dispatcher;
    const hknpShapeTagCodec* m_shapeTagCodec;
    hknpTriangleShape* m_queryTriangle;
    hknpTriangleShape* m_targetTriangle;
    unsigned int m_externallyAllocatedTriangles;
};


struct hknpQueryFilterData
{
    hknpMaterialId m_materialId;
    hkPadSpu<unsigned int> m_collisionFilterInfo;
    hkPadSpu<hkUint64> m_userData;
};

struct hknpShapeQueryInfo
{
    hkPadSpu<const hknpBody*> m_body;
    hkPadSpu<const hknpShape*> m_rootShape;
    hkPadSpu<const hknpShape*> m_parentShape;
    hkUint32 m_shapeKeyPath;
    hkPadSpu<const hkTransformf*> m_shapeToWorld;
    hkPadSpu<const hknpShapeKeyMask*> m_shapeKeyMask;
    hkPadSpu<float> m_shapeConvexRadius;
    hkPadSpu<unsigned int> m_shapeIsScaled;
    hkPadSpu<unsigned int> m_shapeScaleMode;
    hkVector4f m_shapeScale;
    hkVector4f m_shapeScaleOffset;
};

struct hknpCollisionQuery
{
    hkPadSpu<const hknpCollisionFilter*> m_filter;
    hknpQueryFilterData m_filterData;
    hkPadSpu<hkUint8> m_levelOfDetail;
};


struct hknpShapeCastQuery : hknpCollisionQuery
{
    hkPadSpu<const hknpShape*> m_shape;
    hkcdRay m_ray;
    hkPadSpu<float> m_accuracy;
    hkPadSpu<float> m_startTolerance;
    hkPadSpu<float> m_hitTolerance;
    hkPadSpu<const hknpBody*> m_body;
};

class hknpCollisionQueryCollector
{
public:
    hknpCollisionQueryCollector() : m_hints(0)
    {
        m_earlyOutHitFraction = hkSimdFloat32::getConstant<HK_QUADREAL_HIGH>();
    }

    virtual ~hknpCollisionQueryCollector() {}
    virtual void reset() = 0;
    virtual void addHit(const hknpCollisionResult& hit) = 0;
    virtual bool hasHit() const = 0;
    virtual int getNumHits() const = 0;
    virtual const hknpCollisionResult* getHits() const = 0;

    unsigned int m_hints;
    hkSimdFloat32 m_earlyOutHitFraction;
};

class hknpFlippedShapeCastQueryCollector : public hknpCollisionQueryCollector
{
public:
    hknpFlippedShapeCastQueryCollector(hkVector4fParameter castDirectionWS, hknpCollisionQueryCollector* childCollector)
        : m_castDirectionWS(castDirectionWS), m_childCollector(childCollector)
    {
        m_hints = m_childCollector->m_hints;
        m_earlyOutHitFraction = m_childCollector->m_earlyOutHitFraction;
    }

    virtual void reset();
    virtual void addHit(const hknpCollisionResult& hit);
    virtual bool hasHit() const;
    virtual int getNumHits() const;
    virtual const hknpCollisionResult* getHits() const;

    hkVector4f m_castDirectionWS;
    hknpCollisionQueryCollector* m_childCollector;
};

class hknpFlippedGetClosestPointsQueryCollector : public hknpCollisionQueryCollector
{
public:
    hknpFlippedGetClosestPointsQueryCollector(hknpCollisionQueryCollector* childCollector)
        : m_childCollector(childCollector)
    {
        m_hints = m_childCollector->m_hints;
        m_earlyOutHitFraction = m_childCollector->m_earlyOutHitFraction;
    }

    virtual void reset();
    virtual void addHit(const hknpCollisionResult& hit);
    virtual bool hasHit() const;
    virtual int getNumHits() const;
    virtual const hknpCollisionResult* getHits() const;

    hknpCollisionQueryCollector* m_childCollector;
};

class hknpStaticCompoundShape
{
public:
    static void castShapeImpl(hknpCollisionQueryContext* queryContext, const hknpShapeCastQuery& query,
        const hknpShapeQueryInfo& queryShapeInfo, const hknpShape* targetShape,
        const hknpQueryFilterData& targetShapeFilterData, const hknpShapeQueryInfo& targetShapeInfo,
        bool queryAndTargetSwapped, hknpCollisionQueryCollector* collector,
        hknpCollisionQueryCollector* startCollector);
};

namespace
{
namespace hknpCastShapeFuncs
{
typedef void (*ShapeCastFunc)(hknpCollisionQueryContext* queryContext, const hknpShapeCastQuery& query,
    const hknpShapeQueryInfo& queryShapeInfo, const hknpShape* targetShape,
    const hknpQueryFilterData& targetShapeFilterData, const hknpShapeQueryInfo& targetShapeInfo,
    const hkTransformf& queryToTarget, bool queryAndTargetSwapped, hknpCollisionQueryCollector* collector,
    hknpCollisionQueryCollector* startCollector);

template <class SHAPE>
void castShapeFunc(hknpCollisionQueryContext* queryContext, const hknpShapeCastQuery& query,
    const hknpShapeQueryInfo& queryShapeInfo, const hknpShape* targetShape,
    const hknpQueryFilterData& targetShapeFilterData, const hknpShapeQueryInfo& targetShapeInfo,
    const hkTransformf& queryToTarget, bool queryAndTargetSwapped, hknpCollisionQueryCollector* collector,
    hknpCollisionQueryCollector* startCollector)
{
    SHAPE::castShapeImpl(queryContext, query, queryShapeInfo, targetShape, targetShapeFilterData, targetShapeInfo,
        queryAndTargetSwapped, collector, startCollector);
}

// src: PC_PDB_2019 0x1408283e0
template <ShapeCastFunc FUNC>
void shapeCastFlipped(hknpCollisionQueryContext* queryContext, const hknpShapeCastQuery& query,
    const hknpShapeQueryInfo& queryShapeInfo, const hknpShape* targetShape,
    const hknpQueryFilterData& targetShapeFilterData, const hknpShapeQueryInfo& targetShapeInfo,
    const hkTransformf& queryToTarget, bool queryAndTargetSwapped, hknpCollisionQueryCollector* collector,
    hknpCollisionQueryCollector* startCollector)
{
    hkVector4f flippedDirection;
    flippedDirection._setRotatedInverseDir(queryToTarget.getRotation(), query.m_ray.m_direction);
    hknpShapeCastQuery flippedQuery = query;
    flippedQuery.m_filterData = targetShapeFilterData;
    flippedQuery.m_ray.m_direction.setNeg<3>(flippedDirection);
    flippedQuery.m_shape = targetShape;
    flippedQuery.m_body = targetShapeInfo.m_body;
    hknpQueryFilterData flippedTargetShapeFilterData = query.m_filterData;
    hkMath::swap(queryContext->m_queryTriangle, queryContext->m_targetTriangle);
    hkVector4f castDirectionWS;
    castDirectionWS.setRotatedDir(targetShapeInfo.m_shapeToWorld->getRotation(), query.m_ray.m_direction);
    hknpFlippedShapeCastQueryCollector flipBackCollector(castDirectionWS, collector);
    if (startCollector)
    {
        hknpFlippedGetClosestPointsQueryCollector flipBackStartCollector(startCollector);
        FUNC(queryContext, flippedQuery, targetShapeInfo, query.m_shape, flippedTargetShapeFilterData, queryShapeInfo,
            queryToTarget, !queryAndTargetSwapped, &flipBackCollector, &flipBackStartCollector);
    }
    else
    {
        FUNC(queryContext, flippedQuery, targetShapeInfo, query.m_shape, flippedTargetShapeFilterData, queryShapeInfo,
            queryToTarget, !queryAndTargetSwapped, &flipBackCollector, nullptr);
    }
    hkMath::swap(queryContext->m_queryTriangle, queryContext->m_targetTriangle);
}

template void shapeCastFlipped<&castShapeFunc<hknpStaticCompoundShape> >(hknpCollisionQueryContext*,
    const hknpShapeCastQuery&, const hknpShapeQueryInfo&, const hknpShape*, const hknpQueryFilterData&,
    const hknpShapeQueryInfo&, const hkTransformf&, bool, hknpCollisionQueryCollector*,
    hknpCollisionQueryCollector*);
}
}
}   // namespace ns_hknpCastShapeFuncs_shapeCastFlipped_hknpStaticCompoundShape_CameraCaster

// @f4 0x14082c130  bshavok/bhkCharacterController.h:649
// src: PC_PDB_2019 0x14082c130


class bhkCharacterController
{
public:
    char m_pad00[0x354];
    int eShapeType;                       // 0x354
    int eSizedShapeType;                  // 0x358
    hkRefPtr<hknpShape> spShapes[2];      // 0x360

    hknpShape* GetShape() const;
};

hknpShape* bhkCharacterController::GetShape() const
{
    return eShapeType < 2 ? spShapes[eShapeType] : hkRefPtr<hknpShape>(0);
}

// @f4 0x142bc2c60
// src: PC_PDB_2019 0x142a6ccc0: fActorFadeOutBoundMax. One definition, two functions: its dynamic initializer 0x142a6ccc0 and its atexit
// destructor 0x142bc2c60.
SettingT<INISettingCollection> fActorFadeOutBoundMax("fActorFadeOutBoundMax:Camera", 100.0f);

// @f4 0x142bc2ca0
// src: PC_PDB_2019 0x142a6cd30: fActorFadeOutLimit_G. One definition, two functions: its dynamic initializer 0x142a6cd30 and its atexit
// destructor 0x142bc2ca0.
SettingT<INISettingCollection> fActorFadeOutLimit_G("fActorFadeOutLimit:Camera", 30.0f);

// @f4 0x142bc2ce0
// src: PC_PDB_2019 0x142a6cdc0: fCameraCasterFadeSittingRadius. One definition, two functions: its dynamic initializer 0x142a6cdc0 and its atexit
// destructor 0x142bc2ce0.
SettingT<INISettingCollection> fCameraCasterFadeSittingRadius("fCameraCasterFadeSittingRadius:HAVOK", 45.0f);

// @f4 0x142bc2d20
// src: PC_PDB_2019 0x142a6ce30: fCameraCollisionRigCastLength. One definition, two functions: its dynamic initializer 0x142a6ce30 and its atexit
// destructor 0x142bc2d20.
SettingT<INISettingCollection> fCameraCollisionRigCastLength("fCameraCollisionRigCastLength:Camera", 150.0f);

// @f4 0x142bc2d60
// src: PC_PDB_2019 0x142a6cea0: fCameraCollisionRigSphereRadius. One definition, two functions: its dynamic initializer 0x142a6cea0 and its atexit
// destructor 0x142bc2d60.
SettingT<INISettingCollection> fCameraCollisionRigSphereRadius("fCameraCollisionRigSphereRadius:Camera", 12.0f);

// @f4 0x142bc2da0
// src: PC_PDB_2019 0x142a6cf10: fCameraCollisionRigSpring. One definition, two functions: its dynamic initializer 0x142a6cf10 and its atexit
// destructor 0x142bc2da0.
SettingT<INISettingCollection> fCameraCollisionRigSpring("fCameraCollisionRigSpring:Camera", 30.0f);
