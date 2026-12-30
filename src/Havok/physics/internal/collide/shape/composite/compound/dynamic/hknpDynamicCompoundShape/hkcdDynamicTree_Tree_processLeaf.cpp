#include "f4_common.h"
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "hkPlanarPrelude.h"

extern "C" {
extern const hkUint32 hknpShapeKeyPath_usedBitsMaskTable[33];
}

class hknpShape;
class hknpCompoundShape;
class hknpStaticCompoundShapeInternals;
struct hknpDynamicCompoundShapeInternals {};
class hknpBody;
class hkcdVertex;

struct hknpShapeType {
    enum Enum {
        CONVEX_POLYTOPE = 0
    };
};

struct hknpCollisionQueryType {
    enum Enum {
        QUERY_AABB = 0,
        RAY_CAST = 1,
        SHAPE_CAST = 2,
        GET_CLOSEST_POINTS = 3
    };
};

struct hknpMaterialIdDiscriminant {};
typedef hkHandle<hkUint16, 0xffff, hknpMaterialIdDiscriminant> hknpMaterialId;

struct hknpQueryFilterData {
    hknpMaterialId m_materialId;       // 0x00
    hkUint32 m_collisionFilterInfo;    // 0x04
    hkUint64 m_userData;               // 0x08

    __forceinline hknpQueryFilterData()
        : m_materialId(0xffff)
        , m_collisionFilterInfo(0)
        , m_userData(0)
    {}
};

struct hknpShapeKeyPath {
    hkUint32 m_key;  // 0x00
    hkInt32 m_size;  // 0x04

    __forceinline hknpShapeKeyPath()
        : m_key(0xffffffffu)
        , m_size(0)
    {}

    __forceinline void append(hkUint32 key, hkUint8 numBits) {
        const hkInt32 oldSize = m_size;
        const int newSize = numBits + oldSize;
        __assume(newSize <= 32);
        m_key = (((key + 1) << static_cast<hkUint8>(32 - newSize)) - 1) | (m_key & hknpShapeKeyPath_usedBitsMaskTable[oldSize]);
        m_size += numBits;
    }
};

struct hknpShapeKeyMask {
    void* m_vtable;                            // 0x00
    hkUint64 m_pad08;                          // 0x08
    hknpShapeKeyMask** m_childMasks;           // 0x10
    hkUint64 m_pad18;                          // 0x18
    const hkUint32* m_enabledBits;             // 0x20
};

struct hknpShapeQueryInfo {
    const hknpBody* m_body;                   // 0x00
    const hknpShape* m_rootShape;             // 0x08
    const hknpShape* m_parentShape;           // 0x10
    hknpShapeKeyPath m_shapeKeyPath;          // 0x18
    const hkTransformf* m_shapeToWorld;       // 0x20
    const hknpShapeKeyMask* m_shapeKeyMask;   // 0x28
    hkReal m_convexRadius;                    // 0x30
    hkUint32 m_isScaled;                      // 0x34
    hkUint32 m_scaleMode;                     // 0x38
    hkUint32 m_pad3c;                         // 0x3c
    hkVector4f m_scale;                       // 0x40
    hkVector4f m_offset;                      // 0x50

    __forceinline hknpShapeQueryInfo()
        : m_shapeKeyPath()
    {}

    __forceinline hknpShapeQueryInfo& operator=(const hknpShapeQueryInfo& o) {
        m_body = o.m_body;
        m_rootShape = o.m_rootShape;
        m_parentShape = o.m_parentShape;
        m_shapeKeyPath = o.m_shapeKeyPath;
        m_shapeToWorld = o.m_shapeToWorld;
        m_shapeKeyMask = nullptr;
        m_isScaled = o.m_isScaled;
        m_scaleMode = o.m_scaleMode;
        m_scale = o.m_scale;
        m_offset = o.m_offset;
        *reinterpret_cast<hkUint32*>(&m_convexRadius) = *reinterpret_cast<const hkUint32*>(&o.m_convexRadius);
        return *this;
    }
};

