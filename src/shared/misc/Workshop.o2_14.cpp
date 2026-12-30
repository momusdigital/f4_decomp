// Functions of shared/misc/Workshop in the original source (src: PDB 1.10.155).
#define HK_DISABLE_MATH_CONSTRUCTORS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <xmmintrin.h>
#include <emmintrin.h>
#include "NiTransform.h"
#include "TESObjectREFR.h"

// @f4 0x140216b80  shared/misc/Workshop.cpp:10811
#pragma push_macro("HK_DISABLE_ALL_MATH_CONSTRUCTORS")
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_ALL_MATH_CONSTRUCTORS
#define NIPOINT3COPY_SPECIAL_MEMBERS

namespace DirectX {
struct XMVECTORF32 {
  __m128 v;
};
struct XMVECTORI32 {
  __m128 v;
};
extern const XMVECTORF32 g_XMIdentityR3, g_XMOne;
extern const XMVECTORI32 g_XMMask3, g_XMMaskW;
} // namespace DirectX

extern const __m128 vBS2HkScaleSC_Workshop;

static inline __m128 LoadRow(const NiPoint4 &row) { return _mm_load_ps(row.m_pt); }

static inline __m128 LoadTranslation(const NiTransform &transform) {
  return _mm_load_ps(&transform.m_Translate.x);
}

struct TransformRows {
  __m128 axis[3];
  __m128 translation;
};

static __forceinline __m128 TransformDirection(__m128 translation, __m128 x, __m128 y, __m128 z) {
  // Weight the rotation rows by the three translation components.
  translation =
      _mm_add_ps(_mm_mul_ps(_mm_shuffle_ps(translation, translation, 0xaa), z),
                 _mm_add_ps(_mm_mul_ps(_mm_shuffle_ps(translation, translation, 0), x),
                            _mm_mul_ps(_mm_shuffle_ps(translation, translation, 0x55), y)));
  return translation;
}
static __forceinline void InvertTransform(const NiTransform &source, NiTransform &dest) {
  __m128 x = _mm_load_ps(source.m_Rotate.m_pEntry[0].m_pt);
  __m128 y = _mm_load_ps(source.m_Rotate.m_pEntry[1].m_pt);
  __m128 z = _mm_load_ps(source.m_Rotate.m_pEntry[2].m_pt);
  __m128 w = DirectX::g_XMIdentityR3.v;
  const __m128 xy = _mm_shuffle_ps(x, y, 0x44);
  const __m128 xyHigh = _mm_shuffle_ps(x, y, 0xee);
  const __m128 zw = _mm_shuffle_ps(z, w, 0x44);
  __m128 translation = _mm_load_ps(&source.m_Translate.x);
  x = _mm_shuffle_ps(xy, zw, 0x88);
  y = _mm_shuffle_ps(xy, zw, 0xdd);
  const __m128 zwHigh = _mm_shuffle_ps(z, w, 0xee);
  z = _mm_shuffle_ps(xyHigh, zwHigh, 0x88);
  __m128 scale = _mm_div_ps(DirectX::g_XMOne.v, _mm_shuffle_ps(translation, translation, 0xff));
  translation = _mm_sub_ps(_mm_setzero_ps(), translation);
  __m128 inv = _mm_mul_ps(TransformDirection(translation, x, y, z), scale);
  // Store the reciprocal scale in the W component.
  inv = _mm_shuffle_ps(inv, inv, 0x27);
  inv = _mm_move_ss(inv, scale);
  inv = _mm_shuffle_ps(inv, inv, 0x27);
  _mm_store_ps(dest.m_Rotate.m_pEntry[0].m_pt, x);
  _mm_store_ps(dest.m_Rotate.m_pEntry[1].m_pt, y);
  _mm_store_ps(dest.m_Rotate.m_pEntry[2].m_pt, z);
  _mm_store_ps(&dest.m_Translate.x, inv);
}

static inline TransformRows Compose(const NiTransform &left, const NiTransform &rhs) {
  TransformRows result;
  TransformRows basis;
  // Q14: Keep the first axis separate to preserve the order of the products.
  basis.axis[0] = LoadRow(left.m_Rotate.m_pEntry[0]);
  const __m128 xAxis = basis.axis[0];
  basis.axis[1] = LoadRow(left.m_Rotate.m_pEntry[1]);
  basis.axis[2] = LoadRow(left.m_Rotate.m_pEntry[2]);
  basis.translation = LoadTranslation(left);
  __m128 first = LoadRow(rhs.m_Rotate.m_pEntry[0]);
  __m128 second = LoadRow(rhs.m_Rotate.m_pEntry[1]);
  result.axis[0] =
      _mm_add_ps(_mm_add_ps(_mm_mul_ps(_mm_shuffle_ps(first, first, 0), xAxis),
                            _mm_mul_ps(_mm_shuffle_ps(first, first, 0x55), basis.axis[1])),
                 _mm_mul_ps(_mm_shuffle_ps(first, first, 0xaa), basis.axis[2]));
  result.axis[1] =
      _mm_add_ps(_mm_add_ps(_mm_mul_ps(_mm_shuffle_ps(second, second, 0), xAxis),
                            _mm_mul_ps(_mm_shuffle_ps(second, second, 0x55), basis.axis[1])),
                 _mm_mul_ps(_mm_shuffle_ps(second, second, 0xaa), basis.axis[2]));
  __m128 third = LoadRow(rhs.m_Rotate.m_pEntry[2]);
  result.axis[2] =
      _mm_add_ps(_mm_add_ps(_mm_mul_ps(_mm_shuffle_ps(third, third, 0), xAxis),
                            _mm_mul_ps(_mm_shuffle_ps(third, third, 0x55), basis.axis[1])),
                 _mm_mul_ps(_mm_shuffle_ps(third, third, 0xaa), basis.axis[2]));
  __m128 rhsVec = LoadTranslation(rhs);
  __m128 rotated =
      _mm_add_ps(_mm_add_ps(_mm_mul_ps(_mm_shuffle_ps(rhsVec, rhsVec, 0x55), basis.axis[1]),
                            _mm_mul_ps(_mm_shuffle_ps(rhsVec, rhsVec, 0), xAxis)),
                 _mm_mul_ps(_mm_shuffle_ps(rhsVec, rhsVec, 0xaa), basis.axis[2]));
  __m128 factor = _mm_shuffle_ps(basis.translation, basis.translation, 0xff);
  __m128 translation = _mm_and_ps(basis.translation, DirectX::g_XMMask3.v);
  __m128 w = _mm_and_ps(rhsVec, DirectX::g_XMMaskW.v);
  __m128 xyz = _mm_and_ps(rotated, DirectX::g_XMMask3.v);
  __m128 composed = _mm_or_ps(w, xyz);
  __m128 t = _mm_add_ps(_mm_mul_ps(composed, factor), translation);
  result.translation = t;
  return result;
}

