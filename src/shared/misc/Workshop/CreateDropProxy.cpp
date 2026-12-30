#define HKVOLATILE_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#include "f4_common.h"

#include "hkPlanarPrelude.h"
#include "hkcdRay.h"
#include "BSTArray.h"
#include "BSScrapArray.h"
#include "BSTArray_inst.h"
#include <float.h>
#include <new>
#include "shared/BSTObjectArenaScrapAllocBase.h"
#include "types/hkRefCountedProperties.h"
#include "types/bhkNPCollisionObject.h"
#include "types/ScrapHeap.h"
#include "types/BSTObjectArenaScrapAlloc.h"

// Local declarations of the engine and hknp types the drop proxy touches (incomplete layouts inferred from their uses).
class hknpBody;
class hknpCollisionFilter;
class hknpShapeKeyMask;
class hknpCollisionQueryDispatcherBase;
struct hknpShapeCastQuery;
struct hknpClosestPointsQuery;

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
    virtual void getType() const;
    virtual void calcSize() const;
    virtual void calcAabb(const hkTransformf& transform, hkAabb& aabbOut) const;   // 0x30

    hkUint16 m_flags;
    hkUint8 m_numShapeKeyBits;
    hkUint8 m_dispatchType;
    hkReal m_convexRadius;
    hkUint64 m_userData;
    hkRefCountedProperties* m_properties;
    void* m_unk28;
};

class hknpSphereShape : public hknpShape
{
public:
    static hknpSphereShape* createSphereShape(const hkVector4f& center, hkReal radius);
};

struct hknpShapeInstance
{
    __forceinline void* __cdecl operator new(hk_size_t nbytes) { return hkMemoryRouter::getInstance().heap().blockAlloc(sizeof(hknpShapeInstance)); }
    __forceinline void __cdecl operator delete(void* p, hk_size_t nbytes) { if (p) { hkMemoryRouter::getInstance().heap().blockFree(p, sizeof(hknpShapeInstance)); } }
    __forceinline void* __cdecl operator new(hk_size_t n, void* p) { return p; }
    __forceinline void __cdecl operator delete(void*, void*) {}

    hknpShapeInstance() : m_transform(hkTransformf::getIdentity()), m_scale(hkVector4f::getConstant<HK_QUADREAL_1>())
    {
        m_shapeTag = 0xffffffffu;
        m_transform.getColumn(0).setInt24W(0x3f000040);
        hkString::memSet(m_padding, 0, 0x1e);
    }

    void setShape(const hknpShape* shape);
    void setTransform(const hkTransformf& transform);
    const hkTransformf& getTransform() const { return m_transform; }

    hkTransformf m_transform;              // 0x00
    hkVector4f m_scale;                    // 0x40
    hkRefPtr<const hknpShape> m_shape;     // 0x50
    unsigned int m_shapeTag;               // 0x58
    unsigned char m_padding[0x24];         // 0x5c
};

// Q14: hknpShapeInstance's scalar deleting destructor. The two destruction
// loops call the external entry with zero, leaving storage to the allocator.
// src: GOG 1.10.163 0x14023e480 (checks flag bit 0 before releasing storage).
void* hknpShapeInstance_scalar_deleting_dtor(hknpShapeInstance* instance, unsigned int flags);

template <>
inline void hkArrayUtil::destruct<hknpShapeInstance>(hknpShapeInstance* items, int count, hkTrait::TypeIsClass)
{
    for (int i = count - 1; i >= 0; --i)
        hknpShapeInstance_scalar_deleting_dtor(items + i, 0);
}

struct hknpShapeInstanceIdDiscriminant;

struct hknpCompoundShapeCinfo
{
    hknpCompoundShapeCinfo();

    const hknpShapeInstance* m_instances;  // 0x00
    int m_numInstances;                    // 0x08
    int m_instanceCapacity;                // 0x0c
    bool m_isMutable;                      // 0x10
    const void* m_massConfig;              // 0x18
    hkUint64 m_unk20;                      // 0x20
};

class hknpDynamicCompoundShape : public hknpShape
{
public:
    __forceinline void* __cdecl operator new(hk_size_t nbytes) { return hkMemoryRouter::getInstance().heap().blockAlloc(sizeof(hknpDynamicCompoundShape)); }
    __forceinline void __cdecl operator delete(void* p, hk_size_t nbytes) { if (p) { hkMemoryRouter::getInstance().heap().blockFree(p, sizeof(hknpDynamicCompoundShape)); } }

    hknpDynamicCompoundShape(const hknpCompoundShapeCinfo& cinfo);
    void addInstances(const hknpShapeInstance* instances, int numInstances, hkHandle<hkInt16, 0x7fff, hknpShapeInstanceIdDiscriminant>* instanceIdsOut = 0);

    hkUint64 m_unk30; hkUint64 m_unk38; hkUint64 m_unk40; hkUint64 m_unk48; hkUint64 m_unk50; hkUint64 m_unk58;
    hkUint64 m_unk60; hkUint64 m_unk68; hkUint64 m_unk70; hkUint64 m_unk78; hkUint64 m_unk80; hkUint64 m_unk88;
    hkUint64 m_unk90; hkUint64 m_unk98; hkUint64 m_unkA0; hkUint64 m_unkA8; hkUint64 m_unkB0; hkUint64 m_unkB8;
    hkUint64 m_unkC0; hkUint64 m_unkC8;
};

struct hknpQueryFilterData
{
    hknpQueryFilterData() : m_materialId(0xffff), m_collisionFilterInfo(0), m_userData(0) {}

    hkUint16 m_materialId;
    hkUint32 m_collisionFilterInfo;
    hkUint64 m_userData;
};

// Q14: the shape tag codec's first own virtual (slot 0x20), which fills the target's filter data
class hknpShapeTagCodec : public hkReferencedObject
{
public:
    virtual void decode(int queryType, const hknpBody* body, const hknpShape* shape, hknpQueryFilterData* filterDataOut) const;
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

struct hknpShapeKeyPath
{
    hknpShapeKeyPath() : m_key(0xffffffff), m_size(0) {}

    hkUint32 m_key;
    int m_size;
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
        m_shapeIsScaled = 0;
        m_shapeScaleMode = 0;
        m_shapeConvexRadius = 0.0f;
        m_shapeScale.setAll(1.0f);
        m_shapeScaleOffset.setZero();
    }

