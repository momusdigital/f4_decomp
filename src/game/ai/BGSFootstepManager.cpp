// Functions of game/ai/BGSFootstepManager in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <float.h>
#include <stdint.h>
#include "BSTArray.h"
#include "MemoryManager.h"
#include <intrin.h>
#include "enums/BSContainer.h"

// @f4 0x140e8f480  game/ai/BGSFootstepManager.cpp:85
// The engine's thread-local state word at .tls offset 0x9c0.  src: data in the executable
extern "C" { extern __declspec(thread) uint32_t etMemContextS; }

// The footstep reset.  src: traced callee
extern "C" void InitCachedFormData();

// The saved thread-local state.  src: reasoned name
struct TlsState {
    uint32_t m_uSaved;   // +0x00
};

// Runs the reset under a temporary thread-local state.  src: reasoned name
int BGSFootstepManager_ProcessEvent(void* self, uint32_t* arEvent)
{
    TlsState state;
    state.m_uSaved = etMemContextS;
    etMemContextS = 0x2e;

    if (*arEvent == 2)
        InitCachedFormData();

    etMemContextS = state.m_uSaved;
    return 0;
}

// @f4 0x140e8f4d0  game/ai/BGSFootstepManager.cpp:99
namespace ns_BGSFootstepManager_IsFootstepEvent {
extern char ValidFootstepTags[];
void BSTSetBase_GetIsElement_BSFixedString(void*, unsigned __int64);

void BGSFootstepManager_IsFootstepEvent(void*, unsigned __int64 arEvtC)
{
	BSTSetBase_GetIsElement_BSFixedString(ValidFootstepTags, arEvtC + 8);
}
}   // namespace ns_BGSFootstepManager_IsFootstepEvent

// @f4 0x140e8f4f0  game/ai/BGSFootstepManager.cpp:107
namespace ns_BGSFootstepManager_IsValidMidairFootstep {
extern uint8_t ValidMidairTags;
void* BSTSetBase_GetIsElement_BSFixedString(void*);

void* BGSFootstepManager_IsValidMidairFootstep(void) {
    return BSTSetBase_GetIsElement_BSFixedString(&ValidMidairTags);
}
}   // namespace ns_BGSFootstepManager_IsValidMidairFootstep

// @f4 0x140e8f950  game/ai/BGSFootstepManager.cpp:31
namespace ns_BGSFootstepManager_lambda_c1bcd173_operator_call {
uint64_t BSFixedString_QLength(uint64_t);
uint64_t BSTScatterTableBase_SetAtImpl_BSFixedString_BSTSetKeyValuePolicy_BSTScatterTableHeapAllocator(uint64_t, uint64_t, uint64_t);

extern unsigned char ValidFootstepTags_at_8[];

uint32_t BGSFootstepManager_lambda_c1bcd173_operator_call(uint64_t self, uint64_t apForm)
{
    const uint32_t value41 = *reinterpret_cast<const uint32_t*>(apForm + 0x10);
    if (!((static_cast<uint8_t>((value41 >> 5)) & 1) != 0)) {
        const uint64_t callResult261 = BSFixedString_QLength(apForm + 0x20);
        if (!(static_cast<uint32_t>(callResult261) == 0)) {
            BSTScatterTableBase_SetAtImpl_BSFixedString_BSTSetKeyValuePolicy_BSTScatterTableHeapAllocator(reinterpret_cast<uintptr_t>(ValidFootstepTags_at_8), apForm + 0x20, apForm + 0x20);
        }
    }
    return BSContainer::Continue;
}
}   // namespace ns_BGSFootstepManager_lambda_c1bcd173_operator_call

// @f4 0x140e8f9b0  game/ai/BGSFootstepManager.cpp:38
uint64_t BSFixedString_QLength(uint64_t);
uint64_t BSTScatterTableBase_SetAtImpl_BSFixedString_BSTSetKeyValuePolicy_BSTScatterTableHeapAllocator(uint64_t, uint64_t, uint64_t);

