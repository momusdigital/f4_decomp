// Functions of shared/misc/LocalMap in the original source (src: PDB 1.10.155).
#define BSFIXEDSTRING_SPECIAL_MEMBERS
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIREFOBJECTDECREF_SPECIAL_MEMBERS
#include "f4_common.h"
#include <intrin.h>
#include "NiPoint3.h"
#include <new>
#include "BSTArray_inst.h"
#include "BSFixedString.h"
#include "NiRefObject.h"
#include "Setting.h"
#include "MemoryManager.h"
#include "NiPointer.h"
#include "shared/NiFrustum.h"
#include "shared/TESCameraState.h"
#include "shared/NiColor.h"
#include "shared/ImageSpaceEffectParam.h"
#include "shared/BSTObjectArenaScrapAllocBase.h"
#include "types/NiCamera.h"
#include "types/BSPortalGraphEntry.h"
#include "types/BSCompoundFrustum.h"
#include "types/BSCullingProcess.h"
#include "types/BSTObjectArenaScrapAlloc.h"
#include "types/BSScaleformRenderer.h"
#include "types/NiNode.h"

// @f4 0x1401dc830  shared/misc/LocalMap.cpp:219
namespace ns_LocalMapCamera_ctor {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern unsigned MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(char *apInstanceBuffer, unsigned int *apuiInitFence);
extern void *MemoryManager_Allocate(MemoryManager *self, unsigned __int64 aSize,
                           unsigned int auiAlignment, bool abAlignmentRequired);
class NiMemObject {
public:
  static void *operator new(size_t size) throw() {
    if (MemoryManager_Instance_uiinitFence != 2)
      MemoryManager_UpdateInitState(reinterpret_cast<char *>(&MemoryManager_Instance_cbuffer), &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, size, 0, false);
  }
};

class NiRefObject : public NiMemObject {
public:
  virtual ~NiRefObject();
  virtual void DeleteThis();
  volatile long refCount;
  void DecRefCount() {
    unsigned newRefCount = _InterlockedDecrement(&refCount);
    if (newRefCount == 0)
      DeleteThis();
  }
};

template <class T> class NiPointer {
public:
  T *ptr;
  NiPointer() : ptr(0) {}
  NiPointer &operator=(T *rhs) {
    if (ptr != rhs) {
      T *old = ptr;
      if (rhs)
        _InterlockedIncrement(&rhs->refCount);
      ptr = rhs;
      if (old)
        old->DecRefCount();
    }
    return *this;
  }
  T *operator->() const { return ptr; }
};

class NiCamera : public NiRefObject {
public:
  NiCamera();
  static void *operator new(size_t size) throw() {
    if (MemoryManager_Instance_uiinitFence != 2)
      MemoryManager_UpdateInitState(reinterpret_cast<char *>(&MemoryManager_Instance_cbuffer), &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, size, 16, true);
  }
  char cameraData[0x1a0 - 0x10];
};
class NiNode : public NiRefObject {
public:
  NiNode(unsigned);
  static void *operator new(size_t size) throw() {
    if (MemoryManager_Instance_uiinitFence != 2)
      MemoryManager_UpdateInitState(reinterpret_cast<char *>(&MemoryManager_Instance_cbuffer), &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, size, 16, true);
  }

  char nodeData[0x140 - sizeof(NiRefObject)];
  void AttachChild(NiCamera *camera, bool first) {
    typedef void (*Attach)(NiNode *, NiCamera *, bool);
    (*reinterpret_cast<Attach **>(this))[58](this, camera, first);
  }
};
extern const NiPoint3 NiPoint3_ZERO;
class TESCamera;
class BSInputEventUser {
public:
  virtual ~BSInputEventUser();
  bool inputEventHandlingEnabled;
  BSInputEventUser() : inputEventHandlingEnabled(true) {}
};

struct BSIntrusiveRefCounted {
  long refCount;
  BSIntrusiveRefCounted() : refCount(0) {}
};

class TESCameraState : public BSIntrusiveRefCounted, public BSInputEventUser {
public:
  TESCamera *camera;
  unsigned id;
  TESCameraState(TESCamera *owner, unsigned state) : camera(owner), id(state) {}
};
class TESCamera {
public:
  TESCamera();
  virtual ~TESCamera();
  char cameraTransform[0x18];
  NiPointer<NiNode> spCameraRoot;
  char cameraState[0x10];
  void SetCameraState(TESCameraState *);
};
class LocalMapCamera : public TESCamera {
public:
  LocalMapCamera();
  virtual ~LocalMapCamera();
  void SetZRotation(float);
  class DefaultState : public TESCameraState, public NiMemObject {
  public:
    virtual ~DefaultState();
    NiPoint3 InitialPosition, Translation;
    float fZoom, fMinFrustumHalfWidth, fMinFrustumHalfHeight;
    DefaultState(TESCamera *c)
        : TESCameraState(c, 0), InitialPosition(NiPoint3_ZERO),
          Translation(NiPoint3_ZERO), fZoom(1), fMinFrustumHalfWidth(0),
          fMinFrustumHalfHeight(0) {}
  };
  NiPoint3 MaxExtent, MinExtent;
  struct StatePtr {
    DefaultState *ptr;
    StatePtr() : ptr(0) {}
  } spDefaultState;
  NiPointer<NiCamera> spCamera;
  float fZRotation;
};
// src: PC_PDB_2019 0x1401dc830
LocalMapCamera::LocalMapCamera()
    : MaxExtent(NiPoint3_ZERO), MinExtent(NiPoint3_ZERO), fZRotation(0) {

  spCamera = new NiCamera;
  spCameraRoot = new NiNode(1);
  spCameraRoot->AttachChild(spCamera.ptr, true);
  SetZRotation(fZRotation);
  DefaultState *state = new DefaultState(this);
  DefaultState *old = spDefaultState.ptr;
  if (state != old) {
    if (state)
      _InterlockedIncrement(&state->refCount);
    spDefaultState.ptr = state;
    if (old && !_InterlockedDecrement(&old->refCount))
      delete old;
  }
  SetCameraState(spDefaultState.ptr);
}
}   // namespace ns_LocalMapCamera_ctor

// @f4 0x1401dcab0  shared/misc/LocalMap.cpp:232
namespace ns_LocalMapCamera_dtor {


// An object counted by the engine's intrusive count at +0x10.  src: reasoned
class DefaultState {
public:
    virtual ~DefaultState();
    void* unk08;
    long uiRefCount;
};

// A pointer that holds one count of a RefCountedObject.  src: reasoned
template <class T>
class CountedPointer {
public:
    ~CountedPointer()
    {
        T* held = object;
        if (held) {
            long count = _InterlockedDecrement(&held->uiRefCount);
            if (count == 0) {
                delete held;
            }
        }
    }
    T* object;
};


// A camera that the game drives.  src: RTTI
class TESCamera {
public:
    // TESCamera::~TESCamera  // src: PC_PDB_2019 0x14082e6b0
    virtual ~TESCamera();
    uint8_t pad008[0x48];  // src: reasoned (the base's fields)
};

// The camera of the Pip-Boy's local map.  src: RTTI
class LocalMapCamera : public TESCamera {
public:
    // src: PC_PDB_2019 0x1401dcab0
    ~LocalMapCamera();