    const hknpBody* m_body;
    const hknpShape* m_rootShape;
    const hknpShape* m_parentShape;
    hknpShapeKeyPath m_shapeKeyPath;
    const hkTransformf* m_shapeToWorld;
    const hknpShapeKeyMask* m_shapeKeyMask;
    float m_shapeConvexRadius;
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

// src: PC_PDB_2019 0x140027280. The ray output is __restrict in the symbol.
__forceinline void hkcdRay_setDirection(hkVector4fParameter direction, hkSimdFloat32Parameter fraction, hkcdRay* __restrict ray)
{
    hkVector4f directionV;
    directionV.setXYZ_W(direction, fraction);
    directionV.zeroIfTrue(directionV.equalZero());
    hkVector4f invDirection;
    invDirection.setReciprocal<HK_ACC_23_BIT, HK_DIV_SET_MAX>(directionV);
    invDirection.setInt24W(int(directionV.greaterEqualZero().getMask<hkVector4ComparisonMask::MASK_XYZ>()));
    ray->m_direction = directionV;
    ray->m_invDirection = invDirection;
}

// src: PC_PDB_2019 0x140027460. The kit exposes the fields, so the endpoint method is a free adapter.
__forceinline void setRayEndPoints(hkcdRay& ray, hkVector4fParameter start, hkVector4fParameter end, hkSimdFloat32Parameter fraction)
{
    hkVector4f direction;
    direction.setSub(end, start);
    hkcdRay_setDirection(direction, fraction, &ray);
    ray.m_origin = start;
}

inline hkSimdFloat32 getRayFraction(const hkcdRay& ray) { return ray.m_direction.getComponent<3>(); }
struct hknpShapeCastQuery : hknpCollisionQuery
{
    // src: PC_PDB_2019 0x140065000
    hknpShapeCastQuery(const hknpShape& shape, hkVector4fParameter start, hkVector4fParameter end)
        : m_shape(&shape)
    {
        m_body = 0;
        m_accuracy = 0.001f;
        m_startTolerance = 0.0f;
        m_hitTolerance = 0.0f;
        setRayEndPoints(m_ray, start, end, hkSimdFloat32::getConstant<HK_QUADREAL_1>());
    }

    const hknpShape* m_shape;
    hkcdRay m_ray;
    float m_accuracy;
    float m_startTolerance;
    float m_hitTolerance;
    const hknpBody* m_body;
};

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
        m_hit.clear();
        hknpCollisionQueryCollector::reset();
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

typedef void ClosestPointsFn(hknpCollisionQueryContext*, const hknpClosestPointsQuery&, const hknpShapeQueryInfo&, const hknpShape*, const hknpQueryFilterData&, const hknpShapeQueryInfo&, const hkTransformf&, bool, hknpCollisionQueryCollector*);
typedef void ShapeCastFn(hknpCollisionQueryContext*, const hknpShapeCastQuery&, const hknpShapeQueryInfo&, const hknpShape*, const hknpQueryFilterData&, const hknpShapeQueryInfo&, const hkTransformf&, bool, hknpCollisionQueryCollector*, hknpCollisionQueryCollector*);

namespace anon
{
    namespace hknpClosestPointFuncs
    {
        ClosestPointsFn convexVsConvex;
    }
}

ClosestPointsFn notImplementedClosestPoints_Workshop;
ClosestPointsFn nopClosestPoints_Workshop;
ClosestPointsFn hknpClosestPointFuncs_convexVsCompressedMesh_Workshop;
ClosestPointsFn hknpClosestPointFuncs_convexVsExternMesh_Workshop;
ClosestPointsFn hknpClosestPointFuncs_convexVsHeightField_Workshop;
ClosestPointsFn hknpClosestPointFuncs_convexVsStaticCompound_Workshop;
ClosestPointsFn hknpClosestPointFuncs_convexVsDynamicCompound_Workshop;
ClosestPointsFn hknpClosestPointFuncs_compressedMeshVsCompressedMesh_Workshop;
ClosestPointsFn hknpClosestPointFuncs_heightFieldVsCompressedMesh_Workshop;
ClosestPointsFn hknpClosestPointFuncs_heightFieldVsHeightfield_Workshop;
ClosestPointsFn hknpClosestPointFuncs_externMeshVsShape_Workshop;
ClosestPointsFn hknpClosestPointFuncs_compoundVsShape_Workshop;
ClosestPointsFn hknpClosestPointFuncs_compoundVsCompound_Workshop;
ClosestPointsFn hknpClosestPointFuncs_getClosestPointsFlipped_compoundVsShape_Workshop;
ClosestPointsFn hknpClosestPointFuncs_getClosestPointsFlipped_convexVsCompressedMesh_Workshop;
ClosestPointsFn hknpClosestPointFuncs_getClosestPointsFlipped_convexVsDynamicCompound_Workshop;
ClosestPointsFn hknpClosestPointFuncs_getClosestPointsFlipped_convexVsExternMesh_Workshop;
ClosestPointsFn hknpClosestPointFuncs_getClosestPointsFlipped_convexVsHeightField_Workshop;
ClosestPointsFn hknpClosestPointFuncs_getClosestPointsFlipped_convexVsStaticCompound_Workshop;
ClosestPointsFn hknpClosestPointFuncs_getClosestPointsFlipped_externMeshVsShape_Workshop;
ClosestPointsFn hknpClosestPointFuncs_getClosestPointsFlipped_heightFieldVsCompressedMesh_Workshop;
ClosestPointsFn unwrapLodShapeClosestPointsFunc_1_Workshop;
ClosestPointsFn unwrapLodShapeClosestPointsFunc_2_Workshop;
ClosestPointsFn unwrapLodShapeClosestPointsFunc_0_Workshop;
ClosestPointsFn unwrapMaskedShapeClosestPointsFunc_1_Workshop;
ClosestPointsFn unwrapMaskedShapeClosestPointsFunc_2_Workshop;
ClosestPointsFn unwrapMaskedShapeClosestPointsFunc_0_Workshop;
ClosestPointsFn unwrapScaledConvexShapeClosestPointsFunc_1_Workshop;
ClosestPointsFn unwrapScaledConvexShapeClosestPointsFunc_2_Workshop;
ClosestPointsFn unwrapScaledConvexShapeClosestPointsFunc_0_Workshop;

ShapeCastFn notImplementedShapeCast_Workshop;
ShapeCastFn nopShapeCast_Workshop;
ShapeCastFn hknpCastShapeFuncs_castShapeConvex_Workshop;
ShapeCastFn hknpCastShapeFuncs_castShapeFunc_hknpCompressedMeshShape_Workshop;
ShapeCastFn hknpCastShapeFuncs_castShapeFunc_hknpDynamicCompoundShape_Workshop;
ShapeCastFn hknpCastShapeFuncs_castShapeFunc_hknpExternMeshShape_Workshop;
ShapeCastFn hknpCastShapeFuncs_castShapeFunc_hknpHeightFieldShape_Workshop;
ShapeCastFn hknpCastShapeFuncs_castShapeFunc_hknpStaticCompoundShape_Workshop;
ShapeCastFn hknpCastShapeFuncs_shapeCastFlipped_hknpCompressedMeshShape_Workshop;
ShapeCastFn hknpCastShapeFuncs_shapeCastFlipped_hknpDynamicCompoundShape_Workshop;
ShapeCastFn hknpCastShapeFuncs_shapeCastFlipped_hknpExternMeshShape_Workshop;
ShapeCastFn hknpCastShapeFuncs_shapeCastFlipped_hknpHeightFieldShape_Workshop;
ShapeCastFn hknpCastShapeFuncs_shapeCastFlipped_hknpStaticCompoundShape_Workshop;
ShapeCastFn unwrapLodShapeShapeCastFunc_1_Workshop;
ShapeCastFn unwrapLodShapeShapeCastFunc_2_Workshop;
ShapeCastFn unwrapLodShapeShapeCastFunc_0_Workshop;
ShapeCastFn unwrapMaskedShapeShapeCastFunc_1_Workshop;
ShapeCastFn unwrapMaskedShapeShapeCastFunc_2_Workshop;
ShapeCastFn unwrapMaskedShapeShapeCastFunc_0_Workshop;
ShapeCastFn unwrapScaledConvexShapeShapeCastFunc_1_Workshop;
ShapeCastFn unwrapScaledConvexShapeShapeCastFunc_2_Workshop;
ShapeCastFn unwrapScaledConvexShapeShapeCastFunc_0_Workshop;

template <typename FUNC>
struct DispatchTable
{
    FUNC m_table[11][11];
};

namespace
{
    enum { MASKED_TYPE = 8, LOD_TYPE = 7, SCALED_CONVEX_TYPE = 9, NUM_TYPES = 11 };
    inline bool isTypeEnabled(hkUint32 enabledTypes, hkUint32 typeBits) { return (enabledTypes & typeBits) == typeBits; }

