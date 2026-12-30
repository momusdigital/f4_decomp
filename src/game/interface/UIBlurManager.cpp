// Functions of game/interface/UIBlurManager in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <stdint.h>
#include "MemoryManager.h"
#include <new>
#include "BSSpinLock.h"
#include <intrin.h>
#include "BSTEventSource.h"
#include "BSTEventSink.h"

// @f4 0x1412b82e0  game/interface/UIBlurManager.cpp:28
namespace ns_UIBlurManager_dtor {
uint64_t DefaultObjectsReadyEvent_UnregisterSink();
uint64_t BSTEventSource_BlurEvent_UnregisterSink(uint64_t, uint64_t);

extern unsigned char UIBlurManager_vftable_DefaultObjectsReadyEvent[];
extern unsigned char UIBlurManager_vftable_BlurEvent[];
extern uint64_t BSTSingletonSDMBase_pinstanceS_BlurEvent;
extern unsigned char BSTEventSink_BlurEvent_vftable[];
extern unsigned char BSTEventSink_DefaultObjectsReadyEvent_Event_vftable[];
extern uint64_t BSTSingletonSDMBase_pinstanceS_UIBlurManager;

uint64_t UIBlurManager_dtor(uint64_t self)
{
    *reinterpret_cast<uint64_t*>(self) = reinterpret_cast<uintptr_t>(UIBlurManager_vftable_DefaultObjectsReadyEvent);
    *reinterpret_cast<uint64_t*>(self + 0x8) = reinterpret_cast<uintptr_t>(UIBlurManager_vftable_BlurEvent);
    DefaultObjectsReadyEvent_UnregisterSink();
    const uint64_t value4 = BSTSingletonSDMBase_pinstanceS_BlurEvent;
    if (value4 == 0) {
        *reinterpret_cast<uint64_t*>(self + 0x8) = reinterpret_cast<uintptr_t>(BSTEventSink_BlurEvent_vftable);
        *reinterpret_cast<uint64_t*>(self) = reinterpret_cast<uintptr_t>(BSTEventSink_DefaultObjectsReadyEvent_Event_vftable);
        BSTSingletonSDMBase_pinstanceS_UIBlurManager = 0;
        return reinterpret_cast<uintptr_t>(BSTEventSink_DefaultObjectsReadyEvent_Event_vftable);
    }
    BSTEventSource_BlurEvent_UnregisterSink((value4 + 16), self + 0x8);
    *reinterpret_cast<uint64_t*>(self + 0x8) = reinterpret_cast<uintptr_t>(BSTEventSink_BlurEvent_vftable);
    *reinterpret_cast<uint64_t*>(self) = reinterpret_cast<uintptr_t>(BSTEventSink_DefaultObjectsReadyEvent_Event_vftable);
    BSTSingletonSDMBase_pinstanceS_UIBlurManager = 0;
    return reinterpret_cast<uintptr_t>(BSTEventSink_DefaultObjectsReadyEvent_Event_vftable);
}
}   // namespace ns_UIBlurManager_dtor

// @f4 0x1412b8360  game/interface/UIBlurManager.cpp:36
char* BSTSingletonImplicit_BGSDefaultObjectManager_QInstance(char*);

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
uint32_t UIBlurManager_ProcessEvent(char* self)
{
    char* instance = BSTSingletonImplicit_BGSDefaultObjectManager_QInstance(self);
    char* v2 = *reinterpret_cast<char**>((instance + 0x6C8));
    *reinterpret_cast<char**>((self + 0x18)) = v2;
    return 0;
}

// @f4 0x1412b8390  game/interface/UIBlurManager.cpp:44
namespace ns_UIBlurManager_ProcessEvent_BlurEvent {
struct BlurEvent {
    enum BlurEventType : int {
        kStart = 0,
        kStop = 1,
    };