    CountedPointer<DefaultState> unk50;  // src: reasoned (+0x50)
    NiPointer<NiCamera> camera;              // src: reasoned (+0x58)
};


LocalMapCamera::~LocalMapCamera()
{
}
}   // namespace ns_LocalMapCamera_dtor

// @f4 0x1401dcde0  shared/misc/LocalMap.cpp:304
namespace ns_LocalMapRenderer_ctor {
class NiPlane {
public:
    NiPoint3 m_kNormal;
    float m_fConstant;
    NiPlane();
};
class NiFrustumPlanes {
public:
    NiPlane m_akCullingPlanes[6];
    unsigned int m_uiActivePlanes, m_uiBasePlaneStates;
    unsigned int m_Pad[2];
    NiFrustumPlanes() : m_uiActivePlanes(0x3f), m_uiBasePlaneStates(0x3f) {}
};
class NiVisibleArray;
class NiCullingProcess {
public:
    virtual ~NiCullingProcess();
    const bool m_bUseVirtualAppend;
    NiVisibleArray* m_pkVisibleSet;
    const NiCamera* m_pkCamera;
    NiFrustum m_kFrustum;
    NiFrustumPlanes m_kPlanes;
    NiFrustumPlanes kCustomCullPlanes;
    bool m_bCameraRelatedUpdates, bUpdateAccumulateFlag, bIgnorePreprocess, bCustomCullPlanes;
    NiCullingProcess(NiVisibleArray* pkVisibleSet);
};
class NiAccumulator {
public:
 virtual ~NiAccumulator();virtual void DeleteThis();long m_uiRefCount;
 void IncRefCount() { _InterlockedIncrement(&m_uiRefCount); }
 void DecRefCount() { unsigned int refs=_InterlockedDecrement(&m_uiRefCount);if(refs==0)DeleteThis(); }
};
template<class T> class NiPointer {
public:
 T* pObject;
 NiPointer():pObject(0) {}
 ~NiPointer() { T* object=pObject;if(object)object->DecRefCount(); }
 NiPointer& operator=(T* object) { T* old=pObject;if(old!=object) { if(object)object->IncRefCount();pObject=object;if(old)old->DecRefCount(); }return *this; }
 T* operator->() const { return pObject; }
};
class NiNode;class NiTexture;
struct MapTraits {};struct MapHashPolicy {};
class RoomMapKernel : public MapTraits,public MapHashPolicy {public: unsigned int uiSize,uiFree,uiLastFree;void* pTerminator;};
struct RoomMapAllocator {};
class RoomScatterTable : public RoomMapKernel,public RoomMapAllocator {public:void* pTable;};
struct RoomHashMapTraits {};
class RoomMap : public RoomHashMapTraits,public RoomScatterTable {};
class BSCullingProcess : public NiCullingProcess {
public:
 enum BSCPCullingType { CULLTYPE_MAP=3 };
 RoomMap kRoomSharedMap;
 BSPortalGraphEntry* pPortalGraphEntry;
 BSCPCullingType kCullMode,eTypeStackA[10];
 unsigned int iCTStackIndex;
 BSCompoundFrustum* pCompoundFrustum;
 NiPointer<NiAccumulator> spAccumulator;
 bool bRecurseToGeometry;
 BSCullingProcess(NiVisibleArray*);
 virtual ~BSCullingProcess();
 void SetAccumulator(NiAccumulator*);
};
template<class T> struct MapSmartPointer {T* pObject;};
class TESCamera {
public:
 virtual ~TESCamera();
 float RotationInput[2];NiPoint3 TranslationInput;float fZoomInput;
 MapSmartPointer<NiNode> spCameraRoot;
 MapSmartPointer<TESCameraState> spCurrentState;
 bool bEnabled;
};
class LocalMapCamera : public TESCamera {
public:
 class DefaultState;
 NiPoint3 MaxExtent,MinExtent;
 MapSmartPointer<DefaultState> spDefaultState;
 MapSmartPointer<NiCamera> spCamera;
 float fZRotation;
 LocalMapCamera();virtual ~LocalMapCamera();
};
class NiColorA {
public:
 float r,g,b,a;
 NiColorA(const NiColor& color,float alpha):r(color.r),g(color.g),b(color.b),a(alpha) {}
};
template<class T> class MapInputArray {public:virtual ~MapInputArray();T* data;unsigned short maxSize,size,effectiveSize,growBy;};
class ImageSpaceShaderParam : public ImageSpaceEffectParam {
public:
 int iFiltermode;bool bClear;
 NiColorA fClearColor;
 bool bStencil;int eDepthStencilStencilMode;
 unsigned int uiStencilTestRef;
 float fDOFBlurRadius;
 float* pfVertexConstantGroup;int iVSize;
 float* pfPixelConstantGroup;int iPSize;
 MapInputArray<MapSmartPointer<NiTexture> > pInputTextures;
 MapInputArray<int> pInputFilterModes;
 unsigned int uiDispatchX,uiDispatchY,uiSlice;
 ImageSpaceShaderParam();virtual ~ImageSpaceShaderParam();void ResizeConstantGroup(int,int);
};
class ShadowSceneNode;
enum BATCHRENDERER_CREATION_MODE { BATCH_LOCAL_MAP=99 };
class BSShaderAccumulator : public NiAccumulator {
public:
 BSShaderAccumulator(BATCHRENDERER_CREATION_MODE);
 bool& ZPrePass() { return *reinterpret_cast<bool*>(reinterpret_cast<char*>(this)+177); }
 ShadowSceneNode*& ActiveShadowScene() { return *reinterpret_cast<ShadowSceneNode**>(reinterpret_cast<char*>(this)+1368); }
 NiColorA& SilhouetteColor() { return *reinterpret_cast<NiColorA*>(reinterpret_cast<char*>(this)+180); }
};
extern ShadowSceneNode* BSShaderManager_St;
extern NiColor BackgroundColor;
extern unsigned int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer[];
class MemoryManager {
protected:static void UpdateInitState(char*,unsigned int*);
public:
 static MemoryManager* GetInstance() { if(MemoryManager_Instance_uiinitFence!=2)UpdateInitState(MemoryManager_Instance_cbuffer,&MemoryManager_Instance_uiinitFence);return reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer); }
 void* Allocate(uint64_t,unsigned int,bool);
};
class LocalMapRenderer {
public:
 BSCullingProcess Culler;
 LocalMapCamera Camera;
 NiPointer<BSShaderAccumulator> spAccumulator;
 ImageSpaceShaderParam ImageSpaceParam;
 int iRenderTarget,iRenderMode;
 MapSmartPointer<NiNode> spFogOfWarOverlay;
 LocalMapRenderer(bool);
};
static_assert(sizeof(BSCullingProcess)==416,"culler layout");
static_assert(sizeof(LocalMapCamera)==104,"camera layout");
static_assert(sizeof(ImageSpaceShaderParam)==144,"shader param layout");
static_assert(sizeof(LocalMapRenderer)==688,"renderer layout");
// src: PC_PDB_2019 0x1401dcde0
LocalMapRenderer::LocalMapRenderer(bool abIsCompanionMap):Culler(0)
{
 spFogOfWarOverlay.pObject=0;
 void* memory=MemoryManager::GetInstance()->Allocate(1424,0,false);
 spAccumulator=memory ? new(memory) BSShaderAccumulator(BATCH_LOCAL_MAP) : 0;
 spAccumulator->ZPrePass()=true;
 spAccumulator->ActiveShadowScene()=BSShaderManager_St;
 spAccumulator->SilhouetteColor()=NiColorA(BackgroundColor,1.0f);
 Culler.SetAccumulator(spAccumulator.pObject);
 Culler.kCullMode=BSCullingProcess::CULLTYPE_MAP;
 Culler.m_bCameraRelatedUpdates=false;
 ImageSpaceParam.ResizeConstantGroup(0,1);
 iRenderMode=18;
 iRenderTarget=abIsCompanionMap ? 20 : 19;
}
}   // namespace ns_LocalMapRenderer_ctor

