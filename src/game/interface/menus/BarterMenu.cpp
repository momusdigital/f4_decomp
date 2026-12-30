// Functions of game/interface/menus/BarterMenu in the original source (src: PDB 1.10.155).
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSIntrusiveRefCounted.h"
#include "BSTArray.h"
#include <new>
#include "BSSpinLock.h"
#include "NiRefObject.h"
#include "TESForm.h"
#include "Actor.h"
#include "BSTArray_inst.h"
#include <stdint.h>
#include <stdlib.h>
#include "BSUntypedPointerHandle_21_5.h"
#include "BSExtraData.h"
#include <intrin.h>
#include <cstdint>
#include <string.h>
#include <stddef.h>
#include "MemoryManager.h"
#include "shared/AllocatorStub.h"
#include "shared/ArrayQuickSortFunctor.h"
#include "shared/BSFixedStringIBSTCreatorIProcedureEntry.h"
#include "shared/BSTScatterTableDefaultKVStorage.h"
#include "shared/BSTScatterTableEntry.h"
#include "shared/BSTScatterTableHeapAllocator.h"
#include "shared/ChainTarget.h"
#include "shared/EntryManager.h"
#include "shared/Form.h"
#include "shared/HashMap.h"
#include "shared/HashMapEntry.h"
#include "shared/ManagedObject.h"
#include "shared/Member18_Object.h"
#include "shared/NiPtrElem.h"
#include "shared/NiRefObj.h"
#include "shared/NoOpPreviousValueFunctor.h"
#include "shared/OwnerStandIn.h"
#include "shared/ReadWriteLock.h"
#include "shared/SetEntry.h"
#include "shared/SetTable.h"
#include "shared/Handler.h"
#include "shared/ScatterEntry.h"
#include "TESObjectREFR.h"
#include "BSHandleRefObject.h"
#include "shared/HandleManager.h"
#include "BSReadWriteLock.h"
#include "BaseFormComponent.h"
#include "types/ExtraDataList.h"
#include "types/TESContainer.h"
#include "types/BSGFxShaderFXTarget.h"
#include "types/InventoryUserUIInterfaceEntry.h"
#include "types/InventoryUserUIInterface.h"
#include "types/BGSInventoryItem.h"
#include "types/BarterMenu.h"
#include "enums/BSContainer.h"
#include "enums/UI_MESSAGE_TYPE.h"

// @f4 0x140af96f0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BarterMenu_lambda_3917b636_operator_call {
extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool BarterMenu_lambda_3917b636_operator_call(uint32_t* key, uint64_t* aHandle) {
    if (*aHandle != 0) {
        BSResource_Streamer_RescheduleEntry_NiNode(&BSTSingletonSDMBase_pinstanceS_BSModelDB->field_0200, *aHandle, *key);
    }
    return false;
}
}   // namespace ns_BarterMenu_lambda_3917b636_operator_call

// @f4 0x140af9740  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BarterMenu_lambda_4b841932_operator_call {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

extern EntryManager* BSTSingletonSDMBase_pinstanceS_BSModelDB;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, Entry* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool BarterMenu_lambda_4b841932_operator_call(void* context, Entry** aHandle)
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
}   // namespace ns_BarterMenu_lambda_4b841932_operator_call

// @f4 0x140af9790  game/interface/menus/BarterMenu.cpp:43
namespace ns_OpenBarterMenuMessage_ctor {
struct OpenBarterMenuMessage;

struct OpenBarterMenuMessage
{
	void** pVtable;
	char pad08[0x10];
	Member18_Object k18;
};

extern void* OpenBarterMenuMessage_vftable[];
void UIMessage_ctor();
void Actor_GetActorHandle(unsigned __int64, void*);

OpenBarterMenuMessage* OpenBarterMenuMessage_ctor(OpenBarterMenuMessage* apThis, unsigned __int64 arBarterRef)
{
	UIMessage_ctor();
	apThis->pVtable = OpenBarterMenuMessage_vftable;
	Actor_GetActorHandle(arBarterRef, &apThis->k18);
	return apThis;
}
}   // namespace ns_OpenBarterMenuMessage_ctor

// @f4 0x140af97f0  game/interface/menus/BarterMenu.cpp:53
// src: reasoned name. What virtual slot 2 returns: the value read at +0x18.
struct ReportedRecord {
    char unk00[0x18];
    uint32_t value;  // 18
};

// src: reasoned name. An object whose virtual slot 2 returns its record.
class RecordSource {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual ReportedRecord* GetRecord();  // 02 (reasoned name)
};

// src: reasoned name. A 32-bit value handed back.
struct ReportedValue {
    uint32_t value;  // 00
};

// src: reasoned name (a getter returning a small struct). The value of the source's record.
ReportedValue* OpenBarterMenuMessage_GetBarterRef(ReportedValue* result, RecordSource* source)
{
    result->value = source->GetRecord()->value;
    return result;
}

// @f4 0x140af9820  game/interface/menus/BarterMenu.cpp:210
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_BarterMenuTentativeInventoryUIInterface_AddEntry {
#define BSTARRAY_SPECIAL_MEMBERS
class TESBoundObject;
template <int I, int A> class BSUntypedPointerHandle {
public:
  unsigned iBits;
};
template <class T, class H> class BSPointerHandle : public H {
public:
  BSPointerHandle(const BSPointerHandle &rhs) { iBits = rhs.iBits; }
};
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>
    ObjectHandle;
class BGSInventoryItem {
public:
  class Stack {
  public:
    char stackState[0x18];
    ExtraDataList *spExtra;
  };
  const Stack *GetStackAt(unsigned) const;
};
class BGSInventoryInterface {
public:
  const BGSInventoryItem *RequestInventoryItem(const unsigned &) const;
};
extern BGSInventoryInterface *BSTSingletonSDMBase_pinstanceS_BGSInventoryInterface;
class InventoryInterface {
public:
  class Handle {
  public:
    Handle(ObjectHandle, TESBoundObject *);
    Handle(const Handle &rhs) { InventoryInterface_Handle_ctor_BGSInventoryInterface(rhs); }
    ~Handle() { InventoryInterface_Handle_dtor(); }
    void InventoryInterface_Handle_ctor_BGSInventoryInterface(const Handle &);
    void InventoryInterface_Handle_dtor();
    unsigned uiID;
  };
};
class BSTSmallArrayHeapAllocatorCore {
public:
  unsigned uiAllocSize : 31;
  unsigned uiUsingInternalBuffer : 1;
  union {
    unsigned short internal[4];
    unsigned short *heap;
  } Buffer;
  void Deallocate();
  unsigned short *GetData() {
    return uiUsingInternalBuffer ? Buffer.internal : Buffer.heap;
  }
  BSTSmallArrayHeapAllocatorCore() {
    uiAllocSize = 0;
    uiUsingInternalBuffer = 1;
  }
};
class StackIndices : public BSTSmallArrayHeapAllocatorCore,
                     public BSTArrayBase {
public:
  StackIndices() {}
  StackIndices(const StackIndices &rhs) { rhs.BSTArray_CopyTo_ushort_8(*this); }
  bool BSTArray_CopyTo_ushort_8(StackIndices &) const;
  ~StackIndices() {
    if (GetData()) {
      Deallocate();
      size = 0;
    }
  }
};
class InventoryUserUIInterfaceEntry {
public:
  InventoryInterface::Handle hInvHandle;
  StackIndices usStackIndexA;
  void AddStackID(unsigned);
  InventoryUserUIInterfaceEntry(ObjectHandle &owner, TESBoundObject *object,
                                unsigned stackID)
      : hInvHandle(owner, object) {
    AddStackID(stackID);
  }
};
class ContainerMenuBase {
public:
  class ItemSorter {
  public:
    int operator()(const InventoryUserUIInterfaceEntry &,
                   const InventoryUserUIInterfaceEntry &) const;
  };
};
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
  T *begin() { return !size ? 0 : static_cast<T *>(data); }
  T *end() { return !size ? 0 : static_cast<T *>(data) + size; }
  T &operator[](unsigned i) { return static_cast<T *>(data)[i]; }
  __forceinline void SortedInsert(const T &newEntry,
                                  ContainerMenuBase::ItemSorter &arSorter) {
    unsigned index = ~0u;
    if (size == 0) {
      index = 0;
    } else {
      int low = 0, high = int(size) - 1;
      while (low <= high && index == ~0u) {
        int mid = low + ((high - low) >> 1);
        int cmp = arSorter(newEntry, (*this)[unsigned(mid)]);
        if (cmp > 0)
          low = mid + 1;
        else if (cmp < 0)
          high = mid - 1;
        else
          index = mid;
      }
      if (index == ~0u)
        index = low;
    }
    if (index != ~0u)
      Insert(index, newEntry);
  }
  void Insert(unsigned index, const T &value) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    if (InsertUninitialized(functor, data, capacity, index, sizeof(T)))
      new (&(*this)[index]) T(value);
  }
};
class InventoryUserUIInterface {
public:
  char interfaceState[0x60];
  BSTArray<InventoryUserUIInterfaceEntry, BSTArrayHeapAllocator>
      StackedEntriesA;
  bool bEntriesInvalid;
};
class BarterMenuTentativeInventoryUIInterface
    : public InventoryUserUIInterface {
public:
  void AddEntry(const BGSInventoryItem &, ObjectHandle, TESBoundObject *,
                unsigned, ContainerMenuBase::ItemSorter &) throw();
};

// src: PC_PDB_2019 0x140af9820
void BarterMenuTentativeInventoryUIInterface::AddEntry(
    const BGSInventoryItem &arItem, ObjectHandle ahRealOwnerRef,
    TESBoundObject *apObj, unsigned aStackID,
    ContainerMenuBase::ItemSorter &arSorter) throw() {
  bool found = false;
  const BGSInventoryItem::Stack *stack = arItem.GetStackAt(aStackID);
  for (InventoryUserUIInterfaceEntry &entry : StackedEntriesA) {
    const BGSInventoryItem *item =
        BSTSingletonSDMBase_pinstanceS_BGSInventoryInterface->RequestInventoryItem(entry.hInvHandle.uiID);
    const BGSInventoryItem::Stack *existing =
        item->GetStackAt(entry.usStackIndexA.GetData()[0]);
    if (existing && item == &arItem &&
        !existing->spExtra->CompareListForUI(*stack->spExtra)) {
      found = true;
      entry.AddStackID(aStackID);
    }
  }
  if (!found) {
    InventoryUserUIInterfaceEntry newEntry(ahRealOwnerRef, apObj, aStackID);
    StackedEntriesA.SortedInsert(newEntry, arSorter);
  }
  bEntriesInvalid = false;
}
}   // namespace ns_BarterMenuTentativeInventoryUIInterface_AddEntry
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x140af9fc0  game/interface/menus/BarterMenu.cpp:720
namespace ns_BarterMenu_ClearTradingData {
extern unsigned char InventoryUpdateData_vftable[]; // Message vtable
extern unsigned char MemoryManager_Instance_cbuffer[]; // memory manager
extern unsigned char MemoryManager_Instance_uiinitFence[]; // int memory manager init state (2 = ready)
extern unsigned char BSUntypedPointerHandle_21_5_hNull[]; // int default message type
extern unsigned char BSTSingletonSDMBase_pinstanceS_UIMessageQueue[]; // __int64 message queue
extern unsigned char hPlayer_2[]; // int first message type
extern unsigned char InventoryUpdateData_bSuppressInventoryUpdateMessages[]; // bool flag cleared on reset

struct ItemBarterData {
    __int64 f00;
    char body[0x08];    // +0x08
};
struct Slot {
    __int64 f00;        // +0x00
    ItemBarterData* item;         // +0x08
    __int64 used;       // +0x10
};
struct MessageVtbl {
    void (*Destroy)(__int64 self, int flags); // +0x00
};
struct Message {
    MessageVtbl* vtbl;  // +0x00
    char pad08[0x10];
    int type;           // +0x18
    int pad1C;
    __int64 data;       // +0x20
};
struct BarterMenu {
    char pad000[0x1A0];
    char listA[0x80];       // +0x1A0
    char listB[0x208];      // +0x220
    int hContainerRef;         // +0x428
    char pad42C[0x10];
    unsigned int BarteredItems_uiSize; // +0x43C
    unsigned int BarteredItems_uiFree;    // +0x440
    unsigned int BarteredItems_uiLastFree;    // +0x444
    char pad448[0x10];
    Slot* BarteredItems_pTable;            // +0x458
    char pad460[0x18];
    char mapA[0x80];        // +0x478
    char mapB[0x08];        // +0x4F8
    void ClearTradingData();
};

void InventoryInterface_Handle_dtor(Slot* slot);
void InventoryUserUIInterface_ClearEntries(void* map);
void InventoryUserUIInterface_QueueListUpdate(void* list);
void UIMessageQueue_AddMessage_InventoryUpdateData(__int64 queue, __int64 sender, int kind, Message** message);
void BSTScatterTableBase_dtor_uint_int(void* body);
void* MemoryManager_Allocate(void* heap, int size, int align, int flags);
void MemoryManager_Deallocate(void* heap, void* p, int flags);
void MemoryManager_UpdateInitState(void* heap, void* state);
__int64 InterfaceStrings_QBarterMenu();
void UIMessage_ctor(Message* message);

inline void EnsureHeap()
{
    if (*(int*)MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, MemoryManager_Instance_uiinitFence);
}

__forceinline Message* NewMessage() // Q14: cl will not inline it twice on its own
{
    EnsureHeap();
    void* mem = MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 40, 0, 0);
    Message* m;
    if (mem) {
        m = (Message*)mem;
        UIMessage_ctor(m);
        m->vtbl = (MessageVtbl*)InventoryUpdateData_vftable;
        m->type = *(int*)BSUntypedPointerHandle_21_5_hNull;
        m->data = 0;
    } else {
        m = 0;
    }
    return m;
}

void BarterMenu::ClearTradingData()
{
    BarterMenu* self = this; // Q14: copying the parameter frees its home slot for the message locals

    Slot* slot = self->BarteredItems_pTable;
    if (slot) {
        unsigned int n = self->BarteredItems_uiSize;
        while (n != 0) {
            --n;
            if (slot->used) {
                ItemBarterData* item = slot->item;
                if (item) {
                    BSTScatterTableBase_dtor_uint_int(item->body);
                    EnsureHeap();
                    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, item, 0);
                }
                slot->used = 0;
                InventoryInterface_Handle_dtor(slot);
            }
            ++slot;
        }
    } else {
        self->BarteredItems_uiSize = 0;
    }

    unsigned int count = self->BarteredItems_uiSize;
    self->BarteredItems_uiFree = count;
    self->BarteredItems_uiLastFree = count;
    InventoryUserUIInterface_ClearEntries(self->mapB);
    InventoryUserUIInterface_ClearEntries(self->mapA);
    InventoryUserUIInterface_QueueListUpdate(self->listA);
    InventoryUserUIInterface_QueueListUpdate(self->listB);
    *(unsigned char*)InventoryUpdateData_bSuppressInventoryUpdateMessages = 0;

    Message* first = NewMessage();
    int firstType = *(int*)hPlayer_2;
    Message* toDestroy;
    {   // Q14: address-taken locals live in a block that ends before the final call
        Message* pinvDataContainer;
        Message* pinvDataPlayer;
        pinvDataPlayer = first;
        first->type = firstType;
        __int64 queue = *(__int64*)BSTSingletonSDMBase_pinstanceS_UIMessageQueue;
        UIMessageQueue_AddMessage_InventoryUpdateData(queue, InterfaceStrings_QBarterMenu(), UIMT_INVENTORY_UPDATE, &pinvDataPlayer);

        Message* second = NewMessage();
        int secondType = self->hContainerRef;
        pinvDataContainer = second;
        second->type = secondType;
        queue = *(__int64*)BSTSingletonSDMBase_pinstanceS_UIMessageQueue;
        UIMessageQueue_AddMessage_InventoryUpdateData(queue, InterfaceStrings_QBarterMenu(), UIMT_INVENTORY_UPDATE, &pinvDataContainer);
        if (pinvDataContainer)
            pinvDataContainer->vtbl->Destroy((__int64)pinvDataContainer, 1);
        toDestroy = pinvDataPlayer;
    }
    if (toDestroy)
        toDestroy->vtbl->Destroy((__int64)toDestroy, 1); // Q14: tail call through a vtable function pointer with an integer argument
}
}   // namespace ns_BarterMenu_ClearTradingData

// @f4 0x140afa220  game/interface/menus/BarterMenu.cpp:739
namespace ns_BarterMenu_CompleteTrade {
class Actor;
class TESObjectREFR;
class BarterMenu;
class BSReadWriteLock;
extern void BSReadWriteLock_LockForRead(BSReadWriteLock *) throw();
extern void BSReadWriteLock_UnlockRead(BSReadWriteLock *) throw();
class BSReadWriteLock {
public:
  void Lock() { BSReadWriteLock_LockForRead(this); }
  void Unlock() { BSReadWriteLock_UnlockRead(this); }
  unsigned thread, count;
};
class BSHandleRefObject {
public:
  virtual ~BSHandleRefObject();
  virtual void DeleteThis() throw();
  volatile long refCount;
  void IncRef() { _InterlockedIncrement(&refCount); }
  void DecRef() {
    if ((_InterlockedDecrement(&refCount) & 0x3ff) == 0)
      DeleteThis();
  }
};
template <int Bits, int AgeBits> class BSUntypedPointerHandle {
public:
  unsigned handle;
  BSUntypedPointerHandle(unsigned n) : handle(n) {}
};
template <class T, class H = BSUntypedPointerHandle<21, 5>>
class BSPointerHandle : protected H {
public:
  BSPointerHandle(unsigned n) : H(n) {}
  BSPointerHandle(const BSPointerHandle &other) : H(other.handle) {}
  template <class U>
  BSPointerHandle(const BSPointerHandle<U, H> &other) : H(other.id()) {}
  unsigned id() const { return this->handle; }
};
typedef BSPointerHandle<TESObjectREFR> ObjectHandle;
class BGSInventoryItem {
public:
  TESForm *object;
  void *stackData;
};
namespace BSContainer {
enum ForEachResult { kStop, kContinue };
}
struct StackVisitor {
  int &capsOwedByPlayer;
  unsigned &stackID;
};
extern BSContainer::ForEachResult BGSInventoryItem_ForEachStack_lambda_7bb80f83(BGSInventoryItem *,
                                                const StackVisitor &) throw();

template <class Visitor> struct BaseInventoryVisitor {
  BGSInventoryItem &scratch;
  Visitor &visit;
};
extern BSContainer::ForEachResult TESContainer_ForEachContainerObject_lambda_a97532ab(TESContainer *,
                                                const void *) throw();
extern BGSInventoryItem &BGSInventoryItem_GetScratchItem() throw();
extern TESContainer *TESObjectREFR_HasContainer(const TESObjectREFR *) throw();
struct BGSInventoryItemIterator {
  BGSInventoryItem *current;
  BGSInventoryItemIterator(BGSInventoryItem *item) : current(item) {}
  BGSInventoryItem &operator*() const { return *current; }
  BGSInventoryItemIterator &operator++() {
    ++current;
    return *this;
  }
  bool operator!=(const BGSInventoryItemIterator &other) const {
    return current != other.current;
  }
};
struct BGSInventoryList {
  char events[0x58];
  struct ItemArray : BSTArrayHeapAllocator, BSTArrayBase {
    BGSInventoryItem *begin() const {
      BGSInventoryItem *first = 0;
      if (size)
        first = static_cast<BGSInventoryItem *>(data);
      return first;
    }
    BGSInventoryItem *end() const {
      BGSInventoryItem *last = 0;
      if (size)
        last = static_cast<BGSInventoryItem *>(data) + size;
      return last;
    }
  } data;
  unsigned owner, flags;
  BSReadWriteLock lock;
  template <class Visitor> __forceinline void ForEach(Visitor &visit) {
    BSAutoLock<BSReadWriteLock> guard(lock);
    BGSInventoryItemIterator first = data.begin();
    BGSInventoryItemIterator last = data.end();
    for (; first != last; ++first) {
      if (visit(*first) != BSContainer::kContinue)
        break;
    }
  }
};
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
  char refData[0xf8 - 0x30];
  BGSInventoryList *inventoryList;
  ObjectHandle GetHandle() throw();
  void SetItemOriginalReference(ObjectHandle, bool, TESForm *) throw();
  template <class Visitor>
  __forceinline void ForEachInventoryItem(const Visitor &visit,
                                          bool useBase = true) const throw() {
    BGSInventoryList *list = inventoryList;
    if (list) {
      list->ForEach(visit);
    } else if (useBase) {
      TESContainer *container = TESObjectREFR_HasContainer(this);
      if (container) {
        BaseInventoryVisitor<const Visitor> visitor = {BGSInventoryItem_GetScratchItem(), visit};
        TESContainer_ForEachContainerObject_lambda_a97532ab(container, &visitor);
      }
    }
  }
};
class Actor : public TESObjectREFR {};
template <class T> class NiPointer {
public:
  T *ptr;
  NiPointer() : ptr(0) {}
  explicit NiPointer(T *p) : ptr(p) {
    if (ptr)
      ptr->IncRef();
  }
  ~NiPointer() {
    if (ptr)
      ptr->DecRef();
  }
};
class PlayerCharacter : public Actor {
public:
  class ScopedInventoryChangeMessageContext {
    bool suppressMessages, suppressAudio;

  public:
    ScopedInventoryChangeMessageContext(bool, bool) throw();
    ~ScopedInventoryChangeMessageContext() throw();
  };
};
class TESDataHandler {
public:
  ObjectHandle CreateBarterContainer(TESObjectREFR *) throw();
};
extern bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(const ObjectHandle &, TESObjectREFR *&) throw();
extern bool BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(BSPointerHandle<Actor> &, NiPointer<Actor> &) throw();
extern int BarterMenu_GetCapsOwedByPlayer(const BarterMenu *) throw();
extern TESForm *TESForm_GetFormByNumericID(unsigned) throw();
extern void TESObjectREFR_PayGoldToContainer(TESObjectREFR *, TESObjectREFR *, int) throw();
extern void BarterMenu_ClearTradingData(BarterMenu *) throw();
extern unsigned BarterMenu_GetInvestableCaps(const BarterMenu *) throw();
extern void UIUtils_PlayMenuSound_char(const char *) throw();
extern PlayerCharacter *pPlayer_2;
extern TESObjectREFR *TESDataHandler_spBarterContainer;
extern bool InventoryUpdateData_bSuppressInventoryUpdateMessages;
extern unsigned BSUntypedPointerHandle_21_5_hNull;
extern TESDataHandler *BSTSingletonSDMBase_pinstanceS_TESDataHandler;

struct Value;
extern bool Scaleform_GFx_Value_ObjectInterface_Invoke(void *, void *, Value *, const char *,
                          const Value *, size_t, bool) throw();
extern bool Scaleform_GFx_Value_ObjectInterface_SetMember(void *, void *, const char *, const Value &,
                          bool) throw();
extern void Scaleform_GFx_Value_ObjectInterface_ObjectRelease(void *, Value *, void *) throw();
struct Value {
  void *objectInterface;
  unsigned type;
  union {
    void *ptr;
    bool boolean;
  } value;
  void *auxiliary;
  Value(bool b) : objectInterface(0), type(2) { value.boolean = b; }
  bool IsDisplayObject() const { return (type & 0x8f) == 10; }
  bool IsManaged(unsigned bit) const { return ((type >> bit) & 1) != 0; }
  ~Value() {
    if (IsManaged(6)) {
      Scaleform_GFx_Value_ObjectInterface_ObjectRelease(objectInterface, this, value.ptr);
      objectInterface = 0;
    }
    type = 0;
  }
};
class ContainerMenuBase {
protected:
  struct Methods {
    void *inherited[32];
    void (*UpdateTentativeList)(ContainerMenuBase *, bool) throw();
  } *methods;
  char menuBase[0x18];
  Value menuObj;
  char inventory[0x428 - 0x40];
  ObjectHandle hContainerRef;
  void SetContainerRef(ObjectHandle) throw();
};
struct ItemBarterData;
struct BarterEntry {
  unsigned key;
  ItemBarterData *value;
  BarterEntry *next;
};
struct TradeVisitor {
  NiPointer<Actor> &vendor;
  NiPointer<TESObjectREFR> &barterContainer;
  NiPointer<TESObjectREFR> &vendorContainer;
};
extern BSContainer::ForEachResult
BarterMenu_lambda_87787bd6_operator_call(const TradeVisitor *, const unsigned &, ItemBarterData *) throw();
struct BarterIterator {
  enum Position { First, End };
  BarterIterator(BarterEntry *entries, unsigned capacity, Position position);
  BarterEntry *entry;
  BarterEntry *limit;
  bool atOccupiedOrEnd() const { return entry >= limit || entry->next != 0; }
  void skip() {
    while (!atOccupiedOrEnd()) {
      ++entry;
    }
  }
  BarterIterator &operator++() {
    do {
      ++entry;
    } while (entry < limit && !entry->next);
    return *this;
  }
  BarterEntry *operator->() const { return entry; }
  bool operator!=(const BarterIterator &other) const {
    return entry != other.entry;
  }
};
inline BarterIterator::BarterIterator(BarterEntry *table, unsigned cap,
                                      Position position)
    : entry(0), limit(0) {
  if (position == First) {
    if (table) {
      limit = table + cap;
      entry = table;
      skip();
    }
  } else {
    entry = table ? table + cap : 0;
    limit = entry;
  }
}

struct BarterMap {
  void *mapState;
  unsigned flags, capacity, freeCount, freeIndex;
  void *sentinel;
  void *allocator;
  BarterEntry *entries;
  __forceinline void ForEach(const TradeVisitor &visit) const {
    BarterIterator entry(entries, capacity, BarterIterator::First);
    BarterIterator end(entries, capacity, BarterIterator::End);
    BSContainer::ForEachResult result = BSContainer::kContinue;
    while (entry != end && result == BSContainer::kContinue) {
      result = BarterMenu_lambda_87787bd6_operator_call(&visit, entry->key, entry->value);
      ++entry;
    }
  }
};
class BarterMenu : public ContainerMenuBase {
  BarterMap BarteredItems;
  BSGFxShaderFXTarget* pCapsTransferInfo_mc;
  BSGFxShaderFXTarget* pCapsTransferBackground_mc;
  ObjectHandle hVendorChestRef;
  BSPointerHandle<Actor> hVendorActor;
  __forceinline ObjectHandle GetVendorContainer() const throw() {
    TESObjectREFR *resolved = 0;
    BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(hVendorChestRef, resolved);
    NiPointer<TESObjectREFR> spchest;
    spchest.ptr = resolved;
    return spchest.ptr ? spchest.ptr->GetHandle() : ObjectHandle(hVendorActor);
  }

public:
  void CompleteTrade() throw();
};

// src: PC_PDB_2019 0x140afa220
void BarterMenu::CompleteTrade() throw() {
  PlayerCharacter::ScopedInventoryChangeMessageContext scopedMessageContext(
      true, false);
  ObjectHandle vendorHandle = GetVendorContainer();
  NiPointer<TESObjectREFR> spvendorContainer;
  BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(vendorHandle, spvendorContainer.ptr);
  NiPointer<TESObjectREFR> spbarterContainer;
  BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(hContainerRef, spbarterContainer.ptr);
  NiPointer<Actor> spvendor;
  BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(hVendorActor, spvendor);
  InventoryUpdateData_bSuppressInventoryUpdateMessages = true;
  TradeVisitor transfer = {spvendor, spbarterContainer, spvendorContainer};
  BarteredItems.ForEach(transfer);
  int capsOwedByPlayer = BarterMenu_GetCapsOwedByPlayer(this);
  TESForm *pgoldForm = TESForm_GetFormByNumericID(15);
  if (capsOwedByPlayer > 0) {
    TESObjectREFR_PayGoldToContainer(pPlayer_2, spvendorContainer.ptr, capsOwedByPlayer);
  } else {
    NiPointer<TESObjectREFR> container(TESDataHandler_spBarterContainer);
    container.ptr->ForEachInventoryItem(
        [&](BGSInventoryItem &item) -> BSContainer::ForEachResult {
          if (item.object == pgoldForm) {
            unsigned stackID = 0;
            StackVisitor stacks = {capsOwedByPlayer, stackID};
            BGSInventoryItem_ForEachStack_lambda_7bb80f83(&item, stacks);
          }
          return BSContainer::kContinue;
        });
    TESObjectREFR_PayGoldToContainer(spvendorContainer.ptr, pPlayer_2, -capsOwedByPlayer);
  }
  pPlayer_2->SetItemOriginalReference(ObjectHandle(BSUntypedPointerHandle_21_5_hNull), true,
                                          pgoldForm);
  BarterMenu_ClearTradingData(this);
  ObjectHandle hbarterContainer =
      BSTSingletonSDMBase_pinstanceS_TESDataHandler->CreateBarterContainer(spvendor.ptr);
  SetContainerRef(hbarterContainer);
  methods->UpdateTentativeList(this, true);
  Scaleform_GFx_Value_ObjectInterface_Invoke(menuObj.objectInterface, menuObj.value.ptr, 0,
                "InvalidateLists", 0, 0, menuObj.IsDisplayObject());
  {
    Value canInvest(BarterMenu_GetInvestableCaps(this) != 0);
    Scaleform_GFx_Value_ObjectInterface_SetMember(menuObj.objectInterface, menuObj.value.ptr, "canInvest",
                  canInvest, menuObj.IsDisplayObject());
  }
  UIUtils_PlayMenuSound_char("ITMBarter");
}
}   // namespace ns_BarterMenu_CompleteTrade

// @f4 0x140afa6e0  game/interface/menus/BarterMenu.cpp:987
namespace ns_BarterMenu_CompleteInvestment {
class TESObjectREFR;
class Actor;
template <int Bits, int AgeBits> class BSUntypedPointerHandle {
public:
  unsigned handle;
  BSUntypedPointerHandle(unsigned n) : handle(n) {}
};
template <class T, class H = BSUntypedPointerHandle<21, 5>>
class BSPointerHandle : public H {
public:
  BSPointerHandle(unsigned n) : H(n) {}
  BSPointerHandle(const BSPointerHandle &other) : H(other.handle) {}
  template <class U>
  BSPointerHandle(const BSPointerHandle<U, H> &other) : H(other.id()) {}
  unsigned id() const { return this->handle; }
};
typedef BSPointerHandle<TESObjectREFR> ObjectHandle;

class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
  char refData[0x100 - 0x30];
  ExtraDataList *extraList;
  ObjectHandle GetHandle() throw();
  void PayGoldToContainer(TESObjectREFR *, int) throw();
};

class Actor : public TESObjectREFR {};

class PlayerCharacter : public Actor {};

template <class T> class NiPointer {
public:
  T *ptr;
  NiPointer &operator=(T *obj) {
    T *old = ptr;
    if (old != obj) {
      if (obj)
        obj->IncRefCount();
      ptr = obj;
      if (old)
        old->DecRefCount();
    }
    return *this;
  }
  NiPointer() : ptr(0) {}
  ~NiPointer() { Release(); }
  T *operator->() const { return ptr; }
  void reset() {
    if (ptr) {
      NiPointer<T> previous;
      previous.ptr = ptr;
      ptr = 0;
    }
  }
  void Release() {
    if (ptr)
      ptr->DecRefCount();
  }
};
class TBO_InstanceData {
public:
  virtual ~TBO_InstanceData();
  volatile long refCount;
  void DecRef() {
    if (_InterlockedDecrement(&refCount) == 0)
      delete this;
  }
};

class BGSObjectInstance {
public:
  TESForm *pObject;
  TBO_InstanceData *pInstanceData;
  BGSObjectInstance(TESForm *apObject,
                    TBO_InstanceData *apInstanceData) throw();
  static void Release(TBO_InstanceData *apData) {
    if (apData)
      apData->DecRef();
  }
  ~BGSObjectInstance() {
    TBO_InstanceData *p = pInstanceData;
    if (p)
      p->DecRef();
  }
};

class TESDataHandler {
public:
  ObjectHandle CreateBarterContainer(TESObjectREFR *) throw();
};
struct HandleEntry {
  uint32_t iHandleEntryBits;
  NiPointer<BSHandleRefObject> spPointer;
};
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static bool
  GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &aHandle,
                  NiPointer<T> &spSmartPointerOut) throw();
  static bool GetSmartPointer(
      BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> const &aHandle,
      NiPointer<T> &spSmartPointerOut) throw();
};