    BlurEventType eEventType;
};

enum BSEventNotifyControl : int {
    kBSEventNotifyControl_Continue = 0,
    kBSEventNotifyControl_Stop = 1,
};

template <class T>
class BSTEventSource;

class TESImageSpaceModifier;
class NiAVObject;

class ImageSpaceModifierInstanceForm {
public:
    static ImageSpaceModifierInstanceForm* Trigger(TESImageSpaceModifier*, float, NiAVObject*);  // 0x140396840
    static void Stop(TESImageSpaceModifier*);  // 0x140396c50
};

extern float real_3f800000;

class UIBlurManager {
public:
    virtual BSEventNotifyControl ProcessEvent(const BlurEvent& arEvent, BSTEventSource<BlurEvent>*);

private:
    char reserved0[8];
    TESImageSpaceModifier* pBlurEffect;
    unsigned int uiBlurCount;
    char reserved1[12];
};

// src: PC_PDB_2019 0x1412b8390
BSEventNotifyControl UIBlurManager::ProcessEvent(const BlurEvent& arEvent, BSTEventSource<BlurEvent>*)
{
    switch (arEvent.eEventType) {
    case BlurEvent::kStart:
        if (uiBlurCount == 0)
            ImageSpaceModifierInstanceForm::Trigger(pBlurEffect, real_3f800000, nullptr);
        ++uiBlurCount;
        break;
    case BlurEvent::kStop:
        if (uiBlurCount != 0 && --uiBlurCount == 0)
            ImageSpaceModifierInstanceForm::Stop(pBlurEffect);
        break;
    }

    return kBSEventNotifyControl_Continue;
}
}   // namespace ns_UIBlurManager_ProcessEvent_BlurEvent

// @f4 0x1412b83f0  game/interface/UIBlurManager.cpp:82
extern "C" void ImageSpaceModifierInstanceForm_Stop_TESImageSpaceModifier(void*);

struct Self {
    long long f0;
    long long f1;
    long long f2;
    void* ptr;
};

void UIBlurManager_StartSaveGame(Self* self)
{
    ImageSpaceModifierInstanceForm_Stop_TESImageSpaceModifier(self->ptr);
}

// @f4 0x1412b8400  game/interface/UIBlurManager.cpp:89
namespace ns_UIBlurManager_EndSaveGame {
class TESImageSpaceModifier;
struct UIBlurManager {
    char prefix[0x18];
    TESImageSpaceModifier* pBlurEffect;
    uint32_t uiBlurCount;
    void EndSaveGame() const;
};

struct Node;
Node* ImageSpaceModifierInstanceForm_Trigger(void* handle, float scale, void* argument);

void UIBlurManager::EndSaveGame() const
{
    if (uiBlurCount > 0)
        ImageSpaceModifierInstanceForm_Trigger(pBlurEffect, 1.0f, 0);
}
}   // namespace ns_UIBlurManager_EndSaveGame

// @f4 0x1412b8430  game/interface/UIBlurManager.cpp:60
namespace ns_UIBlurManager_IncrementBlurCount {
extern float real_3f800000;

void ImageSpaceModifierInstanceForm_Trigger(void* target, float a, bool b);

class TESImageSpaceModifier;
struct UIBlurManager
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    TESImageSpaceModifier* pBlurEffect;
    uint32_t uiBlurCount;
    void IncrementBlurCount();
};

void UIBlurManager::IncrementBlurCount()
{
    if (uiBlurCount == 0)
    {
        ImageSpaceModifierInstanceForm_Trigger(pBlurEffect, real_3f800000, false);
    }
    uiBlurCount++;
}
}   // namespace ns_UIBlurManager_IncrementBlurCount

// @f4 0x1412b84d0  bscore/bstarrayalg.h:197
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t Find_BlurEvent(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}