// @f4 0x1401dcf80  shared/misc/LocalMap.cpp:319
namespace ns_LocalMapRenderer_dtor {
class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void DecRefCount()
    {
        long lCount = _InterlockedDecrement(&m_uiRefCount);
        CheckDelete(lCount);
    }

    void CheckDelete(const long& lCount)
    {
        if (lCount == 0)
            DeleteThis();
    }

    volatile long m_uiRefCount;
};


class BSShaderAccumulator : public NiRefObject
{
};



class TESCameraState
{
public:
    virtual ~TESCameraState();

    unsigned int DecRef() { return _InterlockedDecrement(&uiRefCount); }

    void* pCamera;
    volatile long uiRefCount;
};

template <class T>
class BSTSmartPointer
{
public:
    ~BSTSmartPointer()
    {
        T* pTemp = pPtr;
        if (pTemp)
        {
            if (pTemp->DecRef() == 0)
                delete pTemp;
        }
    }

    T* pPtr;
};


class TESCamera
{
public:
    virtual ~TESCamera();

    char cameraState[0x30];
};

class LocalMapCamera : public TESCamera
{
public:
    virtual ~LocalMapCamera() {}

    float kMaxExtent[3];
    float kMinExtent[3];
    BSTSmartPointer<TESCameraState> spDefaultState;
    NiPointer<NiCamera> spCamera;
    float fZRotation;
};

class ImageSpaceShaderParam
{
public:
    virtual ~ImageSpaceShaderParam();

    char paramState[0x88];
};

class LocalMapRenderer
{
public:
    ~LocalMapRenderer();

    BSCullingProcess Culler;
    LocalMapCamera Camera;
    NiPointer<BSShaderAccumulator> spAccumulator;
    ImageSpaceShaderParam ImageSpaceParam;
    int iRenderTarget;
    int iRenderMode;
    NiPointer<NiNode> spFogOfWarOverlay;
};

// src: PC_PDB_2019 0x1401dcf80
LocalMapRenderer::~LocalMapRenderer()
{
}
}   // namespace ns_LocalMapRenderer_dtor

