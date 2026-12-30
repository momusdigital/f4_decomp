// src/f4staging/f4blk_1404f0000_3_o2_mnipoint4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT4_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSFixedString.h"
#include "NiAVObject.h"
#include "NiRefObject.h"
#include "NiTransform.h"
#include "SCRIPT_PARAMETER.h"
#include "ScriptLocals.h"
#include "TESObjectREFR.h"
#include <xmmintrin.h>

// @f4 0x1404f3760
#pragma push_macro("FOUR_SLOTS")
#pragma push_macro("NIPOINT4_SPECIAL_MEMBERS")
#pragma push_macro("SIXTEEN_SLOTS")
namespace f4m_1404f3760 {
#define NIPOINT4_SPECIAL_MEMBERS
namespace DirectX {
void XMScalarSinCos(float *, float *, float);
}
extern const __m128 DAT_142c5aeb0, DAT_142c5aec0, DAT_142c5aed0;
extern const __m128 DAT_142c86a60, DAT_142c6ae70, DAT_142c5af30;

namespace RotationMatrix {
static inline NiMatrix3 X(float angle) {
  float sinAngle, cosAngle;
  DirectX::XMScalarSinCos(&sinAngle, &cosAngle, angle);
  NiMatrix3 rotation;
  const __m128 row = _mm_shuffle_ps(_mm_set_ss(cosAngle), _mm_set_ss(sinAngle), 0xc3);
  _mm_store_ps(rotation.m_pEntry[1].m_pt, row);
  _mm_store_ps(rotation.m_pEntry[2].m_pt,
               _mm_mul_ps(_mm_shuffle_ps(row, row, 0xd8), DAT_142c86a60));
  _mm_store_ps(rotation.m_pEntry[0].m_pt, DAT_142c5aeb0);
  return rotation;
}
static inline NiMatrix3 Y(float angle) {
  float sinAngle, cosAngle;
  DirectX::XMScalarSinCos(&sinAngle, &cosAngle, angle);
  NiMatrix3 rotation;
  const __m128 row = _mm_shuffle_ps(_mm_set_ss(sinAngle), _mm_set_ss(cosAngle), 0xcc);
  _mm_store_ps(rotation.m_pEntry[2].m_pt, row);
  _mm_store_ps(rotation.m_pEntry[0].m_pt,
               _mm_mul_ps(_mm_shuffle_ps(row, row, 0xc6), DAT_142c6ae70));
  _mm_store_ps(rotation.m_pEntry[1].m_pt, DAT_142c5aec0);
  return rotation;
}
static inline NiMatrix3 Z(float angle) {
  float sinAngle, cosAngle;
  DirectX::XMScalarSinCos(&sinAngle, &cosAngle, angle);
  NiMatrix3 rotation;
  const __m128 row = _mm_unpacklo_ps(_mm_set_ss(cosAngle), _mm_set_ss(sinAngle));
  _mm_store_ps(rotation.m_pEntry[0].m_pt, row);
  _mm_store_ps(rotation.m_pEntry[1].m_pt,
               _mm_mul_ps(_mm_shuffle_ps(row, row, 0xe1), DAT_142c5af30));
  _mm_store_ps(rotation.m_pEntry[2].m_pt, DAT_142c5aed0);
  return rotation;
}
}
static inline NiMatrix3 multiply(const NiMatrix3 &lhs, const NiMatrix3 &rhs) {
  NiMatrix3 result;
  __m128 x = _mm_load_ps(lhs.m_pEntry[0].m_pt);
  __m128 y = _mm_load_ps(lhs.m_pEntry[1].m_pt);
  __m128 a = _mm_load_ps(rhs.m_pEntry[0].m_pt);
  __m128 b = _mm_load_ps(rhs.m_pEntry[1].m_pt);
  __m128 z = _mm_load_ps(lhs.m_pEntry[2].m_pt);
  __m128 columns[3];
  __m128 xWeights[3];
  xWeights[0] = _mm_shuffle_ps(a, a, 0);
  columns[0] = _mm_mul_ps(_mm_shuffle_ps(a, a, 85), y);
  columns[0] = _mm_add_ps(_mm_mul_ps(xWeights[0], x), columns[0]);
  columns[0] = _mm_add_ps(columns[0], _mm_mul_ps(_mm_shuffle_ps(a, a, 170), z));
  __m128 c = _mm_load_ps(rhs.m_pEntry[2].m_pt);
  xWeights[1] = _mm_shuffle_ps(b, b, 0);
  columns[1] = _mm_mul_ps(_mm_shuffle_ps(b, b, 85), y);
  columns[1] = _mm_add_ps(columns[1], _mm_mul_ps(xWeights[1], x));
  columns[1] = _mm_add_ps(columns[1], _mm_mul_ps(_mm_shuffle_ps(b, b, 170), z));
  xWeights[2] = _mm_shuffle_ps(c, c, 0);
  columns[2] = _mm_mul_ps(_mm_shuffle_ps(c, c, 85), y);
  columns[2] = _mm_add_ps(columns[2], _mm_mul_ps(xWeights[2], x));
  columns[2] = _mm_add_ps(columns[2], _mm_mul_ps(_mm_shuffle_ps(c, c, 170), z));
  _mm_store_ps(result.m_pEntry[0].m_pt, columns[0]);
  _mm_store_ps(result.m_pEntry[1].m_pt, columns[1]);
  _mm_store_ps(result.m_pEntry[2].m_pt, columns[2]);
  return result;
}

class NiTimeController;
class NiExtraDataContainer;
class NiNode;
// These four calls share the primary reference vtable. The point getters return
// their results in caller storage, and the scene getter returns a pointer.
class ReferenceScene {
public:
#define FOUR_SLOTS(name) virtual void name##a(); virtual void name##b(); virtual void name##c(); virtual void name##d();
#define SIXTEEN_SLOTS(name) FOUR_SLOTS(name##a) FOUR_SLOTS(name##b) FOUR_SLOTS(name##c) FOUR_SLOTS(name##d)
    SIXTEEN_SLOTS(formA) SIXTEEN_SLOTS(formB) SIXTEEN_SLOTS(formC) SIXTEEN_SLOTS(formD)
    SIXTEEN_SLOTS(refA) SIXTEEN_SLOTS(refB) FOUR_SLOTS(refC) FOUR_SLOTS(refD)
    virtual void ReferenceMethod();
    virtual NiPoint3 GetStartingAngle();
    virtual NiPoint3 GetStartingLocation();
    virtual void SetStartingPosition(const NiPoint3&);
    SIXTEEN_SLOTS(sceneA) SIXTEEN_SLOTS(sceneB)
    virtual NiAVObject* Get3D() const;
#undef SIXTEEN_SLOTS
#undef FOUR_SLOTS
};
extern const NiMatrix3 DAT_143848810;
class Script {
public:
  static bool SetAtStartFunction(const SCRIPT_PARAMETER *, const char *, TESObjectREFR *,
                                 TESObjectREFR *, Script *, ScriptLocals *, float &, unsigned &);
};

// src: PC_PDB_2019 0x1404f3760
bool Script::SetAtStartFunction(const SCRIPT_PARAMETER *apParameters,
                                const char *apCompiledParams, TESObjectREFR *apRefObject,
                                TESObjectREFR *apContainer, Script *apScript,
                                ScriptLocals *apScriptLocals, float &afReturnValue,
                                unsigned &auiOffset) {
  if (apRefObject) {
    ReferenceScene *ref = reinterpret_cast<ReferenceScene *>(apRefObject);
    NiAVObject *object = ref->Get3D();
    if (object) {
      NiMatrix3 rotMatrix;
      rotMatrix = DAT_143848810;
      ref->SetStartingPosition(NiPoint3::ZERO);

      rotMatrix = multiply(RotationMatrix::X(-ref->GetStartingAngle().x), rotMatrix);
      rotMatrix = multiply(RotationMatrix::Y(-ref->GetStartingAngle().y), rotMatrix);
      rotMatrix = multiply(RotationMatrix::Z(-ref->GetStartingAngle().z), rotMatrix);
      object->m_kLocal.m_Translate = ref->GetStartingLocation();
      object->m_kLocal.m_Rotate = rotMatrix;
    }
  }
  return true;
}
}   // namespace f4m_1404f3760
#pragma pop_macro("FOUR_SLOTS")
#pragma pop_macro("NIPOINT4_SPECIAL_MEMBERS")
#pragma pop_macro("SIXTEEN_SLOTS")
