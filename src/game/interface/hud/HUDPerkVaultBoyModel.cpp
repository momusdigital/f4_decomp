// Functions of game/interface/hud/HUDPerkVaultBoyModel in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <intrin.h>
#include <new>
#include "MemoryManager.h"
#include "shared/BSTArrayIterator.h"
#include "shared/BSTValueEventSourceSingleton.h"
#include "shared/BSTValueState.h"
#include "shared/EntryManager.h"
#include "shared/GlobalEventSourceHolder.h"
#include "shared/LockFields.h"
#include "shared/ManagedObject.h"
#include "shared/NiPtrElem.h"
#include "shared/NiRefObj.h"
#include "shared/OptionalEventValue.h"
#include "shared/OwnerStandIn.h"
#include "shared/Part.h"
#include "shared/RegisteredObject.h"
#include "shared/ShowingPerkVaultBoyState.h"
#include "BSFixedString.h"
#include "shared/QueueEntry.h"
#include "BSTEventSource.h"
#include "types/BGSSoundDescriptorForm.h"
#include "types/HUDPerkVaultBoyData.h"
#include "enums/BSEventNotifyControl.h"

// @f4 0x140a7ac80  game/interface/hud/HUDPerkVaultBoyModel.cpp:26
namespace ns_HUDPerkVaultBoyModel_ctor {
extern unsigned char HUDPerkVaultBoyModel_vftable[];
extern void* BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer;
extern void* BSTSingletonSDMBase_pinstanceS_HUDPerkVaultBoyData;
extern unsigned char BSTSingletonSDMOpStaticBuffer_cBuffer_HUDPerkVaultBoyData[];

extern "C" void BSTValueEventSource_HUDPerkVaultBoySwfDisplayEvent_ctor(void*);
extern "C" void BSTValueEventSink_ShowingPerkVaultBoyState_ctor(void*);
extern "C" void BSTValueEventSink_ShowingVATSCritAnim_ctor(void*);
extern "C" void BSTValueEventSink_ShowingDialogueSpeechChallengeAnim_ctor(void*);
extern "C" void* BSTGlobalEvent_EventSource_HUDPerkVaultBoyData_ctor(void*, void*);
extern "C" void BSTEventSource_HUDPerkVaultBoyData_RegisterSink(void*, void*);

struct Arena
{
    void* data;
    void* self;
    void* m10;
    void* m18;
    void* m20;
    void* m28;
    uint32_t m30;
};

struct CountdownTimer
{
    void* StartTime;
    void* EndTime;
    uint8_t IsActive;
};

struct BSSpinLock
{
    union
    {
        volatile uint64_t both;
        struct
        {
            volatile uint32_t m0;
            volatile uint32_t m4;
        };
    };
};

struct HUDPerkVaultBoyModel
{
    void* vftable;
    Arena DisplayDataA;
    uint8_t pad40[0x30];
    uint8_t CurrentPerkVB[0x18];
    uint8_t HUDShowingVaultBoy[0x18];
    uint8_t VATSShowingAnim[0x18];
    CountdownTimer CooldownTimer;
    BSSpinLock DataLock;
};

HUDPerkVaultBoyModel* HUDPerkVaultBoyModel_ctor(HUDPerkVaultBoyModel* self)
{
    uint8_t* zero = 0;
    void* vftable = HUDPerkVaultBoyModel_vftable;
    Arena* arena;
    void* eventSource;

    self->vftable = vftable;
    arena = &self->DisplayDataA;
    arena->data = zero;
    arena->self = arena;
    arena->m10 = zero;
    arena->m18 = zero;
    arena->m20 = zero;
    arena->m28 = zero;
    arena->m30 = (uint32_t)zero;
    BSTValueEventSource_HUDPerkVaultBoySwfDisplayEvent_ctor((uint8_t*)self + 0x40);
    BSTValueEventSink_ShowingPerkVaultBoyState_ctor((uint8_t*)self + 0x70);
    BSTValueEventSink_ShowingVATSCritAnim_ctor((uint8_t*)self + 0x88);
    BSTValueEventSink_ShowingDialogueSpeechChallengeAnim_ctor((uint8_t*)self + 0xa0);
    self->CooldownTimer.StartTime = zero;
    self->CooldownTimer.EndTime = zero;
    self->CooldownTimer.IsActive = (uint8_t)zero;
    (&self->DataLock.m0)[0] = (uint32_t)zero;
    (&self->DataLock.m4)[0] = (uint32_t)zero;
    eventSource = (void*)self->DataLock.both;
    eventSource = BSTSingletonSDMBase_pinstanceS_HUDPerkVaultBoyData;
    if (!eventSource)
    {
        eventSource = BSTGlobalEvent_EventSource_HUDPerkVaultBoyData_ctor(&BSTSingletonSDMOpStaticBuffer_cBuffer_HUDPerkVaultBoyData[0], (uint8_t*)BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer + 0x10);
        (&BSTSingletonSDMBase_pinstanceS_HUDPerkVaultBoyData)[0] = eventSource;
    }
    BSTEventSource_HUDPerkVaultBoyData_RegisterSink((uint8_t*)eventSource + 0x10, self);
    return self;
}
}   // namespace ns_HUDPerkVaultBoyModel_ctor

// @f4 0x140a7aee0  game/interface/hud/HUDPerkVaultBoyModel.cpp:38
namespace ns_HUDPerkVaultBoyModel_UpdateHUDModel {
extern void BSSpinLock_Lock(BSSpinLock *, unsigned);
struct QueueLock {
  BSSpinLock *mutex;
  explicit QueueLock(BSSpinLock &lock) : mutex(&lock) {
    BSSpinLock_Lock(mutex, 0);
  }
  void release() const {
    if (mutex) {
      long *count = (long*)&mutex->lockCount;
      long previous = *count;
      if (previous - 1 == 0) {
        mutex->owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange(count, 0, previous);
      } else
        _InterlockedDecrement(count);
    }
  }
};
extern void BSFixedString_dtor(BSFixedString *);
struct Message {
  BSFixedString text;
  unsigned long long payload;
  bool first, second, third;
};
struct MessageSlot {
  void *binding;
  Message value;
  bool active;
  unsigned revision;
  BSSpinLock lock;
  bool hasValue() {
    QueueLock guard(lock);
    bool result = active;
    guard.release();
    return result;
  }
};
struct BoolSlot {
  void *binding;
  bool value, active;
  BSSpinLock lock;
  bool isSet() {
    QueueLock guard(lock);
    bool result = false;
    if (active)
      result = value == true;
    guard.release();
    return result;
  }
};
struct MessageQueue {
  struct Page {
    Message messages[32];
    Page *next;
  };
  Page *head, **tailLink, *tail, *spare;
  Message *write, *read;
  unsigned count;
};
struct CountdownTimer {
  unsigned long long start, end;
  bool IsActive;
};
struct HUDPerkVaultBoyModel {
  void *model;
  MessageQueue DisplayDataA;
  MessageSlot CurrentPerkVB;
  BoolSlot general, first, third;
  CountdownTimer CooldownTimer;
  BSSpinLock lock;
    void UpdateHUDModel();
};
extern void BSTValueEventSource_HUDPerkVaultBoySwfDisplayEvent_ClearValue(MessageSlot *);
extern void BSTValueEventSource_HUDPerkVaultBoySwfDisplayEvent_SetValue(MessageSlot *, Message *);
extern unsigned long long appTimer_uiLastTime;
extern unsigned uPerkVaultBoyCooldownTimeMS_uValue_str;
void HUDPerkVaultBoyModel::UpdateHUDModel() {
  bool first = CurrentPerkVB.hasValue() &&
               (CurrentPerkVB.value.first || CurrentPerkVB.value.second);
  bool third = CurrentPerkVB.hasValue() && CurrentPerkVB.value.third;
  bool general = CurrentPerkVB.hasValue() && !first && !third;
  bool showFirst = this->first.isSet();
  bool showThird = this->third.isSet();
  bool showGeneral = this->general.isSet();
  if ((first && !showFirst) || (third && !showThird) ||
      (general && !showGeneral)) {
    BSTValueEventSource_HUDPerkVaultBoySwfDisplayEvent_ClearValue(&CurrentPerkVB);
    unsigned duration = uPerkVaultBoyCooldownTimeMS_uValue_str;
    CooldownTimer.start = appTimer_uiLastTime;
    CooldownTimer.end = appTimer_uiLastTime + duration;
    CooldownTimer.IsActive = true;
  }
  if (CooldownTimer.IsActive) {
    if (appTimer_uiLastTime >= CooldownTimer.end)
      CooldownTimer.IsActive = false;
    if (CooldownTimer.IsActive)
      return;
  }
  if (!CurrentPerkVB.hasValue()) {
    QueueLock guard(lock);
    if (DisplayDataA.count) {
      BSTValueEventSource_HUDPerkVaultBoySwfDisplayEvent_SetValue(&CurrentPerkVB, DisplayDataA.read);
      MessageQueue &queue = DisplayDataA;
      BSFixedString_dtor(&queue.read->text);
      if (++queue.read >= queue.head->messages + 32) {
        MessageQueue::Page *next = queue.head->next;
        if (queue.head == queue.tail) {
          queue.write = 0;
          queue.read = 0;
          queue.tailLink = &queue.head;
          queue.tail = 0;
        } else
          queue.read = next->messages;
        queue.head->next = queue.spare;
        queue.spare = queue.head;
        queue.head = next;
      }
      --queue.count;
    }
    guard.release();
  }
}
}   // namespace ns_HUDPerkVaultBoyModel_UpdateHUDModel

// @f4 0x140a7b230  game/interface/hud/HUDPerkVaultBoyModel.cpp:83
namespace ns_HUDPerkVaultBoyModel_ProcessEvent {
struct LockGuard {
    explicit LockGuard(BSSpinLock* l) : target(l) {
        target->Lock();
    }
    ~LockGuard() {
        if (target) {
            target->Unlock();
        }
    }
    BSSpinLock* target;
};


struct HUDPerkVaultBoyModel {
    uint8_t unk00[8];
    uint8_t sub8[0xc8];
    BSSpinLock lock;
};

extern "C" {
HUDPerkVaultBoyData* BSTObjectArena_HUDPerkVaultBoyData_BSTObjectArenaHeapAlloc_32_Reserve(void* sub8);
void BSFixedString_ctor_2(void* dst, const void* src);
}

void* HUDPerkVaultBoyModel_ProcessEvent(HUDPerkVaultBoyModel* self, const HUDPerkVaultBoyData* arEvent) {
    LockGuard guard(&self->lock);
    HUDPerkVaultBoyData* dst = BSTObjectArena_HUDPerkVaultBoyData_BSTObjectArenaHeapAlloc_32_Reserve(self->sub8);
    if (dst) {
        BSFixedString_ctor_2(&dst->SwfName, &arEvent->SwfName);
        dst->pSoundForm = arEvent->pSoundForm;
        dst->VATSCritAppliedAnim = arEvent->VATSCritAppliedAnim;
        dst->VATSCritFilledAnim = arEvent->VATSCritFilledAnim;
        dst->DialogueSpeechChallengeAnim = arEvent->DialogueSpeechChallengeAnim;
    }
    return 0;
}
}   // namespace ns_HUDPerkVaultBoyModel_ProcessEvent

// @f4 0x140a7b2f0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_HUDPerkVaultBoyModel_lambda_486da62b_operator_call {
extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool HUDPerkVaultBoyModel_lambda_486da62b_operator_call(uint32_t* key, uint64_t* aHandle) {
    if (*aHandle != 0) {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(&BSTSingletonSDMBase_pinstanceS_BShkbHkxDB->field_0200, *aHandle, *key);
    }
    return false;
}
}   // namespace ns_HUDPerkVaultBoyModel_lambda_486da62b_operator_call

// @f4 0x140a7b370  bsmain/BSQueuedResourceCollection.h:216
namespace ns_HUDPerkVaultBoyModel_lambda_81f865fd_operator_call {
extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool HUDPerkVaultBoyModel_lambda_81f865fd_operator_call(uint32_t* key, uint64_t* aHandle) {
    if (*aHandle != 0) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(&BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB->field_0200, *aHandle, *key);
    }
    return false;
}
}   // namespace ns_HUDPerkVaultBoyModel_lambda_81f865fd_operator_call

