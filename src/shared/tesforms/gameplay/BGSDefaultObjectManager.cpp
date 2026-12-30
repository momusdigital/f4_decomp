// Functions of shared/tesforms/gameplay/BGSDefaultObjectManager in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSScrapArray.h"
#include "BSTArray.h"
#include <stdint.h>
#include "MemoryManager.h"
#include <new>
#include "BSSpinLock.h"
#include <intrin.h>
#include "shared/BSTArrayIterator.h"
#include "shared/DispatchObject.h"
#include "BSTSingletonImplicit.h"
#include "types/ScrapHeap.h"

// @f4 0x1404a8e20  shared/tesforms/gameplay/BGSDefaultObjectManager.cpp:36
namespace ns_DefaultObjectsReadyEvent_RegisterSink {
struct Object;
struct Owner;
Owner* DefaultObjectsReadyEvent_QEventSource(Object* object);
void BSTEventSource_DefaultObjectsReadyEvent_Event_RegisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void DefaultObjectsReadyEvent_RegisterSink(Object* apSink)
{
    BSTEventSource_DefaultObjectsReadyEvent_Event_RegisterSink(DefaultObjectsReadyEvent_QEventSource(apSink), apSink);
}
}   // namespace ns_DefaultObjectsReadyEvent_RegisterSink

// @f4 0x1404a8e50  shared/tesforms/gameplay/BGSDefaultObjectManager.cpp:41
struct Object;
struct Owner;
Owner* DefaultObjectsReadyEvent_QEventSource(Object* object);
void BSTEventSource_DefaultObjectsReadyEvent_Event_UnregisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void DefaultObjectsReadyEvent_UnregisterSink(Object* object)
{
    BSTEventSource_DefaultObjectsReadyEvent_Event_UnregisterSink(DefaultObjectsReadyEvent_QEventSource(object), object);
}

// @f4 0x1404a8e80  shared/tesforms/gameplay/BGSDefaultObjectManager.cpp:508
namespace ns_BGSDefaultObjectManager_ctor {
extern "C" void* BGSDefaultObjectManager_vftable;
extern "C" void TESForm_ctor(void* self);
extern "C" void TESForm_SetFormID(void* self, int a, uint8_t b);
extern "C" void* memset_2(void* dest, int value, size_t count);

struct BGSDefaultObjectManager {
    void* vtable;
    uint8_t unk08[0x12];
    uint8_t cFormType;
    uint8_t unk1b[0x5];
    uint8_t unk20[0xc50];
    uint8_t unkc70[0x18a];
};

extern "C" BGSDefaultObjectManager* BGSDefaultObjectManager_ctor(BGSDefaultObjectManager* self)
{
    TESForm_ctor(self);
    self->vtable = &BGSDefaultObjectManager_vftable;
    self->cFormType = 0x6e;
    TESForm_SetFormID(self, 0x31, 1);
    memset_2(self->unk20, 0, 0xc50);
    memset_2(self->unkc70, 0, 0x18a);
    return self;
}
}   // namespace ns_BGSDefaultObjectManager_ctor

// @f4 0x1404a8ee0  shared/tesforms/gameplay/BGSDefaultObjectManager.cpp:522
namespace ns_BGSDefaultObjectManager_dtor {
extern const char BGSDefaultObjectManager_vftable[];
void TESForm_dtor(DispatchObject* self);

void BGSDefaultObjectManager_dtor(DispatchObject* self)
{
    self->dispatch = BGSDefaultObjectManager_vftable;
    TESForm_dtor(self);
}
}   // namespace ns_BGSDefaultObjectManager_dtor

// @f4 0x1404a8f00  shared/tesforms/gameplay/BGSDefaultObjectManager.cpp:542
namespace ns_BGSDefaultObjectManager_Load {
enum ChunkID
{
    CHUNK_DNAM = 0x4D414E44,
};


class MemoryManager
{
public:
    ScrapHeap* GetThreadScrapHeap();                                   // GetThreadScrapHeap
};

void MemoryManager_UpdateInitState(MemoryManager* apInstance, uint32_t* apState);     // UpdateInitState: creates the singleton
extern MemoryManager MemoryManager_Instance_cbuffer;                                   // the memory manager singleton
extern uint32_t MemoryManager_Instance_uiinitFence;                                        // its initialization state (2 = ready)

__forceinline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Instance_cbuffer;
}