    // Q14: the header's per-unit helpers that set the wrapper-shape pairs of each table (kept copies at 0x14082d780
    // and 0x14082d8b0 in other units)
    inline void _initializeUnwrapClosestPointsFunctions(hkUint32 enabledTypes, DispatchTable<ClosestPointsFunc>& table)
    {
    for (int i = 0; i < NUM_TYPES; i++)
    {
        if (isTypeEnabled(enabledTypes, (1 << i) | (1 << MASKED_TYPE)))
        {
            table.m_table[MASKED_TYPE][i] = unwrapMaskedShapeClosestPointsFunc_0_Workshop;
            table.m_table[i][MASKED_TYPE] = unwrapMaskedShapeClosestPointsFunc_1_Workshop;
        }
        if (isTypeEnabled(enabledTypes, (1 << i) | (1 << LOD_TYPE)))
        {
            table.m_table[LOD_TYPE][i] = unwrapLodShapeClosestPointsFunc_0_Workshop;
            table.m_table[i][LOD_TYPE] = unwrapLodShapeClosestPointsFunc_1_Workshop;
        }
        if (isTypeEnabled(enabledTypes, (1 << i) | (1 << SCALED_CONVEX_TYPE)))
        {
            table.m_table[SCALED_CONVEX_TYPE][i] = unwrapScaledConvexShapeClosestPointsFunc_0_Workshop;
            table.m_table[i][SCALED_CONVEX_TYPE] = unwrapScaledConvexShapeClosestPointsFunc_1_Workshop;
        }
    }
    if (isTypeEnabled(enabledTypes, 1 << MASKED_TYPE))
    {
        table.m_table[MASKED_TYPE][MASKED_TYPE] = unwrapMaskedShapeClosestPointsFunc_2_Workshop;
    }
    if (isTypeEnabled(enabledTypes, 1 << LOD_TYPE))
    {
        table.m_table[LOD_TYPE][LOD_TYPE] = unwrapLodShapeClosestPointsFunc_2_Workshop;
    }
    if (isTypeEnabled(enabledTypes, 1 << SCALED_CONVEX_TYPE))
    {
        table.m_table[SCALED_CONVEX_TYPE][SCALED_CONVEX_TYPE] = unwrapScaledConvexShapeClosestPointsFunc_2_Workshop;
    }
    }

    inline void _initializeUnwrapShapeCastFunctions(hkUint32 enabledTypes, DispatchTable<ShapeCastFunc>& table)
    {
    for (int i = 0; i < NUM_TYPES; i++)
    {
        if (isTypeEnabled(enabledTypes, (1 << i) | (1 << MASKED_TYPE)))
        {
            table.m_table[MASKED_TYPE][i] = unwrapMaskedShapeShapeCastFunc_0_Workshop;
            table.m_table[i][MASKED_TYPE] = unwrapMaskedShapeShapeCastFunc_1_Workshop;
        }
        if (isTypeEnabled(enabledTypes, (1 << i) | (1 << LOD_TYPE)))
        {
            table.m_table[LOD_TYPE][i] = unwrapLodShapeShapeCastFunc_0_Workshop;
            table.m_table[i][LOD_TYPE] = unwrapLodShapeShapeCastFunc_1_Workshop;
        }
        if (isTypeEnabled(enabledTypes, (1 << i) | (1 << SCALED_CONVEX_TYPE)))
        {
            table.m_table[SCALED_CONVEX_TYPE][i] = unwrapScaledConvexShapeShapeCastFunc_0_Workshop;
            table.m_table[i][SCALED_CONVEX_TYPE] = unwrapScaledConvexShapeShapeCastFunc_1_Workshop;
        }
    }
    if (isTypeEnabled(enabledTypes, 1 << MASKED_TYPE))
    {
        table.m_table[MASKED_TYPE][MASKED_TYPE] = unwrapMaskedShapeShapeCastFunc_2_Workshop;
    }
    if (isTypeEnabled(enabledTypes, 1 << LOD_TYPE))
    {
        table.m_table[LOD_TYPE][LOD_TYPE] = unwrapLodShapeShapeCastFunc_2_Workshop;
    }
    if (isTypeEnabled(enabledTypes, 1 << SCALED_CONVEX_TYPE))
    {
        table.m_table[SCALED_CONVEX_TYPE][SCALED_CONVEX_TYPE] = unwrapScaledConvexShapeShapeCastFunc_2_Workshop;
    }
    }
}

class hknpCollisionQueryDispatcherBase
{
public:
    enum { NUM_SHAPE_TYPES = 20, NUM_DISPATCH_TYPES = 11 };
    enum DispatchType { NONE = 0, CONVEX = 1, COMPRESSED_MESH = 2, EXTERN_MESH = 3, STATIC_COMPOUND = 4,
        DYNAMIC_COMPOUND = 5, HEIGHT_FIELD = 6, LOD = 7, MASKED = 8, SCALED_CONVEX = 9, USER = 10 };

