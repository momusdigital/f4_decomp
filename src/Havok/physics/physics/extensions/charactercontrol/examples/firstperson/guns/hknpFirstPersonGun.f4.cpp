// Functions of Havok/physics/physics/extensions/charactercontrol/examples/firstperson/guns/hknpFirstPersonGun in the original source (src: PDB 1.10.155).
#define HKVOLATILE_SPECIAL_MEMBERS
#include "f4_common.h"
#include "hkcdRay.h"
#include "havok_base.h"
#include "shared/hknpThreadSafetyCheck.h"
#include "types/hkRefCountedProperties.h"

// @f4 0x141f8bc20  Havok/physics/physics/extensions/charactercontrol/examples/firstperson/guns/hknpFirstPersonGun.cpp:52
#pragma push_macro("HKVOLATILE_SPECIAL_MEMBERS")
#define HKVOLATILE_SPECIAL_MEMBERS

extern const float real_7f7fffee;
extern const float real_3a83126f;
static __forceinline void setDirection(const hkVector4f &direction, const hkSimdFloat32 &fraction,
                                       hkcdRay *ray) {
    hkVector4f dir;
    dir.setXYZ_W(direction, fraction);
    dir.zeroIfTrue(dir.equalZero());

    hkVector4f inv;
    inv.setReciprocal<HK_ACC_23_BIT, HK_DIV_SET_MAX>(dir);
    inv.setInt24W(int(dir.greaterEqualZero().getMask<hkVector4ComparisonMask::MASK_XYZ>()));
    ray->m_direction = dir;
    ray->m_invDirection = inv;
}
static inline void setEndPoints(hkcdRay &ray, const hkVector4f &start, const hkVector4f &end,
                                const hkSimdFloat32 &fraction) {
    hkVector4f direction;
    direction.setSub(end, start);
    setDirection(direction, fraction, &ray);
    ray.m_origin = start;
}
typedef hkHandle<unsigned short, 0xffff, struct hknpMaterialIdDiscriminant> hknpMaterialId;
class hknpCollisionFilter;
struct hknpQueryFilterData {
    hknpMaterialId m_materialId;
    hkPadSpu<unsigned> m_collisionFilterInfo;
    hkPadSpu<hkUlong> m_userData;
    hknpQueryFilterData()
        : m_materialId(hknpMaterialId::invalid()), m_collisionFilterInfo(0), m_userData(0) {}
};
struct hknpCollisionQuery {
    hkPadSpu<hknpCollisionFilter *> m_filter;
    hknpQueryFilterData m_filterData;
    hkUint8 m_levelOfDetail;
    void setFilter(hknpCollisionFilter *filter) { m_filter = filter; }
    void setCollisionFilterInfo(unsigned info) { m_filterData.m_collisionFilterInfo = info; }
    hknpCollisionQuery() {
        m_filter = 0;
        m_levelOfDetail = 0;
    }
};
class hknpShape : public hkReferencedObject {
  public:
    enum Flags { CONVEX = 1, VERTICES = 0x10, SPHERE = 0x100 };
    hkFlags<Flags, hkUint16> m_flags;
    enum Dispatch { CONVEX_DISPATCH = 1 };
    hkUint8 m_numShapeKeyBits;
    hkEnum<Dispatch, hkUint8> m_dispatchType;
    hkReal m_convexRadius;
    hkUlong m_userData;
    hkRefCountedProperties* m_properties;
    hknpShape(float radius) {
        m_flags.setAll(CONVEX);
        m_properties = 0;
        m_numShapeKeyBits = 0;
        m_dispatchType = CONVEX_DISPATCH;
        m_convexRadius = radius;
        m_userData = 0;
    }
};
template <class T> struct ShapeRelativeArray {
    hkUint16 m_size, m_offset;
    T *begin() { return reinterpret_cast<T *>(reinterpret_cast<char *>(this) + m_offset); }
};
class hknpConvexShape : public hknpShape {
  public:
    __declspec(align(16)) ShapeRelativeArray<hkVector4f> m_vertices;
    explicit hknpConvexShape(float radius) : hknpShape(radius) {
        // The four vertices follow the shape in the aligned buffer.
        m_vertices.m_offset =
            static_cast<hkUint16>(reinterpret_cast<char *>(this + 1) - reinterpret_cast<char *>(&m_vertices));
        m_vertices.m_size = 4;
        m_flags.orWith(VERTICES);
    }
};
class hknpSphereShape : public hknpConvexShape {
  public:
    virtual ~hknpSphereShape();
    static __forceinline hknpSphereShape *createInPlace(const hkVector4f &center, float radius,
                                                        void *buffer) {
        hknpSphereShape *sphere = new (buffer) hknpSphereShape(center, radius);
        sphere->setMemorySizeAndFlags(0);
        return sphere;
    }
    __forceinline hknpSphereShape(const hkVector4f &center, float radius) : hknpConvexShape(radius) {
        m_flags.orWith(SPHERE);
        hkVector4f *v = m_vertices.begin();
        v[0] = center;
        v[1] = center;
        v[2] = center;
        v[3] = center;
        v[0].setInt24W(0);
        v[1].setInt24W(0);
        v[2].setInt24W(0);
        v[3].setInt24W(0);
    }
};