extern unsigned char ValidFootstepTags_at_8[];

uint32_t BGSFootstepManager_lambda_c1bcd173_helper_func_cdecl(uint64_t apForm)
{
    const uint32_t value41 = *reinterpret_cast<const uint32_t*>(apForm + 0x10);
    if (!((static_cast<uint8_t>((value41 >> 5)) & 1) != 0)) {
        const uint64_t callResult261 = BSFixedString_QLength(apForm + 0x20);
        if (!(static_cast<uint32_t>(callResult261) == 0)) {
            BSTScatterTableBase_SetAtImpl_BSFixedString_BSTSetKeyValuePolicy_BSTScatterTableHeapAllocator(reinterpret_cast<uintptr_t>(ValidFootstepTags_at_8), apForm + 0x20, apForm + 0x20);
        }
    }
    return 1;
}

// @f4 0x140e8fa30  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSFootstepManager_lambda_53c48bf4_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* apList, void* apObject, unsigned int auiValue);

bool BGSFootstepManager_lambda_53c48bf4_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_BGSFootstepManager_lambda_53c48bf4_operator_call

// @f4 0x140e8fac0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSFootstepManager_lambda_e3e41769_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool BGSFootstepManager_lambda_e3e41769_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_BGSFootstepManager_lambda_e3e41769_operator_call

// @f4 0x140e8fae0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSFootstepManager_lambda_e3e41769_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* apManager, void* apArg);

bool BGSFootstepManager_lambda_e3e41769_helper_func_cdecl(void* aHandle)
{
	BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
	return true;
}
}   // namespace ns_BGSFootstepManager_lambda_e3e41769_helper_func_cdecl

// @f4 0x140e8fb10  shared/fileio/TESDataHandler.h:413
namespace ns_TESDataHandler_ForEachFormOfType_lambda_c1bcd173 {
struct TESForm {
    bool IsDeleted() const { return ((flags >> 5) & 1) != 0; }

    uint8_t unk00[0x10];
    uint32_t flags;
    uint8_t unk14[0xc];
    uint8_t extra[0x10];
};

struct ExtraList;
int32_t BSFixedString_QLength(ExtraList* list);
extern uint8_t ValidFootstepTags_at_8;
void BSTScatterTableBase_SetAtImpl_BSFixedString_BSTSetKeyValuePolicy_BSTScatterTableHeapAllocator(uint8_t* registry, ExtraList* first, ExtraList* second);

struct FormArray {
    struct iterator {
        explicit iterator(TESForm** p) : current(p) {}
        bool operator!=(const iterator& other) const { return current != other.current; }
        iterator& operator++() { ++current; return *this; }
        TESForm* operator*() const { return *current; }
        TESForm** current;
    };
    iterator begin() { return iterator(size == 0 ? 0 : data); }
    iterator end() { return iterator(size == 0 ? 0 : data + size); }

    TESForm** data;
    uint32_t capacity;
    uint32_t unk0c;
    uint32_t size;
    uint32_t unk14;
};

struct TESDataHandler {
    void TESDataHandler_ForEachFormOfType_lambda_c1bcd173(int32_t group);

    uint8_t unk00[0x68];
    FormArray groups[1];
};

// Registers the extra data of every live form in the group.
void TESDataHandler::TESDataHandler_ForEachFormOfType_lambda_c1bcd173(int32_t aeType) {
    FormArray& forms = groups[aeType];
    for (FormArray::iterator it = forms.begin(), last = forms.end(); it != last; ++it) {
        TESForm* form = *it;
        if (form && !form->IsDeleted()) {
            ExtraList* extra = reinterpret_cast<ExtraList*>(form->extra);
            if (BSFixedString_QLength(extra)) {
                BSTScatterTableBase_SetAtImpl_BSFixedString_BSTSetKeyValuePolicy_BSTScatterTableHeapAllocator(&ValidFootstepTags_at_8, extra, extra);
            }
        }
    }
}
}   // namespace ns_TESDataHandler_ForEachFormOfType_lambda_c1bcd173

