// Functions of bshavok/bhkCharacterController in the original source (src: PDB 1.10.155).
#define HKMASKALIGN_SPECIAL_MEMBERS
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_bhkCharacterController
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "hkcdRay.h"
#include <intrin.h>
#include "hknpCollisionTypes.h"
#include "shared/hknpThreadSafetyCheck.h"
#include "stddef.h"
#include "types/hkRefCountedProperties.h"
#include "types/bhkNPCollisionObject.h"

// @f4 0x141d9ce30  bshavok/bhkCharacterController.cpp:2208
#pragma push_macro("HKMASKALIGN_SPECIAL_MEMBERS")
#pragma push_macro("HK_MASKTOCMP_F")
namespace ns_bhkCharacterController_IsStep {
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_bhkCharacterController
#define HKMASKALIGN_SPECIAL_MEMBERS

class hkMonitorStream
{
  public:
    struct TimerCommand
    {
        const char *m_commandAndMonitor; // 0x00
        hkUint32 m_time0;                // 0x08
        hkUint32 m_time1;                // 0x0c
    };

    void timerCommand(const char *name)
    {
        if (m_end < m_capacityMinus16)
        {
            TimerCommand *h = (TimerCommand *)m_end;
            h->m_commandAndMonitor = name;
            h->m_time0 = (hkUint32)__rdtsc();
            m_end = reinterpret_cast<char *>(&h[1]);
        }
    }

    char *m_start;           // 0x00
    char *m_end;             // 0x08
    char *m_capacity;        // 0x10
    char *m_capacityMinus16; // 0x18
};

extern hkThreadLocalData<hkMonitorStream *> hkMonitorStream__m_instance;
extern "C" const char str_Et[]; // the timer end command ("Et")

class hknpShape;
class hknpShapeCollector;


template <typename T> struct hkRelArray
{
    hkUint16 m_size;   // 0x00
    hkUint16 m_offset; // 0x02

    T *begin() { return reinterpret_cast<T *>(reinterpret_cast<char *>(this) + m_offset); }
};

// src: PC_PDB_2019 (hknpQueryFilterData, 0x10 bytes)
struct hknpQueryFilterData
{
    hknpQueryFilterData() : m_materialId(0xffff), m_collisionFilterInfo(0), m_userData(0) {}

    hkUint16 m_materialId;                    // 0x00
    hkPadSpu<hkUint32> m_collisionFilterInfo; // 0x04
    hkPadSpu<hkUint64> m_userData;            // 0x08
};

// src: PC_PDB_2019 (hknpShapeKeyPath, 8 bytes)
struct hknpShapeKeyPath
{
    hknpShapeKeyPath() : m_key(0xffffffff), m_size(0) {}

    void reset()
    {
        m_key = 0xffffffff;
        m_size = 0;
    }

    hkUint32 m_key; // 0x00
    int m_size;     // 0x04
};

class hknpBody;

// src: PC_PDB_2019 (hknpShapeQueryInfo, 0x60 bytes)
extern const hkVector4f xmm_3f8000003f8000003f8000003f800000; // unit scale
extern const hkVector4f hkMath_hkSse_floatTwo; // 2.0 for reciprocal refinement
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
        m_shapeScale = xmm_3f8000003f8000003f8000003f800000;
        m_shapeScaleOffset.setZero();
        m_shapeConvexRadius = 0.0f;
    }

    hkPadSpu<const hknpBody *> m_body;             // 0x00
    hkPadSpu<const hknpShape *> m_rootShape;       // 0x08
    hkPadSpu<const hknpShape *> m_parentShape;     // 0x10
    hknpShapeKeyPath m_shapeKeyPath;               // 0x18
    hkPadSpu<const hkTransformf *> m_shapeToWorld; // 0x20
    hkPadSpu<const void *> m_shapeKeyMask;         // 0x28
    hkPadSpu<hkReal> m_shapeConvexRadius;          // 0x30
    hkPadSpu<hkUint32> m_shapeIsScaled;            // 0x34
    hkPadSpu<hkUint32> m_shapeScaleMode;           // 0x38
    hkVector4f m_shapeScale;                       // 0x40
    hkVector4f m_shapeScaleOffset;                 // 0x50
};

class hknpTriangleShape;

// src: PC_PDB_2019 (hknpCollisionQueryContext, 0x28 bytes)
class hknpCollisionQueryDispatcherBase;
class hknpShapeTagCodec;
struct hknpCollisionQueryContext
{
    hknpCollisionQueryContext(hknpTriangleShape *queryTriangle, hknpTriangleShape *targetTriangle)
        : m_dispatcher(0), m_shapeTagCodec(0), m_queryTriangle(queryTriangle), m_targetTriangle(targetTriangle),
          m_externallyAllocatedTriangles(true)
    {
    }

    const hknpCollisionQueryDispatcherBase* m_dispatcher;                // 0x00
    const hknpShapeTagCodec* m_shapeTagCodec;             // 0x08
    hknpTriangleShape *m_queryTriangle;      // 0x10
    hknpTriangleShape *m_targetTriangle;     // 0x18
    hkBool32 m_externallyAllocatedTriangles; // 0x20
};

// src: PC_PDB_2019 (hknpCollisionQuery, 0x20 bytes)
struct hknpCollisionQuery
{
    hknpCollisionQuery()
    {
        m_filter = 0;
        m_levelOfDetail = 0;
    }

