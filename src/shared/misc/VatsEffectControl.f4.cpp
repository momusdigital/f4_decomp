// Functions of shared/misc/VatsEffectControl in the original source (src: PDB 1.10.155).
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiRefObject.h"
#include "Setting.h"
#include <intrin.h>
#include <new>
#include "BSSpinLock.h"
#include "BSTArray.h"
#include "MemoryManager.h"
#include "BSScrapArray.h"
#include "shared/BSTArrayConstIterator.h"
#include "shared/BSTArrayIteratorBase.h"
#include "NiPointer.h"
#include "NiAVObject.h"
#include "shared/BSTArrayIterator.h"
#include "shared/BSTScatterTableDefaultKVStorage.h"
#include "shared/BSTScatterTableEntry.h"
#include "shared/BSTScatterTableHeapAllocator.h"
#include "types/NiCamera.h"
#include "types/NiAccumulator.h"
#include "types/ShadowSceneNode.h"
#include "types/BSCullingProcess.h"
#include "types/NiVisibleArray.h"
#include "enums/BSGraphics.h"
#include "types/BSShaderManager.h"
#include "types/BSShaderProperty.h"

// @f4 0x1401e8040  shared/misc/VatsEffectControl.cpp:834
namespace ns_VatsEffectControl_InitSDM {
extern char MemoryManager_Instance_cbuffer[];       // cbuffer
extern unsigned int MemoryManager_Instance_uiinitFence; // uiinitFence

class MemoryManager
{
public:
    static MemoryManager& GetSingleton()
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return *reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
    }
    void* Allocate(size_t size, unsigned int alignment, bool aligned);
protected:
    static void UpdateInitState(char* storage, unsigned int* state);
};

// Scope guard name inferred from its use.
class MemoryContextScope
{
public:
    MemoryContextScope(uint32_t context) : previous(etMemContextS) { etMemContextS = context; }
    ~MemoryContextScope() { etMemContextS = previous; }

private:
    uint32_t previous;
};


enum BATCHRENDERER_CREATION_MODE
{
    BATCHRENDERER_CREATION_MODE_UNKNOWN
};

class BSShaderAccumulator : public NiRefObject
{
public:
    explicit BSShaderAccumulator(BATCHRENDERER_CREATION_MODE aeMode);

    static void* operator new(size_t size) throw()
    {
        return MemoryManager::GetSingleton().Allocate(size, 0, false);
    }

    // Layout not known: neutral scalars up to the real size (0x590, from the allocation).
    uint64_t uiUnknown10, uiUnknown18, uiUnknown20, uiUnknown28;
    uint64_t uiUnknown30, uiUnknown38, uiUnknown40, uiUnknown48;
    uint64_t uiUnknown50, uiUnknown58, uiUnknown60, uiUnknown68;
    uint64_t uiUnknown70, uiUnknown78, uiUnknown80, uiUnknown88;
    uint64_t uiUnknown90, uiUnknown98, uiUnknownA0, uiUnknownA8;
    uint64_t uiUnknownB0, uiUnknownB8;
    uint32_t uiUnknownC0;   // meaning unknown
    bool bUnknownC4;        // meaning unknown
    uint8_t ucUnknownC5;    // meaning unknown
    uint16_t usUnknownC6;   // meaning unknown
    uint64_t uiUnknownC8, uiUnknownD0, uiUnknownD8, uiUnknownE0;
    uint64_t uiUnknownE8, uiUnknownF0, uiUnknownF8, uiUnknown100;
    uint64_t uiUnknown108, uiUnknown110, uiUnknown118, uiUnknown120;
    uint64_t uiUnknown128, uiUnknown130, uiUnknown138, uiUnknown140;
    uint64_t uiUnknown148, uiUnknown150, uiUnknown158, uiUnknown160;
    uint64_t uiUnknown168, uiUnknown170, uiUnknown178, uiUnknown180;
    uint64_t uiUnknown188, uiUnknown190, uiUnknown198, uiUnknown1A0;
    uint64_t uiUnknown1A8, uiUnknown1B0, uiUnknown1B8, uiUnknown1C0;
    uint64_t uiUnknown1C8, uiUnknown1D0, uiUnknown1D8, uiUnknown1E0;
    uint64_t uiUnknown1E8, uiUnknown1F0, uiUnknown1F8, uiUnknown200;
    uint64_t uiUnknown208, uiUnknown210, uiUnknown218, uiUnknown220;
    uint64_t uiUnknown228, uiUnknown230, uiUnknown238, uiUnknown240;
    uint64_t uiUnknown248, uiUnknown250, uiUnknown258, uiUnknown260;
    uint64_t uiUnknown268, uiUnknown270, uiUnknown278, uiUnknown280;
    uint64_t uiUnknown288, uiUnknown290, uiUnknown298, uiUnknown2A0;
    uint64_t uiUnknown2A8, uiUnknown2B0, uiUnknown2B8, uiUnknown2C0;
    uint64_t uiUnknown2C8, uiUnknown2D0, uiUnknown2D8, uiUnknown2E0;
    uint64_t uiUnknown2E8, uiUnknown2F0, uiUnknown2F8, uiUnknown300;
    uint64_t uiUnknown308, uiUnknown310, uiUnknown318, uiUnknown320;
    uint64_t uiUnknown328, uiUnknown330, uiUnknown338, uiUnknown340;
    uint64_t uiUnknown348, uiUnknown350, uiUnknown358, uiUnknown360;
    uint64_t uiUnknown368, uiUnknown370, uiUnknown378, uiUnknown380;
    uint64_t uiUnknown388, uiUnknown390, uiUnknown398, uiUnknown3A0;
    uint64_t uiUnknown3A8, uiUnknown3B0, uiUnknown3B8, uiUnknown3C0;
    uint64_t uiUnknown3C8, uiUnknown3D0, uiUnknown3D8, uiUnknown3E0;
    uint64_t uiUnknown3E8, uiUnknown3F0, uiUnknown3F8, uiUnknown400;
    uint64_t uiUnknown408, uiUnknown410;
    bool bUnknown418;       // meaning unknown
    uint8_t ucUnknown419;   // meaning unknown
    uint16_t usUnknown41A;  // meaning unknown
    uint32_t uiUnknown41C;  // meaning unknown
    uint64_t uiUnknown420, uiUnknown428, uiUnknown430, uiUnknown438;
    uint64_t uiUnknown440, uiUnknown448, uiUnknown450, uiUnknown458;
    uint64_t uiUnknown460, uiUnknown468, uiUnknown470, uiUnknown478;
    uint64_t uiUnknown480, uiUnknown488, uiUnknown490, uiUnknown498;
    uint64_t uiUnknown4A0, uiUnknown4A8, uiUnknown4B0, uiUnknown4B8;
    uint64_t uiUnknown4C0, uiUnknown4C8, uiUnknown4D0, uiUnknown4D8;
    uint64_t uiUnknown4E0, uiUnknown4E8, uiUnknown4F0, uiUnknown4F8;
    uint64_t uiUnknown500, uiUnknown508, uiUnknown510, uiUnknown518;
    uint64_t uiUnknown520, uiUnknown528, uiUnknown530, uiUnknown538;
    uint64_t uiUnknown540, uiUnknown548, uiUnknown550, uiUnknown558;
    uint64_t uiUnknown560, uiUnknown568, uiUnknown570, uiUnknown578;
    uint64_t uiUnknown580, uiUnknown588;
};


extern NiPointer<BSShaderAccumulator> spAccumulator; // spAccumulator

class VatsEffectControl
{
public:
    static void InitSDM();
};

// src: PC_PDB_2019 0x1401e8040
void VatsEffectControl::InitSDM()
{
    MemoryContextScope kContext(0x57);
    BSShaderAccumulator* pNew = new BSShaderAccumulator(static_cast<BATCHRENDERER_CREATION_MODE>(0x63));
    spAccumulator = pNew;
    spAccumulator->bUnknownC4 = false;
    spAccumulator->bUnknown418 = false;
}
}   // namespace ns_VatsEffectControl_InitSDM

