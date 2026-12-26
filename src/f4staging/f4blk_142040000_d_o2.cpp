// src/f4staging/f4blk_142040000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSFixedString.h"
#include "BSTArray.h"
#include <new>
#include <memory>
#include <stdint.h>
#include <intrin.h>

// @f4 0x14204d000
namespace f4m_14204d000 {
// The block of a BSTSmallArray: up to N bytes stored inline, else on the heap.  src: RTTI (class key)
template <uint32_t N>
class BSTSmallArrayHeapAllocator
{
public:
    void* GetData() { return (capacity & 0x80000000) ? (void*)local : heap; }
    uint32_t GetCapacity() const { return capacity & ~0x80000000; }

    uint32_t capacity;          // 0x00: high bit set = stored inline
    union
    {
        void* heap;
        char local[N];
    };                          // 0x08
};

struct EntryArray_14204d000 : public BSTSmallArrayHeapAllocator<0x200>
{
    BSTArrayBase base;          // 0x208
};

uint32_t FUN_14204d000(EntryArray_14204d000* array, void* object)
{
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<0x200> > functor(array);
    uint32_t index = array->base.AddUninitialized(functor, array->GetCapacity(), sizeof(void*));
    if (index != 0xFFFFFFFF)
    {
        void** entry = &((void**)array->GetData())[index];
        if (entry)
            *entry = object;
    }
    return index;
}
}   // namespace f4m_14204d000

// @f4 0x14204d0d0
namespace f4m_14204d0d0 {
// src: PC_PDB_2019 0x14204d0d0
// BSTArray<BSFixedString, BSTArrayHeapAllocator>::ForEach<<lambda> >(lambda&) const

namespace BSContainer
{
enum ForEachResult
{
    kForEachResultStop = 0,
    kForEachResultContinue = 1
};
}

// One queued message: its vtable, its name and the message type.
struct QueuedMessage
{
    void* pVtbl;              // +0x00
    BSFixedString name;       // +0x08
    unsigned int type;        // +0x10
};

// The queue's list of message pointers. The high bit of the capacity word says the items are
// held in the object itself at +0x10 instead of in a heap block; the count follows that block.
struct MessageStore
{
    unsigned int pad00;               // +0x000
    unsigned int pad04;               // +0x004
    unsigned int capacity;            // +0x008
    unsigned int pad0c;               // +0x00c
    union
    {
        QueuedMessage** heapData;     // +0x010
        char inlineBlock[0x200];      // +0x010
    } u;
    unsigned int count;               // +0x210

    bool empty() const
    {
        return count == 0;
    }
    QueuedMessage** data() const
    {
        return (capacity & 0x80000000u) ? (QueuedMessage**)u.inlineBlock : u.heapData;
    }
    QueuedMessage** begin() const
    {
        return empty() ? 0 : data();
    }
    QueuedMessage** end() const
    {
        return empty() ? 0 : data() + count;
    }
};

// The lambda ForEach is instantiated on: it records whether the named message is queued.
struct MatchMessage
{
    bool* pResult;                    // +0x00
    void* pArray;                     // +0x08
    unsigned int* pType;              // +0x10
    MessageStore* pQueue;             // +0x18
};

struct ArrayLayout : BSTArrayHeapAllocator, BSTArrayBase
{
    bool empty() const
    {
        return size == 0;
    }
    BSFixedString const* begin() const
    {
        return empty() ? 0 : (BSFixedString const*)data;
    }
    BSFixedString const* end() const
    {
        return empty() ? 0 : (BSFixedString const*)data + size;
    }
};

extern "C" int FUN_14204d0d0(ArrayLayout const* self, MatchMessage const& functor)
{
    BSFixedString const* it = self->begin();
    BSFixedString const* stop = self->end();
    BSContainer::ForEachResult result = BSContainer::kForEachResultContinue;
    for (; it != stop; ++it)
    {
        unsigned int type = *functor.pType;
        bool found = false;

        MessageStore const* store = functor.pQueue;
        QueuedMessage** cur = store->begin();
        QueuedMessage** curEnd = store->end();
        for (; cur != curEnd; ++cur)
        {
            if (it->QLength() != 0)
            {
                if ((*cur)->name.pData != it->pData)
                    continue;
            }
            if ((*cur)->type == type)
            {
                found = true;
                break;
            }
        }

        *functor.pResult = found;
        result = *functor.pResult
            ? BSContainer::kForEachResultStop : BSContainer::kForEachResultContinue;
        if (result != BSContainer::kForEachResultContinue)
            break;
    }
    return result;
}
}   // namespace f4m_14204d0d0

