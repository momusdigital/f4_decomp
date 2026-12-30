// Functions of game/interface/menus/LoadingMenu in the original source (src: PDB 1.10.155).
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint2.h"
#include <math.h>
#include "NiTransform.h"
#include <xmmintrin.h>
#include <intrin.h>
#include "NiPoint3.h"
#include "shared/XMMATRIX.h"
#include "stddef.h"
#include "types/ScrapHeap.h"
#include "types/NiCamera.h"
#include "enums/BSVisit.h"

// @f4 0x141297940  game/interface/menus/LoadingMenu.cpp:833
namespace ns_LoadingMenu_HandleEvent_ThumbstickEvent {

class ThumbstickEvent {
public:
  virtual ~ThumbstickEvent();
  char inputData[0x1c];
  int handled;
  char userEvent[8];
  int idCode;
  bool disabled;
  float xValue;
  float yValue;
};

extern float fLoadingModel_ThumbstickAxisMin_uValue_str;
extern float fLoadingModel_ThumbstickToRotateSpeed_uValue_str;
extern float fLoadingModel_ThumbstickToPanSpeed_uValue_str;

class IMenu {
public:
  virtual ~IMenu();
  void *menuData;
};

class BSInputEventUser {
public:
  virtual ~BSInputEventUser();
  virtual void HandleEvent(const ThumbstickEvent *apEvent);
  bool inputEventHandlingEnabled;
};

class LoadingMenu : public IMenu, public BSInputEventUser {
public:
  char menuState[0x1a8 - 0x20];
  float fFrameTimeDelta;
  char viewState[0x210 - 0x1ac];
  unsigned __int64 LastAdvanceMovieTime;
  unsigned __int64 LastUserInteractTime;
  char modelState[0x274 - 0x220];
  bool AllowRotation;
  bool AutoRotate;
  bool AutoRotateInvert;
  bool HoloMode;
  bool bLoadScreenShown;
  bool LeftStickReady;
  bool RightStickReady;
  bool LeftStickWasPreviouslyActive;
  bool RightStickWasPreviouslyActive;

  virtual void HandleEvent(const ThumbstickEvent *apEvent);

protected:
  void RotateModel(float afDelta);
  void AdjustPan(const NiPoint2 &arDelta);
};

// src: PC_PDB_2019 0x141297940
void LoadingMenu::HandleEvent(const ThumbstickEvent *apEvent) {
  if (apEvent->idCode == 12 && AllowRotation) {
    if (!RightStickReady) {
      if (apEvent->xValue == 0.0f && apEvent->yValue == 0.0f)
        RightStickReady = true;
      else
        RightStickWasPreviouslyActive = true;
      return;
    }
    float fX = apEvent->xValue;
    if (fabsf(fX) <= fLoadingModel_ThumbstickAxisMin_uValue_str)
      return;
    float fDelta = fX * fFrameTimeDelta * fLoadingModel_ThumbstickToRotateSpeed_uValue_str;
    LastUserInteractTime = LastAdvanceMovieTime;
    RotateModel(-fDelta);
  } else if (apEvent->idCode == 11) {
    if (!LeftStickReady) {
      if (apEvent->xValue == 0.0f && apEvent->yValue == 0.0f)
        LeftStickReady = true;
      else
        LeftStickWasPreviouslyActive = true;
      return;
    }
    float fX = fabsf(apEvent->xValue) >= fLoadingModel_ThumbstickAxisMin_uValue_str ? apEvent->xValue : 0.0f;
    float fY = fabsf(apEvent->yValue) < fLoadingModel_ThumbstickAxisMin_uValue_str ? 0.0f : apEvent->yValue;
    NiPoint2 delta;
    delta.x = fFrameTimeDelta * fX * fLoadingModel_ThumbstickToPanSpeed_uValue_str;
    delta.y = fFrameTimeDelta * fY * fLoadingModel_ThumbstickToPanSpeed_uValue_str;
    AdjustPan(delta);
    LastUserInteractTime = LastAdvanceMovieTime;
  } else {
    return;
  }
  const_cast<ThumbstickEvent *>(apEvent)->handled = 2;
  AutoRotate = false;
}
}   // namespace ns_LoadingMenu_HandleEvent_ThumbstickEvent