// @f4 0x1401e84e0  shared/misc/VatsEffectControl.cpp:361
namespace ns_VatsEffectControl_AddOcclusionQuery {
class VatsEffectTarget {
public:
    volatile long refCount;
};

struct BSTSmartPointerIntrusiveRefCount;

template <class T, class RefManager>
class BSTSmartPointer {
public:
    BSTSmartPointer(const BSTSmartPointer& a_other) : ptr(a_other.ptr)
    {
        if (a_other.ptr) {
            _InterlockedIncrement(&a_other.ptr->refCount);
        }
    }
    void* operator new(size_t, void* a_where) { return a_where; }
    void operator delete(void*, void*) {}

    T* ptr;
};

typedef BSTSmartPointer<VatsEffectTarget, BSTSmartPointerIntrusiveRefCount> VatsEffectTargetPtr;

class VatsEffectControl {
public:
    static void AddOcclusionQuery(const VatsEffectTargetPtr& aspTarget);
};

extern BSSpinLock TargetArrayLock;
extern BSTArrayHeapAllocator VatsEffectControl_OcclusionQueryTargets;
extern BSTArrayBase VatsEffectControl_OcclusionQueryTargets_iSize;

// src: PC_PDB_2019 0x1401e84e0
// Appends the target (with a new reference) to the global occlusion-query list under its lock, when it is set.
void VatsEffectControl::AddOcclusionQuery(const VatsEffectTargetPtr& aspTarget)
{
    BSAutoLock<BSSpinLock> guard(TargetArrayLock);
    if (aspTarget.ptr) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&VatsEffectControl_OcclusionQueryTargets);
        const uint32_t index = VatsEffectControl_OcclusionQueryTargets_iSize.AddUninitialized(functor, VatsEffectControl_OcclusionQueryTargets.capacity, 8);
        if (index != 0xffffffff) {
            new (static_cast<VatsEffectTargetPtr*>(VatsEffectControl_OcclusionQueryTargets.data) + index) VatsEffectTargetPtr(aspTarget);
        }
    }
}
}   // namespace ns_VatsEffectControl_AddOcclusionQuery

// @f4 0x1401e87f0  shared/misc/VatsEffectControl.cpp:595
namespace ns_VatsEffectControl_RenderQueriesAndMask {
class NiAccumulator {
};



class BSGeometry : public NiAVObject {
public:
    unsigned int UpdateShaderProperty();
};

class BSShaderAccumulator : public NiAccumulator {
public:
    char pad000[0x558];
    ShadowSceneNode *pActiveShadowSceneNode;
    unsigned eRenderMode;
};

class BSCullingProcess {
public:
    BSCullingProcess(NiVisibleArray *apVisibleSet);
    virtual ~BSCullingProcess();

    char pad008[0x1a0 - 8];
};

namespace BSGraphics {
class OcclusionQuery;
struct RenderTargetManager;
struct Renderer;
}

extern MemoryManager MemoryManager_Instance_cbuffer;
extern unsigned MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(char *apInstanceBuffer, unsigned int *apuiInitFence);

template <class T>
class NiPointer {
public:
    operator T *() const { return pObject; }
    T *operator->() const { return pObject; }
    T *pObject;
};

template <class T, unsigned N>
class BSTSmallArray {
public:
    T *GetData() { return (uiCapacity & 0x80000000) ? reinterpret_cast<T *>(aLocal) : pHeap; }
    T &operator[](unsigned auiIndex) { return GetData()[auiIndex]; }
    unsigned size() const { return uiSize; }

    unsigned uiCapacity;
    union {
        T *pHeap;
        char aLocal[N * sizeof(void *)];
    };
    unsigned uiSize;
};

class VatsEffectTarget {
public:
    ~VatsEffectTarget();

    void DecRef() {
        if (_InterlockedDecrement(&refCount) == 0) {
            this->~VatsEffectTarget();
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(reinterpret_cast<char *>(&MemoryManager_Instance_cbuffer), &MemoryManager_Instance_uiinitFence);
            MemoryManager_Instance_cbuffer.Deallocate(this, false);
        }
    }

    volatile long refCount;
    BSTSmallArray<NiPointer<BSGeometry>, 4> Geometry;
    char pad038[0x88 - 0x38];
    BSGraphics::OcclusionQuery *pQueries[2];
    unsigned uiQueryResults[2];
    bool bHighlighted;
};

struct BSTSmartPointerIntrusiveRefCount;

template <class T, class Policy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    ~BSTSmartPointer() {
        if (ptr)
            ptr->DecRef();
    }
    T *get() const { return ptr; }
    T *operator->() const { return ptr; }
    operator T *() const { return ptr; }

    T *ptr;
};

template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    struct iterator : public BSTArrayIteratorBase {
        iterator(T *apItem) : pItem(apItem) {}
        T &operator*() const { return *pItem; }
        iterator &operator++() {
            ++pItem;
            return *this;
        }
        bool operator!=(const iterator &arOther) const { return pItem != arOther.pItem; }
        T *pItem;
    };

    T *GetData() { return static_cast<T *>(data); }
    T &operator[](unsigned auiIndex) { return GetData()[auiIndex]; }
    iterator begin() {
        T *item = GetData();
        if (!size)
            item = 0;
        return iterator(item);
    }
    iterator end() {
        T *item = 0;
        if (size)
            item = GetData() + size;
        return iterator(item);
    }

    void Clear() {
        T *items = GetData();
        if (items) {
            unsigned count = size;
            for (unsigned i = 0; i < count; ++i)
                items[i].~T();
            size = 0;
        }
    }
};

typedef BSTArray<BSTSmartPointer<VatsEffectTarget> > TargetArray;

struct RenderState {
    void SetDepthMode(unsigned aeMode) {
        if (eDepthMode != aeMode) {
            uiDirty |= 4;
            eDepthMode = aeMode;
        }
    }
    void SetStencilMode(unsigned aeMode, unsigned auiRef) {
        if (eStencilMode != aeMode || uiStencilRef != auiRef) {
            uiDirty |= 4;
            eStencilMode = aeMode;
            uiStencilRef = auiRef;
        }
    }
    void SetCullMode(unsigned aeMode) {
        if (eCullMode != aeMode) {
            uiDirty |= 8;
            eCullMode = aeMode;
        }
    }

    unsigned uiDirty;
    char pad004[0xa8 - 4];
    unsigned eDepthMode;
    unsigned eStencilMode;
    unsigned pad0b0;
    unsigned uiStencilRef;
    char pad0b8[0xc0 - 0xb8];
    unsigned eCullMode;
};

struct RenderContext {
    char pad0000[0x1b70];
    RenderState state;
};

struct FinishedQueryPredicate {
};

extern void BSGraphics_RenderTargetManager_AcquireDepthStencil(BSGraphics::RenderTargetManager *self, int aDepthTarget);
extern void BSGraphics_RenderTargetManager_ReleaseDepthStencil(BSGraphics::RenderTargetManager *self, int aDepthTarget);
extern void BSGraphics_RenderTargetManager_SetCurrentRenderTarget(BSGraphics::RenderTargetManager *self, int aIndex, int aRenderTarget, int aMode);
extern void BSGraphics_RenderTargetManager_SetCurrentViewportDefault(BSGraphics::RenderTargetManager *self);
extern void BSGraphics_RenderTargetManager_SetCurrentDepthStencilTarget(BSGraphics::RenderTargetManager *self, int aDepthStencilTarget, int aMode, int aSlice, bool abUseHTILE);
extern unsigned int BSGraphics_Renderer_GetOcclusionQueryResults(BSGraphics::Renderer *self, BSGraphics::OcclusionQuery *apQuery, bool abWait, bool abFlush);
extern void BSGraphics_Renderer_DestroyOcclusionQuery(BSGraphics::Renderer *self, BSGraphics::OcclusionQuery *apQuery);
extern void BSGraphics_Renderer_BeginOcclusionQuery(BSGraphics::Renderer *self, BSGraphics::OcclusionQuery *apQuery);
extern void BSGraphics_Renderer_EndOcclusionQuery(BSGraphics::Renderer *self, BSGraphics::OcclusionQuery *apQuery);
extern void BSGraphics_Renderer_SetClearColor(BSGraphics::Renderer *self, float r, float g, float b, float a);
extern void BSCullingProcess_SetAccumulator(BSCullingProcess *self, NiAccumulator *apAccumulator);
extern bool BSShaderProperty_SetFlagRecurse(NiAVObject *apObject, int aeFlag, bool abEnable, bool abLightingShaderOnly, int aDontSetFlag);
extern unsigned int VatsEffectControl_EnableVatsSegments(VatsEffectTarget &arTarget, NiAVObject &arCurrentObject);
extern unsigned int VatsEffectControl_RestoreOriginalSegments(VatsEffectTarget &arTarget);
extern void AccumulateVatsTarget(NiCamera *apCamera, VatsEffectTarget &arTarget, BSCullingProcess &arCuller);
extern void BSShaderUtil_RenderScene(NiCamera *apCamera, BSShaderAccumulator *apAccumulator, bool abAddTemporalAAJitter);
extern bool BSTArray_AppendTo_VatsEffectTarget(const TargetArray *self, TargetArray &arDestArray);
extern void BSTArray_ConditionalRemove_VatsEffectTarget(TargetArray *self, const FinishedQueryPredicate &aFunctor, bool abRemoveFast);
extern void BSShaderManager_SetRenderMode(unsigned int auiRenderMode);
extern void VatsEffectControl_RenderMask(NiCamera *apCamera);

