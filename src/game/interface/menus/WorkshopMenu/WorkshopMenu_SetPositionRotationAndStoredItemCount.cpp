#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS
#define NIPOINT4_SPECIAL_MEMBERS
#define BSFIXEDSTRING_SPECIAL_MEMBERS
#define BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS
#include "BSFixedString.h"
#include "BSIntrusiveRefCounted.h"
#include "BSTArray_inst.h"
#include "BSTSmartPointer_BSConnectPoint_Parent_BSTSmartPointerIntrusiveRefCount.h"
#include "MemoryManager.h"
#include "NiPoint2.h"
#include "NiTransform.h"
#include <xmmintrin.h>
#include "NiExtraData.h"
#include "NiObjectNET.h"
#include "types/EaseOutInterpolator.h"

namespace DirectX {
void XMScalarSinCos(float *pSin, float *pCos, float Value);
}
extern const __m128 DirectX_g_XMIdentityR2, DirectX_g_XMNegateX;
struct RotationMatrix4 {
  __m128 r[4];
};

static __forceinline RotationMatrix4 RotationZ(float afAngle) {
  float fSin;
  float fCos;
  DirectX::XMScalarSinCos(&fSin, &fCos, afAngle);

  __m128 vSin = _mm_set_ss(fSin);
  __m128 vCos = _mm_set_ss(fCos);
  vCos = _mm_unpacklo_ps(vCos, vSin);
  RotationMatrix4 M;
  M.r[0] = vCos;
  vCos = _mm_shuffle_ps(vCos, vCos, _MM_SHUFFLE(3, 2, 0, 1));
  vCos = _mm_mul_ps(vCos, DirectX_g_XMNegateX);
  M.r[1] = vCos;
  M.r[2] = DirectX_g_XMIdentityR2;
  M.r[3] = _mm_set_ps(1.0f, 0.0f, 0.0f, 0.0f);
  return M;
}

static inline __m128 loadRow(const NiPoint4 &row) { return _mm_load_ps(row.m_pt); }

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

static inline NiMatrix3 multiply(const NiMatrix3 &rotation, const NiMatrix3 &orientation) {
  NiMatrix3 product;
  AxisValue xAxis(loadRow(rotation.m_pEntry[0]));
  AxisValue yAxis(loadRow(rotation.m_pEntry[1]));
  AxisValue zAxis(loadRow(rotation.m_pEntry[2]));
  AxisValue first(loadRow(orientation.m_pEntry[0]));
  // Q14: Name the first row's X contribution before adding Y.
  AxisValue firstX = first.splat<0>() * xAxis;
  _mm_store_ps(product.m_pEntry[0].m_pt,
               (first.splat<1>() * yAxis + firstX) + first.splat<2>() * zAxis);
  AxisValue second(loadRow(orientation.m_pEntry[1]));
  _mm_store_ps(product.m_pEntry[1].m_pt,
               (second.splat<1>() * yAxis + second.splat<0>() * xAxis) +
                   second.splat<2>() * zAxis);
  AxisValue third(loadRow(orientation.m_pEntry[2]));
  _mm_store_ps(product.m_pEntry[2].m_pt, (third.splat<1>() * yAxis + third.splat<0>() * xAxis) +
                                             third.splat<2>() * zAxis);
  return product;
}

static __forceinline void MakeZRotation(NiMatrix3 &kzrot, float angle) {
  RotationMatrix4 r = RotationZ(angle);
  _mm_store_ps(kzrot.m_pEntry[0].m_pt, r.r[0]);
  _mm_store_ps(kzrot.m_pEntry[1].m_pt, r.r[1]);
  _mm_store_ps(kzrot.m_pEntry[2].m_pt, r.r[2]);
}

static inline void CopyRotation(NiMatrix3 &rot, const NiMatrix3 &original) {
  _mm_store_ps(rot.m_pEntry[0].m_pt, loadRow(original.m_pEntry[0]));
  _mm_store_ps(rot.m_pEntry[1].m_pt, loadRow(original.m_pEntry[1]));
  _mm_store_ps(rot.m_pEntry[2].m_pt, loadRow(original.m_pEntry[2]));
}


