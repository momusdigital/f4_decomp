// Functions of game/interface/FlatScreenModel in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include <new>
#include "BSFixedString.h"
#include "BSSpinLock.h"
#include "MemoryManager.h"
#include "BSTEventSource.h"
#include "BSTEventSink.h"
#include "types/UI.h"
#include "types/NiCamera.h"
#include "enums/Interface3D.h"

// @f4 0x140a01e60  game/interface/FlatScreenModel.cpp:66
namespace ns_FlatScreenModel_dtor {
// solved-twin starting_draft (f4decomp maintainers), ported by TW-twin-1 (kylechoidev)

extern "C" void* FlatScreenModel_vftable;
extern "C" void* BSTEventSink_UIAdvanceMenusFunctionCompleteEvent_vftable;
extern "C" void* BSTSingletonSDMBase_pinstanceS_UIAdvanceMenusFunctionCompleteEvent;
extern "C" void* BSTSingletonSDMBase_pinstanceS_BSModelDB;
extern "C" void* BSTSingletonSDMBase_pinstanceS_FlatScreenModel;
extern "C" void BSTEventSource_UIAdvanceMenusFunctionCompleteEvent_UnregisterSink(void* source, void* sink);
extern "C" void* Interface3D_Renderer_GetByName(void* name);
extern "C" void Interface3D_Renderer_Release(void* renderer);
extern "C" bool BSResource_EntryDBBaseUtil_ReleaseEntryAction(void* entry);
extern "C" void BSResource_EntryQueue_Push_NiNode(void* queue, void* entry);
extern "C" void BSFixedString_dtor(void* str);

// src: PC_PDB_2019 0x140a02f50
struct FlatScreenModel
{
    ~FlatScreenModel();
};

// src: PC_PDB_2019 0x140a01e60
FlatScreenModel::~FlatScreenModel()
{
    *(void**)this = &FlatScreenModel_vftable;

    void* source = BSTSingletonSDMBase_pinstanceS_UIAdvanceMenusFunctionCompleteEvent;
    if (source)
        BSTEventSource_UIAdvanceMenusFunctionCompleteEvent_UnregisterSink((char*)source + 0x10, this);

    void* name = this + 0x10;
    void* renderer = Interface3D_Renderer_GetByName(name);
    if (renderer)
        Interface3D_Renderer_Release(renderer);

    void* entry = *(void**)(this + 0x18);
    if (entry) {
        void* db = BSTSingletonSDMBase_pinstanceS_BSModelDB;
        if (BSResource_EntryDBBaseUtil_ReleaseEntryAction(entry)) {
            uint32_t current = *(uint32_t*)((char*)db + 0x8b700);
            const uint32_t* pCurrent = &current;
            const uint32_t& previous = *pCurrent + 0x1ff;
            void* queue = (char*)db + 0x88700 + (size_t)(previous % 0x200) * 24;
            BSResource_EntryQueue_Push_NiNode(queue, entry);
        }
    }

    BSFixedString_dtor(name);
    *(void**)this = &BSTEventSink_UIAdvanceMenusFunctionCompleteEvent_vftable;
    BSTSingletonSDMBase_pinstanceS_FlatScreenModel = 0;
}
}   // namespace ns_FlatScreenModel_dtor

// @f4 0x140a01f30  game/interface/FlatScreenModel.cpp:76
// A named render target of the interface (enabled flag at +0x4c).
class UIRenderTarget
{
public:
    char m_pad[0x4c];
    bool enabled;  // +0x4c
};


UIRenderTarget* Interface3D_Renderer_GetByName(const BSFixedString& name);
bool UI_CustomRendererHasQuads(UI* ui, const BSFixedString& menuName);
void Interface3D_Renderer_Enable(UIRenderTarget* target, bool flag);
void Interface3D_Renderer_Disable(UIRenderTarget* target);

extern UI* BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;

// src: RTTI (FlatScreenModel vtable, slot 1)
class FlatScreenModel
{
public:
    int ProcessEvent(const void* event, void* source);

    char m_pad[0x10];
    BSFixedString menuName;  // +0x10
};

// src: reasoned name (event sink slot). Turns the menu's render target on or off to follow whether the menu is open.
int FlatScreenModel::ProcessEvent(const void* event, void* source)
{
    UIRenderTarget* target = Interface3D_Renderer_GetByName(menuName);
    if (target)
    {
        bool open = UI_CustomRendererHasQuads(BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer, menuName);
        if (open != target->enabled)
        {
            if (open)
                Interface3D_Renderer_Enable(target, false);
            else
                Interface3D_Renderer_Disable(target);
        }
    }
    return 0;
}