extern BSGraphics::RenderTargetManager BSGraphics_gRenderTargetManager;
extern BSGraphics::Renderer BSGraphics_gRenderer;
extern BSSpinLock TargetArrayLock;
extern NiPointer<NiCamera> spCustomCamera;
extern NiPointer<BSShaderAccumulator> spAccumulator;
extern TargetArray VatsEffectControl_OcclusionQueryTargets;
extern TargetArray VatsEffectControl_RenderedOcclusionTargets;
extern ShadowSceneNode *BSShaderManager_St;
extern __declspec(thread) RenderContext *BSGraphics_pCurContext;
extern RenderContext *BSGraphics_pDefaultContext;

static __forceinline RenderState &CurrentRenderState() {
    return BSGraphics_pCurContext ? BSGraphics_pCurContext->state : BSGraphics_pDefaultContext->state;
}

static __forceinline void SetVatsFlags(VatsEffectTarget &arTarget) {
    for (unsigned i = 0; i < arTarget.Geometry.size(); ++i) {
        NiPointer<BSGeometry> &spGeometry = arTarget.Geometry[i];
        if (spGeometry) {
            BSShaderProperty_SetFlagRecurse(spGeometry, BSShaderProperty::BSSP_FLAG_VATS_TARGET, true, false, BSShaderProperty::BSSP_FLAG_COUNT);
            BSShaderProperty_SetFlagRecurse(spGeometry, BSShaderProperty::BSSP_FLAG_VATS_TARGET_DRAW_ALL, !arTarget.bHighlighted, false, BSShaderProperty::BSSP_FLAG_COUNT);
            spGeometry->UpdateShaderProperty();
            VatsEffectControl_EnableVatsSegments(arTarget, *spGeometry);
        }
    }
}

static __forceinline void ClearVatsFlags(VatsEffectTarget &arTarget) {
    for (unsigned i = 0; i < arTarget.Geometry.size(); ++i) {
        NiPointer<BSGeometry> &spGeometry = arTarget.Geometry[i];
        if (spGeometry) {
            BSShaderProperty_SetFlagRecurse(spGeometry, BSShaderProperty::BSSP_FLAG_VATS_TARGET, false, false, BSShaderProperty::BSSP_FLAG_COUNT);
            BSShaderProperty_SetFlagRecurse(spGeometry, BSShaderProperty::BSSP_FLAG_VATS_TARGET_DRAW_ALL, false, false, BSShaderProperty::BSSP_FLAG_COUNT);
            spGeometry->UpdateShaderProperty();
            VatsEffectControl_RestoreOriginalSegments(arTarget);
        }
    }
}

static __forceinline void RenderQuery(NiCamera *apCamera, VatsEffectTarget &arTarget, BSCullingProcess &arCuller, BSGraphics::OcclusionQuery *apQuery) {
    SetVatsFlags(arTarget);
    AccumulateVatsTarget(apCamera, arTarget, arCuller);
    BSShaderUtil_RenderScene(apCamera, spAccumulator, true);
    CurrentRenderState().SetDepthMode(1);
    AccumulateVatsTarget(apCamera, arTarget, arCuller);
    BSGraphics_Renderer_BeginOcclusionQuery(&BSGraphics_gRenderer, apQuery);
    BSShaderUtil_RenderScene(apCamera, spAccumulator, true);
    BSGraphics_Renderer_EndOcclusionQuery(&BSGraphics_gRenderer, apQuery);
    ClearVatsFlags(arTarget);
}

class VatsEffectControl {
public:
    static void RenderQueriesAndMask(NiCamera *apCamera);
};

// src: PC_PDB_2019 0x1401e87f0
void VatsEffectControl::RenderQueriesAndMask(NiCamera *apCamera) {
    BSGraphics_RenderTargetManager_AcquireDepthStencil(&BSGraphics_gRenderTargetManager, 4);
    BSAutoLock<BSSpinLock> lock(TargetArrayLock);
    NiCamera *pCamera = spCustomCamera ? spCustomCamera : apCamera;
    CurrentRenderState().SetStencilMode(0, 0xff);

    for (BSTSmartPointer<VatsEffectTarget> &spTarget : VatsEffectControl_RenderedOcclusionTargets) {
        VatsEffectTarget *target = spTarget;
        for (unsigned i = 0; i < 2; ++i) {
            if (target->pQueries[i])
                target->uiQueryResults[i] = BSGraphics_Renderer_GetOcclusionQueryResults(&BSGraphics_gRenderer, target->pQueries[i], false, false);
            if (target->uiQueryResults[i] < 0xffffffff) {
                BSGraphics_Renderer_DestroyOcclusionQuery(&BSGraphics_gRenderer, target->pQueries[i]);
                target->pQueries[i] = 0;
            }
        }
    }
    FinishedQueryPredicate finished;
    BSTArray_ConditionalRemove_VatsEffectTarget(&VatsEffectControl_RenderedOcclusionTargets, finished, true);

    if (VatsEffectControl_OcclusionQueryTargets.size > 0) {
        BSGraphics_Renderer_SetClearColor(&BSGraphics_gRenderer, 0.0f, 0.0f, 0.0f, 1.0f);
        BSGraphics_RenderTargetManager_SetCurrentRenderTarget(&BSGraphics_gRenderTargetManager, 0, 0xf, ::BSGraphics::SRTM_NO_CLEAR);
        BSGraphics_RenderTargetManager_SetCurrentViewportDefault(&BSGraphics_gRenderTargetManager);
        spAccumulator->eRenderMode = BSShaderManager::BSSM_RENDER_VATS_QUERY;
        spAccumulator->pActiveShadowSceneNode = BSShaderManager_St;

        bool bDepthSet = false;
        for (unsigned i = 0; i < VatsEffectControl_OcclusionQueryTargets.size; ++i) {
            VatsEffectTarget *target = VatsEffectControl_OcclusionQueryTargets[i];
            BSGraphics::OcclusionQuery *query = target->pQueries[1];
            if (query) {
                if (!bDepthSet) {
                    BSGraphics_RenderTargetManager_SetCurrentDepthStencilTarget(&BSGraphics_gRenderTargetManager, 1, ::BSGraphics::SRTM_NO_CLEAR, 0, false);
                    bDepthSet = true;
                }
                BSCullingProcess culler(0);
                BSCullingProcess_SetAccumulator(&culler, spAccumulator);
                CurrentRenderState().SetCullMode(1);
                CurrentRenderState().SetDepthMode(3);
                RenderQuery(pCamera, *target, culler, query);
                CurrentRenderState().SetCullMode(0);
                BSCullingProcess_SetAccumulator(&culler, 0);
            }
        }

        for (unsigned i = 0; i < VatsEffectControl_OcclusionQueryTargets.size; ++i) {
            VatsEffectTarget *target = VatsEffectControl_OcclusionQueryTargets[i];
            BSGraphics::OcclusionQuery *query = target->pQueries[0];
            if (query) {
                BSGraphics_RenderTargetManager_SetCurrentDepthStencilTarget(&BSGraphics_gRenderTargetManager, 4, ::BSGraphics::SRTM_CLEAR, 0, false);
                BSCullingProcess culler(0);
                BSCullingProcess_SetAccumulator(&culler, spAccumulator);
                CurrentRenderState().SetDepthMode(3);
                RenderQuery(pCamera, *target, culler, query);
                CurrentRenderState().SetDepthMode(3);
                BSCullingProcess_SetAccumulator(&culler, 0);
            }
        }

        BSTArray_AppendTo_VatsEffectTarget(&VatsEffectControl_OcclusionQueryTargets, VatsEffectControl_RenderedOcclusionTargets);
        VatsEffectControl_OcclusionQueryTargets.Clear();
        BSShaderManager_SetRenderMode(0);
    }

    VatsEffectControl_RenderMask(apCamera);
    BSGraphics_RenderTargetManager_ReleaseDepthStencil(&BSGraphics_gRenderTargetManager, 4);
}
}   // namespace ns_VatsEffectControl_RenderQueriesAndMask

