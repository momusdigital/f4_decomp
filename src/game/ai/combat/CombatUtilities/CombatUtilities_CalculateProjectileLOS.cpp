#define HKVOLATILE_SPECIAL_MEMBERS
#define g_vectorfConstants g_vectorfConstants_2
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include "hkcdRay.h"
#include "Actor.h"
#include "NiAVObject.h"
#include "shared/hknpThreadSafetyCheck.h"
#include "types/hkRefCountedProperties.h"
#include "types/NiNode.h"
#include "types/BGSProjectileData.h"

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
    hknpQueryFilterData() : m_materialId(hknpMaterialId::invalid()), m_collisionFilterInfo(0), m_userData(0) {}
};
struct hknpCollisionQuery {
    hkPadSpu<hknpCollisionFilter *> m_filter;
    hknpQueryFilterData m_filterData;
    hkUint8 m_levelOfDetail;
    hknpCollisionQuery() {
        m_filter = 0;
        m_levelOfDetail = 0;
    }
};
class hknpShape : public hkReferencedObject {
  public:
    hkUint16 m_flags;
    hkUint8 m_numShapeKeyBits, m_dispatchType;
    hkReal m_convexRadius;
    hkUlong m_userData;
    hkRefCountedProperties* m_properties;
    hknpShape(float radius) {
        m_properties = 0;
        m_numShapeKeyBits = 0;
        m_dispatchType = 1;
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
        m_flags = 0x111;
    }
};
class hknpSphereShape : public hknpConvexShape {
  public:
    __forceinline hknpSphereShape(const hkVector4f &center, float radius) : hknpConvexShape(radius) {
        hkVector4f *v = m_vertices.begin();
        v[0] = center;
        v[1] = center;
        v[2] = center;
        v[3] = center;
        v[0](3) = 0.5f;
        v[1](3) = 0.5f;
        v[2](3) = 0.5f;
        v[3](3) = 0.5f;
    }
};

class hknpCollisionFilter : public hkReferencedObject {
  public:
    unsigned char m_type;
    explicit hknpCollisionFilter(unsigned char type) : m_type(type) {}
};
class hknpBSCustomCollisionFilter : public hknpCollisionFilter {
  public:
    hkUlong CollideAgainstLayers;
    unsigned CustomFilter;
    bool IgnoreNoCollisionFlag;
    hknpBSCustomCollisionFilter() : hknpCollisionFilter(4) {
        CollideAgainstLayers = 0;
        CustomFilter = 0;
        IgnoreNoCollisionFlag = false;
    }
    hknpBSCustomCollisionFilter(hkUlong layers, unsigned filter) : hknpCollisionFilter(4) {
        CustomFilter = filter;
        CollideAgainstLayers = layers;
        IgnoreNoCollisionFlag = false;
    }
};
extern const float real_3a83126f;
class hknpBody;
struct hknpShapeCastQuery : hknpCollisionQuery {
    const hknpShape *m_shape;
    hkcdRay m_ray;
    float m_accuracy, m_startTolerance, m_hitTolerance;
    const hknpBody* m_body;
    hknpShapeCastQuery(const hknpShape *shape, const hkVector4f &start, const hkVector4f &end)
        : m_shape(shape), m_accuracy(real_3a83126f), m_body(0) {
        m_startTolerance = m_hitTolerance = 0;
        setEndPoints(m_ray, start, end, hkSimdFloat32::getConstant<HK_QUADREAL_1>());
    }
};
struct hknpBodyId : hkHandle<unsigned, 0x7fffffff, struct hknpBodyIdBaseDiscriminant> {};
static inline hkVector4f getEndPoint(const hkcdRay &ray) {
    hkVector4f end;
    end.setAddMul(ray.m_origin, ray.m_direction, ray.m_direction.getComponent<3>());
    return end;
}
struct hknpCollisionResult {
    struct BodyInfo {
        hknpBodyId m_bodyId;
        hknpMaterialId m_shapeMaterialId;
        hkPadSpu<unsigned> m_shapeKey;
        hkPadSpu<unsigned> m_shapeCollisionFilterInfo;
        hkPadSpu<hkUlong> m_shapeUserData;
    };
    hkVector4f m_position;
    hkVector4f m_normal;
    hkPadSpu<float> m_fraction;
    BodyInfo m_queryBodyInfo;
    BodyInfo m_hitBodyInfo;
    unsigned m_queryType;
    hkPadSpu<unsigned> m_hitResult;
};
class hknpCollisionQueryCollector {
  public:
    virtual ~hknpCollisionQueryCollector();
    virtual void addHit(const hknpCollisionResult &hit);
    virtual void reset();
    virtual void getHints();
    virtual bool hasHit() const;
    virtual unsigned getNumHits() const;
    virtual const hknpCollisionResult &getHit() const;
};
class hknpBSWorld;
extern void hknpBSWorld_markForRead(const hknpBSWorld *);
extern void hknpBSWorld_unmarkForRead(const hknpBSWorld *);
extern void hknpBSWorld_unmarkForWrite(const hknpBSWorld *);

struct hknpModifierManager {
    char m_modifiers[1512];
    hknpCollisionFilter *m_collisionFilter;
};
class hknpWorld {
  public:
    void castShape(const hknpShapeCastQuery &, const hkRotationf &, hknpCollisionQueryCollector *,
                   hknpCollisionQueryCollector *) const;
    char m_managers[336];
    hknpModifierManager *m_modifierManager;
    char m_simulation[1336];
    mutable hknpThreadSafetyCheck m_threadSafetyCheck;

