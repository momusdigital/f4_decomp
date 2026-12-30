// Functions of bsshader/BSBatchRenderer in the original source (src: PDB 1.10.155).
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "BSScrapArray.h"
#include <new>
#include "MemoryManager.h"
#include "NiPoint3.h"
#include "types/BSRenderPass.h"

// @f4 0x14287f4e0  bsshader/BSBatchRenderer.cpp:528
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_BSBatchRenderer_RenderBatchesInOrder {
// The shared header's own switch: it declares the allocator functor's virtual destructor and const members, which
// the game's code uses (the functor built for the insertion).
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS

// src: PC_PDB_2019 0x14287f4e0 (function name, parameter names)
// src: PDB 1.10.155 (class, member, method, parameter and enumerator names, bases, layouts, virtual slots and
//      template arguments of the stand-in types; template parameter names are ours)

class BSShaderMaterial;
class BSRenderPass;

// src: PDB 1.10.155 (base, members, the primary vtable and its slots, the size 0x118)
class BSShader
{
public:
    virtual ~BSShader();
    virtual void DeleteThis();
    virtual bool SetupTechnique(unsigned int) = 0;
    virtual void RestoreTechnique(unsigned int) = 0;
    virtual void SetupMaterial(const BSShaderMaterial*);
    virtual void RestoreMaterial(const BSShaderMaterial*);
    virtual void SetupMaterialSecondary(const BSShaderMaterial*);
    virtual void SetupGeometry(BSRenderPass*) = 0;
    virtual void RestoreGeometry(void*);
    virtual void GetTechniqueName(unsigned int, char*, unsigned int);
    virtual void RecreateRendererData();
    virtual void ReloadShaders(bool);
    virtual unsigned int GetBonesVertexConstant() const;

    unsigned char unknown008[0x110];
};

// src: PDB 1.10.155 (the array over the shared BSTArray.h base types: the constructor, the destructor, QSize,
//      operator[], InitialReserve, InsertUninitialized and Insert with their parameters); the inline
//      members with their bodies as the template defines them
template <class T, class TAllocator>
class BSTArray : protected TAllocator, public BSTArrayBase
{
public:
    BSTArray(unsigned int auiInitialCapacity)
    {
        InitialReserve(BSTArrayAllocatorFunctor<TAllocator>(this), auiInitialCapacity, sizeof(T));
    }

    ~BSTArray()
    {
        if (data)
        {
            TAllocator::Deallocate();
            size = 0;
        }
    }

    unsigned int QSize() const { return size; }

    T& operator[](unsigned int aiIndex) { return static_cast<T*>(data)[aiIndex]; }
    const T& operator[](unsigned int aiIndex) const { return data[aiIndex]; }

    bool Insert(unsigned int aiIndex, const T& aValue)
    {
        if (!InsertUninitialized(BSTArrayAllocatorFunctor<TAllocator>(this), data, capacity, aiIndex, sizeof(T)))
            return false;
        new (static_cast<T*>(data) + aiIndex) T(aValue);
        return true;
    }
};

// src: PDB 1.10.155 (the base, size 0x20)
template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator>
{
public:
    BSScrapArray(unsigned int auiInitialCapacity) : BSTArray<T, BSScrapArrayAllocator>(auiInitialCapacity) {}
};

// src: PDB 1.10.155 (members at their offsets, the size 0x58)
class BSRenderPass
{
public:
    char* pCommandBuffer;
    BSShader* pShader;
    unsigned char unknown010[0x28];
    BSRenderPass* pNext;
    BSRenderPass* pPassGroupNext;
    unsigned char unknown048[0x10];
};

namespace BSGraphics
{
    // src: PDB 1.10.155 (members, the size 0x25d0)
    class Renderer
    {
    public:
        // BSGraphics::Renderer::PopDebugMarker (src: PDB 1.10.155), which the shared map does not name at its address.
        void PopDebugMarker();

        bool bSkipNextPresent;
        unsigned char unknown001[0x7];
        void (*ResetRenderTargets)();
        unsigned char unknown010[0x25b8];
    };

    // src: PDB 1.10.155 (the renderer object)
    extern Renderer gRenderer;
}

// src: PDB 1.10.155 (enum BATCHRENDERER_CREATION_MODE)
enum BATCHRENDERER_CREATION_MODE
{
    BRCM_NORMAL = 0x63
};

// BSBatchRenderer::pLastShader (src: PDB 1.10.155 static member; the shared map does not name its address)
extern BSShader* BSBatchRenderer_pLastShader;
// BSBatchRenderer::uiLastPass (src: PDB 1.10.155 static member; the shared map does not name its address)
extern unsigned int BSBatchRenderer_uiLastPass;
// BSBatchRenderer::bPIXEventStarted (src: PDB 1.10.155 static member; the shared map does not name its address)
extern bool BSBatchRenderer_bPIXEventStarted;
// BSBatchRenderer::pLastMaterial (src: PDB 1.10.155 static member; the shared map does not name its address)
extern const BSShaderMaterial* BSBatchRenderer_pLastMaterial;

// src: PDB 1.10.155 (class, the nested pass group, members at their offsets, the statics, the size 0x480, the
//      primary vtable)
class BSBatchRenderer
{
public:
    // src: PDB 1.10.155 (members at their offsets, the size 0x10)
    class PassGroup
    {
    public:
        BSRenderPass* pPassHead;
        unsigned int uiPassEnum;
        unsigned short usNextPassGroup;
        unsigned short usCommandBufferPasses;
    };

    class GeometryGroup;
    struct CommandBufferPassesData;
    struct CommandBufferPassesDataEntry;
    struct SimpleListCache;

    BSBatchRenderer(BATCHRENDERER_CREATION_MODE);
    virtual ~BSBatchRenderer();

    void RenderBatchesInOrder(int aiShader, bool abAlphaPass);
    static bool RenderPassImmediately(BSRenderPass* apRenderpass, unsigned int uicurrentPass, bool abAlphaPass);
    static void RenderPassImmediatelySameTechnique(BSRenderPass* apRenderpass, bool abAlphaPass);

    static const unsigned int usNextPassGroupNullC = 0xffff;
    static bool bRegisterCommandBuffers;
    static SimpleListCache CacheInfo;
    static int iGroupingAlphas;
    static bool bAlphaGroupZPrePass;
    static GeometryGroup* pCurrentAlphaGroup;
    static const unsigned int uiGroupingAlphasGroupMax;

    BSTArray<PassGroup, BSTArrayHeapAllocator> RenderPassA[13];
    unsigned char unknown140[0x1a0];
    unsigned int kActivePassIndexListA[13][2];
    unsigned int uiCurrentFirstPass;
    unsigned int uiCurrentLastPass;
    bool bAutoClearPasses;
    unsigned char unknown351[0x480 - 0x351];
};

void BSBatchRenderer::RenderBatchesInOrder(int aiShader, bool abAlphaPass)
{
    unsigned int uiPassCount = RenderPassA[aiShader].size; // Q14: the pass count, kept for the bytes (650 B with it, 650 B without but the two allocator table pointers swap registers; the PDB lists no such local)
    bool bAutoClear = bAutoClearPasses; // Q14: the auto-clear flag, kept for the bytes (650 B with it, 646 B without; the PDB lists no such local)
    BSScrapArray<unsigned int> orderA(uiPassCount);

    for (unsigned int uiPassGroupIndex = kActivePassIndexListA[aiShader][0]; uiPassGroupIndex != usNextPassGroupNullC; uiPassGroupIndex = RenderPassA[aiShader][uiPassGroupIndex].usNextPassGroup)
    {
        unsigned int uiPassEnum = RenderPassA[aiShader][uiPassGroupIndex].uiPassEnum;
        unsigned int uiInsertIndex = 0;
        if (orderA.size)
        {
            for (unsigned int* pOrder = &orderA[0]; uiInsertIndex < orderA.size; ++uiInsertIndex, ++pOrder)
            {
                if (RenderPassA[aiShader][*pOrder].uiPassEnum > uiPassEnum)
                    break;
            }
        }
        orderA.Insert(uiInsertIndex, uiPassGroupIndex);
    }

    for (unsigned int uiOrderIndex = 0; uiOrderIndex < orderA.size; ++uiOrderIndex)
    {
        unsigned int uiPassGroupIndex = orderA[uiOrderIndex]; // Q14: the ordered group index, kept for the bytes (650 B with it, 660 B without; the PDB lists no such local)
        BSRenderPass* pRenderPass = RenderPassA[aiShader][uiPassGroupIndex].pPassHead;
        if (pRenderPass)
        {
            if (RenderPassImmediately(pRenderPass, RenderPassA[aiShader][uiPassGroupIndex].uiPassEnum, abAlphaPass))
            {
                for (BSRenderPass* pNextPass = pRenderPass->pPassGroupNext; pNextPass; pNextPass = pNextPass->pPassGroupNext)
                    RenderPassImmediatelySameTechnique(pNextPass, abAlphaPass);
            }
            if (BSBatchRenderer_pLastShader)
                BSBatchRenderer_pLastShader->RestoreTechnique(BSBatchRenderer_uiLastPass);
            if (BSBatchRenderer_bPIXEventStarted)
                BSGraphics::gRenderer.PopDebugMarker();
            BSBatchRenderer_pLastShader = 0;
            BSBatchRenderer_uiLastPass = 0;
            BSBatchRenderer_pLastMaterial = 0;
        }
        if (bAutoClear)
            RenderPassA[aiShader][uiPassGroupIndex].pPassHead = 0;
    }

    if (bAutoClear)
        kActivePassIndexListA[(unsigned int)aiShader][0] = kActivePassIndexListA[(unsigned int)aiShader][1] = usNextPassGroupNullC;
}
}   // namespace ns_BSBatchRenderer_RenderBatchesInOrder
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x14287fc70  bsshader/BSBatchRenderer.cpp:866
namespace ns_BSBatchRenderer_RenderPassImmediately_Standard {
// src: PC_PDB_2019 0x14287fc70

class NiAlphaProperty;
class BSShaderProperty;
class BSRenderPass;

class BSShader
{
public:
    virtual void v00() = 0;
    virtual void DeleteThis() = 0;
    virtual void SetupTechnique() = 0;
    virtual void RestoreTechnique() = 0;
    virtual void SetupMaterial() = 0;
    virtual void RestoreMaterial() = 0;
    virtual void SetupMaterialSecondary() = 0;
    virtual void preDraw(BSRenderPass* pass) = 0;
    virtual void postDraw(BSRenderPass* pass) = 0;