struct hknpCollisionQuery {
    const class hknpCollisionFilter* m_filter; // 0x00
    hknpQueryFilterData m_filterData;          // 0x08
    hkUint8 m_levelOfDetail;                   // 0x18
    hkUint8 m_pad19[7];                        // 0x19
};

struct hkcdRay {
    hkVector4f m_origin;                       // 0x00
    hkVector4f m_direction;                    // 0x10 (w = fraction)
    hkVector4f m_invDirection;                 // 0x20 (w = int24 sign mask)

    __forceinline void setDirection(hkVector4fParameter direction, hkSimdFloat32Parameter fraction) {
        hkVector4f zero; zero.setZero();
        hkVector4f d;
        d.setXYZ_W(direction, fraction);
        d.zeroIfTrue(d.equal(zero));
        hkVector4f inv;
        inv.setReciprocal<HK_ACC_23_BIT, HK_DIV_SET_MAX>(d);
        inv.setInt24W(d.greaterEqual(zero).getMask<hkVector4ComparisonMask::MASK_XYZ>());
        m_direction = d;
        m_invDirection = inv;
    }
};

struct hknpShapeCastQuery : public hknpCollisionQuery {
    const hknpShape* m_shape;                  // 0x20
    hkUint8 m_pad28[0x08];                     // 0x28
    hkcdRay m_ray;                             // 0x30
    hkUint8 m_pad60[0x20];                     // 0x60
};

class hknpCollisionFilter : public hkReferencedObject {
public:
    struct FilterInput {
        hknpQueryFilterData m_filterData;      // 0x00
        const hknpBody* m_body;                // 0x10
        const hknpShape* m_rootShape;          // 0x18
        const hknpShape* m_parentShape;        // 0x20
        hkUint32 m_shapeKey;                   // 0x28
        hkUint32 m_pad2c;                      // 0x2c
        const hknpShape* m_shape;              // 0x30
    };

    virtual void vslot4() = 0;                 // 0x20
    virtual bool isCollisionEnabled(           // 0x28
        hknpCollisionQueryType::Enum queryType,
        bool queryAndTargetSwapped,
        const FilterInput& inputA,
        const FilterInput& inputB) const = 0;
};

class hknpShapeTagCodec : public hkReferencedObject {
public:
    virtual void overrideInitialFilterData(    // 0x20
        hknpCollisionQueryType::Enum queryType,
        const hknpBody* body,
        const hknpShape* shape,
        hknpQueryFilterData* filterData) const = 0;
    virtual void decode(                       // 0x28
        hkUint16 shapeTag,
        hknpCollisionQueryType::Enum queryType,
        const hknpBody* body,
        const hknpShape* rootShape,
        const hknpShape* parentShape,
        hkUint32 shapeKey,
        const hknpShape* shape,
        hknpQueryFilterData* dataOut) const = 0;
};

class hknpCollisionQueryCollector;

struct hknpCollisionQueryDispatcherBase {
    void castShape(
        struct hknpCollisionQueryContext* queryContext,
        const hknpShapeCastQuery& query,
        const hknpShapeQueryInfo& queryShapeInfo,
        const hknpShape* targetShape,
        const hknpQueryFilterData& targetShapeFilterData,
        const hknpShapeQueryInfo& targetShapeInfo,
        const hkTransformf& bToA,
        bool queryAndTargetSwapped,
        hknpCollisionQueryCollector* collector,
        hknpCollisionQueryCollector* startCollector) const;
};

struct hknpCollisionQueryContext {
    hknpCollisionQueryDispatcherBase* m_dispatcher;  // 0x00
    const hknpShapeTagCodec* m_shapeTagCodec;        // 0x08
};

struct hkRelArrayHeader {
    hkUint16 m_size;
    hkUint16 m_offset;
    __forceinline const hkcdVertex* begin() const {
        return reinterpret_cast<const hkcdVertex*>(
            reinterpret_cast<const char*>(this) + m_offset);
    }
};