// @f4 0x1401dd040  shared/misc/LocalMap.cpp:438
#pragma push_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIREFOBJECTDECREF_SPECIAL_MEMBERS")
namespace ns_LocalMapRenderer_Render {
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define NIREFOBJECTDECREF_SPECIAL_MEMBERS
#define BSFIXEDSTRING_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS

class NiVisibleArray;
class NiAccumulator : public NiRefObject {};
class TESWorldSpace;
class BSPortalGraphEntry;
class LocalMapRenderer;

class NiAVObject : public NiRefObject {
public:
    const NiPoint3& GetWorldTranslate() const { return kWorldTranslate; }
    bool GetFlag(unsigned __int64 mask) const { return (uiFlags & mask) != 0; }
    bool GetAppCulled() const { return GetFlag(1); }
    // The cull setter occupies virtual slot 45.
    void SetAppCulled(bool abCull) {
        (*reinterpret_cast<void (***)(NiAVObject*, bool)>(this))[45](this, abCull);
    }
    char objectState[0xa0 - 0x10];
    NiPoint3 kWorldTranslate;
    char worldTail[0x108 - 0xac];
    unsigned __int64 uiFlags;
    char boundState[0x120 - 0x110];
};
template <class T> class NiPointer {
public:
    NiPointer(T* p) : m_pObject(p) {
        if (p)
            p->IncRefCount();
    }
    ~NiPointer() {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    T* get() const { return m_pObject; }
    T& operator*() const { return *get(); }
    T* operator->() const { return get(); }
    operator T*() const { return get(); }
    T* m_pObject;
};
class NiCamera : public NiAVObject {};
class NiNode : public NiAVObject {
public:
    NiAVObject* GetChild(unsigned int idx) const { return pChildren[idx]; }
    unsigned int GetChildCount() const { return usChildCount; }
    void* childrenVtbl;
    NiAVObject** pChildren;
    unsigned short usChildCapacity;
    unsigned short usChildCount;
    NiAVObject* GetAt(unsigned short i) const {
        if (GetChildCount() <= i)
            return 0;
        return GetChild(i);
    }
};
class BSCullingProcess;
class ShadowSceneNode : public NiNode {
public:
    char sceneState[0x225 - 0x138];
    bool bDisableLightUpdate;
    bool GetDisableLightUpdate() const { return bDisableLightUpdate; }
    void SetDisableLightUpdate(bool disable) { bDisableLightUpdate = disable; }
    void ProcessQueuedLights(BSCullingProcess*);
};

// Saves an object's app-cull flag, sets it, and puts it back when the scope ends.
class ScopedAppCull {
public:
    ScopedAppCull(NiAVObject* apObject, bool abCull) : spObject(apObject) {
        bWasCulled = spObject->GetAppCulled();
        spObject->SetAppCulled(abCull);
    }
    ~ScopedAppCull() { spObject->SetAppCulled(bWasCulled); }
    bool bWasCulled; // the listing keeps the flag at the start of each scope object
    NiPointer<NiAVObject> spObject;
};

class BSCullingProcess {
public:
    BSCullingProcess(NiVisibleArray*);
    virtual ~BSCullingProcess();
    void SetAccumulator(NiAccumulator*);
    char visibleState[0x18 - 8];
    const NiCamera* pCamera;
    char frustumState[0x11c - 0x20];
    bool bCustomCullPlanes;
    char roomState[0x158 - 0x11d];
    void SetCullMode(int mode) { kCullMode = mode; }
    void SetCustomCullPlanes(bool usePlanes) { bCustomCullPlanes = usePlanes; }
    void SetCamera(const NiCamera* camera) { pCamera = camera; }
    int kCullMode;
    char cullTail[0x1a0 - 0x15c];
};
class BSShaderAccumulator : public NiAccumulator {
public:
    char accumState[0x560 - 0x10];
    int eRenderMode;
    char pad564[0x570 - 0x564];
    NiPoint3 EyePosition;
    void SetEyePosition(const NiPoint3& pos) { EyePosition = pos; }
    void SetEyePosition(const NiCamera& camera) { SetEyePosition(camera.GetWorldTranslate()); }
    void SetRenderMode(int mode) { eRenderMode = mode; }
    void ClearActivePasses(bool);
};
// The second argument is a mode number passed by value here.
extern void BSShaderAccumulator_ClearGroupPasses(BSShaderAccumulator*, int, bool);

class TESObjectCELL;
template <class T, class Alloc, int N> class BSTObjectArena;
typedef BSTObjectArena<TESObjectCELL*, BSTObjectArenaScrapAlloc, 32> OverlappedCellArena;
class TESObjectCELL {
public:
    char cellData[0x44];
    unsigned char cCellState;
    unsigned char GetState() const { return cCellState; }
    bool IsAttached() const { return GetState() == 8; }
    static void GetOverlappedCells(const NiPoint3&, const NiPoint3&, OverlappedCellArena&);
};
struct GridCell {
    TESObjectCELL* pCell;
};
class GridCellArray {
public:
    void* vtbl;
    int iCenterX, iCenterY;
    unsigned int uiSize;
    unsigned int GetSize() const { return uiSize; }
    GridCell* Get(unsigned int, unsigned int) const;
};
namespace BSContainer {
enum ForEachResult { kStop = 0, kContinue = 1 };
}
namespace {
struct AccumulateSceneFunctor {
    BSContainer::ForEachResult operator()(TESObjectCELL&) const;
    explicit AccumulateSceneFunctor(LocalMapRenderer* renderer) : pRenderer(renderer) {}
    void SetExterior(bool exterior) { bExterior = exterior; }
    LocalMapRenderer* pRenderer;
    bool bExterior;
};
int NearestCellSort(TESObjectCELL*, TESObjectCELL*);
} // namespace
class TESWorldSpace {
public:
    char worldData[0x88];
    bool HasFlag(unsigned int mask) const { return (cFlags & mask) != 0; }
    unsigned char cFlags;
};
class TES {
public:
    static TES* GetSingleton();
    TESObjectCELL* GetInteriorCell() const { return pInteriorCell; }
    GridCellArray* GetGridCells() const { return pGridCells; }
    char tesHead[0x18];
    GridCellArray* pGridCells;
    char tesMid[0x58 - 0x20];
    TESObjectCELL* pInteriorCell;
    TESWorldSpace* GetWorldSpace() const;
    TESObjectCELL* GetSkyCell() const;

    template <class Functor> __forceinline void ForEachCell(Functor& arFunctor) {
        if (GetInteriorCell()) {
            arFunctor(*GetInteriorCell());
        } else {
            GridCellArray* pGrid = GetGridCells();
            BSContainer::ForEachResult eResult = BSContainer::kContinue;
            for (unsigned int uiX = 0; uiX < pGrid->GetSize() && eResult == BSContainer::kContinue; ++uiX) {
                for (unsigned int uiY = 0; uiY < pGrid->GetSize() && eResult == BSContainer::kContinue; ++uiY) {
                    TESObjectCELL* pCell = pGrid->Get(uiX, uiY)->pCell;
                    if (pCell && pCell->IsAttached())
                        eResult = arFunctor(*pCell);
                }
            }
            if (eResult == BSContainer::kContinue) {
                TESObjectCELL* pSky = GetSkyCell();
                if (pSky && pSky->IsAttached())
                    arFunctor(*pSky);
            }
        }
    }
};
extern TES* tes_2;
inline TES* TES::GetSingleton() {
    return tes_2;
}

class ScrapHeap;
template <class T, class Alloc, int N> class BSTObjectArena : public Alloc {
public:
    struct Page {
        T items[N];
        Page* GetNext() const { return pNext; }
        T* begin() { return items; }
        T* end() { return begin() + N; }
        Page* pNext;
    };
    BSTObjectArena()
        : pHead(0), ppTail(&pHead), pCurr(0), pAvail(0), pCurrAddPos(0), pCurrHeadPos(0), Size(0) {}
    ~BSTObjectArena();

    template <class Functor> __forceinline void ForEach(Functor aFunctor) {
        Page* pPage = GetFirstPage();
        T* pPos = GetFirstItem();
        T* pEnd = pPage->end();
        BSContainer::ForEachResult eResult = BSContainer::kContinue;
        for (unsigned int uiLeft = QSize(); uiLeft != 0;) {
            --uiLeft;
            if (eResult != BSContainer::kContinue)
                break;
            eResult = aFunctor(**pPos);
            ++pPos;
            if (pPos >= pEnd) {
                pPage = pPage->GetNext();
                if (pPage) {
                    pPos = pPage->begin();
                    pEnd = pPage->end();
                }
            }
        }
    }
    Page* GetFirstPage() const { return pHead; }
    T* GetFirstItem() const { return reinterpret_cast<T*>(pCurrHeadPos); }
    Page* pHead;
    Page** ppTail;
    Page* pCurr;
    Page* pAvail;
    char* pCurrAddPos;
    char* pCurrHeadPos;
    unsigned int QSize() const { return Size; }
    unsigned int Size;
};

class CellArray : public BSTArray<TESObjectCELL*, BSTArrayHeapAllocator> {
    typedef TESObjectCELL* T;

public:
    explicit CellArray(unsigned int auiReserve) { Reserve(auiReserve); }
    void Reserve(unsigned int auiReserve) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
        InitialReserve(functor, auiReserve, sizeof(T));
    }
    ~CellArray() { Clear(); }
    void Clear() {
        if (QData()) {
            Deallocate();
            size = 0;
        }
    }
    T* QData() { return static_cast<T*>(BSTArrayHeapAllocator::QBuffer()); }
    unsigned int QSize() const { return size; }
    T* GetItem(unsigned int i) { return QData() + i; }
    T& GetAt(unsigned int i) { return *GetItem(i); }
    T& operator[](unsigned int i) { return GetAt(i); }
};
struct AddCellFunctor {
    explicit AddCellFunctor(CellArray& cells) : pArray(&cells) {}
    CellArray* pArray;
};
extern void BSTObjectArena_ForEach_lambda_74ce9d00(BSTObjectArena<TESObjectCELL*, BSTObjectArenaScrapAlloc, 32>*, AddCellFunctor*);
typedef int (*CellSortFunc)(TESObjectCELL*, TESObjectCELL*);
extern void ArrayQuickSortRecursive_TESObjectCELL(BSTArray<TESObjectCELL*, BSTArrayHeapAllocator>& arArray,
                          const CellSortFunc& arFunctor, unsigned int aiLowIndex, unsigned int aiHighIndex);

template <class T> inline void ArraySwap(T& arA, T& arB) {
    T temp = arA;
    arA = arB;
    arB = temp;
}

__forceinline unsigned int ArrayQuickSortPartition(CellArray& arArray, const CellSortFunc& arFunctor,
                                                   unsigned int aiLow, unsigned int aiHigh) {
    TESObjectCELL*& rPivot = arArray[aiLow];
    unsigned int i = aiLow;
    unsigned int j = aiHigh;
    while (i < j) {
        while (i < j && arFunctor(arArray[j], rPivot) > 0)
            --j;
        while (i < j && arFunctor(arArray[i], rPivot) <= 0)
            ++i;
        if (i < j) {
            TESObjectCELL*& leftCell = arArray[i];
            TESObjectCELL*& rightCell = arArray[j];
            ArraySwap(leftCell, rightCell);
        }
    }
    ArraySwap(arArray[aiLow], arArray[j]);
    return j;
}

__forceinline void ArrayQuickSort(CellArray& arArray, const CellSortFunc& arFunctor) {
    if (arArray.QSize() > 1) {
        unsigned int uiHigh = arArray.QSize() - 1;
        if (0 < uiHigh) {
            unsigned int uiPivot = ArrayQuickSortPartition(arArray, arFunctor, 0, uiHigh);
            if (uiPivot > 0)
                ArrayQuickSortRecursive_TESObjectCELL(arArray, arFunctor, 0, uiPivot - 1);
            if (uiPivot < arArray.QSize() - 1)
                ArrayQuickSortRecursive_TESObjectCELL(arArray, arFunctor, uiPivot + 1, uiHigh);
        }
    }
}

class BSDistantObjectInstanceRenderer {
public:
    char state[0x70];
    void SetEnabled(bool enabled) { bEnabled = enabled; }
    bool bEnabled;
};
extern BSDistantObjectInstanceRenderer& BSDistantObjectInstanceRenderer_QInstance();
struct RenderTargetProperties {
    unsigned int uiWidth, uiHeight;
    char rest[0x18];
};
namespace BSGraphics {
class Texture;
enum SetRenderTargetMode { Mode0, Mode1, Mode2, Mode3 };
enum Usage { DefaultUsage };
class RenderTargetManager {
public:
    static RenderTargetManager& GetSingleton();
    void AcquireDepthStencil(int);
    void AcquireRenderTarget(int);
    void SetCurrentRenderTarget(int, int, SetRenderTargetMode);
    void SetCurrentDepthStencilTarget(int, SetRenderTargetMode, int, bool);
    void SetTextureDepth(unsigned int, int);
    void SetTextureRenderTarget(unsigned int, int, bool);
    void ReleaseDepthStencil(int);
    void ReleaseRenderTarget(int);
    Texture* SaveRenderTargetToTexture(int, bool, bool, Usage);
    RenderTargetProperties aRenderTargets[64];
    const RenderTargetProperties& GetProperties(int index) const { return aRenderTargets[index]; }
};
class Renderer {
public:
    static Renderer& GetSingleton();
    void SetClearColor(float, float, float, float);
    void ResetZPrePass();
    void ResetState();
    void ClearColor();
    void Flush();
};
class State {
public:
    static State& GetSingleton();
    void SetCameraData(const NiCamera*, bool, float, float);
};
} // namespace BSGraphics
extern BSGraphics::RenderTargetManager BSGraphics_gRenderTargetManager;
inline BSGraphics::RenderTargetManager& BSGraphics::RenderTargetManager::GetSingleton() {
    return BSGraphics_gRenderTargetManager;
}
extern BSGraphics::Renderer BSGraphics_gRenderer;
inline BSGraphics::Renderer& BSGraphics::Renderer::GetSingleton() {
    return BSGraphics_gRenderer;
}
extern BSGraphics::State BSGraphics_gState;
inline BSGraphics::State& BSGraphics::State::GetSingleton() {
    return BSGraphics_gState;
}
extern NiCamera* BSShaderManager_spCamera;
extern ShadowSceneNode* BSShaderManager_St;
struct Sky {
    static Sky* GetSingleton();
    char state[0x60];
    NiAVObject* GetRoot() const { return spRoot.get(); }
    NiPointer<NiAVObject> spRoot;
};
extern Sky* BSTSingletonSDMBase_pinstanceS_BGSGrassManager;
inline Sky* Sky::GetSingleton() {
    return BSTSingletonSDMBase_pinstanceS_BGSGrassManager;
}
extern float BackgroundColor, BackgroundColor_g, BackgroundColor_b;
extern bool BSFadeNode_bFadeEnabled, BSFadeNode_bDrawFadingEnabled, BSWaterShaderProperty_bEnabled, BSShaderAccumulator_bSimpleWaterMode, BSShaderManager_St_cSceneGraph;
extern int BSFadeNode_iFadeEnableCounter;
extern float BSWaterShaderProperty_WaterColorMult, BSWaterShaderProperty_WaterColorMult_g, BSWaterShaderProperty_WaterColorMult_b, BSWaterShaderProperty_WaterColorMult_a;
extern bool bCullLocalMap_uValue_str, LocalMapRenderer_bFogOfWarEnabled;
extern unsigned int uiCompanionLocalMapMaxCells_uValue_str;
class Main {
public:
    static Main* GetSingleton();
    BSPortalGraphEntry* GetCameraPortalGraphEntry();
};
extern Main* appMain;
inline Main* Main::GetSingleton() {
    return appMain;
}
struct BSPortalGraph {
    char state[0x58];
    BSTArray<NiPointer<NiAVObject>, BSTArrayHeapAllocator> AlwaysRenderArray;
};
class BSPortalGraphEntry {
public:
    char state[0x10];
    BSPortalGraph* GetGraph() const { return pPortalGraph; }
    BSPortalGraph* pPortalGraph;
};
class BSShaderUtil {
public:
    static void AccumulateSceneArray(NiCamera*, const BSTArray<NiPointer<NiAVObject>, BSTArrayHeapAllocator>&,
                                     BSCullingProcess&, bool);
    static void AccumulateScene(NiCamera*, NiAVObject*, BSCullingProcess&, bool);
    static void RenderScene(NiCamera*, BSShaderAccumulator*, bool);
};
extern void RenderLocalMapScene(NiCamera*, BSShaderAccumulator*, int, int, int); // RenderLocalMapScene
class ImageSpaceShaderParam {
public:
    char state[0x90];
    void SetPixelConstant(int, float, float, float, float);
};
struct ImageSpaceEffect {
    char state[0xa8];
    void SetActive(bool active) { bActive = active; }
    bool bActive;
};
class ImageSpaceManager {
public:
    static ImageSpaceManager* GetSingleton();
    char state[0x18];
    ImageSpaceEffect* GetEffect(unsigned index) const { return pEffects[index]; }
    ImageSpaceEffect** pEffects;
};
extern ImageSpaceManager* ImageSpaceManager_pInstance;
inline ImageSpaceManager* ImageSpaceManager::GetSingleton() {
    return ImageSpaceManager_pInstance;
}
// The effect index is passed as an integer and the effect parameter points to shader constants.
extern void ImageSpaceManager_RenderEffect_ImageSpaceEffectEnum(ImageSpaceManager*, int, int, int, ImageSpaceShaderParam*); // RenderEffect
struct RenderState {
    unsigned int uiDirty;
    char pad04[0x10];
    unsigned int uiTextureDirty;
    char pad18[0x10];
    bool bHasTexture;
    char pad29[0xa8 - 0x29];
    int iAlphaBlendMode;
    char padac[0x3e8 - 0xac];
    void* pTexture;
    void MarkDirty(unsigned int mask) { uiDirty |= mask; }
    void MarkTextureDirty(unsigned int stage) {
        uiTextureDirty |= 1u << stage;
        MarkDirty(1);
    }
    int GetAlphaBlendMode() const { return iAlphaBlendMode; }
    void SetAlphaBlendMode(int aiMode) {
        if (GetAlphaBlendMode() != aiMode) {
            MarkDirty(4);
            iAlphaBlendMode = aiMode;
        }
    }
    void SetTexture(void* apTexture) {
        if (pTexture != apTexture) {
            pTexture = apTexture;
            bHasTexture = apTexture != 0;
            MarkTextureDirty(1);
        }
    }
};
struct RenderContext {
    char pad0000[0x1b70];
    RenderState state;
    RenderState& GetState() { return state; }
};
extern __declspec(thread) RenderContext* BSGraphics_pCurContext;
extern RenderContext* BSGraphics_pDefaultContext;
inline RenderState& CurrentRenderState() {
    return BSGraphics_pCurContext ? BSGraphics_pCurContext->GetState() : BSGraphics_pDefaultContext->GetState();
}
inline void SetAlphaBlendMode(int mode) {
    CurrentRenderState().SetAlphaBlendMode(mode);
}
inline void SetTexture(void* texture) {
    CurrentRenderState().SetTexture(texture);
}
class NiTexture {
public:
    static NiTexture* CreateEmpty(const BSFixedString&, bool, bool);
    char state[0x38];
    void SetRendererTexture(void* texture) { pRendererTexture = texture; }
    void* pRendererTexture;
};
struct BSScaleformManager {
    static BSScaleformManager* GetSingleton();
    char state[0x18];
    BSScaleformRenderer* GetRenderer() const { return pRenderer; }
    BSScaleformRenderer* pRenderer;
};
extern BSScaleformManager* BSTSingletonSDMBase_pinstanceS_BSScaleformManager;
inline BSScaleformManager* BSScaleformManager::GetSingleton() {
    return BSTSingletonSDMBase_pinstanceS_BSScaleformManager;
}

class LocalMapCamera {
public:
    virtual ~LocalMapCamera();
    virtual void SetCameraRoot();
    virtual void SetEnabled();
    NiCamera* GetCamera() const { return spCamera.get(); }
    const NiPoint3& GetMinExtent() const { return MinExtent; }
    const NiPoint3& GetMaxExtent() const { return MaxExtent; }
    virtual void Update(); // +0x18
    char cameraState[0x38 - 8];
    NiPoint3 MaxExtent;
    NiPoint3 MinExtent;
    char pad50[8];
    NiPointer<NiCamera> spCamera;
    char pad60[8];
};
namespace BSGraphics {
inline void SetPassEnabled(bool value) {
    BSFadeNode_bFadeEnabled = value;
}
inline bool GetPassEnabled() {
    return BSFadeNode_bFadeEnabled;
}
inline void SetSecondaryPassEnabled(bool value) {
    BSFadeNode_bDrawFadingEnabled = value;
}
inline void SetPassIndex(int value) {
    BSFadeNode_iFadeEnableCounter = value;
}
inline void SetMapMode(bool value) {
    BSWaterShaderProperty_bEnabled = value;
}
inline bool GetMapMode() {
    return BSWaterShaderProperty_bEnabled;
}
inline void SetParamX(float value) {
    BSWaterShaderProperty_WaterColorMult = value;
}
inline float GetParamX() {
    return BSWaterShaderProperty_WaterColorMult;
}
inline void SetParamY(float value) {
    BSWaterShaderProperty_WaterColorMult_g = value;
}
inline float GetParamY() {
    return BSWaterShaderProperty_WaterColorMult_g;
}
inline void SetParamZ(float value) {
    BSWaterShaderProperty_WaterColorMult_b = value;
}
inline float GetParamZ() {
    return BSWaterShaderProperty_WaterColorMult_b;
}
inline void SetParamW(float value) {
    BSWaterShaderProperty_WaterColorMult_a = value;
}
inline float GetParamW() {
    return BSWaterShaderProperty_WaterColorMult_a;
}
inline void SetMapEnabled(bool value) {
    BSShaderAccumulator_bSimpleWaterMode = value;
}
inline bool GetMapEnabled() {
    return BSShaderAccumulator_bSimpleWaterMode;
}
inline void SetUpdateEnabled(bool value) {
    BSShaderManager_St_cSceneGraph = value;
}
inline void SetCamera(NiCamera* value) {
    BSShaderManager_spCamera = value;
}
inline NiCamera* GetCamera() {
    return BSShaderManager_spCamera;
}
inline ShadowSceneNode* GetWorld() {
    return BSShaderManager_St;
}
} // namespace BSGraphics
class LocalMapRenderer {
public:
    BSCullingProcess Culler;
    LocalMapCamera Camera;
    NiPointer<BSShaderAccumulator> spAccumulator;
    ImageSpaceShaderParam ImageSpaceParam;
    int iRenderTarget;
    int iRenderMode;
    NiPointer<NiNode> spFogOfWarOverlay;
    int GetRenderTarget() const { return iRenderTarget; }
    const LocalMapCamera& GetMapCamera() const { return Camera; }
    bool IsLocalMap() const { return GetRenderTarget() == 0x14; }
    BSShaderAccumulator* GetAccumulator() const { return spAccumulator; }
    NiCamera* GetCamera() const { return GetMapCamera().GetCamera(); }
    int GetDepthTarget() const { return IsLocalMap() ? 0xb : 1; }
    int GetAlbedoTarget() const { return IsLocalMap() ? 0x17 : 0x16; }
    int GetNormalTarget() const { return IsLocalMap() ? 0x15 : 0x1b; }
    unsigned int GetEffectIndex() const { return IsLocalMap() ? 0x99 : 0x98; }
    LocalMapCamera& GetMapCamera() { return Camera; }
    NiNode* GetOverlay() const { return spFogOfWarOverlay.get(); }
    bool NeedsCellSort(const OverlappedCellArena& cells) const {
        return IsLocalMap() && cells.QSize() > GetMaxCellCount();
    }
    bool IsOverlappingCellCullingEnabled() const { return bCullLocalMap_uValue_str; }
    unsigned int GetMaxCellCount() const { return uiCompanionLocalMapMaxCells_uValue_str; }
    bool DrawFogOfWar() const { return LocalMapRenderer_bFogOfWarEnabled; }
    bool UsesMapMode() const { return iRenderMode == 0x25; }
    const RenderTargetProperties& GetRenderTargetProperties() const {
        return BSGraphics::RenderTargetManager::GetSingleton().GetProperties(GetRenderTarget());
    }
    unsigned int GetWidth() const { return GetRenderTargetProperties().uiWidth; }
    unsigned int GetHeight() const { return GetRenderTargetProperties().uiHeight; }
    ImageSpaceShaderParam& GetImageSpaceParam() { return ImageSpaceParam; }
    inline void SetupCuller(BSCullingProcess& culler, NiCamera* camera) {
        culler.SetAccumulator(GetAccumulator());
        culler.SetCullMode(3);
        culler.SetCustomCullPlanes(false);
        culler.SetCamera(camera);
    }
    inline void SetImageSpaceConstants() {
        GetImageSpaceParam().SetPixelConstant(0, 1.0f / static_cast<float>(GetWidth()),
                                              1.0f / static_cast<float>(GetHeight()), 0.0f, 0.0f);
    }
    void SetDepthTarget(int depth) {
        BSGraphics::RenderTargetManager::GetSingleton().SetTextureDepth(1, depth);
    }
    void SetNormalTarget(int normal) {
        BSGraphics::RenderTargetManager::GetSingleton().SetTextureRenderTarget(2, normal, false);
    }
    void SetCameraData(NiCamera* camera) {
        BSGraphics::SetCamera(camera);
        BSGraphics::State::GetSingleton().SetCameraData(camera, false, 0.0f, 1.0f);
    }
    void SetMapParams(float x, float y, float z) {
        BSGraphics::SetParamX(x);
        BSGraphics::SetParamY(y);
        BSGraphics::SetParamZ(z);
    }
    void SetupFogOfWar();
    NiTexture* Render(bool aSaveToTexture);
};

// src: PC_PDB_2019 0x1401dd040
NiTexture* LocalMapRenderer::Render(bool aSaveToTexture) {
    ShadowSceneNode* pWorld = BSGraphics::GetWorld();
    ScopedAppCull local(pWorld->GetChild(3), true);
    ScopedAppCull grass(Sky::GetSingleton()->GetRoot(), false);
    BSDistantObjectInstanceRenderer_QInstance().SetEnabled(false);
    NiCamera* pCamera = GetCamera();
    NiCamera* pOldCamera = BSGraphics::GetCamera();
    SetCameraData(pCamera);
    BSCullingProcess Culler(0);
    SetupCuller(Culler, pCamera);
    GetMapCamera().Update();
    bool bOldLightUpdate = pWorld->GetDisableLightUpdate();
    pWorld->SetDisableLightUpdate(true);
    bool bOldPassEnabled = BSGraphics::GetPassEnabled();
    BSGraphics::SetPassEnabled(false);
    BSGraphics::SetSecondaryPassEnabled(false);
    BSGraphics::SetPassIndex(0);
    BSGraphics::Renderer::GetSingleton().SetClearColor(BackgroundColor, BackgroundColor_g, BackgroundColor_b, 1.0f);
    bool bOldMapMode = BSGraphics::GetMapMode();
    BSGraphics::SetMapMode(UsesMapMode());
    NiPoint3 savedParams;
    savedParams.x = BSGraphics::GetParamX();
    savedParams.y = BSGraphics::GetParamY();
    savedParams.z = BSGraphics::GetParamZ();
    float fSavedW = BSGraphics::GetParamW();
    SetMapParams(10.0f, 10.0f, 60.0f);
    bool bOldMapEnabled = BSGraphics::GetMapEnabled();
    BSGraphics::SetMapEnabled(true);
    GetAccumulator()->SetRenderMode(0x12);
    GetAccumulator()->SetEyePosition(*pCamera);
    BSGraphics::Renderer::GetSingleton().ResetZPrePass();
    AccumulateSceneFunctor accumFunc(this);
    if (TES::GetSingleton()->GetWorldSpace()) {
        TESWorldSpace* pWorldSpace = TES::GetSingleton()->GetWorldSpace();
        accumFunc.SetExterior(false);
        if (!(pWorldSpace->HasFlag(0x40)))
            accumFunc.SetExterior(true);
    } else {
        accumFunc.SetExterior(true);
    }
    if (IsOverlappingCellCullingEnabled()) {
        TES* pTES = TES::GetSingleton();
        if (pTES->GetInteriorCell()) {
            accumFunc(*pTES->GetInteriorCell());
        } else {
            OverlappedCellArena overlappingCells;
            TESObjectCELL::GetOverlappedCells(GetMapCamera().GetMinExtent(), GetMapCamera().GetMaxExtent(),
                                              overlappingCells);
            if (NeedsCellSort(overlappingCells)) {
                CellArray nearestOverlappingCells(overlappingCells.QSize());
                AddCellFunctor addFunctor(nearestOverlappingCells);
                BSTObjectArena_ForEach_lambda_74ce9d00(&overlappingCells, &addFunctor);
                CellSortFunc pSort = NearestCellSort;
                ArrayQuickSort(nearestOverlappingCells, pSort);
                for (unsigned int i = 0; i < GetMaxCellCount(); ++i)
                    accumFunc(*nearestOverlappingCells[i]);
            } else {
                overlappingCells.ForEach(accumFunc);
            }
        }
    } else {
        TES::GetSingleton()->ForEachCell(accumFunc);
    }
    BSPortalGraphEntry* pEntry = Main::GetSingleton()->GetCameraPortalGraphEntry();
    if (pEntry && pEntry->GetGraph())
        BSShaderUtil::AccumulateSceneArray(pCamera, pEntry->GetGraph()->AlwaysRenderArray, Culler, false);
    BSShaderUtil::AccumulateScene(pCamera, pWorld->GetAt(9), Culler, false);
    BSShaderUtil::AccumulateScene(pCamera, pWorld->GetAt(8), Culler, false);
    BSGraphics::SetUpdateEnabled(false);
    BSGraphics::GetWorld()->ProcessQueuedLights(&Culler);
    BSGraphics::Renderer::GetSingleton().ResetState();
    int iDepthTarget = GetDepthTarget();
    int iAlbedoTarget = GetAlbedoTarget();
    int iNormalTarget = GetNormalTarget();
    if (IsLocalMap()) {
        BSGraphics::RenderTargetManager::GetSingleton().AcquireDepthStencil(iDepthTarget);
        BSGraphics::RenderTargetManager::GetSingleton().AcquireRenderTarget(iNormalTarget);
    }
    BSGraphics::RenderTargetManager::GetSingleton().AcquireRenderTarget(iAlbedoTarget);
    RenderLocalMapScene(pCamera, GetAccumulator(), iAlbedoTarget, iNormalTarget, iDepthTarget);
    BSGraphics::RenderTargetManager::GetSingleton().SetCurrentRenderTarget(0, 2, BSGraphics::Mode3);
    BSGraphics::RenderTargetManager::GetSingleton().SetCurrentRenderTarget(1, -1, BSGraphics::Mode0);
    BSGraphics::RenderTargetManager::GetSingleton().SetCurrentDepthStencilTarget(1, BSGraphics::Mode3, 0,
                                                                                 false);
    if (DrawFogOfWar()) {
        BSGraphics::RenderTargetManager::GetSingleton().SetCurrentRenderTarget(0, iAlbedoTarget,
                                                                               BSGraphics::Mode0);
        BSGraphics::RenderTargetManager::GetSingleton().SetCurrentDepthStencilTarget(0, BSGraphics::Mode3, 0,
                                                                                     false);
        BSGraphics::Renderer::GetSingleton().SetClearColor(1.0f, 1.0f, 1.0f, 0.0f);
        BSGraphics::Renderer::GetSingleton().ClearColor();
        BSGraphics::Renderer::GetSingleton().Flush();
        SetupFogOfWar();
        GetAccumulator()->ClearActivePasses(false);
        GetAccumulator()->SetRenderMode(0);
        BSShaderUtil::AccumulateScene(GetCamera(), GetOverlay(), Culler, false);
        SetAlphaBlendMode(0);
        BSShaderUtil::RenderScene(pCamera, GetAccumulator(), false);
        SetAlphaBlendMode(3);
    }
    BSGraphics::RenderTargetManager::GetSingleton().SetCurrentDepthStencilTarget(0, BSGraphics::Mode3, 0,
                                                                                 false);
    SetImageSpaceConstants();
    SetDepthTarget(iDepthTarget);
    SetNormalTarget(iNormalTarget);
    unsigned int uiEffect = GetEffectIndex();
    ImageSpaceManager::GetSingleton()->GetEffect(uiEffect)->SetActive(false);
    ImageSpaceManager_RenderEffect_ImageSpaceEffectEnum(ImageSpaceManager::GetSingleton(), uiEffect, iAlbedoTarget, GetRenderTarget(),
                  &GetImageSpaceParam());
    if (IsLocalMap()) {
        BSGraphics::RenderTargetManager::GetSingleton().ReleaseDepthStencil(iDepthTarget);
        BSGraphics::RenderTargetManager::GetSingleton().ReleaseRenderTarget(iNormalTarget);
    }
    BSGraphics::RenderTargetManager::GetSingleton().ReleaseRenderTarget(iAlbedoTarget);
    SetTexture(0);
    BSGraphics::RenderTargetManager::GetSingleton().SetCurrentRenderTarget(0, 1, BSGraphics::Mode3);
    NiTexture* pResult = 0;
    if (aSaveToTexture) {
        pResult = NiTexture::CreateEmpty(BSFixedString("LocalMap"), false, false);
        pResult->SetRendererTexture(BSGraphics::RenderTargetManager::GetSingleton().SaveRenderTargetToTexture(
            0x13, false, false, BSGraphics::DefaultUsage));
    }
    BSScaleformManager::GetSingleton()->GetRenderer()->SetCurrentRenderTarget();
    SetCameraData(pOldCamera);
    pWorld->SetDisableLightUpdate(bOldLightUpdate);
    BSGraphics::SetPassIndex(0);
    SetMapParams(savedParams.x, savedParams.y, savedParams.z);
    BSGraphics::SetMapEnabled(bOldMapEnabled);
    BSGraphics::SetParamW(fSavedW);
    BSGraphics::SetPassEnabled(bOldPassEnabled);
    BSGraphics::SetSecondaryPassEnabled(bOldPassEnabled);
    BSGraphics::SetMapMode(bOldMapMode);
    GetAccumulator()->ClearActivePasses(false);
    BSShaderAccumulator_ClearGroupPasses(GetAccumulator(), 5, false);
    BSDistantObjectInstanceRenderer_QInstance().SetEnabled(true);
    return pResult;
}
}   // namespace ns_LocalMapRenderer_Render
#pragma pop_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIREFOBJECTDECREF_SPECIAL_MEMBERS")

