// Functions of bsmenu/win32/BSScaleformRenderer_Win32 in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include <memory>
#include <stdint.h>
#include <intrin.h>
#include <cstdint>
#include <atomic>
#include "BSSpinLock.h"
#include <xmmintrin.h>
#include "shared/BSTArrayIterator.h"
#include "BSTEventSink.h"
#include "BSTEventSource.h"
#include "shared/ObjectSlot.h"
#include "types/ID3D11View.h"
#include "types/SFRendererInitializedEvent.h"

// @f4 0x14204d5b0  bsmenu/win32/BSScaleformRenderer_Win32.cpp:60
namespace ns_BSScaleformRenderer_dtor {
// Forward declarations for callees
void BSScaleformRenderer_ClearRenderTargets(void* thisptr);  // BSScaleformRenderer::ClearRenderTargets // src: PDB 1.10.155
void Scaleform_RefCountImpl_Release(void* pObject);  // Scaleform::RefCountImpl::Release // src: PDB 1.10.155
void BSTEventSource_SFRendererInitializedEvent_dtor(void* thisptr);  // BSTEventSource<SFRendererInitializedEvent>::~BSTEventSource // src: PDB 1.10.155

// Scaleform::Ptr<T> is a thin wrapper around T* with a single pointer-sized member pObject
struct Scaleform_Ptr {
    void* pObject;
};

// BSScaleformRenderer layout from PDB 1.10.155
// Base: BSTEventSource<SFRendererInitializedEvent> (size unknown, ends before 0x58)
struct BSScaleformRenderer {
    char _pad[0x58];           // base class BSTEventSource<SFRendererInitializedEvent>
    Scaleform_Ptr spRenderer;  // offset 0x58 // src: PDB 1.10.155
    Scaleform_Ptr spRenderConfig; // offset 0x60 // src: PDB 1.10.155
    Scaleform_Ptr spTextureManager; // offset 0x68 // src: PDB 1.10.155
};

// BSScaleformRenderer::~BSScaleformRenderer // src: PDB 1.10.155
void __fastcall BSScaleformRenderer_dtor(BSScaleformRenderer* thisptr) {
    BSScaleformRenderer_ClearRenderTargets(thisptr);

    void** pRenderConfig = &thisptr->spRenderConfig.pObject;
    if (*pRenderConfig != nullptr) {
        Scaleform_RefCountImpl_Release(*pRenderConfig);
    }
    *pRenderConfig = nullptr;
    void** pRenderer = &thisptr->spRenderer.pObject;
    if (*pRenderer != nullptr) {
        Scaleform_RefCountImpl_Release(*pRenderer);
    }
    *pRenderer = nullptr;
    void** pTextureManager = &thisptr->spTextureManager.pObject;
    if (*pTextureManager != nullptr) {
        Scaleform_RefCountImpl_Release(*pTextureManager);
    }
    *pTextureManager = nullptr;
    if (*pRenderConfig != nullptr) {
        Scaleform_RefCountImpl_Release(*pRenderConfig);
    }
    if (*pRenderer != nullptr) {
        Scaleform_RefCountImpl_Release(*pRenderer);
    }

    BSTEventSource_SFRendererInitializedEvent_dtor(thisptr);
}
}   // namespace ns_BSScaleformRenderer_dtor

// @f4 0x14204d8e0  bsmenu/win32/BSScaleformRenderer_Win32.cpp:106
namespace ns_BSScaleformRenderer_EndFrame {
// Engine helpers, named by their entry-point addresses.
extern "C" void* Scaleform_Render_Renderer2D_GetContextNotify(void* arg);
extern "C" void* Scaleform_Render_ContextImpl_RenderNotify_EndFrameContextNotify(void* arg);

// An object whose vtable is dispatched through here. The invoked slot is the
// seventh entry (byte offset 0x30).  src: vtable layout at the call site
struct HAL {
    virtual void slot0() {}
    virtual void slot1() {}
    virtual void slot2() {}
    virtual void slot3() {}
    virtual void slot4() {}
    virtual void slot5() {}
    virtual void slot6() {}
};

// Owner object: the two interesting members sit at 0x58 and 0x60.
struct BSScaleformRenderer {
    char pad[0x58];
    void* helperArg;
    HAL* sub;
    void EndFrame();
};

// Runs the two helpers in sequence, then dispatches the sub-object's vtable slot.
void BSScaleformRenderer::EndFrame() {
    Scaleform_Render_ContextImpl_RenderNotify_EndFrameContextNotify(Scaleform_Render_Renderer2D_GetContextNotify(helperArg));
    sub->slot6();
}
}   // namespace ns_BSScaleformRenderer_EndFrame

// @f4 0x14204d910  bsmenu/win32/BSScaleformRenderer_Win32.cpp:114
namespace ns_BSScaleformRenderer_BeginScene {
extern __declspec(thread) char* BSGraphics_pCurContext;

namespace BSGraphics {
    void CheckCurrentThread();
}

extern char* BSGraphics_pDefaultContext;

class RenderTarget {};

class HAL {
public:
    virtual void pad0() = 0;
    virtual void pad1() = 0;
    virtual void pad2() = 0;
    virtual void pad3() = 0;
    virtual void pad4() = 0;
    virtual void pad5() = 0;
    virtual void pad6() = 0;
    virtual void pad7() = 0;
    virtual void pad8() = 0;
    virtual void BeginFrame() = 0;
};


template <class T>
class ScaleformPtr {
public:
    T* ptr;
};

class BSScaleformRenderer : public BSTEventSource<SFRendererInitializedEvent> {
public:
    ScaleformPtr<RenderTarget> spRenderer;       // 0x58
    ScaleformPtr<HAL> spRenderConfig;            // 0x60
    ScaleformPtr<RenderTarget> spTextureManager; // 0x68
    RenderTarget* pRenderTargets[100];           // 0x70
    bool bInitialized;                                    // 0x390

    void BeginScene();
};

struct RenderState {
    uint32_t flags;          // 0x00
    uint8_t  pad0[0xa8];     // 0x04
    uint32_t field_ac;       // 0xac
    uint32_t field_b0;       // 0xb0
    uint32_t field_b4;       // 0xb4
};

// src: PC_PDB_2019 0x14204d910
void BSScaleformRenderer::BeginScene()
{
    BSGraphics::CheckCurrentThread();

    RenderState* st;
    if (BSGraphics_pCurContext)
        st = (RenderState*)(BSGraphics_pCurContext + 0x1b70);
    else
        st = (RenderState*)(BSGraphics_pDefaultContext + 0x1b70);
    if (st->field_ac != 0 || st->field_b4 != 0xff) {
        st->flags |= 4u;
        st->field_ac = 0;
        st->field_b4 = 0xffu;
    }

    spRenderConfig.ptr->BeginFrame();
}
}   // namespace ns_BSScaleformRenderer_BeginScene

// @f4 0x14204d990  bsmenu/win32/BSScaleformRenderer_Win32.cpp:123
namespace ns_BSScaleformRenderer_EndScene {
struct BSScaleformRenderer;
class HAL;

struct BSScaleformRenderer
{
	char pad00[0x60];
	HAL* p60;
    void EndScene();
};

class HAL
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual void V6();
	virtual void V7();
	virtual void V8();
	virtual void V9();
	virtual void V10();
};

extern char BSGraphics_gRenderer[];
void BSGraphics_CheckCurrentThread();
void BSGraphics_Renderer_ResetState(void*);

void BSScaleformRenderer::EndScene()
{
	BSGraphics_CheckCurrentThread();
	p60->V10();
	BSGraphics_Renderer_ResetState(BSGraphics_gRenderer);
}
}   // namespace ns_BSScaleformRenderer_EndScene

// @f4 0x14204da70  bsmenu/win32/BSScaleformRenderer_Win32.cpp:158

namespace BSGraphics
{
	void CheckCurrentThread();

	class RenderTargetManager
	{
	public:
		int QCurrentPlatformRenderTarget() const;
		int QCurrentPlatformDepthStencilTarget() const;
	};

	class Renderer
	{
	public:
		// Renderer::GetScaleformSurfaceType (src: PC_PDB_2019); not in the shared symbol map yet.
		ID3D11View* GetScaleformSurfaceType(unsigned int auiTarget);
		ID3D11View* GetScaleformDepthSurfaceType(unsigned int auiTarget);
	};
}

// The render-target manager and renderer singletons (no symbols yet).
extern BSGraphics::RenderTargetManager BSGraphics_gRenderTargetManager;
extern BSGraphics::Renderer BSGraphics_gRenderer_global;

namespace Scaleform
{
	namespace Render
	{
		class RenderTarget;

		class HAL
		{
		public:
			virtual void Pad00();
			virtual void Pad01();
			virtual void Pad02();
			virtual void Pad03();
			virtual void Pad04();
			virtual void Pad05();
			virtual void Pad06();
			virtual void Pad07();
			virtual void Pad08();
			virtual void Pad09();
			virtual void Pad0a();
			virtual void Pad0b();
			virtual void Pad0c();
			virtual void Pad0d();
			virtual void Pad0e();
			virtual void Pad0f();
			virtual void Pad10();
			virtual void Pad11();
			virtual void Pad12();
			virtual void Pad13();
			virtual void Pad14();
			virtual void Pad15();
			virtual void Pad16();
			virtual bool SetRenderTarget(RenderTarget* ptarget, bool setState);
			virtual void Pad18();
			virtual void Pad19();
			virtual void Pad1a();
			virtual void Pad1b();
			virtual void Pad1c();
			virtual void Pad1d();
			virtual void Pad1e();
			virtual void Pad1f();
			virtual void Pad20();
			virtual void Pad21();
			virtual void Pad22();
			virtual void Pad23();
			virtual void Pad24();
			virtual void Pad25();
			virtual void Pad26();
			virtual void Pad27();
			virtual void Pad28();
			virtual void Pad29();
			virtual void Pad2a();
			virtual void Pad2b();
			virtual void Pad2c();
			virtual void Pad2d();
			virtual void Pad2e();
			virtual void Pad2f();
			virtual void Pad30();
			virtual void Pad31();
			virtual void Pad32();
			virtual void Pad33();
			virtual void Pad34();
			virtual void Pad35();
			virtual void Pad36();
			virtual void Pad37();
			virtual void Pad38();
			virtual void Pad39();
			virtual void Pad3a();
			virtual void Pad3b();
			virtual void Pad3c();
			virtual void Pad3d();
			virtual void Pad3e();
			virtual void Pad3f();
			virtual void Pad40();
			virtual void Pad41();
			virtual void Pad42();
			virtual void Pad43();
			virtual void Pad44();
			virtual void Pad45();
			virtual void Pad46();
			virtual void Pad47();
			virtual void Pad48();
			virtual void Pad49();
			virtual void Pad4a();
			virtual void Pad4b();
			virtual void Pad4c();
			virtual void Pad4d();
			virtual void Pad4e();
			virtual void Pad4f();
			virtual void Pad50();
			virtual void Pad51();
			virtual void Pad52();
			virtual void Pad53();
			virtual void Pad54();
			virtual void Pad55();
			virtual void Pad56();
			virtual void Pad57();
			virtual void Pad58();
			virtual void Pad59();
			virtual void Pad5a();
			virtual void Pad5b();
			virtual void Pad5c();
			virtual void Pad5d();
			virtual void Pad5e();
			virtual void Pad5f();
			virtual void Pad60();
			virtual void Pad61();
			virtual RenderTarget* CreateRenderTarget(ID3D11View* pcolor, ID3D11View* pdepth);
		};

