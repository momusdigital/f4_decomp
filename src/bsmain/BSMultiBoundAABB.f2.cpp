// Functions of bsmain/BSMultiBoundAABB in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiPoint3.h"
#include <math.h>
#include <xmmintrin.h>
#include "shared/Point3.h"
#include "types/NiPlane.h"
#include "types/BSMultiBoundShape.h"

// @f4 0x141cabb20  bsmain/BSMultiBoundAABB.cpp:130
namespace ns_BSMultiBoundAABB_IsEqual {
// src: reasoned. Component-wise equality of two points (the engine's NiPoint3 comparison, inlined).
inline bool SamePoint(const NiPoint3& a, const NiPoint3& b)
{
    return a.x == b.x && a.y == b.y && a.z == b.z;
}

// src: RTTI (.?AVBSMultiBoundAABB@@); compared fields from this function
class BSMultiBoundAABB {
public:
    virtual ~BSMultiBoundAABB();

    uint32_t m_uiRefCount;
    uint32_t unkC;
    uint32_t kCullResult;
    uint32_t unk14;
    uint32_t unk18;
    uint32_t unk1C;
    NiPoint3 center;  // 20
    uint32_t unk2C;
    NiPoint3 halfExtent;  // 30
};

bool BSMultiBoundShape_IsEqual(BSMultiBoundAABB* bound, BSMultiBoundAABB* other);  // the base IsEqual

// src: modding community (NiObject::IsEqual, slot 31, overridden by BSMultiBoundAABB) and RTTI. Equal when the base part is
// equal and the bound's geometry matches.
bool IsEqual(BSMultiBoundAABB* bound, BSMultiBoundAABB* apObject)
{
    bool equal = BSMultiBoundShape_IsEqual(bound, apObject);
    if (equal) {
        equal = SamePoint(bound->center, apObject->center);
        equal &= SamePoint(bound->halfExtent, apObject->halfExtent);
    }
    return equal;
}
}   // namespace ns_BSMultiBoundAABB_IsEqual

// @f4 0x141cabe70  bsmain/BSMultiBoundAABB.cpp:487
namespace ns_BSMultiBoundAABB_CheckBound_BSMultiBound {
struct NiPoint3 {
  float x, y, z;
  NiPoint3() {}
  NiPoint3(float a, float b, float c) : x(a), y(b), z(c) {}
  NiPoint3 operator-(const NiPoint3 &v) const {
    return NiPoint3(x - v.x, y - v.y, z - v.z);
  }
};
extern const NiPoint3 NiPoint3_ZERO;
struct __declspec(align(16)) BoundVector {
  float x, y, z, w;
  __m128 packed() const { return _mm_load_ps(&x); }
};
struct NiBound {
  NiPoint3 center;
  union {
    float radius;
    int radiusBits;
  };
  NiBound()
      : center(NiPoint3_ZERO.x, NiPoint3_ZERO.y, NiPoint3_ZERO.z),
        radiusBits(0) {}
};
struct BSMultiBoundShape;
struct ShapeMethods {
  void *objectMethods[40];
  unsigned (*type)(const BSMultiBoundShape *);
  void *geometryMethods[2];
  int (*classifySphere)(const BSMultiBoundShape *, const NiBound &);
  void *boundMethods[2];
  void (*getSphere)(const BSMultiBoundShape *, NiBound &);
};
struct BSMultiBoundShape {
  ShapeMethods *methods;
  char shapeState[0x18];
  BoundVector center;
  BoundVector extents;
  void BSMultiBoundOBB_GetVertices(NiPoint3 *corners) const;
};
struct BSMultiBound {
  char boundState[0x18];
  BSMultiBoundShape *shape;
};
struct BSMultiBoundAABB : BSMultiBoundShape {
  bool containsPoint(const NiPoint3 &point) const {
    NiPoint3 delta = point - NiPoint3(center.x, center.y, center.z);
    return !(fabsf(delta.x) - extents.x > 0.01f ||
             fabsf(delta.y) - extents.y > 0.01f ||
             fabsf(delta.z) - extents.z > 0.01f);
  }
  // src: RTTI, axis-aligned bound shape virtual method.
  int CheckBound(const BSMultiBound &bound) const;
};
int BSMultiBoundAABB::CheckBound(const BSMultiBound &aTargetBound) const {
  unsigned type = aTargetBound.shape->methods->type(aTargetBound.shape);
  if (type == 2) {
    const BSMultiBoundShape *other = aTargetBound.shape;
    NiPoint3 middle(other->center.x, other->center.y, other->center.z);
    if (!containsPoint(middle))
      return ::BSMultiBoundShape::BS_INTERSECT_NONE;
    NiPoint3 kobbpoints[8];
    other->BSMultiBoundOBB_GetVertices(kobbpoints);
    for (int i = 0; i < 8; ++i)
      if (!containsPoint(kobbpoints[i]))
        return ::BSMultiBoundShape::BS_INTERSECT_NONE;
    return ::BSMultiBoundShape::BS_INTERSECT_CONTAINSTARGET;
  }
  if (type == 1) {
    const BSMultiBoundShape *other = aTargetBound.shape;
    __m128 delta = _mm_sub_ps(center.packed(), other->center.packed());
    float dx = fabsf(_mm_cvtss_f32(delta)) - extents.x;
    float dy =
        fabsf(_mm_cvtss_f32(_mm_shuffle_ps(delta, delta, 0x55))) - extents.y;
    float dz =
        fabsf(_mm_cvtss_f32(_mm_shuffle_ps(delta, delta, 0xaa))) - extents.z;
    if (dx > other->extents.x || dy > other->extents.y || dz > other->extents.z)
      return ::BSMultiBoundShape::BS_INTERSECT_NONE;
    if (dx > -other->extents.x || dy > -other->extents.y ||
        dz > -other->extents.z)
      return ::BSMultiBoundShape::BS_INTERSECT_PARTIAL;
    return ::BSMultiBoundShape::BS_INTERSECT_CONTAINSTARGET;
  }
  if (type == 3) {
    const BSMultiBoundShape *other = aTargetBound.shape;
    NiBound kbound;
    other->methods->getSphere(other, kbound);
    return methods->classifySphere(this, kbound);
  }
  return ::BSMultiBoundShape::BS_INTERSECT_NONE;
}
}   // namespace ns_BSMultiBoundAABB_CheckBound_BSMultiBound