class hknpShape : public hkReferencedObject {
public:
    enum ScaleMode {
        SCALE_SURFACE = 0,
        SCALE_VERTICES = 1
    };

    virtual int getType() const = 0;                                         // 0x20
    virtual int calcSize() const = 0;                                        // 0x28
    virtual void calcAabb(const hkTransformf&, hkAabb&) const = 0;           // 0x30
    virtual void* getMutationSignals() = 0;                                  // 0x38
    virtual int getNumberOfSupportVertices() const = 0;                      // 0x40
    virtual const void* getSupportVertices(void*, int) const = 0;            // 0x48
    virtual void getSupportingVertex(const hkVector4f&, void*) const = 0;    // 0x50
    virtual void convertVertexIdsToVertices(const hkUint8*, int, void*) const = 0; // 0x58
    virtual int getNumberOfFaces() const = 0;                                // 0x60
    virtual void getFaceInfo(int, hkVector4f&, int&) const = 0;              // 0x68
    virtual int getFaceVertices(int, hkVector4f&, void*) const = 0;          // 0x70
    virtual int getSupportingFace(const hkVector4f&, const hkVector4f&, const void*, bool, int, hkVector4f&, int&) const = 0; // 0x78
    virtual float calcMinAngleBetweenFaces() const = 0;                      // 0x80
    virtual void getSignedDistances(const void*, void*) const = 0;           // 0x88
    virtual int getSignedDistanceContacts(const void*, float, int, void*) const = 0; // 0x90
    virtual hknpShapeKeyMask* createShapeKeyMask() const = 0;                // 0x98
    virtual int getShapeKeys(hkUint32*, int, hkUint32, const void*) const = 0; // 0xa0
    virtual int getLeafShapes(const hkUint32*, int, void*) const = 0;        // 0xa8

    hkUint8 m_flags;             // 0x10
    hkUint8 m_type;              // 0x11
    hkUint8 m_numShapeKeyBits;   // 0x12
    hkUint8 m_dispatchType;      // 0x13
    hkReal m_convexRadius;       // 0x14
    hkUint8 m_pad18[0x18];       // 0x18
    union {
        struct {
            hkUint16 m_numVertices;      // 0x30
            hkUint16 m_verticesOffset;   // 0x32
        };
        hkRelArrayHeader m_vertices;
    };

    __forceinline const hkcdVertex* getVertices() const {
        return m_vertices.begin();
    }
};

struct hknpShapeUtil {
    static void __cdecl calcScalingParameters(
        hknpShapeType::Enum type,
        const hkcdVertex* __restrict vertices,
        int numVertices,
        hknpShape::ScaleMode scaleMode,
        hkVector4f* __restrict scaleInOut,
        hkReal* __restrict radiusInOut,
        hkVector4f* __restrict offsetOut);
};

struct hknpShapeInstance {
    hkTransformf m_transform;    // 0x00
    hkVector4f m_scale;          // 0x40
    const hknpShape* m_shape;    // 0x50
    hkUint16 m_shapeTag;         // 0x58
    hkUint16 m_destructionTag;   // 0x5a
    hkUint8 m_pad5c[0x24];       // 0x5c

    __forceinline hkUint32 getFlags() const {
        return reinterpret_cast<const hkUint32*>(&m_transform)[3];
    }
};

class hknpCompoundShape : public hknpShape {
public:
    hkUint8 m_pad38[0x28];                     // 0x38
    hknpShapeInstance* m_instances;            // 0x60
};

namespace hkcdStaticTree {
class DynamicStorage6 {
public:
    struct Node {
        hkUint8 m_aabb[3];
        hkUint8 m_dataHi;
        hkUint16 m_dataLo;
    };
};

template <typename STORAGE>
struct Tree {
    struct Slot {};

    struct NodeContext {
        hkAabb m_aabb;                         // 0x00
        hkInt32 m_index;                       // 0x20
        hkUint32 m_pad24[3];                   // 0x24
        const typename STORAGE::Node* m_node;  // 0x30