		class Renderer2D
		{
		public:
			// Renderer2D::GetHAL (no symbol yet).
			HAL* GetHAL() const;
		};
	}

	template <class C>
	class Ptr
	{
	public:
		C* operator->() const { return pObject; }

		C* pObject;
	};
}

class BSScaleformRenderer
{
public:
	void SetCurrentRenderTarget();

	unsigned char pad00[0x58];
	Scaleform::Ptr<Scaleform::Render::Renderer2D> spRenderer;
	unsigned char pad60[0x70 - 0x60];
	Scaleform::Render::RenderTarget* pRenderTargets[100];
	bool bInitialized;
};

// src: PC_PDB_2019 0x14204da70
void BSScaleformRenderer::SetCurrentRenderTarget()
{
	BSGraphics::CheckCurrentThread();
	if (bInitialized)
	{
		const int target = BSGraphics_gRenderTargetManager.QCurrentPlatformRenderTarget();
		if (!pRenderTargets[target])
		{
			Scaleform::Render::HAL* hal = spRenderer->GetHAL();
			const int depthTarget = BSGraphics_gRenderTargetManager.QCurrentPlatformDepthStencilTarget();
			ID3D11View* color = BSGraphics_gRenderer_global.GetScaleformSurfaceType(target);
			ID3D11View* depth = BSGraphics_gRenderer_global.GetScaleformDepthSurfaceType(depthTarget);
			pRenderTargets[target] = hal->CreateRenderTarget(color, depth);
		}
		spRenderer->GetHAL()->SetRenderTarget(pRenderTargets[target], false);
	}
}

// @f4 0x14204db50  bsmenu/win32/BSScaleformRenderer_Win32.cpp:176
namespace ns_BSScaleformRenderer_ClearRenderTargets {
namespace Scaleform {
class MemoryHeap;
}
extern "C" Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;
extern "C" const void* const Scaleform_Render_D3D1x_RenderTargetData_vftable[];


namespace Scaleform {
class MemoryHeap {
    struct AllocInfo;
    struct HeapVTable {
        void* heapManagement[10];
        void* (*Alloc)(MemoryHeap*, size_t, const AllocInfo*);
    };
    const HeapVTable* methods;

public:
    void* Alloc(size_t size) { return methods->Alloc(this, size, 0); }
};

namespace Render {
class DepthStencilBuffer {
public:
    virtual ~DepthStencilBuffer();
    virtual void AddRef();
    virtual void Release();
};

namespace D3D1x {
struct RenderTargetData;
}

struct RenderBuffer {
    unsigned char bufferState[0x20];
    D3D1x::RenderTargetData* data;
};

namespace D3D1x {
struct RenderTargetData {
    const void* const* vtable;
    RenderBuffer* buffer;
    DepthStencilBuffer* depthStencil;
    void* auxiliaryData;
    ID3D11View* renderTargetView;
    ID3D11View* depthStencilView;

    explicit RenderTargetData(RenderBuffer* owner)
        : buffer(owner), depthStencil(0), auxiliaryData(0)
    {
        vtable = Scaleform_Render_D3D1x_RenderTargetData_vftable;
        renderTargetView = 0;
        depthStencilView = 0;
    }

    static void* operator new(size_t size) { return Scaleform_Memory_pGlobalHeap->Alloc(size); }
    static void operator delete(void* storage);

    static void ClearViews(RenderBuffer* buffer)
    {
        RenderTargetData* data = buffer->data;
        if (!data) {
            buffer->data = new RenderTargetData(buffer);
        } else {
            if (data->renderTargetView)
                data->renderTargetView->Release();
            if (data->depthStencilView)
                data->depthStencilView->Release();
            if (data->depthStencil)
                data->depthStencil->Release();
            data->depthStencil = 0;
            data->depthStencilView = 0;
            data->renderTargetView = 0;
        }
    }
};
}
}
}

class BSScaleformRenderer {
    unsigned char rendererState[0x70];
    Scaleform::Render::RenderBuffer* renderTargets[100];
    bool targetsInitialized;

public:
    void ClearRenderTargets();
};

// src: reasoned; releases the views before removing each cached target.
void BSScaleformRenderer::ClearRenderTargets()
{
    if (targetsInitialized) {
        for (size_t i = 0; i < sizeof(renderTargets) / sizeof(renderTargets[0]); ++i) {
            if (renderTargets[i])
                Scaleform::Render::D3D1x::RenderTargetData::ClearViews(renderTargets[i]);
            renderTargets[i] = 0;
        }
    }
}
}   // namespace ns_BSScaleformRenderer_ClearRenderTargets

// @f4 0x14204dc70  bsmenu/win32/BSScaleformRenderer_Win32.cpp:147
namespace ns_BSScaleformRenderer_LostDevice {
// The polymorphic object referenced by Owner::target has a virtual table whose
// entry at byte offset 0x308 (index 97) is the routine invoked here.
struct HAL {
    virtual void slot00() = 0;
    virtual void initHAL() = 0;
    virtual void initMatrices() = 0;
    virtual void shutdownHAL() = 0;
    virtual void IsInitialized() = 0;
    virtual void BeginFrame() = 0;
    virtual void EndFrame() = 0;
    virtual void FinishFrame() = 0;
    virtual void Flush() = 0;
    virtual void BeginScene() = 0;
    virtual void EndScene() = 0;
    virtual void beginDisplay() = 0;
    virtual void endDisplay() = 0;
    virtual void slot13() = 0;
    virtual void slot14() = 0;
    virtual void CalcHWViewMatrix() = 0;
    virtual void GetOrientationMatrix() = 0;
    virtual void updateViewport() = 0;
    virtual void clearSolidRectangle() = 0;
    virtual void GetRenderBufferManager() = 0;
    virtual void GetDefaultRenderTarget() = 0;
    virtual void slot21() = 0;
    virtual void CreateTempRenderTarget() = 0;
    virtual void SetRenderTarget() = 0;
    virtual void PushRenderTarget() = 0;
    virtual void PopRenderTarget() = 0;
    virtual void createDefaultRenderBuffer() = 0;
    virtual void destroyRenderBuffers() = 0;
    virtual void CreatePrimitiveFill() = 0;
    virtual void IsPrepassRequired() = 0;
    virtual void SetDisplayPass() = 0;
    virtual void GetDisplayPass() = 0;
    virtual void DrawBundleEntries() = 0;
    virtual void Draw() = 0;
    virtual void DrawProcessedPrimitive() = 0;
    virtual void DrawProcessedComplexMeshes() = 0;
    virtual void PushMask_BeginSubmit() = 0;
    virtual void EndMaskSubmit() = 0;
    virtual void PopMask() = 0;
    virtual void PushBlendMode() = 0;
    virtual void PopBlendMode() = 0;
    virtual void applyBlendModeEnable() = 0;
    virtual void applyBlendModeImpl() = 0;
    virtual void applyBlendModeEnableImpl() = 0;
    virtual void shouldRenderTargetBlend() = 0;
    virtual void IsRasterModeSupported() = 0;
    virtual void PrepareCacheable() = 0;
    virtual void PushFilters() = 0;
    virtual void PopFilters() = 0;
    virtual void drawUncachedFilter() = 0;
    virtual void drawCachedFilter() = 0;
    virtual void DrawableCommandGetFlags() = 0;
    virtual void DrawableCxform() = 0;
    virtual void DrawableCompare() = 0;
    virtual void DrawableCopyChannel() = 0;
    virtual void DrawableMerge() = 0;
    virtual void DrawableCopyPixels() = 0;
    virtual void DrawablePaletteMap() = 0;
    virtual void DrawableCopyback() = 0;
    virtual void GetStats() = 0;
    virtual void GetEvent() = 0;
    virtual void GetTextureManager() = 0;
    virtual void GetMeshCache() = 0;
    virtual void GetRQCacheInterface() = 0;
    virtual void GetRQProcessor() = 0;
    virtual void GetRenderSync() = 0;
    virtual void MapVertexFormat() = 0;
    virtual void GetMaximumBatchCount() = 0;
    virtual void SetStereoImpl() = 0;
    virtual void SetStereoParams() = 0;
    virtual void SetStereoDisplay() = 0;
    virtual void GetViewportScaling() = 0;
    virtual void PushUserData() = 0;
    virtual void PopUserData() = 0;
    virtual void shouldRenderFilters() = 0;
    virtual void drawScreenQuad() = 0;
    virtual void profilerApplyUniform() = 0;
    virtual void profilerDrawCacheablePrimArea() = 0;
    virtual void applyDepthStencilMode() = 0;
    virtual void checkDepthStencilBufferCaps() = 0;
    virtual void slot80() = 0;
    virtual void slot81() = 0;
    virtual void beginMaskDisplay() = 0;
    virtual void endMaskDisplay() = 0;
    virtual void applyRasterModeImpl() = 0;
    virtual void drawFilter() = 0;
    virtual void drawBlendPrimitive() = 0;
    virtual void setBatchUnitSquareVertexStream() = 0;
    virtual void setBatchUnitSquareVertexStreamPerDraw() = 0;
    virtual void slot89() = 0;
    virtual void slot90() = 0;
    virtual void setLinearStreamSource() = 0;
    virtual void setInstancedStreamSource() = 0;
    virtual void drawPrimitive() = 0;
    virtual void drawIndexedPrimitive() = 0;
    virtual void drawIndexedInstanced() = 0;
    virtual void InitHAL() = 0;
    virtual void ShutdownHAL() = 0;
};

struct BSScaleformRenderer {
    char         pad0[0x60];
    HAL* spRenderConfig;                 // +0x60
    char         pad1[0x390 - 0x68];
    bool         bInitialized;               // +0x390
    void LostDevice();
};

void BSScaleformRenderer::LostDevice() {
    spRenderConfig->ShutdownHAL();
    bInitialized = false;
}
}   // namespace ns_BSScaleformRenderer_LostDevice