    hkPadSpu<const void *> m_filter;  // 0x00
    hknpQueryFilterData m_filterData; // 0x08
    hkUint8 m_levelOfDetail;          // 0x18
};

// src: PC_PDB_2019 (hknpRayCastQuery, 0x60 bytes)
struct hknpRayCastQuery : public hknpCollisionQuery
{
    hknpRayCastQuery(const hkVector4f &start, const hkVector4f &end)
    {
        setStartEnd(start, end);
        m_flags = 0;
    }

    // Q14: Keep the reciprocal refinement and sign mask explicit.
    void setStartEnd(const hkVector4f &start, const hkVector4f &end)
    {
        hkVector4f dir;
        dir.setSub(end, start);
        hkVector4f direction;
        direction.setXYZ_W(dir, hkSimdFloat32::getConstant<HK_QUADREAL_1>());
        hkVector4f zero;
        zero.m_quad = _mm_setzero_ps();
        direction.zeroIfTrue(zero.equal(direction));

        hkVector4f invDir;
        const hkQuadFloat32 equalsZero = zero.equal(direction).m_mask;
        const hkQuadFloat32 rb = _mm_rcp_ps(direction.m_quad);
        const hkQuadFloat32 rbr = _mm_mul_ps(direction.m_quad, rb);
        const hkQuadFloat32 d = _mm_sub_ps(hkMath_hkSse_floatTwo.m_quad, rbr);
        const hkQuadFloat32 e = _mm_mul_ps(rb, d);
        hkQuadFloat32 huge = _mm_set_ps1(3.40282e+38f);
        const __m128i mask = _mm_slli_epi32(_mm_srli_epi32(_mm_castps_si128(direction.m_quad), 31), 31);
        huge = _mm_xor_ps(huge, _mm_castsi128_ps(mask));
        invDir.m_quad = _mm_or_ps(_mm_and_ps(equalsZero, huge), _mm_andnot_ps(equalsZero, e));
        invDir.setInt24W(direction.greaterEqualZero().getMask<hkVector4ComparisonMask::MASK_XYZ>());
        m_ray.m_direction = direction;
        m_ray.m_invDirection = invDir;
        m_ray.m_origin = start;
    }

    hkcdRay m_ray;    // 0x20
    hkUint32 m_flags; // 0x50
};

// src: PC_PDB_2019 (hknpCollisionResult, 0x60 bytes)
struct hknpCollisionResult
{
    struct BodyInfo
    {
        BodyInfo() {}

        void reset()
        {
            m_bodyId = 0x7fffffff;
            m_shapeKey = 0xffffffff;
            m_shapeMaterialId = 0xffff;
            m_shapeCollisionFilterInfo = 0;
            m_shapeUserData = 0;
        }

        hkUint32 m_bodyId;                             // 0x00
        hkUint16 m_shapeMaterialId;                    // 0x04
        hkUint32 m_shapeKey;                           // 0x08
        hkPadSpu<hkUint32> m_shapeCollisionFilterInfo; // 0x0c
        hkPadSpu<hkUint64> m_shapeUserData;            // 0x10
    };

    hknpCollisionResult() { reset(); }

    void reset()
    {
        m_queryType = 0;
        m_hitResult = 0;
        m_position.setZero();
        m_normal.setZero();
        m_fraction = 3.40282e38f;
        m_queryBodyInfo.reset();
        m_hitBodyInfo.reset();
    }

    hkVector4f m_position;          // 0x00
    hkVector4f m_normal;            // 0x10
    hkPadSpu<float> m_fraction;     // 0x20
    BodyInfo m_queryBodyInfo;       // 0x28
    BodyInfo m_hitBodyInfo;         // 0x40
    int m_queryType;                // 0x58
    hkPadSpu<hkUint32> m_hitResult; // 0x5c
};

// src: PC_PDB_2019 (hknpCollisionQueryCollector, 0x20 bytes)
class hknpCollisionQueryCollector : public hkBaseObject
{
  public:
    hknpCollisionQueryCollector() : m_hints(0), m_earlyOutThreshold(hkSimdFloat32::getConstant<HK_QUADREAL_HIGH>()) {}
    virtual ~hknpCollisionQueryCollector() {}

    virtual void reset() = 0;
    virtual void addHit(const hknpCollisionResult &hit) = 0;
    virtual bool hasHit() const = 0;
    virtual int getNumHits() const = 0;
    virtual const hknpCollisionResult *getHits() const = 0;

    int m_hints;                       // 0x08
    hkSimdFloat32 m_earlyOutThreshold; // 0x10
};

// src: PC_PDB_2019 (hknpClosestHitCollector, 0x90 bytes)
class hknpClosestHitCollector : public hknpCollisionQueryCollector
{
  public:
    hknpClosestHitCollector() : m_hasHit(false) {}

    virtual void reset()
    {
        m_earlyOutThreshold = hkSimdFloat32::getConstant<HK_QUADREAL_HIGH>();
        m_hit.reset();
        m_hasHit = false;
    }
    virtual void addHit(const hknpCollisionResult &hit);
    virtual bool hasHit() const { return m_hasHit; }
    virtual int getNumHits() const;
    virtual const hknpCollisionResult *getHits() const;

