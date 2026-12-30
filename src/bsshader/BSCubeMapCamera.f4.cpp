// Functions of bsshader/BSCubeMapCamera in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiRefObject.h"
#include "NiBound.h"
#include "NiPoint3.h"
#include "BSTArray.h"
#include <intrin.h>
#include <math.h>
#include "shared/NiTObjectArray.h"
#include "MemoryManager.h"
#include "NiPointer.h"
#include "shared/NiFrustum.h"
#include "NiAVObject.h"
#include "types/BSCuller.h"

// @f4 0x14288aba0  bsshader/BSCubeMapCamera.cpp:31
namespace ns_BSCubeMapCamera_ctor {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern unsigned int MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(char *, unsigned int *);
extern void *MemoryManager_Allocate(MemoryManager *, size_t, unsigned int, bool);
extern void BSTArrayHeapAllocator_ctor(void *self);
extern void BSTArrayBase_ctor(void *self);
extern unsigned char *NiFrustum_ctor(unsigned char *self, unsigned char value);

inline MemoryManager *getMemoryManager() {
  if (MemoryManager_Instance_uiinitFence != 2)
    MemoryManager_UpdateInitState(reinterpret_cast<char *>(&MemoryManager_Instance_cbuffer), &MemoryManager_Instance_uiinitFence);
  return &MemoryManager_Instance_cbuffer;
}
class NiRefObject {
public:
  virtual ~NiRefObject();
  virtual void DeleteThis();
  long m_uiRefCount;
  void DecRefCount() {
    unsigned count = _InterlockedDecrement(&m_uiRefCount);
    if (!count)
      DeleteThis();
  }
  void IncRefCount() { _InterlockedIncrement(&m_uiRefCount); }
  static void *operator new(size_t size) throw() {
    return MemoryManager_Allocate(getMemoryManager(), size, 0, false);
  }
};
struct NiColorA {
  float r, g, b, a;
  NiColorA() : r(0.0f), g(0.0f), b(0.0f), a(0.0f) {}
};
template <class T, class A> class BSTArray : public A, public BSTArrayBase {
public:
  BSTArray() {
    BSTArrayHeapAllocator_ctor(this);
    BSTArrayBase_ctor(&this->size);
  }
};
enum BATCHRENDERER_CREATION_MODE { BCM_DEFAULT = 0x63 };
class BSShaderAccumulator : public NiRefObject {
public:
  BSShaderAccumulator(BATCHRENDERER_CREATION_MODE aeMode);
  char pad[0x590 - 16];
};
class NiCamera : public NiRefObject {
public:
  NiCamera();
  char pad[0x160 - 16];
  NiFrustum m_kViewFrustum;
  char pad2[0x1a0 - 0x160 - sizeof(NiFrustum)];
  static void *operator new(size_t size) throw() {
    return MemoryManager_Allocate(getMemoryManager(), size, 16, true);
  }
};
class BSCubeMapCamera : public NiCamera {
public:
  BSCubeMapCamera();
  virtual ~BSCubeMapCamera();
  BSTArray<NiPointer<NiAVObject>, BSTArrayHeapAllocator> spCubeMapSceneA;
  NiPointer<BSShaderAccumulator> spAccumulator;
  NiPointer<BSShaderAccumulator> spAccumulatorBackground;
  NiPointer<NiCamera> spCameraBackground;
  NiColorA kSilhouetteColor;
};

// src: PC_PDB_2019 0x14288aba0
BSCubeMapCamera::BSCubeMapCamera() {
  NiFrustum kfrustum;
  NiFrustum_ctor(reinterpret_cast<unsigned char *>(&kfrustum), 0);
  kfrustum.m_bOrtho = false;
  float t = tanf(0.7853982f);
  kfrustum.m_fLeft = -t;
  kfrustum.m_fRight = t;
  kfrustum.m_fTop = t;
  kfrustum.m_fBottom = -t;
  kfrustum.m_fNear = 1.0f;
  kfrustum.m_fFar = 2048.0f;
  m_kViewFrustum = kfrustum;
  spAccumulator = new BSShaderAccumulator(BCM_DEFAULT);
  spAccumulatorBackground = new BSShaderAccumulator(BCM_DEFAULT);
  spCameraBackground = new NiCamera;
}
}   // namespace ns_BSCubeMapCamera_ctor