// @f4 0x140e8fba0  bscore/BSTArray.inl:43
namespace ns_BSTArray_BSTEventSink_BGSFootstepEvent_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_BSTEventSink_BGSFootstepEvent_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_BSTEventSink_BGSFootstepEvent_BSTArrayHeapAllocator_ctor

// @f4 0x140e8fbc0  bscore/bstevent.h:126
namespace ns_BSTEventSource_BGSFootstepEvent_ctor {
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
struct LockedLists140E8FBC0 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140E8FBC0();
};

// Starts unlocked with empty lists.
LockedLists140E8FBC0::LockedLists140E8FBC0() : flag(false)
{
}
}   // namespace ns_BSTEventSource_BGSFootstepEvent_ctor

// @f4 0x140e8fca0  bscore/BSTArray.inl:155
namespace ns_BSTArray_BSTEventSink_BGSFootstepEvent_BSTArrayHeapAllocator_dtor {
struct BSTEventSinkBGSFootstepEvent;  // BSTEventSink<BGSFootstepEvent>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<BGSFootstepEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBGSFootstepEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_BSTEventSink_BGSFootstepEvent_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkBGSFootstepEventPtrArray::BSTArray_BSTEventSink_BGSFootstepEvent_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_BSTEventSink_BGSFootstepEvent_BSTArrayHeapAllocator_dtor

// @f4 0x140e8fce0
namespace ns_BSTEventSource_BGSFootstepEvent_dtor {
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
void BSTEventSource_BGSFootstepEvent_dtor(Object* object) {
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
}   // namespace ns_BSTEventSource_BGSFootstepEvent_dtor

// @f4 0x140e8fdb0
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class BGSFootstepManager;

void BGSFootstepManager_dtor(BGSFootstepManager* object);  // BGSFootstepManager's destructor

// src: RTTI (slot 0 of BGSFootstepManager's vtable, .?AVBGSFootstepManager@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BGSFootstepManager* object, unsigned int flags)
{
    BGSFootstepManager_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}

// @f4 0x142aa9200  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSFootstepManager {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSFootstepManager();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BGSFootstepManager()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BGSFootstepManager);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSFootstepManager

// @f4 0x142aa9210  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_BGSFootstepManager[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_BGSFootstepManager()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_BGSFootstepManager, 0);
}

// @f4 0x142aa9220  game/ai/BGSFootstepManager.cpp:20
namespace ns_init_ValidFootstepTags {
void atexit_ValidFootstepTags();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_ValidFootstepTags()
{
    atexit_atonexit(atexit_ValidFootstepTags);
}
}   // namespace ns_init_ValidFootstepTags

// @f4 0x142aa9230  game/ai/BGSFootstepManager.cpp:21
void atexit_ValidMidairTags();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_ValidMidairTags()
{
    atexit_atonexit(atexit_ValidMidairTags);
}

// @f4 0x142bdfeb0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSFootstepManager {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSFootstepManager()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSFootstepManager

// @f4 0x142bdfec0
namespace ns_atexit_ValidFootstepTags {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char ValidFootstepTags_at_8;
void BSTScatterTableBase_dtor_BSFixedString_BSTSetKeyValuePolicy(void *object);

void atexit_ValidFootstepTags() { BSTScatterTableBase_dtor_BSFixedString_BSTSetKeyValuePolicy(&ValidFootstepTags_at_8); }
}   // namespace ns_atexit_ValidFootstepTags

// @f4 0x142bdfed0
namespace ns_atexit_ValidMidairTags {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char ValidMidairTags_at_8;
void BSTScatterTableBase_dtor_BSFixedString_BSTSetKeyValuePolicy(void *object);

void atexit_ValidMidairTags() { BSTScatterTableBase_dtor_BSFixedString_BSTSetKeyValuePolicy(&ValidMidairTags_at_8); }
}   // namespace ns_atexit_ValidMidairTags