// @f4 0x140a01fb0  game/interface/FlatScreenModel.cpp:100
namespace ns_FlatScreenModel_InitModel {
class NiNode;

// src: modding community (NiPoint3)
struct NiPoint3
{
    NiPoint3(float x, float y, float z) : x(x), y(y), z(z) {}

    float x;
    float y;
    float z;
};

// src: RTTI (NiAVObject); layout src: modding community. Only the members used here are named.
class NiAVObject
{
public:
    virtual ~NiAVObject();
    virtual void    DeleteThis();
    virtual void    GetRTTI();
    virtual void    Unk03();
    virtual NiNode* IsNode();

    void IncRefCount() { _InterlockedIncrement(&refCount); }
    void DecRefCount()
    {
        long count = _InterlockedDecrement(&refCount);
        if (count == 0)
            DeleteThis();
    }

    volatile long refCount;     // 0x08
    uint8_t       unk0C[0x54];
    NiPoint3      translate;    // 0x60, local translation
};

// src: RTTI (NiNode)
class NiNode : public NiAVObject
{
};

// src: modding community (NiUpdateData)
struct NiUpdateData
{
    NiUpdateData() : time(0.0f), camera(NULL), unk10(NULL), flags(0) {}

    float    time;
    NiCamera*    camera;
    void*    unk10;
    uint32_t flags;
};

void NiAVObject_Update(NiAVObject* object, NiUpdateData* data); // updates the object's world data

struct Renderer
{
    uint8_t unk00[0x53];
    bool    bPostAA;
};


Renderer* Interface3D_Renderer_GetByName(BSFixedString* slot);
void            Interface3D_Renderer_MainScreen_SetScreenAttached3D(Renderer* effect, NiNode* target);
void            Interface3D_Renderer_Offscreen_SetDisplayMode(Renderer* effect, uint32_t unk1, uint32_t unk2, const char* name);
void            Interface3D_Renderer_MainScreen_EnableScreenAttached3DMasking(Renderer* effect, const char* first, const char* second);
void            Interface3D_Renderer_Offscreen_SetPostEffect(Renderer* effect, uint32_t unk);
void            Interface3D_Renderer_MainScreen_SetBackgroundMode(Renderer* effect, bool unk);
void            Interface3D_Renderer_Offscreen_SetRenderTargetSize(Renderer* effect, uint32_t unk);

// Setting values (the value fields of consecutive game settings).
extern float       fUIFlatModel_TranslateX_uValue_str;
extern float       fUIFlatModel_TranslateY_uValue_str;
extern float       fUIFlatModel_TranslateZ_uValue_str;
extern const char* sFlatModelMaterial_uValue_str;
extern const char* sFlatModelMaterial_Shadow_uValue_str;
extern const char* sFlatModelMesh_Shadow_uValue_str;

struct EffectRoot
{
    uint8_t     unk00[0x20];
    NiAVObject* object; // 0x20
};

struct FlatScreenModel
{
    void FlatScreenModel_InitModel();

    uint8_t     unk00[0x10];
    BSFixedString  CustomRendererName;  // 0x10
    EffectRoot* root;  // 0x18
};

// Positions the root node from the settings and configures the effect attached to it.
void FlatScreenModel::FlatScreenModel_InitModel()
{
    NiNode* node = root->object->IsNode();
    if (node)
        node->IncRefCount();

    node->translate = NiPoint3(fUIFlatModel_TranslateX_uValue_str, fUIFlatModel_TranslateY_uValue_str, fUIFlatModel_TranslateZ_uValue_str);

    NiUpdateData data;
    NiAVObject_Update(node, &data);

    Renderer* effect = Interface3D_Renderer_GetByName(&CustomRendererName);
    Interface3D_Renderer_MainScreen_SetScreenAttached3D(effect, node);
    Interface3D_Renderer_Offscreen_SetDisplayMode(effect, Interface3D::SM_SCREEN_ATTACHED, 0, sFlatModelMaterial_uValue_str);
    Interface3D_Renderer_MainScreen_EnableScreenAttached3DMasking(effect, sFlatModelMesh_Shadow_uValue_str, sFlatModelMaterial_Shadow_uValue_str);
    Interface3D_Renderer_Offscreen_SetPostEffect(effect, Interface3D::PE_HUD_GLASS);
    effect->bPostAA = true;
    Interface3D_Renderer_MainScreen_SetBackgroundMode(effect, false);
    Interface3D_Renderer_Offscreen_SetRenderTargetSize(effect, Interface3D::OM_FULL_FRAME);

    node->DecRefCount();
}
}   // namespace ns_FlatScreenModel_InitModel

