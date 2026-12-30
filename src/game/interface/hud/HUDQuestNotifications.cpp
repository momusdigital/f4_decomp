// Functions of game/interface/hud/HUDQuestNotifications in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <new>
#include <stdint.h>
#include "MemoryManager.h"
#include <memory>
#include "shared/BSGFxShaderFXTarget.h"
#include "shared/BSTArrayIterator.h"
#include "shared/BSTValueEvent.h"
#include "shared/BSTValueEventSourceSingleton.h"
#include "shared/BSTValueRequestEvent.h"
#include "shared/BSTValueState.h"
#include "shared/CanDisplayNextHUDObjective.h"
#include "shared/GlobalEventSourceHolder.h"
#include "shared/HandleEntry.h"
#include "shared/HandleRefObject.h"
#include "shared/ManagedObject.h"
#include "shared/OptionalEventValue.h"
#include "shared/OptionalSourceValue.h"
#include "shared/OwnerStandIn.h"
#include "shared/Part.h"
#include "shared/RegisteredObject.h"
#include "shared/ShowingExperienceEvent.h"
#include "shared/SinkFlag.h"
#include "shared/SinkLock.h"
#include "BSTEventSource.h"
#include "BSTEventSink.h"
#include "enums/BSEventNotifyControl.h"

// @f4 0x140a83b30  game/interface/hud/HUDQuestNotifications.cpp:33
uint64_t nsHUDModes_QQuestUpdateModesA();
uint64_t HUDComponentBase_ctor(uint64_t, uint64_t, uint64_t, uint64_t);
uint64_t BSTValueEventSink_HUDQuestVaultBoySwfName_ctor(uint64_t);
uint64_t HUDComponentBase_DisableWidgetDisplay(uint64_t);

extern unsigned char HUDQuestVaultBoy_vftable_BSGFxDisplayObject[];
extern unsigned char HUDQuestVaultBoy_vftable_BSTEventSink[];
extern float fQuestFadePerSecond_uValue_str;

uint64_t HUDQuestVaultBoy_ctor(uint64_t self, uint64_t arFlashObject, uint64_t apMemberName)
{
    const uint64_t callResult1 = nsHUDModes_QQuestUpdateModesA();
    HUDComponentBase_ctor(self, arFlashObject, apMemberName, callResult1);
    *reinterpret_cast<uint64_t*>(self) = reinterpret_cast<uintptr_t>(HUDQuestVaultBoy_vftable_BSGFxDisplayObject);
    *reinterpret_cast<uint64_t*>(self + 0x50) = reinterpret_cast<uintptr_t>(HUDQuestVaultBoy_vftable_BSTEventSink);
    BSTValueEventSink_HUDQuestVaultBoySwfName_ctor(self + 0xf8);
    *reinterpret_cast<uint8_t*>(self + 0x120) = 0;
    HUDComponentBase_DisableWidgetDisplay(self);
    const float value8 = fQuestFadePerSecond_uValue_str;
    *reinterpret_cast<float*>(self + 0xe8) = value8;
    return self;
}

// @f4 0x140a841a0  game/interface/hud/HUDQuestNotifications.cpp:90
namespace ns_HUDObjectiveUpdates_dtor {
struct ActionTemp;

extern uint8_t HUDObjectiveUpdates_vftable_BSGFxDisplayObject;
extern uint8_t HUDObjectiveUpdates_vftable_BSTEventSink;
extern uint8_t BSTValueEventSink_ShowingExperienceEvent_vftable;
extern uint8_t BSTEventSink_ShowingExperienceEvent_vftable;
extern uint8_t BSTValueEventSink_HUDObjectiveDisplayEvent_vftable;
extern uint8_t BSTEventSink_HUDObjectiveDisplayEvent_vftable;
extern uint8_t* BSTSingletonSDMBase_pinstanceS_EventSource_ShowingExperienceEvent;
extern uint8_t* BSTSingletonSDMBase_pinstanceS_EventSource_HUDObjectiveDisplayEvent;

void BSTArray_dtor_BSGFxShaderFXTarget_64(void* subobject);
void BSTEventSource_ShowingExperienceEvent_UnregisterSink(void* manager, void* sink);
void BSTEventSource_HUDObjectiveDisplayEvent_UnregisterSink(void* manager, void* sink);
void BSFixedStringCS_dtor(ActionTemp*);
void BSTValueEventSource_ObjectivesInWayOfXP_dtor(void* object);
void BSTValueEventSource_CanDisplayNextHUDObjective_dtor(void* object);
void BSTArray_dtor_BSGFxFunctionBase(void* nested);
void Scaleform_GFx_Value_ObjectInterface_ObjectRelease(void* item, void* owner, void* extra);
void HUDComponentBase_dtor(void* object);

struct BSGFxObject
{
    void* pObjectInterface;
    uint32_t Type;
    uint32_t unk0c;
    void* mValue;
    uint64_t DataAux;
    void* pFunctionsA_pBuffer;
    uint64_t unk28;
    uint64_t unk30;
};

struct DisplaySink
{
    void* vptr;
    uint8_t list[0x10];
    uint8_t registered;
    uint8_t unk19[7];
};

struct ShowExpSink
{
    void* vptr;
    uint8_t unk08;
    uint8_t registered;
    uint8_t unk0a[6];
    uint64_t unk10;
};

struct HUDObjectiveUpdates
{
    void* unk00;
    uint8_t unk08[0x48];
    void* colorSinkVptr;
    uint8_t unk58[0xa0];
    BSGFxObject ObjectiveDataV;
    BSGFxObject ShownObjectivesV;
    BSGFxObject ObjectiveItemPoolV;
    uint8_t unk1a0[0x18];
    uint8_t unk1b8[0x18];
    DisplaySink CurrentObjective;
    uint8_t unk1f0[0x10];
    ShowExpSink ShowingExperience;
    uint8_t unk218[8];
};

static inline void ResetBlock(BSGFxObject* block)
{
    BSTArray_dtor_BSGFxFunctionBase(&block->pFunctionsA_pBuffer);
    uint32_t flags = block->Type;
    if ((uint8_t)(flags >> 6) & 1)
    {
        Scaleform_GFx_Value_ObjectInterface_ObjectRelease(block->pObjectInterface, block, block->mValue);
        block->pObjectInterface = 0;
    }
    block->Type = 0;
}

void HUDObjectiveUpdates_dtor(HUDObjectiveUpdates* hud)
{
    hud->unk00 = &HUDObjectiveUpdates_vftable_BSGFxDisplayObject;
    hud->colorSinkVptr = &HUDObjectiveUpdates_vftable_BSTEventSink;
    BSTArray_dtor_BSGFxShaderFXTarget_64(&hud->unk218);

    hud->ShowingExperience.vptr = &BSTValueEventSink_ShowingExperienceEvent_vftable;
    if (BSTSingletonSDMBase_pinstanceS_EventSource_ShowingExperienceEvent)
        BSTEventSource_ShowingExperienceEvent_UnregisterSink(BSTSingletonSDMBase_pinstanceS_EventSource_ShowingExperienceEvent + 0x10, &hud->ShowingExperience);

    if (hud->ShowingExperience.registered)
        hud->ShowingExperience.registered = 0;

    hud->ShowingExperience.vptr = &BSTEventSink_ShowingExperienceEvent_vftable;
    DisplaySink* display = &hud->CurrentObjective;
    display->vptr = &BSTValueEventSink_HUDObjectiveDisplayEvent_vftable;
    if (BSTSingletonSDMBase_pinstanceS_EventSource_HUDObjectiveDisplayEvent)
        BSTEventSource_HUDObjectiveDisplayEvent_UnregisterSink(BSTSingletonSDMBase_pinstanceS_EventSource_HUDObjectiveDisplayEvent + 0x10, display);

    if (display->registered)
    {
        BSFixedStringCS_dtor((ActionTemp*)display->list);
        display->registered = 0;
    }

    display->vptr = &BSTEventSink_HUDObjectiveDisplayEvent_vftable;
    BSTValueEventSource_ObjectivesInWayOfXP_dtor(&hud->unk1b8);
    BSTValueEventSource_CanDisplayNextHUDObjective_dtor(&hud->unk1a0);

    ResetBlock(&hud->ObjectiveItemPoolV);
    ResetBlock(&hud->ShownObjectivesV);
    ResetBlock(&hud->ObjectiveDataV);

    return HUDComponentBase_dtor(hud);
}
}   // namespace ns_HUDObjectiveUpdates_dtor

// @f4 0x140a84aa0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_HUDQuestNotifications_lambda_4fa3d27f_operator_call {
struct Resource;
struct ResourcePriorityQueue;

struct ResourceManager
{
    ResourcePriorityQueue& GetPriorityQueue()
    {
        const size_t priorityQueueOffset = 0x200;
        return *reinterpret_cast<ResourcePriorityQueue*>(reinterpret_cast<char*>(this) + priorityQueueOffset);
    }
};

extern ResourceManager* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(ResourcePriorityQueue* queue, Resource* resource, uint32_t priority);

struct SetResourcePriority
{
    uint32_t priority;

    bool HUDQuestNotifications_lambda_4fa3d27f_operator_call(Resource* const& entry) const;
};

bool SetResourcePriority::HUDQuestNotifications_lambda_4fa3d27f_operator_call(Resource* const& aHandle) const
{
    Resource* resource = aHandle;
    if (resource)
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(&BSTSingletonSDMBase_pinstanceS_BShkbHkxDB->GetPriorityQueue(), resource, priority);
    return false;
}
}   // namespace ns_HUDQuestNotifications_lambda_4fa3d27f_operator_call

// @f4 0x140a84b20  bsmain/BSQueuedResourceCollection.h:216
namespace ns_HUDQuestNotifications_lambda_7516fdc5_operator_call {
extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool HUDQuestNotifications_lambda_7516fdc5_operator_call(uint32_t* key, uint64_t* aHandle) {
    if (*aHandle != 0) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(&BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB->field_0200, *aHandle, *key);
    }
    return false;
}
}   // namespace ns_HUDQuestNotifications_lambda_7516fdc5_operator_call

// @f4 0x140a84bb0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_HUDQuestNotifications_lambda_acd249b4_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool HUDQuestNotifications_lambda_acd249b4_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_HUDQuestNotifications_lambda_acd249b4_operator_call

// @f4 0x140a84c00  bsmain/BSQueuedResourceCollection.h:251
namespace ns_HUDQuestNotifications_lambda_acd249b4_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool HUDQuestNotifications_lambda_acd249b4_helper_func_cdecl(ManagedObject* const& aHandle)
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
}   // namespace ns_HUDQuestNotifications_lambda_acd249b4_helper_func_cdecl

// @f4 0x140a84c80  bsmain/BSQueuedResourceCollection.h:251
namespace ns_HUDQuestNotifications_lambda_d04a5026_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool HUDQuestNotifications_lambda_d04a5026_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_HUDQuestNotifications_lambda_d04a5026_operator_call

// @f4 0x140a84ca0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_HUDQuestNotifications_lambda_d04a5026_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* manager, void* object);

// Hands the object to the global manager and reports success.
bool HUDQuestNotifications_lambda_d04a5026_helper_func_cdecl(void* aHandle) {
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_HUDQuestNotifications_lambda_d04a5026_helper_func_cdecl

// @f4 0x140a84cd0  bscore/BSTArray.inl:629
namespace ns_BSTArray_Add_BSGFxShaderFXTarget_64 {
// src: RTTI (BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<64>>): the allocator of small arrays that keep
// up to 64 bytes inline. The top bit of the capacity word says the items are stored inline at +8; otherwise +8
// points at a heap block.
template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacityAndFlag;  // 00
    uint32_t pad04;            // 04
    union {
        void* heapData;      // 08
        char inlineData[N];  // 08
    };
};

class PushedItem;

// A small array of item pointers: the allocator at +0 and the count at +0x48.
struct SmallPointerArray : public BSTSmallArrayHeapAllocator<64>, public BSTArrayBase {
};

// src: reasoned name (BSTSmallArray<T*>::push_back, one instance of the template). Appends the item and returns its
// index, or -1 when the array could not grow.
uint32_t BSTArray_Add_BSGFxShaderFXTarget_64(SmallPointerArray* array, PushedItem* aP0)
{
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<64> > functor(array);
    uint32_t index = array->AddUninitialized(functor, array->capacityAndFlag & 0x7fffffff, sizeof(PushedItem*));
    if (index != static_cast<uint32_t>(-1)) {
        PushedItem** items = (array->capacityAndFlag & 0x80000000)
                                 ? reinterpret_cast<PushedItem**>(array->inlineData)
                                 : static_cast<PushedItem**>(array->heapData);
        new (&items[index]) PushedItem*(aP0);
    }
    return index;
}
}   // namespace ns_BSTArray_Add_BSGFxShaderFXTarget_64