// @f4-second-body 0x140023740
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(
    BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &aHandle,
    NiPointer<T> &spSmartPointerOut) throw() {
  const unsigned int iBits = aHandle.handle;
  if (iBits) {
    const unsigned int iIndex = iBits & 0x1fffff;
    const unsigned int iAge = iBits & 0x3e00000;
    HandleEntry &rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
    spSmartPointerOut = static_cast<T *>(rEntry.spPointer.ptr);
    if (!(rEntry.iHandleEntryBits & 0x4000000) ||
        (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
        (spSmartPointerOut.ptr->m_uiRefCount >> 11) != iIndex) {
      aHandle.handle = 0;
      spSmartPointerOut = 0;
    }
  } else {
    spSmartPointerOut.reset();
  }
  return spSmartPointerOut.ptr != 0;
}
// @f4-second-body 0x14000ac90
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(
    BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> const &aHandle,
    NiPointer<T> &spSmartPointerOut) throw() {
  const unsigned int iBits = aHandle.handle;
  if (iBits) {
    const unsigned int iIndex = iBits & 0x1fffff;
    const unsigned int iAge = iBits & 0x3e00000;
    HandleEntry &rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
    spSmartPointerOut = static_cast<T *>(rEntry.spPointer.ptr);
    if (!(rEntry.iHandleEntryBits & 0x4000000) ||
        (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
        (spSmartPointerOut.ptr->m_uiRefCount >> 11) != iIndex) {
      spSmartPointerOut = 0;
    }
  } else {
    spSmartPointerOut.reset();
  }
  return spSmartPointerOut.ptr != 0;
}
extern char const *sInvestedInStore_uValue_str;
extern PlayerCharacter *pPlayer_2;
extern TESDataHandler *BSTSingletonSDMBase_pinstanceS_TESDataHandler;
struct Value;
extern bool Scaleform_GFx_Value_ObjectInterface_Invoke(void *, void *, Value *, const char *,
                          const Value *, size_t, bool) throw();
extern bool Scaleform_GFx_Value_ObjectInterface_SetMember(void *, void *, const char *, const Value &,
                          bool) throw();
extern void Scaleform_GFx_Value_ObjectInterface_ObjectRelease(void *, Value *, void *) throw();
struct Value {
  void *objectInterface;
  unsigned type;
  union {
    void *ptr;
    bool boolean;
  } value;
  void *auxiliary;
  Value(bool b) : objectInterface(0), type(2) { value.boolean = b; }
  bool IsDisplayObject() const { return (type & 0x8f) == 10; }
  bool IsManaged(unsigned bit) const { return ((type >> bit) & 1) != 0; }
  ~Value() {
    if (IsManaged(6)) {
      Scaleform_GFx_Value_ObjectInterface_ObjectRelease(objectInterface, this, value.ptr);
    }
  }
};
class ContainerMenuBase {
protected:
  struct Methods {
    void *inherited[30];
    void (*UpdateEncumbranceAndCaps)(ContainerMenuBase *, bool, bool) throw();
    void *listMethods[1];
    void (*UpdateTentativeList)(ContainerMenuBase *, bool) throw();
  } *methods;
  char menuBase[0x18];
  Value menuObj;
  char inventory[0x428 - 0x40];
  ObjectHandle hContainerRef;
  void SetContainerRef(ObjectHandle) throw();
};
class BarterMenu : public ContainerMenuBase {
  char BarteredItems[0x30];
  BSGFxShaderFXTarget* pCapsTransferInfo_mc;
  BSGFxShaderFXTarget* pCapsTransferBackground_mc;
  ObjectHandle hVendorChestRef;
  BSPointerHandle<Actor> hVendorActor;
  __forceinline ObjectHandle GetVendorContainer() const throw() {
    NiPointer<TESObjectREFR> spchest;
    BSPointerHandleManagerInterface<
        TESObjectREFR, HandleManager>::GetSmartPointer(hVendorChestRef,
                                                       spchest);
    return spchest.ptr ? spchest.ptr->GetHandle() : ObjectHandle(hVendorActor);
  }

public:
private:
  unsigned GetInvestableCaps() const throw();
public:
  void CompleteInvestment(unsigned) throw();
};

namespace InvestmentMade {
void NotifyOfInvestmentMade() throw();
}
namespace SendHUDMessage {
void ShowHUDMessage(const char *, const char *, bool, bool) throw();
}

// src: PC_PDB_2019 0x140afa6e0
void BarterMenu::CompleteInvestment(unsigned aNumCaps) throw() {
  NiPointer<Actor> spvendorActor;
  BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(
      hVendorActor, spvendorActor);
  if (spvendorActor.ptr) {
    BGSObjectInstance playerInstance(pPlayer_2, 0);
    BGSObjectInstance vendorInstance(spvendorActor.ptr, 0);
    const ObjectHandle vendorHandle = GetVendorContainer();
    NiPointer<TESObjectREFR> spvendorContainer;
    BSPointerHandleManagerInterface<
        TESObjectREFR, HandleManager>::GetSmartPointer(vendorHandle,
                                                       spvendorContainer);
    SendHUDMessage::ShowHUDMessage(sInvestedInStore_uValue_str, 0, true, true);
    pPlayer_2->PayGoldToContainer(spvendorContainer.ptr, aNumCaps);
    spvendorContainer->extraList->AddExtraInvestedGold(aNumCaps);
    spvendorContainer->AddChange(0x80000000);
    InvestmentMade::NotifyOfInvestmentMade();
    ObjectHandle hbarterContainer =
        BSTSingletonSDMBase_pinstanceS_TESDataHandler->CreateBarterContainer(spvendorActor.ptr);
    SetContainerRef(hbarterContainer);
    methods->UpdateTentativeList(this, true);
    Scaleform_GFx_Value_ObjectInterface_Invoke(menuObj.objectInterface, menuObj.value.ptr, 0,
                  "InvalidateLists", 0, 0, menuObj.IsDisplayObject());
    methods->UpdateEncumbranceAndCaps(this, false, false);
    methods->UpdateEncumbranceAndCaps(this, true, false);
    Value canInvest(GetInvestableCaps() != 0);
    Scaleform_GFx_Value_ObjectInterface_SetMember(menuObj.objectInterface, menuObj.value.ptr, "canInvest",
                  canInvest, menuObj.IsDisplayObject());
  }
}
}   // namespace ns_BarterMenu_CompleteInvestment

// @f4 0x140afbb80  game/interface/menus/BarterMenu.cpp:1041


bool BarterMenu::GetDisplayBarterValues() const
{
    return true;
}


// @f4 0x140afbb90  game/interface/menus/BarterMenu.cpp:949
namespace ns_BarterMenu_GetInventoryItemByListIndex {
struct BarterMenu
{
    uint8_t pad0[0x200];
    void* PlayerInv_StackedEntriesA_pBuffer;
    uint8_t pad208[0x8];
    unsigned int PlayerInv_StackedEntriesA_iSize;
    uint8_t pad214[0x4];
    unsigned char PlayerInv_bEntriesInvalid;
    uint8_t pad219[0x67];
    void* ContainerInv_StackedEntriesA_pBuffer;
    uint8_t pad288[0x8];
    unsigned int ContainerInv_StackedEntriesA_iSize;
    uint8_t pad294[0x4];
    unsigned char ContainerInv_bEntriesInvalid;
    uint8_t pad299[0x23f];
    void* PlayerTentativeInv_StackedEntriesA_pBuffer;
    uint8_t pad4e0[0x8];
    unsigned int PlayerTentativeInv_StackedEntriesA_iSize;
    uint8_t pad4ec[0x4];
    unsigned char PlayerTentativeInv_bEntriesInvalid;
    uint8_t pad4f1[0x67];
    void* ContainerTentativeInv_StackedEntriesA_pBuffer;
    uint8_t pad560[0x8];
    unsigned int ContainerTentativeInv_StackedEntriesA_iSize;
    uint8_t pad56c[0x4];
    unsigned char ContainerTentativeInv_bEntriesInvalid;
};

extern uint8_t InventoryUserUIInterface_INVALID_ENTRY;

void* BarterMenu_GetInventoryItemByListIndex(BarterMenu* apThis, unsigned char aInContainer, int aIndex)
{
    int value;
    if (aInContainer != 0)
    {
        value = apThis->ContainerTentativeInv_StackedEntriesA_iSize;
    }
    else
    {
        value = apThis->PlayerTentativeInv_StackedEntriesA_iSize;
    }
    if ((unsigned int)aIndex < (unsigned int)value)
    {
        if (aInContainer != 0)
        {
            if (apThis->ContainerTentativeInv_bEntriesInvalid == 0)
            {
                if (aIndex >= 0)
                {
                    if ((unsigned int)aIndex < apThis->ContainerTentativeInv_StackedEntriesA_iSize)
                    {
                        return (uint8_t*)apThis->ContainerTentativeInv_StackedEntriesA_pBuffer + (((unsigned __int64)(unsigned int)aIndex) << 5);
                    }
                }
            }
        }
        else
        {
            if (apThis->PlayerTentativeInv_bEntriesInvalid == 0)
            {
                if (aIndex >= 0)
                {
                    if ((unsigned int)aIndex < apThis->PlayerTentativeInv_StackedEntriesA_iSize)
                    {
                        return (uint8_t*)apThis->PlayerTentativeInv_StackedEntriesA_pBuffer + (((unsigned __int64)(unsigned int)aIndex) << 5);
                    }
                }
            }
        }
    }
    else
    {
        aIndex -= value;
        if (aInContainer != 0)
        {
            if (apThis->ContainerInv_bEntriesInvalid == 0)
            {
                if (aIndex >= 0)
                {
                    if ((unsigned int)aIndex < apThis->ContainerInv_StackedEntriesA_iSize)
                    {
                        return (uint8_t*)apThis->ContainerInv_StackedEntriesA_pBuffer + (((unsigned __int64)(unsigned int)aIndex) << 5);
                    }
                }
            }
        }
        else
        {
            if (apThis->PlayerInv_bEntriesInvalid == 0)
            {
                if (aIndex >= 0)
                {
                    if ((unsigned int)aIndex < apThis->PlayerInv_StackedEntriesA_iSize)
                    {
                        return (uint8_t*)apThis->PlayerInv_StackedEntriesA_pBuffer + (((unsigned __int64)(unsigned int)aIndex) << 5);
                    }
                }
            }
        }
    }
    return &InventoryUserUIInterface_INVALID_ENTRY;
}
}   // namespace ns_BarterMenu_GetInventoryItemByListIndex

// @f4 0x140afbc70  game/interface/menus/BarterMenu.cpp:1222
namespace ns_BarterMenu_GetItemValue {
struct InventoryHandle;

struct InventoryQueryInterface
{
    void (*unused[27])();
    const InventoryHandle* (*getItemByListIndex)(void* self, bool fromContainer, unsigned int itemId);
};

struct InventoryHandle
{
    void* owner;
    unsigned int flags;
    union
    {
        unsigned short inlineIndex;
        unsigned short* externalIndex;
    };

    const unsigned short* GetIndexPtr() const
    {
        if ((flags & 0x80000000u) != 0)
            return &inlineIndex;
        return externalIndex;
    }
};

struct BarterMenu
{
    InventoryQueryInterface* dispatch;

    unsigned int BarterMenu_GetItemValue(int itemId, bool fromContainer);
};

extern "C" {
extern unsigned __int64 BSTSingletonSDMBase_pinstanceS_BGSInventoryInterface;
void* BGSInventoryInterface_RequestInventoryItem(unsigned __int64 singleton, const InventoryHandle& handle);
bool ContainerMenuBase_GetPlayerOwnsItem(void* item);
void GamePlayFormulas_SetBarterSelling(bool owns);
unsigned int BGSInventoryItem_GetInventoryValue_uint(void* item, unsigned int index, bool includeCount);
}

unsigned int BarterMenu::BarterMenu_GetItemValue(int auiItemIndex, bool abFromContainer)
{
    // BarterMenu::GetItemValue  // src: PDB 1.10.155
    const InventoryHandle* handle = dispatch->getItemByListIndex(this, abFromContainer, auiItemIndex);
    if (handle != nullptr)
    {
        void* item = BGSInventoryInterface_RequestInventoryItem(BSTSingletonSDMBase_pinstanceS_BGSInventoryInterface, *handle);
        if (item != nullptr)
        {
            GamePlayFormulas_SetBarterSelling(ContainerMenuBase_GetPlayerOwnsItem(item));
            return BGSInventoryItem_GetInventoryValue_uint(item, *handle->GetIndexPtr(), false);
        }
        return 0;
    }
    return 0;
}
}   // namespace ns_BarterMenu_GetItemValue

// @f4 0x140afbe90  game/interface/menus/BarterMenu.cpp:1251
struct BarterMenuMovie;
struct BarterMenuView {
    char base[0x468];
    BarterMenuMovie* movie;
};

extern void ContainerMenuBase_SetMenuSuppressed(BarterMenuView*, bool);
extern void BSGFxShaderFXTarget_SetBackgroundEnabled(BarterMenuMovie*, bool);

void BarterMenu_SetMenuSuppressed(BarterMenuView* menu, bool suppressInput)
{
    ContainerMenuBase_SetMenuSuppressed(menu, suppressInput);
    BSGFxShaderFXTarget_SetBackgroundEnabled(menu->movie, !suppressInput);
}

// @f4 0x140afc050  game/interface/menus/BarterMenu.cpp:1072
namespace ns_BarterMenu_UpdateList {
class TESBoundObject;

template <class T>
class NiPointer {
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer() throw() {
        if (m_pObject) {
            m_pObject->DecRefCount();
        }
    }
    NiPointer& operator=(T* apObject) {
        if (m_pObject != apObject) {
            if (apObject) {
                apObject->IncRefCount();
            }
            T* pOld = m_pObject;
            m_pObject = apObject;
            if (pOld) {
                pOld->DecRefCount();
            }
        }
        return *this;
    }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

struct HandleEntry {
    uint32_t uiFlags;
    BSHandleRefObject* pObject;
};

extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(
        BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle,
        NiPointer<T>& arOut) throw();
};

// @f4-second-body 0x140023740
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(
    BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle,
    NiPointer<T>& arOut) throw() {
    uint32_t handle = arHandle.iBits;
    if (handle != 0) {
        uint32_t index = handle & 0x1FFFFF;
        uint32_t age = handle & 0x3E00000;
        HandleEntry& entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[index];
        T* obj = entry.pObject ? static_cast<T*>(static_cast<TESObjectREFR*>(entry.pObject)) : 0;
        arOut = obj;
        if ((entry.uiFlags & (1u << 26)) && (entry.uiFlags & 0x3E00000) == age &&
            (arOut.m_pObject->m_uiRefCount >> 11) == index) {
            return arOut.m_pObject != 0;
        }
        arHandle.iBits = 0;
        arOut = 0;
    } else {
        arOut = 0;
    }
    return arOut.m_pObject != 0;
}

namespace GamePlayFormulas {
    void SetBarterSelling(bool abSelling) throw();
}

namespace Scaleform {
namespace GFx {

class Value {
public:
    class ObjectInterface {
    public:
        bool GetMember(void* pdata, const char* name, Value* pval, bool isdobj) const throw();
        bool Invoke(void* pdata, Value* presult, const char* name, const Value* pargs, size_t nargs, bool isdobj) throw();
        void ObjectRelease(Value* pval, void* pdata) throw();
    };

    enum ValueTypeControl {
        VTC_ManagedBit = 0x40,
        VTC_TypeMask = 0x8F
    };

    enum ValueType {
        VT_Undefined = 0x00,
        VT_DisplayObject = 0x0A
    };

    Value() throw() : pObjectInterface(0), Type(VT_Undefined) {}

    ~Value() throw() {
        if (IsManagedValue()) {
            pObjectInterface->ObjectRelease(this, mValue.pData);
        }
    }

    bool IsManagedValue() const { return (Type & VTC_ManagedBit) != 0; }
    bool IsDisplayObject() const { return (Type & VTC_TypeMask) == VT_DisplayObject; }

    bool GetMember(const char* name, Value* pval) const throw() {
        return pObjectInterface->GetMember(mValue.pData, name, pval, IsDisplayObject());
    }

    bool Invoke(const char* name, Value* presult, const Value* pargs, size_t nargs) throw() {
        return pObjectInterface->Invoke(mValue.pData, presult, name, pargs, nargs, IsDisplayObject());
    }

    ObjectInterface* pObjectInterface;
    ValueType Type;
    union {
        void* pData;
        uint64_t raw;
    } mValue;
    uint64_t DataAux;
};

}
}

namespace InventoryInterface {
    class Handle {
    public:
        uint32_t uiID;
    };
}


struct BarterMenuTentativeInventoryUIInterface : public InventoryUserUIInterface {
    const InventoryUserUIInterfaceEntry* begin() const {
        const InventoryUserUIInterfaceEntry* p = 0;
        if (StackedEntriesA.size) {
            p = static_cast<const InventoryUserUIInterfaceEntry*>(StackedEntriesA.data);
        }
        return p;
    }

    const InventoryUserUIInterfaceEntry* end() const {
        return !StackedEntriesA.size ? 0 : static_cast<const InventoryUserUIInterfaceEntry*>(StackedEntriesA.data) + StackedEntriesA.size;
    }

    struct Iterator {
        Iterator() : pCur(0) {}
        explicit Iterator(const InventoryUserUIInterfaceEntry* apCur) : pCur(apCur) {}
        Iterator& operator=(const Iterator& arOther)
        {
            if (this != &arOther)
                pCur = arOther.pCur;
            return *this;
        }
        Iterator& operator++() { ++pCur; return *this; }
        bool operator!=(const Iterator& arOther) const { return pCur != arOther.pCur; }
        const InventoryUserUIInterfaceEntry& operator*() const { return *pCur; }
        const InventoryUserUIInterfaceEntry* pCur;
    };
    Iterator Begin() const { return Iterator(begin()); }
    Iterator End() const { return Iterator(end()); }
    template <class Func>
    void ForEachEntry(Func& aFunc) const {
        Iterator it;
        it = Begin();
        Iterator last;
        last = End();
        for (; it != last; ++it) {
            if (bEntriesInvalid) {
                break;
            }
            if (!aFunc(*it)) {
                break;
            }
        }
    }
};


class ContainerMenuBase {
public:
    class IValidFunc {
    public:
        IValidFunc(
            BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahOwnerRef,
            ContainerMenuBase& arMenu)
            : hOwnerRef(ahOwnerRef), pMenu(&arMenu) {}

        virtual bool operator()(const BGSInventoryItem& arItem, uint32_t auiStackIndex) const = 0;

        BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hOwnerRef;
        ContainerMenuBase* pMenu;
    };

    virtual ~ContainerMenuBase();
    virtual void Call();
    virtual void MapCodeObjectFunctions();
    virtual void ProcessMessage();
    virtual void AdvanceMovie();
    virtual void PreDisplay();
    virtual void PostDisplay();
    virtual void PassesRenderConditionText();
    virtual void SetIsTopButtonBar();
    virtual void OnMenuStackChanged();
    virtual void OnMenuDisplayStateChanged();
    virtual void OnAddedToMenuStack();
    virtual void OnRemovedFromMenuStack();
    virtual void CanAdvanceMovie();
    virtual void CanHandleWhenDisabled();
    virtual void OnButtonEventRelease();
    virtual void CacheShaderFXQuadsForRenderer_Impl();
    virtual void TransferCachedShaderFXQuadsForRenderer();
    virtual void SetViewportRect();
    virtual void AppendShaderFXInfos();
    virtual void ConfirmInvestment();
    virtual void DoItemTransfer();
    virtual void GetDisplayBarterValues();
    virtual void GetCanEquipItem();
    virtual void GetIsItemEquipped();
    virtual void ToggleItemEquipped();
    virtual void GetItemValue();
    virtual void GetInventoryItemByListIndex();
    virtual void PopulateMenuObj();
    virtual void SetMenuSuppressed();
    virtual void UpdateEncumbranceAndCaps(bool abInContainer, int aiCapsDelta) throw();
    virtual void UpdateItemPickpocketInfo();
    virtual void UpdateList(bool abInContainer);

protected:
    void UpdateList_Helper(
        InventoryUserUIInterface& arInv,
        BSTArray<const TESBoundObject*, BSTArrayHeapAllocator>& arBoundObjs,
        Scaleform::GFx::Value& arListArray,
        IValidFunc& arValidFunc,
        bool abInContainer) throw();

    uint64_t menuHeader[3];
    Scaleform::GFx::Value MenuObj;
    uint64_t menuState[44];
    InventoryUserUIInterface PlayerInv;
    InventoryUserUIInterface ContainerInv;
    uint64_t containerState[40];
    BSTArray<const TESBoundObject*, BSTArrayHeapAllocator> PlayerInvBoundObjs;
    BSTArray<const TESBoundObject*, BSTArrayHeapAllocator> ContainerInvBoundObjs;
    uint64_t refState[3];
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hContainerRef;
    uint32_t containerTail;
};

template <class Key, class Value>
class BarterItemMap {
public:
    struct Entry {
        Key first;
        Value second;
        Entry* pNext;
    };

    struct Iterator {
        Entry* pCur;
        Entry* pEnd;

        static bool IsEmptySlot(const Entry* apCur, const Entry* apEnd) { return apCur < apEnd && apCur->pNext == 0; }

        void Seek() {
            do {
                ++pCur;
            } while (pCur < pEnd && pCur->pNext == 0);
        }

        Iterator& operator++() {
            Seek();
            return *this;
        }

        bool operator!=(const Iterator& rhs) const { return pCur != rhs.pCur; }
        Entry* operator->() const { return pCur; }
    };

    Iterator Begin() {
        Entry* pFirst = 0;
        Entry* pLast = 0;
        if (pEntries) {
            pFirst = pEntries;
            pLast = pEntries + uiSize;
            while (Iterator::IsEmptySlot(pFirst, pLast))
                ++pFirst;
        }
        Iterator it;
        it.pCur = pFirst;
        it.pEnd = pLast;
        return it;
    }

    Iterator End() {
        Iterator it;
        it.pCur = pEntries ? pEntries + uiSize : 0;
        it.pEnd = it.pCur;
        return it;
    }

    uint32_t mapHeader[3];
    uint32_t uiSize;
    uint32_t uiFreeCount;
    uint32_t uiFreeOffset;
    const Entry* pSentinel;
    uint64_t allocatorState;
    Entry* pEntries;
};

class BarterMenu : public ContainerMenuBase {
public:
    struct ItemBarterData;

private:
    void UpdateBarterPropertiesOnList(const InventoryInterface::Handle& arHandle, const ItemBarterData* apData) throw();
    virtual void UpdateList(bool abInContainer) throw();

    BarterItemMap<const InventoryInterface::Handle, ItemBarterData*> BarteredItems;
    BSGFxShaderFXTarget* pCapsTransferInfo_mc;
    BSGFxShaderFXTarget* pCapsTransferBackground_mc;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hVendorChestRef;
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hVendorActor;
    BarterMenuTentativeInventoryUIInterface PlayerTentativeInv;
    BarterMenuTentativeInventoryUIInterface ContainerTentativeInv;
    bool ConfirmingTrade;
};

namespace nsBarterMenu {

class ValidFunc : public ContainerMenuBase::IValidFunc {
public:
    ValidFunc(
        BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahOwnerRef,
        BarterMenu& arMenu,
        Actor* apVendorActor)
        : IValidFunc(ahOwnerRef, arMenu), pVendorActor(apVendorActor) {}

    virtual bool operator()(const BGSInventoryItem& arItem, uint32_t auiStackIndex) const;

    Actor* pVendorActor;
};

}

extern TESObjectREFR* pPlayer_2;
extern "C" BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >* TESObjectREFR_GetHandle(
    TESObjectREFR* apThis,
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >* apOut) throw();
extern "C" int BarterMenu_lambda_b0379038_operator_call(const void* apClosure, const InventoryUserUIInterfaceEntry* apEntry) throw();
extern "C" int BarterMenu_lambda_e3a3b7fb_operator_call(const void* apClosure, const InventoryUserUIInterfaceEntry* apEntry) throw();

struct ContainerTentativeVisitor {
    BarterMenu* pMenu;
    uint32_t* pIndex;
    Scaleform::GFx::Value* pListArray;

    int operator()(const InventoryUserUIInterfaceEntry& arEntry) const throw() {
        return BarterMenu_lambda_b0379038_operator_call(this, &arEntry);
    }
};

struct PlayerTentativeVisitor {
    BarterMenu* pMenu;
    uint32_t* pIndex;
    Scaleform::GFx::Value* pListArray;

    int operator()(const InventoryUserUIInterfaceEntry& arEntry) const throw() {
        return BarterMenu_lambda_e3a3b7fb_operator_call(this, &arEntry);
    }
};

// src: PC_PDB_2019 0x140afc050
void BarterMenu::UpdateList(bool abInContainer) throw() {
    Scaleform::GFx::Value listArray;
    NiPointer<Actor> spvendorActor;
    BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(hVendorActor, spvendorActor);

    if (abInContainer) {
        nsBarterMenu::ValidFunc containerValidFunc(hContainerRef, *this, spvendorActor);
        GamePlayFormulas::SetBarterSelling(false);
        MenuObj.GetMember("containerListArray", &listArray);
        UpdateList_Helper(ContainerInv, ContainerInvBoundObjs, listArray, containerValidFunc, true);

        uint32_t i = 0;
        ContainerTentativeVisitor visitor = { this, &i, &listArray };
        ContainerTentativeInv.ForEachEntry(visitor);
    } else {
        BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hplayerRef;
        TESObjectREFR_GetHandle(pPlayer_2, &hplayerRef);
        nsBarterMenu::ValidFunc playerValidFunc(hplayerRef, *this, spvendorActor);
        GamePlayFormulas::SetBarterSelling(true);
        MenuObj.GetMember("playerListArray", &listArray);
        UpdateList_Helper(PlayerInv, PlayerInvBoundObjs, listArray, playerValidFunc, false);

        uint32_t i = 0;
        PlayerTentativeVisitor visitor = { this, &i, &listArray };
        PlayerTentativeInv.ForEachEntry(visitor);
    }

    BarterItemMap<const InventoryInterface::Handle, ItemBarterData*>::Iterator it = BarteredItems.Begin();
    BarterItemMap<const InventoryInterface::Handle, ItemBarterData*>::Iterator end = BarteredItems.End();
    for (; it != end; ++it) {
        UpdateBarterPropertiesOnList(it->first, it->second);
    }

    MenuObj.Invoke("InvalidateLists", 0, 0, 0);
    UpdateEncumbranceAndCaps(abInContainer, 0);
}
}   // namespace ns_BarterMenu_UpdateList

// @f4 0x140afc3c0  game/interface/menus/BarterMenu.cpp:1239
namespace ns_BarterMenu_GetCapsOwedByPlayer {
struct Handle
{
    unsigned __int64 value;
};

struct ItemBarterData
{
    char pad0[0x30];
    unsigned int CapsOwedByPlayer;
};

struct BarterEntry
{
    Handle key;
    ItemBarterData* value;
    BarterEntry* pNext;
};

struct BarterMenu
{
    char pad0[0x43c];
    unsigned int uiSize;
    char pad1[0x18];
    BarterEntry* pTable;
    unsigned int GetCapsOwedByPlayer() const;
};

static bool IsEmptyEntry(const BarterEntry* cur, const BarterEntry* end)
{
    return cur < end && cur->pNext == nullptr;
}

unsigned int BarterMenu::GetCapsOwedByPlayer() const
{
    unsigned int caps = 0;
    BarterEntry* entry = nullptr;
    BarterEntry* end = nullptr;

    if (pTable != nullptr)
    {
        end = &pTable[uiSize];
        entry = pTable;
        while (IsEmptyEntry(entry, end))
            ++entry;
    }

    BarterEntry* stop = (pTable != nullptr) ? &pTable[uiSize] : nullptr;

    while (entry != stop)
    {
        caps += entry->value->CapsOwedByPlayer;
        do
            ++entry;
        while (entry < end && entry->pNext == nullptr);
    }

    return caps;
}
}   // namespace ns_BarterMenu_GetCapsOwedByPlayer

// @f4 0x140afce20  game/ai/AIProcess.h:1380
namespace ns_BarterMenu_lambda_b5127cd9_operator_call {
struct Target;
void BSTArray_EquippedItem_BSScrapArrayAllocator_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int BarterMenu_lambda_b5127cd9_operator_call(Target** slot)
{
    BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*slot);
    return BSContainer::Continue;
}
}   // namespace ns_BarterMenu_lambda_b5127cd9_operator_call

// @f4 0x140afce50  game/ai/AIProcess.h:1395
namespace ns_BarterMenu_lambda_31586889_operator_call {
struct Target;
void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int BarterMenu_lambda_31586889_operator_call(Target** slot)
{
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(*slot);
    return BSContainer::Continue;
}
}   // namespace ns_BarterMenu_lambda_31586889_operator_call

// @f4 0x140afce90  game/interface/menus/BarterMenu.cpp:77
namespace ns_BarterMenu_lambda_d7954a8b_operator_call {
// addr: 0x140afce90
// src: PC_PDB_2019 0x140afce90
// src: reasoned from disassembly
struct ExtraDataListBase { char pad[8]; };
struct Stack { char pad[0x10]; Stack* next; ExtraDataList* extra; };
struct PlayerBase { char pad[8]; };
class PlayerCharacter : public PlayerBase { public: bool IsFriendAnOwner(TESForm* f, int v) const; };
struct InvBase { void* a; void* b; };
extern PlayerCharacter* pPlayer_2;
struct Functor { bool* result; BGSInventoryItem* item; unsigned int* count; };
int BarterMenu_lambda_d7954a8b_operator_call(Functor* f, Stack* arStack)
{
    TESForm* owner = arStack->extra->GetOwner();
    unsigned int n;
    PlayerCharacter* p;
    int v;
    *f->result = owner && (n = (*f->count)++, p = pPlayer_2, v = f->item->GetInventoryValue(n, false), !p->IsFriendAnOwner(owner, v));
    return *f->result == false;
}
}   // namespace ns_BarterMenu_lambda_d7954a8b_operator_call

// @f4 0x140afcf40  game/interface/menus/BarterMenu.cpp:236
namespace ns_BarterMenu_lambda_43a0c523_operator_call {
uint64_t BGSInventoryInterface_RequestInventoryItem(uint64_t, uint64_t, uint64_t, uint64_t);
uint64_t InventoryUserUIInterfaceEntry_RemoveStackID(uint64_t, uint32_t);

extern uint64_t BSTSingletonSDMBase_pinstanceS_BGSInventoryInterface;

uint32_t BarterMenu_lambda_43a0c523_operator_call(uint64_t self, uint64_t arEntry, uint64_t arbRemove, uint64_t arg4)
{
    const uint64_t value1 = BSTSingletonSDMBase_pinstanceS_BGSInventoryInterface;
    const uint64_t callResult1 = BGSInventoryInterface_RequestInventoryItem(value1, arEntry, arbRemove, arg4);
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(self);
    if (callResult1 != value3) {
        return BSContainer::Continue;
    }
    const uint64_t value4 = *reinterpret_cast<const uint64_t*>(self + 0x8);
    const uint32_t value5 = *reinterpret_cast<const uint32_t*>(value4);
    InventoryUserUIInterfaceEntry_RemoveStackID(arEntry, value5);
    const uint32_t value7 = *reinterpret_cast<const uint32_t*>(arEntry + 0x18);
    *reinterpret_cast<uint8_t*>(arbRemove) = static_cast<uint8_t>(value7 == 0);
    const uint64_t value9 = *reinterpret_cast<const uint64_t*>(self + 0x10);
    *reinterpret_cast<uint8_t*>(value9) = 1;
    return BSContainer::Continue;
}
}   // namespace ns_BarterMenu_lambda_43a0c523_operator_call

// @f4 0x140afd0e0  game/interface/menus/BarterMenu.cpp:530
namespace ns_BarterMenu_lambda_86793691_operator_call {
extern unsigned char BSTSingletonSDMBase_pinstanceS_BGSInventoryInterface[];
__int64 BGSInventoryInterface_RequestInventoryItem(__int64, __int64, __int64);
void BGSInventoryItem_ForEachStack_lambda_6847ba7c(__int64, __int64);

int BarterMenu_lambda_86793691_operator_call(__int64 self, __int64 arEntry, __int64 a2)
{
    struct { __int64 q[7]; } lframe;
    __int64 v1004;
    __int64 v1005;
    __int64 v1006;
    __int64 requestInventoryItem;
    __int64 v1020;
    unsigned int v1021;
    __int64 v1022;
    __int64 v1023;
    __int64 v1024;
    __int64 v1025;
    __int64 requestInventoryItem2;
    __int64 v1039;
    __int64 v1040;
    int v_lh0;
    __int64 v1041;
    int v_lh1;
    __int64 v1042;
    __int64 v1043;
    __int64 v1057;
    __int64 v1058;
    __int64 v1059;
    unsigned int v1060;
    unsigned int v1061;
    __int64 v1062;
    __int64 v_l8;
    __int64 v_w_rsp;
    v1004 = (__int64)((__int64)(self));
    v1005 = (__int64)((__int64)(*(__int64*)BSTSingletonSDMBase_pinstanceS_BGSInventoryInterface));
    v1006 = (__int64)((__int64)(arEntry));
    requestInventoryItem = (__int64)BGSInventoryInterface_RequestInventoryItem((__int64)(v1005), (__int64)((__int64)(arEntry)), (__int64)((__int64)(a2)));
    v1020 = (__int64)(*(__int64*)((char*)(v1004)));
    v1021 = (unsigned int)((unsigned int)0);
    if (requestInventoryItem == (__int64)*(__int64*)((char*)(v1020))) {
        v1022 = (__int64)(*(__int64*)((char*)(v1004) + 8));
        v1023 = (__int64)((__int64)(*(__int64*)BSTSingletonSDMBase_pinstanceS_BGSInventoryInterface));
        v1024 = (__int64)(v1006);
        *(__int64*)((char*)((__int64)&lframe)) = (__int64)(v1022);
        v1025 = (__int64)(*(__int64*)((char*)(v1004) + 16));
        *(__int64*)((char*)((__int64)&lframe) + 16) = (__int64)(v1006);
        *(__int64*)((char*)((__int64)&lframe) + 8) = (__int64)(v1025);
        requestInventoryItem2 = (__int64)BGSInventoryInterface_RequestInventoryItem((__int64)(v1023), (__int64)(v1024), (__int64)(v1020));
        if (requestInventoryItem2 != (__int64)0) {
            v1039 = (__int64)((__int64)&v_lh0);
            v1040 = (__int64)((__int64)&lframe + (__int64)24);
            v_lh0 = (int)(v1021);
            *(__int64*)((char*)((__int64)&lframe) + 32) = (__int64)(v1039);
            v1041 = (__int64)((__int64)&v_lh1);
            v_lh1 = (int)(v1021);
            *(__int64*)((char*)((__int64)&lframe) + 40) = (__int64)(v1041);
            v1042 = (__int64)((__int64)&lframe);
            *(__int64*)((char*)((__int64)&lframe) + 24) = (__int64)(v1006);
            *(__int64*)((char*)((__int64)&lframe) + 48) = (__int64)(v1042);
            v1043 = (__int64)(requestInventoryItem2);
            BGSInventoryItem_ForEachStack_lambda_6847ba7c((__int64)(v1043), (__int64)(v1040));
        }
    }
    v1057 = (__int64)(*(__int64*)((char*)(v1004) + 16));
    v1058 = (__int64)((__int64)&v_l8);
    v1059 = (__int64)(*(__int64*)((char*)(v1058) + 40));
    v1060 = (unsigned char)((unsigned char)*(unsigned char*)((char*)(v1057)) == (unsigned char)(v1021));
    v1061 = (unsigned int)(v1060);
    v1062 = (__int64)(*(__int64*)((char*)(v1058) + 32));
    v_w_rsp = (__int64)(v1058);
    return (int)((int)(v1061));
}
}   // namespace ns_BarterMenu_lambda_86793691_operator_call

// @f4 0x140afd210  game/interface/menus/BarterMenu.cpp:580
namespace ns_BarterMenu_lambda_f3ce9742_operator_call {
class ExtraDataList;
class TESBoundObject;
class TESObjectREFR;

template <class T, class U> class BSPointerHandle : public U {
public:
  BSPointerHandle() { this->iBits = 0; }
  BSPointerHandle(const BSPointerHandle &o) { this->iBits = o.iBits; }
};
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >
    ObjectHandle;

class TESObjectREFR {
public:
  ObjectHandle GetHandle();
};
class ExtraDataList {
public:
  ObjectHandle GetItemDropper() const;
};

template <class T> class NiPointer {
public:
  T *ptr;
};

class BGSInventoryItem {
public:
  class Stack {
  public:
    uint8_t pad[0x18];
    ExtraDataList *extra;
    uint32_t count;
  };
  const Stack *GetStackAt(unsigned auiIndex) const;
  int GetInventoryValue(unsigned auiStackID, bool abScale) const;
};

struct lambda_f3ce97426037ea9a8f185fc32aebff11;
int BarterMenu_lambda_f3ce9742_operator_call(const lambda_f3ce97426037ea9a8f185fc32aebff11 *self, uint16_t aStackID);
class ContainerMenuBase {
public:
  class ItemSorter {
  public:
    uint8_t pad[0x3c];
  };
protected:
  static bool GetPlayerOwnsItem(const BGSInventoryItem &arTestItem);
  friend int ns_BarterMenu_lambda_f3ce9742_operator_call::BarterMenu_lambda_f3ce9742_operator_call(const lambda_f3ce97426037ea9a8f185fc32aebff11 *self, uint16_t aStackID);
};

class BarterMenuTentativeInventoryUIInterface {
public:
  void AddEntry(const BGSInventoryItem &arItem, ObjectHandle ahRealOwnerRef,
                TESBoundObject *apObj, unsigned aStackID,
                ContainerMenuBase::ItemSorter &arSorter);
  bool RemoveEntry(const BGSInventoryItem &arItem, unsigned aStackID);
};

extern TESObjectREFR *pPlayer_2;
extern void BSCRC32_GenerateCRC_2(unsigned &aiCRC, unsigned auiData,
                          unsigned aInitialValue);
extern bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(const ObjectHandle &aHandle, NiPointer<TESObjectREFR> &out);
extern BSExtraData *ExtraDataList_GetExtraAliasInstanceArray(const ExtraDataList *self);

// Q14: the game passes both owner handles through this inline forwarder (argument load order).
__forceinline void Add(BarterMenuTentativeInventoryUIInterface &arList, const BGSInventoryItem &arItem, const ObjectHandle &ahOwner, TESBoundObject *apObj, unsigned aStackID, ContainerMenuBase::ItemSorter &arSorter) {
  arList.AddEntry(arItem, ahOwner, apObj, aStackID, arSorter);
}
struct CountEntry {
  unsigned key;
  int value;
  CountEntry *next;
};
struct CountKernel;
extern bool BSTScatterTableKernel_SetAt_int_NoOpPreviousValueFunctor(CountKernel *self, CountEntry *apTable,
                          unsigned auiHashValue, unsigned const &aKey,
                          int const &aValue,
                          NoOpPreviousValueFunctor &arPreviousValueHandler);
extern void BSTScatterTableBase_Rehash_uint_int(CountKernel *self);

struct CountKernel {
  unsigned flags;
  unsigned capacity;
  unsigned freeCount;
  unsigned freeIdx;
  CountEntry *sentinel;
  void *allocator;
  CountEntry *entries;
  __forceinline CountEntry *Find(unsigned key) {
    unsigned hash;
    BSCRC32_GenerateCRC_2(hash, key, 0);
    CountEntry *match = 0;
    if (entries) {
      CountEntry *e = &entries[hash & (capacity - 1)];
      if (e && e->next) {
        do {
          if (e->key == key) {
            match = e;
            break;
          }
          e = e->next;
        } while (e && e != sentinel);
      }
    }
    return match;
  }
  __forceinline bool Get(unsigned key, int &out) {
    CountEntry *e = Find(key);
    bool hit = e != 0;
    if (hit)
      out = e->value;
    return hit;
  }
  static unsigned Hash(unsigned key) {
    unsigned h;
    BSCRC32_GenerateCRC_2(h, key, 0);
    return h;
  }
  __forceinline void Set(unsigned key, int value) {
    unsigned hashValue = Hash(key);
    NoOpPreviousValueFunctor functor;
    while (!BSTScatterTableKernel_SetAt_int_NoOpPreviousValueFunctor(this, entries, hashValue, key, value, functor))
      BSTScatterTableBase_Rehash_uint_int(this);
  }
};

// BSTHashMap<unsigned int, int>: 8 bytes before the kernel.
struct CountMap {
  uint64_t pad;
  CountKernel kernel;
  __forceinline void Set(unsigned key, int value) { kernel.Set(key, value); }
  __forceinline bool Get(unsigned key, int &out) { return kernel.Get(key, out); }
};
struct StackCounts {
  CountMap table;
  int total;
};

class BarterMenu {
public:
  uint8_t pad00[0xf0];
  ContainerMenuBase::ItemSorter sellerSorter;
  ContainerMenuBase::ItemSorter playerSorter;
  uint8_t pad168[0x2c0];
  ObjectHandle vendorHandle;
  uint8_t pad42c[0x4c];
  BarterMenuTentativeInventoryUIInterface buyList;
  uint8_t pad479[0x7f];
  BarterMenuTentativeInventoryUIInterface sellList;
};

struct lambda_f3ce97426037ea9a8f185fc32aebff11 {
  BGSInventoryItem *&item;
  StackCounts *&counts;
  bool &removeFromTransfer;
  int &totalWanted;
  int &counter;
  bool &positive;
  BarterMenu *menu;
  bool &usePlayerHandle;
  TESBoundObject *&baseObject;
  bool &buyListChanged;
  bool &sellListChanged;
  NiPointer<TESObjectREFR> &ref;
  BSExtraData *&aliasInstances;
};

// src: PC_PDB_2019 0x140afd210
int BarterMenu_lambda_f3ce9742_operator_call(const lambda_f3ce97426037ea9a8f185fc32aebff11 *self, uint16_t aStackID) {
  const BGSInventoryItem::Stack *stack = self->item->GetStackAt(aStackID);
  if (stack) {
    int existing = 0;
    self->counts->table.Get(aStackID, existing);
    if (existing != 0 || !self->removeFromTransfer) {
      int remaining = self->totalWanted - abs(self->counter);
      int have = self->removeFromTransfer ? 0 : abs(existing);
      int totalGottenFromStack = stack->count - have;
      if (self->removeFromTransfer) {
        int e = abs(existing);
        if (totalGottenFromStack > e)
          totalGottenFromStack = e;
      }
      if (remaining < totalGottenFromStack)
        totalGottenFromStack = remaining;
      if (!self->positive)
        totalGottenFromStack = -totalGottenFromStack;
      self->counter += totalGottenFromStack;
      int newCount = existing + totalGottenFromStack;
      self->counts->table.Set(aStackID, newCount);
      const BGSInventoryItem &rItem = *self->item;
      int value = rItem.GetInventoryValue(aStackID, false);
      self->counts->total += value * totalGottenFromStack;
      if (newCount > 0) {
        if (!ContainerMenuBase::GetPlayerOwnsItem(*self->item)) {
          ContainerMenuBase::ItemSorter &sorter = self->usePlayerHandle ? self->menu->playerSorter : self->menu->sellerSorter;
          Add(self->menu->buyList, *self->item, self->usePlayerHandle ? pPlayer_2->GetHandle() : self->menu->vendorHandle, self->baseObject, aStackID, sorter);
          self->buyListChanged = true;
        }
      } else if (self->menu->buyList.RemoveEntry(*self->item, aStackID)) {
        self->buyListChanged = true;
      }
      if (newCount < 0) {
        if (ContainerMenuBase::GetPlayerOwnsItem(*self->item)) {
          ContainerMenuBase::ItemSorter &sorter = self->usePlayerHandle ? self->menu->playerSorter : self->menu->sellerSorter;
          Add(self->menu->sellList, *self->item, self->usePlayerHandle ? pPlayer_2->GetHandle() : self->menu->vendorHandle, self->baseObject, aStackID, sorter);
          self->sellListChanged = true;
        }
      } else if (self->menu->sellList.RemoveEntry(*self->item, aStackID)) {
        self->sellListChanged = true;
      }
      if (!self->ref.ptr) {
        BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(stack->extra->GetItemDropper(), self->ref);
      }
      if (!self->aliasInstances)
        self->aliasInstances = ExtraDataList_GetExtraAliasInstanceArray(stack->extra);
    }
  }
  return abs(self->counter) != self->totalWanted;
}
}   // namespace ns_BarterMenu_lambda_f3ce9742_operator_call