// @f4 0x14204d1f0
namespace f4m_14204d1f0 {
namespace BSContainer {
enum ForEachResult {
    kStop = 0,
    kContinue = 1
};
}

class BSFixedString {
public:
    uint32_t QLength() const;
    bool operator==(const BSFixedString& rhs) const { return data == rhs.data; }
    bool operator!=(const BSFixedString& rhs) const { return data != rhs.data; }

    const char* data;
};

class UIMessage {
public:
    uint64_t unk00;
    BSFixedString menuName;
    uint32_t type;
};

template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    struct Data {
        union {
            void* heap;
            char local[N];
        };
    };

    void* GetData() const {
        return local ? (void*)data.local : data.heap;
    }

    uint32_t capacity : 31;
    uint32_t local : 1;
    Data data;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    class const_iterator {
    public:
        const_iterator(const T* ptr) : ptr(ptr) {}
        bool operator!=(const const_iterator& rhs) const { return ptr != rhs.ptr; }
        const_iterator& operator++() { ++ptr; return *this; }
        const T& operator*() const { return *ptr; }

        const T* ptr;
    };

    const_iterator begin() const {
        return const_iterator(size == 0 ? static_cast<const T*>(0) : static_cast<const T*>(this->GetData()));
    }

    const_iterator end() const {
        return const_iterator(size == 0 ? static_cast<const T*>(0) : static_cast<const T*>(this->GetData()) + size);
    }

    template <class Functor>
    BSContainer::ForEachResult ForEach(Functor& functor) const;
};

namespace {
struct FindUIMessageFunc {
    const BSFixedString& menuName;
    uint32_t type;
    bool found;

    BSContainer::ForEachResult operator()(const std::unique_ptr<UIMessage>& msg) {
        if ((menuName.QLength() == 0 || msg->menuName == menuName) && msg->type == type) {
            found = true;
            return BSContainer::kStop;
        }
        return BSContainer::kContinue;
    }
};
}

// src: PC_PDB_2019 0x14204d1f0
template <>
template <>
BSContainer::ForEachResult
BSTArray<std::unique_ptr<UIMessage>, BSTSmallArrayHeapAllocator<512> >::ForEach<FindUIMessageFunc>(
    FindUIMessageFunc& functor) const
{
    BSContainer::ForEachResult result = BSContainer::kContinue;
    for (const_iterator it = begin(), last = end(); it != last; ++it) {
        result = functor(*it);
        if (result == BSContainer::kStop) {
            break;
        }
    }
    return result;
}
}   // namespace f4m_14204d1f0

// @f4 0x14204d350
namespace f4m_14204d350 {
uint64_t FUN_141b42170(uint64_t);

uint64_t FUN_14204d350(uint64_t *argument1,int64_t *argument2)

{
  int value1;
  
  value1 = (int)(FUN_141b42170((uint64_t)(*argument1)));
  if (((value1 == 0) || (*(int64_t *)(*argument2 + 8) == *(int64_t *)*argument1)) &&
     (*(int *)(*argument2 + 0x10) == *(int *)(argument1 + 1))) {
    *(uint8_t *)((int64_t)argument1 + 0xc) = 1;
    return 0;
  }
  return 1;
}
}   // namespace f4m_14204d350

// @f4 0x14204d5b0
namespace f4m_14204d5b0 {
// Forward declarations for callees
void FUN_14204db50(void* thisptr);  // BSScaleformRenderer::ClearRenderTargets // src: PDB 1.10.155
void FUN_14210ec90(void* pObject);  // Scaleform::RefCountImpl::Release // src: PDB 1.10.155
void FUN_14204e400(void* thisptr);  // BSTEventSource<SFRendererInitializedEvent>::~BSTEventSource // src: PDB 1.10.155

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
void __fastcall FUN_14204d5b0(BSScaleformRenderer* thisptr) {
    FUN_14204db50(thisptr);

    void** pRenderConfig = &thisptr->spRenderConfig.pObject;
    if (*pRenderConfig != nullptr) {
        FUN_14210ec90(*pRenderConfig);
    }
    *pRenderConfig = nullptr;
    void** pRenderer = &thisptr->spRenderer.pObject;
    if (*pRenderer != nullptr) {
        FUN_14210ec90(*pRenderer);
    }
    *pRenderer = nullptr;
    void** pTextureManager = &thisptr->spTextureManager.pObject;
    if (*pTextureManager != nullptr) {
        FUN_14210ec90(*pTextureManager);
    }
    *pTextureManager = nullptr;
    if (*pRenderConfig != nullptr) {
        FUN_14210ec90(*pRenderConfig);
    }
    if (*pRenderer != nullptr) {
        FUN_14210ec90(*pRenderer);
    }

    FUN_14204e400(thisptr);
}
}   // namespace f4m_14204d5b0