class TESFile
{
public:
    uint8_t GetTESForm();                                      // form type of the current record
    ChunkID GetTESChunk();                                      // type of the current chunk
    bool NextChunk();
    bool GetChunkData(void* buffer, uint32_t size);             // reads the current chunk

    uint8_t pad000[0x2b8];
    uint32_t m_chunkSize;   // 2b8
};

class TESForm
{
public:
    virtual ~TESForm();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void vf005();
    virtual void vf006();
    virtual void InitializeData();
    virtual void ClearData();                                     // slot 8
    virtual bool Load(TESFile* file);                             // slot 9

    void LoadForm(TESFile* file);                            // loads the record header
    void TESForm_SetInitialized(bool initialized);                         // sets the initialized flag (0x8)
    static void AddCompileIndex(uint32_t& formID, TESFile* file);

    uint8_t pad08[0x20 - 0x08];
};

// src: modding community (CommonLibF4 DEFAULT_OBJECT_DATA)
struct DEFAULT_OBJECT_DATA
{
    const char* name;           // 00
    uint8_t type;               // 08
    uint32_t uniqueID;          // 0c
    uint32_t doType;            // 10
    const char* newObjectName;  // 18
};

extern DEFAULT_OBJECT_DATA pDefaultObjectData[];                       // the default object table (394 entries)

const uint32_t DEFAULT_OBJECT_COUNT = 0x18a;

// One DNAM entry as stored in the file.  src: reasoned name
struct DefaultObjectEntry
{
    uint32_t uniqueID;          // 00
    uint32_t formID;            // 04
};


// src: PC_PDB_2019
class BGSDefaultObjectManager : public TESForm, public BSTSingletonImplicit<BGSDefaultObjectManager>
{
public:
    virtual bool Load(TESFile* apFile);

    TESForm* pObjectArray[DEFAULT_OBJECT_COUNT];        // 20
    bool pObjectInitArray[DEFAULT_OBJECT_COUNT];        // c70
};

// src: PC_PDB_2019 (BGSDefaultObjectManager::Load)
bool BGSDefaultObjectManager::Load(TESFile* apFile)
{
    if (apFile->GetTESForm() != 0x6e)
        return false;
    LoadForm(apFile);
    TESForm_SetInitialized(false);
    ChunkID chunk = apFile->GetTESChunk();
    while (chunk) {
        if (chunk == CHUNK_DNAM) {
            const uint32_t size = apFile->m_chunkSize;
            const uint32_t count = size / sizeof(DefaultObjectEntry);
            DefaultObjectEntry* pEntries = (DefaultObjectEntry*)GetMemoryManager().GetThreadScrapHeap()->Allocate(size, 8);
            apFile->GetChunkData(pEntries, size);
            for (uint32_t i = 0; i < count; ++i) {
                const uint32_t key = pEntries[i].uniqueID;
                uint32_t index = i;
                if (key) {
                    if (pDefaultObjectData[index].uniqueID != key) {
                        index = DEFAULT_OBJECT_COUNT;
            const DEFAULT_OBJECT_DATA* pData = pDefaultObjectData;
                        uint32_t j = 0;
                        do {
                            if (index != DEFAULT_OBJECT_COUNT)
                                break;
                            if (pData->uniqueID == key)
                                index = j;
                            ++j;
                            ++pData;
                        } while (j < DEFAULT_OBJECT_COUNT);
                    }
                    if (index != DEFAULT_OBJECT_COUNT) {
                        TESForm::AddCompileIndex(pEntries[i].formID, apFile);
                        pObjectArray[index] = (TESForm*)(uintptr_t)pEntries[i].formID;
                        pObjectInitArray[index] = false;
                    }
                }
            }
            GetMemoryManager().GetThreadScrapHeap()->Deallocate(pEntries);
        }
        if (!apFile->NextChunk())
            break;
        chunk = apFile->GetTESChunk();
    }
    TESForm_SetInitialized(false);
    return true;
}
}   // namespace ns_BGSDefaultObjectManager_Load

// @f4 0x1404a90e0  shared/tesforms/gameplay/BGSDefaultObjectManager.cpp:528
extern "C" void* memset_2(void* dest, int value, size_t count);

extern "C" void BGSDefaultObjectManager_ClearAllData(void* self)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self);
    memset_2(p + 0x20, 0, 0xC50);
    memset_2(p + 0xC70, 0, 0x18A);
}

// @f4 0x1404a9120  shared/tesforms/gameplay/BGSDefaultObjectManager.cpp:648
namespace ns_BGSDefaultObjectManager_InitItemImpl {
struct Form
{
    void* vtable;
    void* sourceFiles;
    uint32_t flags;
    uint32_t formId;
    uint16_t loadOrder;
    uint8_t type;