    void SetupGeometryAlphaBlending(NiAlphaProperty const* alpha, BSShaderProperty* prop);
};

class BSRenderPass
{
public:
    void* pCommandBuffer;
    BSShader* pShader;
    BSShaderProperty* pShaderProperty;

    NiAlphaProperty* GetAlphaProperty() const;
};

class BSBatchRenderer
{
public:
    static void Draw(BSRenderPass* pass);
    static void RenderPassImmediately_Standard(BSRenderPass* pass, bool alphaPass);
};

extern "C" void* BSSkyShader_pInstance;
extern "C" __declspec(thread) unsigned int etMemContextS;


struct TlsGuard {
    unsigned int saved;
    TlsGuard() { saved = etMemContextS; etMemContextS = 0x18; }
    ~TlsGuard() { etMemContextS = saved; }
};

void BSBatchRenderer::RenderPassImmediately_Standard(BSRenderPass* apRenderPass, bool abAlphaPass)
{
    TlsGuard guard;
    BSShader* pShader = apRenderPass->pShader;
    if (pShader != BSSkyShader_pInstance && abAlphaPass)
    {
        NiAlphaProperty* alpha = apRenderPass->GetAlphaProperty();
        pShader->SetupGeometryAlphaBlending(alpha, apRenderPass->pShaderProperty);
    }
    pShader->preDraw(apRenderPass);
    Draw(apRenderPass);
    pShader->postDraw(apRenderPass);
}
}   // namespace ns_BSBatchRenderer_RenderPassImmediately_Standard