// @f4 0x140a7b400  bsmain/BSQueuedResourceCollection.h:251
namespace ns_HUDPerkVaultBoyModel_lambda_61552c9b_operator_call {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

extern EntryManager* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, Entry* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool HUDPerkVaultBoyModel_lambda_61552c9b_operator_call(void* context, Entry** aHandle)
{
    EntryManager* manager = BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
    Entry* entry = *aHandle;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace ns_HUDPerkVaultBoyModel_lambda_61552c9b_operator_call

// @f4 0x140a7b450  bsmain/BSQueuedResourceCollection.h:251
namespace ns_HUDPerkVaultBoyModel_lambda_61552c9b_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool HUDPerkVaultBoyModel_lambda_61552c9b_helper_func_cdecl(ManagedObject* const& aHandle)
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
}   // namespace ns_HUDPerkVaultBoyModel_lambda_61552c9b_helper_func_cdecl

// @f4 0x140a7b4d0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_HUDPerkVaultBoyModel_lambda_0bb7c2cf_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool HUDPerkVaultBoyModel_lambda_0bb7c2cf_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_HUDPerkVaultBoyModel_lambda_0bb7c2cf_operator_call

// @f4 0x140a7b4f0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_HUDPerkVaultBoyModel_lambda_0bb7c2cf_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* manager, void* object);

// Hands the object to the global manager and reports success.
bool HUDPerkVaultBoyModel_lambda_0bb7c2cf_helper_func_cdecl(void* aHandle) {
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_HUDPerkVaultBoyModel_lambda_0bb7c2cf_helper_func_cdecl

// @f4 0x140a7b660  bscore/bstarrayalg.h:197
namespace ns_Find_HUDPerkVaultBoyData_ArrayEqualFunctor {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t Find_HUDPerkVaultBoyData_ArrayEqualFunctor(BSTPointerArray* arArray, void* const* arValue, uint32_t aiStartIndex) {
    int32_t index = -1;
    for (uint32_t i = aiStartIndex; i < arArray->base.size && index == -1; ++i) {
        if (static_cast<void**>(arArray->allocator.data)[i] == *arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_HUDPerkVaultBoyData_ArrayEqualFunctor

// @f4 0x140a7b6b0  bscore/bstarrayalg.h:220
namespace ns_Find_BSTEventSink_HUDPerkVaultBoyData {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t Find_BSTEventSink_HUDPerkVaultBoyData(PointerArray* arArray, void* const& arValue)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < arArray->size && index == -1; ++i) {
        if (arArray->elements[i] == arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTEventSink_HUDPerkVaultBoyData

// @f4 0x140a7b700  bscore/bstarrayalg.h:197
namespace ns_Find_BSTValueRequestEvent_ShowingDialogueSpeechChallengeAnim_ArrayEqualFunctor {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t Find_BSTValueRequestEvent_ShowingDialogueSpeechChallengeAnim_ArrayEqualFunctor(BSTPointerArray* arArray, void* const* arValue, uint32_t aiStartIndex) {
    int32_t index = -1;
    for (uint32_t i = aiStartIndex; i < arArray->base.size && index == -1; ++i) {
        if (static_cast<void**>(arArray->allocator.data)[i] == *arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTValueRequestEvent_ShowingDialogueSpeechChallengeAnim_ArrayEqualFunctor

// @f4 0x140a7b750  bscore/bstarrayalg.h:220
namespace ns_Find_BSTEventSink_BSTValueRequestEvent_ShowingDialogueSpeechChallengeAnim {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t Find_BSTEventSink_BSTValueRequestEvent_ShowingDialogueSpeechChallengeAnim(PointerArray* arArray, void* const& arValue)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < arArray->size && index == -1; ++i) {
        if (arArray->elements[i] == arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTEventSink_BSTValueRequestEvent_ShowingDialogueSpeechChallengeAnim

// @f4 0x140a7b7a0  bscore/bstarrayalg.h:197
namespace ns_Find_BSTValueRequestEvent_ShowingVATSCritAnim_ArrayEqualFunctor {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t Find_BSTValueRequestEvent_ShowingVATSCritAnim_ArrayEqualFunctor(BSTPointerArray* arArray, void* const* arValue, uint32_t aiStartIndex) {
    int32_t index = -1;
    for (uint32_t i = aiStartIndex; i < arArray->base.size && index == -1; ++i) {
        if (static_cast<void**>(arArray->allocator.data)[i] == *arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTValueRequestEvent_ShowingVATSCritAnim_ArrayEqualFunctor

// @f4 0x140a7b7f0  bscore/bstarrayalg.h:220
namespace ns_Find_BSTEventSink_BSTValueRequestEvent_ShowingVATSCritAnim {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t Find_BSTEventSink_BSTValueRequestEvent_ShowingVATSCritAnim(PointerArray* arArray, void* const& arValue)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < arArray->size && index == -1; ++i) {
        if (arArray->elements[i] == arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTEventSink_BSTValueRequestEvent_ShowingVATSCritAnim

// @f4 0x140a7b840  bscore/bstarrayalg.h:197
namespace ns_Find_ShowingDialogueSpeechChallengeAnim_ArrayEqualFunctor {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t Find_ShowingDialogueSpeechChallengeAnim_ArrayEqualFunctor(BSTPointerArray* arArray, void* const* arValue, uint32_t aiStartIndex) {
    int32_t index = -1;
    for (uint32_t i = aiStartIndex; i < arArray->base.size && index == -1; ++i) {
        if (static_cast<void**>(arArray->allocator.data)[i] == *arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_ShowingDialogueSpeechChallengeAnim_ArrayEqualFunctor

// @f4 0x140a7b890  bscore/bstarrayalg.h:220
namespace ns_Find_BSTEventSink_ShowingDialogueSpeechChallengeAnim {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t Find_BSTEventSink_ShowingDialogueSpeechChallengeAnim(PointerArray* arArray, void* const& arValue)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < arArray->size && index == -1; ++i) {
        if (arArray->elements[i] == arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTEventSink_ShowingDialogueSpeechChallengeAnim

// @f4 0x140a7b8e0  bscore/bstarrayalg.h:197
namespace ns_Find_ShowingVATSCritAnim_ArrayEqualFunctor {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t Find_ShowingVATSCritAnim_ArrayEqualFunctor(BSTPointerArray* arArray, void* const* arValue, uint32_t aiStartIndex) {
    int32_t index = -1;
    for (uint32_t i = aiStartIndex; i < arArray->base.size && index == -1; ++i) {
        if (static_cast<void**>(arArray->allocator.data)[i] == *arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_ShowingVATSCritAnim_ArrayEqualFunctor

// @f4 0x140a7b930  bscore/bstarrayalg.h:220
namespace ns_Find_BSTEventSink_ShowingVATSCritAnim {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t Find_BSTEventSink_ShowingVATSCritAnim(PointerArray* arArray, void* const& arValue)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < arArray->size && index == -1; ++i) {
        if (arArray->elements[i] == arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTEventSink_ShowingVATSCritAnim

// @f4 0x140a7b980  bscore/bstsingleton.h:186
namespace ns_BSTSingletonSDM_InitSDM_HUDPerkVaultBoyData {
extern unsigned char BSTSingletonSDMOpStaticBuffer_cBuffer_HUDPerkVaultBoyData[];
extern void* BSTSingletonSDMBase_pinstanceS_HUDPerkVaultBoyData;
void* BSTGlobalEvent_EventSource_HUDPerkVaultBoyData_ctor(void*, void*);

void BSTSingletonSDM_InitSDM_HUDPerkVaultBoyData(void* aArg1)
{
    if (BSTSingletonSDMBase_pinstanceS_HUDPerkVaultBoyData == 0)
    {
        BSTSingletonSDMBase_pinstanceS_HUDPerkVaultBoyData = BSTGlobalEvent_EventSource_HUDPerkVaultBoyData_ctor(BSTSingletonSDMOpStaticBuffer_cBuffer_HUDPerkVaultBoyData, aArg1);
    }
}
}   // namespace ns_BSTSingletonSDM_InitSDM_HUDPerkVaultBoyData

// @f4 0x140a7b9b0  bscore/bstsingleton.h:186
namespace ns_BSTSingletonSDM_InitSDM_BSTValueRequestEvent_ShowingDialogueSpeechChallengeAnim {
extern unsigned char BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_ShowingDialogueSpeechChallengeAnim[];
extern void* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ShowingDialogueSpeechChallengeAnim;
void* BSTGlobalEvent_EventSource_ctor_ShowingDialogueSpeechChallengeAnim(void*, void*);

void BSTSingletonSDM_InitSDM_BSTValueRequestEvent_ShowingDialogueSpeechChallengeAnim(void* aArg1)
{
    if (BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ShowingDialogueSpeechChallengeAnim == 0)
    {
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ShowingDialogueSpeechChallengeAnim = BSTGlobalEvent_EventSource_ctor_ShowingDialogueSpeechChallengeAnim(BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_ShowingDialogueSpeechChallengeAnim, aArg1);
    }
}
}   // namespace ns_BSTSingletonSDM_InitSDM_BSTValueRequestEvent_ShowingDialogueSpeechChallengeAnim

// @f4 0x140a7b9e0  bscore/bstsingleton.h:186
extern unsigned char BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_ShowingVATSCritAnim[];
extern void* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ShowingVATSCritAnim;
void* BSTGlobalEvent_EventSource_BSTValueRequestEvent_ShowingVATSCritAnim_ctor(void*, void*);

void BSTSingletonSDM_InitSDM_BSTValueRequestEvent_ShowingVATSCritAnim(void* apArg1)
{
    if (BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ShowingVATSCritAnim == 0)
    {
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ShowingVATSCritAnim = BSTGlobalEvent_EventSource_BSTValueRequestEvent_ShowingVATSCritAnim_ctor(BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_ShowingVATSCritAnim, apArg1);
    }
}

// @f4 0x140a7ba10  bscore/bstsingleton.h:186
namespace ns_BSTSingletonSDM_InitSDM_BSTGlobalEvent_ShowingDialogueSpeechChallengeAnim {
extern unsigned char BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_ShowingDialogueSpeechChallengeAnim[];
extern void* BSTSingletonSDMBase_pinstanceS_EventSource_ShowingDialogueSpeechChallengeAnim;
void* BSTGlobalEvent_EventSource_ShowingDialogueSpeechChallengeAnim_ctor(void*, void*);

void BSTSingletonSDM_InitSDM_BSTGlobalEvent_ShowingDialogueSpeechChallengeAnim(void* aArg1)
{
    if (BSTSingletonSDMBase_pinstanceS_EventSource_ShowingDialogueSpeechChallengeAnim == 0)
    {
        BSTSingletonSDMBase_pinstanceS_EventSource_ShowingDialogueSpeechChallengeAnim = BSTGlobalEvent_EventSource_ShowingDialogueSpeechChallengeAnim_ctor(BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_ShowingDialogueSpeechChallengeAnim, aArg1);
    }
}
}   // namespace ns_BSTSingletonSDM_InitSDM_BSTGlobalEvent_ShowingDialogueSpeechChallengeAnim

// @f4 0x140a7ba40  bscore/bstsingleton.h:186
namespace ns_BSTSingletonSDM_InitSDM_BSTGlobalEvent_ShowingVATSCritAnim {
extern unsigned char BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_ShowingVATSCritAnim[];
extern void* BSTSingletonSDMBase_pinstanceS_EventSource_ShowingVATSCritAnim;
void* BSTGlobalEvent_EventSource_ShowingVATSCritAnim_ctor(void*, void*);

void BSTSingletonSDM_InitSDM_BSTGlobalEvent_ShowingVATSCritAnim(void* aArg1)
{
    if (BSTSingletonSDMBase_pinstanceS_EventSource_ShowingVATSCritAnim == 0)
    {
        BSTSingletonSDMBase_pinstanceS_EventSource_ShowingVATSCritAnim = BSTGlobalEvent_EventSource_ShowingVATSCritAnim_ctor(BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_ShowingVATSCritAnim, aArg1);
    }
}
}   // namespace ns_BSTSingletonSDM_InitSDM_BSTGlobalEvent_ShowingVATSCritAnim

// @f4 0x140a7ba70  bscore/bstsingleton.h:111
namespace ns_BSTSingletonSDMBase_InitSDM_HUDPerkVaultBoyData {
extern unsigned char BSTSingletonSDMOpStaticBuffer_cBuffer_HUDPerkVaultBoyData[];
extern void* BSTSingletonSDMBase_pinstanceS_HUDPerkVaultBoyData;
void* BSTGlobalEvent_EventSource_HUDPerkVaultBoyData_ctor(void*, void*);

void BSTSingletonSDMBase_InitSDM_HUDPerkVaultBoyData(void* aArg1)
{
    if (BSTSingletonSDMBase_pinstanceS_HUDPerkVaultBoyData == 0)
    {
        BSTSingletonSDMBase_pinstanceS_HUDPerkVaultBoyData = BSTGlobalEvent_EventSource_HUDPerkVaultBoyData_ctor(BSTSingletonSDMOpStaticBuffer_cBuffer_HUDPerkVaultBoyData, aArg1);
    }
}
}   // namespace ns_BSTSingletonSDMBase_InitSDM_HUDPerkVaultBoyData

// @f4 0x140a7baa0  bscore/bstsingleton.h:111
namespace ns_BSTSingletonSDMBase_InitSDM_BSTValueRequestEvent_ShowingDialogueSpeechChallengeAnim {
extern unsigned char BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_ShowingDialogueSpeechChallengeAnim[];
extern void* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ShowingDialogueSpeechChallengeAnim;
void* BSTGlobalEvent_EventSource_ctor_ShowingDialogueSpeechChallengeAnim(void*, void*);

void BSTSingletonSDMBase_InitSDM_BSTValueRequestEvent_ShowingDialogueSpeechChallengeAnim(void* aArg1)
{
    if (BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ShowingDialogueSpeechChallengeAnim == 0)
    {
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ShowingDialogueSpeechChallengeAnim = BSTGlobalEvent_EventSource_ctor_ShowingDialogueSpeechChallengeAnim(BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_ShowingDialogueSpeechChallengeAnim, aArg1);
    }
}
}   // namespace ns_BSTSingletonSDMBase_InitSDM_BSTValueRequestEvent_ShowingDialogueSpeechChallengeAnim

// @f4 0x140a7bad0  bscore/bstsingleton.h:111
namespace ns_BSTSingletonSDMBase_InitSDM_BSTValueRequestEvent_ShowingVATSCritAnim {
extern unsigned char BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_ShowingVATSCritAnim[];
extern void* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ShowingVATSCritAnim;
void* BSTGlobalEvent_EventSource_BSTValueRequestEvent_ShowingVATSCritAnim_ctor(void*, void*);

void BSTSingletonSDMBase_InitSDM_BSTValueRequestEvent_ShowingVATSCritAnim(void* aArg1)
{
    if (BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ShowingVATSCritAnim == 0)
    {
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ShowingVATSCritAnim = BSTGlobalEvent_EventSource_BSTValueRequestEvent_ShowingVATSCritAnim_ctor(BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_ShowingVATSCritAnim, aArg1);
    }
}
}   // namespace ns_BSTSingletonSDMBase_InitSDM_BSTValueRequestEvent_ShowingVATSCritAnim

// @f4 0x140a7bb00  bscore/bstsingleton.h:111
namespace ns_BSTSingletonSDMBase_InitSDM_EventSource_ShowingDialogueSpeechChallengeAnim {
extern unsigned char BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_ShowingDialogueSpeechChallengeAnim[];
extern void* BSTSingletonSDMBase_pinstanceS_EventSource_ShowingDialogueSpeechChallengeAnim;
void* BSTGlobalEvent_EventSource_ShowingDialogueSpeechChallengeAnim_ctor(void*, void*);

void BSTSingletonSDMBase_InitSDM_EventSource_ShowingDialogueSpeechChallengeAnim(void* aArg1)
{
    if (BSTSingletonSDMBase_pinstanceS_EventSource_ShowingDialogueSpeechChallengeAnim == 0)
    {
        BSTSingletonSDMBase_pinstanceS_EventSource_ShowingDialogueSpeechChallengeAnim = BSTGlobalEvent_EventSource_ShowingDialogueSpeechChallengeAnim_ctor(BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_ShowingDialogueSpeechChallengeAnim, aArg1);
    }
}
}   // namespace ns_BSTSingletonSDMBase_InitSDM_EventSource_ShowingDialogueSpeechChallengeAnim

// @f4 0x140a7bb30  bscore/bstsingleton.h:111
namespace ns_BSTSingletonSDMBase_InitSDM_EventSource_ShowingVATSCritAnim {
extern unsigned char BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_ShowingVATSCritAnim[];
extern void* BSTSingletonSDMBase_pinstanceS_EventSource_ShowingVATSCritAnim;
void* BSTGlobalEvent_EventSource_ShowingVATSCritAnim_ctor(void*, void*);

void BSTSingletonSDMBase_InitSDM_EventSource_ShowingVATSCritAnim(void* aArg1)
{
    if (BSTSingletonSDMBase_pinstanceS_EventSource_ShowingVATSCritAnim == 0)
    {
        BSTSingletonSDMBase_pinstanceS_EventSource_ShowingVATSCritAnim = BSTGlobalEvent_EventSource_ShowingVATSCritAnim_ctor(BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_ShowingVATSCritAnim, aArg1);
    }
}
}   // namespace ns_BSTSingletonSDMBase_InitSDM_EventSource_ShowingVATSCritAnim

// @f4 0x140a7bb60  bscore/bstarrayalg.h:305
namespace ns_IsInArray_HUDPerkVaultBoyData_ArrayEqualFunctor {
struct BSTEventSinkHUDPerkVaultBoyData;  // BSTEventSink<HUDPerkVaultBoyData>

// BSTArray<BSTEventSink<HUDPerkVaultBoyData>*, BSTArrayHeapAllocator>
struct BSTEventSinkHUDPerkVaultBoyDataPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<HUDPerkVaultBoyData>*, BSTEventSink<HUDPerkVaultBoyData>*>: tells whether two items are the same.
struct BSTEventSinkHUDPerkVaultBoyDataEqualFunctor {
    bool operator()(const BSTEventSinkHUDPerkVaultBoyData* a, const BSTEventSinkHUDPerkVaultBoyData* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray(BSTEventSinkHUDPerkVaultBoyDataPtrArray& arArray, BSTEventSinkHUDPerkVaultBoyData*& arValue, BSTEventSinkHUDPerkVaultBoyDataEqualFunctor& arFunctor)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (arFunctor(static_cast<BSTEventSinkHUDPerkVaultBoyData**>(arArray.data)[i], arValue)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_HUDPerkVaultBoyData_ArrayEqualFunctor

// @f4 0x140a7bbc0  bscore/bstarrayalg.h:310
namespace ns_IsInArray_BSTEventSink_HUDPerkVaultBoyData {
struct BSTEventSinkHUDPerkVaultBoyData;  // BSTEventSink<HUDPerkVaultBoyData>

// BSTArray<BSTEventSink<HUDPerkVaultBoyData>*, BSTArrayHeapAllocator>
struct BSTEventSinkHUDPerkVaultBoyDataPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray(BSTEventSinkHUDPerkVaultBoyDataPtrArray& arArray, BSTEventSinkHUDPerkVaultBoyData*& arValue)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkHUDPerkVaultBoyData**>(arArray.data)[i] == arValue) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_BSTEventSink_HUDPerkVaultBoyData

// @f4 0x140a7bc20  bscore/bstarrayalg.h:305
namespace ns_IsInArray_BSTValueRequestEvent_ShowingDialogueSpeechChallengeAnim_ArrayEqualFunctor {
struct BSTEventSinkBSTValueRequestEventShowingDialogueSpeechChallengeAnim;  // BSTEventSink<BSTValueRequestEvent<ShowingDialogueSpeechChallengeAnim>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<ShowingDialogueSpeechChallengeAnim>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventShowingDialogueSpeechChallengeAnimPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<BSTValueRequestEvent<ShowingDialogueSpeechChallengeAnim>>*, BSTEventSink<BSTValueRequestEvent<ShowingDialogueSpeechChallengeAnim>>*>: tells whether two items are the same.
struct BSTEventSinkBSTValueRequestEventShowingDialogueSpeechChallengeAnimEqualFunctor {
    bool operator()(const BSTEventSinkBSTValueRequestEventShowingDialogueSpeechChallengeAnim* a, const BSTEventSinkBSTValueRequestEventShowingDialogueSpeechChallengeAnim* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray(BSTEventSinkBSTValueRequestEventShowingDialogueSpeechChallengeAnimPtrArray& arArray, BSTEventSinkBSTValueRequestEventShowingDialogueSpeechChallengeAnim*& arValue, BSTEventSinkBSTValueRequestEventShowingDialogueSpeechChallengeAnimEqualFunctor& arFunctor)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (arFunctor(static_cast<BSTEventSinkBSTValueRequestEventShowingDialogueSpeechChallengeAnim**>(arArray.data)[i], arValue)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_BSTValueRequestEvent_ShowingDialogueSpeechChallengeAnim_ArrayEqualFunctor

// @f4 0x140a7bc80  bscore/bstarrayalg.h:310
namespace ns_IsInArray_BSTEventSink_BSTValueRequestEvent_ShowingDialogueSpeechChallengeAnim {
struct BSTEventSinkBSTValueRequestEventShowingDialogueSpeechChallengeAnim;  // BSTEventSink<BSTValueRequestEvent<ShowingDialogueSpeechChallengeAnim>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<ShowingDialogueSpeechChallengeAnim>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventShowingDialogueSpeechChallengeAnimPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray(BSTEventSinkBSTValueRequestEventShowingDialogueSpeechChallengeAnimPtrArray& arArray, BSTEventSinkBSTValueRequestEventShowingDialogueSpeechChallengeAnim*& arValue)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkBSTValueRequestEventShowingDialogueSpeechChallengeAnim**>(arArray.data)[i] == arValue) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_BSTEventSink_BSTValueRequestEvent_ShowingDialogueSpeechChallengeAnim

// @f4 0x140a7bce0  bscore/bstarrayalg.h:305
namespace ns_IsInArray_BSTValueRequestEvent_ShowingVATSCritAnim_ArrayEqualFunctor {
struct BSTEventSinkBSTValueRequestEventShowingVATSCritAnim;  // BSTEventSink<BSTValueRequestEvent<ShowingVATSCritAnim>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<ShowingVATSCritAnim>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventShowingVATSCritAnimPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<BSTValueRequestEvent<ShowingVATSCritAnim>>*, BSTEventSink<BSTValueRequestEvent<ShowingVATSCritAnim>>*>: tells whether two items are the same.
struct BSTEventSinkBSTValueRequestEventShowingVATSCritAnimEqualFunctor {
    bool operator()(const BSTEventSinkBSTValueRequestEventShowingVATSCritAnim* a, const BSTEventSinkBSTValueRequestEventShowingVATSCritAnim* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray(BSTEventSinkBSTValueRequestEventShowingVATSCritAnimPtrArray& arArray, BSTEventSinkBSTValueRequestEventShowingVATSCritAnim*& arValue, BSTEventSinkBSTValueRequestEventShowingVATSCritAnimEqualFunctor& arFunctor)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (arFunctor(static_cast<BSTEventSinkBSTValueRequestEventShowingVATSCritAnim**>(arArray.data)[i], arValue)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_BSTValueRequestEvent_ShowingVATSCritAnim_ArrayEqualFunctor

// @f4 0x140a7bd40  bscore/bstarrayalg.h:310
namespace ns_IsInArray_BSTEventSink_BSTValueRequestEvent_ShowingVATSCritAnim {
struct BSTEventSinkBSTValueRequestEventShowingVATSCritAnim;  // BSTEventSink<BSTValueRequestEvent<ShowingVATSCritAnim>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<ShowingVATSCritAnim>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventShowingVATSCritAnimPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray(BSTEventSinkBSTValueRequestEventShowingVATSCritAnimPtrArray& arArray, BSTEventSinkBSTValueRequestEventShowingVATSCritAnim*& arValue)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkBSTValueRequestEventShowingVATSCritAnim**>(arArray.data)[i] == arValue) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_BSTEventSink_BSTValueRequestEvent_ShowingVATSCritAnim

// @f4 0x140a7bda0  bscore/bstarrayalg.h:305
namespace ns_IsInArray_ShowingDialogueSpeechChallengeAnim_ArrayEqualFunctor {
struct BSTEventSinkShowingDialogueSpeechChallengeAnim;  // BSTEventSink<ShowingDialogueSpeechChallengeAnim>

// BSTArray<BSTEventSink<ShowingDialogueSpeechChallengeAnim>*, BSTArrayHeapAllocator>
struct BSTEventSinkShowingDialogueSpeechChallengeAnimPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<ShowingDialogueSpeechChallengeAnim>*, BSTEventSink<ShowingDialogueSpeechChallengeAnim>*>: tells whether two items are the same.
struct BSTEventSinkShowingDialogueSpeechChallengeAnimEqualFunctor {
    bool operator()(const BSTEventSinkShowingDialogueSpeechChallengeAnim* a, const BSTEventSinkShowingDialogueSpeechChallengeAnim* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray(BSTEventSinkShowingDialogueSpeechChallengeAnimPtrArray& arArray, BSTEventSinkShowingDialogueSpeechChallengeAnim*& arValue, BSTEventSinkShowingDialogueSpeechChallengeAnimEqualFunctor& arFunctor)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (arFunctor(static_cast<BSTEventSinkShowingDialogueSpeechChallengeAnim**>(arArray.data)[i], arValue)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_ShowingDialogueSpeechChallengeAnim_ArrayEqualFunctor

// @f4 0x140a7be00  bscore/bstarrayalg.h:310
namespace ns_IsInArray_BSTEventSink_ShowingDialogueSpeechChallengeAnim {
struct BSTEventSinkShowingDialogueSpeechChallengeAnim;  // BSTEventSink<ShowingDialogueSpeechChallengeAnim>

// BSTArray<BSTEventSink<ShowingDialogueSpeechChallengeAnim>*, BSTArrayHeapAllocator>
struct BSTEventSinkShowingDialogueSpeechChallengeAnimPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray(BSTEventSinkShowingDialogueSpeechChallengeAnimPtrArray& arArray, BSTEventSinkShowingDialogueSpeechChallengeAnim*& arValue)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkShowingDialogueSpeechChallengeAnim**>(arArray.data)[i] == arValue) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_BSTEventSink_ShowingDialogueSpeechChallengeAnim

// @f4 0x140a7be60  bscore/bstarrayalg.h:305
namespace ns_IsInArray_ShowingVATSCritAnim_ArrayEqualFunctor {
struct BSTEventSinkShowingVATSCritAnim;  // BSTEventSink<ShowingVATSCritAnim>

// BSTArray<BSTEventSink<ShowingVATSCritAnim>*, BSTArrayHeapAllocator>
struct BSTEventSinkShowingVATSCritAnimPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<ShowingVATSCritAnim>*, BSTEventSink<ShowingVATSCritAnim>*>: tells whether two items are the same.
struct BSTEventSinkShowingVATSCritAnimEqualFunctor {
    bool operator()(const BSTEventSinkShowingVATSCritAnim* a, const BSTEventSinkShowingVATSCritAnim* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray(BSTEventSinkShowingVATSCritAnimPtrArray& arArray, BSTEventSinkShowingVATSCritAnim*& arValue, BSTEventSinkShowingVATSCritAnimEqualFunctor& arFunctor)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (arFunctor(static_cast<BSTEventSinkShowingVATSCritAnim**>(arArray.data)[i], arValue)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_ShowingVATSCritAnim_ArrayEqualFunctor

// @f4 0x140a7bec0  bscore/bstarrayalg.h:310
namespace ns_IsInArray_BSTEventSink_ShowingVATSCritAnim {
struct BSTEventSinkShowingVATSCritAnim;  // BSTEventSink<ShowingVATSCritAnim>

// BSTArray<BSTEventSink<ShowingVATSCritAnim>*, BSTArrayHeapAllocator>
struct BSTEventSinkShowingVATSCritAnimPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray(BSTEventSinkShowingVATSCritAnimPtrArray& arArray, BSTEventSinkShowingVATSCritAnim*& arValue)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkShowingVATSCritAnim**>(arArray.data)[i] == arValue) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_BSTEventSink_ShowingVATSCritAnim

// @f4 0x140a7bf20  bscore/BSTGlobalEvent.h:86
namespace ns_BSTGlobalEvent_Notify_HUDPerkVaultBoyModel {
struct Pool;
struct Item;

// An object whose working part sits at +0x10.  src: reasoned name
struct Owner {
    char unknown000[0x10];
    Part part;
};

extern Owner* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ShowingDialogueSpeechChallengeAnim;
extern Owner* BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer;
extern Pool BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_ShowingDialogueSpeechChallengeAnim;
Owner* BSTGlobalEvent_EventSource_ctor_ShowingDialogueSpeechChallengeAnim(Pool* pool, Part* part);
void BSTEventSource_Notify_ShowingDialogueSpeechChallengeAnim(Part* part, Item* item);

// Creates the global on first use, then hands it the item.
void BSTGlobalEvent_Notify_HUDPerkVaultBoyModel(Item* arEvent)
{
    if (!BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ShowingDialogueSpeechChallengeAnim)
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ShowingDialogueSpeechChallengeAnim = BSTGlobalEvent_EventSource_ctor_ShowingDialogueSpeechChallengeAnim(&BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_ShowingDialogueSpeechChallengeAnim, &BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer->part);
    BSTEventSource_Notify_ShowingDialogueSpeechChallengeAnim(&BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ShowingDialogueSpeechChallengeAnim->part, arEvent);
}
}   // namespace ns_BSTGlobalEvent_Notify_HUDPerkVaultBoyModel

// @f4 0x140a7bf70  bscore/BSTGlobalEvent.h:86
namespace ns_BSTGlobalEvent_Notify_BSTValueRequestEvent_ShowingPerkVaultBoyState {
struct Pool;
struct Item;

// An object whose working part sits at +0x10.  src: reasoned name
struct Owner {
    char unknown000[0x10];
    Part part;
};

extern Owner* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ShowingPerkVaultBoyState;
extern Owner* BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer;
extern Pool BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_ShowingPerkVaultBoyState;
Owner* BSTGlobalEvent_EventSource_ctor_ShowingPerkVaultBoyState(Pool* pool, Part* part);
void BSTEventSource_BSTValueRequestEvent_ShowingPerkVaultBoyState_Notify(Part* part, Item* item);

// Creates the global on first use, then hands it the item.
void BSTGlobalEvent_Notify_BSTValueRequestEvent_ShowingPerkVaultBoyState(Item* arEvent)
{
    if (!BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ShowingPerkVaultBoyState)
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ShowingPerkVaultBoyState = BSTGlobalEvent_EventSource_ctor_ShowingPerkVaultBoyState(&BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_ShowingPerkVaultBoyState, &BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer->part);
    BSTEventSource_BSTValueRequestEvent_ShowingPerkVaultBoyState_Notify(&BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ShowingPerkVaultBoyState->part, arEvent);
}
}   // namespace ns_BSTGlobalEvent_Notify_BSTValueRequestEvent_ShowingPerkVaultBoyState

// @f4 0x140a7bfc0  bscore/BSTGlobalEvent.h:86
namespace ns_BSTGlobalEvent_Notify_BSTValueRequestEvent_ShowingVATSCritAnim {
struct Pool;
struct Item;

// An object whose working part sits at +0x10.  src: reasoned name
struct Owner {
    char unknown000[0x10];
    Part part;
};

extern Owner* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ShowingVATSCritAnim;
extern Owner* BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer;
extern Pool BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_ShowingVATSCritAnim;
Owner* BSTGlobalEvent_EventSource_BSTValueRequestEvent_ShowingVATSCritAnim_ctor(Pool* pool, Part* part);
void BSTEventSource_BSTValueRequestEvent_ShowingVATSCritAnim_Notify(Part* part, Item* item);

// Creates the global on first use, then hands it the item.
void BSTGlobalEvent_Notify_BSTValueRequestEvent_ShowingVATSCritAnim(Item* arEvent)
{
    if (!BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ShowingVATSCritAnim)
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ShowingVATSCritAnim = BSTGlobalEvent_EventSource_BSTValueRequestEvent_ShowingVATSCritAnim_ctor(&BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_ShowingVATSCritAnim, &BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer->part);
    BSTEventSource_BSTValueRequestEvent_ShowingVATSCritAnim_Notify(&BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ShowingVATSCritAnim->part, arEvent);
}
}   // namespace ns_BSTGlobalEvent_Notify_BSTValueRequestEvent_ShowingVATSCritAnim

// @f4 0x140a7c010  bscore/BSTGlobalEvent.h:86
namespace ns_BSTGlobalEvent_Notify_HUDPerkVaultBoySwfDisplayEvent {
struct Manager {
    char pad00[0x10];
    char items[1];  // 10
};

struct Source {
    char pad00[0x10];
    char data[1];   // 10
};

// The lazily created manager, the source it is built from, and the creator.
extern Manager* BSTSingletonSDMBase_pinstanceS_EventSource_HUDPerkVaultBoySwfDisplayEvent;
extern Source* BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer;
extern char BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_HUDPerkVaultBoySwfDisplayEvent[];
Manager* BSTGlobalEvent_EventSource_HUDPerkVaultBoySwfDisplayEvent_ctor(void* storage, void* source);
void BSTEventSource_HUDPerkVaultBoySwfDisplayEvent_Notify(void* items, void* item);

// Add `item` to the manager, creating the manager on first use.
void BSTGlobalEvent_Notify_HUDPerkVaultBoySwfDisplayEvent(void* arEvent)
{
    Manager* manager = BSTSingletonSDMBase_pinstanceS_EventSource_HUDPerkVaultBoySwfDisplayEvent;
    if (manager == NULL)
    {
        manager = BSTGlobalEvent_EventSource_HUDPerkVaultBoySwfDisplayEvent_ctor(BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_HUDPerkVaultBoySwfDisplayEvent, BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer->data);
        BSTSingletonSDMBase_pinstanceS_EventSource_HUDPerkVaultBoySwfDisplayEvent = manager;
    }
    BSTEventSource_HUDPerkVaultBoySwfDisplayEvent_Notify(manager->items, arEvent);
}
}   // namespace ns_BSTGlobalEvent_Notify_HUDPerkVaultBoySwfDisplayEvent

// @f4 0x140a7c1a0  bscore/BSTGlobalEvent.h:58
namespace ns_BSTGlobalEvent_RegisterSink_ShowingVATSCritAnim {
struct Manager {
    char pad00[0x10];
    char items[1];  // 10
};

struct Source {
    char pad00[0x10];
    char data[1];   // 10
};

// The lazily created manager, the source it is built from, and the creator.
extern Manager* BSTSingletonSDMBase_pinstanceS_EventSource_ShowingVATSCritAnim;
extern Source* BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer;
extern char BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_ShowingVATSCritAnim[];
Manager* BSTGlobalEvent_EventSource_ShowingVATSCritAnim_ctor(void* storage, void* source);
void BSTEventSource_ShowingVATSCritAnim_RegisterSink(void* items, void* item);

// Add `item` to the manager, creating the manager on first use.
void BSTGlobalEvent_RegisterSink_ShowingVATSCritAnim(void* apSink)
{
    Manager* manager = BSTSingletonSDMBase_pinstanceS_EventSource_ShowingVATSCritAnim;
    if (manager == NULL)
    {
        manager = BSTGlobalEvent_EventSource_ShowingVATSCritAnim_ctor(BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_ShowingVATSCritAnim, BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer->data);
        BSTSingletonSDMBase_pinstanceS_EventSource_ShowingVATSCritAnim = manager;
    }
    BSTEventSource_ShowingVATSCritAnim_RegisterSink(manager->items, apSink);
}
}   // namespace ns_BSTGlobalEvent_RegisterSink_ShowingVATSCritAnim

// @f4 0x140a7c290  bscore/BSTArray.inl:43
namespace ns_BSTArray_BSTEventSink_HUDPerkVaultBoyData_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_BSTEventSink_HUDPerkVaultBoyData_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_BSTEventSink_HUDPerkVaultBoyData_BSTArrayHeapAllocator_ctor

// @f4 0x140a7c2b0  bscore/BSTArray.inl:43
namespace ns_BSTArray_ctor_BSTValueRequestEvent_ShowingDialogueSpeechChallengeAnim {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_BSTValueRequestEvent_ShowingDialogueSpeechChallengeAnim(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_ctor_BSTValueRequestEvent_ShowingDialogueSpeechChallengeAnim

// @f4 0x140a7c2d0  bscore/BSTArray.inl:43
namespace ns_BSTArray_ctor_ShowingVATSCritAnim {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_ShowingVATSCritAnim(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_ctor_ShowingVATSCritAnim

// @f4 0x140a7c2f0  bscore/BSTArray.inl:43
namespace ns_BSTArray_ctor_BSTEventSink_ShowingDialogueSpeechChallengeAnim {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_BSTEventSink_ShowingDialogueSpeechChallengeAnim(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_ctor_BSTEventSink_ShowingDialogueSpeechChallengeAnim

// @f4 0x140a7c310  bscore/BSTArray.inl:43
namespace ns_BSTArray_BSTEventSink_ShowingVATSCritAnim_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_BSTEventSink_ShowingVATSCritAnim_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_BSTEventSink_ShowingVATSCritAnim_BSTArrayHeapAllocator_ctor

// @f4 0x140a7c400  bscore/bstevent.h:126
namespace ns_BSTEventSource_HUDPerkVaultBoyData_ctor {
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
struct LockedLists140A7C400 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140A7C400();
};

// Starts unlocked with empty lists.
LockedLists140A7C400::LockedLists140A7C400() : flag(false)
{
}
}   // namespace ns_BSTEventSource_HUDPerkVaultBoyData_ctor

// @f4 0x140a7c470  bscore/bstevent.h:126
namespace ns_BSTEventSource_ctor_ShowingDialogueSpeechChallengeAnim {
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
struct LockedLists140A7C470 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140A7C470();
};

// Starts unlocked with empty lists.
LockedLists140A7C470::LockedLists140A7C470() : flag(false)
{
}
}   // namespace ns_BSTEventSource_ctor_ShowingDialogueSpeechChallengeAnim

// @f4 0x140a7c4e0  bscore/bstevent.h:126
namespace ns_BSTEventSource_BSTValueRequestEvent_ShowingVATSCritAnim_ctor {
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
struct LockedLists140A7C4E0 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140A7C4E0();
};

// Starts unlocked with empty lists.
LockedLists140A7C4E0::LockedLists140A7C4E0() : flag(false)
{
}
}   // namespace ns_BSTEventSource_BSTValueRequestEvent_ShowingVATSCritAnim_ctor

// @f4 0x140a7c550  bscore/bstevent.h:126
namespace ns_BSTEventSource_ShowingDialogueSpeechChallengeAnim_ctor {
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
struct LockedLists140A7C550 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140A7C550();
};

// Starts unlocked with empty lists.
LockedLists140A7C550::LockedLists140A7C550() : flag(false)
{
}
}   // namespace ns_BSTEventSource_ShowingDialogueSpeechChallengeAnim_ctor

// @f4 0x140a7c5c0  bscore/bstevent.h:126
namespace ns_BSTEventSource_ShowingVATSCritAnim_ctor {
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
struct LockedLists140A7C5C0 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140A7C5C0();
};

// Starts unlocked with empty lists.
LockedLists140A7C5C0::LockedLists140A7C5C0() : flag(false)
{
}
}   // namespace ns_BSTEventSource_ShowingVATSCritAnim_ctor

// @f4 0x140a7c650  bscore/BSTOptional.h:155
namespace ns_BSTOptional_HUDPerkVaultBoyData_ctor_HUDPerkVaultBoyModel {
extern "C" void BSFixedString_ctor_2(void* self, const void* other);

struct BSFixedString {
    void* pData;
    uint64_t unk08;
    uint8_t unk10;
    uint8_t unk11;
    uint8_t unk12;
    uint8_t pad13;
    uint32_t unk14;
    uint8_t unk18;
};

extern "C" BSFixedString* BSTOptional_HUDPerkVaultBoyData_ctor_HUDPerkVaultBoyModel(BSFixedString* self, const BSFixedString* arValue)
{
    self->unk18 = 0;
    BSFixedString_ctor_2(self, arValue);
    self->unk08 = arValue->unk08;
    self->unk10 = arValue->unk10;
    self->unk11 = arValue->unk11;
    self->unk12 = arValue->unk12;
    self->unk18 = 1;
    return self;
}
}   // namespace ns_BSTOptional_HUDPerkVaultBoyData_ctor_HUDPerkVaultBoyModel

// @f4 0x140a7c8d0  bscore/BSTValueEvent.h:133
namespace ns_BSTValueEvent_HUDPerkVaultBoyData_ctor {
extern "C" void BSFixedString_ctor_2(void* self, const void* other);

struct BSFixedString {
    void* pData;
    uint64_t unk08;
    uint8_t unk10;
    uint8_t unk11;
    uint8_t unk12;
    uint8_t pad13;
    uint32_t unk14;
    uint8_t unk18;
};

extern "C" BSFixedString* BSTValueEvent_HUDPerkVaultBoyData_ctor(BSFixedString* self, const BSFixedString* arEventValue)
{
    self->unk18 = 0;
    BSFixedString_ctor_2(self, arEventValue);
    self->unk08 = arEventValue->unk08;
    self->unk10 = arEventValue->unk10;
    self->unk11 = arEventValue->unk11;
    self->unk12 = arEventValue->unk12;
    self->unk18 = 1;
    return self;
}
}   // namespace ns_BSTValueEvent_HUDPerkVaultBoyData_ctor

// @f4 0x140a7c930  bscore/BSTValueEvent.h:192
namespace ns_BSTValueEventSink_ShowingDialogueSpeechChallengeAnim_ctor {
// Value event ShowingDialogueSpeechChallengeAnim.  src: RTTI
class ShowingDialogueSpeechChallengeAnim {
public:
    bool value;
};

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

extern GlobalEventSourceHolder* BSTSingletonSDMBase_pinstanceS_EventSource_ShowingDialogueSpeechChallengeAnim;
extern GlobalEventSourceHolder* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ShowingDialogueSpeechChallengeAnim;
extern char BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_ShowingDialogueSpeechChallengeAnim[];
extern char BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_ShowingDialogueSpeechChallengeAnim[];
extern char* BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer;

GlobalEventSourceHolder* BSTGlobalEvent_EventSource_ShowingDialogueSpeechChallengeAnim_ctor(void* buffer, void* manager);
GlobalEventSourceHolder* BSTGlobalEvent_EventSource_ctor_ShowingDialogueSpeechChallengeAnim(void* buffer, void* manager);
void BSTEventSource_ShowingDialogueSpeechChallengeAnim_RegisterSink(void* source, BSTEventSink<ShowingDialogueSpeechChallengeAnim>* sink);
void BSTEventSource_Notify_ShowingDialogueSpeechChallengeAnim(void* source, BSTValueRequestEvent<ShowingDialogueSpeechChallengeAnim>* event);

template <>
BSTValueEventSink<ShowingDialogueSpeechChallengeAnim>::BSTValueEventSink()
{
    GlobalEventSourceHolder* holder = BSTSingletonSDMBase_pinstanceS_EventSource_ShowingDialogueSpeechChallengeAnim;
    if (!holder) {
        holder = BSTGlobalEvent_EventSource_ShowingDialogueSpeechChallengeAnim_ctor(BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_ShowingDialogueSpeechChallengeAnim, BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer + 0x10);
        BSTSingletonSDMBase_pinstanceS_EventSource_ShowingDialogueSpeechChallengeAnim = holder;
    }
    BSTEventSource_ShowingDialogueSpeechChallengeAnim_RegisterSink(holder->source, this);

    BSTValueRequestEvent<ShowingDialogueSpeechChallengeAnim> request;
    request.sink = this;
    GlobalEventSourceHolder* requestHolder = BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ShowingDialogueSpeechChallengeAnim;
    if (!requestHolder) {
        requestHolder = BSTGlobalEvent_EventSource_ctor_ShowingDialogueSpeechChallengeAnim(BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_ShowingDialogueSpeechChallengeAnim, BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer + 0x10);
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ShowingDialogueSpeechChallengeAnim = requestHolder;
    }
    BSTEventSource_Notify_ShowingDialogueSpeechChallengeAnim(requestHolder->source, &request);
}
}   // namespace ns_BSTValueEventSink_ShowingDialogueSpeechChallengeAnim_ctor

// @f4 0x140a7c9e0  bscore/BSTValueEvent.h:192
namespace ns_BSTValueEventSink_ShowingPerkVaultBoyState_ctor {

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

extern GlobalEventSourceHolder* BSTSingletonSDMBase_pinstanceS_EventSource_ShowingPerkVaultBoyState;
extern GlobalEventSourceHolder* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ShowingPerkVaultBoyState;
extern char BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_ShowingPerkVaultBoyState[];
extern char BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_ShowingPerkVaultBoyState[];
extern char* BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer;

GlobalEventSourceHolder* BSTGlobalEvent_EventSource_ShowingPerkVaultBoyState_ctor(void* buffer, void* manager);
GlobalEventSourceHolder* BSTGlobalEvent_EventSource_ctor_ShowingPerkVaultBoyState(void* buffer, void* manager);
void BSTEventSource_ShowingPerkVaultBoyState_RegisterSink(void* source, BSTEventSink<ShowingPerkVaultBoyState>* sink);
void BSTEventSource_BSTValueRequestEvent_ShowingPerkVaultBoyState_Notify(void* source, BSTValueRequestEvent<ShowingPerkVaultBoyState>* event);

template <>
BSTValueEventSink<ShowingPerkVaultBoyState>::BSTValueEventSink()
{
    GlobalEventSourceHolder* holder = BSTSingletonSDMBase_pinstanceS_EventSource_ShowingPerkVaultBoyState;
    if (!holder) {
        holder = BSTGlobalEvent_EventSource_ShowingPerkVaultBoyState_ctor(BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_ShowingPerkVaultBoyState, BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer + 0x10);
        BSTSingletonSDMBase_pinstanceS_EventSource_ShowingPerkVaultBoyState = holder;
    }
    BSTEventSource_ShowingPerkVaultBoyState_RegisterSink(holder->source, this);

    BSTValueRequestEvent<ShowingPerkVaultBoyState> request;
    request.sink = this;
    GlobalEventSourceHolder* requestHolder = BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ShowingPerkVaultBoyState;
    if (!requestHolder) {
        requestHolder = BSTGlobalEvent_EventSource_ctor_ShowingPerkVaultBoyState(BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_ShowingPerkVaultBoyState, BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer + 0x10);
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ShowingPerkVaultBoyState = requestHolder;
    }
    BSTEventSource_BSTValueRequestEvent_ShowingPerkVaultBoyState_Notify(requestHolder->source, &request);
}
}   // namespace ns_BSTValueEventSink_ShowingPerkVaultBoyState_ctor

// @f4 0x140a7ca90  bscore/BSTValueEvent.h:192
namespace ns_BSTValueEventSink_ShowingVATSCritAnim_ctor {
// Value event ShowingVATSCritAnim.  src: RTTI
class ShowingVATSCritAnim {
public:
    bool value;
};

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

extern GlobalEventSourceHolder* BSTSingletonSDMBase_pinstanceS_EventSource_ShowingVATSCritAnim;
extern GlobalEventSourceHolder* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ShowingVATSCritAnim;
extern char BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_ShowingVATSCritAnim[];
extern char BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_ShowingVATSCritAnim[];
extern char* BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer;

GlobalEventSourceHolder* BSTGlobalEvent_EventSource_ShowingVATSCritAnim_ctor(void* buffer, void* manager);
GlobalEventSourceHolder* BSTGlobalEvent_EventSource_BSTValueRequestEvent_ShowingVATSCritAnim_ctor(void* buffer, void* manager);
void BSTEventSource_ShowingVATSCritAnim_RegisterSink(void* source, BSTEventSink<ShowingVATSCritAnim>* sink);
void BSTEventSource_BSTValueRequestEvent_ShowingVATSCritAnim_Notify(void* source, BSTValueRequestEvent<ShowingVATSCritAnim>* event);

template <>
BSTValueEventSink<ShowingVATSCritAnim>::BSTValueEventSink()
{
    GlobalEventSourceHolder* holder = BSTSingletonSDMBase_pinstanceS_EventSource_ShowingVATSCritAnim;
    if (!holder) {
        holder = BSTGlobalEvent_EventSource_ShowingVATSCritAnim_ctor(BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_ShowingVATSCritAnim, BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer + 0x10);
        BSTSingletonSDMBase_pinstanceS_EventSource_ShowingVATSCritAnim = holder;
    }
    BSTEventSource_ShowingVATSCritAnim_RegisterSink(holder->source, this);

    BSTValueRequestEvent<ShowingVATSCritAnim> request;
    request.sink = this;
    GlobalEventSourceHolder* requestHolder = BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ShowingVATSCritAnim;
    if (!requestHolder) {
        requestHolder = BSTGlobalEvent_EventSource_BSTValueRequestEvent_ShowingVATSCritAnim_ctor(BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_ShowingVATSCritAnim, BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer + 0x10);
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ShowingVATSCritAnim = requestHolder;
    }
    BSTEventSource_BSTValueRequestEvent_ShowingVATSCritAnim_Notify(requestHolder->source, &request);
}
}   // namespace ns_BSTValueEventSink_ShowingVATSCritAnim_ctor

// @f4 0x140a7cb40  bscore/BSTValueEvent.h:323
namespace ns_BSTValueEventSource_HUDPerkVaultBoySwfDisplayEvent_ctor {
extern "C" void* BSTValueEventSource_HUDPerkVaultBoySwfDisplayEvent_vftable[];
extern "C" uint8_t* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HUDPerkVaultBoySwfDisplayEvent;
extern "C" uint8_t* BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer;
extern "C" uint8_t BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_HUDPerkVaultBoySwfDisplayEvent[];
extern "C" uint8_t* BSTGlobalEvent_EventSource_ctor_HUDPerkVaultBoySwfDisplayEvent(void* guard, uint8_t* arg);
extern "C" void BSTEventSource_RegisterSink_HUDPerkVaultBoySwfDisplayEvent(void* mgrPlus10, void* self);
extern "C" void BSTValueEventSource_HUDPerkVaultBoySwfDisplayEvent_BroadcastEvent(void* self);

struct PadBase {
    uint8_t pad00[0x18];
    uint8_t flag;
    PadBase() { flag = 0; }
};

struct EventSink {
    void* vtbl;
    EventSink() { vtbl = BSTValueEventSource_HUDPerkVaultBoySwfDisplayEvent_vftable; }
};

struct EventSource : EventSink, PadBase {
    uint8_t pad_mid[0x7];
    LockFields lock;
    EventSource();
};

// Constructs the 7_BSTValueEventSource_VHUDPerkVaultBoySwfDisplay value event source and registers it with its manager.
// src: reasoned name
EventSource::EventSource()
{
    if (!BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HUDPerkVaultBoySwfDisplayEvent) {
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HUDPerkVaultBoySwfDisplayEvent = BSTGlobalEvent_EventSource_ctor_HUDPerkVaultBoySwfDisplayEvent(BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_HUDPerkVaultBoySwfDisplayEvent, BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer + 0x10);
    }
    BSTEventSource_RegisterSink_HUDPerkVaultBoySwfDisplayEvent(BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HUDPerkVaultBoySwfDisplayEvent + 0x10, this);
    BSTValueEventSource_HUDPerkVaultBoySwfDisplayEvent_BroadcastEvent(this);
}
}   // namespace ns_BSTValueEventSource_HUDPerkVaultBoySwfDisplayEvent_ctor

// @f4 0x140a7cf80  game/interface/hud/HUDEvents.h:213
namespace ns_HUDPerkVaultBoySwfDisplayEvent_ctor {
extern "C" void BSFixedString_ctor_2(void* self, const void* other);

struct BSFixedString {
    void* pData;
    uint64_t unk08;
    uint8_t unk10;
    uint8_t unk11;
    uint8_t unk12;
    uint8_t pad13;
    uint32_t unk14;
    uint8_t unk18;
};

extern "C" BSFixedString* HUDPerkVaultBoySwfDisplayEvent_ctor(BSFixedString* self, const BSFixedString* arValue)
{
    self->unk18 = 0;
    BSFixedString_ctor_2(self, arValue);
    self->unk08 = arValue->unk08;
    self->unk10 = arValue->unk10;
    self->unk11 = arValue->unk11;
    self->unk12 = arValue->unk12;
    self->unk18 = 1;
    return self;
}
}   // namespace ns_HUDPerkVaultBoySwfDisplayEvent_ctor

// @f4 0x140a7d000  bscore/BSTArray.inl:155
namespace ns_BSTArray_BSTEventSink_HUDPerkVaultBoyData_BSTArrayHeapAllocator_dtor {
struct BSTEventSinkHUDPerkVaultBoyData;  // BSTEventSink<HUDPerkVaultBoyData>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<HUDPerkVaultBoyData>*, BSTArrayHeapAllocator>
struct BSTEventSinkHUDPerkVaultBoyDataPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_BSTEventSink_HUDPerkVaultBoyData_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkHUDPerkVaultBoyDataPtrArray::BSTArray_BSTEventSink_HUDPerkVaultBoyData_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_BSTEventSink_HUDPerkVaultBoyData_BSTArrayHeapAllocator_dtor

// @f4 0x140a7d040  bscore/BSTArray.inl:155
namespace ns_BSTArray_dtor_BSTValueRequestEvent_ShowingDialogueSpeechChallengeAnim {
struct BSTEventSinkBSTValueRequestEventShowingDialogueSpeechChallengeAnim;  // BSTEventSink<BSTValueRequestEvent<ShowingDialogueSpeechChallengeAnim>>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<BSTValueRequestEvent<ShowingDialogueSpeechChallengeAnim>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventShowingDialogueSpeechChallengeAnimPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_BSTValueRequestEvent_ShowingDialogueSpeechChallengeAnim();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkBSTValueRequestEventShowingDialogueSpeechChallengeAnimPtrArray::BSTArray_dtor_BSTValueRequestEvent_ShowingDialogueSpeechChallengeAnim()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_dtor_BSTValueRequestEvent_ShowingDialogueSpeechChallengeAnim

// @f4 0x140a7d080  bscore/BSTArray.inl:155
namespace ns_BSTArray_dtor_ShowingVATSCritAnim {
struct BSTEventSinkBSTValueRequestEventShowingVATSCritAnim;  // BSTEventSink<BSTValueRequestEvent<ShowingVATSCritAnim>>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<BSTValueRequestEvent<ShowingVATSCritAnim>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventShowingVATSCritAnimPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_ShowingVATSCritAnim();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkBSTValueRequestEventShowingVATSCritAnimPtrArray::BSTArray_dtor_ShowingVATSCritAnim()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_dtor_ShowingVATSCritAnim

// @f4 0x140a7d0c0  bscore/BSTArray.inl:155
namespace ns_BSTArray_dtor_BSTEventSink_ShowingDialogueSpeechChallengeAnim {
struct BSTEventSinkShowingDialogueSpeechChallengeAnim;  // BSTEventSink<ShowingDialogueSpeechChallengeAnim>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<ShowingDialogueSpeechChallengeAnim>*, BSTArrayHeapAllocator>
struct BSTEventSinkShowingDialogueSpeechChallengeAnimPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_BSTEventSink_ShowingDialogueSpeechChallengeAnim();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkShowingDialogueSpeechChallengeAnimPtrArray::BSTArray_dtor_BSTEventSink_ShowingDialogueSpeechChallengeAnim()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_dtor_BSTEventSink_ShowingDialogueSpeechChallengeAnim

// @f4 0x140a7d100  bscore/BSTArray.inl:155
namespace ns_BSTArray_BSTEventSink_ShowingVATSCritAnim_BSTArrayHeapAllocator_dtor {
struct BSTEventSinkShowingVATSCritAnim;  // BSTEventSink<ShowingVATSCritAnim>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<ShowingVATSCritAnim>*, BSTArrayHeapAllocator>
struct BSTEventSinkShowingVATSCritAnimPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_BSTEventSink_ShowingVATSCritAnim_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkShowingVATSCritAnimPtrArray::BSTArray_BSTEventSink_ShowingVATSCritAnim_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_BSTEventSink_ShowingVATSCritAnim_BSTArrayHeapAllocator_dtor

// @f4 0x140a7d210
namespace ns_BSTEventSource_HUDPerkVaultBoyData_dtor {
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
void BSTEventSource_HUDPerkVaultBoyData_dtor(Object* object) {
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
}   // namespace ns_BSTEventSource_HUDPerkVaultBoyData_dtor

// @f4 0x140a7d2b0
namespace ns_BSTEventSource_dtor_ShowingDialogueSpeechChallengeAnim {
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
void BSTEventSource_dtor_ShowingDialogueSpeechChallengeAnim(Object* object) {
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
}   // namespace ns_BSTEventSource_dtor_ShowingDialogueSpeechChallengeAnim

// @f4 0x140a7d350
namespace ns_BSTEventSource_BSTValueRequestEvent_ShowingVATSCritAnim_dtor {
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
void BSTEventSource_BSTValueRequestEvent_ShowingVATSCritAnim_dtor(Object* object) {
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
}   // namespace ns_BSTEventSource_BSTValueRequestEvent_ShowingVATSCritAnim_dtor

// @f4 0x140a7d3f0
namespace ns_BSTEventSource_ShowingDialogueSpeechChallengeAnim_dtor {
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
void BSTEventSource_ShowingDialogueSpeechChallengeAnim_dtor(Object* object) {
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
}   // namespace ns_BSTEventSource_ShowingDialogueSpeechChallengeAnim_dtor

// @f4 0x140a7d490
namespace ns_BSTEventSource_ShowingVATSCritAnim_dtor {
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
void BSTEventSource_ShowingVATSCritAnim_dtor(Object* object) {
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
}   // namespace ns_BSTEventSource_ShowingVATSCritAnim_dtor

// @f4 0x140a7d530  bscore/BSTObjectArena.h:149
namespace ns_BSTObjectArena_HUDPerkVaultBoyData_BSTObjectArenaHeapAlloc_32_dtor {
struct BSFixedString {
    const char* data;
    ~BSFixedString();
};
struct QueueElem {
    BSFixedString name;
    uint64_t payload[2];
};

struct QueuePage {
    QueueElem items[32];
    QueuePage* next;
};

struct PagedQueue {
    QueuePage* headPage;
    QueuePage** tailNextPtr;
    QueuePage* tailPage;
    QueuePage* freePages;
    QueueElem* writePtr;
    QueueElem* readPtr;
    uint32_t count;

    void ReleaseHeadPage(bool freeMem);
};

extern void BSTObjectArenaHeapAlloc_Deallocate(PagedQueue* queue, QueuePage* page);

inline void PagedQueue::ReleaseHeadPage(bool freeMem) {
    QueuePage* next = headPage->next;
    if (headPage == tailPage) {
        writePtr = 0;
        readPtr = 0;
        tailNextPtr = &headPage;
        tailPage = 0;
    } else {
        readPtr = next->items;
    }
    if (freeMem) {
        BSTObjectArenaHeapAlloc_Deallocate(this, headPage);
    } else {
        headPage->next = freePages;
        freePages = headPage;
    }
    headPage = next;
}

// src: reasoned name (destroy BSFixedString-keyed paged queue entries and release all pages)
void DestroyPagedQueue(PagedQueue* q) {
    while (q->count != 0) {
        q->readPtr->~QueueElem();
        ++q->readPtr;
        if (q->readPtr >= q->headPage->items + 32) {
            q->ReleaseHeadPage(true);
        }
        --q->count;
    }
    while (q->headPage != 0) {
        q->ReleaseHeadPage(true);
    }
    q->tailPage = 0;
    q->writePtr = 0;
    q->readPtr = 0;
    q->tailNextPtr = &q->headPage;
    while (q->freePages != 0) {
        QueuePage* next = q->freePages->next;
        BSTObjectArenaHeapAlloc_Deallocate(q, q->freePages);
        q->freePages = next;
    }
}
}   // namespace ns_BSTObjectArena_HUDPerkVaultBoyData_BSTObjectArenaHeapAlloc_32_dtor

// @f4 0x140a7d720
namespace ns_BSTValueEvent_HUDPerkVaultBoyData_dtor {
class NiAVObject {
public:
    uint8_t pad0[0x18];
    uint8_t unk18;
};

void BSFixedString_dtor(NiAVObject* object);

void BSTValueEvent_HUDPerkVaultBoyData_dtor(NiAVObject* apArg1)
{
    if (apArg1->unk18 != 0) {
        BSFixedString_dtor(apArg1);
        apArg1->unk18 = 0;
    }
}
}   // namespace ns_BSTValueEvent_HUDPerkVaultBoyData_dtor

// @f4 0x140a7d740  bscore/BSTValueEvent.h:201
namespace ns_BSTValueEventSink_ShowingDialogueSpeechChallengeAnim_dtor {
// BSTValueEventSink<ShowingDialogueSpeechChallengeAnim>: an event sink that keeps the last value it was sent.  src: RTTI
struct BSTValueEventSink_ShowingDialogueSpeechChallengeAnim {
    const void* const* vtable;
    bool value;
    bool hasValue;
};

// vtables of BSTValueEventSink<ShowingDialogueSpeechChallengeAnim> and of its base BSTEventSink<ShowingDialogueSpeechChallengeAnim> (src: RTTI)
extern const void* const BSTValueEventSink_ShowingDialogueSpeechChallengeAnim_vftable[];
extern const void* const BSTEventSink_ShowingDialogueSpeechChallengeAnim_vftable[];
// the value event source this sink registers with (null once it is gone); its BSTEventSource lives at +0x10
extern char* BSTSingletonSDMBase_pinstanceS_EventSource_ShowingDialogueSpeechChallengeAnim;
// BSTEventSource<ShowingDialogueSpeechChallengeAnim>::UnregisterSink
void BSTEventSource_ShowingDialogueSpeechChallengeAnim_UnregisterSink(void* source, void* sink);

// src: RTTI: destructor of BSTValueEventSink<ShowingDialogueSpeechChallengeAnim> (unregisters itself, drops the cached value)
void DestroyBSTValueEventSink_ShowingDialogueSpeechChallengeAnim(BSTValueEventSink_ShowingDialogueSpeechChallengeAnim* sink)
{
    sink->vtable = BSTValueEventSink_ShowingDialogueSpeechChallengeAnim_vftable;
    if (BSTSingletonSDMBase_pinstanceS_EventSource_ShowingDialogueSpeechChallengeAnim) {
        BSTEventSource_ShowingDialogueSpeechChallengeAnim_UnregisterSink(BSTSingletonSDMBase_pinstanceS_EventSource_ShowingDialogueSpeechChallengeAnim + 0x10, sink);
    }
    bool& has = sink->hasValue;
    if (has) {
        has = false;
    }
    sink->vtable = BSTEventSink_ShowingDialogueSpeechChallengeAnim_vftable;
}
}   // namespace ns_BSTValueEventSink_ShowingDialogueSpeechChallengeAnim_dtor

// @f4 0x140a7d790  bscore/BSTValueEvent.h:201
namespace ns_BSTValueEventSink_ShowingPerkVaultBoyState_dtor {
// BSTValueEventSink<ShowingPerkVaultBoyState>: an event sink that keeps the last value it was sent.  src: RTTI
struct BSTValueEventSink_ShowingPerkVaultBoyState {
    const void* const* vtable;
    bool value;
    bool hasValue;
};

// vtables of BSTValueEventSink<ShowingPerkVaultBoyState> and of its base BSTEventSink<ShowingPerkVaultBoyState> (src: RTTI)
extern const void* const BSTValueEventSink_ShowingPerkVaultBoyState_vftable[];
extern const void* const BSTEventSink_ShowingPerkVaultBoyState_vftable[];
// the value event source this sink registers with (null once it is gone); its BSTEventSource lives at +0x10
extern char* BSTSingletonSDMBase_pinstanceS_EventSource_ShowingPerkVaultBoyState;
// BSTEventSource<ShowingPerkVaultBoyState>::UnregisterSink
void BSTEventSource_ShowingPerkVaultBoyState_UnregisterSink(void* source, void* sink);

// src: RTTI: destructor of BSTValueEventSink<ShowingPerkVaultBoyState> (unregisters itself, drops the cached value)
void DestroyBSTValueEventSink_ShowingPerkVaultBoyState(BSTValueEventSink_ShowingPerkVaultBoyState* sink)
{
    sink->vtable = BSTValueEventSink_ShowingPerkVaultBoyState_vftable;
    if (BSTSingletonSDMBase_pinstanceS_EventSource_ShowingPerkVaultBoyState) {
        BSTEventSource_ShowingPerkVaultBoyState_UnregisterSink(BSTSingletonSDMBase_pinstanceS_EventSource_ShowingPerkVaultBoyState + 0x10, sink);
    }
    bool& has = sink->hasValue;
    if (has) {
        has = false;
    }
    sink->vtable = BSTEventSink_ShowingPerkVaultBoyState_vftable;
}
}   // namespace ns_BSTValueEventSink_ShowingPerkVaultBoyState_dtor

// @f4 0x140a7d7e0  bscore/BSTValueEvent.h:201
namespace ns_BSTValueEventSink_ShowingVATSCritAnim_dtor {
// BSTValueEventSink<ShowingVATSCritAnim>: an event sink that keeps the last value it was sent.  src: RTTI
struct BSTValueEventSink_ShowingVATSCritAnim {
    const void* const* vtable;
    bool value;
    bool hasValue;
};

// vtables of BSTValueEventSink<ShowingVATSCritAnim> and of its base BSTEventSink<ShowingVATSCritAnim> (src: RTTI)
extern const void* const BSTValueEventSink_ShowingVATSCritAnim_vftable[];
extern const void* const BSTEventSink_ShowingVATSCritAnim_vftable[];
// the value event source this sink registers with (null once it is gone); its BSTEventSource lives at +0x10
extern char* BSTSingletonSDMBase_pinstanceS_EventSource_ShowingVATSCritAnim;
// BSTEventSource<ShowingVATSCritAnim>::UnregisterSink
void BSTEventSource_ShowingVATSCritAnim_UnregisterSink(void* source, void* sink);

// src: RTTI: destructor of BSTValueEventSink<ShowingVATSCritAnim> (unregisters itself, drops the cached value)
void DestroyBSTValueEventSink_ShowingVATSCritAnim(BSTValueEventSink_ShowingVATSCritAnim* sink)
{
    sink->vtable = BSTValueEventSink_ShowingVATSCritAnim_vftable;
    if (BSTSingletonSDMBase_pinstanceS_EventSource_ShowingVATSCritAnim) {
        BSTEventSource_ShowingVATSCritAnim_UnregisterSink(BSTSingletonSDMBase_pinstanceS_EventSource_ShowingVATSCritAnim + 0x10, sink);
    }
    bool& has = sink->hasValue;
    if (has) {
        has = false;
    }
    sink->vtable = BSTEventSink_ShowingVATSCritAnim_vftable;
}
}   // namespace ns_BSTValueEventSink_ShowingVATSCritAnim_dtor

// @f4 0x140a7d890
extern const void* BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable[];
extern void* BSTSingletonSDMBase_pinstanceS_HUDPerkVaultBoyData;
extern void BSTEventSource_HUDPerkVaultBoyData_dtor(void* state);

// src: RTTI BSTEventSink<BSTGlobalEvent::KillSDMEvent>; reasoned singleton cleanup name.
void DestroySingletonShutdownSinkState(void* object)
{
    BSTEventSource_HUDPerkVaultBoyData_dtor(static_cast<char*>(object) + 0x10);
    *static_cast<const void**>(object) = BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable;
    BSTSingletonSDMBase_pinstanceS_HUDPerkVaultBoyData = 0;
}

// @f4 0x140a7d8c0
namespace ns_BSTGlobalEvent_EventSource_dtor_ShowingDialogueSpeechChallengeAnim {
void BSTEventSource_dtor_ShowingDialogueSpeechChallengeAnim(void* member);
extern const char BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable[];
extern void* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ShowingDialogueSpeechChallengeAnim;

void BSTGlobalEvent_EventSource_dtor_ShowingDialogueSpeechChallengeAnim(RegisteredObject* self)
{
    BSTEventSource_dtor_ShowingDialogueSpeechChallengeAnim(&self->cleanupMember);
    self->dispatch = BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable;
    BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ShowingDialogueSpeechChallengeAnim = nullptr;
}
}   // namespace ns_BSTGlobalEvent_EventSource_dtor_ShowingDialogueSpeechChallengeAnim

// @f4 0x140a7d8f0
namespace ns_BSTGlobalEvent_EventSource_BSTValueRequestEvent_ShowingVATSCritAnim_dtor {
// vftable of BSTEventSink<BSTGlobalEvent::KillSDMEvent>.  src: RTTI
extern const void* const BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable[];
// The event source's singleton pointer.
extern void* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ShowingVATSCritAnim;

struct LocalEventSource {
    const void* const* vftable;  // 00
    char pad08[8];
    char source[0x50];           // 10

    void BSTGlobalEvent_EventSource_BSTValueRequestEvent_ShowingVATSCritAnim_dtor();
};
// BSTEventSource destructor.
void BSTEventSource_BSTValueRequestEvent_ShowingVATSCritAnim_dtor(void* source);

// BSTGlobalEvent::EventSource<...> destructor: destroy the source, become a KillSDMEvent sink, clear the singleton.
void LocalEventSource::BSTGlobalEvent_EventSource_BSTValueRequestEvent_ShowingVATSCritAnim_dtor()
{
    BSTEventSource_BSTValueRequestEvent_ShowingVATSCritAnim_dtor(source);
    vftable = BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable;
    BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ShowingVATSCritAnim = NULL;
}
}   // namespace ns_BSTGlobalEvent_EventSource_BSTValueRequestEvent_ShowingVATSCritAnim_dtor

// @f4 0x140a7d920
namespace ns_BSTGlobalEvent_EventSource_ShowingDialogueSpeechChallengeAnim_dtor {
// vftable of BSTEventSink<BSTGlobalEvent::KillSDMEvent>.  src: RTTI
extern const void* const BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable[];
// The event source's singleton pointer.
extern void* BSTSingletonSDMBase_pinstanceS_EventSource_ShowingDialogueSpeechChallengeAnim;

struct LocalEventSource {
    const void* const* vftable;  // 00
    char pad08[8];
    char source[0x50];           // 10

    void BSTGlobalEvent_EventSource_ShowingDialogueSpeechChallengeAnim_dtor();
};
// BSTEventSource destructor.
void BSTEventSource_ShowingDialogueSpeechChallengeAnim_dtor(void* source);

// BSTGlobalEvent::EventSource<...> destructor: destroy the source, become a KillSDMEvent sink, clear the singleton.
void LocalEventSource::BSTGlobalEvent_EventSource_ShowingDialogueSpeechChallengeAnim_dtor()
{
    BSTEventSource_ShowingDialogueSpeechChallengeAnim_dtor(source);
    vftable = BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable;
    BSTSingletonSDMBase_pinstanceS_EventSource_ShowingDialogueSpeechChallengeAnim = NULL;
}
}   // namespace ns_BSTGlobalEvent_EventSource_ShowingDialogueSpeechChallengeAnim_dtor

// @f4 0x140a7d950
namespace ns_BSTGlobalEvent_EventSource_ShowingVATSCritAnim_dtor {
void BSTEventSource_ShowingVATSCritAnim_dtor(void* member);
extern const char BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable[];
extern void* BSTSingletonSDMBase_pinstanceS_EventSource_ShowingVATSCritAnim;

void BSTGlobalEvent_EventSource_ShowingVATSCritAnim_dtor(RegisteredObject* self)
{
    BSTEventSource_ShowingVATSCritAnim_dtor(&self->cleanupMember);
    self->dispatch = BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable;
    BSTSingletonSDMBase_pinstanceS_EventSource_ShowingVATSCritAnim = nullptr;
}
}   // namespace ns_BSTGlobalEvent_EventSource_ShowingVATSCritAnim_dtor

// @f4 0x140a7d9b0
namespace ns_HUDPerkVaultBoySwfDisplayEvent_dtor {
class NiAVObject {
public:
    uint8_t pad0[0x18];
    uint8_t unk18;
};

void BSFixedString_dtor(NiAVObject* object);

void HUDPerkVaultBoySwfDisplayEvent_dtor(NiAVObject* apArg1)
{
    if (apArg1->unk18 != 0) {
        BSFixedString_dtor(apArg1);
        apArg1->unk18 = 0;
    }
}
}   // namespace ns_HUDPerkVaultBoySwfDisplayEvent_dtor

// @f4 0x140a7db30
namespace ns_BSTEventSink_HUDPerkVaultBoyData_scalar_deleting_dtor {
// The game's heap: a lazily initialised singleton (state 2 = ready).
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

struct HUDPerkVaultBoyData;

// src: RTTI (BSTEventSink<HUDPerkVaultBoyData>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}

	void* BSTEventSink_HUDPerkVaultBoyData_scalar_deleting_dtor(unsigned int flags);
};

template <>
void* BSTEventSink<HUDPerkVaultBoyData>::BSTEventSink_HUDPerkVaultBoyData_scalar_deleting_dtor(unsigned int flags)
{
	this->BSTEventSink::~BSTEventSink();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_BSTEventSink_HUDPerkVaultBoyData_scalar_deleting_dtor

// @f4 0x140a7db80
namespace ns_BSTEventSink_scalar_deleting_dtor_HUDPerkVaultBoySwfDisplayEvent {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t BSTEventSink_BSTValueRequestEvent_HUDPerkVaultBoySwfDisplayEvent_vftable[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* BSTEventSink_scalar_deleting_dtor_HUDPerkVaultBoySwfDisplayEvent(void** self, uint32_t flags) {
    *self = BSTEventSink_BSTValueRequestEvent_HUDPerkVaultBoySwfDisplayEvent_vftable;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_BSTEventSink_scalar_deleting_dtor_HUDPerkVaultBoySwfDisplayEvent

// @f4 0x140a7dbd0
namespace ns_BSTEventSink_ShowingDialogueSpeechChallengeAnim_scalar_deleting_dtor {
// The game's heap: a lazily initialised singleton (state 2 = ready).
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

class ShowingDialogueSpeechChallengeAnim;

// src: RTTI (BSTEventSink<ShowingDialogueSpeechChallengeAnim>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}

	void* BSTEventSink_ShowingDialogueSpeechChallengeAnim_scalar_deleting_dtor(unsigned int flags);
};

template <>
void* BSTEventSink<ShowingDialogueSpeechChallengeAnim>::BSTEventSink_ShowingDialogueSpeechChallengeAnim_scalar_deleting_dtor(unsigned int flags)
{
	this->BSTEventSink::~BSTEventSink();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_BSTEventSink_ShowingDialogueSpeechChallengeAnim_scalar_deleting_dtor

// @f4 0x140a7dc20
namespace ns_BSTEventSink_ShowingPerkVaultBoyState_scalar_deleting_dtor {
// The game's heap: a lazily initialised singleton (state 2 = ready).
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);


// src: RTTI (BSTEventSink<ShowingPerkVaultBoyState>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}

	void* BSTEventSink_ShowingPerkVaultBoyState_scalar_deleting_dtor(unsigned int flags);
};

template <>
void* BSTEventSink<ShowingPerkVaultBoyState>::BSTEventSink_ShowingPerkVaultBoyState_scalar_deleting_dtor(unsigned int flags)
{
	this->BSTEventSink::~BSTEventSink();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_BSTEventSink_ShowingPerkVaultBoyState_scalar_deleting_dtor

// @f4 0x140a7dc70
namespace ns_BSTEventSink_ShowingVATSCritAnim_scalar_deleting_dtor {
// The game's heap: a lazily initialised singleton (state 2 = ready).
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

class ShowingVATSCritAnim;

// src: RTTI (BSTEventSink<ShowingVATSCritAnim>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}

	void* BSTEventSink_ShowingVATSCritAnim_scalar_deleting_dtor(unsigned int flags);
};

template <>
void* BSTEventSink<ShowingVATSCritAnim>::BSTEventSink_ShowingVATSCritAnim_scalar_deleting_dtor(unsigned int flags)
{
	this->BSTEventSink::~BSTEventSink();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_BSTEventSink_ShowingVATSCritAnim_scalar_deleting_dtor

// @f4 0x140a7dcc0
namespace ns_BSTValueEventSink_scalar_deleting_dtor_ShowingDialogueSpeechChallengeAnim {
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

// src: RTTI (ShowingDialogueSpeechChallengeAnim): the event; its value is one byte.
class ShowingDialogueSpeechChallengeAnim {
public:
    uint8_t value;
};

extern BSTValueEventSourceSingleton<ShowingDialogueSpeechChallengeAnim>* BSTSingletonSDMBase_pinstanceS_EventSource_ShowingDialogueSpeechChallengeAnim;  // the event's value source

void BSTEventSource_ShowingDialogueSpeechChallengeAnim_UnregisterSink(void* eventSource, void* sink) throw();  // removes the sink from the event source

// Takes the sink off the value source and forgets the value it holds.
template <>
inline BSTValueEventSink<ShowingDialogueSpeechChallengeAnim>::~BSTValueEventSink()
{
    if (BSTSingletonSDMBase_pinstanceS_EventSource_ShowingDialogueSpeechChallengeAnim) {
        BSTEventSource_ShowingDialogueSpeechChallengeAnim_UnregisterSink(BSTSingletonSDMBase_pinstanceS_EventSource_ShowingDialogueSpeechChallengeAnim->eventSource, this);
    }
    if (hasValue) {
        hasValue = false;
    }
}

// src: RTTI (slot 0 of BSTValueEventSink<ShowingDialogueSpeechChallengeAnim>'s vtable: its scalar deleting destructor, written out).
// Destroys the sink and returns its memory to the engine heap when bit 0 of flags is set.
BSTValueEventSink<ShowingDialogueSpeechChallengeAnim>* BSTValueEventSink_scalar_deleting_dtor_ShowingDialogueSpeechChallengeAnim(BSTValueEventSink<ShowingDialogueSpeechChallengeAnim>* sink, uint32_t flags)
{
    sink->BSTValueEventSink<ShowingDialogueSpeechChallengeAnim>::~BSTValueEventSink();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(sink, false);
    }
    return sink;
}
}   // namespace ns_BSTValueEventSink_scalar_deleting_dtor_ShowingDialogueSpeechChallengeAnim

// @f4 0x140a7dd50
namespace ns_BSTValueEventSink_ShowingPerkVaultBoyState_scalar_deleting_dtor {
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

extern BSTValueEventSourceSingleton<ShowingPerkVaultBoyState>* BSTSingletonSDMBase_pinstanceS_EventSource_ShowingPerkVaultBoyState;  // the event's value source

void BSTEventSource_ShowingPerkVaultBoyState_UnregisterSink(void* eventSource, void* sink) throw();  // removes the sink from the event source

// Takes the sink off the value source and forgets the value it holds.
template <>
inline BSTValueEventSink<ShowingPerkVaultBoyState>::~BSTValueEventSink()
{
    if (BSTSingletonSDMBase_pinstanceS_EventSource_ShowingPerkVaultBoyState) {
        BSTEventSource_ShowingPerkVaultBoyState_UnregisterSink(BSTSingletonSDMBase_pinstanceS_EventSource_ShowingPerkVaultBoyState->eventSource, this);
    }
    if (hasValue) {
        hasValue = false;
    }
}

// src: RTTI (slot 0 of BSTValueEventSink<ShowingPerkVaultBoyState>'s vtable: its scalar deleting destructor, written out).
// Destroys the sink and returns its memory to the engine heap when bit 0 of flags is set.
BSTValueEventSink<ShowingPerkVaultBoyState>* BSTValueEventSink_ShowingPerkVaultBoyState_scalar_deleting_dtor(BSTValueEventSink<ShowingPerkVaultBoyState>* sink, uint32_t flags)
{
    sink->BSTValueEventSink<ShowingPerkVaultBoyState>::~BSTValueEventSink();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(sink, false);
    }
    return sink;
}
}   // namespace ns_BSTValueEventSink_ShowingPerkVaultBoyState_scalar_deleting_dtor

// @f4 0x140a7dde0
namespace ns_BSTValueEventSink_ShowingVATSCritAnim_scalar_deleting_dtor {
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

// src: RTTI (ShowingVATSCritAnim): the event; its value is one byte.
class ShowingVATSCritAnim {
public:
    uint8_t value;
};

extern BSTValueEventSourceSingleton<ShowingVATSCritAnim>* BSTSingletonSDMBase_pinstanceS_EventSource_ShowingVATSCritAnim;  // the event's value source

void BSTEventSource_ShowingVATSCritAnim_UnregisterSink(void* eventSource, void* sink) throw();  // removes the sink from the event source

// Takes the sink off the value source and forgets the value it holds.
template <>
inline BSTValueEventSink<ShowingVATSCritAnim>::~BSTValueEventSink()
{
    if (BSTSingletonSDMBase_pinstanceS_EventSource_ShowingVATSCritAnim) {
        BSTEventSource_ShowingVATSCritAnim_UnregisterSink(BSTSingletonSDMBase_pinstanceS_EventSource_ShowingVATSCritAnim->eventSource, this);
    }
    if (hasValue) {
        hasValue = false;
    }
}

// src: RTTI (slot 0 of BSTValueEventSink<ShowingVATSCritAnim>'s vtable: its scalar deleting destructor, written out).
// Destroys the sink and returns its memory to the engine heap when bit 0 of flags is set.
BSTValueEventSink<ShowingVATSCritAnim>* BSTValueEventSink_ShowingVATSCritAnim_scalar_deleting_dtor(BSTValueEventSink<ShowingVATSCritAnim>* sink, uint32_t flags)
{
    sink->BSTValueEventSink<ShowingVATSCritAnim>::~BSTValueEventSink();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(sink, false);
    }
    return sink;
}
}   // namespace ns_BSTValueEventSink_ShowingVATSCritAnim_scalar_deleting_dtor

// @f4 0x140a7df20
namespace ns_BSTGlobalEvent_EventSource_HUDPerkVaultBoyData_scalar_deleting_dtor {
extern void* BSTSingletonSDMBase_pinstanceS_HUDPerkVaultBoyData;
extern const void* const BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable[];
void BSTEventSource_HUDPerkVaultBoyData_dtor(void* object);
extern unsigned char MemoryManager_Instance_cbuffer[];
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* allocator, int* initializationState);
void MemoryManager_Deallocate(void* allocator, void* storage, bool aligned);

// src: RTTI EventSourceOfHUDPerkVaultBoyData; REASONED destroys the object and conditionally releases its storage.
void* DeleteEventSourceOfHUDPerkVaultBoyData(void* object, uint32_t flags) {
    BSTEventSource_HUDPerkVaultBoyData_dtor(static_cast<unsigned char*>(object) + 0x10);
    *static_cast<const void* const**>(object) = BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable;
    BSTSingletonSDMBase_pinstanceS_HUDPerkVaultBoyData = nullptr;
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_BSTGlobalEvent_EventSource_HUDPerkVaultBoyData_scalar_deleting_dtor

// @f4 0x140a7df90
namespace ns_BSTGlobalEvent_EventSource_scalar_deleting_dtor_BSTValueRequestEvent_ShowingDialogueSpeechChallengeAnim {
extern void* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ShowingDialogueSpeechChallengeAnim;
extern const void* const BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable[];
void BSTEventSource_dtor_ShowingDialogueSpeechChallengeAnim(void* object);
extern unsigned char MemoryManager_Instance_cbuffer[];
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* allocator, int* initializationState);
void MemoryManager_Deallocate(void* allocator, void* storage, bool aligned);

// src: RTTI BSTGlobalEventEventSourceBSTValueRequestEventShowingDialogueSpeechChallengeAnim; REASONED destroys the object and conditionally releases its storage.
void* DeleteBSTGlobalEventEventSourceBSTValueRequestEventShowingDialogueSpeechChallengeAnim(void* object, uint32_t flags) {
    BSTEventSource_dtor_ShowingDialogueSpeechChallengeAnim(static_cast<unsigned char*>(object) + 0x10);
    *static_cast<const void* const**>(object) = BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable;
    BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ShowingDialogueSpeechChallengeAnim = nullptr;
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_BSTGlobalEvent_EventSource_scalar_deleting_dtor_BSTValueRequestEvent_ShowingDialogueSpeechChallengeAnim

// @f4 0x140a7e000
namespace ns_BSTGlobalEvent_EventSource_scalar_deleting_dtor_ShowingVATSCritAnim {
extern void* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ShowingVATSCritAnim;
extern const void* const BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable[];
void BSTEventSource_BSTValueRequestEvent_ShowingVATSCritAnim_dtor(void* object);
extern unsigned char MemoryManager_Instance_cbuffer[];
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* allocator, int* initializationState);
void MemoryManager_Deallocate(void* allocator, void* storage, bool aligned);

// src: RTTI BSTGlobalEventEventSourceBSTValueRequestEventShowingVATSCritAnim; REASONED destroys the object and conditionally releases its storage.
void* DeleteBSTGlobalEventEventSourceBSTValueRequestEventShowingVATSCritAnim(void* object, uint32_t flags) {
    BSTEventSource_BSTValueRequestEvent_ShowingVATSCritAnim_dtor(static_cast<unsigned char*>(object) + 0x10);
    *static_cast<const void* const**>(object) = BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable;
    BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ShowingVATSCritAnim = nullptr;
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_BSTGlobalEvent_EventSource_scalar_deleting_dtor_ShowingVATSCritAnim

// @f4 0x140a7e070
namespace ns_BSTGlobalEvent_EventSource_scalar_deleting_dtor_ShowingDialogueSpeechChallengeAnim {
extern void* BSTSingletonSDMBase_pinstanceS_EventSource_ShowingDialogueSpeechChallengeAnim;
extern const void* const BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable[];
void BSTEventSource_ShowingDialogueSpeechChallengeAnim_dtor(void* object);
extern unsigned char MemoryManager_Instance_cbuffer[];
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* allocator, int* initializationState);
void MemoryManager_Deallocate(void* allocator, void* storage, bool aligned);

// src: RTTI EventSourceOfShowingDialogueSpeechChallengeAnim; REASONED destroys the object and conditionally releases its storage.
void* DeleteEventSourceOfShowingDialogueSpeechChallengeAnim(void* object, uint32_t flags) {
    BSTEventSource_ShowingDialogueSpeechChallengeAnim_dtor(static_cast<unsigned char*>(object) + 0x10);
    *static_cast<const void* const**>(object) = BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable;
    BSTSingletonSDMBase_pinstanceS_EventSource_ShowingDialogueSpeechChallengeAnim = nullptr;
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_BSTGlobalEvent_EventSource_scalar_deleting_dtor_ShowingDialogueSpeechChallengeAnim

// @f4 0x140a7e0e0
namespace ns_BSTGlobalEvent_EventSource_ShowingVATSCritAnim_scalar_deleting_dtor {
// vftable of BSTEventSink<BSTGlobalEvent::KillSDMEvent>.  src: RTTI
extern const void* const BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable[];

// The global heap and its singleton state (2 = initialised).
extern char MemoryManager_Instance_cbuffer[];
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* heap, int* state);
void MemoryManager_Deallocate(void* heap, void* block, bool aligned);

// The event source's singleton pointer.
extern void* BSTSingletonSDMBase_pinstanceS_EventSource_ShowingVATSCritAnim;

struct LocalEventSource {
    const void* const* vftable;  // 00
    char pad08[8];
    char source[0x50];           // 10 (BSTEventSource)

    LocalEventSource* BSTGlobalEvent_EventSource_ShowingVATSCritAnim_scalar_deleting_dtor(uint32_t flags);
};
// BSTEventSource destructor.
void BSTEventSource_ShowingVATSCritAnim_dtor(void* source);

// src: RTTI - BSTGlobalEvent::EventSource<BSTValueRequestEvent<ExperienceMeterDisplayEvent> >, virtual function
// slot 0: scalar deleting destructor; clears the singleton.
LocalEventSource* LocalEventSource::BSTGlobalEvent_EventSource_ShowingVATSCritAnim_scalar_deleting_dtor(uint32_t flags)
{
    BSTEventSource_ShowingVATSCritAnim_dtor(source);
    vftable = BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable;
    BSTSingletonSDMBase_pinstanceS_EventSource_ShowingVATSCritAnim = NULL;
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
}   // namespace ns_BSTGlobalEvent_EventSource_ShowingVATSCritAnim_scalar_deleting_dtor

// @f4 0x140a7e150
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void HUDPerkVaultBoyModel_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* HUDPerkVaultBoyModel_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    HUDPerkVaultBoyModel_dtor(apArg1, apArg2);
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

// @f4 0x140a7e1b0  bscore/BSTArray.inl:584
namespace ns_BSTArray_BSTEventSink_HUDPerkVaultBoyData_BSTArrayHeapAllocator_Add {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t BSTArray_BSTEventSink_HUDPerkVaultBoyData_BSTArrayHeapAllocator_Add(PointerArray* array, void* const& aValue) {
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
}   // namespace ns_BSTArray_BSTEventSink_HUDPerkVaultBoyData_BSTArrayHeapAllocator_Add

// @f4 0x140a7e210  bscore/BSTArray.inl:584
namespace ns_BSTArray_Add_BSTValueRequestEvent_ShowingDialogueSpeechChallengeAnim {
struct ArrayItem;

// A BSTArray of 8-byte items on the heap allocator.
struct ItemPointerArray : BSTArrayHeapAllocator, BSTArrayBase
{
    uint32_t BSTArray_Add_BSTValueRequestEvent_ShowingDialogueSpeechChallengeAnim(ArrayItem* const& item);
};

// Appends a copy of item to the end of the array and returns its index (0xFFFFFFFF when it could not grow).
uint32_t ItemPointerArray::BSTArray_Add_BSTValueRequestEvent_ShowingDialogueSpeechChallengeAnim(ArrayItem* const& aValue)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    uint32_t index = AddUninitialized(functor, capacity, sizeof(ArrayItem*));
    if (index != 0xFFFFFFFF)
    {
        new (static_cast<ArrayItem**>(data) + index) ArrayItem*(aValue);
    }
    return index;
}
}   // namespace ns_BSTArray_Add_BSTValueRequestEvent_ShowingDialogueSpeechChallengeAnim

// @f4 0x140a7e270  bscore/BSTArray.inl:584
// The array object: the heap block first, then the element count.
struct BSTArrayObject {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one 8-byte element, returning its index or the failure value of AddUninitialized.
uint32_t BSTArray_Add_ShowingVATSCritAnim(BSTArrayObject* self, const uint64_t* item) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&self->allocator);
    uint32_t index = self->base.AddUninitialized(functor, self->allocator.capacity, 8);
    if (index != 0xFFFFFFFF) {
        uint64_t* slot = static_cast<uint64_t*>(self->allocator.data) + index;
        if (slot) {
            *slot = *item;
        }
    }
    return index;
}

// @f4 0x140a7e2d0  bscore/BSTArray.inl:584
namespace ns_BSTArray_Add_BSTEventSink_ShowingDialogueSpeechChallengeAnim {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t BSTArray_Add_BSTEventSink_ShowingDialogueSpeechChallengeAnim(PointerArray* array, void* const& aValue) {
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
}   // namespace ns_BSTArray_Add_BSTEventSink_ShowingDialogueSpeechChallengeAnim

// @f4 0x140a7e330  bscore/BSTArray.inl:584
namespace ns_BSTArray_BSTEventSink_ShowingVATSCritAnim_BSTArrayHeapAllocator_Add {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t BSTArray_BSTEventSink_ShowingVATSCritAnim_BSTArrayHeapAllocator_Add(PointerArray* array, void* const& aValue) {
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
}   // namespace ns_BSTArray_BSTEventSink_ShowingVATSCritAnim_BSTArrayHeapAllocator_Add

// @f4 0x140a7e390  bscore/BSTObjectArena.h:176
namespace ns_BSTObjectArena_HUDPerkVaultBoyData_BSTObjectArenaHeapAlloc_32_Add {
extern "C" void* BSTObjectArena_HUDPerkVaultBoyData_BSTObjectArenaHeapAlloc_32_Reserve(void* self);
extern "C" void BSFixedString_ctor_2(void* self, const void* other);

struct Cls {
    uint8_t unk00[0x30];
    uint32_t unk30;
};


extern "C" uint32_t BSTObjectArena_HUDPerkVaultBoyData_BSTObjectArenaHeapAlloc_32_Add(Cls* self, const HUDPerkVaultBoyData* arElem)
{
    HUDPerkVaultBoyData* node = static_cast<HUDPerkVaultBoyData*>(BSTObjectArena_HUDPerkVaultBoyData_BSTObjectArenaHeapAlloc_32_Reserve(self));
    if (node != nullptr) {
        BSFixedString_ctor_2(node, arElem);
        node->pSoundForm = arElem->pSoundForm;
        node->VATSCritAppliedAnim = arElem->VATSCritAppliedAnim;
        node->VATSCritFilledAnim = arElem->VATSCritFilledAnim;
        node->DialogueSpeechChallengeAnim = arElem->DialogueSpeechChallengeAnim;
    }
    return self->unk30 - 1;
}
}   // namespace ns_BSTObjectArena_HUDPerkVaultBoyData_BSTObjectArenaHeapAlloc_32_Add

// @f4 0x140a7e400  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_HUDPerkVaultBoyData {
struct BSTEventSinkHUDPerkVaultBoyData;  // BSTEventSink<HUDPerkVaultBoyData>

// BSTArray<BSTEventSink<HUDPerkVaultBoyData>*, BSTArrayHeapAllocator>
struct BSTEventSinkHUDPerkVaultBoyDataPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkHUDPerkVaultBoyDataPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkHUDPerkVaultBoyData*));
}
}   // namespace ns_BSTArray_AddUninitialized_HUDPerkVaultBoyData

// @f4 0x140a7e440  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_BSTValueRequestEvent_ShowingDialogueSpeechChallengeAnim {
struct BSTEventSinkBSTValueRequestEventShowingDialogueSpeechChallengeAnim;  // BSTEventSink<BSTValueRequestEvent<ShowingDialogueSpeechChallengeAnim>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<ShowingDialogueSpeechChallengeAnim>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventShowingDialogueSpeechChallengeAnimPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkBSTValueRequestEventShowingDialogueSpeechChallengeAnimPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkBSTValueRequestEventShowingDialogueSpeechChallengeAnim*));
}
}   // namespace ns_BSTArray_AddUninitialized_BSTValueRequestEvent_ShowingDialogueSpeechChallengeAnim

// @f4 0x140a7e480  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_BSTValueRequestEvent_ShowingVATSCritAnim {
struct BSTEventSinkBSTValueRequestEventShowingVATSCritAnim;  // BSTEventSink<BSTValueRequestEvent<ShowingVATSCritAnim>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<ShowingVATSCritAnim>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventShowingVATSCritAnimPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkBSTValueRequestEventShowingVATSCritAnimPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkBSTValueRequestEventShowingVATSCritAnim*));
}
}   // namespace ns_BSTArray_AddUninitialized_BSTValueRequestEvent_ShowingVATSCritAnim

// @f4 0x140a7e4c0  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_BSTEventSink_ShowingDialogueSpeechChallengeAnim {
struct BSTEventSinkShowingDialogueSpeechChallengeAnim;  // BSTEventSink<ShowingDialogueSpeechChallengeAnim>

// BSTArray<BSTEventSink<ShowingDialogueSpeechChallengeAnim>*, BSTArrayHeapAllocator>
struct BSTEventSinkShowingDialogueSpeechChallengeAnimPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkShowingDialogueSpeechChallengeAnimPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkShowingDialogueSpeechChallengeAnim*));
}
}   // namespace ns_BSTArray_AddUninitialized_BSTEventSink_ShowingDialogueSpeechChallengeAnim

// @f4 0x140a7e500  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_BSTEventSink_ShowingVATSCritAnim {
struct BSTEventSinkShowingVATSCritAnim;  // BSTEventSink<ShowingVATSCritAnim>

// BSTArray<BSTEventSink<ShowingVATSCritAnim>*, BSTArrayHeapAllocator>
struct BSTEventSinkShowingVATSCritAnimPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkShowingVATSCritAnimPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkShowingVATSCritAnim*));
}
}   // namespace ns_BSTArray_AddUninitialized_BSTEventSink_ShowingVATSCritAnim

// @f4 0x140a7e540  bscore/BSTValueEvent.h:412
namespace ns_BSTValueEventSource_HUDPerkVaultBoySwfDisplayEvent_BroadcastEvent {
struct LockGuard {
    explicit LockGuard(BSSpinLock* l) : target(l) { target->Lock(); }
    ~LockGuard() { if (target) target->Unlock(); }
    BSSpinLock* target;
};

struct Opt_a7e540 {
    uint64_t str;
    uint64_t unk08;
    uint8_t b0;
    uint8_t b1;
    uint8_t b2;
    uint8_t unk13[5];
    uint8_t has;
    uint8_t unk19[7];
};

struct Mgr_a7e540 {
    uint8_t unk00[0x10];
    uint8_t sub10[8];
};

struct Obj_a7e540 {
    uint8_t unk00[8];
    uint64_t str;
    uint64_t unk10;
    uint8_t b0;
    uint8_t b1;
    uint8_t b2;
    uint8_t unk1b[5];
    uint8_t has;
    uint8_t unk21[7];
    BSSpinLock lock;
};

extern Mgr_a7e540* BSTSingletonSDMBase_pinstanceS_EventSource_HUDPerkVaultBoySwfDisplayEvent;
extern uint8_t BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_HUDPerkVaultBoySwfDisplayEvent;
extern uint8_t* BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer;

extern "C" void __fastcall BSFixedString_ctor_2(uint64_t* dst, uint64_t* src);
extern "C" void __fastcall BSFixedString_dtor(uint64_t* s);
extern "C" Mgr_a7e540* __fastcall BSTGlobalEvent_EventSource_HUDPerkVaultBoySwfDisplayEvent_ctor(void* p1, void* p2);
extern "C" void __fastcall BSTEventSource_HUDPerkVaultBoySwfDisplayEvent_Notify(void* sub, Opt_a7e540* opt);

void __fastcall LocalTarget(Obj_a7e540* self) {
    LockGuard guard(&self->lock);
    if (self->has) {
        Opt_a7e540 opt;
        opt.has = 0;
        BSFixedString_ctor_2(&opt.str, &self->str);
        opt.unk08 = self->unk10;
        opt.has = 1;
        opt.b0 = self->b0;
        opt.b1 = self->b1;
        opt.b2 = self->b2;
        Mgr_a7e540* mgr = BSTSingletonSDMBase_pinstanceS_EventSource_HUDPerkVaultBoySwfDisplayEvent;
        if (!mgr) {
            mgr = BSTGlobalEvent_EventSource_HUDPerkVaultBoySwfDisplayEvent_ctor(&BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_HUDPerkVaultBoySwfDisplayEvent, BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer + 0x10);
            BSTSingletonSDMBase_pinstanceS_EventSource_HUDPerkVaultBoySwfDisplayEvent = mgr;
        }
        BSTEventSource_HUDPerkVaultBoySwfDisplayEvent_Notify(mgr->sub10, &opt);
        if (opt.has) {
            BSFixedString_dtor(&opt.str);
        }
    } else {
        Opt_a7e540 opt2;
        opt2.has = 0;
        Mgr_a7e540* mgr = BSTSingletonSDMBase_pinstanceS_EventSource_HUDPerkVaultBoySwfDisplayEvent;
        if (!mgr) {
            mgr = BSTGlobalEvent_EventSource_HUDPerkVaultBoySwfDisplayEvent_ctor(&BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_HUDPerkVaultBoySwfDisplayEvent, BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer + 0x10);
            BSTSingletonSDMBase_pinstanceS_EventSource_HUDPerkVaultBoySwfDisplayEvent = mgr;
        }
        BSTEventSource_HUDPerkVaultBoySwfDisplayEvent_Notify(mgr->sub10, &opt2);
        if (opt2.has) {
            BSFixedString_dtor(&opt2.str);
        }
    }
}
}   // namespace ns_BSTValueEventSource_HUDPerkVaultBoySwfDisplayEvent_BroadcastEvent

// @f4 0x140a7e670  bscore/BSTArray.inl:1188
namespace ns_BSTArray_BSTEventSink_HUDPerkVaultBoyData_BSTArrayHeapAllocator_Clear {
struct BSTEventSinkHUDPerkVaultBoyData;  // BSTEventSink<HUDPerkVaultBoyData>

// BSTArray<BSTEventSink<HUDPerkVaultBoyData>*, BSTArrayHeapAllocator>
struct BSTEventSinkHUDPerkVaultBoyDataPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkHUDPerkVaultBoyDataPtrArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_BSTEventSink_HUDPerkVaultBoyData_BSTArrayHeapAllocator_Clear

// @f4 0x140a7e6a0  bscore/BSTArray.inl:1188
namespace ns_BSTArray_Clear_BSTValueRequestEvent_ShowingDialogueSpeechChallengeAnim {
struct BSTEventSinkBSTValueRequestEventShowingDialogueSpeechChallengeAnim;  // BSTEventSink<BSTValueRequestEvent<ShowingDialogueSpeechChallengeAnim>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<ShowingDialogueSpeechChallengeAnim>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventShowingDialogueSpeechChallengeAnimPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkBSTValueRequestEventShowingDialogueSpeechChallengeAnimPtrArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_Clear_BSTValueRequestEvent_ShowingDialogueSpeechChallengeAnim

// @f4 0x140a7e6d0  bscore/BSTArray.inl:1188
namespace ns_BSTArray_Clear_ShowingVATSCritAnim {
struct BSTEventSinkBSTValueRequestEventShowingVATSCritAnim;  // BSTEventSink<BSTValueRequestEvent<ShowingVATSCritAnim>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<ShowingVATSCritAnim>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventShowingVATSCritAnimPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkBSTValueRequestEventShowingVATSCritAnimPtrArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_Clear_ShowingVATSCritAnim

// @f4 0x140a7e700  bscore/BSTArray.inl:1188
namespace ns_BSTArray_Clear_BSTEventSink_ShowingDialogueSpeechChallengeAnim {
struct BSTEventSinkShowingDialogueSpeechChallengeAnim;  // BSTEventSink<ShowingDialogueSpeechChallengeAnim>

// BSTArray<BSTEventSink<ShowingDialogueSpeechChallengeAnim>*, BSTArrayHeapAllocator>
struct BSTEventSinkShowingDialogueSpeechChallengeAnimPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkShowingDialogueSpeechChallengeAnimPtrArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_Clear_BSTEventSink_ShowingDialogueSpeechChallengeAnim

// @f4 0x140a7e730  bscore/BSTArray.inl:1188
namespace ns_BSTArray_BSTEventSink_ShowingVATSCritAnim_BSTArrayHeapAllocator_Clear {
struct BSTEventSinkShowingVATSCritAnim;  // BSTEventSink<ShowingVATSCritAnim>

// BSTArray<BSTEventSink<ShowingVATSCritAnim>*, BSTArrayHeapAllocator>
struct BSTEventSinkShowingVATSCritAnimPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkShowingVATSCritAnimPtrArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_BSTEventSink_ShowingVATSCritAnim_BSTArrayHeapAllocator_Clear

// @f4 0x140a7e760  bscore/BSTObjectArena.h:367
namespace ns_BSTObjectArena_HUDPerkVaultBoyData_BSTObjectArenaHeapAlloc_32_Clear {
struct BSFixedString {
    const char* data;
    ~BSFixedString();
};
struct QueueElem {
    BSFixedString name;
    uint64_t payload[2];
};

struct QueuePage {
    QueueElem items[32];
    QueuePage* next;
};

struct PagedQueue {
    QueuePage* headPage;
    QueuePage** tailNextPtr;
    QueuePage* tailPage;
    QueuePage* freePages;
    QueueElem* writePtr;
    QueueElem* readPtr;
    uint32_t count;

    void ReleaseHeadPage(bool freeMem);
};

extern void BSTObjectArenaHeapAlloc_Deallocate(PagedQueue* queue, QueuePage* page);

inline void PagedQueue::ReleaseHeadPage(bool freeMem) {
    QueuePage* next = headPage->next;
    if (headPage == tailPage) {
        writePtr = 0;
        readPtr = 0;
        tailNextPtr = &headPage;
        tailPage = 0;
    } else {
        readPtr = next->items;
    }
    if (freeMem) {
        BSTObjectArenaHeapAlloc_Deallocate(this, headPage);
    } else {
        headPage->next = freePages;
        freePages = headPage;
    }
    headPage = next;
}

// src: reasoned name (clear BSFixedString-keyed paged queue entries and optionally release page pool)
void ClearPagedQueue(PagedQueue* q, bool abFreeMemory) {
    while (q->count != 0) {
        q->readPtr->~QueueElem();
        ++q->readPtr;
        if (q->readPtr >= q->headPage->items + 32) {
            q->ReleaseHeadPage(abFreeMemory);
        }
        --q->count;
    }
    while (q->headPage != 0) {
        q->ReleaseHeadPage(abFreeMemory);
    }
    q->tailPage = 0;
    q->writePtr = 0;
    q->readPtr = 0;
    q->tailNextPtr = &q->headPage;
    if (abFreeMemory) {
        while (q->freePages != 0) {
            QueuePage* next = q->freePages->next;
            BSTObjectArenaHeapAlloc_Deallocate(q, q->freePages);
            q->freePages = next;
        }
    }
}
}   // namespace ns_BSTObjectArena_HUDPerkVaultBoyData_BSTObjectArenaHeapAlloc_32_Clear

// @f4 0x140a7e8a0  bscore/BSTObjectArena.h:346
namespace ns_BSTObjectArena_HUDPerkVaultBoyData_BSTObjectArenaHeapAlloc_32_ClearFront {

// BSFixedString destructor.
void BSFixedString_dtor(QueueEntry* entry) throw();

// A queue that reads entries out of fixed blocks of 32.
class EntryQueue
{
public:
    void BSTObjectArena_HUDPerkVaultBoyData_BSTObjectArenaHeapAlloc_32_ClearFront(bool flag);

    QueueEntry* block;    // 0x00
    char pad08[0x28 - 0x8];
    QueueEntry* front;    // 0x28
    uint32_t count;                 // 0x30
};

void BSTObjectArena_RemoveHeadPage_HUDPerkVaultBoyData(EntryQueue* queue, bool flag);

// Pops the front entry, moving to the next block when this one is used up.
void EntryQueue::BSTObjectArena_HUDPerkVaultBoyData_BSTObjectArenaHeapAlloc_32_ClearFront(bool abFreeMemory)
{
    BSFixedString_dtor(front);
    ++front;
    if (front >= block + 32)
        BSTObjectArena_RemoveHeadPage_HUDPerkVaultBoyData(this, abFreeMemory);
    --count;
}
}   // namespace ns_BSTObjectArena_HUDPerkVaultBoyData_BSTObjectArenaHeapAlloc_32_ClearFront

// @f4 0x140a7e8f0  bscore/BSTValueEvent.h:392
namespace ns_BSTValueEventSource_HUDPerkVaultBoySwfDisplayEvent_ClearValue {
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

void BSFixedString_dtor(void* value) throw();  // destroys the value

// src: reasoned name. The kept value (0x18 bytes): destroying it releases what it holds.
struct KeptSourceValue_18 {
    ~KeptSourceValue_18() { BSFixedString_dtor(this); }

    char unk[0x18];
};

// src: reasoned name. A value that may be absent; resetting it destroys the value when present.
template <class T>
struct OptionalKeptValue {
    void Reset()
    {
        if (present) {
            reinterpret_cast<T*>(storage)->~T();
            present = false;
        }
    }

    char storage[sizeof(T)];
    bool present;
};

// src: reasoned name. An object keeping an optional value at +8 (flag at +0x20) under its spin lock at +0x28.
struct LockedValueSource_28_20 {
    char unk000[0x8];
    OptionalKeptValue<KeptSourceValue_18> value;  // 8
    char unk021[0x7];
    BSSpinLock lock;  // 28
};

void BSTValueEventSource_HUDPerkVaultBoySwfDisplayEvent_BroadcastEvent(LockedValueSource_28_20* source) throw();  // tells the sinks

// src: reasoned name (one instance of a template). Under the lock, destroys the value when present, then tells the sinks.
void BSTValueEventSource_HUDPerkVaultBoySwfDisplayEvent_ClearValue(LockedValueSource_28_20* source)
{
    BSAutoSpinLock locker(&source->lock);
    source->value.Reset();
    BSTValueEventSource_HUDPerkVaultBoySwfDisplayEvent_BroadcastEvent(source);
}
}   // namespace ns_BSTValueEventSource_HUDPerkVaultBoySwfDisplayEvent_ClearValue

// @f4 0x140a7ea10  bscore/BSTValueEvent.h:224
namespace ns_BSTValueEventSink_ShowingDialogueSpeechChallengeAnim_HasValueAndValueIs {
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

// src: reasoned name (one instance of the BSTValueEventSink<Event> template for a one-byte event; which event this
// copy belongs to is not recorded anywhere it can be read from). Whether the sink holds a value equal to the given
// one, checked under the sink's lock.
bool BSTValueEventSink_ShowingDialogueSpeechChallengeAnim_HasValueAndValueIs(ValueEventSinkFields<uint8_t>* sink, const uint8_t* arVal)
{
    BSAutoSpinLock locker(&sink->lock);
    bool same = false;
    if (sink->value.present) {
        same = sink->value.value == *arVal;
    }
    return same;
}
}   // namespace ns_BSTValueEventSink_ShowingDialogueSpeechChallengeAnim_HasValueAndValueIs

// @f4 0x140a7ea90  bscore/BSTValueEvent.h:224
namespace ns_BSTValueEventSink_ShowingPerkVaultBoyState_HasValueAndValueIs {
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

// src: reasoned name (one instance of the BSTValueEventSink<Event> template for a one-byte event; which event this
// copy belongs to is not recorded anywhere it can be read from). Whether the sink holds a value equal to the given
// one, checked under the sink's lock.
bool BSTValueEventSink_ShowingPerkVaultBoyState_HasValueAndValueIs(ValueEventSinkFields<uint8_t>* sink, const uint8_t* arVal)
{
    BSAutoSpinLock locker(&sink->lock);
    bool same = false;
    if (sink->value.present) {
        same = sink->value.value == *arVal;
    }
    return same;
}
}   // namespace ns_BSTValueEventSink_ShowingPerkVaultBoyState_HasValueAndValueIs

// @f4 0x140a7eb10  bscore/BSTValueEvent.h:224
namespace ns_BSTValueEventSink_ShowingVATSCritAnim_HasValueAndValueIs {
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

// src: reasoned name (one instance of the BSTValueEventSink<Event> template for a one-byte event; which event this
// copy belongs to is not recorded anywhere it can be read from). Whether the sink holds a value equal to the given
// one, checked under the sink's lock.
bool BSTValueEventSink_ShowingVATSCritAnim_HasValueAndValueIs(ValueEventSinkFields<uint8_t>* sink, const uint8_t* arVal)
{
    BSAutoSpinLock locker(&sink->lock);
    bool same = false;
    if (sink->value.present) {
        same = sink->value.value == *arVal;
    }
    return same;
}
}   // namespace ns_BSTValueEventSink_ShowingVATSCritAnim_HasValueAndValueIs

// @f4 0x140a7eb90  bscore/bstsingleton.h:197
namespace ns_BSTSingletonSDM_KillSDM_HUDPerkVaultBoyData {
// BSTGlobalEvent::EventSource<HUDPerkVaultBoyData>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceHUDPerkVaultBoyData {
public:
    virtual ~BSTGlobalEvent_EventSourceHUDPerkVaultBoyData();
};

extern BSTGlobalEvent_EventSourceHUDPerkVaultBoyData* BSTSingletonSDMBase_pinstanceS_HUDPerkVaultBoyData;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSTGlobalEvent::EventSource<HUDPerkVaultBoyData>,BSTSingletonSDMOpStaticBuffer>
struct BSTGlobalEvent_EventSourceHUDPerkVaultBoyDataSingleton {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceHUDPerkVaultBoyDataSingleton::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_HUDPerkVaultBoyData) {
        BSTSingletonSDMBase_pinstanceS_HUDPerkVaultBoyData->~BSTGlobalEvent_EventSourceHUDPerkVaultBoyData();
        BSTSingletonSDMBase_pinstanceS_HUDPerkVaultBoyData = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDM_KillSDM_HUDPerkVaultBoyData

// @f4 0x140a7ebc0  bscore/bstsingleton.h:197
namespace ns_BSTSingletonSDM_KillSDM_BSTValueRequestEvent_ShowingDialogueSpeechChallengeAnim {
// BSTGlobalEvent::EventSource<BSTValueRequestEvent<ShowingDialogueSpeechChallengeAnim>>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceBSTValueRequestEventShowingDialogueSpeechChallengeAnim {
public:
    virtual ~BSTGlobalEvent_EventSourceBSTValueRequestEventShowingDialogueSpeechChallengeAnim();
};

extern BSTGlobalEvent_EventSourceBSTValueRequestEventShowingDialogueSpeechChallengeAnim* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ShowingDialogueSpeechChallengeAnim;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSTGlobalEvent::EventSource<BSTValueRequestEvent<ShowingDialogueSpeechChallengeAnim>>,BSTSingletonSDMOpStaticBuffer>
struct BSTGlobalEvent_EventSourceBSTValueRequestEventShowingDialogueSpeechChallengeAnimSingleton {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceBSTValueRequestEventShowingDialogueSpeechChallengeAnimSingleton::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ShowingDialogueSpeechChallengeAnim) {
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ShowingDialogueSpeechChallengeAnim->~BSTGlobalEvent_EventSourceBSTValueRequestEventShowingDialogueSpeechChallengeAnim();
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ShowingDialogueSpeechChallengeAnim = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDM_KillSDM_BSTValueRequestEvent_ShowingDialogueSpeechChallengeAnim

// @f4 0x140a7ebf0  bscore/bstsingleton.h:197
namespace ns_BSTSingletonSDM_KillSDM_BSTValueRequestEvent_ShowingVATSCritAnim {
// BSTGlobalEvent::EventSource<BSTValueRequestEvent<ShowingVATSCritAnim>>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceBSTValueRequestEventShowingVATSCritAnim {
public:
    virtual ~BSTGlobalEvent_EventSourceBSTValueRequestEventShowingVATSCritAnim();
};

extern BSTGlobalEvent_EventSourceBSTValueRequestEventShowingVATSCritAnim* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ShowingVATSCritAnim_global;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSTGlobalEvent::EventSource<BSTValueRequestEvent<ShowingVATSCritAnim>>,BSTSingletonSDMOpStaticBuffer>
struct BSTGlobalEvent_EventSourceBSTValueRequestEventShowingVATSCritAnimSingleton {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceBSTValueRequestEventShowingVATSCritAnimSingleton::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ShowingVATSCritAnim_global) {
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ShowingVATSCritAnim_global->~BSTGlobalEvent_EventSourceBSTValueRequestEventShowingVATSCritAnim();
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ShowingVATSCritAnim_global = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDM_KillSDM_BSTValueRequestEvent_ShowingVATSCritAnim

// @f4 0x140a7ec20  bscore/bstsingleton.h:197
namespace ns_BSTSingletonSDM_KillSDM_BSTGlobalEvent_ShowingDialogueSpeechChallengeAnim {
// BSTGlobalEvent::EventSource<ShowingDialogueSpeechChallengeAnim>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceShowingDialogueSpeechChallengeAnim {
public:
    virtual ~BSTGlobalEvent_EventSourceShowingDialogueSpeechChallengeAnim();
};

extern BSTGlobalEvent_EventSourceShowingDialogueSpeechChallengeAnim* BSTSingletonSDMBase_pinstanceS_EventSource_ShowingDialogueSpeechChallengeAnim_global;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSTGlobalEvent::EventSource<ShowingDialogueSpeechChallengeAnim>,BSTSingletonSDMOpStaticBuffer>
struct BSTGlobalEvent_EventSourceShowingDialogueSpeechChallengeAnimSingleton {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceShowingDialogueSpeechChallengeAnimSingleton::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_EventSource_ShowingDialogueSpeechChallengeAnim_global) {
        BSTSingletonSDMBase_pinstanceS_EventSource_ShowingDialogueSpeechChallengeAnim_global->~BSTGlobalEvent_EventSourceShowingDialogueSpeechChallengeAnim();
        BSTSingletonSDMBase_pinstanceS_EventSource_ShowingDialogueSpeechChallengeAnim_global = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDM_KillSDM_BSTGlobalEvent_ShowingDialogueSpeechChallengeAnim

// @f4 0x140a7ec50  bscore/bstsingleton.h:197
namespace ns_BSTSingletonSDM_KillSDM_BSTGlobalEvent_ShowingVATSCritAnim {
// BSTGlobalEvent::EventSource<ShowingVATSCritAnim>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceShowingVATSCritAnim {
public:
    virtual ~BSTGlobalEvent_EventSourceShowingVATSCritAnim();
};

extern BSTGlobalEvent_EventSourceShowingVATSCritAnim* BSTSingletonSDMBase_pinstanceS_EventSource_ShowingVATSCritAnim_global;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSTGlobalEvent::EventSource<ShowingVATSCritAnim>,BSTSingletonSDMOpStaticBuffer>
struct BSTGlobalEvent_EventSourceShowingVATSCritAnimSingleton {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceShowingVATSCritAnimSingleton::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_EventSource_ShowingVATSCritAnim_global) {
        BSTSingletonSDMBase_pinstanceS_EventSource_ShowingVATSCritAnim_global->~BSTGlobalEvent_EventSourceShowingVATSCritAnim();
        BSTSingletonSDMBase_pinstanceS_EventSource_ShowingVATSCritAnim_global = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDM_KillSDM_BSTGlobalEvent_ShowingVATSCritAnim

// @f4 0x140a7ec80  bscore/bstsingleton.h:128
namespace ns_BSTSingletonSDMBase_KillSDM_HUDPerkVaultBoyData {
// BSTGlobalEvent::EventSource<HUDPerkVaultBoyData>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceHUDPerkVaultBoyData {
public:
    virtual ~BSTGlobalEvent_EventSourceHUDPerkVaultBoyData();
};

extern BSTGlobalEvent_EventSourceHUDPerkVaultBoyData* BSTSingletonSDMBase_pinstanceS_HUDPerkVaultBoyData;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<HUDPerkVaultBoyData>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<HUDPerkVaultBoyData>>>>
struct BSTGlobalEvent_EventSourceHUDPerkVaultBoyDataSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceHUDPerkVaultBoyDataSDMBase::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_HUDPerkVaultBoyData) {
        BSTSingletonSDMBase_pinstanceS_HUDPerkVaultBoyData->~BSTGlobalEvent_EventSourceHUDPerkVaultBoyData();
        BSTSingletonSDMBase_pinstanceS_HUDPerkVaultBoyData = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDMBase_KillSDM_HUDPerkVaultBoyData

// @f4 0x140a7ecb0  bscore/bstsingleton.h:128
namespace ns_BSTSingletonSDMBase_KillSDM_BSTValueRequestEvent_ShowingDialogueSpeechChallengeAnim {
// BSTGlobalEvent::EventSource<BSTValueRequestEvent<ShowingDialogueSpeechChallengeAnim>>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceBSTValueRequestEventShowingDialogueSpeechChallengeAnim {
public:
    virtual ~BSTGlobalEvent_EventSourceBSTValueRequestEventShowingDialogueSpeechChallengeAnim();
};

extern BSTGlobalEvent_EventSourceBSTValueRequestEventShowingDialogueSpeechChallengeAnim* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ShowingDialogueSpeechChallengeAnim;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BSTValueRequestEvent<ShowingDialogueSpeechChallengeAnim>>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<ShowingDialogueSpeechChallengeAnim>>>>>
struct BSTGlobalEvent_EventSourceBSTValueRequestEventShowingDialogueSpeechChallengeAnimSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceBSTValueRequestEventShowingDialogueSpeechChallengeAnimSDMBase::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ShowingDialogueSpeechChallengeAnim) {
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ShowingDialogueSpeechChallengeAnim->~BSTGlobalEvent_EventSourceBSTValueRequestEventShowingDialogueSpeechChallengeAnim();
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ShowingDialogueSpeechChallengeAnim = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDMBase_KillSDM_BSTValueRequestEvent_ShowingDialogueSpeechChallengeAnim

// @f4 0x140a7ece0  bscore/bstsingleton.h:128
namespace ns_BSTSingletonSDMBase_KillSDM_BSTValueRequestEvent_ShowingVATSCritAnim {
// BSTGlobalEvent::EventSource<BSTValueRequestEvent<ShowingVATSCritAnim>>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceBSTValueRequestEventShowingVATSCritAnim {
public:
    virtual ~BSTGlobalEvent_EventSourceBSTValueRequestEventShowingVATSCritAnim();
};

extern BSTGlobalEvent_EventSourceBSTValueRequestEventShowingVATSCritAnim* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ShowingVATSCritAnim_global;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BSTValueRequestEvent<ShowingVATSCritAnim>>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<ShowingVATSCritAnim>>>>>
struct BSTGlobalEvent_EventSourceBSTValueRequestEventShowingVATSCritAnimSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceBSTValueRequestEventShowingVATSCritAnimSDMBase::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ShowingVATSCritAnim_global) {
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ShowingVATSCritAnim_global->~BSTGlobalEvent_EventSourceBSTValueRequestEventShowingVATSCritAnim();
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ShowingVATSCritAnim_global = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDMBase_KillSDM_BSTValueRequestEvent_ShowingVATSCritAnim

// @f4 0x140a7ed10  bscore/bstsingleton.h:128
namespace ns_BSTSingletonSDMBase_KillSDM_EventSource_ShowingDialogueSpeechChallengeAnim {
// BSTGlobalEvent::EventSource<ShowingDialogueSpeechChallengeAnim>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceShowingDialogueSpeechChallengeAnim {
public:
    virtual ~BSTGlobalEvent_EventSourceShowingDialogueSpeechChallengeAnim();
};

extern BSTGlobalEvent_EventSourceShowingDialogueSpeechChallengeAnim* BSTSingletonSDMBase_pinstanceS_EventSource_ShowingDialogueSpeechChallengeAnim_global;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<ShowingDialogueSpeechChallengeAnim>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<ShowingDialogueSpeechChallengeAnim>>>>
struct BSTGlobalEvent_EventSourceShowingDialogueSpeechChallengeAnimSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceShowingDialogueSpeechChallengeAnimSDMBase::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_EventSource_ShowingDialogueSpeechChallengeAnim_global) {
        BSTSingletonSDMBase_pinstanceS_EventSource_ShowingDialogueSpeechChallengeAnim_global->~BSTGlobalEvent_EventSourceShowingDialogueSpeechChallengeAnim();
        BSTSingletonSDMBase_pinstanceS_EventSource_ShowingDialogueSpeechChallengeAnim_global = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDMBase_KillSDM_EventSource_ShowingDialogueSpeechChallengeAnim

// @f4 0x140a7ed40  bscore/bstsingleton.h:128
namespace ns_BSTSingletonSDMBase_KillSDM_EventSource_ShowingVATSCritAnim {
// BSTGlobalEvent::EventSource<ShowingVATSCritAnim>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceShowingVATSCritAnim {
public:
    virtual ~BSTGlobalEvent_EventSourceShowingVATSCritAnim();
};

extern BSTGlobalEvent_EventSourceShowingVATSCritAnim* BSTSingletonSDMBase_pinstanceS_EventSource_ShowingVATSCritAnim_global;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<ShowingVATSCritAnim>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<ShowingVATSCritAnim>>>>
struct BSTGlobalEvent_EventSourceShowingVATSCritAnimSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceShowingVATSCritAnimSDMBase::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_EventSource_ShowingVATSCritAnim_global) {
        BSTSingletonSDMBase_pinstanceS_EventSource_ShowingVATSCritAnim_global->~BSTGlobalEvent_EventSourceShowingVATSCritAnim();
        BSTSingletonSDMBase_pinstanceS_EventSource_ShowingVATSCritAnim_global = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDMBase_KillSDM_EventSource_ShowingVATSCritAnim

// @f4 0x140a7ed70  bscore/BSTArray.inl:1478
namespace ns_BSTArray_MoveItems_HUDPerkVaultBoyData {
struct BSTEventSinkHUDPerkVaultBoyData;  // BSTEventSink<HUDPerkVaultBoyData>

// BSTArray<BSTEventSink<HUDPerkVaultBoyData>*, BSTArrayHeapAllocator>
struct BSTEventSinkHUDPerkVaultBoyDataPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkHUDPerkVaultBoyDataPtrArray::MoveItems(uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    BSTArrayBase::MoveItems(data, aiDestIndex, aiSrcIndex, aiCount, sizeof(BSTEventSinkHUDPerkVaultBoyData*));
}
}   // namespace ns_BSTArray_MoveItems_HUDPerkVaultBoyData

// @f4 0x140a7eda0  bscore/BSTArray.inl:1478
namespace ns_BSTArray_MoveItems_BSTValueRequestEvent_ShowingDialogueSpeechChallengeAnim {
struct BSTEventSinkBSTValueRequestEventShowingDialogueSpeechChallengeAnim;  // BSTEventSink<BSTValueRequestEvent<ShowingDialogueSpeechChallengeAnim>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<ShowingDialogueSpeechChallengeAnim>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventShowingDialogueSpeechChallengeAnimPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkBSTValueRequestEventShowingDialogueSpeechChallengeAnimPtrArray::MoveItems(uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    BSTArrayBase::MoveItems(data, aiDestIndex, aiSrcIndex, aiCount, sizeof(BSTEventSinkBSTValueRequestEventShowingDialogueSpeechChallengeAnim*));
}
}   // namespace ns_BSTArray_MoveItems_BSTValueRequestEvent_ShowingDialogueSpeechChallengeAnim

// @f4 0x140a7edd0  bscore/BSTArray.inl:1478
namespace ns_BSTArray_MoveItems_BSTValueRequestEvent_ShowingVATSCritAnim {
struct BSTEventSinkBSTValueRequestEventShowingVATSCritAnim;  // BSTEventSink<BSTValueRequestEvent<ShowingVATSCritAnim>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<ShowingVATSCritAnim>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventShowingVATSCritAnimPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkBSTValueRequestEventShowingVATSCritAnimPtrArray::MoveItems(uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    BSTArrayBase::MoveItems(data, aiDestIndex, aiSrcIndex, aiCount, sizeof(BSTEventSinkBSTValueRequestEventShowingVATSCritAnim*));
}
}   // namespace ns_BSTArray_MoveItems_BSTValueRequestEvent_ShowingVATSCritAnim

// @f4 0x140a7ee00  bscore/BSTArray.inl:1478
namespace ns_BSTArray_MoveItems_BSTEventSink_ShowingDialogueSpeechChallengeAnim {
struct BSTEventSinkShowingDialogueSpeechChallengeAnim;  // BSTEventSink<ShowingDialogueSpeechChallengeAnim>

// BSTArray<BSTEventSink<ShowingDialogueSpeechChallengeAnim>*, BSTArrayHeapAllocator>
struct BSTEventSinkShowingDialogueSpeechChallengeAnimPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkShowingDialogueSpeechChallengeAnimPtrArray::MoveItems(uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    BSTArrayBase::MoveItems(data, aiDestIndex, aiSrcIndex, aiCount, sizeof(BSTEventSinkShowingDialogueSpeechChallengeAnim*));
}
}   // namespace ns_BSTArray_MoveItems_BSTEventSink_ShowingDialogueSpeechChallengeAnim

// @f4 0x140a7ee30  bscore/BSTArray.inl:1478
namespace ns_BSTArray_MoveItems_BSTEventSink_ShowingVATSCritAnim {
struct BSTEventSinkShowingVATSCritAnim;  // BSTEventSink<ShowingVATSCritAnim>

// BSTArray<BSTEventSink<ShowingVATSCritAnim>*, BSTArrayHeapAllocator>
struct BSTEventSinkShowingVATSCritAnimPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkShowingVATSCritAnimPtrArray::MoveItems(uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    BSTArrayBase::MoveItems(data, aiDestIndex, aiSrcIndex, aiCount, sizeof(BSTEventSinkShowingVATSCritAnim*));
}
}   // namespace ns_BSTArray_MoveItems_BSTEventSink_ShowingVATSCritAnim

// @f4 0x140a7ee60  bscore/bstevent.h:207
namespace ns_BSTEventSource_Notify_ShowingDialogueSpeechChallengeAnim {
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

    void BSTEventSource_Notify_ShowingDialogueSpeechChallengeAnim(const UnknownEvent* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown::BSTEventSource_Notify_ShowingDialogueSpeechChallengeAnim(const UnknownEvent* arEvent)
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
}   // namespace ns_BSTEventSource_Notify_ShowingDialogueSpeechChallengeAnim

// @f4 0x140a7f160  bscore/bstevent.h:207
namespace ns_BSTEventSource_BSTValueRequestEvent_ShowingPerkVaultBoyState_Notify {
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

    void BSTEventSource_BSTValueRequestEvent_ShowingPerkVaultBoyState_Notify(const UnknownEvent* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown::BSTEventSource_BSTValueRequestEvent_ShowingPerkVaultBoyState_Notify(const UnknownEvent* arEvent)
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
}   // namespace ns_BSTEventSource_BSTValueRequestEvent_ShowingPerkVaultBoyState_Notify

// @f4 0x140a7f460  bscore/bstevent.h:207
namespace ns_BSTEventSource_BSTValueRequestEvent_ShowingVATSCritAnim_Notify {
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

    void BSTEventSource_BSTValueRequestEvent_ShowingVATSCritAnim_Notify(const UnknownEvent* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown::BSTEventSource_BSTValueRequestEvent_ShowingVATSCritAnim_Notify(const UnknownEvent* arEvent)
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
}   // namespace ns_BSTEventSource_BSTValueRequestEvent_ShowingVATSCritAnim_Notify

// @f4 0x140a7f760  bscore/bstevent.h:207
namespace ns_BSTEventSource_HUDPerkVaultBoySwfDisplayEvent_Notify {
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

    void BSTEventSource_HUDPerkVaultBoySwfDisplayEvent_Notify(const UnknownEvent* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown::BSTEventSource_HUDPerkVaultBoySwfDisplayEvent_Notify(const UnknownEvent* arEvent)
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
}   // namespace ns_BSTEventSource_HUDPerkVaultBoySwfDisplayEvent_Notify

// @f4 0x140a7fa60  bscore/BSTValueEvent.h:294
namespace ns_BSTValueEventSink_ShowingDialogueSpeechChallengeAnim_OnEventReceived {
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

// src: RTTI (ShowingDialogueSpeechChallengeAnim): the event; its value is one byte.
class ShowingDialogueSpeechChallengeAnim {
public:
    uint8_t value;
};

// src: reasoned name (BSTValueEventSink<ShowingDialogueSpeechChallengeAnim>, called from its ProcessEvent at 0x140a7fc50). Stores the value
// sent and marks it changed, under the sink's lock.
void BSTValueEventSink_ShowingDialogueSpeechChallengeAnim_OnEventReceived(ValueEventSinkFields<ShowingDialogueSpeechChallengeAnim>* sink, const OptionalEventValue<ShowingDialogueSpeechChallengeAnim>* arRHS)
{
    BSAutoSpinLock locker(&sink->lock);
    sink->value = *arRHS;
    sink->changed = true;
}
}   // namespace ns_BSTValueEventSink_ShowingDialogueSpeechChallengeAnim_OnEventReceived

// @f4 0x140a7fb00  bscore/BSTValueEvent.h:294
namespace ns_BSTValueEventSink_ShowingPerkVaultBoyState_OnEventReceived {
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

// src: reasoned name (BSTValueEventSink<ShowingPerkVaultBoyState>, called from its ProcessEvent at 0x140a7fc60). Stores the value
// sent and marks it changed, under the sink's lock.
void BSTValueEventSink_ShowingPerkVaultBoyState_OnEventReceived(ValueEventSinkFields<ShowingPerkVaultBoyState>* sink, const OptionalEventValue<ShowingPerkVaultBoyState>* arRHS)
{
    BSAutoSpinLock locker(&sink->lock);
    sink->value = *arRHS;
    sink->changed = true;
}
}   // namespace ns_BSTValueEventSink_ShowingPerkVaultBoyState_OnEventReceived

// @f4 0x140a7fba0  bscore/BSTValueEvent.h:294
namespace ns_BSTValueEventSink_ShowingVATSCritAnim_OnEventReceived {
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

// src: RTTI (ShowingVATSCritAnim): the event; its value is one byte.
class ShowingVATSCritAnim {
public:
    uint8_t value;
};

// src: reasoned name (BSTValueEventSink<ShowingVATSCritAnim>, called from its ProcessEvent at 0x140a7fc70). Stores the value
// sent and marks it changed, under the sink's lock.
void BSTValueEventSink_ShowingVATSCritAnim_OnEventReceived(ValueEventSinkFields<ShowingVATSCritAnim>* sink, const OptionalEventValue<ShowingVATSCritAnim>* arRHS)
{
    BSAutoSpinLock locker(&sink->lock);
    sink->value = *arRHS;
    sink->changed = true;
}
}   // namespace ns_BSTValueEventSink_ShowingVATSCritAnim_OnEventReceived

// @f4 0x140a7fc50  bscore/BSTValueEvent.h:210
namespace ns_BSTValueEventSink_ShowingDialogueSpeechChallengeAnim_ProcessEvent {
void BSTValueEventSink_ShowingDialogueSpeechChallengeAnim_OnEventReceived();

int BSTValueEventSink_ShowingDialogueSpeechChallengeAnim_ProcessEvent()
{
    BSTValueEventSink_ShowingDialogueSpeechChallengeAnim_OnEventReceived();
    return Continue;
}
}   // namespace ns_BSTValueEventSink_ShowingDialogueSpeechChallengeAnim_ProcessEvent

// @f4 0x140a7fc60  bscore/BSTValueEvent.h:210
namespace ns_BSTValueEventSink_ShowingPerkVaultBoyState_ProcessEvent {
void BSTValueEventSink_ShowingPerkVaultBoyState_OnEventReceived();

int BSTValueEventSink_ShowingPerkVaultBoyState_ProcessEvent()
{
    BSTValueEventSink_ShowingPerkVaultBoyState_OnEventReceived();
    return Continue;
}
}   // namespace ns_BSTValueEventSink_ShowingPerkVaultBoyState_ProcessEvent

// @f4 0x140a7fc70  bscore/BSTValueEvent.h:210
namespace ns_BSTValueEventSink_ShowingVATSCritAnim_ProcessEvent {
void BSTValueEventSink_ShowingVATSCritAnim_OnEventReceived();

int BSTValueEventSink_ShowingVATSCritAnim_ProcessEvent()
{
    BSTValueEventSink_ShowingVATSCritAnim_OnEventReceived();
    return Continue;
}
}   // namespace ns_BSTValueEventSink_ShowingVATSCritAnim_ProcessEvent

// @f4 0x140a7fd70  bscore/BSTGlobalEvent.h:123
namespace ns_BSTGlobalEvent_EventSource_HUDPerkVaultBoyData_ProcessEvent {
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

struct HUDPerkVaultBoyData;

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

extern BSTGlobalEvent::EventSource<HUDPerkVaultBoyData >* BSTSingletonSDMBase_pinstanceS_HUDPerkVaultBoyData;  // the singleton, in a static buffer

// src: modding community (Buffout 4 PDB)
template <>
BSEventNotifyControl BSTGlobalEvent::EventSource<HUDPerkVaultBoyData >::ProcessEvent(KillSDMEvent& arEvent,
                                                                     BSTEventSource<KillSDMEvent>* apEventSource)
{
    apEventSource->UnregisterSink(this);
    if (BSTSingletonSDMBase_pinstanceS_HUDPerkVaultBoyData) {
        BSTSingletonSDMBase_pinstanceS_HUDPerkVaultBoyData->~EventSource();
        BSTSingletonSDMBase_pinstanceS_HUDPerkVaultBoyData = nullptr;
    }
    return BSEventNotifyControl_Continue;
}
}   // namespace ns_BSTGlobalEvent_EventSource_HUDPerkVaultBoyData_ProcessEvent

// @f4 0x140a7fdb0  bscore/BSTGlobalEvent.h:123
namespace ns_BSTGlobalEvent_EventSource_ProcessEvent_BSTValueRequestEvent_ShowingDialogueSpeechChallengeAnim {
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

template <class T0>
class BSTValueRequestEvent;
class ShowingDialogueSpeechChallengeAnim;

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

extern BSTGlobalEvent::EventSource<BSTValueRequestEvent<ShowingDialogueSpeechChallengeAnim > >* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ShowingDialogueSpeechChallengeAnim;  // the singleton, in a static buffer

// src: modding community (Buffout 4 PDB)
template <>
BSEventNotifyControl BSTGlobalEvent::EventSource<BSTValueRequestEvent<ShowingDialogueSpeechChallengeAnim > >::ProcessEvent(KillSDMEvent& arEvent,
                                                                     BSTEventSource<KillSDMEvent>* apEventSource)
{
    apEventSource->UnregisterSink(this);
    if (BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ShowingDialogueSpeechChallengeAnim) {
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ShowingDialogueSpeechChallengeAnim->~EventSource();
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ShowingDialogueSpeechChallengeAnim = nullptr;
    }
    return BSEventNotifyControl_Continue;
}
}   // namespace ns_BSTGlobalEvent_EventSource_ProcessEvent_BSTValueRequestEvent_ShowingDialogueSpeechChallengeAnim

// @f4 0x140a7fdf0  bscore/BSTGlobalEvent.h:123
namespace ns_BSTGlobalEvent_EventSource_ProcessEvent_ShowingVATSCritAnim {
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

template <class T0>
class BSTValueRequestEvent;
class ShowingVATSCritAnim;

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

extern BSTGlobalEvent::EventSource<BSTValueRequestEvent<ShowingVATSCritAnim > >* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ShowingVATSCritAnim;  // the singleton, in a static buffer

// src: modding community (Buffout 4 PDB)
template <>
BSEventNotifyControl BSTGlobalEvent::EventSource<BSTValueRequestEvent<ShowingVATSCritAnim > >::ProcessEvent(KillSDMEvent& arEvent,
                                                                     BSTEventSource<KillSDMEvent>* apEventSource)
{
    apEventSource->UnregisterSink(this);
    if (BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ShowingVATSCritAnim) {
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ShowingVATSCritAnim->~EventSource();
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ShowingVATSCritAnim = nullptr;
    }
    return BSEventNotifyControl_Continue;
}
}   // namespace ns_BSTGlobalEvent_EventSource_ProcessEvent_ShowingVATSCritAnim

// @f4 0x140a7fe30  bscore/BSTGlobalEvent.h:123
namespace ns_BSTGlobalEvent_EventSource_ProcessEvent_ShowingDialogueSpeechChallengeAnim {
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

class ShowingDialogueSpeechChallengeAnim;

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

extern BSTGlobalEvent::EventSource<ShowingDialogueSpeechChallengeAnim >* BSTSingletonSDMBase_pinstanceS_EventSource_ShowingDialogueSpeechChallengeAnim;  // the singleton, in a static buffer

// src: modding community (Buffout 4 PDB)
template <>
BSEventNotifyControl BSTGlobalEvent::EventSource<ShowingDialogueSpeechChallengeAnim >::ProcessEvent(KillSDMEvent& arEvent,
                                                                     BSTEventSource<KillSDMEvent>* apEventSource)
{
    apEventSource->UnregisterSink(this);
    if (BSTSingletonSDMBase_pinstanceS_EventSource_ShowingDialogueSpeechChallengeAnim) {
        BSTSingletonSDMBase_pinstanceS_EventSource_ShowingDialogueSpeechChallengeAnim->~EventSource();
        BSTSingletonSDMBase_pinstanceS_EventSource_ShowingDialogueSpeechChallengeAnim = nullptr;
    }
    return BSEventNotifyControl_Continue;
}
}   // namespace ns_BSTGlobalEvent_EventSource_ProcessEvent_ShowingDialogueSpeechChallengeAnim

// @f4 0x140a7fe70  bscore/BSTGlobalEvent.h:123
namespace ns_BSTGlobalEvent_EventSource_ShowingVATSCritAnim_ProcessEvent {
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

class ShowingVATSCritAnim;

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

extern BSTGlobalEvent::EventSource<ShowingVATSCritAnim >* BSTSingletonSDMBase_pinstanceS_EventSource_ShowingVATSCritAnim;  // the singleton, in a static buffer

// src: modding community (Buffout 4 PDB)
template <>
BSEventNotifyControl BSTGlobalEvent::EventSource<ShowingVATSCritAnim >::ProcessEvent(KillSDMEvent& arEvent,
                                                                     BSTEventSource<KillSDMEvent>* apEventSource)
{
    apEventSource->UnregisterSink(this);
    if (BSTSingletonSDMBase_pinstanceS_EventSource_ShowingVATSCritAnim) {
        BSTSingletonSDMBase_pinstanceS_EventSource_ShowingVATSCritAnim->~EventSource();
        BSTSingletonSDMBase_pinstanceS_EventSource_ShowingVATSCritAnim = nullptr;
    }
    return BSEventNotifyControl_Continue;
}
}   // namespace ns_BSTGlobalEvent_EventSource_ShowingVATSCritAnim_ProcessEvent

// @f4 0x140a7ff20  bscore/BSTValueEvent.h:385
namespace ns_BSTValueEventSource_HUDPerkVaultBoySwfDisplayEvent_QHasValue {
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

// src: reasoned name. An object with a flag at +0x20 guarded by the lock at +0x28.
struct LockedFlagF20L28 {
    char unk00[0x20];
    bool flag;            // 20
    char pad[0x7];
    BSSpinLock lock;      // 28
};

// src: reasoned name (one instance of a template). Reads the flag under the lock.
bool BSTValueEventSource_HUDPerkVaultBoySwfDisplayEvent_QHasValue(LockedFlagF20L28* object)
{
    BSAutoSpinLock locker(&object->lock);
    return object->flag;
}
}   // namespace ns_BSTValueEventSource_HUDPerkVaultBoySwfDisplayEvent_QHasValue

// @f4 0x140a800f0  bscore/bstevent.h:131
namespace ns_BSTEventSource_HUDPerkVaultBoyData_RegisterSink {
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
void BSTEventSource_HUDPerkVaultBoyData_RegisterSink(EventSinkLists* source, void* pSink)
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
}   // namespace ns_BSTEventSource_HUDPerkVaultBoyData_RegisterSink

// @f4 0x140a802a0  bscore/bstevent.h:131
namespace ns_BSTEventSource_RegisterSink_HUDPerkVaultBoySwfDisplayEvent {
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
void BSTEventSource_RegisterSink_HUDPerkVaultBoySwfDisplayEvent(EventSinkLists* source, void* pSink)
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
}   // namespace ns_BSTEventSource_RegisterSink_HUDPerkVaultBoySwfDisplayEvent

// @f4 0x140a80450  bscore/bstevent.h:131
namespace ns_BSTEventSource_ShowingDialogueSpeechChallengeAnim_RegisterSink {
// A list of pointers held in the engine's growable array.
struct EntryList
{
    BSTArrayHeapAllocator storage;   // 00
    BSTArrayBase base;               // 10
};

// Keeps pointers in three lists behind a spin lock: the active list, the
// alternate list used while the flag is set, and the list of pending entries.
struct EntryQueue
{
    BSSpinLock lock;         // 00
    EntryList current;       // 08
    EntryList alternate;     // 20
    EntryList pending;       // 38
    uint8_t useAlternate;    // 50
};

// Waits for the lock and takes it.
void BSSpinLock_Lock(BSSpinLock* lock, uint32_t spinCount);

void BSTEventSource_ShowingDialogueSpeechChallengeAnim_RegisterSink(EntryQueue* queue, void* pSink)
{
    if (!pSink)
        return;

    BSSpinLock_Lock(&queue->lock, 0);
    if (queue->useAlternate > 0)
    {
        EntryList* list = &queue->alternate;
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < list->base.size && index == (uint32_t)-1; ++i)
        {
            if (static_cast<void* const*>(list->storage.data)[i] == pSink)
                index = i;
        }
        if (index == (uint32_t)-1)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(&list->storage);
            index = list->base.AddUninitialized(allocator, list->storage.capacity, sizeof(void*));
            if (index != (uint32_t)-1)
            {
                void** slot = static_cast<void**>(list->storage.data) + index;
                if (slot)
                    *slot = pSink;
            }
        }
    }
    else
    {
        EntryList* list = &queue->current;
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < list->base.size && index == (uint32_t)-1; ++i)
        {
            if (static_cast<void* const*>(list->storage.data)[i] == pSink)
                index = i;
        }
        if (index == (uint32_t)-1)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(&list->storage);
            index = list->base.AddUninitialized(allocator, list->storage.capacity, sizeof(void*));
            if (index != (uint32_t)-1)
            {
                void** slot = static_cast<void**>(list->storage.data) + index;
                if (slot)
                    *slot = pSink;
            }
        }
    }

    EntryList& pending = queue->pending;
    uint32_t pendingCount = pending.base.size;
    uint32_t pendingIndex = (uint32_t)-1;
    for (uint32_t i = 0; i < pendingCount && pendingIndex == (uint32_t)-1; ++i)
    {
        if (static_cast<void* const*>(pending.storage.data)[i] == pSink)
            pendingIndex = i;
    }
    if (pendingIndex != (uint32_t)-1)
    {
        uint32_t tail = pending.base.size - pendingIndex - 1;
        uint32_t count = tail < 1 ? tail : 1;
        pending.base.MoveItems(pending.storage.data, pendingIndex,
            pending.base.size - count, count, sizeof(void*));
        --pending.base.size;
    }

    uint32_t lockCount = queue->lock.lockCount;
    if (lockCount - 1 == 0)
    {
        queue->lock.owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&queue->lock.lockCount, 0, lockCount);
    }
    else
    {
        _InterlockedDecrement((long*)&queue->lock.lockCount);
    }
}
}   // namespace ns_BSTEventSource_ShowingDialogueSpeechChallengeAnim_RegisterSink

// @f4 0x140a80600  bscore/bstevent.h:131
namespace ns_BSTEventSource_ShowingPerkVaultBoyState_RegisterSink {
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
void BSTEventSource_ShowingPerkVaultBoyState_RegisterSink(EventSinkLists* source, void* pSink)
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
}   // namespace ns_BSTEventSource_ShowingPerkVaultBoyState_RegisterSink

// @f4 0x140a807b0  bscore/bstevent.h:131
namespace ns_BSTEventSource_ShowingVATSCritAnim_RegisterSink {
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
void BSTEventSource_ShowingVATSCritAnim_RegisterSink(EventSinkLists* source, void* pSink)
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
}   // namespace ns_BSTEventSource_ShowingVATSCritAnim_RegisterSink

// @f4 0x140a80960  bscore/BSTArray.inl:1146
namespace ns_BSTArray_RemoveFast_HUDPerkVaultBoyData {
void BSTArray_RemoveFast_HUDPerkVaultBoyData(void* storage, uint32_t aiIndex, uint32_t aiHowMany)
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
}   // namespace ns_BSTArray_RemoveFast_HUDPerkVaultBoyData

// @f4 0x140a809c0  bscore/BSTArray.inl:1146
void BSTArray_RemoveFast_BSTValueRequestEvent_ShowingDialogueSpeechChallengeAnim(void* storage, uint32_t first, uint32_t count)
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

// @f4 0x140a80a20  bscore/BSTArray.inl:1146
void BSTArray_RemoveFast_BSTValueRequestEvent_ShowingVATSCritAnim(void* storage, uint32_t first, uint32_t count)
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

// @f4 0x140a80a80  bscore/BSTArray.inl:1146
namespace ns_BSTArray_RemoveFast_BSTEventSink_ShowingDialogueSpeechChallengeAnim {
void BSTArray_RemoveFast_BSTEventSink_ShowingDialogueSpeechChallengeAnim(void* storage, uint32_t aiIndex, uint32_t aiHowMany)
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
}   // namespace ns_BSTArray_RemoveFast_BSTEventSink_ShowingDialogueSpeechChallengeAnim

// @f4 0x140a80ae0  bscore/BSTArray.inl:1146
namespace ns_BSTArray_RemoveFast_BSTEventSink_ShowingVATSCritAnim {
void BSTArray_RemoveFast_BSTEventSink_ShowingVATSCritAnim(void* storage, uint32_t aiIndex, uint32_t aiHowMany)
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
}   // namespace ns_BSTArray_RemoveFast_BSTEventSink_ShowingVATSCritAnim

// @f4 0x140a80b40  bscore/BSTObjectArena.h:105
namespace ns_BSTObjectArena_RemoveHeadPage_HUDPerkVaultBoyData {
extern "C" void BSTObjectArenaHeapAlloc_Deallocate(void* q, void* blk);
struct Block {
    char data[0x300];
    Block* next;
};
struct Queue {
    Block* head;
    Block** tailLink;
    Block* tail;
    Block* freeList;
    char* cur;
    char* first;
};
void BSTObjectArena_RemoveHeadPage_HUDPerkVaultBoyData(Queue* q, bool abFreeMemory) {
    Block* h = q->head;
    Block* next = h->next;
    if (h == q->tail) {
        q->tailLink = &q->head;
        q->cur = 0;
        q->first = 0;
        q->tail = 0;
    } else {
        q->first = (char*)next;
    }
    if (abFreeMemory) {
        BSTObjectArenaHeapAlloc_Deallocate(q, h);
        q->head = next;
    } else {
        h->next = q->freeList;
        q->freeList = q->head;
        q->head = next;
    }
}
}   // namespace ns_BSTObjectArena_RemoveHeadPage_HUDPerkVaultBoyData

// @f4 0x140a80bc0  bscore/BSTObjectArena.h:72
namespace ns_BSTObjectArena_HUDPerkVaultBoyData_BSTObjectArenaHeapAlloc_32_Reserve {
extern "C" void* BSTObjectArenaHeapAlloc_Allocate(void*, uint32_t sz);
struct Block {
    char data[0x300];
    Block* next;
};
struct Queue {
    Block* head;
    Block** tailLink;
    Block* tail;
    Block* freeList;
    char* cur;
    char* first;
    uint32_t count;
};
void* BSTObjectArena_HUDPerkVaultBoyData_BSTObjectArenaHeapAlloc_32_Reserve(Queue* q) {
    Block* t = q->tail;
    if (!t || q->cur == (char*)t + 0x300) {
        Block* blk = q->freeList;
        if (blk) {
            q->freeList = blk->next;
        } else {
            blk = (Block*)BSTObjectArenaHeapAlloc_Allocate(q, 0x308);
        }
        if (blk) {
            blk->next = 0;
            *q->tailLink = blk;
            q->tailLink = &blk->next;
        }
        q->tail = blk;
        q->cur = (char*)blk;
        if (!q->first) {
            q->first = (char*)blk;
        }
    }
    void* slot = q->cur;
    q->count++;
    q->cur += 0x18;
    return slot;
}
}   // namespace ns_BSTObjectArena_HUDPerkVaultBoyData_BSTObjectArenaHeapAlloc_32_Reserve

// @f4 0x140a80c50  bscore/BSTValueEvent.h:367
namespace ns_BSTValueEventSource_HUDPerkVaultBoySwfDisplayEvent_SetValue {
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

void BSTOptional_HUDPerkVaultBoyData_SetValue(void* value, const void* event) throw();      // assigns the optional value from the event
void BSTValueEventSource_HUDPerkVaultBoySwfDisplayEvent_BroadcastEvent(LockedValueFields18* source) throw();          // sends the new value to the sinks

// src: reasoned name (one instance of the BSTValueEventSource<Event> template; which event is not recorded where
// it can be read). Under the lock, stores the value and sends it to the sinks.
void BSTValueEventSource_HUDPerkVaultBoySwfDisplayEvent_SetValue(LockedValueFields18* source, const void* arValue)
{
    BSAutoSpinLock locker(&source->lock);
    BSTOptional_HUDPerkVaultBoyData_SetValue(source->value, arValue);
    BSTValueEventSource_HUDPerkVaultBoySwfDisplayEvent_BroadcastEvent(source);
}
}   // namespace ns_BSTValueEventSource_HUDPerkVaultBoySwfDisplayEvent_SetValue

// @f4 0x140a80cd0  bscore/bstevent.h:166
namespace ns_BSTEventSource_HUDPerkVaultBoyData_UnregisterSink {
extern "C" {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void BSTArray_RemoveFast_HUDPerkVaultBoyData(void* array, uint32_t index, uint32_t count);
}

static inline void LockSpinLock(BSSpinLock& lock, const char* name = nullptr) {
    BSSpinLock_Lock(&lock, name);
}

static inline void UnlockSpinLock(BSSpinLock& lock) {
    long count = static_cast<long>(lock.lockCount);
    if (count - 1 == 0) {
        lock.owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&lock.lockCount, 0, count);
    } else {
        _InterlockedDecrement((long*)&lock.lockCount);
    }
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
            BSTArray_RemoveFast_HUDPerkVaultBoyData(&sinks, sinkIdx, 1);
        }
    }

    uint32_t regIdx = pendingRegisters.Find(pSink);
    if (regIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pendingRegisters.RemoveFast(regIdx);
    }

    UnlockSpinLock(lock);
}
}   // namespace ns_BSTEventSource_HUDPerkVaultBoyData_UnregisterSink

// @f4 0x140a80e70  bscore/bstevent.h:166
namespace ns_BSTEventSource_UnregisterSink_HUDPerkVaultBoySwfDisplayEvent {
extern "C" {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void BSTArray_RemoveFast_BSTValueRequestEvent_HUDPerkVaultBoySwfDisplayEvent(void* array, uint32_t index, uint32_t count);
}

static inline void LockSpinLock(BSSpinLock& lock, const char* name = nullptr) {
    BSSpinLock_Lock(&lock, name);
}

static inline void UnlockSpinLock(BSSpinLock& lock) {
    long count = static_cast<long>(lock.lockCount);
    if (count - 1 == 0) {
        lock.owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&lock.lockCount, 0, count);
    } else {
        _InterlockedDecrement((long*)&lock.lockCount);
    }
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
            BSTArray_RemoveFast_BSTValueRequestEvent_HUDPerkVaultBoySwfDisplayEvent(&sinks, sinkIdx, 1);
        }
    }

    uint32_t regIdx = pendingRegisters.Find(pSink);
    if (regIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pendingRegisters.RemoveFast(regIdx);
    }

    UnlockSpinLock(lock);
}
}   // namespace ns_BSTEventSource_UnregisterSink_HUDPerkVaultBoySwfDisplayEvent

// @f4 0x140a81010  bscore/bstevent.h:166
namespace ns_BSTEventSource_ShowingDialogueSpeechChallengeAnim_UnregisterSink {
extern "C" {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void BSTArray_RemoveFast_BSTEventSink_ShowingDialogueSpeechChallengeAnim(void* array, uint32_t index, uint32_t count);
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
            BSTArray_RemoveFast_BSTEventSink_ShowingDialogueSpeechChallengeAnim(&sinks, sinkIdx, 1);
        }
    }

    uint32_t regIdx = pendingRegisters.Find(pSink);
    if (regIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pendingRegisters.RemoveFast(regIdx);
    }

    UnlockSpinLock(lock);
}
}   // namespace ns_BSTEventSource_ShowingDialogueSpeechChallengeAnim_UnregisterSink

// @f4 0x140a811b0  bscore/bstevent.h:166
namespace ns_BSTEventSource_ShowingPerkVaultBoyState_UnregisterSink {
extern "C" {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void BSTArray_RemoveFast_BSTEventSink_ShowingPerkVaultBoyState(void* array, uint32_t index, uint32_t count);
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
            BSTArray_RemoveFast_BSTEventSink_ShowingPerkVaultBoyState(&sinks, sinkIdx, 1);
        }
    }

    uint32_t regIdx = pendingRegisters.Find(pSink);
    if (regIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pendingRegisters.RemoveFast(regIdx);
    }

    UnlockSpinLock(lock);
}
}   // namespace ns_BSTEventSource_ShowingPerkVaultBoyState_UnregisterSink

// @f4 0x140a81350  bscore/bstevent.h:166
namespace ns_BSTEventSource_ShowingVATSCritAnim_UnregisterSink {
extern "C" {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void BSTArray_RemoveFast_BSTEventSink_ShowingVATSCritAnim(void* array, uint32_t index, uint32_t count);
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
            BSTArray_RemoveFast_BSTEventSink_ShowingVATSCritAnim(&sinks, sinkIdx, 1);
        }
    }

    uint32_t regIdx = pendingRegisters.Find(pSink);
    if (regIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pendingRegisters.RemoveFast(regIdx);
    }

    UnlockSpinLock(lock);
}
}   // namespace ns_BSTEventSource_ShowingVATSCritAnim_UnregisterSink

// @f4 0x142a804c0  bsmain/bspointerhandlemanager.h:615
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_HUDPerkVaultBoyModel {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_HUDPerkVaultBoyModel();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_HUDPerkVaultBoyModel() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_HUDPerkVaultBoyModel);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_HUDPerkVaultBoyModel

// @f4 0x142a804f0  bsmain/bspointerhandlemanager.h:614
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_HUDPerkVaultBoyModel {
void BSReadWriteLock_ctor(void* object);
extern char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock;

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_HUDPerkVaultBoyModel()
{
    BSReadWriteLock_ctor(&BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_HUDPerkVaultBoyModel

// @f4 0x142a80500  bsresource/BSResourceEntryDB.h:534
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

// @f4 0x142a80550  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_HUDPerkVaultBoyModel {
void atexit_atonexit(void* object);
extern char atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_HUDPerkVaultBoyModel;

void init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_HUDPerkVaultBoyModel()
{
    atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_HUDPerkVaultBoyModel);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_HUDPerkVaultBoyModel

// @f4 0x142a80560  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_HUDPerkVaultBoyModel {
void atexit_atonexit(void* object);
extern char atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_HUDPerkVaultBoyModel;

void init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_HUDPerkVaultBoyModel()
{
    atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_HUDPerkVaultBoyModel);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_HUDPerkVaultBoyModel

// @f4 0x142a80570  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_HUDPerkVaultBoyModel[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_HUDPerkVaultBoyModel()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_HUDPerkVaultBoyModel, 0);
}

// @f4 0x142bca800
extern "C" extern NiPtrElem BSTSingletonSDMBase_pinstanceS_Pathing[];

// src: reasoned name (atexit NiPointer array destructor)
void DestroyNiPtrArray() {
    int i = 0x1fffff;
    NiPtrElem* p = BSTSingletonSDMBase_pinstanceS_Pathing;
    for (; i >= 0; --i) {
        --p;
        NiRefObj* obj = p->ptr;
        if (obj && ((_InterlockedExchangeAdd(&obj->refCount, -1) - 1) & 0x3ff) == 0) {
            obj->DeleteThis();
        }
    }
}

// @f4 0x142bca860
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_HUDPerkVaultBoyModel()
{
}

// @f4 0x142bca870
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_HUDPerkVaultBoyModel {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_HUDPerkVaultBoyModel()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_HUDPerkVaultBoyModel