        __forceinline hkInt32 getInstanceId() const {
            return (m_node->m_dataHi << 16) | m_node->m_dataLo;
        }
    };

    template <typename VISITOR>
    void processLeaf(VISITOR& visitor, const NodeContext& leaf) const;
};
}

namespace hkcdDynamicTree {
struct DynamicStorage16 {
    struct Node {
        hkUint8 m_pad00[0x1e];
        hkUint16 m_data;
    };
};

template <typename STORAGE>
struct Tree {
    struct NodeContext {
        hkAabb m_aabb;                         // 0x00
        const typename STORAGE::Node* m_node;  // 0x20
        hkInt32 m_index;                       // 0x28

        __forceinline hkInt32 getInstanceId() const {
            return m_node->m_data;
        }
    };

    template <typename VISITOR>
    void processLeaf(VISITOR& visitor, const NodeContext& leaf) const;
};
}

struct hknpStaticCompoundShapeTree : public hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6> {};
struct hknpDynamicCompoundShapeTree : public hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage16> {};

namespace hkcdTreeQueriesStacks {
template <int STACK_SIZE, typename STACK_ITEM>
struct Dynamic {
    hkUint8 m_pad[0x20];
};
}

template <template <int, typename> class STACK, int STACK_SIZE, int FLAGS>
struct hkcdTreeQueries {
    template <typename QUERY>
    struct AabbCastWrapperExternal {
        QUERY* m_query;

        template <typename NODE_CONTEXT>
        void processLeaf(const NODE_CONTEXT& leaf) const;
    };

    template <typename OUTER, int MODE>
    struct UnaryTrampoline {
        template <typename TREE, typename STACKT, typename WRAPPER>
        static void processLeaf(
            const TREE& tree,
            STACKT& stack,
            WRAPPER& visitor,
            const typename TREE::NodeContext& leaf);
    };
};

template <typename Internals>
class hknpCompoundShapeInternals {
public:
    template <int N>
    struct ShapeCast {
        const hknpCompoundShape* m_shape;                      // 0x00
        const hknpShapeKeyMask* m_shapeKeyMask;                // 0x08
        hknpCollisionQueryContext* m_queryContext;             // 0x10
        const hknpShapeCastQuery* m_query;                     // 0x18
        const hknpShapeQueryInfo* m_queryShapeInfo;            // 0x20
        const hknpQueryFilterData* m_targetShapeFilterData;    // 0x28
        const hknpShapeQueryInfo* m_targetShapeInfo;           // 0x30
        const hknpShapeTagCodec* m_targetShapeTagCodec;        // 0x38
        bool m_queryAndTargetSwapped;                          // 0x40
        hknpCollisionQueryCollector* m_collector;              // 0x48
        hknpCollisionQueryCollector* m_startCollector;         // 0x50

        template <typename NODE_CONTEXT>
        void processLeaf(const NODE_CONTEXT& leaf, const hkcdRay& ray);
    };
};

__forceinline void _mulTransformTransform(hkTransformf& out, const hkTransformf& a, const hkTransformf& b)
{
    const hkRotationf rot = a.getRotation();
    hkVector4f* dst = reinterpret_cast<hkVector4f*>(&out);
    const hkVector4f* src = reinterpret_cast<const hkVector4f*>(&b);
    for (int i = 3; i >= 0; i--) {
        dst[i]._setRotatedDir(rot, src[i]);
    }
    out.getTranslation().add(a.getTranslation());
}