    hknpCollisionResult m_hit; // 0x20
    hkBool m_hasHit;           // 0x80
};

// src: PC_PDB_2019 (hknpAnyHitCollector: a closest-hit collector with the any-hit hint)
class hknpAnyHitCollector : public hknpClosestHitCollector
{
  public:
    hknpAnyHitCollector() { m_hints |= 1; }

    virtual void addHit(const hknpCollisionResult &hit);
};

// src: PC_PDB_2019 (hknpShape, 0x30 bytes)
class hknpShape : public hkReferencedObject
{
  public:
    enum FlagsEnum
    {
        IS_COMPOSITE_SHAPE = 1 << 2,
        IS_QUAD = 1 << 12
    };

    virtual hknpShapeType::Enum getType() const;
    virtual void calcSize();
    virtual void calcAabb();
    virtual void getMutationSignals();
    virtual void getNumberOfSupportVertices();
    virtual void getSupportVertices();
    virtual void getSupportingVertex();
    virtual void convertVertexIdsToVertices();
    virtual void getNumberOfFaces();
    virtual void getFaceInfo();
    virtual void getFaceVertices();
    virtual void getSupportingFace();
    virtual void calcMinAngleBetweenFaces();
    virtual void getSignedDistances();
    virtual void getSignedDistanceContacts();
    virtual void createShapeKeyMask();
    virtual void getShapeKeys();
    virtual void getLeafShapes(const hkUint32 *keys, int numKeys, hknpShapeCollector *collector) const;
    virtual void castRayImpl(hknpCollisionQueryContext *queryContext, const hknpRayCastQuery &query,
                             const hknpQueryFilterData &targetShapeFilterData,
                             const hknpShapeQueryInfo &targetShapeInfo, hknpCollisionQueryCollector *collector) const;

    // Q14: Inline the Havok query and triangle setup helpers at the point of use.
    __forceinline void castRay(const hknpRayCastQuery &query, const hkTransformf &shapeToWorld,
                               hknpCollisionQueryCollector *collector) const;

    hkUint16 m_flags;          // 0x10
    hkUint8 m_numShapeKeyBits; // 0x12
    hkUint8 m_dispatchType;    // 0x13
    float m_convexRadius;      // 0x14
    hkUint64 m_userData;       // 0x18
    hkRefCountedProperties* m_properties;        // 0x20
    hkUint64 unk28;            // 0x28
};

// src: PC_PDB_2019 (hknpTriangleShape: a convex polytope with its vertices and planes)
class hknpTriangleShape : public hknpShape
{
  public:
    __forceinline void setVertices(const hkVector4f &a, const hkVector4f &b, const hkVector4f &c, const hkVector4f &d)
    {
        hkVector4f *vertices = m_vertices.begin();
        hkVector4f *planes = m_planes.begin();

        hkVector4f ab;
        ab.setSub(b, a);
        hkVector4f ac;
        ac.setSub(c, a);
        hkVector4f plane;
        plane.setCross(ab, ac);
        // Q14: Form the plane products together. Keep the x splat in a vector and y and z as raw lanes.
        const __m128 d2 = _mm_mul_ps(plane.m_quad, a.m_quad);
        const __m128 sq = _mm_mul_ps(plane.m_quad, plane.m_quad);
        struct Components
        {
            hkVector4f x;
            __m128 y;
            __m128 z;
        };
        const Components parts = {hkVector4f(_mm_shuffle_ps(sq, sq, 0)), _mm_shuffle_ps(sq, sq, 0x55),
                                  _mm_shuffle_ps(sq, sq, 0xaa)};
        const hkSimdFloat32 len2 = hkSimdFloat32::convert(_mm_add_ps(_mm_add_ps(parts.x.m_quad, parts.y), parts.z));
        const hkQuadFloat32 xyD = _mm_add_ps(_mm_shuffle_ps(d2, d2, 0x55), _mm_shuffle_ps(d2, d2, 0));
        const hkSimdFloat32 distance = hkSimdFloat32::convert(_mm_add_ps(_mm_shuffle_ps(d2, d2, 0xaa), xyD));

        const hkSimdFloat32 invLength = len2.sqrtInverse();
        plane.setW(-distance);
        plane.mul(invLength);

        vertices[0] = a;
        vertices[1] = b;
        vertices[2] = c;
        vertices[3] = d;
        vertices[0].setInt24W(0);
        vertices[1].setInt24W(1);
        vertices[2].setInt24W(2);
        vertices[3].setInt24W(3);

        planes[0] = plane;
        planes[1].setNeg<4>(plane);
        planes[2] = plane;
        planes[3] = plane;
    }

    hkRelArray<hkVector4f> m_vertices; // 0x30
    hkUint32 unk34;                    // 0x34
    hkUint64 unk38;                    // 0x38
    hkRelArray<hkVector4f> m_planes;   // 0x40
    hkUint32 unk44;                    // 0x44
    hkUint64 unk48;                    // 0x48
};

// src: PC_PDB_2019 (hknpInplaceTriangleShape, 0xf0 bytes)
class hknpInplaceTriangleShape
{
  public:
    hknpInplaceTriangleShape(float radius);

    hknpTriangleShape *getTriangleShape() { return reinterpret_cast<hknpTriangleShape *>(m_buffer); }

    __declspec(align(16)) hkUint8 m_buffer[0xf0];
};