// @f4 0x1428805c0  bsshader/BSBatchRenderer.cpp:1483
namespace ns_BSBatchRenderer_GeometryGroup_RegisterPass {
// src: PC_PDB_2019 0x1428805c0

extern "C" __declspec(thread) int etMemContextS;
extern "C" char MemoryManager_Instance_cbuffer[];          // the memory manager's storage
extern "C" unsigned int MemoryManager_Instance_uiinitFence;    // its initialisation state
extern "C" void MemoryManager_UpdateInitState(char* apManager, unsigned int* apState);   // MemoryManager::UpdateInitState

struct MemoryContextScope
{
    MemoryContextScope(int aiContext) : iOld(etMemContextS) { etMemContextS = aiContext; }
    ~MemoryContextScope() { etMemContextS = iOld; }
    int iOld;
};


class BSBatchRenderer
{
public:
    enum GEOMETRY_GROUP_ENUM
    {
        GEOMETRY_GROUP_NONE = -1
    };

    explicit BSBatchRenderer(unsigned int auiInitialSize);
    void RegisterPassGeometryGroup(BSRenderPass* apPass, GEOMETRY_GROUP_ENUM aeGroup, bool abAppendPass);

    void* operator new(size_t auiSize)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer)->Allocate(auiSize, 0, false);
    }
    void operator delete(void* apMem);

    class GeometryGroup;

    char pad000[0x350];
    bool bAutoClearPasses;   // +0x350
    char pad351[0x480 - 0x351];
};