__forceinline void setMulInverseMulBtoA(hkTransformf& out, const hkTransformf& bTa, const hkTransformf& bTc)
{
    hkVector4f* dst = reinterpret_cast<hkVector4f*>(&out);
    const hkVector4f* src = reinterpret_cast<const hkVector4f*>(&bTc);
    hkVector4f c0 = bTa.getRotation().getColumn<0>();
    hkVector4f c1 = bTa.getRotation().getColumn<1>();
    hkVector4f c2 = bTa.getRotation().getColumn<2>();
    const hkQuadFloat32 _tmp = _mm_unpacklo_ps(c0.m_quad, c1.m_quad);
    const hkQuadFloat32 _ctmp = _mm_shuffle_ps(_mm_unpackhi_ps(c0.m_quad, c1.m_quad), c2.m_quad, 0xe4);
    c0.m_quad = _mm_movelh_ps(_tmp, c2.m_quad);
    c1.m_quad = _mm_shuffle_ps(_mm_movehl_ps(c0.m_quad, _tmp), c2.m_quad, 0xd4);
    c2.m_quad = _ctmp;
    int i = 3;
    do {
        const hkVector4f& b = src[i];
        const hkQuadFloat32 b1 = _mm_shuffle_ps(b.m_quad, b.m_quad, 0x55);
        const hkQuadFloat32 b0 = _mm_shuffle_ps(b.m_quad, b.m_quad, 0x00);
        const hkQuadFloat32 b2 = _mm_shuffle_ps(b.m_quad, b.m_quad, 0xaa);
        const hkQuadFloat32 r1 = _mm_mul_ps(c1.m_quad, b1);
        const hkQuadFloat32 r0 = _mm_mul_ps(c0.m_quad, b0);
        const hkQuadFloat32 r2 = _mm_mul_ps(c2.m_quad, b2);
        dst[i].m_quad = _mm_add_ps(_mm_add_ps(r1, r0), r2);
    } while (--i >= 0);
    hkVector4f h;
    h.setSub(bTc.getTranslation(), bTa.getTranslation());
    {
        const hkRotationf& br = bTa.getRotation();
        hkVector4f bc0 = br.getColumn<0>();
        hkVector4f bc1 = br.getColumn<1>();
        hkVector4f bc2 = br.getColumn<2>();
        const hkQuadFloat32 _t = _mm_unpacklo_ps(bc0.m_quad, bc1.m_quad);
        const hkQuadFloat32 _ct = _mm_shuffle_ps(_mm_unpackhi_ps(bc0.m_quad, bc1.m_quad), bc2.m_quad, 0xe4);
        bc0.m_quad = _mm_movelh_ps(_t, bc2.m_quad);
        bc1.m_quad = _mm_shuffle_ps(_mm_movehl_ps(bc0.m_quad, _t), bc2.m_quad, 0xd4);
        bc2.m_quad = _ct;
        const hkQuadFloat32 b0 = _mm_shuffle_ps(h.m_quad, h.m_quad, 0x00);
        const hkQuadFloat32 b1 = _mm_shuffle_ps(h.m_quad, h.m_quad, 0x55);
        const hkQuadFloat32 b2 = _mm_shuffle_ps(h.m_quad, h.m_quad, 0xaa);
        out.getTranslation().m_quad = _mm_add_ps(_mm_add_ps(_mm_mul_ps(bc1.m_quad, b1), _mm_mul_ps(bc0.m_quad, b0)), _mm_mul_ps(bc2.m_quad, b2));
    }
}