__forceinline void hknpShape::castRay(const hknpRayCastQuery &query, const hkTransformf &shapeToWorld,
                                      hknpCollisionQueryCollector *collector) const
{
    hkMonitorStream *stream = hkMonitorStream__m_instance.getData();
    stream->timerCommand("TtCastRay");
    hknpInplaceTriangleShape targetTriangle(0.0f);
    hknpCollisionQueryContext queryContext(0, targetTriangle.getTriangleShape());
    hknpQueryFilterData filterData;
    hknpShapeQueryInfo queryShapeInfo;
    queryShapeInfo.m_shapeToWorld = &shapeToWorld;
    collector->m_earlyOutThreshold.setMin(collector->m_earlyOutThreshold, query.m_ray.m_direction.getComponent<3>());
    castRayImpl(&queryContext, query, filterData, queryShapeInfo, collector);
    if (!queryContext.m_externallyAllocatedTriangles)
    {
        queryContext.m_queryTriangle->removeReference();
        queryContext.m_targetTriangle->removeReference();
    }
    stream->timerCommand(str_Et);
}

// src: PC_PDB_2019 (hknpShapeTagPathEntry, 0x20 bytes)
struct hknpShapeTagPathEntry
{
    hkUint16 m_shapeTag;
    const hknpShape *m_parentShape;
    hkUint32 m_shapeKey;
    const hknpShape *m_shape;
};
// src: PC_PDB_2019 (hkFixedInplaceArray)
template <typename T, int N> struct hkFixedInplaceArray
{
    hkFixedInplaceArray() : m_size(0) {}

    void clear() { m_size = 0; }

    T m_data[N];
    int m_size;
};

// src: PC_PDB_2019 (hknpShapeCollector, 0xc50 bytes)
class hknpShapeCollector
{
  public:
    enum Flags
    {
        IS_TRANSLATION_ZERO = 1 << 0,
        IS_ROTATION_IDENTITY = 1 << 2,
        IS_LEAF = 1 << 3,
        IS_TRIANGLE = 1 << 4
    };

    explicit hknpShapeCollector(hknpTriangleShape *triangleShapePrototype)
        : m_triangleShapePrototype(triangleShapePrototype)
    {
    }

    __forceinline void reset(const hkTransformf &bodyToWorld)
    {
        m_shapeOut = 0;
        m_parentShape = 0;
        m_parentShapeKeyPath.reset();
        m_transformOut = bodyToWorld;
        m_scaleOut = hkVector4f::getConstant<HK_QUADREAL_1>();
        m_shapeTagPath.clear();
        m_flags = IS_LEAF;
        if (bodyToWorld.getRotation().isApproximatelyEqualSimd(hkMatrix3f::getIdentity(),
                                                               hkSimdFloat32::getConstant<HK_QUADREAL_EPS>()))
        {
            m_flags |= IS_ROTATION_IDENTITY;
            if (bodyToWorld.getTranslation().allEqual<3>(hkVector4f::getZero(),
                                                         hkSimdFloat32::getConstant<HK_QUADREAL_EPS>()))
            {
                m_flags |= IS_TRANSLATION_ZERO;
            }
        }
        for (int i = 0; i < 10; i++)
        {
            m_shapeTags[i] = 0xffff;
        }
    }

    __forceinline void prepareShape()
    {
        if (m_flags & IS_TRIANGLE)
        {
            hknpTriangleShape *triangle = m_triangleShapePrototype;
            const hkUint16 flags = m_trianglesFlags[0];
            triangle->setVertices(m_vertices[0], m_vertices[1], m_vertices[2], m_vertices[3]);
            triangle->m_flags = flags;
            triangle->m_convexRadius = m_convexRadius;
            triangle->m_userData = m_parentShape->m_userData;
            if (!(flags & hknpShape::IS_QUAD))
            {
                hkVector4f *vertices = triangle->m_vertices.begin();
                vertices[3] = vertices[0];
            }
            m_shapeOut = triangle;
        }
        m_shapeTagOut = m_shapeTags[0];
    }

    hkTransformf m_transformOut;                                  // 0x000
    hkVector4f m_scaleOut;                                        // 0x040
    hkUint32 m_flags;                                             // 0x050
    const hknpShape *m_shapeOut;                                  // 0x058
    hkUint16 m_shapeTagOut;                                       // 0x060
    hknpTriangleShape *m_triangleShapePrototype;                  // 0x068
    const hknpShape *m_parentShape;                               // 0x070
    hknpShapeKeyPath m_parentShapeKeyPath;                        // 0x078
    hkFixedInplaceArray<hknpShapeTagPathEntry, 8> m_shapeTagPath; // 0x080
    hkVector4f m_vertices[40];                                    // 0x190
    hkUint16 m_shapeTags[10];                                     // 0x410
    hkUint16 m_trianglesFlags[10];                                // 0x424
    hkReal m_convexRadius;                                        // 0x438
    __declspec(align(16)) hkUint8 m_shapeBuffer[2048];            // 0x440
    int m_debugNumShapesStored;                                   // 0xc40
};

extern const float real_3c23d70a; // the convex radius of the collector's triangle