// @f4 0x140a020f0  bscore/bstarrayalg.h:197
namespace ns_Find_UIAdvanceMenusFunctionCompleteEvent_ArrayEqualFunctor {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray find, one instance of the template). Returns the index of the first item at or
// after start equal to item, or -1.
int32_t Find_UIAdvanceMenusFunctionCompleteEvent_ArrayEqualFunctor(const PointerArray* arArray, void* const& arValue, uint32_t aiStartIndex)
{
    int32_t index = -1;
    for (uint32_t i = aiStartIndex; i < arArray->size && index == -1; ++i) {
        if (static_cast<void* const*>(arArray->data)[i] == arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_UIAdvanceMenusFunctionCompleteEvent_ArrayEqualFunctor

// @f4 0x140a02140  bscore/bstarrayalg.h:220
namespace ns_Find_BSTEventSink_UIAdvanceMenusFunctionCompleteEvent {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray find, one instance of the template). Returns the index of the first item equal to
// item, or -1.
int32_t Find_BSTEventSink_UIAdvanceMenusFunctionCompleteEvent(const PointerArray* arArray, void* const& arValue)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < arArray->size && index == -1; ++i) {
        if (static_cast<void* const*>(arArray->data)[i] == arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTEventSink_UIAdvanceMenusFunctionCompleteEvent

// @f4 0x140a02190  bscore/bstsingleton.h:186
namespace ns_BSTSingletonSDM_InitSDM_UIAdvanceMenusFunctionCompleteEvent {
struct LazyStatic;
struct LazyResult;
struct LazyArgument;

LazyResult* BSTGlobalEvent_EventSource_UIAdvanceMenusFunctionCompleteEvent_ctor(LazyStatic* object, LazyArgument* argument);  // sets up the static object

extern LazyStatic BSTSingletonSDMOpStaticBuffer_cBuffer_UIAdvanceMenusFunctionCompleteEvent;   // the static object
extern LazyResult* BSTSingletonSDMBase_pinstanceS_UIAdvanceMenusFunctionCompleteEvent;  // the cached result

// src: reasoned name (one instance of a lazy initializer). Sets up the static object with the argument the first
// time.
void BSTSingletonSDM_InitSDM_UIAdvanceMenusFunctionCompleteEvent(LazyArgument* aArg1)
{
    if (!BSTSingletonSDMBase_pinstanceS_UIAdvanceMenusFunctionCompleteEvent) {
        BSTSingletonSDMBase_pinstanceS_UIAdvanceMenusFunctionCompleteEvent = BSTGlobalEvent_EventSource_UIAdvanceMenusFunctionCompleteEvent_ctor(&BSTSingletonSDMOpStaticBuffer_cBuffer_UIAdvanceMenusFunctionCompleteEvent, aArg1);
    }
}
}   // namespace ns_BSTSingletonSDM_InitSDM_UIAdvanceMenusFunctionCompleteEvent

// @f4 0x140a021c0  bscore/bstsingleton.h:111
namespace ns_BSTSingletonSDMBase_InitSDM_UIAdvanceMenusFunctionCompleteEvent {
struct LazyStatic;
struct LazyResult;
struct LazyArgument;

LazyResult* BSTGlobalEvent_EventSource_UIAdvanceMenusFunctionCompleteEvent_ctor(LazyStatic* object, LazyArgument* argument);  // sets up the static object

extern LazyStatic BSTSingletonSDMOpStaticBuffer_cBuffer_UIAdvanceMenusFunctionCompleteEvent;   // the static object
extern LazyResult* BSTSingletonSDMBase_pinstanceS_UIAdvanceMenusFunctionCompleteEvent;  // the cached result

// src: reasoned name (one instance of a lazy initializer). Sets up the static object with the argument the first
// time.
void BSTSingletonSDMBase_InitSDM_UIAdvanceMenusFunctionCompleteEvent(LazyArgument* aArg1)
{
    if (!BSTSingletonSDMBase_pinstanceS_UIAdvanceMenusFunctionCompleteEvent) {
        BSTSingletonSDMBase_pinstanceS_UIAdvanceMenusFunctionCompleteEvent = BSTGlobalEvent_EventSource_UIAdvanceMenusFunctionCompleteEvent_ctor(&BSTSingletonSDMOpStaticBuffer_cBuffer_UIAdvanceMenusFunctionCompleteEvent, aArg1);
    }
}
}   // namespace ns_BSTSingletonSDMBase_InitSDM_UIAdvanceMenusFunctionCompleteEvent

// @f4 0x140a021f0  bscore/bstarrayalg.h:305
namespace ns_IsInArray_UIAdvanceMenusFunctionCompleteEvent_ArrayEqualFunctor {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray contains, one instance of the template). Whether some item equals item.
bool IsInArray_UIAdvanceMenusFunctionCompleteEvent_ArrayEqualFunctor(const PointerArray* arArray, void* const& arValue)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < arArray->size && index == -1; ++i) {
        if (static_cast<void* const*>(arArray->data)[i] == arValue) {
            index = i;
        }
    }
    return index != -1;
}
}   // namespace ns_IsInArray_UIAdvanceMenusFunctionCompleteEvent_ArrayEqualFunctor

// @f4 0x140a02250  bscore/bstarrayalg.h:310
namespace ns_IsInArray_BSTEventSink_UIAdvanceMenusFunctionCompleteEvent {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray contains, one instance of the template). Whether some item equals item.
bool IsInArray_BSTEventSink_UIAdvanceMenusFunctionCompleteEvent(const PointerArray* arArray, void* const& arValue)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < arArray->size && index == -1; ++i) {
        if (static_cast<void* const*>(arArray->data)[i] == arValue) {
            index = i;
        }
    }
    return index != -1;
}
}   // namespace ns_IsInArray_BSTEventSink_UIAdvanceMenusFunctionCompleteEvent