    void castShape(hknpCollisionQueryContext* queryContext, const hknpShapeCastQuery& query,
        const hknpShapeQueryInfo& queryShapeInfo, const hknpShape* targetShape,
        const hknpQueryFilterData& targetShapeFilterData, const hknpShapeQueryInfo& targetShapeInfo,
        const hkTransformf& queryToTarget, bool queryAndTargetSwapped, hknpCollisionQueryCollector* hitCollector,
        hknpCollisionQueryCollector* startPointCollector) const;

    int m_shapeTypeToDispatchType[NUM_SHAPE_TYPES];
    DispatchTable<ClosestPointsFunc> m_closestPointsFuncs;
    DispatchTable<ShapeCastFunc> m_shapeCastFuncs;
};

// Q14: Reconstruct the inlined dispatcher for the all-types mask passed by CreateDropProxy.
// Only that case is covered here. Disabled entries in partial masks would need their own default initialization.
class hknpCollisionQueryDispatcher : public hknpCollisionQueryDispatcherBase
{
public:
    // src: PC_PDB_2019 0x140236e50. The dispatcher takes an enabled type mask.
    __forceinline hknpCollisionQueryDispatcher(hkUint32 enabledTypes)
    {
        typedef hknpCollisionQueryDispatcher Dispatcher;
        for (int i = 0; i < Dispatcher::NUM_SHAPE_TYPES; i++)
        {
            int type;
            switch (i)
            {
            case 15: type = Dispatcher::NONE; break;
            case 0: case 1: case 2: case 3: case 4: type = Dispatcher::CONVEX; break;
            case 5: type = Dispatcher::COMPRESSED_MESH; break;
            case 6: type = Dispatcher::EXTERN_MESH; break;
            case 7: type = Dispatcher::STATIC_COMPOUND; break;
            case 8: type = Dispatcher::DYNAMIC_COMPOUND; break;
            case 9: case 10: type = Dispatcher::HEIGHT_FIELD; break;
            case 16: case 17: case 18: case 19: type = Dispatcher::USER; break;
            case 14: type = Dispatcher::LOD; break;
            case 12: case 13: type = Dispatcher::MASKED; break;
            case 11: type = Dispatcher::SCALED_CONVEX; break;
            default: type = Dispatcher::NUM_DISPATCH_TYPES; break;
            }
            m_shapeTypeToDispatchType[i] = type;
        }

        for (int i = 0; i < Dispatcher::NUM_DISPATCH_TYPES; i++)
        {
            for (int j = 0; j < Dispatcher::NUM_DISPATCH_TYPES; j++)
            {
                if (Dispatcher::isEnabled(enabledTypes, (1 << i) | (1 << j)))
                    m_closestPointsFuncs.m_table[i][j] = notImplementedClosestPoints_Workshop;
            }
            m_closestPointsFuncs.m_table[i][Dispatcher::NONE] = nopClosestPoints_Workshop;
            m_closestPointsFuncs.m_table[Dispatcher::NONE][i] = nopClosestPoints_Workshop;
        }
        if (Dispatcher::isEnabled(enabledTypes, 1 << Dispatcher::CONVEX))
        {
            m_closestPointsFuncs.m_table[Dispatcher::CONVEX][Dispatcher::CONVEX] = anon::hknpClosestPointFuncs::convexVsConvex;
        }
        if (Dispatcher::isEnabled(enabledTypes, (1 << Dispatcher::CONVEX) | (1 << Dispatcher::COMPRESSED_MESH)))
        {
            m_closestPointsFuncs.m_table[Dispatcher::CONVEX][Dispatcher::COMPRESSED_MESH] = hknpClosestPointFuncs_convexVsCompressedMesh_Workshop;
            m_closestPointsFuncs.m_table[Dispatcher::COMPRESSED_MESH][Dispatcher::CONVEX] = hknpClosestPointFuncs_getClosestPointsFlipped_convexVsCompressedMesh_Workshop;
        }
        if (Dispatcher::isEnabled(enabledTypes, (1 << Dispatcher::CONVEX) | (1 << Dispatcher::EXTERN_MESH)))
        {
            m_closestPointsFuncs.m_table[Dispatcher::CONVEX][Dispatcher::EXTERN_MESH] = hknpClosestPointFuncs_convexVsExternMesh_Workshop;
            m_closestPointsFuncs.m_table[Dispatcher::EXTERN_MESH][Dispatcher::CONVEX] = hknpClosestPointFuncs_getClosestPointsFlipped_convexVsExternMesh_Workshop;
        }
        if (Dispatcher::isEnabled(enabledTypes, (1 << Dispatcher::CONVEX) | (1 << Dispatcher::STATIC_COMPOUND)))
        {
            m_closestPointsFuncs.m_table[Dispatcher::CONVEX][Dispatcher::STATIC_COMPOUND] = hknpClosestPointFuncs_convexVsStaticCompound_Workshop;
            m_closestPointsFuncs.m_table[Dispatcher::STATIC_COMPOUND][Dispatcher::CONVEX] = hknpClosestPointFuncs_getClosestPointsFlipped_convexVsStaticCompound_Workshop;
        }
        if (Dispatcher::isEnabled(enabledTypes, (1 << Dispatcher::CONVEX) | (1 << Dispatcher::DYNAMIC_COMPOUND)))
        {
            m_closestPointsFuncs.m_table[Dispatcher::CONVEX][Dispatcher::DYNAMIC_COMPOUND] = hknpClosestPointFuncs_convexVsDynamicCompound_Workshop;
            m_closestPointsFuncs.m_table[Dispatcher::DYNAMIC_COMPOUND][Dispatcher::CONVEX] = hknpClosestPointFuncs_getClosestPointsFlipped_convexVsDynamicCompound_Workshop;
        }
        if (Dispatcher::isEnabled(enabledTypes, (1 << Dispatcher::CONVEX) | (1 << Dispatcher::HEIGHT_FIELD)))
        {
            m_closestPointsFuncs.m_table[Dispatcher::CONVEX][Dispatcher::HEIGHT_FIELD] = hknpClosestPointFuncs_convexVsHeightField_Workshop;
            m_closestPointsFuncs.m_table[Dispatcher::HEIGHT_FIELD][Dispatcher::CONVEX] = hknpClosestPointFuncs_getClosestPointsFlipped_convexVsHeightField_Workshop;
        }
        if (Dispatcher::isEnabled(enabledTypes, 1 << Dispatcher::COMPRESSED_MESH))
        {
            m_closestPointsFuncs.m_table[Dispatcher::COMPRESSED_MESH][Dispatcher::COMPRESSED_MESH] = hknpClosestPointFuncs_compressedMeshVsCompressedMesh_Workshop;
        }
        if (Dispatcher::isEnabled(enabledTypes, (1 << Dispatcher::COMPRESSED_MESH) | (1 << Dispatcher::HEIGHT_FIELD)))
        {
            m_closestPointsFuncs.m_table[Dispatcher::HEIGHT_FIELD][Dispatcher::COMPRESSED_MESH] = hknpClosestPointFuncs_heightFieldVsCompressedMesh_Workshop;
            m_closestPointsFuncs.m_table[Dispatcher::COMPRESSED_MESH][Dispatcher::HEIGHT_FIELD] = hknpClosestPointFuncs_getClosestPointsFlipped_heightFieldVsCompressedMesh_Workshop;
        }
        if (Dispatcher::isEnabled(enabledTypes, 1 << Dispatcher::HEIGHT_FIELD))
        {
            m_closestPointsFuncs.m_table[Dispatcher::HEIGHT_FIELD][Dispatcher::HEIGHT_FIELD] = hknpClosestPointFuncs_heightFieldVsHeightfield_Workshop;
        }
        if (Dispatcher::isEnabled(enabledTypes, 1 << Dispatcher::EXTERN_MESH))
        {
            m_closestPointsFuncs.m_table[Dispatcher::EXTERN_MESH][Dispatcher::EXTERN_MESH] = hknpClosestPointFuncs_externMeshVsShape_Workshop;
        }
        if (Dispatcher::isEnabled(enabledTypes, (1 << Dispatcher::COMPRESSED_MESH) | (1 << Dispatcher::EXTERN_MESH)))
        {
            m_closestPointsFuncs.m_table[Dispatcher::EXTERN_MESH][Dispatcher::COMPRESSED_MESH] = hknpClosestPointFuncs_externMeshVsShape_Workshop;
            m_closestPointsFuncs.m_table[Dispatcher::COMPRESSED_MESH][Dispatcher::EXTERN_MESH] = hknpClosestPointFuncs_getClosestPointsFlipped_externMeshVsShape_Workshop;
        }
        if (Dispatcher::isEnabled(enabledTypes, (1 << Dispatcher::EXTERN_MESH) | (1 << Dispatcher::HEIGHT_FIELD)))
        {
            m_closestPointsFuncs.m_table[Dispatcher::EXTERN_MESH][Dispatcher::HEIGHT_FIELD] = hknpClosestPointFuncs_externMeshVsShape_Workshop;
            m_closestPointsFuncs.m_table[Dispatcher::HEIGHT_FIELD][Dispatcher::EXTERN_MESH] = hknpClosestPointFuncs_getClosestPointsFlipped_externMeshVsShape_Workshop;
        }
        if (Dispatcher::isEnabled(enabledTypes, (1 << Dispatcher::COMPRESSED_MESH) | (1 << Dispatcher::STATIC_COMPOUND)))
        {
            m_closestPointsFuncs.m_table[Dispatcher::STATIC_COMPOUND][Dispatcher::COMPRESSED_MESH] = hknpClosestPointFuncs_compoundVsShape_Workshop;
            m_closestPointsFuncs.m_table[Dispatcher::COMPRESSED_MESH][Dispatcher::STATIC_COMPOUND] = hknpClosestPointFuncs_getClosestPointsFlipped_compoundVsShape_Workshop;
        }
        if (Dispatcher::isEnabled(enabledTypes, (1 << Dispatcher::EXTERN_MESH) | (1 << Dispatcher::STATIC_COMPOUND)))
        {
            m_closestPointsFuncs.m_table[Dispatcher::STATIC_COMPOUND][Dispatcher::EXTERN_MESH] = hknpClosestPointFuncs_compoundVsShape_Workshop;
            m_closestPointsFuncs.m_table[Dispatcher::EXTERN_MESH][Dispatcher::STATIC_COMPOUND] = hknpClosestPointFuncs_getClosestPointsFlipped_compoundVsShape_Workshop;
        }
        if (Dispatcher::isEnabled(enabledTypes, (1 << Dispatcher::STATIC_COMPOUND) | (1 << Dispatcher::HEIGHT_FIELD)))
        {
            m_closestPointsFuncs.m_table[Dispatcher::STATIC_COMPOUND][Dispatcher::HEIGHT_FIELD] = hknpClosestPointFuncs_compoundVsShape_Workshop;
            m_closestPointsFuncs.m_table[Dispatcher::HEIGHT_FIELD][Dispatcher::STATIC_COMPOUND] = hknpClosestPointFuncs_getClosestPointsFlipped_compoundVsShape_Workshop;
        }
        if (Dispatcher::isEnabled(enabledTypes, 1 << Dispatcher::STATIC_COMPOUND))
        {
            m_closestPointsFuncs.m_table[Dispatcher::STATIC_COMPOUND][Dispatcher::STATIC_COMPOUND] = hknpClosestPointFuncs_compoundVsCompound_Workshop;
        }
        if (Dispatcher::isEnabled(enabledTypes, (1 << Dispatcher::STATIC_COMPOUND) | (1 << Dispatcher::DYNAMIC_COMPOUND)))
        {
            m_closestPointsFuncs.m_table[Dispatcher::STATIC_COMPOUND][Dispatcher::DYNAMIC_COMPOUND] = hknpClosestPointFuncs_compoundVsCompound_Workshop;
        }
        if (Dispatcher::isEnabled(enabledTypes, (1 << Dispatcher::COMPRESSED_MESH) | (1 << Dispatcher::DYNAMIC_COMPOUND)))
        {
            m_closestPointsFuncs.m_table[Dispatcher::DYNAMIC_COMPOUND][Dispatcher::COMPRESSED_MESH] = hknpClosestPointFuncs_compoundVsShape_Workshop;
            m_closestPointsFuncs.m_table[Dispatcher::COMPRESSED_MESH][Dispatcher::DYNAMIC_COMPOUND] = hknpClosestPointFuncs_getClosestPointsFlipped_compoundVsShape_Workshop;
        }
        if (Dispatcher::isEnabled(enabledTypes, (1 << Dispatcher::EXTERN_MESH) | (1 << Dispatcher::DYNAMIC_COMPOUND)))
        {
            m_closestPointsFuncs.m_table[Dispatcher::DYNAMIC_COMPOUND][Dispatcher::EXTERN_MESH] = hknpClosestPointFuncs_compoundVsShape_Workshop;
            m_closestPointsFuncs.m_table[Dispatcher::EXTERN_MESH][Dispatcher::DYNAMIC_COMPOUND] = hknpClosestPointFuncs_getClosestPointsFlipped_compoundVsShape_Workshop;
        }
        if (Dispatcher::isEnabled(enabledTypes, (1 << Dispatcher::STATIC_COMPOUND) | (1 << Dispatcher::DYNAMIC_COMPOUND)))
        {
            m_closestPointsFuncs.m_table[Dispatcher::DYNAMIC_COMPOUND][Dispatcher::STATIC_COMPOUND] = hknpClosestPointFuncs_compoundVsCompound_Workshop;
        }
        if (Dispatcher::isEnabled(enabledTypes, 1 << Dispatcher::DYNAMIC_COMPOUND))
        {
            m_closestPointsFuncs.m_table[Dispatcher::DYNAMIC_COMPOUND][Dispatcher::DYNAMIC_COMPOUND] = hknpClosestPointFuncs_compoundVsCompound_Workshop;
        }
        if (Dispatcher::isEnabled(enabledTypes, (1 << Dispatcher::DYNAMIC_COMPOUND) | (1 << Dispatcher::HEIGHT_FIELD)))
        {
            m_closestPointsFuncs.m_table[Dispatcher::DYNAMIC_COMPOUND][Dispatcher::HEIGHT_FIELD] = hknpClosestPointFuncs_compoundVsShape_Workshop;
            m_closestPointsFuncs.m_table[Dispatcher::HEIGHT_FIELD][Dispatcher::DYNAMIC_COMPOUND] = hknpClosestPointFuncs_getClosestPointsFlipped_compoundVsShape_Workshop;
        }
        _initializeUnwrapClosestPointsFunctions(enabledTypes, m_closestPointsFuncs);

        for (int i = 0; i < Dispatcher::NUM_DISPATCH_TYPES; i++)
        {
            for (int j = 0; j < Dispatcher::NUM_DISPATCH_TYPES; j++)
            {
                if (Dispatcher::isEnabled(enabledTypes, (1 << i) | (1 << j)))
                    m_shapeCastFuncs.m_table[i][j] = notImplementedShapeCast_Workshop;
            }
            m_shapeCastFuncs.m_table[i][Dispatcher::NONE] = nopShapeCast_Workshop;
            m_shapeCastFuncs.m_table[Dispatcher::NONE][i] = nopShapeCast_Workshop;
        }
        if (Dispatcher::isEnabled(enabledTypes, 1 << Dispatcher::CONVEX))
        {
            m_shapeCastFuncs.m_table[Dispatcher::CONVEX][Dispatcher::CONVEX] = hknpCastShapeFuncs_castShapeConvex_Workshop;
        }
        if (Dispatcher::isEnabled(enabledTypes, 1 << Dispatcher::HEIGHT_FIELD))
        {
            for (int i = 0; i < Dispatcher::USER; i++)
            {
                if (i == Dispatcher::CONVEX && Dispatcher::isEnabled(enabledTypes, (1 << Dispatcher::CONVEX) | (1 << Dispatcher::HEIGHT_FIELD)))
                {
                    m_shapeCastFuncs.m_table[Dispatcher::HEIGHT_FIELD][Dispatcher::CONVEX] = hknpCastShapeFuncs_shapeCastFlipped_hknpHeightFieldShape_Workshop;
                }
                if (Dispatcher::isEnabled(enabledTypes, (1 << i) | (1 << Dispatcher::HEIGHT_FIELD)))
                {
                    m_shapeCastFuncs.m_table[i][Dispatcher::HEIGHT_FIELD] = hknpCastShapeFuncs_castShapeFunc_hknpHeightFieldShape_Workshop;
                }
            }
        }
        if (Dispatcher::isEnabled(enabledTypes, 1 << Dispatcher::COMPRESSED_MESH))
        {
            for (int i = 0; i < Dispatcher::USER; i++)
            {
                if (i == Dispatcher::CONVEX && Dispatcher::isEnabled(enabledTypes, (1 << Dispatcher::CONVEX) | (1 << Dispatcher::COMPRESSED_MESH)))
                {
                    m_shapeCastFuncs.m_table[Dispatcher::COMPRESSED_MESH][Dispatcher::CONVEX] = hknpCastShapeFuncs_shapeCastFlipped_hknpCompressedMeshShape_Workshop;
                }
                if (Dispatcher::isEnabled(enabledTypes, (1 << i) | (1 << Dispatcher::COMPRESSED_MESH)))
                {
                    m_shapeCastFuncs.m_table[i][Dispatcher::COMPRESSED_MESH] = hknpCastShapeFuncs_castShapeFunc_hknpCompressedMeshShape_Workshop;
                }
            }
        }
        if (Dispatcher::isEnabled(enabledTypes, 1 << Dispatcher::EXTERN_MESH))
        {
            for (int i = 0; i < Dispatcher::USER; i++)
            {
                if (i == Dispatcher::CONVEX && Dispatcher::isEnabled(enabledTypes, (1 << Dispatcher::CONVEX) | (1 << Dispatcher::EXTERN_MESH)))
                {
                    m_shapeCastFuncs.m_table[Dispatcher::EXTERN_MESH][Dispatcher::CONVEX] = hknpCastShapeFuncs_shapeCastFlipped_hknpExternMeshShape_Workshop;
                }
                if (Dispatcher::isEnabled(enabledTypes, (1 << i) | (1 << Dispatcher::EXTERN_MESH)))
                {
                    m_shapeCastFuncs.m_table[i][Dispatcher::EXTERN_MESH] = hknpCastShapeFuncs_castShapeFunc_hknpExternMeshShape_Workshop;
                }
            }
        }
        if (Dispatcher::isEnabled(enabledTypes, 1 << Dispatcher::STATIC_COMPOUND))
        {
            for (int i = 0; i < Dispatcher::USER; i++)
            {
                if (i == Dispatcher::CONVEX && Dispatcher::isEnabled(enabledTypes, (1 << Dispatcher::CONVEX) | (1 << Dispatcher::STATIC_COMPOUND)))
                {
                    m_shapeCastFuncs.m_table[Dispatcher::STATIC_COMPOUND][Dispatcher::CONVEX] = hknpCastShapeFuncs_shapeCastFlipped_hknpStaticCompoundShape_Workshop;
                }
                if (Dispatcher::isEnabled(enabledTypes, (1 << i) | (1 << Dispatcher::STATIC_COMPOUND)))
                {
                    m_shapeCastFuncs.m_table[i][Dispatcher::STATIC_COMPOUND] = hknpCastShapeFuncs_castShapeFunc_hknpStaticCompoundShape_Workshop;
                }
            }
        }
        if (Dispatcher::isEnabled(enabledTypes, 1 << Dispatcher::DYNAMIC_COMPOUND))
        {
            for (int i = 0; i < Dispatcher::USER; i++)
            {
                if (i == Dispatcher::CONVEX && Dispatcher::isEnabled(enabledTypes, (1 << Dispatcher::CONVEX) | (1 << Dispatcher::DYNAMIC_COMPOUND)))
                {
                    m_shapeCastFuncs.m_table[Dispatcher::DYNAMIC_COMPOUND][Dispatcher::CONVEX] = hknpCastShapeFuncs_shapeCastFlipped_hknpDynamicCompoundShape_Workshop;
                }
                if (Dispatcher::isEnabled(enabledTypes, (1 << i) | (1 << Dispatcher::DYNAMIC_COMPOUND)))
                {
                    m_shapeCastFuncs.m_table[i][Dispatcher::DYNAMIC_COMPOUND] = hknpCastShapeFuncs_castShapeFunc_hknpDynamicCompoundShape_Workshop;
                }
            }
        }
        _initializeUnwrapShapeCastFunctions(enabledTypes, m_shapeCastFuncs);
    }
    static bool isEnabled(hkUint32 enabledTypes, hkUint32 typeBits) { return (enabledTypes & typeBits) == typeBits; }


};

// Q14: hkLocalArray uses a local buffer (stack-allocated buffer, cleared before it is handed back)
template <typename T>
class hkLocalArray : public hkArray<T>
{
public:
    __forceinline hkLocalArray(int capacity) : m_initialCapacity(capacity)
    {
        this->m_data = capacity ? hkAllocateStack<T>(capacity) : 0;
        m_localMemory = this->m_data;
        this->m_capacityAndFlags = capacity | hkArray<T>::DONT_DEALLOCATE_FLAG;
    }
    __forceinline ~hkLocalArray()
    {
        if (!wasReallocated())
            this->clear();
        hkDeallocateStack<T>(m_localMemory, m_initialCapacity);
    }
    __forceinline bool wasReallocated() const { return m_localMemory != this->m_data; }