struct PersistentPassList
{
    void Add(BSRenderPass* apPass)
    {
        if (!pHead) {
            pHead = apPass;
            pTail = apPass;
        }
        else {
            pTail->pPassGroupNext = apPass;
            pTail = apPass;
        }
        apPass->pPassGroupNext = 0;
    }
    void AddHead(BSRenderPass* apPass)
    {
        BSRenderPass* pOldHead = pHead;
        if (!pOldHead)
            pTail = apPass;
        apPass->pPassGroupNext = pOldHead;
        pHead = apPass;
    }

    BSRenderPass* pHead;
    BSRenderPass* pTail;
};

class BSBatchRenderer::GeometryGroup
{
public:
    void RegisterPass(BSRenderPass* apRenderPass, bool abAddToFront, bool abAutoClearPasses);

    BSBatchRenderer* pBatchRenderer;   // +0x00
    PersistentPassList PassList;       // +0x08
    float fDepth;                      // +0x18
    unsigned int uiCount;              // +0x1c
    unsigned char ucFlags;             // +0x20
    unsigned char ucGroup;             // +0x21
};

void BSBatchRenderer::GeometryGroup::RegisterPass(BSRenderPass* apRenderPass, bool abAddToFront, bool abAutoClearPasses)
{
    MemoryContextScope kScope(0x1e);
    if ((ucFlags & 1) > 0) {
        if (abAddToFront)
            PassList.AddHead(apRenderPass);
        else
            PassList.Add(apRenderPass);
    }
    else {
        if (!pBatchRenderer)
            pBatchRenderer = new BSBatchRenderer(100);
        pBatchRenderer->bAutoClearPasses = abAutoClearPasses;
        pBatchRenderer->RegisterPassGeometryGroup(apRenderPass, GEOMETRY_GROUP_NONE, false);
    }
    ++uiCount;
}
}   // namespace ns_BSBatchRenderer_GeometryGroup_RegisterPass

// @f4 0x142881150  bsshader/BSBatchRenderer.cpp:1635
namespace ns_BSBatchRenderer_StartGroupingAlphas {
extern void BSBatchRenderer_GeometryGroup_ClearPasses(void* self, int aiShader);

extern __declspec(thread) unsigned etMemContextS;
extern __declspec(thread) int BSBatchRenderer_iGroupingAlphas;
extern __declspec(thread) void* BSBatchRenderer_pCurrentAlphaGroup;
extern __declspec(thread) bool BSBatchRenderer_bAlphaGroupZPrePass;

struct RenderHeapScope {
    unsigned previous;
    RenderHeapScope() : previous(etMemContextS) { etMemContextS = 30; }
    ~RenderHeapScope() { etMemContextS = previous; }
};

class NiBound {
public:
    NiPoint3 kCenter;
    float fRadius;
};

class NiCamera {
public:
    char cameraData[0x70];
    NiPoint3 kWorldDirection;
};

static __forceinline float Dot(const NiPoint3& a, const NiPoint3& b)
{
    return a.y * b.y + a.x * b.x + a.z * b.z;
}

class BSBatchRenderer {
public:
    struct GeometryGroup {
        void* pRenderer;
        void* pHead;
        void* pTail;
        float fDepth;
        unsigned int uiPassCount;
        unsigned char ucFlags;
        unsigned char ucGroup;
        unsigned char ucPad[6];