// @f4 0x14288b290  bsshader/BSCubeMapCamera.cpp:74
namespace ns_BSCubeMapCamera_ClickCubeMap {
// BSTArrayBase's out-of-line members (bound in the shared symbol map).
void BSTArrayBase_ctor(BSTArrayBase* pBase);  // constructor
void BSTArrayBase_dtor(BSTArrayBase* pBase);  // destructor
bool BSTArrayBase_InitialReserve(BSTArrayBase* pBase, const BSTArrayBase::IAllocatorFunctor& kFunctor, uint32_t uiCapacity,
                   uint32_t uiItemSize);  // InitialReserve

// The scrap-heap block of a BSTArray.  src: RTTI (class key)
class ScrapHeap;
class BSScrapArrayAllocator {
public:
    BSScrapArrayAllocator() : pScrapHeap(0), data(0), capacity(0) {}

    void Deallocate();

    ScrapHeap* pScrapHeap;
    void* data;
    uint32_t capacity;
};

template <class T>
class BSTArrayIterator {
public:
    BSTArrayIterator(T* apItem) { pItem[0] = apItem; }

    T& operator*() const { return *pItem[0]; }
    T* operator->() const { return pItem[0]; }
    operator T*() const { return pItem[0]; }
    BSTArrayIterator& operator++()
    {
        ++pItem[0];
        return *this;
    }
    bool operator!=(const BSTArrayIterator& kOther) const { return pItem[0] != kOther.pItem[0]; }

    T* pItem[1];
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    BSTArray(uint32_t auiSize, uint32_t auiCapacity)
    {
        BSTArrayBase_ctor(this);
        BSTArrayAllocatorFunctor<Allocator> kFunctor(this);
        size = 0;
        if (BSTArrayBase_InitialReserve(this, kFunctor, auiCapacity > auiSize ? auiCapacity : auiSize, sizeof(T)) && auiSize) {
            ConstructDefaultItems(0, auiSize);
            size = auiSize;
        }
    }

    ~BSTArray()
    {
        if (Allocator::data) {
            T* pItem = static_cast<T*>(Allocator::data);
            const uint32_t uiSize = size;
            for (uint32_t i = 0; i < uiSize; ++i) {
                pItem->~T();
                ++pItem;
            }

            Allocator::Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor(this);
    }

    typedef BSTArrayIterator<T> iterator;
    iterator begin() { return iterator(!size ? 0 : static_cast<T*>(Allocator::data)); }
    iterator end() { return iterator(size ? static_cast<T*>(Allocator::data) + size : 0); }

private:
    void ConstructDefaultItems(uint32_t auiStart, uint32_t auiCount);
};

class NiNode;
class NiCamera;
class BSShaderAccumulator;
class NiFrustumPlanes;



class NiColorA {
public:
    NiColorA& operator=(const NiColorA& kOther)
    {
        r = kOther.r;
        g = kOther.g;
        b = kOther.b;
        a = kOther.a;
        return *this;
    }

    float r, g, b, a;
};



class NiAVObject : public NiRefObject {
public:
    virtual void GetRTTI();
    virtual void Unk03();
    virtual NiNode* IsNode();  // 20

    char pad10[0xa0 - 0x10];
    NiPoint3 m_kWorldTranslate;  // A0
    char padac[0xb0 - 0xac];
    NiBound m_kWorldBound;       // B0
    char padc0[0x108 - 0xc0];
    unsigned __int64 m_uFlags;   // 108
};

class NiNode : public NiAVObject {
public:
    char pad110[0x120 - 0x110];
    NiTObjectArray<NiPointer<NiAVObject> > m_kChildren;  // 120
};

class NiCamera : public NiAVObject {
public:
    char pad110[0x1a0 - 0x110];
};

class ShadowSceneNode;
class BSShaderAccumulator : public NiRefObject {
public:
    virtual void GetRTTI();
    virtual void Unk03();
    virtual void Unk04();
    virtual void IsSwitchNode();
    virtual void IsFadeNode();
    virtual void IsMultiBoundNode();
    virtual void IsGeometry();
    virtual void IsTriStrips();
    virtual void IsTriShape();
    virtual void IsDynamicTriShape();
    virtual void IsSegmentedTriShape();
    virtual void IsSubIndexTriShape();
    virtual void IsNiGeometry();
    virtual void IsNiTriBasedGeom();
    virtual void IsNiTriShape();
    virtual void IsParticlesGeom();
    virtual void IsParticleSystem();
    virtual void IsLinesGeom();
    virtual void IsLight();
    virtual void IsBhkNiCollisionObject();
    virtual void IsBhkBlendCollisionObject();
    virtual void IsBhkRigidBody();
    virtual void IsBhkLimitedHingeConstraint();
    virtual void IsbhkNPCollisionObject();
    virtual void CreateClone();
    virtual void LoadBinary();
    virtual void LinkObject();
    virtual void RegisterStreamables();
    virtual void SaveBinary();
    virtual void IsEqual();
    virtual void ProcessClone();
    virtual void PostLinkObject();
    virtual void StreamCanSkip();
    virtual void GetStreamableRTTI();
    virtual void GetBlockAllocationSize();
    virtual void GetGroup();
    virtual void SetGroup();
    virtual void IsNiControllerManager();
    virtual void StartAccumulating(NiCamera* pCamera);  // 140