static inline const __m128 &PackedRow(const NiPoint4 &row) {
  return *reinterpret_cast<const __m128 *>(row.m_pt);
}

static inline void Convert(hkTransformf &result, const NiTransform &src) {
  // The fourth lane of the packed translation holds the scale.
  __m128 t = _mm_mul_ps(*reinterpret_cast<const __m128 *>(&src.m_Translate), vBS2HkScaleSC_Workshop);
  result.getColumn(0).m_quad =
      _mm_and_ps(PackedRow(src.m_Rotate.m_pEntry[0]), DirectX::g_XMMask3.v);
  result.getColumn(1).m_quad =
      _mm_and_ps(PackedRow(src.m_Rotate.m_pEntry[1]), DirectX::g_XMMask3.v);
  result.getColumn(2).m_quad =
      _mm_and_ps(PackedRow(src.m_Rotate.m_pEntry[2]), DirectX::g_XMMask3.v);
  _mm_store_si128(reinterpret_cast<__m128i *>(&result.getTranslation().m_quad),
                  _mm_or_si128(_mm_castps_si128(t), _mm_castps_si128(DirectX::g_XMIdentityR3.v)));
}

class hknpShape {
public:
  virtual ~hknpShape();
  virtual void slot1();
  virtual void getClassType();
  virtual void deleteThisReferencedObject();
  virtual void getType();
  virtual void calcSize();
  virtual void ApplyTransform(const hkTransformf &arTransform, void *apArg) const;
};
struct NiAVObject {
  unsigned char bodyState[0x70];
  NiTransform transform;
};
class bhkNPCollisionObject {
public:
  unsigned char collisionState[0x10];
  NiAVObject *body;
  const hknpShape *GetShape() const;
};
// The reference supplies the receiver and the transform is an output parameter.
extern void TESObjectREFR_GetTransform(const TESObjectREFR *self, NiTransform &arOutTransform);
struct lambda_4a399da025e423ff516b92432ed4f5c3 {
  const TESObjectREFR *ref;
  const NiPoint3 *position;
  const NiPoint3 *angles;
  void *arg;
  unsigned int operator()(const bhkNPCollisionObject *apColObj) const;
};

// The visitor zero-extends its success flag to a full integer.
// src: PC_PDB_2019 0x140216b80
unsigned int
lambda_4a399da025e423ff516b92432ed4f5c3::operator()(const bhkNPCollisionObject *apColObj) const {
  unsigned char applied = 0;
  if (apColObj) {
    const hknpShape *shape = apColObj->GetShape();
    if (shape) {
      const NiAVObject *body = apColObj->body;
      NiTransform refrTransf;
      NiTransform refrTransfInv;
      refrTransf.m_fScale = 1.0f;
      refrTransfInv.m_fScale = 1.0f;
      TESObjectREFR_GetTransform(ref, refrTransf);
      InvertTransform(refrTransf, refrTransfInv);
      TransformRows objectCurTransfWS;
      {
        NiTransform objectTransfLS = body->transform * refrTransfInv;
        NiTransform curTransf;
        curTransf.m_fScale = 1.0f;
        curTransf.m_Translate = *position;
        curTransf.m_Rotate.FromEulerAnglesZXY(angles->z, angles->x, angles->y);
        curTransf.m_fScale = 1.0f;
        objectCurTransfWS = Compose(curTransf, objectTransfLS);
      }
      NiTransform world;
      world.m_fScale = 1.0f;
      _mm_store_ps(world.m_Rotate.m_pEntry[0].m_pt, objectCurTransfWS.axis[0]);
      _mm_store_ps(world.m_Rotate.m_pEntry[1].m_pt, objectCurTransfWS.axis[1]);
      _mm_store_ps(world.m_Rotate.m_pEntry[2].m_pt, objectCurTransfWS.axis[2]);
      _mm_store_ps(&world.m_Translate.x, objectCurTransfWS.translation);
      hkTransformf hkobjectCurTransfWS;
      Convert(hkobjectCurTransfWS, world);
      shape->ApplyTransform(hkobjectCurTransfWS, arg);
      applied = 1;
    }
  }
  return applied != 0;
}
#pragma pop_macro("HK_DISABLE_ALL_MATH_CONSTRUCTORS")
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
