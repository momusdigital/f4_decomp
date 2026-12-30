// Functions of game/ai/BGSPlayerMusicChanger in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <float.h>
#include <stdint.h>
#include "BSTArray.h"
#include "MemoryManager.h"
#include <intrin.h>
#include "BSSpinLock.h"
#include "BSSimpleList.h"
#include "shared/HandleOwner.h"
#include "shared/ManagedObject.h"
#include "types/BGSMusicType.h"
#include "enums/BSEventNotifyControl.h"

// @f4 0x140e8fe80  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSPlayerMusicChanger_lambda_3917b636_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* apList, void* apObject, unsigned int auiValue);

bool BGSPlayerMusicChanger_lambda_3917b636_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_NiNode(BSTSingletonSDMBase_pinstanceS_BSModelDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_BGSPlayerMusicChanger_lambda_3917b636_operator_call

// @f4 0x140e8fed0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSPlayerMusicChanger_lambda_4b841932_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSPlayerMusicChanger_lambda_4b841932_operator_call(void* context, ManagedObject* const& aHandle)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSModelDB);
    ManagedObject* item = aHandle;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_BGSPlayerMusicChanger_lambda_4b841932_operator_call

// @f4 0x140e90030  game/ai/BGSPlayerMusicChanger.cpp:78
namespace ns_BGSPlayerMusicChanger_ProcessEvent_BGSActorDeathEvent {
struct NiRefObject
{
    virtual ~NiRefObject();
    virtual void DeleteThis();
    long m_uiRefCount;
    void release()
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3ff) == 0)
            DeleteThis();
    }
};

struct Ref
{
    char pad00[0x20];
    NiRefObject handle;
};


struct Info
{
    char pad00[0x20];
    char data20[8];
    uint8_t flags28;            // 0x28
};

struct Request
{
    void* target;               // 0x00
    uint32_t kind;              // 0x08
    char pad0c[4];
    const char* name;           // 0x10
};

extern const char str_empty[];

void BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(void* handle, Ref** out);
Info* BGSAudio_QDeathMusic();
void BSMusicEvent_ProcessEvent(Request* req);

struct BGSPlayerMusicChanger
{
    virtual void Slot0();
    virtual int BGSPlayerMusicChanger_ProcessEvent(void* event);
    Ref* actor;       // 0x08
};

int BGSPlayerMusicChanger::BGSPlayerMusicChanger_ProcessEvent(void* aEvt)
{
    Ref* spactor = 0;
    BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(aEvt, &spactor);
    Ref* a = actor;
    Ref* r = spactor;
    if (a && a == r)
    {
        Info* info = BGSAudio_QDeathMusic();
        if (info && (info->flags28 & 1))
        {
            Request req;
            req.kind = 0;
            req.target = info->data20;
            req.name = str_empty;
            BSMusicEvent_ProcessEvent(&req);
        }
    }
    if (r)
        r->handle.release();
    return Continue;
}
}   // namespace ns_BGSPlayerMusicChanger_ProcessEvent_BGSActorDeathEvent

// @f4 0x140e900d0  game/ai/BGSPlayerMusicChanger.cpp:35
namespace ns_BGSPlayerMusicChanger_SetPlayer {
class BGSPlayerMusicChanger;
class PlayerCharacter;
extern "C" void BSTEventSource_BGSActorCellEvent_RegisterSink(void* self, void* arg);
extern "C" void BSTEventSource_BGSActorDeathEvent_RegisterSink(void* self, void* arg);

extern "C" void BGSPlayerMusicChanger_SetPlayer(BGSPlayerMusicChanger* self, PlayerCharacter* apPlayer)
{
    if (apPlayer == nullptr) {
        return;
    }
    uint8_t* p = reinterpret_cast<uint8_t*>(apPlayer);
    *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(self) + 0x10) = apPlayer;
    BSTEventSource_BGSActorCellEvent_RegisterSink(p + 0x4C8, self);
    BSTEventSource_BGSActorDeathEvent_RegisterSink(p + 0x520, reinterpret_cast<uint8_t*>(self) + 8);
}
}   // namespace ns_BGSPlayerMusicChanger_SetPlayer