    bool IsLinked() const { return ((flags >> 3) & 1) != 0; }
};

struct DefaultObject : Form
{
    Form* object;
};

union DefaultObjectLink
{
    uint32_t formId;
    Form* form;
};

const uint32_t defaultObjectCount = 394;

struct DefaultObjectDescription
{
    uint8_t type;
    uint32_t category;
    const char* description;
    const char* editorId;
    const char* displayName;
};

struct BGSDefaultObjectManager : Form
{
    DefaultObjectLink objects[defaultObjectCount];
    bool resolved[defaultObjectCount];

    void BGSDefaultObjectManager_InitItemImpl();
};

struct DefaultObjectBindings;

extern DefaultObjectDescription pDefaultObjectData_0_eType[defaultObjectCount];
Form* TESForm_GetFormByNumericID(uint32_t formId);
Form* TESForm_GetFormByEditorID_char(const char* editorId);
Form* BGSAudio_GetSoundDescriptor_uint(uint32_t formId);
void TESForm_SetInitialized(Form* form, bool linked);
DefaultObjectBindings* DefaultObjectsReadyEvent_QEventSource();
struct Event
{
    bool changed;
};

void BSTEventSource_DefaultObjectsReadyEvent_Event_Notify(DefaultObjectBindings* bindings, Event* changes);

void BGSDefaultObjectManager::BGSDefaultObjectManager_InitItemImpl()
{
    if (!IsLinked())
    {
        const DefaultObjectDescription* descriptions = pDefaultObjectData_0_eType;
        for (size_t index = 0; index < defaultObjectCount; ++index, ++descriptions)
        {
            if (!resolved[index])
            {
                DefaultObjectLink& object = objects[index];
                const DefaultObjectDescription& description = *descriptions;
                Form* form = object.form = TESForm_GetFormByNumericID(object.formId);
                if (form && form->type != description.type)
                {
                    if (form->type == 0x12)
                        object.form = BGSAudio_GetSoundDescriptor_uint(form->formId);
                    else
                        object.form = 0;
                }

                resolved[index] = true;
                if (description.editorId)
                {
                    Form* binding = TESForm_GetFormByEditorID_char(description.editorId);
                    if (binding && binding->type == 0x6f && binding->formId == 0)
                        static_cast<DefaultObject*>(binding)->object = object.form;
                }
            }
        }

        TESForm_SetInitialized(this, true);
        Event changes = {};
        BSTEventSource_DefaultObjectsReadyEvent_Event_Notify(DefaultObjectsReadyEvent_QEventSource(), &changes);
    }
}
}   // namespace ns_BGSDefaultObjectManager_InitItemImpl

// @f4 0x1404a92a0  shared/tesforms/gameplay/BGSDefaultObjectManager.cpp:29
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace ns_DefaultObjectsReadyEvent_QEventSource {
extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);

#ifndef F4_EVENT_SOURCE_STATE_DECLARED
#define F4_EVENT_SOURCE_STATE_DECLARED
struct EventSinkList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase array;

    void Initialize()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&array);
    }
};

union EventLockState {
    volatile BSSpinLock words;
    volatile uint64_t state;

    // Reset both words and read back the complete lock state.
    uint64_t Reset()
    {
        words.owningThread = 0;
        words.lockCount = 0;
        return state;
    }
};

struct EventSourceState {
    EventLockState lock;
    EventSinkList sinks;
    EventSinkList pendingRegistrations;
    EventSinkList pendingRemovals;
    int8_t notifying;

    void Initialize()
    {
        lock.Reset();
        sinks.Initialize();
        pendingRegistrations.Initialize();
        pendingRemovals.Initialize();
        notifying = 0;
    }
};
#endif

extern EventSourceState evtSource_BGSDefaultObjectManager;
extern uint32_t S2_BGSDefaultObjectManager;
extern void atexit_DefaultObjectsReadyEvent_anonymous_namespace_QEventSource_evtSource();
extern int atexit_atonexit(void (*cleanup)());