// @f4 0x140a84e10  bscore/bstarrayalg.h:197
namespace ns_Find_BSTValueRequestEvent_ObjectivesInWayOfXP_ArrayEqualFunctor {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t Find_BSTValueRequestEvent_ObjectivesInWayOfXP_ArrayEqualFunctor(BSTPointerArray* arArray, void* const* arValue, uint32_t aiStartIndex) {
    int32_t index = -1;
    for (uint32_t i = aiStartIndex; i < arArray->base.size && index == -1; ++i) {
        if (static_cast<void**>(arArray->allocator.data)[i] == *arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTValueRequestEvent_ObjectivesInWayOfXP_ArrayEqualFunctor

// @f4 0x140a84e60  bscore/bstarrayalg.h:220
namespace ns_Find_BSTEventSink_BSTValueRequestEvent_ObjectivesInWayOfXP {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t Find_BSTEventSink_BSTValueRequestEvent_ObjectivesInWayOfXP(PointerArray* arArray, void* const& arValue)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < arArray->size && index == -1; ++i) {
        if (arArray->elements[i] == arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTEventSink_BSTValueRequestEvent_ObjectivesInWayOfXP

// @f4 0x140a84eb0  bscore/bstarrayalg.h:197
namespace ns_Find_ObjectivesInWayOfXP_ArrayEqualFunctor {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t Find_ObjectivesInWayOfXP_ArrayEqualFunctor(BSTPointerArray* arArray, void* const* arValue, uint32_t aiStartIndex) {
    int32_t index = -1;
    for (uint32_t i = aiStartIndex; i < arArray->base.size && index == -1; ++i) {
        if (static_cast<void**>(arArray->allocator.data)[i] == *arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_ObjectivesInWayOfXP_ArrayEqualFunctor

// @f4 0x140a84f00  bscore/bstarrayalg.h:220
namespace ns_Find_BSTEventSink_ObjectivesInWayOfXP {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t Find_BSTEventSink_ObjectivesInWayOfXP(PointerArray* arArray, void* const& arValue)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < arArray->size && index == -1; ++i) {
        if (arArray->elements[i] == arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTEventSink_ObjectivesInWayOfXP

// @f4 0x140a84f50  bscore/bstsingleton.h:186
namespace ns_BSTSingletonSDM_InitSDM_BSTValueRequestEvent_ObjectivesInWayOfXP {
extern unsigned char BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_ObjectivesInWayOfXP[];
extern void* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ObjectivesInWayOfXP;
void* BSTGlobalEvent_EventSource_BSTValueRequestEvent_ObjectivesInWayOfXP_ctor(void*, void*);

void BSTSingletonSDM_InitSDM_BSTValueRequestEvent_ObjectivesInWayOfXP(void* aArg1)
{
    if (BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ObjectivesInWayOfXP == 0)
    {
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ObjectivesInWayOfXP = BSTGlobalEvent_EventSource_BSTValueRequestEvent_ObjectivesInWayOfXP_ctor(BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_ObjectivesInWayOfXP, aArg1);
    }
}
}   // namespace ns_BSTSingletonSDM_InitSDM_BSTValueRequestEvent_ObjectivesInWayOfXP

// @f4 0x140a84f80  bscore/bstsingleton.h:186
extern unsigned char BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_ObjectivesInWayOfXP[];
extern void* BSTSingletonSDMBase_pinstanceS_EventSource_ObjectivesInWayOfXP;
void* BSTGlobalEvent_EventSource_ObjectivesInWayOfXP_ctor(void*, void*);

void BSTSingletonSDM_InitSDM_BSTGlobalEvent_ObjectivesInWayOfXP(void* apArg1)
{
    if (BSTSingletonSDMBase_pinstanceS_EventSource_ObjectivesInWayOfXP == 0)
    {
        BSTSingletonSDMBase_pinstanceS_EventSource_ObjectivesInWayOfXP = BSTGlobalEvent_EventSource_ObjectivesInWayOfXP_ctor(BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_ObjectivesInWayOfXP, apArg1);
    }
}

// @f4 0x140a84fb0  bscore/bstsingleton.h:111
namespace ns_BSTSingletonSDMBase_InitSDM_BSTValueRequestEvent_ObjectivesInWayOfXP {
extern unsigned char BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_ObjectivesInWayOfXP[];
extern void* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ObjectivesInWayOfXP;
void* BSTGlobalEvent_EventSource_BSTValueRequestEvent_ObjectivesInWayOfXP_ctor(void*, void*);

void BSTSingletonSDMBase_InitSDM_BSTValueRequestEvent_ObjectivesInWayOfXP(void* aArg1)
{
    if (BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ObjectivesInWayOfXP == 0)
    {
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ObjectivesInWayOfXP = BSTGlobalEvent_EventSource_BSTValueRequestEvent_ObjectivesInWayOfXP_ctor(BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_ObjectivesInWayOfXP, aArg1);
    }
}
}   // namespace ns_BSTSingletonSDMBase_InitSDM_BSTValueRequestEvent_ObjectivesInWayOfXP

// @f4 0x140a84fe0  bscore/bstsingleton.h:111
namespace ns_BSTSingletonSDMBase_InitSDM_EventSource_ObjectivesInWayOfXP {
extern unsigned char BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_ObjectivesInWayOfXP[];
extern void* BSTSingletonSDMBase_pinstanceS_EventSource_ObjectivesInWayOfXP;
void* BSTGlobalEvent_EventSource_ObjectivesInWayOfXP_ctor(void*, void*);

void BSTSingletonSDMBase_InitSDM_EventSource_ObjectivesInWayOfXP(void* aArg1)
{
    if (BSTSingletonSDMBase_pinstanceS_EventSource_ObjectivesInWayOfXP == 0)
    {
        BSTSingletonSDMBase_pinstanceS_EventSource_ObjectivesInWayOfXP = BSTGlobalEvent_EventSource_ObjectivesInWayOfXP_ctor(BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_ObjectivesInWayOfXP, aArg1);
    }
}
}   // namespace ns_BSTSingletonSDMBase_InitSDM_EventSource_ObjectivesInWayOfXP

// @f4 0x140a85010  bscore/bstarrayalg.h:305
namespace ns_IsInArray_BSTValueRequestEvent_ObjectivesInWayOfXP_ArrayEqualFunctor {
struct BSTEventSinkBSTValueRequestEventObjectivesInWayOfXP;  // BSTEventSink<BSTValueRequestEvent<ObjectivesInWayOfXP>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<ObjectivesInWayOfXP>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventObjectivesInWayOfXPPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<BSTValueRequestEvent<ObjectivesInWayOfXP>>*, BSTEventSink<BSTValueRequestEvent<ObjectivesInWayOfXP>>*>: tells whether two items are the same.
struct BSTEventSinkBSTValueRequestEventObjectivesInWayOfXPEqualFunctor {
    bool operator()(const BSTEventSinkBSTValueRequestEventObjectivesInWayOfXP* a, const BSTEventSinkBSTValueRequestEventObjectivesInWayOfXP* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray(BSTEventSinkBSTValueRequestEventObjectivesInWayOfXPPtrArray& arArray, BSTEventSinkBSTValueRequestEventObjectivesInWayOfXP*& arValue, BSTEventSinkBSTValueRequestEventObjectivesInWayOfXPEqualFunctor& arFunctor)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (arFunctor(static_cast<BSTEventSinkBSTValueRequestEventObjectivesInWayOfXP**>(arArray.data)[i], arValue)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_BSTValueRequestEvent_ObjectivesInWayOfXP_ArrayEqualFunctor

// @f4 0x140a85070  bscore/bstarrayalg.h:310
namespace ns_IsInArray_BSTEventSink_BSTValueRequestEvent_ObjectivesInWayOfXP {
struct BSTEventSinkBSTValueRequestEventObjectivesInWayOfXP;  // BSTEventSink<BSTValueRequestEvent<ObjectivesInWayOfXP>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<ObjectivesInWayOfXP>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventObjectivesInWayOfXPPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray(BSTEventSinkBSTValueRequestEventObjectivesInWayOfXPPtrArray& arArray, BSTEventSinkBSTValueRequestEventObjectivesInWayOfXP*& arValue)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkBSTValueRequestEventObjectivesInWayOfXP**>(arArray.data)[i] == arValue) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_BSTEventSink_BSTValueRequestEvent_ObjectivesInWayOfXP

// @f4 0x140a850d0  bscore/bstarrayalg.h:305
namespace ns_IsInArray_ObjectivesInWayOfXP_ArrayEqualFunctor {
struct BSTEventSinkObjectivesInWayOfXP;  // BSTEventSink<ObjectivesInWayOfXP>

// BSTArray<BSTEventSink<ObjectivesInWayOfXP>*, BSTArrayHeapAllocator>
struct BSTEventSinkObjectivesInWayOfXPPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<ObjectivesInWayOfXP>*, BSTEventSink<ObjectivesInWayOfXP>*>: tells whether two items are the same.
struct BSTEventSinkObjectivesInWayOfXPEqualFunctor {
    bool operator()(const BSTEventSinkObjectivesInWayOfXP* a, const BSTEventSinkObjectivesInWayOfXP* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray(BSTEventSinkObjectivesInWayOfXPPtrArray& arArray, BSTEventSinkObjectivesInWayOfXP*& arValue, BSTEventSinkObjectivesInWayOfXPEqualFunctor& arFunctor)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (arFunctor(static_cast<BSTEventSinkObjectivesInWayOfXP**>(arArray.data)[i], arValue)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_ObjectivesInWayOfXP_ArrayEqualFunctor

// @f4 0x140a85130  bscore/bstarrayalg.h:310
namespace ns_IsInArray_BSTEventSink_ObjectivesInWayOfXP {
struct BSTEventSinkObjectivesInWayOfXP;  // BSTEventSink<ObjectivesInWayOfXP>

// BSTArray<BSTEventSink<ObjectivesInWayOfXP>*, BSTArrayHeapAllocator>
struct BSTEventSinkObjectivesInWayOfXPPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray(BSTEventSinkObjectivesInWayOfXPPtrArray& arArray, BSTEventSinkObjectivesInWayOfXP*& arValue)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkObjectivesInWayOfXP**>(arArray.data)[i] == arValue) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_BSTEventSink_ObjectivesInWayOfXP

// @f4 0x140a85190  bscore/BSTGlobalEvent.h:86
namespace ns_BSTGlobalEvent_Notify_BSTValueRequestEvent_HUDNotificationDisplayEvent {
struct Pool;
struct Item;

// An object whose working part sits at +0x10.  src: reasoned name
struct Owner {
    char unknown000[0x10];
    Part part;
};

extern Owner* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HUDNotificationDisplayEvent;
extern Owner* BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer;
extern Pool BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_HUDNotificationDisplayEvent;
Owner* BSTGlobalEvent_EventSource_ctor_HUDNotificationDisplayEvent(Pool* pool, Part* part);
void BSTEventSource_BSTValueRequestEvent_HUDNotificationDisplayEvent_Notify(Part* part, Item* item);

// Creates the global on first use, then hands it the item.
void BSTGlobalEvent_Notify_BSTValueRequestEvent_HUDNotificationDisplayEvent(Item* arEvent)
{
    if (!BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HUDNotificationDisplayEvent)
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HUDNotificationDisplayEvent = BSTGlobalEvent_EventSource_ctor_HUDNotificationDisplayEvent(&BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_HUDNotificationDisplayEvent, &BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer->part);
    BSTEventSource_BSTValueRequestEvent_HUDNotificationDisplayEvent_Notify(&BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HUDNotificationDisplayEvent->part, arEvent);
}
}   // namespace ns_BSTGlobalEvent_Notify_BSTValueRequestEvent_HUDNotificationDisplayEvent

// @f4 0x140a851e0  bscore/BSTGlobalEvent.h:86
namespace ns_BSTGlobalEvent_Notify_BSTValueRequestEvent_HUDObjectiveDisplayEvent {
struct Pool;
struct Item;

// An object whose working part sits at +0x10.  src: reasoned name
struct Owner {
    char unknown000[0x10];
    Part part;
};

extern Owner* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HUDObjectiveDisplayEvent;
extern Owner* BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer;
extern Pool BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_HUDObjectiveDisplayEvent;
Owner* BSTGlobalEvent_EventSource_ctor_HUDObjectiveDisplayEvent(Pool* pool, Part* part);
void BSTEventSource_BSTValueRequestEvent_HUDObjectiveDisplayEvent_Notify(Part* part, Item* item);

// Creates the global on first use, then hands it the item.
void BSTGlobalEvent_Notify_BSTValueRequestEvent_HUDObjectiveDisplayEvent(Item* arEvent)
{
    if (!BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HUDObjectiveDisplayEvent)
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HUDObjectiveDisplayEvent = BSTGlobalEvent_EventSource_ctor_HUDObjectiveDisplayEvent(&BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_HUDObjectiveDisplayEvent, &BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer->part);
    BSTEventSource_BSTValueRequestEvent_HUDObjectiveDisplayEvent_Notify(&BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HUDObjectiveDisplayEvent->part, arEvent);
}
}   // namespace ns_BSTGlobalEvent_Notify_BSTValueRequestEvent_HUDObjectiveDisplayEvent

// @f4 0x140a85230  bscore/BSTGlobalEvent.h:86
namespace ns_BSTGlobalEvent_Notify_BSTValueRequestEvent_ShowingExperienceEvent {
struct Manager {
    char pad00[0x10];
    char items[1];  // 10
};

struct Source {
    char pad00[0x10];
    char data[1];   // 10
};

// The lazily created manager, the source it is built from, and the creator.
extern Manager* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ShowingExperienceEvent;
extern Source* BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer;
extern char BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_ShowingExperienceEvent[];
Manager* BSTGlobalEvent_EventSource_ctor_ShowingExperienceEvent(void* storage, void* source);
void BSTEventSource_BSTValueRequestEvent_ShowingExperienceEvent_Notify(void* items, void* item);

// Add `item` to the manager, creating the manager on first use.
void BSTGlobalEvent_Notify_BSTValueRequestEvent_ShowingExperienceEvent(void* arEvent)
{
    Manager* manager = BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ShowingExperienceEvent;
    if (manager == NULL)
    {
        manager = BSTGlobalEvent_EventSource_ctor_ShowingExperienceEvent(BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_ShowingExperienceEvent, BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer->data);
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ShowingExperienceEvent = manager;
    }
    BSTEventSource_BSTValueRequestEvent_ShowingExperienceEvent_Notify(manager->items, arEvent);
}
}   // namespace ns_BSTGlobalEvent_Notify_BSTValueRequestEvent_ShowingExperienceEvent

// @f4 0x140a85280  bscore/BSTGlobalEvent.h:86
namespace ns_BSTGlobalEvent_Notify_CanDisplayNextHUDObjective {
struct Manager {
    char pad00[0x10];
    char items[1];  // 10
};

struct Source {
    char pad00[0x10];
    char data[1];   // 10
};

// The lazily created manager, the source it is built from, and the creator.
extern Manager* BSTSingletonSDMBase_pinstanceS_EventSource_CanDisplayNextHUDObjective;
extern Source* BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer;
extern char BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_CanDisplayNextHUDObjective[];
Manager* BSTGlobalEvent_EventSource_CanDisplayNextHUDObjective_ctor(void* storage, void* source);
void BSTEventSource_CanDisplayNextHUDObjective_Notify(void* items, void* item);

// Add `item` to the manager, creating the manager on first use.
void BSTGlobalEvent_Notify_CanDisplayNextHUDObjective(void* arEvent)
{
    Manager* manager = BSTSingletonSDMBase_pinstanceS_EventSource_CanDisplayNextHUDObjective;
    if (manager == NULL)
    {
        manager = BSTGlobalEvent_EventSource_CanDisplayNextHUDObjective_ctor(BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_CanDisplayNextHUDObjective, BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer->data);
        BSTSingletonSDMBase_pinstanceS_EventSource_CanDisplayNextHUDObjective = manager;
    }
    BSTEventSource_CanDisplayNextHUDObjective_Notify(manager->items, arEvent);
}
}   // namespace ns_BSTGlobalEvent_Notify_CanDisplayNextHUDObjective

// @f4 0x140a852d0  bscore/BSTGlobalEvent.h:86
namespace ns_BSTGlobalEvent_Notify_ObjectivesInWayOfXP {
struct Pool;
struct Item;

// An object whose working part sits at +0x10.  src: reasoned name
struct Owner {
    char unknown000[0x10];
    Part part;
};

extern Owner* BSTSingletonSDMBase_pinstanceS_EventSource_ObjectivesInWayOfXP;
extern Owner* BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer;
extern Pool BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_ObjectivesInWayOfXP;
Owner* BSTGlobalEvent_EventSource_ObjectivesInWayOfXP_ctor(Pool* pool, Part* part);
void BSTEventSource_ObjectivesInWayOfXP_Notify(Part* part, Item* item);

// Creates the global on first use, then hands it the item.
void BSTGlobalEvent_Notify_ObjectivesInWayOfXP(Item* arEvent)
{
    if (!BSTSingletonSDMBase_pinstanceS_EventSource_ObjectivesInWayOfXP)
        BSTSingletonSDMBase_pinstanceS_EventSource_ObjectivesInWayOfXP = BSTGlobalEvent_EventSource_ObjectivesInWayOfXP_ctor(&BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_ObjectivesInWayOfXP, &BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer->part);
    BSTEventSource_ObjectivesInWayOfXP_Notify(&BSTSingletonSDMBase_pinstanceS_EventSource_ObjectivesInWayOfXP->part, arEvent);
}
}   // namespace ns_BSTGlobalEvent_Notify_ObjectivesInWayOfXP

// @f4 0x140a85550  bscore/BSTArray.inl:43
namespace ns_BSTArray_ctor_ObjectivesInWayOfXP {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_ObjectivesInWayOfXP(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_ctor_ObjectivesInWayOfXP

// @f4 0x140a85570  bscore/BSTArray.inl:43
namespace ns_BSTArray_BSTEventSink_ObjectivesInWayOfXP_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_BSTEventSink_ObjectivesInWayOfXP_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_BSTEventSink_ObjectivesInWayOfXP_BSTArrayHeapAllocator_ctor

// @f4 0x140a85590  bscore/BSTArray.inl:43
namespace ns_BSTArray_ctor_BSGFxShaderFXTarget_64 {
void BSTArrayBase_ctor(void*);

void* BSTArray_ctor_BSGFxShaderFXTarget_64(void* apArg1)
{
    *reinterpret_cast<int32_t*>(apArg1) = 0x80000000;
    BSTArrayBase_ctor(reinterpret_cast<uint8_t*>(apArg1) + 0x48);
    return apArg1;
}
}   // namespace ns_BSTArray_ctor_BSGFxShaderFXTarget_64

// @f4 0x140a856b0  bscore/bstevent.h:126
namespace ns_BSTEventSource_BSTValueRequestEvent_ObjectivesInWayOfXP_ctor {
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
struct LockedLists140A856B0 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140A856B0();
};

// Starts unlocked with empty lists.
LockedLists140A856B0::LockedLists140A856B0() : flag(false)
{
}
}   // namespace ns_BSTEventSource_BSTValueRequestEvent_ObjectivesInWayOfXP_ctor

// @f4 0x140a85720  bscore/bstevent.h:126
namespace ns_BSTEventSource_ObjectivesInWayOfXP_ctor {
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
struct LockedLists140A85720 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140A85720();
};

// Starts unlocked with empty lists.
LockedLists140A85720::LockedLists140A85720() : flag(false)
{
}
}   // namespace ns_BSTEventSource_ObjectivesInWayOfXP_ctor

// @f4 0x140a85790  bscore/BSTOptional.h:142
namespace ns_BSTOptional_HUDNotificationDisplayData_ctor_HUDQuestNotifications {
// src: reasoned name. An optional pair of strings: both strings and whether there are any (+0x10).
struct OptionalStringPairCopy {
    void* first;   // 00
    void* second;  // 08
    bool present;  // 10
};

void BSFixedStringCS_ctor_2(void* string, const void* other);  // copies one string

// src: reasoned name (one instance of an optional's copy constructor, written out as a free function). Copies both
// strings when the other has a value; returns the copy.
OptionalStringPairCopy* BSTOptional_HUDNotificationDisplayData_ctor_HUDQuestNotifications(OptionalStringPairCopy* optional, const OptionalStringPairCopy* arRHS)
{
    optional->present = false;
    if (arRHS->present) {
        BSFixedStringCS_ctor_2(&optional->first, &arRHS->first);
        BSFixedStringCS_ctor_2(&optional->second, &arRHS->second);
        optional->present = true;
    }
    return optional;
}
}   // namespace ns_BSTOptional_HUDNotificationDisplayData_ctor_HUDQuestNotifications

// @f4 0x140a857d0  bscore/BSTOptional.h:142
namespace ns_BSTOptional_nsHUDTypes_ObjectiveData_ctor_HUDQuestNotifications {
struct Optional;
void BSFixedStringCS_ctor_2(Optional* target, const Optional* source); // copies the value's first member

// An optional value: two flag bytes after the value's first member, engaged flag at 0x10.
struct Optional
{
    Optional* BSTOptional_nsHUDTypes_ObjectiveData_ctor_HUDQuestNotifications(const Optional* other); // copy constructor

    // The value.
    struct Value
    {
        void CopyFrom(const Value& other)
        {
            BSFixedStringCS_ctor_2((Optional*)this, (const Optional*)&other);
            a = other.a;
            b = other.b;
        }

        uint8_t unk00[8];
        uint8_t a; // 0x08
        uint8_t b; // 0x09
    } value;
    uint8_t unk0A[6];
    bool    engaged; // 0x10
};

Optional* Optional::BSTOptional_nsHUDTypes_ObjectiveData_ctor_HUDQuestNotifications(const Optional* arRHS)
{
    engaged = false;
    if (arRHS->engaged)
    {
        value.CopyFrom(arRHS->value);
        engaged = true;
    }
    return this;
}
}   // namespace ns_BSTOptional_nsHUDTypes_ObjectiveData_ctor_HUDQuestNotifications

// @f4 0x140a858f0  bscore/BSTSmallArray.inl:129
namespace ns_BSTSmallArray_ctor_BSGFxShaderFXTarget {
void BSTArrayBase_ctor(void*);

void* BSTSmallArray_ctor_BSGFxShaderFXTarget(void* apArg1)
{
    *reinterpret_cast<int32_t*>(apArg1) = 0x80000000;
    BSTArrayBase_ctor(reinterpret_cast<uint8_t*>(apArg1) + 0x48);
    return apArg1;
}
}   // namespace ns_BSTSmallArray_ctor_BSGFxShaderFXTarget

// @f4 0x140a85920  bscore/BSTValueEvent.h:192
namespace ns_BSTValueEventSink_HUDNotificationDisplayEvent_ctor {
// vtable of BSTValueEventSink<HUDNotificationDisplayEvent> (src: RTTI)
extern const void* const BSTValueEventSink_HUDNotificationDisplayEvent_vftable[];

// The sink's vtable slot.  src: RTTI (stored first by the constructor)
struct SinkVtableSlot {
    const void* const* vtable;
    SinkVtableSlot() : vtable(BSTValueEventSink_HUDNotificationDisplayEvent_vftable) {}
};

// BSTValueEventSink<HUDNotificationDisplayEvent>: an event sink that keeps the last value it was sent.  src: RTTI
class BSTValueEventSink_HUDNotificationDisplayEvent {
public: // members
    BSTValueEventSink_HUDNotificationDisplayEvent();

    SinkVtableSlot vtable;
    uint8_t value[16];
    SinkFlag hasValue;
    uint8_t pad19[7];
    SinkFlag pending;
    uint8_t pad21[7];
    SinkLock lock;
};

// the value event source and the value request source this sink registers with, created on first use
extern char* BSTSingletonSDMBase_pinstanceS_EventSource_HUDNotificationDisplayEvent;
extern char* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HUDNotificationDisplayEvent;
extern uint8_t BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_HUDNotificationDisplayEvent[];
extern uint8_t BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_HUDNotificationDisplayEvent[];
extern char* BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer;
char* BSTGlobalEvent_EventSource_HUDNotificationDisplayEvent_ctor(void* storage, void* heap);
char* BSTGlobalEvent_EventSource_ctor_HUDNotificationDisplayEvent(void* storage, void* heap);
// register the sink with the event source; queue the sink for the current value
void BSTEventSource_HUDNotificationDisplayEvent_RegisterSink(void* source, BSTValueEventSink_HUDNotificationDisplayEvent* sink);
void BSTEventSource_BSTValueRequestEvent_HUDNotificationDisplayEvent_Notify(void* source, BSTValueEventSink_HUDNotificationDisplayEvent** sink);

// src: RTTI: constructor of BSTValueEventSink<HUDNotificationDisplayEvent> (registers with the value event source)
BSTValueEventSink_HUDNotificationDisplayEvent::BSTValueEventSink_HUDNotificationDisplayEvent()
{
    char* source = BSTSingletonSDMBase_pinstanceS_EventSource_HUDNotificationDisplayEvent;
    if (!source) {
        source = BSTGlobalEvent_EventSource_HUDNotificationDisplayEvent_ctor(BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_HUDNotificationDisplayEvent, BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer + 0x10);
        BSTSingletonSDMBase_pinstanceS_EventSource_HUDNotificationDisplayEvent = source;
    }
    BSTEventSource_HUDNotificationDisplayEvent_RegisterSink(source + 0x10, this);
    BSTValueEventSink_HUDNotificationDisplayEvent* self = this;
    char* requests = BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HUDNotificationDisplayEvent;
    if (!requests) {
        requests = BSTGlobalEvent_EventSource_ctor_HUDNotificationDisplayEvent(BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_HUDNotificationDisplayEvent, BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer + 0x10);
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HUDNotificationDisplayEvent = requests;
    }
    BSTEventSource_BSTValueRequestEvent_HUDNotificationDisplayEvent_Notify(requests + 0x10, &self);
}
}   // namespace ns_BSTValueEventSink_HUDNotificationDisplayEvent_ctor

// @f4 0x140a859d0  bscore/BSTValueEvent.h:192
namespace ns_BSTValueEventSink_HUDObjectiveDisplayEvent_ctor {
// vtable of BSTValueEventSink<HUDObjectiveDisplayEvent> (src: RTTI)
extern const void* const BSTValueEventSink_HUDObjectiveDisplayEvent_vftable[];

// The sink's vtable slot.  src: RTTI (stored first by the constructor)
struct SinkVtableSlot {
    const void* const* vtable;
    SinkVtableSlot() : vtable(BSTValueEventSink_HUDObjectiveDisplayEvent_vftable) {}
};

// BSTValueEventSink<HUDObjectiveDisplayEvent>: an event sink that keeps the last value it was sent.  src: RTTI
class BSTValueEventSink_HUDObjectiveDisplayEvent {
public: // members
    BSTValueEventSink_HUDObjectiveDisplayEvent();

    SinkVtableSlot vtable;
    uint8_t value[16];
    SinkFlag hasValue;
    uint8_t pad19[7];
    SinkFlag pending;
    uint8_t pad21[7];
    SinkLock lock;
};

// the value event source and the value request source this sink registers with, created on first use
extern char* BSTSingletonSDMBase_pinstanceS_EventSource_HUDObjectiveDisplayEvent;
extern char* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HUDObjectiveDisplayEvent;
extern uint8_t BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_HUDObjectiveDisplayEvent[];
extern uint8_t BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_HUDObjectiveDisplayEvent[];
extern char* BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer;
char* BSTGlobalEvent_EventSource_HUDObjectiveDisplayEvent_ctor(void* storage, void* heap);
char* BSTGlobalEvent_EventSource_ctor_HUDObjectiveDisplayEvent(void* storage, void* heap);
// register the sink with the event source; queue the sink for the current value
void BSTEventSource_HUDObjectiveDisplayEvent_RegisterSink(void* source, BSTValueEventSink_HUDObjectiveDisplayEvent* sink);
void BSTEventSource_BSTValueRequestEvent_HUDObjectiveDisplayEvent_Notify(void* source, BSTValueEventSink_HUDObjectiveDisplayEvent** sink);

// src: RTTI: constructor of BSTValueEventSink<HUDObjectiveDisplayEvent> (registers with the value event source)
BSTValueEventSink_HUDObjectiveDisplayEvent::BSTValueEventSink_HUDObjectiveDisplayEvent()
{
    char* source = BSTSingletonSDMBase_pinstanceS_EventSource_HUDObjectiveDisplayEvent;
    if (!source) {
        source = BSTGlobalEvent_EventSource_HUDObjectiveDisplayEvent_ctor(BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_HUDObjectiveDisplayEvent, BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer + 0x10);
        BSTSingletonSDMBase_pinstanceS_EventSource_HUDObjectiveDisplayEvent = source;
    }
    BSTEventSource_HUDObjectiveDisplayEvent_RegisterSink(source + 0x10, this);
    BSTValueEventSink_HUDObjectiveDisplayEvent* self = this;
    char* requests = BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HUDObjectiveDisplayEvent;
    if (!requests) {
        requests = BSTGlobalEvent_EventSource_ctor_HUDObjectiveDisplayEvent(BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_HUDObjectiveDisplayEvent, BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer + 0x10);
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HUDObjectiveDisplayEvent = requests;
    }
    BSTEventSource_BSTValueRequestEvent_HUDObjectiveDisplayEvent_Notify(requests + 0x10, &self);
}
}   // namespace ns_BSTValueEventSink_HUDObjectiveDisplayEvent_ctor

// @f4 0x140a85a80  bscore/BSTValueEvent.h:192
namespace ns_BSTValueEventSink_ShowingExperienceEvent_ctor {

// Request sent to the value source asking it to resend its current value.  src: RTTI
template <class T>
class BSTValueRequestEvent {
public:
    void* sink;
};

// Event sink interface.  src: RTTI
template <class T>
class BSTEventSink {
public:
    virtual int ProcessEvent(const T& event, void* source) = 0;
};

// Spin lock guarding the cached value.
struct ValueLock {
    ValueLock() {
        lock.owningThread = 0;
        lock.lockCount = 0;
    }

    volatile BSSpinLock lock;
};

// Sink that caches the latest value of a value event.  src: RTTI
template <class T>
class BSTValueEventSink : public BSTEventSink<T> {
public:
    BSTValueEventSink();
    virtual int ProcessEvent(const T& event, void* source);

    BSTValueState<T> state;
    ValueLock lock;
};

extern GlobalEventSourceHolder* BSTSingletonSDMBase_pinstanceS_EventSource_ShowingExperienceEvent;
extern GlobalEventSourceHolder* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ShowingExperienceEvent;
extern char BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_ShowingExperienceEvent[];
extern char BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_ShowingExperienceEvent[];
extern char* BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer;

GlobalEventSourceHolder* BSTGlobalEvent_EventSource_ShowingExperienceEvent_ctor(void* buffer, void* manager);
GlobalEventSourceHolder* BSTGlobalEvent_EventSource_ctor_ShowingExperienceEvent(void* buffer, void* manager);
void BSTEventSource_ShowingExperienceEvent_RegisterSink(void* source, BSTEventSink<ShowingExperienceEvent>* sink);
void BSTEventSource_BSTValueRequestEvent_ShowingExperienceEvent_Notify(void* source, BSTValueRequestEvent<ShowingExperienceEvent>* event);

template <>
BSTValueEventSink<ShowingExperienceEvent>::BSTValueEventSink()
{
    GlobalEventSourceHolder* holder = BSTSingletonSDMBase_pinstanceS_EventSource_ShowingExperienceEvent;
    if (!holder) {
        holder = BSTGlobalEvent_EventSource_ShowingExperienceEvent_ctor(BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_ShowingExperienceEvent, BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer + 0x10);
        BSTSingletonSDMBase_pinstanceS_EventSource_ShowingExperienceEvent = holder;
    }
    BSTEventSource_ShowingExperienceEvent_RegisterSink(holder->source, this);

    BSTValueRequestEvent<ShowingExperienceEvent> request;
    request.sink = this;
    GlobalEventSourceHolder* requestHolder = BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ShowingExperienceEvent;
    if (!requestHolder) {
        requestHolder = BSTGlobalEvent_EventSource_ctor_ShowingExperienceEvent(BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_ShowingExperienceEvent, BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer + 0x10);
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ShowingExperienceEvent = requestHolder;
    }
    BSTEventSource_BSTValueRequestEvent_ShowingExperienceEvent_Notify(requestHolder->source, &request);
}
}   // namespace ns_BSTValueEventSink_ShowingExperienceEvent_ctor

// @f4 0x140a85b30  bscore/BSTValueEvent.h:332
namespace ns_BSTValueEventSource_CanDisplayNextHUDObjective_ctor {

// A value that may be unset.  src: reasoned name
template <class T>
struct OptionalValue {
    T value;
    bool hasValue;

    OptionalValue(const T& v) : hasValue(false) { value = v; hasValue = true; }
};

// A spin lock whose fields are shared between threads.  src: modding community (BSSpinLock)
struct SourceLock {
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;
    SourceLock() : owningThread(0), lockCount(0) {}
};

// The manager that owns the event dispatchers; the dispatcher sits at +0x10.  src: reasoned name
struct EventHub {
    char unknown000[0x10];
    char dispatcher[8];
};

// src: reasoned name
struct HubKey {
    char unknown000[0x10];
    char key[8];
};

extern EventHub* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_CanDisplayNextHUDObjective;
extern char BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_CanDisplayNextHUDObjective;
extern HubKey* BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer;
EventHub* BSTGlobalEvent_EventSource_ctor_CanDisplayNextHUDObjective(void* storage, void* key);
void BSTEventSource_RegisterSink_CanDisplayNextHUDObjective(void* dispatcher, void* sink);

// An event source that remembers the last value it sent.  src: RTTI
template <class T>
class BSTValueEventSource {
public:
    BSTValueEventSource(const T& initial);
    virtual void Notify();

    OptionalValue<T> current;
    SourceLock lock;
};

void BSTValueEventSource_CanDisplayNextHUDObjective_BroadcastEvent(BSTValueEventSource<CanDisplayNextHUDObjective>* source);

// Starts holding the initial value, registers with the hub's dispatcher and sends the value.
template <>
BSTValueEventSource<CanDisplayNextHUDObjective>::BSTValueEventSource(const CanDisplayNextHUDObjective& initial)
    : current(initial)
{
    if (!BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_CanDisplayNextHUDObjective)
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_CanDisplayNextHUDObjective = BSTGlobalEvent_EventSource_ctor_CanDisplayNextHUDObjective(&BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_CanDisplayNextHUDObjective, BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer->key);
    BSTEventSource_RegisterSink_CanDisplayNextHUDObjective(BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_CanDisplayNextHUDObjective->dispatcher, this);
    BSTValueEventSource_CanDisplayNextHUDObjective_BroadcastEvent(this);
}
}   // namespace ns_BSTValueEventSource_CanDisplayNextHUDObjective_ctor

// @f4 0x140a85bb0  bscore/BSTValueEvent.h:332
namespace ns_BSTValueEventSource_ObjectivesInWayOfXP_ctor {
// The event type the source holds.  src: RTTI
class ObjectivesInWayOfXP {
public:
    bool value;
};

// A value that may be unset.  src: reasoned name
template <class T>
struct OptionalValue {
    T value;
    bool hasValue;

    OptionalValue(const T& v) : hasValue(false) { value = v; hasValue = true; }
};

// A spin lock whose fields are shared between threads.  src: modding community (BSSpinLock)
struct SourceLock {
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;
    SourceLock() : owningThread(0), lockCount(0) {}
};

// The manager that owns the event dispatchers; the dispatcher sits at +0x10.  src: reasoned name
struct EventHub {
    char unknown000[0x10];
    char dispatcher[8];
};

// src: reasoned name
struct HubKey {
    char unknown000[0x10];
    char key[8];
};

extern EventHub* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ObjectivesInWayOfXP;
extern char BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_ObjectivesInWayOfXP;
extern HubKey* BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer;
EventHub* BSTGlobalEvent_EventSource_BSTValueRequestEvent_ObjectivesInWayOfXP_ctor(void* storage, void* key);
void BSTEventSource_BSTValueRequestEvent_ObjectivesInWayOfXP_RegisterSink(void* dispatcher, void* sink);

// An event source that remembers the last value it sent.  src: RTTI
template <class T>
class BSTValueEventSource {
public:
    BSTValueEventSource(const T& initial);
    virtual void Notify();

    OptionalValue<T> current;
    SourceLock lock;
};

void BSTValueEventSource_ObjectivesInWayOfXP_BroadcastEvent(BSTValueEventSource<ObjectivesInWayOfXP>* source);

// Starts holding the initial value, registers with the hub's dispatcher and sends the value.
template <>
BSTValueEventSource<ObjectivesInWayOfXP>::BSTValueEventSource(const ObjectivesInWayOfXP& initial)
    : current(initial)
{
    if (!BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ObjectivesInWayOfXP)
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ObjectivesInWayOfXP = BSTGlobalEvent_EventSource_BSTValueRequestEvent_ObjectivesInWayOfXP_ctor(&BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_ObjectivesInWayOfXP, BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer->key);
    BSTEventSource_BSTValueRequestEvent_ObjectivesInWayOfXP_RegisterSink(BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ObjectivesInWayOfXP->dispatcher, this);
    BSTValueEventSource_ObjectivesInWayOfXP_BroadcastEvent(this);
}
}   // namespace ns_BSTValueEventSource_ObjectivesInWayOfXP_ctor

// @f4 0x140a85dc0
namespace ns_BSTValueEventSink_BSTEventValueData_ctor_HUDNotificationDisplayEvent {
// src: reasoned name. An optional pair of strings (flag at +0x10) followed by a byte at +0x18.
struct OptionalStringPairWithByte {
    void* first;      // 00
    void* second;     // 08
    bool present;     // 10
    char unk11[7];    // 11
    uint8_t trailing; // 18
};

void BSFixedStringCS_ctor_2(void* string, const void* other);  // copies one string

// src: reasoned name (one instance of a copy constructor, written out as a free function). Copies both strings when
// the other has a value, then the trailing byte; returns the copy.
OptionalStringPairWithByte* BSTValueEventSink_BSTEventValueData_ctor_HUDNotificationDisplayEvent(OptionalStringPairWithByte* optional, const OptionalStringPairWithByte* other)
{
    optional->present = false;
    if (other->present) {
        BSFixedStringCS_ctor_2(&optional->first, &other->first);
        BSFixedStringCS_ctor_2(&optional->second, &other->second);
        optional->present = true;
    }
    optional->trailing = other->trailing;
    return optional;
}
}   // namespace ns_BSTValueEventSink_BSTEventValueData_ctor_HUDNotificationDisplayEvent

// @f4 0x140a85e20
namespace ns_BSTValueEventSink_BSTEventValueData_ctor_HUDObjectiveDisplayEvent {
struct FlagsRecordB;

void BSFixedStringCS_ctor_2(FlagsRecordB* self, const FlagsRecordB* rhs);

struct FlagsRecordB {
    uint64_t unk00;
    uint8_t unk08;
    uint8_t unk09;
    uint8_t unk0a;
    uint8_t unk0b;
    uint32_t unk0c;
    uint8_t hasValue;
    uint8_t unk11;
    uint8_t unk12;
    uint8_t unk13;
    uint8_t unk14;
    uint8_t unk15;
    uint8_t unk16;
    uint8_t unk17;
    uint8_t flag18;
};

static inline void CopyTwoFlags(FlagsRecordB* dst, const FlagsRecordB* src)
{
    dst->unk08 = src->unk08;
    dst->unk09 = src->unk09;
}

FlagsRecordB* BSTValueEventSink_BSTEventValueData_ctor_HUDObjectiveDisplayEvent(FlagsRecordB* self, const FlagsRecordB* rhs)
{
    uint8_t* present = &self->hasValue;
    *present = 0;
    if (rhs->hasValue != 0)
    {
        BSFixedStringCS_ctor_2(self, rhs);
        CopyTwoFlags(self, rhs);
        *present = 1;
    }
    self->flag18 = rhs->flag18;
    return self;
}
}   // namespace ns_BSTValueEventSink_BSTEventValueData_ctor_HUDObjectiveDisplayEvent

// @f4 0x140a85ef0  bscore/BSTArray.inl:155
namespace ns_BSTArray_dtor_ObjectivesInWayOfXP {
struct BSTEventSinkBSTValueRequestEventObjectivesInWayOfXP;  // BSTEventSink<BSTValueRequestEvent<ObjectivesInWayOfXP>>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<BSTValueRequestEvent<ObjectivesInWayOfXP>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventObjectivesInWayOfXPPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_ObjectivesInWayOfXP();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkBSTValueRequestEventObjectivesInWayOfXPPtrArray::BSTArray_dtor_ObjectivesInWayOfXP()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_dtor_ObjectivesInWayOfXP

// @f4 0x140a85f30  bscore/BSTArray.inl:155
namespace ns_BSTArray_BSTEventSink_ObjectivesInWayOfXP_BSTArrayHeapAllocator_dtor {
struct BSTEventSinkObjectivesInWayOfXP;  // BSTEventSink<ObjectivesInWayOfXP>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<ObjectivesInWayOfXP>*, BSTArrayHeapAllocator>
struct BSTEventSinkObjectivesInWayOfXPPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_BSTEventSink_ObjectivesInWayOfXP_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkObjectivesInWayOfXPPtrArray::BSTArray_BSTEventSink_ObjectivesInWayOfXP_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_BSTEventSink_ObjectivesInWayOfXP_BSTArrayHeapAllocator_dtor

// @f4 0x140a85f70  bscore/BSTArray.inl:155
namespace ns_BSTArray_dtor_BSGFxShaderFXTarget_64 {
struct BSGFxShaderFXTarget
{
    virtual void* Delete(uint32_t flags);
};

struct SmallArray
{
    uint32_t capacityAndFlags;
    uint32_t pad04;
    union
    {
        BSGFxShaderFXTarget* local[8];
        BSGFxShaderFXTarget** heap;
    };
    BSTArrayBase base;          // 0x48

    void BSTArray_dtor_BSGFxShaderFXTarget_64();
};

void BSTSmallArrayHeapAllocatorCore_Deallocate(void* self);
void BSTArrayBase_dtor(BSTArrayBase* base);

void SmallArray::BSTArray_dtor_BSGFxShaderFXTarget_64()
{
    uint32_t inl = capacityAndFlags >> 31;
    BSGFxShaderFXTarget** first = local;
    if (!inl)
        first = heap;
    if (first)
    {
        uint32_t count = base.size;
        BSGFxShaderFXTarget** items = local;
        if (!inl)
            items = heap;
        if (count != 0)
        {
            for (uint64_t i = count; i != 0; --i, ++items)
            {
                if (*items)
                    (*items)->Delete(1);
            }
        }
        BSTSmallArrayHeapAllocatorCore_Deallocate(this);
        base.size = 0;
    }
    BSTArrayBase_dtor(&base);
}
}   // namespace ns_BSTArray_dtor_BSGFxShaderFXTarget_64

// @f4 0x140a860f0
namespace ns_BSTEventSource_BSTValueRequestEvent_ObjectivesInWayOfXP_dtor {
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
void BSTEventSource_BSTValueRequestEvent_ObjectivesInWayOfXP_dtor(Object* object) {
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
}   // namespace ns_BSTEventSource_BSTValueRequestEvent_ObjectivesInWayOfXP_dtor

// @f4 0x140a86190
namespace ns_BSTEventSource_ObjectivesInWayOfXP_dtor {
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
void BSTEventSource_ObjectivesInWayOfXP_dtor(Object* object) {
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
}   // namespace ns_BSTEventSource_ObjectivesInWayOfXP_dtor

// @f4 0x140a86300  bscore/BSTValueEvent.h:201
namespace ns_BSTValueEventSink_HUDObjectiveDisplayEvent_dtor {

// src: RTTI (BSTEventSink<Event>): receives events of one type.
template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink() {}
    virtual uint32_t ProcessEvent(const Event& event, BSTEventSource<Event>* source) = 0;
};

// src: RTTI (BSTValueEventSink<Event>, a BSTEventSink<Event>): a sink that keeps the latest value it was sent and
// takes itself off the value source when destroyed (the destructor is specialized per event below).
template <class Event>
class BSTValueEventSink : public BSTEventSink<Event> {
public:
    ~BSTValueEventSink();
    uint32_t ProcessEvent(const Event& event, BSTEventSource<Event>* source);

    Event value;    // 08
    bool hasValue;  // 09
};

// src: RTTI (HUDObjectiveDisplayEvent): the event, seen only as its 0x10 bytes.
class HUDObjectiveDisplayEvent {
public:
    char unk[0x10];
};

extern BSTValueEventSourceSingleton<HUDObjectiveDisplayEvent>* BSTSingletonSDMBase_pinstanceS_EventSource_HUDObjectiveDisplayEvent;  // the event's value source

void BSTEventSource_HUDObjectiveDisplayEvent_UnregisterSink(void* eventSource, void* sink) throw();  // removes the sink from the event source
void BSFixedStringCS_dtor(HUDObjectiveDisplayEvent* value) throw();  // destroys the value

// src: reasoned name. Destroys a sink's kept value, when there is one, as it goes out of scope.
struct KeptValueRelease_HUDObjectiveDisplayEvent {
    ~KeptValueRelease_HUDObjectiveDisplayEvent()
    {
        if (*present) {
            BSFixedStringCS_dtor(value);
            *present = false;
        }
    }

    HUDObjectiveDisplayEvent* value;
    bool* present;
};

// Takes the sink off the value source; the kept value is destroyed last.
template <>
inline BSTValueEventSink<HUDObjectiveDisplayEvent>::~BSTValueEventSink()
{
    KeptValueRelease_HUDObjectiveDisplayEvent release = { &value, &hasValue };
    if (BSTSingletonSDMBase_pinstanceS_EventSource_HUDObjectiveDisplayEvent) {
        BSTEventSource_HUDObjectiveDisplayEvent_UnregisterSink(BSTSingletonSDMBase_pinstanceS_EventSource_HUDObjectiveDisplayEvent->eventSource, this);
    }
}

// src: RTTI (BSTValueEventSink<HUDObjectiveDisplayEvent>'s destructor, written out as a free function).
void BSTValueEventSink_HUDObjectiveDisplayEvent_dtor(BSTValueEventSink<HUDObjectiveDisplayEvent>* sink)
{
    sink->BSTValueEventSink<HUDObjectiveDisplayEvent>::~BSTValueEventSink();
}
}   // namespace ns_BSTValueEventSink_HUDObjectiveDisplayEvent_dtor

// @f4 0x140a86360  bscore/BSTValueEvent.h:201
namespace ns_BSTValueEventSink_ShowingExperienceEvent_dtor {
// BSTValueEventSink<ShowingExperienceEvent>: an event sink that keeps the last value it was sent.  src: RTTI
struct BSTValueEventSink_ShowingExperienceEvent {
    const void* const* vtable;
    bool value;
    bool hasValue;
};

// vtables of BSTValueEventSink<ShowingExperienceEvent> and of its base BSTEventSink<ShowingExperienceEvent> (src: RTTI)
extern const void* const BSTValueEventSink_ShowingExperienceEvent_vftable[];
extern const void* const BSTEventSink_ShowingExperienceEvent_vftable[];
// the value event source this sink registers with (null once it is gone); its BSTEventSource lives at +0x10
extern char* BSTSingletonSDMBase_pinstanceS_EventSource_ShowingExperienceEvent;
// BSTEventSource<ShowingExperienceEvent>::UnregisterSink
void BSTEventSource_ShowingExperienceEvent_UnregisterSink(void* source, void* sink);

// src: RTTI: destructor of BSTValueEventSink<ShowingExperienceEvent> (unregisters itself, drops the cached value)
void DestroyBSTValueEventSink_ShowingExperienceEvent(BSTValueEventSink_ShowingExperienceEvent* sink)
{
    sink->vtable = BSTValueEventSink_ShowingExperienceEvent_vftable;
    if (BSTSingletonSDMBase_pinstanceS_EventSource_ShowingExperienceEvent) {
        BSTEventSource_ShowingExperienceEvent_UnregisterSink(BSTSingletonSDMBase_pinstanceS_EventSource_ShowingExperienceEvent + 0x10, sink);
    }
    bool& has = sink->hasValue;
    if (has) {
        has = false;
    }
    sink->vtable = BSTEventSink_ShowingExperienceEvent_vftable;
}
}   // namespace ns_BSTValueEventSink_ShowingExperienceEvent_dtor

// @f4 0x140a863b0  bscore/BSTValueEvent.h:343
namespace ns_BSTValueEventSource_CanDisplayNextHUDObjective_dtor {
void BSSpinLock_Lock(BSSpinLock* lock, uint32_t pauseAttempts) throw();  // BSSpinLock::Lock (spins, then yields)

// Holds a spin lock for its lifetime; the last release of the owning thread clears the owner first.
class BSAutoSpinLock {
public:
    explicit BSAutoSpinLock(BSSpinLock* lock) : lock(lock) { BSSpinLock_Lock(lock, 0); }
    ~BSAutoSpinLock()
    {
        if (lock) {
            uint32_t count = lock->lockCount;
            uint32_t remaining = count - 1;
            if (remaining == 0) {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, remaining, count);
            } else {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

    BSSpinLock* lock;
};


// src: RTTI (BSTEventSink<Event>): receives events of one type.
template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink() {}
    virtual uint32_t ProcessEvent(const Event& event, BSTEventSource<Event>* source) = 0;
};

// src: RTTI (BSTValueEventSource<Event>, a BSTEventSink<BSTValueRequestEvent<Event>>): holds the current value of
// an event under a lock and answers requests for it (the destructor is specialized per event below).
template <class Event>
class BSTValueEventSource : public BSTEventSink<BSTValueRequestEvent<Event>> {
public:
    ~BSTValueEventSource();
    uint32_t ProcessEvent(const BSTValueRequestEvent<Event>& event, BSTEventSource<BSTValueRequestEvent<Event>>* source);

    OptionalSourceValue<Event> value;  // 08
    char pad0A[2];                     // 0A
    BSSpinLock lock;                   // 0C
};

extern BSTValueEventSourceSingleton<BSTValueRequestEvent<CanDisplayNextHUDObjective>>* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_CanDisplayNextHUDObjective;  // where requests come from

void BSTEventSource_UnregisterSink_CanDisplayNextHUDObjective(void* eventSource, void* sink) throw();                   // removes the sink from the request source
void BSTValueEventSource_CanDisplayNextHUDObjective_BroadcastEvent(BSTValueEventSource<CanDisplayNextHUDObjective>* source) throw();  // sends the (now empty) value

// Stops answering requests, then empties the value and tells the sinks, under the lock.
template <>
__forceinline BSTValueEventSource<CanDisplayNextHUDObjective>::~BSTValueEventSource()
{
    if (BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_CanDisplayNextHUDObjective) {
        BSTEventSource_UnregisterSink_CanDisplayNextHUDObjective(BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_CanDisplayNextHUDObjective->eventSource, this);
    }
    {
        BSAutoSpinLock locker(&lock);
        value.Reset();
        BSTValueEventSource_CanDisplayNextHUDObjective_BroadcastEvent(this);
    }
}

// src: RTTI (BSTValueEventSource<CanDisplayNextHUDObjective>'s destructor, written out as a free function).
void BSTValueEventSource_CanDisplayNextHUDObjective_dtor(BSTValueEventSource<CanDisplayNextHUDObjective>* source)
{
    source->BSTValueEventSource<CanDisplayNextHUDObjective>::~BSTValueEventSource();
}
}   // namespace ns_BSTValueEventSource_CanDisplayNextHUDObjective_dtor

// @f4 0x140a86440  bscore/BSTValueEvent.h:343
namespace ns_BSTValueEventSource_ObjectivesInWayOfXP_dtor {
void BSSpinLock_Lock(BSSpinLock* lock, uint32_t pauseAttempts) throw();  // BSSpinLock::Lock (spins, then yields)

// Holds a spin lock for its lifetime; the last release of the owning thread clears the owner first.
class BSAutoSpinLock {
public:
    explicit BSAutoSpinLock(BSSpinLock* lock) : lock(lock) { BSSpinLock_Lock(lock, 0); }
    ~BSAutoSpinLock()
    {
        if (lock) {
            uint32_t count = lock->lockCount;
            uint32_t remaining = count - 1;
            if (remaining == 0) {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, remaining, count);
            } else {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

    BSSpinLock* lock;
};


// src: RTTI (BSTEventSink<Event>): receives events of one type.
template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink() {}
    virtual uint32_t ProcessEvent(const Event& event, BSTEventSource<Event>* source) = 0;
};

// src: RTTI (BSTValueEventSource<Event>, a BSTEventSink<BSTValueRequestEvent<Event>>): holds the current value of
// an event under a lock and answers requests for it (the destructor is specialized per event below).
template <class Event>
class BSTValueEventSource : public BSTEventSink<BSTValueRequestEvent<Event>> {
public:
    ~BSTValueEventSource();
    uint32_t ProcessEvent(const BSTValueRequestEvent<Event>& event, BSTEventSource<BSTValueRequestEvent<Event>>* source);

    OptionalSourceValue<Event> value;  // 08
    char pad0A[2];                     // 0A
    BSSpinLock lock;                   // 0C
};

// src: RTTI (ObjectivesInWayOfXP): the event; its value is one byte.
class ObjectivesInWayOfXP {
public:
    uint8_t value;
};

extern BSTValueEventSourceSingleton<BSTValueRequestEvent<ObjectivesInWayOfXP>>* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ObjectivesInWayOfXP;  // where requests come from

void BSTEventSource_BSTValueRequestEvent_ObjectivesInWayOfXP_UnregisterSink(void* eventSource, void* sink) throw();                   // removes the sink from the request source
void BSTValueEventSource_ObjectivesInWayOfXP_BroadcastEvent(BSTValueEventSource<ObjectivesInWayOfXP>* source) throw();  // sends the (now empty) value

// Stops answering requests, then empties the value and tells the sinks, under the lock.
template <>
__forceinline BSTValueEventSource<ObjectivesInWayOfXP>::~BSTValueEventSource()
{
    if (BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ObjectivesInWayOfXP) {
        BSTEventSource_BSTValueRequestEvent_ObjectivesInWayOfXP_UnregisterSink(BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ObjectivesInWayOfXP->eventSource, this);
    }
    {
        BSAutoSpinLock locker(&lock);
        value.Reset();
        BSTValueEventSource_ObjectivesInWayOfXP_BroadcastEvent(this);
    }
}

// src: RTTI (BSTValueEventSource<ObjectivesInWayOfXP>'s destructor, written out as a free function).
void BSTValueEventSource_ObjectivesInWayOfXP_dtor(BSTValueEventSource<ObjectivesInWayOfXP>* source)
{
    source->BSTValueEventSource<ObjectivesInWayOfXP>::~BSTValueEventSource();
}
}   // namespace ns_BSTValueEventSource_ObjectivesInWayOfXP_dtor

// @f4 0x140a864d0
namespace ns_BSTGlobalEvent_EventSource_BSTValueRequestEvent_ObjectivesInWayOfXP_dtor {
// vftable of BSTEventSink<BSTGlobalEvent::KillSDMEvent>.  src: RTTI
extern const void* const BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable[];
// The event source's singleton pointer.
extern void* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ObjectivesInWayOfXP;

struct LocalEventSource {
    const void* const* vftable;  // 00
    char pad08[8];
    char source[0x50];           // 10

    void BSTGlobalEvent_EventSource_BSTValueRequestEvent_ObjectivesInWayOfXP_dtor();
};
// BSTEventSource destructor.
void BSTEventSource_BSTValueRequestEvent_ObjectivesInWayOfXP_dtor(void* source);

// BSTGlobalEvent::EventSource<...> destructor: destroy the source, become a KillSDMEvent sink, clear the singleton.
void LocalEventSource::BSTGlobalEvent_EventSource_BSTValueRequestEvent_ObjectivesInWayOfXP_dtor()
{
    BSTEventSource_BSTValueRequestEvent_ObjectivesInWayOfXP_dtor(source);
    vftable = BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable;
    BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ObjectivesInWayOfXP = NULL;
}
}   // namespace ns_BSTGlobalEvent_EventSource_BSTValueRequestEvent_ObjectivesInWayOfXP_dtor

// @f4 0x140a86500
namespace ns_BSTGlobalEvent_EventSource_ObjectivesInWayOfXP_dtor {
void BSTEventSource_ObjectivesInWayOfXP_dtor(void* member);
extern const char BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable[];
extern void* BSTSingletonSDMBase_pinstanceS_EventSource_ObjectivesInWayOfXP;

void BSTGlobalEvent_EventSource_ObjectivesInWayOfXP_dtor(RegisteredObject* self)
{
    BSTEventSource_ObjectivesInWayOfXP_dtor(&self->cleanupMember);
    self->dispatch = BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable;
    BSTSingletonSDMBase_pinstanceS_EventSource_ObjectivesInWayOfXP = nullptr;
}
}   // namespace ns_BSTGlobalEvent_EventSource_ObjectivesInWayOfXP_dtor

// @f4 0x140a86530
namespace ns_BSTValueEventSink_BSTEventValueData_dtor_HUDNotificationDisplayEvent {
void BSFixedStringCS_dtor(char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void BSTValueEventSink_BSTEventValueData_dtor_HUDNotificationDisplayEvent(char* self)
{
    uint8_t value1 = *((self + 0x10));
    if (value1 != 0) {
        BSFixedStringCS_dtor((self + 0x8));
        BSFixedStringCS_dtor(self);
        *((self + 0x10)) = 0;
    }
}
}   // namespace ns_BSTValueEventSink_BSTEventValueData_dtor_HUDNotificationDisplayEvent

// @f4 0x140a86560
namespace ns_BSTValueEventSink_BSTEventValueData_dtor_HUDObjectiveDisplayEvent {
extern "C" void BSFixedStringCS_dtor(void* param);

struct TargetObject {
    uint64_t unk_field_1;
    uint64_t unk_field_2;
    uint8_t flag_10;
};

void BSTValueEventSink_BSTEventValueData_dtor_HUDObjectiveDisplayEvent(TargetObject* self) {
    if (self->flag_10 != 0) {
        BSFixedStringCS_dtor(self);
        self->flag_10 = 0;
    }
}
}   // namespace ns_BSTValueEventSink_BSTEventValueData_dtor_HUDObjectiveDisplayEvent

// @f4 0x140a865b0  bscore/BSTOptional.h:200
namespace ns_BSTOptional_HUDNotificationDisplayData_operator_assign {
// src: modding community (BSFixedString: one pooled string handle).
struct PooledStringPair {
    void* first;   // 00 (a BSFixedString)
    void* second;  // 08 (a BSFixedString)
};

void BSFixedStringCS_operator_assign(void* string, const void* other);  // BSFixedString::operator=
void BSFixedStringCS_ctor_2(void* string, const void* other);  // BSFixedString's copy constructor
void BSFixedStringCS_dtor(void* string);                     // BSFixedString's destructor

// src: reasoned name. An optional pair of strings: the value and whether there is one.
struct OptionalStringPair {
    PooledStringPair value;  // 00
    bool present;            // 10
};

// src: reasoned name (the copy assignment of an optional two-string event value, one instance of the template).
// Copies or constructs both strings from the other value, or destroys them (second first) when the other is
// empty; returns this.
OptionalStringPair* BSTOptional_HUDNotificationDisplayData_operator_assign(OptionalStringPair* self, const OptionalStringPair* arRHS)
{
    if (arRHS != self) {
        if (arRHS->present) {
            if (self->present) {
                BSFixedStringCS_operator_assign(&self->value.first, &arRHS->value.first);
                BSFixedStringCS_operator_assign(&self->value.second, &arRHS->value.second);
            } else {
                BSFixedStringCS_ctor_2(&self->value.first, &arRHS->value.first);
                BSFixedStringCS_ctor_2(&self->value.second, &arRHS->value.second);
                self->present = true;
            }
        } else if (self->present) {
            BSFixedStringCS_dtor(&self->value.second);
            BSFixedStringCS_dtor(&self->value.first);
            self->present = false;
        }
    }
    return self;
}
}   // namespace ns_BSTOptional_HUDNotificationDisplayData_operator_assign

// @f4 0x140a86640  bscore/BSTOptional.h:200
namespace ns_BSTOptional_nsHUDTypes_ObjectiveData_operator_assign {
// src: reasoned name. An optional value (0x10 bytes) with its flag at +0x10.
struct AssignedOptional10 {
    char value[0x10];  // 00
    bool present;        // 10
};

void BSTOptional_nsHUDTypes_ObjectiveData_SetValue(AssignedOptional10* optional, const AssignedOptional10* other);  // takes the other's value
void BSFixedStringCS_dtor(AssignedOptional10* optional);  // destroys the value

// src: reasoned name (one instance of an optional assignment template, written out). Takes the other's value when it
// has one; otherwise destroys ours and marks the optional empty. Returns it.
AssignedOptional10* BSTOptional_nsHUDTypes_ObjectiveData_operator_assign(AssignedOptional10* optional, const AssignedOptional10* arRHS)
{
    if (arRHS != optional) {
        if (arRHS->present) {
            BSTOptional_nsHUDTypes_ObjectiveData_SetValue(optional, arRHS);
        } else if (optional->present) {
            BSFixedStringCS_dtor(optional);
            optional->present = false;
        }
    }
    return optional;
}
}   // namespace ns_BSTOptional_nsHUDTypes_ObjectiveData_operator_assign

// @f4 0x140a867d0
namespace ns_BSTEventSink_scalar_deleting_dtor_CanDisplayNextHUDObjective {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t BSTEventSink_BSTValueRequestEvent_CanDisplayNextHUDObjective_vftable[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* BSTEventSink_scalar_deleting_dtor_CanDisplayNextHUDObjective(void** self, uint32_t flags) {
    *self = BSTEventSink_BSTValueRequestEvent_CanDisplayNextHUDObjective_vftable;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_BSTEventSink_scalar_deleting_dtor_CanDisplayNextHUDObjective

// @f4 0x140a86820
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t BSTEventSink_BSTValueRequestEvent_ObjectivesInWayOfXP_vftable[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* BSTEventSink_scalar_deleting_dtor_ObjectivesInWayOfXP(void** self, uint32_t flags) {
    *self = BSTEventSink_BSTValueRequestEvent_ObjectivesInWayOfXP_vftable;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}

// @f4 0x140a86870
namespace ns_BSTEventSink_HUDNotificationDisplayEvent_scalar_deleting_dtor {
// The game's heap: a lazily initialised singleton (state 2 = ready).
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

class HUDNotificationDisplayEvent;

// src: RTTI (BSTEventSink<HUDNotificationDisplayEvent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}

	void* BSTEventSink_HUDNotificationDisplayEvent_scalar_deleting_dtor(unsigned int flags);
};

template <>
void* BSTEventSink<HUDNotificationDisplayEvent>::BSTEventSink_HUDNotificationDisplayEvent_scalar_deleting_dtor(unsigned int flags)
{
	this->BSTEventSink::~BSTEventSink();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_BSTEventSink_HUDNotificationDisplayEvent_scalar_deleting_dtor

// @f4 0x140a868c0
namespace ns_BSTEventSink_HUDObjectiveDisplayEvent_scalar_deleting_dtor {
// The game's heap: a lazily initialised singleton (state 2 = ready).
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

class HUDObjectiveDisplayEvent;

// src: RTTI (BSTEventSink<HUDObjectiveDisplayEvent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}

	void* BSTEventSink_HUDObjectiveDisplayEvent_scalar_deleting_dtor(unsigned int flags);
};

template <>
void* BSTEventSink<HUDObjectiveDisplayEvent>::BSTEventSink_HUDObjectiveDisplayEvent_scalar_deleting_dtor(unsigned int flags)
{
	this->BSTEventSink::~BSTEventSink();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_BSTEventSink_HUDObjectiveDisplayEvent_scalar_deleting_dtor

// @f4 0x140a86910
namespace ns_BSTEventSink_ShowingExperienceEvent_scalar_deleting_dtor {
// The game's heap: a lazily initialised singleton (state 2 = ready).
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);


// src: RTTI (BSTEventSink<ShowingExperienceEvent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}

	void* BSTEventSink_ShowingExperienceEvent_scalar_deleting_dtor(unsigned int flags);
};

template <>
void* BSTEventSink<ShowingExperienceEvent>::BSTEventSink_ShowingExperienceEvent_scalar_deleting_dtor(unsigned int flags)
{
	this->BSTEventSink::~BSTEventSink();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_BSTEventSink_ShowingExperienceEvent_scalar_deleting_dtor

// @f4 0x140a86ab0
namespace ns_BSTValueEventSink_ShowingExperienceEvent_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed


// src: RTTI (BSTEventSink<Event>): receives events of one type.
template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink() {}
    virtual uint32_t ProcessEvent(const Event& event, BSTEventSource<Event>* source) = 0;
};

// src: RTTI (BSTValueEventSink<Event>, a BSTEventSink<Event>): a sink that keeps the latest value it was sent and
// takes itself off the value source when destroyed (the destructor is specialized per event below).
template <class Event>
class BSTValueEventSink : public BSTEventSink<Event> {
public:
    ~BSTValueEventSink();
    uint32_t ProcessEvent(const Event& event, BSTEventSource<Event>* source);

    Event value;    // 08
    bool hasValue;  // 09
};

extern BSTValueEventSourceSingleton<ShowingExperienceEvent>* BSTSingletonSDMBase_pinstanceS_EventSource_ShowingExperienceEvent;  // the event's value source

void BSTEventSource_ShowingExperienceEvent_UnregisterSink(void* eventSource, void* sink) throw();  // removes the sink from the event source

// Takes the sink off the value source and forgets the value it holds.
template <>
inline BSTValueEventSink<ShowingExperienceEvent>::~BSTValueEventSink()
{
    if (BSTSingletonSDMBase_pinstanceS_EventSource_ShowingExperienceEvent) {
        BSTEventSource_ShowingExperienceEvent_UnregisterSink(BSTSingletonSDMBase_pinstanceS_EventSource_ShowingExperienceEvent->eventSource, this);
    }
    if (hasValue) {
        hasValue = false;
    }
}

// src: RTTI (slot 0 of BSTValueEventSink<ShowingExperienceEvent>'s vtable: its scalar deleting destructor, written out).
// Destroys the sink and returns its memory to the engine heap when bit 0 of flags is set.
BSTValueEventSink<ShowingExperienceEvent>* BSTValueEventSink_ShowingExperienceEvent_scalar_deleting_dtor(BSTValueEventSink<ShowingExperienceEvent>* sink, uint32_t flags)
{
    sink->BSTValueEventSink<ShowingExperienceEvent>::~BSTValueEventSink();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(sink, false);
    }
    return sink;
}
}   // namespace ns_BSTValueEventSink_ShowingExperienceEvent_scalar_deleting_dtor

// @f4 0x140a86b40
namespace ns_BSTValueEventSource_CanDisplayNextHUDObjective_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void BSTValueEventSource_CanDisplayNextHUDObjective_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* BSTValueEventSource_CanDisplayNextHUDObjective_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSTValueEventSource_CanDisplayNextHUDObjective_dtor(apArg1, apArg2);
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
}   // namespace ns_BSTValueEventSource_CanDisplayNextHUDObjective_scalar_deleting_dtor

// @f4 0x140a86ba0
namespace ns_BSTValueEventSource_ObjectivesInWayOfXP_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void BSTValueEventSource_ObjectivesInWayOfXP_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* BSTValueEventSource_ObjectivesInWayOfXP_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSTValueEventSource_ObjectivesInWayOfXP_dtor(apArg1, apArg2);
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
}   // namespace ns_BSTValueEventSource_ObjectivesInWayOfXP_scalar_deleting_dtor

// @f4 0x140a86c00
namespace ns_BSTGlobalEvent_EventSource_scalar_deleting_dtor_ObjectivesInWayOfXP {
extern void* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ObjectivesInWayOfXP;
extern const void* const BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable[];
void BSTEventSource_BSTValueRequestEvent_ObjectivesInWayOfXP_dtor(void* object);
extern unsigned char MemoryManager_Instance_cbuffer[];
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* allocator, int* initializationState);
void MemoryManager_Deallocate(void* allocator, void* storage, bool aligned);

// src: RTTI BSTGlobalEventEventSourceBSTValueRequestEventObjectivesInWayOfXP; REASONED destroys the object and conditionally releases its storage.
void* DeleteBSTGlobalEventEventSourceBSTValueRequestEventObjectivesInWayOfXP(void* object, uint32_t flags) {
    BSTEventSource_BSTValueRequestEvent_ObjectivesInWayOfXP_dtor(static_cast<unsigned char*>(object) + 0x10);
    *static_cast<const void* const**>(object) = BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable;
    BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ObjectivesInWayOfXP = nullptr;
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_BSTGlobalEvent_EventSource_scalar_deleting_dtor_ObjectivesInWayOfXP

// @f4 0x140a86c70
namespace ns_BSTGlobalEvent_EventSource_ObjectivesInWayOfXP_scalar_deleting_dtor {
extern void* BSTSingletonSDMBase_pinstanceS_EventSource_ObjectivesInWayOfXP;
extern const void* const BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable[];
void BSTEventSource_ObjectivesInWayOfXP_dtor(void* object);
extern unsigned char MemoryManager_Instance_cbuffer[];
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* allocator, int* initializationState);
void MemoryManager_Deallocate(void* allocator, void* storage, bool aligned);

// src: RTTI EventSourceOfObjectivesInWayOfXP; REASONED destroys the object and conditionally releases its storage.
void* DeleteEventSourceOfObjectivesInWayOfXP(void* object, uint32_t flags) {
    BSTEventSource_ObjectivesInWayOfXP_dtor(static_cast<unsigned char*>(object) + 0x10);
    *static_cast<const void* const**>(object) = BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable;
    BSTSingletonSDMBase_pinstanceS_EventSource_ObjectivesInWayOfXP = nullptr;
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_BSTGlobalEvent_EventSource_ObjectivesInWayOfXP_scalar_deleting_dtor

// @f4 0x140a86ce0
namespace ns_HUDObjectiveUpdates_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void HUDObjectiveUpdates_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* HUDObjectiveUpdates_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    HUDObjectiveUpdates_dtor(apArg1, apArg2);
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
}   // namespace ns_HUDObjectiveUpdates_scalar_deleting_dtor

// @f4 0x140a86d40
namespace ns_HUDQuestUpdates_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void HUDQuestUpdates_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* HUDQuestUpdates_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    HUDQuestUpdates_dtor(apArg1, apArg2);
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
}   // namespace ns_HUDQuestUpdates_scalar_deleting_dtor

// @f4 0x140a86da0
namespace ns_HUDQuestVaultBoy_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void HUDQuestVaultBoy_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* HUDQuestVaultBoy_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    HUDQuestVaultBoy_dtor(apArg1, apArg2);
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
}   // namespace ns_HUDQuestVaultBoy_scalar_deleting_dtor

// @f4 0x140a86e00  bscore/BSTArray.inl:584
namespace ns_BSTArray_Add_ObjectivesInWayOfXP {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t BSTArray_Add_ObjectivesInWayOfXP(PointerArray* array, void* const& aValue) {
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
}   // namespace ns_BSTArray_Add_ObjectivesInWayOfXP

// @f4 0x140a86e60  bscore/BSTArray.inl:584
namespace ns_BSTArray_BSTEventSink_ObjectivesInWayOfXP_BSTArrayHeapAllocator_Add {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t BSTArray_BSTEventSink_ObjectivesInWayOfXP_BSTArrayHeapAllocator_Add(PointerArray* array, void* const& aValue) {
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
}   // namespace ns_BSTArray_BSTEventSink_ObjectivesInWayOfXP_BSTArrayHeapAllocator_Add

// @f4 0x140a86ec0  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_BSTValueRequestEvent_ObjectivesInWayOfXP {
struct BSTEventSinkBSTValueRequestEventObjectivesInWayOfXP;  // BSTEventSink<BSTValueRequestEvent<ObjectivesInWayOfXP>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<ObjectivesInWayOfXP>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventObjectivesInWayOfXPPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkBSTValueRequestEventObjectivesInWayOfXPPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkBSTValueRequestEventObjectivesInWayOfXP*));
}
}   // namespace ns_BSTArray_AddUninitialized_BSTValueRequestEvent_ObjectivesInWayOfXP

// @f4 0x140a86f00  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_BSTEventSink_ObjectivesInWayOfXP {
struct BSTEventSinkObjectivesInWayOfXP;  // BSTEventSink<ObjectivesInWayOfXP>

// BSTArray<BSTEventSink<ObjectivesInWayOfXP>*, BSTArrayHeapAllocator>
struct BSTEventSinkObjectivesInWayOfXPPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkObjectivesInWayOfXPPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkObjectivesInWayOfXP*));
}
}   // namespace ns_BSTArray_AddUninitialized_BSTEventSink_ObjectivesInWayOfXP

// @f4 0x140a86f40  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_BSGFxShaderFXTarget_64 {
// src: RTTI (BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<N>>): the allocator of small arrays that keep
// up to N bytes inline. The top bit of the capacity word says the items are stored inline at +8; otherwise +8
// points at a heap block.
template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacityAndFlag;  // 00
    uint32_t pad04;            // 04
    union {
        void* heapData;      // 08
        char inlineData[N];  // 08
    };
};

// A small array keeping up to 0x40 bytes inline (count after the inline space).
struct SmallArray40 : public BSTSmallArrayHeapAllocator<0x40>, public BSTArrayBase {
};

// src: reasoned name (BSTSmallArray<T>::AddUninitialized, one instance of the template). Makes room for one more
// 0x8-byte item through the small-array allocator's functor and returns its index, or -1.
uint32_t BSTArray_AddUninitialized_BSGFxShaderFXTarget_64(SmallArray40* array)
{
    uint32_t capacity = array->capacityAndFlag & 0x7fffffff;
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<0x40>> allocator(array);
    return array->AddUninitialized(allocator, capacity, 0x8);
}
}   // namespace ns_BSTArray_AddUninitialized_BSGFxShaderFXTarget_64

// @f4 0x140a86f80  bscore/BSTValueEvent.h:412
namespace ns_BSTValueEventSource_CanDisplayNextHUDObjective_BroadcastEvent {
struct Request {
    uint8_t value;
    uint8_t hasValue;
};

struct Registry {
    char field_00[8];
};

struct Manager {
    char field_00[0x10];
    Registry registry;
};

struct LockedObject {
    char field_00[8];
    uint8_t value;
    uint8_t hasValue;
    char field_0a[2];
    BSSpinLock lock;
};

extern Manager* BSTSingletonSDMBase_pinstanceS_EventSource_CanDisplayNextHUDObjective;
extern char BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_CanDisplayNextHUDObjective;
extern char* BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer;

void BSSpinLock_Lock(BSSpinLock* lock, uint32_t spins);
Manager* BSTGlobalEvent_EventSource_CanDisplayNextHUDObjective_ctor(void* table, char* name);
void BSTEventSource_CanDisplayNextHUDObjective_Notify(Registry* registry, Request* request);

inline void Release(BSSpinLock* lock)
{
    if (lock) {
        lock->Unlock();
    }
}

// Sends a request carrying the object's value, if it has one, to the shared manager while holding the lock.
void BSTValueEventSource_CanDisplayNextHUDObjective_BroadcastEvent(LockedObject* object)
{
    BSSpinLock* lock = &object->lock;
    BSSpinLock_Lock(lock, 0);
    if (object->hasValue) {
        Request request;
        request.value = object->value;
        request.hasValue = 1;
        if (!BSTSingletonSDMBase_pinstanceS_EventSource_CanDisplayNextHUDObjective)
            BSTSingletonSDMBase_pinstanceS_EventSource_CanDisplayNextHUDObjective = BSTGlobalEvent_EventSource_CanDisplayNextHUDObjective_ctor(&BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_CanDisplayNextHUDObjective, BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer + 0x10);
        BSTEventSource_CanDisplayNextHUDObjective_Notify(&BSTSingletonSDMBase_pinstanceS_EventSource_CanDisplayNextHUDObjective->registry, &request);
    } else {
        Request request;
        request.hasValue = 0;
        if (!BSTSingletonSDMBase_pinstanceS_EventSource_CanDisplayNextHUDObjective)
            BSTSingletonSDMBase_pinstanceS_EventSource_CanDisplayNextHUDObjective = BSTGlobalEvent_EventSource_CanDisplayNextHUDObjective_ctor(&BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_CanDisplayNextHUDObjective, BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer + 0x10);
        BSTEventSource_CanDisplayNextHUDObjective_Notify(&BSTSingletonSDMBase_pinstanceS_EventSource_CanDisplayNextHUDObjective->registry, &request);
    }
    Release(lock);
}
}   // namespace ns_BSTValueEventSource_CanDisplayNextHUDObjective_BroadcastEvent

// @f4 0x140a87050  bscore/BSTValueEvent.h:412
namespace ns_BSTValueEventSource_ObjectivesInWayOfXP_BroadcastEvent {
struct Request {
    uint8_t value;
    uint8_t hasValue;
};

struct Registry {
    char field_00[8];
};

struct Manager {
    char field_00[0x10];
    Registry registry;
};

struct LockedObject {
    char field_00[8];
    uint8_t value;
    uint8_t hasValue;
    char field_0a[2];
    BSSpinLock lock;
};

extern Manager* BSTSingletonSDMBase_pinstanceS_EventSource_ObjectivesInWayOfXP;
extern char BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_ObjectivesInWayOfXP;
extern char* BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer;

void BSSpinLock_Lock(BSSpinLock* lock, uint32_t spins);
Manager* BSTGlobalEvent_EventSource_ObjectivesInWayOfXP_ctor(void* table, char* name);
void BSTEventSource_ObjectivesInWayOfXP_Notify(Registry* registry, Request* request);

inline void Release(BSSpinLock* lock)
{
    if (lock) {
        lock->Unlock();
    }
}

// Sends a request carrying the object's value, if it has one, to the shared manager while holding the lock.
void BSTValueEventSource_ObjectivesInWayOfXP_BroadcastEvent(LockedObject* object)
{
    BSSpinLock* lock = &object->lock;
    BSSpinLock_Lock(lock, 0);
    if (object->hasValue) {
        Request request;
        request.value = object->value;
        request.hasValue = 1;
        if (!BSTSingletonSDMBase_pinstanceS_EventSource_ObjectivesInWayOfXP)
            BSTSingletonSDMBase_pinstanceS_EventSource_ObjectivesInWayOfXP = BSTGlobalEvent_EventSource_ObjectivesInWayOfXP_ctor(&BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_ObjectivesInWayOfXP, BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer + 0x10);
        BSTEventSource_ObjectivesInWayOfXP_Notify(&BSTSingletonSDMBase_pinstanceS_EventSource_ObjectivesInWayOfXP->registry, &request);
    } else {
        Request request;
        request.hasValue = 0;
        if (!BSTSingletonSDMBase_pinstanceS_EventSource_ObjectivesInWayOfXP)
            BSTSingletonSDMBase_pinstanceS_EventSource_ObjectivesInWayOfXP = BSTGlobalEvent_EventSource_ObjectivesInWayOfXP_ctor(&BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_ObjectivesInWayOfXP, BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer + 0x10);
        BSTEventSource_ObjectivesInWayOfXP_Notify(&BSTSingletonSDMBase_pinstanceS_EventSource_ObjectivesInWayOfXP->registry, &request);
    }
    Release(lock);
}
}   // namespace ns_BSTValueEventSource_ObjectivesInWayOfXP_BroadcastEvent

// @f4 0x140a87120  bscore/BSTArray.inl:1188
namespace ns_BSTArray_Clear_ObjectivesInWayOfXP {
struct BSTEventSinkBSTValueRequestEventObjectivesInWayOfXP;  // BSTEventSink<BSTValueRequestEvent<ObjectivesInWayOfXP>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<ObjectivesInWayOfXP>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventObjectivesInWayOfXPPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkBSTValueRequestEventObjectivesInWayOfXPPtrArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_Clear_ObjectivesInWayOfXP

// @f4 0x140a87150  bscore/BSTArray.inl:1188
namespace ns_BSTArray_BSTEventSink_ObjectivesInWayOfXP_BSTArrayHeapAllocator_Clear {
struct BSTEventSinkObjectivesInWayOfXP;  // BSTEventSink<ObjectivesInWayOfXP>

// BSTArray<BSTEventSink<ObjectivesInWayOfXP>*, BSTArrayHeapAllocator>
struct BSTEventSinkObjectivesInWayOfXPPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkObjectivesInWayOfXPPtrArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_BSTEventSink_ObjectivesInWayOfXP_BSTArrayHeapAllocator_Clear

// @f4 0x140a87180  bscore/BSTArray.inl:1188
namespace ns_BSTArray_Clear_BSGFxShaderFXTarget_64 {
// src: PC_PDB_2019 0x140a87180
// void BSTArray<std::unique_ptr<BSGFxShaderFXTarget>, BSTSmallArrayHeapAllocator<64> >::Clear(bool abFreeMemory)
// (Game/Interface/HUD/HUDQuestNotifications.cpp): deletes the owned targets and, when asked, frees the storage.

// src: PC_PDB_2019 (BSTSmallArrayHeapAllocatorCore)
class BSTSmallArrayHeapAllocatorCore
{
public:
    void Deallocate();

    unsigned int uiCapacity : 31;    // 00
    unsigned int bLocal : 1;
};

// src: PC_PDB_2019 (BSTSmallArrayHeapAllocator<N>)
template <unsigned int N>
class BSTSmallArrayHeapAllocator : public BSTSmallArrayHeapAllocatorCore
{
public:
    void* GetBuffer() const { return bLocal ? (void*)Local : pHeap; }

    union
    {
        void* pHeap;
        char Local[N];
    };                               // 08
};

// src: PC_PDB_2019 (BSTArray<T, Allocator>)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    void Clear(bool abFreeMemory)
    {
        if (this->GetBuffer()) {
            unsigned int count = this->size;
            T* items = (T*)this->GetBuffer();
            for (unsigned int i = 0; i < count; ++i)
                items[i].~T();
            if (abFreeMemory)
                this->Deallocate();
            this->size = 0;
        }
    }
};

template void BSTArray<std::unique_ptr<BSGFxShaderFXTarget>, BSTSmallArrayHeapAllocator<64> >::Clear(
    bool abFreeMemory);
}   // namespace ns_BSTArray_Clear_BSGFxShaderFXTarget_64

// @f4 0x140a87210  bscore/BSTValueEvent.h:392
namespace ns_BSTValueEventSource_CanDisplayNextHUDObjective_ClearValue {
void BSSpinLock_Lock(BSSpinLock* lock, uint32_t pauseAttempts);  // BSSpinLock::Lock (spins, then yields)

// Holds a spin lock for its lifetime; the last release of the owning thread clears the owner first.
class BSAutoSpinLock {
public:
    explicit BSAutoSpinLock(BSSpinLock* lock) : lock(lock) { BSSpinLock_Lock(lock, 0); }
    ~BSAutoSpinLock()
    {
        if (lock) {
            uint32_t count = lock->lockCount;
            uint32_t remaining = count - 1;
            if (remaining == 0) {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, remaining, count);
            } else {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

    BSSpinLock* lock;
};

// src: reasoned name. A BSTValueEventSource<Event> seen as its fields: a 0x1-byte held value, its flag at
// +0x9 and the lock at +0xc.
struct ValueSourceFieldsF9LC {
    void* vtable;            // 00
    char value[0x1];        // 08
    bool present;            // 9
    char pada[0x2];     // a
    BSSpinLock lock;         // c
};

void BSTValueEventSource_CanDisplayNextHUDObjective_BroadcastEvent(ValueSourceFieldsF9LC* source) throw();  // sends the (now empty) value to the sinks

// src: reasoned name (one instance of the BSTValueEventSource<Event> template; which event is not recorded where
// it can be read). Under the lock, forgets the held value and tells the sinks.
void BSTValueEventSource_CanDisplayNextHUDObjective_ClearValue(ValueSourceFieldsF9LC* source)
{
    BSAutoSpinLock locker(&source->lock);
    if (source->present) {
        source->present = false;
    }
    BSTValueEventSource_CanDisplayNextHUDObjective_BroadcastEvent(source);
}
}   // namespace ns_BSTValueEventSource_CanDisplayNextHUDObjective_ClearValue

// @f4 0x140a87270  bscore/BSTValueEvent.h:392
namespace ns_BSTValueEventSource_ObjectivesInWayOfXP_ClearValue {
void BSSpinLock_Lock(BSSpinLock* lock, uint32_t pauseAttempts);  // BSSpinLock::Lock (spins, then yields)

// Holds a spin lock for its lifetime; the last release of the owning thread clears the owner first.
class BSAutoSpinLock {
public:
    explicit BSAutoSpinLock(BSSpinLock* lock) : lock(lock) { BSSpinLock_Lock(lock, 0); }
    ~BSAutoSpinLock()
    {
        if (lock) {
            uint32_t count = lock->lockCount;
            uint32_t remaining = count - 1;
            if (remaining == 0) {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, remaining, count);
            } else {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

    BSSpinLock* lock;
};

// src: reasoned name. A BSTValueEventSource<Event> seen as its fields: a 0x1-byte held value, its flag at
// +0x9 and the lock at +0xc.
struct ValueSourceFieldsF9LC {
    void* vtable;            // 00
    char value[0x1];        // 08
    bool present;            // 9
    char pada[0x2];     // a
    BSSpinLock lock;         // c
};

void BSTValueEventSource_ObjectivesInWayOfXP_BroadcastEvent(ValueSourceFieldsF9LC* source) throw();  // sends the (now empty) value to the sinks

// src: reasoned name (one instance of the BSTValueEventSource<Event> template; which event is not recorded where
// it can be read). Under the lock, forgets the held value and tells the sinks.
void BSTValueEventSource_ObjectivesInWayOfXP_ClearValue(ValueSourceFieldsF9LC* source)
{
    BSAutoSpinLock locker(&source->lock);
    if (source->present) {
        source->present = false;
    }
    BSTValueEventSource_ObjectivesInWayOfXP_BroadcastEvent(source);
}
}   // namespace ns_BSTValueEventSource_ObjectivesInWayOfXP_ClearValue

// @f4 0x140a87480  bscore/BSTValueEvent.h:238
namespace ns_BSTValueEventSink_ShowingExperienceEvent_CopyEventData {
inline void* operator new(size_t, void* a_where) { return a_where; }
inline void operator delete(void*, void*) {}

enum CopyEventDataAction { kCopyOnly = 0, kClearEventReceived = 1, kClearValue = 2 };

// True when the masked action still carries the flag's bit.
inline bool IsActionSet(CopyEventDataAction eActionFlag, CopyEventDataAction eFlag)
{
    const CopyEventDataAction eMasked = static_cast<CopyEventDataAction>(eActionFlag & eFlag);
    return (static_cast<uint8_t>(eMasked) & static_cast<uint8_t>(eMasked)) != 0;
}

template <class T>
class BSTOptional {
public:
    BSTOptional() : hasValue(false) {}
    BSTOptional(const BSTOptional& a_other) : hasValue(false)
    {
        if (a_other.hasValue) {
            new (&AlignedBuffer) T(a_other.AlignedBuffer);
            hasValue = true;
        }
    }
    void Reset()
    {
        if (hasValue) {
            hasValue = false;
        }
    }

    T AlignedBuffer;     // +0x00
    bool hasValue;       // +0x01
};




template <class T>
class BSTValueEventSink : public BSTEventSink<T> {
public:
    class BSTEventValueData {
    public:
        BSTOptional<bool> OptionalValue;     // +0x00
        bool EventReceived;     // +0x02
    };

    BSTEventValueData CopyEventData(CopyEventDataAction eActionFlag);

    BSTEventValueData EventDataStruct;     // +0x08
    BSSpinLock DataLock;                   // +0x0c
};

// src: PC_PDB_2019 0x140a87480
// Returns a copy of the sink's value and received flag, taken under the lock; the action can clear either afterwards.
template <>
BSTValueEventSink<ShowingExperienceEvent>::BSTEventValueData
BSTValueEventSink<ShowingExperienceEvent>::CopyEventData(CopyEventDataAction eActionFlag)
{
    BSAutoLock<BSSpinLock> lock(DataLock);
    BSTEventValueData result(EventDataStruct);
    if (IsActionSet(eActionFlag, kClearEventReceived)) {
        EventDataStruct.EventReceived = false;
    }
    if (IsActionSet(eActionFlag, kClearValue)) {
        EventDataStruct.OptionalValue.Reset();
    }
    return result;
}
}   // namespace ns_BSTValueEventSink_ShowingExperienceEvent_CopyEventData

// @f4 0x140a87560  bscore/BSTArray.inl:1452
namespace ns_BSTArray_DestructItems_BSGFxShaderFXTarget_64 {
class BSGFxShaderFXTarget
{
public:
    virtual void Destroy(uint32_t flags);
};

class Array
{
public:
    void BSTArray_DestructItems_BSGFxShaderFXTarget_64(uint32_t start, uint32_t count);

    uint32_t flags;                 // 0x00; bit 31 = elements stored inline
    uint32_t pad04;
    BSGFxShaderFXTarget* items[1];     // 0x08 inline, or the pointer to heap storage
};

void Array::BSTArray_DestructItems_BSGFxShaderFXTarget_64(uint32_t aiStartIndex, uint32_t aiCount)
{
    BSGFxShaderFXTarget** base;
    if (flags & 0x80000000)
        base = items;
    else
        base = *(BSGFxShaderFXTarget***)items;
    BSGFxShaderFXTarget** it = base + aiStartIndex;
    for (uint32_t i = 0; i < aiCount; ++i)
    {
        if (*it)
            (*it)->Destroy(1);
        ++it;
    }
}
}   // namespace ns_BSTArray_DestructItems_BSGFxShaderFXTarget_64

// @f4 0x140a875e0  bscore/bstsingleton.h:197
namespace ns_BSTSingletonSDM_KillSDM_BSTValueRequestEvent_ObjectivesInWayOfXP {
// BSTGlobalEvent::EventSource<BSTValueRequestEvent<ObjectivesInWayOfXP>>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceBSTValueRequestEventObjectivesInWayOfXP {
public:
    virtual ~BSTGlobalEvent_EventSourceBSTValueRequestEventObjectivesInWayOfXP();
};

extern BSTGlobalEvent_EventSourceBSTValueRequestEventObjectivesInWayOfXP* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ObjectivesInWayOfXP;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSTGlobalEvent::EventSource<BSTValueRequestEvent<ObjectivesInWayOfXP>>,BSTSingletonSDMOpStaticBuffer>
struct BSTGlobalEvent_EventSourceBSTValueRequestEventObjectivesInWayOfXPSDM {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceBSTValueRequestEventObjectivesInWayOfXPSDM::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ObjectivesInWayOfXP) {
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ObjectivesInWayOfXP->~BSTGlobalEvent_EventSourceBSTValueRequestEventObjectivesInWayOfXP();
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ObjectivesInWayOfXP = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDM_KillSDM_BSTValueRequestEvent_ObjectivesInWayOfXP

// @f4 0x140a87610  bscore/bstsingleton.h:197
namespace ns_BSTSingletonSDM_KillSDM_BSTGlobalEvent_ObjectivesInWayOfXP {
// BSTGlobalEvent::EventSource<ObjectivesInWayOfXP>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceObjectivesInWayOfXP {
public:
    virtual ~BSTGlobalEvent_EventSourceObjectivesInWayOfXP();
};

extern BSTGlobalEvent_EventSourceObjectivesInWayOfXP* BSTSingletonSDMBase_pinstanceS_EventSource_ObjectivesInWayOfXP_global;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSTGlobalEvent::EventSource<ObjectivesInWayOfXP>,BSTSingletonSDMOpStaticBuffer>
struct BSTGlobalEvent_EventSourceObjectivesInWayOfXPSDM {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceObjectivesInWayOfXPSDM::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_EventSource_ObjectivesInWayOfXP_global) {
        BSTSingletonSDMBase_pinstanceS_EventSource_ObjectivesInWayOfXP_global->~BSTGlobalEvent_EventSourceObjectivesInWayOfXP();
        BSTSingletonSDMBase_pinstanceS_EventSource_ObjectivesInWayOfXP_global = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDM_KillSDM_BSTGlobalEvent_ObjectivesInWayOfXP

// @f4 0x140a87640  bscore/bstsingleton.h:128
namespace ns_BSTSingletonSDMBase_KillSDM_BSTValueRequestEvent_ObjectivesInWayOfXP {
// BSTGlobalEvent::EventSource<BSTValueRequestEvent<ObjectivesInWayOfXP>>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceBSTValueRequestEventObjectivesInWayOfXP {
public:
    virtual ~BSTGlobalEvent_EventSourceBSTValueRequestEventObjectivesInWayOfXP();
};

extern BSTGlobalEvent_EventSourceBSTValueRequestEventObjectivesInWayOfXP* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ObjectivesInWayOfXP;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BSTValueRequestEvent<ObjectivesInWayOfXP>>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<ObjectivesInWayOfXP>>>>>
struct BSTGlobalEvent_EventSourceBSTValueRequestEventObjectivesInWayOfXPSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceBSTValueRequestEventObjectivesInWayOfXPSDMBase::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ObjectivesInWayOfXP) {
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ObjectivesInWayOfXP->~BSTGlobalEvent_EventSourceBSTValueRequestEventObjectivesInWayOfXP();
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ObjectivesInWayOfXP = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDMBase_KillSDM_BSTValueRequestEvent_ObjectivesInWayOfXP

// @f4 0x140a87670  bscore/bstsingleton.h:128
namespace ns_BSTSingletonSDMBase_KillSDM_EventSource_ObjectivesInWayOfXP {
// BSTGlobalEvent::EventSource<ObjectivesInWayOfXP>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceObjectivesInWayOfXP {
public:
    virtual ~BSTGlobalEvent_EventSourceObjectivesInWayOfXP();
};

extern BSTGlobalEvent_EventSourceObjectivesInWayOfXP* BSTSingletonSDMBase_pinstanceS_EventSource_ObjectivesInWayOfXP_global;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<ObjectivesInWayOfXP>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<ObjectivesInWayOfXP>>>>
struct BSTGlobalEvent_EventSourceObjectivesInWayOfXPSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceObjectivesInWayOfXPSDMBase::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_EventSource_ObjectivesInWayOfXP_global) {
        BSTSingletonSDMBase_pinstanceS_EventSource_ObjectivesInWayOfXP_global->~BSTGlobalEvent_EventSourceObjectivesInWayOfXP();
        BSTSingletonSDMBase_pinstanceS_EventSource_ObjectivesInWayOfXP_global = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDMBase_KillSDM_EventSource_ObjectivesInWayOfXP

// @f4 0x140a876a0  bscore/BSTArray.inl:1478
namespace ns_BSTArray_MoveItems_BSTValueRequestEvent_ObjectivesInWayOfXP {
struct BSTEventSinkBSTValueRequestEventObjectivesInWayOfXP;  // BSTEventSink<BSTValueRequestEvent<ObjectivesInWayOfXP>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<ObjectivesInWayOfXP>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventObjectivesInWayOfXPPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkBSTValueRequestEventObjectivesInWayOfXPPtrArray::MoveItems(uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    BSTArrayBase::MoveItems(data, aiDestIndex, aiSrcIndex, aiCount, sizeof(BSTEventSinkBSTValueRequestEventObjectivesInWayOfXP*));
}
}   // namespace ns_BSTArray_MoveItems_BSTValueRequestEvent_ObjectivesInWayOfXP

// @f4 0x140a876d0  bscore/BSTArray.inl:1478
namespace ns_BSTArray_MoveItems_BSTEventSink_ObjectivesInWayOfXP {
struct BSTEventSinkObjectivesInWayOfXP;  // BSTEventSink<ObjectivesInWayOfXP>

// BSTArray<BSTEventSink<ObjectivesInWayOfXP>*, BSTArrayHeapAllocator>
struct BSTEventSinkObjectivesInWayOfXPPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkObjectivesInWayOfXPPtrArray::MoveItems(uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    BSTArrayBase::MoveItems(data, aiDestIndex, aiSrcIndex, aiCount, sizeof(BSTEventSinkObjectivesInWayOfXP*));
}
}   // namespace ns_BSTArray_MoveItems_BSTEventSink_ObjectivesInWayOfXP

// @f4 0x140a87700  bscore/bstevent.h:207
namespace ns_BSTEventSource_BSTValueRequestEvent_HUDNotificationDisplayEvent_Notify {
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

    void BSTEventSource_BSTValueRequestEvent_HUDNotificationDisplayEvent_Notify(const UnknownEvent* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown::BSTEventSource_BSTValueRequestEvent_HUDNotificationDisplayEvent_Notify(const UnknownEvent* arEvent)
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
}   // namespace ns_BSTEventSource_BSTValueRequestEvent_HUDNotificationDisplayEvent_Notify

// @f4 0x140a87a00  bscore/bstevent.h:207
namespace ns_BSTEventSource_BSTValueRequestEvent_HUDObjectiveDisplayEvent_Notify {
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

    void BSTEventSource_BSTValueRequestEvent_HUDObjectiveDisplayEvent_Notify(const UnknownEvent* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown::BSTEventSource_BSTValueRequestEvent_HUDObjectiveDisplayEvent_Notify(const UnknownEvent* arEvent)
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
}   // namespace ns_BSTEventSource_BSTValueRequestEvent_HUDObjectiveDisplayEvent_Notify

// @f4 0x140a87d00  bscore/bstevent.h:207
namespace ns_BSTEventSource_BSTValueRequestEvent_ShowingExperienceEvent_Notify {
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

    void BSTEventSource_BSTValueRequestEvent_ShowingExperienceEvent_Notify(const UnknownEvent* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown::BSTEventSource_BSTValueRequestEvent_ShowingExperienceEvent_Notify(const UnknownEvent* arEvent)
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
}   // namespace ns_BSTEventSource_BSTValueRequestEvent_ShowingExperienceEvent_Notify

// @f4 0x140a88000  bscore/bstevent.h:207
namespace ns_BSTEventSource_CanDisplayNextHUDObjective_Notify {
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

    void BSTEventSource_CanDisplayNextHUDObjective_Notify(const UnknownEvent* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown::BSTEventSource_CanDisplayNextHUDObjective_Notify(const UnknownEvent* arEvent)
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
}   // namespace ns_BSTEventSource_CanDisplayNextHUDObjective_Notify

// @f4 0x140a88300  bscore/bstevent.h:207
namespace ns_BSTEventSource_ObjectivesInWayOfXP_Notify {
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

    void BSTEventSource_ObjectivesInWayOfXP_Notify(const UnknownEvent* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown::BSTEventSource_ObjectivesInWayOfXP_Notify(const UnknownEvent* arEvent)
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
}   // namespace ns_BSTEventSource_ObjectivesInWayOfXP_Notify

// @f4 0x140a88600  bscore/BSTValueEvent.h:294
namespace ns_BSTValueEventSink_HUDNotificationDisplayEvent_OnEventReceived {
void BSSpinLock_Lock(BSSpinLock* lock, uint32_t pauseAttempts);  // BSSpinLock::Lock (spins, then yields)

// Holds a spin lock for its lifetime; the last release of the owning thread clears the owner first.
class BSAutoSpinLock {
public:
    explicit BSAutoSpinLock(BSSpinLock* lock) : lock(lock) { BSSpinLock_Lock(lock, 0); }
    ~BSAutoSpinLock()
    {
        if (lock) {
            uint32_t count = lock->lockCount;
            uint32_t remaining = count - 1;
            if (remaining == 0) {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, remaining, count);
            } else {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

    BSSpinLock* lock;
};

// src: reasoned name. A value-event sink or source with a 0x18-byte optional value at +8, a flag at +0x20 and its
// lock at +0x28, seen as its fields.
struct LockedValueFields18 {
    void* vtable;      // 00
    char value[0x18];  // 08  the optional value (its flag is part of it)
    bool changed;      // 20
    char pad21[7];     // 21
    BSSpinLock lock;   // 28
};

void BSTOptional_HUDNotificationDisplayData_operator_assign(void* value, const void* event) throw();  // assigns the optional value from the event

// src: reasoned name (one instance of the BSTValueEventSink<Event> template; which event is not recorded where it
// can be read). Under the lock, stores the value sent and marks it changed.
void BSTValueEventSink_HUDNotificationDisplayEvent_OnEventReceived(LockedValueFields18* sink, const void* arRHS)
{
    BSAutoSpinLock locker(&sink->lock);
    BSTOptional_HUDNotificationDisplayData_operator_assign(sink->value, arRHS);
    sink->changed = true;
}
}   // namespace ns_BSTValueEventSink_HUDNotificationDisplayEvent_OnEventReceived

// @f4 0x140a88670  bscore/BSTValueEvent.h:294
struct EventData {
    uint64_t f00;
    uint64_t f08;
    uint8_t hasVal;
    uint8_t f11[7];
};

extern "C" {
void __fastcall BSTOptional_nsHUDTypes_ObjectiveData_SetValue(EventData* dst, const EventData* src);
void __fastcall BSFixedStringCS_dtor(EventData* dst);
}

class HUDObjectiveSink {
public:
    void* vftable;
    EventData data;
    uint8_t dirty;
    uint8_t f21[7];
    BSSpinLock lock;

    void __fastcall OnEventReceived(const EventData* src);
};

// src: PC_PDB_2019 0x140a88670
void __fastcall HUDObjectiveSink::OnEventReceived(const EventData* src) {
    BSAutoLock<BSSpinLock> guard(lock);
    EventData* dst = &data;
    if (src != dst) {
        if (src->hasVal) {
            BSTOptional_nsHUDTypes_ObjectiveData_SetValue(dst, src);
        } else if (dst->hasVal) {
            BSFixedStringCS_dtor(dst);
            dst->hasVal = 0;
        }
    }
    dirty = 1;
}

// @f4 0x140a88700  bscore/BSTValueEvent.h:294
namespace ns_BSTValueEventSink_ShowingExperienceEvent_OnEventReceived {
void BSSpinLock_Lock(BSSpinLock* lock, uint32_t pauseAttempts);  // BSSpinLock::Lock (spins, then yields)

// Holds a spin lock for its lifetime; the last release of the owning thread clears the owner first.
class BSAutoSpinLock {
public:
    explicit BSAutoSpinLock(BSSpinLock* lock) : lock(lock) { BSSpinLock_Lock(lock, 0); }
    ~BSAutoSpinLock()
    {
        if (lock) {
            uint32_t count = lock->lockCount;
            uint32_t remaining = count - 1;
            if (remaining == 0) {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, remaining, count);
            } else {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

    BSSpinLock* lock;
};

// src: reasoned name. BSTValueEventSink<Event> seen as its fields: the held value, a changed flag and the lock
// guarding them.
template <class Event>
struct ValueEventSinkFields {
    void* vtable;                      // 00
    OptionalEventValue<Event> value;   // 08
    bool changed;                      // 0A
    char pad0B;                        // 0B
    BSSpinLock lock;                   // 0C
};

// src: reasoned name (BSTValueEventSink<ShowingExperienceEvent>, called from its ProcessEvent at 0x140a887c0). Stores the value
// sent and marks it changed, under the sink's lock.
void BSTValueEventSink_ShowingExperienceEvent_OnEventReceived(ValueEventSinkFields<ShowingExperienceEvent>* sink, const OptionalEventValue<ShowingExperienceEvent>* arRHS)
{
    BSAutoSpinLock locker(&sink->lock);
    sink->value = *arRHS;
    sink->changed = true;
}
}   // namespace ns_BSTValueEventSink_ShowingExperienceEvent_OnEventReceived

// @f4 0x140a887a0  bscore/BSTValueEvent.h:210
void BSTValueEventSink_HUDNotificationDisplayEvent_OnEventReceived();

int BSTValueEventSink_HUDNotificationDisplayEvent_ProcessEvent()
{
    BSTValueEventSink_HUDNotificationDisplayEvent_OnEventReceived();
    return 0;
}

// @f4 0x140a887b0  bscore/BSTValueEvent.h:210
void BSTValueEventSink_HUDObjectiveDisplayEvent_OnEventReceived();

int BSTValueEventSink_HUDObjectiveDisplayEvent_ProcessEvent()
{
    BSTValueEventSink_HUDObjectiveDisplayEvent_OnEventReceived();
    return 0;
}

// @f4 0x140a887c0  bscore/BSTValueEvent.h:210
namespace ns_BSTValueEventSink_ShowingExperienceEvent_ProcessEvent {

// An event sink that keeps the latest value of its event.  src: RTTI
template <class Event>
class BSTValueEventSink {
public:
    virtual void Unknown0();
    virtual uint32_t ProcessEvent(const Event& event, void* source);

    void BSTValueEventSink_ShowingExperienceEvent_OnEventReceived(const Event& event);
};

// Takes the event's value and lets the event continue (0).
// src: modding community (BSTEventSink virtual function 1, ProcessEvent)
template <class Event>
uint32_t BSTValueEventSink<Event>::ProcessEvent(const Event& arEvt, void* source)
{
    BSTValueEventSink_ShowingExperienceEvent_OnEventReceived(arEvt);
    return 0;
}

template uint32_t BSTValueEventSink<ShowingExperienceEvent>::ProcessEvent(const ShowingExperienceEvent& event,
                                                                         void* source);
}   // namespace ns_BSTValueEventSink_ShowingExperienceEvent_ProcessEvent

// @f4 0x140a887d0  bscore/BSTValueEvent.h:437
namespace ns_BSTValueEventSource_CanDisplayNextHUDObjective_ProcessEvent {
void BSSpinLock_Lock(BSSpinLock* lock, uint32_t pauseAttempts) throw();  // BSSpinLock::Lock (spins, then yields)

// Holds a spin lock for its lifetime; the last release of the owning thread clears the owner first.
class BSAutoSpinLock {
public:
    explicit BSAutoSpinLock(BSSpinLock* lock) : lock(lock) { BSSpinLock_Lock(lock, 0); }
    ~BSAutoSpinLock()
    {
        if (lock) {
            uint32_t count = lock->lockCount;
            uint32_t remaining = count - 1;
            if (remaining == 0) {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, remaining, count);
            } else {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

    BSSpinLock* lock;
};



// src: RTTI (BSTValueEventSource<Event>, a BSTEventSink<BSTValueRequestEvent<Event>>): holds the current value of
// an event under a lock and answers requests for it (the destructor is specialized per event below).
template <class Event>
class BSTValueEventSource : public BSTEventSink<BSTValueRequestEvent<Event>> {
public:
    ~BSTValueEventSource();
    uint32_t ProcessEvent(const BSTValueRequestEvent<Event>& event, BSTEventSource<BSTValueRequestEvent<Event>>* source);

    OptionalSourceValue<Event> value;  // 08
    char pad0A[2];                     // 0A
    BSSpinLock lock;                   // 0C
};

// src: reasoned name. The sink that asked for the value, seen through its first two virtual slots (it is a
// BSTEventSink<BSTValueEvent<Event>>); the game keeps no unwind state across the call.
template <class Event>
class ValueEventReceiver {
public:
    virtual ~ValueEventReceiver();
    virtual uint32_t ProcessEvent(const BSTValueEvent<Event>& event, void* source) throw();

    // Hands the value to the sink that asked (no unwind state is kept across the call).
    static uint32_t Send(ValueEventReceiver* requester, const BSTValueEvent<Event>& event, void* source) throw()
    {
        return requester->ProcessEvent(event, source);
    }
};

// src: RTTI (slot 1 of BSTValueEventSource<CanDisplayNextHUDObjective>'s vtable, its ProcessEvent for value requests, written out as a
// free function). Under the lock, sends the current value (or "none") straight to the sink that asked; returns
// 0 (continue).
uint32_t BSTValueEventSource_CanDisplayNextHUDObjective_ProcessEvent(BSTValueEventSource<CanDisplayNextHUDObjective>* source, const BSTValueRequestEvent<CanDisplayNextHUDObjective>* arEvent)
{
    BSAutoSpinLock locker(&source->lock);
    ValueEventReceiver<CanDisplayNextHUDObjective>* requester = static_cast<ValueEventReceiver<CanDisplayNextHUDObjective>*>(arEvent->requester);
    if (source->value.present) {
        ValueEventReceiver<CanDisplayNextHUDObjective>::Send(requester, BSTValueEvent<CanDisplayNextHUDObjective>(source->value.value), 0);
    } else {
        ValueEventReceiver<CanDisplayNextHUDObjective>::Send(requester, BSTValueEvent<CanDisplayNextHUDObjective>(), 0);
    }
    return Continue;
}
}   // namespace ns_BSTValueEventSource_CanDisplayNextHUDObjective_ProcessEvent

// @f4 0x140a88870  bscore/BSTValueEvent.h:437
namespace ns_BSTValueEventSource_ObjectivesInWayOfXP_ProcessEvent {
void BSSpinLock_Lock(BSSpinLock* lock, uint32_t pauseAttempts) throw();  // BSSpinLock::Lock (spins, then yields)

// Holds a spin lock for its lifetime; the last release of the owning thread clears the owner first.
class BSAutoSpinLock {
public:
    explicit BSAutoSpinLock(BSSpinLock* lock) : lock(lock) { BSSpinLock_Lock(lock, 0); }
    ~BSAutoSpinLock()
    {
        if (lock) {
            uint32_t count = lock->lockCount;
            uint32_t remaining = count - 1;
            if (remaining == 0) {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, remaining, count);
            } else {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

    BSSpinLock* lock;
};



// src: RTTI (BSTValueEventSource<Event>, a BSTEventSink<BSTValueRequestEvent<Event>>): holds the current value of
// an event under a lock and answers requests for it (the destructor is specialized per event below).
template <class Event>
class BSTValueEventSource : public BSTEventSink<BSTValueRequestEvent<Event>> {
public:
    ~BSTValueEventSource();
    uint32_t ProcessEvent(const BSTValueRequestEvent<Event>& event, BSTEventSource<BSTValueRequestEvent<Event>>* source);

    OptionalSourceValue<Event> value;  // 08
    char pad0A[2];                     // 0A
    BSSpinLock lock;                   // 0C
};

// src: RTTI (ObjectivesInWayOfXP): the event; its value is one byte.
class ObjectivesInWayOfXP {
public:
    uint8_t value;
};

// src: reasoned name. The sink that asked for the value, seen through its first two virtual slots (it is a
// BSTEventSink<BSTValueEvent<Event>>); the game keeps no unwind state across the call.
template <class Event>
class ValueEventReceiver {
public:
    virtual ~ValueEventReceiver();
    virtual uint32_t ProcessEvent(const BSTValueEvent<Event>& event, void* source) throw();

    // Hands the value to the sink that asked (no unwind state is kept across the call).
    static uint32_t Send(ValueEventReceiver* requester, const BSTValueEvent<Event>& event, void* source) throw()
    {
        return requester->ProcessEvent(event, source);
    }
};

// src: RTTI (slot 1 of BSTValueEventSource<ObjectivesInWayOfXP>'s vtable, its ProcessEvent for value requests, written out as a
// free function). Under the lock, sends the current value (or "none") straight to the sink that asked; returns
// 0 (continue).
uint32_t BSTValueEventSource_ObjectivesInWayOfXP_ProcessEvent(BSTValueEventSource<ObjectivesInWayOfXP>* source, const BSTValueRequestEvent<ObjectivesInWayOfXP>* arEvent)
{
    BSAutoSpinLock locker(&source->lock);
    ValueEventReceiver<ObjectivesInWayOfXP>* requester = static_cast<ValueEventReceiver<ObjectivesInWayOfXP>*>(arEvent->requester);
    if (source->value.present) {
        ValueEventReceiver<ObjectivesInWayOfXP>::Send(requester, BSTValueEvent<ObjectivesInWayOfXP>(source->value.value), 0);
    } else {
        ValueEventReceiver<ObjectivesInWayOfXP>::Send(requester, BSTValueEvent<ObjectivesInWayOfXP>(), 0);
    }
    return Continue;
}
}   // namespace ns_BSTValueEventSource_ObjectivesInWayOfXP_ProcessEvent

// @f4 0x140a88910  bscore/BSTGlobalEvent.h:123
namespace ns_BSTGlobalEvent_EventSource_ProcessEvent_ObjectivesInWayOfXP {
// What an event sink tells its source after an event.  src: modding community (Buffout 4 PDB)
enum BSEventNotifyControl {
    BSEventNotifyControl_Continue = 0,
    BSEventNotifyControl_Stop = 1
};


// Receives events of one type.  src: RTTI
template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink() {}
    virtual BSEventNotifyControl ProcessEvent(Event& event, BSTEventSource<Event>* source) = 0;
};

class ObjectivesInWayOfXP;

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

extern BSTGlobalEvent::EventSource<BSTValueRequestEvent<ObjectivesInWayOfXP > >* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ObjectivesInWayOfXP;  // the singleton, in a static buffer

// src: modding community (Buffout 4 PDB)
template <>
BSEventNotifyControl BSTGlobalEvent::EventSource<BSTValueRequestEvent<ObjectivesInWayOfXP > >::ProcessEvent(KillSDMEvent& arEvent,
                                                                     BSTEventSource<KillSDMEvent>* apEventSource)
{
    apEventSource->UnregisterSink(this);
    if (BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ObjectivesInWayOfXP) {
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ObjectivesInWayOfXP->~EventSource();
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ObjectivesInWayOfXP = nullptr;
    }
    return BSEventNotifyControl_Continue;
}
}   // namespace ns_BSTGlobalEvent_EventSource_ProcessEvent_ObjectivesInWayOfXP

// @f4 0x140a88950  bscore/BSTGlobalEvent.h:123
namespace ns_BSTGlobalEvent_EventSource_ObjectivesInWayOfXP_ProcessEvent {
// What an event sink tells its source after an event.  src: modding community (Buffout 4 PDB)
enum BSEventNotifyControl {
    BSEventNotifyControl_Continue = 0,
    BSEventNotifyControl_Stop = 1
};

template <class Event>
class BSTEventSource;

// Receives events of one type.  src: RTTI
template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink() {}
    virtual BSEventNotifyControl ProcessEvent(Event& event, BSTEventSource<Event>* source) = 0;
};

class ObjectivesInWayOfXP;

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

extern BSTGlobalEvent::EventSource<ObjectivesInWayOfXP >* BSTSingletonSDMBase_pinstanceS_EventSource_ObjectivesInWayOfXP;  // the singleton, in a static buffer

// src: modding community (Buffout 4 PDB)
template <>
BSEventNotifyControl BSTGlobalEvent::EventSource<ObjectivesInWayOfXP >::ProcessEvent(KillSDMEvent& arEvent,
                                                                     BSTEventSource<KillSDMEvent>* apEventSource)
{
    apEventSource->UnregisterSink(this);
    if (BSTSingletonSDMBase_pinstanceS_EventSource_ObjectivesInWayOfXP) {
        BSTSingletonSDMBase_pinstanceS_EventSource_ObjectivesInWayOfXP->~EventSource();
        BSTSingletonSDMBase_pinstanceS_EventSource_ObjectivesInWayOfXP = nullptr;
    }
    return BSEventNotifyControl_Continue;
}
}   // namespace ns_BSTGlobalEvent_EventSource_ObjectivesInWayOfXP_ProcessEvent

// @f4 0x140a88b40  bscore/bstevent.h:131
namespace ns_BSTEventSource_RegisterSink_CanDisplayNextHUDObjective {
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
void BSTEventSource_RegisterSink_CanDisplayNextHUDObjective(EventSinkLists* source, void* pSink)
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
    uint32_t count = source->lock.lockCount;
    if (count - 1 == 0)
    {
        source->lock.owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&source->lock.lockCount, 0, count);
    }
    else
    {
        _InterlockedDecrement((long*)&source->lock.lockCount);
    }
}
}   // namespace ns_BSTEventSource_RegisterSink_CanDisplayNextHUDObjective

// @f4 0x140a88cf0  bscore/bstevent.h:131
namespace ns_BSTEventSource_BSTValueRequestEvent_ObjectivesInWayOfXP_RegisterSink {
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
void BSTEventSource_BSTValueRequestEvent_ObjectivesInWayOfXP_RegisterSink(EventSinkLists* source, void* pSink)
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
    uint32_t count = source->lock.lockCount;
    if (count - 1 == 0)
    {
        source->lock.owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&source->lock.lockCount, 0, count);
    }
    else
    {
        _InterlockedDecrement((long*)&source->lock.lockCount);
    }
}
}   // namespace ns_BSTEventSource_BSTValueRequestEvent_ObjectivesInWayOfXP_RegisterSink

// @f4 0x140a88ea0  bscore/bstevent.h:131
namespace ns_BSTEventSource_HUDNotificationDisplayEvent_RegisterSink {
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
void BSTEventSource_HUDNotificationDisplayEvent_RegisterSink(EventSinkLists* source, void* pSink)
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
    uint32_t count = source->lock.lockCount;
    if (count - 1 == 0)
    {
        source->lock.owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&source->lock.lockCount, 0, count);
    }
    else
    {
        _InterlockedDecrement((long*)&source->lock.lockCount);
    }
}
}   // namespace ns_BSTEventSource_HUDNotificationDisplayEvent_RegisterSink

// @f4 0x140a89050  bscore/bstevent.h:131
namespace ns_BSTEventSource_HUDObjectiveDisplayEvent_RegisterSink {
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
void BSTEventSource_HUDObjectiveDisplayEvent_RegisterSink(EventSinkLists* source, void* pSink)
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
}   // namespace ns_BSTEventSource_HUDObjectiveDisplayEvent_RegisterSink

// @f4 0x140a89200  bscore/bstevent.h:131
namespace ns_BSTEventSource_ShowingExperienceEvent_RegisterSink {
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
void BSTEventSource_ShowingExperienceEvent_RegisterSink(EventSinkLists* source, void* pSink)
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
}   // namespace ns_BSTEventSource_ShowingExperienceEvent_RegisterSink

// @f4 0x140a893b0  bscore/BSTArray.inl:1146
namespace ns_BSTArray_RemoveFast_BSTValueRequestEvent_ObjectivesInWayOfXP {
void BSTArray_RemoveFast_BSTValueRequestEvent_ObjectivesInWayOfXP(void* storage, uint32_t aiIndex, uint32_t aiHowMany)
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
}   // namespace ns_BSTArray_RemoveFast_BSTValueRequestEvent_ObjectivesInWayOfXP

// @f4 0x140a89410  bscore/BSTArray.inl:1146
void BSTArray_RemoveFast_BSTEventSink_ObjectivesInWayOfXP(void* storage, uint32_t first, uint32_t count)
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

// @f4 0x140a895d0  bscore/bstevent.h:166
namespace ns_BSTEventSource_UnregisterSink_CanDisplayNextHUDObjective {
extern "C" {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void BSTArray_RemoveFast_BSTValueRequestEvent_CanDisplayNextHUDObjective(void* array, uint32_t index, uint32_t count);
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

// BSTEventSource<T>  // src: modding community
class BSTEventSource {
public:
    BSSpinLock              lock;
    BSTArray<BSTEventSink*> sinks;
    BSTArray<BSTEventSink*> pendingRegisters;
    BSTArray<BSTEventSink*> pendingUnregisters;
    uint8_t                 notifying;

    // BSTEventSource<T>::UnregisterSink instantiation; exact owner unverified
    void UnregisterSink(BSTEventSink* sink);
};

void BSTEventSource::UnregisterSink(BSTEventSink* pSink) {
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
            BSTArray_RemoveFast_BSTValueRequestEvent_CanDisplayNextHUDObjective(&sinks, sinkIdx, 1);
        }
    }

    uint32_t regIdx = pendingRegisters.Find(pSink);
    if (regIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pendingRegisters.RemoveFast(regIdx);
    }

    UnlockSpinLock(lock);
}
}   // namespace ns_BSTEventSource_UnregisterSink_CanDisplayNextHUDObjective

// @f4 0x140a89770  bscore/bstevent.h:166
namespace ns_BSTEventSource_BSTValueRequestEvent_ObjectivesInWayOfXP_UnregisterSink {
extern "C" {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void BSTArray_RemoveFast_BSTValueRequestEvent_ObjectivesInWayOfXP(void* array, uint32_t index, uint32_t count);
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

    void UnregisterSink(BSTEventSink* sink);
};

void BSTEventSource::UnregisterSink(BSTEventSink* pSink) {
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
            BSTArray_RemoveFast_BSTValueRequestEvent_ObjectivesInWayOfXP(&sinks, sinkIdx, 1);
        }
    }

    uint32_t regIdx = pendingRegisters.Find(pSink);
    if (regIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pendingRegisters.RemoveFast(regIdx);
    }

    UnlockSpinLock(lock);
}
}   // namespace ns_BSTEventSource_BSTValueRequestEvent_ObjectivesInWayOfXP_UnregisterSink

// @f4 0x140a89910  bscore/bstevent.h:166
namespace ns_BSTEventSource_HUDNotificationDisplayEvent_UnregisterSink {
extern "C" {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void BSTArray_RemoveFast_BSTEventSink_HUDNotificationDisplayEvent(void* array, uint32_t index, uint32_t count);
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

    void UnregisterSink(BSTEventSink* sink);
};

void BSTEventSource::UnregisterSink(BSTEventSink* pSink) {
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
            BSTArray_RemoveFast_BSTEventSink_HUDNotificationDisplayEvent(&sinks, sinkIdx, 1);
        }
    }

    uint32_t regIdx = pendingRegisters.Find(pSink);
    if (regIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pendingRegisters.RemoveFast(regIdx);
    }

    UnlockSpinLock(lock);
}
}   // namespace ns_BSTEventSource_HUDNotificationDisplayEvent_UnregisterSink

// @f4 0x140a89ab0  bscore/bstevent.h:166
namespace ns_BSTEventSource_HUDObjectiveDisplayEvent_UnregisterSink {
extern "C" {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void BSTArray_RemoveFast_BSTEventSink_HUDObjectiveDisplayEvent(void* array, uint32_t index, uint32_t count);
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

    void UnregisterSink(BSTEventSink* sink);
};

void BSTEventSource::UnregisterSink(BSTEventSink* pSink) {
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
            BSTArray_RemoveFast_BSTEventSink_HUDObjectiveDisplayEvent(&sinks, sinkIdx, 1);
        }
    }

    uint32_t regIdx = pendingRegisters.Find(pSink);
    if (regIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pendingRegisters.RemoveFast(regIdx);
    }

    UnlockSpinLock(lock);
}
}   // namespace ns_BSTEventSource_HUDObjectiveDisplayEvent_UnregisterSink

// @f4 0x140a89c50  bscore/bstevent.h:166
namespace ns_BSTEventSource_ShowingExperienceEvent_UnregisterSink {
extern "C" {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void BSTArray_RemoveFast_BSTEventSink_ShowingExperienceEvent(void* array, uint32_t index, uint32_t count);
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

    void UnregisterSink(BSTEventSink* sink);
};

void BSTEventSource::UnregisterSink(BSTEventSink* pSink) {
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
            BSTArray_RemoveFast_BSTEventSink_ShowingExperienceEvent(&sinks, sinkIdx, 1);
        }
    }

    uint32_t regIdx = pendingRegisters.Find(pSink);
    if (regIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pendingRegisters.RemoveFast(regIdx);
    }

    UnlockSpinLock(lock);
}
}   // namespace ns_BSTEventSource_ShowingExperienceEvent_UnregisterSink

// @f4 0x142a80770  bsmain/bspointerhandlemanager.h:615
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_HUDQuestNotifications {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_HUDQuestNotifications();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_HUDQuestNotifications() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_HUDQuestNotifications);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_HUDQuestNotifications

// @f4 0x142a807a0  bsmain/bspointerhandlemanager.h:614
void BSReadWriteLock_ctor(void* object);
extern char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock;

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_HUDQuestNotifications()
{
    BSReadWriteLock_ctor(&BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}

// @f4 0x142a807b0  bsresource/BSResourceEntryDB.h:534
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

// @f4 0x142a80800  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_HUDQuestNotifications {
void atexit_atonexit(void* object);
extern char atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_HUDQuestNotifications;

void init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_HUDQuestNotifications()
{
    atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_HUDQuestNotifications);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_HUDQuestNotifications

// @f4 0x142a80810  bsresource/bsresourcestreamer.h:162
void atexit_atonexit(void* object);
extern char atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_HUDQuestNotifications;

void init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_HUDQuestNotifications()
{
    atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_HUDQuestNotifications);
}

// @f4 0x142a80820  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_HUDQuestNotifications[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_HUDQuestNotifications()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_HUDQuestNotifications, 0);
}

// @f4 0x142bca910
namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_HUDQuestNotifications {
// The handle table: 0x200000 entries ending at 0x1458cd038.
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[0x200000];

// At exit: release every entry of the handle table, last to first.
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_HUDQuestNotifications()
{
    int32_t i = 0x200000 - 1;
    HandleEntry* entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject + 0x200000;
    for (; i >= 0; --i)
    {
        --entry;
        HandleRefObject* object = entry->object;
        if (object != NULL && (_InterlockedDecrement(&object->refCount) & 0x3ff) == 0)
        {
            object->DeleteThis();
        }
    }
}
}   // namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_HUDQuestNotifications

// @f4 0x142bca970
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_HUDQuestNotifications {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_HUDQuestNotifications()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_HUDQuestNotifications

// @f4 0x142bca980
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_HUDQuestNotifications {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_HUDQuestNotifications()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_HUDQuestNotifications