    char pad10[0xb4 - 0x10];
    NiColorA kSilhouetteColor;     // B4
    char padc4[0x558 - 0xc4];
    void* pShadowSceneNode;        // 558
    unsigned int uiRenderMode;     // 560
    char pad564[0x570 - 0x564];
    NiPoint3 kEyePosition;         // 570
};

class BSCullingGroup;

namespace CullingJob {
    struct SubGroup;

    void BeginBatch();
    void AddGroupToBatch(BSCullingGroup* pGroup, bool bArg1, bool bArg2, BSShaderAccumulator* pAccumulator,
                         const NiCamera* pCamera, const NiFrustumPlanes* pPlanes);
}

bool CullingJob_QBatchEnabled();  // batched culling enabled
void CullingJob_EndBatch();  // wait for the batch
void CullingJob_WaitBatch();  // wait for the batch's passes


template <class T, class Alloc, unsigned int N>
class BSTObjectArena {
public:
    ~BSTObjectArena();
};

class BSCullingGroup {
public:
    struct CullerArenaAlloc;

    ~BSCullingGroup() { Cleanup(true, true); }

    void Reset();
    void StartAdding(const NiCamera* pCamera);
    void Add(NiAVObject* pObject, const NiBound& kBound, unsigned int uiFlags);
    void Process(bool bArg);
    void AccumulatePasses(BSShaderAccumulator* pAccumulator) const;
    void Cleanup(bool bArg1, bool bArg2);

    char pad000[0x60];
    BSTObjectArena<CullingJob::SubGroup, CullerArenaAlloc, 16> kSubGroups;  // 60
    char pad061[0x98 - 0x61];
    BSTObjectArena<BSCuller, CullerArenaAlloc, 1> kCullers0;  // 98
    char pad099[0xd8 - 0x99];
    BSTObjectArena<BSCuller, CullerArenaAlloc, 1> kCullers1;  // D8
    char pad0d9[0x118 - 0xd9];
    BSTObjectArena<BSCuller, CullerArenaAlloc, 1> kCullers2;  // 118
    char pad119[0x170 - 0x119];
};

namespace BSGraphics {
    enum SetRenderTargetMode {
        SRTM_CLEAR = 0
    };

    class RenderTargetManager {
    public:
        void SetCurrentCubeMapRenderTarget(int iTarget, SetRenderTargetMode eMode, int iView);
        void SetCurrentDepthStencilTarget(int iTarget, SetRenderTargetMode eMode, int iSlice, bool bReadOnly);
        void SetCurrentViewportForceToRenderTargetDimensions();
    };

    // The renderer's cached pipeline state (layout as used here).
    struct RendererShadowState {
        unsigned int uiStateUpdateFlags;  // 00
        char pad04[0xa8 - 0x04];
        unsigned int uiRasterStateCullMode;  // A8
        char padac[0xbc - 0xac];
        unsigned int uiAlphaBlendMode;       // BC
    };

    struct RenderContext {
        char pad0000[0x1b70];
        RendererShadowState kShadowState;
    };
}

extern __declspec(thread) BSGraphics::RenderContext* BSGraphics_pCurContext;  // this thread's render context
extern BSGraphics::RenderContext* BSGraphics_pDefaultContext;                     // the default render context
extern BSGraphics::RenderTargetManager BSGraphics_gRenderTargetManager;                // the render target manager
extern void* BSShaderManager_St;                                          // the scene's shadow scene node

namespace BSGraphics {
    inline RendererShadowState& GetShadowState()
    {
        RenderContext* context = BSGraphics_pCurContext;
        if (context) {
            return context->kShadowState;
        }
        return BSGraphics_pDefaultContext->kShadowState;
    }

    inline void SetRasterStateCullMode(unsigned int uiMode)
    {
        RendererShadowState& kState = GetShadowState();
        if (kState.uiRasterStateCullMode != uiMode) {
            kState.uiStateUpdateFlags |= 4;
            kState.uiRasterStateCullMode = uiMode;
        }
    }

    inline void SetAlphaBlendMode(unsigned int uiMode)
    {
        RendererShadowState& kState = GetShadowState();
        if (kState.uiAlphaBlendMode != uiMode) {
            kState.uiStateUpdateFlags |= 8;
            kState.uiAlphaBlendMode = uiMode;
        }
    }
}

class BSShaderUtil {
public:
    static void RenderScene(NiCamera* pCamera, BSShaderAccumulator* pAccumulator, bool bArg);
};

class BSCubeMapCamera : public NiCamera {
public:
    enum etFace { FACE_COUNT = 6 };
    enum etFaceEnableFlags { FACE_ALL = 0x3f };