// @f4 0x1401e9080  shared/misc/VatsEffectControl.cpp:737
namespace ns_VatsEffectControl_RenderMask {
// src: PC_PDB_2019 0x1401e9080
class BSShaderAccumulator {
public:
    char pad000[0x558];
    void* pShadowSceneNode;    // 558
    uint32_t uiRenderMode;     // 560
};
struct BSGeometry {
    uint32_t UpdateShaderProperty();
};
class VatsEffectTarget {
public:
    void* pOwner;          // 00
    uint32_t capFlags;     // 08
    uint32_t pad0c;        // 0C
    void* data;            // 10
    char inlineStore[0x18];
    uint32_t count;        // 30
};

struct TargetArray {
    typedef BSTArrayIterator<VatsEffectTarget*> iterator;
    iterator begin() { return iterator(!base.size ? 0 : (VatsEffectTarget**)alloc.data); }
    iterator end() { return iterator(!base.size ? 0 : (VatsEffectTarget**)alloc.data + base.size); }
    template <class F>
    int ForEach(F& func)
    {
        for (iterator it = begin(), itEnd = end(); it != itEnd; ++it) {
            if (func(*it) != 1)
                return 0;
        }
        return 1;
    }
    BSTArrayHeapAllocator alloc;
    BSTArrayBase base;
};
namespace BSGraphics {
enum SetRenderTargetMode { SRM_Zero = 0, SRM_Three = 3, SRM_Fifteen = 15 };
struct RenderTargetManager {
    void SetCurrentRenderTarget(int, int, SetRenderTargetMode);
    void AcquireDepthStencil(int);
    void SetCurrentDepthStencilTarget(int, SetRenderTargetMode, int, bool);
    void SetCurrentViewportDefault();
    void ReleaseDepthStencil(int);
};
struct Renderer {
    void SetClearColor(float, float, float, float);
    void ClearColor();
    void Flush();
};
struct RenderState {
    uint32_t dirty;
    char pad0[0xa4];
    uint32_t f_a8;
    uint32_t f_ac;
    uint32_t pad1;
    uint32_t f_b4;
    char pad2[8];
    uint32_t f_c0;
};
struct GlobalContext {
    char pad[0x1b70];
    RenderState state;
};
}
struct BSShaderManager { static void SetRenderMode(unsigned int); };
struct BSShaderUtil { static void RenderScene(NiCamera*, BSShaderAccumulator*, bool); };
struct BSShaderProperty {
    enum EShaderPropertyFlag { Flag34 = 0x34, Flag3b = 0x3b, Flag40 = 0x40 };
    static bool SetFlagRecurse(NiAVObject*, EShaderPropertyFlag, bool, bool, EShaderPropertyFlag);
};
class BSCullingProcess {
public:
    BSCullingProcess(NiVisibleArray*);
    virtual ~BSCullingProcess();
    void SetAccumulator(NiAccumulator*);
    char body[0x1a0 - 8];
};
class VatsEffectControl {
    static uint32_t RestoreOriginalSegments(VatsEffectTarget&);
public:
    static void RenderDebugMask(NiCamera*);
    static void RenderMask(NiCamera*);
};
extern BSSpinLock TargetArrayLock;
extern NiCamera* spCustomCamera;
extern BSShaderAccumulator* spAccumulator;
extern BSGraphics::GlobalContext* BSGraphics_pDefaultContext;
extern BSGraphics::RenderTargetManager BSGraphics_gRenderTargetManager;
extern BSGraphics::Renderer BSGraphics_gRenderer;
extern bool VatsEffectControl_bEffectEnabled;
extern bool VatsEffectControl_bDebugModeEnabled;
extern bool VatsEffectControl_bAlwaysRenderMask;
extern bool VatsEffectControl_bDepthTestMask;
extern bool ClearMaskRequested;
extern TargetArray VatsEffectControl_Targets;
extern TargetArray VatsEffectControl_EffectOccluders;
extern void* BSShaderManager_St;
extern __declspec(thread) BSGraphics::GlobalContext* BSGraphics_pCurContext;
extern int VatsEffectControl_lambda_ea9a6ab5_operator_call(void*, VatsEffectTarget**);
extern int VatsEffectControl_lambda_e2eb1bd2_operator_call(void*, VatsEffectTarget**);
extern void AccumulateSceneWithoutSkinnedDecals(NiCamera*, VatsEffectTarget*, BSCullingProcess*);
struct Lambda1 {
    int operator()(VatsEffectTarget*& apTarget) const { return VatsEffectControl_lambda_ea9a6ab5_operator_call((void*)this, &apTarget); }
    NiCamera** camera;
    BSCullingProcess* culling;
};
struct Lambda2 {
    int operator()(VatsEffectTarget*& apTarget) const { return VatsEffectControl_lambda_e2eb1bd2_operator_call((void*)this, &apTarget); }
    NiCamera** camera;
    BSCullingProcess* culling;
};
inline BSGraphics::RenderState* GetState()
{
    return BSGraphics_pCurContext ? &BSGraphics_pCurContext->state : &BSGraphics_pDefaultContext->state;
}

void VatsEffectControl::RenderMask(NiCamera* apCamera)
{
    TargetArrayLock.Lock();
    NiCamera* pcamera;
    if (spCustomCamera)
        pcamera = spCustomCamera;
    else
        pcamera = apCamera;
    BSGraphics::RenderState* rs = GetState();
    if (rs->f_ac != 0 || rs->f_b4 != 0xff) {
        rs->dirty |= 4;
        rs->f_ac = 0;
        rs->f_b4 = 0xff;
    }
    rs = GetState();
    if (rs->f_a8 != 3) {
        rs->dirty |= 4;
        rs->f_a8 = 3;
    }
    if (ClearMaskRequested) {
        BSGraphics_gRenderTargetManager.SetCurrentRenderTarget(0, 15, BSGraphics::SRM_Zero);
        BSGraphics_gRenderer.ClearColor();
        BSGraphics_gRenderer.Flush();
        ClearMaskRequested = false;
    }
    if ((VatsEffectControl_bEffectEnabled || VatsEffectControl_bAlwaysRenderMask) && VatsEffectControl_Targets.base.size > 0) {
        if (!VatsEffectControl_bDebugModeEnabled) {
            BSGraphics_gRenderer.SetClearColor(0.0f, 0.0f, 0.0f, 0.0f);
            BSGraphics_gRenderTargetManager.SetCurrentRenderTarget(0, 15, BSGraphics::SRM_Zero);
            BSGraphics_gRenderTargetManager.AcquireDepthStencil(4);
            if (!VatsEffectControl_bDepthTestMask)
                BSGraphics_gRenderTargetManager.SetCurrentDepthStencilTarget(4, BSGraphics::SRM_Zero, 0, false);
            BSGraphics_gRenderTargetManager.SetCurrentViewportDefault();
            BSGraphics_gRenderer.Flush();
            BSCullingProcess culler(0);
            culler.SetAccumulator((NiAccumulator*)spAccumulator);
            spAccumulator->pShadowSceneNode = BSShaderManager_St;
            BSShaderManager::SetRenderMode(0x23);
            spAccumulator->uiRenderMode = 0x23;
            rs = GetState();
            if (rs->f_c0 != 1) {
                rs->dirty |= 8;
                rs->f_c0 = 1;
            }
            Lambda1 la = { &pcamera, &culler };
            VatsEffectControl_Targets.ForEach(la);
            for (uint32_t i = 0; i < VatsEffectControl_EffectOccluders.base.size; ++i)
                AccumulateSceneWithoutSkinnedDecals(pcamera, ((VatsEffectTarget**)VatsEffectControl_EffectOccluders.alloc.data)[i], &culler);
            BSShaderUtil::RenderScene(pcamera, spAccumulator, true);
            BSShaderManager::SetRenderMode(0x21);
            spAccumulator->uiRenderMode = 0x21;
            Lambda2 lb = { &pcamera, &culler };
            VatsEffectControl_Targets.ForEach(lb);
            BSShaderUtil::RenderScene(pcamera, spAccumulator, true);
            {
                for (VatsEffectTarget* target : VatsEffectControl_Targets) {
                    for (uint32_t j = 0; j < target->count; ++j) {
                        NiAVObject** objs = (target->capFlags & 0x80000000) ? (NiAVObject**)&target->data : (NiAVObject**)target->data;
                        if (objs[j]) {
                            BSShaderProperty::SetFlagRecurse(objs[j], BSShaderProperty::Flag34, false, false, BSShaderProperty::Flag40);
                            BSShaderProperty::SetFlagRecurse(objs[j], BSShaderProperty::Flag3b, false, false, BSShaderProperty::Flag40);
                            ((BSGeometry*)objs[j])->UpdateShaderProperty();
                            RestoreOriginalSegments(*target);
                        }
                    }
                }
            }
            culler.SetAccumulator(0);
            rs = GetState();
            if (rs->f_c0 != 0) {
                rs->dirty |= 8;
                rs->f_c0 = 0;
            }
            BSGraphics_gRenderTargetManager.ReleaseDepthStencil(4);
            BSGraphics_gRenderTargetManager.SetCurrentDepthStencilTarget(1, BSGraphics::SRM_Three, 0, false);
            BSShaderManager::SetRenderMode(0);
        } else {
            RenderDebugMask(pcamera);
        }
    }
    TargetArrayLock.Unlock();
}
}   // namespace ns_VatsEffectControl_RenderMask