// src: PC_PDB_2019 (hknpShapeCollectorWithInplaceTriangle: a collector with its own triangle)
class hknpShapeCollectorWithInplaceTriangle : public hknpShapeCollector
{
  public:
    hknpShapeCollectorWithInplaceTriangle()
        : hknpShapeCollector(m_inplaceTriangle.getTriangleShape()), m_inplaceTriangle(real_3c23d70a)
    {
    }

    hknpInplaceTriangleShape m_inplaceTriangle; // 0xc50
};

// src: PC_PDB_2019 (hknpBody, 0x90 bytes)
class hknpBody
{
  public:
    const hkTransformf &getTransform() const { return m_transform; }

    hkTransformf m_transform;       // 0x00
    hkUint32 m_flags;               // 0x40
    hkUint32 m_collisionFilterInfo; // 0x44
    const hknpShape *m_shape;       // 0x48
    hkUint64 unk50, unk58, unk60, unk68, unk70, unk78, unk80, unk88;
};


// src: PC_PDB_2019 (hknpWorld: the bodies at 0x20, m_threadSafetyCheck at 0x690)
class hknpWorld : public hkReferencedObject
{
  public:
    const hknpBody &getBody(int bodyId)
    {
        m_threadSafetyCheck.acquireReadAccess();
        const hknpBody &body = m_bodies[bodyId];
        m_threadSafetyCheck.releaseReadAccess();
        return body;
    }

    hkUint64 unk010, unk018;
    hkArray<hknpBody> m_bodies; // 0x20
    hkUint64 unk030, unk038, unk040, unk048, unk050, unk058, unk060, unk068;
    hkUint64 unk070, unk078, unk080, unk088, unk090, unk098, unk0a0, unk0a8;
    hkUint64 unk0b0, unk0b8, unk0c0, unk0c8, unk0d0, unk0d8, unk0e0, unk0e8;
    hkUint64 unk0f0, unk0f8, unk100, unk108, unk110, unk118, unk120, unk128;
    hkUint64 unk130, unk138, unk140, unk148, unk150, unk158, unk160, unk168;
    hkUint64 unk170, unk178, unk180, unk188, unk190, unk198, unk1a0, unk1a8;
    hkUint64 unk1b0, unk1b8, unk1c0, unk1c8, unk1d0, unk1d8, unk1e0, unk1e8;
    hkUint64 unk1f0, unk1f8, unk200, unk208, unk210, unk218, unk220, unk228;
    hkUint64 unk230, unk238, unk240, unk248, unk250, unk258, unk260, unk268;
    hkUint64 unk270, unk278, unk280, unk288, unk290, unk298, unk2a0, unk2a8;
    hkUint64 unk2b0, unk2b8, unk2c0, unk2c8, unk2d0, unk2d8, unk2e0, unk2e8;
    hkUint64 unk2f0, unk2f8, unk300, unk308, unk310, unk318, unk320, unk328;
    hkUint64 unk330, unk338, unk340, unk348, unk350, unk358, unk360, unk368;
    hkUint64 unk370, unk378, unk380, unk388, unk390, unk398, unk3a0, unk3a8;
    hkUint64 unk3b0, unk3b8, unk3c0, unk3c8, unk3d0, unk3d8, unk3e0, unk3e8;
    hkUint64 unk3f0, unk3f8, unk400, unk408, unk410, unk418, unk420, unk428;
    hkUint64 unk430, unk438, unk440, unk448, unk450, unk458, unk460, unk468;
    hkUint64 unk470, unk478, unk480, unk488, unk490, unk498, unk4a0, unk4a8;
    hkUint64 unk4b0, unk4b8, unk4c0, unk4c8, unk4d0, unk4d8, unk4e0, unk4e8;
    hkUint64 unk4f0, unk4f8, unk500, unk508, unk510, unk518, unk520, unk528;
    hkUint64 unk530, unk538, unk540, unk548, unk550, unk558, unk560, unk568;
    hkUint64 unk570, unk578, unk580, unk588, unk590, unk598, unk5a0, unk5a8;
    hkUint64 unk5b0, unk5b8, unk5c0, unk5c8, unk5d0, unk5d8, unk5e0, unk5e8;
    hkUint64 unk5f0, unk5f8, unk600, unk608, unk610, unk618, unk620, unk628;
    hkUint64 unk630, unk638, unk640, unk648, unk650, unk658, unk660, unk668;
    hkUint64 unk670, unk678, unk680, unk688;
    hknpThreadSafetyCheck m_threadSafetyCheck; // 0x690
};

// src: PC_PDB_2019 (hknpBSWorld)
class hknpBSWorld : public hknpWorld
{
};

// src: PC_PDB_2019 (bhkWorld: spWorldNP at 0x60)
class bhkWorld
{
  public:
    hkUint64 unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38, unk40, unk48, unk50, unk58;
    hkRefPtr<hknpBSWorld> spWorldNP; // 0x60
};

class bhkCharacterController;

// src: PC_PDB_2019 (bhkICharOrientationController: the step queries of the orientation controller)
class bhkICharOrientationController
{
  public:
    virtual ~bhkICharOrientationController();
    virtual void SetSizeImpl();
    virtual void UpdateSupportQueryLocationsImpl();
    virtual void AddToClosestSupportImpl();
    virtual int GetStepSurface(bhkCharacterController *apController, const hkVector4f &arContactPos,
                               hkVector4f &arPosition); // 20
    virtual void AdjustMovingBumpedObjectImpl();
    virtual void ApplyRotationForBumpedCharacterImpl();
    virtual bool RejectStep(bhkCharacterController *apController, float afMaxStep, float afContactHeight, int aiSurface,
                            bool *apbAbove); // 38
};