// @f4 0x140afd650  game/interface/menus/BarterMenu.cpp:677
namespace ns_BarterMenu_lambda_4dffb70b_operator_call {
class VisitedItem;

void BarterMenu_UpdateBarterPropertiesOnList(VisitedItem* item);  // handles one item

// src: reasoned name (one instance of a visitor template). Hands the item to its handler and asks for the next.
uint32_t BarterMenu_lambda_4dffb70b_operator_call(VisitedItem* const& item)
{
    BarterMenu_UpdateBarterPropertiesOnList(item);
    return BSContainer::Continue;
}
}   // namespace ns_BarterMenu_lambda_4dffb70b_operator_call

// @f4 0x140afd690  game/interface/menus/BarterMenu.cpp:534
namespace ns_BarterMenu_lambda_14de808a_operator_call {
// <lambda_14de808ac7286414d64d69972b5ccd23>::operator() (src: PC_PDB_2019 0x140afd690), bound by address
namespace BSContainer { enum ForEachResult { kStop = 0, kContinue = 1 }; }

struct EntryHandle
{
    const unsigned short* GetData() const { return (uiCapacityAndFlag & 0x80000000) ? (const unsigned short*)&pHeap : pHeap; }
    unsigned int uiHandle;            // +0x00
    unsigned int pad04;
    unsigned int uiCapacityAndFlag;   // +0x08
    unsigned int pad0c;
    unsigned short* pHeap;            // +0x10 (or inline data)
    unsigned int uiSize;              // +0x18
};

class TESBoundObject;
class BGSInventoryItem
{
public:
    class Stack
    {
    public:
        char pad00[0x10];
        Stack* pNextStack;            // +0x10
    };
    template <class F> BSContainer::ForEachResult ForEachStack(const F& arFunc) const
    {
        BSContainer::ForEachResult eResult = BSContainer::kContinue;
        for (Stack* pStack = pStackData; eResult == BSContainer::kContinue && pStack; pStack = pStack->pNextStack)
            eResult = arFunc(*pStack);
        return eResult;
    }
    TESBoundObject* pObject;
    Stack* pStackData;                // +0x08
};

class BGSInventoryInterface
{
public:
    const BGSInventoryItem* RequestInventoryItem(const unsigned int& arHandle) const;
};
extern BGSInventoryInterface* BSTSingletonSDMBase_pinstanceS_BGSInventoryInterface; // BGSInventoryInterface::pinstance

struct StackLambda
{
    const EntryHandle* pEntry;
    const unsigned int* puiStackIndex;
    bool* pbFound;
    mutable unsigned int uiIndex;
    mutable unsigned int uiCount;
    BSContainer::ForEachResult operator()(const BGSInventoryItem::Stack&) const
    {
        BSContainer::ForEachResult eResult = BSContainer::kContinue;
        if (pEntry->GetData()[uiIndex] == uiCount)
        {
            if (uiCount == *puiStackIndex)
                *pbFound = true;
            eResult = (BSContainer::ForEachResult)(*pbFound == false);
            ++uiIndex;
            if (eResult == BSContainer::kContinue && uiIndex == pEntry->uiSize)
                eResult = BSContainer::kStop;
        }
        ++uiCount;
        return eResult;
    }
};

struct Lambda
{
    BSContainer::ForEachResult BarterMenu_lambda_14de808a_operator_call(void* apUnused, unsigned int auiStackIndex) const;
    const EntryHandle** ppEntry;   // +0x00
    bool* pbFound;                           // +0x08
    const EntryHandle* pNewEntry;  // +0x10
};

BSContainer::ForEachResult Lambda::BarterMenu_lambda_14de808a_operator_call(void* apUnused, unsigned int aStackID) const
{
    const EntryHandle* pEntry = *ppEntry;
    bool* pbFoundLocal = pbFound;
    const BGSInventoryItem* pItem = BSTSingletonSDMBase_pinstanceS_BGSInventoryInterface->RequestInventoryItem(pEntry->uiHandle);
    if (pItem)
    {
        StackLambda kStack = { pEntry, &aStackID, pbFoundLocal, 0, 0 };
        pItem->ForEachStack(kStack);
    }
    if (*pbFound)
        *ppEntry = pNewEntry;
    return (BSContainer::ForEachResult)(*pbFound == false);
}
}   // namespace ns_BarterMenu_lambda_14de808a_operator_call

// @f4 0x140afd7b0  game/interface/menus/BarterMenu.cpp:703
// Filter for ExtraDataList::CompareList: false for the extra data types 0x20, 0x24 and 0x49, true for all others.
bool ContainerExcludeOriginalRefQualifier(const BSExtraData* extraData)
{
    switch (extraData->cEtype)
    {
    case 0x20:
    case 0x24:
    case 0x49:
        return false;
    }
    return true;
}

// @f4 0x140afdb80  game/interface/menus/BarterMenu.cpp:888
namespace ns_BarterMenu_lambda_36ca881a_operator_call {
// What the callback receives.
struct Arguments
{
    void*    value;
    int32_t* result;
};

void BGSInventoryItem_ForEachStack_lambda_7bb80f83(void* const* item, Arguments* arguments);

struct Visitor
{
    int BarterMenu_lambda_36ca881a_operator_call(void* const* item);

    void** target; // 0x00
    void*  value;  // 0x08
};

int Visitor::BarterMenu_lambda_36ca881a_operator_call(void* const* arTestItem)
{
    if (*arTestItem == *target)
    {
        int32_t uichestStackIndex = 0;
        Arguments arguments = { value, &uichestStackIndex };
        BGSInventoryItem_ForEachStack_lambda_7bb80f83(arTestItem, &arguments);
    }
    return BSContainer::Continue;
}
}   // namespace ns_BarterMenu_lambda_36ca881a_operator_call

// @f4 0x140afdbf0  game/interface/menus/BarterMenu.cpp:763
namespace ns_BarterMenu_lambda_a1604763_operator_call {
struct Inner {
    uint64_t f0;
    uint64_t f1;
    uint64_t f2;
    uint64_t f3;
    uint64_t x;
};

struct Outer {
    void* vtbl;
    Inner inner;
};

struct Holder {
    Outer* outer;
    uint32_t* p;
    uint32_t Run(uint32_t val, int unused);
};

void BSCRC32_GenerateCRC_2(uint32_t* dst, uint32_t val, uint32_t flag);
uint8_t BSTScatterTableKernel_SetAt_BGSAnimationSubGraphDataSingleton(Inner* a, uint64_t x, uint32_t n, const uint32_t& k1, const uint32_t& k2, uint8_t* out);
void BSTScatterTableBase_Rehash_BGSAnimationSubGraphDataSingleton(Inner* a);

uint32_t Holder::Run(uint32_t aStackID, int unused)
{
    uint32_t orig = aStackID;
    Inner* a = &outer->inner;
    uint8_t out;
    uint32_t v;
    BSCRC32_GenerateCRC_2(&v, aStackID, 0);
    uint32_t n = v;
    while (!BSTScatterTableKernel_SetAt_BGSAnimationSubGraphDataSingleton(a, a->x, n, aStackID, aStackID, &out))
    {
        BSTScatterTableBase_Rehash_BGSAnimationSubGraphDataSingleton(a);
    }
    if (orig > *p)
    {
        *p = orig;
    }
    return BSContainer::Continue;
}
}   // namespace ns_BarterMenu_lambda_a1604763_operator_call

// @f4 0x140afe310  game/interface/menus/BarterMenu.cpp:862
namespace ns_BarterMenu_lambda_60dcea44_operator_call {
extern unsigned char BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_16_vftable[];

struct FakeFunctor {
    void* vtable;
    void* allocator;
};

struct Container {
    uint32_t flags;
    uint32_t unused;
    void* data;
    uint8_t pad[0x8];
    BSTArrayBase array;
};

class Owner2 {
public:
    int Add(uint32_t value);
    Container* container;
};

int Owner2::Add(uint32_t aStackID)
{
    Container* c = container;
    uint32_t cap = c->flags & 0x7fffffff;
    FakeFunctor functor;
    functor.vtable = BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_16_vftable;
    functor.allocator = c;
    uint32_t index = c->array.AddUninitialized(*reinterpret_cast<BSTArrayBase::IAllocatorFunctor*>(&functor), cap, 4);
    if (index != 0xffffffff)
    {
        uint32_t* items;
        if ((c->flags & 0x80000000) != 0)
            items = (uint32_t*)((uint8_t*)c + 8);
        else
            items = (uint32_t*)c->data;
        new (items + index) uint32_t(aStackID);
    }
    return BSContainer::Continue;
}
}   // namespace ns_BarterMenu_lambda_60dcea44_operator_call

// @f4 0x140afe3c0  game/interface/menus/BarterMenu.cpp:893
namespace ns_BarterMenu_lambda_7bb80f83_operator_call {
struct LocalTESObjectREFR;

template <unsigned A, unsigned B>
class BSUntypedPointerHandle
{
public:
    uint32_t bits;
};

template <class T, class H>
class BSPointerHandle : public H
{
public:
    BSPointerHandle() throw() { this->bits = 0; }
    void Get(struct SmartPtr& sp) const throw();
};

class ExtraDataList
{
public:
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > GetOriginalReference() const throw();
};

struct NiRefObject
{
    virtual void v0();
    virtual void DeleteThis();
    volatile long count;              // 0x08
};

struct LocalTESObjectREFR
{
    char pad00[0x20];
    NiRefObject handleRefObject;   // 0x20
};

struct SmartPtr
{
    LocalTESObjectREFR* ptr;
};

bool ResolveHandle(const uint32_t* handle, SmartPtr& out);
void TESObjectREFR_PayGoldToContainer(LocalTESObjectREFR* refr, void* global, int count);
extern void* pPlayer_2;

template <class T, class H>
inline void BSPointerHandle<T, H>::Get(SmartPtr& sp) const throw()
{
    sp.ptr = 0;
    ResolveHandle(&this->bits, sp);
}

struct Context
{
    char pad00[0x18];
    ExtraDataList* list;              // 0x18
    int amount;                       // 0x20
};

struct Capture
{
    int* remaining;                   // 0x00
    int* removedCount;                // 0x08

    int BarterMenu_lambda_7bb80f83_operator_call(Context* ctx);
};

int Capture::BarterMenu_lambda_7bb80f83_operator_call(Context* ctx)
{
    SmartPtr sp;
    ctx->list->GetOriginalReference().Get(sp);
    int count = -*remaining;
    if (ctx->amount < count)
        count = ctx->amount;
    LocalTESObjectREFR* refr = sp.ptr;
    TESObjectREFR_PayGoldToContainer(refr, pPlayer_2, count);
    *remaining += count;
    ++*removedCount;
    int result = *remaining != 0;
    if (refr)
    {
        NiRefObject* o = &refr->handleRefObject;
        if ((_InterlockedDecrement(&o->count) & 0x3ff) == 0)
            o->DeleteThis();
    }
    return result;
}
}   // namespace ns_BarterMenu_lambda_7bb80f83_operator_call

// @f4 0x140afe490  game/interface/menus/BarterMenu.cpp:794
namespace ns_BarterMenu_lambda_6c362d60_operator_call {
struct Item
{
    uint64_t unk00;
    uint64_t unk08;
    Item* next;
    void* data;
    uint32_t unk20;
    uint16_t flags;
};

struct CountHolder
{
    uint32_t flag;
    uint32_t unk04;
    union
    {
        uint32_t* external;
        uint32_t inlineCounter[2];
    };
};

struct CompareObject
{
    void** source;
    Item** current;
    bool* found;
    CountHolder* counts;
};

struct Subject
{
    void* identity;
    Item* items;
};

extern uint8_t ContainerExcludeOriginalRefQualifier;

bool ExtraDataList_CompareList(void* first, void* second, void* options);

int BarterMenu_lambda_6c362d60_operator_call(CompareObject* cmp, Subject* arTestItem)
{
    void** source = cmp->source;
    void* identity = arTestItem->identity;
    if (*source == identity)
    {
        Item* item = arTestItem->items;
        uint16_t mask = 0xffe8;
        bool* found = cmp->found;
        CountHolder* counts = cmp->counts;
        Item** current = cmp->current;

        for (;;)
        {
            if (item == 0)
                break;

            Item* target = *current;
            uint16_t difference = target->flags ^ item->flags;
            if ((mask & difference) != 0 ||
                ExtraDataList_CompareList(target->data, item->data, &ContainerExcludeOriginalRefQualifier))
            {
                uint32_t* counter = (counts->flag & 0x80000000)
                    ? &counts->inlineCounter[0]
                    : counts->external;
                ++*counter;
            }
            else
            {
                *found = true;
            }
            item = item->next;
            if (!*found)
                continue;
            break;
        }
        return BSContainer::Stop;
    }
    return BSContainer::Continue;
}
}   // namespace ns_BarterMenu_lambda_6c362d60_operator_call

// @f4 0x140afe570  game/interface/menus/BarterMenu.cpp:798
namespace ns_BarterMenu_lambda_e2ab53a6_operator_call {

extern bool ContainerExcludeOriginalRefQualifier(const BSExtraData*);

struct StackItem {
    uint8_t pad00[0x18];
    ExtraDataList* extra;
    uint32_t pad20;
    uint16_t flags;
};

struct SmallCount {
    uint32_t flags;
    uint32_t pad04;
    union {
        uint32_t* heapPtr;
        uint32_t inlineVal;
    };
    uint32_t& GetRef() {
        return (flags & 0x80000000u) ? inlineVal : *heapPtr;
    }
};

struct CompareFunctor {
    StackItem** target;
    bool* matched;
    SmallCount* counter;
};

uint32_t BarterMenu_lambda_e2ab53a6_operator_call(CompareFunctor* self, const StackItem* arTestStack) {
    const StackItem* tgt = *self->target;
    if (((tgt->flags ^ arTestStack->flags) & 0xffe8) == 0 &&
        !tgt->extra->CompareList(*arTestStack->extra, ContainerExcludeOriginalRefQualifier)) {
        *self->matched = true;
    } else {
        ++self->counter->GetRef();
    }
    return (*self->matched == false) ? 1u : 0u;
}
}   // namespace ns_BarterMenu_lambda_e2ab53a6_operator_call

// @f4 0x140afec40  game/interface/menus/BarterMenu.cpp:1142
namespace ns_BarterMenu_lambda_0fc6f497_operator_call {
class VisitedItem;

void BarterMenu_UpdateBarterPropertiesOnList(VisitedItem* item);  // handles one item

// src: reasoned name (one instance of a visitor template). Hands the item to its handler and asks for the next.
uint32_t BarterMenu_lambda_0fc6f497_operator_call(VisitedItem* const& item)
{
    BarterMenu_UpdateBarterPropertiesOnList(item);
    return BSContainer::Continue;
}
}   // namespace ns_BarterMenu_lambda_0fc6f497_operator_call

// @f4 0x140afec80  game/interface/menus/BarterMenu.cpp:1093
namespace ns_BarterMenu_lambda_90691672_operator_call {
struct Object;
struct Type1_0;
struct Type2_0;
struct Type3_8;

void BSCRC32_GenerateCRC_2(unsigned int*, unsigned int, unsigned int);

struct HashEntry0
{
	unsigned int key;
	unsigned int value;
	HashEntry0* next;
};

struct HashTable0
{
	char pad00[0xc];
	unsigned int capacity;
	char pad10[0x8];
	HashEntry0* sentinel;
	char pad20[0x8];
	HashEntry0* entries;
};

struct HashIter0
{
	HashEntry0* entry;
	bool operator!=(const HashIter0& aOther) const { return entry != aOther.entry; }
	HashEntry0* operator->() const { return entry; }
};

inline HashIter0 Find(HashTable0& aTable, const unsigned int& arKey)
{
	unsigned int hash;
	BSCRC32_GenerateCRC_2(&hash, arKey, 0);
	HashEntry0* result = 0;
	if (aTable.entries)
	{
		HashEntry0* entry = &aTable.entries[hash & (aTable.capacity - 1)];
		if (entry && entry->next)
		{
			do
			{
				if (entry->key == arKey)
				{
					result = entry;
					break;
				}
				entry = entry->next;
			} while (entry && entry != aTable.sentinel);
		}
	}
	HashIter0 it = { result };
	return it;
}

inline bool Get(HashTable0& aTable, const unsigned int& arKey, unsigned int& arValue)
{
	HashIter0 it = Find(aTable, arKey);
	HashIter0 end = { 0 };
	const bool found = it != end;
	if (found)
		arValue = it->value;
	return found;
}

struct Object
{
	Type1_0* p0;
	Type3_8* p8;
};

struct Type1_0
{
	Type2_0* p0;
};

struct Type2_0
{
	HashTable0 k0;
};

struct Type3_8
{
	unsigned int u0;
};

unsigned int BarterMenu_lambda_90691672_operator_call(Object* apThis, void*, unsigned int aStackID)
{
	Type2_0* v0 = apThis->p0->p0;
	unsigned int hv0;
	hv0 = 0;
	Get(apThis->p0->p0->k0, (unsigned int)aStackID, hv0);
	apThis->p8->u0 = apThis->p8->u0 + hv0;
	return BSContainer::Continue;
}
}   // namespace ns_BarterMenu_lambda_90691672_operator_call

// @f4 0x140afed40  game/interface/menus/BarterMenu.cpp:1127
namespace ns_BarterMenu_lambda_5ead4c7d_operator_call {
struct Object;
struct Type1_0;
struct Type2_0;
struct Type3_8;

void BSCRC32_GenerateCRC_2(unsigned int*, unsigned int, unsigned int);

struct HashEntry0
{
	unsigned int key;
	unsigned int value;
	HashEntry0* next;
};

struct HashTable0
{
	char pad00[0xc];
	unsigned int capacity;
	char pad10[0x8];
	HashEntry0* sentinel;
	char pad20[0x8];
	HashEntry0* entries;
};

struct HashIter0
{
	HashEntry0* entry;
	bool operator!=(const HashIter0& aOther) const { return entry != aOther.entry; }
	HashEntry0* operator->() const { return entry; }
};

inline HashIter0 Find(HashTable0& aTable, const unsigned int& arKey)
{
	unsigned int hash;
	BSCRC32_GenerateCRC_2(&hash, arKey, 0);
	HashEntry0* result = 0;
	if (aTable.entries)
	{
		HashEntry0* entry = &aTable.entries[hash & (aTable.capacity - 1)];
		if (entry && entry->next)
		{
			do
			{
				if (entry->key == arKey)
				{
					result = entry;
					break;
				}
				entry = entry->next;
			} while (entry && entry != aTable.sentinel);
		}
	}
	HashIter0 it = { result };
	return it;
}

inline bool Get(HashTable0& aTable, const unsigned int& arKey, unsigned int& arValue)
{
	HashIter0 it = Find(aTable, arKey);
	HashIter0 end = { 0 };
	const bool found = it != end;
	if (found)
		arValue = it->value;
	return found;
}

struct Object
{
	Type1_0* p0;
	Type3_8* p8;
};

struct Type1_0
{
	Type2_0* p0;
};

struct Type2_0
{
	HashTable0 k0;
};

struct Type3_8
{
	unsigned int u0;
};

unsigned int BarterMenu_lambda_5ead4c7d_operator_call(Object* apThis, void*, unsigned int aStackID)
{
	Type2_0* v0 = apThis->p0->p0;
	unsigned int hv0;
	hv0 = 0;
	Get(apThis->p0->p0->k0, (unsigned int)aStackID, hv0);
	apThis->p8->u0 = apThis->p8->u0 + hv0;
	return BSContainer::Continue;
}
}   // namespace ns_BarterMenu_lambda_5ead4c7d_operator_call

// @f4 0x140afee20  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BarterMenu_lambda_dfb6d433_operator_call {
extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool BarterMenu_lambda_dfb6d433_operator_call(uint32_t* key, uint64_t* aHandle) {
    if (*aHandle != 0) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(&BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB->field_0200, *aHandle, *key);
    }
    return false;
}
}   // namespace ns_BarterMenu_lambda_dfb6d433_operator_call

// @f4 0x140afeea0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BarterMenu_lambda_a29e8bdc_operator_call {
extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool BarterMenu_lambda_a29e8bdc_operator_call(uint32_t* key, uint64_t* aHandle) {
    if (*aHandle != 0) {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(&BSTSingletonSDMBase_pinstanceS_BShkbHkxDB->field_0200, *aHandle, *key);
    }
    return false;
}
}   // namespace ns_BarterMenu_lambda_a29e8bdc_operator_call

// @f4 0x140afef20  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BarterMenu_lambda_878d8d55_operator_call {
extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool BarterMenu_lambda_878d8d55_operator_call(uint32_t* key, uint64_t* aHandle) {
    if (*aHandle != 0) {
        BSResource_Streamer_RescheduleEntry_NiNode(&BSTSingletonSDMBase_pinstanceS_BSModelDB->field_0200, *aHandle, *key);
    }
    return false;
}
}   // namespace ns_BarterMenu_lambda_878d8d55_operator_call

// @f4 0x140afefa0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BarterMenu_lambda_4a8b385c_operator_call {
extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_BSTextureDB;
void BSResource_Streamer_RescheduleEntry_NiTexture(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool BarterMenu_lambda_4a8b385c_operator_call(uint32_t* key, uint64_t* aHandle) {
    if (*aHandle != 0) {
        BSResource_Streamer_RescheduleEntry_NiTexture(&BSTSingletonSDMBase_pinstanceS_BSTextureDB->field_0200, *aHandle, *key);
    }
    return false;
}
}   // namespace ns_BarterMenu_lambda_4a8b385c_operator_call

// @f4 0x140aff020  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BarterMenu_lambda_150f0d16_operator_call {
extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_BSMaterialDB;
void BSResource_Streamer_RescheduleEntry_BSShaderData(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool BarterMenu_lambda_150f0d16_operator_call(uint32_t* key, uint64_t* aHandle) {
    if (*aHandle != 0) {
        BSResource_Streamer_RescheduleEntry_BSShaderData(&BSTSingletonSDMBase_pinstanceS_BSMaterialDB->field_0200, *aHandle, *key);
    }
    return false;
}
}   // namespace ns_BarterMenu_lambda_150f0d16_operator_call

// @f4 0x140aff0b0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BarterMenu_lambda_c6a3e0ec_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool BarterMenu_lambda_c6a3e0ec_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_BarterMenu_lambda_c6a3e0ec_operator_call

// @f4 0x140aff0d0  bsmain/BSQueuedResourceCollection.h:251
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* manager, void* object);

// Hands the object to the global manager and reports success.
bool BarterMenu_lambda_c6a3e0ec_helper_func_cdecl(void* object) {
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, object);
    return true;
}

// @f4 0x140aff120  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BarterMenu_lambda_aaee641b_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BarterMenu_lambda_aaee641b_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_BarterMenu_lambda_aaee641b_operator_call

// @f4 0x140aff170  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BarterMenu_lambda_aaee641b_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BarterMenu_lambda_aaee641b_helper_func_cdecl(ManagedObject* const& aHandle)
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
}   // namespace ns_BarterMenu_lambda_aaee641b_helper_func_cdecl

// @f4 0x140aff1d0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BarterMenu_lambda_405c0ee1_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BarterMenu_lambda_405c0ee1_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_BarterMenu_lambda_405c0ee1_operator_call

// @f4 0x140aff220  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BarterMenu_lambda_405c0ee1_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BarterMenu_lambda_405c0ee1_helper_func_cdecl(ManagedObject* const& aHandle)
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
}   // namespace ns_BarterMenu_lambda_405c0ee1_helper_func_cdecl

// @f4 0x140aff280  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BarterMenu_lambda_c8c58512_operator_call {
// The singleton is BSResource::EntryDB for BSTextureDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSTextureDB;
extern void BSResource_EntryDB_BSTextureDB_DBTraits_Force(void* database, void** handle);

bool BarterMenu_lambda_c8c58512_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSTextureDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_BSTextureDB, aHandle);
    return true;
}
}   // namespace ns_BarterMenu_lambda_c8c58512_operator_call

// @f4 0x140aff2a0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BarterMenu_lambda_c8c58512_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BSTextureDB;
void BSResource_EntryDB_BSTextureDB_DBTraits_Force(void* manager, void* object);

// Hands the object to the global manager and reports success.
bool BarterMenu_lambda_c8c58512_helper_func_cdecl(void* aHandle) {
    BSResource_EntryDB_BSTextureDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_BSTextureDB, aHandle);
    return true;
}
}   // namespace ns_BarterMenu_lambda_c8c58512_helper_func_cdecl

// @f4 0x140aff2d0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BarterMenu_lambda_d1f34817_operator_call {
// The singleton is BSResource::EntryDB for BSMaterialDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSMaterialDB;
extern void BSResource_EntryDB_BSMaterialDB_DBTraits_Force(void* database, void** handle);

bool BarterMenu_lambda_d1f34817_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSMaterialDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_BSMaterialDB, aHandle);
    return true;
}
}   // namespace ns_BarterMenu_lambda_d1f34817_operator_call

// @f4 0x140aff2f0  bsmain/BSQueuedResourceCollection.h:251
struct EventSource;
struct EventSink;

extern EventSource* BSTSingletonSDMBase_pinstanceS_BSMaterialDB;
void BSResource_EntryDB_BSMaterialDB_DBTraits_Force(EventSource* source, EventSink* sink);

// Hands the sink to the global source; always succeeds.
bool BarterMenu_lambda_d1f34817_helper_func_cdecl(EventSink* sink)
{
    BSResource_EntryDB_BSMaterialDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_BSMaterialDB, sink);
    return true;
}

// @f4 0x140aff360  game/ai/AIProcess.h:1441
namespace ns_BarterMenu_lambda_020d4074_operator_call {
struct Target;

// A callback's captured state: the wanted type and where the result goes.  src: reasoned name
struct TypeMatcher {
    const uint8_t* type;
    Target** target;
};

void BSTArray_EquippedItem_BSScrapArrayAllocator_Add(Target* target, Form** slot);

// Passes the form to the target when it has the wanted type; always continues.
int BarterMenu_lambda_020d4074_operator_call(TypeMatcher* matcher, Form** arEquippedItem)
{
    if ((*arEquippedItem)->formType == *matcher->type)
        BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*matcher->target, arEquippedItem);
    return BSContainer::Continue;
}
}   // namespace ns_BarterMenu_lambda_020d4074_operator_call

// @f4 0x140aff3a0  game/ai/AIProcess.h:1453
namespace ns_BarterMenu_lambda_8ba59a47_operator_call {
void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(void* apArg1);

int BarterMenu_lambda_8ba59a47_operator_call(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(apArg1);
    return BSContainer::Continue;
}
}   // namespace ns_BarterMenu_lambda_8ba59a47_operator_call

// @f4 0x140aff3e0  game/interface/InventoryUserUIInterface.h:105
namespace ns_BarterMenu_lambda_3ca9dff3_operator_call {
class VisitContext;

// src: reasoned name. A list of 16-bit indices kept inline when the flag bit of its capacity word is set.
struct SmallIndexList {
    char unk00[8];
    uint32_t capacityFlags;  // 08
    char unk0C[4];
    union {
        uint16_t local[4];   // 10
        uint16_t* heap;      // 10
    };
    uint32_t size;           // 18

    const uint16_t* data() const
    {
        return (capacityFlags & 0x80000000) ? local : heap;
    }
};

// src: reasoned name. A functor that visits the items whose position is named by the next index of the list.
struct IndexListVisitor {
    SmallIndexList* list;   // 00
    uint32_t* next;         // 08
    uint32_t* position;     // 10
    VisitContext* context;  // 18
};

uint32_t BarterMenu_lambda_e5130195_operator_call(VisitContext* context, void* item, uint32_t position);  // visits the item

// src: reasoned name (one instance of a functor template). Visits the item when its position is the next listed
// index, stopping (0) once the list is used up; counts the position either way and returns 1 to go on.
uint32_t BarterMenu_lambda_3ca9dff3_operator_call(IndexListVisitor* visitor, void* arStack)
{
    uint32_t result = 1;
    if (visitor->list->data()[*visitor->next] == *visitor->position) {
        result = BarterMenu_lambda_e5130195_operator_call(visitor->context, arStack, *visitor->position);
        ++*visitor->next;
        if (result == 1 && *visitor->next == visitor->list->size) {
            result = 0;
        }
    }
    ++*visitor->position;
    return result;
}
}   // namespace ns_BarterMenu_lambda_3ca9dff3_operator_call

// @f4 0x140aff480  game/interface/InventoryUserUIInterface.h:105
namespace ns_BarterMenu_lambda_6847ba7c_operator_call {
class VisitContext;

// src: reasoned name. A list of 16-bit indices kept inline when the flag bit of its capacity word is set.
struct SmallIndexList {
    char unk00[8];
    uint32_t capacityFlags;  // 08
    char unk0C[4];
    union {
        uint16_t local[4];   // 10
        uint16_t* heap;      // 10
    };
    uint32_t size;           // 18

    const uint16_t* data() const
    {
        return (capacityFlags & 0x80000000) ? local : heap;
    }
};

// src: reasoned name. A functor that visits the items whose position is named by the next index of the list.
struct IndexListVisitor {
    SmallIndexList* list;   // 00
    uint32_t* next;         // 08
    uint32_t* position;     // 10
    VisitContext* context;  // 18
};

uint32_t BarterMenu_lambda_14de808a_operator_call(VisitContext* context, void* item, uint32_t position);  // visits the item

// src: reasoned name (one instance of a functor template). Visits the item when its position is the next listed
// index, stopping (0) once the list is used up; counts the position either way and returns 1 to go on.
uint32_t BarterMenu_lambda_6847ba7c_operator_call(IndexListVisitor* visitor, void* arStack)
{
    uint32_t result = 1;
    if (visitor->list->data()[*visitor->next] == *visitor->position) {
        result = BarterMenu_lambda_14de808a_operator_call(visitor->context, arStack, *visitor->position);
        ++*visitor->next;
        if (result == 1 && *visitor->next == visitor->list->size) {
            result = 0;
        }
    }
    ++*visitor->position;
    return result;
}
}   // namespace ns_BarterMenu_lambda_6847ba7c_operator_call

// @f4 0x140aff5d0  shared/tesforms/world/TESObjectREFR.h:1042
namespace ns_BarterMenu_lambda_a97532ab_operator_call {
struct Target_BarterMenu_lambda_a97532ab_operator_call {
    void* field00;
    void* field08;
    void* field10;
    void* field18;
    uint32_t value20;
};

struct Node_BarterMenu_lambda_a97532ab_operator_call {
    void* first;
    Target_BarterMenu_lambda_a97532ab_operator_call* target;
};

struct Source_BarterMenu_lambda_a97532ab_operator_call {
    uint32_t count;
    uint32_t field04;
    void* first;
};

struct Args_BarterMenu_lambda_a97532ab_operator_call {
    void* key;
    uint32_t* out;
};

struct KeyBox_BarterMenu_lambda_a97532ab_operator_call {
    void* first;
    void* key;
};

struct Holder_BarterMenu_lambda_a97532ab_operator_call {
    Node_BarterMenu_lambda_a97532ab_operator_call* node;
    KeyBox_BarterMenu_lambda_a97532ab_operator_call* box;
};

void BGSInventoryItem_ForEachStack_lambda_7bb80f83(Node_BarterMenu_lambda_a97532ab_operator_call* node, Args_BarterMenu_lambda_a97532ab_operator_call* args) throw();

uint32_t BarterMenu_lambda_a97532ab_operator_call(Holder_BarterMenu_lambda_a97532ab_operator_call* self, Source_BarterMenu_lambda_a97532ab_operator_call* src)
{
    if (src) {
        Node_BarterMenu_lambda_a97532ab_operator_call* node = self->node;
        uint32_t count = src->count;
        node->first = src->first;
        Target_BarterMenu_lambda_a97532ab_operator_call* target = node->target;
        if (target) {
            if (count < 1)
                count = 1;
            target->value20 = count;
        }
        Node_BarterMenu_lambda_a97532ab_operator_call* cur = self->node;
        KeyBox_BarterMenu_lambda_a97532ab_operator_call* box = self->box;
        if (*(void**)cur == **(void***)box) {
            uint32_t scratch = 0;
            Args_BarterMenu_lambda_a97532ab_operator_call args;
            args.key = box->key;
            args.out = &scratch;
            BGSInventoryItem_ForEachStack_lambda_7bb80f83(cur, &args);
        }
        return BSContainer::Continue;
    }
    return BSContainer::Continue;
}
}   // namespace ns_BarterMenu_lambda_a97532ab_operator_call

// @f4 0x140aff6f0  game/interface/InventoryUserUIInterface.h:105
namespace ns_BarterMenu_lambda_347f0a91_operator_call {
class VisitContext;

// src: reasoned name. A list of 16-bit indices kept inline when the flag bit of its capacity word is set.
struct SmallIndexList {
    char unk00[8];
    uint32_t capacityFlags;  // 08
    char unk0C[4];
    union {
        uint16_t local[4];   // 10
        uint16_t* heap;      // 10
    };
    uint32_t size;           // 18

    const uint16_t* data() const
    {
        return (capacityFlags & 0x80000000) ? local : heap;
    }
};

// src: reasoned name. A functor that visits the items whose position is named by the next index of the list.
struct IndexListVisitor {
    SmallIndexList* list;   // 00
    uint32_t* next;         // 08
    uint32_t* position;     // 10
    VisitContext* context;  // 18
};

uint32_t BarterMenu_lambda_90691672_operator_call(VisitContext* context, void* item, uint32_t position);  // visits the item

// src: reasoned name (one instance of a functor template). Visits the item when its position is the next listed
// index, stopping (0) once the list is used up; counts the position either way and returns 1 to go on.
uint32_t BarterMenu_lambda_347f0a91_operator_call(IndexListVisitor* visitor, void* arStack)
{
    uint32_t result = 1;
    if (visitor->list->data()[*visitor->next] == *visitor->position) {
        result = BarterMenu_lambda_90691672_operator_call(visitor->context, arStack, *visitor->position);
        ++*visitor->next;
        if (result == 1 && *visitor->next == visitor->list->size) {
            result = 0;
        }
    }
    ++*visitor->position;
    return result;
}
}   // namespace ns_BarterMenu_lambda_347f0a91_operator_call

// @f4 0x140aff790  game/interface/InventoryUserUIInterface.h:105
namespace ns_BarterMenu_lambda_398977dd_operator_call {
class VisitContext;

// src: reasoned name. A list of 16-bit indices kept inline when the flag bit of its capacity word is set.
struct SmallIndexList {
    char unk00[8];
    uint32_t capacityFlags;  // 08
    char unk0C[4];
    union {
        uint16_t local[4];   // 10
        uint16_t* heap;      // 10
    };
    uint32_t size;           // 18

    const uint16_t* data() const
    {
        return (capacityFlags & 0x80000000) ? local : heap;
    }
};

// src: reasoned name. A functor that visits the items whose position is named by the next index of the list.
struct IndexListVisitor {
    SmallIndexList* list;   // 00
    uint32_t* next;         // 08
    uint32_t* position;     // 10
    VisitContext* context;  // 18
};

uint32_t BarterMenu_lambda_5ead4c7d_operator_call(VisitContext* context, void* item, uint32_t position);  // visits the item

// src: reasoned name (one instance of a functor template). Visits the item when its position is the next listed
// index, stopping (0) once the list is used up; counts the position either way and returns 1 to go on.
uint32_t BarterMenu_lambda_398977dd_operator_call(IndexListVisitor* visitor, void* arStack)
{
    uint32_t result = 1;
    if (visitor->list->data()[*visitor->next] == *visitor->position) {
        result = BarterMenu_lambda_5ead4c7d_operator_call(visitor->context, arStack, *visitor->position);
        ++*visitor->next;
        if (result == 1 && *visitor->next == visitor->list->size) {
            result = 0;
        }
    }
    ++*visitor->position;
    return result;
}
}   // namespace ns_BarterMenu_lambda_398977dd_operator_call

