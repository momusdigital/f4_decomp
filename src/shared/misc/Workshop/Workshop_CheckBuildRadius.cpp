#define HKVOLATILE_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define g_vectorfConstants g_vectorfConstants_2
#include "hkPlanarPrelude.h"

#include "havok_base.h"
#include "NiAVObject.h"
#include "NiTransform.h"
#include "TESObjectREFR.h"
#include "types/hkRefCountedProperties.h"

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
    hknpBSCustomCollisionFilter(hkUlong layers, unsigned filter)
        : hknpCollisionFilter(4), CollideAgainstLayers(layers), IgnoreNoCollisionFlag(false) {
        CustomFilter = filter;
    }
};

class hknpBody;
struct hknpClosestPointsQuery : hknpCollisionQuery {
    const hknpShape *m_shape;
    float m_maxDistance;
    const hknpBody* m_body;
    hknpClosestPointsQuery(const hknpShape *shape) : m_shape(shape), m_maxDistance(0), m_body(0) {}
};
struct hknpCollisionResult {
    struct BodyInfo {
        unsigned m_bodyId;
        unsigned short m_shapeMaterialId;
        unsigned m_shapeKey;
        unsigned m_shapeCollisionFilterInfo;
        unsigned __int64 m_shapeUserData;
    };
    hkVector4f m_position;
    hkVector4f m_normal;
    hkPadSpu<float> m_fraction;
    BodyInfo m_queryBodyInfo;
    BodyInfo m_hitBodyInfo;
    unsigned m_queryType;
    unsigned m_hitResult;
};
class hknpCollisionQueryCollector : public hkBaseObject {
  public:
    virtual void reset();
    virtual void addHit(const hknpCollisionResult &hit);
    unsigned m_hints;
    hkSimdFloat32 m_earlyOutThreshold;
};
class hknpClosestHitCollector : public hknpCollisionQueryCollector {
  public:
    hknpCollisionResult m_hit;
    hkBool m_hasHit;
};
class hknpBSWorld;
extern void hknpBSWorld_markForRead(const hknpBSWorld *);
extern void hknpBSWorld_unmarkForRead(const hknpBSWorld *);
extern void hknpBSWorld_unmarkForWrite(const hknpBSWorld *);

class hknpWorld : public hkReferencedObject {
  public:
    void getClosestPoints(const hknpClosestPointsQuery &, const hkTransformf &,
                          hknpCollisionQueryCollector *) const;
};
class hknpBSWorld : public hknpWorld {};
class bhkWorld {
  public:
    char worldState[96];
    hkRefPtr<hknpBSWorld> spWorldNP;
};

extern const float fBS2HkScaleSC_Workshop;
extern const hkQuadReal vBS2HkScaleSC_Workshop, DirectX_g_XMMask3, DirectX_g_XMIdentityR3;
extern unsigned hknpBSCustomCollisionFilter_QueryFilterValueSC;
extern __declspec(thread) bool bhkAutoWorldMark_UseEmptyMarks;
class bhkWorldReadGuard {
    hknpBSWorld *world;
    int mode;