    hknpCollisionFilter *getCollisionFilter() const {
        struct ReadAccess {
            hknpThreadSafetyCheck &check;
            explicit ReadAccess(hknpThreadSafetyCheck &c) : check(c) { check.acquireReadAccess(); }
            ~ReadAccess() { check.releaseReadAccess(); }
        } read(m_threadSafetyCheck);
        return m_modifierManager->m_collisionFilter;
    }
};

class hknpBSWorld : public hknpWorld {};
class bhkWorld {
  public:
    char worldState[96];
    hkRefPtr<hknpBSWorld> spWorldNP;
};
extern unsigned hknpBSCustomCollisionFilter_QueryFilterValueSC;
extern __declspec(thread) bool bhkAutoWorldMark_UseEmptyMarks;
class bhkWorldReadGuard {
    hknpBSWorld *world;
    int mode;

  public:
    explicit bhkWorldReadGuard(bhkWorld *w) : mode(0) {
        if (!bhkAutoWorldMark_UseEmptyMarks) {
            if (w) {
                world = w->spWorldNP.val();
                if (world)
                    hknpBSWorld_markForRead(world);
            } else
                world = 0;
        } else {
            mode = 2;
            world = 0;
        }
    }
    ~bhkWorldReadGuard() {
        if (world) {
            if (mode == 0)
                hknpBSWorld_unmarkForRead(world);
            else
                hknpBSWorld_unmarkForWrite(world);
        }
    }
};

class bhkPickData {
  public:
    struct RayCastQuery : hknpCollisionQuery {
        hkcdRay m_ray;
        unsigned flags;
    } npCastQuery;
    char resultState[0xc8 - sizeof(RayCastQuery)];
    hkUlong CustomCollideLayers;
    hknpCollisionQueryCollector *pnpCollector;
    void SetHitFraction(float);
};
class TESObjectCELL {
  public:
    // The cell call uses the non-const GetHavokWorld overload.
    bhkWorld *GetHavokWorld();
    NiAVObject *Pick(bhkPickData &);
    NiNode *Get3D() const;
};
class BGSProjectile {
  public:
    char formState[0xc0];
    BGSProjectileData Data;
};
extern float fBS2HkScaleSC_CombatUtilities, fLargeProjectileSize_uValue_str;

namespace bhkUtilFunctions {
NiAVObject *GetAVObjectFromBodyID(hknpBSWorld const &, hknpBodyId);
}
class CombatUtilities {
  public:
    static NiAVObject *CalculateProjectileLOS(Actor *, BGSProjectile *, bhkPickData &);
};
// src: PC_PDB_2019 0x1410b09d0
NiAVObject *CombatUtilities::CalculateProjectileLOS(Actor *apActor, BGSProjectile *apProjectile,
                                                    bhkPickData &arPickData) {
    NiAVObject *hitObject = 0;
    const float radius = apProjectile ? apProjectile->Data.fCollisionRadius : 0.0f;

    if (!(radius >= fLargeProjectileSize_uValue_str)) {
        hitObject = apActor->pParentCell->Pick(arPickData);
    } else {
        __declspec(align(16)) char shapeBuffer[256];
        hknpSphereShape *shape =
            new (shapeBuffer) hknpSphereShape(hkVector4f::getZero(), fBS2HkScaleSC_CombatUtilities * radius);
        shape->setMemorySizeAndFlags(0);
        bhkWorld *world = apActor->pParentCell->GetHavokWorld();
        hknpShapeCastQuery query(shape, arPickData.npCastQuery.m_ray.m_origin,
                                 getEndPoint(arPickData.npCastQuery.m_ray));
        query.m_filterData.m_collisionFilterInfo =
            arPickData.npCastQuery.m_filterData.m_collisionFilterInfo.val();
        hknpBSCustomCollisionFilter customFilter;
        if (!arPickData.CustomCollideLayers)
            query.m_filter = world->spWorldNP->getCollisionFilter();
        else {
            customFilter =
                hknpBSCustomCollisionFilter(arPickData.CustomCollideLayers,
                                            arPickData.npCastQuery.m_filterData.m_collisionFilterInfo.val());
            query.m_filterData.m_collisionFilterInfo = hknpBSCustomCollisionFilter_QueryFilterValueSC;
            query.m_filter = &customFilter;
        }

        hkRotationf rot;
        rot.setIdentity();
        bhkWorldReadGuard read(world);
        world->spWorldNP->castShape(query, rot, arPickData.pnpCollector, 0);

        if (arPickData.pnpCollector->hasHit()) {
            const hknpCollisionResult &hit = arPickData.pnpCollector->getHit();
            const float hitDistance = hit.m_fraction.val();
            hkSimdFloat32 distance = hkSimdFloat32::fromFloat(hitDistance);
            hkSimdFloat32 length = query.m_ray.m_direction.getComponent<3>();
            hkSimdFloat32 fraction;
            fraction.setDiv<HK_ACC_23_BIT, HK_DIV_SET_ZERO>(distance, length);
            arPickData.SetHitFraction(fraction.getReal());
            hitObject =
                bhkUtilFunctions::GetAVObjectFromBodyID(*world->spWorldNP.val(), hit.m_hitBodyInfo.m_bodyId);
            if (!hitObject)
                hitObject = apActor->pParentCell->Get3D();
        }
    }
    return hitObject;
}