// @f4 0x1401ea820  shared/misc/VatsEffectControl.cpp:564
namespace ns_VatsEffectControl_lambda_f4b82b16_operator_call {
class BSShaderAccumulator;
class VatsEffectTarget;

namespace BSStringPool {
class Entry;
}

class BSFixedString {
public:
    BSFixedString();
    ~BSFixedString();

    BSStringPool::Entry* pData;
};

extern "C" {
extern uint8_t BSTScatterTableKernel_deadbeef_uint_BSFixedString;
extern BSFixedString BSGeometrySegmentFlagData_SegmentBoneDisabledC;
extern BSFixedString BSGeometrySegmentFlagData_SegmentBoneDefaultC;
extern BSShaderAccumulator* spAccumulator;

void AccumulateVatsTarget(NiCamera* apCamera, VatsEffectTarget& arTarget, BSCullingProcess& arCulling);
}


template <class KeyT>
struct BSTScatterTableDefaultHashPolicy {};



template <class KeyT, class ValueT, class StorageT, class HashPolicyT, class AllocatorT, uint32_t MinSize>
struct BSTScatterTableTraits {};

template <class TraitsT>
class BSTScatterTableBase {
public:
    BSTScatterTableBase()
        : uiSize(0)
        , uiFree(0)
        , uiLastFree(0)
        , pSentinel(&BSTScatterTableKernel_deadbeef_uint_BSFixedString)
        , pEntries(NULL) {}

protected:
    ~BSTScatterTableBase();

public:
    uint32_t uiPad00;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    void* pSentinel;
    uint64_t uiAllocPad;
    void* pEntries;
};

template <class KeyT, class ValueT>
struct BSTDefaultScatterTable {
    typedef BSTScatterTableBase<
        BSTScatterTableTraits<
            KeyT,
            ValueT,
            BSTScatterTableDefaultKVStorage,
            BSTScatterTableDefaultHashPolicy<KeyT>,
            BSTScatterTableHeapAllocator<BSTScatterTableEntry<KeyT, ValueT, BSTScatterTableDefaultKVStorage> >,
            8> > Base;
};

template <class KeyT, class ValueT, template <class, class> class TableT>
class BSTHashMap : public TableT<KeyT, ValueT>::Base {
public:
    ~BSTHashMap() {}
};

struct SegmentBoneMapHolder {
    uint64_t uiMapHeader;
    BSTHashMap<unsigned int, BSFixedString, BSTDefaultScatterTable> Table;
};

class BSGeometrySegmentFlagData {
public:
    BSGeometrySegmentFlagData() {}
    BSGeometrySegmentFlagData(const BSGeometrySegmentFlagData& arOther) {
        *this = arOther;
    }

    BSGeometrySegmentFlagData& operator=(const BSGeometrySegmentFlagData& arOther);
    void SetAllSegmentBoneNames(const BSFixedString& arName);
    void SetSegmentBoneName(unsigned int auiKey, const BSFixedString& arName);

    SegmentBoneMapHolder SegmentMap;
    BSFixedString sDefaultBoneName;
};

class BSShaderProperty {
public:
    enum EShaderPropertyFlag {
        kFlag34 = 0x34,
        kFlag3B = 0x3B,
        kFlag40 = 0x40
    };

    static bool SetFlagRecurse(
        NiAVObject* apObject,
        EShaderPropertyFlag aeFlag,
        bool abEnable,
        bool abUnknown,
        EShaderPropertyFlag aeMaskFlag);
};


class BSGeometry : public NiAVObject {
public:
    unsigned int UpdateShaderProperty();
};

class BSShaderUtil {
public:
    static void RenderScene(NiCamera* apCamera, BSShaderAccumulator* apAccumulator, bool abClear);
};

class VatsSegmentRenderFunctor;

class VatsEffectControl {
private:
    friend class VatsSegmentRenderFunctor;
    static unsigned int EnableVatsSegments(VatsEffectTarget& arTarget, NiAVObject& arObject);
    static unsigned int RestoreOriginalSegments(VatsEffectTarget& arTarget);
};

template <class T, uint32_t N>
class BSTSmallArray {
public:
    T& operator[](uint32_t auiIndex) {
        T* pBase = (uiAllocSize & 0x80000000u) != 0 ? aLocal : pHeap;
        return pBase[auiIndex];
    }

    uint32_t uiAllocSize;
    uint32_t uiAllocPad;
    union {
        T* pHeap;
        T aLocal[N];
    };
    uint32_t uiSize;
    uint32_t uiSizePad;
};

class VatsEffectTarget {
public:
    void ResetSegmentVisibility() {
        SegData.SetAllSegmentBoneNames(BSGeometrySegmentFlagData_SegmentBoneDisabledC);
        bUseSegmentVisibility = false;
    }

    void EnableSegment(unsigned int auiSegmentIndex, unsigned int auiSubSegmentIndex) {
        if (!bUseSegmentVisibility) {
            SegData.SetAllSegmentBoneNames(BSGeometrySegmentFlagData_SegmentBoneDisabledC);
        }
        SegData.SetSegmentBoneName(
            ((static_cast<uint32_t>(static_cast<uint8_t>(auiSegmentIndex)) << 8) |
             static_cast<uint8_t>(auiSubSegmentIndex)) << 8,
            BSGeometrySegmentFlagData_SegmentBoneDefaultC);
        bUseSegmentVisibility = true;
    }

    uint64_t uiTargetField00;
    BSTSmallArray<NiAVObject*, 4> Nodes;
    BSGeometrySegmentFlagData SegData;
    uint64_t uiTargetField70;
    uint64_t uiTargetField78;
    uint64_t uiTargetField80;
    uint64_t uiTargetField88;
    uint64_t uiTargetField90;
    uint64_t uiTargetField98;
    bool bUseSegmentVisibility;
};

class VatsSegmentRenderFunctor {
public:
    void operator()(unsigned int auiSegmentIndex, unsigned int auiSubSegmentIndex) const;