  public:
    explicit bhkWorldReadGuard(hknpBSWorld *w) : world(w), mode(0) {
        if (!bhkAutoWorldMark_UseEmptyMarks) {
            if (world)
                hknpBSWorld_markForRead(world);
        } else {
            world = 0;
            mode = 2;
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

struct ReferenceMethods {
    void *formAndReferenceMethods[140];
    NiAVObject *(*Get3D)(const TESObjectREFR *);
};

static inline NiAVObject *get3D(const TESObjectREFR &item) {
    // The primary table holds Get3D in slot 140.
    const ReferenceMethods *table = *reinterpret_cast<const ReferenceMethods *const *>(&item);
    return table->Get3D(&item);
}

// The call on the parent cell resolves to the non-const GetHavokWorld overload.
class TESObjectCELL {
  public:
    bhkWorld *GetHavokWorld();
};
namespace Workshop {
float GetRestrictedBuildRadius(TESObjectREFR &arItem);
class CheckBuildRadiusCollector : public hknpClosestHitCollector {
  public:
    const TESObjectREFR *pIgnoreRef;
    const hknpBSWorld *pPhysicsWorld;
    CheckBuildRadiusCollector(const hknpBSWorld &, const TESObjectREFR *);
};
// src: PC_PDB_2019 0x140205610
bool CheckBuildRadius(TESObjectREFR &arItem, const NiPoint3 &arLocation) {
    const float radius = GetRestrictedBuildRadius(arItem);
    if (!get3D(arItem) || !(radius > 0.0f))
        return true;
    __declspec(align(16)) char shapeBuffer[256];
    hknpSphereShape *sphere = new (shapeBuffer) hknpSphereShape(hkVector4f::getZero(), fBS2HkScaleSC_Workshop * radius);
    sphere->setMemorySizeAndFlags(0);
    hknpBSWorld *world = arItem.pParentCell->GetHavokWorld()->spWorldNP.val();
    CheckBuildRadiusCollector collector(*world, &arItem);
    hknpClosestPointsQuery intersectQuery(sphere);
    hknpBSCustomCollisionFilter customFilter(0x20008116, 6 << 16);

    intersectQuery.m_filterData.m_collisionFilterInfo = hknpBSCustomCollisionFilter_QueryFilterValueSC;
    intersectQuery.m_filter = &customFilter;
    NiTransform intersectQueryTransf;
    const NiTransform &worldTransform = get3D(arItem)->m_kWorld;
    // The default scale precedes the packed translation and scale copy.
    intersectQueryTransf.m_fScale = 1.0f;
    _mm_store_ps(&intersectQueryTransf.m_Translate.x, _mm_load_ps(&worldTransform.m_Translate.x));
    _mm_store_ps(intersectQueryTransf.m_Rotate.m_pEntry[0].m_pt,
                 _mm_load_ps(worldTransform.m_Rotate.m_pEntry[0].m_pt));
    _mm_store_ps(intersectQueryTransf.m_Rotate.m_pEntry[1].m_pt,
                 _mm_load_ps(worldTransform.m_Rotate.m_pEntry[1].m_pt));
    _mm_store_ps(intersectQueryTransf.m_Rotate.m_pEntry[2].m_pt,
                 _mm_load_ps(worldTransform.m_Rotate.m_pEntry[2].m_pt));
    intersectQueryTransf.m_Translate = arLocation;
    hkTransformf intersectQueryTransfHK;
    intersectQueryTransfHK.getRotation().getColumn(0).m_quad =
        _mm_and_ps(_mm_load_ps(intersectQueryTransf.m_Rotate.m_pEntry[0].m_pt), DirectX_g_XMMask3);
    intersectQueryTransfHK.getRotation().getColumn(1).m_quad =
        _mm_and_ps(_mm_load_ps(intersectQueryTransf.m_Rotate.m_pEntry[1].m_pt), DirectX_g_XMMask3);
    intersectQueryTransfHK.getRotation().getColumn(2).m_quad =
        _mm_and_ps(_mm_load_ps(intersectQueryTransf.m_Rotate.m_pEntry[2].m_pt), DirectX_g_XMMask3);
    _mm_store_si128(reinterpret_cast<__m128i *>(&intersectQueryTransfHK.getTranslation().m_quad),
                    _mm_or_si128(_mm_castps_si128(_mm_mul_ps(_mm_load_ps(&intersectQueryTransf.m_Translate.x),
                                                             vBS2HkScaleSC_Workshop)),
                                 _mm_castps_si128(DirectX_g_XMIdentityR3)));
    {
        bhkWorldReadGuard read(world);
        world->getClosestPoints(intersectQuery, intersectQueryTransfHK, &collector);
    }
    if (collector.m_hasHit)
        return false;
    return true;
}
} // namespace Workshop