// @f4 0x14204d8e0
namespace f4m_14204d8e0 {
// Engine helpers, named by their entry-point addresses.
extern "C" void* FUN_142142290(void* arg);
extern "C" void* FUN_14213f610(void* arg);

// An object whose vtable is dispatched through here. The invoked slot is the
// seventh entry (byte offset 0x30).  src: vtable layout at the call site
struct SubObject {
    virtual void slot0() {}
    virtual void slot1() {}
    virtual void slot2() {}
    virtual void slot3() {}
    virtual void slot4() {}
    virtual void slot5() {}
    virtual void slot6() {}
};

// Owner object: the two interesting members sit at 0x58 and 0x60.
struct Owner {
    char pad[0x58];
    void* helperArg;
    SubObject* sub;
};

// Runs the two helpers in sequence, then dispatches the sub-object's vtable slot.
void FUN_14204d8e0(Owner* self) {
    FUN_14213f610(FUN_142142290(self->helperArg));
    self->sub->slot6();
}
}   // namespace f4m_14204d8e0

// @f4 0x14204d910
namespace f4m_14204d910 {
extern "C" unsigned long _tls_index;
extern __declspec(thread) char* DAT_146a8cb20;

namespace BSGraphics {
    void CheckCurrentThread();
}

extern char* DAT_1461ddc68;

class ScaleformRenderTarget {};
class SFRendererInitializedEvent {};

class ScaleformHAL {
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
class BSTEventSource {
public:
    char pad[0x58];
};

template <class T>
class ScaleformPtr {
public:
    T* ptr;
};

class BSScaleformRenderer : public BSTEventSource<SFRendererInitializedEvent> {
public:
    ScaleformPtr<ScaleformRenderTarget> spRenderer;       // 0x58
    ScaleformPtr<ScaleformHAL> spRenderConfig;            // 0x60
    ScaleformPtr<ScaleformRenderTarget> spTextureManager; // 0x68
    ScaleformRenderTarget* pRenderTargets[100];           // 0x70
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
    if (DAT_146a8cb20)
        st = (RenderState*)((char*)DAT_146a8cb20 + 0x1b70);
    else
        st = (RenderState*)((char*)DAT_1461ddc68 + 0x1b70);
    if (st->field_ac != 0 || st->field_b4 != 0xff) {
        st->flags |= 4u;
        st->field_ac = 0;
        st->field_b4 = 0xffu;
    }

    spRenderConfig.ptr->BeginFrame();
}
}   // namespace f4m_14204d910

// @f4 0x14204d990
namespace f4m_14204d990 {
struct Object;
class Type1_60;

struct Object
{
	char pad00[0x60];
	Type1_60* p60;
};

class Type1_60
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

extern char DAT_1461e0900[];
void FUN_141d1ebb0();
void FUN_141d11da0(void*);

void FUN_14204d990(Object* apThis)
{
	FUN_141d1ebb0();
	apThis->p60->V10();
	FUN_141d11da0(DAT_1461e0900);
}
}   // namespace f4m_14204d990

// @f4 0x14204da70
namespace f4m_14204da70 {
struct ID3D11View;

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
		ID3D11View* FUN_141d139b0(unsigned int auiTarget);
		ID3D11View* GetScaleformDepthSurfaceType(unsigned int auiTarget);
	};
}

// The render-target manager and renderer singletons (no symbols yet).
extern BSGraphics::RenderTargetManager g_14384fd30;
extern BSGraphics::Renderer g_1461e0900;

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
			HAL* FUN_1421422d0() const;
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
		const int target = g_14384fd30.QCurrentPlatformRenderTarget();
		if (!pRenderTargets[target])
		{
			Scaleform::Render::HAL* hal = spRenderer->FUN_1421422d0();
			const int depthTarget = g_14384fd30.QCurrentPlatformDepthStencilTarget();
			ID3D11View* color = g_1461e0900.FUN_141d139b0(target);
			ID3D11View* depth = g_1461e0900.GetScaleformDepthSurfaceType(depthTarget);
			pRenderTargets[target] = hal->CreateRenderTarget(color, depth);
		}
		spRenderer->FUN_1421422d0()->SetRenderTarget(pRenderTargets[target], false);
	}
}
}   // namespace f4m_14204da70