// @f4 0x141298c50  game/interface/menus/LoadingMenu.cpp:745
namespace ns_LoadingMenu_RotateModel {
namespace DirectX {
void XMScalarSinCos(float *pSin, float *pCos, float Value);
}

extern const __m128 DirectX_g_XMNegateX;
extern const __m128 DirectX_g_XMIdentityR2;
static inline XMMATRIX XMMatrixRotationZ(float Angle) {
  float fSinAngle, fCosAngle;
  DirectX::XMScalarSinCos(&fSinAngle, &fCosAngle, Angle);
  __m128 vSin = _mm_set_ss(fSinAngle);
  __m128 vCos = _mm_set_ss(fCosAngle);
  XMMATRIX M;
  __m128 vTemp = _mm_unpacklo_ps(vCos, vSin);
  M.r[0] = vTemp;
  vTemp = _mm_shuffle_ps(vTemp, vTemp, _MM_SHUFFLE(3, 2, 0, 1));
  M.r[1] = _mm_mul_ps(vTemp, DirectX_g_XMNegateX);
  M.r[2] = DirectX_g_XMIdentityR2;
  M.r[3] = _mm_setr_ps(0, 0, 0, 1);
  return M;
}
struct PackedRow {
  __m128 lanes;
  PackedRow() {}
  PackedRow(__m128 v) : lanes(v) {}
  PackedRow operator*(PackedRow v) const { return _mm_mul_ps(lanes, v.lanes); }
  PackedRow &operator+=(PackedRow v) {
    lanes = _mm_add_ps(lanes, v.lanes);
    return *this;
  }
  template <int N> PackedRow splat() const {
    return _mm_shuffle_ps(lanes, lanes, _MM_SHUFFLE(N, N, N, N));
  }
};

struct BasisMatrix {
  PackedRow x, y, z;
  void set(const XMMATRIX &basis) {
    x = basis.r[0];
    y = basis.r[1];
    z = basis.r[2];
  }
  BasisMatrix operator*(const BasisMatrix &other) const {
    BasisMatrix rhs = other;
    BasisMatrix result;
    PackedRow xContribution = rhs.x * x.splat<0>();
    result.x = rhs.y * x.splat<1>();
    result.x += xContribution;
    result.x += rhs.z * x.splat<2>();
    PackedRow yContribution = rhs.x * y.splat<0>();
    result.y = rhs.y * y.splat<1>();
    result.y += yContribution;
    result.y += rhs.z * y.splat<2>();
    result.z = rhs.transform(z);
    return result;
  }
  PackedRow transform(PackedRow v) const {
    PackedRow sum = x * v.splat<0>();
    sum += y * v.splat<1>();
    sum += z * v.splat<2>();
    return sum;
  }
};

class NiAVObject {
public:
  char objectState[0x30];
  NiTransform m_kLocal;
  static void setRow(NiPoint4 &dest, float x, float y, float z, float w) {
    dest.v.x = x;
    dest.v.y = y;
    dest.v.z = z;
    dest.v.w = w;
  }
  static void copyRow(NiPoint4 &dest, const NiPoint4 &src) {
    setRow(dest, src.v.x, src.v.y, src.v.z, src.v.w);
  }
  void setRotation(const BasisMatrix &rotation) {
    NiMatrix3 result;
    _mm_store_ps(&result.m_pEntry[0].v.x, rotation.x.lanes);
    _mm_store_ps(&result.m_pEntry[1].v.x, rotation.y.lanes);
    _mm_store_ps(&result.m_pEntry[2].v.x, rotation.z.lanes);
    for (int i = 0; i < 3; ++i)
      copyRow(m_kLocal.m_Rotate.m_pEntry[i], result.m_pEntry[i]);
  }
};

struct ModelEntry {
  char header[0xc];
  volatile unsigned flags;
  char modelState[0x10];
  NiAVObject *model;
  bool isReady() const {
    unsigned state = flags & 0x70000000;
    return state == 0x30000000 || state == 0x40000000;
  }
};

class LoadingMenu {
protected:
  void RotateModel(float afDelta);

public:
  char uiState[0x118];
  ModelEntry *entry;
  char entryState[0x7c];
  float angle, fModelMinAggregateRotation, fModelMaxAggregateRotation;
  char transformState[0x28];
  BasisMatrix basis;
  char updateState[0x10];
  unsigned long long LastAdvanceMovieTime;
  char timeState[0x10];
  unsigned long long lastRotationTime;
  char animationState[0x46];
  bool AutoRotateInvert;
};
extern const float real_c3340000, real_43340000;
extern const double real_3f1a36e2eb1c432d;
extern float RAD_TO_DEG_LoadingMenu, DEG_TO_RAD_LoadingMenu;

class bhkNPCollisionObject {
public:
  static void ResetSim(NiAVObject *apObject, bool);
};

// src: PC_PDB_2019 0x141298c50
void LoadingMenu::RotateModel(float afDelta) {
  if (!entry || !entry->isReady())
    return;
  ModelEntry *current = entry;
  if (!current->model)
    return;
  float degrees = (angle + afDelta) * RAD_TO_DEG_LoadingMenu;
  if (afDelta < 0 && fModelMinAggregateRotation > real_c3340000) {
    if (degrees < fModelMinAggregateRotation)
      afDelta = fModelMinAggregateRotation * DEG_TO_RAD_LoadingMenu - angle;
  } else if (afDelta > 0 && fModelMaxAggregateRotation < real_43340000 &&
             degrees > fModelMaxAggregateRotation) {
    afDelta = fModelMaxAggregateRotation * DEG_TO_RAD_LoadingMenu - angle;
  }
  if (fabsf(afDelta) > real_3f1a36e2eb1c432d) {
    angle += afDelta;
    BasisMatrix rotation;
    rotation.set(XMMatrixRotationZ(-angle));
    current->model->setRotation(rotation * basis);
    bhkNPCollisionObject::ResetSim(this->entry->model, true);
    lastRotationTime = LastAdvanceMovieTime;
  } else
    AutoRotateInvert = !AutoRotateInvert;
}
}   // namespace ns_LoadingMenu_RotateModel

