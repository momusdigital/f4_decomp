// Functions of shared/tesforms/objects/TESObject in the original source (src: PDB 1.10.155).
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include <float.h>
#include "NiRefObject.h"
#include "NiTransform.h"
#include "BSFixedString.h"
#include <xmmintrin.h>
#include <math.h>
#include "NiAVObject.h"
#include "NiMatrix3.h"
#include "types/BSDynamicTriShape.h"
#include "types/BSFadeNode.h"
#include "types/BSMultiBoundNode.h"
#include "types/BSSegmentedTriShape.h"
#include "types/BSSubIndexTriShape.h"

// @f4 0x140324630  shared/tesforms/objects/TESObject.cpp:831
namespace ns_TESBoundObject_SetBoundMinMax {
struct NiPoint3 {
  float x, y, z;
  NiPoint3() {}
  void setAll(float value) { x = y = z = value; }
  NiPoint3(float x, float y, float z) : x(x), y(y), z(z) {}
  NiPoint3 &operator=(const NiPoint3 &p) {
    x = p.x;
    y = p.y;
    z = p.z;
    return *this;
  }
  NiPoint3 &operator+=(const NiPoint3 &p) {
    x += p.x;
    y += p.y;
    z += p.z;
    return *this;
  }
  NiPoint3 &operator-=(const NiPoint3 &p) {
    x -= p.x;
    y -= p.y;
    z -= p.z;
    return *this;
  }
  bool fitsShort() const {
    return x <= 32767.0f && x >= -32768.0f && y <= 32767.0f && y >= -32768.0f &&
           z <= 32767.0f && z >= -32768.0f;
  }
};
struct NiRTTI {
  const char *name;
  const NiRTTI *parent;
};
struct NiExtraData {
  virtual ~NiExtraData();
  virtual void *getObject();
  virtual const NiRTTI *getRTTI() const;
  bool isKindOf(const NiRTTI *expected) const {
    for (const NiRTTI *type = getRTTI(); type; type = type->parent)
      if (type == expected)
        return true;
    return false;
  }
  char dataState[0x10];
};
struct BSBound : NiExtraData {
  NiPoint3 center, extents;
};
struct NiNPShortPoint3 {
  short x, y, z;
  bool operator==(const NiNPShortPoint3 &p) const {
    return x == p.x && y == p.y && z == p.z;
  }
  void set(const NiPoint3 &p) {
    x = (short)p.x;
    y = (short)p.y;
    z = (short)p.z;
  }
};
struct TESBoundObject {
  char formState[0x20];
  NiNPShortPoint3 low, high;
    void SetBoundMinMax(NiAVObject *node);
};
extern BSFixedString BSBound_TagS;
extern NiRTTI BSBound_ms_RTTI;
extern NiPoint3 NiPoint3_ZERO;
extern NiMatrix3 NiMatrix3_IDENTITY;
extern unsigned NiNPShortPoint3_GetZERO_local_static_guard;
extern NiNPShortPoint3 NiNPShortPoint3_GetZERO_ZERO;
extern NiExtraData *NiObjectNET_GetExtraData(NiAVObject *, const BSFixedString &);
extern bool TESBoundObject_CalcBoundingBox(TESBoundObject *, NiAVObject *, NiPoint3 &,
                          NiPoint3 &, const NiPoint3 &, const NiMatrix3 &,
                          const float &);
void TESBoundObject::SetBoundMinMax(NiAVObject *apData3D) {
  if (!apData3D)
    return;
  if (low.x != -32768) {
    if (!(low == high))
      return;
    if (!(NiNPShortPoint3_GetZERO_local_static_guard & 1)) {
      NiNPShortPoint3_GetZERO_local_static_guard |= 1;
      NiNPShortPoint3_GetZERO_ZERO.x = 0;
      NiNPShortPoint3_GetZERO_ZERO.y = 0;
      NiNPShortPoint3_GetZERO_ZERO.z = 0;
    }
    if (!(low == NiNPShortPoint3_GetZERO_ZERO))
      return;
  }
  NiPoint3 boundMin, boundMax;
  boundMin.setAll(FLT_MAX);
  boundMax.setAll(-FLT_MAX);
  NiExtraData *extra = NiObjectNET_GetExtraData(apData3D, BSBound_TagS);
  BSBound *bound =
      extra ? (extra->isKindOf(&BSBound_ms_RTTI) ? static_cast<BSBound *>(extra)
                                               : 0)
            : 0;
  if (bound) {
    boundMin = bound->center;
    boundMin -= bound->extents;
    boundMax = bound->center;
    boundMax += bound->extents;
  } else if (!TESBoundObject_CalcBoundingBox(this, apData3D, boundMin, boundMax, NiPoint3_ZERO, NiMatrix3_IDENTITY,
                            1.0f)) {
    boundMin = NiPoint3_ZERO;
    boundMax = NiPoint3_ZERO;
  }
  if (boundMin.fitsShort() && boundMax.fitsShort()) {
    low.set(boundMin);
    high.set(boundMax);
  }
}
}   // namespace ns_TESBoundObject_SetBoundMinMax