// @f4 0x140e90120  game/ai/BGSPlayerMusicChanger.cpp:105
namespace ns_BGSPlayerMusicChanger_Revert {
// Description passed with the release request.
extern char str_empty[];

// Arguments of the release callback.
struct ReleaseArgs
{
    void* object;   // +0x00
    int reason;     // +0x08
    void* info;     // +0x10
};

void BSMusicEvent_ProcessEvent(ReleaseArgs* args);

// Object whose owned pointer is cleared by this function.
struct BGSPlayerMusicChanger
{
    char reserved[0x18];
    BGSMusicType* pLastCellMusic;    // +0x18
    void Revert();
};

void BGSPlayerMusicChanger::Revert()
{
    void* target = pLastCellMusic;
    if (target) {
        ReleaseArgs args;
        args.object = (char*)target + 0x20;
        args.reason = 2;
        args.info = str_empty;
        BSMusicEvent_ProcessEvent(&args);
        pLastCellMusic = 0;
    }
}
}   // namespace ns_BGSPlayerMusicChanger_Revert

// @f4 0x140e90170  game/ai/BGSPlayerMusicChanger.cpp:116
struct Object;

struct Object
{
	char pad00[0x18];
	unsigned __int64 u18;
};

void BGSSaveGameBuffer_SaveFormID_TESForm(unsigned __int64, unsigned __int64, unsigned int);

void BGSPlayerMusicChanger_SaveGame(Object* apThis, unsigned __int64 auiArg1)
{
	BGSSaveGameBuffer_SaveFormID_TESForm(auiArg1, apThis->u18, 0);
}

// @f4 0x140e90190  game/ai/BGSPlayerMusicChanger.cpp:123
namespace ns_BGSPlayerMusicChanger_LoadGame {
class BGSLoadGameBuffer;
extern "C" void BGSLoadGameBuffer_LoadFormID(void* self, void* out);
extern "C" void* TESForm_GetFormByNumericID(uint32_t handle);
extern "C" void* RTDynamicCast(void* obj, void* type, void* srcType, void* targetType, int flags);
extern "C" void BSMusicEvent_ProcessEvent(void* self);
extern "C" uint8_t str_empty;
extern "C" uint8_t BGSMusicType_RTTI_Type_Descriptor;
extern "C" uint8_t TESForm_RTTI_Type_Descriptor;

struct BGSPlayerMusicChanger {
    uint8_t unk00[0x18];
    void* pLastCellMusic;
};

struct Ref {
    uint8_t unk00[0x20];
};

extern "C" void BGSPlayerMusicChanger_LoadGame(BGSPlayerMusicChanger* self, BGSLoadGameBuffer* apLoadGameBuffer)
{
    uint32_t handle = 0;
    BGSLoadGameBuffer_LoadFormID(apLoadGameBuffer, &handle);
    void* obj = TESForm_GetFormByNumericID(handle);
    void* cast = RTDynamicCast(obj, nullptr, &TESForm_RTTI_Type_Descriptor, &BGSMusicType_RTTI_Type_Descriptor, 0);
    void* rbx = cast;
    void* old = self->pLastCellMusic;
    if (old != rbx) {
        void* a;
        if (old != nullptr) {
            a = reinterpret_cast<uint8_t*>(old) + 0x20;
        } else {
            a = nullptr;
        }
        uint8_t* rbp = &str_empty;
        uint8_t buf[0x20];
        *reinterpret_cast<void**>(buf) = a;
        *reinterpret_cast<uint32_t*>(buf + 8) = 2;
        *reinterpret_cast<void**>(buf + 0x10) = rbp;
        BSMusicEvent_ProcessEvent(buf);
        void* b;
        if (rbx != nullptr) {
            b = reinterpret_cast<uint8_t*>(rbx) + 0x20;
        } else {
            b = nullptr;
        }
        *reinterpret_cast<void**>(buf) = b;
        *reinterpret_cast<uint32_t*>(buf + 8) = 0;
        *reinterpret_cast<void**>(buf + 0x10) = rbp;
        BSMusicEvent_ProcessEvent(buf);
        self->pLastCellMusic = rbx;
    }
}
}   // namespace ns_BGSPlayerMusicChanger_LoadGame

