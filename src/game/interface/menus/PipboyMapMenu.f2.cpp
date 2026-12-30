// Functions of game/interface/menus/PipboyMapMenu in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include "MemoryManager.h"

// @f4 0x140b88720  game/interface/menus/PipboyMapMenu.cpp:170
namespace ns_nsPipboy_LocalMap_GetLocalMapCameraExtents {
struct NiPoint3 {
  float x, y, z;
  NiPoint3() {}
  NiPoint3(float a, float b, float c) : x(a), y(b), z(c) {}
  NiPoint3(const NiPoint3 &b) : x(b.x), y(b.y), z(b.z) {}
  NiPoint3 &operator=(const NiPoint3 &b) {
    x = b.x;
    y = b.y;
    z = b.z;
    return *this;
  }
  NiPoint3 operator+(const NiPoint3 &b) const {
    return NiPoint3(x + b.x, y + b.y, z + b.z);
  }
  NiPoint3 operator*(float s) const { return NiPoint3(x * s, y * s, z * s); }
  bool operator==(const NiPoint3 &b) const {
    return x == b.x && y == b.y && z == b.z;
  }
};
struct Frustum {
  float left, right, top, bottom, nearPlane, farPlane;
  bool orthographic;
};
struct Camera {
  char cameraState[0x80];
  __declspec(align(16)) NiPoint3 up, right, position;
  char projectionState[0xb4];
  Frustum frustum;
};
struct CameraNode {
  virtual ~CameraNode();
  virtual void destroy();
  long references;
  void release() {
    if (!_InterlockedDecrement(&references))
      destroy();
  }
  char transformState[0x54];
  NiPoint3 translation;
};
struct TESCamera {
  virtual ~TESCamera();
  virtual void update();
  virtual void reset();
  virtual void initialize();
  char controllerState[0x50];
};
struct Viewport {
  char viewState[0x1a0];
  TESCamera controller;
  Camera *camera;
};
extern Viewport *nsPipboy_LocalMap_pMapRenderer;
extern BSSpinLock nsPipboy_LocalMap_RendererLock;
extern const NiPoint3 NiPoint3_ZERO;
extern void BSSpinLock_Lock(BSSpinLock *, const char *);
extern bool TESCamera_GetCameraRoot(TESCamera *, CameraNode **);

void nsPipboy_LocalMap_GetLocalMapCameraExtents(NiPoint3 &arTopLeft, NiPoint3 &arTopRight, NiPoint3 &arBottomLeft) {
  if (nsPipboy_LocalMap_pMapRenderer) {
    BSSpinLock_Lock(&nsPipboy_LocalMap_RendererLock, 0);
    CameraNode *spcameraRoot = 0;
    if (TESCamera_GetCameraRoot(&nsPipboy_LocalMap_pMapRenderer->controller, &spcameraRoot)) {
      if (NiPoint3_ZERO == spcameraRoot->translation)
        nsPipboy_LocalMap_pMapRenderer->controller.initialize();
      Camera *camera = nsPipboy_LocalMap_pMapRenderer->camera;
      Frustum currFrustum = camera->frustum;
      NiPoint3 right = camera->right;
      NiPoint3 pos = camera->position;
      NiPoint3 up = camera->up;
      arTopLeft = pos + right * currFrustum.left + up * currFrustum.top;
      arTopRight = pos + right * currFrustum.right + up * currFrustum.top;
      arBottomLeft = pos + right * currFrustum.left + up * currFrustum.bottom;
    }
    if (spcameraRoot)
      spcameraRoot->release();
    long count = nsPipboy_LocalMap_RendererLock.lockCount;
    long *counter = (long*)&nsPipboy_LocalMap_RendererLock.lockCount;
    if (count - 1 == 0) {
      nsPipboy_LocalMap_RendererLock.owningThread = 0;
      _mm_mfence();
      _InterlockedCompareExchange(counter, 0, count);
    } else {
      _InterlockedDecrement(counter);
    }
  }
}
}   // namespace ns_nsPipboy_LocalMap_GetLocalMapCameraExtents