// @f4 0x140a022b0  bscore/BSTGlobalEvent.h:58
namespace ns_BSTGlobalEvent_RegisterSink_UIAdvanceMenusFunctionCompleteEvent {
// 0x140a022b0: lazy singleton accessor; stand-ins bind data by DAT_ symbols (L1/L10).
extern "C" void* BSTSingletonSDMBase_pinstanceS_UIAdvanceMenusFunctionCompleteEvent;
extern "C" char BSTSingletonSDMOpStaticBuffer_cBuffer_UIAdvanceMenusFunctionCompleteEvent;
extern "C" void* BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer;
extern "C" void* BSTGlobalEvent_EventSource_UIAdvanceMenusFunctionCompleteEvent_ctor(void*, void*);
extern "C" void BSTEventSource_UIAdvanceMenusFunctionCompleteEvent_RegisterSink(void*, void*);

void BSTGlobalEvent_RegisterSink_UIAdvanceMenusFunctionCompleteEvent(void* apSink) {
    void* p = BSTSingletonSDMBase_pinstanceS_UIAdvanceMenusFunctionCompleteEvent;
    if (!p) {
        p = BSTGlobalEvent_EventSource_UIAdvanceMenusFunctionCompleteEvent_ctor(&BSTSingletonSDMOpStaticBuffer_cBuffer_UIAdvanceMenusFunctionCompleteEvent, (char*)BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer + 0x10);
        BSTSingletonSDMBase_pinstanceS_UIAdvanceMenusFunctionCompleteEvent = p;
    }
    BSTEventSource_UIAdvanceMenusFunctionCompleteEvent_RegisterSink((char*)p + 0x10, apSink);
}
}   // namespace ns_BSTGlobalEvent_RegisterSink_UIAdvanceMenusFunctionCompleteEvent

// @f4 0x140a02320  bscore/BSTArray.inl:43
namespace ns_BSTArray_ctor_UIAdvanceMenusFunctionCompleteEvent {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_UIAdvanceMenusFunctionCompleteEvent(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_ctor_UIAdvanceMenusFunctionCompleteEvent

// @f4 0x140a02350  bscore/bstevent.h:126
namespace ns_BSTEventSource_UIAdvanceMenusFunctionCompleteEvent_ctor {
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
struct LockedLists140A02350 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140A02350();
};

// Starts unlocked with empty lists.
LockedLists140A02350::LockedLists140A02350() : flag(false)
{
}
}   // namespace ns_BSTEventSource_UIAdvanceMenusFunctionCompleteEvent_ctor

// @f4 0x140a02550  bscore/BSTArray.inl:155
namespace ns_BSTArray_dtor_UIAdvanceMenusFunctionCompleteEvent {
struct BSTEventSinkUIAdvanceMenusFunctionCompleteEvent;  // BSTEventSink<UIAdvanceMenusFunctionCompleteEvent>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<UIAdvanceMenusFunctionCompleteEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkUIAdvanceMenusFunctionCompleteEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_UIAdvanceMenusFunctionCompleteEvent();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkUIAdvanceMenusFunctionCompleteEventPtrArray::BSTArray_dtor_UIAdvanceMenusFunctionCompleteEvent()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_dtor_UIAdvanceMenusFunctionCompleteEvent

// @f4 0x140a025a0
namespace ns_BSTEventSource_UIAdvanceMenusFunctionCompleteEvent_dtor {
extern "C" void BSTArrayBase_dtor(void *base);
extern "C" void BSTArrayHeapAllocator_dtor(void *allocator);

struct ArrayStub
{
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct ObjectStub
{
    void *unk00;
    ArrayStub first;
    ArrayStub second;
    ArrayStub third;

    // src: reasoned name - releases and reinitialises the three array members from last to first.
    void BSTEventSource_UIAdvanceMenusFunctionCompleteEvent_dtor();
};

static void DestroyOne(ArrayStub *array)
{
    if (array->allocator.data != 0) {
        array->allocator.Deallocate();
        array->base.size = 0;
    }

    BSTArrayBase_dtor(&array->base);
    BSTArrayHeapAllocator_dtor(&array->allocator);
}

void ObjectStub::BSTEventSource_UIAdvanceMenusFunctionCompleteEvent_dtor()
{
    DestroyOne(&this->third);
    DestroyOne(&this->second);
    DestroyOne(&this->first);
}
}   // namespace ns_BSTEventSource_UIAdvanceMenusFunctionCompleteEvent_dtor

// @f4 0x140a026a0
extern void BSTEventSource_UIAdvanceMenusFunctionCompleteEvent_dtor(void *pEventSource);
extern const void *BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable[];
extern unsigned __int64 BSTSingletonSDMBase_pinstanceS_UIAdvanceMenusFunctionCompleteEvent;

void BSTGlobalEvent_EventSource_UIAdvanceMenusFunctionCompleteEvent_dtor(void *pThis)
{
    BSTEventSource_UIAdvanceMenusFunctionCompleteEvent_dtor((char *)pThis + 0x10);
    *(const void **)pThis = BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable;
    BSTSingletonSDMBase_pinstanceS_UIAdvanceMenusFunctionCompleteEvent = 0;
}

// @f4 0x140a026f0
namespace ns_BSTEventSink_UIAdvanceMenusFunctionCompleteEvent_scalar_deleting_dtor {
// The game's heap: a lazily initialised singleton (state 2 = ready).
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

struct UIAdvanceMenusFunctionCompleteEvent;

// src: RTTI (BSTEventSink<UIAdvanceMenusFunctionCompleteEvent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}