    T* m_localMemory;
    int m_initialCapacity;
};

class CFilter
{
public:
    unsigned int filter;
};


// The engine array of drop proxies: the members this function uses.
template <>
class BSTArray<hknpShape*, BSTArrayHeapAllocator> : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    struct iterator
    {
        explicit iterator(hknpShape** apEntry) : pEntry(apEntry) {}
        iterator(const iterator& arOther) : pEntry(arOther.pEntry) {}
        hknpShape*& operator*() const { return *pEntry; }
        bool operator!=(const iterator& arOther) const { return pEntry != arOther.pEntry; }
        iterator& operator++() { ++pEntry; return *this; }

        hknpShape** pEntry;
    };

    bool SetSize(uint32_t auiSize);
    iterator begin() { return iterator(size == 0 ? 0 : static_cast<hknpShape**>(data)); }
    iterator end() { return iterator(size == 0 ? 0 : static_cast<hknpShape**>(data) + size); }
    hknpShape*& operator[](uint32_t auiIndex) { return static_cast<hknpShape**>(data)[auiIndex]; }
};

// The scrap array of instance indexes: the members this function uses.
template <>
class BSTArray<unsigned int, BSScrapArrayAllocator> : public BSScrapArrayAllocator, public BSTArrayBase
{
public:
    BSTArray() {}
    ~BSTArray()
    {
        if (data)
        {
            Deallocate();
            size = 0;
        }
    }
    void Add(const unsigned int& arValue)
    {
        uint32_t uiIndex = AddUninitialized(BSTArrayAllocatorFunctor<BSScrapArrayAllocator>(this), capacity, sizeof(unsigned int));
        if (uiIndex != 0xffffffff)
            new (&static_cast<unsigned int*>(data)[uiIndex]) unsigned int(arValue);
    }
};