// @f4 0x1412990f0  game/interface/menus/LoadingMenu.cpp:1088
namespace ns_LoadingMenu_AdjustZoom {
struct ZoomPoint {
  float x, y, z;
  ZoomPoint minus(const ZoomPoint &rhs) const {
    ZoomPoint result = {x - rhs.x, y - rhs.y, z - rhs.z};
    return result;
  }
  float squaredLength() const {
    float sum = x * x;
    sum += y * y;
    sum += z * z;
    return sum;
  }
  void normalize() {
    float length = sqrtf(squaredLength());
    if (length > 1.0e-6f) {
      float scale = 1.0f / length;
      x *= scale;
      y *= scale;
      z *= scale;
    } else {
      x = 0;
      y = 0;
      z = 0;
    }
  }
};
struct __declspec(align(16)) SceneTransform {
  float rotation[3][4];
  ZoomPoint translation;
  float scale;
};
struct SceneBound {
  ZoomPoint center;
  float radius;
};
// Keep the live count next to the vfptr in an 8-aligned base.
struct NiRefObject {
  virtual ~NiRefObject();
  virtual void DeleteThis();
  long m_uiRefCount;
  char objectData[0x24];
};
struct LoadingSceneNode : NiRefObject {
  SceneTransform local, world;
  SceneBound bound;
  void retain() { _InterlockedIncrement(&m_uiRefCount); }
  void release() {
    if (!_InterlockedDecrement(&m_uiRefCount))
      DeleteThis();
  }
};
struct LoadingNodePtr {
  LoadingSceneNode *node;
  LoadingNodePtr(LoadingSceneNode *value = 0) : node(value) {
    if (node)
      node->retain();
  }
  LoadingNodePtr(const LoadingNodePtr &value) {
    LoadingSceneNode *ptr = value.node;
    if (ptr)
      ptr->retain();
    node = ptr;
  }
  ~LoadingNodePtr() {
    if (node)
      node->release();
  }
};
struct LoadingModelEntry {
  char resourceKey[12];
  volatile unsigned int state;
  char resourceLinks[16];
  LoadingNodePtr model;
  bool ready() const {
    unsigned int stage = state & 0x70000000;
    return stage == 0x30000000 || stage == 0x40000000;
  }
};
struct LoadingModelView {
  char menuData[0x118];
  LoadingModelEntry *resource;
  LoadingSceneNode *camera;
  char inputData[0x84];
  float zoom, minimumZoom, maximumZoom;
  char modelData[0x48];
  float maximumX, maximumZ, minimumX, minimumZ;
  unsigned __int64 currentState;
  char transitionData[0x18];
  unsigned __int64 previousState;
};
struct LoadingSceneManager;
extern LoadingSceneManager *BSTSingletonSDMBase_pinstanceS_BackgroundScreenModel;
extern void *BackgroundScreenModel_GetRenderer(LoadingSceneManager *manager);

inline float ClampZoom(float value, float low, float high) {
  if (value > high)
    value = high;
  else if (value < low)
    value = low;
  return value;
}

void LoadingMenu_AdjustZoom(LoadingModelView *view, float aDelta) throw() {
  static_assert(offsetof(LoadingSceneNode, m_uiRefCount) == 8, "references");
  static_assert(offsetof(LoadingSceneNode, local) == 0x30, "local");
  static_assert(offsetof(LoadingSceneNode, bound) == 0xb0, "bound");
  float next =
      ClampZoom(view->zoom + aDelta, view->minimumZoom, view->maximumZoom);
  float change = next - view->zoom;
  if (fabsf(change) > 0.0f) {
    view->zoom = next;
    LoadingNodePtr model = view->resource && view->resource->ready()
                               ? LoadingNodePtr(view->resource->model)
                               : LoadingNodePtr();
    void *scene = BackgroundScreenModel_GetRenderer(BSTSingletonSDMBase_pinstanceS_BackgroundScreenModel);
    if (model.node && scene) {
      ZoomPoint direction = {0.0f, 1.0f, 0.0f};
      if (view->camera) {
        direction = view->camera->world.translation;
        direction.normalize();
      }
      float distance = change * model.node->bound.radius;
      direction.x *= distance;
      direction.y *= distance;
      direction.z *= distance;
      ZoomPoint position = model.node->local.translation.minus(direction);
      if (view->minimumX > position.x)
        position.x = view->minimumX;
      if (view->maximumX < position.x)
        position.x = view->maximumX;
      if (view->minimumZ > position.z)
        position.z = view->minimumZ;
      if (view->maximumZ < position.z)
        position.z = view->maximumZ;
      model.node->local.translation = position;
    }
    view->previousState = view->currentState;
  }
}
}   // namespace ns_LoadingMenu_AdjustZoom