class hknpCharacterState
{
  public:
    enum hknpCharacterStateType
    {
        HK_CHARACTER_ON_GROUND = 0,
        HK_CHARACTER_JUMPING = 1,
        HK_CHARACTER_IN_AIR = 2
    };
};

// src: PC_PDB_2019 (hknpCharacterContext, 0x60 bytes)
class hknpCharacterContext : public hkReferencedObject
{
  public:
    hknpCharacterState::hknpCharacterStateType getState() const;

    hkUint64 unk10, unk18, unk20, unk28, unk30, unk38, unk40, unk48, unk50, unk58;
};

// src: PC_PDB_2019 (hknpCharacterProxy::Contact, 0x40 bytes)
class hknpCharacterProxy
{
  public:
    struct Contact
    {
        hkVector4f m_position;           // 0x00
        hkVector4f m_normal;             // 0x10
        float m_distance;                // 0x20
        float m_fraction;                // 0x24
        int m_bodyB;                     // 0x28
        hkUint32 m_shapeKeyB;            // 0x2c
        hkUint32 m_shapeKeyA;            // 0x30
        hkUint32 m_collisionFilterInfoB; // 0x34
        hkBool m_debugWasBodyBRemoved;   // 0x38
    };
};

// src: PC_PDB_2019 (bhkUtilFunctions)
namespace bhkUtilFunctions
{
unsigned int GetMaterialForShape(const hknpShape *apShape, unsigned int auiShapeKey);
bool GetMaterialIsStairs(unsigned int auiMaterial);
}

// src: PC_PDB_2019 (bhkCharacterController, 0x450 bytes; virtual slots by their offsets)
class bhkCharacterController
{
  public:
    virtual void v000();
    virtual void DeleteThis();
    virtual void GetRTTI();
    virtual void v018();
    virtual void v020();
    virtual void IsSwitchNode();
    virtual void IsFadeNode();
    virtual void IsMultiBoundNode();
    virtual void IsGeometry();
    virtual void IsTriStrips();
    virtual void IsTriShape();
    virtual void IsDynamicTriShape();
    virtual void IsSegmentedTriShape();
    virtual void IsSubIndexTriShape();
    virtual void IsNiGeometry();
    virtual void IsNiTriBasedGeom();
    virtual void IsNiTriShape();
    virtual void IsParticlesGeom();
    virtual void IsParticleSystem();
    virtual void IsLinesGeom();
    virtual void IsLight();
    virtual void IsBhkNiCollisionObject();
    virtual void IsBhkBlendCollisionObject();
    virtual void IsBhkRigidBody();
    virtual void IsBhkLimitedHingeConstraint();
    virtual void IsbhkNPCollisionObject();
    virtual void CreateClone();
    virtual void LoadBinary();
    virtual void LinkObject();
    virtual void RegisterStreamables();
    virtual void SaveBinary();
    virtual void IsEqual();
    virtual void ProcessClone();
    virtual void PostLinkObject();
    virtual void StreamCanSkip();
    virtual void GetStreamableRTTI();
    virtual void GetBlockAllocationSize();
    virtual void GetGroup();
    virtual void SetGroup();
    virtual void IsNiControllerManager();
    virtual void SetSceneGraphObject();
    virtual void UpdateWorldData();
    virtual void Initialize();
    virtual void Convert();
    virtual void LockMotionImpl();
    virtual void CreateInstance();
    virtual void AddToWorld();
    virtual void RemoveFromWorld();
    virtual void SetCollisionFilterInfo();
    virtual void GetKeepDistanceImpl();
    virtual void InitPhysicsSystemImpl();
    virtual void GetPositionImpl(hkVector4f &arPosition, bool abApplyCenterOffset) const; // 198
    virtual void SetPositionImpl();
    virtual void GetPredictedPositionImpl();
    virtual void ClearPreviousStepCachedDataImpl();
    virtual void GetTransformImpl();
    virtual void SetTransformImpl();
    virtual void GetLinearVelocityImpl();
    virtual void SetLinearVelocityImpl();
    virtual void CheckPenetrationImpl();
    virtual void IntegrateStepImpl();
    virtual void FinishMoveImpl();
    virtual void CheckSupportImpl();
    virtual void SetWorldImpl();
    virtual bhkWorld *GetWorldImpl() const; // 200
    virtual void GetBodyIdImpl();
    virtual const hknpBody *GetBodyImpl() const; // 210

  protected:
    bool IsStep(hknpCharacterProxy::Contact const &arResult);
    static bool IsShapeConsideredPenetrating(const hknpBSWorld *apWorld, const hknpShape *apShape, bool abCheckStep,
                                             bool abAbove, unsigned int auiShapeKey);

