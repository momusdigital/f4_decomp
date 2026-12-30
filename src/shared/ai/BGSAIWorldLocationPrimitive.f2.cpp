// Functions of shared/ai/BGSAIWorldLocationPrimitive in the original source (src: PDB 1.10.155).
#define NIPOINT3A_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include <intrin.h>
#include <math.h>
#include "NiTransform.h"
#include "TESObjectREFR.h"
#include "BSPointerHandle.h"
#include "NiPointer.h"
#include "NiRefObject.h"
#include "BSHandleRefObject.h"

// @f4 0x140008ff0  shared/ai/BGSAIWorldLocationPrimitive.cpp:242
namespace ns_BGSAIWorldLocationPrimitive_GetOuterBoundRadius {
// src: PC_PDB_2019 0x140008ff0



class TESObjectREFR
{
public:
    uint64_t unk00;
    uint64_t SourceFiles_pArray;
    uint64_t unk10;
    uint64_t unk18;
    BSHandleRefObject handleRefObject;
};

struct SmartPtr
{
    TESObjectREFR* pObject;
};

extern "C" bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(const unsigned int* apHandle, SmartPtr& arSmartPtr);

class NiPoint3
{
public:
    float Length() const
    {
        return sqrtf(x * x + y * y + z * z);
    }

    float x;
    float y;
    float z;
};

class BGSPrimitive
{
public:
    uint64_t unk00;
    uint32_t eType;
    NiPoint3 kRadii;
};

class BGSAIWorldLocationPrimitive
{
public:
    virtual float GetOuterBoundRadius() const;

    unsigned int hRef;
    BGSPrimitive* pPrim;
};

float BGSAIWorldLocationPrimitive::GetOuterBoundRadius() const
{
    SmartPtr spref;
    spref.pObject = 0;
    BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(&hRef, spref);
    TESObjectREFR* pRef = spref.pObject;
    if (pRef)
    {
        float fRadius = pPrim->kRadii.Length();
        pRef->handleRefObject.DecRefCount();
        return fRadius;
    }
    return 0.0f;
}
}   // namespace ns_BGSAIWorldLocationPrimitive_GetOuterBoundRadius

// @f4 0x1400095c0  shared/ai/BGSAIWorldLocationPrimitive.cpp:77
#pragma push_macro("NIPOINT3A_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3A_SPECIAL_MEMBERS

extern __declspec(align(16)) const float DirectX_g_XMIdentityR3[4];
extern const __m128 DirectX_g_XMOne;
extern const NiTransform NiTransform_IDENTITY;
extern const float real_3f800000;

// GetTransform takes a reference object as its implicit first argument.
extern void TESObjectREFR_GetTransform(const TESObjectREFR* self, NiTransform& arOutTransform);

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
  __m128 w = _mm_load_ps(DirectX_g_XMIdentityR3);
  const __m128 xy = _mm_shuffle_ps(x, y, 0x44);
  const __m128 xyHigh = _mm_shuffle_ps(x, y, 0xee);
  const __m128 zw = _mm_shuffle_ps(z, w, 0x44);
  __m128 translation = _mm_load_ps(&source.m_Translate.x);
  x = _mm_shuffle_ps(xy, zw, 0x88);
  y = _mm_shuffle_ps(xy, zw, 0xdd);
  const __m128 zwHigh = _mm_shuffle_ps(z, w, 0xee);
  z = _mm_shuffle_ps(xyHigh, zwHigh, 0x88);
  __m128 scale = _mm_div_ps(DirectX_g_XMOne, _mm_shuffle_ps(translation, translation, 0xff));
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

// Matrix operations require aligned point temporaries.
struct __declspec(align(16)) AlignedPoint : NiPoint3A {
    AlignedPoint() {}
    AlignedPoint(float ax, float ay, float az) { x = ax; y = ay; z = az; }
    AlignedPoint(const NiPoint3& p) : NiPoint3A(p) {}
    AlignedPoint(__m128 v) { _mm_store_ps(&x, v); }
    AlignedPoint& operator=(const AlignedPoint& p) {
        _mm_store_ps(&x, _mm_load_ps(&p.x));
        return *this;
    }
    operator __m128() const { return _mm_load_ps(&x); }
    AlignedPoint operator*(float scale) const { return _mm_mul_ps(*this, _mm_set1_ps(scale)); }
    AlignedPoint operator+(const AlignedPoint& p) const { return _mm_add_ps(*this, p); }
};