// @f4 0x140aff830  game/ai/AIProcess.h:1441
namespace ns_BarterMenu_lambda_7384b7c5_operator_call {
struct Target;

// A callback's captured state: the wanted type and where the result goes.  src: reasoned name
struct TypeMatcher {
    const uint8_t* type;
    Target*** target;
};

void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(Target* target, Form** slot);

// Passes the form to the target when it has the wanted type; always continues.
int BarterMenu_lambda_7384b7c5_operator_call(TypeMatcher* matcher, Form** arEquippedItem)
{
    if ((*arEquippedItem)->formType == *matcher->type)
        BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(**matcher->target, arEquippedItem);
    return BSContainer::Continue;
}
}   // namespace ns_BarterMenu_lambda_7384b7c5_operator_call

// @f4 0x140affad0  bscore/BSCRC32.h:107
namespace ns_BSCRC32_CRC_InventoryInterface_Handle_BarterMenu {
// Writes a CRC-derived hash of value and seed through out.
void BSCRC32_GenerateCRC_2(unsigned int* out, unsigned int value, unsigned int seed);

struct Handle
{
    unsigned int field00;
};

// Hashes the key's base value with the caller's seed and returns the hash.
unsigned int BSCRC32_CRC_InventoryInterface_Handle_BarterMenu(Handle* aData, unsigned int aInitialValue)
{
    unsigned int out;
    unsigned int* pOut = &out;
    if (pOut != 0)
    {
        BSCRC32_GenerateCRC_2(pOut, aData->field00, aInitialValue);
    }
    return out;
}
}   // namespace ns_BSCRC32_CRC_InventoryInterface_Handle_BarterMenu

// @f4 0x140affaf0  bscore/BSCRC32.h:88
namespace ns_BSCRC32_CRC_InventoryInterface_Handle_BSIntToType {
void BSCRC32_GenerateCRC_2(int* apOut, int aiA, int aiB);

int BSCRC32_CRC_InventoryInterface_Handle_BSIntToType(int* aData, int aInitialValue, void* apUnused)
{
	int uiCRC;
	BSCRC32_GenerateCRC_2(&uiCRC, *aData, aInitialValue);
	return uiCRC;
}
}   // namespace ns_BSCRC32_CRC_InventoryInterface_Handle_BSIntToType

// @f4 0x140affd20  bscore/BSTScatterTable.h:606
namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_InventoryInterface {
// One slot of the table's entry array; free slots have a null next.
struct Entry {
    uint32_t key;
    uint32_t unk04;
    uint64_t value;
    Entry* next;
};

// A hash table over an array of entries.
struct Table {
    uint32_t unk00;
    uint32_t slotCount;
    uint32_t count;
    uint32_t unk0c;
    Entry* end;
};

void InventoryInterface_Handle_dtor(Entry* entry);

// Removes the entry for the key from the slot array and reports its value.
bool BSTScatterTableKernel_ConditionalRemoveAt_InventoryInterface(Table* table, Entry* apTable, uint32_t auiHashValue, const uint32_t* arKey, uint64_t** arFunctor)
{
    bool found = false;
    if (apTable)
    {
        uint64_t index = (table->slotCount - 1) & auiHashValue;
        Entry* entry = &apTable[index];
        if (entry->next)
        {
            uint32_t wanted = *arKey;
            Entry* prev = 0;
            do
            {
                if (entry->key == wanted)
                {
                    found = true;
                    **arFunctor = entry->value;
                    Entry* moved = entry->next;
                    if (moved == table->end)
                    {
                        if (prev)
                            prev->next = table->end;
                        entry->next = 0;
                        InventoryInterface_Handle_dtor(entry);
                    }
                    else
                    {
                        entry->next = 0;
                        InventoryInterface_Handle_dtor(entry);
                        memcpy_s(entry, sizeof(Entry), moved, sizeof(Entry));
                        moved->next = 0;
                    }
                    ++table->count;
                }
                else
                {
                    prev = entry;
                    entry = entry->next;
                }
            } while (!found && entry != table->end);
        }
    }
    return found;
}
}   // namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_InventoryInterface

// @f4 0x140affe20  bscore/BSTScatterTable.h:1181
extern "C" {
void __fastcall BSCRC32_GenerateCRC_2(uint32_t* outHash, uint32_t key, uint32_t seed);
}

struct IterEntry {
    uint32_t key;
    uint32_t val;
    IterEntry* next;
};

struct IterScatterTable {
    uint32_t pad00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t pad0c;
    IterEntry* sentinel;
    uint64_t pad18;
    IterEntry* entries;

    // src: PC_PDB_2019 0x140affe20
    void BSTScatterTableBase_ConditionalRemoveImpl_int();
};

void IterScatterTable::BSTScatterTableBase_ConditionalRemoveImpl_int() {
    IterEntry* cur = 0;
    IterEntry* end = 0;
    if (entries) {
        cur = entries;
        end = entries + capacity;
        bool go = true;
        while (go) {
            if (cur >= end || cur->next) {
                go = false;
            } else {
                ++cur;
            }
        }
    }
    IterEntry* end2 = entries ? entries + capacity : 0;
    while (cur != end2) {
        if (cur->val == 0) {
            IterEntry* next = cur->next;
            if (next) {
                IterEntry* toFree;
                if (next == sentinel) {
                    uint32_t h;
                    BSCRC32_GenerateCRC_2(&h, cur->key, 0);
                    IterEntry* bucket = &entries[h & (capacity - 1)];
                    if (bucket != cur) {
                        while (bucket->next != cur) {
                            bucket = bucket->next;
                        }
                        bucket->next = sentinel;
                    }
                    toFree = cur;
                    ++cur;
                } else {
                cur->key = next->key;
                cur->val = next->val;
                cur->next = next->next;
                    if (next < cur) {
                        ++cur;
                    }
                    toFree = next;
                }
            toFree->next = 0;
                ++freeCount;
            }
            bool go2 = true;
            while (go2) {
                if (cur >= end || cur->next) {
                    go2 = false;
                } else {
                    ++cur;
                }
            }
        } else {
            do {
                ++cur;
            } while (cur < end && !cur->next);
        }
    }
}

// @f4 0x140afff80  bscore/bstarrayalg.inl:262
namespace ns_FindFirstGreaterEqualSorted_TESBoundObject {
// src: modding community (Buffout 4 PDB)
class TESBoundObject;


// BSTArray<TESBoundObject*, BSTArrayHeapAllocator>
template <>
class BSTArray<TESBoundObject*, BSTArrayHeapAllocator> : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// Orders two items for a sort or a sorted search: 1 when a comes after b, -1 when before, else 0.
// src: modding community (Buffout 4 PDB)
template <class T>
struct ArrayQuickSortFunctor {
    int32_t operator()(const T& a, const T& b) const
    {
        if (a > b) {
            return 1;
        }
        if (b > a) {
            return -1;
        }
        return 0;
    }
};

// FindFirstGreaterEqualSorted  // src: modding community (Buffout 4 PDB)
template <class T, class Functor, class Allocator, class Key>
uint32_t FindFirstGreaterEqualSorted(BSTArray<T, Allocator>& array, Key& key, Functor& compare);

// Returns the index of the item that compares equal to key in a sorted array, or else the index where key would go.
// src: modding community (Buffout 4 PDB)
template <>
uint32_t FindFirstGreaterEqualSorted<TESBoundObject*, ArrayQuickSortFunctor<TESBoundObject*>, BSTArrayHeapAllocator, TESBoundObject*>(BSTArray<TESBoundObject*, BSTArrayHeapAllocator>& array, TESBoundObject*& key, ArrayQuickSortFunctor<TESBoundObject*>& compare)
{
    int32_t found = -1;
    int32_t low = 0;
    if (array.size) {
        int32_t high = array.size - 1;
        while (low <= high && found == -1) {
            uint32_t mid = low + ((high - low) >> 1);
            TESBoundObject*& item = static_cast<TESBoundObject**>(array.data)[mid];
            int32_t order = compare(key, item);
            if (order < 0) {
                high = mid - 1;
            } else if (order > 0) {
                low = mid + 1;
            } else {
                found = mid;
            }
        }
    }
    if (found == -1) {
        found = low;
    }
    return found;
}
}   // namespace ns_FindFirstGreaterEqualSorted_TESBoundObject

// @f4 0x140b00000  bscore/bstarrayalg.inl:210
namespace ns_FindFirstGreaterEqualSorted_TESBoundObject_ArrayQuickSortFunctor_bool {
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    uint32_t QSize() const { return size; }
    bool QEmpty() const { return size == 0; }
    const T& operator[](uint32_t auiIndex) const { return static_cast<const T*>(this->data)[auiIndex]; }
};

// The search itself; the caller has already cleared the exact-match flag.
template <class T, class Functor, class Allocator, class Value>
__forceinline unsigned int FindFirstGreaterEqualSortedImpl(const BSTArray<T, Allocator>& arArray, const Value& arValue, const Functor& arFunctor,
                                                           bool& arbFoundExact)
{
    int iFound = -1;
    int iLow = 0;
    if (arArray.QEmpty()) {
        return iLow;
    }
    int iHigh = arArray.QSize() - 1;
    while (iLow <= iHigh && iFound == -1) {
        const int iMid = iLow + ((iHigh - iLow) >> 1);
        if (!arFunctor(arArray[iMid], arValue)) {
            if (arFunctor(arValue, arArray[iMid])) {
                iHigh = iMid - 1;
            } else {
                iFound = iMid;
                arbFoundExact = true;
            }
        } else {
            iLow = iMid + 1;
        }
    }
    if (iFound != -1) {
        return iFound;
    }
    return iLow;
}

// Finds the place of a value in a sorted array: the index of an equal item when there is one, otherwise the index
// of the first greater item.
// src: PC_PDB_2019 0x140b00000
template <class T, class Functor, class Allocator, class Value>
unsigned int FindFirstGreaterEqualSorted(const BSTArray<T, Allocator>& arArray, const Value& arValue, const Functor& arFunctor, bool& arbFoundExact)
{
    arbFoundExact = false;
    return FindFirstGreaterEqualSortedImpl(arArray, arValue, arFunctor, arbFoundExact);
}

class TESBoundObject;
typedef const TESBoundObject* SearchKey;
typedef ArrayQuickSortFunctor<SearchKey> CompareKeys;
template unsigned int FindFirstGreaterEqualSorted<SearchKey, CompareKeys, BSTArrayHeapAllocator, SearchKey>(
    const BSTArray<SearchKey, BSTArrayHeapAllocator>&, const SearchKey&, const CompareKeys&, bool&);
}   // namespace ns_FindFirstGreaterEqualSorted_TESBoundObject_ArrayQuickSortFunctor_bool

// @f4 0x140b000a0  bscore/bstarrayalg.inl:262
namespace ns_FindFirstGreaterEqualSorted_InventoryUserUIInterfaceEntry_ContainerMenuBase {

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    uint32_t QSize() const { return size; }
    bool QEmpty() const { return size == 0; }
    const T& operator[](unsigned int index) const { return static_cast<const T*>(this->data)[index]; }
};

class ContainerMenuBase {
public:
    class ItemSorter {
    public:
        int operator()(const InventoryUserUIInterfaceEntry&, const InventoryUserUIInterfaceEntry&) const;
        unsigned char sortFields[56];
        unsigned int currentTab;
    };
};


// The search itself; the caller has already cleared the exact-match flag.
template <class T, class Functor, class Allocator, class Value>
__forceinline unsigned int FindFirstGreaterEqualSortedImpl(const BSTArray<T, Allocator>& arArray, const Value& arValue, const Functor& arFunctor,
                                                           bool& arbFoundExact)
{
    int iFound = -1;
    int iLow = 0;
    if (arArray.QEmpty()) {
        return iLow;
    }
    int iHigh = arArray.QSize() - 1;
    while (iLow <= iHigh) {
        if (iFound != -1) {
            return iFound;
        }
        const int iMid = iLow + ((iHigh - iLow) >> 1);
        int comparison = arFunctor(arValue, arArray[iMid]);
        if (comparison > 0) {
            iLow = iMid + 1;
        } else if (comparison < 0) {
            iHigh = iMid - 1;
        } else {
            iFound = iMid;
            arbFoundExact = true;
        }
    }
    if (iFound != -1) {
        return iFound;
    }
    return iLow;
}
template <class T, class F, class A, class V> unsigned int FindFirstGreaterEqualSorted(const BSTArray<T,A>&, const V&, const F&);

// src: PC_PDB_2019 0x140b000a0
template <>
unsigned int FindFirstGreaterEqualSorted<InventoryUserUIInterfaceEntry, ContainerMenuBase::ItemSorter, BSTArrayHeapAllocator, InventoryUserUIInterfaceEntry>(
    const BSTArray<InventoryUserUIInterfaceEntry, BSTArrayHeapAllocator>& arr,
    const InventoryUserUIInterfaceEntry& value,
    const ContainerMenuBase::ItemSorter& sorter)
{
    bool foundExact = false;
    return FindFirstGreaterEqualSortedImpl(arr, value, sorter, foundExact);
}
}   // namespace ns_FindFirstGreaterEqualSorted_InventoryUserUIInterfaceEntry_ContainerMenuBase

// @f4 0x140b00150  bscore/bstarrayalg.inl:210
namespace ns_FindFirstGreaterEqualSorted_InventoryUserUIInterfaceEntry_ContainerMenuBase_ItemSorter_bool {

class ContainerMenuBase {
public:
    class ItemSorter {
    public:
        int operator()(const InventoryUserUIInterfaceEntry& arA, const InventoryUserUIInterfaceEntry& arB) const;
    };
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    const T& operator[](uint32_t auiIndex) const {
        return static_cast<const T*>(data)[auiIndex];
    }
};

template <class T, class Functor, class Allocator, class Value>
unsigned int FindFirstGreaterEqualSorted(
    const BSTArray<T, Allocator>& arArray,
    const Value& arValue,
    const Functor& arFunctor,
    bool& arbFoundExact) {
    arbFoundExact = false;
    int iFoundIndex = -1;
    unsigned int uiResult;
    if (arArray.size == 0) {
        uiResult = 0;
    } else {
        int iLow = 0;
        int iHigh = static_cast<int>(arArray.size) - 1;
        while (iLow <= iHigh && iFoundIndex == -1) {
            int iMid = iLow + ((iHigh - iLow) >> 1);
            int iCmp = arFunctor(arValue, arArray[static_cast<uint32_t>(iMid)]);
            if (iCmp > 0) {
                iLow = iMid + 1;
            } else if (iCmp < 0) {
                iHigh = iMid - 1;
            } else {
                iFoundIndex = iMid;
                arbFoundExact = true;
            }
        }
        if (iFoundIndex != -1) {
            uiResult = static_cast<unsigned int>(iFoundIndex);
        } else {
            uiResult = static_cast<unsigned int>(iLow);
        }
    }
    return uiResult;
}

template unsigned int FindFirstGreaterEqualSorted<
    InventoryUserUIInterfaceEntry,
    ContainerMenuBase::ItemSorter,
    BSTArrayHeapAllocator,
    InventoryUserUIInterfaceEntry>(
    const BSTArray<InventoryUserUIInterfaceEntry, BSTArrayHeapAllocator>& arArray,
    const InventoryUserUIInterfaceEntry& arValue,
    const ContainerMenuBase::ItemSorter& arFunctor,
    bool& arbFoundExact);
}   // namespace ns_FindFirstGreaterEqualSorted_InventoryUserUIInterfaceEntry_ContainerMenuBase_ItemSorter_bool

// @f4 0x140b00210  bscore/BSTArray.h:712
namespace ns_BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_36ca881a {
struct Entry {
    uint64_t key;
    uint64_t value;
};

struct Key {
    uint64_t* id;
    uint64_t value;
};

struct CallArgs {
    uint64_t value;
    int* zero;
};

struct EntryArray {
    Entry* data;
    uint64_t capacity;
    uint32_t size;
    Entry* begin() { return size == 0 ? 0 : data; }
    Entry* end() { return size == 0 ? 0 : data + size; }
};

void BGSInventoryItem_ForEachStack_lambda_7bb80f83(Entry* entry, CallArgs* args);

int BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_36ca881a(EntryArray* arr, Key* functor)
{
    Entry* first = arr->begin();
    Entry* last = arr->end();
    for (Entry* e = first; e != last; ++e) {
        if (e->key == *functor->id) {
            int zero = 0;
            CallArgs args;
            args.value = functor->value;
            args.zero = &zero;
            BGSInventoryItem_ForEachStack_lambda_7bb80f83(e, &args);
        }
    }
    return BSContainer::Continue;
}
}   // namespace ns_BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_36ca881a

// @f4 0x140b002a0  shared/misc/BGSInventoryList.h:151
namespace ns_BGSInventoryList_ForEach_lambda_36ca881a {

// BSReadWriteLock::LockRead / UnlockRead
void BSReadWriteLock_LockForRead(BSReadWriteLock* lock) throw();
void BSReadWriteLock_UnlockRead(BSReadWriteLock* lock) throw();

// Visits the array entries whose key matches the request.
bool BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_36ca881a(void* entries, void* request) throw();

struct BSAutoReadLock
{
    explicit BSAutoReadLock(BSReadWriteLock* lock) : lock(lock)
    {
        BSReadWriteLock_LockForRead(lock);
    }
    ~BSAutoReadLock()
    {
        if (lock)
            BSReadWriteLock_UnlockRead(lock);
    }

    BSReadWriteLock* lock;
};

// Owner class unknown: an array of 16-byte entries guarded by a read-write lock.
class BGSInventoryList
{
public:
    void BGSInventoryList_ForEach_lambda_36ca881a(void* request);

    uint8_t unk00[0x58];
    BSTArrayHeapAllocator entries;  // 58
    BSTArrayBase entryCount;        // 68
    void* unk70;                    // 70
    BSReadWriteLock entriesLock;    // 78
};

void BGSInventoryList::BGSInventoryList_ForEach_lambda_36ca881a(void* arFunctor)
{
    BSAutoReadLock guard(&entriesLock);
    BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_36ca881a(&entries, arFunctor);
}
}   // namespace ns_BGSInventoryList_ForEach_lambda_36ca881a

// @f4 0x140b00320  bscore/BSTArray.h:712
namespace ns_BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_6c362d60 {
// A 16-byte element; its fields are not used by this function.
struct Entry {
    uint64_t field_00;
    uint64_t field_08;
};

// The engine array as the shared header lays it out: allocator (data, capacity), then the count.
struct EntryArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    Entry* begin() const { return base.size == 0 ? 0 : static_cast<Entry*>(allocator.data); }
    Entry* end() const { return base.size == 0 ? 0 : static_cast<Entry*>(allocator.data) + base.size; }
};

uint32_t BarterMenu_lambda_6c362d60_operator_call(void* context, Entry* entry);

// Calls the check for each entry in order and stops at the first result other than 1.
uint32_t BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_6c362d60(EntryArray* entries, void* functor)
{
    uint32_t result = 1;
    for (Entry& entry : *entries) {
        result = BarterMenu_lambda_6c362d60_operator_call(functor, &entry);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace ns_BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_6c362d60

// @f4 0x140b00390  shared/misc/BGSInventoryList.h:151
namespace ns_BGSInventoryList_ForEach_lambda_6c362d60 {
void BSReadWriteLock_LockForRead(ReadWriteLock* lock) throw();  // lock for reading
void BSReadWriteLock_UnlockRead(ReadWriteLock* lock);          // unlock after reading

// Holds a read lock for the lifetime of the scope.
struct ReadLockGuard {
    explicit ReadLockGuard(ReadWriteLock* lock) : lock(lock) { BSReadWriteLock_LockForRead(lock); }
    ~ReadLockGuard() { if (lock) BSReadWriteLock_UnlockRead(lock); }
    ReadWriteLock* lock;
};

struct BGSInventoryList {
    char pad00[0x58];
    char items[0x20];             // 58
    ReadWriteLock lock;  // 78

    void BGSInventoryList_ForEach_lambda_6c362d60(void* argument);
};
// Work on the items with `argument`.
void BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_6c362d60(void* items, void* argument) throw();

// Run BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_6c362d60 on the items under the read lock.
void BGSInventoryList::BGSInventoryList_ForEach_lambda_6c362d60(void* arFunctor)
{
    ReadLockGuard guard(&lock);
    BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_6c362d60(items, arFunctor);
}
}   // namespace ns_BGSInventoryList_ForEach_lambda_6c362d60

// @f4 0x140b00420  bscore/BSTArray.h:712
namespace ns_BSTArray_ForEach_lambda_f3ce9742 {
struct Context;
uint32_t BarterMenu_lambda_f3ce9742_operator_call(Context* context, uint16_t value);

struct IdSmallArray {
    uint16_t* GetData() { return (flags & 0x80000000) ? reinterpret_cast<uint16_t*>(&heapData) : heapData; }
    uint16_t* begin() { return size == 0 ? 0 : GetData(); }
    uint16_t* end() { return size ? GetData() + size : 0; }

    uint32_t BSTArray_ForEach_lambda_f3ce9742(Context* context);

    uint32_t flags;
    uint32_t unk04;
    uint16_t* heapData;
    uint32_t size;
};

// Visits each id until the callback stops (returns != 1).
uint32_t IdSmallArray::BSTArray_ForEach_lambda_f3ce9742(Context* functor) {
    uint32_t result = 1;
    for (uint16_t* it = begin(), *last = end(); it != last; ++it) {
        result = BarterMenu_lambda_f3ce9742_operator_call(functor, *it);
        if (result != 1) {
            break;
        }
    }
    return result;
}
}   // namespace ns_BSTArray_ForEach_lambda_f3ce9742

// @f4 0x140b004b0  shared/formcomponents/TESContainer.h:183
namespace ns_TESContainer_ForEachContainerObject_lambda_3f65c370 {
struct Stack {
    uint8_t field_00[0x20];
    uint32_t limit;
};

class TESBoundObject;
struct BGSInventoryItem {
    TESBoundObject* pObject;
    Stack* spStackData;
};

struct ContainerObject {
    uint32_t i_count;
    uint32_t field_04;
    TESBoundObject* pObj;
};

struct TESContainer {
    uint64_t field_00;
    ContainerObject** pContainerObjectsA;
    uint32_t uiNumContainerObjects;
};

struct Holder {
    BGSInventoryItem* target;
    void* owner;
};

uint32_t BarterMenu_lambda_6c362d60_operator_call(void* owner, BGSInventoryItem* target);

// Applies one record to the holder's target; a missing record succeeds.
inline uint32_t ApplyRecord(ContainerObject* record, Holder* holder)
{
    uint32_t result = 1;
    if (record) {
        BGSInventoryItem* target = holder->target;
        uint32_t count = record->i_count;
        target->pObject = record->pObj;
        if (target->spStackData)
            target->spStackData->limit = count < 1 ? 1 : count;
        result = BarterMenu_lambda_6c362d60_operator_call(holder->owner, holder->target);
    }
    return result;
}
// Applies each record in the list to the holder's target until one step returns something other than 1.
uint32_t TESContainer_ForEachContainerObject_lambda_3f65c370(TESContainer* list, Holder* arFunc)
{
    uint32_t result = 1;
    for (uint32_t index = 0; index < list->uiNumContainerObjects; ++index) {
        result = ApplyRecord(list->pContainerObjectsA[index], arFunc);
        if (result != 1)
            index = list->uiNumContainerObjects;
    }
    return result;
}
}   // namespace ns_TESContainer_ForEachContainerObject_lambda_3f65c370

// @f4 0x140b00540  shared/formcomponents/TESContainer.h:183
namespace ns_TESContainer_ForEachContainerObject_lambda_a97532ab {
// addr: 0x140b00540
// src: PC_PDB_2019 0x140b00540


struct ContainerObject // src: PDB 1.10.155
{
    int i_count; // offset 0
    TESForm* pObj; // offset 8
};


// src: PDB 1.10.155
struct __declspec(align(8)) TESContainer : BaseFormComponent
{
    ContainerObject** pContainerObjectsA; // offset 8
    unsigned int uiNumContainerObjects;   // offset 16
};

struct Stack // src: reasoned
{
    char pad0[0x20];
    int uiCount; // offset 0x20
};

struct BGSInventoryItem_spStackData // src: reasoned
{
    Stack* pPtr; // offset 0
};

struct BGSInventoryItem // src: reasoned
{
    TESForm* pObject; // offset 0
    BGSInventoryItem_spStackData spStackData; // offset 8
};

struct lambda_7bb80f830995a191718a57c8c07a0914 // src: reasoned
{
    int* capsOwedByPlayer;          // offset 0
    unsigned int* uichestStackIndex; // offset 8
};

struct lambda_36ca881afbe60a2fe53670be2381a9e5 // src: reasoned
{
    const TESForm** pgoldForm; // offset 0
    int* capsOwedByPlayer;     // offset 8
};

struct lambda_a97532ab9ae53235810faa72e3a89dde // src: reasoned
{
    BGSInventoryItem* ritem; // offset 0
    const lambda_36ca881afbe60a2fe53670be2381a9e5* arFunctor; // offset 8
};

void BGSInventoryItem_ForEachStack_lambda_7bb80f83(BGSInventoryItem* item, lambda_7bb80f830995a191718a57c8c07a0914* functor) throw(); // src: reasoned

// src: PC_PDB_2019 0x140b00540
int TESContainer_ForEachContainerObject_lambda_a97532ab(TESContainer* thisPtr, const lambda_a97532ab9ae53235810faa72e3a89dde* arFunc)
{
    for (unsigned int i = 0; i < thisPtr->uiNumContainerObjects; ++i)
    {
        ContainerObject* containerObj = thisPtr->pContainerObjectsA[i];
        if (containerObj != nullptr)
        {
            unsigned int i_count = (unsigned int)containerObj->i_count;
            BGSInventoryItem* ritem = arFunc->ritem;
            ritem->pObject = containerObj->pObj;
            Stack* pPtr = ritem->spStackData.pPtr;
            if (pPtr != nullptr)
            {
                if (i_count < 1u)
                    i_count = 1u;
                pPtr->uiCount = (int)i_count;
            }
            const lambda_36ca881afbe60a2fe53670be2381a9e5* arFunctor = arFunc->arFunctor;
            if (arFunc->ritem->pObject == *arFunctor->pgoldForm)
            {
                int stackIndex = 0;
                lambda_7bb80f830995a191718a57c8c07a0914 arFunctor_local;
                arFunctor_local.capsOwedByPlayer = arFunctor->capsOwedByPlayer;
                arFunctor_local.uichestStackIndex = (unsigned int*)&stackIndex;
                BGSInventoryItem_ForEachStack_lambda_7bb80f83(arFunc->ritem, &arFunctor_local);
            }
        }
    }
    return BSContainer::Continue;
}
}   // namespace ns_TESContainer_ForEachContainerObject_lambda_a97532ab

// @f4 0x140b006a0  game/interface/InventoryUserUIInterface.h:199
namespace ns_InventoryUserUIInterface_ForEachEntry_lambda_86793691 {
struct Entry32 {
    uint8_t data[0x20];
};

struct InventoryUserUIInterface {
    uint8_t field_0[0x60];
    Entry32* StackedEntriesA_pBuffer;
    uint8_t field_68[0x8];
    uint32_t StackedEntriesA_iSize;
    uint8_t pad_74[0x4];
    bool bEntriesInvalid;
    void ForEachEntry(void* context);
};

int BarterMenu_lambda_86793691_operator_call(void* context, Entry32* entry);

void InventoryUserUIInterface::ForEachEntry(void* arForEachFunc)
{
    Entry32* end = 0;
    Entry32* begin = 0;
    if (StackedEntriesA_iSize != 0) {
        begin = StackedEntriesA_pBuffer;
        end = begin + StackedEntriesA_iSize;
    }
    for (Entry32* it = begin; it != end; ++it) {
        if (bEntriesInvalid)
            break;
        if (BarterMenu_lambda_86793691_operator_call(arForEachFunc, it) == 0)
            break;
    }
}
}   // namespace ns_InventoryUserUIInterface_ForEachEntry_lambda_86793691

// @f4 0x140b00710  game/interface/InventoryUserUIInterface.h:199
namespace ns_InventoryUserUIInterface_ForEachEntry_lambda_b0379038 {
struct Entry32 {
    uint8_t data[0x20];
};

struct InventoryUserUIInterface {
    uint8_t field_0[0x60];
    Entry32* StackedEntriesA_pBuffer;
    uint8_t field_68[0x8];
    uint32_t StackedEntriesA_iSize;
    uint8_t pad_74[0x4];
    bool bEntriesInvalid;
    void ForEachEntry(void* context);
};

int BarterMenu_lambda_b0379038_operator_call(void* context, Entry32* entry);

void InventoryUserUIInterface::ForEachEntry(void* arForEachFunc)
{
    Entry32* end = 0;
    Entry32* begin = 0;
    if (StackedEntriesA_iSize != 0) {
        begin = StackedEntriesA_pBuffer;
        end = begin + StackedEntriesA_iSize;
    }
    for (Entry32* it = begin; it != end; ++it) {
        if (bEntriesInvalid)
            break;
        if (BarterMenu_lambda_b0379038_operator_call(arForEachFunc, it) == 0)
            break;
    }
}
}   // namespace ns_InventoryUserUIInterface_ForEachEntry_lambda_b0379038

// @f4 0x140b00780  game/interface/InventoryUserUIInterface.h:199
namespace ns_InventoryUserUIInterface_ForEachEntry_lambda_e3a3b7fb {
struct Entry32 {
    uint8_t data[0x20];
};

struct InventoryUserUIInterface {
    uint8_t field_0[0x60];
    Entry32* StackedEntriesA_pBuffer;
    uint8_t field_68[0x8];
    uint32_t StackedEntriesA_iSize;
    uint8_t pad_74[0x4];
    bool bEntriesInvalid;
    void ForEachEntry(void* context);
};

int BarterMenu_lambda_e3a3b7fb_operator_call(void* context, Entry32* entry);

void InventoryUserUIInterface::ForEachEntry(void* arForEachFunc)
{
    Entry32* end = 0;
    Entry32* begin = 0;
    if (StackedEntriesA_iSize != 0) {
        begin = StackedEntriesA_pBuffer;
        end = begin + StackedEntriesA_iSize;
    }
    for (Entry32* it = begin; it != end; ++it) {
        if (bEntriesInvalid)
            break;
        if (BarterMenu_lambda_e3a3b7fb_operator_call(arForEachFunc, it) == 0)
            break;
    }
}
}   // namespace ns_InventoryUserUIInterface_ForEachEntry_lambda_e3a3b7fb

// @f4 0x140b007f0  game/interface/InventoryUserUIInterface.h:95
namespace ns_InventoryUserUIInterfaceEntry_ForEachEntryStack_lambda_14de808a {


// Captures handed to the visitor by reference.  src: reasoned name
struct VisitPack {
    Form* form;
    uint32_t* first;
    uint32_t* second;
    void* context;
};

extern void* BSTSingletonSDMBase_pinstanceS_BGSInventoryInterface;
Handler* BGSInventoryInterface_RequestInventoryItem(void* registry, Form* form);
void BGSInventoryItem_ForEachStack_lambda_6847ba7c(Handler* handler, VisitPack* pack);

// Looks up the form's handler and visits it with two zeroed counters.
void InventoryUserUIInterfaceEntry_ForEachEntryStack_lambda_14de808a(Form* form_, void* arFunctor)
{
    Form* form = form_;
    Handler* handler = BGSInventoryInterface_RequestInventoryItem(BSTSingletonSDMBase_pinstanceS_BGSInventoryInterface, form);
    if (handler) {
        uint32_t first = 0;
        uint32_t uiitemStackID = 0;
        VisitPack pack = { form, &first, &uiitemStackID, arFunctor };
        BGSInventoryItem_ForEachStack_lambda_6847ba7c(handler, &pack);
    }
}
}   // namespace ns_InventoryUserUIInterfaceEntry_ForEachEntryStack_lambda_14de808a

// @f4 0x140b00860  game/interface/InventoryUserUIInterface.h:95
namespace ns_InventoryUserUIInterfaceEntry_ForEachEntryStack_lambda_45145524 {
class TESBoundObject;
class BGSInventoryItem {
public:
    struct Stack {
        uint8_t pad00[0x10];
        Stack* next;
    };
    TESBoundObject* object;
    Stack* stack;
};

class BGSInventoryInterface {
public:
    const BGSInventoryItem* RequestInventoryItem(const uint32_t& handleID) const;
};

extern "C" BGSInventoryInterface* BSTSingletonSDMBase_pinstanceS_BGSInventoryInterface;

struct SmallU16Arr {
    uint32_t capacity; // bit 31 = inline
    uint32_t pad04;
    union {
        uint16_t* ptr;
        uint16_t inlineData[4];
    };
    uint32_t size;

    const uint16_t* data() const {
        return (capacity & 0x80000000u) ? inlineData : ptr;
    }
};

struct InventoryUserUIInterfaceEntry {
    uint32_t hInvHandle;
    uint32_t pad04;
    SmallU16Arr usStackIndexA;
};

struct SearchFunctor {
    uint32_t* targetIdx;
    bool* found;
};

extern "C" void InventoryUserUIInterfaceEntry_ForEachEntryStack_lambda_45145524(const InventoryUserUIInterfaceEntry* entry, SearchFunctor* arFunctor) {
    const BGSInventoryItem* item = BSTSingletonSDMBase_pinstanceS_BGSInventoryInterface->RequestInventoryItem(entry->hInvHandle);
    if (!item) {
        return;
    }
    BGSInventoryItem::Stack* stack = item->stack;
    uint32_t arrIdx = 0;
    uint32_t stackIdx = 0;
    uint32_t cont;
    do {
        if (!stack) {
            break;
        }
        cont = 1;
        if (entry->usStackIndexA.data()[arrIdx] == stackIdx) {
            if (stackIdx == *arFunctor->targetIdx) {
                *arFunctor->found = true;
            }
            cont = (*arFunctor->found == false) ? 1 : 0;
            ++arrIdx;
            if (cont == 1 && arrIdx == entry->usStackIndexA.size) {
                cont = 0;
            }
        }
        stack = stack->next;
        ++stackIdx;
    } while (cont == 1);
}
}   // namespace ns_InventoryUserUIInterfaceEntry_ForEachEntryStack_lambda_45145524

// @f4 0x140b00900  game/interface/InventoryUserUIInterface.h:95
namespace ns_InventoryUserUIInterfaceEntry_ForEachEntryStack_lambda_5ead4c7d {


// Captures handed to the visitor by reference.  src: reasoned name
struct VisitPack {
    Form* form;
    uint32_t* first;
    uint32_t* second;
    void* context;
};

extern void* BSTSingletonSDMBase_pinstanceS_BGSInventoryInterface;
Handler* BGSInventoryInterface_RequestInventoryItem(void* registry, Form* form);
void BGSInventoryItem_ForEachStack_lambda_398977dd(Handler* handler, VisitPack* pack);

// Looks up the form's handler and visits it with two zeroed counters.
void InventoryUserUIInterfaceEntry_ForEachEntryStack_lambda_5ead4c7d(Form* form_, void* arFunctor)
{
    Form* form = form_;
    Handler* handler = BGSInventoryInterface_RequestInventoryItem(BSTSingletonSDMBase_pinstanceS_BGSInventoryInterface, form);
    if (handler) {
        uint32_t first = 0;
        uint32_t uiitemStackID = 0;
        VisitPack pack = { form, &first, &uiitemStackID, arFunctor };
        BGSInventoryItem_ForEachStack_lambda_398977dd(handler, &pack);
    }
}
}   // namespace ns_InventoryUserUIInterfaceEntry_ForEachEntryStack_lambda_5ead4c7d

// @f4 0x140b00970  game/interface/InventoryUserUIInterface.h:95
namespace ns_InventoryUserUIInterfaceEntry_ForEachEntryStack_lambda_90691672 {


// Captures handed to the visitor by reference.  src: reasoned name
struct VisitPack {
    Form* form;
    uint32_t* first;
    uint32_t* second;
    void* context;
};

extern void* BSTSingletonSDMBase_pinstanceS_BGSInventoryInterface;
Handler* BGSInventoryInterface_RequestInventoryItem(void* registry, Form* form);
void BGSInventoryItem_ForEachStack_lambda_347f0a91(Handler* handler, VisitPack* pack);

// Looks up the form's handler and visits it with two zeroed counters.
void InventoryUserUIInterfaceEntry_ForEachEntryStack_lambda_90691672(Form* form_, void* arFunctor)
{
    Form* form = form_;
    Handler* handler = BGSInventoryInterface_RequestInventoryItem(BSTSingletonSDMBase_pinstanceS_BGSInventoryInterface, form);
    if (handler) {
        uint32_t first = 0;
        uint32_t uiitemStackID = 0;
        VisitPack pack = { form, &first, &uiitemStackID, arFunctor };
        BGSInventoryItem_ForEachStack_lambda_347f0a91(handler, &pack);
    }
}
}   // namespace ns_InventoryUserUIInterfaceEntry_ForEachEntryStack_lambda_90691672

// @f4 0x140b009e0  game/interface/InventoryUserUIInterface.h:95
namespace ns_InventoryUserUIInterfaceEntry_ForEachEntryStack_lambda_e5130195 {


// Captures handed to the visitor by reference.  src: reasoned name
struct VisitPack {
    Form* form;
    uint32_t* first;
    uint32_t* second;
    void* context;
};

extern void* BSTSingletonSDMBase_pinstanceS_BGSInventoryInterface;
Handler* BGSInventoryInterface_RequestInventoryItem(void* registry, Form* form);
void BGSInventoryItem_ForEachStack_lambda_3ca9dff3(Handler* handler, VisitPack* pack);

// Looks up the form's handler and visits it with two zeroed counters.
void InventoryUserUIInterfaceEntry_ForEachEntryStack_lambda_e5130195(Form* form_, void* arFunctor)
{
    Form* form = form_;
    Handler* handler = BGSInventoryInterface_RequestInventoryItem(BSTSingletonSDMBase_pinstanceS_BGSInventoryInterface, form);
    if (handler) {
        uint32_t first = 0;
        uint32_t uiitemStackID = 0;
        VisitPack pack = { form, &first, &uiitemStackID, arFunctor };
        BGSInventoryItem_ForEachStack_lambda_3ca9dff3(handler, &pack);
    }
}
}   // namespace ns_InventoryUserUIInterfaceEntry_ForEachEntryStack_lambda_e5130195

// @f4 0x140b00a50  bscore/BSTScatterTable.h:1505
namespace ns_BSTScatterTableBase_ForEachImpl_lambda_0fc6f497 {
// The game's heap.  src: modding community (Buffout 4 PDB)
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
    void Deallocate(void* memory, bool aligned);
};

// The MemoryManager singleton.  src: reasoned
extern MemoryManager MemoryManager_Instance_cbuffer;
// Its init state (2 when ready).  src: reasoned
extern uint32_t MemoryManager_Instance_uiinitFence;

inline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager::MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Instance_cbuffer;
}

namespace BSContainer {
// What a functor tells a walk over a container.  src: modding community (Buffout 4 PDB, name); values src: reasoned
enum ForEachResult {
    kStop,
    kContinue
};

// A functor that deletes every item of an array of pointers.  src: modding community (Buffout 4 PDB)
template <class T>
struct ArrayElementDeleter {
    ForEachResult operator()(T*& item) const
    {
        delete item;
        return kContinue;
    }
};
}


namespace InventoryInterface {
// A handle to an inventory entry.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct Handle {
    uint32_t id;
};
}