// @f4 0x1429b2bd0  shared/misc/LocalMap.cpp:42
namespace ns_init_bCullLocalMap {
// src: PC_PDB_2019 0x1429b2bd0: bCullLocalMap. One definition, two functions: its dynamic initializer 0x1429b2bd0 and its atexit
// destructor 0x142b5aeb0.
SettingT<INISettingCollection> bCullLocalMap("bCullLocalMap:MapMenu", true);
}   // namespace ns_init_bCullLocalMap

// @f4 0x1429b2c70  shared/misc/LocalMap.cpp:41
// src: PC_PDB_2019 0x1429b2c70: fMapLocalHeight_G. One definition, two functions: its dynamic initializer 0x1429b2c70 and its atexit
// destructor 0x142b5aef0.
SettingT<INISettingCollection> fMapLocalHeight_G("fMapLocalHeight:MapMenu", 15000.0f);

// @f4 0x1429b2d40  shared/misc/LocalMap.cpp:43
namespace ns_init_uiCompanionLocalMapMaxCells {
// src: PC_PDB_2019 0x1429b2d40: uiCompanionLocalMapMaxCells. One definition, two functions: its dynamic initializer 0x1429b2d40 and its atexit
// destructor 0x142b5af30.
SettingT<INISettingCollection> uiCompanionLocalMapMaxCells("uiCompanionLocalMapMaxCells:MapMenu", 5u);
}   // namespace ns_init_uiCompanionLocalMapMaxCells

// @f4 0x142b5aeb0
// src: PC_PDB_2019 0x1429b2bd0: bCullLocalMap. One definition, two functions: its dynamic initializer 0x1429b2bd0 and its atexit
// destructor 0x142b5aeb0.
SettingT<INISettingCollection> bCullLocalMap("bCullLocalMap:MapMenu", true);

// @f4 0x142b5aef0
namespace ns_atexit_fMapLocalHeight_G {
// src: PC_PDB_2019 0x1429b2c70: fMapLocalHeight_G. One definition, two functions: its dynamic initializer 0x1429b2c70 and its atexit
// destructor 0x142b5aef0.
SettingT<INISettingCollection> fMapLocalHeight_G("fMapLocalHeight:MapMenu", 15000.0f);
}   // namespace ns_atexit_fMapLocalHeight_G

// @f4 0x142b5af30
// src: PC_PDB_2019 0x1429b2d40: uiCompanionLocalMapMaxCells. One definition, two functions: its dynamic initializer 0x1429b2d40 and its atexit
// destructor 0x142b5af30.
SettingT<INISettingCollection> uiCompanionLocalMapMaxCells("uiCompanionLocalMapMaxCells:MapMenu", 5u);