// @f4 0x141cac420  bsmain/BSMultiBoundAABB.cpp:706
namespace ns_BSMultiBoundAABB_CompletelyWithinFrustum {
// src: modding community (NiPoint3A: 16-byte aligned point, SSE operations)
struct __declspec(align(16)) NiPoint3A
{
    NiPoint3A() {}
    NiPoint3A(float afX, float afY, float afZ) : x(afX), y(afY), z(afZ) {}
    NiPoint3A(const NiPoint3& arPt) : x(arPt.x), y(arPt.y), z(arPt.z) {}

    float Dot(const NiPoint3A& arPt) const
    {
        __m128 kProduct = _mm_mul_ps(_mm_load_ps(&x), _mm_load_ps(&arPt.x));
        __m128 kShuffled = _mm_shuffle_ps(kProduct, kProduct, 0x99);
        kProduct = _mm_add_ss(kProduct, kShuffled);
        kShuffled = _mm_shuffle_ps(kShuffled, kShuffled, 0x55);
        return _mm_cvtss_f32(_mm_add_ss(kProduct, kShuffled));
    }

    float x, y, z, w;
};


// src: PC_PDB_2019 (NiFrustumPlanes)
class NiFrustumPlanes
{
public:
    enum
    {
        MAX_PLANES = 6
    };

    NiPlane m_akCullingPlanes[MAX_PLANES];  // 00
    unsigned int m_uiActivePlanes;          // 60
    unsigned int m_uiBasePlaneStates;       // 64
};


// src: PC_PDB_2019 (BSMultiBoundAABB)
class BSMultiBoundAABB : public BSMultiBoundShape
{
public:
    virtual bool CompletelyWithinFrustum(const NiFrustumPlanes& aPlanes) const;

    NiPoint3A Center;               // 20
    NiPoint3A HalfExtents;          // 30
};

// src: PC_PDB_2019 0x141cac420 (BSMain/BSMultiBoundAABB.cpp)
// True when the box is entirely on the inner side of every active culling plane.
bool BSMultiBoundAABB::CompletelyWithinFrustum(const NiFrustumPlanes& aPlanes) const
{
    unsigned int uiPlaneBit = 1;
    for (int i = 0; i < NiFrustumPlanes::MAX_PLANES; ++i, uiPlaneBit <<= 1)
    {
        if (aPlanes.m_uiActivePlanes & uiPlaneBit)
        {
            const NiPlane& kPlane = aPlanes.m_akCullingPlanes[i];
            const NiPoint3& kN = kPlane.m_kNormal;
            NiPoint3 kAbs = { fabsf(kN.x), fabsf(kN.y), fabsf(kN.z) };
            float fCenter = Center.Dot(kN);
            float fExtent = HalfExtents.Dot(kAbs);
            if (fCenter - fExtent < kPlane.m_fConstant)
                return false;
        }
    }
    return true;
}
}   // namespace ns_BSMultiBoundAABB_CompletelyWithinFrustum

