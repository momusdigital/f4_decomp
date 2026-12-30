// Functions of game/interface/hud/HUDMessagesModel in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <intrin.h>
#include <new>
#include "MemoryManager.h"
#include "BSFixedString.h"
#include "shared/BSTArrayIterator.h"
#include "shared/BSTObjectArenaHeapAlloc.h"
#include "shared/BSTValueEventSourceSingleton.h"
#include "shared/BSTValueState.h"
#include "shared/CanDisplayNextHUDMessage.h"
#include "shared/EntryManager.h"
#include "shared/GlobalEventSourceHolder.h"
#include "shared/HasHUDMessagesEvent.h"
#include "shared/LockFields.h"
#include "shared/ManagedObject.h"
#include "shared/OptionalEventValue.h"
#include "shared/OwnerStandIn.h"
#include "shared/Part.h"
#include "shared/RegisteredObject.h"
#include "BSTEventSink.h"
#include "shared/BSTValueRequestEvent.h"
#include "BSTEventSource.h"
#include "types/HUDInventoryChangeMessageEvent.h"
#include "types/ShowHUDMessageEvent.h"
#include "types/ShowingFeaturedItemVaultBoyEvent.h"
#include "types/ThrottleMessageData.h"
#include "types/BSFixedStringCS.h"
#include "types/HUDModeInitParams.h"
#include "types/HUDMessageDisplayDataEvent.h"
#include "enums/BSEventNotifyControl.h"

// @f4 0x140a486e0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_HUDMessagesModel_lambda_3917b636_operator_call {
extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool HUDMessagesModel_lambda_3917b636_operator_call(uint32_t* key, uint64_t* aHandle) {
    if (*aHandle != 0) {
        BSResource_Streamer_RescheduleEntry_NiNode(&BSTSingletonSDMBase_pinstanceS_BSModelDB->field_0200, *aHandle, *key);
    }
    return false;
}
}   // namespace ns_HUDMessagesModel_lambda_3917b636_operator_call

// @f4 0x140a48730  bsmain/BSQueuedResourceCollection.h:251
namespace ns_HUDMessagesModel_lambda_4b841932_operator_call {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

extern EntryManager* BSTSingletonSDMBase_pinstanceS_BSModelDB;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, Entry* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool HUDMessagesModel_lambda_4b841932_operator_call(void* context, Entry** aHandle)
{
    EntryManager* manager = BSTSingletonSDMBase_pinstanceS_BSModelDB;
    Entry* entry = *aHandle;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace ns_HUDMessagesModel_lambda_4b841932_operator_call

// @f4 0x140a48780  game/interface/hud/HUDMessagesModel.cpp:36
namespace ns_HUDMessagesModel_ctor {
struct ClearHUDMessagesEvent;
struct HUDModeEvent;

template <class E> class BSTEventSource;
template <class E> class BSTEventSource {
public:
    void RegisterSink(BSTEventSink<E>* pSink) throw();
};

namespace BSTGlobalEvent {
template <class E> class EventSource {
public:
    char singletonState[16];
    BSTEventSource<E> source;
};
}

extern char* BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer;
extern BSTGlobalEvent::EventSource<HUDInventoryChangeMessageEvent>* BSTSingletonSDMBase_pinstanceS_HUDInventoryChangeMessageEvent;
extern BSTGlobalEvent::EventSource<ShowHUDMessageEvent>* BSTSingletonSDMBase_pinstanceS_ShowHUDMessageEvent;
extern BSTGlobalEvent::EventSource<ClearHUDMessagesEvent>* BSTSingletonSDMBase_pinstanceS_ClearHUDMessagesEvent;
extern BSTGlobalEvent::EventSource<HUDModeEvent>* BSTSingletonSDMBase_pinstanceS_HUDModeEvent;
extern char BSTSingletonSDMOpStaticBuffer_cBuffer_HUDInventoryChangeMessageEvent[], BSTSingletonSDMOpStaticBuffer_cBuffer_ShowHUDMessageEvent[], BSTSingletonSDMOpStaticBuffer_cBuffer_ClearHUDMessagesEvent[], BSTSingletonSDMOpStaticBuffer_cBuffer_HUDModeEvent[];
extern BSTGlobalEvent::EventSource<HUDInventoryChangeMessageEvent>* BSTGlobalEvent_EventSource_HUDInventoryChangeMessageEvent_ctor(void*, void*) throw();
extern BSTGlobalEvent::EventSource<ShowHUDMessageEvent>* BSTGlobalEvent_EventSource_ShowHUDMessageEvent_ctor(void*, void*) throw();
extern BSTGlobalEvent::EventSource<ClearHUDMessagesEvent>* BSTGlobalEvent_EventSource_ClearHUDMessagesEvent_ctor(void*, void*) throw();
extern BSTGlobalEvent::EventSource<HUDModeEvent>* BSTGlobalEvent_EventSource_HUDModeEvent_ctor(void*, void*) throw();

class LocalEventSource {
public:
    char state[48];
    LocalEventSource() throw();
};
template <class E> class BSTValueEventSink {
public:
    char state[24];
    BSTValueEventSink() throw();
};
class BSTValueEventSink_HUDQuestVaultBoySwfName {
public:
    char state[40];
    BSTValueEventSink_HUDQuestVaultBoySwfName() throw();
};

template <class T, class A, unsigned N> class BSTObjectArena : public A {
    struct Block;
public:
    Block* head;
    Block** tailLink;
    Block* tail;
    Block* freeBlocks;
    T* write;
    T* read;
    unsigned count;
    BSTObjectArena() : head(0), tailLink(&head), tail(0), freeBlocks(0), write(0), read(0), count(0) {}
};

struct ArenaLock : BSSpinLock {
    ArenaLock() {
        owningThread = 0;
        lockCount = 0;
    }
};

namespace nsHUDModes { const HUDModeInitParams& QMessagesModesA() throw(); }
class HUDModes {
public:
    char modes[32];
    HUDModes(const HUDModeInitParams&) throw();
};

class HUDMessagesModel : public BSTEventSink<HUDInventoryChangeMessageEvent>,
                         public BSTEventSink<ShowHUDMessageEvent>,
                         public BSTEventSink<ClearHUDMessagesEvent>,
                         public BSTEventSink<HUDModeEvent> {
public:
    HUDMessagesModel();
    virtual int ProcessEvent(const HUDInventoryChangeMessageEvent&, BSTEventSource<HUDInventoryChangeMessageEvent>*);
    virtual int ProcessEvent(const ShowHUDMessageEvent&, BSTEventSource<ShowHUDMessageEvent>*);
    virtual int ProcessEvent(const ClearHUDMessagesEvent&, BSTEventSource<ClearHUDMessagesEvent>*);
    virtual int ProcessEvent(const HUDModeEvent&, BSTEventSource<HUDModeEvent>*);

    LocalEventSource NextMessageData;
    BSTValueEventSink<CanDisplayNextHUDMessage> CanShowNextMessage;
    BSTValueEventSink_HUDQuestVaultBoySwfName QuestVaultBoySwfName;
    BSTValueEventSink<HasHUDMessagesEvent> HasHUDMessages;
    BSTValueEventSink<ShowingFeaturedItemVaultBoyEvent> ShowingFeaturedItemVaultBoy;
    BSTObjectArena<ThrottleMessageData, BSTObjectArenaHeapAlloc, 8> ThrottleA;
    ArenaLock ThrottleArenaLock;
    BSTObjectArena<ShowHUDMessageEvent, BSTObjectArenaHeapAlloc, 8> QueuedMessagesA;
    ArenaLock QueuedMessagesLock;
    HUDModes MessagesHUDModes;
};

// src: PC_PDB_2019 0x140a48780
HUDMessagesModel::HUDMessagesModel()
    : ThrottleArenaLock(), QueuedMessagesLock(), MessagesHUDModes(nsHUDModes::QMessagesModesA())
{
    if (!BSTSingletonSDMBase_pinstanceS_HUDInventoryChangeMessageEvent)
        BSTSingletonSDMBase_pinstanceS_HUDInventoryChangeMessageEvent = BSTGlobalEvent_EventSource_HUDInventoryChangeMessageEvent_ctor(BSTSingletonSDMOpStaticBuffer_cBuffer_HUDInventoryChangeMessageEvent, BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer + 16);
    BSTSingletonSDMBase_pinstanceS_HUDInventoryChangeMessageEvent->source.RegisterSink(this);
    if (!BSTSingletonSDMBase_pinstanceS_ShowHUDMessageEvent)
        BSTSingletonSDMBase_pinstanceS_ShowHUDMessageEvent = BSTGlobalEvent_EventSource_ShowHUDMessageEvent_ctor(BSTSingletonSDMOpStaticBuffer_cBuffer_ShowHUDMessageEvent, BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer + 16);
    BSTSingletonSDMBase_pinstanceS_ShowHUDMessageEvent->source.RegisterSink(this);
    if (!BSTSingletonSDMBase_pinstanceS_ClearHUDMessagesEvent)
        BSTSingletonSDMBase_pinstanceS_ClearHUDMessagesEvent = BSTGlobalEvent_EventSource_ClearHUDMessagesEvent_ctor(BSTSingletonSDMOpStaticBuffer_cBuffer_ClearHUDMessagesEvent, BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer + 16);
    BSTSingletonSDMBase_pinstanceS_ClearHUDMessagesEvent->source.RegisterSink(this);
    if (!BSTSingletonSDMBase_pinstanceS_HUDModeEvent)
        BSTSingletonSDMBase_pinstanceS_HUDModeEvent = BSTGlobalEvent_EventSource_HUDModeEvent_ctor(BSTSingletonSDMOpStaticBuffer_cBuffer_HUDModeEvent, BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer + 16);
    BSTSingletonSDMBase_pinstanceS_HUDModeEvent->source.RegisterSink(this);
}
}   // namespace ns_HUDMessagesModel_ctor

// @f4 0x140a48f80  game/interface/hud/HUDMessagesModel.cpp:98
namespace ns_HUDMessagesModel_ProcessEvent_HUDInventoryChangeMessageEvent {
enum BSEventNotifyControl
{
    kEventNotifyContinue = 0
};

struct TESBoundObject;


struct HUDInventoryChangeMessageEvent
{
    enum ItemChangeType
    {
        kItemAdded = 0
    };

    TESBoundObject* pBoundObject;
    BSFixedStringCS FullDisplayName;
    unsigned int Count;
    ItemChangeType eChangeType;
};


class FixedStringBuffer260
{
public:
    char acBuffer[260];
    const char* pData;
    uint16_t sLen;
    uint16_t sMaxLen;
};

int FormatFixedString260(FixedStringBuffer260* apBuffer, const char* apFormat, ...);

namespace SendHUDMessage
{
    void ShowHUDMessage(const char* apText, const char* apSound, bool abForce, bool abShowInMenu);
}

struct InventoryAudioHandler
{
    void** vtable;
};

typedef void (__fastcall *PlayInventorySoundFn)(InventoryAudioHandler* apSelf, TESBoundObject* apObject, bool abAdded, uint32_t auiFlags);

extern "C" const char* sRemoveItemfromInventory_uValue_str;
extern "C" const char* sAddItemtoInventory_uValue_str;
extern "C" InventoryAudioHandler* pPlayer_2;

extern "C" bool PlayerCharacter_ScopedInventoryChangeMessageContext_IsMessageSuppressed();
extern "C" bool PlayerCharacter_ScopedInventoryChangeMessageContext_IsAudioSuppressed();

class HUDMessagesModel
{
private:
    virtual BSEventNotifyControl ProcessEvent(
        HUDInventoryChangeMessageEvent const& arEvent,
        BSTEventSource<HUDInventoryChangeMessageEvent>* apSource);
};

// src: PC_PDB_2019 0x140a48f80
BSEventNotifyControl HUDMessagesModel::ProcessEvent(
    HUDInventoryChangeMessageEvent const& arEvent,
    BSTEventSource<HUDInventoryChangeMessageEvent>* apSource)
{
    (void)apSource;

    if (!PlayerCharacter_ScopedInventoryChangeMessageContext_IsMessageSuppressed())
    {
        bool bAdded = (arEvent.eChangeType == HUDInventoryChangeMessageEvent::kItemAdded);
        const char* pSuffix = bAdded ? sAddItemtoInventory_uValue_str : sRemoveItemfromInventory_uValue_str;
        const char* pName = arEvent.FullDisplayName.QString();

        FixedStringBuffer260 messageString;
        messageString.pData = 0;
        messageString.sLen = 0;
        messageString.sMaxLen = 0;

        if (arEvent.Count > 1)
        {
            FormatFixedString260(&messageString, "%s (%u) %s", pName, arEvent.Count, pSuffix);
        }
        else
        {
            FormatFixedString260(&messageString, "%s %s", pName, pSuffix);
        }

        const char* pText = messageString.pData ? messageString.pData : "";
        SendHUDMessage::ShowHUDMessage(pText, 0, true, true);

        if (!PlayerCharacter_ScopedInventoryChangeMessageContext_IsAudioSuppressed())
        {
            InventoryAudioHandler* pHandler = pPlayer_2;
            ((PlayInventorySoundFn)pHandler->vtable[0xc6])(pHandler, arEvent.pBoundObject, bAdded, 0);
        }
    }

    return kEventNotifyContinue;
}
}   // namespace ns_HUDMessagesModel_ProcessEvent_HUDInventoryChangeMessageEvent

// @f4 0x140a491a0  game/interface/hud/HUDMessagesModel.cpp:144
namespace ns_HUDMessagesModel_ProcessEvent_ClearHUDMessagesEvent {
extern void BSTObjectArenaHeapAlloc_Deallocate(void *queue, void *block);
template <class Element, unsigned Capacity> struct PageQueue {
  struct Page {
    Element items[Capacity];
    Page *next;
  };
  Page *first;
  Page **appendLink;
  Page *last;
  Page *spare;
  Element *write;
  Element *read;
  unsigned count;

  void reset() {
    appendLink = &first;
    last = 0;
    write = 0;
    read = 0;
  }
  void releaseFirst() {
    Page *page = first;
    Page *next = first->next;
    if (page == last) {
      write = 0;
      read = 0;
      appendLink = &first;
      last = 0;
    } else
      read = next->items;
    BSTObjectArenaHeapAlloc_Deallocate(this, first);
    first = next;
  }
};

inline void unlock(BSSpinLock &lock) {
  long *count = (long*)&lock.lockCount;
  long previous = *count;
  if (previous - 1 == 0) {
    lock.owningThread = 0;
    _mm_mfence();
    _InterlockedCompareExchange(count, 0, previous);
  } else {
    _InterlockedDecrement(count);
  }
}
extern void BSSpinLock_Lock(BSSpinLock *, unsigned);
struct QueueLock {
  BSSpinLock *mutex;
  QueueLock(BSSpinLock &lock) : mutex(&lock) { BSSpinLock_Lock(mutex, 0); }
  void release() {
    if (mutex)
      unlock(*mutex);
  }
};
extern void BSFixedString_dtor(BSFixedString *);
struct Message {
  BSFixedString text;
  unsigned long long display[2];
  void destroy() { BSFixedString_dtor(&text); }
};
struct IconMessage {
  BSFixedString text, icon;
  unsigned long long display;
  void destroy() {
    BSFixedString_dtor(&icon);
    BSFixedString_dtor(&text);
  }
};
struct MessageState;
extern void BSTValueEventSource_HUDMessageDisplayDataEvent_ClearValueIfHasValue(MessageState *);

template <class T> struct MessageQueue : PageQueue<T, 8> {
  BSSpinLock lock;
};
struct MessageState {
  char data[0xa0];
};
struct HUDMessagesModel {
  char modelBase[0x10];
  MessageState state;
  MessageQueue<Message> messages;
  MessageQueue<IconMessage> iconMessages;
};

unsigned HUDMessagesModel_ProcessEvent_ClearHUDMessagesEvent(HUDMessagesModel *model) {
  {
    QueueLock guard(model->messages.lock);
    MessageQueue<Message> &queue = model->messages;

    while (queue.count) {
      queue.read->destroy();
      if (++queue.read >= queue.first->items + 8)
        queue.releaseFirst();
      --queue.count;
    }
    while (queue.first)
      queue.releaseFirst();
    queue.reset();
    while (queue.spare) {
      PageQueue<Message, 8>::Page *next = queue.spare->next;
      BSTObjectArenaHeapAlloc_Deallocate(&queue, queue.spare);
      queue.spare = next;
    }

    guard.release();
  }
  {
    QueueLock guard(model->iconMessages.lock);
    MessageQueue<IconMessage> &queue = model->iconMessages;

    while (queue.count) {
      queue.read->destroy();
      if (++queue.read >= queue.first->items + 8)
        queue.releaseFirst();
      --queue.count;
    }
    while (queue.first)
      queue.releaseFirst();
    queue.reset();
    while (queue.spare) {
      PageQueue<IconMessage, 8>::Page *next = queue.spare->next;
      BSTObjectArenaHeapAlloc_Deallocate(&queue, queue.spare);
      queue.spare = next;
    }

    guard.release();
  }
  BSTValueEventSource_HUDMessageDisplayDataEvent_ClearValueIfHasValue(&model->state);
  return Continue;
}
}   // namespace ns_HUDMessagesModel_ProcessEvent_ClearHUDMessagesEvent

// @f4 0x140a49400  game/interface/hud/HUDMessagesModel.cpp:160
class ForwardedItem;

// src: reasoned name. An object with a collection at +0x128.
struct CollectionAt128 {
    char unk00[0x128];
    char collection[1];  // 128
};

void HUDModes_OnHUDModesChanged(void* collection, ForwardedItem* item);  // adds the item to the collection

// src: reasoned name (one instance of a handler template). Adds the held item to the collection at +0x128 and
// returns 0.
uint32_t HUDMessagesModel_ProcessEvent_HUDModeEvent(CollectionAt128* object, ForwardedItem** item)
{
    HUDModes_OnHUDModesChanged(object->collection, *item);
    return 0;
}

// @f4 0x140a49680  bsmain/BSQueuedResourceCollection.h:216
namespace ns_HUDMessagesModel_lambda_d1c962d8_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool HUDMessagesModel_lambda_d1c962d8_operator_call(const uint32_t& key, void* const& aHandle)
{
    if (aHandle) {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB) + 0x200, aHandle, key);
    }
    return false;
}
}   // namespace ns_HUDMessagesModel_lambda_d1c962d8_operator_call