	void* BSTEventSink_UIAdvanceMenusFunctionCompleteEvent_scalar_deleting_dtor(unsigned int flags);
};

template <>
void* BSTEventSink<UIAdvanceMenusFunctionCompleteEvent>::BSTEventSink_UIAdvanceMenusFunctionCompleteEvent_scalar_deleting_dtor(unsigned int flags)
{
	this->BSTEventSink::~BSTEventSink();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_BSTEventSink_UIAdvanceMenusFunctionCompleteEvent_scalar_deleting_dtor

// @f4 0x140a02740
namespace ns_BSTGlobalEvent_EventSource_scalar_deleting_dtor_UIAdvanceMenusFunctionCompleteEvent {
extern void* BSTSingletonSDMBase_pinstanceS_UIAdvanceMenusFunctionCompleteEvent;
extern const void* const BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable[];
void BSTEventSource_UIAdvanceMenusFunctionCompleteEvent_dtor(void* object);
extern unsigned char MemoryManager_Instance_cbuffer[];
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* allocator, int* initializationState);
void MemoryManager_Deallocate(void* allocator, void* storage, bool aligned);

// src: RTTI EventSourceOfUIAdvanceMenusFunctionCompleteEvent; REASONED destroys the object and conditionally releases its storage.
void* DeleteEventSourceOfUIAdvanceMenusFunctionCompleteEvent(void* object, uint32_t flags) {
    BSTEventSource_UIAdvanceMenusFunctionCompleteEvent_dtor(static_cast<unsigned char*>(object) + 0x10);
    *static_cast<const void* const**>(object) = BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable;
    BSTSingletonSDMBase_pinstanceS_UIAdvanceMenusFunctionCompleteEvent = nullptr;
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_BSTGlobalEvent_EventSource_scalar_deleting_dtor_UIAdvanceMenusFunctionCompleteEvent

// @f4 0x140a027b0
namespace ns_FlatScreenModel_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void FlatScreenModel_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* FlatScreenModel_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    FlatScreenModel_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_FlatScreenModel_scalar_deleting_dtor

// @f4 0x140a02810  bscore/BSTArray.inl:584
namespace ns_BSTArray_Add_UIAdvanceMenusFunctionCompleteEvent {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t BSTArray_Add_UIAdvanceMenusFunctionCompleteEvent(PointerArray* array, void* const& aValue) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xffffffff) {
        void** elements = static_cast<void**>(array->allocator.data);
        void** slot = &elements[index];
        if (slot) {
            *slot = aValue;
        }
    }
    return index;
}
}   // namespace ns_BSTArray_Add_UIAdvanceMenusFunctionCompleteEvent

// @f4 0x140a02870  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_UIAdvanceMenusFunctionCompleteEvent {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray<T*>::AddUninitialized, one instance of the template). Makes room for one more item
// through the heap allocator's functor and returns its index, or -1.
uint32_t BSTArray_AddUninitialized_UIAdvanceMenusFunctionCompleteEvent(PointerArray* array)
{
    uint32_t capacity = array->capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(array);
    return array->AddUninitialized(functor, capacity, sizeof(void*));
}
}   // namespace ns_BSTArray_AddUninitialized_UIAdvanceMenusFunctionCompleteEvent

// @f4 0x140a028b0  bscore/BSTArray.inl:1188
namespace ns_BSTArray_Clear_UIAdvanceMenusFunctionCompleteEvent {
struct BSTEventSinkUIAdvanceMenusFunctionCompleteEvent;  // BSTEventSink<UIAdvanceMenusFunctionCompleteEvent>

// BSTArray<BSTEventSink<UIAdvanceMenusFunctionCompleteEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkUIAdvanceMenusFunctionCompleteEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkUIAdvanceMenusFunctionCompleteEventPtrArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_Clear_UIAdvanceMenusFunctionCompleteEvent

// @f4 0x140a02910  bscore/bstsingleton.h:197
namespace ns_BSTSingletonSDM_KillSDM_UIAdvanceMenusFunctionCompleteEvent {
// BSTGlobalEvent::EventSource<UIAdvanceMenusFunctionCompleteEvent>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceUIAdvanceMenusFunctionCompleteEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceUIAdvanceMenusFunctionCompleteEvent();
};

extern BSTGlobalEvent_EventSourceUIAdvanceMenusFunctionCompleteEvent* BSTSingletonSDMBase_pinstanceS_UIAdvanceMenusFunctionCompleteEvent_global;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSTGlobalEvent::EventSource<UIAdvanceMenusFunctionCompleteEvent>,BSTSingletonSDMOpStaticBuffer>
struct BSTGlobalEvent_EventSourceUIAdvanceMenusFunctionCompleteEventSingleton {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceUIAdvanceMenusFunctionCompleteEventSingleton::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_UIAdvanceMenusFunctionCompleteEvent_global) {
        BSTSingletonSDMBase_pinstanceS_UIAdvanceMenusFunctionCompleteEvent_global->~BSTGlobalEvent_EventSourceUIAdvanceMenusFunctionCompleteEvent();
        BSTSingletonSDMBase_pinstanceS_UIAdvanceMenusFunctionCompleteEvent_global = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDM_KillSDM_UIAdvanceMenusFunctionCompleteEvent

// @f4 0x140a02940  bscore/bstsingleton.h:128
namespace ns_BSTSingletonSDMBase_KillSDM_UIAdvanceMenusFunctionCompleteEvent {
// BSTGlobalEvent::EventSource<UIAdvanceMenusFunctionCompleteEvent>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceUIAdvanceMenusFunctionCompleteEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceUIAdvanceMenusFunctionCompleteEvent();
};

extern BSTGlobalEvent_EventSourceUIAdvanceMenusFunctionCompleteEvent* BSTSingletonSDMBase_pinstanceS_UIAdvanceMenusFunctionCompleteEvent_global;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<UIAdvanceMenusFunctionCompleteEvent>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<UIAdvanceMenusFunctionCompleteEvent>>>>
struct BSTGlobalEvent_EventSourceUIAdvanceMenusFunctionCompleteEventSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceUIAdvanceMenusFunctionCompleteEventSDMBase::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_UIAdvanceMenusFunctionCompleteEvent_global) {
        BSTSingletonSDMBase_pinstanceS_UIAdvanceMenusFunctionCompleteEvent_global->~BSTGlobalEvent_EventSourceUIAdvanceMenusFunctionCompleteEvent();
        BSTSingletonSDMBase_pinstanceS_UIAdvanceMenusFunctionCompleteEvent_global = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDMBase_KillSDM_UIAdvanceMenusFunctionCompleteEvent

// @f4 0x140a02970  bscore/BSTArray.inl:1478
namespace ns_BSTArray_MoveItems_UIAdvanceMenusFunctionCompleteEvent {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray<T*>::MoveItems, one instance of the template). Moves count items from srcIndex to
// destIndex inside the block.
void BSTArray_MoveItems_UIAdvanceMenusFunctionCompleteEvent(PointerArray* array, uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    array->MoveItems(array->data, aiDestIndex, aiSrcIndex, aiCount, sizeof(void*));
}
}   // namespace ns_BSTArray_MoveItems_UIAdvanceMenusFunctionCompleteEvent

// @f4 0x140a029a0  bscore/BSTGlobalEvent.h:123
namespace ns_BSTGlobalEvent_EventSource_ProcessEvent_UIAdvanceMenusFunctionCompleteEvent {
// What an event sink tells its source after an event.  src: modding community (Buffout 4 PDB)
enum BSEventNotifyControl {
    BSEventNotifyControl_Continue = 0,
    BSEventNotifyControl_Stop = 1
};



struct UIAdvanceMenusFunctionCompleteEvent;

namespace BSTGlobalEvent {
// Sent when the singletons are torn down.  src: RTTI
struct KillSDMEvent;
}

// The source of KillSDM events.  src: RTTI
template <>
class BSTEventSource<BSTGlobalEvent::KillSDMEvent> {
public:
    // BSTEventSource<BSTGlobalEvent::KillSDMEvent>::UnregisterSink  // src: modding community (Buffout 4 PDB)
    void UnregisterSink(BSTEventSink<BSTGlobalEvent::KillSDMEvent>* sink);
};

namespace BSTGlobalEvent {
// The global source of one event type: a singleton that removes itself when the singletons are torn down.
// src: RTTI
template <class Event>
class EventSource : public BSTEventSink<KillSDMEvent> {
public:
    BSEventNotifyControl ProcessEvent(KillSDMEvent& event, BSTEventSource<KillSDMEvent>* source);
};
}

extern BSTGlobalEvent::EventSource<UIAdvanceMenusFunctionCompleteEvent >* BSTSingletonSDMBase_pinstanceS_UIAdvanceMenusFunctionCompleteEvent_global;  // the singleton, in a static buffer

// src: modding community (Buffout 4 PDB)
template <>
BSEventNotifyControl BSTGlobalEvent::EventSource<UIAdvanceMenusFunctionCompleteEvent >::ProcessEvent(KillSDMEvent& arEvent,
                                                                     BSTEventSource<KillSDMEvent>* apEventSource)
{
    apEventSource->UnregisterSink(this);
    if (BSTSingletonSDMBase_pinstanceS_UIAdvanceMenusFunctionCompleteEvent_global) {
        BSTSingletonSDMBase_pinstanceS_UIAdvanceMenusFunctionCompleteEvent_global->~EventSource();
        BSTSingletonSDMBase_pinstanceS_UIAdvanceMenusFunctionCompleteEvent_global = nullptr;
    }
    return BSEventNotifyControl_Continue;
}
}   // namespace ns_BSTGlobalEvent_EventSource_ProcessEvent_UIAdvanceMenusFunctionCompleteEvent

// @f4 0x140a02a40  bscore/bstevent.h:131
namespace ns_BSTEventSource_UIAdvanceMenusFunctionCompleteEvent_RegisterSink {
extern "C" void BSSpinLock_Lock(BSSpinLock* lock, const char* name);

static inline void LockSpinLock(BSSpinLock& lock, const char* name = nullptr) {
    BSSpinLock_Lock(&lock, name);
}

static inline void UnlockSpinLock(BSSpinLock& lock) {
    lock.Unlock();
}

template <class T>
class BSTArray : public BSTArrayHeapAllocator {
public:
    BSTArrayBase base;