// @f4 0x141cac550  bsmain/BSMultiBoundAABB.cpp:744
namespace ns_BSMultiBoundAABB_IntersectPlane {
struct NiPoint3 { float x, y, z;
    NiPoint3() {}
    NiPoint3(float a, float b, float c) : x(a), y(b), z(c) {}
    NiPoint3& operator=(const NiPoint3& o) { x = o.x; y = o.y; z = o.z; return *this; }
};
struct P3A { float x, y, z; uint32_t pad; };
struct BSMultiBoundAABB { uint8_t unk00[32]; P3A Center; P3A HalfExtents; };
static int classify(float d)
{
    if (d < 0.0f)
        return 2;
    return d > 0.0f ? 1 : 0;
}
// src: PC_PDB_2019 0x141cac550
bool BSMultiBoundAABB_IntersectPlane(const BSMultiBoundAABB* self, const NiPlane& aPlane)
{
    float xp = self->Center.x + self->HalfExtents.x;
    float xm = self->Center.x - self->HalfExtents.x;
    float yp = self->Center.y + self->HalfExtents.y;
    float ym = self->Center.y - self->HalfExtents.y;
    float zp = self->Center.z + self->HalfExtents.z;
    float zm = self->Center.z - self->HalfExtents.z;
    NiPoint3 kboxpoints[8];
    kboxpoints[0] = NiPoint3( xp, yp, zp );
    kboxpoints[1] = NiPoint3( xp, yp, zm );
    kboxpoints[2] = NiPoint3( xp, ym, zp );
    kboxpoints[3] = NiPoint3( xp, ym, zm );
    kboxpoints[4] = NiPoint3( xm, yp, zp );
    kboxpoints[5] = NiPoint3( xm, yp, zm );
    kboxpoints[6] = NiPoint3( xm, ym, zp );
    kboxpoints[7] = NiPoint3( xm, ym, zm );
    int first = classify(aPlane.m_kNormal.x * kboxpoints[0].x + aPlane.m_kNormal.y * kboxpoints[0].y
                       + aPlane.m_kNormal.z * kboxpoints[0].z - aPlane.m_fConstant);
    for (int i = 0; i < 8; ++i) {
        NiPoint3* p = kboxpoints + i;
        int s = classify(aPlane.m_kNormal.x * p->x + aPlane.m_kNormal.y * p->y
                       + aPlane.m_kNormal.z * p->z - aPlane.m_fConstant);
        if (s != first)
            return true;
    }
    return false;
}
}   // namespace ns_BSMultiBoundAABB_IntersectPlane

// @f4 0x141cac700  bsmain/BSMultiBoundAABB.cpp:781
struct Box
{
    Point3 axes[2];
    float axisScale[2];
    Point3 center;
    float centerW;
    Point3 halfExtent;

    bool BSMultiBoundAABB_GetPointWithin(const Point3& point) const;
};

bool Box::BSMultiBoundAABB_GetPointWithin(const Point3& point) const
{
    const Point3 relative = {point.x - center.x, point.y - center.y, point.z - center.z};
    const float tolerance = 0.01f;
    if (fabsf(relative.x) - halfExtent.x > tolerance ||
        fabsf(relative.y) - halfExtent.y > tolerance ||
        fabsf(relative.z) - halfExtent.z > tolerance)
        return false;
    return true;
}