// @f4 0x14204dce0  bscore/bstarrayalg.h:197
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t Find_SFRendererInitializedEvent(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}

// @f4 0x14204dd30  bscore/bstarrayalg.h:220
namespace ns_Find_BSTEventSink_SFRendererInitializedEvent {
struct BSTEventSinkSFRendererInitializedEvent;  // BSTEventSink<SFRendererInitializedEvent>

// BSTArray<BSTEventSink<SFRendererInitializedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkSFRendererInitializedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item equal to key, or -1 when there is none.
uint32_t Find(BSTEventSinkSFRendererInitializedEventPtrArray& arArray, BSTEventSinkSFRendererInitializedEvent*& arValue)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkSFRendererInitializedEvent**>(arArray.data)[i] == arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTEventSink_SFRendererInitializedEvent

// @f4 0x14204dd80  bscore/bstarrayalg.h:305
namespace ns_IsInArray_SFRendererInitializedEvent_ArrayEqualFunctor {
struct BSTEventSinkSFRendererInitializedEvent;  // BSTEventSink<SFRendererInitializedEvent>

// BSTArray<BSTEventSink<SFRendererInitializedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkSFRendererInitializedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<SFRendererInitializedEvent>*, BSTEventSink<SFRendererInitializedEvent>*>: tells whether two items are the same.
struct BSTEventSinkSFRendererInitializedEventEqualFunctor {
    bool operator()(const BSTEventSinkSFRendererInitializedEvent* a, const BSTEventSinkSFRendererInitializedEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray(BSTEventSinkSFRendererInitializedEventPtrArray& arArray, BSTEventSinkSFRendererInitializedEvent*& arValue, BSTEventSinkSFRendererInitializedEventEqualFunctor& arFunctor)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (arFunctor(static_cast<BSTEventSinkSFRendererInitializedEvent**>(arArray.data)[i], arValue)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_SFRendererInitializedEvent_ArrayEqualFunctor

// @f4 0x14204dde0  bscore/bstarrayalg.h:310
namespace ns_IsInArray_BSTEventSink_SFRendererInitializedEvent {
struct BSTEventSinkSFRendererInitializedEvent;  // BSTEventSink<SFRendererInitializedEvent>

// BSTArray<BSTEventSink<SFRendererInitializedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkSFRendererInitializedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray(BSTEventSinkSFRendererInitializedEventPtrArray& arArray, BSTEventSinkSFRendererInitializedEvent*& arValue)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkSFRendererInitializedEvent**>(arArray.data)[i] == arValue) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_BSTEventSink_SFRendererInitializedEvent

// @f4 0x14204de40  bscore/BSTArray.inl:43
extern "C" {
void BSTArrayHeapAllocator_ctor(void* self);
void BSTArrayBase_ctor(void* self);
}

// BSTArray_ctor_SFRendererInitializedEvent: construct the array allocator and base, then return it.
void* BSTArray_ctor_SFRendererInitializedEvent(void* array)
{
    BSTArrayHeapAllocator_ctor(array);
    BSTArrayBase_ctor((char*)array + 0x10);
    return array;
}

// @f4 0x14204de80  bscore/bstevent.h:126
namespace ns_BSTEventSource_SFRendererInitializedEvent_ctor {
// The array halves' constructors.  src: BSTArray.h note
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);

// A heap array: the block, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;

    Array()
    {
        BSTArrayHeapAllocator_ctor(&heap);
        BSTArrayBase_ctor(&base);
    }
};

// A spin lock whose fields are shared between threads.  src: modding community (BSSpinLock)
struct Lock {
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;

    Lock() : owningThread(0), lockCount(0) {}
};

// Three lists behind one lock.  src: reasoned name
struct LockedLists14204DE80 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists14204DE80();
};

// Starts unlocked with empty lists.
LockedLists14204DE80::LockedLists14204DE80() : flag(false)
{
}
}   // namespace ns_BSTEventSource_SFRendererInitializedEvent_ctor

// @f4 0x14204df30  Scaleform/src/kernel/SF_RefCount.h:397
namespace ns_Scaleform_Ptr_Scaleform_Render_DepthStencilBuffer_ctor {
struct DepthStencilBuffer
{
    virtual void unknown000();
    virtual void unknown008();
};


ObjectSlot* Scaleform_Ptr_Scaleform_Render_DepthStencilBuffer_ctor(ObjectSlot* slot, DepthStencilBuffer* pobj)
{
    if (pobj)
        pobj->unknown008();
    slot->object = pobj;
    return slot;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_Render_DepthStencilBuffer_ctor

// @f4 0x14204df90  Scaleform/src/kernel/SF_RefCount.h:397
namespace ns_Scaleform_Ptr_Scaleform_Render_RenderBufferManager_ctor {
struct Object;
void Scaleform_RefCountImpl_AddRef(Object* object);

// A reference-counted pointer.  src: reasoned name
struct ObjectPtr {
    Object* object;

    ObjectPtr* Scaleform_Ptr_Scaleform_Render_RenderBufferManager_ctor(Object* other);
};

// Takes a reference to the new object.
ObjectPtr* ObjectPtr::Scaleform_Ptr_Scaleform_Render_RenderBufferManager_ctor(Object* pobj)
{
    if (pobj)
        Scaleform_RefCountImpl_AddRef(pobj);
    object = pobj;
    return this;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_Render_RenderBufferManager_ctor

// @f4 0x14204dfe0  Scaleform/src/kernel/SF_RefCount.h:397
namespace ns_Scaleform_Ptr_Scaleform_Render_TextureManager_ctor {
struct Object;
void Scaleform_RefCountImpl_AddRef(Object* object);

// A reference-counted pointer.  src: reasoned name
struct ObjectPtr {
    Object* object;

    ObjectPtr* Scaleform_Ptr_Scaleform_Render_TextureManager_ctor(Object* other);
};

// Takes a reference to the new object.
ObjectPtr* ObjectPtr::Scaleform_Ptr_Scaleform_Render_TextureManager_ctor(Object* pobj)
{
    if (pobj)
        Scaleform_RefCountImpl_AddRef(pobj);
    object = pobj;
    return this;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_Render_TextureManager_ctor

// @f4 0x14204e030  bsmenu/win32/BSScaleformRenderer_Win32.cpp:25
struct BSScaleformTextureManager;

struct BSScaleformTextureManager
{
	void** pVtable;
	char pad08[0x8];
	void** pVtable10;
};

extern void* BSScaleformTextureManager_vftable_RefCountBase[];
extern void* BSScaleformTextureManager_vftable_ImageUpdateSync[];
void Scaleform_Render_D3D1x_TextureManager_ctor(BSScaleformTextureManager*, unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64);

BSScaleformTextureManager* BSScaleformTextureManager_ctor(BSScaleformTextureManager* apThis, unsigned __int64 auiArg1, unsigned __int64 auiArg2, unsigned __int64 auiArg3, unsigned __int64 auiArg4)
{
	Scaleform_Render_D3D1x_TextureManager_ctor(apThis, auiArg1, auiArg2, auiArg3, auiArg4, 0);
	apThis->pVtable = BSScaleformTextureManager_vftable_RefCountBase;
	apThis->pVtable10 = BSScaleformTextureManager_vftable_ImageUpdateSync;
	return apThis;
}

// @f4 0x14204e110  Scaleform/src/render/d3d1x/D3D1x_Texture.h:143
namespace ns_Scaleform_Render_D3D1x_MappedTexture_ctor {
struct MappedTexture;
struct Object2;

struct MappedTexture
{
    void* m0; // +0x0
    void* m8; // +0x8
    void* m10; // +0x10
    void* m18; // +0x18
    int m20; // +0x20
    uint8_t pad24[0x4];
    void* m28; // +0x28
    void* m30; // +0x30
    unsigned char m38; // +0x38
    uint8_t pad39[0x1f];
    void* m58; // +0x58
    void* m60; // +0x60
    void* m68; // +0x68
    void* m70; // +0x70
    void* m78; // +0x78
    void* m80; // +0x80
    void* m88; // +0x88
    void* m90; // +0x90
    void* m98; // +0x98
    void* ma0; // +0xa0
    void* ma8; // +0xa8
    void* mb0; // +0xb0
    void* mb8; // +0xb8
    void* mc0; // +0xc0
    void* mc8; // +0xc8
    void* md0; // +0xd0
};

struct Object2
{
    void* m0; // +0x0
    void* m8; // +0x8
    void* m10; // +0x10
    void* m18; // +0x18
};

extern unsigned char Scaleform_Render_D3D1x_MappedTexture_vftable[];

MappedTexture* Scaleform_Render_D3D1x_MappedTexture_ctor(MappedTexture* apArg1)
{
    apArg1->m8 = 0;
    apArg1->m10 = 0;
    (&apArg1->m28)[0] = &apArg1->m38;
    apArg1->m18 = 0;
    apArg1->m20 = 0x10000;
    apArg1->m30 = 0;
    Object2* sub = (Object2*)&apArg1->m38;
    sub->m0 = 0;
    sub->m8 = 0;
    sub->m10 = 0;
    sub->m18 = 0;
    apArg1->m58 = 0;
    apArg1->m60 = 0;
    apArg1->m68 = 0;
    apArg1->m70 = 0;
    apArg1->m78 = 0;
    apArg1->m80 = 0;
    apArg1->m88 = 0;
    apArg1->m90 = 0;
    apArg1->m98 = 0;
    apArg1->ma0 = 0;
    apArg1->ma8 = 0;
    apArg1->mb0 = 0;
    apArg1->mb8 = 0;
    apArg1->mc0 = 0;
    apArg1->mc8 = 0;
    apArg1->md0 = 0;
    (&apArg1->m0)[0] = Scaleform_Render_D3D1x_MappedTexture_vftable;
    return apArg1;
}
}   // namespace ns_Scaleform_Render_D3D1x_MappedTexture_ctor

// @f4 0x14204e1b0  Scaleform/src/render/Render_Image.h:786
namespace ns_Scaleform_Render_MappedTextureBase_ctor {
// Scaleform::Render::MappedTextureBase::MappedTextureBase  // src: PC_PDB_2019 0x14204e1b0

namespace Scaleform {
namespace Render {

class MappedTextureBase {
public:
    MappedTextureBase();
    virtual void Reserved();

private:
    void* pTexture;
    void* mipStart;
    void* dataHeader;

    struct LevelCountBlock {
        uint32_t value;
        LevelCountBlock() : value(0x10000) {}
    } levelCount;

    void* imageData;

    struct TailBlock {
        void* value;
        TailBlock() : value(nullptr) {}
    } imageTail;

    struct NodeBlock {
        void* entries[4];
        NodeBlock()
        {
            entries[0] = nullptr;
            entries[1] = nullptr;
            entries[2] = nullptr;
            entries[3] = nullptr;
        }
    } nodes;

    struct PlaneBlock {
        void* entries[16];
        PlaneBlock()
        {
            entries[0] = nullptr;
            entries[1] = nullptr;
            entries[2] = nullptr;
            entries[3] = nullptr;
            entries[4] = nullptr;
            entries[5] = nullptr;
            entries[6] = nullptr;
            entries[7] = nullptr;
            entries[8] = nullptr;
            entries[9] = nullptr;
            entries[10] = nullptr;
            entries[11] = nullptr;
            entries[12] = nullptr;
            entries[13] = nullptr;
            entries[14] = nullptr;
            entries[15] = nullptr;
        }
    } planes;
};

MappedTextureBase::MappedTextureBase()
    : pTexture(nullptr), mipStart(nullptr), dataHeader(nullptr),
      imageData(nodes.entries)
{
}

} // namespace Render
} // namespace Scaleform
}   // namespace ns_Scaleform_Render_MappedTextureBase_ctor

// @f4 0x14204e250  Scaleform/src/render/render_meshcacheconfig.h:93
struct MeshCacheParams
{
	unsigned __int64 MemReserve;
	unsigned __int64 MemLimit;
	unsigned __int64 MemGranularity;
	unsigned __int64 LRUTailSize;
	unsigned __int64 StagingBufferSize;
	unsigned __int64 VBLockEvictSizeLimit;
	unsigned int MaxBatchInstances;
	unsigned int InstancingThreshold;
	unsigned int NoBatchVerticesSizeThreshold;
	unsigned int MaxVerticesSizeInBatch;
	unsigned int MaxIndicesInBatch;
};


MeshCacheParams* Scaleform_Render_MeshCacheParams_ctor(MeshCacheParams* apThis)
{
	apThis->MemReserve = 0x300000;
	apThis->MemLimit = 0x1000000;
	apThis->MemGranularity = 0x300000;
	apThis->LRUTailSize = 0xa00000;
	apThis->StagingBufferSize = 0x200000;
	apThis->VBLockEvictSizeLimit = 0x40000;
	apThis->MaxBatchInstances = 0x18;
	apThis->InstancingThreshold = 5;
	apThis->NoBatchVerticesSizeThreshold = 0x2000;
	apThis->MaxVerticesSizeInBatch = 0x4000;
	apThis->MaxIndicesInBatch = 0x1800;
	return apThis;
}

// @f4 0x14204e2b0  Scaleform/src/render/d3d1x/D3D1x_HAL.h:274
namespace ns_Scaleform_Render_D3D1x_RenderTargetData_ctor {
namespace Scaleform {

class RefCountImpl
{
public:
    virtual ~RefCountImpl() throw();
    virtual void AddRef();
};

template <class C>
class Ptr
{
public:
    Ptr(C* pobj) throw()
    {
        if (pobj)
            pobj->AddRef();
        pObject = pobj;
    }
    C* pObject;
};

namespace Render {
class RenderBuffer
{
public:
    class RenderTargetData
    {
    public:
        RenderTargetData(RenderBuffer* buffer, RefCountImpl* pdsb) throw()
            : pBuffer(buffer), pDepthStencilBuffer(pdsb), CacheID(0) {}
        virtual ~RenderTargetData() throw();
        RenderBuffer* pBuffer;                      // 0x08
        Ptr<RefCountImpl> pDepthStencilBuffer;      // 0x10
        void* CacheID;                              // 0x18
    };
};
namespace D3D1x {

class RenderTargetData : public RenderBuffer::RenderTargetData
{
public:
    RenderTargetData(RenderBuffer* buffer, RefCountImpl* prt, RefCountImpl* pdsb, RefCountImpl* pdss) throw();
    virtual ~RenderTargetData() throw();

    RefCountImpl* pRenderSurface;   // 0x20
    RefCountImpl* pDSSurface;       // 0x28
};

RenderTargetData::RenderTargetData(RenderBuffer* buffer, RefCountImpl* prt, RefCountImpl* pdsb, RefCountImpl* pdss) throw()
    : RenderBuffer::RenderTargetData(buffer, pdsb), pRenderSurface(prt), pDSSurface(pdss)
{
    if (pRenderSurface)
        pRenderSurface->AddRef();
    if (pDSSurface)
        pDSSurface->AddRef();
}

}
}
}
}   // namespace ns_Scaleform_Render_D3D1x_RenderTargetData_ctor

// @f4 0x14204e340  Scaleform/src/render/render_buffer.h:303
namespace ns_Scaleform_Render_RenderBuffer_RenderTargetData_ctor {
namespace Scaleform
{
namespace Render
{
class DepthStencilBuffer
{
public:
    virtual ~DepthStencilBuffer();
    virtual void AddRef();
    virtual void Release();
};

template <class T>
class Ptr
{
public:
    Ptr(T* p)
    {
        if (p)
            p->AddRef();
        object = p;
    }

    T* object;
};

class RenderBuffer
{
public:
    class RenderTargetData
    {
    public:
        RenderTargetData(RenderBuffer* buffer, DepthStencilBuffer* depthStencil);
        virtual ~RenderTargetData();

        RenderBuffer* pBuffer;
        Ptr<DepthStencilBuffer> pDepthStencilBuffer;
        uint64_t CacheID;
    };
};

// src: RTTI
RenderBuffer::RenderTargetData::RenderTargetData(RenderBuffer* buffer, DepthStencilBuffer* pdsb)
    : pBuffer(buffer), pDepthStencilBuffer(pdsb), CacheID(0)
{
}
}
}
}   // namespace ns_Scaleform_Render_RenderBuffer_RenderTargetData_ctor

// @f4 0x14204e3a0  bscore/BSTArray.inl:155
namespace ns_BSTArray_dtor_SFRendererInitializedEvent {
struct BSTEventSinkSFRendererInitializedEvent;  // BSTEventSink<SFRendererInitializedEvent>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<SFRendererInitializedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkSFRendererInitializedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_SFRendererInitializedEvent();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkSFRendererInitializedEventPtrArray::BSTArray_dtor_SFRendererInitializedEvent()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_dtor_SFRendererInitializedEvent

// @f4 0x14204e400
namespace ns_BSTEventSource_SFRendererInitializedEvent_dtor {
struct ArrayStorage {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct Object {
    void* vtable;
    ArrayStorage first;
    ArrayStorage second;
    ArrayStorage third;
};

void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Destroys the three arrays of the object, last member first.
void BSTEventSource_SFRendererInitializedEvent_dtor(Object* object) {
    {
        ArrayStorage& array = object->third;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->second;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->first;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }
}
}   // namespace ns_BSTEventSource_SFRendererInitializedEvent_dtor

// @f4 0x14204e530
extern "C" {
    void Scaleform_RefCountImpl_Release(void* param);
}

void Scaleform_Render_D3D1x_HALInitParams_dtor(void* self) {
    void* ptr1 = *(void**)((uint8_t*)self + 0x20);
    if (ptr1 != nullptr) {
        Scaleform_RefCountImpl_Release(ptr1);
    }
    void* ptr2 = *(void**)((uint8_t*)self + 0x18);
    if (ptr2 != nullptr) {
        Scaleform_RefCountImpl_Release(ptr2);
    }
}

// @f4 0x14204e560
namespace ns_Scaleform_Render_HALInitParams_dtor {
void Scaleform_RefCountImpl_Release(void* p) throw();

struct HALInitParams {
    char pad[0x18];
    void* pTextureManager;
    void* pRenderBufferManager;
};

void Scaleform_Render_HALInitParams_dtor(HALInitParams* self) {
    if (self->pRenderBufferManager)
        Scaleform_RefCountImpl_Release(self->pRenderBufferManager);
    if (self->pTextureManager)
        Scaleform_RefCountImpl_Release(self->pTextureManager);
}
}   // namespace ns_Scaleform_Render_HALInitParams_dtor

// @f4 0x14204e590  Scaleform/src/render/Render_Image.h:554
namespace ns_Scaleform_Render_ImageData_dtor {
uint64_t Scaleform_Render_ImageData_freePlanes();
class MemoryHeap {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual void ReservedSlot9() = 0;
    virtual void ReservedSlot10() = 0;
    virtual void ReservedSlot11() = 0;
    virtual uint64_t Invoke(uint64_t) = 0;
};

extern uint64_t Scaleform_Memory_pGlobalHeap;

uint64_t Scaleform_Render_ImageData_dtor(uint64_t self)
{
    const uint64_t callResult1 = Scaleform_Render_ImageData_freePlanes();
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(self + 0x18);
    if (value2 == 0) {
        return callResult1;
    }
    const uint32_t atomicValue3 = static_cast<uint32_t>(reinterpret_cast<std::atomic<uint32_t>*>(value2)->fetch_sub(1) - 1);
    if (atomicValue3 != 0) {
        return callResult1;
    }
    const uint64_t value4 = Scaleform_Memory_pGlobalHeap;
    return reinterpret_cast<MemoryHeap*>(value4)->Invoke(value2);
}
}   // namespace ns_Scaleform_Render_ImageData_dtor

// @f4 0x14204e5d0
namespace ns_Scaleform_Render_D3D1x_MappedTexture_dtor {
extern void* Scaleform_Render_MappedTextureBase_vftable[]; // ??_7MappedTextureBase@Render@Scaleform@@6B@

struct MemoryHeap
{
    virtual void unk00();
    virtual void unk01();
    virtual void unk02();
    virtual void unk03();
    virtual void unk04();
    virtual void unk05();
    virtual void unk06();
    virtual void unk07();
    virtual void unk08();
    virtual void unk09();
    virtual void unk0A();
    virtual void unk0B();
    virtual void Free(void* block); // slot 12
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

// A block with its reference count first.
struct Palette
{
    volatile long refCount; // 0x00
};

void Scaleform_Render_ImageData_freePlanes(void* member); // member destructor

// The mapped data member: its shared block at 0x18.
struct ImageData
{
    uint8_t      unk00[0x18];
    Palette*   shared; // 0x18
};

// src: RTTI (Scaleform::Render::MappedTextureBase)
struct MappedTexture
{
    void Scaleform_Render_D3D1x_MappedTexture_dtor(); // destructor

    void**       vtable;  // 0x00
    uint8_t      unk08[0x10];
    ImageData   mapping; // 0x18
};

void MappedTexture::Scaleform_Render_D3D1x_MappedTexture_dtor()
{
    vtable = Scaleform_Render_MappedTextureBase_vftable;
    ImageData* m = &mapping;
    Scaleform_Render_ImageData_freePlanes(m);
    Palette* s = m->shared;
    if (s && _InterlockedDecrement(&s->refCount) == 0)
    {
        Scaleform_Memory_pGlobalHeap->Free(s);
    }
}
}   // namespace ns_Scaleform_Render_D3D1x_MappedTexture_dtor

// @f4 0x14204e620  Scaleform/src/render/Render_Image.h:789
namespace ns_Scaleform_Render_MappedTextureBase_dtor {
extern void* Scaleform_Render_MappedTextureBase_vftable[]; // ??_7MappedTextureBase@Render@Scaleform@@6B@

struct MemoryHeap
{
    virtual void unk00();
    virtual void unk01();
    virtual void unk02();
    virtual void unk03();
    virtual void unk04();
    virtual void unk05();
    virtual void unk06();
    virtual void unk07();
    virtual void unk08();
    virtual void unk09();
    virtual void unk0A();
    virtual void unk0B();
    virtual void Free(void* block); // slot 12
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

// A block with its reference count first.
struct Palette
{
    volatile long refCount; // 0x00
};

void Scaleform_Render_ImageData_freePlanes(void* member); // member destructor

// The mapped data member: its shared block at 0x18.
struct ImageData
{
    uint8_t      unk00[0x18];
    Palette*   shared; // 0x18
};

// src: RTTI (Scaleform::Render::MappedTextureBase)
struct MappedTextureBase
{
    void Scaleform_Render_MappedTextureBase_dtor(); // destructor

    void**       vtable;  // 0x00
    uint8_t      unk08[0x10];
    ImageData   mapping; // 0x18
};

void MappedTextureBase::Scaleform_Render_MappedTextureBase_dtor()
{
    vtable = Scaleform_Render_MappedTextureBase_vftable;
    ImageData* m = &mapping;
    Scaleform_Render_ImageData_freePlanes(m);
    Palette* s = m->shared;
    if (s && _InterlockedDecrement(&s->refCount) == 0)
    {
        Scaleform_Memory_pGlobalHeap->Free(s);
    }
}
}   // namespace ns_Scaleform_Render_MappedTextureBase_dtor

// @f4 0x14204e670  Scaleform/src/render/d3d1x/D3D1x_HAL.h:264
namespace ns_Scaleform_Render_D3D1x_RenderTargetData_dtor {
extern const unsigned char Scaleform_Render_RenderBuffer_RenderTargetData_vftable[];
extern const unsigned char Scaleform_Render_D3D1x_RenderTargetData_vftable[];

class RenderBuffer
{
public:
    virtual ~RenderBuffer() {}
    virtual void AddRef() = 0;
    virtual void Release() = 0;
};


template <class T>
struct Ptr
{
    T *pObject;

    // Drops the reference, if any, the pointer holds.
    void Release()
    {
        if (pObject)
            pObject->Release();
    }
};

namespace Scaleform
{
namespace Render
{
class DepthStencilBuffer : public RenderBuffer
{
};

class RenderBuffer
{
public:
    class RenderTargetData
    {
    public:
        const void *__vftable;
        RenderBuffer *pBuffer;
        Ptr<DepthStencilBuffer> pDepthStencilBuffer;
        unsigned __int64 CacheID;
    };
};
}
}

namespace Scaleform
{
namespace D3D1x
{
// Render target data of the Direct3D 11 renderer: the surfaces it created.
class RenderTargetData : public Render::RenderBuffer::RenderTargetData
{
public:
    ~RenderTargetData();

    ID3D11View *pRenderSurface;
    ID3D11View *pDSSurface;
};
}
}

// src: PDB 1.10.155
Scaleform::D3D1x::RenderTargetData::~RenderTargetData()
{
    __vftable = Scaleform_Render_D3D1x_RenderTargetData_vftable;
    if (pRenderSurface)
        pRenderSurface->Release();
    if (pDSSurface)
        pDSSurface->Release();
    __vftable = Scaleform_Render_RenderBuffer_RenderTargetData_vftable;
    pDepthStencilBuffer.Release();
}
}   // namespace ns_Scaleform_Render_D3D1x_RenderTargetData_dtor

// @f4 0x14204e7c0  Scaleform/src/kernel/SF_RefCount.h:455
namespace ns_Scaleform_Ptr_Scaleform_Render_DepthStencilBuffer_operator_assign_BSScaleformRenderer_Win32 {
struct RenderBuffer
{
    virtual void unknown000();
    virtual void AddRef();
    virtual void Release();
};

struct ObjectSlot
{
    RenderBuffer* object;
};

ObjectSlot* Scaleform_Ptr_Scaleform_Render_DepthStencilBuffer_operator_assign_BSScaleformRenderer_Win32(ObjectSlot* slot, RenderBuffer* psrc)
{
    if (psrc)
        psrc->AddRef();
    RenderBuffer* previous = slot->object;
    if (previous)
        previous->Release();
    slot->object = psrc;
    return slot;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_Render_DepthStencilBuffer_operator_assign_BSScaleformRenderer_Win32

// @f4 0x14204e800  Scaleform/src/kernel/SF_RefCount.h:462
namespace ns_Scaleform_Ptr_Scaleform_Render_HAL_operator_assign_BSScaleformRenderer_Win32 {
struct Object;
void Scaleform_RefCountImpl_Release(Object* object);

// An owning pointer.  src: reasoned name
struct ObjectPtr {
    Object* object;

    ObjectPtr* Scaleform_Ptr_Scaleform_Render_HAL_operator_assign_BSScaleformRenderer_Win32(Object* other);
};

// Releases the current object and takes the new one.
ObjectPtr* ObjectPtr::Scaleform_Ptr_Scaleform_Render_HAL_operator_assign_BSScaleformRenderer_Win32(Object* src)
{
    if (object)
        Scaleform_RefCountImpl_Release(object);
    object = src;
    return this;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_Render_HAL_operator_assign_BSScaleformRenderer_Win32

// @f4 0x14204e840  Scaleform/src/kernel/SF_RefCount.h:455
namespace ns_Scaleform_Ptr_Scaleform_Render_HAL_operator_assign_BSScaleformRenderer_Win32_2 {
struct Object;
void Scaleform_RefCountImpl_AddRef(Object* object);
void Scaleform_RefCountImpl_Release(Object* object);
// A reference-counted pointer.  src: reasoned name
struct ObjectPtr {
    Object* object;

    ObjectPtr* Scaleform_Ptr_Scaleform_Render_HAL_operator_assign_BSScaleformRenderer_Win32_2(Object* other);
};

// Takes a reference to the new object and drops the old one.
ObjectPtr* ObjectPtr::Scaleform_Ptr_Scaleform_Render_HAL_operator_assign_BSScaleformRenderer_Win32_2(Object* psrc)
{
    if (psrc)
        Scaleform_RefCountImpl_AddRef(psrc);
    if (object)
        Scaleform_RefCountImpl_Release(object);
    object = psrc;
    return this;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_Render_HAL_operator_assign_BSScaleformRenderer_Win32_2

// @f4 0x14204e880  Scaleform/src/kernel/SF_RefCount.h:462
namespace ns_Scaleform_Ptr_Scaleform_Render_Renderer2D_operator_assign_BSScaleformRenderer_Win32 {
struct Object;
void Scaleform_RefCountImpl_Release(Object* object);

// An owning pointer.  src: reasoned name
struct ObjectPtr {
    Object* object;

    ObjectPtr* Scaleform_Ptr_Scaleform_Render_Renderer2D_operator_assign_BSScaleformRenderer_Win32(Object* other);
};

// Releases the current object and takes the new one.
ObjectPtr* ObjectPtr::Scaleform_Ptr_Scaleform_Render_Renderer2D_operator_assign_BSScaleformRenderer_Win32(Object* src)
{
    if (object)
        Scaleform_RefCountImpl_Release(object);
    object = src;
    return this;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_Render_Renderer2D_operator_assign_BSScaleformRenderer_Win32

// @f4 0x14204e8c0  Scaleform/src/kernel/SF_RefCount.h:455
namespace ns_Scaleform_Ptr_Scaleform_Render_Renderer2D_operator_assign_BSScaleformRenderer_Win32_2 {
struct Object;
void Scaleform_RefCountImpl_AddRef(Object* object);
void Scaleform_RefCountImpl_Release(Object* object);
// A reference-counted pointer.  src: reasoned name
struct ObjectPtr {
    Object* object;

    ObjectPtr* Scaleform_Ptr_Scaleform_Render_Renderer2D_operator_assign_BSScaleformRenderer_Win32_2(Object* other);
};

// Takes a reference to the new object and drops the old one.
ObjectPtr* ObjectPtr::Scaleform_Ptr_Scaleform_Render_Renderer2D_operator_assign_BSScaleformRenderer_Win32_2(Object* psrc)
{
    if (psrc)
        Scaleform_RefCountImpl_AddRef(psrc);
    if (object)
        Scaleform_RefCountImpl_Release(object);
    object = psrc;
    return this;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_Render_Renderer2D_operator_assign_BSScaleformRenderer_Win32_2

// @f4 0x14204e900  Scaleform/src/kernel/SF_RefCount.h:462
namespace ns_Scaleform_Ptr_Scaleform_Render_TextureManager_operator_assign_BSScaleformRenderer_Win32 {
struct Object;
void Scaleform_RefCountImpl_Release(Object* object);

// An owning pointer.  src: reasoned name
struct ObjectPtr {
    Object* object;

    ObjectPtr* Scaleform_Ptr_Scaleform_Render_TextureManager_operator_assign_BSScaleformRenderer_Win32(Object* other);
};

// Releases the current object and takes the new one.
ObjectPtr* ObjectPtr::Scaleform_Ptr_Scaleform_Render_TextureManager_operator_assign_BSScaleformRenderer_Win32(Object* src)
{
    if (object)
        Scaleform_RefCountImpl_Release(object);
    object = src;
    return this;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_Render_TextureManager_operator_assign_BSScaleformRenderer_Win32

// @f4 0x14204e940  Scaleform/src/kernel/SF_RefCount.h:455
namespace ns_Scaleform_Ptr_Scaleform_Render_TextureManager_operator_assign_BSScaleformRenderer_Win32_2 {
struct Object;
void Scaleform_RefCountImpl_AddRef(Object* object);
void Scaleform_RefCountImpl_Release(Object* object);
// A reference-counted pointer.  src: reasoned name
struct ObjectPtr {
    Object* object;

    ObjectPtr* Scaleform_Ptr_Scaleform_Render_TextureManager_operator_assign_BSScaleformRenderer_Win32_2(Object* other);
};

// Takes a reference to the new object and drops the old one.
ObjectPtr* ObjectPtr::Scaleform_Ptr_Scaleform_Render_TextureManager_operator_assign_BSScaleformRenderer_Win32_2(Object* psrc)
{
    if (psrc)
        Scaleform_RefCountImpl_AddRef(psrc);
    if (object)
        Scaleform_RefCountImpl_Release(object);
    object = psrc;
    return this;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_Render_TextureManager_operator_assign_BSScaleformRenderer_Win32_2

// @f4 0x14204ea00
namespace ns_BSScaleformTextureManager_scalar_deleting_dtor {
struct MemoryHeap;

struct MemoryHeap
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
void Scaleform_Render_D3D1x_TextureManager_dtor(void*, int);

void* BSScaleformTextureManager_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    Scaleform_Render_D3D1x_TextureManager_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace ns_BSScaleformTextureManager_scalar_deleting_dtor

// @f4 0x14204ea40
namespace ns_Scaleform_Render_D3D1x_MappedTexture_scalar_deleting_dtor {
namespace Scaleform { class MemoryHeap { public:
    virtual void HeapSlot0();
    virtual void HeapSlot1();
    virtual void HeapSlot2();
    virtual void HeapSlot3();
    virtual void HeapSlot4();
    virtual void HeapSlot5();
    virtual void HeapSlot6();
    virtual void HeapSlot7();
    virtual void HeapSlot8();
    virtual void HeapSlot9();
    virtual void HeapSlot10();
    virtual void HeapSlot11();
    virtual void Free(void*);
}; }
extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;
namespace Scaleform { namespace Render {
struct Palette { volatile long references; void Release() { if (_InterlockedDecrement(&references) == 0) Scaleform_Memory_pGlobalHeap->Free(this); } };
class ImageData {
    unsigned imageFields[6];
    Palette* palette;
    void freePlanes();
public:
    ~ImageData() {
        freePlanes();
        if (palette) palette->Release();
    }
};
class MappedTextureBase {
    void* texture;
    unsigned level, count;
    ImageData data;
public:
    virtual ~MappedTextureBase() {}
    static void operator delete(void* ptr) { Scaleform_Memory_pGlobalHeap->Free(ptr); }
};
namespace D3D1x {
// src: PC_PDB_2019 0x14204ea40
class MappedTexture : public MappedTextureBase {
public:
    virtual ~MappedTexture() {}
    void* Scaleform_Render_D3D1x_MappedTexture_scalar_deleting_dtor(unsigned flags);
};
void* MappedTexture::Scaleform_Render_D3D1x_MappedTexture_scalar_deleting_dtor(unsigned flags) {
    this->MappedTexture::~MappedTexture();
    if (flags & 1) operator delete(this);
    return this;
}
}
} }
}   // namespace ns_Scaleform_Render_D3D1x_MappedTexture_scalar_deleting_dtor

// @f4 0x14204eab0
namespace ns_Scaleform_Render_MappedTextureBase_scalar_deleting_dtor {
// src: PC_PDB_2019 0x14204eab0
// `vector deleting destructor' of Scaleform::Render::MappedTextureBase (written out by hand).
namespace Scaleform {

class MemoryHeap
{
public:
    virtual void V0(); virtual void V1(); virtual void V2(); virtual void V3();
    virtual void V4(); virtual void V5(); virtual void V6(); virtual void V7();
    virtual void V8(); virtual void V9(); virtual void V10(); virtual void V11();
    virtual void Free(void* p); // slot 12
};
}
extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap; // Scaleform::Memory::pGlobalHeap

namespace Scaleform { namespace Render {

struct PlaneBuffer_x
{
    volatile long RefCount;
};

class ImageData
{
public:
    ~ImageData()
    {
        freePlanes();
        PlaneBuffer_x* pbuffer = pPlaneBuffer;
        if (pbuffer && _InterlockedDecrement(&pbuffer->RefCount) == 0)
            Scaleform_Memory_pGlobalHeap->Free(pbuffer);
    }
private:
    void freePlanes();
public:
    char pad[0x18];
    PlaneBuffer_x* pPlaneBuffer; // 0x18
};

class MappedTextureBase
{
public:
    virtual ~MappedTextureBase() {}
    static void operator delete(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
    char pad[0x10];
    ImageData Data; // 0x18
};

} }

void* Scaleform_Render_MappedTextureBase_scalar_deleting_dtor(Scaleform::Render::MappedTextureBase* p, unsigned int flags)
{
    p->Scaleform::Render::MappedTextureBase::~MappedTextureBase();
    if (flags & 1)
        Scaleform::Render::MappedTextureBase::operator delete(p);
    return p;
}
}   // namespace ns_Scaleform_Render_MappedTextureBase_scalar_deleting_dtor

// @f4 0x14204eb20
namespace ns_Scaleform_Render_D3D1x_RenderTargetData_scalar_deleting_dtor {
namespace {

// COM-style view released by the render target.
struct ViewInterface
{
    virtual void QueryInterface() = 0;
    virtual void AddRef() = 0;
    virtual void Release() = 0;
};

// The engine heap's interface; slot 12 frees a block.
struct HeapInterface
{
    virtual void v00() = 0;
    virtual void v08() = 0;
    virtual void v10() = 0;
    virtual void v18() = 0;
    virtual void v20() = 0;
    virtual void v28() = 0;
    virtual void v30() = 0;
    virtual void v38() = 0;
    virtual void v40() = 0;
    virtual void v48() = 0;
    virtual void v50() = 0;
    virtual void v58() = 0;
    virtual void Free(void* ptr) = 0;
};

struct RenderTargetData
{
    void** vftable;                    // +0x00
    unsigned char pad08[8];            // +0x08
    ViewInterface* pDepthStencilBuffer; // +0x10
    unsigned char pad18[8];            // +0x18
    ViewInterface* pRenderSurface;     // +0x20
    ViewInterface* pDSSurface;         // +0x28
};

} // namespace

extern "C" {
extern void* Scaleform_Render_RenderBuffer_RenderTargetData_vftable[];
extern void* Scaleform_Render_D3D1x_RenderTargetData_vftable[];
extern HeapInterface* Scaleform_Memory_pGlobalHeap;
}

// src: PC_PDB_2019 0x14204eb20
void* Scaleform_Render_D3D1x_RenderTargetData_scalar_deleting_dtor(RenderTargetData* thisPtr, unsigned int flags)
{
    thisPtr->vftable = Scaleform_Render_D3D1x_RenderTargetData_vftable;

    ViewInterface* surface = thisPtr->pRenderSurface;
    if (surface != nullptr)
        surface->Release();

    surface = thisPtr->pDSSurface;
    if (surface != nullptr)
        surface->Release();

    void*** vftableSlot = &thisPtr->vftable;
    *vftableSlot = Scaleform_Render_RenderBuffer_RenderTargetData_vftable;

    ViewInterface* depthBuffer = thisPtr->pDepthStencilBuffer;
    if (depthBuffer != nullptr)
        depthBuffer->Release();

    if ((flags & 1) != 0)
        Scaleform_Memory_pGlobalHeap->Free(thisPtr);

    return thisPtr;
}
}   // namespace ns_Scaleform_Render_D3D1x_RenderTargetData_scalar_deleting_dtor

// @f4 0x14204eba0
namespace ns_Scaleform_Render_RenderBuffer_RenderTargetData_scalar_deleting_dtor {
struct RenderTargetData;
struct RenderBuffer;
struct MemoryHeap;

struct RenderTargetData
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    RenderBuffer* pDepthStencilBuffer; // +0x10
};

struct RenderBuffer
{
    virtual void vf0();
    virtual void AddRef();
    virtual void Release(int);
};

struct MemoryHeap
{
    virtual void vf0();
    virtual void CreateArena();
    virtual void DestroyArena();
    virtual void ArenaIsEmpty();
    virtual void CreateHeap();
    virtual void SetLimitHandler();
    virtual void SetLimit();
    virtual void AddRef();
    virtual void Release();
    virtual void vf9();
    virtual void vf10();
    virtual void Realloc();
    virtual void Free(void*);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
extern unsigned char Scaleform_Render_RenderBuffer_RenderTargetData_vftable[];

void* Scaleform_Render_RenderBuffer_RenderTargetData_scalar_deleting_dtor(RenderTargetData* apArg1, int apArg2)
{
    apArg1->m0 = Scaleform_Render_RenderBuffer_RenderTargetData_vftable;
    if (apArg1->pDepthStencilBuffer != 0)
    {
        apArg1->pDepthStencilBuffer->Release(apArg2);
    }
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->Free(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_Render_RenderBuffer_RenderTargetData_scalar_deleting_dtor

// @f4 0x14204ebf0  bscore/BSTArray.inl:584
namespace ns_BSTArray_Add_SFRendererInitializedEvent {
// src: PC_PDB_2019 0x14204ebf0

struct SFRendererInitializedEvent;

// The engine's dynamic array.  The allocator's block sits at the start, the
// element count (BSTArrayBase) behind it.
template <class T, class Alloc>
class BSTArray
{
public:
    unsigned int Add(const T& aValue);

    Alloc allocator;      // +0x00: data, capacity
    BSTArrayBase base;    // +0x10: size
};

template <class T, class Alloc>
unsigned int BSTArray<T, Alloc>::Add(const T& aValue)
{
    BSTArrayAllocatorFunctor<Alloc> functor(&allocator);
    const unsigned int index = base.AddUninitialized(functor, allocator.capacity, sizeof(T));
    if (index != (unsigned int)-1)
    {
        T* pItem = (T*)allocator.data + index;
        if (pItem)
            *pItem = aValue;
    }
    return index;
}

template class BSTArray<BSTEventSink<SFRendererInitializedEvent>*, BSTArrayHeapAllocator>;
}   // namespace ns_BSTArray_Add_SFRendererInitializedEvent

// @f4 0x14204ec50  bscore/BSTArray.inl:731
// Element type of the array; only its pointer is ever stored.
struct BhkNPCollisionObject;

// A BSTArray of bhkNPCollisionObject pointers: the heap block followed by the element count.
struct BhkNPCollisionObjectPtrArray {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTArray_AddUninitialized_SFRendererInitializedEvent(BhkNPCollisionObjectPtrArray* array)
{
    uint32_t currentCapacity = array->heap.capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(&array->heap);
    return array->base.AddUninitialized(allocator, currentCapacity, sizeof(BhkNPCollisionObject*));
}

// @f4 0x14204ecb0  Scaleform/src/render/Render_Image.h:1157
extern uint64_t Scaleform_GetCurrentThreadId(void);

uint8_t Scaleform_Render_TextureManager_CanCreateTextureCurrentThread(int64_t self)
{
  int64_t currentThreadId;

  if (*(int64_t *)(self + 0x30) != 0) {
    currentThreadId = Scaleform_GetCurrentThreadId();
    if (currentThreadId != *(int64_t *)(self + 0x30)) {
      return 0;
    }
  }
  return 1;
}

// @f4 0x14204ece0  bscore/BSTArray.inl:1188
namespace ns_BSTArray_Clear_SFRendererInitializedEvent {
// BSTArray<BGSKeyword*, BSTArrayHeapAllocator>
struct BGSKeywordPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Empties the array; the element pointers need no destructor, so only the
// block is released, and only when freeMemory is set.
void BSTArray_Clear_SFRendererInitializedEvent(BGSKeywordPtrArray* array, bool abFreeMemory)
{
    if (array->data) {
        if (abFreeMemory) {
            array->Deallocate();
        }
        array->size = 0;
    }
}
}   // namespace ns_BSTArray_Clear_SFRendererInitializedEvent

// @f4 0x14204ed10  Scaleform/src/render/Render_Image.h:1150
namespace ns_Scaleform_Render_TextureManager_CreateDSBuffer {
// BGSActionData virtual slot 2: returns zero.
class BGSActionData {
public:
    virtual int Scaleform_Render_TextureManager_CreateDSBuffer();
};

int BGSActionData::Scaleform_Render_TextureManager_CreateDSBuffer() {
    return 0;
}
}   // namespace ns_Scaleform_Render_TextureManager_CreateDSBuffer

// @f4 0x14204ed20  bscore/BSTArray.inl:1452
// Empty stub: returns immediately without touching any state.
void BSTArray_DestructItems_SFRendererInitializedEvent() {
}

// @f4 0x14204ed30  Scaleform/src/render/Renderer2D.h:92
namespace ns_Scaleform_Render_Renderer2D_Display_ContextImpl {
extern uint64_t Scaleform_Render_ContextImpl_RTHandle_GetRenderEntry(uint64_t);
extern void Scaleform_Render_Renderer2D_Display(uint64_t, uint64_t);

void Scaleform_Render_Renderer2D_Display_ContextImpl(uint64_t self,uint64_t hroot)
{
  uint64_t renderEntry;

  renderEntry = Scaleform_Render_ContextImpl_RTHandle_GetRenderEntry((uint64_t)(hroot));
  Scaleform_Render_Renderer2D_Display((uint64_t)(self), (uint64_t)(renderEntry));
  return;
}
}   // namespace ns_Scaleform_Render_Renderer2D_Display_ContextImpl

// @f4 0x14204ed60  Scaleform/src/render/Render_Image.h:1170
// Empty stub: returns immediately without touching any state.
void Scaleform_Render_TextureManager_EndScene() {
}

// @f4 0x14204ed70  Scaleform/src/kernel/SF_Atomic.h:831
typedef volatile long atomic_long_t;

// Scaleform::AtomicOps<int>::ExchangeAdd_NoSync
// src: PC_PDB_2019 0x14204ed70
// Atomically adds val to *p and returns the value previously stored there.
int Scaleform_AtomicInt_int_ExchangeAdd_NoSync(int volatile* p, int val)
{
    return _InterlockedExchangeAdd((atomic_long_t*)p, val);
}

// @f4 0x14204ed80  Scaleform/src/kernel/SF_Atomic.h:715
// src: PC_PDB_2019 0x14204ed80
// Scaleform::AtomicOps<int>::ExchangeAdd_NoSync(int volatile* p, int val)
int Scaleform_AtomicOps_int_ExchangeAdd_NoSync(volatile long* p, int val)
{
    return _InterlockedExchangeAdd(p, val);
}

// @f4 0x14204ed90  Scaleform/src/render/Render_Image.h:1179
// Slot 60 of NiFloatInterpolator (RTTI): always returns true.
int Scaleform_Render_TextureManager_GetDrawableImageFormat()
{
    return 1;
}

// @f4 0x14204eda0  Scaleform/src/kernel/SF_RefCount.h:530
namespace ns_Scaleform_Ptr_Scaleform_Render_HAL_GetPtr {
struct Obj
{
    void* f;
    void* Scaleform_Ptr_Scaleform_Render_HAL_GetPtr();
};

void* Obj::Scaleform_Ptr_Scaleform_Render_HAL_GetPtr()
{
    return f;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_Render_HAL_GetPtr

// @f4 0x14204edb0  Scaleform/src/kernel/SF_RefCount.h:530
namespace ns_Scaleform_Ptr_Scaleform_Render_TextureManager_GetPtr {
struct Obj
{
    void* f;
    void* Scaleform_Ptr_Scaleform_Render_TextureManager_GetPtr();
};

void* Obj::Scaleform_Ptr_Scaleform_Render_TextureManager_GetPtr()
{
    return f;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_Render_TextureManager_GetPtr

// @f4 0x14204edc0  Scaleform/src/render/Render_Context.h:207
namespace ns_Scaleform_Render_ContextImpl_DisplayHandle_GetRenderEntry {
void Scaleform_Render_ContextImpl_RTHandle_GetRenderEntry();

void Scaleform_Render_ContextImpl_DisplayHandle_GetRenderEntry(void)
{
    Scaleform_Render_ContextImpl_RTHandle_GetRenderEntry();
    return;
}
}   // namespace ns_Scaleform_Render_ContextImpl_DisplayHandle_GetRenderEntry

// @f4 0x14204edd0  Scaleform/src/render/render_buffer.h:107
// Stand-in for the object whose layout is not yet in the shared headers:
// the only known member is a pointer at offset 0x20.
class Object20
{
public:
    char unk00;
    char unk01;
    char unk02;
    char unk03;
    char unk04;
    char unk05;
    char unk06;
    char unk07;
    char unk08;
    char unk09;
    char unk0A;
    char unk0B;
    char unk0C;
    char unk0D;
    char unk0E;
    char unk0F;
    char unk10;
    char unk11;
    char unk12;
    char unk13;
    char unk14;
    char unk15;
    char unk16;
    char unk17;
    char unk18;
    char unk19;
    char unk1A;
    char unk1B;
    char unk1C;
    char unk1D;
    char unk1E;
    char unk1F;
    void * unk20;

    void * Scaleform_Render_RenderBuffer_GetRenderTargetData();
};

// Scaleform_Render_RenderBuffer_GetRenderTargetData: returns the pointer stored at offset 0x20 of the object.
void * Object20::Scaleform_Render_RenderBuffer_GetRenderTargetData()
{
    return this->unk20;
}

// @f4 0x14204ede0  Scaleform/src/render/Render_Image.h:1136
namespace ns_Scaleform_Render_TextureManager_GetTextureFormatSupport {
// BGSActionData virtual slot 2: returns zero.
class BGSActionData {
public:
    virtual int Scaleform_Render_TextureManager_GetTextureFormatSupport();
};

int BGSActionData::Scaleform_Render_TextureManager_GetTextureFormatSupport() {
    return 0;
}
}   // namespace ns_Scaleform_Render_TextureManager_GetTextureFormatSupport

// @f4 0x14204edf0  Scaleform/src/render/d3d1x/D3D1x_Texture.h:224
namespace ns_Scaleform_Render_D3D1x_TextureManager_IsDrawableImageFormat {
// src: PC_PDB_2019 0x14204edf0
//
// TextureManager::IsDrawableImageFormat: the drawable formats are a short
// contiguous run of the format enum, so a subtraction followed by an unsigned
// bound test answers whether the format is one of them.

namespace Scaleform
{
namespace Render
{
enum ImageFormat
{
	kImageFormat_None = 0
};

namespace D3D1x
{
class TextureManager
{
public:
	virtual bool IsDrawableImageFormat(ImageFormat format) const;
};

bool TextureManager::IsDrawableImageFormat(ImageFormat format) const
{
	return (unsigned int)(format - 1) <= 1;
}
}
}
}
}   // namespace ns_Scaleform_Render_D3D1x_TextureManager_IsDrawableImageFormat

// @f4 0x14204ee00  Scaleform/src/render/Render_Image.h:1140
// Constant affirmative answer for the interior-cell world location query.
bool Scaleform_Render_TextureManager_IsNonPow2Supported()
{
    return true;
}

// @f4 0x14204ee10  bscore/BSTArray.inl:1478
namespace ns_BSTArray_MoveItems_SFRendererInitializedEvent {
// BSTArray<char*, BSTArrayHeapAllocator>
struct CharPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTArray_MoveItems_SFRendererInitializedEvent(CharPtrArray* array, uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    array->MoveItems(array->data, aiDestIndex, aiSrcIndex, aiCount, sizeof(char*));
}
}   // namespace ns_BSTArray_MoveItems_SFRendererInitializedEvent

// @f4 0x14204ee40  bscore/bstevent.h:207
namespace ns_BSTEventSource_SFRendererInitializedEvent_Notify {
void BSSpinLock_Lock(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

template <class T>
inline T Min(T a, T b) { return a < b ? a : b; }

// A BSTArray of pointers on the heap allocator.  src: RTTI (BSTArray layout)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin()
    {
        T* first = nullptr;
        if (size) {
            first = static_cast<T*>(data);
        }
        return BSTArrayIterator<T>(first);
    }
    BSTArrayIterator<T> end()
    {
        T* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<T*>(data) + size;
        }
        return BSTArrayIterator<T>(last);
    }

    uint32_t GetItemIndex(const T& item) const
    {
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < size && index == (uint32_t)-1; ++i) {
            if (static_cast<T*>(data)[i] == item) {
                index = i;
            }
        }
        return index;
    }

    void Add(const T& item)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != (uint32_t)-1) {
            T* slot = static_cast<T*>(data) + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    void Clear()
    {
        if (data) {
            size = 0;
        }
    }

    void RemoveFast(uint32_t index)
    {
        uint32_t moved = 1;
        uint32_t count = size - index - 1;
        if (count < moved) {
            moved = count;
        }
        MoveItems(data, index, size - moved, moved, sizeof(T));
        --size;
    }
};

class UnknownEvent;
class Unknown;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink {
public:
    virtual ~UnknownSink();
    virtual int ProcessEvent(const UnknownEvent* event, Unknown* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink*> sinks;
    BSTArray<UnknownSink*> pendingRegisters;
    BSTArray<UnknownSink*> pendingUnregisters;
    int8_t notifying;

    void BSTEventSource_SFRendererInitializedEvent_Notify(const UnknownEvent* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown::BSTEventSource_SFRendererInitializedEvent_Notify(const UnknownEvent* arEvent)
{
    BSSpinLock_Lock(&lock, nullptr);
    if (!notifying && pendingRegisters.size) {
        for (auto& sink : pendingRegisters) {
            if (sinks.GetItemIndex(sink) == (uint32_t)-1) {
                sinks.Add(sink);
            }
        }
        pendingRegisters.Clear();
    }
    ++notifying;
    for (auto& sink : sinks) {
        if (!pendingUnregisters.size || pendingUnregisters.GetItemIndex(sink) == (uint32_t)-1) {
            if (sink->ProcessEvent(arEvent, this)) {
                break;
            }
        }
    }
    if (!--notifying && pendingUnregisters.size) {
        for (auto& sink : pendingUnregisters) {
            uint32_t index = sinks.GetItemIndex(sink);
            if (index != (uint32_t)-1) {
                sinks.RemoveFast(index);
            }
        }
        pendingUnregisters.Clear();
    }
    lock.Unlock();
}
}   // namespace ns_BSTEventSource_SFRendererInitializedEvent_Notify

// @f4 0x14204f140  Scaleform/src/render/Render_Matrix2x4.h:764
namespace ns_Scaleform_Render_Matrix2x4_float_Prepend {
namespace Scaleform
{
namespace Render
{

template<typename T>
class Matrix2x4
{
public:
    // Multiplies m in before this matrix (this = this * m).
    // src: PC_PDB_2019 0x14204f140
    Matrix2x4& Prepend(const Matrix2x4& m)
    {
        T sx = M[0][0];
        T shx = M[0][1];
        T shy = M[1][0];
        T sy = M[1][1];

        M[0][0] = sx * m.M[0][0] + shx * m.M[1][0];
        M[1][0] = shy * m.M[0][0] + sy * m.M[1][0];
        M[0][1] = sx * m.M[0][1] + shx * m.M[1][1];
        M[1][1] = shy * m.M[0][1] + sy * m.M[1][1];
        M[1][2] = 0;
        M[0][2] = 0;
        M[0][3] = sx * m.M[0][3] + shx * m.M[1][3] + M[0][3];
        M[1][3] = shy * m.M[0][3] + sy * m.M[1][3] + M[1][3];
        return *this;
    }

    T M[2][4];
};

template Matrix2x4<float>& Matrix2x4<float>::Prepend(const Matrix2x4<float>& m);

}
}
}   // namespace ns_Scaleform_Render_Matrix2x4_float_Prepend

// @f4 0x14204f220  bscore/BSTArray.inl:1146
namespace ns_BSTArray_RemoveFast_SFRendererInitializedEvent {
struct SFRendererInitializedEvent;


template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    void RemoveFast(unsigned int aiIndex, unsigned int aiHowMany);
};

// src: PC_PDB_2019 0x14204f220
template <>
void BSTArray<BSTEventSink<SFRendererInitializedEvent>*, BSTArrayHeapAllocator>::RemoveFast(unsigned int aiIndex, unsigned int aiHowMany)
{
    unsigned int tailCount = size - aiIndex - aiHowMany;
    unsigned int moveCount = tailCount < aiHowMany ? tailCount : aiHowMany;
    MoveItems(data, aiIndex, size - moveCount, moveCount, sizeof(BSTEventSink<SFRendererInitializedEvent>*));
    size -= aiHowMany;
}
}   // namespace ns_BSTArray_RemoveFast_SFRendererInitializedEvent

// @f4 0x14204f2c0  Scaleform/src/render/d3d1x/D3D1x_HAL.h:57
namespace ns_Scaleform_Render_D3D1x_HALInitParams_SetTextureManager {
struct HALInitParams;

struct HALInitParams
{
    uint8_t pad0[0x18];
    void* pTextureManager; // +0x18
    void SetTextureManager(void* apArg2);
};

void Scaleform_RefCountImpl_AddRef(void*, void*);
void Scaleform_RefCountImpl_Release(void*);

void HALInitParams::SetTextureManager(void* manager)
{
    if (manager != 0)
    {
        Scaleform_RefCountImpl_AddRef(manager, manager);
    }
    if (pTextureManager != 0)
    {
        Scaleform_RefCountImpl_Release(pTextureManager);
    }
    pTextureManager = manager;
}
}   // namespace ns_Scaleform_Render_D3D1x_HALInitParams_SetTextureManager

// @f4 0x14204f490  Scaleform/src/render/d3d1x/D3D1x_Texture.h:186
namespace ns_Scaleform_Render_D3D1x_TextureManager_getDefaultMappedTexture {
// src: PC_PDB_2019 0x14204f490

namespace Scaleform
{
	namespace Render
	{
		class MappedTextureBase
		{
		public:
			virtual ~MappedTextureBase();
		};

		class MappedTexture : public MappedTextureBase
		{
		};

		class TextureManager
		{
		public:
			virtual ~TextureManager();

		private:
			// State of the shared texture manager below the Direct3D 11 members.
			unsigned __int8 State[168]; // 0x08
		};

		namespace D3D1x
		{
			class TextureManager : public Scaleform::Render::TextureManager
			{
			public:
				virtual MappedTextureBase& getDefaultMappedTexture();

			private:
				void*         pDevice;        // 0xB0
				void*         pDeviceContext; // 0xB8
				MappedTexture MappedTexture0; // 0xC0
			};
		}
	}
}

Scaleform::Render::MappedTextureBase& Scaleform::Render::D3D1x::TextureManager::getDefaultMappedTexture()
{
	return MappedTexture0;
}
}   // namespace ns_Scaleform_Render_D3D1x_TextureManager_getDefaultMappedTexture

// @f4 0x14204f4a0  Scaleform/src/render/Render_Image.h:1220
// Constant affirmative answer for the interior-cell world location query.
bool Scaleform_Render_TextureManager_isScanlineCompatible()
{
    return true;
}

// @f4 0x14204f4b0  bsmenu/win32/BSScaleformRenderer_Win32.cpp:32
extern uint8_t BSGraphics_gRenderer[];
extern void BSGraphics_Renderer_Lock(uint64_t);
extern void BSGraphics_Renderer_Unlock(uint64_t);
extern uint64_t Scaleform_Render_TextureManager_mapTexture_uint(uint64_t, uint64_t, uint64_t, uint64_t);

uint64_t BSScaleformTextureManager_mapTexture(uint64_t self,uint64_t p,uint32_t mipLevel,uint32_t levelCount)
{
  uint64_t uint;

  BSGraphics_Renderer_Lock((uint64_t)(BSGraphics_gRenderer));
  uint = Scaleform_Render_TextureManager_mapTexture_uint((uint64_t)(self), (uint64_t)(p), (uint64_t)(mipLevel), (uint64_t)(levelCount));
  BSGraphics_Renderer_Unlock((uint64_t)(BSGraphics_gRenderer));
  return uint;
}

// @f4 0x14204f520  Scaleform/src/render/Render_Image.h:1223
namespace ns_Scaleform_Render_TextureManager_mapTexture_BSScaleformRenderer_Win32 {
struct TextureManager;
struct Texture;

struct TextureManager
{
    virtual void vf0();
    virtual void CreateTexture();
    virtual void GetTextureFormatSupport();
    virtual void GetTextureUseCaps();
    virtual void IsNonPow2Supported();
    virtual void CreateDepthStencilSurface();
    virtual void CreateDSBuffer();
    virtual void CanCreateTextureCurrentThread();
    virtual void ProcessQueues();
    virtual void BeginFrame();
    virtual void EndFrame();
    virtual void BeginScene();
    virtual void EndScene();
    virtual void GetDrawableImageFormat();
    virtual void IsDrawableImageFormat();
    virtual void GetImageSwizzler();
    virtual void processTextureKillList();
    virtual void processInitTextures();
    virtual void getTextureFormat();
    virtual void isScanlineCompatible();
    virtual void vf20();
    virtual void vf21(Texture*, int, int);
};

struct Texture
{
    uint8_t pad0[0x3c];
    unsigned char MipLevels; // +0x3c
};


void Scaleform_Render_TextureManager_mapTexture_BSScaleformRenderer_Win32(TextureManager* apArg1, Texture* p)
{
    apArg1->vf21(p, 0, p->MipLevels);
}
}   // namespace ns_Scaleform_Render_TextureManager_mapTexture_BSScaleformRenderer_Win32

// @f4 0x14204f540  bsmenu/win32/BSScaleformRenderer_Win32.cpp:40
namespace ns_BSScaleformTextureManager_unmapTexture {
extern void* BSGraphics_gRenderer;

void BSGraphics_Renderer_Lock(void* state);
void Scaleform_Render_TextureManager_unmapTexture(void* self, void* arg, uint8_t flag);
void BSGraphics_Renderer_Unlock(void* state);

void BSScaleformTextureManager_unmapTexture(void* self, void* ptexture, bool applyUpdate)
{
    uint8_t savedFlag = applyUpdate;
    void* savedArg = ptexture;

    BSGraphics_Renderer_Lock(&BSGraphics_gRenderer);
    Scaleform_Render_TextureManager_unmapTexture(self, savedArg, savedFlag);
    BSGraphics_Renderer_Unlock(&BSGraphics_gRenderer);
}
}   // namespace ns_BSScaleformTextureManager_unmapTexture

// @f4 0x142b14f60  Scaleform/src/kernel/sf_array.h:100
extern float Scaleform_Render_Matrix3x4_float_Identity[3][4];

// src: reasoned name (static initializer: zero a global 3x4 float matrix, then set its diagonal to 1)
void InitIdentityMatrix()
{
    for (int row = 0; row < 3; ++row)
        for (int col = 0; col < 4; ++col)
            Scaleform_Render_Matrix3x4_float_Identity[row][col] = 0.0f;
    Scaleform_Render_Matrix3x4_float_Identity[0][0] = 1.0f;
    Scaleform_Render_Matrix3x4_float_Identity[1][1] = 1.0f;
    Scaleform_Render_Matrix3x4_float_Identity[2][2] = 1.0f;
}