// @f4 0x1412b8520  bscore/bstarrayalg.h:220
namespace ns_Find_BSTEventSink_BlurEvent_BSTArrayHeapAllocator_BSTEventSink_BlurEvent {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t Find_BSTEventSink_BlurEvent_BSTArrayHeapAllocator_BSTEventSink_BlurEvent(PointerArray* arArray, void* const& arValue)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < arArray->size && index == -1; ++i) {
        if (arArray->elements[i] == arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTEventSink_BlurEvent_BSTArrayHeapAllocator_BSTEventSink_BlurEvent

// @f4 0x1412b8570  bscore/bstsingleton.h:186
namespace ns_BSTSingletonSDM_InitSDM_BlurEvent {
extern unsigned char BSTSingletonSDMOpStaticBuffer_cBuffer_BlurEvent[];
extern void* BSTSingletonSDMBase_pinstanceS_BlurEvent;
void* BSTGlobalEvent_EventSource_BlurEvent_ctor(void*, void*);

void BSTSingletonSDM_InitSDM_BlurEvent(void* aArg1)
{
    if (BSTSingletonSDMBase_pinstanceS_BlurEvent == 0)
    {
        BSTSingletonSDMBase_pinstanceS_BlurEvent = BSTGlobalEvent_EventSource_BlurEvent_ctor(BSTSingletonSDMOpStaticBuffer_cBuffer_BlurEvent, aArg1);
    }
}
}   // namespace ns_BSTSingletonSDM_InitSDM_BlurEvent

// @f4 0x1412b85a0  bscore/bstsingleton.h:111
extern unsigned char BSTSingletonSDMOpStaticBuffer_cBuffer_BlurEvent[];
extern void* BSTSingletonSDMBase_pinstanceS_BlurEvent;
void* BSTGlobalEvent_EventSource_BlurEvent_ctor(void*, void*);

void BSTSingletonSDMBase_InitSDM_BlurEvent(void* apArg1)
{
    if (BSTSingletonSDMBase_pinstanceS_BlurEvent == 0)
    {
        BSTSingletonSDMBase_pinstanceS_BlurEvent = BSTGlobalEvent_EventSource_BlurEvent_ctor(BSTSingletonSDMOpStaticBuffer_cBuffer_BlurEvent, apArg1);
    }
}

// @f4 0x1412b85d0  bscore/bstarrayalg.h:305
namespace ns_IsInArray_BlurEvent_ArrayEqualFunctor {
struct BSTEventSinkBlurEvent;  // BSTEventSink<BlurEvent>

// BSTArray<BSTEventSink<BlurEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBlurEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<BlurEvent>*, BSTEventSink<BlurEvent>*>: tells whether two items are the same.
struct BSTEventSinkBlurEventEqualFunctor {
    bool operator()(const BSTEventSinkBlurEvent* a, const BSTEventSinkBlurEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray(BSTEventSinkBlurEventPtrArray& arArray, BSTEventSinkBlurEvent*& arValue, BSTEventSinkBlurEventEqualFunctor& arFunctor)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (arFunctor(static_cast<BSTEventSinkBlurEvent**>(arArray.data)[i], arValue)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_BlurEvent_ArrayEqualFunctor

// @f4 0x1412b8630  bscore/bstarrayalg.h:310
namespace ns_IsInArray_BSTEventSink_BlurEvent {
struct BSTEventSinkBlurEvent;  // BSTEventSink<BlurEvent>

// BSTArray<BSTEventSink<BlurEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBlurEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray(BSTEventSinkBlurEventPtrArray& arArray, BSTEventSinkBlurEvent*& arValue)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkBlurEvent**>(arArray.data)[i] == arValue) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_BSTEventSink_BlurEvent

// @f4 0x1412b8700  bscore/BSTArray.inl:43
extern "C" {
void BSTArrayHeapAllocator_ctor(void* self);
void BSTArrayBase_ctor(void* self);
}

// BSTArray_BSTEventSink_BlurEvent_BSTArrayHeapAllocator_ctor: construct the array allocator and base, then return it.
void* BSTArray_BSTEventSink_BlurEvent_BSTArrayHeapAllocator_ctor(void* array)
{
    BSTArrayHeapAllocator_ctor(array);
    BSTArrayBase_ctor((char*)array + 0x10);
    return array;
}

// @f4 0x1412b8740  bscore/bstevent.h:126
namespace ns_BSTEventSource_BlurEvent_ctor {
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
struct LockedLists1412B8740 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists1412B8740();
};

// Starts unlocked with empty lists.
LockedLists1412B8740::LockedLists1412B8740() : flag(false)
{
}
}   // namespace ns_BSTEventSource_BlurEvent_ctor

// @f4 0x1412b8940  bscore/BSTArray.inl:155
namespace ns_BSTArray_BSTEventSink_BlurEvent_BSTArrayHeapAllocator_dtor {
struct BSTEventSinkBlurEvent;  // BSTEventSink<BlurEvent>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<BlurEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBlurEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_BSTEventSink_BlurEvent_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkBlurEventPtrArray::BSTArray_BSTEventSink_BlurEvent_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_BSTEventSink_BlurEvent_BSTArrayHeapAllocator_dtor

// @f4 0x1412b89a0
namespace ns_BSTEventSource_BlurEvent_dtor {
// BSTEventSource_BlurEvent_dtor: destructor body of a record holding three simple arrays; destroys them from
// last to first.

void BSTArrayBase_dtor(BSTArrayBase* a_base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* a_allocator);

struct SimpleArray
{
    ~SimpleArray()
    {
        if (allocator.data) {
            allocator.Deallocate();
            base.size = 0;
        }
        BSTArrayBase_dtor(&base);
        BSTArrayHeapAllocator_dtor(&allocator);
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct ArrayRecord
{
    void BSTEventSource_BlurEvent_dtor();

    void* unk00;
    SimpleArray first;
    SimpleArray second;
    SimpleArray third;
};

void ArrayRecord::BSTEventSource_BlurEvent_dtor()
{
    third.~SimpleArray();
    second.~SimpleArray();
    first.~SimpleArray();
}
}   // namespace ns_BSTEventSource_BlurEvent_dtor

// @f4 0x1412b8aa0
namespace ns_BSTGlobalEvent_EventSource_BlurEvent_dtor {
// vftable of BSTEventSink<BSTGlobalEvent::KillSDMEvent>.  src: RTTI
extern const void* const BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable[];
// The event source's singleton pointer.
extern void* BSTSingletonSDMBase_pinstanceS_BlurEvent;

struct LocalEventSource {
    const void* const* vftable;  // 00
    char pad08[8];
    char source[0x50];           // 10

    void BSTGlobalEvent_EventSource_BlurEvent_dtor();
};
// BSTEventSource destructor.
void BSTEventSource_BlurEvent_dtor(void* source);

// BSTGlobalEvent::EventSource<...> destructor: destroy the source, become a KillSDMEvent sink, clear the singleton.
void LocalEventSource::BSTGlobalEvent_EventSource_BlurEvent_dtor()
{
    BSTEventSource_BlurEvent_dtor(source);
    vftable = BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable;
    BSTSingletonSDMBase_pinstanceS_BlurEvent = NULL;
}
}   // namespace ns_BSTGlobalEvent_EventSource_BlurEvent_dtor

// @f4 0x1412b8b00
namespace ns_BSTEventSink_BlurEvent_scalar_deleting_dtor {
// The game's heap: a lazily initialised singleton (state 2 = ready).
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

struct BlurEvent;

// src: RTTI (BSTEventSink<BlurEvent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}

	void* BSTEventSink_BlurEvent_scalar_deleting_dtor(unsigned int flags);
};

template <>
void* BSTEventSink<BlurEvent>::BSTEventSink_BlurEvent_scalar_deleting_dtor(unsigned int flags)
{
	this->BSTEventSink::~BSTEventSink();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_BSTEventSink_BlurEvent_scalar_deleting_dtor

// @f4 0x1412b8b50
namespace ns_BSTEventSink_DefaultObjectsReadyEvent_Event_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

namespace DefaultObjectsReadyEvent {
    struct Event;
}

template <class TEvent> class BSTEventSink;

// src: RTTI (.?AV?$BSTEventSink@UEvent@DefaultObjectsReadyEvent@@@@)
template <>
class BSTEventSink<DefaultObjectsReadyEvent::Event> {
public:
    virtual ~BSTEventSink() {}
};

// src: RTTI (slot 0 of BSTEventSink<DefaultObjectsReadyEvent::Event>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTEventSink<DefaultObjectsReadyEvent::Event>* object, unsigned int flags)
{
    object->BSTEventSink<DefaultObjectsReadyEvent::Event>::~BSTEventSink();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_BSTEventSink_DefaultObjectsReadyEvent_Event_scalar_deleting_dtor

// @f4 0x1412b8ba0
namespace ns_BSTGlobalEvent_EventSource_BlurEvent_scalar_deleting_dtor {
// vftable of BSTEventSink<BSTGlobalEvent::KillSDMEvent>.  src: RTTI
extern const void* const BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable[];

// The global heap and its singleton state (2 = initialised).
extern char MemoryManager_Instance_cbuffer[];
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* heap, int* state);
void MemoryManager_Deallocate(void* heap, void* block, bool aligned);

// The event source's singleton pointer.
extern void* BSTSingletonSDMBase_pinstanceS_BlurEvent;

struct LocalEventSource {
    const void* const* vftable;  // 00
    char pad08[8];
    char source[0x50];           // 10 (BSTEventSource)

    LocalEventSource* BSTGlobalEvent_EventSource_BlurEvent_scalar_deleting_dtor(uint32_t flags);
};
// BSTEventSource destructor.
void BSTEventSource_BlurEvent_dtor(void* source);

// src: RTTI - BSTGlobalEvent::EventSource<BSTValueRequestEvent<ExperienceMeterDisplayEvent> >, virtual function
// slot 0: scalar deleting destructor; clears the singleton.
LocalEventSource* LocalEventSource::BSTGlobalEvent_EventSource_BlurEvent_scalar_deleting_dtor(uint32_t flags)
{
    BSTEventSource_BlurEvent_dtor(source);
    vftable = BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable;
    BSTSingletonSDMBase_pinstanceS_BlurEvent = NULL;
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_BSTGlobalEvent_EventSource_BlurEvent_scalar_deleting_dtor

// @f4 0x1412b8c10
class UIBlurManager;
struct MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void UIBlurManager_dtor(UIBlurManager* manager);
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

UIBlurManager* UIBlurManager_scalar_deleting_dtor(UIBlurManager* manager, uint32_t deleteFlags)
{
    UIBlurManager_dtor(manager);
    if (deleteFlags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, manager, false);
    }
    return manager;
}

// @f4 0x1412b8c70  bscore/BSTArray.inl:584
namespace ns_BSTArray_BSTEventSink_BlurEvent_BSTArrayHeapAllocator_Add {
// BSTArray<void*, BSTArrayHeapAllocator>
struct PtrArray : BSTArrayHeapAllocator, BSTArrayBase
{
};

// Appends a pointer and hands back its index, or -1 when the array could not grow.
uint32_t BSTArray_BSTEventSink_BlurEvent_BSTArrayHeapAllocator_Add(PtrArray* array, void* const& aValue)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(array);
    const uint32_t index = array->AddUninitialized(allocator, array->capacity, sizeof(aValue));
    if (index != uint32_t(-1))
        ::new (static_cast<void**>(array->data) + index) void*(aValue);
    return index;
}
}   // namespace ns_BSTArray_BSTEventSink_BlurEvent_BSTArrayHeapAllocator_Add

// @f4 0x1412b8cd0  bscore/BSTArray.inl:731
namespace ns_BSTArray_BSTEventSink_BlurEvent_BSTArrayHeapAllocator_AddUninitialized {
struct BSTEventSinkBlurEvent;  // BSTEventSink<BlurEvent>

// BSTArray<BSTEventSink<BlurEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBlurEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkBlurEventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkBlurEvent*));
}
}   // namespace ns_BSTArray_BSTEventSink_BlurEvent_BSTArrayHeapAllocator_AddUninitialized

// @f4 0x1412b8d10  bscore/BSTArray.inl:1188
namespace ns_BSTArray_BSTEventSink_BlurEvent_BSTArrayHeapAllocator_Clear {
struct BSTEventSinkBlurEvent;  // BSTEventSink<BlurEvent>

// BSTArray<BSTEventSink<BlurEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBlurEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkBlurEventPtrArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_BSTEventSink_BlurEvent_BSTArrayHeapAllocator_Clear

// @f4 0x1412b8d60  bscore/bstsingleton.h:197
namespace ns_BSTSingletonSDM_KillSDM_BlurEvent {
// BSTGlobalEvent::EventSource<BlurEvent>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceBlurEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceBlurEvent();
};

extern BSTGlobalEvent_EventSourceBlurEvent* BSTSingletonSDMBase_pinstanceS_BlurEvent_global;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSTGlobalEvent::EventSource<BlurEvent>,BSTSingletonSDMOpStaticBuffer>
struct BSTGlobalEvent_EventSourceBlurEventSDM {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceBlurEventSDM::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_BlurEvent_global) {
        BSTSingletonSDMBase_pinstanceS_BlurEvent_global->~BSTGlobalEvent_EventSourceBlurEvent();
        BSTSingletonSDMBase_pinstanceS_BlurEvent_global = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDM_KillSDM_BlurEvent

// @f4 0x1412b8d90  bscore/bstsingleton.h:128
namespace ns_BSTSingletonSDMBase_KillSDM_BlurEvent {
// BSTGlobalEvent::EventSource<BlurEvent>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceBlurEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceBlurEvent();
};

extern BSTGlobalEvent_EventSourceBlurEvent* BSTSingletonSDMBase_pinstanceS_BlurEvent_global;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BlurEvent>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BlurEvent>>>>
struct BSTGlobalEvent_EventSourceBlurEventSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceBlurEventSDMBase::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_BlurEvent_global) {
        BSTSingletonSDMBase_pinstanceS_BlurEvent_global->~BSTGlobalEvent_EventSourceBlurEvent();
        BSTSingletonSDMBase_pinstanceS_BlurEvent_global = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDMBase_KillSDM_BlurEvent

// @f4 0x1412b8dc0  bscore/BSTArray.inl:1478
namespace ns_BSTArray_BSTEventSink_BlurEvent_BSTArrayHeapAllocator_MoveItems {
struct BSTEventSinkBlurEvent;  // BSTEventSink<BlurEvent>

// BSTArray<BSTEventSink<BlurEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBlurEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkBlurEventPtrArray::MoveItems(uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    BSTArrayBase::MoveItems(data, aiDestIndex, aiSrcIndex, aiCount, sizeof(BSTEventSinkBlurEvent*));
}
}   // namespace ns_BSTArray_BSTEventSink_BlurEvent_BSTArrayHeapAllocator_MoveItems

// @f4 0x1412b8df0  bscore/BSTGlobalEvent.h:123
namespace ns_BSTGlobalEvent_EventSource_BlurEvent_ProcessEvent {
// What an event sink tells its source after an event.  src: modding community (Buffout 4 PDB)
enum BSEventNotifyControl {
    BSEventNotifyControl_Continue = 0,
    BSEventNotifyControl_Stop = 1
};



struct BlurEvent;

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

extern BSTGlobalEvent::EventSource<BlurEvent >* BSTSingletonSDMBase_pinstanceS_BlurEvent_global;  // the singleton, in a static buffer

// src: modding community (Buffout 4 PDB)
template <>
BSEventNotifyControl BSTGlobalEvent::EventSource<BlurEvent >::ProcessEvent(KillSDMEvent& arEvent,
                                                                     BSTEventSource<KillSDMEvent>* apEventSource)
{
    apEventSource->UnregisterSink(this);
    if (BSTSingletonSDMBase_pinstanceS_BlurEvent_global) {
        BSTSingletonSDMBase_pinstanceS_BlurEvent_global->~EventSource();
        BSTSingletonSDMBase_pinstanceS_BlurEvent_global = nullptr;
    }
    return BSEventNotifyControl_Continue;
}
}   // namespace ns_BSTGlobalEvent_EventSource_BlurEvent_ProcessEvent

// @f4 0x1412b8e80  bscore/bstevent.h:131
namespace ns_BSTEventSource_BlurEvent_RegisterSink {
struct PointerArray
{
	BSTArrayHeapAllocator allocator;
	BSTArrayBase base;

	__forceinline uint32_t Find(void* item) const
	{
		uint32_t index = 0xFFFFFFFF;
		for (uint32_t i = 0; i < base.size && index == 0xFFFFFFFF; ++i)
		{
			if (static_cast<void**>(allocator.data)[i] == item)
				index = i;
		}
		return index;
	}

	__forceinline void PushBack(void* item)
	{
		BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
		uint32_t index = base.AddUninitialized(functor, allocator.capacity, sizeof(void*));
		if (index != 0xFFFFFFFF)
			new (&static_cast<void**>(allocator.data)[index]) void*(item);
	}

	__forceinline void AddUnique(void* item)
	{
		if (Find(item) == 0xFFFFFFFF)
			PushBack(item);
	}

	__forceinline void RemoveAt(uint32_t index)
	{
		uint32_t size = base.size;
		uint32_t after = size - index - 1;
		uint32_t count = after < 1 ? after : 1;
		base.MoveItems(allocator.data, index, size - count, count, sizeof(void*));
		--base.size;
	}
};

void BSSpinLock_Lock(BSSpinLock* lock, uint32_t pauseCount);

struct RegistrationLists
{
	BSSpinLock lock;
	PointerArray inactive;
	PointerArray active;
	PointerArray pending;
	uint8_t useActive;
};

// Registers item in the active or inactive list (once) and drops it from the pending list.
void BSTEventSource_BlurEvent_RegisterSink(RegistrationLists* lists, void* pSink)
{
	if (!pSink)
		return;
	BSSpinLock_Lock(&lists->lock, 0);
	if (lists->useActive > 0)
		lists->active.AddUnique(pSink);
	else
		lists->inactive.AddUnique(pSink);
	uint32_t index = lists->pending.Find(pSink);
	if (index != 0xFFFFFFFF)
		lists->pending.RemoveAt(index);
	lists->lock.Unlock();
}
}   // namespace ns_BSTEventSource_BlurEvent_RegisterSink

// @f4 0x1412b9030  bscore/BSTArray.inl:1146
namespace ns_BSTArray_BSTEventSink_BlurEvent_BSTArrayHeapAllocator_RemoveFast {
void BSTArray_BSTEventSink_BlurEvent_BSTArrayHeapAllocator_RemoveFast(void* storage, uint32_t aiIndex, uint32_t aiHowMany)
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
}   // namespace ns_BSTArray_BSTEventSink_BlurEvent_BSTArrayHeapAllocator_RemoveFast

// @f4 0x1412b9090  bscore/bstevent.h:166
namespace ns_BSTEventSource_BlurEvent_UnregisterSink {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);

// A BSTArray of pointers: heap block, then the count.
struct SinkArray : BSTArrayHeapAllocator, BSTArrayBase
{
    uint32_t Find(void* item) const
    {
        uint32_t index = 0xFFFFFFFF;
        for (uint32_t i = 0; i < size && index == 0xFFFFFFFF; ++i)
        {
            if (static_cast<void**>(data)[i] == item)
                index = i;
        }
        return index;
    }

    void RemoveAt(uint32_t index)
    {
        uint32_t after = size - index - 1;
        uint32_t count = after < 1 ? after : 1;
        MoveItems(data, index, size - count, count, sizeof(void*));
        --size;
    }
};

// Event source: lock, the sinks, sinks added and removed while an event is being sent, and the "sending" flag.
struct EventSinkLists
{
    BSSpinLock lock;
    SinkArray sinks;
    SinkArray pendingRegisters;
    SinkArray pendingUnregisters;
    uint8_t notifying;
};

void BSTArray_BSTEventSink_BlurEvent_BSTArrayHeapAllocator_RemoveFast(SinkArray* list, uint32_t index, uint32_t count);

// Removes a sink (or queues the removal while an event is being sent) and drops it from the pending additions.
void BSTEventSource_BlurEvent_UnregisterSink(EventSinkLists* source, void* pSink)
{
    if (!pSink)
        return;
    BSSpinLock_Lock(&source->lock, 0);
    if (source->notifying > 0)
    {
        SinkArray* list = &source->pendingUnregisters;
        if (source->pendingUnregisters.Find(pSink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = pSink;
            }
        }
    }
    else
    {
        SinkArray* list = &source->sinks;
        uint32_t found = list->Find(pSink);
        if (found != 0xFFFFFFFF)
            BSTArray_BSTEventSink_BlurEvent_BSTArrayHeapAllocator_RemoveFast(list, found, 1);
    }
    uint32_t index = source->pendingRegisters.Find(pSink);
    if (index != 0xFFFFFFFF)
        source->pendingRegisters.RemoveAt(index);
    source->lock.Unlock();
}
}   // namespace ns_BSTEventSource_BlurEvent_UnregisterSink