// @f4 0x141cac760  bsmain/BSMultiBoundAABB.cpp:860
namespace ns_BSMultiBoundAABB_MoveToWorld {
struct __declspec(align(16)) NiPoint3A : public NiPoint3 {
    float w;
    __m128 Get() const { return _mm_load_ps(&x); }
    NiPoint3A& operator*=(float fScale) {
        __m128 v = _mm_mul_ps(Get(), _mm_set1_ps(fScale));
        _mm_store_ss(&x, v);
        _mm_store_ss(&y, _mm_shuffle_ps(v, v, 0x55));
        _mm_store_ss(&z, _mm_shuffle_ps(v, v, 0xaa));
        return *this;
    }
};

class NiMatrix3 {
public:
    __m128 entry[3];
    __m128 operator*(const NiPoint3A& p) const {
        __m128 v = p.Get();
        return _mm_add_ps(_mm_add_ps(_mm_mul_ps(_mm_shuffle_ps(v, v, 0x00), entry[0]),
                                     _mm_mul_ps(_mm_shuffle_ps(v, v, 0x55), entry[1])),
                          _mm_mul_ps(_mm_shuffle_ps(v, v, 0xaa), entry[2]));
    }
    float RowSum(int i) const { return entry[i].m128_f32[0] + entry[i].m128_f32[1] + entry[i].m128_f32[2]; }
};

class NiTransform {
public:
    NiMatrix3 m_Rotate;
    NiPoint3 m_Translate;
    float m_fScale;
    __m128 TranslateScale() const { return _mm_load_ps(&m_Translate.x); }
    __m128 operator*(const NiPoint3A& p) const {
        __m128 t = TranslateScale();
        __m128 c = p.Get();
        __m128 r = _mm_add_ps(_mm_add_ps(_mm_mul_ps(_mm_shuffle_ps(c, c, 0x00), m_Rotate.entry[0]),
                                         _mm_mul_ps(_mm_shuffle_ps(c, c, 0x55), m_Rotate.entry[1])),
                              _mm_mul_ps(_mm_shuffle_ps(c, c, 0xaa), m_Rotate.entry[2]));
        return _mm_add_ps(_mm_mul_ps(r, _mm_shuffle_ps(t, t, 0xff)), t);
    }
};

class BSMultiBoundShape {
public:
    virtual ~BSMultiBoundShape();
    char pad08[0x20 - 8];
};

class BSMultiBoundAABB : public BSMultiBoundShape {
public:
    virtual void DeleteThis(); virtual void GetRTTI(); virtual void v03(); virtual void v04(); virtual void IsSwitchNode();
    virtual void IsFadeNode(); virtual void IsMultiBoundNode(); virtual void IsGeometry(); virtual void IsTriStrips(); virtual void IsTriShape();
    virtual void IsDynamicTriShape(); virtual void IsSegmentedTriShape(); virtual void IsSubIndexTriShape(); virtual void IsNiGeometry(); virtual void IsNiTriBasedGeom();
    virtual void IsNiTriShape(); virtual void IsParticlesGeom(); virtual void IsParticleSystem(); virtual void IsLinesGeom(); virtual void IsLight();
    virtual void IsBhkNiCollisionObject(); virtual void IsBhkBlendCollisionObject(); virtual void IsBhkRigidBody(); virtual void IsBhkLimitedHingeConstraint(); virtual void IsbhkNPCollisionObject();
    virtual void CreateClone(); virtual void LoadBinary(); virtual void LinkObject(); virtual void RegisterStreamables(); virtual void SaveBinary();
    virtual void IsEqual(); virtual void ProcessClone(); virtual void PostLinkObject(); virtual void StreamCanSkip(); virtual void GetStreamableRTTI();
    virtual void GetBlockAllocationSize(); virtual void GetGroup(); virtual void SetGroup(); virtual void IsNiControllerManager(); virtual void QType();
    virtual void QMultiBoundRadius(); virtual void v42(); virtual void v43(); virtual void WithinFrustum(); virtual void CompletelyWithinFrustum();
    virtual void GetNiBound(); virtual void GetPointWithin();
    virtual void SetCenter(const NiPoint3A& kCenter);
    virtual bool MoveToWorld(const NiTransform& akWorld);

    NiPoint3A Center;
    NiPoint3A HalfExtents;
};

extern const float real_bf800000;  // -1.0f
extern const float real_3f800000;  // 1.0f

// src: PC_PDB_2019 0x141cac760
bool BSMultiBoundAABB::MoveToWorld(const NiTransform& akWorld)
{
    NiPoint3A kCenter;
    _mm_store_ps(&kCenter.x, akWorld * Center);
    SetCenter(kCenter);
    HalfExtents *= akWorld.m_fScale;
    float fSum0 = akWorld.m_Rotate.RowSum(0);
    float fSum1 = akWorld.m_Rotate.RowSum(1);
    float fSum2 = akWorld.m_Rotate.RowSum(2);
    if ((fabs(fSum0 - real_bf800000) > 0.001f && fabs(fSum0 - real_3f800000) > 0.001f)
        || (fabs(fSum1 - real_bf800000) > 0.001f && fabs(fSum1 - real_3f800000) > 0.001f)
        || (fabs(fSum2 - real_bf800000) > 0.001f && fabs(fSum2 - real_3f800000) > 0.001f))
        return false;
    _mm_store_ps(&HalfExtents.x, akWorld.m_Rotate * HalfExtents);
    HalfExtents.x = fabs(HalfExtents.x);
    HalfExtents.y = fabs(HalfExtents.y);
    HalfExtents.z = fabs(HalfExtents.z);
    return true;
}
}   // namespace ns_BSMultiBoundAABB_MoveToWorld