// @f4 0x140324b10  shared/tesforms/objects/TESObject.cpp:979
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_TESBoundObject_CalcBoundingBoxRecursive {
#define NIPOINT3_SPECIAL_MEMBERS

// The shared matrix declaration omits TransformVertices. Its first two arguments are references.
extern void NiMatrix3_TransformVertices(const NiMatrix3 &, const NiPoint3 &, unsigned, const NiPoint3 *,
                          NiPoint3 *);
struct AxisValue {
  __m128 data;
  AxisValue(__m128 v) : data(v) {}
  operator __m128() const { return data; }
  AxisValue operator+(AxisValue v) const { return _mm_add_ps(data, v.data); }
  AxisValue operator*(AxisValue v) const { return _mm_mul_ps(data, v.data); }
  template <int lane> AxisValue splat() const {
    return _mm_shuffle_ps(data, data, _MM_SHUFFLE(lane, lane, lane, lane));
  }
};
static __forceinline NiMatrix3 Multiply(const NiMatrix3 &arRot, const NiMatrix3 &local) {
  NiMatrix3 rot;
  AxisValue a(_mm_load_ps(local.m_pEntry[0].m_pt));
  AxisValue x(*reinterpret_cast<const __m128 *>(arRot.m_pEntry[0].m_pt));
  AxisValue y(_mm_load_ps(arRot.m_pEntry[1].m_pt));
  AxisValue b(_mm_load_ps(local.m_pEntry[1].m_pt));
  AxisValue z(*reinterpret_cast<const __m128 *>(arRot.m_pEntry[2].m_pt));
  AxisValue ax = a.splat<0>() * x;
  __m128 row0 = (a.splat<1>() * y + ax) + a.splat<2>() * z;
  _mm_store_ps(rot.m_pEntry[0].m_pt, row0);
  __m128 row1 = (b.splat<1>() * y + b.splat<0>() * x) + b.splat<2>() * z;
  AxisValue c(_mm_load_ps(local.m_pEntry[2].m_pt));
  __m128 row2 = (c.splat<1>() * y + c.splat<0>() * x) + c.splat<2>() * z;
  _mm_store_ps(rot.m_pEntry[1].m_pt, row1);
  _mm_store_ps(rot.m_pEntry[2].m_pt, row2);
  return rot;
}
class BSGeometry;
class BSTriShape;
class NiGeometry;
class NiNode;
class NiParticles;
class NiRTTI;
class NiSwitchNode;
class NiTriBasedGeom;
class NiTriShape;
class NiTriStrips;
class NiObject : public NiRefObject {
public:
  virtual const NiRTTI *GetRTTI() const;
  virtual NiNode *IsNode();
  virtual const NiNode *IsNode() const;
  virtual NiSwitchNode *IsSwitchNode();
  virtual BSFadeNode *IsFadeNode();
  virtual BSMultiBoundNode *IsMultiBoundNode();
  virtual BSGeometry *IsGeometry();
  virtual NiTriStrips *IsTriStrips();
  virtual BSTriShape *IsTriShape();
  virtual BSDynamicTriShape *IsDynamicTriShape();
  virtual BSSegmentedTriShape *IsSegmentedTriShape();
  virtual BSSubIndexTriShape *IsSubIndexTriShape();
  virtual NiGeometry *IsNiGeometry();
  virtual NiTriBasedGeom *IsNiTriBasedGeom();
  virtual NiTriShape *IsNiTriShape();
  virtual NiParticles *IsParticlesGeom();
};
class NiAVObject : public NiObject {
public:
  BSFixedString m_kName;
  char sceneState[0x18];
  NiTransform m_kLocal;
};
class NiNode : public NiAVObject {
public:
  char parentState[0x128 - 0x70];
  NiAVObject **children;
  unsigned short capacity, freeIndex;
};
namespace BSGraphics {
class DynamicTriShape;
}
class BSGeometry : public NiAVObject {
public:
  char geometryState[0x148 - 0x70];
  BSGraphics::DynamicTriShape *pRendererData;
  uint64_t uiVertexDesc;
  char registration[8];
  uint64_t GetVertexDesc() const;
  static unsigned CalculateVertexAttributeStreamExt(uint64_t, int);
};
class BSTriShape : public BSGeometry {
public:
  unsigned TriangleCount;
  unsigned short VertexCount;
};
namespace BSGraphics {
class TriShapeDataAccess {
public:
  char accessState[0x28];
  const unsigned char *vertices;
};
class Renderer {
public:
  void ReleaseTriShapeDataAccess(TriShapeDataAccess *);
};
} // namespace BSGraphics
using BSGraphics::Renderer;
using BSGraphics::TriShapeDataAccess;
extern Renderer BSGraphics_gRenderer;
extern BSFixedString FixedStrings_strEditorMarker;
const char *BSstristr(const char *, const char *);

// The renderer receives the shape and the wait flag after the receiver.
extern TriShapeDataAccess *BSGraphics_Renderer_GetTriShapeDataAccess_TriShape(Renderer *, BSGraphics::DynamicTriShape *, bool);
namespace DirectX {
namespace PackedVector {
float XMConvertHalfToFloat(unsigned short);
}
} // namespace DirectX

struct Half4 {
  unsigned short x, y, z, w;
};
struct PackedPoint {
  union {
    __m128 packed;
    float coord[4];
  };
  static PackedPoint Full(const void *ptr) {
    PackedPoint p;
    p.packed = _mm_loadu_ps(static_cast<const float *>(ptr));
    return p;
  }
  static PackedPoint Half(const Half4 *h) {
    PackedPoint p;
    p.coord[0] = DirectX::PackedVector::XMConvertHalfToFloat(h->x);
    p.coord[1] = DirectX::PackedVector::XMConvertHalfToFloat(h->y);
    p.coord[2] = DirectX::PackedVector::XMConvertHalfToFloat(h->z);
    p.coord[3] = DirectX::PackedVector::XMConvertHalfToFloat(h->w);
    PackedPoint result;
    result.packed = _mm_load_ps(p.coord);
    return result;
  }
};
class TESBoundObject {
public:
  static void CalcBoundingBoxRecursive(NiAVObject *, NiPoint3 *, NiPoint3 *, bool &, bool &,
                                       const NiPoint3 &, const NiMatrix3 &, float, bool);
};
// src: PC_PDB_2019 0x140324b10
void TESBoundObject::CalcBoundingBoxRecursive(NiAVObject *apObject, NiPoint3 *apMin,
                                              NiPoint3 *apMax, bool &abHitTriBasedGeom,
                                              bool &abHitParticlesGeom, const NiPoint3 &arPos,
                                              const NiMatrix3 &arRot, float afScale,
                                              bool abAllowMarkers) {
  if (!apObject)
    return;
  NiNode *node = apObject->IsNode();
  if (node) {
    for (unsigned i = node->freeIndex; i;) {
      NiAVObject *child = node->children[--i];
      if (child) {
        NiMatrix3 rot = Multiply(arRot, child->m_kLocal.m_Rotate);
        __declspec(align(16)) NiPoint3A product;
        const NiPoint3 &t = child->m_kLocal.m_Translate;
        product.x =
            t.x * arRot.m_pEntry[0].v.x + t.y * arRot.m_pEntry[1].v.x + t.z * arRot.m_pEntry[2].v.x;
        product.y =
            t.x * arRot.m_pEntry[0].v.y + t.y * arRot.m_pEntry[1].v.y + t.z * arRot.m_pEntry[2].v.y;
        product.z =
            t.x * arRot.m_pEntry[0].v.z + t.y * arRot.m_pEntry[1].v.z + t.z * arRot.m_pEntry[2].v.z;

        __m128 scaled = _mm_mul_ps(_mm_load_ps(&product.x), _mm_set1_ps(afScale));
        float px = _mm_cvtss_f32(_mm_add_ss(scaled, _mm_load_ss(&arPos.x)));
        float py = arPos.y + _mm_cvtss_f32(_mm_shuffle_ps(scaled, scaled, 0x55));
        float pz = arPos.z + _mm_cvtss_f32(_mm_shuffle_ps(scaled, scaled, 0xaa));
        NiPoint3 pos(px, py, pz);
        CalcBoundingBoxRecursive(child, apMin, apMax, abHitTriBasedGeom, abHitParticlesGeom, pos,
                                 rot, afScale * child->m_kLocal.m_fScale, abAllowMarkers);
      }
    }
    return;
  }
  BSTriShape *shape;
  if (apObject->IsTriShape() && !apObject->IsDynamicTriShape() &&
      (shape = static_cast<BSTriShape *>(apObject))->VertexCount > 0u &&
      (abAllowMarkers || !BSstristr(shape->m_kName.QString(), FixedStrings_strEditorMarker.QString()))) {
    bool full = BSGeometry::CalculateVertexAttributeStreamExt(shape->GetVertexDesc(), 0) == 1;
    if (shape->pRendererData) {
      TriShapeDataAccess *access = BSGraphics_Renderer_GetTriShapeDataAccess_TriShape(&BSGraphics_gRenderer, shape->pRendererData, true);
      unsigned stride = static_cast<unsigned>(shape->uiVertexDesc << 2) & 0x3c;
      const unsigned char *v = access->vertices;
      const unsigned char *end = v + shape->VertexCount * stride;
      const Half4 *firstHalf = reinterpret_cast<const Half4 *>(v);
      const PackedPoint &first = full ? PackedPoint::Full(v) : PackedPoint::Half(firstHalf);
      __m128 low = first.packed, high = low;
      const unsigned char *current = v + stride;
      if (current != end) {
        const unsigned char *halfVertex = current;
        do {
          const PackedPoint &point =
              full ? PackedPoint::Full(current)
                   : PackedPoint::Half(reinterpret_cast<const Half4 *>(halfVertex));
          low = _mm_min_ps(low, point.packed);
          high = _mm_max_ps(high, point.packed);
          halfVertex += stride;
          current += stride;
        } while (halfVertex != end);
      }
      NiPoint3 ab[2];
      ab[0].x = _mm_cvtss_f32(low);
      ab[0].y = _mm_cvtss_f32(_mm_shuffle_ps(low, low, 0x55));
      ab[0].z = _mm_cvtss_f32(_mm_shuffle_ps(low, low, 0xaa));
      ab[1].x = _mm_cvtss_f32(high);
      ab[1].y = _mm_cvtss_f32(_mm_shuffle_ps(high, high, 0x55));
      ab[1].z = _mm_cvtss_f32(_mm_shuffle_ps(high, high, 0xaa));
      NiPoint3 transformed[2];
      NiMatrix3_TransformVertices(arRot, arPos, 2, ab, transformed);
      transformed[0].x *= afScale;
      transformed[0].y *= afScale;
      transformed[0].z *= afScale;
      transformed[1].x *= afScale;
      transformed[1].y *= afScale;
      transformed[1].z *= afScale;
      ab[0].x = transformed[0].x;
      ab[0].y = transformed[0].y;
      ab[0].z = transformed[0].z;
      ab[1].x = transformed[0].x;
      ab[1].y = transformed[0].y;
      ab[1].z = transformed[0].z;
      if (transformed[1].x < ab[0].x)
        ab[0].x = transformed[1].x;
      if (transformed[1].x > ab[1].x)
        ab[1].x = transformed[1].x;
      if (transformed[1].y < ab[0].y)
        ab[0].y = transformed[1].y;
      if (transformed[1].y > ab[1].y)
        ab[1].y = transformed[1].y;
      if (transformed[1].z < ab[0].z)
        ab[0].z = transformed[1].z;
      if (transformed[1].z > ab[1].z)
        ab[1].z = transformed[1].z;
      if (ab[0].x < apMin->x)
        apMin->x = ab[0].x;
      if (ab[1].x > apMax->x)
        apMax->x = ab[1].x;
      if (ab[0].y < apMin->y)
        apMin->y = ab[0].y;
      if (ab[1].y > apMax->y)
        apMax->y = ab[1].y;
      if (ab[0].z < apMin->z)
        apMin->z = ab[0].z;
      if (ab[1].z > apMax->z)
        apMax->z = ab[1].z;
      BSGraphics_gRenderer.ReleaseTriShapeDataAccess(access);
    }
    abHitTriBasedGeom = true;
  } else if (apObject->IsParticlesGeom())
    abHitParticlesGeom = true;
}
}   // namespace ns_TESBoundObject_CalcBoundingBoxRecursive
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")