// @f4 0x141299b30  game/interface/menus/LoadingMenu.cpp:1203
namespace ns_LoadingMenu_lambda_b09249c7_operator_call {
class MemoryManager {
public:
  static void UpdateInitState(char *apInstanceBuffer, unsigned int *apuiInitFence);
  ScrapHeap *GetThreadScrapHeap();
};
extern char MemoryManager_Instance_cbuffer[];
extern unsigned int MemoryManager_Instance_uiinitFence;

inline MemoryManager &GetMemoryManager() {
  if (MemoryManager_Instance_uiinitFence != 2)
    MemoryManager::UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
  return *reinterpret_cast<MemoryManager *>(MemoryManager_Instance_cbuffer);
}

class NiPoint3 {
public:
  float x, y, z;
  NiPoint3 &operator=(const NiPoint3 &rhs) {
    x = rhs.x;
    y = rhs.y;
    z = rhs.z;
    return *this;
  }
};
class NiMatrix3 {
public:
  struct Row {
    float cells[4];
    operator __m128() const { return _mm_load_ps(cells); }
    Row &operator=(__m128 v) {
      _mm_store_ps(cells, v);
      return *this;
    }
  };
  __declspec(align(16)) Row row[3];
  static void TransformVertices(const NiMatrix3 &rot, const NiPoint3 &trn,
                            unsigned int uiVertexCount,
                            const NiPoint3 *pInVertex, NiPoint3 *pOutVertex);
};
class NiTransform {
public:
  NiMatrix3 rotate;
  union {
    float packed[4];
    struct {
      NiPoint3 translate;
      float scale;
    };
  };
  __m128 vector() const { return _mm_load_ps(packed); }
  void setVector(__m128 v) { _mm_store_ps(packed, v); }
};

namespace BSGraphics {
class DynamicTriShape;
class TriShapeDataAccess {
public:
  char pad00[0x28];
  unsigned char *pVertexData;
};
class Renderer {
public:
  TriShapeDataAccess *GetTriShapeDataAccess(DynamicTriShape *apTriShape,
                                    bool abWaitUntilReady);
  void ReleaseTriShapeDataAccess(TriShapeDataAccess *apTSDA);
};
}
extern BSGraphics::Renderer BSGraphics_gRenderer;

class BSDynamicTriShape;

class BSGeometry {
public:
  virtual void v00();
  virtual void DeleteThis();
  virtual void GetRTTI();
  virtual void v03();
  virtual void v04();
  virtual void IsSwitchNode();
  virtual void IsFadeNode();
  virtual void IsMultiBoundNode();
  virtual void IsGeometry();
  virtual void IsTriStrips();
  virtual BSDynamicTriShape *IsDynamicTriShape();
  char pad08[0x68];
  NiTransform kWorld;
};

class BSDynamicTriShape {
public:
  char pad00[0x148];
  BSGraphics::DynamicTriShape *pDynamicData;
  uint64_t vertexDesc;
  char pad158[0xc];
  unsigned short usVertexCount;
  uint64_t BSGeometry_GetVertexDesc() const;
};


extern float DirectX_PackedVector_XMConvertHalfToFloat(unsigned short Value);

__forceinline __m128 LoadHalf4(const unsigned short *p) {
  __declspec(align(16)) float t[4];
  t[0] = DirectX_PackedVector_XMConvertHalfToFloat(p[0]);
  t[1] = DirectX_PackedVector_XMConvertHalfToFloat(p[1]);
  t[2] = DirectX_PackedVector_XMConvertHalfToFloat(p[2]);
  t[3] = DirectX_PackedVector_XMConvertHalfToFloat(p[3]);
  return _mm_load_ps(t);
}

__forceinline void StoreFloat3(NiPoint3 *d, __m128 v) {
  __m128 t1 = _mm_shuffle_ps(v, v, _MM_SHUFFLE(1, 1, 1, 1));
  __m128 t2 = _mm_shuffle_ps(v, v, _MM_SHUFFLE(2, 2, 2, 2));
  _mm_store_ss(&d->x, v);
  _mm_store_ss(&d->y, t1);
  _mm_store_ss(&d->z, t2);
}

inline float Min(float a, float b) { return a < b ? a : b; }
inline float Max(float a, float b) { return a > b ? a : b; }
struct Closure {
  float &maxX;
  float &maxY;
  float &minZ;
  float &maxZ;
  int LoadingMenu_lambda_b09249c7_operator_call(BSGeometry *apGeom);
};

// src: PC_PDB_2019 0x141299b30
int Closure::LoadingMenu_lambda_b09249c7_operator_call(BSGeometry *apGeom) {
  BSDynamicTriShape *tri = apGeom->IsDynamicTriShape();
  BSGraphics::DynamicTriShape *dyn = tri ? tri->pDynamicData : 0;
  unsigned int j = 0;
  if (dyn) {
    NiTransform ktrans;
    ktrans.rotate = apGeom->kWorld.rotate;
    ktrans.scale = 1.0f;
    ktrans.setVector(apGeom->kWorld.vector());
    unsigned int count = tri->usVertexCount;

    NiPoint3 *verts = static_cast<NiPoint3 *>(
        GetMemoryManager().GetThreadScrapHeap()->Allocate(count * sizeof(NiPoint3), 8));
    NiPoint3 *world = static_cast<NiPoint3 *>(
        GetMemoryManager().GetThreadScrapHeap()->Allocate(count * sizeof(NiPoint3), 8));

    BSGraphics::TriShapeDataAccess *access =
        BSGraphics_gRenderer.GetTriShapeDataAccess(dyn, true);
    unsigned char *data = access->pVertexData;
    unsigned int stride = (tri->vertexDesc << 2) & 0x3c;
    uint64_t desc = tri->BSGeometry_GetVertexDesc();
    uint64_t flags = desc & 0x40100000000000ULL;
    int r = (flags == 0x40100000000000ULL || flags == 0) ? 1 : 0;
    bool full = r == 1;
    for (unsigned int i = 0; i < count; ++i) {
      if (full)
        verts[i] = *reinterpret_cast<const NiPoint3 *>(data + i * stride);
      else
        StoreFloat3(&verts[i], LoadHalf4(reinterpret_cast<const unsigned short *>(data + i * stride)));
    }
    NiMatrix3::TransformVertices(ktrans.rotate, ktrans.translate, count, verts, world);
    for (; j < count; ++j) {
      if (world[j].x > maxX)
        maxX = world[j].x;
      if (world[j].y > maxY)
        maxY = world[j].y;
      minZ = Min(world[j].z, minZ);
      maxZ = Max(world[j].z, maxZ);
    }
    BSGraphics_gRenderer.ReleaseTriShapeDataAccess(access);
    GetMemoryManager().GetThreadScrapHeap()->Deallocate(verts);
    GetMemoryManager().GetThreadScrapHeap()->Deallocate(world);
  }
  return BSVisit::Continue;
}
}   // namespace ns_LoadingMenu_lambda_b09249c7_operator_call

