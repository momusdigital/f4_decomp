// Functions of shared/havok/HitCaster in the original source (src: PDB 1.10.155).
#define HKVOLATILE_SPECIAL_MEMBERS
#define NIPOINT3A_SPECIAL_MEMBERS
#include "f4_common.h"
#include "hkcdRay.h"
#include "havok_base.h"
#include "Setting.h"
#include "NiPoint3A.h"
#include "types/hkRefCountedProperties.h"
#include "hknpCollisionTypes.h"

// @f4 0x140635ef0  shared/havok/HitCaster.cpp:50
#pragma push_macro("HKVOLATILE_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3A_SPECIAL_MEMBERS")
namespace ns_HitCaster_CastShape {
#define HKVOLATILE_SPECIAL_MEMBERS
#define NIPOINT3A_SPECIAL_MEMBERS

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
    hknpShape(float radius) : m_numShapeKeyBits(0), m_dispatchType(1), m_convexRadius(radius), m_properties(0) {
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
    explicit hknpConvexShape(float radius) : hknpShape(radius) {}
};
class hknpSphereShape : public hknpConvexShape {
  public:
    hknpSphereShape(const hkVector4f &center, float radius) : hknpConvexShape(radius) {
        m_vertices.m_offset =
            static_cast<hkUint16>(reinterpret_cast<char *>(this + 1) - reinterpret_cast<char *>(&m_vertices));
        m_vertices.m_size = 4;
        m_flags = 0x111;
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
union CFilter {
    unsigned uiFilter;
    struct {
        unsigned layerAndFlags : 16;
        unsigned group : 16;
    } parts;
    explicit CFilter(unsigned group) : uiFilter(0) { parts.group = group; }
};
class hknpBSCustomCollisionFilter : public hknpCollisionFilter {
  public:
    hkUlong CollideAgainstLayers;
    CFilter CustomFilter;
    bool IgnoreNoCollisionFlag;
    explicit hknpBSCustomCollisionFilter(const CFilter &filter)
        : hknpCollisionFilter(4), CollideAgainstLayers(0x37c16777eULL), CustomFilter(filter),
          IgnoreNoCollisionFlag(false) {}
};
struct hknpShapeCastQuery : hknpCollisionQuery {
    const hknpShape *m_shape;
    hkcdRay m_ray;
    float m_accuracy, m_startTolerance, m_hitTolerance;
    const hknpBody* m_body;
    hknpShapeCastQuery(const hknpShape *shape, const hkVector4f &start, const hkVector4f &end)
        : m_shape(shape), m_accuracy(0.001f), m_body(0) {
        m_startTolerance = 0;
        m_hitTolerance = 0;
        hkVector4f delta, dir, inv;
        delta.setSub(end, start);
        dir.setXYZ_W(delta, hkSimdFloat32::getConstant<HK_QUADREAL_1>());
        dir.zeroIfTrue(dir.equalZero());
        inv.setReciprocal<HK_ACC_23_BIT, HK_DIV_SET_MAX>(dir);
        inv.setInt24W(int(dir.greaterEqualZero().getMask<hkVector4ComparisonMask::MASK_XYZ>()));
        m_ray.m_direction = dir;
        m_ray.m_invDirection = inv;
        m_ray.m_origin = start;
    }
};
class hknpCollisionQueryCollector {
  public:
    virtual ~hknpCollisionQueryCollector();
    virtual void addHit();
    virtual void reset();
    virtual void getHints();
    virtual bool hasHit() const;
};
class hknpWorld;
class hknpBSWorld;
extern void hknpBSWorld_markForRead(const hknpBSWorld *);
extern void hknpBSWorld_unmarkForRead(const hknpBSWorld *);
extern void hknpBSWorld_unmarkForWrite(const hknpBSWorld *);
class hknpWorld {
  public:
    void castShape(const hknpShapeCastQuery &query, const hkRotationf &queryShapeOrientation,
                   hknpCollisionQueryCollector *collector, hknpCollisionQueryCollector *startCollector) const;
};
class hknpBSWorld : public hknpWorld {};
class bhkWorld {
  public:
    char worldState[96];
    hkRefPtr<hknpBSWorld> spWorldNP;
};

extern SettingT<GameSettingCollection> fHitCasterSizeSmall, fHitCasterSizeLarge;
extern const float fBS2HkScaleSC_HitCaster;
extern __m128 vBS2HkScaleSC_HitCaster;
extern const hkQuadReal DirectX_g_XMMask3;
extern const hkRotationf g_vectorfConstants_29_m128_f32_0;
extern unsigned hknpBSCustomCollisionFilter_QueryFilterValueSC;
extern __declspec(thread) bool bhkAutoWorldMark_UseEmptyMarks;
class bhkWorldReadGuard {
    hknpBSWorld *world;
    int mode;

  public:
    explicit bhkWorldReadGuard(bhkWorld *w) : mode(0) {
        if (!bhkAutoWorldMark_UseEmptyMarks) {
            world = w->spWorldNP.val();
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
namespace HitCaster {
enum Size { Small, Large };
// src: PC_PDB_2019 0x140635ef0
bool CastShape(bhkWorld *apWorld, const NiPoint3A &aOrigin, const NiPoint3A &aDirection, float afPickDistance,
               unsigned auiGroup, Size aeSize, hknpCollisionQueryCollector &arCollector) {
    if (apWorld) {
        __declspec(align(16)) char shapeBuffer[256];
        float radius =
            (aeSize == Small ? fHitCasterSizeSmall.uValue.f : fHitCasterSizeLarge.uValue.f) * fBS2HkScaleSC_HitCaster;
        hknpSphereShape *sphere = new (shapeBuffer) hknpSphereShape(hkVector4f::getZero(), radius);
        sphere->setMemorySizeAndFlags(0);
        hkVector4f direction;
        direction.m_quad = aDirection;
        direction.m_quad = _mm_and_ps(direction.m_quad, DirectX_g_XMMask3);
        direction.m_quad = _mm_mul_ps(direction.m_quad, _mm_set1_ps(afPickDistance * fBS2HkScaleSC_HitCaster));
        hkVector4f start;
        start.m_quad = _mm_mul_ps(aOrigin, vBS2HkScaleSC_HitCaster);
        start.m_quad = _mm_and_ps(start.m_quad, DirectX_g_XMMask3);
        arCollector.reset();
        hkVector4f end;
        end.setAdd(start, direction);
        hknpShapeCastQuery query(sphere, start, end);
        CFilter filter(auiGroup);
        hknpBSCustomCollisionFilter customFilter(filter);
        query.m_filterData.m_collisionFilterInfo = hknpBSCustomCollisionFilter_QueryFilterValueSC;
        query.m_filter = &customFilter;
        {
            bhkWorldReadGuard read(apWorld);
            apWorld->spWorldNP->castShape(query, g_vectorfConstants_29_m128_f32_0, &arCollector, 0);
        }
        return arCollector.hasHit();
    }
    arCollector.reset();
    return false;
}
} // namespace HitCaster
}   // namespace ns_HitCaster_CastShape
#pragma pop_macro("HKVOLATILE_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3A_SPECIAL_MEMBERS")

// @f4 0x1429d9630  shared/havok/HitCaster.cpp:34
namespace ns_init_fHitCasterSizeLarge {
// src: PC_PDB_2019 0x1429d9630: fHitCasterSizeLarge. One definition, two functions: its dynamic initializer 0x1429d9630 and its atexit
// destructor 0x142b70370.
SettingT<GameSettingCollection> fHitCasterSizeLarge("fHitCasterSizeLarge", 24.0f);
}   // namespace ns_init_fHitCasterSizeLarge

// @f4 0x1429d96a0  shared/havok/HitCaster.cpp:33
namespace ns_init_fHitCasterSizeSmall {
// src: PC_PDB_2019 0x1429d96a0: fHitCasterSizeSmall. One definition, two functions: its dynamic initializer 0x1429d96a0 and its atexit
// destructor 0x142b703b0.
SettingT<GameSettingCollection> fHitCasterSizeSmall("fHitCasterSizeSmall", 12.0f);
}   // namespace ns_init_fHitCasterSizeSmall

// @f4 0x142b70370
namespace ns_atexit_fHitCasterSizeLarge {
// src: PC_PDB_2019 0x1429d9630: fHitCasterSizeLarge. One definition, two functions: its dynamic initializer 0x1429d9630 and its atexit
// destructor 0x142b70370.
SettingT<GameSettingCollection> fHitCasterSizeLarge("fHitCasterSizeLarge", 24.0f);
}   // namespace ns_atexit_fHitCasterSizeLarge

// @f4 0x142b703b0
// src: PC_PDB_2019 0x1429d96a0: fHitCasterSizeSmall. One definition, two functions: its dynamic initializer 0x1429d96a0 and its atexit
// destructor 0x142b703b0.
SettingT<GameSettingCollection> fHitCasterSizeSmall("fHitCasterSizeSmall", 12.0f);