// @f4 0x140325170  shared/tesforms/objects/TESObject.cpp:1101
namespace ns_TESBoundObject_GetBoundSize {
struct TESBoundObject
{
    uint8_t unknown000[0x20];
    uint16_t BoundData_BoundMin_x;
    uint16_t BoundData_BoundMin_y;
    uint16_t BoundData_BoundMin_z;
    uint16_t BoundData_BoundMax_x;
    uint16_t BoundData_BoundMax_y;
    uint16_t BoundData_BoundMax_z;
    float GetBoundSize() const;
};

extern float real_3f000000;

float TESBoundObject::GetBoundSize() const
{
    int16_t deltaX = BoundData_BoundMin_x - BoundData_BoundMax_x;
    int16_t deltaY = BoundData_BoundMin_y - BoundData_BoundMax_y;
    int16_t deltaZ = BoundData_BoundMin_z - BoundData_BoundMax_z;
    int squaredDistance = deltaX * deltaX + deltaY * deltaY + deltaZ * deltaZ;
    return sqrtf((float)squaredDistance) * real_3f000000;
}
}   // namespace ns_TESBoundObject_GetBoundSize

// @f4 0x1403251c0  shared/tesforms/objects/TESObject.cpp:1108
namespace ns_TESBoundObject_GetBoundXYSize {
extern "C" float real_3f000000;

// src: reasoned name
struct TESBoundObject
{
    uint8_t  m_auGap00[0x20];
    uint16_t BoundData_BoundMin_x;  // 0x20
    uint16_t BoundData_BoundMin_y;  // 0x22
    uint16_t BoundData_BoundMin_z;  // 0x24
    uint16_t BoundData_BoundMax_x;  // 0x26
    uint16_t BoundData_BoundMax_y;  // 0x28
    float GetBoundXYSize();
};

// src: reasoned name — the length of the 2-D difference, scaled.
float TESBoundObject::GetBoundXYSize()
{
    int16_t dx = (int16_t)(BoundData_BoundMin_x - BoundData_BoundMax_x);
    int16_t dy = (int16_t)(BoundData_BoundMin_y - BoundData_BoundMax_y);
    int d2 = dx * dx + dy * dy;
    return sqrtf((float)d2) * real_3f000000;
}
}   // namespace ns_TESBoundObject_GetBoundXYSize