// The barter menu.  src: RTTI
class BarterMenu {
public:
    // The barter data of one item.  src: modding community (Buffout 4 PDB, name)
    struct ItemBarterData;

    // BarterMenu::UpdateBarterPropertiesOnList  // src: modding community (Buffout 4 PDB)
    void UpdateBarterPropertiesOnList(InventoryInterface::Handle& handle, ItemBarterData* data);
};

// A hash table: inventory handles to barter data.  src: modding community (Buffout 4 PDB, name); layout src: reasoned (capacity at +4,
// entries at +0x20; an empty entry has no next)
class BarterTable {
public:
    struct Entry {
        InventoryInterface::Handle key;
        BarterMenu::ItemBarterData* value;
        Entry* next;
    };

    // BSTScatterTableBase<...>::ForEachImpl<_lambda_0fc6f4971e05f4be3433330158b03990_>  // src: modding community (Buffout 4 PDB)
    template <class F>
    void BSTScatterTableBase_ForEachImpl_lambda_0fc6f497(F& functor);

    uint32_t pad00;
    uint32_t capacity;
    uint8_t pad08[0x18];
    Entry* entries;
};

// _lambda_0fc6f4971e05f4be3433330158b03990_: updates the barter properties of each item (its type has no name in C++).
struct UpdateItems0fc6f497 {
    BSContainer::ForEachResult operator()(InventoryInterface::Handle& handle, BarterMenu::ItemBarterData*& data)
    {
        menu->UpdateBarterPropertiesOnList(handle, data);
        return BSContainer::kContinue;
    }

    BarterMenu* menu;
};

// Calls the functor on each used entry until it says to stop.
template <>
void BarterTable::BSTScatterTableBase_ForEachImpl_lambda_0fc6f497<UpdateItems0fc6f497>(UpdateItems0fc6f497& functor)
{
    Entry* entry = 0;
    Entry* last = 0;
    if (entries) {
        last = entries + capacity;
        entry = entries;
        bool found = false;
        while (!found && entry < last) {
            if (entry->next) {
                found = true;
            } else {
                ++entry;
            }
        }
    }
    Entry* stop = entries ? entries + capacity : 0;
    BSContainer::ForEachResult result = BSContainer::kContinue;
    while (entry != stop && result == BSContainer::kContinue) {
        result = functor(entry->key, entry->value);
        do {
            ++entry;
        } while (entry < last && !entry->next);
    }
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_lambda_0fc6f497

// @f4 0x140b00af0  bscore/BSTScatterTable.h:1505
namespace ns_BSTScatterTableBase_ForEachImpl_lambda_4dacbd48 {
// The game's heap.  src: modding community (Buffout 4 PDB)
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
    void Deallocate(void* memory, bool aligned);
};

// The MemoryManager singleton.  src: reasoned
extern MemoryManager MemoryManager_Instance_cbuffer;
// Its init state (2 when ready).  src: reasoned
extern uint32_t MemoryManager_Instance_uiinitFence;

inline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager::MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Instance_cbuffer;
}

namespace BSContainer {
// What a functor tells a walk over a container.  src: modding community (Buffout 4 PDB, name); values src: reasoned
enum ForEachResult {
    kStop,
    kContinue
};

// A functor that deletes every item of an array of pointers.  src: modding community (Buffout 4 PDB)
template <class T>
struct ArrayElementDeleter {
    ForEachResult operator()(T*& item) const
    {
        delete item;
        return kContinue;
    }
};
}


// A hash table: ids to counts.  src: modding community (Buffout 4 PDB, name); layout src: reasoned (capacity at +4,
// entries at +0x20; an empty entry has no next)
class IntTable {
public:
    struct Entry {
        uint32_t key;
        int32_t value;
        Entry* next;
    };

    // BSTScatterTableBase<...>::ForEachImpl<_lambda_4dacbd488d03addc31733c2f876cb7be_>  // src: modding community (Buffout 4 PDB)
    template <class F>
    void BSTScatterTableBase_ForEachImpl_lambda_4dacbd48(F& functor);

    uint32_t pad00;
    uint32_t capacity;
    uint8_t pad08[0x18];
    Entry* entries;
};

// _lambda_4dacbd488d03addc31733c2f876cb7be_: the work done on each entry (its type has no name in C++).
struct Work4dacbd48 {
    // _lambda_4dacbd488d03addc31733c2f876cb7be_::operator()  // src: modding community (Buffout 4 PDB)
    BSContainer::ForEachResult BarterMenu_lambda_4dacbd48_operator_call(uint32_t key, int32_t value);

    BSContainer::ForEachResult operator()(uint32_t& key, int32_t& value) { return BarterMenu_lambda_4dacbd48_operator_call(key, value); }
};

// Calls the functor on each used entry until it says to stop.
template <>
void IntTable::BSTScatterTableBase_ForEachImpl_lambda_4dacbd48<Work4dacbd48>(Work4dacbd48& functor)
{
    Entry* entry = 0;
    Entry* last = 0;
    if (entries) {
        last = entries + capacity;
        entry = entries;
        bool found = false;
        while (!found && entry < last) {
            if (entry->next) {
                found = true;
            } else {
                ++entry;
            }
        }
    }
    Entry* stop = entries ? entries + capacity : 0;
    BSContainer::ForEachResult result = BSContainer::kContinue;
    while (entry != stop && result == BSContainer::kContinue) {
        result = functor(entry->key, entry->value);
        do {
            ++entry;
        } while (entry < last && !entry->next);
    }
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_lambda_4dacbd48

// @f4 0x140b00b90  bscore/BSTScatterTable.h:1505
namespace ns_BSTScatterTableBase_ForEachImpl_lambda_4dffb70b {
// The game's heap.  src: modding community (Buffout 4 PDB)
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
    void Deallocate(void* memory, bool aligned);
};

// The MemoryManager singleton.  src: reasoned
extern MemoryManager MemoryManager_Instance_cbuffer;
// Its init state (2 when ready).  src: reasoned
extern uint32_t MemoryManager_Instance_uiinitFence;

inline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager::MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Instance_cbuffer;
}

namespace BSContainer {
// What a functor tells a walk over a container.  src: modding community (Buffout 4 PDB, name); values src: reasoned
enum ForEachResult {
    kStop,
    kContinue
};

// A functor that deletes every item of an array of pointers.  src: modding community (Buffout 4 PDB)
template <class T>
struct ArrayElementDeleter {
    ForEachResult operator()(T*& item) const
    {
        delete item;
        return kContinue;
    }
};
}


namespace InventoryInterface {
// A handle to an inventory entry.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct Handle {
    uint32_t id;
};
}

// The barter menu.  src: RTTI
class BarterMenu {
public:
    // The barter data of one item.  src: modding community (Buffout 4 PDB, name)
    struct ItemBarterData;

    // BarterMenu::UpdateBarterPropertiesOnList  // src: modding community (Buffout 4 PDB)
    void UpdateBarterPropertiesOnList(InventoryInterface::Handle& handle, ItemBarterData* data);
};

// A hash table: inventory handles to barter data.  src: modding community (Buffout 4 PDB, name); layout src: reasoned (capacity at +4,
// entries at +0x20; an empty entry has no next)
class BarterTable {
public:
    struct Entry {
        InventoryInterface::Handle key;
        BarterMenu::ItemBarterData* value;
        Entry* next;
    };

    // BSTScatterTableBase<...>::ForEachImpl<_lambda_4dffb70ba3d9795d4189499512bd5bd7_>  // src: modding community (Buffout 4 PDB)
    template <class F>
    void BSTScatterTableBase_ForEachImpl_lambda_4dffb70b(F& functor);

    uint32_t pad00;
    uint32_t capacity;
    uint8_t pad08[0x18];
    Entry* entries;
};

// _lambda_4dffb70ba3d9795d4189499512bd5bd7_: updates the barter properties of each item (its type has no name in C++).
struct UpdateItems4dffb70b {
    BSContainer::ForEachResult operator()(InventoryInterface::Handle& handle, BarterMenu::ItemBarterData*& data)
    {
        menu->UpdateBarterPropertiesOnList(handle, data);
        return BSContainer::kContinue;
    }

    BarterMenu* menu;
};

// Calls the functor on each used entry until it says to stop.
template <>
void BarterTable::BSTScatterTableBase_ForEachImpl_lambda_4dffb70b<UpdateItems4dffb70b>(UpdateItems4dffb70b& functor)
{
    Entry* entry = 0;
    Entry* last = 0;
    if (entries) {
        last = entries + capacity;
        entry = entries;
        bool found = false;
        while (!found && entry < last) {
            if (entry->next) {
                found = true;
            } else {
                ++entry;
            }
        }
    }
    Entry* stop = entries ? entries + capacity : 0;
    BSContainer::ForEachResult result = BSContainer::kContinue;
    while (entry != stop && result == BSContainer::kContinue) {
        result = functor(entry->key, entry->value);
        do {
            ++entry;
        } while (entry < last && !entry->next);
    }
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_lambda_4dffb70b

// @f4 0x140b00c30  bscore/BSTScatterTable.h:1505
namespace ns_BSTScatterTableBase_ForEachImpl_lambda_60dcea44 {
// BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<16> > and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_16_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// The allocator of a BSTSmallArray with room for 16 bytes in place; bit 31 of the capacity says the items are local.
// src: RTTI (BSTSmallArrayHeapAllocator<16>)
struct Unknown_Allocator {
    uint32_t capacity;
    union {
        void* heap;
        uint32_t local[4];
    };
};

// A BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<16> >, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    Unknown_Allocator* allocator;
};

// A BSTSmallArray<unsigned int, 4>.
struct RemoveItemData {
    uint32_t* Data()
    {
        if (allocator.capacity & 0x80000000) {
            return allocator.local;
        }
        return static_cast<uint32_t*>(allocator.heap);
    }

    void Add(uint32_t item)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_16_vftable;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity & 0x7fffffff, sizeof(uint32_t));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != 0xffffffff) {
            new (&Data()[index]) uint32_t(item);
        }
    }

    Unknown_Allocator allocator;
    BSTArrayBase base;
};

// The lambda's capture: the array, by reference.
struct Unknown_Lambda {
    RemoveItemData* keys;
};

// One entry of a BSTHashMap<unsigned int, int>; a free entry has no next pointer.  src: PC_PDB_2019 (BSTScatterTableEntry)
struct Unknown_Entry {
    uint32_t key;
    int32_t value;
    Unknown_Entry* next;
};

// A position in the map: the entry and the end of the table.
struct Unknown_Iterator {
    Unknown_Iterator(Unknown_Entry* entry, Unknown_Entry* last) : entry(entry), last(last) {}

    bool SkipEntry() const { return entry < last && !entry->next; }

    Unknown_Iterator& operator++()
    {
        do {
            ++entry;
        } while (entry < last && !entry->next);
        return *this;
    }
    bool operator!=(Unknown_Entry* other) const { return entry != other; }

    Unknown_Entry* entry;
    Unknown_Entry* last;
};

// A BSTHashMap<unsigned int, int>.  src: PC_PDB_2019 (BSTScatterTableBase)
class Unknown {
public:
    Unknown_Iterator begin() const
    {
        Unknown_Iterator it(nullptr, nullptr);
        if (table) {
            it.entry = table;
            it.last = table + capacity;
            while (it.SkipEntry()) {
                ++it.entry;
            }
        }
        return it;
    }
    Unknown_Entry* end() const
    {
        Unknown_Entry* last;
        if (table) {
            last = table + capacity;
        } else {
            last = nullptr;
        }
        return last;
    }

    void BSTScatterTableBase_ForEachImpl_lambda_60dcea44(const Unknown_Lambda& aFunctor) const;

    uint32_t traits;
    uint32_t capacity;
    uint32_t free;
    uint32_t lastFree;
    Unknown_Entry* sentinel;
    uint64_t allocator;
    Unknown_Entry* table;
};