EventSourceState* DefaultObjectsReadyEvent_QEventSource()
{
    const uint32_t initialized = 1;
    if ((S2_BGSDefaultObjectManager & initialized) == 0) {
        S2_BGSDefaultObjectManager |= initialized;
        evtSource_BGSDefaultObjectManager.Initialize();
        atexit_atonexit(&atexit_DefaultObjectsReadyEvent_anonymous_namespace_QEventSource_evtSource);
    }
    return &evtSource_BGSDefaultObjectManager;
}
}   // namespace ns_DefaultObjectsReadyEvent_QEventSource
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x1404a9370  bscore/bstarrayalg.h:197
namespace ns_Find_DefaultObjectsReadyEvent_Event_ArrayEqualFunctor {
struct BSTEventSinkDefaultObjectsReadyEvent_Event;  // BSTEventSink<DefaultObjectsReadyEvent::Event>

// BSTArray<BSTEventSink<DefaultObjectsReadyEvent::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkDefaultObjectsReadyEvent_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<DefaultObjectsReadyEvent::Event>*, BSTEventSink<DefaultObjectsReadyEvent::Event>*>: tells whether two items are the same.
struct BSTEventSinkDefaultObjectsReadyEvent_EventEqualFunctor {
    bool operator()(const BSTEventSinkDefaultObjectsReadyEvent_Event* a, const BSTEventSinkDefaultObjectsReadyEvent_Event* b) const { return a == b; }
};

// Find<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item from start on that equal() matches with key, or -1.
uint32_t Find_DefaultObjectsReadyEvent_Event_ArrayEqualFunctor(BSTEventSinkDefaultObjectsReadyEvent_EventPtrArray& arArray, BSTEventSinkDefaultObjectsReadyEvent_Event*& arValue, uint32_t aiStartIndex, BSTEventSinkDefaultObjectsReadyEvent_EventEqualFunctor& arFunctor)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = aiStartIndex; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (arFunctor(static_cast<BSTEventSinkDefaultObjectsReadyEvent_Event**>(arArray.data)[i], arValue)) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_DefaultObjectsReadyEvent_Event_ArrayEqualFunctor

// @f4 0x1404a93c0  bscore/bstarrayalg.h:220
namespace ns_Find_BSTEventSink_DefaultObjectsReadyEvent_Event {
struct BSTEventSinkDefaultObjectsReadyEvent_Event;  // BSTEventSink<DefaultObjectsReadyEvent::Event>

// BSTArray<BSTEventSink<DefaultObjectsReadyEvent::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkDefaultObjectsReadyEvent_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item equal to key, or -1 when there is none.
uint32_t Find_BSTEventSink_DefaultObjectsReadyEvent_Event(BSTEventSinkDefaultObjectsReadyEvent_EventPtrArray& arArray, BSTEventSinkDefaultObjectsReadyEvent_Event*& arValue)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkDefaultObjectsReadyEvent_Event**>(arArray.data)[i] == arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTEventSink_DefaultObjectsReadyEvent_Event

// @f4 0x1404a9410  bscore/bstarrayalg.h:305
namespace ns_IsInArray_DefaultObjectsReadyEvent_Event_ArrayEqualFunctor {
struct BSTEventSinkDefaultObjectsReadyEvent_Event;  // BSTEventSink<DefaultObjectsReadyEvent::Event>

// BSTArray<BSTEventSink<DefaultObjectsReadyEvent::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkDefaultObjectsReadyEvent_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<DefaultObjectsReadyEvent::Event>*, BSTEventSink<DefaultObjectsReadyEvent::Event>*>: tells whether two items are the same.
struct BSTEventSinkDefaultObjectsReadyEvent_EventEqualFunctor {
    bool operator()(const BSTEventSinkDefaultObjectsReadyEvent_Event* a, const BSTEventSinkDefaultObjectsReadyEvent_Event* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray_DefaultObjectsReadyEvent_Event_ArrayEqualFunctor(BSTEventSinkDefaultObjectsReadyEvent_EventPtrArray& arArray, BSTEventSinkDefaultObjectsReadyEvent_Event*& arValue, BSTEventSinkDefaultObjectsReadyEvent_EventEqualFunctor& arFunctor)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (arFunctor(static_cast<BSTEventSinkDefaultObjectsReadyEvent_Event**>(arArray.data)[i], arValue)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_DefaultObjectsReadyEvent_Event_ArrayEqualFunctor

// @f4 0x1404a9470  bscore/bstarrayalg.h:310
namespace ns_IsInArray_BSTEventSink_DefaultObjectsReadyEvent_Event {
struct BSTEventSinkDefaultObjectsReadyEvent_Event;  // BSTEventSink<DefaultObjectsReadyEvent::Event>

// BSTArray<BSTEventSink<DefaultObjectsReadyEvent::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkDefaultObjectsReadyEvent_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray_BSTEventSink_DefaultObjectsReadyEvent_Event(BSTEventSinkDefaultObjectsReadyEvent_EventPtrArray& arArray, BSTEventSinkDefaultObjectsReadyEvent_Event*& arValue)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkDefaultObjectsReadyEvent_Event**>(arArray.data)[i] == arValue) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_BSTEventSink_DefaultObjectsReadyEvent_Event

// @f4 0x1404a94d0  bscore/BSTArray.inl:43
namespace ns_BSTArray_ctor_DefaultObjectsReadyEvent {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_DefaultObjectsReadyEvent(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_ctor_DefaultObjectsReadyEvent

// @f4 0x1404a9510  bscore/bstevent.h:126
namespace ns_BSTEventSource_DefaultObjectsReadyEvent_Event_ctor {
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
struct LockedLists1404A9510 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists1404A9510();
};

// Starts unlocked with empty lists.
LockedLists1404A9510::LockedLists1404A9510() : flag(false)
{
}
}   // namespace ns_BSTEventSource_DefaultObjectsReadyEvent_Event_ctor

// @f4 0x1404a9590  bscore/BSTArray.inl:155
namespace ns_BSTArray_dtor_DefaultObjectsReadyEvent {
struct BSTEventSinkDefaultObjectsReadyEvent_Event;  // BSTEventSink<DefaultObjectsReadyEvent::Event>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<DefaultObjectsReadyEvent::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkDefaultObjectsReadyEvent_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_DefaultObjectsReadyEvent();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkDefaultObjectsReadyEvent_EventPtrArray::BSTArray_dtor_DefaultObjectsReadyEvent()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_dtor_DefaultObjectsReadyEvent

// @f4 0x1404a95f0
namespace ns_BSTEventSource_DefaultObjectsReadyEvent_Event_dtor {
struct DefaultObjectsReadyEvent_EventSink;  // BSTEventSink<DefaultObjectsReadyEvent::Event>

// BSTArrayHeapAllocator: the heap block of a BSTArray.
struct BSTArrayHeapAllocator {
    void* data;
    uint32_t capacity;

    void Deallocate();  // BSTArrayHeapAllocator::Deallocate  // src: modding community (Buffout 4 PDB)
    void BSTArrayHeapAllocator_dtor();  // BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
};

// BSTArrayBase: the element count of a BSTArray.
struct BSTArrayBase {
    uint32_t size;

    void BSTArrayBase_dtor();  // BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
};

// BSTArray<BSTEventSink<DefaultObjectsReadyEvent::Event>*, BSTArrayHeapAllocator>
struct DefaultObjectsReadyEvent_EventSinkPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    // ~BSTArray: frees the block, then runs the base destructors.
    void Destroy()
    {
        if (data) {
            Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor();
        BSTArrayHeapAllocator_dtor();
    }
};


// BSTEventSource<DefaultObjectsReadyEvent::Event>
struct DefaultObjectsReadyEvent_EventSource {
    BSSpinLock lock;
    DefaultObjectsReadyEvent_EventSinkPtrArray sinks;
    DefaultObjectsReadyEvent_EventSinkPtrArray pendingRegisters;
    DefaultObjectsReadyEvent_EventSinkPtrArray pendingUnregisters;
    bool notifying;

    void BSTEventSource_DefaultObjectsReadyEvent_Event_dtor();  // ~BSTEventSource  // src: modding community (Buffout 4 PDB)
};

// Destroys the three sink lists in reverse order of declaration.
void DefaultObjectsReadyEvent_EventSource::BSTEventSource_DefaultObjectsReadyEvent_Event_dtor()
{
    pendingUnregisters.Destroy();
    pendingRegisters.Destroy();
    sinks.Destroy();
}
}   // namespace ns_BSTEventSource_DefaultObjectsReadyEvent_Event_dtor

// @f4 0x1404a96f0
namespace ns_BGSDefaultObjectManager_scalar_deleting_dtor {
extern const void* const BGSDefaultObjectManager_vftable[];
void TESForm_dtor(void* object);
extern unsigned char MemoryManager_Instance_cbuffer[];
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* allocator, int* initializationState);
void MemoryManager_Deallocate(void* allocator, void* storage, bool aligned);

// src: RTTI BGSDefaultObjectManager; REASONED destroys the object and conditionally releases its storage.
void* DeleteBGSDefaultObjectManager(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = BGSDefaultObjectManager_vftable;
    TESForm_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_BGSDefaultObjectManager_scalar_deleting_dtor

// @f4 0x1404a9750  bscore/BSTArray.inl:584
namespace ns_BSTArray_Add_DefaultObjectsReadyEvent {
struct Item;

// A BSTArray of item pointers: the heap block, its capacity and the element count.
struct ItemArray : BSTArrayHeapAllocator, BSTArrayBase
{
};

// Appends a pointer to the array; returns its index, or UINT32_MAX when no slot could be added.
uint32_t BSTArray_Add_DefaultObjectsReadyEvent(ItemArray* array, Item* const& aValue)
{
    uint32_t index = array->AddUninitialized(BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>(array), array->capacity,
                                             sizeof(Item*));
    if (index != UINT32_MAX)
    {
        Item** slot = static_cast<Item**>(array->data) + index;
        if (slot)
        {
            *slot = aValue;
        }
    }
    return index;
}
}   // namespace ns_BSTArray_Add_DefaultObjectsReadyEvent

// @f4 0x1404a97b0  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_DefaultObjectsReadyEvent {
struct BSTEventSinkDefaultObjectsReadyEvent_Event;  // BSTEventSink<DefaultObjectsReadyEvent::Event>

// BSTArray<BSTEventSink<DefaultObjectsReadyEvent::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkDefaultObjectsReadyEvent_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkDefaultObjectsReadyEvent_EventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkDefaultObjectsReadyEvent_Event*));
}
}   // namespace ns_BSTArray_AddUninitialized_DefaultObjectsReadyEvent

// @f4 0x1404a97f0  bscore/BSTArray.inl:1188
namespace ns_BSTArray_Clear_DefaultObjectsReadyEvent {
struct BSTEventSinkDefaultObjectsReadyEvent_Event;  // BSTEventSink<DefaultObjectsReadyEvent::Event>

// BSTArray<BSTEventSink<DefaultObjectsReadyEvent::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkDefaultObjectsReadyEvent_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkDefaultObjectsReadyEvent_EventPtrArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_Clear_DefaultObjectsReadyEvent

// @f4 0x1404a9820  bscore/BSTArray.inl:1452
// Does nothing (an empty override or callback).
void BSTArray_DestructItems_DefaultObjectsReadyEvent()
{
}

// @f4 0x1404a9830  bscore/BSTArray.inl:1478
namespace ns_BSTArray_MoveItems_DefaultObjectsReadyEvent {
struct BSTEventSinkDefaultObjectsReadyEvent_Event;  // BSTEventSink<DefaultObjectsReadyEvent::Event>

// BSTArray<BSTEventSink<DefaultObjectsReadyEvent::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkDefaultObjectsReadyEvent_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkDefaultObjectsReadyEvent_EventPtrArray::MoveItems(uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    BSTArrayBase::MoveItems(data, aiDestIndex, aiSrcIndex, aiCount, sizeof(BSTEventSinkDefaultObjectsReadyEvent_Event*));
}
}   // namespace ns_BSTArray_MoveItems_DefaultObjectsReadyEvent

// @f4 0x1404a9860  bscore/bstevent.h:207
namespace ns_BSTEventSource_DefaultObjectsReadyEvent_Event_Notify {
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

    void BSTEventSource_DefaultObjectsReadyEvent_Event_Notify(const UnknownEvent* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown::BSTEventSource_DefaultObjectsReadyEvent_Event_Notify(const UnknownEvent* arEvent)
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
}   // namespace ns_BSTEventSource_DefaultObjectsReadyEvent_Event_Notify

// @f4 0x1404a9b60  bscore/bstevent.h:131
namespace ns_BSTEventSource_DefaultObjectsReadyEvent_Event_RegisterSink {
struct TrackedObject;

struct TrackedObjectArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct TrackedObjectSets {
    BSSpinLock lock;
    TrackedObjectArray primaryObjects;
    TrackedObjectArray secondaryObjects;
    TrackedObjectArray removalObjects;
    uint8_t useSecondary;
};

void BSSpinLock_Lock(BSSpinLock* lock, const char* name);

void BSTEventSource_DefaultObjectsReadyEvent_Event_RegisterSink(TrackedObjectSets* sets, TrackedObject* pSink)
{
    if (!pSink) {
        return;
    }
    BSSpinLock_Lock(&sets->lock, NULL);

    if (sets->useSecondary > 0) {
        TrackedObjectArray& secondary = sets->secondaryObjects;
        uint32_t index = 0xFFFFFFFF;
        for (uint32_t i = 0; i < secondary.base.size && index == 0xFFFFFFFF; ++i) {
            if (static_cast<TrackedObject**>(secondary.allocator.data)[i] == pSink) {
                index = i;
            }
        }
        if (index == 0xFFFFFFFF) {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&secondary.allocator);
            uint32_t slot = secondary.base.AddUninitialized(functor, secondary.allocator.capacity, sizeof(TrackedObject*));
            if (slot != 0xFFFFFFFF) {
                TrackedObject** entry = &static_cast<TrackedObject**>(secondary.allocator.data)[slot];
                if (entry) {
                    *entry = pSink;
                }
            }
        }
    } else {
        TrackedObjectArray& primary = sets->primaryObjects;
        uint32_t index = 0xFFFFFFFF;
        for (uint32_t i = 0; i < primary.base.size && index == 0xFFFFFFFF; ++i) {
            if (static_cast<TrackedObject**>(primary.allocator.data)[i] == pSink) {
                index = i;
            }
        }
        if (index == 0xFFFFFFFF) {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&primary.allocator);
            uint32_t slot = primary.base.AddUninitialized(functor, primary.allocator.capacity, sizeof(TrackedObject*));
            if (slot != 0xFFFFFFFF) {
                TrackedObject** entry = &static_cast<TrackedObject**>(primary.allocator.data)[slot];
                if (entry) {
                    *entry = pSink;
                }
            }
        }
    }
    TrackedObjectArray& removal = sets->removalObjects;
    uint32_t removeIndex = 0xFFFFFFFF;
    for (int j = 0; static_cast<uint32_t>(j) < removal.base.size && removeIndex == 0xFFFFFFFF; ++j) {
        if (static_cast<TrackedObject**>(removal.allocator.data)[j] == pSink) {
            removeIndex = j;
        }
    }
    if (removeIndex != 0xFFFFFFFF) {
        uint32_t count = 1;
        uint32_t tail = removal.base.size - removeIndex - 1;
        if (tail < count) {
            count = tail;
        }
        removal.base.MoveItems(removal.allocator.data, removeIndex, removal.base.size - count, count, sizeof(TrackedObject*));
        --removal.base.size;
    }

    uint32_t lockCount = sets->lock.lockCount;
    if (lockCount - 1 == 0) {
        sets->lock.owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&sets->lock.lockCount, 0, lockCount);
    } else {
        _InterlockedDecrement((long*)&sets->lock.lockCount);
    }
}
}   // namespace ns_BSTEventSource_DefaultObjectsReadyEvent_Event_RegisterSink

// @f4 0x1404a9d10  bscore/BSTArray.inl:1146
namespace ns_BSTArray_RemoveFast_DefaultObjectsReadyEvent {
struct BSTEventSinkDefaultObjectsReadyEvent_Event;  // BSTEventSink<DefaultObjectsReadyEvent::Event>

// BSTArray<BSTEventSink<DefaultObjectsReadyEvent::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkDefaultObjectsReadyEvent_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_RemoveFast_DefaultObjectsReadyEvent(uint32_t index, uint32_t count);  // RemoveFast  // src: modding community (Buffout 4 PDB)
};

// Removes count items at index by moving the last items into the gap; the order is not kept.
void BSTEventSinkDefaultObjectsReadyEvent_EventPtrArray::BSTArray_RemoveFast_DefaultObjectsReadyEvent(uint32_t aiIndex, uint32_t aiHowMany)
{
    uint32_t remaining = size - aiIndex - aiHowMany;
    uint32_t moveCount = remaining < aiHowMany ? remaining : aiHowMany;
    MoveItems(data, aiIndex, size - moveCount, moveCount, sizeof(BSTEventSinkDefaultObjectsReadyEvent_Event*));
    size -= aiHowMany;
}
}   // namespace ns_BSTArray_RemoveFast_DefaultObjectsReadyEvent

// @f4 0x1404a9d70  bscore/bstevent.h:166
namespace ns_BSTEventSource_DefaultObjectsReadyEvent_Event_UnregisterSink {
struct ListedObject;

// A BSTArray<ListedObject*> laid out as the engine's arrays are.
struct ListedObjectArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// A lock-guarded set of object lists.
struct ObjectLists {
    BSSpinLock lock;
    ListedObjectArray activeObjects;
    ListedObjectArray pendingObjects;
    ListedObjectArray deferredObjects;
    uint8_t deferring;
};

void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void BSTArray_RemoveFast_DefaultObjectsReadyEvent(ListedObjectArray* array, uint32_t index, uint32_t count);

void BSTEventSource_DefaultObjectsReadyEvent_Event_UnregisterSink(ObjectLists* lists, ListedObject* pSink)
{
    if (!pSink) {
        return;
    }
    BSSpinLock_Lock(&lists->lock, NULL);

    uint32_t index = 0xFFFFFFFF;
    if (lists->deferring > 0) {
        ListedObjectArray& deferred = lists->deferredObjects;
        for (uint32_t i = 0; i < deferred.base.size && index == 0xFFFFFFFF; ++i) {
            if (static_cast<ListedObject**>(deferred.allocator.data)[i] == pSink) {
                index = i;
            }
        }
        if (index == 0xFFFFFFFF) {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&deferred.allocator);
            uint32_t slot = deferred.base.AddUninitialized(functor, deferred.allocator.capacity, sizeof(ListedObject*));
            if (slot != 0xFFFFFFFF) {
                ListedObject** entry = &static_cast<ListedObject**>(deferred.allocator.data)[slot];
                if (entry) {
                    *entry = pSink;
                }
            }
        }
    } else {
        ListedObjectArray& active = lists->activeObjects;
        for (uint32_t i = 0; i < active.base.size && index == 0xFFFFFFFF; ++i) {
            if (static_cast<ListedObject**>(active.allocator.data)[i] == pSink) {
                index = i;
            }
        }
        if (index != 0xFFFFFFFF) {
            BSTArray_RemoveFast_DefaultObjectsReadyEvent(&active, index, 1);
        }
    }

    ListedObjectArray& pending = lists->pendingObjects;
    uint32_t pendingIndex = 0xFFFFFFFF;
    for (int j = 0; static_cast<uint32_t>(j) < pending.base.size && pendingIndex == 0xFFFFFFFF; ++j) {
        if (static_cast<ListedObject**>(pending.allocator.data)[j] == pSink) {
            pendingIndex = j;
        }
    }
    if (pendingIndex != 0xFFFFFFFF) {
        uint32_t count = 1;
        uint32_t tail = pending.base.size - pendingIndex - 1;
        if (tail < count) {
            count = tail;
        }
        pending.base.MoveItems(pending.allocator.data, pendingIndex, pending.base.size - count, count, sizeof(ListedObject*));
        --pending.base.size;
    }

    uint32_t lockCount = lists->lock.lockCount;
    if (lockCount - 1 == 0) {
        lists->lock.owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&lists->lock.lockCount, 0, lockCount);
    } else {
        _InterlockedDecrement((long*)&lists->lock.lockCount);
    }
}
}   // namespace ns_BSTEventSource_DefaultObjectsReadyEvent_Event_UnregisterSink

// @f4 0x142b6b8a0
namespace ns_atexit_DefaultObjectsReadyEvent_anonymous_namespace_QEventSource_evtSource {
struct ElementArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

void BSTArray_DestructItems_DefaultObjectsReadyEvent(BSTArrayHeapAllocator* allocator, uint32_t first, uint32_t count);
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

extern ElementArray evtSource_pPendingUnregistersA_pBuffer_BGSDefaultObjectManager;
extern ElementArray evtSource_pPendingRegistersA_pBuffer_BGSDefaultObjectManager;
extern ElementArray evtSource_pSinksA_pBuffer_BGSDefaultObjectManager;

// Releases the elements and storage of an array, then runs its member destructors.
inline void DestroyArray(ElementArray* array) {
    if (array->allocator.data) {
        BSTArray_DestructItems_DefaultObjectsReadyEvent(&array->allocator, 0, array->base.size);
        array->allocator.Deallocate();
        array->base.size = 0;
    }
    BSTArrayBase_dtor(&array->base);
    BSTArrayHeapAllocator_dtor(&array->allocator);
}

// Exit-time teardown of three static arrays.
void atexit_DefaultObjectsReadyEvent_anonymous_namespace_QEventSource_evtSource() {
    DestroyArray(&evtSource_pPendingUnregistersA_pBuffer_BGSDefaultObjectManager);
    DestroyArray(&evtSource_pPendingRegistersA_pBuffer_BGSDefaultObjectManager);
    DestroyArray(&evtSource_pSinksA_pBuffer_BGSDefaultObjectManager);
}
}   // namespace ns_atexit_DefaultObjectsReadyEvent_anonymous_namespace_QEventSource_evtSource