    VatsEffectTarget* pTarget;
    NiCamera** ppCamera;
    BSCullingProcess* pCullingProcess;
};

// src: PC_PDB_2019 0x1401ea820
void VatsSegmentRenderFunctor::operator()(unsigned int auiSegmentIndex, unsigned int auiSubSegmentIndex) const {
    BSGeometrySegmentFlagData prevVisData(pTarget->SegData);
    bool bPrevUse = pTarget->bUseSegmentVisibility;

    pTarget->ResetSegmentVisibility();
    pTarget->EnableSegment(auiSegmentIndex, auiSubSegmentIndex);

    VatsEffectTarget* pTgt = pTarget;
    uint32_t uiEnabledCount = 0;
    for (uint32_t i = 0; i < pTgt->Nodes.uiSize; ++i) {
        NiAVObject*& rpObj = pTgt->Nodes[i];
        if (rpObj != NULL) {
            BSShaderProperty::SetFlagRecurse(
                rpObj,
                BSShaderProperty::kFlag34,
                true,
                false,
                BSShaderProperty::kFlag40);
            BSShaderProperty::SetFlagRecurse(
                rpObj,
                BSShaderProperty::kFlag3B,
                !pTgt->bUseSegmentVisibility,
                false,
                BSShaderProperty::kFlag40);
            static_cast<BSGeometry*>(rpObj)->UpdateShaderProperty();
            uiEnabledCount += VatsEffectControl::EnableVatsSegments(*pTgt, *rpObj);
        }
    }

    if (uiEnabledCount != 0) {
        AccumulateVatsTarget(*ppCamera, *pTarget, *pCullingProcess);
        BSShaderUtil::RenderScene(*ppCamera, spAccumulator, true);
    }

    VatsEffectTarget* pTgt2 = pTarget;
    for (uint32_t i = 0; i < pTgt2->Nodes.uiSize; ++i) {
        NiAVObject*& rpObj = pTgt2->Nodes[i];
        if (rpObj != NULL) {
            BSShaderProperty::SetFlagRecurse(
                rpObj,
                BSShaderProperty::kFlag34,
                false,
                false,
                BSShaderProperty::kFlag40);
            BSShaderProperty::SetFlagRecurse(
                rpObj,
                BSShaderProperty::kFlag3B,
                false,
                false,
                BSShaderProperty::kFlag40);
            static_cast<BSGeometry*>(rpObj)->UpdateShaderProperty();
            VatsEffectControl::RestoreOriginalSegments(*pTgt2);
        }
    }

    pTarget->SegData = prevVisData;
    pTarget->bUseSegmentVisibility = bPrevUse;
}
}   // namespace ns_VatsEffectControl_lambda_f4b82b16_operator_call

// @f4 0x1401eb000  bscore/BSTArray.inl:219
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_BSTArray_AppendTo_VatsEffectTarget {
// src: PC_PDB_2019 0x1401eb000
#define BSTARRAY_SPECIAL_MEMBERS

class VatsEffectTarget {
public:
    volatile long iRefCount;
};

struct BSTSmartPointerIntrusiveRefCount {};

template <class T, class RefManager>
class BSTSmartPointer {
public:
    BSTSmartPointer(const BSTSmartPointer& arSource) : pObject(arSource.pObject)
    {
        if (arSource.pObject)
            _InterlockedIncrement(&arSource.pObject->iRefCount);
    }

    T* pObject;
};

typedef BSTSmartPointer<VatsEffectTarget, BSTSmartPointerIntrusiveRefCount> TargetPointer;

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    template <class U, class A>
    bool AppendTo(BSTArray<U, A>& arDestArray) const;

    __forceinline bool Reserve(unsigned int auiCount)
    {
        if (this->capacity < auiCount)
            return SetAllocSize(BSTArrayAllocatorFunctor<Allocator>(this), this->capacity, auiCount, sizeof(T));
        return true;
    }

    __forceinline unsigned int Grow()
    {
        BSTArrayAllocatorFunctor<Allocator> kFunctor(this);
        return AddUninitialized(kFunctor, this->capacity, sizeof(T));
    }

    __forceinline void Add(const T& arValue)
    {
        unsigned int uiIndex = Grow();
        if (uiIndex != 0xffffffff)
            new (static_cast<T*>(this->Allocator::data) + uiIndex) T(arValue);
    }

    __forceinline const T* begin() const
    {
        if (!size)
            return 0;
        return static_cast<const T*>(this->Allocator::data);
    }
    __forceinline const T* end() const
    {
        if (!size)
            return 0;
        return static_cast<const T*>(this->Allocator::data) + size;
    }
};

template <class T, class Allocator>
template <class U, class A>
bool BSTArray<T, Allocator>::AppendTo(BSTArray<U, A>& arDestArray) const
{
    bool bResult = false;
    if (arDestArray.Reserve(size + arDestArray.size)) {
        bResult = true;
        for (BSTArrayConstIterator<T> it = begin(), itEnd = end(); it != itEnd; ++it)
            arDestArray.Add(*it);
    }
    return bResult;
}

template bool BSTArray<TargetPointer, BSTArrayHeapAllocator>::AppendTo<TargetPointer, BSTArrayHeapAllocator>(
    BSTArray<TargetPointer, BSTArrayHeapAllocator>&) const;
}   // namespace ns_BSTArray_AppendTo_VatsEffectTarget
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x1401eb110  bscore/BSTArray.h:614
namespace ns_BSTArray_ConditionalRemove_VatsEffectTarget {
// src: PC_PDB_2019 0x1401eb110

class VatsEffectTarget
{
public:
    volatile long iRefCount;
    uint8_t pad04[0x84];
    void* pActiveEffect;
    void* pSecondaryEffect;
};

extern void VatsEffectTarget_dtor(VatsEffectTarget* apTarget);
extern void BSTArray_Remove_VatsEffectTarget(void* apArray, uint32_t auiIndex, uint32_t auiCount);

namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

struct BSTSmartPointerIntrusiveRefCount
{
    template <class T>
    static void Delete(T* apObject)
    {
        VatsEffectTarget_dtor(apObject);
        MemoryManager::Instance().Deallocate(apObject, false);
    }

    template <class T>
    static void Release(T* apObject)
    {
        if (apObject && _InterlockedDecrement(&apObject->iRefCount) == 0)
        {
            Delete(apObject);
        }
    }
};

template <class T, class RefCount = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    ~BSTSmartPointer()
    {
        RefCount::Release(pObject);
    }

    T* operator->() const
    {
        return pObject;
    }

    T* pObject;
};

typedef BSTSmartPointer<VatsEffectTarget> VatsEffectTargetPtr;

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    class const_iterator
    {
    public:
        const_iterator() : pCurrent(nullptr) {}
        const_iterator(T* apCurrent) : pCurrent(apCurrent) {}
        const_iterator(const const_iterator& arOther) : pCurrent(arOther.pCurrent) {}
        ~const_iterator() {}

        const_iterator& operator=(const const_iterator& arOther)
        {
            pCurrent = arOther.pCurrent;
            return *this;
        }

        const T& operator*() const { return *pCurrent; }
        const_iterator& operator++() { ++pCurrent; return *this; }
        bool operator!=(const const_iterator& arOther) const { return pCurrent != arOther.pCurrent; }

        T* pCurrent;
    };

    class iterator : public const_iterator
    {
    public:
        iterator() : const_iterator(nullptr) {}
        iterator(T* apCurrent) : const_iterator(apCurrent) {}

        T& operator*() const { return *this->pCurrent; }
        iterator& operator++() { ++this->pCurrent; return *this; }
    };

    T* QData() { return static_cast<T*>(this->data); }

    iterator begin()
    {
        if (this->size == 0)
            return iterator(nullptr);
        return iterator(QData());
    }

    iterator end()
    {
        T* pEnd;
        if (!this->size)
            pEnd = nullptr;
        else
            pEnd = QData() + this->size;
        return iterator(pEnd);
    }

    iterator GetIterator(uint32_t auiIndex)
    {
        if (this->size == 0)
            return iterator(nullptr);
        return iterator(QData() + auiIndex);
    }

    void RemoveFast(uint32_t auiIndex, uint32_t auiCount)
    {
        uint32_t uiRemaining = this->size - auiIndex - auiCount;
        uint32_t uiMoveCount = uiRemaining < auiCount ? uiRemaining : auiCount;
        QData()[auiIndex].~T();
        this->MoveItems(this->data, auiIndex, this->size - uiMoveCount, uiMoveCount, sizeof(T));
        this->size -= auiCount;
    }

    iterator Remove(const_iterator aIter)
    {
        uint32_t uiIndex = static_cast<uint32_t>(aIter.pCurrent - QData());
        BSTArray_Remove_VatsEffectTarget(this, uiIndex, 1);
        return GetIterator(uiIndex);
    }

    void ConditionalRemove(const struct VatsTargetCleanupFunctor& aFunctor, bool abRemoveFast);
};