template <typename ShapeCastT>
__forceinline bool shapeCastFilterAllows(
    ShapeCastT* sc,
    const hknpQueryFilterData& filterData,
    hkUint32 shapeKey,
    const hknpShape* childShape)
{
    const hknpCollisionFilter* filter = sc->m_query->m_filter;
    if (filter == nullptr) {
        return true;
    }
    hknpCollisionFilter::FilterInput inputA;
    inputA.m_filterData = hknpQueryFilterData();
    inputA.m_filterData.m_materialId = sc->m_query->m_filterData.m_materialId;
    inputA.m_filterData.m_collisionFilterInfo = sc->m_query->m_filterData.m_collisionFilterInfo;
    inputA.m_filterData.m_userData = sc->m_query->m_filterData.m_userData;
    inputA.m_body = sc->m_queryShapeInfo->m_body;
    inputA.m_rootShape = sc->m_queryShapeInfo->m_rootShape;
    inputA.m_parentShape = sc->m_queryShapeInfo->m_parentShape;
    inputA.m_shapeKey = sc->m_queryShapeInfo->m_shapeKeyPath.m_key;
    inputA.m_shape = sc->m_query->m_shape;

    hknpCollisionFilter::FilterInput inputB;
    inputB.m_filterData = filterData;
    inputB.m_body = sc->m_targetShapeInfo->m_body;
    inputB.m_rootShape = sc->m_targetShapeInfo->m_rootShape;
    inputB.m_parentShape = sc->m_shape;
    inputB.m_shapeKey = shapeKey;
    inputB.m_shape = childShape;

    return filter->isCollisionEnabled(hknpCollisionQueryType::SHAPE_CAST, !sc->m_queryAndTargetSwapped, inputA, inputB);
}

template <int USE_MASK, typename ShapeCastT>
__forceinline void castShapeBody(ShapeCastT* sc, const hknpShapeInstance& instance, hkInt32 instanceId)
{
    const hknpCompoundShape* compound = sc->m_shape;
    const hknpShape* childShape = instance.m_shape;
    hknpQueryFilterData filterData = *sc->m_targetShapeFilterData;
    hknpShapeKeyPath path = sc->m_targetShapeInfo->m_shapeKeyPath;
    path.append(static_cast<hkUint32>(instanceId), compound->m_numShapeKeyBits);

    if (sc->m_queryContext->m_shapeTagCodec != nullptr) {
        sc->m_targetShapeTagCodec->decode(
            instance.m_shapeTag,
            hknpCollisionQueryType::SHAPE_CAST,
            sc->m_targetShapeInfo->m_body,
            sc->m_targetShapeInfo->m_rootShape,
            compound,
            path.m_key,
            childShape,
            &filterData);

        if (!shapeCastFilterAllows(sc, filterData, path.m_key, childShape)) {
            return;
        }
    }

    hkTransformf childToWorld;
    _mulTransformTransform(childToWorld, *sc->m_targetShapeInfo->m_shapeToWorld, instance.m_transform);

    const hkVector4f zeroVec = hkVector4f::getConstant<HK_QUADREAL_0>();
    const hkSimdFloat32 zeroFrac = hkSimdFloat32::getConstant<HK_QUADREAL_0>();
    hknpShapeCastQuery localQuery = *sc->m_query;
    hkVector4f localDir;
    const hkRotationf& r = instance.m_transform.getRotation();
    hkVector4f c0 = r.getColumn<0>();
    hkVector4f c1 = r.getColumn<1>();
    hkVector4f c2 = r.getColumn<2>();
    {
        const hkQuadFloat32 _tmp = _mm_unpacklo_ps(c0.m_quad, c1.m_quad);
        const hkQuadFloat32 _ctmp = _mm_shuffle_ps(_mm_unpackhi_ps(c0.m_quad, c1.m_quad), c2.m_quad, (((3) << 6) | ((2) << 4) | ((1) << 2) | ((0))));
        c0.m_quad = _mm_movelh_ps(_tmp, c2.m_quad);
        c1.m_quad = _mm_shuffle_ps(_mm_movehl_ps(c0.m_quad, _tmp), c2.m_quad, (((3) << 6) | ((1) << 4) | ((1) << 2) | ((0))));
        c2.m_quad = _ctmp;
    }
    const hkQuadFloat32 bq = sc->m_query->m_ray.m_direction.m_quad;
    const hkQuadFloat32 b0 = _mm_shuffle_ps(bq, bq, 0x00);
    const hkQuadFloat32 b1 = _mm_shuffle_ps(bq, bq, 0x55);
    const hkQuadFloat32 b2 = _mm_shuffle_ps(bq, bq, 0xaa);
    localQuery.m_ray.m_origin = zeroVec;
    localDir.m_quad = _mm_add_ps(_mm_add_ps(_mm_mul_ps(c0.m_quad, b0), _mm_mul_ps(c1.m_quad, b1)), _mm_mul_ps(c2.m_quad, b2));
    localQuery.m_ray.setDirection(localDir, zeroFrac);
    hknpShapeQueryInfo childInfo;

    childInfo = *sc->m_targetShapeInfo;
    childInfo.m_shapeToWorld = &childToWorld;
    childInfo.m_parentShape = sc->m_shape;
    childInfo.m_shapeKeyPath = path;
    const hknpShapeKeyMask* childMask = nullptr;
    if (USE_MASK && sc->m_shapeKeyMask != nullptr) {
        childMask = sc->m_shapeKeyMask->m_childMasks[instanceId];
    }
    childInfo.m_shapeKeyMask = childMask;
    childInfo.m_convexRadius = childShape->m_convexRadius;

    const hkVector4f scale = instance.m_scale;
    if (!scale.allEqual<3>(hkVector4f::getConstant<HK_QUADREAL_1>(), hkSimdFloat32::getConstant<HK_QUADREAL_EPS>())) {
        int scaleMode = ~(instance.getFlags() >> 5) & 1;
        childInfo.m_isScaled = 1;
        childInfo.m_scale = scale;
        childInfo.m_offset.setZero();
        childInfo.m_scaleMode = scaleMode;
        if (childShape->m_flags & 1) {
            const hkcdVertex* verts = childShape->getVertices();
            int numVerts = childShape->m_numVertices;
            hknpShapeUtil::calcScalingParameters(
                static_cast<hknpShapeType::Enum>(childShape->getType()),
                verts,
                numVerts,
                static_cast<hknpShape::ScaleMode>(scaleMode),
                &childInfo.m_scale,
                &childInfo.m_convexRadius,
                &childInfo.m_offset);
        }
    }

    hkTransformf bToA;
    bToA._setMulInverseMul(childToWorld, *sc->m_queryShapeInfo->m_shapeToWorld);

    sc->m_queryContext->m_dispatcher->castShape(
        sc->m_queryContext,
        localQuery,
        *sc->m_queryShapeInfo,
        childShape,
        filterData,
        childInfo,
        bToA,
        sc->m_queryAndTargetSwapped,
        sc->m_collector,
        sc->m_startCollector);
}