class NiUpdateData;
struct __declspec(align(16)) AlignedPoint : NiPoint3A {
  AlignedPoint() {}
  AlignedPoint(const NiPoint3 &p) {
    x = p.x;
    y = p.y;
    z = p.z;
  }
  AlignedPoint(__m128 v) { _mm_store_ps(&x, v); }
  __m128 packed() const { return _mm_load_ps(&x); }
  operator __m128() const { return packed(); }
  AlignedPoint operator+(__m128 v) const { return _mm_add_ps(packed(), v); }
  AlignedPoint operator*(float s) const { return _mm_mul_ps(packed(), _mm_set1_ps(s)); }
};

static inline AlignedPoint rotate(const NiMatrix3 &m, const NiPoint3 &p) {
  AlignedPoint result;
  result.x = p.x * m.m_pEntry[0].v.x + p.y * m.m_pEntry[1].v.x + p.z * m.m_pEntry[2].v.x;
  result.y = p.x * m.m_pEntry[0].v.y + p.y * m.m_pEntry[1].v.y + p.z * m.m_pEntry[2].v.y;
  result.z = p.x * m.m_pEntry[0].v.z + p.y * m.m_pEntry[1].v.z + p.z * m.m_pEntry[2].v.z;
  return result;
}

// The transform returns its aligned output slot by address.
// @f4-second-body 0x14000a540
AlignedPoint &NiTransform_operator_mul_NiPoint3(const NiTransform *self, AlignedPoint &out,
                            const NiPoint3 &arPoint) {
  _mm_store_ps(&out.x, (rotate(self->m_Rotate, arPoint) * self->m_fScale +
                        AlignedPoint(self->m_Translate)));
  return out;
}

class NiAVObject : public NiObjectNET {
public:
  void Update(NiUpdateData &arData);
  NiTransform local, world;
  NiPoint3 worldBoundCenter;
};

class NiUpdateData {
public:
  float time;
  void *parent, *camera;
  unsigned flags;
  NiUpdateData() : time(0), parent(0), camera(0), flags(0) {}
};

class BGSTransform {
public:
  void ApplyTo3D(NiAVObject *ap3D);
};

struct BGSPreviewTransform {
  void *methods;
  BGSTransform *transform;
};
class TESBoundObject {
public:
  struct Methods {
    void *formMethods[69];
    BGSPreviewTransform *(*GetPreviewTransform)(TESBoundObject *);
  } *methods;
};

class GetCurrentPositionFunctor;
template <class T, class Easing, class Clock> class BSTInterpolator {
public:
  float time;
  T start, end;
  float elapsed, duration, position;
  __forceinline T Get() {
    float t = GetInterpolationValue();
    return start + (end - start) * t;
  }

protected:
  float GetInterpolationValue();
};

typedef BSTInterpolator<float, EaseOutInterpolator, GetCurrentPositionFunctor>
    GlassInterpolator;
class WorkshopMenu {
  char baseMenu[0x100];
  BSTArray<NiPoint3, BSTArrayHeapAllocator> Item3DPositions[4];
  char displayAndInventoryState[0x308 - 0x160];
  GlassInterpolator UpDownGlassAnimationInterpolator, LeftRightGlassAnimationInterpolator[4];

protected:
  void SetPositionRotationAndStoredItemCount(TESBoundObject *, NiAVObject *, unsigned, unsigned,
                                             float);
};

extern BSFixedString strWorkshopMenu3D, BSConnectPoint_Parents_TagS, FixedStrings_strRotationPointString;
extern unsigned BSGraphics_gState_uiBackBufferWidth, BSGraphics_gState_uiBackBufferHeight;
extern float fWorkshopMenuItem3DScale_uValue_str;
namespace Interface3D {
class Renderer {
public:
  static Renderer *GetByName(const BSFixedString &astrName);
  void GetWorldPointFromScreenPoint(NiPoint3 &arWorldPoint, NiPoint2 &arScreenPoint,
                                    float afDistance, bool abAdjustForAspectRatio);
};

} // namespace Interface3D