// @f4 0x14129ac20  shared/misc/GlobalFunc.h:138
namespace ns_BinarySearch_lambda_2158f985 {
struct Renderer {
    unsigned char previewState[0x1b0];
    NiCamera* spCamera_NativeAspect;
    float offsetX;
};
struct LoadingMenu {
    unsigned char previewState[0x1bc];
    float halfHeight, centerZ;
};
extern float fLoadingModel_MinScreenThresholdY_uValue_str;
struct LoadingScreenTopEdge {
    const NiPoint3& origin;
    const LoadingMenu& bounds;
    Renderer* const& preview;
    int operator()(float offset) const {
        NiPoint3 point = NiPoint3(0, 0, offset + bounds.halfHeight + bounds.centerZ) + origin;
        float screenX = 0, screenY = 0;
        preview->spCamera_NativeAspect->WorldPtToScreenPtNoClip(point, screenX, screenY, 1e-5f);
        return screenY >= fLoadingModel_MinScreenThresholdY_uValue_str ? int(screenY > fLoadingModel_MinScreenThresholdY_uValue_str) : -1;
    }
};

template<class Eval> float BinarySearch(float, float, float, const Eval&);
// src: PC_PDB_2019 0x14129ac20
template<> float BinarySearch(float aMin, float aMax, float aGranularity, const LoadingScreenTopEdge& arEval)
{
    while (aMax - aMin > aGranularity) {
        float midpoint = (aMin + aMax) * 0.5f;
        int side = arEval(midpoint);
        if (side < 0) aMin = midpoint;
        else if (side > 0) aMax = midpoint;
        else aMax = aMin = midpoint;
    }
    return (aMin + aMax) * 0.5f;
}
}   // namespace ns_BinarySearch_lambda_2158f985