// @f4 0x140a49700  bsmain/BSQueuedResourceCollection.h:216
namespace ns_HUDMessagesModel_lambda_cfff7564_operator_call {
extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool HUDMessagesModel_lambda_cfff7564_operator_call(uint32_t* key, uint64_t* aHandle) {
    if (*aHandle != 0) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(&BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB->field_0200, *aHandle, *key);
    }
    return false;
}
}   // namespace ns_HUDMessagesModel_lambda_cfff7564_operator_call

// @f4 0x140a49790  bsmain/BSQueuedResourceCollection.h:251
namespace ns_HUDMessagesModel_lambda_c5f70afb_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool HUDMessagesModel_lambda_c5f70afb_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_HUDMessagesModel_lambda_c5f70afb_operator_call

// @f4 0x140a497e0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_HUDMessagesModel_lambda_c5f70afb_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool HUDMessagesModel_lambda_c5f70afb_helper_func_cdecl(ManagedObject* const& aHandle)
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
}   // namespace ns_HUDMessagesModel_lambda_c5f70afb_helper_func_cdecl

// @f4 0x140a49860  bsmain/BSQueuedResourceCollection.h:251
namespace ns_HUDMessagesModel_lambda_e228c5e9_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool HUDMessagesModel_lambda_e228c5e9_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_HUDMessagesModel_lambda_e228c5e9_operator_call

// @f4 0x140a49880  bsmain/BSQueuedResourceCollection.h:251
namespace ns_HUDMessagesModel_lambda_e228c5e9_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* manager, void* object);