struct hknpShapeCastQuery : hknpCollisionQuery {
    hkPadSpu<const hknpShape *> m_shape;
    hkcdRay m_ray;
    hkPadSpu<float> m_accuracy, m_startTolerance, m_hitTolerance;
    hkPadSpu<const void *> m_body;
    hknpShapeCastQuery(const hknpShape *shape, const hkVector4f &start, const hkVector4f &end)
        : m_shape(shape), m_accuracy(real_3a83126f), m_body(0) {
        m_hitTolerance = 0;
        m_startTolerance = 0;
        setEndPoints(m_ray, start, end, hkSimdFloat32::getConstant<HK_QUADREAL_1>());
    }
};
typedef hkHandle<unsigned, 0x7fffffff, struct hknpBodyIdBaseDiscriminant> hknpBodyId;
struct hknpCollisionResult {
    struct BodyInfo {
        hknpBodyId m_bodyId;
        hknpMaterialId m_shapeMaterialId;
        hkPadSpu<unsigned> m_shapeKey;
        hkPadSpu<unsigned> m_shapeCollisionFilterInfo;
        hkPadSpu<hkUlong> m_shapeUserData;
        void reset() {
            m_bodyId = hknpBodyId::invalid();
            m_shapeKey = ~0u;
            m_shapeMaterialId = hknpMaterialId::invalid();
            m_shapeCollisionFilterInfo = 0;
            m_shapeUserData = 0;
        }
    };
    hkVector4f m_position;
    hkVector4f m_normal;
    hkPadSpu<float> m_fraction;
    BodyInfo m_queryBodyInfo;
    BodyInfo m_hitBodyInfo;
    unsigned m_queryType;
    hkPadSpu<unsigned> m_hitResult;
    const hkVector4f &getPosition() const { return m_position; }
    const hkVector4f &getNormal() const { return m_normal; }
    float getFraction() const { return m_fraction.val(); }
    hknpCollisionResult() { reset(); }
    void reset() {
        m_queryType = 0;
        m_hitResult = 0;
        m_position.setZero();
        m_normal.setZero();
        m_fraction = real_7f7fffee;
        m_queryBodyInfo.reset();
        m_hitBodyInfo.reset();
    }
};
class hknpCollisionQueryCollector : public hkBaseObject {
  public:
    virtual void reset();
    virtual void addHit(const hknpCollisionResult &hit);
    hknpCollisionQueryCollector()
        : m_hints(NO_HINTS), m_earlyOutThreshold(hkSimdFloat32::getConstant<HK_QUADREAL_HIGH>()) {}
    enum Hints { NO_HINTS = 0 };
    hkFlags<Hints, unsigned> m_hints;
    hkSimdFloat32 m_earlyOutThreshold;
};
class hknpClosestHitCollector : public hknpCollisionQueryCollector {
  public:
    virtual void addHit(const hknpCollisionResult &);
    hknpClosestHitCollector() { reset(); }
    virtual __forceinline void reset() {
        m_hit.reset();
        m_hasHit = false;
    }
    hknpCollisionResult m_hit;
    bool hasHit() const { return m_hasHit; }
    const hknpCollisionResult &getHit() const { return m_hit; }
    hkBool m_hasHit;
};
struct hknpModifierManager {
    char m_modifiers[1512];
    hknpCollisionFilter *m_collisionFilter;
};
class hknpWorld {
  public:
    char m_managers[336];
    hknpModifierManager *m_modifierManager;
    char m_simulation[1336];
    mutable hknpThreadSafetyCheck m_threadSafetyCheck;
    void castShape(const hknpShapeCastQuery &, const hkRotationf &, hknpCollisionQueryCollector *,
                   hknpCollisionQueryCollector *) const;
    hknpCollisionFilter *getCollisionFilter() const {
        struct ReadAccess {
            hknpThreadSafetyCheck &check;
            explicit ReadAccess(hknpThreadSafetyCheck &c) : check(c) { check.acquireReadAccess(); }
            ~ReadAccess() { check.releaseReadAccess(); }
        } read(m_threadSafetyCheck);
        return m_modifierManager->m_collisionFilter;
    }
};