// @f4 0x14129ad90  shared/misc/GlobalFunc.h:138
namespace ns_BinarySearch_lambda_73a52c3e {
struct LoadingPreviewState {
    unsigned char previewState[0x1b0];
    NiCamera* camera;
    float offsetX;
};
extern float fLoadingModel_MaxScreenThresholdX_uValue_str;
struct LoadingScreenLeftEdge {
    const NiPoint3& origin;
    const LoadingPreviewState& bounds;
    LoadingPreviewState* const& preview;
    int operator()(float offset) const {
        NiPoint3 point = NiPoint3(offset - bounds.offsetX, 0, 0) + origin;
        float screenX = 0, screenY = 0;
        preview->camera->WorldPtToScreenPtNoClip(point, screenX, screenY, 1e-5f);
        return screenX >= fLoadingModel_MaxScreenThresholdX_uValue_str ? int(screenX > fLoadingModel_MaxScreenThresholdX_uValue_str) : -1;
    }
};

template<class Eval> float BinarySearch(float, float, float, const Eval&);
// src: PC_PDB_2019 0x14129ad90
template<> float BinarySearch(float aMin, float aMax, float aGranularity, const LoadingScreenLeftEdge& arEval)
{
    while (aMax - aMin > aGranularity) {
        float midpoint = (aMin + aMax) * 0.5f;
        int side = arEval(midpoint);
        if (side < 0) aMin = midpoint;
        else if (side > 0) aMax = midpoint;
        else aMax = aMin = midpoint;
    }
    return (aMin + aMax) * 0.5f;
}
}   // namespace ns_BinarySearch_lambda_73a52c3e