// Hands the object to the global manager and reports success.
bool HUDMessagesModel_lambda_e228c5e9_helper_func_cdecl(void* aHandle) {
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_HUDMessagesModel_lambda_e228c5e9_helper_func_cdecl

// @f4 0x140a49930  bscore/bstarrayalg.h:197
namespace ns_Find_HUDInventoryChangeMessageEvent_ArrayEqualFunctor {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t Find_HUDInventoryChangeMessageEvent_ArrayEqualFunctor(BSTPointerArray* arArray, void* const* arValue, uint32_t aiStartIndex) {
    int32_t index = -1;
    for (uint32_t i = aiStartIndex; i < arArray->base.size && index == -1; ++i) {
        if (static_cast<void**>(arArray->allocator.data)[i] == *arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_HUDInventoryChangeMessageEvent_ArrayEqualFunctor

// @f4 0x140a49980  bscore/bstarrayalg.h:220
namespace ns_Find_BSTEventSink_HUDInventoryChangeMessageEvent {
struct TrackedObject;

// BSTArray<TrackedObject*>: the shared heap block followed by the element count.
struct ObjectArray : BSTArrayHeapAllocator, BSTArrayBase
{
    TrackedObject** items() const { return static_cast<TrackedObject**>(data); }

    uint32_t Find_BSTEventSink_HUDInventoryChangeMessageEvent(TrackedObject* const& object) const;
};

// Index of the first slot holding object, or 0xffffffff.
uint32_t ObjectArray::Find_BSTEventSink_HUDInventoryChangeMessageEvent(TrackedObject* const& arValue) const
{
    uint32_t index = 0xffffffff;
    for (uint32_t i = 0; i < size && index == 0xffffffff; ++i)
    {
        if (items()[i] == arValue)
            index = i;
    }
    return index;
}
}   // namespace ns_Find_BSTEventSink_HUDInventoryChangeMessageEvent

// @f4 0x140a499d0  bscore/bstarrayalg.h:197
namespace ns_Find_ShowHUDMessageEvent_ArrayEqualFunctor {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t Find_ShowHUDMessageEvent_ArrayEqualFunctor(BSTPointerArray* arArray, void* const* arValue, uint32_t aiStartIndex) {
    int32_t index = -1;
    for (uint32_t i = aiStartIndex; i < arArray->base.size && index == -1; ++i) {
        if (static_cast<void**>(arArray->allocator.data)[i] == *arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_ShowHUDMessageEvent_ArrayEqualFunctor

// @f4 0x140a49a20  bscore/bstarrayalg.h:220
namespace ns_Find_BSTEventSink_ShowHUDMessageEvent {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t Find_BSTEventSink_ShowHUDMessageEvent(PointerArray* arArray, void* const& arValue)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < arArray->size && index == -1; ++i) {
        if (arArray->elements[i] == arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTEventSink_ShowHUDMessageEvent

// @f4 0x140a49a70  bscore/BSTObjectArena.h:401
namespace ns_BSTObjectArena_ForEach_lambda_8eb1f9c2 {
struct Object {
    void* value;
    uint64_t unk08;
    uint64_t unk10;
};

struct Chunk {
    Object entries[8];
    Chunk* next;
};

struct Queue {
    Chunk* chunk;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    Object* cursor;
    uint32_t remaining;
};

struct SearchContext {
    uint8_t* found;
    void** needle;
};

uint32_t BSTObjectArena_ForEach_ThrottleMessageData(Queue* queue, SearchContext* aFunctor)
{
    uint32_t result = 1;
    Chunk* chunk = queue->chunk;
    uint32_t remaining = queue->remaining;
    Object* cursor = queue->cursor;
    Object* bufferEnd = chunk->entries + 8;

    while (remaining != 0)
    {
        --remaining;
        if (result != 1)
            break;

        void* needle = *aFunctor->needle;
        bool equal = cursor->value == needle;
        *aFunctor->found = equal;
        result = (*aFunctor->found == 0);

        ++cursor;
        if (cursor >= bufferEnd)
        {
            chunk = chunk->next;
            if (chunk != 0)
            {
                cursor = chunk->entries;
                bufferEnd = chunk->entries + 8;
            }
        }
    }

    return result;
}
}   // namespace ns_BSTObjectArena_ForEach_lambda_8eb1f9c2

// @f4 0x140a49b60  bscore/bstsingleton.h:186
namespace ns_BSTSingletonSDM_InitSDM_HUDInventoryChangeMessageEvent {
struct LazyStatic;
struct LazyResult;
struct LazyArgument;

LazyResult* BSTGlobalEvent_EventSource_HUDInventoryChangeMessageEvent_ctor(LazyStatic* object, LazyArgument* argument);  // sets up the static object

extern LazyStatic BSTSingletonSDMOpStaticBuffer_cBuffer_HUDInventoryChangeMessageEvent;   // the static object
extern LazyResult* BSTSingletonSDMBase_pinstanceS_HUDInventoryChangeMessageEvent;  // the cached result

// src: reasoned name (one instance of a lazy initializer). Sets up the static object with the argument the first
// time.
void BSTSingletonSDM_InitSDM_HUDInventoryChangeMessageEvent(LazyArgument* aArg1)
{
    if (!BSTSingletonSDMBase_pinstanceS_HUDInventoryChangeMessageEvent) {
        BSTSingletonSDMBase_pinstanceS_HUDInventoryChangeMessageEvent = BSTGlobalEvent_EventSource_HUDInventoryChangeMessageEvent_ctor(&BSTSingletonSDMOpStaticBuffer_cBuffer_HUDInventoryChangeMessageEvent, aArg1);
    }
}
}   // namespace ns_BSTSingletonSDM_InitSDM_HUDInventoryChangeMessageEvent

// @f4 0x140a49b90  bscore/bstsingleton.h:186
namespace ns_BSTSingletonSDM_InitSDM_ShowHUDMessageEvent {
struct LazyStatic;
struct LazyResult;
struct LazyArgument;

LazyResult* BSTGlobalEvent_EventSource_ShowHUDMessageEvent_ctor(LazyStatic* object, LazyArgument* argument);  // sets up the static object

extern LazyStatic BSTSingletonSDMOpStaticBuffer_cBuffer_ShowHUDMessageEvent;   // the static object
extern LazyResult* BSTSingletonSDMBase_pinstanceS_ShowHUDMessageEvent;  // the cached result

// src: reasoned name (one instance of a lazy initializer). Sets up the static object with the argument the first
// time.
void BSTSingletonSDM_InitSDM_ShowHUDMessageEvent(LazyArgument* aArg1)
{
    if (!BSTSingletonSDMBase_pinstanceS_ShowHUDMessageEvent) {
        BSTSingletonSDMBase_pinstanceS_ShowHUDMessageEvent = BSTGlobalEvent_EventSource_ShowHUDMessageEvent_ctor(&BSTSingletonSDMOpStaticBuffer_cBuffer_ShowHUDMessageEvent, aArg1);
    }
}
}   // namespace ns_BSTSingletonSDM_InitSDM_ShowHUDMessageEvent

// @f4 0x140a49bc0  bscore/bstsingleton.h:111
namespace ns_BSTSingletonSDMBase_InitSDM_HUDInventoryChangeMessageEvent {
struct LazyStatic;
struct LazyResult;
struct LazyArgument;

LazyResult* BSTGlobalEvent_EventSource_HUDInventoryChangeMessageEvent_ctor(LazyStatic* object, LazyArgument* argument);  // sets up the static object

extern LazyStatic BSTSingletonSDMOpStaticBuffer_cBuffer_HUDInventoryChangeMessageEvent;   // the static object
extern LazyResult* BSTSingletonSDMBase_pinstanceS_HUDInventoryChangeMessageEvent;  // the cached result

// src: reasoned name (one instance of a lazy initializer). Sets up the static object with the argument the first
// time.
void BSTSingletonSDMBase_InitSDM_HUDInventoryChangeMessageEvent(LazyArgument* aArg1)
{
    if (!BSTSingletonSDMBase_pinstanceS_HUDInventoryChangeMessageEvent) {
        BSTSingletonSDMBase_pinstanceS_HUDInventoryChangeMessageEvent = BSTGlobalEvent_EventSource_HUDInventoryChangeMessageEvent_ctor(&BSTSingletonSDMOpStaticBuffer_cBuffer_HUDInventoryChangeMessageEvent, aArg1);
    }
}
}   // namespace ns_BSTSingletonSDMBase_InitSDM_HUDInventoryChangeMessageEvent

// @f4 0x140a49bf0  bscore/bstsingleton.h:111
namespace ns_BSTSingletonSDMBase_InitSDM_ShowHUDMessageEvent {
struct LazyStatic;
struct LazyResult;
struct LazyArgument;

LazyResult* BSTGlobalEvent_EventSource_ShowHUDMessageEvent_ctor(LazyStatic* object, LazyArgument* argument);  // sets up the static object

extern LazyStatic BSTSingletonSDMOpStaticBuffer_cBuffer_ShowHUDMessageEvent;   // the static object
extern LazyResult* BSTSingletonSDMBase_pinstanceS_ShowHUDMessageEvent;  // the cached result

// src: reasoned name (one instance of a lazy initializer). Sets up the static object with the argument the first
// time.
void BSTSingletonSDMBase_InitSDM_ShowHUDMessageEvent(LazyArgument* aArg1)
{
    if (!BSTSingletonSDMBase_pinstanceS_ShowHUDMessageEvent) {
        BSTSingletonSDMBase_pinstanceS_ShowHUDMessageEvent = BSTGlobalEvent_EventSource_ShowHUDMessageEvent_ctor(&BSTSingletonSDMOpStaticBuffer_cBuffer_ShowHUDMessageEvent, aArg1);
    }
}
}   // namespace ns_BSTSingletonSDMBase_InitSDM_ShowHUDMessageEvent

// @f4 0x140a49c20  bscore/bstarrayalg.h:305
namespace ns_IsInArray_HUDInventoryChangeMessageEvent_ArrayEqualFunctor {
// Element array with the engine's heap block at offset 0 and the element count at offset 0x10.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Returns whether the array holds an element equal to the key.
bool IsInArray_HUDInventoryChangeMessageEvent_ArrayEqualFunctor(PointerArray* arArray, void** arValue) {
    int index = -1;
    for (uint32_t i = 0; i < arArray->base.size && index == -1; ++i) {
        if (static_cast<void**>(arArray->allocator.data)[i] == *arValue) {
            index = i;
        }
    }
    return index != -1;
}
}   // namespace ns_IsInArray_HUDInventoryChangeMessageEvent_ArrayEqualFunctor

// @f4 0x140a49c80  bscore/bstarrayalg.h:310
namespace ns_IsInArray_BSTEventSink_HUDInventoryChangeMessageEvent {
// Element array with the engine's heap block at offset 0 and the element count at offset 0x10.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Returns whether the array holds an element equal to the key.
bool IsInArray_BSTEventSink_HUDInventoryChangeMessageEvent(PointerArray* arArray, void** arValue) {
    int index = -1;
    for (uint32_t i = 0; i < arArray->base.size && index == -1; ++i) {
        if (static_cast<void**>(arArray->allocator.data)[i] == *arValue) {
            index = i;
        }
    }
    return index != -1;
}
}   // namespace ns_IsInArray_BSTEventSink_HUDInventoryChangeMessageEvent

// @f4 0x140a49ce0  bscore/bstarrayalg.h:305
namespace ns_IsInArray_ShowHUDMessageEvent_ArrayEqualFunctor {
// Element array with the engine's heap block at offset 0 and the element count at offset 0x10.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Returns whether the array holds an element equal to the key.
bool IsInArray_ShowHUDMessageEvent_ArrayEqualFunctor(PointerArray* arArray, void** arValue) {
    int index = -1;
    for (uint32_t i = 0; i < arArray->base.size && index == -1; ++i) {
        if (static_cast<void**>(arArray->allocator.data)[i] == *arValue) {
            index = i;
        }
    }
    return index != -1;
}
}   // namespace ns_IsInArray_ShowHUDMessageEvent_ArrayEqualFunctor

// @f4 0x140a49d40  bscore/bstarrayalg.h:310
namespace ns_IsInArray_BSTEventSink_ShowHUDMessageEvent {
struct Object;

struct ObjectArray
{
    Object** entries;
    uint32_t capacity;
    uint32_t allocationFlags;
    uint32_t count;

    uint32_t Find(Object* const& object) const
    {
        const uint32_t length = count;
        uint32_t found = UINT32_MAX;
        uint32_t index = 0;
        if (length)
        {
            size_t offset = 0;
            do
            {
                if (found != UINT32_MAX)
                    break;
                Object* const* slot = reinterpret_cast<Object* const*>(
                    reinterpret_cast<const char*>(entries) + offset);
                if (*slot == object)
                    found = index;
                ++index;
                offset += sizeof(*entries);
            } while (index < length);
        }
        return found;
    }

    bool IsInArray_BSTEventSink_ShowHUDMessageEvent(Object* const& object) const;
};

bool ObjectArray::IsInArray_BSTEventSink_ShowHUDMessageEvent(Object* const& arValue) const
{
    return Find(arValue) != UINT32_MAX;
}
}   // namespace ns_IsInArray_BSTEventSink_ShowHUDMessageEvent

// @f4 0x140a49da0  bscore/BSTGlobalEvent.h:86
namespace ns_BSTGlobalEvent_Notify_BSTValueRequestEvent_CanDisplayNextHUDMessage {
struct Manager {
    char pad00[0x10];
    char items[1];  // 10
};

struct Source {
    char pad00[0x10];
    char data[1];   // 10
};

// The lazily created manager, the source it is built from, and the creator.
extern Manager* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_CanDisplayNextHUDMessage;
extern Source* BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer;
extern char BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_CanDisplayNextHUDMessage[];
Manager* BSTGlobalEvent_EventSource_ctor_CanDisplayNextHUDMessage(void* storage, void* source);
void BSTEventSource_BSTValueRequestEvent_CanDisplayNextHUDMessage_Notify(void* items, void* item);

// Add `item` to the manager, creating the manager on first use.
void BSTGlobalEvent_Notify_BSTValueRequestEvent_CanDisplayNextHUDMessage(void* arEvent)
{
    Manager* manager = BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_CanDisplayNextHUDMessage;
    if (manager == NULL)
    {
        manager = BSTGlobalEvent_EventSource_ctor_CanDisplayNextHUDMessage(BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_CanDisplayNextHUDMessage, BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer->data);
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_CanDisplayNextHUDMessage = manager;
    }
    BSTEventSource_BSTValueRequestEvent_CanDisplayNextHUDMessage_Notify(manager->items, arEvent);
}
}   // namespace ns_BSTGlobalEvent_Notify_BSTValueRequestEvent_CanDisplayNextHUDMessage

// @f4 0x140a49df0  bscore/BSTGlobalEvent.h:86
namespace ns_BSTGlobalEvent_Notify_BSTValueRequestEvent_HasHUDMessagesEvent {
struct Pool;
struct Item;

// An object whose working part sits at +0x10.  src: reasoned name
struct Owner {
    char unknown000[0x10];
    Part part;
};

extern Owner* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HasHUDMessagesEvent;
extern Owner* BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer;
extern Pool BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_HasHUDMessagesEvent;
Owner* BSTGlobalEvent_EventSource_BSTValueRequestEvent_HasHUDMessagesEvent_ctor(Pool* pool, Part* part);
void BSTEventSource_BSTValueRequestEvent_HasHUDMessagesEvent_Notify(Part* part, Item* item);

// Creates the global on first use, then hands it the item.
void BSTGlobalEvent_Notify_BSTValueRequestEvent_HasHUDMessagesEvent(Item* arEvent)
{
    if (!BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HasHUDMessagesEvent)
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HasHUDMessagesEvent = BSTGlobalEvent_EventSource_BSTValueRequestEvent_HasHUDMessagesEvent_ctor(&BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_HasHUDMessagesEvent, &BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer->part);
    BSTEventSource_BSTValueRequestEvent_HasHUDMessagesEvent_Notify(&BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HasHUDMessagesEvent->part, arEvent);
}
}   // namespace ns_BSTGlobalEvent_Notify_BSTValueRequestEvent_HasHUDMessagesEvent

// @f4 0x140a49e40  bscore/BSTGlobalEvent.h:86
namespace ns_BSTGlobalEvent_Notify_HUDMessageDisplayDataEvent {
struct EventSink;

struct EventSource
{
    uint32_t lockOwner;
    uint32_t lockDepth;
};

struct EventRegistry
{
    const void* dispatch;
    void* shutdownListener;
    EventSource source;
};

extern EventRegistry* BSTSingletonSDMBase_pinstanceS_EventSource_HUDMessageDisplayDataEvent;
extern EventRegistry* BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer;
extern EventRegistry BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_HUDMessageDisplayDataEvent;

EventRegistry* BSTGlobalEvent_EventSource_HUDMessageDisplayDataEvent_ctor(EventRegistry* storage, EventSource* shutdownEvents);
void BSTEventSource_HUDMessageDisplayDataEvent_Notify(EventSource* source, EventSink* sink);

void BSTGlobalEvent_Notify_HUDMessageDisplayDataEvent(EventSink* arEvent)
{
    EventRegistry* registry = BSTSingletonSDMBase_pinstanceS_EventSource_HUDMessageDisplayDataEvent;
    if (!registry)
        BSTSingletonSDMBase_pinstanceS_EventSource_HUDMessageDisplayDataEvent = registry = BSTGlobalEvent_EventSource_HUDMessageDisplayDataEvent_ctor(&BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_HUDMessageDisplayDataEvent, &BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer->source);

    BSTEventSource_HUDMessageDisplayDataEvent_Notify(&registry->source, arEvent);
}
}   // namespace ns_BSTGlobalEvent_Notify_HUDMessageDisplayDataEvent

// @f4 0x140a49e90  bscore/BSTGlobalEvent.h:58
namespace ns_BSTGlobalEvent_RegisterSink_HUDInventoryChangeMessageEvent {
// src: RTTI (??_7?$BSTEventSink@UKillSDMEvent@BSTGlobalEvent@@@@6B@) - lazy-initialised KillSDMEvent sink.
struct KillSDMEvent;

// Stand-in for the object constructed by BSTGlobalEvent_EventSource_HUDInventoryChangeMessageEvent_ctor. Only the fields needed here are declared.
struct KillSDMSink {
    void* vtable;       // +0x00
    int unk08;          // +0x08
    int unk0c;          // +0x0c
    BSSpinLock lock;    // +0x10
};

// src: RTTI (BSTGlobalEvent) - the owning global-event object, allocated elsewhere.
struct GlobalEventOwner;
extern void* BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer;

// The cached singleton and its in-place storage.
extern KillSDMSink* BSTSingletonSDMBase_pinstanceS_HUDInventoryChangeMessageEvent;
extern KillSDMSink BSTSingletonSDMOpStaticBuffer_cBuffer_HUDInventoryChangeMessageEvent;

extern "C" KillSDMSink* BSTGlobalEvent_EventSource_HUDInventoryChangeMessageEvent_ctor(KillSDMSink* obj, void* owner);
extern "C" void BSTEventSource_HUDInventoryChangeMessageEvent_RegisterSink(BSSpinLock* lock, KillSDMEvent* event);

void BSTGlobalEvent_RegisterSink_HUDInventoryChangeMessageEvent(KillSDMEvent* apSink)
{
    KillSDMSink* sink = BSTSingletonSDMBase_pinstanceS_HUDInventoryChangeMessageEvent;
    if (!sink) {
        sink = BSTGlobalEvent_EventSource_HUDInventoryChangeMessageEvent_ctor(&BSTSingletonSDMOpStaticBuffer_cBuffer_HUDInventoryChangeMessageEvent, (char*)BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer + 0x10);
        BSTSingletonSDMBase_pinstanceS_HUDInventoryChangeMessageEvent = sink;
    }
    BSTEventSource_HUDInventoryChangeMessageEvent_RegisterSink(&sink->lock, apSink);
}
}   // namespace ns_BSTGlobalEvent_RegisterSink_HUDInventoryChangeMessageEvent

// @f4 0x140a49f30  bscore/BSTGlobalEvent.h:58
namespace ns_BSTGlobalEvent_RegisterSink_HUDMessagesModel {
struct Manager {
    char pad00[0x10];
    char items[1];  // 10
};

struct Source {
    char pad00[0x10];
    char data[1];   // 10
};

// The lazily created manager, the source it is built from, and the creator.
extern Manager* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HUDMessageDisplayDataEvent;
extern Source* BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer;
extern char BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_HUDMessageDisplayDataEvent[];
Manager* BSTGlobalEvent_EventSource_ctor_HUDMessageDisplayDataEvent(void* storage, void* source);
void BSTEventSource_RegisterSink_HUDMessageDisplayDataEvent(void* items, void* item);

// Add `item` to the manager, creating the manager on first use.
void BSTGlobalEvent_RegisterSink_HUDMessagesModel(void* apSink)
{
    Manager* manager = BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HUDMessageDisplayDataEvent;
    if (manager == NULL)
    {
        manager = BSTGlobalEvent_EventSource_ctor_HUDMessageDisplayDataEvent(BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_HUDMessageDisplayDataEvent, BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer->data);
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HUDMessageDisplayDataEvent = manager;
    }
    BSTEventSource_RegisterSink_HUDMessageDisplayDataEvent(manager->items, apSink);
}
}   // namespace ns_BSTGlobalEvent_RegisterSink_HUDMessagesModel

// @f4 0x140a4a0d0  bscore/BSTArray.inl:43
namespace ns_BSTArray_ctor_BSTEventSink_HUDInventoryChangeMessageEvent {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_BSTEventSink_HUDInventoryChangeMessageEvent(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_ctor_BSTEventSink_HUDInventoryChangeMessageEvent

// @f4 0x140a4a0f0  bscore/BSTArray.inl:43
namespace ns_BSTArray_BSTEventSink_ShowHUDMessageEvent_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_BSTEventSink_ShowHUDMessageEvent_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_BSTEventSink_ShowHUDMessageEvent_BSTArrayHeapAllocator_ctor

// @f4 0x140a4a1c0  bscore/bstevent.h:126
namespace ns_BSTEventSource_HUDInventoryChangeMessageEvent_ctor {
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
struct LockedLists140A4A1C0 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140A4A1C0();
};

// Starts unlocked with empty lists.
LockedLists140A4A1C0::LockedLists140A4A1C0() : flag(false)
{
}
}   // namespace ns_BSTEventSource_HUDInventoryChangeMessageEvent_ctor

// @f4 0x140a4a230  bscore/bstevent.h:126
namespace ns_BSTEventSource_ShowHUDMessageEvent_ctor {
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
struct LockedLists140A4A230 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140A4A230();
};

// Starts unlocked with empty lists.
LockedLists140A4A230::LockedLists140A4A230() : flag(false)
{
}
}   // namespace ns_BSTEventSource_ShowHUDMessageEvent_ctor

// @f4 0x140a4a2e0  bscore/BSTOptional.h:155
namespace ns_BSTOptional_ShowHUDMessageEvent_ctor_HUDMessagesModel {
extern "C" void BSFixedString_ctor_2(void* self, const void* other);


struct BSTOptional_ShowHUDMessageEvent_ctor_HUDMessagesModel_Struct {
    BSFixedString str0;
    BSFixedString str8;
    uint8_t unk10;
    uint8_t unk11;
    uint8_t unk12;
    uint8_t unk13;
    uint8_t unk14;
    uint8_t unk15;
    uint8_t unk16;
    uint8_t unk17;
    uint8_t unk18;
};

extern "C" BSTOptional_ShowHUDMessageEvent_ctor_HUDMessagesModel_Struct* BSTOptional_ShowHUDMessageEvent_ctor_HUDMessagesModel(BSTOptional_ShowHUDMessageEvent_ctor_HUDMessagesModel_Struct* self, const BSTOptional_ShowHUDMessageEvent_ctor_HUDMessagesModel_Struct* arValue)
{
    self->unk18 = 0;
    BSFixedString_ctor_2(&self->str0, &arValue->str0);
    BSFixedString_ctor_2(&self->str8, &arValue->str8);
    self->unk10 = arValue->unk10;
    self->unk11 = arValue->unk11;
    self->unk12 = arValue->unk12;
    self->unk18 = 1;
    return self;
}
}   // namespace ns_BSTOptional_ShowHUDMessageEvent_ctor_HUDMessagesModel

// @f4 0x140a4a410  bscore/BSTValueEvent.h:133
namespace ns_BSTValueEvent_ShowHUDMessageEvent_ctor {
extern "C" void BSFixedString_ctor_2(void* self, const void* other);


struct BSTOptional_ShowHUDMessageEvent_ctor_HUDMessagesModel_Struct {
    BSFixedString str0;
    BSFixedString str8;
    uint8_t unk10;
    uint8_t unk11;
    uint8_t unk12;
    uint8_t unk13;
    uint8_t unk14;
    uint8_t unk15;
    uint8_t unk16;
    uint8_t unk17;
    uint8_t unk18;
};

extern "C" BSTOptional_ShowHUDMessageEvent_ctor_HUDMessagesModel_Struct* BSTValueEvent_ShowHUDMessageEvent_ctor(BSTOptional_ShowHUDMessageEvent_ctor_HUDMessagesModel_Struct* self, const BSTOptional_ShowHUDMessageEvent_ctor_HUDMessagesModel_Struct* arEventValue)
{
    self->unk18 = 0;
    BSFixedString_ctor_2(&self->str0, &arEventValue->str0);
    BSFixedString_ctor_2(&self->str8, &arEventValue->str8);
    self->unk10 = arEventValue->unk10;
    self->unk11 = arEventValue->unk11;
    self->unk12 = arEventValue->unk12;
    self->unk18 = 1;
    return self;
}
}   // namespace ns_BSTValueEvent_ShowHUDMessageEvent_ctor

// @f4 0x140a4a470  bscore/BSTValueEvent.h:192
namespace ns_BSTValueEventSink_CanDisplayNextHUDMessage_ctor {
// Value event CanDisplayNextHUDMessage.  src: RTTI
class CanDisplayNextHUDMessage {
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

extern GlobalEventSourceHolder* BSTSingletonSDMBase_pinstanceS_EventSource_CanDisplayNextHUDMessage;
extern GlobalEventSourceHolder* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_CanDisplayNextHUDMessage;
extern char BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_CanDisplayNextHUDMessage[];
extern char BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_CanDisplayNextHUDMessage[];
extern char* BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer;

GlobalEventSourceHolder* BSTGlobalEvent_EventSource_CanDisplayNextHUDMessage_ctor(void* buffer, void* manager);
GlobalEventSourceHolder* BSTGlobalEvent_EventSource_ctor_CanDisplayNextHUDMessage(void* buffer, void* manager);
void BSTEventSource_CanDisplayNextHUDMessage_RegisterSink(void* source, BSTEventSink<CanDisplayNextHUDMessage>* sink);
void BSTEventSource_BSTValueRequestEvent_CanDisplayNextHUDMessage_Notify(void* source, BSTValueRequestEvent<CanDisplayNextHUDMessage>* event);

template <>
BSTValueEventSink<CanDisplayNextHUDMessage>::BSTValueEventSink()
{
    GlobalEventSourceHolder* holder = BSTSingletonSDMBase_pinstanceS_EventSource_CanDisplayNextHUDMessage;
    if (!holder) {
        holder = BSTGlobalEvent_EventSource_CanDisplayNextHUDMessage_ctor(BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_CanDisplayNextHUDMessage, BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer + 0x10);
        BSTSingletonSDMBase_pinstanceS_EventSource_CanDisplayNextHUDMessage = holder;
    }
    BSTEventSource_CanDisplayNextHUDMessage_RegisterSink(holder->source, this);

    BSTValueRequestEvent<CanDisplayNextHUDMessage> request;
    request.sink = this;
    GlobalEventSourceHolder* requestHolder = BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_CanDisplayNextHUDMessage;
    if (!requestHolder) {
        requestHolder = BSTGlobalEvent_EventSource_ctor_CanDisplayNextHUDMessage(BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_CanDisplayNextHUDMessage, BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer + 0x10);
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_CanDisplayNextHUDMessage = requestHolder;
    }
    BSTEventSource_BSTValueRequestEvent_CanDisplayNextHUDMessage_Notify(requestHolder->source, &request);
}
}   // namespace ns_BSTValueEventSink_CanDisplayNextHUDMessage_ctor

// @f4 0x140a4a520  bscore/BSTValueEvent.h:192
namespace ns_BSTValueEventSink_HasHUDMessagesEvent_ctor {
// Value event HasHUDMessagesEvent.  src: RTTI
class HasHUDMessagesEvent {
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

extern GlobalEventSourceHolder* BSTSingletonSDMBase_pinstanceS_EventSource_HasHUDMessagesEvent;
extern GlobalEventSourceHolder* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HasHUDMessagesEvent;
extern char BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_HasHUDMessagesEvent[];
extern char BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_HasHUDMessagesEvent[];
extern char* BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer;

GlobalEventSourceHolder* BSTGlobalEvent_EventSource_HasHUDMessagesEvent_ctor(void* buffer, void* manager);
GlobalEventSourceHolder* BSTGlobalEvent_EventSource_BSTValueRequestEvent_HasHUDMessagesEvent_ctor(void* buffer, void* manager);
void BSTEventSource_HasHUDMessagesEvent_RegisterSink(void* source, BSTEventSink<HasHUDMessagesEvent>* sink);
void BSTEventSource_BSTValueRequestEvent_HasHUDMessagesEvent_Notify(void* source, BSTValueRequestEvent<HasHUDMessagesEvent>* event);

template <>
BSTValueEventSink<HasHUDMessagesEvent>::BSTValueEventSink()
{
    GlobalEventSourceHolder* holder = BSTSingletonSDMBase_pinstanceS_EventSource_HasHUDMessagesEvent;
    if (!holder) {
        holder = BSTGlobalEvent_EventSource_HasHUDMessagesEvent_ctor(BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_HasHUDMessagesEvent, BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer + 0x10);
        BSTSingletonSDMBase_pinstanceS_EventSource_HasHUDMessagesEvent = holder;
    }
    BSTEventSource_HasHUDMessagesEvent_RegisterSink(holder->source, this);

    BSTValueRequestEvent<HasHUDMessagesEvent> request;
    request.sink = this;
    GlobalEventSourceHolder* requestHolder = BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HasHUDMessagesEvent;
    if (!requestHolder) {
        requestHolder = BSTGlobalEvent_EventSource_BSTValueRequestEvent_HasHUDMessagesEvent_ctor(BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_HasHUDMessagesEvent, BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer + 0x10);
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HasHUDMessagesEvent = requestHolder;
    }
    BSTEventSource_BSTValueRequestEvent_HasHUDMessagesEvent_Notify(requestHolder->source, &request);
}
}   // namespace ns_BSTValueEventSink_HasHUDMessagesEvent_ctor

// @f4 0x140a4a5d0  bscore/BSTValueEvent.h:323
namespace ns_BSTValueEventSource_HUDMessageDisplayDataEvent_ctor {
extern "C" void* BSTValueEventSource_HUDMessageDisplayDataEvent_vftable[];
extern "C" uint8_t* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HUDMessageDisplayDataEvent;
extern "C" uint8_t* BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer;
extern "C" uint8_t BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_HUDMessageDisplayDataEvent[];
extern "C" uint8_t* BSTGlobalEvent_EventSource_ctor_HUDMessageDisplayDataEvent(void* guard, uint8_t* arg);
extern "C" void BSTEventSource_RegisterSink_HUDMessageDisplayDataEvent(void* mgrPlus10, void* self);
extern "C" void BSTValueEventSource_HUDMessageDisplayDataEvent_BroadcastEvent(void* self);

struct PadBase {
    uint8_t pad00[0x18];
    uint8_t flag;
    PadBase() { flag = 0; }
};

struct EventSink {
    void* vtbl;
    EventSink() { vtbl = BSTValueEventSource_HUDMessageDisplayDataEvent_vftable; }
};

struct EventSource : EventSink, PadBase {
    uint8_t pad_mid[0x7];
    LockFields lock;
    EventSource();
};

// Constructs the 7_BSTValueEventSource_VHUDMessageDisplayDataEven value event source and registers it with its manager.
// src: reasoned name
EventSource::EventSource()
{
    if (!BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HUDMessageDisplayDataEvent) {
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HUDMessageDisplayDataEvent = BSTGlobalEvent_EventSource_ctor_HUDMessageDisplayDataEvent(BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_HUDMessageDisplayDataEvent, BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer + 0x10);
    }
    BSTEventSource_RegisterSink_HUDMessageDisplayDataEvent(BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HUDMessageDisplayDataEvent + 0x10, this);
    BSTValueEventSource_HUDMessageDisplayDataEvent_BroadcastEvent(this);
}
}   // namespace ns_BSTValueEventSource_HUDMessageDisplayDataEvent_ctor

// @f4 0x140a4a7e0  game/interface/hud/HUDEvents.h:258
namespace ns_HUDMessageDisplayDataEvent_ctor {
extern "C" void BSFixedString_ctor_2(void* self, const void* other);


struct BSTOptional_ShowHUDMessageEvent_ctor_HUDMessagesModel_Struct {
    BSFixedString str0;
    BSFixedString str8;
    uint8_t unk10;
    uint8_t unk11;
    uint8_t unk12;
    uint8_t unk13;
    uint8_t unk14;
    uint8_t unk15;
    uint8_t unk16;
    uint8_t unk17;
    uint8_t unk18;
};

extern "C" BSTOptional_ShowHUDMessageEvent_ctor_HUDMessagesModel_Struct* HUDMessageDisplayDataEvent_ctor(BSTOptional_ShowHUDMessageEvent_ctor_HUDMessagesModel_Struct* self, const BSTOptional_ShowHUDMessageEvent_ctor_HUDMessagesModel_Struct* arValue)
{
    self->unk18 = 0;
    BSFixedString_ctor_2(&self->str0, &arValue->str0);
    BSFixedString_ctor_2(&self->str8, &arValue->str8);
    self->unk10 = arValue->unk10;
    self->unk11 = arValue->unk11;
    self->unk12 = arValue->unk12;
    self->unk18 = 1;
    return self;
}
}   // namespace ns_HUDMessageDisplayDataEvent_ctor

// @f4 0x140a4a880
namespace ns_ThrottleMessageData_ctor_HUDMessagesModel {
// ThrottleMessageData_ctor_HUDMessagesModel assigns one small record to another: it first transfers the
// reference-counted pointer with the shared helper, then copies the payload.
// The callee's real name is unknown, so it is kept as BSFixedString_ctor_2.

extern "C" void BSFixedString_ctor_2(void* destination, const void* source);

struct ThrottleMessageData {
    void* MessageText;   // +0x00: reference-counted pointer
    int ThrottleTimer_TimeRemaining;     // +0x08
    int ThrottleTimer_CountdownDuration;     // +0x0c
    int valueC;     // +0x10
};

extern "C" ThrottleMessageData* ThrottleMessageData_ctor_HUDMessagesModel(ThrottleMessageData* self, const ThrottleMessageData& other)
{
    BSFixedString_ctor_2(self, &other);
    self->ThrottleTimer_TimeRemaining = other.ThrottleTimer_TimeRemaining;
    self->ThrottleTimer_CountdownDuration = other.ThrottleTimer_CountdownDuration;
    self->valueC = other.valueC;
    return self;
}
}   // namespace ns_ThrottleMessageData_ctor_HUDMessagesModel

// @f4 0x140a4a8c0  bscore/BSTArray.inl:155
namespace ns_BSTArray_dtor_BSTEventSink_HUDInventoryChangeMessageEvent {
struct BSTEventSinkHUDInventoryChangeMessageEvent;  // BSTEventSink<HUDInventoryChangeMessageEvent>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<HUDInventoryChangeMessageEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkHUDInventoryChangeMessageEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_HUDInventoryChangeMessageEvent();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkHUDInventoryChangeMessageEventPtrArray::BSTArray_dtor_HUDInventoryChangeMessageEvent()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_dtor_BSTEventSink_HUDInventoryChangeMessageEvent

// @f4 0x140a4a900  bscore/BSTArray.inl:155
namespace ns_BSTArray_BSTEventSink_ShowHUDMessageEvent_BSTArrayHeapAllocator_dtor {
struct BSTEventSinkShowHUDMessageEvent;  // BSTEventSink<ShowHUDMessageEvent>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<ShowHUDMessageEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkShowHUDMessageEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_BSTEventSink_ShowHUDMessageEvent_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkShowHUDMessageEventPtrArray::BSTArray_BSTEventSink_ShowHUDMessageEvent_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_BSTEventSink_ShowHUDMessageEvent_BSTArrayHeapAllocator_dtor

// @f4 0x140a4a9f0
namespace ns_BSTEventSource_HUDInventoryChangeMessageEvent_dtor {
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
    void BSTEventSource_HUDInventoryChangeMessageEvent_dtor();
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

void ObjectStub::BSTEventSource_HUDInventoryChangeMessageEvent_dtor()
{
    DestroyOne(&this->third);
    DestroyOne(&this->second);
    DestroyOne(&this->first);
}
}   // namespace ns_BSTEventSource_HUDInventoryChangeMessageEvent_dtor

// @f4 0x140a4aa90
namespace ns_BSTEventSource_ShowHUDMessageEvent_dtor {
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
    void BSTEventSource_ShowHUDMessageEvent_dtor();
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

void ObjectStub::BSTEventSource_ShowHUDMessageEvent_dtor()
{
    DestroyOne(&this->third);
    DestroyOne(&this->second);
    DestroyOne(&this->first);
}
}   // namespace ns_BSTEventSource_ShowHUDMessageEvent_dtor

// @f4 0x140a4ac40  bscore/BSTObjectArena.h:149
namespace ns_BSTObjectArena_ThrottleMessageData_BSTObjectArenaHeapAlloc_8_dtor {
struct BSFixedString {
    const char* data;
    ~BSFixedString();
};
struct QueueElem {
    BSFixedString name;
    uint64_t payload[2];
};

struct QueuePage {
    QueueElem items[8];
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
        if (q->readPtr >= q->headPage->items + 8) {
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
}   // namespace ns_BSTObjectArena_ThrottleMessageData_BSTObjectArenaHeapAlloc_8_dtor

// @f4 0x140a4ada0
namespace ns_BSTValueEvent_ShowHUDMessageEvent_dtor {
void BSFixedString_dtor(void* string);  // BSFixedString's destructor (releases the handle)

// src: reasoned name. An optional pair of BSFixedStrings: the strings, then the flag at +0x18.
struct OptionalStringPairF18 {
    void* first;           // 00 (a BSFixedString)
    void* second;          // 08 (a BSFixedString)
    char unk10[0x8];
    bool present;          // 18
};

// src: reasoned name (one instance of an optional reset template). Releases both strings (second first) and
// clears the flag.
void BSTValueEvent_ShowHUDMessageEvent_dtor(OptionalStringPairF18* optional)
{
    if (optional->present) {
        BSFixedString_dtor(&optional->second);
        BSFixedString_dtor(&optional->first);
        optional->present = false;
    }
}
}   // namespace ns_BSTValueEvent_ShowHUDMessageEvent_dtor

// @f4 0x140a4add0  bscore/BSTValueEvent.h:201
namespace ns_BSTValueEventSink_CanDisplayNextHUDMessage_dtor {
// BSTValueEventSink<CanDisplayNextHUDMessage>: an event sink that keeps the last value it was sent.  src: RTTI
struct BSTValueEventSink_CanDisplayNextHUDMessage {
    const void* const* vtable;
    bool value;
    bool hasValue;
};

// vtables of BSTValueEventSink<CanDisplayNextHUDMessage> and of its base BSTEventSink<CanDisplayNextHUDMessage> (src: RTTI)
extern const void* const BSTValueEventSink_CanDisplayNextHUDMessage_vftable[];
extern const void* const BSTEventSink_CanDisplayNextHUDMessage_vftable[];
// the value event source this sink registers with (null once it is gone); its BSTEventSource lives at +0x10
extern char* BSTSingletonSDMBase_pinstanceS_EventSource_CanDisplayNextHUDMessage;
// BSTEventSource<CanDisplayNextHUDMessage>::UnregisterSink
void BSTEventSource_CanDisplayNextHUDMessage_UnregisterSink(void* source, void* sink);

// src: RTTI: destructor of BSTValueEventSink<CanDisplayNextHUDMessage> (unregisters itself, drops the cached value)
void DestroyBSTValueEventSink_CanDisplayNextHUDMessage(BSTValueEventSink_CanDisplayNextHUDMessage* sink)
{
    sink->vtable = BSTValueEventSink_CanDisplayNextHUDMessage_vftable;
    if (BSTSingletonSDMBase_pinstanceS_EventSource_CanDisplayNextHUDMessage) {
        BSTEventSource_CanDisplayNextHUDMessage_UnregisterSink(BSTSingletonSDMBase_pinstanceS_EventSource_CanDisplayNextHUDMessage + 0x10, sink);
    }
    bool& has = sink->hasValue;
    if (has) {
        has = false;
    }
    sink->vtable = BSTEventSink_CanDisplayNextHUDMessage_vftable;
}
}   // namespace ns_BSTValueEventSink_CanDisplayNextHUDMessage_dtor

// @f4 0x140a4ae20  bscore/BSTValueEvent.h:201
namespace ns_BSTValueEventSink_HasHUDMessagesEvent_dtor {
// BSTValueEventSink<HasHUDMessagesEvent>: an event sink that keeps the last value it was sent.  src: RTTI
struct BSTValueEventSink_HasHUDMessagesEvent {
    const void* const* vtable;
    bool value;
    bool hasValue;
};

// vtables of BSTValueEventSink<HasHUDMessagesEvent> and of its base BSTEventSink<HasHUDMessagesEvent> (src: RTTI)
extern const void* const BSTValueEventSink_HasHUDMessagesEvent_vftable[];
extern const void* const BSTEventSink_HasHUDMessagesEvent_vftable[];
// the value event source this sink registers with (null once it is gone); its BSTEventSource lives at +0x10
extern char* BSTSingletonSDMBase_pinstanceS_EventSource_HasHUDMessagesEvent;
// BSTEventSource<HasHUDMessagesEvent>::UnregisterSink
void BSTEventSource_HasHUDMessagesEvent_UnregisterSink(void* source, void* sink);

// src: RTTI: destructor of BSTValueEventSink<HasHUDMessagesEvent> (unregisters itself, drops the cached value)
void DestroyBSTValueEventSink_HasHUDMessagesEvent(BSTValueEventSink_HasHUDMessagesEvent* sink)
{
    sink->vtable = BSTValueEventSink_HasHUDMessagesEvent_vftable;
    if (BSTSingletonSDMBase_pinstanceS_EventSource_HasHUDMessagesEvent) {
        BSTEventSource_HasHUDMessagesEvent_UnregisterSink(BSTSingletonSDMBase_pinstanceS_EventSource_HasHUDMessagesEvent + 0x10, sink);
    }
    bool& has = sink->hasValue;
    if (has) {
        has = false;
    }
    sink->vtable = BSTEventSink_HasHUDMessagesEvent_vftable;
}
}   // namespace ns_BSTValueEventSink_HasHUDMessagesEvent_dtor

// @f4 0x140a4aee0
namespace ns_BSTGlobalEvent_EventSource_HUDInventoryChangeMessageEvent_dtor {
void BSTEventSource_HUDInventoryChangeMessageEvent_dtor(void* member);
extern const char BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable[];
extern void* BSTSingletonSDMBase_pinstanceS_HUDInventoryChangeMessageEvent;

void BSTGlobalEvent_EventSource_HUDInventoryChangeMessageEvent_dtor(RegisteredObject* self)
{
    BSTEventSource_HUDInventoryChangeMessageEvent_dtor(&self->cleanupMember);
    self->dispatch = BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable;
    BSTSingletonSDMBase_pinstanceS_HUDInventoryChangeMessageEvent = nullptr;
}
}   // namespace ns_BSTGlobalEvent_EventSource_HUDInventoryChangeMessageEvent_dtor

// @f4 0x140a4af10
namespace ns_BSTGlobalEvent_EventSource_ShowHUDMessageEvent_dtor {
void BSTEventSource_ShowHUDMessageEvent_dtor(void* member);
extern const char BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable[];
extern void* BSTSingletonSDMBase_pinstanceS_ShowHUDMessageEvent;

void BSTGlobalEvent_EventSource_ShowHUDMessageEvent_dtor(RegisteredObject* self)
{
    BSTEventSource_ShowHUDMessageEvent_dtor(&self->cleanupMember);
    self->dispatch = BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable;
    BSTSingletonSDMBase_pinstanceS_ShowHUDMessageEvent = nullptr;
}
}   // namespace ns_BSTGlobalEvent_EventSource_ShowHUDMessageEvent_dtor

// @f4 0x140a4af60
namespace ns_HUDMessageDisplayDataEvent_dtor {
void BSFixedString_dtor(void* string);  // BSFixedString's destructor (releases the handle)

// src: reasoned name. An optional pair of BSFixedStrings: the strings, then the flag at +0x18.
struct HUDMessageDisplayDataEvent {
    void* OptionalValue_AlignedBuffer__Val;           // 00 (a BSFixedString)
    void* second;          // 08 (a BSFixedString)
    char unk10[0x8];
    bool OptionalValue_hasValue;          // 18
};

// src: reasoned name (one instance of an optional reset template). Releases both strings (second first) and
// clears the flag.
void HUDMessageDisplayDataEvent_dtor(HUDMessageDisplayDataEvent* optional)
{
    if (optional->OptionalValue_hasValue) {
        BSFixedString_dtor(&optional->second);
        BSFixedString_dtor(&optional->OptionalValue_AlignedBuffer__Val);
        optional->OptionalValue_hasValue = false;
    }
}
}   // namespace ns_HUDMessageDisplayDataEvent_dtor

// @f4 0x140a4b090
namespace ns_BSTEventSink_HUDInventoryChangeMessageEvent_scalar_deleting_dtor {
// The game's heap: a lazily initialised singleton (state 2 = ready).
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

struct HUDInventoryChangeMessageEvent;

// src: RTTI (BSTEventSink<HUDInventoryChangeMessageEvent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}

	void* BSTEventSink_HUDInventoryChangeMessageEvent_scalar_deleting_dtor(unsigned int flags);
};

template <>
void* BSTEventSink<HUDInventoryChangeMessageEvent>::BSTEventSink_HUDInventoryChangeMessageEvent_scalar_deleting_dtor(unsigned int flags)
{
	this->BSTEventSink::~BSTEventSink();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_BSTEventSink_HUDInventoryChangeMessageEvent_scalar_deleting_dtor

// @f4 0x140a4b0e0
namespace ns_BSTEventSink_ShowHUDMessageEvent_scalar_deleting_dtor {
// The game's heap: a lazily initialised singleton (state 2 = ready).
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

struct ShowHUDMessageEvent;

// src: RTTI (BSTEventSink<ShowHUDMessageEvent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}

	void* BSTEventSink_ShowHUDMessageEvent_scalar_deleting_dtor(unsigned int flags);
};

template <>
void* BSTEventSink<ShowHUDMessageEvent>::BSTEventSink_ShowHUDMessageEvent_scalar_deleting_dtor(unsigned int flags)
{
	this->BSTEventSink::~BSTEventSink();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_BSTEventSink_ShowHUDMessageEvent_scalar_deleting_dtor

// @f4 0x140a4b130
namespace ns_BSTEventSink_scalar_deleting_dtor_HUDMessageDisplayDataEvent {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
void MemoryManager_UpdateInitState(void* a, uint32_t* b);
void MemoryManager_Deallocate(void* a, void* sink, uint32_t c);
}


template <class T>
class BSTEventSink {
public:
    virtual void Unk0() {}
    BSTEventSink(uint8_t flags);
};

// src: RTTI
template <>
BSTEventSink<BSTValueRequestEvent<HUDMessageDisplayDataEvent>>::BSTEventSink(uint8_t flags)
{
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, 0);
    }
}

template class BSTEventSink<BSTValueRequestEvent<HUDMessageDisplayDataEvent>>;
}   // namespace ns_BSTEventSink_scalar_deleting_dtor_HUDMessageDisplayDataEvent

// @f4 0x140a4b180
namespace ns_BSTEventSink_CanDisplayNextHUDMessage_scalar_deleting_dtor {
// The game's heap: a lazily initialised singleton (state 2 = ready).
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);


// src: RTTI (BSTEventSink<CanDisplayNextHUDMessage>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}

	void* BSTEventSink_CanDisplayNextHUDMessage_scalar_deleting_dtor(unsigned int flags);
};

template <>
void* BSTEventSink<CanDisplayNextHUDMessage>::BSTEventSink_CanDisplayNextHUDMessage_scalar_deleting_dtor(unsigned int flags)
{
	this->BSTEventSink::~BSTEventSink();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_BSTEventSink_CanDisplayNextHUDMessage_scalar_deleting_dtor

// @f4 0x140a4b1d0
namespace ns_BSTEventSink_HasHUDMessagesEvent_scalar_deleting_dtor {
// The game's heap: a lazily initialised singleton (state 2 = ready).
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);


// src: RTTI (BSTEventSink<HasHUDMessagesEvent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}

	void* BSTEventSink_HasHUDMessagesEvent_scalar_deleting_dtor(unsigned int flags);
};

template <>
void* BSTEventSink<HasHUDMessagesEvent>::BSTEventSink_HasHUDMessagesEvent_scalar_deleting_dtor(unsigned int flags)
{
	this->BSTEventSink::~BSTEventSink();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_BSTEventSink_HasHUDMessagesEvent_scalar_deleting_dtor

// @f4 0x140a4b220
namespace ns_BSTValueEventSink_CanDisplayNextHUDMessage_scalar_deleting_dtor {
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

extern BSTValueEventSourceSingleton<CanDisplayNextHUDMessage>* BSTSingletonSDMBase_pinstanceS_EventSource_CanDisplayNextHUDMessage;  // the event's value source

void BSTEventSource_CanDisplayNextHUDMessage_UnregisterSink(void* eventSource, void* sink) throw();  // removes the sink from the event source

// Takes the sink off the value source and forgets the value it holds.
template <>
inline BSTValueEventSink<CanDisplayNextHUDMessage>::~BSTValueEventSink()
{
    if (BSTSingletonSDMBase_pinstanceS_EventSource_CanDisplayNextHUDMessage) {
        BSTEventSource_CanDisplayNextHUDMessage_UnregisterSink(BSTSingletonSDMBase_pinstanceS_EventSource_CanDisplayNextHUDMessage->eventSource, this);
    }
    if (hasValue) {
        hasValue = false;
    }
}

// src: RTTI (slot 0 of BSTValueEventSink<CanDisplayNextHUDMessage>'s vtable: its scalar deleting destructor, written out).
// Destroys the sink and returns its memory to the engine heap when bit 0 of flags is set.
BSTValueEventSink<CanDisplayNextHUDMessage>* BSTValueEventSink_CanDisplayNextHUDMessage_scalar_deleting_dtor(BSTValueEventSink<CanDisplayNextHUDMessage>* sink, uint32_t flags)
{
    sink->BSTValueEventSink<CanDisplayNextHUDMessage>::~BSTValueEventSink();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(sink, false);
    }
    return sink;
}
}   // namespace ns_BSTValueEventSink_CanDisplayNextHUDMessage_scalar_deleting_dtor

// @f4 0x140a4b2b0
namespace ns_BSTValueEventSink_HasHUDMessagesEvent_scalar_deleting_dtor {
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

extern BSTValueEventSourceSingleton<HasHUDMessagesEvent>* BSTSingletonSDMBase_pinstanceS_EventSource_HasHUDMessagesEvent;  // the event's value source

void BSTEventSource_HasHUDMessagesEvent_UnregisterSink(void* eventSource, void* sink) throw();  // removes the sink from the event source

// Takes the sink off the value source and forgets the value it holds.
template <>
inline BSTValueEventSink<HasHUDMessagesEvent>::~BSTValueEventSink()
{
    if (BSTSingletonSDMBase_pinstanceS_EventSource_HasHUDMessagesEvent) {
        BSTEventSource_HasHUDMessagesEvent_UnregisterSink(BSTSingletonSDMBase_pinstanceS_EventSource_HasHUDMessagesEvent->eventSource, this);
    }
    if (hasValue) {
        hasValue = false;
    }
}

// src: RTTI (slot 0 of BSTValueEventSink<HasHUDMessagesEvent>'s vtable: its scalar deleting destructor, written out).
// Destroys the sink and returns its memory to the engine heap when bit 0 of flags is set.
BSTValueEventSink<HasHUDMessagesEvent>* BSTValueEventSink_HasHUDMessagesEvent_scalar_deleting_dtor(BSTValueEventSink<HasHUDMessagesEvent>* sink, uint32_t flags)
{
    sink->BSTValueEventSink<HasHUDMessagesEvent>::~BSTValueEventSink();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(sink, false);
    }
    return sink;
}
}   // namespace ns_BSTValueEventSink_HasHUDMessagesEvent_scalar_deleting_dtor

// @f4 0x140a4b340
namespace ns_BSTValueEventSource_HUDMessageDisplayDataEvent_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void BSTValueEventSource_HUDMessageDisplayDataEvent_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* BSTValueEventSource_HUDMessageDisplayDataEvent_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSTValueEventSource_HUDMessageDisplayDataEvent_dtor(apArg1, apArg2);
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
}   // namespace ns_BSTValueEventSource_HUDMessageDisplayDataEvent_scalar_deleting_dtor

// @f4 0x140a4b3a0
namespace ns_BSTGlobalEvent_EventSource_scalar_deleting_dtor_HUDInventoryChangeMessageEvent {
extern const void* BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable[];
extern void* BSTSingletonSDMBase_pinstanceS_HUDInventoryChangeMessageEvent;
extern unsigned int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer;

struct ShutdownEventSinkStorage
{
    const void* vtable;
    void* eventState;
    void* ownedState;
};

extern void BSTEventSource_HUDInventoryChangeMessageEvent_dtor(void* state);
extern void MemoryManager_UpdateInitState(void* allocator, unsigned int* state);
extern void MemoryManager_Deallocate(void* allocator, void* memory, bool aligned);

// src: RTTI BSTEventSink<BSTGlobalEvent::KillSDMEvent>; reasoned deleting-destructor name.
ShutdownEventSinkStorage* DestroyShutdownEventSink(
    ShutdownEventSinkStorage* object, unsigned int flags)
{
    BSTEventSource_HUDInventoryChangeMessageEvent_dtor(&object->ownedState);
    object->vtable = BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable;
    BSTSingletonSDMBase_pinstanceS_HUDInventoryChangeMessageEvent = 0;
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_BSTGlobalEvent_EventSource_scalar_deleting_dtor_HUDInventoryChangeMessageEvent

// @f4 0x140a4b410
namespace ns_BSTGlobalEvent_EventSource_ShowHUDMessageEvent_scalar_deleting_dtor {
// vftable of BSTEventSink<BSTGlobalEvent::KillSDMEvent>.  src: RTTI
extern const void* const BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable[];

// The global heap and its singleton state (2 = initialised).
extern char MemoryManager_Instance_cbuffer[];
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* heap, int* state);
void MemoryManager_Deallocate(void* heap, void* block, bool aligned);

// The event source's singleton pointer.
extern void* BSTSingletonSDMBase_pinstanceS_ShowHUDMessageEvent;

struct LocalEventSource {
    const void* const* vftable;  // 00
    char pad08[8];
    char source[0x50];           // 10 (BSTEventSource)

    LocalEventSource* BSTGlobalEvent_EventSource_ShowHUDMessageEvent_scalar_deleting_dtor(uint32_t flags);
};
// BSTEventSource destructor.
void BSTEventSource_ShowHUDMessageEvent_dtor(void* source);

// src: RTTI - BSTGlobalEvent::EventSource<BSTValueRequestEvent<ExperienceMeterDisplayEvent> >, virtual function
// slot 0: scalar deleting destructor; clears the singleton.
LocalEventSource* LocalEventSource::BSTGlobalEvent_EventSource_ShowHUDMessageEvent_scalar_deleting_dtor(uint32_t flags)
{
    BSTEventSource_ShowHUDMessageEvent_dtor(source);
    vftable = BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable;
    BSTSingletonSDMBase_pinstanceS_ShowHUDMessageEvent = NULL;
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
}   // namespace ns_BSTGlobalEvent_EventSource_ShowHUDMessageEvent_scalar_deleting_dtor

// @f4 0x140a4b480
namespace ns_HUDMessagesModel_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void HUDMessagesModel_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* HUDMessagesModel_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    HUDMessagesModel_dtor(apArg1, apArg2);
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
}   // namespace ns_HUDMessagesModel_scalar_deleting_dtor

// @f4 0x140a4b4e0
namespace ns_ThrottleMessageData_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSFixedString_dtor(void*, int);

void* ThrottleMessageData_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSFixedString_dtor(apArg1, apArg2);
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
}   // namespace ns_ThrottleMessageData_scalar_deleting_dtor

// @f4 0x140a4b540  bscore/BSTArray.inl:584
namespace ns_BSTArray_Add_BSTEventSink_HUDInventoryChangeMessageEvent {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t BSTArray_Add_HUDInventoryChangeMessageEvent(PointerArray* array, void* const& aValue) {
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
}   // namespace ns_BSTArray_Add_BSTEventSink_HUDInventoryChangeMessageEvent

// @f4 0x140a4b5a0  bscore/BSTArray.inl:584
namespace ns_BSTArray_BSTEventSink_ShowHUDMessageEvent_BSTArrayHeapAllocator_Add {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t BSTArray_BSTEventSink_ShowHUDMessageEvent_BSTArrayHeapAllocator_Add(PointerArray* array, void* const& aValue) {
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
}   // namespace ns_BSTArray_BSTEventSink_ShowHUDMessageEvent_BSTArrayHeapAllocator_Add

// @f4 0x140a4b600  bscore/BSTObjectArena.h:176
namespace ns_BSTObjectArena_ShowHUDMessageEvent_BSTObjectArenaHeapAlloc_8_Add {
extern "C" void* BSTObjectArena_ShowHUDMessageEvent_BSTObjectArenaHeapAlloc_8_Reserve(void* self);
extern "C" void BSFixedString_ctor_2(void* self, const void* other);

struct Cls {
    uint8_t unk00[0x30];
    uint32_t unk30;
};

struct ShowHUDMessageEvent {
    uint8_t unk00[8];
    uint8_t unk08[8];
    uint8_t CanBeThrottled;
    uint8_t IsWarningMessage;
    uint8_t IsRadioMessage;
};

extern "C" uint32_t BSTObjectArena_ShowHUDMessageEvent_BSTObjectArenaHeapAlloc_8_Add(Cls* self, const ShowHUDMessageEvent* arElem)
{
    ShowHUDMessageEvent* dst = static_cast<ShowHUDMessageEvent*>(BSTObjectArena_ShowHUDMessageEvent_BSTObjectArenaHeapAlloc_8_Reserve(self));
    if (dst != nullptr) {
        BSFixedString_ctor_2(dst, arElem);
        BSFixedString_ctor_2(dst->unk08, arElem->unk08);
        dst->CanBeThrottled = arElem->CanBeThrottled;
        dst->IsWarningMessage = arElem->IsWarningMessage;
        dst->IsRadioMessage = arElem->IsRadioMessage;
    }
    return self->unk30 - 1;
}
}   // namespace ns_BSTObjectArena_ShowHUDMessageEvent_BSTObjectArenaHeapAlloc_8_Add

// @f4 0x140a4b6d0  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_BSTEventSink_HUDInventoryChangeMessageEvent {
struct BSTEventSinkHUDInventoryChangeMessageEvent;  // BSTEventSink<HUDInventoryChangeMessageEvent>

// BSTArray<BSTEventSink<HUDInventoryChangeMessageEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkHUDInventoryChangeMessageEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkHUDInventoryChangeMessageEventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkHUDInventoryChangeMessageEvent*));
}
}   // namespace ns_BSTArray_AddUninitialized_BSTEventSink_HUDInventoryChangeMessageEvent

// @f4 0x140a4b710  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_ShowHUDMessageEvent {
struct BSTEventSinkShowHUDMessageEvent;  // BSTEventSink<ShowHUDMessageEvent>

// BSTArray<BSTEventSink<ShowHUDMessageEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkShowHUDMessageEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkShowHUDMessageEventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkShowHUDMessageEvent*));
}
}   // namespace ns_BSTArray_AddUninitialized_ShowHUDMessageEvent

// @f4 0x140a4b890  bscore/BSTArray.inl:1188
namespace ns_BSTArray_Clear_BSTEventSink_HUDInventoryChangeMessageEvent {
struct BSTEventSinkHUDInventoryChangeMessageEvent;  // BSTEventSink<HUDInventoryChangeMessageEvent>

// BSTArray<BSTEventSink<HUDInventoryChangeMessageEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkHUDInventoryChangeMessageEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkHUDInventoryChangeMessageEventPtrArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_Clear_BSTEventSink_HUDInventoryChangeMessageEvent

// @f4 0x140a4b8c0  bscore/BSTArray.inl:1188
namespace ns_BSTArray_BSTEventSink_ShowHUDMessageEvent_BSTArrayHeapAllocator_Clear {
struct BSTEventSinkShowHUDMessageEvent;  // BSTEventSink<ShowHUDMessageEvent>

// BSTArray<BSTEventSink<ShowHUDMessageEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkShowHUDMessageEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkShowHUDMessageEventPtrArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_BSTEventSink_ShowHUDMessageEvent_BSTArrayHeapAllocator_Clear

// @f4 0x140a4ba40  bscore/BSTObjectArena.h:367
namespace ns_BSTObjectArena_ThrottleMessageData_BSTObjectArenaHeapAlloc_8_Clear {
struct BSFixedString {
    const char* data;
    ~BSFixedString();
};
struct QueueElem {
    BSFixedString name;
    uint64_t payload[2];
};

struct QueuePage {
    QueueElem items[8];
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
        if (q->readPtr >= q->headPage->items + 8) {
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
}   // namespace ns_BSTObjectArena_ThrottleMessageData_BSTObjectArenaHeapAlloc_8_Clear

// @f4 0x140a4bb80  bscore/BSTObjectArena.h:346
namespace ns_BSTObjectArena_ShowHUDMessageEvent_BSTObjectArenaHeapAlloc_8_ClearFront {
// src: modding community (BSFixedString: one pooled string handle).
struct PooledStringHandle {
    void* handle;  // 00
};

void BSFixedString_dtor(PooledStringHandle* string);  // BSFixedString's destructor

// src: reasoned name. One 0x18-byte entry of the stack: two names at +0x8 and +0x0.
struct NamedStackEntry18 {
    PooledStringHandle name00;  // 00
    PooledStringHandle name08;  // 08
    char unk10[0x8];
};

// src: reasoned name. A stack of entries kept in 0xc0-byte blocks: the block at +0x0, the top at +0x28 and
// the count at +0x30.
struct NamedEntryStack18 {
    char* block;  // 00
    char unk08[0x20];
    NamedStackEntry18* top;  // 28
    uint32_t count;  // 30
};

void BSTObjectArena_RemoveHeadPage_ShowHUDMessageEvent(NamedEntryStack18* stack, bool flag);  // moves to the next block

// src: reasoned name (one instance of a pop template). Destroys the top entry's names, steps past it (moving to the
// next block at the end of this one) and counts one entry less.
void BSTObjectArena_ShowHUDMessageEvent_BSTObjectArenaHeapAlloc_8_ClearFront(NamedEntryStack18* stack, bool abFreeMemory)
{
    NamedStackEntry18* entry = stack->top;
    BSFixedString_dtor(&entry->name08);
    BSFixedString_dtor(&entry->name00);
    stack->top = reinterpret_cast<NamedStackEntry18*>(reinterpret_cast<char*>(stack->top) + 0x18);
    if (reinterpret_cast<char*>(stack->top) >= stack->block + 0xc0) {
        BSTObjectArena_RemoveHeadPage_ShowHUDMessageEvent(stack, abFreeMemory);
    }
    --stack->count;
}
}   // namespace ns_BSTObjectArena_ShowHUDMessageEvent_BSTObjectArenaHeapAlloc_8_ClearFront

// @f4 0x140a4bbe0  bscore/BSTObjectArena.h:346
namespace ns_BSTObjectArena_ThrottleMessageData_BSTObjectArenaHeapAlloc_8_ClearFront {
// src: modding community (BSFixedString: one pooled string handle).
struct PooledStringHandle {
    void* handle;  // 00
};

void BSFixedString_dtor(PooledStringHandle* string);  // BSFixedString's destructor

// src: reasoned name. One 0x18-byte entry of the stack: a name first.
struct NameStackEntry18 {
    PooledStringHandle name;  // 00
    char unk08[0x10];
};

// src: reasoned name. A stack of entries kept in 0xc0-byte blocks: the block, the top at +0x28 and the count at +0x30.
struct NameEntryStack18 {
    char* block;              // 00
    char unk08[0x20];
    NameStackEntry18* top;    // 28
    uint32_t count;           // 30
};

void BSTObjectArena_RemoveHeadPage_ThrottleMessageData(NameEntryStack18* stack, bool flag);  // moves to the next block

// src: reasoned name (one instance of a pop template). Destroys the top entry's name, steps past it (moving to the
// next block at the end of this one) and counts one entry less.
void BSTObjectArena_ThrottleMessageData_BSTObjectArenaHeapAlloc_8_ClearFront(NameEntryStack18* stack, bool abFreeMemory)
{
    BSFixedString_dtor(&stack->top->name);
    ++stack->top;
    if (reinterpret_cast<char*>(stack->top) >= stack->block + 0xc0) {
        BSTObjectArena_RemoveHeadPage_ThrottleMessageData(stack, abFreeMemory);
    }
    --stack->count;
}
}   // namespace ns_BSTObjectArena_ThrottleMessageData_BSTObjectArenaHeapAlloc_8_ClearFront

// @f4 0x140a4bcc0  bscore/BSTValueEvent.h:400
namespace ns_BSTValueEventSource_HUDMessageDisplayDataEvent_ClearValueIfHasValue {
struct LockedSpinLock : BSSpinLock
{
	void BSSpinLock_Lock(const char* a_name) throw();  // lock

	void Unlock()
	{
		uint32_t expected = lockCount;
		uint32_t desired = expected - 1;
		if (desired == 0) {
			owningThread = 0;
			_mm_mfence();
			_InterlockedCompareExchange((long*)&lockCount, desired, expected);
		} else {
			_InterlockedDecrement((long*)&lockCount);
		}
	}
};

// Holds a spin lock for the lifetime of the guard.
struct SpinLockGuard
{
	explicit SpinLockGuard(LockedSpinLock* a_lock) :
		lock(a_lock)
	{
		lock->BSSpinLock_Lock(0);
	}

	~SpinLockGuard()
	{
		if (lock)
			lock->Unlock();
	}

	LockedSpinLock* lock;
};

struct BSFixedString
{
	~BSFixedString() throw();

	const char* data;  // 00
};

struct NamePair
{
	BSFixedString first;   // 00
	BSFixedString second;  // 08
	uint64_t      unk10;   // 10
};

struct OptionalNames
{
	NamePair value;  // 00
	bool     has;    // 18

	void Reset()
	{
		if (has) {
			value.~NamePair();
			has = false;
		}
	}
};

// src: reasoned
struct NamedEntry
{
	void BSTValueEventSource_HUDMessageDisplayDataEvent_BroadcastEvent() throw();
	void BSTValueEventSource_HUDMessageDisplayDataEvent_ClearValueIfHasValue();

	uint64_t       unk00;    // 00
	OptionalNames  names;    // 08
	LockedSpinLock lock;     // 28
};

void NamedEntry::BSTValueEventSource_HUDMessageDisplayDataEvent_ClearValueIfHasValue()
{
	SpinLockGuard guard(&lock);
	if (names.has) {
		names.Reset();
		BSTValueEventSource_HUDMessageDisplayDataEvent_BroadcastEvent();
	}
}
}   // namespace ns_BSTValueEventSource_HUDMessageDisplayDataEvent_ClearValueIfHasValue

// @f4 0x140a4bd80  bscore/BSTValueEvent.h:224
namespace ns_BSTValueEventSink_CanDisplayNextHUDMessage_HasValueAndValueIs {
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
bool BSTValueEventSink_CanDisplayNextHUDMessage_HasValueAndValueIs(ValueEventSinkFields<uint8_t>* sink, const uint8_t* arVal)
{
    BSAutoSpinLock locker(&sink->lock);
    bool same = false;
    if (sink->value.present) {
        same = sink->value.value == *arVal;
    }
    return same;
}
}   // namespace ns_BSTValueEventSink_CanDisplayNextHUDMessage_HasValueAndValueIs

// @f4 0x140a4be00  bscore/BSTValueEvent.h:224
namespace ns_BSTValueEventSink_HasHUDMessagesEvent_HasValueAndValueIs {
struct BSTValueEventSink_HasHUDMessagesEvent_HasValueAndValueIs_Object {
    uint8_t base[8];
    uint8_t value;
    uint8_t hasValue;
    uint8_t pad[2];
    BSSpinLock lock;
};

void BSSpinLock_Lock(BSSpinLock* lock, int spins);

// Compares the optional byte with another value while holding the object's lock.
bool BSTValueEventSink_HasHUDMessagesEvent_HasValueAndValueIs(BSTValueEventSink_HasHUDMessagesEvent_HasValueAndValueIs_Object* object, const uint8_t* arVal)
{
    BSSpinLock* lock = &object->lock;
    BSSpinLock_Lock(lock, 0);
    bool equal = false;
    if (object->hasValue) {
        equal = object->value == *arVal;
    }
    if (lock) {
        uint32_t count = lock->lockCount;
        if (count - 1 == 0) {
            lock->owningThread = 0;
            _mm_mfence();
            _InterlockedCompareExchange((long*)&lock->lockCount, 0, count);
        } else {
            _InterlockedDecrement((long*)&lock->lockCount);
        }
    }
    return equal;
}
}   // namespace ns_BSTValueEventSink_HasHUDMessagesEvent_HasValueAndValueIs

// @f4 0x140a4be80  bscore/bstsingleton.h:197
namespace ns_BSTSingletonSDM_KillSDM_HUDInventoryChangeMessageEvent {
// BSTGlobalEvent::EventSource<HUDInventoryChangeMessageEvent>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceHUDInventoryChangeMessageEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceHUDInventoryChangeMessageEvent();
};

extern BSTGlobalEvent_EventSourceHUDInventoryChangeMessageEvent* BSTSingletonSDMBase_pinstanceS_HUDInventoryChangeMessageEvent_global;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSTGlobalEvent::EventSource<HUDInventoryChangeMessageEvent>,BSTSingletonSDMOpStaticBuffer>
struct BSTGlobalEvent_EventSourceHUDInventoryChangeMessageEventSingleton {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceHUDInventoryChangeMessageEventSingleton::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_HUDInventoryChangeMessageEvent_global) {
        BSTSingletonSDMBase_pinstanceS_HUDInventoryChangeMessageEvent_global->~BSTGlobalEvent_EventSourceHUDInventoryChangeMessageEvent();
        BSTSingletonSDMBase_pinstanceS_HUDInventoryChangeMessageEvent_global = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDM_KillSDM_HUDInventoryChangeMessageEvent

// @f4 0x140a4beb0  bscore/bstsingleton.h:197
namespace ns_BSTSingletonSDM_KillSDM_ShowHUDMessageEvent {
// BSTGlobalEvent::EventSource<ShowHUDMessageEvent>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceShowHUDMessageEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceShowHUDMessageEvent();
};

extern BSTGlobalEvent_EventSourceShowHUDMessageEvent* BSTSingletonSDMBase_pinstanceS_ShowHUDMessageEvent_global;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSTGlobalEvent::EventSource<ShowHUDMessageEvent>,BSTSingletonSDMOpStaticBuffer>
struct BSTGlobalEvent_EventSourceShowHUDMessageEventSingleton {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceShowHUDMessageEventSingleton::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_ShowHUDMessageEvent_global) {
        BSTSingletonSDMBase_pinstanceS_ShowHUDMessageEvent_global->~BSTGlobalEvent_EventSourceShowHUDMessageEvent();
        BSTSingletonSDMBase_pinstanceS_ShowHUDMessageEvent_global = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDM_KillSDM_ShowHUDMessageEvent

// @f4 0x140a4bee0  bscore/bstsingleton.h:128
namespace ns_BSTSingletonSDMBase_KillSDM_HUDInventoryChangeMessageEvent {
// BSTGlobalEvent::EventSource<HUDInventoryChangeMessageEvent>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceHUDInventoryChangeMessageEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceHUDInventoryChangeMessageEvent();
};

extern BSTGlobalEvent_EventSourceHUDInventoryChangeMessageEvent* BSTSingletonSDMBase_pinstanceS_HUDInventoryChangeMessageEvent_global;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<HUDInventoryChangeMessageEvent>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<HUDInventoryChangeMessageEvent>>>>
struct BSTGlobalEvent_EventSourceHUDInventoryChangeMessageEventSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceHUDInventoryChangeMessageEventSDMBase::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_HUDInventoryChangeMessageEvent_global) {
        BSTSingletonSDMBase_pinstanceS_HUDInventoryChangeMessageEvent_global->~BSTGlobalEvent_EventSourceHUDInventoryChangeMessageEvent();
        BSTSingletonSDMBase_pinstanceS_HUDInventoryChangeMessageEvent_global = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDMBase_KillSDM_HUDInventoryChangeMessageEvent

// @f4 0x140a4bf10  bscore/bstsingleton.h:128
namespace ns_BSTSingletonSDMBase_KillSDM_ShowHUDMessageEvent {
// BSTGlobalEvent::EventSource<ShowHUDMessageEvent>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceShowHUDMessageEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceShowHUDMessageEvent();
};

extern BSTGlobalEvent_EventSourceShowHUDMessageEvent* BSTSingletonSDMBase_pinstanceS_ShowHUDMessageEvent_global;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<ShowHUDMessageEvent>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<ShowHUDMessageEvent>>>>
struct BSTGlobalEvent_EventSourceShowHUDMessageEventSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceShowHUDMessageEventSDMBase::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_ShowHUDMessageEvent_global) {
        BSTSingletonSDMBase_pinstanceS_ShowHUDMessageEvent_global->~BSTGlobalEvent_EventSourceShowHUDMessageEvent();
        BSTSingletonSDMBase_pinstanceS_ShowHUDMessageEvent_global = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDMBase_KillSDM_ShowHUDMessageEvent

// @f4 0x140a4bf40  bscore/BSTArray.inl:1478
namespace ns_BSTArray_MoveItems_HUDInventoryChangeMessageEvent {
struct BSTEventSinkHUDInventoryChangeMessageEvent;  // BSTEventSink<HUDInventoryChangeMessageEvent>

// BSTArray<BSTEventSink<HUDInventoryChangeMessageEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkHUDInventoryChangeMessageEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkHUDInventoryChangeMessageEventPtrArray::MoveItems(uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    BSTArrayBase::MoveItems(data, aiDestIndex, aiSrcIndex, aiCount, sizeof(BSTEventSinkHUDInventoryChangeMessageEvent*));
}
}   // namespace ns_BSTArray_MoveItems_HUDInventoryChangeMessageEvent

// @f4 0x140a4bf70  bscore/BSTArray.inl:1478
namespace ns_BSTArray_MoveItems_ShowHUDMessageEvent {
struct BSTEventSinkShowHUDMessageEvent;  // BSTEventSink<ShowHUDMessageEvent>

// BSTArray<BSTEventSink<ShowHUDMessageEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkShowHUDMessageEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkShowHUDMessageEventPtrArray::MoveItems(uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    BSTArrayBase::MoveItems(data, aiDestIndex, aiSrcIndex, aiCount, sizeof(BSTEventSinkShowHUDMessageEvent*));
}
}   // namespace ns_BSTArray_MoveItems_ShowHUDMessageEvent

// @f4 0x140a4bfa0  bscore/bstevent.h:207
namespace ns_BSTEventSource_BSTValueRequestEvent_CanDisplayNextHUDMessage_Notify {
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

    void BSTEventSource_BSTValueRequestEvent_CanDisplayNextHUDMessage_Notify(const UnknownEvent* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown::BSTEventSource_BSTValueRequestEvent_CanDisplayNextHUDMessage_Notify(const UnknownEvent* arEvent)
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
}   // namespace ns_BSTEventSource_BSTValueRequestEvent_CanDisplayNextHUDMessage_Notify

// @f4 0x140a4c2a0  bscore/bstevent.h:207
namespace ns_BSTEventSource_BSTValueRequestEvent_HasHUDMessagesEvent_Notify {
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

    void BSTEventSource_BSTValueRequestEvent_HasHUDMessagesEvent_Notify(const UnknownEvent* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown::BSTEventSource_BSTValueRequestEvent_HasHUDMessagesEvent_Notify(const UnknownEvent* arEvent)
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
}   // namespace ns_BSTEventSource_BSTValueRequestEvent_HasHUDMessagesEvent_Notify

// @f4 0x140a4c5a0  bscore/bstevent.h:207
namespace ns_BSTEventSource_HUDMessageDisplayDataEvent_Notify {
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

    void BSTEventSource_HUDMessageDisplayDataEvent_Notify(const UnknownEvent* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown::BSTEventSource_HUDMessageDisplayDataEvent_Notify(const UnknownEvent* arEvent)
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
}   // namespace ns_BSTEventSource_HUDMessageDisplayDataEvent_Notify

// @f4 0x140a4c8a0  bscore/BSTValueEvent.h:294
namespace ns_BSTValueEventSink_CanDisplayNextHUDMessage_OnEventReceived {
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

// src: reasoned name (BSTValueEventSink<CanDisplayNextHUDMessage>, called from its ProcessEvent at 0x140a4ca10). Stores the value
// sent and marks it changed, under the sink's lock.
void BSTValueEventSink_CanDisplayNextHUDMessage_OnEventReceived(ValueEventSinkFields<CanDisplayNextHUDMessage>* sink, const OptionalEventValue<CanDisplayNextHUDMessage>* arRHS)
{
    BSAutoSpinLock locker(&sink->lock);
    sink->value = *arRHS;
    sink->changed = true;
}
}   // namespace ns_BSTValueEventSink_CanDisplayNextHUDMessage_OnEventReceived

// @f4 0x140a4c940  bscore/BSTValueEvent.h:294
namespace ns_BSTValueEventSink_HasHUDMessagesEvent_OnEventReceived {
struct BSTValueEventSink_HasHUDMessagesEvent_OnEventReceived_Optional {
    uint8_t value;
    uint8_t hasValue;
};

struct BSTValueEventSink_HasHUDMessagesEvent_OnEventReceived_Object {
    uint8_t base[8];
    BSTValueEventSink_HasHUDMessagesEvent_OnEventReceived_Optional optional;
    uint8_t changed;
    uint8_t pad;
    BSSpinLock lock;
};

void BSSpinLock_Lock(BSSpinLock* lock, int spins);

// Assigns another optional byte to the object's one while holding its lock, and marks the object changed.
void BSTValueEventSink_HasHUDMessagesEvent_OnEventReceived(BSTValueEventSink_HasHUDMessagesEvent_OnEventReceived_Object* object, const BSTValueEventSink_HasHUDMessagesEvent_OnEventReceived_Optional* arRHS)
{
    BSSpinLock* lock = &object->lock;
    BSSpinLock_Lock(lock, 0);
    BSTValueEventSink_HasHUDMessagesEvent_OnEventReceived_Optional* target = &object->optional;
    if (arRHS != target) {
        if (arRHS->hasValue) {
            target->value = arRHS->value;
            if (!target->hasValue) {
                target->hasValue = 1;
            }
        } else if (target->hasValue) {
            target->hasValue = 0;
        }
    }
    object->changed = 1;
    if (lock) {
        uint32_t count = lock->lockCount;
        if (count - 1 == 0) {
            lock->owningThread = 0;
            _mm_mfence();
            _InterlockedCompareExchange((long*)&lock->lockCount, 0, count);
        } else {
            _InterlockedDecrement((long*)&lock->lockCount);
        }
    }
}
}   // namespace ns_BSTValueEventSink_HasHUDMessagesEvent_OnEventReceived

// @f4 0x140a4ca10  bscore/BSTValueEvent.h:210
namespace ns_BSTValueEventSink_CanDisplayNextHUDMessage_ProcessEvent {
void BSTValueEventSink_CanDisplayNextHUDMessage_OnEventReceived();

int BSTValueEventSink_CanDisplayNextHUDMessage_ProcessEvent()
{
    BSTValueEventSink_CanDisplayNextHUDMessage_OnEventReceived();
    return Continue;
}
}   // namespace ns_BSTValueEventSink_CanDisplayNextHUDMessage_ProcessEvent

// @f4 0x140a4ca20  bscore/BSTValueEvent.h:210
namespace ns_BSTValueEventSink_HasHUDMessagesEvent_ProcessEvent {
// src: RTTI (?$BSTValueEventSink@VHasHUDMessagesEvent, virtual function slot 1)
// The value-event sink forwards the received event to the shared update helper.
struct HasHUDMessagesEvent;
struct BSTValueEventSinkHasHUDMessages;

void BSTValueEventSink_HasHUDMessagesEvent_OnEventReceived(BSTValueEventSinkHasHUDMessages* sink, const HasHUDMessagesEvent* event);

int HasHUDMessagesEventSink_ReceiveEvent(BSTValueEventSinkHasHUDMessages* sink,
                                         const HasHUDMessagesEvent* arEvt) {
    BSTValueEventSink_HasHUDMessagesEvent_OnEventReceived(sink, arEvt);
    return Continue;
}
}   // namespace ns_BSTValueEventSink_HasHUDMessagesEvent_ProcessEvent

// @f4 0x140a4cb40  bscore/BSTGlobalEvent.h:123
namespace ns_BSTGlobalEvent_EventSource_HUDInventoryChangeMessageEvent_ProcessEvent {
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

struct HUDInventoryChangeMessageEvent;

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

extern BSTGlobalEvent::EventSource<HUDInventoryChangeMessageEvent >* BSTSingletonSDMBase_pinstanceS_HUDInventoryChangeMessageEvent;  // the singleton, in a static buffer

// src: modding community (Buffout 4 PDB)
template <>
BSEventNotifyControl BSTGlobalEvent::EventSource<HUDInventoryChangeMessageEvent >::ProcessEvent(KillSDMEvent& arEvent,
                                                                     BSTEventSource<KillSDMEvent>* apEventSource)
{
    apEventSource->UnregisterSink(this);
    if (BSTSingletonSDMBase_pinstanceS_HUDInventoryChangeMessageEvent) {
        BSTSingletonSDMBase_pinstanceS_HUDInventoryChangeMessageEvent->~EventSource();
        BSTSingletonSDMBase_pinstanceS_HUDInventoryChangeMessageEvent = nullptr;
    }
    return BSEventNotifyControl_Continue;
}
}   // namespace ns_BSTGlobalEvent_EventSource_HUDInventoryChangeMessageEvent_ProcessEvent

// @f4 0x140a4cb80  bscore/BSTGlobalEvent.h:123
namespace ns_BSTGlobalEvent_EventSource_ShowHUDMessageEvent_ProcessEvent {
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

struct ShowHUDMessageEvent;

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

extern BSTGlobalEvent::EventSource<ShowHUDMessageEvent >* BSTSingletonSDMBase_pinstanceS_ShowHUDMessageEvent;  // the singleton, in a static buffer

// src: modding community (Buffout 4 PDB)
template <>
BSEventNotifyControl BSTGlobalEvent::EventSource<ShowHUDMessageEvent >::ProcessEvent(KillSDMEvent& arEvent,
                                                                     BSTEventSource<KillSDMEvent>* apEventSource)
{
    apEventSource->UnregisterSink(this);
    if (BSTSingletonSDMBase_pinstanceS_ShowHUDMessageEvent) {
        BSTSingletonSDMBase_pinstanceS_ShowHUDMessageEvent->~EventSource();
        BSTSingletonSDMBase_pinstanceS_ShowHUDMessageEvent = nullptr;
    }
    return BSEventNotifyControl_Continue;
}
}   // namespace ns_BSTGlobalEvent_EventSource_ShowHUDMessageEvent_ProcessEvent

// @f4 0x140a4cc30  bscore/BSTValueEvent.h:385
namespace ns_BSTValueEventSource_HUDMessageDisplayDataEvent_QHasValue {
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
bool BSTValueEventSource_HUDMessageDisplayDataEvent_QHasValue(LockedFlagF20L28* object)
{
    BSAutoSpinLock locker(&object->lock);
    return object->flag;
}
}   // namespace ns_BSTValueEventSource_HUDMessageDisplayDataEvent_QHasValue

// @f4 0x140a4cd60  bscore/bstevent.h:131
namespace ns_BSTEventSource_HUDInventoryChangeMessageEvent_RegisterSink {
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
void BSTEventSource_HUDInventoryChangeMessageEvent_RegisterSink(EventSinkLists* source, void* pSink)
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
}   // namespace ns_BSTEventSource_HUDInventoryChangeMessageEvent_RegisterSink

// @f4 0x140a4cf10  bscore/bstevent.h:131
namespace ns_BSTEventSource_ShowHUDMessageEvent_RegisterSink {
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
void BSTEventSource_ShowHUDMessageEvent_RegisterSink(EventSinkLists* source, void* pSink)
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
}   // namespace ns_BSTEventSource_ShowHUDMessageEvent_RegisterSink

// @f4 0x140a4d0c0  bscore/bstevent.h:131
namespace ns_BSTEventSource_RegisterSink_HUDMessageDisplayDataEvent {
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
void BSTEventSource_RegisterSink_HUDMessageDisplayDataEvent(EventSinkLists* source, void* pSink)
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
}   // namespace ns_BSTEventSource_RegisterSink_HUDMessageDisplayDataEvent

// @f4 0x140a4d270  bscore/bstevent.h:131
namespace ns_BSTEventSource_CanDisplayNextHUDMessage_RegisterSink {
extern const unsigned char BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];

void BSSpinLock_Lock(BSSpinLock* lock, const char* id);  // BSSpinLock::Lock  // src: PDB 1.10.155

struct BSTEventSink  // src: PDB 1.10.155
{
    virtual ~BSTEventSink() throw();
    virtual uint32_t ProcessEvent(const void* arEvent, void* arSource);
};

template <class T>
struct BSTArray : BSTArrayHeapAllocator, BSTArrayBase  // src: PDB 1.10.155
{
    uint32_t Find(const T& item) const
    {
        uint32_t index = 0xFFFFFFFF;
        for (uint32_t i = 0; i < this->size && index == 0xFFFFFFFF; ++i) {
            if (((const T*)this->data)[i] == item) {
                index = i;
            }
        }
        return index;
    }

    void QRemove(uint32_t index)
    {
        uint32_t count = 1;
        uint32_t tail = this->size - index - 1;
        if (tail < count) {
            count = tail;
        }
        this->MoveItems(this->data, index, this->size - count, count, sizeof(T));
        --this->size;
    }
};

struct BSTEventSource  // src: PDB 1.10.155
{
    BSSpinLock mLock;
    BSTArray<BSTEventSink*> pSinksA;
    BSTArray<BSTEventSink*> pPendingRegistersA;
    BSTArray<BSTEventSink*> pPendingUnregistersA;
    uint8_t cNotifying;
};

struct AllocatorFunctorStorage
{
    const void* vftable;
    void* allocator;
};

// BSTEventSource<CanDisplayNextHUDMessage>::RegisterSink  // src: PDB 1.10.155
void BSTEventSource_CanDisplayNextHUDMessage_RegisterSink(BSTEventSource* this_, BSTEventSink* pSink)
{
    if (pSink == nullptr)
        return;

    BSSpinLock_Lock(&this_->mLock, nullptr);

    BSTArray<BSTEventSink*>* target;
    if (this_->cNotifying > 0) {
        target = &this_->pPendingRegistersA;
        if (target->Find(pSink) == 0xFFFFFFFF) {
            AllocatorFunctorStorage functor;
            functor.vftable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
            functor.allocator = target;
            uint32_t index = target->AddUninitialized(
                reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor),
                target->capacity, 8);
            if (index != 0xFFFFFFFF) {
                BSTEventSink** dest = (BSTEventSink**)target->data + index;
                if (dest)
                    *dest = pSink;
            }
        }
    } else {
        target = &this_->pSinksA;
        if (target->Find(pSink) == 0xFFFFFFFF) {
            AllocatorFunctorStorage functor;
            functor.vftable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
            functor.allocator = target;
            uint32_t index = target->AddUninitialized(
                reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor),
                target->capacity, 8);
            if (index != 0xFFFFFFFF) {
                BSTEventSink** dest = (BSTEventSink**)target->data + index;
                if (dest)
                    *dest = pSink;
            }
        }
    }

    uint32_t unregIndex = this_->pPendingUnregistersA.Find(pSink);
    if (unregIndex != 0xFFFFFFFF) {
        this_->pPendingUnregistersA.QRemove(unregIndex);
    }

    long lockCount = this_->mLock.lockCount;
    if (lockCount - 1 == 0) {
        this_->mLock.owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&this_->mLock.lockCount, 0, lockCount);
    } else {
        _InterlockedDecrement((long*)&this_->mLock.lockCount);
    }
}
}   // namespace ns_BSTEventSource_CanDisplayNextHUDMessage_RegisterSink

// @f4 0x140a4d420  bscore/bstevent.h:131
namespace ns_BSTEventSource_HasHUDMessagesEvent_RegisterSink {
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
void BSTEventSource_HasHUDMessagesEvent_RegisterSink(EventSinkLists* source, void* pSink)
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
}   // namespace ns_BSTEventSource_HasHUDMessagesEvent_RegisterSink

// @f4 0x140a4d5d0  bscore/BSTArray.inl:1146
namespace ns_BSTArray_RemoveFast_HUDInventoryChangeMessageEvent {
void BSTArray_RemoveFast_HUDInventoryChangeMessageEvent(void* storage, uint32_t aiIndex, uint32_t aiHowMany)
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
}   // namespace ns_BSTArray_RemoveFast_HUDInventoryChangeMessageEvent

// @f4 0x140a4d630  bscore/BSTArray.inl:1146
namespace ns_BSTArray_RemoveFast_ShowHUDMessageEvent {
void BSTArray_RemoveFast_ShowHUDMessageEvent(void* storage, uint32_t aiIndex, uint32_t aiHowMany)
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
}   // namespace ns_BSTArray_RemoveFast_ShowHUDMessageEvent

// @f4 0x140a4d690  bscore/BSTObjectArena.h:105
namespace ns_BSTObjectArena_RemoveHeadPage_ShowHUDMessageEvent {
extern "C" void BSTObjectArenaHeapAlloc_Deallocate(void* q, void* blk);
struct Block {
    char data[0xc0];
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
void BSTObjectArena_RemoveHeadPage_ShowHUDMessageEvent(Queue* q, bool abFreeMemory) {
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
}   // namespace ns_BSTObjectArena_RemoveHeadPage_ShowHUDMessageEvent

// @f4 0x140a4d710  bscore/BSTObjectArena.h:105
namespace ns_BSTObjectArena_RemoveHeadPage_ThrottleMessageData {
struct Node
{
    char pad000[0xc0];
    Node* next;           // 0xC0
};

struct Pool
{
    Node* head;           // 0x00
    Pool* self;           // 0x08
    Node* tail;           // 0x10
    Node* freeList;       // 0x18
    void* cursor20;                 // 0x20
    Node* cursor28;       // 0x28
};

void BSTObjectArenaHeapAlloc_Deallocate(Pool* pool, Node* node);

// Removes the head node; frees it with BSTObjectArenaHeapAlloc_Deallocate when release is set, otherwise keeps it on the free list.
void BSTObjectArena_RemoveHeadPage_ThrottleMessageData(Pool* pool, bool abFreeMemory)
{
    Node* node = pool->head;
    Node* next = node->next;
    if (node == pool->tail)
    {
        pool->self = pool;
        pool->cursor20 = 0;
        pool->cursor28 = 0;
        pool->tail = 0;
    }
    else
    {
        pool->cursor28 = next;
    }
    if (abFreeMemory)
    {
        BSTObjectArenaHeapAlloc_Deallocate(pool, node);
        pool->head = next;
    }
    else
    {
        node->next = pool->freeList;
        Node* old = pool->head;
        pool->head = next;
        pool->freeList = old;
    }
}
}   // namespace ns_BSTObjectArena_RemoveHeadPage_ThrottleMessageData

// @f4 0x140a4d790  bscore/BSTObjectArena.h:72
namespace ns_BSTObjectArena_ShowHUDMessageEvent_BSTObjectArenaHeapAlloc_8_Reserve {
// src: reasoned name. The allocator embedded at the start of the pool; 0x141b138a0 is its Allocate(size).
class EmbeddedPoolHeap18 {
public:
    void* BSTObjectArenaHeapAlloc_Allocate(size_t size);

    void* unk00;  // 00
};

// src: reasoned name. One pool block: 8 items of 0x18 bytes, then the link to the next block.
struct PoolBlock18 {
    char items[0xc0];   // 00
    PoolBlock18* next;  // c0
};

// src: reasoned name. A pool of 0x18-byte items carved out of linked blocks.
struct ItemPool18 {
    EmbeddedPoolHeap18 heap;   // 00
    PoolBlock18** tail;        // 08  link field of the last block
    PoolBlock18* current;      // 10  block items are taken from
    PoolBlock18* freeBlocks;   // 18  blocks to reuse
    char* cursor;              // 20  next free item in the current block
    PoolBlock18* first;        // 28
    uint32_t count;            // 30
};

// src: reasoned name (one instance of a block-pool template). Returns room for one more item, starting a new
// block (reused or from the embedded allocator) when the current one is full.
void* BSTObjectArena_ShowHUDMessageEvent_BSTObjectArenaHeapAlloc_8_Reserve(ItemPool18* pool)
{
    if (!pool->current || pool->cursor == pool->current->items + 0xc0) {
        PoolBlock18* block = pool->freeBlocks;
        if (block) {
            pool->freeBlocks = block->next;
        } else {
            block = static_cast<PoolBlock18*>(pool->heap.BSTObjectArenaHeapAlloc_Allocate(sizeof(PoolBlock18)));
        }
        if (block) {
            block->next = 0;
            *pool->tail = block;
            pool->tail = &block->next;
        }
        pool->current = block;
        pool->cursor = block->items;
        if (!pool->first) {
            pool->first = block;
        }
    }
    char* item = pool->cursor;
    ++pool->count;
    pool->cursor = item + 0x18;
    return item;
}
}   // namespace ns_BSTObjectArena_ShowHUDMessageEvent_BSTObjectArenaHeapAlloc_8_Reserve

// @f4 0x140a4d820  bscore/BSTObjectArena.h:72
namespace ns_BSTObjectArena_ThrottleMessageData_BSTObjectArenaHeapAlloc_8_Reserve {
// src: reasoned name. The allocator embedded at the start of the pool; 0x141b138a0 is its Allocate(size).
class EmbeddedPoolHeap18 {
public:
    void* BSTObjectArenaHeapAlloc_Allocate(size_t size);

    void* unk00;  // 00
};

// src: reasoned name. One pool block: 8 items of 0x18 bytes, then the link to the next block.
struct PoolBlock18 {
    char items[0xc0];   // 00
    PoolBlock18* next;  // c0
};

// src: reasoned name. A pool of 0x18-byte items carved out of linked blocks.
struct ItemPool18 {
    EmbeddedPoolHeap18 heap;   // 00
    PoolBlock18** tail;        // 08  link field of the last block
    PoolBlock18* current;      // 10  block items are taken from
    PoolBlock18* freeBlocks;   // 18  blocks to reuse
    char* cursor;              // 20  next free item in the current block
    PoolBlock18* first;        // 28
    uint32_t count;            // 30
};

// src: reasoned name (one instance of a block-pool template). Returns room for one more item, starting a new
// block (reused or from the embedded allocator) when the current one is full.
void* BSTObjectArena_ThrottleMessageData_BSTObjectArenaHeapAlloc_8_Reserve(ItemPool18* pool)
{
    if (!pool->current || pool->cursor == pool->current->items + 0xc0) {
        PoolBlock18* block = pool->freeBlocks;
        if (block) {
            pool->freeBlocks = block->next;
        } else {
            block = static_cast<PoolBlock18*>(pool->heap.BSTObjectArenaHeapAlloc_Allocate(sizeof(PoolBlock18)));
        }
        if (block) {
            block->next = 0;
            *pool->tail = block;
            pool->tail = &block->next;
        }
        pool->current = block;
        pool->cursor = block->items;
        if (!pool->first) {
            pool->first = block;
        }
    }
    char* item = pool->cursor;
    ++pool->count;
    pool->cursor = item + 0x18;
    return item;
}
}   // namespace ns_BSTObjectArena_ThrottleMessageData_BSTObjectArenaHeapAlloc_8_Reserve

// @f4 0x140a4d8b0  bscore/BSTValueEvent.h:367
namespace ns_BSTValueEventSource_HUDMessageDisplayDataEvent_SetValue {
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

void BSTOptional_ShowHUDMessageEvent_SetValue(void* value, const void* event) throw();      // assigns the optional value from the event
void BSTValueEventSource_HUDMessageDisplayDataEvent_BroadcastEvent(LockedValueFields18* source) throw();          // sends the new value to the sinks

// src: reasoned name (one instance of the BSTValueEventSource<Event> template; which event is not recorded where
// it can be read). Under the lock, stores the value and sends it to the sinks.
void BSTValueEventSource_HUDMessageDisplayDataEvent_SetValue(LockedValueFields18* source, const void* arValue)
{
    BSAutoSpinLock locker(&source->lock);
    BSTOptional_ShowHUDMessageEvent_SetValue(source->value, arValue);
    BSTValueEventSource_HUDMessageDisplayDataEvent_BroadcastEvent(source);
}
}   // namespace ns_BSTValueEventSource_HUDMessageDisplayDataEvent_SetValue

// @f4 0x140a4d950  bscore/bstevent.h:166
namespace ns_BSTEventSource_HUDInventoryChangeMessageEvent_UnregisterSink {
extern "C" {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void BSTArray_RemoveFast_HUDInventoryChangeMessageEvent(void* array, uint32_t index, uint32_t count);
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
            BSTArray_RemoveFast_HUDInventoryChangeMessageEvent(&sinks, sinkIdx, 1);
        }
    }

    uint32_t regIdx = pendingRegisters.Find(pSink);
    if (regIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pendingRegisters.RemoveFast(regIdx);
    }

    UnlockSpinLock(lock);
}
}   // namespace ns_BSTEventSource_HUDInventoryChangeMessageEvent_UnregisterSink

// @f4 0x140a4daf0  bscore/bstevent.h:166
namespace ns_BSTEventSource_ShowHUDMessageEvent_UnregisterSink {
extern "C" {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void BSTArray_RemoveFast_ShowHUDMessageEvent(void* array, uint32_t index, uint32_t count);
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
            BSTArray_RemoveFast_ShowHUDMessageEvent(&sinks, sinkIdx, 1);
        }
    }

    uint32_t regIdx = pendingRegisters.Find(pSink);
    if (regIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pendingRegisters.RemoveFast(regIdx);
    }

    UnlockSpinLock(lock);
}
}   // namespace ns_BSTEventSource_ShowHUDMessageEvent_UnregisterSink

// @f4 0x140a4dc90  bscore/bstevent.h:166
namespace ns_BSTEventSource_UnregisterSink_HUDMessageDisplayDataEvent {
extern "C" {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void BSTArray_RemoveFast_BSTValueRequestEvent_HUDMessageDisplayDataEvent(void* array, uint32_t index, uint32_t count);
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
            BSTArray_RemoveFast_BSTValueRequestEvent_HUDMessageDisplayDataEvent(&sinks, sinkIdx, 1);
        }
    }

    uint32_t regIdx = pendingRegisters.Find(pSink);
    if (regIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pendingRegisters.RemoveFast(regIdx);
    }

    UnlockSpinLock(lock);
}
}   // namespace ns_BSTEventSource_UnregisterSink_HUDMessageDisplayDataEvent

// @f4 0x140a4de30  bscore/bstevent.h:166
namespace ns_BSTEventSource_CanDisplayNextHUDMessage_UnregisterSink {
extern "C" {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void BSTArray_RemoveFast_BSTEventSink_CanDisplayNextHUDMessage(void* array, uint32_t index, uint32_t count);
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
            BSTArray_RemoveFast_BSTEventSink_CanDisplayNextHUDMessage(&sinks, sinkIdx, 1);
        }
    }

    uint32_t regIdx = pendingRegisters.Find(pSink);
    if (regIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pendingRegisters.RemoveFast(regIdx);
    }

    UnlockSpinLock(lock);
}
}   // namespace ns_BSTEventSource_CanDisplayNextHUDMessage_UnregisterSink

// @f4 0x140a4dfd0  bscore/bstevent.h:166
namespace ns_BSTEventSource_HasHUDMessagesEvent_UnregisterSink {
extern "C" {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void BSTArray_RemoveFast_BSTEventSink_HasHUDMessagesEvent(void* array, uint32_t index, uint32_t count);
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
            BSTArray_RemoveFast_BSTEventSink_HasHUDMessagesEvent(&sinks, sinkIdx, 1);
        }
    }

    uint32_t regIdx = pendingRegisters.Find(pSink);
    if (regIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pendingRegisters.RemoveFast(regIdx);
    }

    UnlockSpinLock(lock);
}
}   // namespace ns_BSTEventSource_HasHUDMessagesEvent_UnregisterSink

// @f4 0x142a7aba0  bsmain/bspointerhandlemanager.h:615
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_HUDMessagesModel {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_HUDMessagesModel();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_HUDMessagesModel() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_HUDMessagesModel);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_HUDMessagesModel

// @f4 0x142a7abd0  bsmain/bspointerhandlemanager.h:614
void BSReadWriteLock_ctor(void* object);
extern char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock;

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_HUDMessagesModel()
{
    BSReadWriteLock_ctor(&BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}

// @f4 0x142a7abe0  bsresource/BSResourceEntryDB.h:534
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

// @f4 0x142a7ac30  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_HUDMessagesModel {
void atexit_atonexit(void* object);
extern char atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_HUDMessagesModel;

void init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_HUDMessagesModel()
{
    atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_HUDMessagesModel);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_HUDMessagesModel

// @f4 0x142a7ac40  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_HUDMessagesModel {
void atexit_atonexit(void* object);
extern char atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_HUDMessagesModel;

void init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_HUDMessagesModel()
{
    atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_HUDMessagesModel);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_HUDMessagesModel

// @f4 0x142a7ac50  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_HUDMessagesModel {
void atexit_atonexit(void* object);
extern char atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_HUDMessagesModel;

void init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_HUDMessagesModel()
{
    atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_HUDMessagesModel);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_HUDMessagesModel

// @f4 0x142a7ac60  bscore/bscoremath.h:47
namespace ns_init_DEG_15_HUDMessagesModel {
extern float DEG_1_HUDMessagesModel;
extern float real_41700000;
extern float DEG_15_HUDMessagesModel;

void init_DEG_15_HUDMessagesModel()
{
	DEG_15_HUDMessagesModel = real_41700000 * DEG_1_HUDMessagesModel;
}
}   // namespace ns_init_DEG_15_HUDMessagesModel

// @f4 0x142a7ac80  bscore/bscoremath.h:44
namespace ns_init_DEG_1_HUDMessagesModel {
extern float DEG_TO_RAD_HUDMessagesModel;
extern float DEG_1_HUDMessagesModel;

void init_DEG_1_HUDMessagesModel()
{
    DEG_1_HUDMessagesModel = DEG_TO_RAD_HUDMessagesModel;
}
}   // namespace ns_init_DEG_1_HUDMessagesModel

// @f4 0x142a7aca0  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_HUDMessagesModel[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_HUDMessagesModel()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_HUDMessagesModel, 0);
}

// @f4 0x142a7ad10  bshavok/bhkconvert.h:58
namespace ns_init_bhkConvert_fBS2HkScaleSC_HUDMessagesModel {
extern float fHk2BSScaleSC_HUDMessagesModel;
extern float fBS2HkScaleSC_HUDMessagesModel;

float init_bhkConvert_fBS2HkScaleSC_HUDMessagesModel()
{
    fBS2HkScaleSC_HUDMessagesModel = 1.0f / fHk2BSScaleSC_HUDMessagesModel;
    return 1.0f / fHk2BSScaleSC_HUDMessagesModel;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_HUDMessagesModel

// @f4 0x142a7ad30  bspathfinding/MovementDefines.h:247
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_HUDMessagesModel {
extern float DEG_15_HUDMessagesModel;
extern float fMaxAngleToConsiderForwardC_HUDMessagesModel;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_HUDMessagesModel()
{
    fMaxAngleToConsiderForwardC_HUDMessagesModel = DEG_15_HUDMessagesModel;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_HUDMessagesModel

// @f4 0x142a7ad50  bspathfinding/MovementDefines.h:205
namespace ns_init_Movement_Constants_fSmallAngleS_HUDMessagesModel {
extern float DEG_1_HUDMessagesModel;
extern float fSmallAngleS_HUDMessagesModel;

void init_Movement_Constants_fSmallAngleS_HUDMessagesModel()
{
    fSmallAngleS_HUDMessagesModel = DEG_1_HUDMessagesModel;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_HUDMessagesModel

// @f4 0x142a7ad70  bspathfinding/MovementDefines.h:208
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_HUDMessagesModel {
extern float DEG_1_HUDMessagesModel;
extern float fSmallAngleSpeedS_HUDMessagesModel;

void init_Movement_Constants_fSmallAngleSpeedS_HUDMessagesModel()
{
    fSmallAngleSpeedS_HUDMessagesModel = DEG_1_HUDMessagesModel;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_HUDMessagesModel

// @f4 0x142a7ad90  bshavok/bhkconvert.h:61
namespace ns_init_bhkConvert_vBS2HkScaleSC_HUDMessagesModel {
extern float fBS2HkScaleSC_HUDMessagesModel;
extern float vBS2HkScaleSC_HUDMessagesModel;
extern float vBS2HkScaleSC_m128_f32_1_HUDMessagesModel;
extern float vBS2HkScaleSC_m128_f32_2_HUDMessagesModel;

void init_bhkConvert_vBS2HkScaleSC_HUDMessagesModel()
{
	vBS2HkScaleSC_HUDMessagesModel = fBS2HkScaleSC_HUDMessagesModel;
	vBS2HkScaleSC_m128_f32_1_HUDMessagesModel = fBS2HkScaleSC_HUDMessagesModel;
	vBS2HkScaleSC_m128_f32_2_HUDMessagesModel = fBS2HkScaleSC_HUDMessagesModel;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_HUDMessagesModel

// @f4 0x142a7adc0  bshavok/bhkconvert.h:55
namespace ns_init_bhkConvert_vHk2BSScaleSC_HUDMessagesModel {
extern float fHk2BSScaleSC_HUDMessagesModel;
extern float vHk2BSScaleSC_HUDMessagesModel;
extern float vHk2BSScaleSC_m128_f32_1_HUDMessagesModel;
extern float vHk2BSScaleSC_m128_f32_2_HUDMessagesModel;

void init_bhkConvert_vHk2BSScaleSC_HUDMessagesModel()
{
	vHk2BSScaleSC_HUDMessagesModel = fHk2BSScaleSC_HUDMessagesModel;
	vHk2BSScaleSC_m128_f32_1_HUDMessagesModel = fHk2BSScaleSC_HUDMessagesModel;
	vHk2BSScaleSC_m128_f32_2_HUDMessagesModel = fHk2BSScaleSC_HUDMessagesModel;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_HUDMessagesModel

// @f4 0x142bc9610
namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_HUDMessagesModel {
struct NiRefObject {
    virtual void Destroy();
    virtual void DeleteThis();

    long m_uiRefCount;

    void Release() {
        const uint32_t remaining = _InterlockedExchangeAdd(&m_uiRefCount, -1) - 1;
        if (!(remaining & 0x3ff)) {
            DeleteThis();
        }
    }
};

struct ObjectHandleSlot {
    NiRefObject* object;
    uint32_t generation;
    uint32_t nextFreeSlot;
};

const int32_t HandleSlotCount = 1 << 21;
extern ObjectHandleSlot BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[HandleSlotCount];

void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_HUDMessagesModel() {
    int32_t index = HandleSlotCount - 1;
    ObjectHandleSlot* slot = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject + HandleSlotCount;
    do {
        NiRefObject* object = (--slot)->object;
        if (object) {
            object->Release();
        }
    } while (--index >= 0);
}
}   // namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_HUDMessagesModel

// @f4 0x142bc9670
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_HUDMessagesModel()
{
}

// @f4 0x142bc9680
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_HUDMessagesModel {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_HUDMessagesModel()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_HUDMessagesModel

// @f4 0x142bc9690
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_HUDMessagesModel {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_HUDMessagesModel()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_HUDMessagesModel