    static const uint32_t kInvalidIndex = 0xFFFFFFFFu;

    T* Data() const {
        return static_cast<T*>(data);
    }

    uint32_t Find(const T& value) const {
        uint32_t found = kInvalidIndex;
        uint32_t count = base.size;
        for (uint32_t i = 0; i < count && found == kInvalidIndex; ++i) {
            if (Data()[i] == value) {
                found = i;
            }
        }
        return found;
    }

    void Push(const T& value) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
        uint32_t idx = base.AddUninitialized(functor, capacity, sizeof(T));
        if (idx != kInvalidIndex) {
            T* slot = Data() + idx;
            if (slot != nullptr) {
                ::new (slot) T(value);
            }
        }
    }

    void RemoveFast(uint32_t index, uint32_t removeCount = 1) {
        uint32_t count = base.size;
        uint32_t tailCount = count - index - removeCount;
        uint32_t moveCount = (tailCount < removeCount) ? tailCount : removeCount;
        base.MoveItems(data, index, count - moveCount, moveCount, sizeof(T));
        base.size -= removeCount;
    }
};

struct BSTEventSink;

// BSTEventSource<T>  // src: modding community
class BSTEventSource {
public:
    BSSpinLock lock;
    BSTArray<BSTEventSink*> sinks;
    BSTArray<BSTEventSink*> pendingRegisters;
    BSTArray<BSTEventSink*> pendingUnregisters;
    uint8_t notifying;