// @f4 0x14129b060  shared/misc/GlobalFunc.h:138
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_BinarySearch_lambda_bb8dd456 {
// BinarySearch_lambda_bb8dd456: BinarySearch for the loading-screen preview offset whose projected point reaches the right screen edge.
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS

struct LoadingPreviewState {
    unsigned char previewState[0x1b0];
    NiCamera* camera;
    float offsetX;
};
extern float fLoadingModel_MinScreenThresholdX_uValue_str;
struct LoadingScreenRightEdge {
    const NiPoint3& origin;
    const LoadingPreviewState& bounds;
    LoadingPreviewState* const& preview;
    int operator()(float offset) const {
        NiPoint3 point = NiPoint3(offset + bounds.offsetX, 0, 0) + origin;
        float screenX = 0, screenY = 0;
        preview->camera->WorldPtToScreenPtNoClip(point, screenX, screenY, 1e-5f);
        return screenX >= fLoadingModel_MinScreenThresholdX_uValue_str ? int(screenX > fLoadingModel_MinScreenThresholdX_uValue_str) : -1;
    }
};

template<class Eval> float BinarySearch(float, float, float, const Eval&);
// src: PC_PDB_2019 0x14129b060 (sibling of 0x14129ad90)
template<> float BinarySearch(float aMin, float aMax, float aGranularity, const LoadingScreenRightEdge& arEval)
{
    while (aMax - aMin > aGranularity) {
        float midpoint = (aMin + aMax) * 0.5f;
        int side = arEval(midpoint);
        if (side < 0) aMin = midpoint;
        else if (side > 0) aMax = midpoint;
        else aMax = aMin = midpoint;
    }
    return (aMin + aMax) * 0.5f;
}
}   // namespace ns_BinarySearch_lambda_bb8dd456
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