  public:
    hkUint64 unk008;
    hkUint64 unk010;
    hkUint64 unk018;
    hkUint64 unk020;
    hkUint64 unk028;
    hkUint64 unk030;
    hkUint64 unk038;
    hkUint64 unk040;
    hkUint64 unk048;
    hkUint64 unk050;
    hkUint64 unk058;
    hkUint64 unk060;
    hkUint64 unk068;
    hkUint64 unk070;
    hkUint64 unk078;
    hkUint64 unk080;
    hkUint64 unk088;
    hkUint64 unk090;
    hkUint64 unk098;
    hkUint64 unk0a0;
    hkUint64 unk0a8;
    hkUint64 unk0b0;
    hkUint64 unk0b8;
    hkUint64 unk0c0;
    hkUint64 unk0c8;
    hkUint64 unk0d0;
    hkUint64 unk0d8;
    hkUint64 unk0e0;
    hkUint64 unk0e8;
    hkUint64 unk0f0;
    hkUint64 unk0f8;
    hkUint64 unk100;
    hkUint64 unk108;
    hkUint64 unk110;
    hkUint64 unk118;
    hkUint64 unk120;
    hkUint64 unk128;
    hkUint64 unk130;
    hkUint64 unk138;
    hkVector4f ForwardVec;       // 140
    hkVector4f StepInfo;         // 150
    hkVector4f OutVelocity;      // 160
    hkVector4f InitialVelocity;  // 170
    hkVector4f VelocityMod;      // 180
    hkVector4f Direction;        // 190
    hkVector4f RotCenter;        // 1a0
    hkVector4f PushDelta;        // 1b0
    hkVector4f FakeSupportStart; // 1c0
    hkVector4f hkUp;             // 1d0
    hkVector4f hkSupportNorm;    // 1e0
    hkVector4f unk1f0;
    hkVector4f unk200;
    hkVector4f unk210; // CollisionBound
    hkVector4f unk220;
    hkVector4f unk230;
    hkVector4f unk240;                               // BumperCollisionBound
    float CachedLinearVelocity[3];                   // 250
    float RemainderDeltaWS[3];                       // 25c
    bhkICharOrientationController *pOrientationCtrl; // 268
    hkUint64 unk270;
    hkUint64 unk278;
    hkVector4f unk280;
    hkVector4f unk290;            // SurfaceInfo
    hknpCharacterContext Context; // 2a0
    hkUint32 iFlags;              // 300
    hkUint32 eWantState;          // 304
    float fVelocityTime;
    float fRotMod;
    float fRotModTime;
    float fCalculatePitchTimer;
    float fAcrobatics;
    float fCenter;
    float fWaterHeight;
    float fJumpHeight;
    float fFallStartHeight; // 328
    float fFallTime;
    float fGravity;
    float fPitchAngle;
    float fRollAngle;
    float fPitchMult;
    float fScale;
    float fSwimFloatHeight;
    float fActorHeight;
    float fSpeedPct;
    hkUint32 iPushCount;
    hkUint32 eShapeType;
    hkUint32 eSizedShapeType;
    hkUint64 spShapes[2]; // 360
    float fRadius;        // 370
    float fHeight;
    float fDestRadius;
    float fLODDistance;
    hkUint32 eSize;
    hkUint32 iPriority;
    hkInt32 iSupportCount;
    bhkNPCollisionObject* spSupportBody; // 390
    float fBumpedForce;
    bhkNPCollisionObject* spBumpedBody; // 3a0
    bhkNPCollisionObject* spBumpedCharCollisionObject;
    hkUint64 unk3b0;
    hkUint64 unk3b8;
    hkUint64 unk3c0;
    hkUint64 unk3c8;
    hkUint64 unk3d0;
    hkUint64 unk3d8;
    void *pUserData; // 3e0
    hkUint64 unk3e8;
    hkUint64 unk3f0;
    hkUint64 unk3f8;
    hkUint64 unk400;
    hkUint64 unk408;
    hkUint64 unk410;
    float fMaxSlope; // 418
    hkUint32 eSupportMaterial;
    hkUint32 eSupportLayer;
    float fStepHeight;   // 424
    float StepHeightMod; // 428
    float StepHeightModTimer;
    const float fCastDepthC; // 430
    hkUint32 iNumCollisions;
    hkUint32 uiStickyCollisionGroup;
    bool bAllSurfacesStopped;
    bool bStickyCollisions;
    bool bFakeSupport;
    bool bCalculatePitch;
    bool bUseBumper;
    bool bHasBumper;
    bool bInAirPreMove;
};

extern const float real_3eaaaaab; // the share of the step height a contact may rise before the orientation check