template <class T, class Alloc, unsigned N>
class BSTObjectArena : public Alloc
{
public:
    struct Page
    {
        T items[N];
        Page* next;
    };

    struct Iterator
    {
        Iterator(T* apItem, Page* apPage) : pItem(apItem), pPage(apPage) {}
        Iterator(const Iterator& arOther) : pItem(arOther.pItem), pPage(arOther.pPage) {}
        T& operator*() const { return *pItem; }
        bool operator!=(const Iterator& arOther) const { return pItem != arOther.pItem; }
        Iterator& operator++()
        {
            if (++pItem >= pPage->items + N)
            {
                pPage = pPage->next;
                if (pPage)
                    pItem = pPage->items;
            }
            return *this;
        }

        T* pItem;
        Page* pPage;
    };

    Iterator end() const
    {
        T* pItem = pNextFree;
        if (pCurrent && pItem >= pCurrent->items + N && pCurrent->next)
            pItem = pCurrent->next->items;
        return Iterator(pItem, 0);
    }
    Iterator begin() const
    {
        return pFirst == pNextFree ? end() : Iterator(pHead ? pFirst : 0, pHead);
    }
    unsigned int QSize() const { return uiSize; }

    Page* pHead;          // 0x08
    Page** ppTailLink;    // 0x10
    Page* pCurrent;       // 0x18
    Page* pSpare;         // 0x20
    T* pNextFree;         // 0x28
    T* pFirst;            // 0x30
    unsigned int uiSize;  // 0x38
};