// @f4 0x140b89070  game/interface/menus/PipboyMapMenu.cpp:307
namespace ns_nsPipboy_LocalMap_RenderCompanionLocalMap {
struct NiPoint3 {
    float x, y, z;
    NiPoint3() {}
    NiPoint3(float a, float b, float c) : x(a), y(b), z(c) {}
    NiPoint3(const NiPoint3& p) : x(p.x), y(p.y), z(p.z) {}
    NiPoint3& operator=(const NiPoint3& p) { x = p.x; y = p.y; z = p.z; return *this; }
    NiPoint3 operator+(const NiPoint3& p) const { return NiPoint3(x + p.x, y + p.y, z + p.z); }
    NiPoint3 operator*(float k) const { return NiPoint3(x * k, y * k, z * k); }
    bool operator==(const NiPoint3& p) const { return x == p.x && y == p.y && z == p.z; }
};
struct LocalMapBounds { NiPoint3 topLeft, topRight, bottomLeft; };
struct NiFrustum {
    float left, right, top, bottom, nearPlane, farPlane;
    bool ortho;
};
class NiNode {
public:
    virtual ~NiNode();
    virtual void DeleteThis() throw();
    long refCount;
    char nodeData[0x60-0xc];
    NiPoint3 translation;
};
struct NodePtr {
    NiNode* ptr;
    NodePtr() : ptr(0) {}
    ~NodePtr() throw() { NiNode* p = ptr; if (p && !_InterlockedDecrement(&p->refCount)) p->DeleteThis(); }
};
struct NiCamera {
    char cameraData[0x80];
    NiPoint3 up;
    float upW;
    NiPoint3 right;
    float rightW;
    NiPoint3 translate;
    char viewData[0x160-0xac];
    NiFrustum frustum;
};
class TESCamera {
public:
    virtual ~TESCamera();
    virtual void SetRotation();
    virtual void SetPosition();
    virtual void Update() throw();
    char stateData[0x50];
    NiCamera* camera;
};
class LocalMapRenderer {
public:
    char rendererData[0x1a0];
    TESCamera camera;
    ~LocalMapRenderer() throw();
    static void operator delete(void*) throw();
};
class NiTexture;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern unsigned MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(char*, unsigned*) throw();
extern void MemoryManager_Deallocate(MemoryManager*, void*, bool) throw();
inline void LocalMapRenderer::operator delete(void* p) throw() {
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(reinterpret_cast<char*>(&MemoryManager_Instance_cbuffer), &MemoryManager_Instance_uiinitFence);
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, p, false);
}
extern void* LocalMapPostRendered_QEventSource() throw();
extern void BSTEventSource_LocalMapPostRendered_Event_Notify(void*, const LocalMapBounds&) throw();
extern NiTexture* LocalMapRenderer_Render(LocalMapRenderer*, bool) throw();
extern bool TESCamera_GetCameraRoot(TESCamera*, NodePtr&) throw();
extern void* LocalMapRendered_QEventSource() throw();
struct RenderedEvent {};
extern void BSTEventSource_LocalMapRendered_Event_Notify(void*, const RenderedEvent&) throw();
extern int nsPipboy_LocalMap_companionRenderDoneCounter;
extern NiPoint3 nsPipboy_LocalMap_cachedCompanionTopLeftExtends, nsPipboy_LocalMap_cachedCompanionTopRightExtends, nsPipboy_LocalMap_cachedCompanionBottomLeftExtends;
extern const NiPoint3 NiPoint3_ZERO;
extern LocalMapRenderer* nsPipboy_LocalMap_pCompanionMapRenderer;
namespace nsPipboy_LocalMap {
// src: PC_PDB_2019 0x140b89070
void RenderCompanionLocalMap() throw()
{
    if (nsPipboy_LocalMap_companionRenderDoneCounter > 0) --nsPipboy_LocalMap_companionRenderDoneCounter;
    if (!nsPipboy_LocalMap_companionRenderDoneCounter) {
        nsPipboy_LocalMap_companionRenderDoneCounter = -1;
        LocalMapBounds bounds = { nsPipboy_LocalMap_cachedCompanionTopLeftExtends, nsPipboy_LocalMap_cachedCompanionTopRightExtends, nsPipboy_LocalMap_cachedCompanionBottomLeftExtends };
        BSTEventSource_LocalMapPostRendered_Event_Notify(LocalMapPostRendered_QEventSource(), bounds);
    }
    if (nsPipboy_LocalMap_pCompanionMapRenderer && nsPipboy_LocalMap_companionRenderDoneCounter == -1) {
        LocalMapRenderer_Render(nsPipboy_LocalMap_pCompanionMapRenderer, false);
        NodePtr spcameraRoot;
        if (TESCamera_GetCameraRoot(&nsPipboy_LocalMap_pCompanionMapRenderer->camera, spcameraRoot)) {
            if (spcameraRoot.ptr->translation == NiPoint3_ZERO)
                nsPipboy_LocalMap_pCompanionMapRenderer->camera.Update();
            NiCamera* camera = nsPipboy_LocalMap_pCompanionMapRenderer->camera.camera;
            NiFrustum currFrustum = camera->frustum;
            NiPoint3 right = camera->right;
            NiPoint3 center = camera->translate;
            NiPoint3 up = camera->up;
            nsPipboy_LocalMap_cachedCompanionTopLeftExtends = center + right * currFrustum.left + up * currFrustum.top;
            nsPipboy_LocalMap_cachedCompanionTopRightExtends = center + right * currFrustum.right + up * currFrustum.top;
            nsPipboy_LocalMap_cachedCompanionBottomLeftExtends = center + right * currFrustum.left + up * currFrustum.bottom;
        }
        BSTEventSource_LocalMapRendered_Event_Notify(LocalMapRendered_QEventSource(), RenderedEvent());
        delete nsPipboy_LocalMap_pCompanionMapRenderer;
        nsPipboy_LocalMap_pCompanionMapRenderer = 0;
        nsPipboy_LocalMap_companionRenderDoneCounter = 2;
    }
}
}
}   // namespace ns_nsPipboy_LocalMap_RenderCompanionLocalMap