class hknpFirstPersonGun {
  public:
    struct SweepSphereOut {
        struct ContactPoint {
            hkVector4f m_position, m_separatingNormal;
            void setPosition(const hkVector4f &position) { m_position = position; }
            void setDistance(float distance) { m_separatingNormal(3) = distance; }
            void setNormalOnly(const hkVector4f &normal) { m_separatingNormal.setXYZ(normal); }
        } m_contactPoint;
        unsigned m_shapeKey;
        hknpBodyId m_body;
    };
    static hkResult sweepSphere(const hknpWorld *, const hkVector4f &, float, const hkVector4f &,
                                SweepSphereOut &, unsigned);
};

// src: PC_PDB_2019 0x141f8bc20
hkResult hknpFirstPersonGun::sweepSphere(const hknpWorld *npWorld, const hkVector4f &sweepStart, float radius,
                                         const hkVector4f &sweepEnd, SweepSphereOut &out,
                                         unsigned collisionFilterInfo) {
    __declspec(align(16)) unsigned char shapeBuffer[256];
    hknpSphereShape *sphere =
        hknpSphereShape::createInPlace(hkVector4f::getConstant<HK_QUADREAL_0>(), radius, shapeBuffer);
    hknpShapeCastQuery query(sphere, sweepStart, sweepEnd);
    query.setFilter(npWorld->getCollisionFilter());
    query.setCollisionFilterInfo(collisionFilterInfo);
    hknpClosestHitCollector collector;
    hkRotationf rot;
    rot.setIdentity();
    npWorld->castShape(query, rot, &collector, 0);
    if (collector.hasHit()) {
        const hknpCollisionResult &hit = collector.getHit();
        out.m_contactPoint.setPosition(hit.getPosition());
        out.m_contactPoint.setDistance(hit.getFraction() * query.m_ray.m_direction.length<3>().getReal());
        out.m_contactPoint.setNormalOnly(hit.getNormal());
        out.m_body = hit.m_hitBodyInfo.m_bodyId;
        out.m_shapeKey = hit.m_hitBodyInfo.m_shapeKey;
        return HK_SUCCESS;
    }
    out.m_body = hknpBodyId::invalid();
    out.m_contactPoint.setPosition(sweepEnd);
    out.m_contactPoint.m_separatingNormal = hkVector4f::getConstant<HK_QUADREAL_0>();
    out.m_shapeKey = 0xffffffff;
    return HK_FAILURE;
}
#pragma pop_macro("HKVOLATILE_SPECIAL_MEMBERS")
