// Functions of game/interface/UIUtils in the original source (src: PDB 1.10.155).
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiAVObject.h"
#include "NiPoint4.h"
#include "Actor.h"
#include "NiPoint2.h"
#include "NiPoint3.h"
#include "NiRefObject.h"
#include <float.h>
#include <xmmintrin.h>
#include "types/NiCamera.h"

// @f4 0x1412c1830  game/interface/UIUtils.cpp:951
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
#define NIPOINT3MATH_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS

static inline void Store(NiPoint3 &out, __m128 v) {
  _mm_store_ss(&out.x, v);
  _mm_store_ss(&out.y, _mm_shuffle_ps(v, v, 0x55));
  _mm_store_ss(&out.z, _mm_shuffle_ps(v, v, 0xaa));
}
class NiPick {
public:
  struct Record {
    NiAVObject *m_spObject;
    NiPoint3 intersect, normal;
    float m_fDistance;
    NiPoint2 texCoord;
  };
  NiPick(unsigned, unsigned);
  ~NiPick();
  bool PickObjects(const NiPoint3 &, const NiPoint3 &, bool);
  unsigned m_ePickType, m_eSortType, m_eIntersectType, m_eCoordinateType;
  bool m_bFrontOnly, m_bObserveAppCullFlag;
  NiAVObject *m_spRoot;
  void *arrayVtable;
  Record **records;
  unsigned short sizes[4];
  unsigned valid;
  unsigned capacity;
  void *intersectionPolicy;
  bool texture, normals, colors, smooth;
  void SetRoot(NiAVObject *p) {
    NiAVObject *old = m_spRoot;
    if (old != p) {
      p->IncRefCount();
      m_spRoot = p;
      if (old) {
        old->DecRefCount();
      }
    }
  }
};
class PlayerCamera {
public:
  char cameraState[0x168];
  float worldFOV;
  float GetAdjusted1stPersonFOV() const;
};
class BSSceneGraph {
public:
  char sceneInfo[0x15c];
  float fov;
};
class BSShaderUtil {
public:
  static void SetCameraFOV(BSSceneGraph *, float, bool, NiCamera *, bool);
};
struct Cursor {
  char state[0x24];
  long x, y;
  char visibility[0x24];
  unsigned count;
};
class PlayerCharacter : public Actor {};
extern NiAVObject *UIUtils_pScreenTarget;
extern PlayerCharacter *pPlayer_2;
extern BSSceneGraph *Main_spWorldRoot;
extern PlayerCamera *BSTSingletonSDMBase_pinstanceS_PlayerCamera;
extern Cursor *BSTSingletonSDMBase_pinstanceS_MenuCursor;
extern unsigned BSGraphics_gState_uiScreenHeight, BSGraphics_gState_uiScreenWidth;
extern bool UIUtils_bMouseOverScreen;
extern NiPoint2 UIUtils_fMouseScreenX;
extern float UIUtils_fRefractionOffsetX, UIUtils_fRefractionOffsetY;
extern NiPoint2 UIUtils_hitPos;
struct ViewMatrix {
  __m128 row[4];
};
extern ViewMatrix BSShaderManager_xmPipBoyWorldView;
static inline __m128 ViewTransform(__m128 v) {
  __m128 x = _mm_mul_ps(_mm_shuffle_ps(v, v, 0), BSShaderManager_xmPipBoyWorldView.row[0]);
  __m128 y = _mm_mul_ps(_mm_shuffle_ps(v, v, 0x55), BSShaderManager_xmPipBoyWorldView.row[1]);
  __m128 z = _mm_mul_ps(_mm_shuffle_ps(v, v, 0xaa), BSShaderManager_xmPipBoyWorldView.row[2]);
  __m128 w = _mm_mul_ps(_mm_shuffle_ps(v, v, 0xff), BSShaderManager_xmPipBoyWorldView.row[3]);
  return _mm_add_ps(_mm_add_ps(w, z), _mm_add_ps(y, x));
}
namespace UIUtils {
// src: PC_PDB_2019 0x1412c1830
bool PickScreen(NiCamera *pCamera, bool pickFirstPersonSceneGraph,
                float aScreenThickness, float aRefractStrength) {
  NiAVObject *root = UIUtils_pScreenTarget;
  UIUtils_bMouseOverScreen = false;
  UIUtils_fMouseScreenX.x = FLT_MIN;
  UIUtils_fMouseScreenX.y = FLT_MIN;
  UIUtils_fRefractionOffsetX = 0;
  UIUtils_fRefractionOffsetY = 0;
  if (!root || !(BSTSingletonSDMBase_pinstanceS_MenuCursor->count > 0))
    return false;
  float fov = Main_spWorldRoot->fov;
  BSShaderUtil::SetCameraFOV(Main_spWorldRoot,
                             pickFirstPersonSceneGraph
                                 ? BSTSingletonSDMBase_pinstanceS_PlayerCamera->GetAdjusted1stPersonFOV()
                                 : BSTSingletonSDMBase_pinstanceS_PlayerCamera->worldFOV,
                             false, 0, true);
  NiPoint3 cursorDir, cameraPoint;
  pCamera->WindowPointToRay(BSTSingletonSDMBase_pinstanceS_MenuCursor->x, BSTSingletonSDMBase_pinstanceS_MenuCursor->y, cameraPoint,
                            cursorDir, static_cast<float>(BSGraphics_gState_uiScreenWidth),
                            static_cast<float>(BSGraphics_gState_uiScreenHeight));
  if (pickFirstPersonSceneGraph) {
    cameraPoint -= pPlayer_2->data.Location;
  }
  {
    NiPick ktemppick(0, 8);
    ktemppick.m_eIntersectType = 1;
    ktemppick.m_eCoordinateType = 0;
    ktemppick.m_eSortType = 0;
    ktemppick.texture = ktemppick.normals = true;
    ktemppick.colors = ktemppick.smooth = false;
    ktemppick.SetRoot(root);
    ktemppick.PickObjects(cameraPoint, cursorDir, false);
    if (ktemppick.valid > 0) {
      UIUtils_bMouseOverScreen = true;
      NiPoint2 UV = ktemppick.records[0]->texCoord;
      UIUtils_fMouseScreenX.x = UV.x;
      UIUtils_fMouseScreenX.y = UV.y;
      UIUtils_hitPos.x = UV.x;
      UIUtils_hitPos.y = UV.y;
      if (aScreenThickness != 0 && aRefractStrength != 0) {
        const NiPoint3 &hitPoint = ktemppick.records[0]->intersect;
        NiPoint4::NiPoint4Struct point = {hitPoint.x, hitPoint.y, hitPoint.z, 1.0f};
        __m128 xmvect4 = _mm_loadu_ps(&point.x);
        const NiPoint3 &hitNormal = ktemppick.records[0]->normal;
        NiPoint4::NiPoint4Struct normal = {hitNormal.x, hitNormal.y, hitNormal.z, 0.0f};
        __m128 xmNormal = _mm_loadu_ps(&normal.x);
        NiPoint3 eyevect, vs_normal;
        xmvect4 = ViewTransform(xmvect4);
        xmNormal = ViewTransform(xmNormal);
        Store(vs_normal, xmNormal);
        Store(eyevect, _mm_sub_ps(_mm_setzero_ps(), xmvect4));
        eyevect.Unitize();
        NiPoint3 doubled = vs_normal * 2.0f;
        NiPoint3 back = -eyevect;
        float inverse = 1.0f / eyevect.Dot(vs_normal);
        NiPoint3 refracted = (back * inverse + doubled) * aScreenThickness;
        NiPoint2 delta;
        delta.x = refracted.x;
        delta.y = -refracted.y;
        UIUtils_fRefractionOffsetX = delta.x * aRefractStrength;
        UIUtils_fRefractionOffsetY = delta.y * aRefractStrength;
      }
    }
    BSShaderUtil::SetCameraFOV(Main_spWorldRoot, fov, false, 0, true);
  }
  return UIUtils_bMouseOverScreen;
}
} // namespace UIUtils
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