static inline AlignedPoint rotatePoint(const NiMatrix3& m, const NiPoint3& p) {
    return AlignedPoint(p.x * m.m_pEntry[0].v.x + p.y * m.m_pEntry[1].v.x + p.z * m.m_pEntry[2].v.x,
        p.x * m.m_pEntry[0].v.y + p.y * m.m_pEntry[1].v.y + p.z * m.m_pEntry[2].v.y,
        p.x * m.m_pEntry[0].v.z + p.y * m.m_pEntry[1].v.z + p.z * m.m_pEntry[2].v.z);
}

static inline AlignedPoint transformPoint(const NiTransform& transform, const NiPoint3& p) {
    return rotatePoint(transform.m_Rotate, p) * transform.m_fScale + AlignedPoint(transform.m_Translate);
}

class BGSPrimitive {
public:
  virtual ~BGSPrimitive();
  enum PRIMITIVE_TYPE { None, Box };
  PRIMITIVE_TYPE eType;
  NiPoint3 Radii;
};

// GetPrimitive receives the extra list as its implicit first argument.
extern BGSPrimitive* ExtraDataList_GetPrimitive(const ExtraDataList* self);
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectHandle;

template <class Handle> class BSPointerHandleManager {
public:
  struct Entry {
    unsigned int iHandleEntryBits;
    NiPointer<BSHandleRefObject> spPointer;
  };
};
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

// @f4-second-body 0x14000ab60
bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(ObjectHandle& aHandle, NiPointer<TESObjectREFR>& spSmartPointerOut) {
  const unsigned int iBits = aHandle.iBits;
  if (iBits) {
    const unsigned int iIndex = iBits & 0x1fffff;
    const unsigned int iAge = iBits & 0x3e00000;
    BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry &rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
    spSmartPointerOut = static_cast<TESObjectREFR *>(rEntry.spPointer.operator->());
    if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
        (spSmartPointerOut->m_uiRefCount >> 11) != iIndex) {
      aHandle.iBits = 0;
      spSmartPointerOut = 0;
    }
  } else {
    spSmartPointerOut = 0;
  }
  return spSmartPointerOut != 0;
}
class BGSAIWorldLocationPrimitive {
public:
  virtual ~BGSAIWorldLocationPrimitive();
  ObjectHandle hRef;
  BGSPrimitive *pPrim;
  NiPoint3 Point;
  NiTransform InvTransform;
  bool bResolved;
protected:
  void Setup() throw(); // Q14: Setup has no unwind cleanup for spref.
  bool Resolve() const;
};
// src: PC_PDB_2019 0x1400095c0
void BGSAIWorldLocationPrimitive::Setup() throw() {
  bResolved = false;
  NiPointer<TESObjectREFR> spref;
  BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(hRef, spref);
  if (spref) {
    pPrim = ExtraDataList_GetPrimitive(spref->spExtraList.pPtr);
    if (pPrim) {
      NiTransform primTransform;
      primTransform.m_Rotate = NiTransform_IDENTITY.m_Rotate;
      primTransform.m_fScale = real_3f800000;
      _mm_store_ps(&primTransform.m_Translate.x, _mm_load_ps(&NiTransform_IDENTITY.m_Translate.x));
      TESObjectREFR_GetTransform(spref, primTransform);
      InvertTransform(primTransform, InvTransform);
      if (pPrim->eType == BGSPrimitive::Box) {
        if (!Resolve()) {
          NiPoint3& worldBottom = Point;
          AlignedPoint bottom;
          bottom = transformPoint(primTransform, NiPoint3(0, 0, -pPrim->Radii.z));
          worldBottom.x = bottom.x;
          worldBottom.y = bottom.y;
          worldBottom.z = bottom.z;
        }
      } else {
        Point = spref->data.Location;
      }
    }
  }
}
#pragma pop_macro("NIPOINT3A_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")

// @f4 0x14000af60  gamebryo/corelibs/nimain/NiPoint3.h:495
float NiPoint3_Length(float* v)
{
    float a = v[0] * v[0];
    float b = v[1] * v[1];
    float c = v[2] * v[2];
    return sqrtf(a + b + c);
}

// @f4 0x14000afa0  gamebryo/corelibs/nimain/win32/NiMath.inl:122
// Square root of a float.
float NiSqrt(float value)
{
    return sqrtf(value);
}

// @f4 0x14000b210  VC/math.h:541
// sqrt_float: square root of a single-precision value (src: reasoned from sqrtss in disasm).
// Plain leaf: sqrtss xmm0, xmm0; ret.
float sqrt_float(float value)
{
    return sqrtf(value);
}