// Calls the functor on every entry of the map: each key goes to the end of the array.  src: PC_PDB_2019 0x140b00c30
void Unknown::BSTScatterTableBase_ForEachImpl_lambda_60dcea44(const Unknown_Lambda& aFunctor) const
{
    Unknown_Iterator it = begin();
    Unknown_Entry* last = end();
    for (; it != last; ++it) {
        aFunctor.keys->Add(it.entry->key);
    }
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_lambda_60dcea44

// @f4 0x140b00d40  bscore/BSTScatterTable.h:1505
namespace ns_BSTScatterTableBase_ForEachImpl_lambda_87787bd6 {
struct Entry {
    void* key;
    void* value;
    Entry* next;
};

static bool IsEmpty(const Entry* current, const Entry* limit) { return current < limit && !current->next; }

struct Iterator {
    Entry* current;
    Entry* limit;

    void Skip()
    {
        while (IsEmpty(current, limit))
            current++;
    }
};

struct Table {
    uint32_t field_00;
    uint32_t count;
    uint8_t pad[0x18];
    Entry* entries;

    Iterator begin()
    {
        Iterator it = { 0, 0 };
        if (entries) {
            it.current = entries;
            it.limit = entries + count;
            it.Skip();
        }
        return it;
    }

    Entry* end()
    {
        if (entries)
            return entries + count;
        return 0;
    }
};

extern int BarterMenu_lambda_87787bd6_operator_call(void* visitor, Entry* entry, void* value);

// Calls a visitor on each used entry of a hash table until it returns something other than 1.
void BSTScatterTableBase_ForEachImpl_lambda_87787bd6(Table* table, void* aFunctor)
{
    Iterator it = table->begin();
    Entry* end = table->end();
    int result = 1;
    while (it.current != end && result == 1) {
        result = BarterMenu_lambda_87787bd6_operator_call(aFunctor, it.current, it.current->value);
        do {
            it.current++;
        } while (it.current < it.limit && !it.current->next);
    }
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_lambda_87787bd6

// @f4 0x140b00de0  bscore/BSTScatterTable.h:1505
namespace ns_BSTScatterTableBase_ForEachImpl_lambda_a1604763 {
extern "C" uint32_t BarterMenu_lambda_a1604763_operator_call(void* visitor, uint32_t k0, uint32_t k1);
struct Entry {
    uint32_t k0;
    uint32_t k1;
    Entry* next;
};

struct Iter {
    Entry* cur;
    Entry* end;

    Iter(Entry* entries, uint32_t cap) : cur(0), end(0) {
        if (entries) {
            cur = entries;
            end = entries + cap;
            bool go = true;
            while (go) {
                if (cur >= end || cur->next) {
                    go = false;
                } else {
                    ++cur;
                }
            }
        }
    }

    void Advance() {
        do {
            ++cur;
        } while (cur < end && !cur->next);
    }
};

struct Table {
    uint32_t pad0;
    uint32_t cap;
    uint8_t pad1[0x18];
    Entry* entries;

    Iter Begin() const {
        return Iter(entries, cap);
    }

    Entry* End() const {
        return entries ? entries + cap : 0;
    }
};

// Iterates occupied hash-table entries and invokes the entry callback.
// src: PC_PDB_2019 0x140b00de0
void TraverseEntries(Table* table, void* aFunctor) {
    Iter it = table->Begin();
    Entry* end = table->End();
    uint32_t cont = 1;
    while (it.cur != end && cont == 1) {
        cont = BarterMenu_lambda_a1604763_operator_call(aFunctor, it.cur->k0, it.cur->k1);
        it.Advance();
    }
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_lambda_a1604763

// @f4 0x140b00e80  bscore/BSTScatterTable.h:1505
namespace ns_BSTScatterTableBase_ForEachImpl_lambda_c3341f27 {
// addr: 0x140b00e80
// src: PC_PDB_2019 0x140b00e80
// src: public symbol name, PC_PDB_2019 0x140b00e80

struct Entry
{   static bool IsSlotUnused(const Entry* apEntry, const Entry* apEnd) { return apEntry < apEnd && apEntry->next == 0; }
    uint32_t key;
    int32_t value;
    Entry* next;
};

struct Table
{
    uint8_t pad00[4];
    uint32_t count;
    uint8_t pad08[0x18];
    Entry* pTable;
};

struct Functor
{
    int32_t* total;
};

void BSTScatterTableBase_ForEachImpl_lambda_c3341f27(const Table* self, const Functor* aFunctor)
{
    Entry* cur = 0;
    Entry* last = 0;
    if (self->pTable) {
        cur = self->pTable;
        last = self->pTable + self->count;
        while (Entry::IsSlotUnused(cur, last)) {
            ++cur;
        }
    }
    Entry* end = 0;
    if (self->pTable) {
        end = self->pTable + self->count;
    }
    while (cur != end) {
        *aFunctor->total += cur->value;
        do {
            ++cur;
        } while (cur < last && !cur->next);
    }
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_lambda_c3341f27

// @f4 0x140b00f00  bscore/BSTScatterTable.h:1505
namespace ns_BSTScatterTableBase_ForEachImpl_lambda_ec47b977 {
// The game's heap.  src: modding community (Buffout 4 PDB)
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
    void Deallocate(void* memory, bool aligned);
};

// The MemoryManager singleton.  src: reasoned
extern MemoryManager MemoryManager_Instance_cbuffer;
// Its init state (2 when ready).  src: reasoned
extern uint32_t MemoryManager_Instance_uiinitFence;

inline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager::MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Instance_cbuffer;
}

namespace BSContainer {
// What a functor tells a walk over a container.  src: modding community (Buffout 4 PDB, name); values src: reasoned
enum ForEachResult {
    kStop,
    kContinue
};

// A functor that deletes every item of an array of pointers.  src: modding community (Buffout 4 PDB)
template <class T>
struct ArrayElementDeleter {
    ForEachResult operator()(T*& item) const
    {
        delete item;
        return kContinue;
    }
};
}


// src: RTTI
namespace BarterMenu {
// The barter data of one item.  src: modding community (Buffout 4 PDB, name); layout src: reasoned (count at +0x30)
struct ItemBarterData {
    uint8_t pad00[0x30];
    int32_t count;
};
}

// A hash table of inventory handles to barter data.  src: modding community (Buffout 4 PDB, name); layout src:
// reasoned (capacity at +4, entries at +0x20; 24-byte entries, an empty entry has no next)
class BarterTable {
public:
    struct Entry {
        uint32_t key;
        BarterMenu::ItemBarterData* value;
        Entry* next;
    };

    // BSTScatterTableBase<...>::ForEachImpl<_lambda_ec47b9773173ebbde4bc1f6bf21a6e64_>  // src: modding community
    // (Buffout 4 PDB)
    template <class F>
    void BSTScatterTableBase_ForEachImpl_lambda_ec47b977(F& functor);

    uint32_t pad00;
    uint32_t capacity;
    uint8_t pad08[0x18];
    Entry* entries;
};

// _lambda_ec47b9773173ebbde4bc1f6bf21a6e64_: adds up the counts (its type has no name in C++).
struct SumCounts {
    BSContainer::ForEachResult operator()(BarterTable::Entry& entry)
    {
        total += entry.value->count;
        return BSContainer::kContinue;
    }

    int32_t& total;
};

template <>
void BarterTable::BSTScatterTableBase_ForEachImpl_lambda_ec47b977<SumCounts>(SumCounts& functor)
{
    Entry* entry = 0;
    Entry* last = 0;
    if (entries) {
        last = entries + capacity;
        entry = entries;
        bool found = false;
        while (!found && entry < last) {
            if (entry->next) {
                found = true;
            } else {
                ++entry;
            }
        }
    }
    Entry* stop = entries ? entries + capacity : 0;
    while (entry != stop) {
        if (functor(*entry) != BSContainer::kContinue) {
            break;
        }
        do {
            ++entry;
        } while (entry < last && !entry->next);
    }
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_lambda_ec47b977

// @f4 0x140b010a0  shared/misc/BGSInventoryItem.h:265
namespace ns_BGSInventoryItem_ForEachStack_lambda_347f0a91 {
// addr: 0x140b01300
// src: public symbol name, PC_PDB_2019 0x140b01300

enum ForEachResult { kStop = 0, kContinue = 1 };

struct Stack {
	char pad00[0x10];
	Stack* spNextStack; // +0x10
};

struct SmallArrayUInt16 {
	uint32_t uiAllocSize : 31;
	uint32_t uiUsingInternalBuffer : 1;
	union {
		uint16_t InternalA[4];
		uint16_t* pExternal;
	} Buffer;
	uint32_t size;
};

struct InventoryUserUIInterfaceEntry {
	char pad00[8];
	SmallArrayUInt16 usStackIndexA;
};

struct ItemFunctor;
extern "C" ForEachResult BarterMenu_lambda_90691672_operator_call(const ItemFunctor* apThis, Stack& arStack, uint32_t auiStackID);

struct ItemFunctor {
	char pad00[1];
};

// captures of the barter menu stack lambda, all by reference
struct Lambda {
	const InventoryUserUIInterfaceEntry& entry;
	uint32_t& uiourStackID;
	uint32_t& uiitemStackID;
	const ItemFunctor& functor;
};

class TESBoundObject;
struct BGSInventoryItem {
	TESBoundObject* pObject;
	Stack* spStackData;
};

// BGSInventoryItem::ForEachStack with the barter menu stack lambda
ForEachResult BGSInventoryItem_ForEachStack_lambda_347f0a91(const BGSInventoryItem* apItem, const Lambda& arFunctor)
{
	ForEachResult result = kContinue;
	Stack* s = apItem->spStackData;
	do {
		if (!s) break;
		ForEachResult res = kContinue;
		const SmallArrayUInt16& indices = arFunctor.entry.usStackIndexA;
		const uint16_t* pIndex = indices.uiUsingInternalBuffer ? indices.Buffer.InternalA : indices.Buffer.pExternal;
		if (pIndex[arFunctor.uiourStackID] == arFunctor.uiitemStackID) {
			res = BarterMenu_lambda_90691672_operator_call(&arFunctor.functor, *s, arFunctor.uiitemStackID);
			++arFunctor.uiourStackID;
			if (res == kContinue && arFunctor.uiourStackID == arFunctor.entry.usStackIndexA.size)
				res = kStop;
		}
		++arFunctor.uiitemStackID;
		result = res;
		s = s->spNextStack;
	} while (result == kContinue);
	return result;
}
}   // namespace ns_BGSInventoryItem_ForEachStack_lambda_347f0a91

// @f4 0x140b01150  shared/misc/BGSInventoryItem.h:265
namespace ns_BGSInventoryItem_ForEachStack_lambda_398977dd {
// addr: 0x140b01300
// src: public symbol name, PC_PDB_2019 0x140b01300

enum ForEachResult { kStop = 0, kContinue = 1 };

struct Stack {
	char pad00[0x10];
	Stack* spNextStack; // +0x10
};

struct SmallArrayUInt16 {
	uint32_t uiAllocSize : 31;
	uint32_t uiUsingInternalBuffer : 1;
	union {
		uint16_t InternalA[4];
		uint16_t* pExternal;
	} Buffer;
	uint32_t size;
};

struct InventoryUserUIInterfaceEntry {
	char pad00[8];
	SmallArrayUInt16 usStackIndexA;
};

struct ItemFunctor;
extern "C" ForEachResult BarterMenu_lambda_5ead4c7d_operator_call(const ItemFunctor* apThis, Stack& arStack, uint32_t auiStackID);

struct ItemFunctor {
	char pad00[1];
};

// captures of the barter menu stack lambda, all by reference
struct Lambda {
	const InventoryUserUIInterfaceEntry& entry;
	uint32_t& uiourStackID;
	uint32_t& uiitemStackID;
	const ItemFunctor& functor;
};

class TESBoundObject;
struct BGSInventoryItem {
	TESBoundObject* pObject;
	Stack* spStackData;
};

// BGSInventoryItem::ForEachStack with the barter menu stack lambda
ForEachResult BGSInventoryItem_ForEachStack_lambda_398977dd(const BGSInventoryItem* apItem, const Lambda& arFunctor)
{
	ForEachResult result = kContinue;
	Stack* s = apItem->spStackData;
	do {
		if (!s) break;
		ForEachResult res = kContinue;
		const SmallArrayUInt16& indices = arFunctor.entry.usStackIndexA;
		const uint16_t* pIndex = indices.uiUsingInternalBuffer ? indices.Buffer.InternalA : indices.Buffer.pExternal;
		if (pIndex[arFunctor.uiourStackID] == arFunctor.uiitemStackID) {
			res = BarterMenu_lambda_5ead4c7d_operator_call(&arFunctor.functor, *s, arFunctor.uiitemStackID);
			++arFunctor.uiourStackID;
			if (res == kContinue && arFunctor.uiourStackID == arFunctor.entry.usStackIndexA.size)
				res = kStop;
		}
		++arFunctor.uiitemStackID;
		result = res;
		s = s->spNextStack;
	} while (result == kContinue);
	return result;
}
}   // namespace ns_BGSInventoryItem_ForEachStack_lambda_398977dd

// @f4 0x140b01200  shared/misc/BGSInventoryItem.h:265
namespace ns_BGSInventoryItem_ForEachStack_lambda_3ca9dff3 {
// BGSInventoryItem::ForEachStack<lambda> from Game/Interface/Menus/BarterMenu.cpp, written as a plain member taking a
// named functor (the lambda type cannot be named). src: PC_PDB_2019 0x140b01200
// Walks the item's stacks, numbering them; for each stack whose number is the next one in the selected-index list it
// appends the number to a Scaleform array, and stops once every selected index was found.

namespace Scaleform {
namespace GFx {

// src: PC_PDB_2019 (Scaleform::GFx::Value, reduced)
class Value
{
public:
    enum ValueType
    {
        VT_Undefined = 0,
        VT_UInt = 4,
        VTC_ManagedBit = 0x40
    };

    // src: PC_PDB_2019 (Scaleform::GFx::Value::ObjectInterface)
    class ObjectInterface
    {
    public:
        bool SetElement(void* pdata, unsigned idx, const Value& value) throw();
        void ObjectRelease(Value* val, void* pobj) throw();
    };

    Value(unsigned v) : pObjectInterface(0), Type(VT_UInt) { mValue.UInt = v; }
    ~Value()
    {
        if (IsManagedValue())
            ReleaseManagedValue();
        Type = VT_Undefined;
    }

    bool IsManagedValue() const { return (Type >> 6) & 1; }
    void ReleaseManagedValue()
    {
        pObjectInterface->ObjectRelease(this, mValue.pData);
        pObjectInterface = 0;
    }
    bool SetElement(unsigned idx, const Value& value) { return pObjectInterface->SetElement(mValue.pData, idx, value); }

    ObjectInterface* pObjectInterface;   // 00
    unsigned Type;                       // 08
    union
    {
        unsigned UInt;
        void* pData;
    } mValue;                            // 10
};

}   // namespace GFx
}   // namespace Scaleform

// src: PC_PDB_2019 (BSContainer::ForEachResult)
namespace BSContainer {
enum ForEachResult
{
    kStop = 0,
    kContinue = 1
};
}

class TESBoundObject;
struct SelectedStackFunctor;

// src: PC_PDB_2019 (BGSInventoryItem)
class BGSInventoryItem
{
public:
    class Stack
    {
    public:
        void* vtable;          // 00
        uint32_t uiRefCount;   // 08
        Stack* spNextStack;    // 10
    };

    BSContainer::ForEachResult ForEachStack(const SelectedStackFunctor& arFunctor) const;

    TESBoundObject* pObject;   // 00
    Stack* spStackData;        // 08
};

// A small array of stack numbers (inline storage when the local bit is set).
struct InventoryUserUIInterfaceEntry
{
    const uint16_t* GetData() const { return bLocal ? aLocal : pHeap; }

    void* pAllocator;          // 00
    uint32_t uiCapacity : 31;  // 08
    uint32_t bLocal : 1;
    union
    {
        uint16_t* pHeap;       // 10
        uint16_t aLocal[4];
    };
    uint32_t usStackIndexA_iSize;           // 18
};

// The inner lambda: appends a value to the captured array at the captured running index.
struct AppendStackIndex
{
    BSContainer::ForEachResult operator()(const BGSInventoryItem::Stack* apStack, unsigned value) const
    {
        Scaleform::GFx::Value element(value);
        array->SetElement((*index)++, element);
        return BSContainer::kContinue;
    }

    Scaleform::GFx::Value* array;   // 00
    unsigned* index;                // 08
};

// The outer lambda's captures (all by reference).
struct SelectedStackFunctor
{
    BSContainer::ForEachResult operator()(const BGSInventoryItem::Stack* apStack) const
    {
        BSContainer::ForEachResult result = BSContainer::kContinue;
        if (rIndices.GetData()[rNext] == rStackIndex)
        {
            rAppend(apStack, rStackIndex);
            ++rNext;
            result = BSContainer::kContinue;
            if (rNext == rIndices.usStackIndexA_iSize)
                result = BSContainer::kStop;
        }
        ++rStackIndex;
        return result;
    }

    const InventoryUserUIInterfaceEntry& rIndices;   // 00
    uint32_t& rNext;                  // 08
    uint32_t& rStackIndex;            // 10
    const AppendStackIndex& rAppend;  // 18
};

BSContainer::ForEachResult BGSInventoryItem::ForEachStack(const SelectedStackFunctor& arFunctor) const
{
    BSContainer::ForEachResult result = BSContainer::kContinue;
    for (Stack* pStack = spStackData; result == BSContainer::kContinue && pStack; pStack = pStack->spNextStack)
        result = arFunctor(pStack);
    return result;
}
}   // namespace ns_BGSInventoryItem_ForEachStack_lambda_3ca9dff3

// @f4 0x140b01300  shared/misc/BGSInventoryItem.h:265
namespace ns_BGSInventoryItem_ForEachStack_lambda_6847ba7c {
// addr: 0x140b01300
// src: public symbol name, PC_PDB_2019 0x140b01300

enum ForEachResult { kStop = 0, kContinue = 1 };

struct Stack {
	char pad00[0x10];
	Stack* spNextStack; // +0x10
};

struct SmallArrayUInt16 {
	uint32_t uiAllocSize : 31;
	uint32_t uiUsingInternalBuffer : 1;
	union {
		uint16_t InternalA[4];
		uint16_t* pExternal;
	} Buffer;
	uint32_t size;
};

struct InventoryUserUIInterfaceEntry {
	char pad00[8];
	SmallArrayUInt16 usStackIndexA;
};

struct ItemFunctor;
extern "C" ForEachResult BarterMenu_lambda_14de808a_operator_call(const ItemFunctor* apThis, Stack& arStack, uint32_t auiStackID);

struct ItemFunctor {
	char pad00[1];
};

// captures of the barter menu stack lambda, all by reference
struct Lambda {
	const InventoryUserUIInterfaceEntry& entry;
	uint32_t& uiourStackID;
	uint32_t& uiitemStackID;
	const ItemFunctor& functor;
};

class TESBoundObject;
struct BGSInventoryItem {
	TESBoundObject* pObject;
	Stack* spStackData;
};

// BGSInventoryItem::ForEachStack with the barter menu stack lambda
ForEachResult BGSInventoryItem_ForEachStack_lambda_6847ba7c(const BGSInventoryItem* apItem, const Lambda& arFunctor)
{
	ForEachResult result = kContinue;
	Stack* s = apItem->spStackData;
	do {
		if (!s) break;
		ForEachResult res = kContinue;
		const SmallArrayUInt16& indices = arFunctor.entry.usStackIndexA;
		const uint16_t* pIndex = indices.uiUsingInternalBuffer ? indices.Buffer.InternalA : indices.Buffer.pExternal;
		if (pIndex[arFunctor.uiourStackID] == arFunctor.uiitemStackID) {
			res = BarterMenu_lambda_14de808a_operator_call(&arFunctor.functor, *s, arFunctor.uiitemStackID);
			++arFunctor.uiourStackID;
			if (res == kContinue && arFunctor.uiourStackID == arFunctor.entry.usStackIndexA.size)
				res = kStop;
		}
		++arFunctor.uiitemStackID;
		result = res;
		s = s->spNextStack;
	} while (result == kContinue);
	return result;
}
}   // namespace ns_BGSInventoryItem_ForEachStack_lambda_6847ba7c

// @f4 0x140b01480  shared/misc/BGSInventoryItem.h:265
namespace ns_BGSInventoryItem_ForEachStack_lambda_d7954a8b {
// addr: 0x140b01480
// src: PC_PDB_2019 0x140b01480
// src: reasoned from disassembly
struct ExtraDataListBase { char pad[8]; };
struct Stack { char pad[0x10]; Stack* next; ExtraDataList* extra; };
struct InvBase { void* pObject; Stack* stack; };
class BGSInventoryItem : public InvBase { public: int GetInventoryValue(unsigned int a, bool b) const; };
struct PlayerBase { char pad[8]; };
class PlayerCharacter : public PlayerBase { public: bool IsFriendAnOwner(TESForm* f, int v) const; };
extern PlayerCharacter* pPlayer_2;
struct Functor { bool* result; BGSInventoryItem* item; unsigned int* count; };
int BGSInventoryItem_ForEachStack_lambda_d7954a8b(BGSInventoryItem* self, Functor* arFunctor)
{
    Stack* s = self->stack;
    int r = 1;
    do {
        if (!s) break;
        TESForm* owner = s->extra->GetOwner();
        unsigned int n;
        PlayerCharacter* p;
        int v;
        *arFunctor->result = owner && (n = (*arFunctor->count)++, p = pPlayer_2, v = arFunctor->item->GetInventoryValue(n, false), !p->IsFriendAnOwner(owner, v));
        s = s->next;
        r = (*arFunctor->result == false);
    } while (r == 1);
    return r;
}
}   // namespace ns_BGSInventoryItem_ForEachStack_lambda_d7954a8b

// @f4 0x140b01520  shared/misc/BGSInventoryItem.h:265
namespace ns_BGSInventoryItem_ForEachStack_lambda_dc0d1781 {
template <unsigned int N>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t uiCapacity;
    union {
        void* pHeap;
        unsigned char local[N]; // Inline element storage when the capacity flag is set.
    };
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    const T& operator[](unsigned int index) const {
        const void* data = (this->uiCapacity & 0x80000000u) ? this->local : this->pHeap;
        return static_cast<const T*>(data)[index];
    }
};

class TESBoundObject;

struct BSTSmartPointerIntrusiveRefCount;
template <class T, class Policy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    T* ptr;
};

namespace BSContainer {
enum ForEachResult { kStop, kContinue };
}

class BGSInventoryItem {
public:
    class Stack : public BSIntrusiveRefCounted {
    public:
        virtual ~Stack();
        BSTSmartPointer<Stack> spNextStack;
    };

    TESBoundObject* pObject;
    BSTSmartPointer<Stack> spStackData;

    template <class F>
    BSContainer::ForEachResult ForEachStack(const F& arFunctor) const;
};

class InventoryUserUIInterfaceEntry {
public:
    unsigned int itemHandle;
    BSTArray<unsigned short, BSTSmallArrayHeapAllocator<8> > stackIDs;
};

// Reasoned names: the game's functor is an unnamed BarterMenu lambda; its type name and all capture names below
// are inferred from their use.
struct FindStackID {
    const unsigned int& wanted;
    bool& found;

    BSContainer::ForEachResult operator()(unsigned int stackID) const {
        if (stackID == wanted)
            found = true;
        return found ? BSContainer::kStop : BSContainer::kContinue;
    }
};

struct lambda_dc0d178153be91d72a097a0ea73ba709 {
    const InventoryUserUIInterfaceEntry& entry;
    unsigned int& index;
    unsigned int& stackID;
    const FindStackID& visitor;

    BSContainer::ForEachResult operator()(const BGSInventoryItem::Stack&) const {
        using namespace BSContainer;
        ForEachResult result = kContinue;
        if (entry.stackIDs[index] == stackID) {
            result = visitor(stackID);
            ++index;
            if (result == kContinue && index == entry.stackIDs.size)
                result = kStop;
        }
        ++stackID;
        return result;
    }
};

// src: PC_PDB_2019 0x140b01520
template <>
BSContainer::ForEachResult BGSInventoryItem::ForEachStack<lambda_dc0d178153be91d72a097a0ea73ba709>(const lambda_dc0d178153be91d72a097a0ea73ba709& arFunctor) const
{
    BSContainer::ForEachResult result = BSContainer::kContinue;
    const Stack* stack = spStackData.ptr;
    while (result == BSContainer::kContinue && stack) {
        result = arFunctor(*stack);
        stack = stack->spNextStack.ptr;
    }
    return result;
}
}   // namespace ns_BGSInventoryItem_ForEachStack_lambda_dc0d1781

// @f4 0x140b015c0  shared/misc/BGSInventoryItem.h:265
namespace ns_BGSInventoryItem_ForEachStack_lambda_e2ab53a6 {
struct Stack
{
    uint64_t unk00;
    uint64_t unk08;
    Stack* next;
    void* data;
    uint32_t unk20;
    uint16_t flags;
    uint16_t unk26;
};

struct RemoveItemData
{
    uint32_t flags;
    uint32_t unk04;
    union
    {
        uint32_t inlineCount;
        uint32_t* StackDataA_ExtendedBuffer_Core_Buffer;
    };
};

struct State
{
    Stack** entry;
    uint8_t* matchFlag;
    RemoveItemData* counter;
};

struct BGSInventoryItem
{
    uint64_t pObject;
    Stack* spStackData;
    int ForEachStack(State* state);
};

extern "C" uint8_t ContainerExcludeOriginalRefQualifier;

extern "C" bool ExtraDataList_CompareList(void* first, void* second, const void* options);

int BGSInventoryItem::ForEachStack(State* arFunctor)
{
    Stack* node = spStackData;
    int result = 1;
    uint16_t mask = 0xffe8;

    while (result == 1)
    {
        if (node == 0)
            break;

        Stack* item = *arFunctor->entry;
        uint16_t flagsDiff = item->flags;
        flagsDiff ^= node->flags;

        if ((flagsDiff & mask) == 0 &&
            !ExtraDataList_CompareList(item->data, node->data, &ContainerExcludeOriginalRefQualifier))
        {
            *arFunctor->matchFlag = 1;
        }
        else
        {
            RemoveItemData* holder = arFunctor->counter;
            uint32_t* count;
            if ((holder->flags & 0x80000000u) != 0)
                count = &holder->inlineCount;
            else
                count = holder->StackDataA_ExtendedBuffer_Core_Buffer;
            ++*count;
        }

        uint8_t* matchFlag = arFunctor->matchFlag;
        node = node->next;
        result = (*matchFlag == 0);
    }

    return result;
}
}   // namespace ns_BGSInventoryItem_ForEachStack_lambda_e2ab53a6

// @f4 0x140b016c0  bscore/BSTScatterTable.h:342
namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_InventoryInterface_Handle_BarterMenu {
struct TableEntry
{
	uint32_t key;
	void* value;
	TableEntry* next;
};

struct TableHeader
{
	uint32_t unk00;
	uint32_t capacity;
	uint64_t unk08;
	TableEntry* sentinel;
};

// Finds the entry for key in the bucket chain and copies its value out.
bool BSTScatterTableKernel_GetAt_BSTScatterTableTraits_InventoryInterface_Handle_BarterMenu(TableHeader* table, TableEntry* apTable, uint32_t auiHashValue, const uint32_t* aKey, void** aValue)
{
	TableEntry* found = NULL;
	if (apTable)
	{
		TableEntry* entry = &apTable[auiHashValue & (table->capacity - 1)];
		if (entry && entry->next)
		{
			do
			{
				if (entry->key == *aKey)
				{
					found = entry;
					break;
				}
				entry = entry->next;
			} while (entry && entry != table->sentinel);
		}
	}
	bool ok = found != NULL;
	if (ok)
		*aValue = found->value;
	return ok;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_InventoryInterface_Handle_BarterMenu

// @f4 0x140b01730  bscore/bstarrayalg.inl:389
// IsInSortedArray_TESBoundObject: 20 bytes.
// Nullary predicate: reports whether the callee returns a value other than -1.

int SortedFind_TESBoundObject();

bool IsInSortedArray_TESBoundObject()
{
    return SortedFind_TESBoundObject() != -1;
}

// @f4 0x140b01750  bscore/bstarrayalg.inl:394
namespace ns_IsInSortedArray_TESBoundObject_BSTArrayHeapAllocator {
// src: modding community (BSTArray over the shared allocator and base)
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    uint32_t GetSize() const { return size; }
    const T& operator[](uint32_t auiIndex) const { return static_cast<const T*>(Allocator::data)[auiIndex]; }
};

// src: PC_PDB_2019 (ArrayQuickSortFunctor<T>: orders by operator< and operator>)
template <class T>
struct ArrayQuickSortFunctor
{
    int operator()(const T& arLeft, const T& arRight) const
    {
        if (arLeft > arRight)
            return 1;
        if (arRight <= arLeft)
            return 0;
        return -1;
    }
};

// Binary search of a sorted array: the index of an element equal to the key (and found set), else where the key
// would go.
template <class T, class Functor, class Allocator, class Key>
uint32_t FindFirstGreaterEqualSorted(const BSTArray<T, Allocator>& arArray, const Key& arKey, const Functor& arCompare, bool& arbFound)
{
    uint32_t uiIndex = (uint32_t)-1;
    arbFound = false;
    if (arArray.GetSize() == 0)
        return 0;
    int iLow = 0;
    int iHigh = arArray.GetSize() - 1;
    while (iLow <= iHigh && uiIndex == (uint32_t)-1)
    {
        const int iMiddle = iLow + ((iHigh - iLow) >> 1);
        const int iOrder = arCompare(arKey, arArray[iMiddle]);
        if (iOrder > 0)
            iLow = iMiddle + 1;
        else if (iOrder < 0)
            iHigh = iMiddle - 1;
        else
        {
            uiIndex = iMiddle;
            arbFound = true;
        }
    }
    if (uiIndex != (uint32_t)-1)
        return uiIndex;
    return iLow;
}

// Whether the sorted array holds the item.
// src: PC_PDB_2019 0x140b01750
template <class T, class Allocator>
bool IsInSortedArray(const BSTArray<T, Allocator>& arArray, const T& arValue)
{
    bool bFound;
    const uint32_t uiInsertIndex = FindFirstGreaterEqualSorted(arArray, arValue, ArrayQuickSortFunctor<T>(), bFound);
    const uint32_t uiIndex = bFound ? uiInsertIndex : (uint32_t)-1;
    return uiIndex != (uint32_t)-1;
}

class TESBoundObject;

template bool IsInSortedArray<const TESBoundObject*, BSTArrayHeapAllocator>(const BSTArray<const TESBoundObject*, BSTArrayHeapAllocator>& arArray, const TESBoundObject* const& arValue);
}   // namespace ns_IsInSortedArray_TESBoundObject_BSTArrayHeapAllocator

// @f4 0x140b017f0  bscore/BSTScatterTable.h:962
namespace ns_BSTScatterTableBase_KillTable_uint_int {
extern "C" void MemoryManager_UpdateInitState(void *pool, int *state);
extern "C" void MemoryManager_Deallocate(void *pool, void *block, unsigned int mode);
extern "C" int MemoryManager_Instance_uiinitFence;
extern "C" unsigned char MemoryManager_Instance_cbuffer[8];

struct NodeStub
{
    unsigned int unk00;
    unsigned int field4;
    void *field8;
};

struct OwnerStub
{
    unsigned int unk00;
    unsigned int count;
    unsigned int field8;
    unsigned int fieldC;
    void *unk10;
    void *unk18;
    NodeStub *list;

    void BSTScatterTableBase_KillTable_uint_int(void (*callback)(NodeStub *, unsigned int *), unsigned char freeFlag);
};

// src: reasoned name - runs a callback over each list node, optionally frees the block, and resets the counts.
void OwnerStub::BSTScatterTableBase_KillTable_uint_int(void (*aFunctor)(NodeStub *, unsigned int *), unsigned char abFreeMemory)
{
    NodeStub *node = this->list;

    if (node != 0) {
        unsigned int count = this->count;
        while (count != 0) {
            --count;
            if (node->field8 != 0) {
                aFunctor(node, &node->field4);
                node->field8 = 0;
            }
            ++node;
        }

        if (abFreeMemory) {
            void *block = this->list;
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, 0);
            this->count = 0;
            this->list = 0;
        }
    } else {
        this->count = 0;
    }

    unsigned int c = this->count;
    this->field8 = c;
    this->fieldC = c;
}
}   // namespace ns_BSTScatterTableBase_KillTable_uint_int

// @f4 0x140b018b0  bscore/BSTScatterTable.h:962
namespace ns_BSTScatterTableBase_KillTable_BSTScatterTableTraits_InventoryInterface_Handle_BarterMenu {
struct Slot {
    void* field_00;
    void* field_08;
    void* field_10;
};

struct Container {
    uint32_t field_00;
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0c;
    void* field_10;
    void* field_18;
    Slot* data;
};

extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
void InventoryInterface_Handle_dtor(Slot* slot);
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, int flags);

// Runs a callback over each occupied slot, optionally frees the storage, then syncs the counters.
void BSTScatterTableBase_KillTable_BSTScatterTableTraits_InventoryInterface_Handle_BarterMenu(Container* container, void (*aFunctor)(Slot*, void**), bool abFreeMemory)
{
    Slot* slot = container->data;
    if (slot) {
        uint32_t remaining = container->count;
        if (remaining != 0) {
            do {
                --remaining;
                if (slot->field_10) {
                    aFunctor(slot, &slot->field_08);
                    slot->field_10 = 0;
                    InventoryInterface_Handle_dtor(slot);
                }
                ++slot;
            } while (remaining != 0);
        }
        if (abFreeMemory) {
            void* memory = container->data;
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, 0);
            container->count = 0;
            container->data = 0;
        }
    } else {
        container->count = 0;
    }
    container->field_08 = container->count;
    container->field_0c = container->count;
}
}   // namespace ns_BSTScatterTableBase_KillTable_BSTScatterTableTraits_InventoryInterface_Handle_BarterMenu

// @f4 0x140b01970  bscore/BSTScatterTable.h:962
namespace ns_BSTScatterTableBase_KillTable_BSTScatterTableTraits_InventoryInterface_Handle_BarterMenu_2 {
struct SlotEntry;
struct ItemBarterData;

void BSTScatterTableBase_dtor_uint_int(void*);
void InventoryInterface_Handle_dtor(SlotEntry*);
void MemoryManager_Deallocate(void*, void*, bool);
void MemoryManager_UpdateInitState(void*, int*);

extern uint8_t MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

struct SlotTable {
    uint32_t unk00;
    uint32_t count;
    uint32_t unk08;
    uint32_t unk0c;
    uint64_t unk10;
    uint64_t unk18;
    SlotEntry* entries;
};

struct SlotEntry {
    uint64_t unk00;
    ItemBarterData* object;
    int64_t unk10;
};

struct ItemBarterData {
    uint64_t unk00;
    uint64_t unk08;
};

int BSTScatterTableBase_KillTable_BSTScatterTableTraits_InventoryInterface_Handle_BarterMenu_2(SlotTable* self, void* aFunctor, bool abFreeMemory)
{
    SlotEntry* entry = self->entries;
    if (entry != nullptr)
    {
        uint32_t remaining = self->count;
        while (remaining--)
        {
            if (entry->unk10 != 0)
            {
                ItemBarterData* object = entry->object;
                if (object != nullptr)
                {
                    BSTScatterTableBase_dtor_uint_int(&object->unk08);
                    if (MemoryManager_Instance_uiinitFence != 2)
                    {
                        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                    }
                    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
                }
                entry->unk10 = 0;
                InventoryInterface_Handle_dtor(entry);
            }
            ++entry;
        }
        if (abFreeMemory)
        {
            SlotEntry* released = self->entries;
            if (MemoryManager_Instance_uiinitFence != 2)
            {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, released, 0);
            self->count = 0;
            self->entries = nullptr;
        }
    }
    else
    {
        self->count = 0;
    }
    self->unk08 = self->count;
    self->unk0c = self->count;
    return self->count;
}
}   // namespace ns_BSTScatterTableBase_KillTable_BSTScatterTableTraits_InventoryInterface_Handle_BarterMenu_2

// @f4 0x140b01a70  bscore/BSTScatterTable.h:438
namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_InventoryInterface_Handle_BarterMenu {
struct Handle { uint32_t pData; };
extern "C" void InventoryInterface_Handle_ctor_BGSInventoryInterface(Handle* dst, const Handle* src);

struct ScatterEntry;
extern "C" void BSTScatterTableKernel_ConstructEntry_InventoryInterface(ScatterEntry* dst, ScatterEntry* next, const Handle* key, const uint64_t* value);

struct ScatterEntry {
    Handle key;
    uint64_t value;
    ScatterEntry* next;
    __forceinline ScatterEntry(ScatterEntry* nextEntry, const Handle& newKey, const uint64_t& newValue) {
        InventoryInterface_Handle_ctor_BGSInventoryInterface(&key, &newKey);
        value = newValue;
        next = nextEntry;
    }
};

struct ScatterTable;
extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_InventoryInterface(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_2(uint32_t* outHash, uint32_t key, uint32_t seed);

struct ScatterTable {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry* sentinel;
    bool SetAt(ScatterEntry* entries, uint32_t hash, const Handle* key, const uint64_t* value);
};

// src: PC_PDB_2019 0x140b01a70
bool ScatterTable::SetAt(ScatterEntry* entries, uint32_t auiHashValue, const Handle* aKey, const uint64_t* aValue) {
    bool result = false;
    if (entries) {
        ScatterEntry* entry = &entries[auiHashValue & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry(sentinel, *aKey, *aValue);
            --freeCount;
            result = true;
        } else {
            ScatterEntry* cur = entry;
            do {
                if (cur->key.pData == aKey->pData) {
                    cur->value = *aValue;
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);
            if (!result) {
                ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_InventoryInterface(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC_2(&existingHash, entry->key.pData, 0);
                    ScatterEntry* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        BSTScatterTableKernel_ConstructEntry_InventoryInterface(freeEntry, entry->next, aKey, aValue);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry), entry, sizeof(ScatterEntry));
                        home->next = freeEntry;
                        BSTScatterTableKernel_ConstructEntry_InventoryInterface(entry, sentinel, aKey, aValue);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_InventoryInterface_Handle_BarterMenu

// @f4 0x140b01be0  bscore/BSTScatterTable.h:438
namespace ns_BSTScatterTableKernel_SetAt_int_NoOpPreviousValueFunctor {
struct HashEntry
{
    uint32_t key;
    uint32_t value;
    HashEntry* next;
};

struct HashTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    HashEntry* chainEnd;
};

extern HashEntry* BSTScatterTableKernel_GetNewEntry_uint_int(HashTable* table, HashEntry* entries);
extern void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t key, uint32_t seed);

inline void Fill(HashEntry* entry, HashEntry* next, const uint32_t* key, const uint32_t* value)
{
    entry->key = *key;
    entry->value = *value;
    entry->next = next;
}

inline HashEntry* Find(HashTable* table, HashEntry* start, const uint32_t* key)
{
    HashEntry* entry = start;
    do {
        if (entry->key == *key) {
            return entry;
        }
        entry = entry->next;
    } while (entry != table->chainEnd);
    return 0;
}

// Inserts a key and value into a chained scatter table, or updates the value of an existing key.
bool BSTScatterTableKernel_SetAt_int_NoOpPreviousValueFunctor(HashTable* table, HashEntry* entries, uint32_t auiHashValue, const uint32_t* aKey, const uint32_t* aValue)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(auiHashValue) & (table->capacity - 1)];
        if (!bucket->next) {
            Fill(bucket, table->chainEnd, aKey, aValue);
            --table->freeCount;
            inserted = true;
        } else {
            HashEntry* found = Find(table, bucket, aKey);
            if (found) {
                found->value = *aValue;
                inserted = true;
            } else {
                HashEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_uint_int(table, entries);
                if (freeEntry) {
                    uint32_t residentHash;
                    BSCRC32_GenerateCRC_2(&residentHash, bucket->key, 0);
                    HashEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
                    if (bucket == home) {
                        Fill(freeEntry, bucket->next, aKey, aValue);
                        bucket->next = freeEntry;
                    } else {
                        while (home->next != bucket) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                        home->next = freeEntry;
                        Fill(bucket, table->chainEnd, aKey, aValue);
                    }
                    inserted = true;
                }
            }
        }
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_int_NoOpPreviousValueFunctor

// @f4 0x140b01d50  bscore/BSTScatterTable.h:1058
namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_InventoryInterface_Handle_BarterMenu {
struct Key {
    uint32_t value;
};

struct Object {
    char field_00[0x20];
    void* field_20;
};

void BSCRC32_GenerateCRC_2(Key* key, uint32_t id, uint32_t flag);
bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_InventoryInterface_Handle_BarterMenu(Object* object, void* first, uint32_t key, uint32_t* id, void* arg, void* extra);
void BSTScatterTableBase_Rehash_InventoryInterface(Object* object);

// Retries an operation until it succeeds.
void BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_InventoryInterface_Handle_BarterMenu(Object* object, uint32_t* aKey, void* aValue, void* arPreviousValue)
{
    Key key;
    BSCRC32_GenerateCRC_2(&key, *aKey, 0);
    uint32_t value = key.value;
    while (!BSTScatterTableKernel_SetAt_BSTScatterTableTraits_InventoryInterface_Handle_BarterMenu(object, object->field_20, value, aKey, aValue, arPreviousValue))
        BSTScatterTableBase_Rehash_InventoryInterface(object);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_InventoryInterface_Handle_BarterMenu

// @f4 0x140b01de0  bscore/BSTScatterTable.h:1058
namespace ns_BSTScatterTableBase_SetAtImpl_uint_int_BSTScatterTableKernel {
struct Key {
    uint32_t value;
};

struct Object {
    char field_00[0x20];
    void* field_20;
};

void BSCRC32_GenerateCRC_2(Key* key, uint32_t id, uint32_t flag);
bool BSTScatterTableKernel_SetAt_int_NoOpPreviousValueFunctor(Object* object, void* first, uint32_t key, uint32_t* id, void* arg, void* extra);
void BSTScatterTableBase_Rehash_uint_int(Object* object);

// Retries an operation until it succeeds.
void BSTScatterTableBase_SetAtImpl_uint_int_BSTScatterTableKernel(Object* object, uint32_t* aKey, void* aValue, void* arPreviousValue)
{
    Key key;
    BSCRC32_GenerateCRC_2(&key, *aKey, 0);
    uint32_t value = key.value;
    while (!BSTScatterTableKernel_SetAt_int_NoOpPreviousValueFunctor(object, object->field_20, value, aKey, aValue, arPreviousValue))
        BSTScatterTableBase_Rehash_uint_int(object);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_uint_int_BSTScatterTableKernel

// @f4 0x140b01e70  bscore/bstarrayalg.inl:372
namespace ns_SortedFind_TESBoundObject {
// src: PC_PDB_2019 0x140b01e70
// SortedFind<TESBoundObject const*,ArrayQuickSortFunctor<TESBoundObject const*>,BSTArrayHeapAllocator,TESBoundObject const*>
// (Game/Interface/Menus/BarterMenu.cpp)

class TESBoundObject;

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    T& operator[](uint32_t aiIndex) { return static_cast<T*>(Allocator::data)[aiIndex]; }
    const T& operator[](uint32_t aiIndex) const { return static_cast<const T*>(Allocator::data)[aiIndex]; }
};

template <class T>
struct ArrayQuickSortFunctor {
    bool operator()(const T& arLeft, const T& arRight) const { return arLeft > arRight; }
};

template <class T, class Functor, class Allocator, class V>
unsigned int FindFirstGreaterEqualSorted(const BSTArray<T, Allocator>& arArray, const V& arValue, const Functor& arFunctor, bool& arbFoundExact)
{
    arbFoundExact = false;
    int iLow = 0;
    unsigned int uiFound = 0xFFFFFFFF;
    int iHigh = arArray.size;
    if (iHigh == 0) {
        uiFound = iLow;
    } else {
        --iHigh;
        if (iHigh >= 0) {
            while (iLow <= iHigh && uiFound == 0xFFFFFFFF) {
                int iMid = iLow + ((iHigh - iLow) >> 1);
                if (!arFunctor(arValue, arArray[iMid])) {
                    if (arFunctor(arArray[iMid], arValue)) {
                        iHigh = iMid - 1;
                    } else {
                        uiFound = iMid;
                        arbFoundExact = true;
                    }
                } else {
                    iLow = iMid + 1;
                }
            }
        }
        if (uiFound == 0xFFFFFFFF)
            uiFound = iLow;
    }
    return uiFound;
}

template <class T, class Functor, class Allocator, class V>
unsigned int SortedFind(const BSTArray<T, Allocator>& arArray, const V& arValue, const Functor& arFunctor)
{
    unsigned int uiResult = 0xFFFFFFFF;
    bool bFound;
    unsigned int uiIndex = FindFirstGreaterEqualSorted(arArray, arValue, arFunctor, bFound);
    return bFound ? uiIndex : uiResult;
}

template unsigned int SortedFind<const TESBoundObject*, ArrayQuickSortFunctor<const TESBoundObject*>, BSTArrayHeapAllocator, const TESBoundObject*>(const BSTArray<const TESBoundObject*, BSTArrayHeapAllocator>&, const TESBoundObject* const&, const ArrayQuickSortFunctor<const TESBoundObject*>&);
}   // namespace ns_SortedFind_TESBoundObject

// @f4 0x140b01f10  bscore/bstarrayalg.inl:336
namespace ns_SortedInsert_TESBoundObject {
class SortedArray;

extern int32_t FindFirstGreaterEqualSorted_TESBoundObject(const SortedArray* entries, const uint64_t& entry);
extern void BSTArray_TESBoundObject_BSTArrayHeapAllocator_Insert(SortedArray* entries, uint32_t index, const uint64_t& entry);

int32_t SortedInsert_TESBoundObject(SortedArray* arArray, const uint64_t& arValue)
{
    const int32_t index = FindFirstGreaterEqualSorted_TESBoundObject(arArray, arValue);
    if (index != -1)
        BSTArray_TESBoundObject_BSTArrayHeapAllocator_Insert(arArray, index, arValue);
    return index;
}
}   // namespace ns_SortedInsert_TESBoundObject

// @f4 0x140b01f50  bscore/bstarrayalg.inl:346
namespace ns_SortedInsert_TESBoundObject_BSTArrayHeapAllocator {
class TESBoundObject;
typedef const TESBoundObject* BoundObjectPointer;

template<class T, class Allocator> class BSTArray : public Allocator, public BSTArrayBase {
public:
    T& operator[](unsigned i) { return static_cast<T*>(this->data)[i]; }
    void BSTArray_TESBoundObject_BSTArrayHeapAllocator_Insert(unsigned index, const T& value);
};

template<class T, class Allocator>
// src: PC_PDB_2019 0x140b01f50
unsigned SortedInsert(BSTArray<T, Allocator>& arArray, const T& arValue)
{
    unsigned index = ~0u;
    int low = 0;
    if (arArray.size == 0) {
        index = 0;
    } else {
        int high = static_cast<int>(arArray.size) - 1;
        while (low <= high && index == ~0u) {
            int middle = low + ((high - low) >> 1);
            const T& element = arArray[static_cast<unsigned>(middle)];
            if (!(arValue > element)) {
                if (element > arValue)
                    high = middle - 1;
                else
                    index = middle;
            } else {
                low = middle + 1;
            }
        }
        if (index == ~0u)
            index = low;
    }
    if (index != ~0u)
        arArray.BSTArray_TESBoundObject_BSTArrayHeapAllocator_Insert(index, arValue);
    return index;
}

template unsigned SortedInsert(BSTArray<BoundObjectPointer, BSTArrayHeapAllocator>&, const BoundObjectPointer&);
}   // namespace ns_SortedInsert_TESBoundObject_BSTArrayHeapAllocator

// @f4 0x140b01ff0  bscore/bstarrayalg.inl:336
namespace ns_SortedInsert_ContainerMenuBase {
class SortedArray;
struct ArrayEntry;
class EntryOrder;

extern int32_t FindFirstGreaterEqualSorted_ContainerMenuBase(const SortedArray* entries, const ArrayEntry& entry, const EntryOrder& compare);
extern void BSTArray_InventoryUserUIInterfaceEntry_BSTArrayHeapAllocator_Insert(SortedArray* entries, uint32_t index, const ArrayEntry& entry);

int32_t SortedInsert_ContainerMenuBase(SortedArray* arArray, const ArrayEntry& arValue, const EntryOrder& arFunctor)
{
    const int32_t index = FindFirstGreaterEqualSorted_ContainerMenuBase(arArray, arValue, arFunctor);
    if (index != -1)
        BSTArray_InventoryUserUIInterfaceEntry_BSTArrayHeapAllocator_Insert(arArray, index, arValue);
    return index;
}
}   // namespace ns_SortedInsert_ContainerMenuBase

// @f4 0x140b02070  bsmenu/components/BSGFxObject.h:91
namespace ns_BSGFxObject_make_unique_ptr_char_28 {
struct BSGFxShaderFXTarget {
    virtual void* Destroy(unsigned int flags);
};

BSGFxShaderFXTarget* BSGFxShaderFXTarget_ctor_Value_char(void* memory, void* source, void* argument);
void* MemoryManager_Allocate(void* heap, unsigned __int64 size, unsigned int alignment, bool flag);
void MemoryManager_UpdateInitState(void* heap, void* state);
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

// Constructs a new object from a source and stores it in a smart-pointer slot, releasing the old one.
void BSGFxObject_make_unique_ptr_char_28(BSGFxShaderFXTarget** arPointer, char* arParam1, void* arParam2)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0xb0, 0, false);
    BSGFxShaderFXTarget* created;
    if (memory) {
        if (arParam1)
            arParam1 += 8;
        created = BSGFxShaderFXTarget_ctor_Value_char(memory, arParam1, arParam2);
    } else {
        created = 0;
    }
    void* self = &arPointer;
    if (arPointer != self) {
        if (created != *arPointer) {
            if (*arPointer)
                (*arPointer)->Destroy(1);
            *arPointer = created;
        }
    } else if (created) {
        created->Destroy(1);
    }
}
}   // namespace ns_BSGFxObject_make_unique_ptr_char_28

// @f4 0x140b02140  bsmenu/components/BSGFxObject.h:91
namespace ns_BSGFxObject_make_unique_ptr_char_42 {
struct BSGFxShaderFXTarget {
    virtual void* Destroy(unsigned int flags);
};

BSGFxShaderFXTarget* BSGFxShaderFXTarget_ctor_Value_char(void* memory, void* source, void* argument);
void* MemoryManager_Allocate(void* heap, unsigned __int64 size, unsigned int alignment, bool flag);
void MemoryManager_UpdateInitState(void* heap, void* state);
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

// Constructs a new object from a source and stores it in a smart-pointer slot, releasing the old one.
void BSGFxObject_make_unique_ptr_char_42(BSGFxShaderFXTarget** arPointer, char* arParam1, void* arParam2)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0xb0, 0, false);
    BSGFxShaderFXTarget* created;
    if (memory) {
        if (arParam1)
            arParam1 += 8;
        created = BSGFxShaderFXTarget_ctor_Value_char(memory, arParam1, arParam2);
    } else {
        created = 0;
    }
    void* self = &arPointer;
    if (arPointer != self) {
        if (created != *arPointer) {
            if (*arPointer)
                (*arPointer)->Destroy(1);
            *arPointer = created;
        }
    } else if (created) {
        created->Destroy(1);
    }
}
}   // namespace ns_BSGFxObject_make_unique_ptr_char_42

// @f4 0x140b02380  bscore/BSTScatterTable.h:1611
namespace ns_BSTScatterTableDefaultKVStorage_ctor_InventoryInterface {
void InventoryInterface_Handle_ctor_BGSInventoryInterface(void*, void*, void*);

void* BSTScatterTableDefaultKVStorage_ctor_InventoryInterface(void* apArg1, void* aKey, void* aValue)
{
    InventoryInterface_Handle_ctor_BGSInventoryInterface(apArg1, aKey, aValue);
    *(void**)((uint8_t*)apArg1 + 8) = *(void**)(aValue);
    return apArg1;
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_ctor_InventoryInterface

// @f4 0x140b023c0  bscore/BSTScatterTable.h:70
namespace ns_BSTScatterTableEntry_ctor_InventoryInterface {
void InventoryInterface_Handle_ctor_BGSInventoryInterface(char*, void*);

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
char* BSTScatterTableEntry_ctor_InventoryInterface(char* self, char* apNext, void* aKey, char* aValue)
{
    InventoryInterface_Handle_ctor_BGSInventoryInterface(self, aKey);
    char* v2 = *reinterpret_cast<char**>(aValue);
    *reinterpret_cast<char**>((self + 0x8)) = v2;
    *reinterpret_cast<char**>((self + 0x10)) = apNext;
    return self;
}
}   // namespace ns_BSTScatterTableEntry_ctor_InventoryInterface

// @f4 0x140b02480  bsmenu/tmenufactory.h:39
struct MenuManager;

extern MenuManager* BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;
extern unsigned char BSTSingletonSDMOpStaticBuffer_UI_QBuffer_cBuffer[];

MenuManager* UI_ctor(unsigned char* source);
void TMenuFactory_BarterMenu_g_pBarterMenuNameA_CreateMenu();
void UI_RegisterMenu(MenuManager* manager, const char* name, void (*create)(), void* context);

void* TMenuFactory_BarterMenu_g_pBarterMenuNameA_ctor(void* object, void* context)
{
    MenuManager* manager = BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;
    if (manager == NULL)
    {
        manager = UI_ctor(BSTSingletonSDMOpStaticBuffer_UI_QBuffer_cBuffer);
        BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer = manager;
    }
    UI_RegisterMenu(manager, "BarterMenu", TMenuFactory_BarterMenu_g_pBarterMenuNameA_CreateMenu, context);
    return object;
}

// @f4 0x140b02550
void InventoryUserUIInterface_ctor(void* apThis);

void* BarterMenuTentativeInventoryUIInterface_ctor(void* apThis)
{
	InventoryUserUIInterface_ctor(apThis);
	return apThis;
}

// @f4 0x140b02650  game/interface/UIMessageData.h:293
namespace ns_InventoryUpdateData_ctor {
extern "C" void UIMessage_ctor(void* self);
extern "C" int BSUntypedPointerHandle_21_5_hNull;

struct __declspec(novtable) UIMessage
{
    virtual void MessageVirtual();
    uint8_t m_auGap08[0x10];
    __forceinline UIMessage() { UIMessage_ctor(this); }
};

class TESBoundObject;
struct InventoryUpdateData : UIMessage
{
    uint32_t m_uField18;    // 0x18
    uint8_t  m_auGap1c[4];
    void*    m_pField20;    // 0x20

    InventoryUpdateData();
    virtual void UpdateVirtual();
};

InventoryUpdateData::InventoryUpdateData()
{
    m_uField18 = BSUntypedPointerHandle_21_5_hNull;
    void** slot = &m_pField20;
    *slot = NULL;
}
}   // namespace ns_InventoryUpdateData_ctor

// @f4 0x140b02780  bscore/BSTScatterTable.h:1024
namespace ns_BSTScatterTableBase_dtor_InventoryInterface {
struct TableEntry
{
    void* key;
    void* value;
    TableEntry* next;
};

struct EntryTable
{
    uint32_t unknown000;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFree;
    uint8_t unknown010[0x10];
    TableEntry* entries;
};

struct MemoryPool;

void BSTScatterTableKernel_NoOpFunctor_InventoryInterface(TableEntry* entry, void** value);
void InventoryInterface_Handle_dtor(TableEntry* entry);
void MemoryManager_UpdateInitState(MemoryPool* pool, int* initState);
void MemoryManager_Deallocate(MemoryPool* pool, void* memory, int flags);  // MemoryManager::Deallocate (src: CommonLibF4 id 1582181)

extern MemoryPool MemoryManager_Instance_cbuffer;  // g_mainHeap (src: F4SE 0.6.23 GameAPI.cpp)
extern int MemoryManager_Instance_uiinitFence;

inline void FreeMemory(void* memory)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, 0);
}

// Releases every used entry, frees the entry block and leaves the table empty.
void BSTScatterTableBase_dtor_InventoryInterface(EntryTable* table)
{
    TableEntry* entry = table->entries;
    if (entry != NULL)
    {
        uint32_t remaining = table->capacity;
        while (remaining-- > 0)
        {
            if (entry->next != NULL)
            {
                BSTScatterTableKernel_NoOpFunctor_InventoryInterface(entry, &entry->value);
                entry->next = NULL;
                InventoryInterface_Handle_dtor(entry);
            }
            ++entry;
        }

        FreeMemory(table->entries);
        table->capacity = 0;
        table->freeCount = 0;
        table->entries = NULL;
        table->lastFree = 0;
    }
    else
    {
        table->capacity = 0;
        table->freeCount = 0;
        table->lastFree = 0;
    }
}
}   // namespace ns_BSTScatterTableBase_dtor_InventoryInterface

// @f4 0x140b02850  bscore/BSTScatterTable.h:1024
namespace ns_BSTScatterTableBase_dtor_uint_int {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
void BSTScatterTableKernel_NoOpFunctor_uint_int(void* key, void* val);
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void BSTScatterTableBase_dtor_uint_int(uint8_t* self) {
    uint8_t* table = *reinterpret_cast<uint8_t**>(self + 0x20);
    if (table != nullptr) {
        uint32_t i = *reinterpret_cast<const uint32_t*>(self + 4);
        while (i != 0) {
            --i;
            if (*reinterpret_cast<void* const*>(table + 8) != nullptr) {
                BSTScatterTableKernel_NoOpFunctor_uint_int(table, table + 4);
                *reinterpret_cast<void**>(table + 8) = nullptr;
            }
            table += 0x10;
        }
        HeapFree(*reinterpret_cast<void**>(self + 0x20));
        *reinterpret_cast<uint64_t*>(self + 4) = 0;
        *reinterpret_cast<void**>(self + 0x20) = nullptr;
        *reinterpret_cast<uint32_t*>(self + 0xc) = 0;
        return;
    }
    *reinterpret_cast<uint64_t*>(self + 4) = 0;
    *reinterpret_cast<uint32_t*>(self + 0xc) = 0;
}
}   // namespace ns_BSTScatterTableBase_dtor_uint_int

// @f4 0x140b029d0
namespace ns_BarterMenuTentativeInventoryUIInterface_dtor {
// The BSTArray base destructors are not declared in the shared header yet.
void BSTArrayBase_dtor(void* p);
void BSTArrayHeapAllocator_dtor(void* p);
void BSTArray_InventoryUserUIInterfaceEntry_BSTArrayHeapAllocator_Clear(BSTArrayHeapAllocator* heap, bool release);
void BSTEventSource_InvInterfaceStateChangeEvent_dtor(void* self);

struct BarterMenuTentativeInventoryUIInterface {
    char unknown[0x60];
    BSTArrayHeapAllocator heap; // data and capacity of the array block
    uint32_t StackedEntriesA_iSize;             // number of elements in the array
};

void BarterMenuTentativeInventoryUIInterface_dtor(BarterMenuTentativeInventoryUIInterface* self)
{
    BSTArray_InventoryUserUIInterfaceEntry_BSTArrayHeapAllocator_Clear(&self->heap, true);
    BSTArrayBase_dtor(&self->StackedEntriesA_iSize);
    BSTArrayHeapAllocator_dtor(&self->heap);
    BSTEventSource_InvInterfaceStateChangeEvent_dtor(self);
}
}   // namespace ns_BarterMenuTentativeInventoryUIInterface_dtor

// @f4 0x140b02c40  bscore/bsthashmaputils.h:36
namespace ns_BSContainer_HashMapDeleter_operator_call_InventoryInterface {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

void BSTScatterTableBase_dtor_uint_int(char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t BSContainer_HashMapDeleter_operator_call_InventoryInterface(char* self, char* arg1, char* apItem)
{
    if (apItem != 0) {
        BSTScatterTableBase_dtor_uint_int((apItem + 0x8));
        int value2 = MemoryManager_Instance_uiinitFence;
        if (value2 != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(apItem, false);
    }
    return BSContainer::Continue;
}
}   // namespace ns_BSContainer_HashMapDeleter_operator_call_InventoryInterface

// @f4 0x140b02ce0  game/interface/menus/BarterMenu.cpp:129
namespace ns_nsBarterMenu_CancelTradeInProgressCallback_operator_call {
void BarterMenu_ClearTradingData(char*);
void ContainerMenuBase_SetMessageBoxMode(char*, uint32_t);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void nsBarterMenu_CancelTradeInProgressCallback_operator_call(char* arg0, uint8_t acButtonPressed)
{
    if (acButtonPressed == 0) {
        char* value1 = *reinterpret_cast<char**>((arg0 + 0x10));
        BarterMenu_ClearTradingData(value1);
    }
    char* value3 = *reinterpret_cast<char**>((arg0 + 0x10));
    ContainerMenuBase_SetMessageBoxMode(value3, 0);
}
}   // namespace ns_nsBarterMenu_CancelTradeInProgressCallback_operator_call

// @f4 0x140b02d10  game/interface/menus/BarterMenu.cpp:195
namespace ns_nsBarterMenu_ConfirmInvestmentCallback_operator_call {
void BarterMenu_CompleteInvestment(char*, uint32_t);
void ContainerMenuBase_SetMessageBoxMode(char*, uint32_t);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void nsBarterMenu_ConfirmInvestmentCallback_operator_call(char* arg0, uint8_t acButtonPressed)
{
    if (acButtonPressed == 0) {
        uint32_t value1 = *reinterpret_cast<uint32_t*>((arg0 + 0x18));
        char* value2 = *reinterpret_cast<char**>((arg0 + 0x10));
        BarterMenu_CompleteInvestment(value2, value1);
    }
    char* value4 = *reinterpret_cast<char**>((arg0 + 0x10));
    ContainerMenuBase_SetMessageBoxMode(value4, 0);
}
}   // namespace ns_nsBarterMenu_ConfirmInvestmentCallback_operator_call

// @f4 0x140b02d40  game/interface/menus/BarterMenu.cpp:151
namespace ns_nsBarterMenu_ConfirmTradeCallback_operator_call {
void BarterMenu_CompleteTrade(char*);
void ContainerMenuBase_SetMessageBoxMode(char*, uint32_t);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void nsBarterMenu_ConfirmTradeCallback_operator_call(char* arg0, uint8_t acButtonPressed)
{
    if (acButtonPressed == 0) {
        char* value1 = *reinterpret_cast<char**>((arg0 + 0x10));
        BarterMenu_CompleteTrade(value1);
    }
    char* value3 = *reinterpret_cast<char**>((arg0 + 0x10));
    ContainerMenuBase_SetMessageBoxMode(value3, 0);
    char* value5 = *reinterpret_cast<char**>((arg0 + 0x10));
    *((value5 + 0x578)) = 0;
}
}   // namespace ns_nsBarterMenu_ConfirmTradeCallback_operator_call

// @f4 0x140b02d80  game/interface/menus/BarterMenu.cpp:174
namespace ns_nsBarterMenu_HideMenuCallback_operator_call {
char* InterfaceStrings_QBarterMenu();
void UIMessageQueue_AddMessage(char*, char*, uint32_t);
void ContainerMenuBase_SetMessageBoxMode(char*, uint32_t);
extern char* BSTSingletonSDMBase_pinstanceS_UIMessageQueue;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void nsBarterMenu_HideMenuCallback_operator_call(char* arg0, uint8_t acButtonPressed)
{
    if (acButtonPressed == 0) {
        char* value1 = BSTSingletonSDMBase_pinstanceS_UIMessageQueue;
        char* result2 = InterfaceStrings_QBarterMenu();
        UIMessageQueue_AddMessage(value1, result2, UIMT_HIDE);
    }
    char* value4 = *reinterpret_cast<char**>((arg0 + 0x10));
    ContainerMenuBase_SetMessageBoxMode(value4, 0);
    char* value6 = *reinterpret_cast<char**>((arg0 + 0x10));
    *((value6 + 0x578)) = 0;
}
}   // namespace ns_nsBarterMenu_HideMenuCallback_operator_call

// @f4 0x140b02dd0  game/interface/menus/BarterMenu.cpp:67
namespace ns_nsBarterMenu_ValidFunc_operator_call {
class BSHandleRefObject {
public:
  virtual ~BSHandleRefObject() throw();
  virtual void DeleteThis() throw();
  long refCount;
  void Release() throw() {
    if (!(_InterlockedDecrement(&refCount) & 0x3ff))
      DeleteThis();
  }
};

template <class T> class NiPointer {
public:
  T *ptr;
  NiPointer() throw() : ptr(0) {}
  ~NiPointer() throw() {
    if (ptr)
      ptr->Release();
  }
};

template <unsigned IndexBits, unsigned AgeBits> class BSUntypedPointerHandle {
public:
  unsigned value;
};
template <class T, class Handle> class BSPointerHandle : public Handle {
public:
  bool operator==(const BSPointerHandle &rhs) const { return this->value == rhs.value; }
};

class TESBoundObject;
class TESObjectREFR;
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> ObjectRefHandle;
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
  ObjectRefHandle GetHandle() throw();
};
class Actor : public TESObjectREFR {
public:
  bool CalculateSellsBuysObject(TESBoundObject *apObject, bool abBuying, bool abStolen, bool abBypassStolenCheck,
                                bool abBypassKeywordCheck) throw();
};
class PlayerCharacter : public Actor {
public:
  bool IsFriendAnOwner(TESForm *apOwner, int aiValue) const throw();
};
extern PlayerCharacter *pPlayer_2;
static inline PlayerCharacter *GetPlayer() { return pPlayer_2; }

extern bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(const ObjectRefHandle &aHandle, NiPointer<TESObjectREFR> &spSmartPointerOut) throw();

class ExtraDataList {
public:
  TESForm *GetOwner() const throw();
};

class BGSInventoryItem {
public:
  class Stack {
  public:
    virtual ~Stack() throw();
    char stackData[0x8];
    Stack *pNextStack;
    ExtraDataList *pExtra;
  };
  TESBoundObject *pObject;
  Stack *pStackData;

  bool IsQuestObject(unsigned int auiStackID) const throw();
  int GetInventoryValue(unsigned int auiStackID, bool abScale) const throw();
  template <class F> __forceinline void FindValidStack(const F &arFunctor) const {
    Stack *pstack = pStackData;
    bool bstop = false;
    while (!bstop && pstack) {
      bstop = arFunctor(pstack);
      pstack = pstack->pNextStack;
    }
  }
};

namespace InventoryUserUIUtils {
bool IsValidItem(const BGSInventoryItem &arItem, unsigned int auiStackID) throw();
}

struct StolenCheck {
  bool &bitemIsStolen;
  const BGSInventoryItem &arItem;
  unsigned int &stackID;
  __forceinline StolenCheck(bool &abItemIsStolen, const BGSInventoryItem &aItem, unsigned int &aStackID)
      : bitemIsStolen(abItemIsStolen), arItem(aItem), stackID(aStackID) {}
  __forceinline bool operator()(BGSInventoryItem::Stack *apStack) const {
    TESForm *powner = apStack->pExtra->GetOwner();
    bitemIsStolen = powner && !GetPlayer()->IsFriendAnOwner(powner, arItem.GetInventoryValue(stackID++, false));
    return bitemIsStolen;
  }
};

class InventoryFilterFunc {
public:
  virtual bool operator()(const BGSInventoryItem &arItem, unsigned int aStackID) const = 0;
  ObjectRefHandle hInventoryRef;
};

namespace nsBarterMenu {
class ValidFunc : public InventoryFilterFunc {
public:
  virtual bool operator()(const BGSInventoryItem &arItem, unsigned int aStackID) const;
  char pad[0x8];
  Actor *pVendor;
};

// src: PC_PDB_2019 0x140b02dd0
bool ValidFunc::operator()(const BGSInventoryItem &arItem, unsigned int aStackID) const {
  if (!InventoryUserUIUtils::IsValidItem(arItem, aStackID) ||
      (hInventoryRef == pPlayer_2->GetHandle() && arItem.IsQuestObject(0)))
    return false;
  bool bitemIsStolen = false;
  unsigned int stackID = 0;
  StolenCheck check(bitemIsStolen, arItem, stackID);
  arItem.FindValidStack(check);
  NiPointer<TESObjectREFR> spinventoryRef;
  BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(hInventoryRef, spinventoryRef);
  return !pVendor || pVendor->CalculateSellsBuysObject(arItem.pObject, hInventoryRef == pPlayer_2->GetHandle(),
                                                       bitemIsStolen, false, false);
}
} // namespace nsBarterMenu
}   // namespace ns_nsBarterMenu_ValidFunc_operator_call

// @f4 0x140b02f70  game/interface/menus/BarterMenu.cpp:106
void BarterMenu_CompleteTrade(char*);
void ContainerMenuBase_SetMessageBoxMode(char*, uint32_t);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void nsBarterMenu_VendorCapsTooLowCallback_operator_call(char* arg0, uint8_t arg1)
{
    if (arg1 == 0) {
        char* value1 = *reinterpret_cast<char**>((arg0 + 0x10));
        BarterMenu_CompleteTrade(value1);
    }
    char* value3 = *reinterpret_cast<char**>((arg0 + 0x10));
    ContainerMenuBase_SetMessageBoxMode(value3, 0);
    char* value5 = *reinterpret_cast<char**>((arg0 + 0x10));
    *((value5 + 0x578)) = 0;
}

// @f4 0x140b02fd0
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_InventoryInterface {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void InventoryInterface_Handle_dtor(void*, int);

void* BSTScatterTableEntry_scalar_deleting_dtor_InventoryInterface(void* apArg1, int apArg2)
{
    *(void**)((char*)apArg1 + 0x10) = 0;
    InventoryInterface_Handle_dtor(apArg1, apArg2);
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
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_InventoryInterface

// @f4 0x140b03030
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_int_BSTScatterTableDefaultKVStorage {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* BSTScatterTableEntry_scalar_deleting_dtor_int_BSTScatterTableDefaultKVStorage(void** self, uint32_t flags) {
    self[1] = nullptr;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_int_BSTScatterTableDefaultKVStorage

// @f4 0x140b03080
extern "C" void BarterMenu_dtor(void *obj);

extern "C" AllocatorStub *Scaleform_Memory_pGlobalHeap;

struct ObjectStub
{
    // src: reasoned name - runs the base teardown and then, when the flag asks, returns the block to the global allocator.
    void *BarterMenu_scalar_deleting_dtor(unsigned int flag);
};

void *ObjectStub::BarterMenu_scalar_deleting_dtor(unsigned int flag)
{
    BarterMenu_dtor(this);

    if (flag & 1)
        Scaleform_Memory_pGlobalHeap->Free(this);

    return this;
}

// @f4 0x140b030c0
namespace ns_nsBarterMenu_CancelTradeInProgressCallback_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed


// src: RTTI (.?AVIMessageBoxCallback@@)
class IMessageBoxCallback : public BSIntrusiveRefCounted {
public:
    virtual ~IMessageBoxCallback() {}
};

// src: RTTI (.?AVCancelTradeInProgressCallback@nsBarterMenu@@)
namespace nsBarterMenu {
    class CancelTradeInProgressCallback : public IMessageBoxCallback {
    public:
        virtual ~CancelTradeInProgressCallback() {}
    };
}

// src: RTTI (slot 0 of nsBarterMenu::CancelTradeInProgressCallback's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(nsBarterMenu::CancelTradeInProgressCallback* object, unsigned int flags)
{
    object->nsBarterMenu::CancelTradeInProgressCallback::~CancelTradeInProgressCallback();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_nsBarterMenu_CancelTradeInProgressCallback_scalar_deleting_dtor

// @f4 0x140b03110
namespace ns_nsBarterMenu_ConfirmInvestmentCallback_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed


// src: RTTI (.?AVIMessageBoxCallback@@)
class IMessageBoxCallback : public BSIntrusiveRefCounted {
public:
    virtual ~IMessageBoxCallback() {}
};

// src: RTTI (.?AVConfirmInvestmentCallback@nsBarterMenu@@)
namespace nsBarterMenu {
    class ConfirmInvestmentCallback : public IMessageBoxCallback {
    public:
        virtual ~ConfirmInvestmentCallback() {}
    };
}

// src: RTTI (slot 0 of nsBarterMenu::ConfirmInvestmentCallback's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(nsBarterMenu::ConfirmInvestmentCallback* object, unsigned int flags)
{
    object->nsBarterMenu::ConfirmInvestmentCallback::~ConfirmInvestmentCallback();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_nsBarterMenu_ConfirmInvestmentCallback_scalar_deleting_dtor

// @f4 0x140b03160
namespace ns_nsBarterMenu_ConfirmTradeCallback_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed


// src: RTTI (.?AVIMessageBoxCallback@@)
class IMessageBoxCallback : public BSIntrusiveRefCounted {
public:
    virtual ~IMessageBoxCallback() {}
};

// src: RTTI (.?AVConfirmTradeCallback@nsBarterMenu@@)
namespace nsBarterMenu {
    class ConfirmTradeCallback : public IMessageBoxCallback {
    public:
        virtual ~ConfirmTradeCallback() {}
    };
}

// src: RTTI (slot 0 of nsBarterMenu::ConfirmTradeCallback's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(nsBarterMenu::ConfirmTradeCallback* object, unsigned int flags)
{
    object->nsBarterMenu::ConfirmTradeCallback::~ConfirmTradeCallback();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_nsBarterMenu_ConfirmTradeCallback_scalar_deleting_dtor

// @f4 0x140b031b0
namespace ns_nsBarterMenu_HideMenuCallback_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed


// src: RTTI (.?AVIMessageBoxCallback@@)
class IMessageBoxCallback : public BSIntrusiveRefCounted {
public:
    virtual ~IMessageBoxCallback() {}
};

// src: RTTI (.?AVHideMenuCallback@nsBarterMenu@@)
namespace nsBarterMenu {
    class HideMenuCallback : public IMessageBoxCallback {
    public:
        virtual ~HideMenuCallback() {}
    };
}

// src: RTTI (slot 0 of nsBarterMenu::HideMenuCallback's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(nsBarterMenu::HideMenuCallback* object, unsigned int flags)
{
    object->nsBarterMenu::HideMenuCallback::~HideMenuCallback();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_nsBarterMenu_HideMenuCallback_scalar_deleting_dtor

// @f4 0x140b03200
namespace ns_InventoryUpdateData_scalar_deleting_dtor {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

// The base class destructor, called on this object.
void UIMessage_dtor(void* object);

// src: RTTI (IUIMessageData, vtable slot 0 is its scalar deleting destructor)
class IUIMessageData
{
public:
	virtual ~IUIMessageData() { UIMessage_dtor(this); }

	void* InventoryUpdateData_scalar_deleting_dtor(unsigned int flags);
};

void* IUIMessageData::InventoryUpdateData_scalar_deleting_dtor(unsigned int flags)
{
	this->IUIMessageData::~IUIMessageData();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_InventoryUpdateData_scalar_deleting_dtor

// @f4 0x140b03260
namespace ns_BarterMenu_ItemBarterData_scalar_deleting_dtor {
// The shared scrap heap and its one-time initialisation state.
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" char MemoryManager_Instance_cbuffer;

// Releases a reference held by the sub-object at offset 8.
extern "C" void BSTScatterTableBase_dtor_uint_int(void* subObject, uint32_t flags);
// Ensures the shared scrap heap is initialised.
extern "C" void MemoryManager_UpdateInitState(void* heap, uint32_t* state);
// Frees a block back to the shared scrap heap.
extern "C" void MemoryManager_Deallocate(void* heap, void* block, uint32_t alignment);

struct SubObject {
    void* unk00;
};

struct ItemBarterData {
    void* unk00;
    SubObject subObject;
};

// Releases references on self and, when requested, frees it from the scrap heap.
ItemBarterData* BarterMenu_ItemBarterData_scalar_deleting_dtor(ItemBarterData* self, uint32_t flags)
{
    BSTScatterTableBase_dtor_uint_int(&self->subObject, flags);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, self, 0);
    }
    return self;
}
}   // namespace ns_BarterMenu_ItemBarterData_scalar_deleting_dtor

// @f4 0x140b032c0
namespace ns_OpenBarterMenuMessage_scalar_deleting_dtor {
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager*, int32_t*);
void MemoryManager_Deallocate(MemoryManager*, void*, bool);

class IUIMessageData;
void UIMessage_dtor(IUIMessageData*) throw();

class IUIMessageData
{
public:
    virtual ~IUIMessageData() throw() { UIMessage_dtor(this); }
    IUIMessageData* OpenBarterMenuMessage_scalar_deleting_dtor(uint32_t flags);
};

IUIMessageData* IUIMessageData::OpenBarterMenuMessage_scalar_deleting_dtor(uint32_t flags)
{
    this->IUIMessageData::~IUIMessageData();
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_OpenBarterMenuMessage_scalar_deleting_dtor

// @f4 0x140b03320
namespace ns_nsBarterMenu_VendorCapsTooLowCallback_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed


// src: RTTI (.?AVIMessageBoxCallback@@)
class IMessageBoxCallback : public BSIntrusiveRefCounted {
public:
    virtual ~IMessageBoxCallback() {}
};

// src: RTTI (.?AVVendorCapsTooLowCallback@nsBarterMenu@@)
namespace nsBarterMenu {
    class VendorCapsTooLowCallback : public IMessageBoxCallback {
    public:
        virtual ~VendorCapsTooLowCallback() {}
    };
}

// src: RTTI (slot 0 of nsBarterMenu::VendorCapsTooLowCallback's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(nsBarterMenu::VendorCapsTooLowCallback* object, unsigned int flags)
{
    object->nsBarterMenu::VendorCapsTooLowCallback::~VendorCapsTooLowCallback();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_nsBarterMenu_VendorCapsTooLowCallback_scalar_deleting_dtor

// @f4 0x140b03390  bscore/BSTScatterTable.h:1665
namespace ns_BSTScatterTableHeapAllocator_Allocate_InventoryInterface {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_InventoryInterface(ArrayAllocator*, uint32_t auiCount)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    const size_t elementSize = 24;
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, auiCount * elementSize, 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_InventoryInterface

// @f4 0x140b033e0  bscore/BSTScatterTable.h:1665
namespace ns_BSTScatterTableHeapAllocator_Allocate_int_BSTScatterTableDefaultKVStorage {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_int_BSTScatterTableDefaultKVStorage(ArrayAllocator*, uint32_t auiCount)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    const size_t elementSize = 16;
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, auiCount * elementSize, 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_int_BSTScatterTableDefaultKVStorage

// @f4 0x140b034f0  bscore/BSTScatterTable.h:209
namespace ns_BSTScatterTableKernel_ConstructEntry_InventoryInterface {
void InventoryInterface_Handle_ctor_BGSInventoryInterface(ChainTarget* target, void* key);

// Stores the key, links the target and copies the value the caller points at.
void BSTScatterTableKernel_ConstructEntry_InventoryInterface(ChainTarget* apEntry, void* apNext, void* aKey, void** aValue)
{
    if (apEntry == 0)
        return;
    InventoryInterface_Handle_ctor_BGSInventoryInterface(apEntry, aKey);
    apEntry->unk08 = *aValue;
    apEntry->unk10 = apNext;
}
}   // namespace ns_BSTScatterTableKernel_ConstructEntry_InventoryInterface

// @f4 0x140b035f0  bscore/BSTScatterTable.h:1666
namespace ns_BSTScatterTableHeapAllocator_Deallocate_InventoryInterface {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_InventoryInterface(void*, void* apBlock)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, apBlock, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_InventoryInterface

// @f4 0x140b03630  bscore/BSTScatterTable.h:1666
namespace ns_BSTScatterTableHeapAllocator_Deallocate_uint_int {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_uint_int(void*, void* apBlock)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, apBlock, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_uint_int

// @f4 0x140b03740  bscore/BSTScatterTable.h:301
namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_InventoryInterface_Handle_BarterMenu_2 {
struct TableEntry {
    uint32_t key;
    uint32_t pad04;
    uint64_t value;
    TableEntry* next;
};

struct HashTable {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t m_next;
    TableEntry* sentinel;

    TableEntry* BSTScatterTableKernel_GetAt_BSTScatterTableTraits_InventoryInterface_Handle_BarterMenu_2(TableEntry* table, uint32_t hash, const uint32_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::BSTScatterTableKernel_GetAt_BSTScatterTableTraits_InventoryInterface_Handle_BarterMenu_2(TableEntry* apTable, uint32_t aHashValue, const uint32_t& aKey) const {
    TableEntry* res = 0;
    if (apTable) {
        TableEntry* entry = &apTable[aHashValue & (capacity - 1)];
        if (entry && entry->next) {
            uint32_t k = aKey;
            do {
                if (entry->key == k) {
                    res = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
    }
    return res;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_InventoryInterface_Handle_BarterMenu_2

// @f4 0x140b037f0  bscore/BSTScatterTable.h:1133
namespace ns_BSTScatterTableBase_GetAtImpl_InventoryInterface {
void BSCRC32_GenerateCRC_2(uint32_t* a_result, uint32_t a_key, uint32_t a_seed);

struct HashMap
{
    uint32_t unk00;
    uint32_t capacity;
    uint32_t unk08;
    uint32_t unk0C;
    HashMapEntry* sentinel;
    uint64_t unk18;
    HashMapEntry* entries;
};

bool BSTScatterTableBase_GetAtImpl_InventoryInterface(const HashMap* a_map, const uint32_t& aKey, void*& aValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, aKey, 0);

    const HashMapEntry* found = 0;
    if (a_map->entries) {
        const HashMapEntry* entry = &a_map->entries[hash & (a_map->capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == aKey) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != a_map->sentinel);
        }
    }

    bool result = found != 0;
    if (result) {
        aValue = found->value;
    }
    return result;
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_InventoryInterface

// @f4 0x140b03880  bscore/BSTScatterTable.h:1133
extern void BSCRC32_GenerateCRC_2(uint32_t* outHash, uint32_t key, uint32_t seed);

bool BSTScatterTableBase_GetAtImpl_uint_int(const void* table, const uint32_t* key, uint32_t* outValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, *key, 0);

    const uint8_t* base = static_cast<const uint8_t*>(table);
    const uint8_t* entries = *reinterpret_cast<const uint8_t* const*>(base + 0x20);
    const uint8_t* found = nullptr;

    if (entries != nullptr) {
        uint32_t capacity = *reinterpret_cast<const uint32_t*>(base + 0x4);
        const uint8_t* entry = entries + (static_cast<size_t>(hash & (capacity - 1)) << 4);
        if (entry != nullptr && *reinterpret_cast<const uint8_t* const*>(entry + 0x8) != nullptr) {
            do {
                if (*reinterpret_cast<const uint32_t*>(entry) == *key) {
                    found = entry;
                    break;
                }
                entry = *reinterpret_cast<const uint8_t* const*>(entry + 0x8);
            } while (entry != nullptr && entry != *reinterpret_cast<const uint8_t* const*>(base + 0x10));
        }
    }

    bool ok = (found != nullptr);
    if (ok) {
        *outValue = *reinterpret_cast<const uint32_t*>(found + 0x4);
    }
    return ok;
}

// @f4 0x140b03920  game/interface/menus/BarterMenu.h:89
namespace ns_BarterMenu_ItemBarterData_GetBarterQuantity {
namespace BSCRC32
{
    void GenerateCRC(unsigned int& uiCRC, unsigned __int64 uiData, unsigned int uiSeed);
    void GenerateCRC(unsigned int& uiCRC, unsigned int uiData, unsigned int uiSeed);
}

namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

template <class T1, class T2>
struct BSTTuple
{
    T1 first;
    T2 second;
};

template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
    unsigned int operator()(const Key& kKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, kKey, 0);
        return uiHash;
    }
};

template <class Key, class Value, class Storage, class HashPolicy, class Allocator, unsigned int N>
struct BSTScatterTableTraits
{
    typedef Key key_type;
    typedef Value value_type;
    typedef BSTScatterTableEntry<Key, Value, Storage> entry_type;
    typedef HashPolicy hash_policy;
};

// src: modding community (layout)
template <class Traits>
class BSTScatterTableBase
{
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::value_type value_type;
    typedef typename Traits::entry_type entry_type;

    bool QContainsKey(const key_type& kKey) const { return QContainsKeyImpl(kKey); }
    template <class V>
    bool GetValue(const key_type& kKey, V& rValue) const { return GetValueImpl(kKey, typename Traits::hash_policy()(kKey), rValue); }
    entry_type* GetEntry(const key_type& kKey) const { return FindImpl(kKey); }

    class const_iterator
    {
    public:
        const_iterator(entry_type* apData, unsigned int auiCapacity) : pEntry(0), pEnd(0)
        {
            if (apData)
            {
                pEntry = apData;
                pEnd = apData + auiCapacity;
                while (!Done())
                    ++pEntry;
            }
        }
        // The end position.
        explicit const_iterator(entry_type* apEntry) : pEntry(apEntry), pEnd(apEntry) {}
        bool Done() const { return pEntry >= pEnd || pEntry->pNext; }
        const_iterator& operator++()
        {
            do
            {
                ++pEntry;
            } while (pEntry < pEnd && !pEntry->pNext);
            return *this;
        }
        bool operator!=(const const_iterator& rhs) const { return pEntry != rhs.pEntry; }
        entry_type& operator*() const { return *pEntry; }
        entry_type* operator->() const { return pEntry; }
        entry_type* pEntry;
        entry_type* pEnd;
    };
    const_iterator begin() const { return const_iterator(pEntries, uiCapacity); }
    const_iterator end() const { return const_iterator(pEntries ? pEntries + uiCapacity : 0); }
    unsigned int QSize() const { return uiCapacity - uiFree; }

protected:
    entry_type* FindImpl(const key_type& kKey, unsigned int uiHash) const
    {
        entry_type* pFound = 0;
        if (pEntries)
        {
            entry_type* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
            if (pEntry && pEntry->pNext)
            {
                do
                {
                    if (pEntry->kKey == kKey)
                    {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                    if (!pEntry)
                        break;
                } while (pEntry != pSentinel);
            }
        }
        return pFound;
    }

    bool QContainsKeyImpl(const key_type& kKey) const;

public:
    // Visit every value until the functor stops.
    template <class F>
    void ForEachImpl(F& aFunctor) const
    {
        const_iterator it = begin();
        const_iterator itEnd = end();
        BSContainer::ForEachResult eResult = BSContainer::kContinue;
        for (; it != itEnd && eResult == BSContainer::kContinue; ++it)
            eResult = aFunctor(it->kKey, it->kValue);
    }

    template <class V>
    bool GetValueImpl(const key_type& kKey, unsigned int uiHash, V& rValue) const
    {
        entry_type* pEntry = FindImpl(kKey, uiHash);
        bool bFound = pEntry ? true : false;
        if (bFound)
            rValue = pEntry->kValue;
        return bFound;
    }

    unsigned int uiPad00;
    unsigned int uiCapacity;
    unsigned int uiFree;
    unsigned int uiGood;
    entry_type* pSentinel;
    unsigned __int64 uiAllocatorPad;
    entry_type* pEntries;
};

template <class Traits>
inline bool BSTScatterTableBase<Traits>::QContainsKeyImpl(const key_type& kKey) const
{
    unsigned int uiHash = typename Traits::hash_policy()(kKey);
    entry_type* pFound = 0;
    if (pEntries)
    {
        entry_type* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
        if (pEntry && pEntry->pNext)
        {
            do
            {
                if (pEntry->kKey == kKey)
                {
                    pFound = pEntry;
                    break;
                }
                pEntry = pEntry->pNext;
                if (!pEntry)
                    break;
            } while (pEntry != pSentinel);
        }
    }
    return pFound ? true : false;
}

struct BSTDefaultScatterTable;

// The scatter table sits at +8: MSVC gives the second empty base a byte, padded to the table's alignment.
template <class Key, class Value, class Table>
class BSTHashMap : public BSTScatterTableDefaultHashPolicy<Key>, public BSTScatterTableDefaultKVStorage,
                   public BSTScatterTableBase<BSTScatterTableTraits<Key, Value, BSTScatterTableDefaultKVStorage,
                                                                    BSTScatterTableDefaultHashPolicy<Key>,
                                                                    BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> >,
                                                                    8> >
{
};

struct BSTDefaultScatterTable;

class BarterMenu
{
public:
    struct ItemBarterData
    {
        int GetBarterQuantity() const;

        BSTHashMap<unsigned int, int, BSTDefaultScatterTable> StackQuantityMap;
        unsigned int CapsOwedByPlayer;
    };
};

// src: PC_PDB_2019 0x140b03920
int BarterMenu::ItemBarterData::GetBarterQuantity() const
{
    int iQuantity = 0;
    for (BSTHashMap<unsigned int, int, BSTDefaultScatterTable>::const_iterator it = StackQuantityMap.begin(), itEnd = StackQuantityMap.end(); it != itEnd; ++it)
        iQuantity += it->kValue;
    return iQuantity;
}
}   // namespace ns_BarterMenu_ItemBarterData_GetBarterQuantity

// @f4 0x140b03990  Scaleform/src/gfx/gfx_player.h:924
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint8_t unk10;
};

unsigned int Scaleform_GFx_Value_GetBool(UnkObject* self) {
    return self->unk10;
}

// @f4 0x140b039a0  shared/misc/BGSInventoryItem.h:234
namespace ns_BGSInventoryItem_GetInventoryValue_ushort {
// BGSInventoryItem_GetInventoryValue_uint: receives the forwarded first argument and the zero-extended second.
int BGSInventoryItem_GetInventoryValue_uint(int a, unsigned int b);

// BGSInventoryItem_GetInventoryValue_ushort: forwards its first argument unchanged, truncates its second
// argument to an unsigned short, and tails into BGSInventoryItem_GetInventoryValue_uint.
int BGSInventoryItem_GetInventoryValue_ushort(int a, int ausStackID) {
    return BGSInventoryItem_GetInventoryValue_uint(a, (unsigned short)ausStackID);
}
}   // namespace ns_BGSInventoryItem_GetInventoryValue_ushort

// @f4 0x140b039b0  bscore/BSTScatterTable.h:236
namespace ns_BSTScatterTableKernel_GetNewEntry_InventoryInterface {
// The same machine code as BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,IBSTCreator<IProcedure>*,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTStaticHashMapBase<BSFixedString,IBSTCreator<IProcedure>*,256,BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<BSFixedString,IBSTCreator<IProcedure>*,BSTScatterTableDefaultKVStorage>>,256>>::GetNewEntry(BSTScatterTableEntry<BSFixedString,IBSTCreator<IProcedure>*,BSTScatterTableDefaultKVStorage>*) (0x140011ca0); the declarations below are named after that copy's types.

// BSTScatterTableKernel for keys BSFixedString and values IBSTCreator<IProcedure>*: the counts of a hash table.
struct BSFixedStringIBSTCreatorIProcedureEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BSFixedStringIBSTCreatorIProcedureEntry* BSTScatterTableKernel_GetNewEntry_InventoryInterface(BSFixedStringIBSTCreatorIProcedureEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BSFixedStringIBSTCreatorIProcedureEntry* BSFixedStringIBSTCreatorIProcedureEntryKernel::BSTScatterTableKernel_GetNewEntry_InventoryInterface(BSFixedStringIBSTCreatorIProcedureEntry* apTable)
{
    BSFixedStringIBSTCreatorIProcedureEntry* entry = nullptr;
    if (freeCount) {
        uint32_t mask = capacity - 1;
        do {
            freeIndex = (freeIndex - 1) & mask;
            if (!apTable[freeIndex].next) {
                entry = &apTable[freeIndex];
            }
        } while (!entry);
        --freeCount;
    }
    return entry;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_InventoryInterface

// @f4 0x140b03a10  bscore/BSTScatterTable.h:236
namespace ns_BSTScatterTableKernel_GetNewEntry_uint_int {
struct HashEntry
{
    uint64_t value;     // 00
    HashEntry* next;    // 08
};

struct HashTable
{
    uint32_t unk00;       // 00
    uint32_t capacity;    // 04
    uint32_t freeCount;   // 08
    uint32_t freeOffset;  // 0C
};

// Finds an unused entry in the table's storage, scanning down from the last free slot.
HashEntry* BSTScatterTableKernel_GetNewEntry_uint_int(HashTable* table, HashEntry* apTable)
{
    HashEntry* result = 0;
    if (table->freeCount != 0) {
        uint32_t mask = table->capacity - 1;
        do {
            table->freeOffset = (table->freeOffset - 1) & mask;
            HashEntry* entry = &apTable[table->freeOffset];
            if (entry->next == 0) {
                result = entry;
            }
        } while (result == 0);
        --table->freeCount;
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_uint_int

// @f4 0x140b03a60  bscore/BSTScatterTable.h:171
// addr: 0x140cd2190
// src: reasoned name

struct Node {
    char pad[0x10];
    void* field10;
};

Node* BSTScatterTableKernel_GetOccupied_InventoryInterface(Node* cur, Node* end)
{
    auto keepGoing = [](Node* c, Node* e) {
        return c < e && c->field10 == nullptr;
    };
    while (keepGoing(cur, end))
        cur = (Node*)((char*)cur + 0x18);
    return cur;
}

// @f4 0x140b03a80  bscore/BSTScatterTable.h:171
namespace ns_BSTScatterTableKernel_GetOccupied_uint_int {
// 16-byte scatter-table entry: an entry is in use when its chain link is set.
struct ScatterEntry
{
    void* value;         // 00
    ScatterEntry* next;  // 08
};

// Returns the first entry in [entry, end) that is in use, or end.
ScatterEntry* BSTScatterTableKernel_GetOccupied_uint_int(ScatterEntry* apStart, ScatterEntry* apEnd)
{
    bool found = false;
    while (!found && apStart < apEnd)
    {
        if (apStart->next)
            found = true;
        else
            ++apStart;
    }
    return apStart;
}
}   // namespace ns_BSTScatterTableKernel_GetOccupied_uint_int

// @f4 0x140b03aa0  bscore/BSTScatterTable.h:1634
namespace ns_BSTScatterTableDefaultHashPolicy_InventoryInterface_Handle_Hash {
void BSCRC32_GenerateCRC_2(int* apOut, int aiA, int aiB);

int BSTScatterTableDefaultHashPolicy_InventoryInterface_Handle_Hash(void* apThis, int* aKey)
{
	int iResult;
	BSCRC32_GenerateCRC_2(&iResult, *aKey, 0);
	return iResult;
}
}   // namespace ns_BSTScatterTableDefaultHashPolicy_InventoryInterface_Handle_Hash

// @f4 0x140b03b60  bscore/bstsingleton.h:184
namespace ns_BSTSingletonSDM_UI_BSTSingletonSDMOpStaticBuffer_InitSDM {
struct Singleton;
struct SingletonSource;
extern Singleton* BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;
extern SingletonSource BSTSingletonSDMOpStaticBuffer_UI_QBuffer_cBuffer;
Singleton* UI_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDM_UI_BSTSingletonSDMOpStaticBuffer_InitSDM()
{
    if (!BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer)
        BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer = UI_ctor(&BSTSingletonSDMOpStaticBuffer_UI_QBuffer_cBuffer);
}
}   // namespace ns_BSTSingletonSDM_UI_BSTSingletonSDMOpStaticBuffer_InitSDM

// @f4 0x140b03b90  bscore/bstsingleton.h:101
namespace ns_BSTSingletonSDMBase_InitSDM_UI_BSTSingletonSDMOpStaticBuffer {
struct Singleton;
struct SingletonSource;
extern Singleton* BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;
extern SingletonSource BSTSingletonSDMOpStaticBuffer_UI_QBuffer_cBuffer;
Singleton* UI_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDMBase_InitSDM_UI_BSTSingletonSDMOpStaticBuffer()
{
    if (!BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer)
        BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer = UI_ctor(&BSTSingletonSDMOpStaticBuffer_UI_QBuffer_cBuffer);
}
}   // namespace ns_BSTSingletonSDMBase_InitSDM_UI_BSTSingletonSDMOpStaticBuffer

// @f4 0x140b03cb0  Scaleform/src/gfx/gfx_player.h:1018
namespace ns_Scaleform_GFx_Value_Invoke_BarterMenu {
void Scaleform_GFx_Value_ObjectInterface_Invoke(char*, char*, char*, char*, char*, char*, uint8_t);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void Scaleform_GFx_Value_Invoke_BarterMenu(char* self, char* name, char* presult)
{
    uint32_t value1 = *reinterpret_cast<uint32_t*>((self + 0x8));
    char* value2 = *reinterpret_cast<char**>((self + 0x10));
    char* value3 = *reinterpret_cast<char**>(self);
    uint32_t value4 = value1 & 0x8f;
    bool value5 = value4 == 0xA;
    Scaleform_GFx_Value_ObjectInterface_Invoke(value3, value2, presult, name, 0, 0, value5);
}
}   // namespace ns_Scaleform_GFx_Value_Invoke_BarterMenu

// @f4 0x140b03cf0  Scaleform/src/gfx/gfx_player.h:1011
namespace ns_Scaleform_GFx_Value_Invoke_uint64 {
// Runs the operation on the two objects.  src: reasoned name
extern "C" void Scaleform_GFx_Value_ObjectInterface_Invoke(void* a0, void* a1, void* a3, void* a2, void* a4, void* a5, bool aFlag);

// The owner.  src: reasoned name
struct Value
{
    void* pObjectInterface;           // 0x00
    unsigned int Type;    // 0x08
    char pad00c[0x04];
    void* mValue;          // 0x10
    void Invoke(void* name, void* presult, void* pargs, void* nargs);
};

// Runs the operation with the state flag.
// src: reasoned name
void Value::Invoke(void* name, void* presult, void* pargs, void* nargs)
{
    bool flag = (Type & 0x8f) == 0xa;
    Scaleform_GFx_Value_ObjectInterface_Invoke(pObjectInterface, mValue, presult, name, pargs, nargs, flag);
}
}   // namespace ns_Scaleform_GFx_Value_Invoke_uint64

// @f4 0x140b03d40  bscore/BSTArray.inl:1478
// src: REASONED chooses inline or heap data using the storage flag, then moves the requested elements.
void MoveInlineArrayItemsOfSize2(uint8_t* array, uint32_t dest, uint32_t source, uint32_t count) {
    void* items = (*reinterpret_cast<const uint32_t*>(array) & 0x80000000u)
        ? array + 8 : *reinterpret_cast<void**>(array + 8);
    reinterpret_cast<BSTArrayBase*>(array + 0x10)->MoveItems(items, dest, source, count, 0x2);
}

// @f4 0x140b03d80  bscore/BSTScatterTable.h:148
namespace ns_BSTScatterTableKernel_NoOpFunctor_InventoryInterface {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_InventoryInterface()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_InventoryInterface

// @f4 0x140b03d90  bscore/BSTScatterTable.h:148
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_uint_int()
{
}

// @f4 0x140b03da0  bsmenu/IMenu.h:78
namespace ns_IMenu_PostDisplay {
class BarterMenu;

// src: RTTI (slot 6 of BarterMenu's vtable, shared with 54 other vtables); the function's name is not known. It does nothing (an empty virtual function).
void IMenu_PostDisplay(BarterMenu* object)
{
}
}   // namespace ns_IMenu_PostDisplay

// @f4 0x140b03db0  bscore/bstsingleton.h:212
namespace ns_BSTSingletonSDMOpStaticBuffer_UI_QBuffer {
extern char BSTSingletonSDMOpStaticBuffer_UI_QBuffer_cBuffer;

class BGSProcedureRangeExecState
{
public:
    const void* BSTSingletonSDMOpStaticBuffer_UI_QBuffer() const;
};

const void* BGSProcedureRangeExecState::BSTSingletonSDMOpStaticBuffer_UI_QBuffer() const
{
    return &BSTSingletonSDMOpStaticBuffer_UI_QBuffer_cBuffer;
}
}   // namespace ns_BSTSingletonSDMOpStaticBuffer_UI_QBuffer

// @f4 0x140b03dc0  bsdevices/UserEventDefines.h:107
namespace ns_UserEvents_QCancel {
extern int UserEvents_QCancel_local_static_guard;
extern unsigned char UserEvents_QCancel_CancelStr[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_UserEvents_QCancel_CancelStr();

void* UserEvents_QCancel()
{
    if ((UserEvents_QCancel_local_static_guard & 1) == 0)
    {
        UserEvents_QCancel_local_static_guard = UserEvents_QCancel_local_static_guard | 1;
        BSFixedString_ctor_char(UserEvents_QCancel_CancelStr, "Cancel");
        atexit_atonexit(atexit_UserEvents_QCancel_CancelStr);
    }
    return UserEvents_QCancel_CancelStr;
}
}   // namespace ns_UserEvents_QCancel

// @f4 0x140b03e80  bsdevices/UserEventDefines.h:133
namespace ns_UserEvents_QL3 {
extern int UserEvents_QL3_local_static_guard;
extern unsigned char UserEvents_QL3_L3Str[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_UserEvents_QL3_L3Str();

void* UserEvents_QL3()
{
    if ((UserEvents_QL3_local_static_guard & 1) == 0)
    {
        UserEvents_QL3_local_static_guard = UserEvents_QL3_local_static_guard | 1;
        BSFixedString_ctor_char(UserEvents_QL3_L3Str, "L3");
        atexit_atonexit(atexit_UserEvents_QL3_L3Str);
    }
    return UserEvents_QL3_L3Str;
}
}   // namespace ns_UserEvents_QL3

// @f4 0x140b03ef0  bsdevices/UserEventDefines.h:196
namespace ns_UserEvents_QR3 {
extern int UserEvents_QR3_local_static_guard;
extern unsigned char UserEvents_QR3_R3Str[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_UserEvents_QR3_R3Str();

void* UserEvents_QR3()
{
    if ((UserEvents_QR3_local_static_guard & 1) == 0)
    {
        UserEvents_QR3_local_static_guard = UserEvents_QR3_local_static_guard | 1;
        BSFixedString_ctor_char(UserEvents_QR3_R3Str, "R3");
        atexit_atonexit(atexit_UserEvents_QR3_R3Str);
    }
    return UserEvents_QR3_R3Str;
}
}   // namespace ns_UserEvents_QR3

// @f4 0x140b03f50  bsdevices/UserEventDefines.h:194
namespace ns_UserEvents_QRShoulder {
extern int UserEvents_QRShoulder_local_static_guard;
extern unsigned char UserEvents_QRShoulder_RShoulderStr[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_UserEvents_QRShoulder_RShoulderStr();

void* UserEvents_QRShoulder()
{
    if ((UserEvents_QRShoulder_local_static_guard & 1) == 0)
    {
        UserEvents_QRShoulder_local_static_guard = UserEvents_QRShoulder_local_static_guard | 1;
        BSFixedString_ctor_char(UserEvents_QRShoulder_RShoulderStr, "RShoulder");
        atexit_atonexit(atexit_UserEvents_QRShoulder_RShoulderStr);
    }
    return UserEvents_QRShoulder_RShoulderStr;
}
}   // namespace ns_UserEvents_QRShoulder

// @f4 0x140b04080  bsdevices/UserEventDefines.h:214
namespace ns_UserEvents_QXButton {
extern int UserEvents_QXButton_local_static_guard;
extern unsigned char UserEvents_QXButton_XButtonStr[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_UserEvents_QXButton_XButtonStr();

void* UserEvents_QXButton()
{
    if ((UserEvents_QXButton_local_static_guard & 1) == 0)
    {
        UserEvents_QXButton_local_static_guard = UserEvents_QXButton_local_static_guard | 1;
        BSFixedString_ctor_char(UserEvents_QXButton_XButtonStr, "XButton");
        atexit_atonexit(atexit_UserEvents_QXButton_XButtonStr);
    }
    return UserEvents_QXButton_XButtonStr;
}
}   // namespace ns_UserEvents_QXButton

// @f4 0x140b040e0  bsdevices/UserEventDefines.h:215
namespace ns_UserEvents_QYButton {
extern int UserEvents_QYButton_local_static_guard;
extern unsigned char UserEvents_QYButton_YButtonStr[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_UserEvents_QYButton_YButtonStr();

void* UserEvents_QYButton()
{
    if ((UserEvents_QYButton_local_static_guard & 1) == 0)
    {
        UserEvents_QYButton_local_static_guard = UserEvents_QYButton_local_static_guard | 1;
        BSFixedString_ctor_char(UserEvents_QYButton_YButtonStr, "YButton");
        atexit_atonexit(atexit_UserEvents_QYButton_YButtonStr);
    }
    return UserEvents_QYButton_YButtonStr;
}
}   // namespace ns_UserEvents_QYButton

// @f4 0x140b04140  bscore/BSTScatterTable.h:916
namespace ns_BSTScatterTableBase_Rehash_InventoryInterface {
// Hash table grow: doubles the slot count (8 when empty), makes a new slot
// array, marks every slot empty, then re-inserts each used old slot and frees
// the old array.

extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(void* heap, void* initState);
void* MemoryManager_Allocate(void* heap, size_t size, unsigned int alignment, bool aligned);
void MemoryManager_Deallocate(void* heap, void* memory, bool aligned);
void BSCRC32_GenerateCRC_2(unsigned int* hash, unsigned int key, unsigned int seed);

struct Entry_BSTScatterTableBase_Rehash_InventoryInterface
{
    unsigned int key;
    unsigned int pad04;
    void* value;
    Entry_BSTScatterTableBase_Rehash_InventoryInterface* next;
};

struct Table_BSTScatterTableBase_Rehash_InventoryInterface
{
    unsigned int pad00;
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int freeIndex;
    void* pad10;
    void* sentinel;
    Entry_BSTScatterTableBase_Rehash_InventoryInterface* entries;
};

void BSTScatterTableKernel_SetAt_BSTScatterTableTraits_InventoryInterface_Handle_BarterMenu_2(Table_BSTScatterTableBase_Rehash_InventoryInterface* table, Entry_BSTScatterTableBase_Rehash_InventoryInterface* entries, unsigned int hash, Entry_BSTScatterTableBase_Rehash_InventoryInterface* source);

void BSTScatterTableBase_Rehash_InventoryInterface(Table_BSTScatterTableBase_Rehash_InventoryInterface* table)
{
    unsigned int oldCapacity = table->capacity;
    Entry_BSTScatterTableBase_Rehash_InventoryInterface* oldEntries = table->entries;
    unsigned int newCapacity = oldCapacity ? oldCapacity * 2 : 8;

    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    Entry_BSTScatterTableBase_Rehash_InventoryInterface* entries = (Entry_BSTScatterTableBase_Rehash_InventoryInterface*)MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, (size_t)newCapacity * sizeof(Entry_BSTScatterTableBase_Rehash_InventoryInterface), 0, false);
    table->capacity = newCapacity;
    table->freeCount = newCapacity;
    table->entries = entries;
    table->freeIndex = newCapacity;

    if (entries)
    {
        for (unsigned int n = newCapacity; n; --n)
        {
            entries->next = 0;
            ++entries;
        }
    }

    if (oldEntries)
    {
        Entry_BSTScatterTableBase_Rehash_InventoryInterface* e = oldEntries;
        while (oldCapacity)
        {
            --oldCapacity;
            if (e->next)
            {
                unsigned int hash;
                BSCRC32_GenerateCRC_2(&hash, e->key, 0);
                BSTScatterTableKernel_SetAt_BSTScatterTableTraits_InventoryInterface_Handle_BarterMenu_2(table, table->entries, hash, e);
            }
            ++e;
        }
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, oldEntries, false);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_InventoryInterface

// @f4 0x140b04250  bscore/BSTScatterTable.h:916
namespace ns_BSTScatterTableBase_Rehash_uint_int {
// Hash table grow: doubles the slot count (8 when empty), makes a new slot
// array, marks every slot empty, then re-inserts each used old slot and frees
// the old array.

extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(void* heap, void* initState);
void* MemoryManager_Allocate(void* heap, size_t size, unsigned int alignment, bool aligned);
void MemoryManager_Deallocate(void* heap, void* memory, bool aligned);
void BSCRC32_GenerateCRC_2(unsigned int* hash, unsigned int key, unsigned int seed);

struct Entry_BSTScatterTableBase_Rehash_uint_int
{
    unsigned int key;
    unsigned int pad04;
    Entry_BSTScatterTableBase_Rehash_uint_int* next;
};

struct Table_BSTScatterTableBase_Rehash_uint_int
{
    unsigned int pad00;
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int freeIndex;
    void* pad10;
    void* sentinel;
    Entry_BSTScatterTableBase_Rehash_uint_int* entries;
};

void BSTScatterTableKernel_SetAt_int_BSTScatterTableHeapAllocator(Table_BSTScatterTableBase_Rehash_uint_int* table, Entry_BSTScatterTableBase_Rehash_uint_int* entries, unsigned int hash, Entry_BSTScatterTableBase_Rehash_uint_int* source);

void BSTScatterTableBase_Rehash_uint_int(Table_BSTScatterTableBase_Rehash_uint_int* table)
{
    unsigned int oldCapacity = table->capacity;
    Entry_BSTScatterTableBase_Rehash_uint_int* oldEntries = table->entries;
    unsigned int newCapacity = oldCapacity ? oldCapacity * 2 : 8;

    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    Entry_BSTScatterTableBase_Rehash_uint_int* entries = (Entry_BSTScatterTableBase_Rehash_uint_int*)MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, (size_t)newCapacity * sizeof(Entry_BSTScatterTableBase_Rehash_uint_int), 0, false);
    table->capacity = newCapacity;
    table->freeCount = newCapacity;
    table->entries = entries;
    table->freeIndex = newCapacity;

    if (entries)
    {
        for (unsigned int n = newCapacity; n; --n)
        {
            entries->next = 0;
            ++entries;
        }
    }

    if (oldEntries)
    {
        Entry_BSTScatterTableBase_Rehash_uint_int* e = oldEntries;
        while (oldCapacity)
        {
            --oldCapacity;
            if (e->next)
            {
                unsigned int hash;
                BSCRC32_GenerateCRC_2(&hash, e->key, 0);
                BSTScatterTableKernel_SetAt_int_BSTScatterTableHeapAllocator(table, table->entries, hash, e);
            }
            ++e;
        }
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, oldEntries, false);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_uint_int

// @f4 0x140b04360  bscore/BSTArray.inl:1040
// src: REASONED chooses inline or heap data, fills the removed range, and updates the element count.
void EraseOrderedInlineRangeOfItemSize2(uint8_t* fields, uint32_t first, uint32_t count) {
    BSTArrayBase* entries = reinterpret_cast<BSTArrayBase*>(fields + 0x10);
    uint32_t oldCount = entries->size;
    if (count == oldCount) {
        void* items = (*reinterpret_cast<const uint32_t*>(fields) & 0x80000000u)
        ? fields + 8 : *reinterpret_cast<void**>(fields + 8);
        if (items) {
            entries->size = 0;
        }
        return;
    }
    uint32_t remaining = oldCount - first - count;
    void* items = (*reinterpret_cast<const uint32_t*>(fields) & 0x80000000u)
        ? fields + 8 : *reinterpret_cast<void**>(fields + 8);
    entries->MoveItems(items, first, first + count, remaining, 0x2);
    entries->size -= count;
}

// @f4 0x140b043e0  bscore/bsthashmap.h:228
namespace ns_BSTHashMapBase_RemoveAt_InventoryInterface {
// BSTHashMapBase_RemoveAt_InventoryInterface: hashes a 32-bit key and inserts (key, value) into the hash table at +0x08.
// src: reasoned (shape of a BSTHashMap insert; name unknown)

void BSCRC32_GenerateCRC_2(uint32_t* a_out, uint32_t a_data, uint32_t a_seed);

struct Table
{
	uint64_t unk00;
	uint64_t unk08;
	uint64_t unk10;
	uint64_t unk18;
	void*    entries;  // 20

	void BSTScatterTableKernel_ConditionalRemoveAt_InventoryInterface(void* a_entries, uint32_t a_hash, const uint32_t& a_key, void* const& a_value);
};

struct Owner
{
	void*           vtbl;   // 00
	Table table;  // 08

	void BSTHashMapBase_RemoveAt_InventoryInterface(const uint32_t& a_key, void* a_value);
};
void Owner::BSTHashMapBase_RemoveAt_InventoryInterface(const uint32_t& aKey, void* a_value)
{
	Table* t = &table;
	uint32_t hash;
	BSCRC32_GenerateCRC_2(&hash, aKey, 0);
	void* value = a_value;
	t->BSTScatterTableKernel_ConditionalRemoveAt_InventoryInterface(t->entries, hash, aKey, value);
}
}   // namespace ns_BSTHashMapBase_RemoveAt_InventoryInterface

// @f4 0x140b04440  bscore/BSTScatterTable.h:681
namespace ns_BSTScatterTableKernel_RemoveAt_InventoryInterface {
struct Arg;

// An 8-byte value passed by copy.  src: reasoned name
struct Value {
    void* data;
};

void BSTScatterTableKernel_ConditionalRemoveAt_InventoryInterface(Arg* a, Arg* b, Arg* c, Arg* d, Value* value);

// Forwards the call, passing the fifth argument wrapped in a value by address.
void BSTScatterTableKernel_RemoveAt_InventoryInterface(Arg* a, Arg* apTable, Arg* auiHashValue, Arg* aKey, void* data)
{
    Value value;
    value.data = data;
    BSTScatterTableKernel_ConditionalRemoveAt_InventoryInterface(a, apTable, auiHashValue, aKey, &value);
}
}   // namespace ns_BSTScatterTableKernel_RemoveAt_InventoryInterface

// @f4 0x140b04470  bscore/BSTScatterTable.h:1150
namespace ns_BSTScatterTableBase_RemoveAtImpl_InventoryInterface {
// BSTScatterTableBase_RemoveAtImpl_InventoryInterface: hashes a 32-bit key and inserts (key, value) into this hash table.
// src: reasoned (shape of a BSTHashMap insert; name unknown)

void BSCRC32_GenerateCRC_2(uint32_t* a_out, uint32_t a_data, uint32_t a_seed);  // hashes a 32-bit key

struct Table
{
	uint64_t unk00;
	uint64_t unk08;
	uint64_t unk10;
	uint64_t unk18;
	void*    entries;  // 20

	void BSTScatterTableKernel_ConditionalRemoveAt_InventoryInterface(void* a_entries, uint32_t a_hash, const uint32_t& a_key, void* const& a_value);
	void BSTScatterTableBase_RemoveAtImpl_InventoryInterface(const uint32_t& a_key, void* a_value);
};

void Table::BSTScatterTableBase_RemoveAtImpl_InventoryInterface(const uint32_t& aKey, void* a_value)
{
	Table* t = this;
	uint32_t hash;
	BSCRC32_GenerateCRC_2(&hash, aKey, 0);
	void* value = a_value;
	t->BSTScatterTableKernel_ConditionalRemoveAt_InventoryInterface(t->entries, hash, aKey, value);
}
}   // namespace ns_BSTScatterTableBase_RemoveAtImpl_InventoryInterface

// @f4 0x140b044d0  bscore/BSTScatterTable.h:1442
namespace ns_BSTScatterTableBase_RemoveAtImpl_uint_int {
struct ScatterEntry {
    uint32_t key;
    uint32_t value;
    ScatterEntry* next;
};

struct ScatterRange {
    ScatterEntry* current;
    ScatterEntry* end;
};

struct ScatterTable {
    uint32_t field_00;
    uint32_t hashSize;
    uint32_t count;
    uint32_t field_0c;
    ScatterEntry* sentinel;
    uint64_t field_18;
    ScatterEntry* entries;
};

void BSCRC32_GenerateCRC_2(uint32_t* hash, uint32_t key, uint32_t seed);

static bool IsEmptyEntry(const ScatterEntry* entry, const ScatterEntry* end) {
    return entry < end && entry->next == 0;
}

// Removes the current entry from its chain (or moves a later entry into its place), then advances the range
// past empty slots.
ScatterRange* BSTScatterTableBase_RemoveAtImpl_int_Iterator(ScatterTable* table, ScatterRange* __restrict result, ScatterRange* __restrict aWhere) {
    ScatterEntry* current = aWhere->current;
    if (current != 0) {
        ScatterEntry* next = current->next;
        if (next != 0) {
            ScatterEntry* vacated;
            if (next == table->sentinel) {
                uint32_t hash;
                BSCRC32_GenerateCRC_2(&hash, current->key, 0);
                ScatterEntry* bucket = &table->entries[(table->hashSize - 1) & hash];
                if (bucket != current) {
                    ScatterEntry* previous = bucket;
                    while (previous->next != current) {
                        previous = previous->next;
                    }
                    previous->next = table->sentinel;
                }
                vacated = current;
                ++current;
            } else {
                current->key = next->key;
                current->value = next->value;
                current->next = next->next;
                if (next < current) {
                    ++current;
                }
                vacated = next;
            }
            vacated->next = 0;
            ++table->count;
        }
        while (IsEmptyEntry(current, aWhere->end)) {
            ++current;
        }
    }
    result->current = current;
    result->end = aWhere->end;
    return result;
}
}   // namespace ns_BSTScatterTableBase_RemoveAtImpl_uint_int

// @f4 0x140b045c0  game/interface/InventoryUserUIInterface.h:83
namespace ns_InventoryUserUIInterfaceEntry_RemoveStackID {
// Small-buffer allocator holding a 31-bit allocation size, a 1-bit inline flag,
// and either a heap buffer pointer or an inline byte buffer.
// src: PC_PDB_2019 BSTSmallArrayHeapAllocator<N>
template <unsigned int N>
class BSTSmallArrayHeapAllocator
{
public:
    const void* QBuffer() const
    {
        return bLocal ? static_cast<const void*>(cLocalBuffer) : pHeapBuffer;
    }

    unsigned int uiAllocSize : 31;
    unsigned int bLocal : 1;
    union
    {
        void* pHeapBuffer;
        char cLocalBuffer[N];
    };
};

// Dynamic array combining an allocator base with the shared element count base.
// src: PC_PDB_2019 BSTArray<T, Allocator>
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    const T& operator[](unsigned int auiIndex) const
    {
        return static_cast<const T*>(Allocator::QBuffer())[auiIndex];
    }

    void Remove(unsigned int auiIndex, unsigned int auiCount);
};


// Binary-searches a sorted BSTArray for arValue, returning either the exact
// match index (setting arbFoundExact) or the insertion index of the first
// element greater than arValue.
template <class T, class Functor, class Allocator, class Value>
unsigned int FindFirstGreaterEqualSorted(
    const BSTArray<T, Allocator>& arArray,
    const Value& arValue,
    const Functor& arFunctor,
    bool& arbFoundExact)
{
    int iFound = -1;
    arbFoundExact = false;
    if (arArray.size == 0)
    {
        iFound = 0;
    }
    else
    {
        int iLow = 0;
        int iHigh = static_cast<int>(arArray.size) - 1;
        while (iLow <= iHigh && iFound == -1)
        {
            const unsigned int iMid = ((iHigh - iLow) >> 1) + iLow;
            const T& arItem = arArray[iMid];
            if (!arFunctor(arItem, arValue))
            {
                if (arFunctor(arValue, arItem))
                {
                    iHigh = iMid - 1;
                }
                else
                {
                    iFound = iMid;
                    arbFoundExact = true;
                }
            }
            else
            {
                iLow = iMid + 1;
            }
        }
        if (iFound == -1)
        {
            iFound = iLow;
        }
    }
    return iFound;
}

// Finds arValue in a sorted BSTArray, returning its index or 0xFFFFFFFF if absent.
template <class T, class Functor, class Allocator, class Value>
unsigned int SortedFind(
    const BSTArray<T, Allocator>& arArray,
    const Value& arValue,
    const Functor& arFunctor)
{
    bool bFoundExact = false;
    unsigned int uiIndex = FindFirstGreaterEqualSorted(arArray, arValue, arFunctor, bFoundExact);
    return bFoundExact ? uiIndex : 0xFFFFFFFFu;
}

template <class T, class Allocator>
unsigned int SortedFind(const BSTArray<T, Allocator>& arArray, const T& arValue)
{
    return SortedFind(arArray, arValue, ArrayQuickSortFunctor<T>());
}

// Inventory UI entry mapping an inventory handle to its sorted list of stack IDs.
// src: PC_PDB_2019 InventoryUserUIInterfaceEntry
class InventoryUserUIInterfaceEntry
{
public:
    void RemoveStackID(unsigned int aStackID);

    unsigned int hInvHandle;
    unsigned int uiPadding;
    BSTArray<unsigned short, BSTSmallArrayHeapAllocator<8> > usStackIndexA;
};

// Removes aStackID from the entry's sorted stack index array if present.
// src: PC_PDB_2019 0x140b045c0
void InventoryUserUIInterfaceEntry::RemoveStackID(unsigned int aStackID)
{
    unsigned short usStackID = static_cast<unsigned short>(aStackID);
    unsigned int uiIndex = SortedFind(usStackIndexA, usStackID);
    if (uiIndex < 0xFFFFFFFFu)
    {
        usStackIndexA.Remove(uiIndex, 1);
    }
}
}   // namespace ns_InventoryUserUIInterfaceEntry_RemoveStackID

// @f4 0x140b046b0  bscore/BSTScatterTable.h:370
namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_InventoryInterface_Handle_BarterMenu_2 {

struct ScatterTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    ScatterEntry* chainEnd;
};

extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_InventoryInterface(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_InventoryInterface_Handle_BarterMenu_2(ScatterTable* table, ScatterEntry* entries, uint32_t auiHashValue, const ScatterEntry* apEntry)
{
    bool inserted = false;
    if (entries) {
        ScatterEntry* bucket = &entries[size_t(auiHashValue) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), apEntry, sizeof(*apEntry));
            bucket->next = table->chainEnd;
            --table->freeCount;
            inserted = true;
        } else {
            ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_InventoryInterface(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC_2(&residentHash, bucket->key, 0);
            ScatterEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), apEntry, sizeof(*apEntry));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket) {
                    home = home->next;
                }
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), apEntry, sizeof(*apEntry));
                bucket->next = table->chainEnd;
            }
            inserted = true;
        }
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_InventoryInterface_Handle_BarterMenu_2

// @f4 0x140b04800  bscore/BSTScatterTable.h:370
namespace ns_BSTScatterTableKernel_SetAt_int_BSTScatterTableHeapAllocator {
extern void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t key, uint32_t seed);

inline SetEntry* GetFreeEntry(SetTable* table, SetEntry* entries)
{
    SetEntry* result = 0;
    if (table->freeCount) {
        do {
            table->freeCursor = (table->freeCursor - 1) & (table->capacity - 1);
            SetEntry* entry = &entries[table->freeCursor];
            if (!entry->next) {
                result = entry;
            }
        } while (!result);
        --table->freeCount;
    }
    return result;
}

// Inserts a copy of value at its hash slot; a slot held by another chain's entry is moved to a free slot first.
bool BSTScatterTableKernel_SetAt_int_BSTScatterTableHeapAllocator(SetTable* table, SetEntry* entries, uint32_t auiHashValue, const SetEntry* apEntry)
{
    if (entries) {
    SetEntry* bucket = &entries[size_t(auiHashValue) & (table->capacity - 1)];
    if (!bucket->next) {
        memcpy_s(bucket, sizeof(*bucket), apEntry, sizeof(*apEntry));
        bucket->next = table->chainEnd;
        --table->freeCount;
        return true;
    }
    SetEntry* freeEntry = GetFreeEntry(table, entries);
    uint32_t residentHash;
    BSCRC32_GenerateCRC_2(&residentHash, bucket->key, 0);
    SetEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
    if (bucket == home) {
        memcpy_s(freeEntry, sizeof(*freeEntry), apEntry, sizeof(*apEntry));
        freeEntry->next = bucket->next;
        bucket->next = freeEntry;
    } else {
        while (home->next != bucket) {
            home = home->next;
        }
        memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
        home->next = freeEntry;
        memcpy_s(bucket, sizeof(*bucket), apEntry, sizeof(*apEntry));
        bucket->next = table->chainEnd;
    }
    return true;
    }
    return false;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_int_BSTScatterTableHeapAllocator

// @f4 0x140b04990  bscore/BSTScatterTable.h:1077
namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_InventoryInterface_Handle_BarterMenu_2 {
void BSCRC32_GenerateCRC_2(uint32_t* hash, uint32_t key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_InventoryInterface_Handle_BarterMenu(HashMap* map, void* entries, uint32_t hash, const uint32_t* key, void* value, bool* existed);
void BSTScatterTableBase_Rehash_InventoryInterface(HashMap* map);

inline uint32_t CalcHash(const uint32_t& key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, key, 0);
    return hash;
}

void BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_InventoryInterface_Handle_BarterMenu_2(HashMap* map, const uint32_t* aKey, void* aValue)
{
    uint32_t hash = CalcHash(*aKey);
    bool existed;
    while (!BSTScatterTableKernel_SetAt_BSTScatterTableTraits_InventoryInterface_Handle_BarterMenu(map, map->entries, hash, aKey, aValue, &existed))
    {
        BSTScatterTableBase_Rehash_InventoryInterface(map);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_InventoryInterface_Handle_BarterMenu_2

// @f4 0x140b04a20  bscore/BSTScatterTable.h:1077
namespace ns_BSTScatterTableBase_SetAtImpl_uint_int_BSTScatterTableHeapAllocator {
void BSCRC32_GenerateCRC_2(uint32_t* hash, uint32_t key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_int_NoOpPreviousValueFunctor(HashMap* map, void* entries, uint32_t hash, const uint32_t* key, void* value, bool* existed);
void BSTScatterTableBase_Rehash_uint_int(HashMap* map);

inline uint32_t CalcHash(const uint32_t& key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, key, 0);
    return hash;
}

void BSTScatterTableBase_SetAtImpl_uint_int_BSTScatterTableHeapAllocator(HashMap* map, const uint32_t* aKey, void* aValue)
{
    uint32_t hash = CalcHash(*aKey);
    bool existed;
    while (!BSTScatterTableKernel_SetAt_int_NoOpPreviousValueFunctor(map, map->entries, hash, aKey, aValue, &existed))
    {
        BSTScatterTableBase_Rehash_uint_int(map);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_uint_int_BSTScatterTableHeapAllocator

// @f4 0x142a828c0  bsmain/bspointerhandlemanager.h:615
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BarterMenu {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BarterMenu();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BarterMenu() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BarterMenu);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BarterMenu

// @f4 0x142a828f0  bsmain/bspointerhandlemanager.h:614
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_BarterMenu()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}

// @f4 0x142a82900  bsresource/BSResourceEntryDB.h:534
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

// @f4 0x142a82950  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BarterMenu {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BarterMenu();

void init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BarterMenu()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BarterMenu);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BarterMenu

// @f4 0x142a82960  bsresource/bsresourcestreamer.h:162
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BarterMenu();

void init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BarterMenu()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BarterMenu);
}

// @f4 0x142a82970  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSShaderData_BarterMenu {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSShaderData_BarterMenu();

void init_BSResource_StreamerTraits_MaxKeyValue_BSShaderData_BarterMenu()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSShaderData_BarterMenu);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSShaderData_BarterMenu

// @f4 0x142a82980  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BarterMenu {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BarterMenu();

void init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BarterMenu()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BarterMenu);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BarterMenu

// @f4 0x142a82990  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiNode_BarterMenu {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiNode_BarterMenu();

void init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiNode_BarterMenu()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiNode_BarterMenu);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiNode_BarterMenu

// @f4 0x142a829a0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiTexture_BarterMenu {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiTexture_BarterMenu();

void init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiTexture_BarterMenu()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiTexture_BarterMenu);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiTexture_BarterMenu

// @f4 0x142a829b0  bscore/bscoremath.h:47
namespace ns_init_DEG_15_BarterMenu {
extern float DEG_1_BarterMenu;
extern float DEG_15_BarterMenu;

// Derives one global setting from another at startup.
void init_DEG_15_BarterMenu()
{
    DEG_15_BarterMenu = DEG_1_BarterMenu * 15.0f;
}
}   // namespace ns_init_DEG_15_BarterMenu

// @f4 0x142a829d0  bscore/bscoremath.h:44
namespace ns_init_DEG_1_BarterMenu {
extern float DEG_TO_RAD_BarterMenu;
extern float DEG_1_BarterMenu;

void init_DEG_1_BarterMenu()
{
    DEG_1_BarterMenu = DEG_TO_RAD_BarterMenu;
}
}   // namespace ns_init_DEG_1_BarterMenu

// @f4 0x142a829f0  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_BarterMenu[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_BarterMenu()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_BarterMenu, 0);
}

// @f4 0x142a82a00  bshavok/bhkconvert.h:58
extern float fHk2BSScaleSC_BarterMenu;
extern float fBS2HkScaleSC_BarterMenu;

// Derives one global setting from another at startup.
void init_bhkConvert_fBS2HkScaleSC_BarterMenu()
{
    fBS2HkScaleSC_BarterMenu = 1.0f / fHk2BSScaleSC_BarterMenu;
}

// @f4 0x142a82a20  bspathfinding/MovementDefines.h:247
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_BarterMenu {
extern float DEG_15_BarterMenu;
extern float fMaxAngleToConsiderForwardC_BarterMenu;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_BarterMenu()
{
    fMaxAngleToConsiderForwardC_BarterMenu = DEG_15_BarterMenu;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_BarterMenu

// @f4 0x142a82a40  bsanimation/AnimationSpeedInformation.h:148
namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_BarterMenu {
extern float DEG_15_BarterMenu;
extern float fMaxDirectionAngleDifferenceToDetermineAlignedSC_BarterMenu;

void init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_BarterMenu()
{
    fMaxDirectionAngleDifferenceToDetermineAlignedSC_BarterMenu = DEG_15_BarterMenu;
}
}   // namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_BarterMenu

// @f4 0x142a82a60  bspathfinding/MovementDefines.h:205
namespace ns_init_Movement_Constants_fSmallAngleS_BarterMenu {
extern float DEG_1_BarterMenu;
extern float fSmallAngleS_BarterMenu;

void init_Movement_Constants_fSmallAngleS_BarterMenu()
{
    fSmallAngleS_BarterMenu = DEG_1_BarterMenu;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_BarterMenu

// @f4 0x142a82a80  bspathfinding/MovementDefines.h:208
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_BarterMenu {
extern float DEG_1_BarterMenu;
extern float fSmallAngleSpeedS_BarterMenu;

void init_Movement_Constants_fSmallAngleSpeedS_BarterMenu()
{
    fSmallAngleSpeedS_BarterMenu = DEG_1_BarterMenu;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_BarterMenu

// @f4 0x142a82aa0  game/interface/menus/BarterMenu.cpp:36
namespace ns_init_g_BarterMenuFactory {
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.

struct MenuManager;
typedef void (*MenuCreator)();

void TMenuFactory_BarterMenu_g_pBarterMenuNameA_CreateMenu();
MenuManager* UI_ctor(unsigned char* storage);
void UI_RegisterMenu(MenuManager* manager, const char* name, MenuCreator creator, int flags);

extern MenuManager* BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;
extern unsigned char BSTSingletonSDMOpStaticBuffer_UI_QBuffer_cBuffer[];

void init_g_BarterMenuFactory()
{
    MenuManager* manager = BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;
    if (manager == NULL)
    {
        manager = UI_ctor(BSTSingletonSDMOpStaticBuffer_UI_QBuffer_cBuffer);
        BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer = manager;
    }
    UI_RegisterMenu(manager, "BarterMenu", TMenuFactory_BarterMenu_g_pBarterMenuNameA_CreateMenu, 0);
}
}   // namespace ns_init_g_BarterMenuFactory

// @f4 0x142a82ae0  bshavok/bhkconvert.h:61
namespace ns_init_bhkConvert_vBS2HkScaleSC_BarterMenu {
extern float fBS2HkScaleSC_BarterMenu;
extern float vBS2HkScaleSC_BarterMenu;
extern float vBS2HkScaleSC_m128_f32_1_BarterMenu;
extern float vBS2HkScaleSC_m128_f32_2_BarterMenu;

// Fills three global settings from one at startup.
void init_bhkConvert_vBS2HkScaleSC_BarterMenu()
{
    vBS2HkScaleSC_BarterMenu = fBS2HkScaleSC_BarterMenu;
    vBS2HkScaleSC_m128_f32_1_BarterMenu = fBS2HkScaleSC_BarterMenu;
    vBS2HkScaleSC_m128_f32_2_BarterMenu = fBS2HkScaleSC_BarterMenu;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_BarterMenu

// @f4 0x142a82b10  bshavok/bhkconvert.h:55
namespace ns_init_bhkConvert_vHk2BSScaleSC_BarterMenu {
extern float fHk2BSScaleSC_BarterMenu;
extern float vHk2BSScaleSC_BarterMenu;
extern float vHk2BSScaleSC_m128_f32_1_BarterMenu;
extern float vHk2BSScaleSC_m128_f32_2_BarterMenu;

// Fills three global settings from one at startup.
void init_bhkConvert_vHk2BSScaleSC_BarterMenu()
{
    vHk2BSScaleSC_BarterMenu = fHk2BSScaleSC_BarterMenu;
    vHk2BSScaleSC_m128_f32_1_BarterMenu = fHk2BSScaleSC_BarterMenu;
    vHk2BSScaleSC_m128_f32_2_BarterMenu = fHk2BSScaleSC_BarterMenu;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_BarterMenu

// @f4 0x142bcb920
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

// @f4 0x142bcb980
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BarterMenu()
{
}

// @f4 0x142bcb990
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BarterMenu {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BarterMenu()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BarterMenu

// @f4 0x142bcb9a0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSShaderData_BarterMenu {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSShaderData_BarterMenu()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSShaderData_BarterMenu

// @f4 0x142bcb9b0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BarterMenu {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BarterMenu()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BarterMenu

// @f4 0x142bcb9c0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiNode_BarterMenu {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiNode_BarterMenu()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiNode_BarterMenu

// @f4 0x142bcb9d0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiTexture_BarterMenu {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiTexture_BarterMenu()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiTexture_BarterMenu

// @f4 0x142bcb9e0
namespace ns_atexit_UserEvents_QCancel_CancelStr {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char UserEvents_QCancel_CancelStr;
void BSFixedString_dtor(void *object);

void atexit_UserEvents_QCancel_CancelStr() { BSFixedString_dtor(&UserEvents_QCancel_CancelStr); }
}   // namespace ns_atexit_UserEvents_QCancel_CancelStr

// @f4 0x142bcb9f0
namespace ns_atexit_UserEvents_QL3_L3Str {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char UserEvents_QL3_L3Str;
void BSFixedString_dtor(void *object);

void atexit_UserEvents_QL3_L3Str() { BSFixedString_dtor(&UserEvents_QL3_L3Str); }
}   // namespace ns_atexit_UserEvents_QL3_L3Str

// @f4 0x142bcba00
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char UserEvents_QR3_R3Str;
void BSFixedString_dtor(void *object);

void atexit_UserEvents_QR3_R3Str() { BSFixedString_dtor(&UserEvents_QR3_R3Str); }

// @f4 0x142bcba10
namespace ns_atexit_UserEvents_QRShoulder_RShoulderStr {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char UserEvents_QRShoulder_RShoulderStr;
void BSFixedString_dtor(void *object);

void atexit_UserEvents_QRShoulder_RShoulderStr() { BSFixedString_dtor(&UserEvents_QRShoulder_RShoulderStr); }
}   // namespace ns_atexit_UserEvents_QRShoulder_RShoulderStr

// @f4 0x142bcba20
namespace ns_atexit_UserEvents_QXButton_XButtonStr {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char UserEvents_QXButton_XButtonStr;
void BSFixedString_dtor(void *object);

void atexit_UserEvents_QXButton_XButtonStr() { BSFixedString_dtor(&UserEvents_QXButton_XButtonStr); }
}   // namespace ns_atexit_UserEvents_QXButton_XButtonStr

// @f4 0x142bcba30
namespace ns_atexit_UserEvents_QYButton_YButtonStr {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char UserEvents_QYButton_YButtonStr;
void BSFixedString_dtor(void *object);

void atexit_UserEvents_QYButton_YButtonStr() { BSFixedString_dtor(&UserEvents_QYButton_YButtonStr); }
}   // namespace ns_atexit_UserEvents_QYButton_YButtonStr