// @f4 0x14204db50
namespace f4m_14204db50 {
namespace Scaleform {
class MemoryHeap;
}
extern "C" Scaleform::MemoryHeap* DAT_146577eb0;
extern "C" const void* const DAT_142eaed60[];

struct ID3D11View {
    virtual long QueryInterface(const void* iid, void** object);
    virtual unsigned long AddRef();
    virtual unsigned long Release();
};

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
        vtable = DAT_142eaed60;
        renderTargetView = 0;
        depthStencilView = 0;
    }

    static void* operator new(size_t size) { return DAT_146577eb0->Alloc(size); }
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
}   // namespace f4m_14204db50

// @f4 0x14204dc70
namespace f4m_14204dc70 {
// The polymorphic object referenced by Owner::target has a virtual table whose
// entry at byte offset 0x308 (index 97) is the routine invoked here.
struct VTableTarget {
    virtual void slot00() = 0;
    virtual void slot01() = 0;
    virtual void slot02() = 0;
    virtual void slot03() = 0;
    virtual void slot04() = 0;
    virtual void slot05() = 0;
    virtual void slot06() = 0;
    virtual void slot07() = 0;
    virtual void slot08() = 0;
    virtual void slot09() = 0;
    virtual void slot10() = 0;
    virtual void slot11() = 0;
    virtual void slot12() = 0;
    virtual void slot13() = 0;
    virtual void slot14() = 0;
    virtual void slot15() = 0;
    virtual void slot16() = 0;
    virtual void slot17() = 0;
    virtual void slot18() = 0;
    virtual void slot19() = 0;
    virtual void slot20() = 0;
    virtual void slot21() = 0;
    virtual void slot22() = 0;
    virtual void slot23() = 0;
    virtual void slot24() = 0;
    virtual void slot25() = 0;
    virtual void slot26() = 0;
    virtual void slot27() = 0;
    virtual void slot28() = 0;
    virtual void slot29() = 0;
    virtual void slot30() = 0;
    virtual void slot31() = 0;
    virtual void slot32() = 0;
    virtual void slot33() = 0;
    virtual void slot34() = 0;
    virtual void slot35() = 0;
    virtual void slot36() = 0;
    virtual void slot37() = 0;
    virtual void slot38() = 0;
    virtual void slot39() = 0;
    virtual void slot40() = 0;
    virtual void slot41() = 0;
    virtual void slot42() = 0;
    virtual void slot43() = 0;
    virtual void slot44() = 0;
    virtual void slot45() = 0;
    virtual void slot46() = 0;
    virtual void slot47() = 0;
    virtual void slot48() = 0;
    virtual void slot49() = 0;
    virtual void slot50() = 0;
    virtual void slot51() = 0;
    virtual void slot52() = 0;
    virtual void slot53() = 0;
    virtual void slot54() = 0;
    virtual void slot55() = 0;
    virtual void slot56() = 0;
    virtual void slot57() = 0;
    virtual void slot58() = 0;
    virtual void slot59() = 0;
    virtual void slot60() = 0;
    virtual void slot61() = 0;
    virtual void slot62() = 0;
    virtual void slot63() = 0;
    virtual void slot64() = 0;
    virtual void slot65() = 0;
    virtual void slot66() = 0;
    virtual void slot67() = 0;
    virtual void slot68() = 0;
    virtual void slot69() = 0;
    virtual void slot70() = 0;
    virtual void slot71() = 0;
    virtual void slot72() = 0;
    virtual void slot73() = 0;
    virtual void slot74() = 0;
    virtual void slot75() = 0;
    virtual void slot76() = 0;
    virtual void slot77() = 0;
    virtual void slot78() = 0;
    virtual void slot79() = 0;
    virtual void slot80() = 0;
    virtual void slot81() = 0;
    virtual void slot82() = 0;
    virtual void slot83() = 0;
    virtual void slot84() = 0;
    virtual void slot85() = 0;
    virtual void slot86() = 0;
    virtual void slot87() = 0;
    virtual void slot88() = 0;
    virtual void slot89() = 0;
    virtual void slot90() = 0;
    virtual void slot91() = 0;
    virtual void slot92() = 0;
    virtual void slot93() = 0;
    virtual void slot94() = 0;
    virtual void slot95() = 0;
    virtual void slot96() = 0;
    virtual void slot97() = 0;
};

struct Owner {
    char         pad0[0x60];
    VTableTarget* target;                 // +0x60
    char         pad1[0x390 - 0x68];
    bool         completed;               // +0x390
};

void FUN_14204dc70(Owner* self) {
    self->target->slot97();
    self->completed = false;
}
}   // namespace f4m_14204dc70