// src: PC_PDB_2019 0x141d9ce30
bool bhkCharacterController::IsStep(hknpCharacterProxy::Contact const &arResult)
{
    static_assert(offsetof(bhkCharacterController, Context) == 0x2a0, "context");
    static_assert(offsetof(bhkCharacterController, iFlags) == 0x300, "flags");
    static_assert(offsetof(bhkCharacterController, fStepHeight) == 0x424, "step");
    static_assert(offsetof(bhkCharacterController, fCastDepthC) == 0x430, "depth");
    const hknpBSWorld *pWorld = GetWorldImpl()->spWorldNP;
    const hknpBody *pCharBody = GetBodyImpl();
    const hknpBody &body = const_cast<hknpBSWorld *>(pWorld)->getBody(arResult.m_bodyB);

    bool bIsStep = false;
    if (Context.getState() == hknpCharacterState::HK_CHARACTER_ON_GROUND ||
        Context.getState() == hknpCharacterState::HK_CHARACTER_IN_AIR)
    {
        if (body.m_flags & 5)
        {
            bool bstairMaterialOnly = false;
            if (body.m_flags & 3)
            {
                const hknpShape *pStairShape = body.m_shape;
                bool bNotStairs = true;
                if (pStairShape)
                    bNotStairs = !bhkUtilFunctions::GetMaterialIsStairs(
                        bhkUtilFunctions::GetMaterialForShape(pStairShape, arResult.m_shapeKeyB));
                bIsStep = !bNotStairs;
            }
            if (!bIsStep && (pCharBody->m_flags & 3) && (body.m_flags & 3))
            {
                const hknpShape *pShape = body.m_shape;
                float fCharRadius = fRadius;
                if (pCharBody->m_shape->getType() == hknpShapeType::CAPSULE)
                    fCharRadius = pCharBody->m_shape->m_convexRadius;

                hkVector4f contactPos = arResult.m_position;
                const hkSimdFloat32 contactHeight = contactPos.getComponent(2);
                hkVector4f rayFrom;
                GetPositionImpl(rayFrom, true);
                const int iSurface = pOrientationCtrl->GetStepSurface(this, contactPos, rayFrom);

                hkVector4f contactNorm;
                contactNorm.setSub(rayFrom, contactPos);
                contactNorm(2) = 0.0f;
                contactNorm.normalize<3>();
                if (arResult.m_normal.dot<3>(contactNorm).getReal() < 0.0f && !(iFlags & 1))
                    bstairMaterialOnly = true;

                if (iSurface == -1)
                    rayFrom(2) += fStepHeight + StepHeightMod;

                contactPos(2) = rayFrom.getComponent(2).getReal();
                const float fRise = contactHeight.getReal() - rayFrom.getComponent(2).getReal();
                const float fMaxStep = fStepHeight * (1.0f / 3.0f);
                bool bAbove = fRise > 0.0f;
                if (fRise > fMaxStep && !bstairMaterialOnly)
                    bstairMaterialOnly =
                        pOrientationCtrl->RejectStep(this, fMaxStep, contactHeight.getReal(), iSurface, &bAbove);
                if (!bstairMaterialOnly)
                {
                    bool bHit = false;
                    if (arResult.m_shapeKeyB != 0xffffffff && (pShape->m_flags & hknpShape::IS_COMPOSITE_SHAPE))
                    {
                        hknpShapeCollectorWithInplaceTriangle leafShapeCollector;
                        leafShapeCollector.reset(body.getTransform());
                        pShape->getLeafShapes(&arResult.m_shapeKeyB, 1, &leafShapeCollector);
                        if (static_cast<bool>((leafShapeCollector.m_flags >> 4) & 1))
                        {
                            if (!leafShapeCollector.m_shapeOut)
                            {
                                leafShapeCollector.prepareShape();
                            }
                            const hknpShape *pLeafShape = leafShapeCollector.m_shapeOut;

                            hkVector4f from = contactPos;
                            from(0) += contactNorm.getComponent(0).getReal() * fCastDepthC;
                            from(1) += contactNorm.getComponent(1).getReal() * fCastDepthC;
                            hkVector4f to = contactPos;
                            to(0) -= contactNorm.getComponent(0).getReal() * fCastDepthC;
                            to(1) -= contactNorm.getComponent(1).getReal() * fCastDepthC;
                            hkVector4f fromInShapeSpace;
                            fromInShapeSpace.setTransformedInversePos(leafShapeCollector.m_transformOut, from);
                            hkVector4f toInShapeSpace;
                            toInShapeSpace.setTransformedInversePos(leafShapeCollector.m_transformOut, to);

                            hknpAnyHitCollector collector;
                            hknpRayCastQuery rayQuery(fromInShapeSpace, toInShapeSpace);
                            pLeafShape->castRay(rayQuery, leafShapeCollector.m_transformOut, &collector);
                            if (collector.hasHit())
                            {
                                bIsStep =
                                    !IsShapeConsideredPenetrating(pWorld, pShape, true, bAbove, arResult.m_shapeKeyB);
                                bHit = true;
                            }
                        }
                    }

                    if (!bHit)
                    {
                        if ((body.m_collisionFilterInfo & 0x7f) == 0x1f)
                            bIsStep = true;
                        else
                        {
                            fCharRadius += fCastDepthC;
                            hkVector4f rayTo = rayFrom;
                            rayTo(0) -= contactNorm.getComponent(0).getReal() * fCharRadius;
                            rayTo(1) -= contactNorm.getComponent(1).getReal() * fCharRadius;
                            hkVector4f from;
                            from.setTransformedInversePos(body.getTransform(), rayFrom);
                            hkVector4f to;
                            to.setTransformedInversePos(body.getTransform(), rayTo);

                            hknpClosestHitCollector collector;
                            hknpRayCastQuery rayQuery(from, to);
                            pShape->castRay(rayQuery, body.getTransform(), &collector);
                            if (collector.hasHit())
                                bIsStep = !IsShapeConsideredPenetrating(pWorld, pShape, true, bAbove,
                                                                        collector.m_hit.m_hitBodyInfo.m_shapeKey);
                            else
                                bIsStep = true;
                        }
                    }
                }
            }
        }
    }
    return bIsStep;
}
}   // namespace ns_bhkCharacterController_IsStep
#pragma pop_macro("HKMASKALIGN_SPECIAL_MEMBERS")
#pragma pop_macro("HK_MASKTOCMP_F")