struct VatsTargetCleanupFunctor
{
    bool operator()(const VatsEffectTargetPtr& arTarget) const
    {
        return arTarget->pActiveEffect == nullptr && arTarget->pSecondaryEffect == nullptr;
    }
};

// Removes inactive VATS effect targets from the array, either by swap-with-last or in-order shift.
// src: PC_PDB_2019 0x1401eb110
template <>
void BSTArray<VatsEffectTargetPtr, BSTArrayHeapAllocator>::ConditionalRemove(const VatsTargetCleanupFunctor& aFunctor, bool abRemoveFast)
{
    iterator curr = begin();
    BSContainer::ForEachResult eContinue = BSContainer::kContinue;
    while (eContinue == BSContainer::kContinue && curr != end())
    {
        bool bRemove = aFunctor(*curr);
        if (bRemove)
        {
            if (abRemoveFast)
            {
                uint32_t uiIndex = static_cast<uint32_t>(curr.pCurrent - QData());
                RemoveFast(uiIndex, 1);
                curr = GetIterator(uiIndex);
            }
            else
                curr = Remove(curr);
        }
        else
        {
            ++curr;
        }
    }
}
}   // namespace ns_BSTArray_ConditionalRemove_VatsEffectTarget

// @f4 0x1401eca60  bscore/BSTArray.inl:616
namespace ns_BSTArray_VatsEffectTarget_GeometrySegmentState_BSTArrayHeapAllocator_Add {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// The engine's pooled string handle.  src: f4decomp_symbols.json (BSFixedString copy constructor)
class BSFixedString {
public:
    BSFixedString(const BSFixedString& other);

    const char* data;
};

class Unknown_Entry;
class Unknown_Segment;

// The end-of-chain marker shared by the hash tables.
extern Unknown_Entry BSTScatterTableKernel_deadbeef_uint_BSFixedString;

// The default base bone name.  src: PC_PDB_2019 BSGeometrySegmentFlagData::SegmentBoneDefaultC (static member)
extern const BSFixedString BSGeometrySegmentFlagData_SegmentBoneDisabledC;

// A hash table from segment index to bone name.  src: PC_PDB_2019 BSTHashMap<unsigned int,BSFixedString,BSTDefaultScatterTable>
class Unknown_Map {
public:
    Unknown_Map() : capacity(0), freeCount(0), freeIndex(0), sentinel(&BSTScatterTableKernel_deadbeef_uint_BSFixedString), entries(nullptr) {}

    uint64_t unk00;
    uint32_t unk08;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeIndex;
    Unknown_Entry* sentinel;
    uint64_t unk20;
    Unknown_Entry* entries;
};

// The saved segment flags of a geometry.  src: PC_PDB_2019 BSGeometrySegmentFlagData
class Unknown_FlagData {
public:
    Unknown_FlagData() : baseBoneName(BSGeometrySegmentFlagData_SegmentBoneDisabledC) {}

    Unknown_Map segmentDeltas;
    BSFixedString baseBoneName;
};

// The state of one geometry segment.  src: PC_PDB_2019 VatsEffectTarget::GeometrySegmentState
struct Unknown_State {
    Unknown_State() : geometrySegment(nullptr) {}

    Unknown_Segment* geometrySegment;
    Unknown_FlagData savedSegmentState;
};

// A BSTArray of segment states on the heap allocator.
class Unknown_Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    // Adds a default-constructed state and returns its index.
    // src: PC_PDB_2019 0x1401eca60 (BSTArray<VatsEffectTarget::GeometrySegmentState,BSTArrayHeapAllocator>::Add)
    uint32_t BSTArray_VatsEffectTarget_GeometrySegmentState_BSTArrayHeapAllocator_Add();
};

uint32_t Unknown_Array::BSTArray_VatsEffectTarget_GeometrySegmentState_BSTArrayHeapAllocator_Add()
{
    Unknown_Functor functor;
    functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
    functor.allocator = this;
    uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(Unknown_State));
    functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
    if (index != 0xffffffff) {
        new (static_cast<Unknown_State*>(data) + index) Unknown_State();
    }
    return index;
}
}   // namespace ns_BSTArray_VatsEffectTarget_GeometrySegmentState_BSTArrayHeapAllocator_Add

// @f4 0x1429b8cf0  shared/misc/VatsEffectControl.cpp:43
namespace ns_init_fVatsEffectBurstFadeRate {
// src: PC_PDB_2019 0x1429b8cf0: fVatsEffectBurstFadeRate. One definition, two functions: its dynamic initializer 0x1429b8cf0 and its atexit
// destructor 0x142b5e580.
SettingT<INISettingCollection> fVatsEffectBurstFadeRate("fVatsEffectBurstFadeRate:VATS", 5.0f);
}   // namespace ns_init_fVatsEffectBurstFadeRate

// @f4 0x1429b8dd0  shared/misc/VatsEffectControl.cpp:47
// src: PC_PDB_2019 0x1429b8dd0: fVatsEffectFlickerBrightness. One definition, two functions: its dynamic initializer 0x1429b8dd0 and its atexit
// destructor 0x142b5e600.
SettingT<INISettingCollection> fVatsEffectFlickerBrightness("fVatsEffectFlickerBrightness:VATS", -0.1f);

// @f4 0x1429b8e40  shared/misc/VatsEffectControl.cpp:49
namespace ns_init_fVatsEffectFlickerDelayMax {
// src: PC_PDB_2019 0x1429b8e40: fVatsEffectFlickerDelayMax. One definition, two functions: its dynamic initializer 0x1429b8e40 and its atexit
// destructor 0x142b5e640.
SettingT<INISettingCollection> fVatsEffectFlickerDelayMax("fVatsEffectFlickerDelayMax:VATS", 15.0f);
}   // namespace ns_init_fVatsEffectFlickerDelayMax

// @f4 0x1429b8eb0  shared/misc/VatsEffectControl.cpp:48
// src: PC_PDB_2019 0x1429b8eb0: fVatsEffectFlickerDelayMin. One definition, two functions: its dynamic initializer 0x1429b8eb0 and its atexit
// destructor 0x142b5e680.
SettingT<INISettingCollection> fVatsEffectFlickerDelayMin("fVatsEffectFlickerDelayMin:VATS", 5.0f);

// @f4 0x1429b8f20  shared/misc/VatsEffectControl.cpp:51
namespace ns_init_fVatsEffectFlickerDurationMax {
// src: PC_PDB_2019 0x1429b8f20: fVatsEffectFlickerDurationMax. One definition, two functions: its dynamic initializer 0x1429b8f20 and its atexit
// destructor 0x142b5e6c0.
SettingT<INISettingCollection> fVatsEffectFlickerDurationMax("fVatsEffectFlickerDurationMax:VATS", 0.6f);
}   // namespace ns_init_fVatsEffectFlickerDurationMax

// @f4 0x1429b8f90  shared/misc/VatsEffectControl.cpp:50
// src: PC_PDB_2019 0x1429b8f90: fVatsEffectFlickerDurationMin. One definition, two functions: its dynamic initializer 0x1429b8f90 and its atexit
// destructor 0x142b5e700.
SettingT<INISettingCollection> fVatsEffectFlickerDurationMin("fVatsEffectFlickerDurationMin:VATS", 0.1f);

// @f4 0x1429b9000  shared/misc/VatsEffectControl.cpp:46
namespace ns_init_fVatsEffectFlickerFrequency {
// src: PC_PDB_2019 0x1429b9000: fVatsEffectFlickerFrequency. One definition, two functions: its dynamic initializer 0x1429b9000 and its atexit
// destructor 0x142b5e740.
SettingT<INISettingCollection> fVatsEffectFlickerFrequency("fVatsEffectFlickerFrequency:VATS", 22.0f);
}   // namespace ns_init_fVatsEffectFlickerFrequency