typedef BSTObjectArena<bhkNPCollisionObject*, BSTObjectArenaScrapAlloc, 32> DropBodyArena;

// Q14: the lambda the index array runs in reverse, removing each invalid instance
struct RemoveInvalidInstance
{
    hkLocalArray<hknpShapeInstance>& rInstances;
};

void BSTArray_ForEachReverse_uint(BSTArray<unsigned int, BSScrapArrayAllocator>* apIndexes, RemoveInvalidInstance* apFunctor);   // ForEachReverse

// src: GOG 1.10.163, CreateDropProxy reads the allowed vertical difference here.
extern float fWorkshopDropProxyMaxZDelta_uValue_str;
extern const float fBS2HkScaleSC_Workshop;   // fBS2HkScaleSC

namespace
{

// src: PC_PDB_2019 0x1401fce50
void CreateDropProxy(const DropBodyArena& arDropBodyA, bool abCastUpward, float afZOffset,
    BSTArray<hknpShape*, BSTArrayHeapAllocator>& arDropProxyA)
{
    arDropProxyA.SetSize(arDropBodyA.QSize());
    // Q14: keep both iterator objects alive over the clear loop.
    auto first = arDropProxyA.begin();
    auto last = arDropProxyA.end();
    for (auto& it = first; it != last; ++it)
        *it = 0;

    unsigned int uiIndex = 0;
    for (bhkNPCollisionObject* pBody : arDropBodyA)
    {
        if (pBody)
        {
            hkAabb aabb;
            if (pBody->GetShape())
                pBody->GetShape()->calcAabb(hkTransformf::getIdentity(), aabb);
            if (aabb.isValid())
            {

                const float fZOffset = fBS2HkScaleSC_Workshop * afZOffset;
                if (fZOffset < aabb.m_max(2) - aabb.m_min(2))
                    aabb.m_min(2) += fZOffset;

                hkVector4f aabbExt;
                aabbExt.setSub(aabb.m_max, aabb.m_min);
                const float fCellX = aabbExt(0) > 0.25f ? 0.25f : aabbExt(0);
                const float fCellY = aabbExt(1) > 0.25f ? 0.25f : aabbExt(1);
                const unsigned int uiNumX = (unsigned int)(aabbExt(0) / fCellX) + 1;
                const unsigned int uiNumY = (unsigned int)(aabbExt(1) / fCellY) + 1;
                const float fRadius = (fCellX < fCellY ? fCellX : fCellY) * 0.5f;

                hkRefPtr<hknpSphereShape> spSphere;
                spSphere.setAndDontIncrementRefCount(hknpSphereShape::createSphereShape(hkVector4f::getZero(), fRadius));
                hkLocalArray<hknpShapeInstance> shapeInstanceA(uiNumX * uiNumY);

                hkRotationf rot;
                rot.setIdentity();
                hkTransformf dropTransf;
                dropTransf.setIdentity();

                float fMinZ = FLT_MAX;
                for (unsigned int i = 0; i < uiNumX; ++i)
                {
                    for (unsigned int j = 0; j < uiNumY; ++j)
                    {
                        const float fX = i * fCellX + aabb.m_min(0) + fRadius;
                        const float fY = j * fCellY + aabb.m_min(1) + fRadius;
                        hkVector4f castStart;
                        castStart.set(fX, fY, aabb.m_min(2) - fRadius * 4.0f, 0.0f);
                        hkVector4f castEnd;
                        castEnd.set(fX, fY, aabb.m_max(2) + fRadius * 4.0f, 0.0f);

                        hknpShapeCastQuery query(*spSphere, abCastUpward ? castEnd : castStart, abCastUpward ? castStart : castEnd);
                        query.m_filterData.m_collisionFilterInfo = pBody->GetCollisionFilterInfo().filter;

                        hknpClosestHitCollector collector;
                        hknpCollisionQueryContext queryContext;
                        hknpCollisionQueryDispatcher dispatcher(0xffffffffu);
                        queryContext.m_dispatcher = &dispatcher;

                        const hknpShape* pTargetShape = pBody->GetShape();
                        {
                            hkTimeBlock timer("TtCastShape");

                            hkVector4f queryShapeOrigin;
                            queryShapeOrigin._setTransformedPos(dropTransf, query.m_ray.m_origin);
                            hkTransformf queryShapeTransform;
                            // Q14: construct the cast frame from the transformed origin and drop rotation.
                            queryShapeTransform.setTranslation(queryShapeOrigin);
                            queryShapeTransform.setRotation(rot);
                            hknpShapeQueryInfo queryShapeInfo;
                            queryShapeInfo.m_shapeToWorld = &queryShapeTransform;

                            hknpQueryFilterData targetShapeFilterData;
                            if (queryContext.m_shapeTagCodec)
                                queryContext.m_shapeTagCodec->decode(2, 0, pTargetShape, &targetShapeFilterData);

                            hknpShapeQueryInfo targetShapeInfo;
                            targetShapeInfo.m_shapeToWorld = &dropTransf;

                            collector.m_earlyOutHitFraction.setMin(collector.m_earlyOutHitFraction, getRayFraction(query.m_ray));

                            hkTransformf queryToTarget;
                            queryToTarget._setMulInverseMul(*targetShapeInfo.m_shapeToWorld, *queryShapeInfo.m_shapeToWorld);

                            queryContext.m_dispatcher->castShape(&queryContext, query, queryShapeInfo, pTargetShape,
                                targetShapeFilterData, targetShapeInfo, queryToTarget, false, &collector, 0);
                        }

                        if (collector.m_hasHit)
                        {
                            hkVector4f hitPoint = collector.m_hit.m_position;
                            hknpShapeInstance& instance = shapeInstanceA.expandOne();
                            instance.setShape(spSphere);
                            hkVector4f transl = castStart;
                            hkTransformf instanceTransf;
                            instanceTransf.getRotation().setIdentity();
                            hkSimdFloat32 hitZ;
                            hitZ.load<1>(&hitPoint(2));
                            hitZ.store<1>(&transl(2));
                            instanceTransf.setTranslation(transl);
                            instance.setTransform(instanceTransf);
                            const float height = transl(2);
                            if (height < fMinZ)
                                fMinZ = height;
                        }
                    }
                }

                if (shapeInstanceA.getSize())
                {
                    BSTArray<unsigned int, BSScrapArrayAllocator> invalidIndexesA;
                    unsigned int uiInstance = 0;
                    for (const hknpShapeInstance& instance : shapeInstanceA)
                    {
                        if (instance.getTransform().getTranslation().getComponent<2>().getReal() - fMinZ > fWorkshopDropProxyMaxZDelta_uValue_str)
                            invalidIndexesA.Add(uiInstance);
                        ++uiInstance;
                    }
                    RemoveInvalidInstance removeInstance = { shapeInstanceA };
                    BSTArray_ForEachReverse_uint(&invalidIndexesA, &removeInstance);

                    hknpCompoundShapeCinfo csInfo;
                    csInfo.m_instances = shapeInstanceA.begin();
                    csInfo.m_numInstances = shapeInstanceA.getSize();
                    csInfo.m_instanceCapacity = shapeInstanceA.getSize();
                    if (!arDropProxyA[uiIndex])
                        arDropProxyA[uiIndex] = new hknpDynamicCompoundShape(csInfo);
                    else
                        static_cast<hknpDynamicCompoundShape*>(arDropProxyA[uiIndex])->addInstances(csInfo.m_instances, csInfo.m_numInstances);
                }
            }
        }
        ++uiIndex;
    }
}

}