        void ClearPasses(int aiShader) { BSBatchRenderer_GeometryGroup_ClearPasses(this, aiShader); }
    };

    void StartGroupingAlphas(const NiBound& aBound, bool abZPrePass, const NiCamera* apCamera, bool abGetSortByClosestPoint);

    char renderData[0x418];
    unsigned int uiGroupingAlphasGroupCount;
    char pad41C[4];
    GeometryGroup* pGroupingAlphasGroup;
};

// src: PC_PDB_2019 0x142881150
void BSBatchRenderer::StartGroupingAlphas(const NiBound& aBound, bool abZPrePass, const NiCamera* apCamera, bool abGetSortByClosestPoint)
{
    RenderHeapScope heap;
    if (BSBatchRenderer_iGroupingAlphas == 0 && apCamera) {
        unsigned int uiCount = uiGroupingAlphasGroupCount;
        if (uiCount < 0x1ff) {
            unsigned int uiNext = uiCount + 1;
            uiGroupingAlphasGroupCount = uiNext;
            uiCount = uiNext < 0x1ff ? uiNext : 0x1ff;
        }
        GeometryGroup* pGroup = &pGroupingAlphasGroup[uiCount - 1];
        pGroup->ClearPasses(13);
        unsigned int uiZ = abZPrePass;
        NiPoint3 kDir = apCamera->kWorldDirection;
        float fDepth = Dot(aBound.kCenter, kDir);
        pGroup->fDepth = abGetSortByClosestPoint ? fDepth - aBound.fRadius : fDepth;
        if (!uiZ)
            pGroup->ucFlags |= 1;
        else
            pGroup->ucFlags &= 0xfe;
        BSBatchRenderer_pCurrentAlphaGroup = pGroup;
        BSBatchRenderer_bAlphaGroupZPrePass = abZPrePass;
    }
    if (apCamera)
        ++BSBatchRenderer_iGroupingAlphas;
}
}   // namespace ns_BSBatchRenderer_StartGroupingAlphas

// @f4 0x142881290  bsshader/BSBatchRenderer.cpp:1663
// Thread-local state: the current memory context, and the alpha grouping state of the batch renderer.
extern __declspec(thread) int etMemContextS;
extern __declspec(thread) int BSBatchRenderer_iGroupingAlphas;
extern __declspec(thread) bool BSBatchRenderer_bAlphaGroupZPrePass;

class BSBatchRenderer {
public:
    class GeometryGroup;

    virtual ~BSBatchRenderer();
    void StopGroupingAlphas();

    uint8_t renderPassData[0x408];
    GeometryGroup* pAlphaGroup;
    unsigned int uiGroupingAlphasGroupCount;
};

extern __declspec(thread) BSBatchRenderer::GeometryGroup* BSBatchRenderer_pCurrentAlphaGroup;

namespace BSMTAManager {
bool GetHasAlphaGroup(BSBatchRenderer::GeometryGroup* group);
}

// Switches the thread's memory context for the lifetime of the object.
struct MemoryContextTracker {
    explicit MemoryContextTracker(int context) : savedContext(etMemContextS) { etMemContextS = context; }
    ~MemoryContextTracker() { etMemContextS = savedContext; }

    int savedContext;
};

// Ends a run of grouped alpha geometry on this thread.  src: PC_PDB_2019 0x142881290
void BSBatchRenderer::StopGroupingAlphas()
{
    MemoryContextTracker tracker(0x1e);
    if (BSBatchRenderer_iGroupingAlphas == 1) {
        if (!BSMTAManager::GetHasAlphaGroup(BSBatchRenderer_pCurrentAlphaGroup))
            --uiGroupingAlphasGroupCount;
        BSBatchRenderer_pCurrentAlphaGroup = 0;
        BSBatchRenderer_bAlphaGroupZPrePass = false;
    }
    int count = BSBatchRenderer_iGroupingAlphas - 1;
    BSBatchRenderer_iGroupingAlphas = count < 0 ? 0 : count;
}