// @f4 0x1429b9070  shared/misc/VatsEffectControl.cpp:44
// src: PC_PDB_2019 0x1429b9070: fVatsEffectPulseIntensity. One definition, two functions: its dynamic initializer 0x1429b9070 and its atexit
// destructor 0x142b5e780.
SettingT<INISettingCollection> fVatsEffectPulseIntensity("fVatsEffectPulseIntensity:VATS", 0.5f);

// @f4 0x1429b90e0  shared/misc/VatsEffectControl.cpp:45
namespace ns_init_fVatsEffectPulseRate {
// src: PC_PDB_2019 0x1429b90e0: fVatsEffectPulseRate. One definition, two functions: its dynamic initializer 0x1429b90e0 and its atexit
// destructor 0x142b5e7c0.
SettingT<INISettingCollection> fVatsEffectPulseRate("fVatsEffectPulseRate:VATS", 0.5f);
}   // namespace ns_init_fVatsEffectPulseRate

// @f4 0x1429b9150  shared/misc/VatsEffectControl.cpp:54
// src: PC_PDB_2019 0x1429b9150: fVatsEffectVerticalScanDelayMax. One definition, two functions: its dynamic initializer 0x1429b9150 and its atexit
// destructor 0x142b5e800.
SettingT<INISettingCollection> fVatsEffectVerticalScanDelayMax("fVatsEffectVerticalScanDelayMax:VATS", 5.0f);

// @f4 0x1429b91c0  shared/misc/VatsEffectControl.cpp:53
namespace ns_init_fVatsEffectVerticalScanDelayMin {
// src: PC_PDB_2019 0x1429b91c0: fVatsEffectVerticalScanDelayMin. One definition, two functions: its dynamic initializer 0x1429b91c0 and its atexit
// destructor 0x142b5e840.
SettingT<INISettingCollection> fVatsEffectVerticalScanDelayMin("fVatsEffectVerticalScanDelayMin:VATS", 1.0f);
}   // namespace ns_init_fVatsEffectVerticalScanDelayMin

// @f4 0x1429b9230  shared/misc/VatsEffectControl.cpp:52
// src: PC_PDB_2019 0x1429b9230: fVatsEffectVerticalScanRate. One definition, two functions: its dynamic initializer 0x1429b9230 and its atexit
// destructor 0x142b5e880.
SettingT<INISettingCollection> fVatsEffectVerticalScanRate("fVatsEffectVerticalScanRate:VATS", 0.5f);

// @f4 0x142b5e580
namespace ns_atexit_fVatsEffectBurstFadeRate {
// src: PC_PDB_2019 0x1429b8cf0: fVatsEffectBurstFadeRate. One definition, two functions: its dynamic initializer 0x1429b8cf0 and its atexit
// destructor 0x142b5e580.
SettingT<INISettingCollection> fVatsEffectBurstFadeRate("fVatsEffectBurstFadeRate:VATS", 5.0f);
}   // namespace ns_atexit_fVatsEffectBurstFadeRate

// @f4 0x142b5e5c0
// src: PC_PDB_2019 0x1429b8d60: fVatsEffectBurstIntensity. One definition, two functions: its dynamic initializer 0x1429b8d60 and its atexit
// destructor 0x142b5e5c0.
SettingT<INISettingCollection> fVatsEffectBurstIntensity("fVatsEffectBurstIntensity:VATS", 1.5f);

// @f4 0x142b5e600
namespace ns_atexit_fVatsEffectFlickerBrightness {
// src: PC_PDB_2019 0x1429b8dd0: fVatsEffectFlickerBrightness. One definition, two functions: its dynamic initializer 0x1429b8dd0 and its atexit
// destructor 0x142b5e600.
SettingT<INISettingCollection> fVatsEffectFlickerBrightness("fVatsEffectFlickerBrightness:VATS", -0.1f);
}   // namespace ns_atexit_fVatsEffectFlickerBrightness

// @f4 0x142b5e640
// src: PC_PDB_2019 0x1429b8e40: fVatsEffectFlickerDelayMax. One definition, two functions: its dynamic initializer 0x1429b8e40 and its atexit
// destructor 0x142b5e640.
SettingT<INISettingCollection> fVatsEffectFlickerDelayMax("fVatsEffectFlickerDelayMax:VATS", 15.0f);

// @f4 0x142b5e680
namespace ns_atexit_fVatsEffectFlickerDelayMin {
// src: PC_PDB_2019 0x1429b8eb0: fVatsEffectFlickerDelayMin. One definition, two functions: its dynamic initializer 0x1429b8eb0 and its atexit
// destructor 0x142b5e680.
SettingT<INISettingCollection> fVatsEffectFlickerDelayMin("fVatsEffectFlickerDelayMin:VATS", 5.0f);
}   // namespace ns_atexit_fVatsEffectFlickerDelayMin

// @f4 0x142b5e6c0
// src: PC_PDB_2019 0x1429b8f20: fVatsEffectFlickerDurationMax. One definition, two functions: its dynamic initializer 0x1429b8f20 and its atexit
// destructor 0x142b5e6c0.
SettingT<INISettingCollection> fVatsEffectFlickerDurationMax("fVatsEffectFlickerDurationMax:VATS", 0.6f);

// @f4 0x142b5e700
namespace ns_atexit_fVatsEffectFlickerDurationMin {
// src: PC_PDB_2019 0x1429b8f90: fVatsEffectFlickerDurationMin. One definition, two functions: its dynamic initializer 0x1429b8f90 and its atexit
// destructor 0x142b5e700.
SettingT<INISettingCollection> fVatsEffectFlickerDurationMin("fVatsEffectFlickerDurationMin:VATS", 0.1f);
}   // namespace ns_atexit_fVatsEffectFlickerDurationMin

// @f4 0x142b5e740
// src: PC_PDB_2019 0x1429b9000: fVatsEffectFlickerFrequency. One definition, two functions: its dynamic initializer 0x1429b9000 and its atexit
// destructor 0x142b5e740.
SettingT<INISettingCollection> fVatsEffectFlickerFrequency("fVatsEffectFlickerFrequency:VATS", 22.0f);

// @f4 0x142b5e780
namespace ns_atexit_fVatsEffectPulseIntensity {
// src: PC_PDB_2019 0x1429b9070: fVatsEffectPulseIntensity. One definition, two functions: its dynamic initializer 0x1429b9070 and its atexit
// destructor 0x142b5e780.
SettingT<INISettingCollection> fVatsEffectPulseIntensity("fVatsEffectPulseIntensity:VATS", 0.5f);
}   // namespace ns_atexit_fVatsEffectPulseIntensity

// @f4 0x142b5e7c0
// src: PC_PDB_2019 0x1429b90e0: fVatsEffectPulseRate. One definition, two functions: its dynamic initializer 0x1429b90e0 and its atexit
// destructor 0x142b5e7c0.
SettingT<INISettingCollection> fVatsEffectPulseRate("fVatsEffectPulseRate:VATS", 0.5f);

// @f4 0x142b5e800
namespace ns_atexit_fVatsEffectVerticalScanDelayMax {
// src: PC_PDB_2019 0x1429b9150: fVatsEffectVerticalScanDelayMax. One definition, two functions: its dynamic initializer 0x1429b9150 and its atexit
// destructor 0x142b5e800.
SettingT<INISettingCollection> fVatsEffectVerticalScanDelayMax("fVatsEffectVerticalScanDelayMax:VATS", 5.0f);
}   // namespace ns_atexit_fVatsEffectVerticalScanDelayMax

// @f4 0x142b5e840
// src: PC_PDB_2019 0x1429b91c0: fVatsEffectVerticalScanDelayMin. One definition, two functions: its dynamic initializer 0x1429b91c0 and its atexit
// destructor 0x142b5e840.
SettingT<INISettingCollection> fVatsEffectVerticalScanDelayMin("fVatsEffectVerticalScanDelayMin:VATS", 1.0f);

// @f4 0x142b5e880
namespace ns_atexit_fVatsEffectVerticalScanRate {
// src: PC_PDB_2019 0x1429b9230: fVatsEffectVerticalScanRate. One definition, two functions: its dynamic initializer 0x1429b9230 and its atexit
// destructor 0x142b5e880.
SettingT<INISettingCollection> fVatsEffectVerticalScanRate("fVatsEffectVerticalScanRate:VATS", 0.5f);
}   // namespace ns_atexit_fVatsEffectVerticalScanRate