namespace BSConnectPoint {
class Parent : public BSIntrusiveRefCounted {
public:
  BSFixedString strParent, strName;
  float kRotation[4];
  NiPoint3 kTranslation;
  static void operator delete(void *apMem) {
    MemoryManager::Instance().Deallocate(apMem, false);
  }
};

typedef BSTSmartPointer<Parent, BSTSmartPointerIntrusiveRefCount> ParentHandle;
// The returned handle releases its intrusive reference after the coordinate conversion.
struct ParentPtr : ParentHandle {
  ~ParentPtr() {
    Parent *p = pPtr;
    if (p && !p->DecRef())
      delete p;
  }
};

class Parents {
public:
  // FindMatch returns an owning handle in a hidden result slot.
  ParentPtr FindMatch(const BSFixedString &arName, const char *apSuffix) const;
};

} // namespace BSConnectPoint

// src: PC_PDB_2019 0x140bf54e0
void WorkshopMenu::SetPositionRotationAndStoredItemCount(TESBoundObject *pboundObj,
                                                         NiAVObject *pobj, unsigned uirow,
                                                         unsigned uicolumn,
                                                         float afItemRotation) {
  if (uirow < 4 && uicolumn < Item3DPositions[uirow].size) {

    if (!LeftRightGlassAnimationInterpolator[uirow].duration ||
        (LeftRightGlassAnimationInterpolator[uirow].end == 0 && uicolumn >= 1 &&
         uicolumn <= 9) ||
        (LeftRightGlassAnimationInterpolator[uirow].end == 1 && uicolumn >= 2 &&
         uicolumn <= 10)) {
      BGSPreviewTransform *preview = pboundObj->methods->GetPreviewTransform(pboundObj);
      BGSTransform *transform = preview ? preview->transform : 0;
      NiUpdateData updateData;
      if (transform) {
        transform->ApplyTo3D(pobj);
        pobj->Update(updateData);
        float width = float(BSGraphics_gState_uiBackBufferWidth), height = float(BSGraphics_gState_uiBackBufferHeight);
        NiPoint3 position = static_cast<NiPoint3 *>(Item3DPositions[uirow].data)[uicolumn];
        float dy = 0;
        if (UpDownGlassAnimationInterpolator.duration)
          dy = UpDownGlassAnimationInterpolator.Get();
        float dx = 0;
        if (LeftRightGlassAnimationInterpolator[uirow].duration)
          dx = LeftRightGlassAnimationInterpolator[uirow].Get();
        dx *= -170.f;
        dy *= 170.f;
        position.x += dx;
        position.y += dy;
        NiPoint2 screenPoint = {(width / 1920.f) * position.x, (height / 1080.f) * position.y};
        NiPoint3 worldLoc;
        NiPoint3 translation = pobj->local.m_Translate;
        Interface3D::Renderer *renderer = Interface3D::Renderer::GetByName(strWorkshopMenu3D);
        if (renderer)
          renderer->GetWorldPointFromScreenPoint(worldLoc, screenPoint,
                                                 translation.Length() * fWorkshopMenuItem3DScale_uValue_str, true);
        pobj->local.m_Translate = worldLoc;
        pobj->Update(updateData);
        NiMatrix3 rot, addedRot;
        CopyRotation(rot, pobj->local.m_Rotate);

        MakeZRotation(addedRot, -afItemRotation);
        pobj->local.m_Rotate = multiply(rot, addedRot);
        pobj->Update(updateData);
        NiPoint3 center = pobj->worldBoundCenter;
        const BSConnectPoint::Parents *parents =
            reinterpret_cast<const BSConnectPoint::Parents *>(
                pobj->GetExtraData(BSConnectPoint_Parents_TagS));
        if (parents) {
          BSConnectPoint::ParentPtr ppoint = parents->FindMatch(FixedStrings_strRotationPointString, 0);
          if (ppoint.pPtr) {
            AlignedPoint location;
            center = NiTransform_operator_mul_NiPoint3(&pobj->world, location, ppoint.pPtr->kTranslation);
          }
        }
        worldLoc += pobj->world.m_Translate - center;
        pobj->local.m_Translate = worldLoc;
        return;
      }
      pobj->local.m_Translate = NiPoint3(10000, 10000, 10000);
      return;
    }
  }
  pobj->local.m_Translate = NiPoint3(10000, 10000, 10000);
}