// @f4 0x140e90270  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSPlayerMusicChanger_lambda_60cd2542_operator_call {
// Opaque entry of the global handle store.
struct HandleEntry;

// The store keeps its entry table 0x200 bytes into the global object.
extern HandleEntry* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* table, void* entry, uint32_t key);

// Drops the handle held through the pointer to pointer when it is set.
bool BGSPlayerMusicChanger_lambda_60cd2542_operator_call(HandleOwner* owner, void** aHandle)
{
    void* entry = *aHandle;
    if (entry)
    {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB((char*)BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace ns_BGSPlayerMusicChanger_lambda_60cd2542_operator_call

// @f4 0x140e902f0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSPlayerMusicChanger_lambda_7278915a_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* apList, void* apObject, unsigned int auiValue);

bool BGSPlayerMusicChanger_lambda_7278915a_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_BSAnimationDBData(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_BGSPlayerMusicChanger_lambda_7278915a_operator_call

// @f4 0x140e90380  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSPlayerMusicChanger_lambda_03c74f57_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* context, void* entry);

bool BGSPlayerMusicChanger_lambda_03c74f57_operator_call(void*, void* aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_BGSPlayerMusicChanger_lambda_03c74f57_operator_call

// @f4 0x140e903a0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSPlayerMusicChanger_lambda_03c74f57_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* apManager, void* apArg);

bool BGSPlayerMusicChanger_lambda_03c74f57_helper_func_cdecl(void* aHandle)
{
	BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
	return true;
}
}   // namespace ns_BGSPlayerMusicChanger_lambda_03c74f57_helper_func_cdecl

// @f4 0x140e903f0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSPlayerMusicChanger_lambda_ae169a77_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSPlayerMusicChanger_lambda_ae169a77_operator_call(void* context, ManagedObject* const& aHandle)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB);
    ManagedObject* item = aHandle;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_BGSPlayerMusicChanger_lambda_ae169a77_operator_call

// @f4 0x140e90440  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSPlayerMusicChanger_lambda_ae169a77_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSPlayerMusicChanger_lambda_ae169a77_helper_func_cdecl(ManagedObject* const& aHandle)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB);
    ManagedObject* item = aHandle;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_BGSPlayerMusicChanger_lambda_ae169a77_helper_func_cdecl

// @f4 0x140e90510  bscore/bstarrayalg.h:197
struct Arr { void* data; uint8_t unknown8[8]; uint32_t count; };
// Finds the first slot at or after start matching the key, returning its index or -1.
int Find_BGSActorDeathEvent_ArrayEqualFunctor(Arr* arr, void* key, uint32_t start)
{
    int result = -1;
    uint32_t count = arr->count;
    for (uint32_t i = start; i < count && result == -1; ++i) {
        if (((void**)arr->data)[i] == *(void**)key)
            result = i;
    }
    return result;
}

// @f4 0x140e90560  bscore/bstarrayalg.h:220
namespace ns_Find_BSTEventSink_BGSActorDeathEvent {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t Find_BSTEventSink_BGSActorDeathEvent(PointerArray* arArray, void* const& arValue)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < arArray->size && index == -1; ++i) {
        if (arArray->elements[i] == arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTEventSink_BGSActorDeathEvent

// @f4 0x140e905b0  bscore/bstarrayalg.h:305
namespace ns_IsInArray_BGSActorDeathEvent_ArrayEqualFunctor {
struct BSTEventSinkBGSActorDeathEvent;  // BSTEventSink<BGSActorDeathEvent>

// BSTArray<BSTEventSink<BGSActorDeathEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBGSActorDeathEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<BGSActorDeathEvent>*, BSTEventSink<BGSActorDeathEvent>*>: tells whether two items are the same.
struct BSTEventSinkBGSActorDeathEventEqualFunctor {
    bool operator()(const BSTEventSinkBGSActorDeathEvent* a, const BSTEventSinkBGSActorDeathEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray(BSTEventSinkBGSActorDeathEventPtrArray& arArray, BSTEventSinkBGSActorDeathEvent*& arValue, BSTEventSinkBGSActorDeathEventEqualFunctor& arFunctor)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (arFunctor(static_cast<BSTEventSinkBGSActorDeathEvent**>(arArray.data)[i], arValue)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_BGSActorDeathEvent_ArrayEqualFunctor

// @f4 0x140e90610  bscore/bstarrayalg.h:310
namespace ns_IsInArray_BSTEventSink_BGSActorDeathEvent {
struct BSTEventSinkBGSActorDeathEvent;  // BSTEventSink<BGSActorDeathEvent>

// BSTArray<BSTEventSink<BGSActorDeathEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBGSActorDeathEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray(BSTEventSinkBGSActorDeathEventPtrArray& arArray, BSTEventSinkBGSActorDeathEvent*& arValue)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkBGSActorDeathEvent**>(arArray.data)[i] == arValue) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_BSTEventSink_BGSActorDeathEvent

// @f4 0x140e90690  bscore/BSTArray.inl:584
namespace ns_BSTArray_BSTEventSink_BGSActorDeathEvent_BSTArrayHeapAllocator_Add {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t BSTArray_BSTEventSink_BGSActorDeathEvent_BSTArrayHeapAllocator_Add(PointerArray* array, void* const& aValue) {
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
}   // namespace ns_BSTArray_BSTEventSink_BGSActorDeathEvent_BSTArrayHeapAllocator_Add

// @f4 0x140e906f0  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_BGSActorDeathEvent {
struct BSTEventSinkBGSActorDeathEvent;  // BSTEventSink<BGSActorDeathEvent>

// BSTArray<BSTEventSink<BGSActorDeathEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBGSActorDeathEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkBGSActorDeathEventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkBGSActorDeathEvent*));
}
}   // namespace ns_BSTArray_AddUninitialized_BGSActorDeathEvent

// @f4 0x140e90740  bscore/BSTArray.inl:1478
namespace ns_BSTArray_BSTEventSink_BGSActorDeathEvent_BSTArrayHeapAllocator_MoveItems {
struct BSTEventSinkBGSActorDeathEvent;  // BSTEventSink<BGSActorDeathEvent>

// BSTArray<BSTEventSink<BGSActorDeathEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBGSActorDeathEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkBGSActorDeathEventPtrArray::MoveItems(uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    BSTArrayBase::MoveItems(data, aiDestIndex, aiSrcIndex, aiCount, sizeof(BSTEventSinkBGSActorDeathEvent*));
}
}   // namespace ns_BSTArray_BSTEventSink_BGSActorDeathEvent_BSTArrayHeapAllocator_MoveItems

// @f4 0x140e90770  bscore/bstevent.h:131
namespace ns_BSTEventSource_BGSActorDeathEvent_RegisterSink {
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

// Adds a sink once (to the pending list while an event is being sent) and drops it from the pending removals.
void BSTEventSource_BGSActorDeathEvent_RegisterSink(EventSinkLists* source, void* pSink)
{
    if (!pSink)
        return;
    BSSpinLock_Lock(&source->lock, 0);
    if (source->notifying > 0)
    {
        SinkArray* list = &source->pendingRegisters;
        if (list->Find(pSink) == 0xFFFFFFFF)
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
        if (list->Find(pSink) == 0xFFFFFFFF)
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
    uint32_t index = source->pendingUnregisters.Find(pSink);
    if (index != 0xFFFFFFFF)
        source->pendingUnregisters.RemoveAt(index);
    source->lock.Unlock();
}
}   // namespace ns_BSTEventSource_BGSActorDeathEvent_RegisterSink

// @f4 0x140e90920  bscore/BSTArray.inl:1146
void BSTArray_RemoveFast_BGSActorDeathEvent(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - first - count;
    const uint32_t moved = remaining < count ? remaining : count;
    array->elements.MoveItems(array->allocator.data, first, array->elements.size - moved,
                              moved, 8);
    array->elements.size -= count;
}

// @f4 0x142aa9240  bsmain/bspointerhandlemanager.h:615
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSPlayerMusicChanger {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSPlayerMusicChanger();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSPlayerMusicChanger() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSPlayerMusicChanger);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSPlayerMusicChanger

// @f4 0x142aa9270  bsmain/bspointerhandlemanager.h:614
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_BGSPlayerMusicChanger()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}

// @f4 0x142aa9280  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSPlayerMusicChanger {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSPlayerMusicChanger();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSPlayerMusicChanger()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSPlayerMusicChanger);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSPlayerMusicChanger

// @f4 0x142aa9290  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BGSPlayerMusicChanger {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BGSPlayerMusicChanger();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BGSPlayerMusicChanger()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BGSPlayerMusicChanger);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BGSPlayerMusicChanger

// @f4 0x142aa92a0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSPlayerMusicChanger {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSPlayerMusicChanger();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSPlayerMusicChanger()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSPlayerMusicChanger);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSPlayerMusicChanger

// @f4 0x142aa92b0  bsresource/bsresourcestreamer.h:162
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BGSPlayerMusicChanger();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BGSPlayerMusicChanger()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BGSPlayerMusicChanger);
}

// @f4 0x142aa92c0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSPlayerMusicChanger {
void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSPlayerMusicChanger();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSPlayerMusicChanger()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSPlayerMusicChanger);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSPlayerMusicChanger

// @f4 0x142aa92d0  bscore/bscoremath.h:47
namespace ns_init_DEG_15_BGSPlayerMusicChanger {
extern float DEG_1_BGSPlayerMusicChanger;
extern float real_41700000;
extern float DEG_15_BGSPlayerMusicChanger;

void init_DEG_15_BGSPlayerMusicChanger()
{
	DEG_15_BGSPlayerMusicChanger = real_41700000 * DEG_1_BGSPlayerMusicChanger;
}
}   // namespace ns_init_DEG_15_BGSPlayerMusicChanger

// @f4 0x142aa92f0  bscore/bscoremath.h:44
namespace ns_init_DEG_1_BGSPlayerMusicChanger {
extern float DEG_TO_RAD_BGSPlayerMusicChanger;
extern float DEG_1_BGSPlayerMusicChanger;

void init_DEG_1_BGSPlayerMusicChanger()
{
    DEG_1_BGSPlayerMusicChanger = DEG_TO_RAD_BGSPlayerMusicChanger;
}
}   // namespace ns_init_DEG_1_BGSPlayerMusicChanger

// @f4 0x142aa9310  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_BGSPlayerMusicChanger[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_BGSPlayerMusicChanger()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_BGSPlayerMusicChanger, 0);
}

// @f4 0x142aa9320  bshavok/bhkconvert.h:58
namespace ns_init_bhkConvert_fBS2HkScaleSC_BGSPlayerMusicChanger {
extern float fHk2BSScaleSC_BGSPlayerMusicChanger;
extern float fBS2HkScaleSC_BGSPlayerMusicChanger;

float init_bhkConvert_fBS2HkScaleSC_BGSPlayerMusicChanger()
{
    fBS2HkScaleSC_BGSPlayerMusicChanger = 1.0f / fHk2BSScaleSC_BGSPlayerMusicChanger;
    return 1.0f / fHk2BSScaleSC_BGSPlayerMusicChanger;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_BGSPlayerMusicChanger

// @f4 0x142aa9340  bspathfinding/MovementDefines.h:247
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_BGSPlayerMusicChanger {
extern float DEG_15_BGSPlayerMusicChanger;
extern float fMaxAngleToConsiderForwardC_BGSPlayerMusicChanger;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_BGSPlayerMusicChanger()
{
    fMaxAngleToConsiderForwardC_BGSPlayerMusicChanger = DEG_15_BGSPlayerMusicChanger;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_BGSPlayerMusicChanger

// @f4 0x142aa9360  bspathfinding/MovementDefines.h:205
namespace ns_init_Movement_Constants_fSmallAngleS_BGSPlayerMusicChanger {
extern float DEG_1_BGSPlayerMusicChanger;
extern float fSmallAngleS_BGSPlayerMusicChanger;

void init_Movement_Constants_fSmallAngleS_BGSPlayerMusicChanger()
{
    fSmallAngleS_BGSPlayerMusicChanger = DEG_1_BGSPlayerMusicChanger;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_BGSPlayerMusicChanger

// @f4 0x142aa9380  bspathfinding/MovementDefines.h:208
extern float DEG_1_BGSPlayerMusicChanger;
extern float fSmallAngleSpeedS_BGSPlayerMusicChanger;

void init_Movement_Constants_fSmallAngleSpeedS_BGSPlayerMusicChanger()
{
    fSmallAngleSpeedS_BGSPlayerMusicChanger = DEG_1_BGSPlayerMusicChanger;
}

// @f4 0x142aa93a0  bshavok/bhkconvert.h:61
namespace ns_init_bhkConvert_vBS2HkScaleSC_BGSPlayerMusicChanger {
extern float fBS2HkScaleSC_BGSPlayerMusicChanger;
extern float vBS2HkScaleSC_BGSPlayerMusicChanger;
extern float vBS2HkScaleSC_m128_f32_1_BGSPlayerMusicChanger;
extern float vBS2HkScaleSC_m128_f32_2_BGSPlayerMusicChanger;

void init_bhkConvert_vBS2HkScaleSC_BGSPlayerMusicChanger()
{
	vBS2HkScaleSC_BGSPlayerMusicChanger = fBS2HkScaleSC_BGSPlayerMusicChanger;
	vBS2HkScaleSC_m128_f32_1_BGSPlayerMusicChanger = fBS2HkScaleSC_BGSPlayerMusicChanger;
	vBS2HkScaleSC_m128_f32_2_BGSPlayerMusicChanger = fBS2HkScaleSC_BGSPlayerMusicChanger;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_BGSPlayerMusicChanger

// @f4 0x142aa93d0  bshavok/bhkconvert.h:55
namespace ns_init_bhkConvert_vHk2BSScaleSC_BGSPlayerMusicChanger {
extern float fHk2BSScaleSC_BGSPlayerMusicChanger;
extern float vHk2BSScaleSC_BGSPlayerMusicChanger;
extern float vHk2BSScaleSC_m128_f32_1_BGSPlayerMusicChanger;
extern float vHk2BSScaleSC_m128_f32_2_BGSPlayerMusicChanger;

void init_bhkConvert_vHk2BSScaleSC_BGSPlayerMusicChanger()
{
	vHk2BSScaleSC_BGSPlayerMusicChanger = fHk2BSScaleSC_BGSPlayerMusicChanger;
	vHk2BSScaleSC_m128_f32_1_BGSPlayerMusicChanger = fHk2BSScaleSC_BGSPlayerMusicChanger;
	vHk2BSScaleSC_m128_f32_2_BGSPlayerMusicChanger = fHk2BSScaleSC_BGSPlayerMusicChanger;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_BGSPlayerMusicChanger

// @f4 0x142bdfee0
namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSPlayerMusicChanger {
// src: modding community (handle reference count: low 10 bits count references)
struct BSHandleRefObject
{
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    volatile long refCount; // 0x08
};

struct HandleEntry
{
    uint32_t           handle;    // 0x00
    BSHandleRefObject* reference; // 0x08
};

extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[0x200000];

// Runs at exit: releases the reference held by every entry of the handle table, last entry first.
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSPlayerMusicChanger()
{
    HandleEntry* entry = &BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[0x200000];
    for (int32_t i = 0x1FFFFF; i >= 0; --i)
    {
        --entry;
        BSHandleRefObject* reference = entry->reference;
        if (reference)
        {
            if (((_InterlockedExchangeAdd(&reference->refCount, -1) - 1) & 0x3FF) == 0)
            {
                reference->DeleteThis();
            }
        }
    }
}
}   // namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSPlayerMusicChanger

// @f4 0x142bdff40
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSPlayerMusicChanger {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSPlayerMusicChanger()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSPlayerMusicChanger

// @f4 0x142bdff50
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BGSPlayerMusicChanger {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BGSPlayerMusicChanger()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BGSPlayerMusicChanger

// @f4 0x142bdff60
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSPlayerMusicChanger {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSPlayerMusicChanger()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSPlayerMusicChanger

// @f4 0x142bdff70
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BGSPlayerMusicChanger {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BGSPlayerMusicChanger()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BGSPlayerMusicChanger

// @f4 0x142bdff80
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSPlayerMusicChanger {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSPlayerMusicChanger()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSPlayerMusicChanger
