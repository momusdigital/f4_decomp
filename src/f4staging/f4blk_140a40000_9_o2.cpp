// src/f4staging/f4blk_140a40000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSFixedString.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include "BSTArray.h"

// @f4 0x140a491a0
namespace f4m_140a491a0 {
extern void FUN_141b137e0(void *queue, void *block);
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
    FUN_141b137e0(this, first);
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
extern void FUN_1400244d0(BSSpinLock *, unsigned);
struct QueueLock {
  BSSpinLock *mutex;
  QueueLock(BSSpinLock &lock) : mutex(&lock) { FUN_1400244d0(mutex, 0); }
  void release() {
    if (mutex)
      unlock(*mutex);
  }
};
extern void FUN_141b41e60(BSFixedString *);
struct Message {
  BSFixedString text;
  unsigned long long display[2];
  void destroy() { FUN_141b41e60(&text); }
};
struct IconMessage {
  BSFixedString text, icon;
  unsigned long long display;
  void destroy() {
    FUN_141b41e60(&icon);
    FUN_141b41e60(&text);
  }
};
struct MessageState;
extern void FUN_140a4bcc0(MessageState *);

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

unsigned FUN_140a491a0(HUDMessagesModel *model) {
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
      FUN_141b137e0(&queue, queue.spare);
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
      FUN_141b137e0(&queue, queue.spare);
      queue.spare = next;
    }

    guard.release();
  }
  FUN_140a4bcc0(&model->state);
  return 0;
}
}   // namespace f4m_140a491a0

// @f4 0x140a49400
namespace f4m_140a49400 {
class ForwardedItem;

// src: reasoned name. An object with a collection at +0x128.
struct CollectionAt128 {
    char unk00[0x128];
    char collection[1];  // 128
};

void FUN_140a4f390(void* collection, ForwardedItem* item);  // adds the item to the collection

// src: reasoned name (one instance of a handler template). Adds the held item to the collection at +0x128 and
// returns 0.
uint32_t FUN_140a49400(CollectionAt128* object, ForwardedItem** item)
{
    FUN_140a4f390(object->collection, *item);
    return 0;
}
}   // namespace f4m_140a49400

// @f4 0x140a49680
namespace f4m_140a49680 {
extern void* DAT_1438ccfd0;

void FUN_140006a20(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_140a49680(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_140006a20(static_cast<char*>(DAT_1438ccfd0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_140a49680

// @f4 0x140a49700
namespace f4m_140a49700 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd8;
void FUN_140006840(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FUN_140a49700(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        FUN_140006840(&DAT_1438ccfd8->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_140a49700

// @f4 0x140a49790
namespace f4m_140a49790 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140a49790(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_1400041b0(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140a49790

// @f4 0x140a497e0
namespace f4m_140a497e0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140a497e0(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_1400041b0(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140a497e0

// @f4 0x140a49860
namespace f4m_140a49860 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_140a49860(void*, void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140a49860

// @f4 0x140a49880
namespace f4m_140a49880 {
extern void* DAT_1438ccfd8;
void FUN_140004050(void* manager, void* object);

// Hands the object to the global manager and reports success.
bool FUN_140a49880(void* object) {
    FUN_140004050(DAT_1438ccfd8, object);
    return true;
}
}   // namespace f4m_140a49880

// @f4 0x140a49930
namespace f4m_140a49930 {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t FUN_140a49930(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140a49930

// @f4 0x140a49980
namespace f4m_140a49980 {
struct TrackedObject;

// BSTArray<TrackedObject*>: the shared heap block followed by the element count.
struct ObjectArray : BSTArrayHeapAllocator, BSTArrayBase
{
    TrackedObject** items() const { return static_cast<TrackedObject**>(data); }

    uint32_t FUN_140a49980(TrackedObject* const& object) const;
};

// Index of the first slot holding object, or 0xffffffff.
uint32_t ObjectArray::FUN_140a49980(TrackedObject* const& object) const
{
    uint32_t index = 0xffffffff;
    for (uint32_t i = 0; i < size && index == 0xffffffff; ++i)
    {
        if (items()[i] == object)
            index = i;
    }
    return index;
}
}   // namespace f4m_140a49980

// @f4 0x140a499d0
namespace f4m_140a499d0 {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t FUN_140a499d0(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140a499d0

// @f4 0x140a49a20
namespace f4m_140a49a20 {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t FUN_140a49a20(PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (array->elements[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140a49a20

// @f4 0x140a49a70
namespace f4m_140a49a70 {
struct Object_140a49a70 {
    void* value;                    
    uint64_t unk08;                 
    uint64_t unk10;                 
};

struct Chunk_140a49a70 {
    Object_140a49a70 entries[8];     
    Chunk_140a49a70* next;          
};

struct Queue_140a49a70 {
    Chunk_140a49a70* chunk;         
    uint64_t unk08;                 
    uint64_t unk10;                 
    uint64_t unk18;                 
    uint64_t unk20;                 
    Object_140a49a70* cursor;        
    uint32_t remaining;             
};

struct SearchContext_140a49a70 {
    uint8_t* found;                 
    void** needle;                  
};

uint32_t FUN_140a49a70(Queue_140a49a70* queue, SearchContext_140a49a70* context)
{
    uint32_t result = 1;
    Chunk_140a49a70* chunk = queue->chunk;
    uint32_t remaining = queue->remaining;
    Object_140a49a70* cursor = queue->cursor;
    Object_140a49a70* bufferEnd = chunk->entries + 8;

    while (remaining != 0)
    {
        --remaining;
        if (result != 1)
            break;

        void* needle = *context->needle;
        bool equal = cursor->value == needle;
        *context->found = equal;
        result = (*context->found == 0);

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
}   // namespace f4m_140a49a70

// @f4 0x140a49b60
namespace f4m_140a49b60 {
struct LazyStatic;
struct LazyResult;
struct LazyArgument;

LazyResult* FUN_140a4a660(LazyStatic* object, LazyArgument* argument);  // sets up the static object

extern LazyStatic DAT_145a620e0;   // the static object
extern LazyResult* DAT_145a620d0;  // the cached result

// src: reasoned name (one instance of a lazy initializer). Sets up the static object with the argument the first
// time.
void FUN_140a49b60(LazyArgument* argument)
{
    if (!DAT_145a620d0) {
        DAT_145a620d0 = FUN_140a4a660(&DAT_145a620e0, argument);
    }
}
}   // namespace f4m_140a49b60

// @f4 0x140a49b90
namespace f4m_140a49b90 {
struct LazyStatic;
struct LazyResult;
struct LazyArgument;

LazyResult* FUN_140a4a710(LazyStatic* object, LazyArgument* argument);  // sets up the static object

extern LazyStatic DAT_145a62150;   // the static object
extern LazyResult* DAT_145a620d8;  // the cached result

// src: reasoned name (one instance of a lazy initializer). Sets up the static object with the argument the first
// time.
void FUN_140a49b90(LazyArgument* argument)
{
    if (!DAT_145a620d8) {
        DAT_145a620d8 = FUN_140a4a710(&DAT_145a62150, argument);
    }
}
}   // namespace f4m_140a49b90

// @f4 0x140a49bc0
namespace f4m_140a49bc0 {
struct LazyStatic;
struct LazyResult;
struct LazyArgument;

LazyResult* FUN_140a4a660(LazyStatic* object, LazyArgument* argument);  // sets up the static object

extern LazyStatic DAT_145a620e0;   // the static object
extern LazyResult* DAT_145a620d0;  // the cached result

// src: reasoned name (one instance of a lazy initializer). Sets up the static object with the argument the first
// time.
void FUN_140a49bc0(LazyArgument* argument)
{
    if (!DAT_145a620d0) {
        DAT_145a620d0 = FUN_140a4a660(&DAT_145a620e0, argument);
    }
}
}   // namespace f4m_140a49bc0

// @f4 0x140a49bf0
namespace f4m_140a49bf0 {
struct LazyStatic;
struct LazyResult;
struct LazyArgument;

LazyResult* FUN_140a4a710(LazyStatic* object, LazyArgument* argument);  // sets up the static object

extern LazyStatic DAT_145a62150;   // the static object
extern LazyResult* DAT_145a620d8;  // the cached result

// src: reasoned name (one instance of a lazy initializer). Sets up the static object with the argument the first
// time.
void FUN_140a49bf0(LazyArgument* argument)
{
    if (!DAT_145a620d8) {
        DAT_145a620d8 = FUN_140a4a710(&DAT_145a62150, argument);
    }
}
}   // namespace f4m_140a49bf0

// @f4 0x140a49c20
namespace f4m_140a49c20 {
// Element array with the engine's heap block at offset 0 and the element count at offset 0x10.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Returns whether the array holds an element equal to the key.
bool FUN_140a49c20(PointerArray* array, void** key) {
    int index = -1;
    for (uint32_t i = 0; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index != -1;
}
}   // namespace f4m_140a49c20

// @f4 0x140a49c80
namespace f4m_140a49c80 {
// Element array with the engine's heap block at offset 0 and the element count at offset 0x10.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Returns whether the array holds an element equal to the key.
bool FUN_140a49c80(PointerArray* array, void** key) {
    int index = -1;
    for (uint32_t i = 0; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index != -1;
}
}   // namespace f4m_140a49c80

// @f4 0x140a49ce0
namespace f4m_140a49ce0 {
// Element array with the engine's heap block at offset 0 and the element count at offset 0x10.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Returns whether the array holds an element equal to the key.
bool FUN_140a49ce0(PointerArray* array, void** key) {
    int index = -1;
    for (uint32_t i = 0; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index != -1;
}
}   // namespace f4m_140a49ce0

// @f4 0x140a49d40
namespace f4m_140a49d40 {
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

    bool FUN_140a49d40(Object* const& object) const;
};

bool ObjectArray::FUN_140a49d40(Object* const& object) const
{
    return Find(object) != UINT32_MAX;
}
}   // namespace f4m_140a49d40

// @f4 0x140a49da0
namespace f4m_140a49da0 {
struct Manager140a49da0 {
    char pad00[0x10];
    char items[1];  // 10
};

struct Source140a49da0 {
    char pad00[0x10];
    char data[1];   // 10
};

// The lazily created manager, the source it is built from, and the creator.
extern Manager140a49da0* DAT_145a61b78;
extern Source140a49da0* DAT_1458cec18;
extern char DAT_145a61ca0[];
Manager140a49da0* FUN_140a41060(void* storage, void* source);
void FUN_140a4bfa0(void* items, void* item);

// Add `item` to the manager, creating the manager on first use.
void FUN_140a49da0(void* item)
{
    Manager140a49da0* manager = DAT_145a61b78;
    if (manager == NULL)
    {
        manager = FUN_140a41060(DAT_145a61ca0, DAT_1458cec18->data);
        DAT_145a61b78 = manager;
    }
    FUN_140a4bfa0(manager->items, item);
}
}   // namespace f4m_140a49da0

// @f4 0x140a49df0
namespace f4m_140a49df0 {
struct Pool;
struct Item;

struct Part {
    char unknown000[1];
};

// An object whose working part sits at +0x10.  src: reasoned name
struct Owner {
    char unknown000[0x10];
    Part part;
};

extern Owner* DAT_145a61b70;
extern Owner* DAT_1458cec18;
extern Pool DAT_145a61c30;
Owner* FUN_140a41270(Pool* pool, Part* part);
void FUN_140a4c2a0(Part* part, Item* item);

// Creates the global on first use, then hands it the item.
void FUN_140a49df0(Item* item)
{
    if (!DAT_145a61b70)
        DAT_145a61b70 = FUN_140a41270(&DAT_145a61c30, &DAT_1458cec18->part);
    FUN_140a4c2a0(&DAT_145a61b70->part, item);
}
}   // namespace f4m_140a49df0

// @f4 0x140a49e40
namespace f4m_140a49e40 {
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

extern EventRegistry* DAT_145a61b90;
extern EventRegistry* DAT_1458cec18;
extern EventRegistry DAT_145a61df0;

EventRegistry* FUN_140a41480(EventRegistry* storage, EventSource* shutdownEvents);
void FUN_140a4c5a0(EventSource* source, EventSink* sink);

void FUN_140a49e40(EventSink* sink)
{
    EventRegistry* registry = DAT_145a61b90;
    if (!registry)
        DAT_145a61b90 = registry = FUN_140a41480(&DAT_145a61df0, &DAT_1458cec18->source);

    FUN_140a4c5a0(&registry->source, sink);
}
}   // namespace f4m_140a49e40

// @f4 0x140a49e90
namespace f4m_140a49e90 {
// src: RTTI (??_7?$BSTEventSink@UKillSDMEvent@BSTGlobalEvent@@@@6B@) - lazy-initialised KillSDMEvent sink.
struct KillSDMEvent;

// Stand-in for the object constructed by FUN_140a4a660. Only the fields needed here are declared.
struct KillSDMSink {
    void* vtable;       // +0x00
    int unk08;          // +0x08
    int unk0c;          // +0x0c
    BSSpinLock lock;    // +0x10
};

// src: RTTI (BSTGlobalEvent) - the owning global-event object, allocated elsewhere.
struct GlobalEventOwner;
extern void* DAT_1458cec18;

// The cached singleton and its in-place storage.
extern KillSDMSink* DAT_145a620d0;
extern KillSDMSink DAT_145a620e0;

extern "C" KillSDMSink* FUN_140a4a660(KillSDMSink* obj, void* owner);
extern "C" void FUN_140a4cd60(BSSpinLock* lock, KillSDMEvent* event);

void FUN_140a49e90(KillSDMEvent* event)
{
    KillSDMSink* sink = DAT_145a620d0;
    if (!sink) {
        sink = FUN_140a4a660(&DAT_145a620e0, (char*)DAT_1458cec18 + 0x10);
        DAT_145a620d0 = sink;
    }
    FUN_140a4cd60(&sink->lock, event);
}
}   // namespace f4m_140a49e90

// @f4 0x140a49f30
namespace f4m_140a49f30 {
struct Manager140a49f30 {
    char pad00[0x10];
    char items[1];  // 10
};

struct Source140a49f30 {
    char pad00[0x10];
    char data[1];   // 10
};

// The lazily created manager, the source it is built from, and the creator.
extern Manager140a49f30* DAT_145a61b98;
extern Source140a49f30* DAT_1458cec18;
extern char DAT_145a61e60[];
Manager140a49f30* FUN_140a41110(void* storage, void* source);
void FUN_140a4d0c0(void* items, void* item);

// Add `item` to the manager, creating the manager on first use.
void FUN_140a49f30(void* item)
{
    Manager140a49f30* manager = DAT_145a61b98;
    if (manager == NULL)
    {
        manager = FUN_140a41110(DAT_145a61e60, DAT_1458cec18->data);
        DAT_145a61b98 = manager;
    }
    FUN_140a4d0c0(manager->items, item);
}
}   // namespace f4m_140a49f30
