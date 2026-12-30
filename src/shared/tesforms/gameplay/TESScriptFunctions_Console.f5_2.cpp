// Functions of shared/tesforms/gameplay/TESScriptFunctions_Console in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <xmmintrin.h>
#include "NiPoint3.h"
#include "NiPoint2.h"
#include "NiMatrix3.h"
#include "NiTransform.h"
#include "NiRefObject.h"
#include "MemoryManager.h"
#include "SCRIPT_PARAMETER.h"
#include "ScriptLocals.h"
#include "TESObjectREFR.h"
#include "types/Script.h"
#include "types/BSOcclusionShape.h"

// @f4 0x140520940  shared/tesforms/gameplay/TESScriptFunctions_Console.cpp:5463
namespace DirectX {
void XMScalarSinCos(float *pSin, float *pCos, float Value);
}

extern const __m128 DirectX_g_XMIdentityR2, DirectX_g_XMNegateX;
struct RotationMatrix {
  __m128 x, y, z, w;
  static RotationMatrix aroundZ(float angle) {
    RotationMatrix matrix;
    float sinAngle, cosAngle;
    DirectX::XMScalarSinCos(&sinAngle, &cosAngle, angle);
    __m128 c = _mm_set_ss(cosAngle), s = _mm_set_ss(sinAngle);
    __m128 row = _mm_unpacklo_ps(c, s);
    matrix.x = row;
    matrix.y = _mm_mul_ps(_mm_shuffle_ps(row, row, 0xe1), DirectX_g_XMNegateX);
    matrix.z = DirectX_g_XMIdentityR2;
    matrix.w = _mm_set_ps(1, 0, 0, 0);
    return matrix;
  }
};

struct PackedRow {
  __m128 lanes;
  PackedRow() {}
  PackedRow(__m128 v) : lanes(v) {}
  PackedRow operator*(PackedRow rhs) const { return _mm_mul_ps(lanes, rhs.lanes); }
  PackedRow operator+(PackedRow rhs) const { return _mm_add_ps(lanes, rhs.lanes); }
  template <int N> PackedRow splat() const {
    return _mm_shuffle_ps(lanes, lanes, _MM_SHUFFLE(N, N, N, N));
  }
  void store(float *row) const {
    row[0] = _mm_cvtss_f32(lanes);
    row[1] = _mm_cvtss_f32(splat<1>().lanes);
    row[2] = _mm_cvtss_f32(splat<2>().lanes);
    row[3] = _mm_cvtss_f32(splat<3>().lanes);
  }
};

struct CameraMatrix {
  void store(NiMatrix3 &dst) const {
    x.store(dst.m_pEntry[0].m_pt);
    y.store(dst.m_pEntry[1].m_pt);
    z.store(dst.m_pEntry[2].m_pt);
  }

  PackedRow x, y, z;
  void set(const RotationMatrix &basis) {
    _mm_store_ps(x.lanes.m128_f32, basis.x);
    _mm_store_ps(z.lanes.m128_f32, basis.z);
    _mm_store_ps(y.lanes.m128_f32, basis.y);
  }
  CameraMatrix compose(PackedRow rx, PackedRow ry, PackedRow rz) const {
    CameraMatrix result;
    PackedRow xFromRight = x.splat<0>() * rx;
    result.x = x.splat<1>() * ry + xFromRight + x.splat<2>() * rz;
    PackedRow yFromRight = y.splat<0>() * rx;
    result.y = y.splat<1>() * ry + yFromRight + y.splat<2>() * rz;
    PackedRow zFromRight = z.splat<0>() * rx;
    result.z = zFromRight + z.splat<1>() * ry + z.splat<2>() * rz;
    return result;
  }
};

class BSOcclusionPlane : public BSOcclusionShape {};
template <class T> class NiPointer {
public:
  T *m_pObject;
  explicit NiPointer(T *value) : m_pObject(value) {
    if (m_pObject)
      m_pObject->IncRefCount();
  }
  ~NiPointer() {
    if (m_pObject)
      m_pObject->DecRefCount();
  }
};
class BSPortalGraph {
public:
  void AddOccluder(BSOcclusionShape *apOccluder);
  void RemoveAllOccluders();
};
struct Scene {
  char worldInfo[0x238];
  BSPortalGraph *portalGraph;
  char viewState[0x30c - 0x240];
  NiPoint3 position;
};
struct CameraNode {
  char objectState[0x30];
  NiTransform m_kLocal;
  NiTransform m_kWorld;
};
struct CameraRoot {
  char sceneState[0x140];
  CameraNode *node;
};
extern Scene *BSShaderManager_St;
extern CameraRoot *Main_spWorldRoot;
BSOcclusionPlane *BSOcclusionPlane_ctor_NiPoint3(void *, const NiPoint3 &, const NiPoint2 &,
                                const NiMatrix3 &);

// src: PC_PDB_2019 0x140520940
bool Script::AddOcclusionPlane(const SCRIPT_PARAMETER *apParameters,
                               const char *apCompiledParams,
                               TESObjectREFR *apRefObject,
                               TESObjectREFR *apContainer, Script *apScript,
                               ScriptLocals *apScriptLocals,
                               float &afReturnValue, unsigned &auiOffset) {
  NiPoint2 ksize = {-1.0f, -1.0f};
  if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject,
                     apContainer, apScript, apScriptLocals, &ksize.y, &ksize.x))
    return false;
  if (ksize.x == 0.0f || ksize.y == 0.0f) {
    BSShaderManager_St->portalGraph->RemoveAllOccluders();
    return true;
  }
  {
    if (ksize.x <= 0.0f)
      ksize.x = 50.0f;
    if (ksize.y <= 0.0f)
      ksize.y = 50.0f;
    NiPoint3 kpos = {BSShaderManager_St->position.x, BSShaderManager_St->position.y,
                     BSShaderManager_St->position.z};
    const NiMatrix3 &worldRotation = Main_spWorldRoot->node->m_kWorld.m_Rotate;
    NiMatrix3 kcamerarot = worldRotation;
    const __m128 rx = _mm_load_ps(kcamerarot.m_pEntry[0].m_pt);
    const __m128 ry = _mm_load_ps(kcamerarot.m_pEntry[1].m_pt);
    const __m128 rz = _mm_load_ps(kcamerarot.m_pEntry[2].m_pt);
    CameraMatrix kcamerafunk;
    kcamerafunk.set(RotationMatrix::aroundZ(-1.57079625f));
    CameraMatrix product = kcamerafunk.compose(rx, ry, rz);
    product.store(kcamerarot);
    void *memory = MemoryManager::Instance().Allocate(0x130, 16, true);
    NiPointer<BSOcclusionPlane> plane(
        memory ? BSOcclusionPlane_ctor_NiPoint3(memory, kpos, ksize, kcamerarot) : 0);
    BSShaderManager_St->portalGraph->AddOccluder(plane.m_pObject);
  }
  return true;
}