template <typename ShapeCastT, typename NodeContextT, int USE_MASK>
__forceinline void processShapeCastLeaf(ShapeCastT* sc, const NodeContextT& leaf)
{
    if (USE_MASK) {
        const hknpShapeKeyMask* leafMask = sc->m_shapeKeyMask;
        if (leafMask != nullptr) {
            const hkInt32 index = leaf.m_index;
            if (((leafMask->m_enabledBits[index / 32] >> (index % 32)) & 1) == 0) {
                return;
            }
        }
    }

    const hknpCompoundShape* compound = sc->m_shape;
    const hkInt32 instanceId = leaf.getInstanceId();
    const hknpShapeInstance& instance = compound->m_instances[static_cast<hkInt16>(instanceId)];
    if ((static_cast<hkUint8>(instance.getFlags() >> 6) & 1) == 0) {
        return;
    }

    castShapeBody<USE_MASK>(sc, instance, instanceId);
}


// src: PC_PDB_2019 0x14152aa80
template <>
template <>
void hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage16>::processLeaf<hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::AabbCastWrapperExternal<hknpCompoundShapeInternals<hknpDynamicCompoundShapeInternals>::ShapeCast<0> > >(
    hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::AabbCastWrapperExternal<hknpCompoundShapeInternals<hknpDynamicCompoundShapeInternals>::ShapeCast<0> >& visitor,
    const hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage16>::NodeContext& leaf) const
{
    processShapeCastLeaf<hknpCompoundShapeInternals<hknpDynamicCompoundShapeInternals>::ShapeCast<0>, hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage16>::NodeContext, 0>(visitor.m_query, leaf);
}