    // BSTEventSource<T>::RegisterSink instantiation; exact owner unverified
    void BSTEventSource_UIAdvanceMenusFunctionCompleteEvent_RegisterSink(BSTEventSink* sink);
};

void BSTEventSource::BSTEventSource_UIAdvanceMenusFunctionCompleteEvent_RegisterSink(BSTEventSink* pSink) {
    if (!pSink) {
        return;
    }

    LockSpinLock(lock);

    if (notifying > 0) {
        if (pendingRegisters.Find(pSink) == BSTArray<BSTEventSink*>::kInvalidIndex) {
            pendingRegisters.Push(pSink);
        }
    } else {
        if (sinks.Find(pSink) == BSTArray<BSTEventSink*>::kInvalidIndex) {
            sinks.Push(pSink);
        }
    }

    uint32_t unregIdx = pendingUnregisters.Find(pSink);
    if (unregIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pendingUnregisters.RemoveFast(unregIdx);
    }

    UnlockSpinLock(lock);
}
}   // namespace ns_BSTEventSource_UIAdvanceMenusFunctionCompleteEvent_RegisterSink

// @f4 0x140a02bf0  bscore/BSTArray.inl:1146
namespace ns_BSTArray_RemoveFast_UIAdvanceMenusFunctionCompleteEvent {
void BSTArray_RemoveFast_UIAdvanceMenusFunctionCompleteEvent(void* storage, uint32_t aiIndex, uint32_t aiHowMany)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - aiIndex - aiHowMany;
    const uint32_t moved = remaining < aiHowMany ? remaining : aiHowMany;
    array->elements.MoveItems(array->allocator.data, aiIndex, array->elements.size - moved,
                              moved, 8);
    array->elements.size -= aiHowMany;
}
}   // namespace ns_BSTArray_RemoveFast_UIAdvanceMenusFunctionCompleteEvent

// @f4 0x140a02c50  bscore/bstevent.h:166
namespace ns_BSTEventSource_UIAdvanceMenusFunctionCompleteEvent_UnregisterSink {
extern "C" {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void BSTArray_RemoveFast_UIAdvanceMenusFunctionCompleteEvent(void* array, uint32_t index, uint32_t count);
}

static inline void LockSpinLock(BSSpinLock& lock, const char* name = nullptr) {
    BSSpinLock_Lock(&lock, name);
}

static inline void UnlockSpinLock(BSSpinLock& lock) {
    lock.Unlock();
}

template <class T>
class BSTArray : public BSTArrayHeapAllocator {
public:
    BSTArrayBase base;