    void SetupTransformation(etFace eFace);

protected:
    void ClickCubeMap(etFaceEnableFlags aeFaceEnableFlags, bool abSilhouette, bool abClearScene, bool abLODOnly);

public:
    BSTArray<NiPointer<NiAVObject>, BSTArrayHeapAllocator> spCubeMapSceneA;  // 1A0
    NiPointer<BSShaderAccumulator> spAccumulator;    // 1B8
    NiPointer<BSShaderAccumulator> spAccumulatorBackground;  // 1C0
    NiPointer<NiCamera> spCameraBackground;          // 1C8
    NiColorA kSilhouetteColor;                       // 1D0
};

// src: PC_PDB_2019 0x14288b290
void BSCubeMapCamera::ClickCubeMap(etFaceEnableFlags aeFaceEnableFlags, bool abSilhouette, bool abClearScene,
                                   bool abLODOnly)
{
    BSTArray<BSCullingGroup, BSScrapArrayAllocator> cgA(spCubeMapSceneA.size, spCubeMapSceneA.size);
    bool bBatched = CullingJob_QBatchEnabled();

    unsigned int uiMask = 1;
    for (unsigned int uiFace = 0; uiFace < FACE_COUNT; ++uiFace, uiMask += uiMask) {
        if (!(aeFaceEnableFlags & uiMask))
            continue;

        BSGraphics_gRenderTargetManager.SetCurrentCubeMapRenderTarget(0, BSGraphics::SRTM_CLEAR, uiFace);
        BSGraphics_gRenderTargetManager.SetCurrentDepthStencilTarget(7, BSGraphics::SRTM_CLEAR, 0, false);
        BSGraphics::SetRasterStateCullMode(3);
        BSGraphics_gRenderTargetManager.SetCurrentViewportForceToRenderTargetDimensions();
        SetupTransformation(static_cast<etFace>(uiFace));
        if (!spCubeMapSceneA.size)
            continue;

        spAccumulator->StartAccumulating(this);
        spAccumulator->pShadowSceneNode = BSShaderManager_St;
        if (abSilhouette) {
            spAccumulator->uiRenderMode = 0x17;
            spAccumulator->kSilhouetteColor = kSilhouetteColor;
        } else if (abLODOnly) {
            spAccumulator->uiRenderMode = 0x15;
        } else {
            spAccumulator->uiRenderMode = 0;
        }
        spAccumulator->kEyePosition = m_kWorldTranslate;

        if (bBatched)
            CullingJob::BeginBatch();

        BSTArray<BSCullingGroup, BSScrapArrayAllocator>::iterator cgIter = cgA.begin();
        for (NiPointer<NiAVObject>& spObj : spCubeMapSceneA) {
            NiPointer<NiAVObject>* pIter = &spObj;
            cgIter->Reset();
            cgIter->StartAdding(this);
            NiNode* pNode = (*pIter)->IsNode();
            if (pNode) {
                for (unsigned int i = 0; i < pNode->m_kChildren.m_usSize; ++i) {
                    NiAVObject* pChild = pNode->m_kChildren.m_pBase[i];
                    if (pChild && !(pChild->m_uFlags & 1))
                        cgIter->Add(pChild, pChild->m_kWorldBound, 0);
                }
            } else {
                cgIter->Add(*pIter, (*pIter)->m_kWorldBound, 0);
            }

            if (bBatched) {
                CullingJob::AddGroupToBatch(cgIter, false, false, spAccumulator, 0, 0);
            } else {
                cgIter->Process(false);
                cgIter->AccumulatePasses(spAccumulator);
            }
            ++cgIter;
        }

        if (bBatched) {
            CullingJob_EndBatch();
            CullingJob_WaitBatch();
        }
        BSGraphics::SetAlphaBlendMode(2);
        BSShaderUtil::RenderScene(this, spAccumulator, false);
        BSGraphics::SetAlphaBlendMode(1);
    }

    if (abClearScene && spCubeMapSceneA.data) {
        NiPointer<NiAVObject>* pItem = static_cast<NiPointer<NiAVObject>*>(spCubeMapSceneA.data);
        const uint32_t uiSize = spCubeMapSceneA.size;
        if (uiSize) {
            uint64_t uiCount = uiSize;
            do {
                pItem->~NiPointer<NiAVObject>();
                ++pItem;
            } while (--uiCount);
        }
        spCubeMapSceneA.size = 0;
    }
}
}   // namespace ns_BSCubeMapCamera_ClickCubeMap