// @f4 0x14204dce0
namespace f4m_14204dce0 {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t FUN_14204dce0(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_14204dce0

// @f4 0x14204dd30
namespace f4m_14204dd30 {
struct BSTEventSinkSFRendererInitializedEvent;  // BSTEventSink<SFRendererInitializedEvent>

// BSTArray<BSTEventSink<SFRendererInitializedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkSFRendererInitializedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item equal to key, or -1 when there is none.
uint32_t Find(BSTEventSinkSFRendererInitializedEventPtrArray& array, BSTEventSinkSFRendererInitializedEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkSFRendererInitializedEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_14204dd30

// @f4 0x14204dd80
namespace f4m_14204dd80 {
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
bool IsInArray(BSTEventSinkSFRendererInitializedEventPtrArray& array, BSTEventSinkSFRendererInitializedEvent*& key, BSTEventSinkSFRendererInitializedEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkSFRendererInitializedEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_14204dd80

// @f4 0x14204dde0
namespace f4m_14204dde0 {
struct BSTEventSinkSFRendererInitializedEvent;  // BSTEventSink<SFRendererInitializedEvent>

// BSTArray<BSTEventSink<SFRendererInitializedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkSFRendererInitializedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray(BSTEventSinkSFRendererInitializedEventPtrArray& array, BSTEventSinkSFRendererInitializedEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkSFRendererInitializedEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_14204dde0

// @f4 0x14204de40
namespace f4m_14204de40 {
extern "C" {
void FUN_141b10fd0(void* self);
void FUN_141b10d00(void* self);
}

// FUN_14204de40: construct the array allocator and base, then return it.
void* FUN_14204de40(void* array)
{
    FUN_141b10fd0(array);
    FUN_141b10d00((char*)array + 0x10);
    return array;
}
}   // namespace f4m_14204de40

// @f4 0x14204de80
namespace f4m_14204de80 {
// The array halves' constructors.  src: BSTArray.h note
void FUN_141b10fd0(BSTArrayHeapAllocator* allocator);
void FUN_141b10d00(BSTArrayBase* base);

// A heap array: the block, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;

    Array()
    {
        FUN_141b10fd0(&heap);
        FUN_141b10d00(&base);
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
}   // namespace f4m_14204de80

// @f4 0x14204df30
namespace f4m_14204df30 {
struct Object
{
    virtual void unknown000();
    virtual void unknown008();
};

struct ObjectSlot
{
    Object* object;
};

ObjectSlot* FUN_14204df30(ObjectSlot* slot, Object* object)
{
    if (object)
        object->unknown008();
    slot->object = object;
    return slot;
}
}   // namespace f4m_14204df30

// @f4 0x14204df90
namespace f4m_14204df90 {
struct Object;
void FUN_14210ebf0(Object* object);

// A reference-counted pointer.  src: reasoned name
struct ObjectPtr {
    Object* object;

    ObjectPtr* FUN_14204df90(Object* other);
};

// Takes a reference to the new object.
ObjectPtr* ObjectPtr::FUN_14204df90(Object* other)
{
    if (other)
        FUN_14210ebf0(other);
    object = other;
    return this;
}
}   // namespace f4m_14204df90

// @f4 0x14204dfe0
namespace f4m_14204dfe0 {
struct Object;
void FUN_14210ebf0(Object* object);

// A reference-counted pointer.  src: reasoned name
struct ObjectPtr {
    Object* object;

    ObjectPtr* FUN_14204dfe0(Object* other);
};

// Takes a reference to the new object.
ObjectPtr* ObjectPtr::FUN_14204dfe0(Object* other)
{
    if (other)
        FUN_14210ebf0(other);
    object = other;
    return this;
}
}   // namespace f4m_14204dfe0