    static const uint32_t kInvalidIndex = 0xFFFFFFFFu;

    T* Data() const {
        return static_cast<T*>(data);
    }

    uint32_t Find(const T& value) const {
        uint32_t found = kInvalidIndex;
        uint32_t count = base.size;
        for (uint32_t i = 0; i < count && found == kInvalidIndex; ++i) {
            if (Data()[i] == value) {
                found = i;
            }
        }
        return found;
    }

    void Push(const T& value) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
        uint32_t idx = base.AddUninitialized(functor, capacity, sizeof(T));
        if (idx != kInvalidIndex) {
            T* slot = Data() + idx;
            if (slot != nullptr) {
                ::new (slot) T(value);
            }
        }
    }

    void RemoveFast(uint32_t index, uint32_t removeCount = 1) {
        uint32_t count = base.size;
        uint32_t tailCount = count - index - removeCount;
        uint32_t moveCount = removeCount;
        if (tailCount < moveCount) {
            moveCount = tailCount;
        }
        base.MoveItems(data, index, count - moveCount, moveCount, sizeof(T));
        base.size -= removeCount;
    }
};

struct BSTEventSink;

// BSTEventSource<T>::UnregisterSink instantiation; exact owner unverified
class BSTEventSource {
public:
    BSSpinLock lock;
    BSTArray<BSTEventSink*> sinks;
    BSTArray<BSTEventSink*> pendingRegisters;
    BSTArray<BSTEventSink*> pendingUnregisters;
    uint8_t notifying;

    void BSTEventSource_UIAdvanceMenusFunctionCompleteEvent_UnregisterSink(BSTEventSink* sink);
};

void BSTEventSource::BSTEventSource_UIAdvanceMenusFunctionCompleteEvent_UnregisterSink(BSTEventSink* pSink) {
    if (!pSink) {
        return;
    }

    LockSpinLock(lock);

    if (notifying > 0) {
        if (pendingUnregisters.Find(pSink) == BSTArray<BSTEventSink*>::kInvalidIndex) {
            pendingUnregisters.Push(pSink);
        }
    } else {
        uint32_t sinkIdx = sinks.Find(pSink);
        if (sinkIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
            BSTArray_RemoveFast_UIAdvanceMenusFunctionCompleteEvent(&sinks, sinkIdx, 1);
        }
    }

    uint32_t regIdx = pendingRegisters.Find(pSink);
    if (regIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pendingRegisters.RemoveFast(regIdx);
    }

    UnlockSpinLock(lock);
}
}   // namespace ns_BSTEventSource_UIAdvanceMenusFunctionCompleteEvent_UnregisterSink

// @f4 0x142a77850  Scaleform/src/kernel/sf_array.h:61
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
