// Functions of game/interface/hud/HUDMessages in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <utility>
#include <memory>
#include "BSFixedString.h"
#include <new>
#include <stdint.h>
#include "MemoryManager.h"
#include <emmintrin.h>
#include "shared/BSFixedString_dtor_.h"
#include "shared/BSTArrayIterator.h"
#include "shared/BSTValueEvent.h"
#include "shared/BSTValueEventSourceSingleton.h"
#include "shared/BSTValueRequestEvent.h"
#include "shared/BSTValueState.h"
#include "shared/CanDisplayNextHUDMessage.h"
#include "shared/EventSourceSpinLock.h"
#include "shared/GlobalEventSourceHolder.h"
#include "shared/HasHUDMessagesEvent.h"
#include "shared/ManagedObject.h"
#include "shared/NiPtrElem.h"
#include "shared/NiRefObj.h"
#include "shared/OptionalEventValue.h"
#include "shared/OptionalSourceValue.h"
#include "shared/OwnerStandIn.h"
#include "shared/Part.h"
#include "shared/RegisteredObject.h"
#include "shared/SinkFlag.h"
#include "shared/SinkLock.h"
#include "BSTEventSource.h"
#include "BSTEventSink.h"
#include "shared/BSGFxDisplayObject.h"
#include "types/BSGFxFunctionBase.h"
#include "types/UI.h"
#include "types/ShowHUDMessageEvent.h"
#include "types/ApplyColorUpdateEvent.h"
#include "enums/BSEventNotifyControl.h"

// @f4 0x140a3dc10  game/interface/hud/HUDMessages.cpp:34
namespace ns_HUDMessages_dtor {
class BSFixedString {
public:
  void *data;
  ~BSFixedString() throw();
};

namespace Scaleform {
namespace GFx {
class Value {
public:
  class ObjectInterface {
  public:
    void ObjectRelease(Value *, void *) throw();
  };
  ObjectInterface *pObjectInterface;
  unsigned Type;
  void *mValue;
  unsigned __int64 DataAux;
  bool IsManagedValue() const throw() { return ((Type >> 6) & 1) != 0; }
  ~Value() throw() {
    if (IsManagedValue()) {
      pObjectInterface->ObjectRelease(this, mValue);
      pObjectInterface = 0;
    }
    Type = 0;
  }
};
} // namespace GFx
} // namespace Scaleform

template <class T, class Allocator = BSTArrayHeapAllocator> class BSTArray {
public:
  T *data;
  unsigned capacity;
  unsigned size;
  unsigned pad14;
  ~BSTArray() throw();
};

class BSGFxObject : public Scaleform::GFx::Value {
public:
  BSTArray<std::unique_ptr<BSGFxFunctionBase> > FunctionHandlers;
};

template <class T> class BSTEventSink {
public:
  virtual ~BSTEventSink() throw() {}
};
template <class T> class BSTEventSource {
public:
  void UnregisterSink(BSTEventSink<T> *apSink) throw();
  char state[0x58];
};
// BSTGlobalEvent::EventSource<T> (layout before the source not modelled)
template <class T> class BSTGlobalEventSource {
public:
  char header[0x10];
  BSTEventSource<T> source;
};
template <class T> BSTGlobalEventSource<T> *GetGlobalEventSource() throw();

template <class T> class BSTOptional {
public:
  __declspec(align(8)) char value[sizeof(T)];
  bool bHasValue;
  __forceinline ~BSTOptional() throw() {
    if (bHasValue) {
      reinterpret_cast<T *>(value)->~T();
      bHasValue = false;
    }
  }
};
template <> __forceinline BSTOptional<bool>::~BSTOptional() throw() {
  if (bHasValue)
    bHasValue = false;
}

template <class T> class BSTValueEventSink : public BSTEventSink<T> {
public:
  BSTOptional<typename T::value_type> optionalValue;
  bool eventReceived;
  unsigned dataLock[2];
  __forceinline ~BSTValueEventSink() throw() {
    if (BSTGlobalEventSource<T> *psource = GetGlobalEventSource<T>())
      psource->source.UnregisterSink(this);
  }
};
template <class T> class BSTValueEventSource {
public:
  virtual ~BSTValueEventSource() throw();
  char state[0x10];
};

struct ClearHUDMessagesEvent;
class HUDQuestVaultBoySwfName {
public:
  typedef BSFixedString value_type;
};
struct HUDMessageDisplayData {
  BSFixedString text;
  BSFixedString sound;
  unsigned __int64 flags;
};
class HUDMessageDisplayDataEvent {
public:
  typedef HUDMessageDisplayData value_type;
};
class ShowingFeaturedItemVaultBoyEvent {
public:
  typedef bool value_type;
};

extern BSTGlobalEventSource<ClearHUDMessagesEvent> *BSTSingletonSDMBase_pinstanceS_ClearHUDMessagesEvent;
extern BSTGlobalEventSource<ShowingFeaturedItemVaultBoyEvent> *BSTSingletonSDMBase_pinstanceS_EventSource_ShowingFeaturedItemVaultBoyEvent;
extern BSTGlobalEventSource<HUDMessageDisplayDataEvent> *BSTSingletonSDMBase_pinstanceS_EventSource_HUDMessageDisplayDataEvent;
extern BSTGlobalEventSource<HUDQuestVaultBoySwfName> *BSTSingletonSDMBase_pinstanceS_EventSource_HUDQuestVaultBoySwfName;
template <> inline BSTGlobalEventSource<ClearHUDMessagesEvent> *GetGlobalEventSource() throw() { return BSTSingletonSDMBase_pinstanceS_ClearHUDMessagesEvent; }
template <> inline BSTGlobalEventSource<ShowingFeaturedItemVaultBoyEvent> *GetGlobalEventSource() throw() { return BSTSingletonSDMBase_pinstanceS_EventSource_ShowingFeaturedItemVaultBoyEvent; }
template <> inline BSTGlobalEventSource<HUDMessageDisplayDataEvent> *GetGlobalEventSource() throw() { return BSTSingletonSDMBase_pinstanceS_EventSource_HUDMessageDisplayDataEvent; }
template <> inline BSTGlobalEventSource<HUDQuestVaultBoySwfName> *GetGlobalEventSource() throw() { return BSTSingletonSDMBase_pinstanceS_EventSource_HUDQuestVaultBoySwfName; }

class HUDComponentBase : public BSGFxDisplayObject, public BSTEventSink<ApplyColorUpdateEvent> {
public:
  virtual ~HUDComponentBase() throw();
  char state[0xa0];
};

class HUDMessages : public HUDComponentBase, public BSTEventSink<ClearHUDMessagesEvent> {
public:
  virtual ~HUDMessages() throw();
  BSGFxObject MessageArray;                                                 // 100
  BSTValueEventSource<HasHUDMessagesEvent> HasHUDMessages;                  // 138
  BSTValueEventSource<CanDisplayNextHUDMessage> CanShowNextMessage;         // 150
  BSTValueEventSink<HUDQuestVaultBoySwfName> QuestVaultBoySwfName;          // 168
  BSTValueEventSink<HUDMessageDisplayDataEvent> NextMessageData;            // 190
  BSTValueEventSink<ShowingFeaturedItemVaultBoyEvent> ShowingFeaturedItemVaultBoy; // 1c8
};

// src: PC_PDB_2019 0x140a3dc10
HUDMessages::~HUDMessages() throw() {
  if (BSTGlobalEventSource<ClearHUDMessagesEvent> *psource = GetGlobalEventSource<ClearHUDMessagesEvent>())
    psource->source.UnregisterSink(this);
}
}   // namespace ns_HUDMessages_dtor

// @f4 0x140a3ddc0  game/interface/hud/HUDMessages.cpp:58
namespace ns_HUDMessages_UpdateDisplayObject {
extern void BSFixedString_ctor_2(BSFixedString *, const BSFixedString &) throw();
extern void BSFixedString_dtor(BSFixedString *) throw();
struct HUDString : BSFixedString {
  HUDString(const HUDString &other) throw() { BSFixedString_ctor_2(this, other); }
  ~HUDString() throw() { BSFixedString_dtor(this); }
};

template <class T> struct BSTOptional {
  union {
    T *alignment;
    unsigned char storage[sizeof(T)];
  };
  bool hasValue;
  BSTOptional(const BSTOptional &rhs) throw() : hasValue(false) {
    if (rhs.hasValue) {
      new (storage) T(*reinterpret_cast<const T *>(rhs.storage));
      hasValue = true;
    }
  }
  ~BSTOptional() throw() {
    if (hasValue)
      reinterpret_cast<T *>(storage)->~T();
  }
};
template <class T> struct EventData {
  BSTOptional<T> optionalValue;
  bool eventReceived;
};
struct StringSink {
  void *vtable;
  EventData<HUDString> data;
  BSSpinLock lock;
};
struct OptionalBool {
  bool value, hasValue;
  bool operator==(bool other) const { return hasValue && value == other; }
  void operator=(bool other) {
    if (hasValue)
      value = other;
    else {
      new (&value) bool(other);
      hasValue = true;
    }
  }
};
struct BoolSink {
  void *vtable;
  OptionalBool optional;
  bool eventReceived;
  BSSpinLock lock;
  __forceinline bool Is(bool expected) throw() {
    BSAutoLock<BSSpinLock> guard(lock);
    bool matches = false;
    if (optional.hasValue)
      matches = optional.value == expected;
    return matches;
  }
};
template <class E> class BSTValueEventSource {
public:
  void *vtable;
  OptionalBool optional;
  BSSpinLock lock;
  void BroadcastEvent() throw();
  __forceinline void SetValue(bool value) throw() {
    BSAutoLock<BSSpinLock> guard(lock);
    const bool changed = !(optional == value);
    if (changed & changed) {
      optional = value;
      BroadcastEvent();
    }
  }
};
namespace Scaleform {
namespace GFx {
class Value;
}
} // namespace Scaleform
class BSGFxObject {
public:
  char state[0x38];
  bool Invoke(const char *, Scaleform::GFx::Value *) throw();
  int GetMemberInt(const char *) const throw();
  bool GetMemberBool(const char *) const throw();
  unsigned GetArraySize() const throw();
};
class HUDComponentBase {
public:
  virtual void UpdateDisplayObject() throw();
  struct Methods {
    void *componentMethods[8];
    bool (*CanDisplay)(HUDComponentBase *);
  };
  bool CanDisplay() {
    return (*reinterpret_cast<Methods **>(this))->CanDisplay(this);
  }
  BSGFxObject widget;
  char componentData[0xf8 - 0x40];
  void SetWidgetDisplayEnabled(bool) throw();
};
namespace InterfaceStrings {
const BSFixedString &QConsole() throw();
}
extern UI *BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;
class HUDMessages : public HUDComponentBase {
  void *clearMessagesSink;
  BSGFxObject MessageArray;
  BSTValueEventSource<HasHUDMessagesEvent> HasHUDMessages;
  BSTValueEventSource<CanDisplayNextHUDMessage> CanShowNextMessage;
  StringSink QuestVaultBoySwfName;
  char NextMessageData[0x38];
  BoolSink ShowingFeaturedItemVaultBoy;
  void AddQueuedMessage() throw();
  virtual void UpdateDisplayObject() throw();
};
// src: PC_PDB_2019 0x140a3ddc0
void HUDMessages::UpdateDisplayObject() throw() {
  bool quest;
  {
    BSSpinLock *dataLock = &QuestVaultBoySwfName.lock;
    dataLock->Lock();
    EventData<HUDString> copy(QuestVaultBoySwfName.data);
    QuestVaultBoySwfName.data.eventReceived = false;
    if (dataLock)
      dataLock->Unlock();
    quest = copy.optionalValue.hasValue;
  }
  bool featured = ShowingFeaturedItemVaultBoy.Is(true);
  if (!quest && !featured && CanDisplay()) {
    UI *ui = BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;
    if (!ui->GetMenuOpen(InterfaceStrings::QConsole())) {
      AddQueuedMessage();
      widget.Invoke("Update", 0);
    }
  }
  bool shown = widget.GetMemberInt("ShownCount") > 0;
  HasHUDMessages.SetValue(shown);
  SetWidgetDisplayEnabled(shown && !quest && !featured);
  CanShowNextMessage.SetValue(widget.GetMemberBool("CanAddMessage") &&
                              !MessageArray.GetArraySize());
  HUDComponentBase::UpdateDisplayObject();
}
}   // namespace ns_HUDMessages_UpdateDisplayObject

// @f4 0x140a3e320  bsmain/BSQueuedResourceCollection.h:216
namespace ns_HUDMessages_lambda_e7b75958_operator_call {
extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool HUDMessages_lambda_e7b75958_operator_call(uint32_t* key, uint64_t* aHandle) {
    if (*aHandle != 0) {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(&BSTSingletonSDMBase_pinstanceS_BShkbHkxDB->field_0200, *aHandle, *key);
    }
    return false;
}
}   // namespace ns_HUDMessages_lambda_e7b75958_operator_call

// @f4 0x140a3e3a0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_HUDMessages_lambda_eafad4e9_operator_call {
extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool HUDMessages_lambda_eafad4e9_operator_call(uint32_t* key, uint64_t* aHandle) {
    if (*aHandle != 0) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(&BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB->field_0200, *aHandle, *key);
    }
    return false;
}
}   // namespace ns_HUDMessages_lambda_eafad4e9_operator_call

// @f4 0x140a3e430  bsmain/BSQueuedResourceCollection.h:251
namespace ns_HUDMessages_lambda_7bb7a0d9_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool HUDMessages_lambda_7bb7a0d9_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_HUDMessages_lambda_7bb7a0d9_operator_call

// @f4 0x140a3e480  bsmain/BSQueuedResourceCollection.h:251
namespace ns_HUDMessages_lambda_7bb7a0d9_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool HUDMessages_lambda_7bb7a0d9_helper_func_cdecl(ManagedObject* const& aHandle)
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
}   // namespace ns_HUDMessages_lambda_7bb7a0d9_helper_func_cdecl

// @f4 0x140a3e500  bsmain/BSQueuedResourceCollection.h:251
namespace ns_HUDMessages_lambda_e2c520e6_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool HUDMessages_lambda_e2c520e6_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_HUDMessages_lambda_e2c520e6_operator_call

// @f4 0x140a3e520  bsmain/BSQueuedResourceCollection.h:251
namespace ns_HUDMessages_lambda_e2c520e6_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* manager, void* object);

// Hands the object to the global manager and reports success.
bool HUDMessages_lambda_e2c520e6_helper_func_cdecl(void* aHandle) {
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_HUDMessages_lambda_e2c520e6_helper_func_cdecl

// @f4 0x140a3e810  bscore/bstarrayalg.h:197
namespace ns_Find_ClearHUDMessagesEvent_ArrayEqualFunctor {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t Find_ClearHUDMessagesEvent_ArrayEqualFunctor(BSTPointerArray* arArray, void* const* arValue, uint32_t aiStartIndex) {
    int32_t index = -1;
    for (uint32_t i = aiStartIndex; i < arArray->base.size && index == -1; ++i) {
        if (static_cast<void**>(arArray->allocator.data)[i] == *arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_ClearHUDMessagesEvent_ArrayEqualFunctor

// @f4 0x140a3e860  bscore/bstarrayalg.h:220
namespace ns_Find_BSTEventSink_ClearHUDMessagesEvent {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t Find_BSTEventSink_ClearHUDMessagesEvent(PointerArray* arArray, void* const& arValue)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < arArray->size && index == -1; ++i) {
        if (arArray->elements[i] == arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTEventSink_ClearHUDMessagesEvent

// @f4 0x140a3e8b0  bscore/bstarrayalg.h:197
namespace ns_Find_BSTValueRequestEvent_CanDisplayNextHUDMessage_ArrayEqualFunctor {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t Find_BSTValueRequestEvent_CanDisplayNextHUDMessage_ArrayEqualFunctor(BSTPointerArray* arArray, void* const* arValue, uint32_t aiStartIndex) {
    int32_t index = -1;
    for (uint32_t i = aiStartIndex; i < arArray->base.size && index == -1; ++i) {
        if (static_cast<void**>(arArray->allocator.data)[i] == *arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTValueRequestEvent_CanDisplayNextHUDMessage_ArrayEqualFunctor

// @f4 0x140a3e900  bscore/bstarrayalg.h:220
namespace ns_Find_BSTEventSink_BSTValueRequestEvent_CanDisplayNextHUDMessage {
struct Element;

// A BSTArray of element pointers.
struct ElementArray : BSTArrayHeapAllocator, BSTArrayBase
{
    int Find_BSTEventSink_BSTValueRequestEvent_CanDisplayNextHUDMessage(Element* const& item) const;
};

// Returns the index of the first entry equal to item, or -1 when the array does not hold it.
int ElementArray::Find_BSTEventSink_BSTValueRequestEvent_CanDisplayNextHUDMessage(Element* const& arValue) const
{
    int index = -1;
    for (uint32_t i = 0; i < size && index == -1; ++i) {
        if (static_cast<Element**>(data)[i] == arValue) {
            index = static_cast<int>(i);
        }
    }
    return index;
}
}   // namespace ns_Find_BSTEventSink_BSTValueRequestEvent_CanDisplayNextHUDMessage

// @f4 0x140a3e950  bscore/bstarrayalg.h:197
namespace ns_Find_BSTValueRequestEvent_HUDMessageDisplayDataEvent_ArrayEqualFunctor {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t Find_BSTValueRequestEvent_HUDMessageDisplayDataEvent_ArrayEqualFunctor(BSTPointerArray* arArray, void* const* arValue, uint32_t aiStartIndex) {
    int32_t index = -1;
    for (uint32_t i = aiStartIndex; i < arArray->base.size && index == -1; ++i) {
        if (static_cast<void**>(arArray->allocator.data)[i] == *arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTValueRequestEvent_HUDMessageDisplayDataEvent_ArrayEqualFunctor

// @f4 0x140a3e9a0  bscore/bstarrayalg.h:220
namespace ns_Find_BSTEventSink_BSTValueRequestEvent_HUDMessageDisplayDataEvent {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t Find_BSTEventSink_BSTValueRequestEvent_HUDMessageDisplayDataEvent(PointerArray* arArray, void* const& arValue)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < arArray->size && index == -1; ++i) {
        if (arArray->elements[i] == arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTEventSink_BSTValueRequestEvent_HUDMessageDisplayDataEvent

// @f4 0x140a3e9f0  bscore/bstarrayalg.h:197
namespace ns_Find_BSTValueRequestEvent_HUDQuestVaultBoySwfName_ArrayEqualFunctor {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t Find_BSTValueRequestEvent_HUDQuestVaultBoySwfName_ArrayEqualFunctor(BSTPointerArray* arArray, void* const* arValue, uint32_t aiStartIndex) {
    int32_t index = -1;
    for (uint32_t i = aiStartIndex; i < arArray->base.size && index == -1; ++i) {
        if (static_cast<void**>(arArray->allocator.data)[i] == *arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTValueRequestEvent_HUDQuestVaultBoySwfName_ArrayEqualFunctor

// @f4 0x140a3ea40  bscore/bstarrayalg.h:220
namespace ns_Find_BSTEventSink_BSTValueRequestEvent_HUDQuestVaultBoySwfName {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t Find_BSTEventSink_BSTValueRequestEvent_HUDQuestVaultBoySwfName(PointerArray* arArray, void* const& arValue)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < arArray->size && index == -1; ++i) {
        if (arArray->elements[i] == arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTEventSink_BSTValueRequestEvent_HUDQuestVaultBoySwfName

// @f4 0x140a3ea90  bscore/bstarrayalg.h:197
namespace ns_Find_BSTValueRequestEvent_HasHUDMessagesEvent_ArrayEqualFunctor {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t Find_BSTValueRequestEvent_HasHUDMessagesEvent_ArrayEqualFunctor(BSTPointerArray* arArray, void* const* arValue, uint32_t aiStartIndex) {
    int32_t index = -1;
    for (uint32_t i = aiStartIndex; i < arArray->base.size && index == -1; ++i) {
        if (static_cast<void**>(arArray->allocator.data)[i] == *arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTValueRequestEvent_HasHUDMessagesEvent_ArrayEqualFunctor

// @f4 0x140a3eae0  bscore/bstarrayalg.h:220
namespace ns_Find_BSTEventSink_BSTValueRequestEvent_HasHUDMessagesEvent {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t Find_BSTEventSink_BSTValueRequestEvent_HasHUDMessagesEvent(PointerArray* arArray, void* const& arValue)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < arArray->size && index == -1; ++i) {
        if (arArray->elements[i] == arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTEventSink_BSTValueRequestEvent_HasHUDMessagesEvent

// @f4 0x140a3eb30  bscore/bstarrayalg.h:197
namespace ns_Find_BSTValueRequestEvent_ShowingFeaturedItemVaultBoyEvent_ArrayEqualFunctor {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t Find_BSTValueRequestEvent_ShowingFeaturedItemVaultBoyEvent_ArrayEqualFunctor(BSTPointerArray* arArray, void* const* arValue, uint32_t aiStartIndex) {
    int32_t index = -1;
    for (uint32_t i = aiStartIndex; i < arArray->base.size && index == -1; ++i) {
        if (static_cast<void**>(arArray->allocator.data)[i] == *arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTValueRequestEvent_ShowingFeaturedItemVaultBoyEvent_ArrayEqualFunctor

// @f4 0x140a3eb80  bscore/bstarrayalg.h:220
namespace ns_Find_BSTEventSink_BSTValueRequestEvent_ShowingFeaturedItemVaultBoyEvent {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t Find_BSTEventSink_BSTValueRequestEvent_ShowingFeaturedItemVaultBoyEvent(PointerArray* arArray, void* const& arValue)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < arArray->size && index == -1; ++i) {
        if (arArray->elements[i] == arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTEventSink_BSTValueRequestEvent_ShowingFeaturedItemVaultBoyEvent

// @f4 0x140a3ebd0  bscore/bstarrayalg.h:197
namespace ns_Find_CanDisplayNextHUDMessage_ArrayEqualFunctor {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t Find_CanDisplayNextHUDMessage_ArrayEqualFunctor(BSTPointerArray* arArray, void* const* arValue, uint32_t aiStartIndex) {
    int32_t index = -1;
    for (uint32_t i = aiStartIndex; i < arArray->base.size && index == -1; ++i) {
        if (static_cast<void**>(arArray->allocator.data)[i] == *arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_CanDisplayNextHUDMessage_ArrayEqualFunctor

// @f4 0x140a3ec20  bscore/bstarrayalg.h:220
namespace ns_Find_BSTEventSink_CanDisplayNextHUDMessage {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t Find_BSTEventSink_CanDisplayNextHUDMessage(PointerArray* arArray, void* const& arValue)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < arArray->size && index == -1; ++i) {
        if (arArray->elements[i] == arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTEventSink_CanDisplayNextHUDMessage

// @f4 0x140a3ec70  bscore/bstarrayalg.h:197
namespace ns_Find_HUDMessageDisplayDataEvent_ArrayEqualFunctor {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t Find_HUDMessageDisplayDataEvent_ArrayEqualFunctor(BSTPointerArray* arArray, void* const* arValue, uint32_t aiStartIndex) {
    int32_t index = -1;
    for (uint32_t i = aiStartIndex; i < arArray->base.size && index == -1; ++i) {
        if (static_cast<void**>(arArray->allocator.data)[i] == *arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_HUDMessageDisplayDataEvent_ArrayEqualFunctor

// @f4 0x140a3ecc0  bscore/bstarrayalg.h:220
namespace ns_Find_BSTEventSink_HUDMessageDisplayDataEvent {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t Find_BSTEventSink_HUDMessageDisplayDataEvent(PointerArray* arArray, void* const& arValue)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < arArray->size && index == -1; ++i) {
        if (arArray->elements[i] == arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTEventSink_HUDMessageDisplayDataEvent

// @f4 0x140a3ed10  bscore/bstarrayalg.h:197
namespace ns_Find_HUDQuestVaultBoySwfName_ArrayEqualFunctor {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t Find_HUDQuestVaultBoySwfName_ArrayEqualFunctor(BSTPointerArray* arArray, void* const* arValue, uint32_t aiStartIndex) {
    int32_t index = -1;
    for (uint32_t i = aiStartIndex; i < arArray->base.size && index == -1; ++i) {
        if (static_cast<void**>(arArray->allocator.data)[i] == *arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_HUDQuestVaultBoySwfName_ArrayEqualFunctor

// @f4 0x140a3ed60  bscore/bstarrayalg.h:220
namespace ns_Find_BSTEventSink_HUDQuestVaultBoySwfName {
struct ArrayItem;

// BSTArray<ArrayItem*>: the shared heap block followed by the element count.
struct ItemArray : BSTArrayHeapAllocator, BSTArrayBase
{
    ArrayItem** items() const { return static_cast<ArrayItem**>(data); }
};

// Index of the first element equal to item, or -1.
int Find_BSTEventSink_HUDQuestVaultBoySwfName(const ItemArray* arArray, ArrayItem* const* arValue)
{
    int index = -1;
    for (uint32_t i = 0; i < arArray->size && index == -1; ++i)
    {
        if (arArray->items()[i] == *arValue)
            index = i;
    }
    return index;
}
}   // namespace ns_Find_BSTEventSink_HUDQuestVaultBoySwfName

// @f4 0x140a3edb0  bscore/bstarrayalg.h:197
namespace ns_Find_HasHUDMessagesEvent_ArrayEqualFunctor {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t Find_HasHUDMessagesEvent_ArrayEqualFunctor(BSTPointerArray* arArray, void* const* arValue, uint32_t aiStartIndex) {
    int32_t index = -1;
    for (uint32_t i = aiStartIndex; i < arArray->base.size && index == -1; ++i) {
        if (static_cast<void**>(arArray->allocator.data)[i] == *arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_HasHUDMessagesEvent_ArrayEqualFunctor

// @f4 0x140a3ee00  bscore/bstarrayalg.h:220
namespace ns_Find_BSTEventSink_HasHUDMessagesEvent {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t Find_BSTEventSink_HasHUDMessagesEvent(PointerArray* arArray, void* const& arValue)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < arArray->size && index == -1; ++i) {
        if (arArray->elements[i] == arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTEventSink_HasHUDMessagesEvent

// @f4 0x140a3ee50  bscore/bstarrayalg.h:197
namespace ns_Find_ShowingFeaturedItemVaultBoyEvent_ArrayEqualFunctor {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t Find_ShowingFeaturedItemVaultBoyEvent_ArrayEqualFunctor(BSTPointerArray* arArray, void* const* arValue, uint32_t aiStartIndex) {
    int32_t index = -1;
    for (uint32_t i = aiStartIndex; i < arArray->base.size && index == -1; ++i) {
        if (static_cast<void**>(arArray->allocator.data)[i] == *arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_ShowingFeaturedItemVaultBoyEvent_ArrayEqualFunctor

// @f4 0x140a3eea0  bscore/bstarrayalg.h:220
namespace ns_Find_BSTEventSink_ShowingFeaturedItemVaultBoyEvent {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t Find_BSTEventSink_ShowingFeaturedItemVaultBoyEvent(PointerArray* arArray, void* const& arValue)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < arArray->size && index == -1; ++i) {
        if (arArray->elements[i] == arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTEventSink_ShowingFeaturedItemVaultBoyEvent

// @f4 0x140a3eef0  bscore/bstsingleton.h:186
namespace ns_BSTSingletonSDM_InitSDM_ClearHUDMessagesEvent {
struct LazyStatic;
struct LazyResult;
struct LazyArgument;

LazyResult* BSTGlobalEvent_EventSource_ClearHUDMessagesEvent_ctor(LazyStatic* object, LazyArgument* argument);  // sets up the static object

extern LazyStatic BSTSingletonSDMOpStaticBuffer_cBuffer_ClearHUDMessagesEvent;   // the static object
extern LazyResult* BSTSingletonSDMBase_pinstanceS_ClearHUDMessagesEvent;  // the cached result

// src: reasoned name (one instance of a lazy initializer). Sets up the static object with the argument the first
// time.
void BSTSingletonSDM_InitSDM_ClearHUDMessagesEvent(LazyArgument* aArg1)
{
    if (!BSTSingletonSDMBase_pinstanceS_ClearHUDMessagesEvent) {
        BSTSingletonSDMBase_pinstanceS_ClearHUDMessagesEvent = BSTGlobalEvent_EventSource_ClearHUDMessagesEvent_ctor(&BSTSingletonSDMOpStaticBuffer_cBuffer_ClearHUDMessagesEvent, aArg1);
    }
}
}   // namespace ns_BSTSingletonSDM_InitSDM_ClearHUDMessagesEvent

// @f4 0x140a3ef20  bscore/bstsingleton.h:186
namespace ns_BSTSingletonSDM_InitSDM_BSTValueRequestEvent_CanDisplayNextHUDMessage {
struct LazyStatic;
struct LazyResult;
struct LazyArgument;

LazyResult* BSTGlobalEvent_EventSource_ctor_CanDisplayNextHUDMessage(LazyStatic* object, LazyArgument* argument);  // sets up the static object

extern LazyStatic BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_CanDisplayNextHUDMessage;   // the static object
extern LazyResult* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_CanDisplayNextHUDMessage;  // the cached result

// src: reasoned name (one instance of a lazy initializer). Sets up the static object with the argument the first
// time.
void BSTSingletonSDM_InitSDM_BSTValueRequestEvent_CanDisplayNextHUDMessage(LazyArgument* aArg1)
{
    if (!BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_CanDisplayNextHUDMessage) {
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_CanDisplayNextHUDMessage = BSTGlobalEvent_EventSource_ctor_CanDisplayNextHUDMessage(&BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_CanDisplayNextHUDMessage, aArg1);
    }
}
}   // namespace ns_BSTSingletonSDM_InitSDM_BSTValueRequestEvent_CanDisplayNextHUDMessage

// @f4 0x140a3ef50  bscore/bstsingleton.h:186
namespace ns_BSTSingletonSDM_InitSDM_BSTValueRequestEvent_HUDMessageDisplayDataEvent {
struct LazyStatic;
struct LazyResult;
struct LazyArgument;

LazyResult* BSTGlobalEvent_EventSource_ctor_HUDMessageDisplayDataEvent(LazyStatic* object, LazyArgument* argument);  // sets up the static object

extern LazyStatic BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_HUDMessageDisplayDataEvent;   // the static object
extern LazyResult* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HUDMessageDisplayDataEvent;  // the cached result

// src: reasoned name (one instance of a lazy initializer). Sets up the static object with the argument the first
// time.
void BSTSingletonSDM_InitSDM_BSTValueRequestEvent_HUDMessageDisplayDataEvent(LazyArgument* aArg1)
{
    if (!BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HUDMessageDisplayDataEvent) {
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HUDMessageDisplayDataEvent = BSTGlobalEvent_EventSource_ctor_HUDMessageDisplayDataEvent(&BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_HUDMessageDisplayDataEvent, aArg1);
    }
}
}   // namespace ns_BSTSingletonSDM_InitSDM_BSTValueRequestEvent_HUDMessageDisplayDataEvent

// @f4 0x140a3ef80  bscore/bstsingleton.h:186
namespace ns_BSTSingletonSDM_InitSDM_BSTValueRequestEvent_HUDQuestVaultBoySwfName {
struct LazyStatic;
struct LazyResult;
struct LazyArgument;

LazyResult* BSTGlobalEvent_EventSource_ctor_HUDQuestVaultBoySwfName(LazyStatic* object, LazyArgument* argument);  // sets up the static object

extern LazyStatic BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_HUDQuestVaultBoySwfName;   // the static object
extern LazyResult* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HUDQuestVaultBoySwfName;  // the cached result

// src: reasoned name (one instance of a lazy initializer). Sets up the static object with the argument the first
// time.
void BSTSingletonSDM_InitSDM_BSTValueRequestEvent_HUDQuestVaultBoySwfName(LazyArgument* aArg1)
{
    if (!BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HUDQuestVaultBoySwfName) {
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HUDQuestVaultBoySwfName = BSTGlobalEvent_EventSource_ctor_HUDQuestVaultBoySwfName(&BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_HUDQuestVaultBoySwfName, aArg1);
    }
}
}   // namespace ns_BSTSingletonSDM_InitSDM_BSTValueRequestEvent_HUDQuestVaultBoySwfName

// @f4 0x140a3efb0  bscore/bstsingleton.h:186
namespace ns_BSTSingletonSDM_InitSDM_BSTValueRequestEvent_HasHUDMessagesEvent {
struct LazyStatic;
struct LazyResult;
struct LazyArgument;

LazyResult* BSTGlobalEvent_EventSource_BSTValueRequestEvent_HasHUDMessagesEvent_ctor(LazyStatic* object, LazyArgument* argument);  // sets up the static object

extern LazyStatic BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_HasHUDMessagesEvent;   // the static object
extern LazyResult* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HasHUDMessagesEvent;  // the cached result

// src: reasoned name (one instance of a lazy initializer). Sets up the static object with the argument the first
// time.
void BSTSingletonSDM_InitSDM_BSTValueRequestEvent_HasHUDMessagesEvent(LazyArgument* aArg1)
{
    if (!BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HasHUDMessagesEvent) {
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HasHUDMessagesEvent = BSTGlobalEvent_EventSource_BSTValueRequestEvent_HasHUDMessagesEvent_ctor(&BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_HasHUDMessagesEvent, aArg1);
    }
}
}   // namespace ns_BSTSingletonSDM_InitSDM_BSTValueRequestEvent_HasHUDMessagesEvent

// @f4 0x140a3efe0  bscore/bstsingleton.h:186
namespace ns_BSTSingletonSDM_InitSDM_BSTValueRequestEvent_ShowingFeaturedItemVaultBoyEvent {
struct LazyStatic;
struct LazyResult;
struct LazyArgument;

LazyResult* BSTGlobalEvent_EventSource_ctor_ShowingFeaturedItemVaultBoyEvent(LazyStatic* object, LazyArgument* argument);  // sets up the static object

extern LazyStatic BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_ShowingFeaturedItemVaultBoyEvent;   // the static object
extern LazyResult* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ShowingFeaturedItemVaultBoyEvent;  // the cached result

// src: reasoned name (one instance of a lazy initializer). Sets up the static object with the argument the first
// time.
void BSTSingletonSDM_InitSDM_BSTValueRequestEvent_ShowingFeaturedItemVaultBoyEvent(LazyArgument* aArg1)
{
    if (!BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ShowingFeaturedItemVaultBoyEvent) {
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ShowingFeaturedItemVaultBoyEvent = BSTGlobalEvent_EventSource_ctor_ShowingFeaturedItemVaultBoyEvent(&BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_ShowingFeaturedItemVaultBoyEvent, aArg1);
    }
}
}   // namespace ns_BSTSingletonSDM_InitSDM_BSTValueRequestEvent_ShowingFeaturedItemVaultBoyEvent

// @f4 0x140a3f010  bscore/bstsingleton.h:186
namespace ns_BSTSingletonSDM_InitSDM_BSTGlobalEvent_CanDisplayNextHUDMessage {
struct LazyStatic;
struct LazyResult;
struct LazyArgument;

LazyResult* BSTGlobalEvent_EventSource_CanDisplayNextHUDMessage_ctor(LazyStatic* object, LazyArgument* argument);  // sets up the static object

extern LazyStatic BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_CanDisplayNextHUDMessage;   // the static object
extern LazyResult* BSTSingletonSDMBase_pinstanceS_EventSource_CanDisplayNextHUDMessage;  // the cached result

// src: reasoned name (one instance of a lazy initializer). Sets up the static object with the argument the first
// time.
void BSTSingletonSDM_InitSDM_BSTGlobalEvent_CanDisplayNextHUDMessage(LazyArgument* aArg1)
{
    if (!BSTSingletonSDMBase_pinstanceS_EventSource_CanDisplayNextHUDMessage) {
        BSTSingletonSDMBase_pinstanceS_EventSource_CanDisplayNextHUDMessage = BSTGlobalEvent_EventSource_CanDisplayNextHUDMessage_ctor(&BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_CanDisplayNextHUDMessage, aArg1);
    }
}
}   // namespace ns_BSTSingletonSDM_InitSDM_BSTGlobalEvent_CanDisplayNextHUDMessage

// @f4 0x140a3f040  bscore/bstsingleton.h:186
namespace ns_BSTSingletonSDM_InitSDM_BSTGlobalEvent_HUDMessageDisplayDataEvent {
struct LazyStatic;
struct LazyResult;
struct LazyArgument;

LazyResult* BSTGlobalEvent_EventSource_HUDMessageDisplayDataEvent_ctor(LazyStatic* object, LazyArgument* argument);  // sets up the static object

extern LazyStatic BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_HUDMessageDisplayDataEvent;   // the static object
extern LazyResult* BSTSingletonSDMBase_pinstanceS_EventSource_HUDMessageDisplayDataEvent;  // the cached result

// src: reasoned name (one instance of a lazy initializer). Sets up the static object with the argument the first
// time.
void BSTSingletonSDM_InitSDM_BSTGlobalEvent_HUDMessageDisplayDataEvent(LazyArgument* aArg1)
{
    if (!BSTSingletonSDMBase_pinstanceS_EventSource_HUDMessageDisplayDataEvent) {
        BSTSingletonSDMBase_pinstanceS_EventSource_HUDMessageDisplayDataEvent = BSTGlobalEvent_EventSource_HUDMessageDisplayDataEvent_ctor(&BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_HUDMessageDisplayDataEvent, aArg1);
    }
}
}   // namespace ns_BSTSingletonSDM_InitSDM_BSTGlobalEvent_HUDMessageDisplayDataEvent

// @f4 0x140a3f070  bscore/bstsingleton.h:186
namespace ns_BSTSingletonSDM_InitSDM_BSTGlobalEvent_HUDQuestVaultBoySwfName {
struct LazyStatic;
struct LazyResult;
struct LazyArgument;

LazyResult* BSTGlobalEvent_EventSource_HUDQuestVaultBoySwfName_ctor(LazyStatic* object, LazyArgument* argument);  // sets up the static object

extern LazyStatic BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_HUDQuestVaultBoySwfName;   // the static object
extern LazyResult* BSTSingletonSDMBase_pinstanceS_EventSource_HUDQuestVaultBoySwfName;  // the cached result

// src: reasoned name (one instance of a lazy initializer). Sets up the static object with the argument the first
// time.
void BSTSingletonSDM_InitSDM_BSTGlobalEvent_HUDQuestVaultBoySwfName(LazyArgument* aArg1)
{
    if (!BSTSingletonSDMBase_pinstanceS_EventSource_HUDQuestVaultBoySwfName) {
        BSTSingletonSDMBase_pinstanceS_EventSource_HUDQuestVaultBoySwfName = BSTGlobalEvent_EventSource_HUDQuestVaultBoySwfName_ctor(&BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_HUDQuestVaultBoySwfName, aArg1);
    }
}
}   // namespace ns_BSTSingletonSDM_InitSDM_BSTGlobalEvent_HUDQuestVaultBoySwfName

// @f4 0x140a3f0a0  bscore/bstsingleton.h:186
struct LazyStatic;
struct LazyResult;
struct LazyArgument;

LazyResult* BSTGlobalEvent_EventSource_HasHUDMessagesEvent_ctor(LazyStatic* object, LazyArgument* argument);  // sets up the static object

extern LazyStatic BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_HasHUDMessagesEvent;   // the static object
extern LazyResult* BSTSingletonSDMBase_pinstanceS_EventSource_HasHUDMessagesEvent;  // the cached result

// src: reasoned name (one instance of a lazy initializer). Sets up the static object with the argument the first
// time.
void BSTSingletonSDM_InitSDM_BSTGlobalEvent_HasHUDMessagesEvent(LazyArgument* argument)
{
    if (!BSTSingletonSDMBase_pinstanceS_EventSource_HasHUDMessagesEvent) {
        BSTSingletonSDMBase_pinstanceS_EventSource_HasHUDMessagesEvent = BSTGlobalEvent_EventSource_HasHUDMessagesEvent_ctor(&BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_HasHUDMessagesEvent, argument);
    }
}

// @f4 0x140a3f0d0  bscore/bstsingleton.h:186
namespace ns_BSTSingletonSDM_InitSDM_BSTGlobalEvent_ShowingFeaturedItemVaultBoyEvent {
struct LazyStatic;
struct LazyResult;
struct LazyArgument;

LazyResult* BSTGlobalEvent_EventSource_ShowingFeaturedItemVaultBoyEvent_ctor(LazyStatic* object, LazyArgument* argument);  // sets up the static object

extern LazyStatic BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_ShowingFeaturedItemVaultBoyEvent;   // the static object
extern LazyResult* BSTSingletonSDMBase_pinstanceS_EventSource_ShowingFeaturedItemVaultBoyEvent;  // the cached result

// src: reasoned name (one instance of a lazy initializer). Sets up the static object with the argument the first
// time.
void BSTSingletonSDM_InitSDM_BSTGlobalEvent_ShowingFeaturedItemVaultBoyEvent(LazyArgument* aArg1)
{
    if (!BSTSingletonSDMBase_pinstanceS_EventSource_ShowingFeaturedItemVaultBoyEvent) {
        BSTSingletonSDMBase_pinstanceS_EventSource_ShowingFeaturedItemVaultBoyEvent = BSTGlobalEvent_EventSource_ShowingFeaturedItemVaultBoyEvent_ctor(&BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_ShowingFeaturedItemVaultBoyEvent, aArg1);
    }
}
}   // namespace ns_BSTSingletonSDM_InitSDM_BSTGlobalEvent_ShowingFeaturedItemVaultBoyEvent

// @f4 0x140a3f100  bscore/bstsingleton.h:111
namespace ns_BSTSingletonSDMBase_InitSDM_ClearHUDMessagesEvent {
struct LazyStatic;
struct LazyResult;
struct LazyArgument;

LazyResult* BSTGlobalEvent_EventSource_ClearHUDMessagesEvent_ctor(LazyStatic* object, LazyArgument* argument);  // sets up the static object

extern LazyStatic BSTSingletonSDMOpStaticBuffer_cBuffer_ClearHUDMessagesEvent;   // the static object
extern LazyResult* BSTSingletonSDMBase_pinstanceS_ClearHUDMessagesEvent;  // the cached result

// src: reasoned name (one instance of a lazy initializer). Sets up the static object with the argument the first
// time.
void BSTSingletonSDMBase_InitSDM_ClearHUDMessagesEvent(LazyArgument* aArg1)
{
    if (!BSTSingletonSDMBase_pinstanceS_ClearHUDMessagesEvent) {
        BSTSingletonSDMBase_pinstanceS_ClearHUDMessagesEvent = BSTGlobalEvent_EventSource_ClearHUDMessagesEvent_ctor(&BSTSingletonSDMOpStaticBuffer_cBuffer_ClearHUDMessagesEvent, aArg1);
    }
}
}   // namespace ns_BSTSingletonSDMBase_InitSDM_ClearHUDMessagesEvent

// @f4 0x140a3f130  bscore/bstsingleton.h:111
namespace ns_BSTSingletonSDMBase_InitSDM_BSTValueRequestEvent_CanDisplayNextHUDMessage {
struct LazyStatic;
struct LazyResult;
struct LazyArgument;

LazyResult* BSTGlobalEvent_EventSource_ctor_CanDisplayNextHUDMessage(LazyStatic* object, LazyArgument* argument);  // sets up the static object

extern LazyStatic BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_CanDisplayNextHUDMessage;   // the static object
extern LazyResult* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_CanDisplayNextHUDMessage;  // the cached result

// src: reasoned name (one instance of a lazy initializer). Sets up the static object with the argument the first
// time.
void BSTSingletonSDMBase_InitSDM_BSTValueRequestEvent_CanDisplayNextHUDMessage(LazyArgument* aArg1)
{
    if (!BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_CanDisplayNextHUDMessage) {
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_CanDisplayNextHUDMessage = BSTGlobalEvent_EventSource_ctor_CanDisplayNextHUDMessage(&BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_CanDisplayNextHUDMessage, aArg1);
    }
}
}   // namespace ns_BSTSingletonSDMBase_InitSDM_BSTValueRequestEvent_CanDisplayNextHUDMessage

// @f4 0x140a3f160  bscore/bstsingleton.h:111
namespace ns_BSTSingletonSDMBase_InitSDM_BSTValueRequestEvent_HUDMessageDisplayDataEvent {
struct LazyStatic;
struct LazyResult;
struct LazyArgument;

LazyResult* BSTGlobalEvent_EventSource_ctor_HUDMessageDisplayDataEvent(LazyStatic* object, LazyArgument* argument);  // sets up the static object

extern LazyStatic BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_HUDMessageDisplayDataEvent;   // the static object
extern LazyResult* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HUDMessageDisplayDataEvent;  // the cached result

// src: reasoned name (one instance of a lazy initializer). Sets up the static object with the argument the first
// time.
void BSTSingletonSDMBase_InitSDM_BSTValueRequestEvent_HUDMessageDisplayDataEvent(LazyArgument* aArg1)
{
    if (!BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HUDMessageDisplayDataEvent) {
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HUDMessageDisplayDataEvent = BSTGlobalEvent_EventSource_ctor_HUDMessageDisplayDataEvent(&BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_HUDMessageDisplayDataEvent, aArg1);
    }
}
}   // namespace ns_BSTSingletonSDMBase_InitSDM_BSTValueRequestEvent_HUDMessageDisplayDataEvent

// @f4 0x140a3f190  bscore/bstsingleton.h:111
namespace ns_BSTSingletonSDMBase_InitSDM_BSTValueRequestEvent_HUDQuestVaultBoySwfName {
struct LazyStatic;
struct LazyResult;
struct LazyArgument;

LazyResult* BSTGlobalEvent_EventSource_ctor_HUDQuestVaultBoySwfName(LazyStatic* object, LazyArgument* argument);  // sets up the static object

extern LazyStatic BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_HUDQuestVaultBoySwfName;   // the static object
extern LazyResult* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HUDQuestVaultBoySwfName;  // the cached result

// src: reasoned name (one instance of a lazy initializer). Sets up the static object with the argument the first
// time.
void BSTSingletonSDMBase_InitSDM_BSTValueRequestEvent_HUDQuestVaultBoySwfName(LazyArgument* aArg1)
{
    if (!BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HUDQuestVaultBoySwfName) {
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HUDQuestVaultBoySwfName = BSTGlobalEvent_EventSource_ctor_HUDQuestVaultBoySwfName(&BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_HUDQuestVaultBoySwfName, aArg1);
    }
}
}   // namespace ns_BSTSingletonSDMBase_InitSDM_BSTValueRequestEvent_HUDQuestVaultBoySwfName

// @f4 0x140a3f1c0  bscore/bstsingleton.h:111
namespace ns_BSTSingletonSDMBase_InitSDM_BSTValueRequestEvent_HasHUDMessagesEvent {
struct LazyStatic;
struct LazyResult;
struct LazyArgument;

LazyResult* BSTGlobalEvent_EventSource_BSTValueRequestEvent_HasHUDMessagesEvent_ctor(LazyStatic* object, LazyArgument* argument);  // sets up the static object

extern LazyStatic BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_HasHUDMessagesEvent;   // the static object
extern LazyResult* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HasHUDMessagesEvent;  // the cached result

// src: reasoned name (one instance of a lazy initializer). Sets up the static object with the argument the first
// time.
void BSTSingletonSDMBase_InitSDM_BSTValueRequestEvent_HasHUDMessagesEvent(LazyArgument* aArg1)
{
    if (!BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HasHUDMessagesEvent) {
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HasHUDMessagesEvent = BSTGlobalEvent_EventSource_BSTValueRequestEvent_HasHUDMessagesEvent_ctor(&BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_HasHUDMessagesEvent, aArg1);
    }
}
}   // namespace ns_BSTSingletonSDMBase_InitSDM_BSTValueRequestEvent_HasHUDMessagesEvent

// @f4 0x140a3f1f0  bscore/bstsingleton.h:111
namespace ns_BSTSingletonSDMBase_InitSDM_BSTValueRequestEvent_ShowingFeaturedItemVaultBoyEvent {
struct LazyStatic;
struct LazyResult;
struct LazyArgument;

LazyResult* BSTGlobalEvent_EventSource_ctor_ShowingFeaturedItemVaultBoyEvent(LazyStatic* object, LazyArgument* argument);  // sets up the static object

extern LazyStatic BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_ShowingFeaturedItemVaultBoyEvent;   // the static object
extern LazyResult* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ShowingFeaturedItemVaultBoyEvent;  // the cached result

// src: reasoned name (one instance of a lazy initializer). Sets up the static object with the argument the first
// time.
void BSTSingletonSDMBase_InitSDM_BSTValueRequestEvent_ShowingFeaturedItemVaultBoyEvent(LazyArgument* aArg1)
{
    if (!BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ShowingFeaturedItemVaultBoyEvent) {
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ShowingFeaturedItemVaultBoyEvent = BSTGlobalEvent_EventSource_ctor_ShowingFeaturedItemVaultBoyEvent(&BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_ShowingFeaturedItemVaultBoyEvent, aArg1);
    }
}
}   // namespace ns_BSTSingletonSDMBase_InitSDM_BSTValueRequestEvent_ShowingFeaturedItemVaultBoyEvent

// @f4 0x140a3f220  bscore/bstsingleton.h:111
namespace ns_BSTSingletonSDMBase_InitSDM_EventSource_CanDisplayNextHUDMessage {
struct LazyStatic;
struct LazyResult;
struct LazyArgument;

LazyResult* BSTGlobalEvent_EventSource_CanDisplayNextHUDMessage_ctor(LazyStatic* object, LazyArgument* argument);  // sets up the static object

extern LazyStatic BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_CanDisplayNextHUDMessage;   // the static object
extern LazyResult* BSTSingletonSDMBase_pinstanceS_EventSource_CanDisplayNextHUDMessage;  // the cached result

// src: reasoned name (one instance of a lazy initializer). Sets up the static object with the argument the first
// time.
void BSTSingletonSDMBase_InitSDM_EventSource_CanDisplayNextHUDMessage(LazyArgument* aArg1)
{
    if (!BSTSingletonSDMBase_pinstanceS_EventSource_CanDisplayNextHUDMessage) {
        BSTSingletonSDMBase_pinstanceS_EventSource_CanDisplayNextHUDMessage = BSTGlobalEvent_EventSource_CanDisplayNextHUDMessage_ctor(&BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_CanDisplayNextHUDMessage, aArg1);
    }
}
}   // namespace ns_BSTSingletonSDMBase_InitSDM_EventSource_CanDisplayNextHUDMessage

// @f4 0x140a3f250  bscore/bstsingleton.h:111
namespace ns_BSTSingletonSDMBase_InitSDM_EventSource_HUDMessageDisplayDataEvent {
struct LazyStatic;
struct LazyResult;
struct LazyArgument;

LazyResult* BSTGlobalEvent_EventSource_HUDMessageDisplayDataEvent_ctor(LazyStatic* object, LazyArgument* argument);  // sets up the static object

extern LazyStatic BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_HUDMessageDisplayDataEvent;   // the static object
extern LazyResult* BSTSingletonSDMBase_pinstanceS_EventSource_HUDMessageDisplayDataEvent;  // the cached result

// src: reasoned name (one instance of a lazy initializer). Sets up the static object with the argument the first
// time.
void BSTSingletonSDMBase_InitSDM_EventSource_HUDMessageDisplayDataEvent(LazyArgument* aArg1)
{
    if (!BSTSingletonSDMBase_pinstanceS_EventSource_HUDMessageDisplayDataEvent) {
        BSTSingletonSDMBase_pinstanceS_EventSource_HUDMessageDisplayDataEvent = BSTGlobalEvent_EventSource_HUDMessageDisplayDataEvent_ctor(&BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_HUDMessageDisplayDataEvent, aArg1);
    }
}
}   // namespace ns_BSTSingletonSDMBase_InitSDM_EventSource_HUDMessageDisplayDataEvent

// @f4 0x140a3f280  bscore/bstsingleton.h:111
namespace ns_BSTSingletonSDMBase_InitSDM_EventSource_HUDQuestVaultBoySwfName {
struct LazyStatic;
struct LazyResult;
struct LazyArgument;

LazyResult* BSTGlobalEvent_EventSource_HUDQuestVaultBoySwfName_ctor(LazyStatic* object, LazyArgument* argument);  // sets up the static object

extern LazyStatic BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_HUDQuestVaultBoySwfName;   // the static object
extern LazyResult* BSTSingletonSDMBase_pinstanceS_EventSource_HUDQuestVaultBoySwfName;  // the cached result

// src: reasoned name (one instance of a lazy initializer). Sets up the static object with the argument the first
// time.
void BSTSingletonSDMBase_InitSDM_EventSource_HUDQuestVaultBoySwfName(LazyArgument* aArg1)
{
    if (!BSTSingletonSDMBase_pinstanceS_EventSource_HUDQuestVaultBoySwfName) {
        BSTSingletonSDMBase_pinstanceS_EventSource_HUDQuestVaultBoySwfName = BSTGlobalEvent_EventSource_HUDQuestVaultBoySwfName_ctor(&BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_HUDQuestVaultBoySwfName, aArg1);
    }
}
}   // namespace ns_BSTSingletonSDMBase_InitSDM_EventSource_HUDQuestVaultBoySwfName

// @f4 0x140a3f2b0  bscore/bstsingleton.h:111
namespace ns_BSTSingletonSDMBase_InitSDM_EventSource_HasHUDMessagesEvent {
struct LazyStatic;
struct LazyResult;
struct LazyArgument;

LazyResult* BSTGlobalEvent_EventSource_HasHUDMessagesEvent_ctor(LazyStatic* object, LazyArgument* argument);  // sets up the static object

extern LazyStatic BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_HasHUDMessagesEvent;   // the static object
extern LazyResult* BSTSingletonSDMBase_pinstanceS_EventSource_HasHUDMessagesEvent;  // the cached result

// src: reasoned name (one instance of a lazy initializer). Sets up the static object with the argument the first
// time.
void BSTSingletonSDMBase_InitSDM_EventSource_HasHUDMessagesEvent(LazyArgument* aArg1)
{
    if (!BSTSingletonSDMBase_pinstanceS_EventSource_HasHUDMessagesEvent) {
        BSTSingletonSDMBase_pinstanceS_EventSource_HasHUDMessagesEvent = BSTGlobalEvent_EventSource_HasHUDMessagesEvent_ctor(&BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_HasHUDMessagesEvent, aArg1);
    }
}
}   // namespace ns_BSTSingletonSDMBase_InitSDM_EventSource_HasHUDMessagesEvent

// @f4 0x140a3f2e0  bscore/bstsingleton.h:111
namespace ns_BSTSingletonSDMBase_InitSDM_EventSource_ShowingFeaturedItemVaultBoyEvent {
struct LazyStatic;
struct LazyResult;
struct LazyArgument;

LazyResult* BSTGlobalEvent_EventSource_ShowingFeaturedItemVaultBoyEvent_ctor(LazyStatic* object, LazyArgument* argument);  // sets up the static object

extern LazyStatic BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_ShowingFeaturedItemVaultBoyEvent;   // the static object
extern LazyResult* BSTSingletonSDMBase_pinstanceS_EventSource_ShowingFeaturedItemVaultBoyEvent;  // the cached result

// src: reasoned name (one instance of a lazy initializer). Sets up the static object with the argument the first
// time.
void BSTSingletonSDMBase_InitSDM_EventSource_ShowingFeaturedItemVaultBoyEvent(LazyArgument* aArg1)
{
    if (!BSTSingletonSDMBase_pinstanceS_EventSource_ShowingFeaturedItemVaultBoyEvent) {
        BSTSingletonSDMBase_pinstanceS_EventSource_ShowingFeaturedItemVaultBoyEvent = BSTGlobalEvent_EventSource_ShowingFeaturedItemVaultBoyEvent_ctor(&BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_ShowingFeaturedItemVaultBoyEvent, aArg1);
    }
}
}   // namespace ns_BSTSingletonSDMBase_InitSDM_EventSource_ShowingFeaturedItemVaultBoyEvent

// @f4 0x140a3f370  bscore/bstarrayalg.h:305
namespace ns_IsInArray_ClearHUDMessagesEvent_ArrayEqualFunctor {
// Element array with the engine's heap block at offset 0 and the element count at offset 0x10.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Returns whether the array holds an element equal to the key.
bool IsInArray_ClearHUDMessagesEvent_ArrayEqualFunctor(PointerArray* arArray, void** arValue) {
    int index = -1;
    for (uint32_t i = 0; i < arArray->base.size && index == -1; ++i) {
        if (static_cast<void**>(arArray->allocator.data)[i] == *arValue) {
            index = i;
        }
    }
    return index != -1;
}
}   // namespace ns_IsInArray_ClearHUDMessagesEvent_ArrayEqualFunctor

// @f4 0x140a3f3d0  bscore/bstarrayalg.h:310
namespace ns_IsInArray_BSTEventSink_ClearHUDMessagesEvent {
// Element array with the engine's heap block at offset 0 and the element count at offset 0x10.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Returns whether the array holds an element equal to the key.
bool IsInArray_BSTEventSink_ClearHUDMessagesEvent(PointerArray* arArray, void** arValue) {
    int index = -1;
    for (uint32_t i = 0; i < arArray->base.size && index == -1; ++i) {
        if (static_cast<void**>(arArray->allocator.data)[i] == *arValue) {
            index = i;
        }
    }
    return index != -1;
}
}   // namespace ns_IsInArray_BSTEventSink_ClearHUDMessagesEvent

// @f4 0x140a3f430  bscore/bstarrayalg.h:305
namespace ns_IsInArray_BSTValueRequestEvent_CanDisplayNextHUDMessage_ArrayEqualFunctor {
// Element array with the engine's heap block at offset 0 and the element count at offset 0x10.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Returns whether the array holds an element equal to the key.
bool IsInArray_BSTValueRequestEvent_CanDisplayNextHUDMessage_ArrayEqualFunctor(PointerArray* arArray, void** arValue) {
    int index = -1;
    for (uint32_t i = 0; i < arArray->base.size && index == -1; ++i) {
        if (static_cast<void**>(arArray->allocator.data)[i] == *arValue) {
            index = i;
        }
    }
    return index != -1;
}
}   // namespace ns_IsInArray_BSTValueRequestEvent_CanDisplayNextHUDMessage_ArrayEqualFunctor

// @f4 0x140a3f490  bscore/bstarrayalg.h:310
namespace ns_IsInArray_BSTEventSink_BSTValueRequestEvent_CanDisplayNextHUDMessage {
// Element array with the engine's heap block at offset 0 and the element count at offset 0x10.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Returns whether the array holds an element equal to the key.
bool IsInArray_BSTEventSink_BSTValueRequestEvent_CanDisplayNextHUDMessage(PointerArray* arArray, void** arValue) {
    int index = -1;
    for (uint32_t i = 0; i < arArray->base.size && index == -1; ++i) {
        if (static_cast<void**>(arArray->allocator.data)[i] == *arValue) {
            index = i;
        }
    }
    return index != -1;
}
}   // namespace ns_IsInArray_BSTEventSink_BSTValueRequestEvent_CanDisplayNextHUDMessage

// @f4 0x140a3f4f0  bscore/bstarrayalg.h:305
namespace ns_IsInArray_BSTValueRequestEvent_HUDMessageDisplayDataEvent_ArrayEqualFunctor {
// Element array with the engine's heap block at offset 0 and the element count at offset 0x10.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Returns whether the array holds an element equal to the key.
bool IsInArray_BSTValueRequestEvent_HUDMessageDisplayDataEvent_ArrayEqualFunctor(PointerArray* arArray, void** arValue) {
    int index = -1;
    for (uint32_t i = 0; i < arArray->base.size && index == -1; ++i) {
        if (static_cast<void**>(arArray->allocator.data)[i] == *arValue) {
            index = i;
        }
    }
    return index != -1;
}
}   // namespace ns_IsInArray_BSTValueRequestEvent_HUDMessageDisplayDataEvent_ArrayEqualFunctor

// @f4 0x140a3f550  bscore/bstarrayalg.h:310
namespace ns_IsInArray_BSTEventSink_BSTValueRequestEvent_HUDMessageDisplayDataEvent {
// Element array with the engine's heap block at offset 0 and the element count at offset 0x10.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Returns whether the array holds an element equal to the key.
bool IsInArray_BSTEventSink_BSTValueRequestEvent_HUDMessageDisplayDataEvent(PointerArray* arArray, void** arValue) {
    int index = -1;
    for (uint32_t i = 0; i < arArray->base.size && index == -1; ++i) {
        if (static_cast<void**>(arArray->allocator.data)[i] == *arValue) {
            index = i;
        }
    }
    return index != -1;
}
}   // namespace ns_IsInArray_BSTEventSink_BSTValueRequestEvent_HUDMessageDisplayDataEvent

// @f4 0x140a3f5b0  bscore/bstarrayalg.h:305
namespace ns_IsInArray_BSTValueRequestEvent_HUDQuestVaultBoySwfName_ArrayEqualFunctor {
// Element array with the engine's heap block at offset 0 and the element count at offset 0x10.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Returns whether the array holds an element equal to the key.
bool IsInArray_BSTValueRequestEvent_HUDQuestVaultBoySwfName_ArrayEqualFunctor(PointerArray* arArray, void** arValue) {
    int index = -1;
    for (uint32_t i = 0; i < arArray->base.size && index == -1; ++i) {
        if (static_cast<void**>(arArray->allocator.data)[i] == *arValue) {
            index = i;
        }
    }
    return index != -1;
}
}   // namespace ns_IsInArray_BSTValueRequestEvent_HUDQuestVaultBoySwfName_ArrayEqualFunctor

// @f4 0x140a3f610  bscore/bstarrayalg.h:310
namespace ns_IsInArray_BSTEventSink_BSTValueRequestEvent_HUDQuestVaultBoySwfName {
// Element array with the engine's heap block at offset 0 and the element count at offset 0x10.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Returns whether the array holds an element equal to the key.
bool IsInArray_BSTEventSink_BSTValueRequestEvent_HUDQuestVaultBoySwfName(PointerArray* arArray, void** arValue) {
    int index = -1;
    for (uint32_t i = 0; i < arArray->base.size && index == -1; ++i) {
        if (static_cast<void**>(arArray->allocator.data)[i] == *arValue) {
            index = i;
        }
    }
    return index != -1;
}
}   // namespace ns_IsInArray_BSTEventSink_BSTValueRequestEvent_HUDQuestVaultBoySwfName

// @f4 0x140a3f670  bscore/bstarrayalg.h:305
namespace ns_IsInArray_BSTValueRequestEvent_HasHUDMessagesEvent_ArrayEqualFunctor {
// Element array with the engine's heap block at offset 0 and the element count at offset 0x10.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Returns whether the array holds an element equal to the key.
bool IsInArray_BSTValueRequestEvent_HasHUDMessagesEvent_ArrayEqualFunctor(PointerArray* arArray, void** arValue) {
    int index = -1;
    for (uint32_t i = 0; i < arArray->base.size && index == -1; ++i) {
        if (static_cast<void**>(arArray->allocator.data)[i] == *arValue) {
            index = i;
        }
    }
    return index != -1;
}
}   // namespace ns_IsInArray_BSTValueRequestEvent_HasHUDMessagesEvent_ArrayEqualFunctor

// @f4 0x140a3f6d0  bscore/bstarrayalg.h:310
namespace ns_IsInArray_BSTEventSink_BSTValueRequestEvent_HasHUDMessagesEvent {
struct PointerArray : BSTArrayHeapAllocator, BSTArrayBase
{
    bool IsInArray_BSTEventSink_BSTValueRequestEvent_HasHUDMessagesEvent(void* const& item) const;
};

bool PointerArray::IsInArray_BSTEventSink_BSTValueRequestEvent_HasHUDMessagesEvent(void* const& arValue) const
{
    int index = -1;
    for (uint32_t i = 0; i < size && index == -1; ++i)
    {
        if (static_cast<void* const*>(data)[i] == arValue)
            index = i;
    }
    return index != -1;
}
}   // namespace ns_IsInArray_BSTEventSink_BSTValueRequestEvent_HasHUDMessagesEvent

// @f4 0x140a3f730  bscore/bstarrayalg.h:305
namespace ns_IsInArray_BSTValueRequestEvent_ShowingFeaturedItemVaultBoyEvent_ArrayEqualFunctor {
// Element array with the engine's heap block at offset 0 and the element count at offset 0x10.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Returns whether the array holds an element equal to the key.
bool IsInArray_BSTValueRequestEvent_ShowingFeaturedItemVaultBoyEvent_ArrayEqualFunctor(PointerArray* arArray, void** arValue) {
    int index = -1;
    for (uint32_t i = 0; i < arArray->base.size && index == -1; ++i) {
        if (static_cast<void**>(arArray->allocator.data)[i] == *arValue) {
            index = i;
        }
    }
    return index != -1;
}
}   // namespace ns_IsInArray_BSTValueRequestEvent_ShowingFeaturedItemVaultBoyEvent_ArrayEqualFunctor

// @f4 0x140a3f790  bscore/bstarrayalg.h:310
namespace ns_IsInArray_BSTEventSink_BSTValueRequestEvent_ShowingFeaturedItemVaultBoyEvent {
// Element array with the engine's heap block at offset 0 and the element count at offset 0x10.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Returns whether the array holds an element equal to the key.
bool IsInArray_BSTEventSink_BSTValueRequestEvent_ShowingFeaturedItemVaultBoyEvent(PointerArray* arArray, void** arValue) {
    int index = -1;
    for (uint32_t i = 0; i < arArray->base.size && index == -1; ++i) {
        if (static_cast<void**>(arArray->allocator.data)[i] == *arValue) {
            index = i;
        }
    }
    return index != -1;
}
}   // namespace ns_IsInArray_BSTEventSink_BSTValueRequestEvent_ShowingFeaturedItemVaultBoyEvent

// @f4 0x140a3f7f0  bscore/bstarrayalg.h:305
namespace ns_IsInArray_CanDisplayNextHUDMessage_ArrayEqualFunctor {
// Element array with the engine's heap block at offset 0 and the element count at offset 0x10.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Returns whether the array holds an element equal to the key.
bool IsInArray_CanDisplayNextHUDMessage_ArrayEqualFunctor(PointerArray* arArray, void** arValue) {
    int index = -1;
    for (uint32_t i = 0; i < arArray->base.size && index == -1; ++i) {
        if (static_cast<void**>(arArray->allocator.data)[i] == *arValue) {
            index = i;
        }
    }
    return index != -1;
}
}   // namespace ns_IsInArray_CanDisplayNextHUDMessage_ArrayEqualFunctor

// @f4 0x140a3f850  bscore/bstarrayalg.h:310
namespace ns_IsInArray_BSTEventSink_CanDisplayNextHUDMessage {
// Element array with the engine's heap block at offset 0 and the element count at offset 0x10.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Returns whether the array holds an element equal to the key.
bool IsInArray_BSTEventSink_CanDisplayNextHUDMessage(PointerArray* arArray, void** arValue) {
    int index = -1;
    for (uint32_t i = 0; i < arArray->base.size && index == -1; ++i) {
        if (static_cast<void**>(arArray->allocator.data)[i] == *arValue) {
            index = i;
        }
    }
    return index != -1;
}
}   // namespace ns_IsInArray_BSTEventSink_CanDisplayNextHUDMessage

// @f4 0x140a3f8b0  bscore/bstarrayalg.h:305
namespace ns_IsInArray_HUDMessageDisplayDataEvent_ArrayEqualFunctor {
// Element array with the engine's heap block at offset 0 and the element count at offset 0x10.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Returns whether the array holds an element equal to the key.
bool IsInArray_HUDMessageDisplayDataEvent_ArrayEqualFunctor(PointerArray* arArray, void** arValue) {
    int index = -1;
    for (uint32_t i = 0; i < arArray->base.size && index == -1; ++i) {
        if (static_cast<void**>(arArray->allocator.data)[i] == *arValue) {
            index = i;
        }
    }
    return index != -1;
}
}   // namespace ns_IsInArray_HUDMessageDisplayDataEvent_ArrayEqualFunctor

// @f4 0x140a3f910  bscore/bstarrayalg.h:310
namespace ns_IsInArray_BSTEventSink_HUDMessageDisplayDataEvent {
struct Element;

// A BSTArray of element pointers.
struct ElementArray : BSTArrayHeapAllocator, BSTArrayBase
{
    bool IsInArray_BSTEventSink_HUDMessageDisplayDataEvent(Element* const& item) const;
};

// Returns whether the array holds the given pointer.
bool ElementArray::IsInArray_BSTEventSink_HUDMessageDisplayDataEvent(Element* const& arValue) const
{
    int index = -1;
    for (uint32_t i = 0; i < size && index == -1; ++i)
    {
        if (static_cast<Element**>(data)[i] == arValue)
        {
            index = static_cast<int>(i);
        }
    }
    return index != -1;
}
}   // namespace ns_IsInArray_BSTEventSink_HUDMessageDisplayDataEvent

// @f4 0x140a3f970  bscore/bstarrayalg.h:305
namespace ns_IsInArray_HUDQuestVaultBoySwfName_ArrayEqualFunctor {
// Element array with the engine's heap block at offset 0 and the element count at offset 0x10.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Returns whether the array holds an element equal to the key.
bool IsInArray_HUDQuestVaultBoySwfName_ArrayEqualFunctor(PointerArray* arArray, void** arValue) {
    int index = -1;
    for (uint32_t i = 0; i < arArray->base.size && index == -1; ++i) {
        if (static_cast<void**>(arArray->allocator.data)[i] == *arValue) {
            index = i;
        }
    }
    return index != -1;
}
}   // namespace ns_IsInArray_HUDQuestVaultBoySwfName_ArrayEqualFunctor

// @f4 0x140a3f9d0  bscore/bstarrayalg.h:310
namespace ns_IsInArray_BSTEventSink_HUDQuestVaultBoySwfName {
// Element array with the engine's heap block at offset 0 and the element count at offset 0x10.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Returns whether the array holds an element equal to the key.
bool IsInArray_BSTEventSink_HUDQuestVaultBoySwfName(PointerArray* arArray, void** arValue) {
    int index = -1;
    for (uint32_t i = 0; i < arArray->base.size && index == -1; ++i) {
        if (static_cast<void**>(arArray->allocator.data)[i] == *arValue) {
            index = i;
        }
    }
    return index != -1;
}
}   // namespace ns_IsInArray_BSTEventSink_HUDQuestVaultBoySwfName

// @f4 0x140a3fa30  bscore/bstarrayalg.h:305
namespace ns_IsInArray_HasHUDMessagesEvent_ArrayEqualFunctor {
// Element array with the engine's heap block at offset 0 and the element count at offset 0x10.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Returns whether the array holds an element equal to the key.
bool IsInArray_HasHUDMessagesEvent_ArrayEqualFunctor(PointerArray* arArray, void** arValue) {
    int index = -1;
    for (uint32_t i = 0; i < arArray->base.size && index == -1; ++i) {
        if (static_cast<void**>(arArray->allocator.data)[i] == *arValue) {
            index = i;
        }
    }
    return index != -1;
}
}   // namespace ns_IsInArray_HasHUDMessagesEvent_ArrayEqualFunctor

// @f4 0x140a3fa90  bscore/bstarrayalg.h:310
namespace ns_IsInArray_BSTEventSink_HasHUDMessagesEvent {
// Element array with the engine's heap block at offset 0 and the element count at offset 0x10.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Returns whether the array holds an element equal to the key.
bool IsInArray_BSTEventSink_HasHUDMessagesEvent(PointerArray* arArray, void** arValue) {
    int index = -1;
    for (uint32_t i = 0; i < arArray->base.size && index == -1; ++i) {
        if (static_cast<void**>(arArray->allocator.data)[i] == *arValue) {
            index = i;
        }
    }
    return index != -1;
}
}   // namespace ns_IsInArray_BSTEventSink_HasHUDMessagesEvent

// @f4 0x140a3faf0  bscore/bstarrayalg.h:305
namespace ns_IsInArray_ShowingFeaturedItemVaultBoyEvent_ArrayEqualFunctor {
// Element array with the engine's heap block at offset 0 and the element count at offset 0x10.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Returns whether the array holds an element equal to the key.
bool IsInArray_ShowingFeaturedItemVaultBoyEvent_ArrayEqualFunctor(PointerArray* arArray, void** arValue) {
    int index = -1;
    for (uint32_t i = 0; i < arArray->base.size && index == -1; ++i) {
        if (static_cast<void**>(arArray->allocator.data)[i] == *arValue) {
            index = i;
        }
    }
    return index != -1;
}
}   // namespace ns_IsInArray_ShowingFeaturedItemVaultBoyEvent_ArrayEqualFunctor

// @f4 0x140a3fb50  bscore/bstarrayalg.h:310
namespace ns_IsInArray_BSTEventSink_ShowingFeaturedItemVaultBoyEvent {
// Element array with the engine's heap block at offset 0 and the element count at offset 0x10.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Returns whether the array holds an element equal to the key.
bool IsInArray_BSTEventSink_ShowingFeaturedItemVaultBoyEvent(PointerArray* arArray, void** arValue) {
    int index = -1;
    for (uint32_t i = 0; i < arArray->base.size && index == -1; ++i) {
        if (static_cast<void**>(arArray->allocator.data)[i] == *arValue) {
            index = i;
        }
    }
    return index != -1;
}
}   // namespace ns_IsInArray_BSTEventSink_ShowingFeaturedItemVaultBoyEvent

// @f4 0x140a3fbb0  bscore/BSTGlobalEvent.h:86
namespace ns_BSTGlobalEvent_Notify_BSTValueRequestEvent_HUDMessageDisplayDataEvent {
struct Pool;
struct Item;

// An object whose working part sits at +0x10.  src: reasoned name
struct Owner {
    char unknown000[0x10];
    Part part;
};

extern Owner* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HUDMessageDisplayDataEvent;
extern Owner* BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer;
extern Pool BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_HUDMessageDisplayDataEvent;
Owner* BSTGlobalEvent_EventSource_ctor_HUDMessageDisplayDataEvent(Pool* pool, Part* part);
void BSTEventSource_BSTValueRequestEvent_HUDMessageDisplayDataEvent_Notify(Part* part, Item* item);

// Creates the global on first use, then hands it the item.
void BSTGlobalEvent_Notify_BSTValueRequestEvent_HUDMessageDisplayDataEvent(Item* arEvent)
{
    if (!BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HUDMessageDisplayDataEvent)
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HUDMessageDisplayDataEvent = BSTGlobalEvent_EventSource_ctor_HUDMessageDisplayDataEvent(&BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_HUDMessageDisplayDataEvent, &BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer->part);
    BSTEventSource_BSTValueRequestEvent_HUDMessageDisplayDataEvent_Notify(&BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HUDMessageDisplayDataEvent->part, arEvent);
}
}   // namespace ns_BSTGlobalEvent_Notify_BSTValueRequestEvent_HUDMessageDisplayDataEvent

// @f4 0x140a3fc00  bscore/BSTGlobalEvent.h:86
namespace ns_BSTGlobalEvent_Notify_BSTValueRequestEvent_HUDQuestVaultBoySwfName {
struct Pool;
struct Item;

// An object whose working part sits at +0x10.  src: reasoned name
struct Owner {
    char unknown000[0x10];
    Part part;
};

extern Owner* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HUDQuestVaultBoySwfName;
extern Owner* BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer;
extern Pool BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_HUDQuestVaultBoySwfName;
Owner* BSTGlobalEvent_EventSource_ctor_HUDQuestVaultBoySwfName(Pool* pool, Part* part);
void BSTEventSource_BSTValueRequestEvent_HUDQuestVaultBoySwfName_Notify(Part* part, Item* item);

// Creates the global on first use, then hands it the item.
void BSTGlobalEvent_Notify_BSTValueRequestEvent_HUDQuestVaultBoySwfName(Item* arEvent)
{
    if (!BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HUDQuestVaultBoySwfName)
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HUDQuestVaultBoySwfName = BSTGlobalEvent_EventSource_ctor_HUDQuestVaultBoySwfName(&BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_HUDQuestVaultBoySwfName, &BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer->part);
    BSTEventSource_BSTValueRequestEvent_HUDQuestVaultBoySwfName_Notify(&BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HUDQuestVaultBoySwfName->part, arEvent);
}
}   // namespace ns_BSTGlobalEvent_Notify_BSTValueRequestEvent_HUDQuestVaultBoySwfName

// @f4 0x140a3fc50  bscore/BSTGlobalEvent.h:86
namespace ns_BSTGlobalEvent_Notify_HUDMessages {
struct Manager {
    char pad00[0x10];
    char items[1];  // 10
};

struct Source {
    char pad00[0x10];
    char data[1];   // 10
};

// The lazily created manager, the source it is built from, and the creator.
extern Manager* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ShowingFeaturedItemVaultBoyEvent;
extern Source* BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer;
extern char BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_ShowingFeaturedItemVaultBoyEvent[];
Manager* BSTGlobalEvent_EventSource_ctor_ShowingFeaturedItemVaultBoyEvent(void* storage, void* source);
void BSTEventSource_Notify_ShowingFeaturedItemVaultBoyEvent(void* items, void* item);

// Add `item` to the manager, creating the manager on first use.
void BSTGlobalEvent_Notify_HUDMessages(void* arEvent)
{
    Manager* manager = BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ShowingFeaturedItemVaultBoyEvent;
    if (manager == NULL)
    {
        manager = BSTGlobalEvent_EventSource_ctor_ShowingFeaturedItemVaultBoyEvent(BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_ShowingFeaturedItemVaultBoyEvent, BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer->data);
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ShowingFeaturedItemVaultBoyEvent = manager;
    }
    BSTEventSource_Notify_ShowingFeaturedItemVaultBoyEvent(manager->items, arEvent);
}
}   // namespace ns_BSTGlobalEvent_Notify_HUDMessages

// @f4 0x140a3fca0  bscore/BSTGlobalEvent.h:86
namespace ns_BSTGlobalEvent_Notify_CanDisplayNextHUDMessage {
struct Pool;
struct Item;

// An object whose working part sits at +0x10.  src: reasoned name
struct Owner {
    char unknown000[0x10];
    Part part;
};

extern Owner* BSTSingletonSDMBase_pinstanceS_EventSource_CanDisplayNextHUDMessage;
extern Owner* BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer;
extern Pool BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_CanDisplayNextHUDMessage;
Owner* BSTGlobalEvent_EventSource_CanDisplayNextHUDMessage_ctor(Pool* pool, Part* part);
void BSTEventSource_CanDisplayNextHUDMessage_Notify(Part* part, Item* item);

// Creates the global on first use, then hands it the item.
void BSTGlobalEvent_Notify_CanDisplayNextHUDMessage(Item* arEvent)
{
    if (!BSTSingletonSDMBase_pinstanceS_EventSource_CanDisplayNextHUDMessage)
        BSTSingletonSDMBase_pinstanceS_EventSource_CanDisplayNextHUDMessage = BSTGlobalEvent_EventSource_CanDisplayNextHUDMessage_ctor(&BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_CanDisplayNextHUDMessage, &BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer->part);
    BSTEventSource_CanDisplayNextHUDMessage_Notify(&BSTSingletonSDMBase_pinstanceS_EventSource_CanDisplayNextHUDMessage->part, arEvent);
}
}   // namespace ns_BSTGlobalEvent_Notify_CanDisplayNextHUDMessage

// @f4 0x140a3fcf0  bscore/BSTGlobalEvent.h:86
namespace ns_BSTGlobalEvent_Notify_HasHUDMessagesEvent {
struct Pool;
struct Item;

// An object whose working part sits at +0x10.  src: reasoned name
struct Owner {
    char unknown000[0x10];
    Part part;
};

extern Owner* BSTSingletonSDMBase_pinstanceS_EventSource_HasHUDMessagesEvent;
extern Owner* BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer;
extern Pool BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_HasHUDMessagesEvent;
Owner* BSTGlobalEvent_EventSource_HasHUDMessagesEvent_ctor(Pool* pool, Part* part);
void BSTEventSource_HasHUDMessagesEvent_Notify(Part* part, Item* item);

// Creates the global on first use, then hands it the item.
void BSTGlobalEvent_Notify_HasHUDMessagesEvent(Item* arEvent)
{
    if (!BSTSingletonSDMBase_pinstanceS_EventSource_HasHUDMessagesEvent)
        BSTSingletonSDMBase_pinstanceS_EventSource_HasHUDMessagesEvent = BSTGlobalEvent_EventSource_HasHUDMessagesEvent_ctor(&BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_HasHUDMessagesEvent, &BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer->part);
    BSTEventSource_HasHUDMessagesEvent_Notify(&BSTSingletonSDMBase_pinstanceS_EventSource_HasHUDMessagesEvent->part, arEvent);
}
}   // namespace ns_BSTGlobalEvent_Notify_HasHUDMessagesEvent

// @f4 0x140a3fd40  bscore/BSTGlobalEvent.h:58
namespace ns_BSTGlobalEvent_RegisterSink_ClearHUDMessagesEvent {
struct Manager {
    char pad00[0x10];
    char items[1];  // 10
};

struct Source {
    char pad00[0x10];
    char data[1];   // 10
};

// The lazily created manager, the source it is built from, and the creator.
extern Manager* BSTSingletonSDMBase_pinstanceS_ClearHUDMessagesEvent;
extern Source* BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer;
extern char BSTSingletonSDMOpStaticBuffer_cBuffer_ClearHUDMessagesEvent[];
Manager* BSTGlobalEvent_EventSource_ClearHUDMessagesEvent_ctor(void* storage, void* source);
void BSTEventSource_ClearHUDMessagesEvent_RegisterSink(void* items, void* item);

// Add `item` to the manager, creating the manager on first use.
void BSTGlobalEvent_RegisterSink_ClearHUDMessagesEvent(void* apSink)
{
    Manager* manager = BSTSingletonSDMBase_pinstanceS_ClearHUDMessagesEvent;
    if (manager == NULL)
    {
        manager = BSTGlobalEvent_EventSource_ClearHUDMessagesEvent_ctor(BSTSingletonSDMOpStaticBuffer_cBuffer_ClearHUDMessagesEvent, BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer->data);
        BSTSingletonSDMBase_pinstanceS_ClearHUDMessagesEvent = manager;
    }
    BSTEventSource_ClearHUDMessagesEvent_RegisterSink(manager->items, apSink);
}
}   // namespace ns_BSTGlobalEvent_RegisterSink_ClearHUDMessagesEvent

// @f4 0x140a3fd90  bscore/BSTGlobalEvent.h:58
namespace ns_BSTGlobalEvent_RegisterSink_HUDMessages {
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
void BSTEventSource_RegisterSink_CanDisplayNextHUDMessage(void* items, void* item);

// Add `item` to the manager, creating the manager on first use.
void BSTGlobalEvent_RegisterSink_CanDisplayNextHUDMessage(void* apSink)
{
    Manager* manager = BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_CanDisplayNextHUDMessage;
    if (manager == NULL)
    {
        manager = BSTGlobalEvent_EventSource_ctor_CanDisplayNextHUDMessage(BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_CanDisplayNextHUDMessage, BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer->data);
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_CanDisplayNextHUDMessage = manager;
    }
    BSTEventSource_RegisterSink_CanDisplayNextHUDMessage(manager->items, apSink);
}
}   // namespace ns_BSTGlobalEvent_RegisterSink_HUDMessages

// @f4 0x140a3fe30  bscore/BSTGlobalEvent.h:58
namespace ns_BSTGlobalEvent_RegisterSink_HUDMessageDisplayDataEvent {
extern unsigned __int64 BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer;
extern unsigned __int64 BSTSingletonSDMBase_pinstanceS_EventSource_HUDMessageDisplayDataEvent;
extern unsigned char BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_HUDMessageDisplayDataEvent[];

__int64 BSTGlobalEvent_EventSource_HUDMessageDisplayDataEvent_ctor(__int64, __int64);  // BSTGlobalEvent::EventSource<HUDMessageDisplayDataEvent>::EventSource<HUDMessageDisplayDataEvent>
void BSTEventSource_HUDMessageDisplayDataEvent_RegisterSink(__int64, __int64);  // BSTEventSource<HUDMessageDisplayDataEvent>::RegisterSink

// BSTGlobalEvent::RegisterSink<HUDMessageDisplayDataEvent>  // src: PDB 1.10.155
void BSTGlobalEvent_RegisterSink_HUDMessageDisplayDataEvent(void* apSink)
{
    __int64 v1 = BSTSingletonSDMBase_pinstanceS_EventSource_HUDMessageDisplayDataEvent;
    if ( !v1 )
    {
        v1 = BSTGlobalEvent_EventSource_HUDMessageDisplayDataEvent_ctor((__int64)BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_HUDMessageDisplayDataEvent, BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer + 16);
        BSTSingletonSDMBase_pinstanceS_EventSource_HUDMessageDisplayDataEvent = v1;
    }
    BSTEventSource_HUDMessageDisplayDataEvent_RegisterSink(v1 + 16, (__int64)apSink);
}
}   // namespace ns_BSTGlobalEvent_RegisterSink_HUDMessageDisplayDataEvent

// @f4 0x140a3fed0  bscore/BSTGlobalEvent.h:58
namespace ns_BSTGlobalEvent_RegisterSink_ShowingFeaturedItemVaultBoyEvent {
struct EventSink;

struct EventSource
{
    uint32_t lockOwner;
    uint32_t lockDepth;
};

struct EventRegistry
{
    void* dispatch;
    void* owner;
    EventSource source;
};

extern EventRegistry* BSTSingletonSDMBase_pinstanceS_EventSource_ShowingFeaturedItemVaultBoyEvent;
extern EventRegistry* BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer;
extern EventRegistry BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_ShowingFeaturedItemVaultBoyEvent;

EventRegistry* BSTGlobalEvent_EventSource_ShowingFeaturedItemVaultBoyEvent_ctor(EventRegistry* storage, EventSource* parent);
void BSTEventSource_ShowingFeaturedItemVaultBoyEvent_RegisterSink(EventSource* source, EventSink* sink);

void BSTGlobalEvent_RegisterSink_ShowingFeaturedItemVaultBoyEvent(EventSink* apSink)
{
    EventRegistry* registry = BSTSingletonSDMBase_pinstanceS_EventSource_ShowingFeaturedItemVaultBoyEvent;
    if (!registry)
    {
        registry = BSTGlobalEvent_EventSource_ShowingFeaturedItemVaultBoyEvent_ctor(&BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_ShowingFeaturedItemVaultBoyEvent, &BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer->source);
        BSTSingletonSDMBase_pinstanceS_EventSource_ShowingFeaturedItemVaultBoyEvent = registry;
    }

    return BSTEventSource_ShowingFeaturedItemVaultBoyEvent_RegisterSink(&registry->source, apSink);
}
}   // namespace ns_BSTGlobalEvent_RegisterSink_ShowingFeaturedItemVaultBoyEvent

// @f4 0x140a3ffe0  bscore/BSTArray.inl:43
namespace ns_BSTArray_BSTEventSink_ClearHUDMessagesEvent_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_BSTEventSink_ClearHUDMessagesEvent_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_BSTEventSink_ClearHUDMessagesEvent_BSTArrayHeapAllocator_ctor

// @f4 0x140a40000  bscore/BSTArray.inl:43
namespace ns_BSTArray_ctor_BSTValueRequestEvent_CanDisplayNextHUDMessage {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_BSTValueRequestEvent_CanDisplayNextHUDMessage(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_ctor_BSTValueRequestEvent_CanDisplayNextHUDMessage

// @f4 0x140a40020  bscore/BSTArray.inl:43
namespace ns_BSTArray_ctor_BSTValueRequestEvent_HUDMessageDisplayDataEvent {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_BSTValueRequestEvent_HUDMessageDisplayDataEvent(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_ctor_BSTValueRequestEvent_HUDMessageDisplayDataEvent

// @f4 0x140a40040  bscore/BSTArray.inl:43
namespace ns_BSTArray_ctor_HUDQuestVaultBoySwfName {
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* array);

// Heap-allocated array: allocator block, then the element count.
struct HeapArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    HeapArray* BSTArray_ctor_HUDQuestVaultBoySwfName();
};

HeapArray* HeapArray::BSTArray_ctor_HUDQuestVaultBoySwfName() {
    BSTArrayHeapAllocator_ctor(&allocator);
    BSTArrayBase_ctor(&base);
    return this;
}
}   // namespace ns_BSTArray_ctor_HUDQuestVaultBoySwfName

// @f4 0x140a40060  bscore/BSTArray.inl:43
namespace ns_BSTArray_ctor_HasHUDMessagesEvent {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_HasHUDMessagesEvent(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_ctor_HasHUDMessagesEvent

// @f4 0x140a40080  bscore/BSTArray.inl:43
namespace ns_BSTArray_ctor_BSTValueRequestEvent_ShowingFeaturedItemVaultBoyEvent {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_BSTValueRequestEvent_ShowingFeaturedItemVaultBoyEvent(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_ctor_BSTValueRequestEvent_ShowingFeaturedItemVaultBoyEvent

// @f4 0x140a400a0  bscore/BSTArray.inl:43
namespace ns_BSTArray_ctor_BSTEventSink_CanDisplayNextHUDMessage {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_BSTEventSink_CanDisplayNextHUDMessage(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_ctor_BSTEventSink_CanDisplayNextHUDMessage

// @f4 0x140a400c0  bscore/BSTArray.inl:43
namespace ns_BSTArray_ctor_BSTEventSink_HUDMessageDisplayDataEvent {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_BSTEventSink_HUDMessageDisplayDataEvent(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_ctor_BSTEventSink_HUDMessageDisplayDataEvent

// @f4 0x140a400e0  bscore/BSTArray.inl:43
namespace ns_BSTArray_BSTEventSink_HUDQuestVaultBoySwfName_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_BSTEventSink_HUDQuestVaultBoySwfName_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_BSTEventSink_HUDQuestVaultBoySwfName_BSTArrayHeapAllocator_ctor

// @f4 0x140a40100  bscore/BSTArray.inl:43
namespace ns_BSTArray_BSTEventSink_HasHUDMessagesEvent_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_BSTEventSink_HasHUDMessagesEvent_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_BSTEventSink_HasHUDMessagesEvent_BSTArrayHeapAllocator_ctor

// @f4 0x140a40120  bscore/BSTArray.inl:43
namespace ns_BSTArray_ctor_BSTEventSink_ShowingFeaturedItemVaultBoyEvent {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_BSTEventSink_ShowingFeaturedItemVaultBoyEvent(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_ctor_BSTEventSink_ShowingFeaturedItemVaultBoyEvent

// @f4 0x140a40240  bscore/bstevent.h:126
namespace ns_BSTEventSource_ClearHUDMessagesEvent_ctor {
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
struct LockedLists140A40240 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140A40240();
};

// Starts unlocked with empty lists.
LockedLists140A40240::LockedLists140A40240() : flag(false)
{
}
}   // namespace ns_BSTEventSource_ClearHUDMessagesEvent_ctor

// @f4 0x140a402b0  bscore/bstevent.h:126
namespace ns_BSTEventSource_BSTValueRequestEvent_CanDisplayNextHUDMessage_ctor {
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
struct LockedLists140A402B0 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140A402B0();
};

// Starts unlocked with empty lists.
LockedLists140A402B0::LockedLists140A402B0() : flag(false)
{
}
}   // namespace ns_BSTEventSource_BSTValueRequestEvent_CanDisplayNextHUDMessage_ctor

// @f4 0x140a40320  bscore/bstevent.h:126
namespace ns_BSTEventSource_BSTValueRequestEvent_HUDMessageDisplayDataEvent_ctor {
extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
extern void BSTArrayBase_ctor(BSTArrayBase* base);

// BSTArray<BSTEventSink<Event>*>: heap allocator, then the element count.  src: modding community
struct EventSinkArray {
    EventSinkArray() { BSTArrayHeapAllocator_ctor(&allocator); BSTArrayBase_ctor(&base); }
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// BSTEventSource<Event> (0x58 bytes); one copy of the template per event type.  src: modding community (layout)
class LocalBSTEventSource {
public:
    LocalBSTEventSource();
    EventSourceSpinLock lock;
    EventSinkArray sinks;
    EventSinkArray pendingRegisters;
    EventSinkArray pendingUnregisters;
    bool notifying;
};

// src: modding community (BSTEventSource<Event> default constructor; the event type is not recoverable here)
LocalBSTEventSource::LocalBSTEventSource() : notifying(false)
{
}
}   // namespace ns_BSTEventSource_BSTValueRequestEvent_HUDMessageDisplayDataEvent_ctor

// @f4 0x140a40390  bscore/bstevent.h:126
namespace ns_BSTEventSource_BSTValueRequestEvent_HUDQuestVaultBoySwfName_ctor {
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
struct LockedLists140A40390 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140A40390();
};

// Starts unlocked with empty lists.
LockedLists140A40390::LockedLists140A40390() : flag(false)
{
}
}   // namespace ns_BSTEventSource_BSTValueRequestEvent_HUDQuestVaultBoySwfName_ctor

// @f4 0x140a40400  bscore/bstevent.h:126
namespace ns_BSTEventSource_BSTValueRequestEvent_HasHUDMessagesEvent_ctor {
extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
extern void BSTArrayBase_ctor(BSTArrayBase* base);

// BSTArray<BSTEventSink<Event>*>: heap allocator, then the element count.  src: modding community
struct EventSinkArray {
    EventSinkArray() { BSTArrayHeapAllocator_ctor(&allocator); BSTArrayBase_ctor(&base); }
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// BSTEventSource<Event> (0x58 bytes); one copy of the template per event type.  src: modding community (layout)
class LocalBSTEventSource {
public:
    LocalBSTEventSource();
    EventSourceSpinLock lock;
    EventSinkArray sinks;
    EventSinkArray pendingRegisters;
    EventSinkArray pendingUnregisters;
    bool notifying;
};

// src: modding community (BSTEventSource<Event> default constructor; the event type is not recoverable here)
LocalBSTEventSource::LocalBSTEventSource() : notifying(false)
{
}
}   // namespace ns_BSTEventSource_BSTValueRequestEvent_HasHUDMessagesEvent_ctor

// @f4 0x140a40470  bscore/bstevent.h:126
namespace ns_BSTEventSource_ctor_ShowingFeaturedItemVaultBoyEvent {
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
struct LockedLists140A40470 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140A40470();
};

// Starts unlocked with empty lists.
LockedLists140A40470::LockedLists140A40470() : flag(false)
{
}
}   // namespace ns_BSTEventSource_ctor_ShowingFeaturedItemVaultBoyEvent

// @f4 0x140a404e0  bscore/bstevent.h:126
namespace ns_BSTEventSource_CanDisplayNextHUDMessage_ctor {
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
struct LockedLists140A404E0 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140A404E0();
};

// Starts unlocked with empty lists.
LockedLists140A404E0::LockedLists140A404E0() : flag(false)
{
}
}   // namespace ns_BSTEventSource_CanDisplayNextHUDMessage_ctor

// @f4 0x140a40550  bscore/bstevent.h:126
namespace ns_BSTEventSource_HUDMessageDisplayDataEvent_ctor {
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
struct LockedLists140A40550 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140A40550();
};

// Starts unlocked with empty lists.
LockedLists140A40550::LockedLists140A40550() : flag(false)
{
}
}   // namespace ns_BSTEventSource_HUDMessageDisplayDataEvent_ctor

// @f4 0x140a405c0  bscore/bstevent.h:126
namespace ns_BSTEventSource_HUDQuestVaultBoySwfName_ctor {
extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
extern void BSTArrayBase_ctor(BSTArrayBase* base);

// BSTArray<BSTEventSink<Event>*>: heap allocator, then the element count.  src: modding community
struct EventSinkArray {
    EventSinkArray() { BSTArrayHeapAllocator_ctor(&allocator); BSTArrayBase_ctor(&base); }
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// BSTEventSource<Event> (0x58 bytes); one copy of the template per event type.  src: modding community (layout)
class LocalBSTEventSource {
public:
    LocalBSTEventSource();
    EventSourceSpinLock lock;
    EventSinkArray sinks;
    EventSinkArray pendingRegisters;
    EventSinkArray pendingUnregisters;
    bool notifying;
};

// src: modding community (BSTEventSource<Event> default constructor; the event type is not recoverable here)
LocalBSTEventSource::LocalBSTEventSource() : notifying(false)
{
}
}   // namespace ns_BSTEventSource_HUDQuestVaultBoySwfName_ctor

// @f4 0x140a40630  bscore/bstevent.h:126
namespace ns_BSTEventSource_HasHUDMessagesEvent_ctor {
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
struct LockedLists140A40630 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140A40630();
};

// Starts unlocked with empty lists.
LockedLists140A40630::LockedLists140A40630() : flag(false)
{
}
}   // namespace ns_BSTEventSource_HasHUDMessagesEvent_ctor

// @f4 0x140a406a0  bscore/bstevent.h:126
namespace ns_BSTEventSource_ShowingFeaturedItemVaultBoyEvent_ctor {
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
struct LockedLists140A406A0 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140A406A0();
};

// Starts unlocked with empty lists.
LockedLists140A406A0::LockedLists140A406A0() : flag(false)
{
}
}   // namespace ns_BSTEventSource_ShowingFeaturedItemVaultBoyEvent_ctor

// @f4 0x140a40780  bscore/BSTOptional.h:142
namespace ns_BSTOptional_BSFixedString_ctor_HUDMessages {
// src: reasoned name. An optional value with its flag at +0x8.
struct OptionalCopiedF8 {
    char value[0x8];  // 00
    bool present;       // 8
};

void BSFixedString_ctor_2(OptionalCopiedF8* optional, const OptionalCopiedF8* other);  // copy-constructs the value

// src: reasoned name (one instance of an optional copy constructor template). Starts empty and copies the other
// value when it holds one.
OptionalCopiedF8* BSTOptional_BSFixedString_ctor_HUDMessages(OptionalCopiedF8* optional, const OptionalCopiedF8* arRHS)
{
    optional->present = false;
    if (arRHS->present) {
        BSFixedString_ctor_2(optional, arRHS);
        optional->present = true;
    }
    return optional;
}
}   // namespace ns_BSTOptional_BSFixedString_ctor_HUDMessages

// @f4 0x140a40c90  bscore/BSTValueEvent.h:192
namespace ns_BSTValueEventSink_HUDMessageDisplayDataEvent_ctor {
// vtable of BSTValueEventSink<HUDMessageDisplayDataEvent> (src: RTTI)
extern const void* const BSTValueEventSink_HUDMessageDisplayDataEvent_vftable[];

// The sink's vtable slot.  src: RTTI (stored first by the constructor)
struct SinkVtableSlot {
    const void* const* vtable;
    SinkVtableSlot() : vtable(BSTValueEventSink_HUDMessageDisplayDataEvent_vftable) {}
};

// BSTValueEventSink<HUDMessageDisplayDataEvent>: an event sink that keeps the last value it was sent.  src: RTTI
class BSTValueEventSink_HUDMessageDisplayDataEvent {
public: // members
    BSTValueEventSink_HUDMessageDisplayDataEvent();

    SinkVtableSlot vtable;
    uint8_t value[24];
    SinkFlag hasValue;
    uint8_t pad21[7];
    SinkFlag pending;
    uint8_t pad29[7];
    SinkLock lock;
};

// the value event source and the value request source this sink registers with, created on first use
extern char* BSTSingletonSDMBase_pinstanceS_EventSource_HUDMessageDisplayDataEvent;
extern char* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HUDMessageDisplayDataEvent;
extern uint8_t BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_HUDMessageDisplayDataEvent[];
extern uint8_t BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_HUDMessageDisplayDataEvent[];
extern char* BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer;
char* BSTGlobalEvent_EventSource_HUDMessageDisplayDataEvent_ctor(void* storage, void* heap);
char* BSTGlobalEvent_EventSource_ctor_HUDMessageDisplayDataEvent(void* storage, void* heap);
// register the sink with the event source; queue the sink for the current value
void BSTEventSource_HUDMessageDisplayDataEvent_RegisterSink(void* source, BSTValueEventSink_HUDMessageDisplayDataEvent* sink);
void BSTEventSource_BSTValueRequestEvent_HUDMessageDisplayDataEvent_Notify(void* source, BSTValueEventSink_HUDMessageDisplayDataEvent** sink);

// src: RTTI: constructor of BSTValueEventSink<HUDMessageDisplayDataEvent> (registers with the value event source)
BSTValueEventSink_HUDMessageDisplayDataEvent::BSTValueEventSink_HUDMessageDisplayDataEvent()
{
    char* source = BSTSingletonSDMBase_pinstanceS_EventSource_HUDMessageDisplayDataEvent;
    if (!source) {
        source = BSTGlobalEvent_EventSource_HUDMessageDisplayDataEvent_ctor(BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_HUDMessageDisplayDataEvent, BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer + 0x10);
        BSTSingletonSDMBase_pinstanceS_EventSource_HUDMessageDisplayDataEvent = source;
    }
    BSTEventSource_HUDMessageDisplayDataEvent_RegisterSink(source + 0x10, this);
    BSTValueEventSink_HUDMessageDisplayDataEvent* self = this;
    char* requests = BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HUDMessageDisplayDataEvent;
    if (!requests) {
        requests = BSTGlobalEvent_EventSource_ctor_HUDMessageDisplayDataEvent(BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_HUDMessageDisplayDataEvent, BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer + 0x10);
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HUDMessageDisplayDataEvent = requests;
    }
    BSTEventSource_BSTValueRequestEvent_HUDMessageDisplayDataEvent_Notify(requests + 0x10, &self);
}
}   // namespace ns_BSTValueEventSink_HUDMessageDisplayDataEvent_ctor

// @f4 0x140a40d40  bscore/BSTValueEvent.h:192
namespace ns_BSTValueEventSink_HUDQuestVaultBoySwfName_ctor {
// vtable of BSTValueEventSink<HUDQuestVaultBoySwfName> (src: RTTI)
extern const void* const BSTValueEventSink_HUDQuestVaultBoySwfName_vftable[];

// The sink's vtable slot.  src: RTTI (stored first by the constructor)
struct SinkVtableSlot {
    const void* const* vtable;
    SinkVtableSlot() : vtable(BSTValueEventSink_HUDQuestVaultBoySwfName_vftable) {}
};

// BSTValueEventSink<HUDQuestVaultBoySwfName>: an event sink that keeps the last value it was sent.  src: RTTI
class BSTValueEventSink_HUDQuestVaultBoySwfName {
public: // members
    BSTValueEventSink_HUDQuestVaultBoySwfName();

    SinkVtableSlot vtable;
    uint8_t value[8];
    SinkFlag hasValue;
    uint8_t pad11[7];
    SinkFlag pending;
    uint8_t pad19[7];
    SinkLock lock;
};

// the value event source and the value request source this sink registers with, created on first use
extern char* BSTSingletonSDMBase_pinstanceS_EventSource_HUDQuestVaultBoySwfName;
extern char* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HUDQuestVaultBoySwfName;
extern uint8_t BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_HUDQuestVaultBoySwfName[];
extern uint8_t BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_HUDQuestVaultBoySwfName[];
extern char* BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer;
char* BSTGlobalEvent_EventSource_HUDQuestVaultBoySwfName_ctor(void* storage, void* heap);
char* BSTGlobalEvent_EventSource_ctor_HUDQuestVaultBoySwfName(void* storage, void* heap);
// register the sink with the event source; queue the sink for the current value
void BSTEventSource_HUDQuestVaultBoySwfName_RegisterSink(void* source, BSTValueEventSink_HUDQuestVaultBoySwfName* sink);
void BSTEventSource_BSTValueRequestEvent_HUDQuestVaultBoySwfName_Notify(void* source, BSTValueEventSink_HUDQuestVaultBoySwfName** sink);

// src: RTTI: constructor of BSTValueEventSink<HUDQuestVaultBoySwfName> (registers with the value event source)
BSTValueEventSink_HUDQuestVaultBoySwfName::BSTValueEventSink_HUDQuestVaultBoySwfName()
{
    char* source = BSTSingletonSDMBase_pinstanceS_EventSource_HUDQuestVaultBoySwfName;
    if (!source) {
        source = BSTGlobalEvent_EventSource_HUDQuestVaultBoySwfName_ctor(BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_HUDQuestVaultBoySwfName, BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer + 0x10);
        BSTSingletonSDMBase_pinstanceS_EventSource_HUDQuestVaultBoySwfName = source;
    }
    BSTEventSource_HUDQuestVaultBoySwfName_RegisterSink(source + 0x10, this);
    BSTValueEventSink_HUDQuestVaultBoySwfName* self = this;
    char* requests = BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HUDQuestVaultBoySwfName;
    if (!requests) {
        requests = BSTGlobalEvent_EventSource_ctor_HUDQuestVaultBoySwfName(BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_HUDQuestVaultBoySwfName, BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer + 0x10);
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HUDQuestVaultBoySwfName = requests;
    }
    BSTEventSource_BSTValueRequestEvent_HUDQuestVaultBoySwfName_Notify(requests + 0x10, &self);
}
}   // namespace ns_BSTValueEventSink_HUDQuestVaultBoySwfName_ctor

// @f4 0x140a40df0  bscore/BSTValueEvent.h:192
namespace ns_BSTValueEventSink_ShowingFeaturedItemVaultBoyEvent_ctor {
// Value event ShowingFeaturedItemVaultBoyEvent.  src: RTTI
class ShowingFeaturedItemVaultBoyEvent {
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

extern GlobalEventSourceHolder* BSTSingletonSDMBase_pinstanceS_EventSource_ShowingFeaturedItemVaultBoyEvent;
extern GlobalEventSourceHolder* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ShowingFeaturedItemVaultBoyEvent;
extern char BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_ShowingFeaturedItemVaultBoyEvent[];
extern char BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_ShowingFeaturedItemVaultBoyEvent[];
extern char* BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer;

GlobalEventSourceHolder* BSTGlobalEvent_EventSource_ShowingFeaturedItemVaultBoyEvent_ctor(void* buffer, void* manager);
GlobalEventSourceHolder* BSTGlobalEvent_EventSource_ctor_ShowingFeaturedItemVaultBoyEvent(void* buffer, void* manager);
void BSTEventSource_ShowingFeaturedItemVaultBoyEvent_RegisterSink(void* source, BSTEventSink<ShowingFeaturedItemVaultBoyEvent>* sink);
void BSTEventSource_Notify_ShowingFeaturedItemVaultBoyEvent(void* source, BSTValueRequestEvent<ShowingFeaturedItemVaultBoyEvent>* event);

template <>
BSTValueEventSink<ShowingFeaturedItemVaultBoyEvent>::BSTValueEventSink()
{
    GlobalEventSourceHolder* holder = BSTSingletonSDMBase_pinstanceS_EventSource_ShowingFeaturedItemVaultBoyEvent;
    if (!holder) {
        holder = BSTGlobalEvent_EventSource_ShowingFeaturedItemVaultBoyEvent_ctor(BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_ShowingFeaturedItemVaultBoyEvent, BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer + 0x10);
        BSTSingletonSDMBase_pinstanceS_EventSource_ShowingFeaturedItemVaultBoyEvent = holder;
    }
    BSTEventSource_ShowingFeaturedItemVaultBoyEvent_RegisterSink(holder->source, this);

    BSTValueRequestEvent<ShowingFeaturedItemVaultBoyEvent> request;
    request.sink = this;
    GlobalEventSourceHolder* requestHolder = BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ShowingFeaturedItemVaultBoyEvent;
    if (!requestHolder) {
        requestHolder = BSTGlobalEvent_EventSource_ctor_ShowingFeaturedItemVaultBoyEvent(BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_ShowingFeaturedItemVaultBoyEvent, BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer + 0x10);
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ShowingFeaturedItemVaultBoyEvent = requestHolder;
    }
    BSTEventSource_Notify_ShowingFeaturedItemVaultBoyEvent(requestHolder->source, &request);
}
}   // namespace ns_BSTValueEventSink_ShowingFeaturedItemVaultBoyEvent_ctor

// @f4 0x140a40ea0  bscore/BSTValueEvent.h:323
namespace ns_BSTValueEventSource_CanDisplayNextHUDMessage_ctor {

// The spin lock's inline construction clears both state words with two stores
// and leaves the cleared value in the result register.  src: RTTI (vtable of
// the enclosing event source; every value event source shares this lock).
struct BSSpinLockInit
{
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;
    BSSpinLockInit() : owningThread(0), lockCount(0) {}
};

// The "has a value" flag, cleared when the source is constructed.
// src: reasoned name (the notification path tests it before dispatching).
struct ValueFlag
{
    bool value;
    ValueFlag() : value(false) {}
};

// Distributes the last value of an event to the sinks registered with it.
// src: RTTI (?$BSTValueEventSource@VCanDisplayNextHUDMessage@@)
template <class T>
class BSTValueEventSource
{
public:
    virtual ~BSTValueEventSource();

    BSTValueEventSource();

    T value;              // 0x08
    ValueFlag hasValue;   // 0x09
    BSSpinLockInit lock;  // 0x0c
};

// The global source this source registers itself with and its lazy pointer.
extern char BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_CanDisplayNextHUDMessage;
extern char* BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer;
extern void* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_CanDisplayNextHUDMessage;

extern void* BSTGlobalEvent_EventSource_ctor_CanDisplayNextHUDMessage(void* storage, char* owner);
extern void BSTEventSource_RegisterSink_CanDisplayNextHUDMessage(char* source, void* sink);
extern void BSTValueEventSource_CanDisplayNextHUDMessage_BroadcastEvent(void* source);

// Clears the flag and the lock, registers the source with the global event
// source (creating that source on first use), then publishes the value.
template <class T>
BSTValueEventSource<T>::BSTValueEventSource() : lock()
{
    void* source = BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_CanDisplayNextHUDMessage;
    if (!source)
    {
        source = BSTGlobalEvent_EventSource_ctor_CanDisplayNextHUDMessage(&BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_CanDisplayNextHUDMessage, BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer + 0x10);
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_CanDisplayNextHUDMessage = source;
    }
    BSTEventSource_RegisterSink_CanDisplayNextHUDMessage((char*)source + 0x10, this);
    BSTValueEventSource_CanDisplayNextHUDMessage_BroadcastEvent(this);
}

template BSTValueEventSource<CanDisplayNextHUDMessage>::BSTValueEventSource();
}   // namespace ns_BSTValueEventSource_CanDisplayNextHUDMessage_ctor

// @f4 0x140a417b0
namespace ns_BSTValueEventSink_BSTEventValueData_ctor_HUDQuestVaultBoySwfName {
// src: reasoned name. An optional 0x8-byte value (flag at +0x8) followed by a byte at +0x10.
struct OptionalWithByte_8_10 {
    char value[0x8];      // 00
    bool present;           // 8
    char unk9[0x7];  // 9
    uint8_t trailing;       // 10
};

void BSFixedString_ctor_2(OptionalWithByte_8_10* optional, const OptionalWithByte_8_10* other);  // copy-constructs the value

// src: reasoned name (one instance of a copy constructor, written out as a free function). Copies the optional
// value when the other has one, then the trailing byte; returns the copy.
OptionalWithByte_8_10* BSTValueEventSink_BSTEventValueData_ctor_HUDQuestVaultBoySwfName(OptionalWithByte_8_10* optional, const OptionalWithByte_8_10* other)
{
    optional->present = false;
    if (other->present) {
        BSFixedString_ctor_2(optional, other);
        optional->present = true;
    }
    optional->trailing = other->trailing;
    return optional;
}
}   // namespace ns_BSTValueEventSink_BSTEventValueData_ctor_HUDQuestVaultBoySwfName

// @f4 0x140a41850
namespace ns_ShowHUDMessageEvent_ctor_HUDMessages {

void BSFixedString_ctor_2(void* string, const void* other);  // copies one string

// src: reasoned name (one instance of a copy constructor, written out as a free function). Copies both strings and
// the three bytes; returns the copy.
ShowHUDMessageEvent* ShowHUDMessageEvent_ctor_HUDMessages(ShowHUDMessageEvent* record, const ShowHUDMessageEvent& other)
{
    BSFixedString_ctor_2(&record->MessageText, &other.MessageText);
    BSFixedString_ctor_2(&record->SoundName, &other.SoundName);
    record->CanBeThrottled = other.CanBeThrottled;
    record->IsWarningMessage = other.IsWarningMessage;
    record->IsRadioMessage = other.IsRadioMessage;
    return record;
}
}   // namespace ns_ShowHUDMessageEvent_ctor_HUDMessages

// @f4 0x140a418c0  bscore/BSTArray.inl:155
namespace ns_BSTArray_BSTEventSink_ClearHUDMessagesEvent_BSTArrayHeapAllocator_dtor {
struct BSTEventSinkClearHUDMessagesEvent;  // BSTEventSink<ClearHUDMessagesEvent>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<ClearHUDMessagesEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkClearHUDMessagesEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_BSTEventSink_ClearHUDMessagesEvent_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkClearHUDMessagesEventPtrArray::BSTArray_BSTEventSink_ClearHUDMessagesEvent_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_BSTEventSink_ClearHUDMessagesEvent_BSTArrayHeapAllocator_dtor

// @f4 0x140a41900  bscore/BSTArray.inl:155
namespace ns_BSTArray_dtor_BSTValueRequestEvent_CanDisplayNextHUDMessage {
struct BSTEventSinkBSTValueRequestEventCanDisplayNextHUDMessage;  // BSTEventSink<BSTValueRequestEvent<CanDisplayNextHUDMessage>>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<BSTValueRequestEvent<CanDisplayNextHUDMessage>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventCanDisplayNextHUDMessagePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_BSTValueRequestEvent_CanDisplayNextHUDMessage();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkBSTValueRequestEventCanDisplayNextHUDMessagePtrArray::BSTArray_dtor_BSTValueRequestEvent_CanDisplayNextHUDMessage()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_dtor_BSTValueRequestEvent_CanDisplayNextHUDMessage

// @f4 0x140a41940  bscore/BSTArray.inl:155
namespace ns_BSTArray_dtor_BSTValueRequestEvent_HUDMessageDisplayDataEvent {
struct BSTEventSinkBSTValueRequestEventHUDMessageDisplayDataEvent;  // BSTEventSink<BSTValueRequestEvent<HUDMessageDisplayDataEvent>>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<BSTValueRequestEvent<HUDMessageDisplayDataEvent>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventHUDMessageDisplayDataEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_BSTValueRequestEvent_HUDMessageDisplayDataEvent();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkBSTValueRequestEventHUDMessageDisplayDataEventPtrArray::BSTArray_dtor_BSTValueRequestEvent_HUDMessageDisplayDataEvent()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_dtor_BSTValueRequestEvent_HUDMessageDisplayDataEvent

// @f4 0x140a41980  bscore/BSTArray.inl:155
namespace ns_BSTArray_dtor_HUDQuestVaultBoySwfName {
struct BSTEventSinkBSTValueRequestEventHUDQuestVaultBoySwfName;  // BSTEventSink<BSTValueRequestEvent<HUDQuestVaultBoySwfName>>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<BSTValueRequestEvent<HUDQuestVaultBoySwfName>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventHUDQuestVaultBoySwfNamePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_HUDQuestVaultBoySwfName();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkBSTValueRequestEventHUDQuestVaultBoySwfNamePtrArray::BSTArray_dtor_HUDQuestVaultBoySwfName()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_dtor_HUDQuestVaultBoySwfName

// @f4 0x140a419c0  bscore/BSTArray.inl:155
namespace ns_BSTArray_dtor_HasHUDMessagesEvent {
struct BSTEventSinkBSTValueRequestEventHasHUDMessagesEvent;  // BSTEventSink<BSTValueRequestEvent<HasHUDMessagesEvent>>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<BSTValueRequestEvent<HasHUDMessagesEvent>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventHasHUDMessagesEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_HasHUDMessagesEvent();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkBSTValueRequestEventHasHUDMessagesEventPtrArray::BSTArray_dtor_HasHUDMessagesEvent()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_dtor_HasHUDMessagesEvent

// @f4 0x140a41a00  bscore/BSTArray.inl:155
namespace ns_BSTArray_dtor_BSTValueRequestEvent_ShowingFeaturedItemVaultBoyEvent {
struct BSTEventSinkBSTValueRequestEventShowingFeaturedItemVaultBoyEvent;  // BSTEventSink<BSTValueRequestEvent<ShowingFeaturedItemVaultBoyEvent>>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<BSTValueRequestEvent<ShowingFeaturedItemVaultBoyEvent>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventShowingFeaturedItemVaultBoyEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_BSTValueRequestEvent_ShowingFeaturedItemVaultBoyEvent();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkBSTValueRequestEventShowingFeaturedItemVaultBoyEventPtrArray::BSTArray_dtor_BSTValueRequestEvent_ShowingFeaturedItemVaultBoyEvent()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_dtor_BSTValueRequestEvent_ShowingFeaturedItemVaultBoyEvent

// @f4 0x140a41a40  bscore/BSTArray.inl:155
namespace ns_BSTArray_dtor_BSTEventSink_CanDisplayNextHUDMessage {
struct BSTEventSinkCanDisplayNextHUDMessage;  // BSTEventSink<CanDisplayNextHUDMessage>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<CanDisplayNextHUDMessage>*, BSTArrayHeapAllocator>
struct BSTEventSinkCanDisplayNextHUDMessagePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_BSTEventSink_CanDisplayNextHUDMessage();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkCanDisplayNextHUDMessagePtrArray::BSTArray_dtor_BSTEventSink_CanDisplayNextHUDMessage()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_dtor_BSTEventSink_CanDisplayNextHUDMessage

// @f4 0x140a41a80  bscore/BSTArray.inl:155
namespace ns_BSTArray_dtor_BSTEventSink_HUDMessageDisplayDataEvent {
struct BSTEventSinkHUDMessageDisplayDataEvent;  // BSTEventSink<HUDMessageDisplayDataEvent>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<HUDMessageDisplayDataEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkHUDMessageDisplayDataEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_BSTEventSink_HUDMessageDisplayDataEvent();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkHUDMessageDisplayDataEventPtrArray::BSTArray_dtor_BSTEventSink_HUDMessageDisplayDataEvent()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_dtor_BSTEventSink_HUDMessageDisplayDataEvent

// @f4 0x140a41ac0  bscore/BSTArray.inl:155
namespace ns_BSTArray_BSTEventSink_HUDQuestVaultBoySwfName_BSTArrayHeapAllocator_dtor {
struct BSTEventSinkHUDQuestVaultBoySwfName;  // BSTEventSink<HUDQuestVaultBoySwfName>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<HUDQuestVaultBoySwfName>*, BSTArrayHeapAllocator>
struct BSTEventSinkHUDQuestVaultBoySwfNamePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_BSTEventSink_HUDQuestVaultBoySwfName_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkHUDQuestVaultBoySwfNamePtrArray::BSTArray_BSTEventSink_HUDQuestVaultBoySwfName_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_BSTEventSink_HUDQuestVaultBoySwfName_BSTArrayHeapAllocator_dtor

// @f4 0x140a41b00  bscore/BSTArray.inl:155
namespace ns_BSTArray_BSTEventSink_HasHUDMessagesEvent_BSTArrayHeapAllocator_dtor {
struct BSTEventSinkHasHUDMessagesEvent;  // BSTEventSink<HasHUDMessagesEvent>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<HasHUDMessagesEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkHasHUDMessagesEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_BSTEventSink_HasHUDMessagesEvent_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkHasHUDMessagesEventPtrArray::BSTArray_BSTEventSink_HasHUDMessagesEvent_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_BSTEventSink_HasHUDMessagesEvent_BSTArrayHeapAllocator_dtor

// @f4 0x140a41b40  bscore/BSTArray.inl:155
namespace ns_BSTArray_dtor_BSTEventSink_ShowingFeaturedItemVaultBoyEvent {
struct BSTEventSinkShowingFeaturedItemVaultBoyEvent;  // BSTEventSink<ShowingFeaturedItemVaultBoyEvent>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<ShowingFeaturedItemVaultBoyEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkShowingFeaturedItemVaultBoyEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_BSTEventSink_ShowingFeaturedItemVaultBoyEvent();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkShowingFeaturedItemVaultBoyEventPtrArray::BSTArray_dtor_BSTEventSink_ShowingFeaturedItemVaultBoyEvent()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_dtor_BSTEventSink_ShowingFeaturedItemVaultBoyEvent

// @f4 0x140a41b80  bscore/BSTArray.inl:155
namespace ns_BSTArray_dtor_BSGFxFunctionBase {
// src: reasoned name. An object owned by the array and deleted through its virtual destructor.
class BSGFxFunctionBase {
public:
    virtual ~BSGFxFunctionBase();
};

// A BSTArray of owned object pointers on the engine heap.
struct OwnedItemArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

void BSTArrayBase_dtor(BSTArrayBase* base);                  // BSTArrayBase's destructor
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);  // BSTArrayHeapAllocator's destructor

// src: reasoned name (the destructor of a BSTArray that owns its items, one instance of the template, written out
// as a free function). Deletes every item, frees the block, then runs the base destructors.
void BSTArray_dtor_BSGFxFunctionBase(OwnedItemArray* array)
{
    BSGFxFunctionBase** items = static_cast<BSGFxFunctionBase**>(array->data);
    if (items) {
        uint32_t count = array->size;
        for (uint32_t i = 0; i < count; ++i, ++items) {
            if (*items) {
                delete *items;
            }
        }
        array->Deallocate();
        array->size = 0;
    }
    BSTArrayBase_dtor(array);
    BSTArrayHeapAllocator_dtor(array);
}
}   // namespace ns_BSTArray_dtor_BSGFxFunctionBase

// @f4 0x140a41cf0
namespace ns_BSTEventSource_ClearHUDMessagesEvent_dtor {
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
    void BSTEventSource_ClearHUDMessagesEvent_dtor();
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

void ObjectStub::BSTEventSource_ClearHUDMessagesEvent_dtor()
{
    DestroyOne(&this->third);
    DestroyOne(&this->second);
    DestroyOne(&this->first);
}
}   // namespace ns_BSTEventSource_ClearHUDMessagesEvent_dtor

// @f4 0x140a41d90
namespace ns_BSTEventSource_BSTValueRequestEvent_CanDisplayNextHUDMessage_dtor {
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
    void BSTEventSource_BSTValueRequestEvent_CanDisplayNextHUDMessage_dtor();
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

void ObjectStub::BSTEventSource_BSTValueRequestEvent_CanDisplayNextHUDMessage_dtor()
{
    DestroyOne(&this->third);
    DestroyOne(&this->second);
    DestroyOne(&this->first);
}
}   // namespace ns_BSTEventSource_BSTValueRequestEvent_CanDisplayNextHUDMessage_dtor

// @f4 0x140a41e30
namespace ns_BSTEventSource_BSTValueRequestEvent_HUDMessageDisplayDataEvent_dtor {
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
    void BSTEventSource_BSTValueRequestEvent_HUDMessageDisplayDataEvent_dtor();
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

void ObjectStub::BSTEventSource_BSTValueRequestEvent_HUDMessageDisplayDataEvent_dtor()
{
    DestroyOne(&this->third);
    DestroyOne(&this->second);
    DestroyOne(&this->first);
}
}   // namespace ns_BSTEventSource_BSTValueRequestEvent_HUDMessageDisplayDataEvent_dtor

// @f4 0x140a41ed0
namespace ns_BSTEventSource_BSTValueRequestEvent_HUDQuestVaultBoySwfName_dtor {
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
    void BSTEventSource_BSTValueRequestEvent_HUDQuestVaultBoySwfName_dtor();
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

void ObjectStub::BSTEventSource_BSTValueRequestEvent_HUDQuestVaultBoySwfName_dtor()
{
    DestroyOne(&this->third);
    DestroyOne(&this->second);
    DestroyOne(&this->first);
}
}   // namespace ns_BSTEventSource_BSTValueRequestEvent_HUDQuestVaultBoySwfName_dtor

// @f4 0x140a41f70
namespace ns_BSTEventSource_BSTValueRequestEvent_HasHUDMessagesEvent_dtor {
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
    void BSTEventSource_BSTValueRequestEvent_HasHUDMessagesEvent_dtor();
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

void ObjectStub::BSTEventSource_BSTValueRequestEvent_HasHUDMessagesEvent_dtor()
{
    DestroyOne(&this->third);
    DestroyOne(&this->second);
    DestroyOne(&this->first);
}
}   // namespace ns_BSTEventSource_BSTValueRequestEvent_HasHUDMessagesEvent_dtor

// @f4 0x140a42010
namespace ns_BSTEventSource_dtor_ShowingFeaturedItemVaultBoyEvent {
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
    void BSTEventSource_dtor_ShowingFeaturedItemVaultBoyEvent();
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

void ObjectStub::BSTEventSource_dtor_ShowingFeaturedItemVaultBoyEvent()
{
    DestroyOne(&this->third);
    DestroyOne(&this->second);
    DestroyOne(&this->first);
}
}   // namespace ns_BSTEventSource_dtor_ShowingFeaturedItemVaultBoyEvent

// @f4 0x140a420b0
namespace ns_BSTEventSource_CanDisplayNextHUDMessage_dtor {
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
    void BSTEventSource_CanDisplayNextHUDMessage_dtor();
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

void ObjectStub::BSTEventSource_CanDisplayNextHUDMessage_dtor()
{
    DestroyOne(&this->third);
    DestroyOne(&this->second);
    DestroyOne(&this->first);
}
}   // namespace ns_BSTEventSource_CanDisplayNextHUDMessage_dtor

// @f4 0x140a42150
namespace ns_BSTEventSource_HUDMessageDisplayDataEvent_dtor {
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
    void BSTEventSource_HUDMessageDisplayDataEvent_dtor();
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

void ObjectStub::BSTEventSource_HUDMessageDisplayDataEvent_dtor()
{
    DestroyOne(&this->third);
    DestroyOne(&this->second);
    DestroyOne(&this->first);
}
}   // namespace ns_BSTEventSource_HUDMessageDisplayDataEvent_dtor

// @f4 0x140a421f0
namespace ns_BSTEventSource_HUDQuestVaultBoySwfName_dtor {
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
    void BSTEventSource_HUDQuestVaultBoySwfName_dtor();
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

void ObjectStub::BSTEventSource_HUDQuestVaultBoySwfName_dtor()
{
    DestroyOne(&this->third);
    DestroyOne(&this->second);
    DestroyOne(&this->first);
}
}   // namespace ns_BSTEventSource_HUDQuestVaultBoySwfName_dtor

// @f4 0x140a42290
namespace ns_BSTEventSource_HasHUDMessagesEvent_dtor {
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
    void BSTEventSource_HasHUDMessagesEvent_dtor();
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

void ObjectStub::BSTEventSource_HasHUDMessagesEvent_dtor()
{
    DestroyOne(&this->third);
    DestroyOne(&this->second);
    DestroyOne(&this->first);
}
}   // namespace ns_BSTEventSource_HasHUDMessagesEvent_dtor

// @f4 0x140a42330
namespace ns_BSTEventSource_ShowingFeaturedItemVaultBoyEvent_dtor {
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
    void BSTEventSource_ShowingFeaturedItemVaultBoyEvent_dtor();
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

void ObjectStub::BSTEventSource_ShowingFeaturedItemVaultBoyEvent_dtor()
{
    DestroyOne(&this->third);
    DestroyOne(&this->second);
    DestroyOne(&this->first);
}
}   // namespace ns_BSTEventSource_ShowingFeaturedItemVaultBoyEvent_dtor

// @f4 0x140a423d0  bscore/BSTOptional.h:178
namespace ns_BSTOptional_ShowHUDMessageEvent_dtor {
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
void BSTOptional_ShowHUDMessageEvent_dtor(OptionalStringPairF18* optional)
{
    if (optional->present) {
        BSFixedString_dtor(&optional->second);
        BSFixedString_dtor(&optional->first);
        optional->present = false;
    }
}
}   // namespace ns_BSTOptional_ShowHUDMessageEvent_dtor

// @f4 0x140a42400  bscore/BSTOptional.h:178
namespace ns_BSTOptional_BSFixedString_dtor {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    uint8_t unk08;
};

void BSFixedString_dtor(NiAVObject* object);

void BSTOptional_BSFixedString_dtor(NiAVObject* apArg1)
{
    if (apArg1->unk08 != 0) {
        BSFixedString_dtor(apArg1);
        apArg1->unk08 = 0;
    }
}
}   // namespace ns_BSTOptional_BSFixedString_dtor

// @f4 0x140a42630  bscore/BSTValueEvent.h:201
namespace ns_BSTValueEventSink_HUDMessageDisplayDataEvent_dtor {
class BSFixedString {
public:
    ~BSFixedString() throw();
    const char* data;
};

class HUDMessageDisplayDataEvent {
public:
    BSFixedString text;
    BSFixedString icon;
    uint64_t extra;
};

void BSTEventSource_HUDMessageDisplayDataEvent_UnregisterSink(void* source, void* sink) throw();

struct ValueEventSourceSingleton {
    void* pad00[2];
    char source[1];     // BSTEventSource<...> at +0x10
};

extern ValueEventSourceSingleton* BSTSingletonSDMBase_pinstanceS_EventSource_HUDMessageDisplayDataEvent;

template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink() throw() {}
    virtual int ProcessEvent(const Event* event, void* source) { return 0; }
};

inline void UnregisterValueSink(BSTEventSink<HUDMessageDisplayDataEvent>* sink) {
    if (BSTSingletonSDMBase_pinstanceS_EventSource_HUDMessageDisplayDataEvent)
        BSTEventSource_HUDMessageDisplayDataEvent_UnregisterSink(BSTSingletonSDMBase_pinstanceS_EventSource_HUDMessageDisplayDataEvent->source, sink);
}

template <class Event>
class BSTValueEventSink : public BSTEventSink<Event> {
public:
    struct Optional {
        uint64_t storage[sizeof(Event) / 8];
        bool hasValue;
        Optional() throw() {}
        ~Optional() throw() {
            if (hasValue) {
                ((Event*)storage)->~Event();
                hasValue = false;
            }
        }
    };

    virtual ~BSTValueEventSink() throw() { UnregisterValueSink(this); }
    virtual int ProcessEvent(const Event* event, void* source) { return 0; }

    Optional value;
};

template class BSTValueEventSink<HUDMessageDisplayDataEvent>;
}   // namespace ns_BSTValueEventSink_HUDMessageDisplayDataEvent_dtor

// @f4 0x140a42690  bscore/BSTValueEvent.h:201
namespace ns_BSTValueEventSink_HUDQuestVaultBoySwfName_dtor {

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

// src: RTTI (HUDQuestVaultBoySwfName): the event, seen only as its 0x8 bytes.
class HUDQuestVaultBoySwfName {
public:
    char unk[0x8];
};

extern BSTValueEventSourceSingleton<HUDQuestVaultBoySwfName>* BSTSingletonSDMBase_pinstanceS_EventSource_HUDQuestVaultBoySwfName;  // the event's value source

void BSTEventSource_HUDQuestVaultBoySwfName_UnregisterSink(void* eventSource, void* sink) throw();  // removes the sink from the event source
void BSFixedString_dtor(HUDQuestVaultBoySwfName* value) throw();  // destroys the value

// src: reasoned name. Destroys a sink's kept value, when there is one, as it goes out of scope.
struct KeptValueRelease_HUDQuestVaultBoySwfName {
    ~KeptValueRelease_HUDQuestVaultBoySwfName()
    {
        if (*present) {
            BSFixedString_dtor(value);
            *present = false;
        }
    }

    HUDQuestVaultBoySwfName* value;
    bool* present;
};

// Takes the sink off the value source; the kept value is destroyed last.
template <>
inline BSTValueEventSink<HUDQuestVaultBoySwfName>::~BSTValueEventSink()
{
    KeptValueRelease_HUDQuestVaultBoySwfName release = { &value, &hasValue };
    if (BSTSingletonSDMBase_pinstanceS_EventSource_HUDQuestVaultBoySwfName) {
        BSTEventSource_HUDQuestVaultBoySwfName_UnregisterSink(BSTSingletonSDMBase_pinstanceS_EventSource_HUDQuestVaultBoySwfName->eventSource, this);
    }
}

// src: RTTI (BSTValueEventSink<HUDQuestVaultBoySwfName>'s destructor, written out as a free function).
void BSTValueEventSink_HUDQuestVaultBoySwfName_dtor(BSTValueEventSink<HUDQuestVaultBoySwfName>* sink)
{
    sink->BSTValueEventSink<HUDQuestVaultBoySwfName>::~BSTValueEventSink();
}
}   // namespace ns_BSTValueEventSink_HUDQuestVaultBoySwfName_dtor

// @f4 0x140a426f0  bscore/BSTValueEvent.h:201
namespace ns_BSTValueEventSink_ShowingFeaturedItemVaultBoyEvent_dtor {
// BSTValueEventSink<ShowingFeaturedItemVaultBoyEvent>: an event sink that keeps the last value it was sent.  src: RTTI
struct BSTValueEventSink_ShowingFeaturedItemVaultBoyEvent {
    const void* const* vtable;
    bool value;
    bool hasValue;
};

// vtables of BSTValueEventSink<ShowingFeaturedItemVaultBoyEvent> and of its base BSTEventSink<ShowingFeaturedItemVaultBoyEvent> (src: RTTI)
extern const void* const BSTValueEventSink_ShowingFeaturedItemVaultBoyEvent_vftable[];
extern const void* const BSTEventSink_ShowingFeaturedItemVaultBoyEvent_vftable[];
// the value event source this sink registers with (null once it is gone); its BSTEventSource lives at +0x10
extern char* BSTSingletonSDMBase_pinstanceS_EventSource_ShowingFeaturedItemVaultBoyEvent;
// BSTEventSource<ShowingFeaturedItemVaultBoyEvent>::UnregisterSink
void BSTEventSource_ShowingFeaturedItemVaultBoyEvent_UnregisterSink(void* source, void* sink);

// src: RTTI: destructor of BSTValueEventSink<ShowingFeaturedItemVaultBoyEvent> (unregisters itself, drops the cached value)
void DestroyBSTValueEventSink_ShowingFeaturedItemVaultBoyEvent(BSTValueEventSink_ShowingFeaturedItemVaultBoyEvent* sink)
{
    sink->vtable = BSTValueEventSink_ShowingFeaturedItemVaultBoyEvent_vftable;
    if (BSTSingletonSDMBase_pinstanceS_EventSource_ShowingFeaturedItemVaultBoyEvent) {
        BSTEventSource_ShowingFeaturedItemVaultBoyEvent_UnregisterSink(BSTSingletonSDMBase_pinstanceS_EventSource_ShowingFeaturedItemVaultBoyEvent + 0x10, sink);
    }
    bool& has = sink->hasValue;
    if (has) {
        has = false;
    }
    sink->vtable = BSTEventSink_ShowingFeaturedItemVaultBoyEvent_vftable;
}
}   // namespace ns_BSTValueEventSink_ShowingFeaturedItemVaultBoyEvent_dtor

// @f4 0x140a42740  bscore/BSTValueEvent.h:343
namespace ns_BSTValueEventSource_CanDisplayNextHUDMessage_dtor {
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

extern BSTValueEventSourceSingleton<BSTValueRequestEvent<CanDisplayNextHUDMessage>>* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_CanDisplayNextHUDMessage;  // where requests come from

void BSTEventSource_UnregisterSink_CanDisplayNextHUDMessage(void* eventSource, void* sink) throw();                   // removes the sink from the request source
void BSTValueEventSource_CanDisplayNextHUDMessage_BroadcastEvent(BSTValueEventSource<CanDisplayNextHUDMessage>* source) throw();  // sends the (now empty) value

// Stops answering requests, then empties the value and tells the sinks, under the lock.
template <>
__forceinline BSTValueEventSource<CanDisplayNextHUDMessage>::~BSTValueEventSource()
{
    if (BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_CanDisplayNextHUDMessage) {
        BSTEventSource_UnregisterSink_CanDisplayNextHUDMessage(BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_CanDisplayNextHUDMessage->eventSource, this);
    }
    {
        BSAutoSpinLock locker(&lock);
        value.Reset();
        BSTValueEventSource_CanDisplayNextHUDMessage_BroadcastEvent(this);
    }
}

// src: RTTI (BSTValueEventSource<CanDisplayNextHUDMessage>'s destructor, written out as a free function).
void BSTValueEventSource_CanDisplayNextHUDMessage_dtor(BSTValueEventSource<CanDisplayNextHUDMessage>* source)
{
    source->BSTValueEventSource<CanDisplayNextHUDMessage>::~BSTValueEventSource();
}
}   // namespace ns_BSTValueEventSource_CanDisplayNextHUDMessage_dtor

// @f4 0x140a427d0  bscore/BSTValueEvent.h:343
namespace ns_BSTValueEventSource_HasHUDMessagesEvent_dtor {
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

extern BSTValueEventSourceSingleton<BSTValueRequestEvent<HasHUDMessagesEvent>>* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HasHUDMessagesEvent;  // where requests come from

void BSTEventSource_BSTValueRequestEvent_HasHUDMessagesEvent_UnregisterSink(void* eventSource, void* sink) throw();                   // removes the sink from the request source
void BSTValueEventSource_HasHUDMessagesEvent_BroadcastEvent(BSTValueEventSource<HasHUDMessagesEvent>* source) throw();  // sends the (now empty) value

// Stops answering requests, then empties the value and tells the sinks, under the lock.
template <>
__forceinline BSTValueEventSource<HasHUDMessagesEvent>::~BSTValueEventSource()
{
    if (BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HasHUDMessagesEvent) {
        BSTEventSource_BSTValueRequestEvent_HasHUDMessagesEvent_UnregisterSink(BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HasHUDMessagesEvent->eventSource, this);
    }
    {
        BSAutoSpinLock locker(&lock);
        value.Reset();
        BSTValueEventSource_HasHUDMessagesEvent_BroadcastEvent(this);
    }
}

// src: RTTI (BSTValueEventSource<HasHUDMessagesEvent>'s destructor, written out as a free function).
void BSTValueEventSource_HasHUDMessagesEvent_dtor(BSTValueEventSource<HasHUDMessagesEvent>* source)
{
    source->BSTValueEventSource<HasHUDMessagesEvent>::~BSTValueEventSource();
}
}   // namespace ns_BSTValueEventSource_HasHUDMessagesEvent_dtor

// @f4 0x140a42860
namespace ns_BSTGlobalEvent_EventSource_ClearHUDMessagesEvent_dtor {
// vftable of BSTEventSink<BSTGlobalEvent::KillSDMEvent>.  src: RTTI
extern const void* const BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable[];
// The event source's singleton pointer.
extern void* BSTSingletonSDMBase_pinstanceS_ClearHUDMessagesEvent;

struct LocalEventSource {
    const void* const* vftable;  // 00
    char pad08[8];
    char source[0x50];           // 10

    void BSTGlobalEvent_EventSource_ClearHUDMessagesEvent_dtor();
};
// BSTEventSource destructor.
void BSTEventSource_ClearHUDMessagesEvent_dtor(void* source);

// BSTGlobalEvent::EventSource<...> destructor: destroy the source, become a KillSDMEvent sink, clear the singleton.
void LocalEventSource::BSTGlobalEvent_EventSource_ClearHUDMessagesEvent_dtor()
{
    BSTEventSource_ClearHUDMessagesEvent_dtor(source);
    vftable = BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable;
    BSTSingletonSDMBase_pinstanceS_ClearHUDMessagesEvent = NULL;
}
}   // namespace ns_BSTGlobalEvent_EventSource_ClearHUDMessagesEvent_dtor

// @f4 0x140a42890
namespace ns_BSTGlobalEvent_EventSource_dtor_CanDisplayNextHUDMessage {
void BSTEventSource_BSTValueRequestEvent_CanDisplayNextHUDMessage_dtor(void* member);
extern const char BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable[];
extern void* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_CanDisplayNextHUDMessage;

void BSTGlobalEvent_EventSource_dtor_CanDisplayNextHUDMessage(RegisteredObject* self)
{
    BSTEventSource_BSTValueRequestEvent_CanDisplayNextHUDMessage_dtor(&self->cleanupMember);
    self->dispatch = BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable;
    BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_CanDisplayNextHUDMessage = nullptr;
}
}   // namespace ns_BSTGlobalEvent_EventSource_dtor_CanDisplayNextHUDMessage

// @f4 0x140a428c0
namespace ns_BSTGlobalEvent_EventSource_dtor_HUDMessageDisplayDataEvent {
void BSTEventSource_BSTValueRequestEvent_HUDMessageDisplayDataEvent_dtor(void* member);
extern const char BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable[];
extern void* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HUDMessageDisplayDataEvent;

void BSTGlobalEvent_EventSource_dtor_HUDMessageDisplayDataEvent(RegisteredObject* self)
{
    BSTEventSource_BSTValueRequestEvent_HUDMessageDisplayDataEvent_dtor(&self->cleanupMember);
    self->dispatch = BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable;
    BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HUDMessageDisplayDataEvent = nullptr;
}
}   // namespace ns_BSTGlobalEvent_EventSource_dtor_HUDMessageDisplayDataEvent

// @f4 0x140a428f0
void BSTEventSource_BSTValueRequestEvent_HUDQuestVaultBoySwfName_dtor(void* member);
extern const char BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable[];
extern void* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HUDQuestVaultBoySwfName;

void BSTGlobalEvent_EventSource_dtor_HUDQuestVaultBoySwfName(RegisteredObject* self)
{
    BSTEventSource_BSTValueRequestEvent_HUDQuestVaultBoySwfName_dtor(&self->cleanupMember);
    self->dispatch = BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable;
    BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HUDQuestVaultBoySwfName = nullptr;
}

// @f4 0x140a42920
namespace ns_BSTGlobalEvent_EventSource_BSTValueRequestEvent_HasHUDMessagesEvent_dtor {
void BSTEventSource_BSTValueRequestEvent_HasHUDMessagesEvent_dtor(void* member);
extern const char BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable[];
extern void* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HasHUDMessagesEvent;

void BSTGlobalEvent_EventSource_BSTValueRequestEvent_HasHUDMessagesEvent_dtor(RegisteredObject* self)
{
    BSTEventSource_BSTValueRequestEvent_HasHUDMessagesEvent_dtor(&self->cleanupMember);
    self->dispatch = BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable;
    BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HasHUDMessagesEvent = nullptr;
}
}   // namespace ns_BSTGlobalEvent_EventSource_BSTValueRequestEvent_HasHUDMessagesEvent_dtor

// @f4 0x140a42950
namespace ns_BSTGlobalEvent_EventSource_dtor_ShowingFeaturedItemVaultBoyEvent {

// Receiver of events of one type.  src: RTTI
template <class Event>
class BSTEventSink
{
public:
    virtual ~BSTEventSink() {}
    virtual int ProcessEvent(const Event& event, BSTEventSource<Event>* source) = 0;
};

// Global engine events.  src: RTTI
struct BSTGlobalEvent
{
    struct KillSDMEvent;
};

// Singleton that listens for the global kill-singletons event; the instance pointer is cleared on destruction.
class KillSDMListener : public BSTEventSink<BSTGlobalEvent::KillSDMEvent>
{
public:
    void BSTGlobalEvent_EventSource_dtor_ShowingFeaturedItemVaultBoyEvent();

    uint64_t unk08;
    uint8_t managed[0x10];  // 0x10
};

extern KillSDMListener* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ShowingFeaturedItemVaultBoyEvent;

void BSTEventSource_dtor_ShowingFeaturedItemVaultBoyEvent(void* managed);

// Destructor body: tears down the managed part, then the sink base, then clears the instance pointer.
void KillSDMListener::BSTGlobalEvent_EventSource_dtor_ShowingFeaturedItemVaultBoyEvent()
{
    BSTEventSource_dtor_ShowingFeaturedItemVaultBoyEvent(managed);
    this->BSTEventSink<BSTGlobalEvent::KillSDMEvent>::~BSTEventSink();
    BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ShowingFeaturedItemVaultBoyEvent = 0;
}
}   // namespace ns_BSTGlobalEvent_EventSource_dtor_ShowingFeaturedItemVaultBoyEvent

// @f4 0x140a42980
namespace ns_BSTGlobalEvent_EventSource_CanDisplayNextHUDMessage_dtor {
// vftable of BSTEventSink<BSTGlobalEvent::KillSDMEvent>.  src: RTTI
extern const void* const BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable[];
// The event source's singleton pointer.
extern void* BSTSingletonSDMBase_pinstanceS_EventSource_CanDisplayNextHUDMessage;

struct LocalEventSource {
    const void* const* vftable;  // 00
    char pad08[8];
    char source[0x50];           // 10

    void BSTGlobalEvent_EventSource_CanDisplayNextHUDMessage_dtor();
};
// BSTEventSource destructor.
void BSTEventSource_CanDisplayNextHUDMessage_dtor(void* source);

// BSTGlobalEvent::EventSource<...> destructor: destroy the source, become a KillSDMEvent sink, clear the singleton.
void LocalEventSource::BSTGlobalEvent_EventSource_CanDisplayNextHUDMessage_dtor()
{
    BSTEventSource_CanDisplayNextHUDMessage_dtor(source);
    vftable = BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable;
    BSTSingletonSDMBase_pinstanceS_EventSource_CanDisplayNextHUDMessage = NULL;
}
}   // namespace ns_BSTGlobalEvent_EventSource_CanDisplayNextHUDMessage_dtor

// @f4 0x140a429b0
namespace ns_BSTGlobalEvent_EventSource_HUDMessageDisplayDataEvent_dtor {
struct EventSinkDispatch;
struct ShutdownListener
{
    const EventSinkDispatch* dispatch;
    void* registry;
};

struct BSSpinLock
{
    uint32_t OwningThread;
    uint32_t uiLockCount;
};

struct EventRegistry
{
    ShutdownListener listener;
    BSSpinLock source;

    void BSTGlobalEvent_EventSource_HUDMessageDisplayDataEvent_dtor();
};

extern const EventSinkDispatch BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable;
extern EventRegistry* BSTSingletonSDMBase_pinstanceS_EventSource_HUDMessageDisplayDataEvent;

void BSTEventSource_HUDMessageDisplayDataEvent_dtor(BSSpinLock* source);

void EventRegistry::BSTGlobalEvent_EventSource_HUDMessageDisplayDataEvent_dtor()
{
    BSTEventSource_HUDMessageDisplayDataEvent_dtor(&source);
    listener.dispatch = &BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable;
    BSTSingletonSDMBase_pinstanceS_EventSource_HUDMessageDisplayDataEvent = 0;
}
}   // namespace ns_BSTGlobalEvent_EventSource_HUDMessageDisplayDataEvent_dtor

// @f4 0x140a429e0
namespace ns_BSTGlobalEvent_EventSource_HUDQuestVaultBoySwfName_dtor {
void BSTEventSource_HUDQuestVaultBoySwfName_dtor(void* member);
extern const char BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable[];
extern void* BSTSingletonSDMBase_pinstanceS_EventSource_HUDQuestVaultBoySwfName;

void BSTGlobalEvent_EventSource_HUDQuestVaultBoySwfName_dtor(RegisteredObject* self)
{
    BSTEventSource_HUDQuestVaultBoySwfName_dtor(&self->cleanupMember);
    self->dispatch = BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable;
    BSTSingletonSDMBase_pinstanceS_EventSource_HUDQuestVaultBoySwfName = nullptr;
}
}   // namespace ns_BSTGlobalEvent_EventSource_HUDQuestVaultBoySwfName_dtor

// @f4 0x140a42a10
namespace ns_BSTGlobalEvent_EventSource_HasHUDMessagesEvent_dtor {
void BSTEventSource_HasHUDMessagesEvent_dtor(void* member);
extern const char BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable[];
extern void* BSTSingletonSDMBase_pinstanceS_EventSource_HasHUDMessagesEvent;

void BSTGlobalEvent_EventSource_HasHUDMessagesEvent_dtor(RegisteredObject* self)
{
    BSTEventSource_HasHUDMessagesEvent_dtor(&self->cleanupMember);
    self->dispatch = BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable;
    BSTSingletonSDMBase_pinstanceS_EventSource_HasHUDMessagesEvent = nullptr;
}
}   // namespace ns_BSTGlobalEvent_EventSource_HasHUDMessagesEvent_dtor

// @f4 0x140a42a40
namespace ns_BSTGlobalEvent_EventSource_ShowingFeaturedItemVaultBoyEvent_dtor {
// vftable of BSTEventSink<BSTGlobalEvent::KillSDMEvent>.  src: RTTI
extern const void* const BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable[];
// The event source's singleton pointer.
extern void* BSTSingletonSDMBase_pinstanceS_EventSource_ShowingFeaturedItemVaultBoyEvent;

struct LocalEventSource {
    const void* const* vftable;  // 00
    char pad08[8];
    char source[0x50];           // 10

    void BSTGlobalEvent_EventSource_ShowingFeaturedItemVaultBoyEvent_dtor();
};
// BSTEventSource destructor.
void BSTEventSource_ShowingFeaturedItemVaultBoyEvent_dtor(void* source);

// BSTGlobalEvent::EventSource<...> destructor: destroy the source, become a KillSDMEvent sink, clear the singleton.
void LocalEventSource::BSTGlobalEvent_EventSource_ShowingFeaturedItemVaultBoyEvent_dtor()
{
    BSTEventSource_ShowingFeaturedItemVaultBoyEvent_dtor(source);
    vftable = BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable;
    BSTSingletonSDMBase_pinstanceS_EventSource_ShowingFeaturedItemVaultBoyEvent = NULL;
}
}   // namespace ns_BSTGlobalEvent_EventSource_ShowingFeaturedItemVaultBoyEvent_dtor

// @f4 0x140a42a90
namespace ns_BSGFxObject_dtor {
uint64_t BSTArray_dtor_BSGFxFunctionBase(uint64_t);
uint64_t Scaleform_GFx_Value_ObjectInterface_ObjectRelease(uint64_t, uint64_t, uint64_t);

uint32_t BSGFxObject_dtor(uint64_t self)
{
    BSTArray_dtor_BSGFxFunctionBase((self + 0x20));
    const uint32_t value2 = *reinterpret_cast<const uint32_t*>(self + 0x8);
    if (!((static_cast<uint8_t>((value2 >> 6)) & 1) == 0)) {
        const uint64_t value3 = *reinterpret_cast<const uint64_t*>(self + 0x10);
        const uint64_t value4 = *reinterpret_cast<const uint64_t*>(self);
        Scaleform_GFx_Value_ObjectInterface_ObjectRelease(value4, self, value3);
        *reinterpret_cast<uint64_t*>(self) = static_cast<uint64_t>(0);
        *reinterpret_cast<uint32_t*>(self + 0x8) = 0;
        return 0;
    }
    *reinterpret_cast<uint32_t*>(self + 0x8) = 0;
    return 0;
}
}   // namespace ns_BSGFxObject_dtor

// @f4 0x140a42af0
namespace ns_BSTValueEventSink_BSTEventValueData_dtor_HUDMessageDisplayDataEvent {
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
void BSTValueEventSink_BSTEventValueData_dtor_HUDMessageDisplayDataEvent(OptionalStringPairF18* optional)
{
    if (optional->present) {
        BSFixedString_dtor(&optional->second);
        BSFixedString_dtor(&optional->first);
        optional->present = false;
    }
}
}   // namespace ns_BSTValueEventSink_BSTEventValueData_dtor_HUDMessageDisplayDataEvent

// @f4 0x140a42b20
namespace ns_BSTValueEventSink_BSTEventValueData_dtor_HUDQuestVaultBoySwfName {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    uint8_t unk08;
};

void BSFixedString_dtor(NiAVObject* object);

void BSTValueEventSink_BSTEventValueData_dtor_HUDQuestVaultBoySwfName(NiAVObject* apArg1)
{
    if (apArg1->unk08 != 0) {
        BSFixedString_dtor(apArg1);
        apArg1->unk08 = 0;
    }
}
}   // namespace ns_BSTValueEventSink_BSTEventValueData_dtor_HUDQuestVaultBoySwfName

// @f4 0x140a42b70
namespace ns_ShowHUDMessageEvent_dtor {
struct ShowHUDMessageEvent {
    uint8_t pad0[0x8];
    uintptr_t vtable;
};

void BSFixedString_dtor(ShowHUDMessageEvent* obj);

void ShowHUDMessageEvent_dtor(ShowHUDMessageEvent* obj)
{
    BSFixedString_dtor(reinterpret_cast<ShowHUDMessageEvent*>(reinterpret_cast<uintptr_t>(obj) + 8));
    BSFixedString_dtor(obj);
}
}   // namespace ns_ShowHUDMessageEvent_dtor

// @f4 0x140a42ba0  bscore/BSTOptional.h:200
namespace ns_BSTOptional_ShowHUDMessageEvent_operator_assign {
struct Pair
{
    BSFixedString_dtor_ first;      // 0x00
    BSFixedString_dtor_ second;     // 0x08
};

struct Optional
{
    Optional* BSTOptional_ShowHUDMessageEvent_operator_assign(const Optional* other);
    void BSTOptional_ShowHUDMessageEvent_SetValue(const Optional* other);

    Pair pair;    // 0x00
    char pad10[8];
    bool engaged;           // 0x18
};

Optional* Optional::BSTOptional_ShowHUDMessageEvent_operator_assign(const Optional* arRHS)
{
    if (arRHS != this)
    {
        if (arRHS->engaged)
        {
            BSTOptional_ShowHUDMessageEvent_SetValue(arRHS);
            return this;
        }
        if (engaged)
        {
            pair.second.~BSFixedString_dtor_();
            pair.first.~BSFixedString_dtor_();
            engaged = false;
        }
    }
    return this;
}
}   // namespace ns_BSTOptional_ShowHUDMessageEvent_operator_assign

// @f4 0x140a42bf0  bscore/BSTOptional.h:200
namespace ns_BSTOptional_BSFixedString_operator_assign {
extern "C" void BSFixedString_operator_assign(void* self);
extern "C" void BSFixedString_ctor_2(void* self);
extern "C" void BSFixedString_dtor(void* self);

struct Cls {
    uint8_t unk00[8];
    uint8_t flag08;
};

extern "C" Cls* BSTOptional_BSFixedString_operator_assign(Cls* self, Cls* arRHS)
{
    if (arRHS != self) {
        if (arRHS->flag08 != 0) {
            if (self->flag08 != 0) {
                BSFixedString_operator_assign(self);
            } else {
                BSFixedString_ctor_2(self);
                self->flag08 = 1;
            }
        } else if (self->flag08 != 0) {
            BSFixedString_dtor(self);
            self->flag08 = 0;
        }
    }
    return self;
}
}   // namespace ns_BSTOptional_BSFixedString_operator_assign

// @f4 0x140a42c50
namespace ns_ShowHUDMessageEvent_operator_assign {
// src: reasoned name. Two strings followed by three bytes.
struct TwoNamesThreeBytes {
    void* first;     // 00  string
    void* second;    // 08  string
    uint8_t flag0;   // 10
    uint8_t flag1;   // 11
    uint8_t flag2;   // 12
};

void BSFixedString_operator_assign(void* string, const void* other);  // copies one string

// src: reasoned name (one instance of a copy constructor, written out as a free function). Copies both strings and
// the three bytes; returns the copy.
TwoNamesThreeBytes* ShowHUDMessageEvent_operator_assign(TwoNamesThreeBytes* record, const TwoNamesThreeBytes* other)
{
    BSFixedString_operator_assign(&record->first, &other->first);
    BSFixedString_operator_assign(&record->second, &other->second);
    record->flag0 = other->flag0;
    record->flag1 = other->flag1;
    record->flag2 = other->flag2;
    return record;
}
}   // namespace ns_ShowHUDMessageEvent_operator_assign

// @f4 0x140a42f20
namespace ns_BSTEventSink_ClearHUDMessagesEvent_scalar_deleting_dtor {

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

// Returns memory to the game heap, setting the heap up first if needed.
inline void GameHeapFree(void* memory)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, false);
}

struct ClearHUDMessagesEvent;

// Receiver of events of one type.
template <class Event>
class BSTEventSink
{
public:
    virtual ~BSTEventSink() {}

    BSTEventSink* BSTEventSink_ClearHUDMessagesEvent_scalar_deleting_dtor(uint32_t flags);
};

// Deleting destructor of the ClearHUDMessagesEvent sink: runs the destructor and frees the object when asked to.
template <>
BSTEventSink<ClearHUDMessagesEvent>* BSTEventSink<ClearHUDMessagesEvent>::BSTEventSink_ClearHUDMessagesEvent_scalar_deleting_dtor(uint32_t flags)
{
    this->BSTEventSink<ClearHUDMessagesEvent>::~BSTEventSink();
    if (flags & 1)
        GameHeapFree(this);
    return this;
}
}   // namespace ns_BSTEventSink_ClearHUDMessagesEvent_scalar_deleting_dtor

// @f4 0x140a42f70
namespace ns_BSTEventSink_scalar_deleting_dtor_CanDisplayNextHUDMessage {
// vftable of std::_Func_base<bool, const BSFixedString&, BSScript::TypeInfo&>.  src: RTTI
extern const void* const BSTEventSink_BSTValueRequestEvent_CanDisplayNextHUDMessage_vftable[];

// The global heap and its singleton state (2 = initialised).
extern char MemoryManager_Instance_cbuffer[];
extern int MemoryManager_Instance_uiinitFence;
// Initialise the heap singleton.
void MemoryManager_UpdateInitState(void* heap, int* state);
// Free a block: heap, block, aligned.
void MemoryManager_Deallocate(void* heap, void* block, bool aligned);

// Stand-in for std::_Func_base<bool, const BSFixedString&, BSScript::TypeInfo&>.
struct EventSink {
    const void* const* vftable;

    EventSink* BSTEventSink_scalar_deleting_dtor_CanDisplayNextHUDMessage(uint32_t flags);
};

// src: RTTI - std::_Func_base<bool, const BSFixedString&, BSScript::TypeInfo&>, virtual function slot 0: scalar deleting destructor.
EventSink* EventSink::BSTEventSink_scalar_deleting_dtor_CanDisplayNextHUDMessage(uint32_t flags)
{
    vftable = BSTEventSink_BSTValueRequestEvent_CanDisplayNextHUDMessage_vftable;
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
}   // namespace ns_BSTEventSink_scalar_deleting_dtor_CanDisplayNextHUDMessage

// @f4 0x140a42fc0
namespace ns_BSTEventSink_scalar_deleting_dtor_HasHUDMessagesEvent {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t BSTEventSink_BSTValueRequestEvent_HasHUDMessagesEvent_vftable[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* BSTEventSink_scalar_deleting_dtor_HasHUDMessagesEvent(void** self, uint32_t flags) {
    *self = BSTEventSink_BSTValueRequestEvent_HasHUDMessagesEvent_vftable;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_BSTEventSink_scalar_deleting_dtor_HasHUDMessagesEvent

// @f4 0x140a43010
namespace ns_BSTEventSink_HUDMessageDisplayDataEvent_scalar_deleting_dtor {
// The game's heap: a lazily initialised singleton (state 2 = ready).
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

class HUDMessageDisplayDataEvent;

// src: RTTI (BSTEventSink<HUDMessageDisplayDataEvent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}

	void* BSTEventSink_HUDMessageDisplayDataEvent_scalar_deleting_dtor(unsigned int flags);
};

template <>
void* BSTEventSink<HUDMessageDisplayDataEvent>::BSTEventSink_HUDMessageDisplayDataEvent_scalar_deleting_dtor(unsigned int flags)
{
	this->BSTEventSink::~BSTEventSink();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_BSTEventSink_HUDMessageDisplayDataEvent_scalar_deleting_dtor

// @f4 0x140a43060
namespace ns_BSTEventSink_HUDQuestVaultBoySwfName_scalar_deleting_dtor {
// The game's heap: a lazily initialised singleton (state 2 = ready).
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

class HUDQuestVaultBoySwfName;

// src: RTTI (BSTEventSink<HUDQuestVaultBoySwfName>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}

	void* BSTEventSink_HUDQuestVaultBoySwfName_scalar_deleting_dtor(unsigned int flags);
};

template <>
void* BSTEventSink<HUDQuestVaultBoySwfName>::BSTEventSink_HUDQuestVaultBoySwfName_scalar_deleting_dtor(unsigned int flags)
{
	this->BSTEventSink::~BSTEventSink();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_BSTEventSink_HUDQuestVaultBoySwfName_scalar_deleting_dtor

// @f4 0x140a430b0
namespace ns_BSTEventSink_ShowingFeaturedItemVaultBoyEvent_scalar_deleting_dtor {
// The game's heap: a lazily initialised singleton (state 2 = ready).
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

class ShowingFeaturedItemVaultBoyEvent;

// src: RTTI (BSTEventSink<ShowingFeaturedItemVaultBoyEvent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}

	void* BSTEventSink_ShowingFeaturedItemVaultBoyEvent_scalar_deleting_dtor(unsigned int flags);
};

template <>
void* BSTEventSink<ShowingFeaturedItemVaultBoyEvent>::BSTEventSink_ShowingFeaturedItemVaultBoyEvent_scalar_deleting_dtor(unsigned int flags)
{
	this->BSTEventSink::~BSTEventSink();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_BSTEventSink_ShowingFeaturedItemVaultBoyEvent_scalar_deleting_dtor

// @f4 0x140a43250
namespace ns_BSTValueEventSink_ShowingFeaturedItemVaultBoyEvent_scalar_deleting_dtor {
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

// src: RTTI (ShowingFeaturedItemVaultBoyEvent): the event; its value is one byte.
class ShowingFeaturedItemVaultBoyEvent {
public:
    uint8_t value;
};

extern BSTValueEventSourceSingleton<ShowingFeaturedItemVaultBoyEvent>* BSTSingletonSDMBase_pinstanceS_EventSource_ShowingFeaturedItemVaultBoyEvent;  // the event's value source

void BSTEventSource_ShowingFeaturedItemVaultBoyEvent_UnregisterSink(void* eventSource, void* sink) throw();  // removes the sink from the event source

// Takes the sink off the value source and forgets the value it holds.
template <>
inline BSTValueEventSink<ShowingFeaturedItemVaultBoyEvent>::~BSTValueEventSink()
{
    if (BSTSingletonSDMBase_pinstanceS_EventSource_ShowingFeaturedItemVaultBoyEvent) {
        BSTEventSource_ShowingFeaturedItemVaultBoyEvent_UnregisterSink(BSTSingletonSDMBase_pinstanceS_EventSource_ShowingFeaturedItemVaultBoyEvent->eventSource, this);
    }
    if (hasValue) {
        hasValue = false;
    }
}

// src: RTTI (slot 0 of BSTValueEventSink<ShowingFeaturedItemVaultBoyEvent>'s vtable: its scalar deleting destructor, written out).
// Destroys the sink and returns its memory to the engine heap when bit 0 of flags is set.
BSTValueEventSink<ShowingFeaturedItemVaultBoyEvent>* BSTValueEventSink_ShowingFeaturedItemVaultBoyEvent_scalar_deleting_dtor(BSTValueEventSink<ShowingFeaturedItemVaultBoyEvent>* sink, uint32_t flags)
{
    sink->BSTValueEventSink<ShowingFeaturedItemVaultBoyEvent>::~BSTValueEventSink();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(sink, false);
    }
    return sink;
}
}   // namespace ns_BSTValueEventSink_ShowingFeaturedItemVaultBoyEvent_scalar_deleting_dtor

// @f4 0x140a432e0
namespace ns_BSTValueEventSource_CanDisplayNextHUDMessage_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void BSTValueEventSource_CanDisplayNextHUDMessage_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* BSTValueEventSource_CanDisplayNextHUDMessage_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSTValueEventSource_CanDisplayNextHUDMessage_dtor(apArg1, apArg2);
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
}   // namespace ns_BSTValueEventSource_CanDisplayNextHUDMessage_scalar_deleting_dtor

// @f4 0x140a43340
namespace ns_BSTValueEventSource_HasHUDMessagesEvent_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void BSTValueEventSource_HasHUDMessagesEvent_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* BSTValueEventSource_HasHUDMessagesEvent_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSTValueEventSource_HasHUDMessagesEvent_dtor(apArg1, apArg2);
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
}   // namespace ns_BSTValueEventSource_HasHUDMessagesEvent_scalar_deleting_dtor

// @f4 0x140a433a0
namespace ns_BSTGlobalEvent_EventSource_ClearHUDMessagesEvent_scalar_deleting_dtor {
extern void* BSTSingletonSDMBase_pinstanceS_ClearHUDMessagesEvent;
extern const void* const BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable[];
void BSTEventSource_ClearHUDMessagesEvent_dtor(void* object);
extern unsigned char MemoryManager_Instance_cbuffer[];
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* allocator, int* initializationState);
void MemoryManager_Deallocate(void* allocator, void* storage, bool aligned);

// src: RTTI EventSourceOfClearHUDMessagesEvent; REASONED destroys the object and conditionally releases its storage.
void* DeleteEventSourceOfClearHUDMessagesEvent(void* object, uint32_t flags) {
    BSTEventSource_ClearHUDMessagesEvent_dtor(static_cast<unsigned char*>(object) + 0x10);
    *static_cast<const void* const**>(object) = BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable;
    BSTSingletonSDMBase_pinstanceS_ClearHUDMessagesEvent = nullptr;
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_BSTGlobalEvent_EventSource_ClearHUDMessagesEvent_scalar_deleting_dtor

// @f4 0x140a43410
namespace ns_BSTGlobalEvent_EventSource_scalar_deleting_dtor_CanDisplayNextHUDMessage {
extern void* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_CanDisplayNextHUDMessage;
extern const void* const BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable[];
void BSTEventSource_BSTValueRequestEvent_CanDisplayNextHUDMessage_dtor(void* object);
extern unsigned char MemoryManager_Instance_cbuffer[];
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* allocator, int* initializationState);
void MemoryManager_Deallocate(void* allocator, void* storage, bool aligned);

// src: RTTI BSTGlobalEventEventSourceBSTValueRequestEventCanDisplayNextHUDMessage; REASONED destroys the object and conditionally releases its storage.
void* DeleteBSTGlobalEventEventSourceBSTValueRequestEventCanDisplayNextHUDMessage(void* object, uint32_t flags) {
    BSTEventSource_BSTValueRequestEvent_CanDisplayNextHUDMessage_dtor(static_cast<unsigned char*>(object) + 0x10);
    *static_cast<const void* const**>(object) = BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable;
    BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_CanDisplayNextHUDMessage = nullptr;
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_BSTGlobalEvent_EventSource_scalar_deleting_dtor_CanDisplayNextHUDMessage

// @f4 0x140a43480
namespace ns_BSTGlobalEvent_EventSource_scalar_deleting_dtor_BSTValueRequestEvent_HUDMessageDisplayDataEvent {
extern void* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HUDMessageDisplayDataEvent;
extern const void* const BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable[];
void BSTEventSource_BSTValueRequestEvent_HUDMessageDisplayDataEvent_dtor(void* object);
extern unsigned char MemoryManager_Instance_cbuffer[];
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* allocator, int* initializationState);
void MemoryManager_Deallocate(void* allocator, void* storage, bool aligned);

// src: RTTI BSTGlobalEventEventSourceBSTValueRequestEventHUDMessageDisplayDataEvent; REASONED destroys the object and conditionally releases its storage.
void* DeleteBSTGlobalEventEventSourceBSTValueRequestEventHUDMessageDisplayDataEvent(void* object, uint32_t flags) {
    BSTEventSource_BSTValueRequestEvent_HUDMessageDisplayDataEvent_dtor(static_cast<unsigned char*>(object) + 0x10);
    *static_cast<const void* const**>(object) = BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable;
    BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HUDMessageDisplayDataEvent = nullptr;
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_BSTGlobalEvent_EventSource_scalar_deleting_dtor_BSTValueRequestEvent_HUDMessageDisplayDataEvent

// @f4 0x140a434f0
namespace ns_BSTGlobalEvent_EventSource_scalar_deleting_dtor_HUDQuestVaultBoySwfName {
extern void* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HUDQuestVaultBoySwfName;
extern const void* const BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable[];
void BSTEventSource_BSTValueRequestEvent_HUDQuestVaultBoySwfName_dtor(void* object);
extern unsigned char MemoryManager_Instance_cbuffer[];
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* allocator, int* initializationState);
void MemoryManager_Deallocate(void* allocator, void* storage, bool aligned);

// src: RTTI BSTGlobalEventEventSourceBSTValueRequestEventHUDQuestVaultBoySwfName; REASONED destroys the object and conditionally releases its storage.
void* DeleteBSTGlobalEventEventSourceBSTValueRequestEventHUDQuestVaultBoySwfName(void* object, uint32_t flags) {
    BSTEventSource_BSTValueRequestEvent_HUDQuestVaultBoySwfName_dtor(static_cast<unsigned char*>(object) + 0x10);
    *static_cast<const void* const**>(object) = BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable;
    BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HUDQuestVaultBoySwfName = nullptr;
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_BSTGlobalEvent_EventSource_scalar_deleting_dtor_HUDQuestVaultBoySwfName

// @f4 0x140a43560
namespace ns_BSTGlobalEvent_EventSource_scalar_deleting_dtor_HasHUDMessagesEvent {
extern void* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HasHUDMessagesEvent;
extern const void* const BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable[];
void BSTEventSource_BSTValueRequestEvent_HasHUDMessagesEvent_dtor(void* object);
extern unsigned char MemoryManager_Instance_cbuffer[];
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* allocator, int* initializationState);
void MemoryManager_Deallocate(void* allocator, void* storage, bool aligned);

// src: RTTI BSTGlobalEventEventSourceBSTValueRequestEventHasHUDMessagesEvent; REASONED destroys the object and conditionally releases its storage.
void* DeleteBSTGlobalEventEventSourceBSTValueRequestEventHasHUDMessagesEvent(void* object, uint32_t flags) {
    BSTEventSource_BSTValueRequestEvent_HasHUDMessagesEvent_dtor(static_cast<unsigned char*>(object) + 0x10);
    *static_cast<const void* const**>(object) = BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable;
    BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HasHUDMessagesEvent = nullptr;
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_BSTGlobalEvent_EventSource_scalar_deleting_dtor_HasHUDMessagesEvent

// @f4 0x140a435d0
namespace ns_BSTGlobalEvent_EventSource_scalar_deleting_dtor_BSTValueRequestEvent_ShowingFeaturedItemVaultBoyEvent {
// vftable of BSTEventSink<BSTGlobalEvent::KillSDMEvent>.  src: RTTI
extern const void* const BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable[];

// The global heap and its singleton state (2 = initialised).
extern char MemoryManager_Instance_cbuffer[];
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* heap, int* state);
void MemoryManager_Deallocate(void* heap, void* block, bool aligned);

// The event source's singleton pointer.
extern void* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ShowingFeaturedItemVaultBoyEvent;

struct LocalEventSource {
    const void* const* vftable;  // 00
    char pad08[8];
    char source[0x50];           // 10 (BSTEventSource)

    LocalEventSource* BSTGlobalEvent_EventSource_scalar_deleting_dtor_BSTValueRequestEvent_ShowingFeaturedItemVaultBoyEvent(uint32_t flags);
};
// BSTEventSource destructor.
void BSTEventSource_dtor_ShowingFeaturedItemVaultBoyEvent(void* source);

// src: RTTI - BSTGlobalEvent::EventSource<BSTValueRequestEvent<ExperienceMeterDisplayEvent> >, virtual function
// slot 0: scalar deleting destructor; clears the singleton.
LocalEventSource* LocalEventSource::BSTGlobalEvent_EventSource_scalar_deleting_dtor_BSTValueRequestEvent_ShowingFeaturedItemVaultBoyEvent(uint32_t flags)
{
    BSTEventSource_dtor_ShowingFeaturedItemVaultBoyEvent(source);
    vftable = BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable;
    BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ShowingFeaturedItemVaultBoyEvent = NULL;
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
}   // namespace ns_BSTGlobalEvent_EventSource_scalar_deleting_dtor_BSTValueRequestEvent_ShowingFeaturedItemVaultBoyEvent

// @f4 0x140a43640
namespace ns_BSTGlobalEvent_EventSource_CanDisplayNextHUDMessage_scalar_deleting_dtor {
extern void* BSTSingletonSDMBase_pinstanceS_EventSource_CanDisplayNextHUDMessage;
extern const void* const BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable[];
void BSTEventSource_CanDisplayNextHUDMessage_dtor(void* object);
extern unsigned char MemoryManager_Instance_cbuffer[];
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* allocator, int* initializationState);
void MemoryManager_Deallocate(void* allocator, void* storage, bool aligned);

// src: RTTI EventSourceOfCanDisplayNextHUDMessage; REASONED destroys the object and conditionally releases its storage.
void* DeleteEventSourceOfCanDisplayNextHUDMessage(void* object, uint32_t flags) {
    BSTEventSource_CanDisplayNextHUDMessage_dtor(static_cast<unsigned char*>(object) + 0x10);
    *static_cast<const void* const**>(object) = BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable;
    BSTSingletonSDMBase_pinstanceS_EventSource_CanDisplayNextHUDMessage = nullptr;
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_BSTGlobalEvent_EventSource_CanDisplayNextHUDMessage_scalar_deleting_dtor

// @f4 0x140a436b0
namespace ns_BSTGlobalEvent_EventSource_scalar_deleting_dtor_HUDMessageDisplayDataEvent {
// vftable of BSTEventSink<BSTGlobalEvent::KillSDMEvent>.  src: RTTI
extern const void* const BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable[];

// The global heap and its singleton state (2 = initialised).
extern char MemoryManager_Instance_cbuffer[];
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* heap, int* state);
void MemoryManager_Deallocate(void* heap, void* block, bool aligned);

// The event source's singleton pointer.
extern void* BSTSingletonSDMBase_pinstanceS_EventSource_HUDMessageDisplayDataEvent;

struct LocalEventSource {
    const void* const* vftable;  // 00
    char pad08[8];
    char source[0x50];           // 10 (BSTEventSource)

    LocalEventSource* BSTGlobalEvent_EventSource_scalar_deleting_dtor_HUDMessageDisplayDataEvent(uint32_t flags);
};
// BSTEventSource destructor.
void BSTEventSource_HUDMessageDisplayDataEvent_dtor(void* source);

// src: RTTI - BSTGlobalEvent::EventSource<BSTValueRequestEvent<ExperienceMeterDisplayEvent> >, virtual function
// slot 0: scalar deleting destructor; clears the singleton.
LocalEventSource* LocalEventSource::BSTGlobalEvent_EventSource_scalar_deleting_dtor_HUDMessageDisplayDataEvent(uint32_t flags)
{
    BSTEventSource_HUDMessageDisplayDataEvent_dtor(source);
    vftable = BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable;
    BSTSingletonSDMBase_pinstanceS_EventSource_HUDMessageDisplayDataEvent = NULL;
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
}   // namespace ns_BSTGlobalEvent_EventSource_scalar_deleting_dtor_HUDMessageDisplayDataEvent

// @f4 0x140a43720
namespace ns_BSTGlobalEvent_EventSource_HUDQuestVaultBoySwfName_scalar_deleting_dtor {
extern void* BSTSingletonSDMBase_pinstanceS_EventSource_HUDQuestVaultBoySwfName;
extern const void* const BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable[];
void BSTEventSource_HUDQuestVaultBoySwfName_dtor(void* object);
extern unsigned char MemoryManager_Instance_cbuffer[];
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* allocator, int* initializationState);
void MemoryManager_Deallocate(void* allocator, void* storage, bool aligned);

// src: RTTI EventSourceOfHUDQuestVaultBoySwfName; REASONED destroys the object and conditionally releases its storage.
void* DeleteEventSourceOfHUDQuestVaultBoySwfName(void* object, uint32_t flags) {
    BSTEventSource_HUDQuestVaultBoySwfName_dtor(static_cast<unsigned char*>(object) + 0x10);
    *static_cast<const void* const**>(object) = BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable;
    BSTSingletonSDMBase_pinstanceS_EventSource_HUDQuestVaultBoySwfName = nullptr;
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_BSTGlobalEvent_EventSource_HUDQuestVaultBoySwfName_scalar_deleting_dtor

// @f4 0x140a43790
namespace ns_BSTGlobalEvent_EventSource_HasHUDMessagesEvent_scalar_deleting_dtor {
extern void* BSTSingletonSDMBase_pinstanceS_EventSource_HasHUDMessagesEvent;
extern const void* const BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable[];
void BSTEventSource_HasHUDMessagesEvent_dtor(void* object);
extern unsigned char MemoryManager_Instance_cbuffer[];
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* allocator, int* initializationState);
void MemoryManager_Deallocate(void* allocator, void* storage, bool aligned);

// src: RTTI EventSourceOfHasHUDMessagesEvent; REASONED destroys the object and conditionally releases its storage.
void* DeleteEventSourceOfHasHUDMessagesEvent(void* object, uint32_t flags) {
    BSTEventSource_HasHUDMessagesEvent_dtor(static_cast<unsigned char*>(object) + 0x10);
    *static_cast<const void* const**>(object) = BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable;
    BSTSingletonSDMBase_pinstanceS_EventSource_HasHUDMessagesEvent = nullptr;
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_BSTGlobalEvent_EventSource_HasHUDMessagesEvent_scalar_deleting_dtor

// @f4 0x140a43800
namespace ns_BSTGlobalEvent_EventSource_scalar_deleting_dtor_ShowingFeaturedItemVaultBoyEvent {
// vftable of BSTEventSink<BSTGlobalEvent::KillSDMEvent>.  src: RTTI
extern const void* const BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable[];

// The global heap and its singleton state (2 = initialised).
extern char MemoryManager_Instance_cbuffer[];
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* heap, int* state);
void MemoryManager_Deallocate(void* heap, void* block, bool aligned);

// The event source's singleton pointer.
extern void* BSTSingletonSDMBase_pinstanceS_EventSource_ShowingFeaturedItemVaultBoyEvent;

struct LocalEventSource {
    const void* const* vftable;  // 00
    char pad08[8];
    char source[0x50];           // 10 (BSTEventSource)

    LocalEventSource* BSTGlobalEvent_EventSource_scalar_deleting_dtor_ShowingFeaturedItemVaultBoyEvent(uint32_t flags);
};
// BSTEventSource destructor.
void BSTEventSource_ShowingFeaturedItemVaultBoyEvent_dtor(void* source);

// src: RTTI - BSTGlobalEvent::EventSource<BSTValueRequestEvent<ExperienceMeterDisplayEvent> >, virtual function
// slot 0: scalar deleting destructor; clears the singleton.
LocalEventSource* LocalEventSource::BSTGlobalEvent_EventSource_scalar_deleting_dtor_ShowingFeaturedItemVaultBoyEvent(uint32_t flags)
{
    BSTEventSource_ShowingFeaturedItemVaultBoyEvent_dtor(source);
    vftable = BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable;
    BSTSingletonSDMBase_pinstanceS_EventSource_ShowingFeaturedItemVaultBoyEvent = NULL;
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
}   // namespace ns_BSTGlobalEvent_EventSource_scalar_deleting_dtor_ShowingFeaturedItemVaultBoyEvent

// @f4 0x140a43870
namespace ns_std_unique_ptr_scalar_deleting_dtor_BSGFxFunctionBase {
// src: reasoned name. An object owned outright and deleted through its virtual destructor.
class BSGFxFunctionBase {
public:
    virtual ~BSGFxFunctionBase();
};

// src: reasoned name (a unique-pointer holder: one owned object).
struct OwnedObjectHolder {
    BSGFxFunctionBase* object;
};

void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

// src: reasoned name (the scalar deleting destructor of a heap-allocated holder of one owned object, written out).
// Deletes the object, and returns the holder's memory to the engine heap when bit 0 of flags is set.
OwnedObjectHolder* std_unique_ptr_scalar_deleting_dtor_BSGFxFunctionBase(OwnedObjectHolder* holder, uint32_t flags)
{
    if (holder->object) {
        delete holder->object;
    }
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(holder, false);
    }
    return holder;
}
}   // namespace ns_std_unique_ptr_scalar_deleting_dtor_BSGFxFunctionBase

// @f4 0x140a438e0
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void HUDMessages_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* HUDMessages_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    HUDMessages_dtor(apArg1, apArg2);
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

// @f4 0x140a43940
namespace ns_ShowHUDMessageEvent_scalar_deleting_dtor {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
void BSFixedString_dtor(void* ptr);
void BSFixedString_dtor(void* ptr);
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* ShowHUDMessageEvent_scalar_deleting_dtor(uint8_t* self, uint32_t flags) {
    BSFixedString_dtor(self + 8);
    BSFixedString_dtor(self);
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_ShowHUDMessageEvent_scalar_deleting_dtor

// @f4 0x140a439b0  bscore/BSTArray.inl:584
namespace ns_BSTArray_BSTEventSink_ClearHUDMessagesEvent_BSTArrayHeapAllocator_Add {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t BSTArray_BSTEventSink_ClearHUDMessagesEvent_BSTArrayHeapAllocator_Add(PointerArray* array, void* const& aValue) {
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
}   // namespace ns_BSTArray_BSTEventSink_ClearHUDMessagesEvent_BSTArrayHeapAllocator_Add

// @f4 0x140a43a10  bscore/BSTArray.inl:584
namespace ns_BSTArray_Add_CanDisplayNextHUDMessage {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t BSTArray_Add_CanDisplayNextHUDMessage(PointerArray* array, void* const& aValue) {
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
}   // namespace ns_BSTArray_Add_CanDisplayNextHUDMessage

// @f4 0x140a43a70  bscore/BSTArray.inl:584
namespace ns_BSTArray_Add_BSTValueRequestEvent_HUDMessageDisplayDataEvent {
struct Object;
typedef Object* ObjectPtr;

struct ObjectArray
{
    ObjectPtr* entries;
    uint32_t capacity;
    uint32_t count;
    uint32_t growth;
};

struct ArrayAllocatorFunctor
{
    const void* dispatch;
    ObjectArray* allocator;
};

extern const char BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
uint32_t BSTArrayBase_AddUninitialized(uint32_t* growth, ArrayAllocatorFunctor* functor,
                      uint32_t capacity, size_t elementSize);

uint32_t BSTArray_Add_BSTValueRequestEvent_HUDMessageDisplayDataEvent(ObjectArray* array, const ObjectPtr& aValue)
{
    ArrayAllocatorFunctor functor = { &BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable, array };
    const uint32_t index = BSTArrayBase_AddUninitialized(&array->growth, &functor, array->capacity,
                                        sizeof(ObjectPtr));
    if (index != uint32_t(-1))
        new (array->entries + index) ObjectPtr(aValue);
    return index;
}
}   // namespace ns_BSTArray_Add_BSTValueRequestEvent_HUDMessageDisplayDataEvent

// @f4 0x140a43ad0  bscore/BSTArray.inl:584
namespace ns_BSTArray_Add_HUDQuestVaultBoySwfName {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t BSTArray_Add_HUDQuestVaultBoySwfName(PointerArray* array, void* const& aValue) {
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
}   // namespace ns_BSTArray_Add_HUDQuestVaultBoySwfName

// @f4 0x140a43b30  bscore/BSTArray.inl:584
namespace ns_BSTArray_Add_HasHUDMessagesEvent {
struct Object;

struct PointerArray
{
    Object** entries;
    uint32_t capacity;
    uint32_t allocatorFlags;
    uint32_t count;
};

extern const void* const BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
struct ArrayAllocator
{
    const void* const* dispatch;
    PointerArray* array;
};

uint32_t BSTArrayBase_AddUninitialized(uint32_t* count, ArrayAllocator* allocator,
                     uint32_t capacity, uint32_t elementSize);

uint32_t BSTArray_Add_HasHUDMessagesEvent(PointerArray* array, Object* const& aValue)
{
    const uint32_t capacity = array->capacity;
    ArrayAllocator allocator = { BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable, array };
    const uint32_t index = BSTArrayBase_AddUninitialized(&array->count, &allocator, capacity, sizeof(*array->entries));
    if (index != uint32_t(-1))
    {
        if (Object** entry = array->entries + index)
            *entry = aValue;
    }
    return index;
}
}   // namespace ns_BSTArray_Add_HasHUDMessagesEvent

// @f4 0x140a43b90  bscore/BSTArray.inl:584
namespace ns_BSTArray_Add_BSTValueRequestEvent_ShowingFeaturedItemVaultBoyEvent {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t BSTArray_Add_BSTValueRequestEvent_ShowingFeaturedItemVaultBoyEvent(PointerArray* array, void* const& aValue) {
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
}   // namespace ns_BSTArray_Add_BSTValueRequestEvent_ShowingFeaturedItemVaultBoyEvent

// @f4 0x140a43bf0  bscore/BSTArray.inl:584
namespace ns_BSTArray_BSTEventSink_CanDisplayNextHUDMessage_BSTArrayHeapAllocator_Add {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t BSTArray_BSTEventSink_CanDisplayNextHUDMessage_BSTArrayHeapAllocator_Add(PointerArray* array, void* const& aValue) {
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
}   // namespace ns_BSTArray_BSTEventSink_CanDisplayNextHUDMessage_BSTArrayHeapAllocator_Add

// @f4 0x140a43c50  bscore/BSTArray.inl:584
namespace ns_BSTArray_Add_BSTEventSink_HUDMessageDisplayDataEvent {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t BSTArray_Add_BSTEventSink_HUDMessageDisplayDataEvent(PointerArray* array, void* const& aValue) {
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
}   // namespace ns_BSTArray_Add_BSTEventSink_HUDMessageDisplayDataEvent

// @f4 0x140a43cb0  bscore/BSTArray.inl:584
namespace ns_BSTArray_BSTEventSink_HUDQuestVaultBoySwfName_BSTArrayHeapAllocator_Add {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t BSTArray_BSTEventSink_HUDQuestVaultBoySwfName_BSTArrayHeapAllocator_Add(PointerArray* array, void* const& aValue) {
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
}   // namespace ns_BSTArray_BSTEventSink_HUDQuestVaultBoySwfName_BSTArrayHeapAllocator_Add

// @f4 0x140a43d10  bscore/BSTArray.inl:584
namespace ns_BSTArray_BSTEventSink_HasHUDMessagesEvent_BSTArrayHeapAllocator_Add {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t BSTArray_BSTEventSink_HasHUDMessagesEvent_BSTArrayHeapAllocator_Add(PointerArray* array, void* const& aValue) {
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
}   // namespace ns_BSTArray_BSTEventSink_HasHUDMessagesEvent_BSTArrayHeapAllocator_Add

// @f4 0x140a43d70  bscore/BSTArray.inl:584
namespace ns_BSTArray_Add_BSTEventSink_ShowingFeaturedItemVaultBoyEvent {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t BSTArray_Add_BSTEventSink_ShowingFeaturedItemVaultBoyEvent(PointerArray* array, void* const& aValue) {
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
}   // namespace ns_BSTArray_Add_BSTEventSink_ShowingFeaturedItemVaultBoyEvent

// @f4 0x140a43dd0  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_ClearHUDMessagesEvent {
struct BSTEventSinkClearHUDMessagesEvent;  // BSTEventSink<ClearHUDMessagesEvent>

// BSTArray<BSTEventSink<ClearHUDMessagesEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkClearHUDMessagesEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkClearHUDMessagesEventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkClearHUDMessagesEvent*));
}
}   // namespace ns_BSTArray_AddUninitialized_ClearHUDMessagesEvent

// @f4 0x140a43e10  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_BSTValueRequestEvent_CanDisplayNextHUDMessage {
struct BSTEventSinkBSTValueRequestEventCanDisplayNextHUDMessage;  // BSTEventSink<BSTValueRequestEvent<CanDisplayNextHUDMessage>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<CanDisplayNextHUDMessage>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventCanDisplayNextHUDMessagePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkBSTValueRequestEventCanDisplayNextHUDMessagePtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkBSTValueRequestEventCanDisplayNextHUDMessage*));
}
}   // namespace ns_BSTArray_AddUninitialized_BSTValueRequestEvent_CanDisplayNextHUDMessage

// @f4 0x140a43e50  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_BSTValueRequestEvent_HUDMessageDisplayDataEvent {
struct BSTEventSinkBSTValueRequestEventHUDMessageDisplayDataEvent;  // BSTEventSink<BSTValueRequestEvent<HUDMessageDisplayDataEvent>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<HUDMessageDisplayDataEvent>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventHUDMessageDisplayDataEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkBSTValueRequestEventHUDMessageDisplayDataEventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkBSTValueRequestEventHUDMessageDisplayDataEvent*));
}
}   // namespace ns_BSTArray_AddUninitialized_BSTValueRequestEvent_HUDMessageDisplayDataEvent

// @f4 0x140a43e90  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_BSTValueRequestEvent_HUDQuestVaultBoySwfName {
struct BSTEventSinkBSTValueRequestEventHUDQuestVaultBoySwfName;  // BSTEventSink<BSTValueRequestEvent<HUDQuestVaultBoySwfName>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<HUDQuestVaultBoySwfName>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventHUDQuestVaultBoySwfNamePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkBSTValueRequestEventHUDQuestVaultBoySwfNamePtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkBSTValueRequestEventHUDQuestVaultBoySwfName*));
}
}   // namespace ns_BSTArray_AddUninitialized_BSTValueRequestEvent_HUDQuestVaultBoySwfName

// @f4 0x140a43ed0  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_BSTValueRequestEvent_HasHUDMessagesEvent {
struct BSTEventSinkBSTValueRequestEventHasHUDMessagesEvent;  // BSTEventSink<BSTValueRequestEvent<HasHUDMessagesEvent>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<HasHUDMessagesEvent>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventHasHUDMessagesEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkBSTValueRequestEventHasHUDMessagesEventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkBSTValueRequestEventHasHUDMessagesEvent*));
}
}   // namespace ns_BSTArray_AddUninitialized_BSTValueRequestEvent_HasHUDMessagesEvent

// @f4 0x140a43f10  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_BSTValueRequestEvent_ShowingFeaturedItemVaultBoyEvent {
struct BSTEventSinkBSTValueRequestEventShowingFeaturedItemVaultBoyEvent;  // BSTEventSink<BSTValueRequestEvent<ShowingFeaturedItemVaultBoyEvent>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<ShowingFeaturedItemVaultBoyEvent>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventShowingFeaturedItemVaultBoyEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkBSTValueRequestEventShowingFeaturedItemVaultBoyEventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkBSTValueRequestEventShowingFeaturedItemVaultBoyEvent*));
}
}   // namespace ns_BSTArray_AddUninitialized_BSTValueRequestEvent_ShowingFeaturedItemVaultBoyEvent

// @f4 0x140a43f50  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_BSTEventSink_CanDisplayNextHUDMessage {
struct BSTEventSinkCanDisplayNextHUDMessage;  // BSTEventSink<CanDisplayNextHUDMessage>

// BSTArray<BSTEventSink<CanDisplayNextHUDMessage>*, BSTArrayHeapAllocator>
struct BSTEventSinkCanDisplayNextHUDMessagePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkCanDisplayNextHUDMessagePtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkCanDisplayNextHUDMessage*));
}
}   // namespace ns_BSTArray_AddUninitialized_BSTEventSink_CanDisplayNextHUDMessage

// @f4 0x140a43f90  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_BSTEventSink_HUDMessageDisplayDataEvent {
struct BSTEventSinkHUDMessageDisplayDataEvent;  // BSTEventSink<HUDMessageDisplayDataEvent>

// BSTArray<BSTEventSink<HUDMessageDisplayDataEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkHUDMessageDisplayDataEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkHUDMessageDisplayDataEventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkHUDMessageDisplayDataEvent*));
}
}   // namespace ns_BSTArray_AddUninitialized_BSTEventSink_HUDMessageDisplayDataEvent

// @f4 0x140a43fd0  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_BSTEventSink_HUDQuestVaultBoySwfName {
struct BSTEventSinkHUDQuestVaultBoySwfName;  // BSTEventSink<HUDQuestVaultBoySwfName>

// BSTArray<BSTEventSink<HUDQuestVaultBoySwfName>*, BSTArrayHeapAllocator>
struct BSTEventSinkHUDQuestVaultBoySwfNamePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkHUDQuestVaultBoySwfNamePtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkHUDQuestVaultBoySwfName*));
}
}   // namespace ns_BSTArray_AddUninitialized_BSTEventSink_HUDQuestVaultBoySwfName

// @f4 0x140a44010  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_BSTEventSink_HasHUDMessagesEvent {
struct BSTEventSinkHasHUDMessagesEvent;  // BSTEventSink<HasHUDMessagesEvent>

// BSTArray<BSTEventSink<HasHUDMessagesEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkHasHUDMessagesEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkHasHUDMessagesEventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkHasHUDMessagesEvent*));
}
}   // namespace ns_BSTArray_AddUninitialized_BSTEventSink_HasHUDMessagesEvent

// @f4 0x140a44050  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_BSTEventSink_ShowingFeaturedItemVaultBoyEvent {
struct BSTEventSinkShowingFeaturedItemVaultBoyEvent;  // BSTEventSink<ShowingFeaturedItemVaultBoyEvent>

// BSTArray<BSTEventSink<ShowingFeaturedItemVaultBoyEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkShowingFeaturedItemVaultBoyEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkShowingFeaturedItemVaultBoyEventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkShowingFeaturedItemVaultBoyEvent*));
}
}   // namespace ns_BSTArray_AddUninitialized_BSTEventSink_ShowingFeaturedItemVaultBoyEvent

// @f4 0x140a44160  bscore/BSTValueEvent.h:412
namespace ns_BSTValueEventSource_HasHUDMessagesEvent_BroadcastEvent {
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

extern Manager* BSTSingletonSDMBase_pinstanceS_EventSource_HasHUDMessagesEvent;
extern char BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_HasHUDMessagesEvent;
extern char* BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer;

void BSSpinLock_Lock(BSSpinLock* lock, uint32_t spins);
Manager* BSTGlobalEvent_EventSource_HasHUDMessagesEvent_ctor(void* table, char* name);
void BSTEventSource_HasHUDMessagesEvent_Notify(Registry* registry, Request* request);

inline void Release(BSSpinLock* lock)
{
    if (lock) {
        lock->Unlock();
    }
}

// Sends a request carrying the object's value, if it has one, to the shared manager while holding the lock.
void BSTValueEventSource_HasHUDMessagesEvent_BroadcastEvent(LockedObject* object)
{
    BSSpinLock* lock = &object->lock;
    BSSpinLock_Lock(lock, 0);
    if (object->hasValue) {
        Request request;
        request.value = object->value;
        request.hasValue = 1;
        if (!BSTSingletonSDMBase_pinstanceS_EventSource_HasHUDMessagesEvent)
            BSTSingletonSDMBase_pinstanceS_EventSource_HasHUDMessagesEvent = BSTGlobalEvent_EventSource_HasHUDMessagesEvent_ctor(&BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_HasHUDMessagesEvent, BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer + 0x10);
        BSTEventSource_HasHUDMessagesEvent_Notify(&BSTSingletonSDMBase_pinstanceS_EventSource_HasHUDMessagesEvent->registry, &request);
    } else {
        Request request;
        request.hasValue = 0;
        if (!BSTSingletonSDMBase_pinstanceS_EventSource_HasHUDMessagesEvent)
            BSTSingletonSDMBase_pinstanceS_EventSource_HasHUDMessagesEvent = BSTGlobalEvent_EventSource_HasHUDMessagesEvent_ctor(&BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_HasHUDMessagesEvent, BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer + 0x10);
        BSTEventSource_HasHUDMessagesEvent_Notify(&BSTSingletonSDMBase_pinstanceS_EventSource_HasHUDMessagesEvent->registry, &request);
    }
    Release(lock);
}
}   // namespace ns_BSTValueEventSource_HasHUDMessagesEvent_BroadcastEvent

// @f4 0x140a44230  bscore/BSTArray.inl:1188
namespace ns_BSTArray_BSTEventSink_ClearHUDMessagesEvent_BSTArrayHeapAllocator_Clear {
struct BSTEventSinkClearHUDMessagesEvent;  // BSTEventSink<ClearHUDMessagesEvent>

// BSTArray<BSTEventSink<ClearHUDMessagesEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkClearHUDMessagesEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkClearHUDMessagesEventPtrArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_BSTEventSink_ClearHUDMessagesEvent_BSTArrayHeapAllocator_Clear

// @f4 0x140a44260  bscore/BSTArray.inl:1188
namespace ns_BSTArray_Clear_BSTValueRequestEvent_CanDisplayNextHUDMessage {
struct BSTEventSinkBSTValueRequestEventCanDisplayNextHUDMessage;  // BSTEventSink<BSTValueRequestEvent<CanDisplayNextHUDMessage>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<CanDisplayNextHUDMessage>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventCanDisplayNextHUDMessagePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkBSTValueRequestEventCanDisplayNextHUDMessagePtrArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_Clear_BSTValueRequestEvent_CanDisplayNextHUDMessage

// @f4 0x140a44290  bscore/BSTArray.inl:1188
namespace ns_BSTArray_Clear_BSTValueRequestEvent_HUDMessageDisplayDataEvent {
struct BSTEventSinkBSTValueRequestEventHUDMessageDisplayDataEvent;  // BSTEventSink<BSTValueRequestEvent<HUDMessageDisplayDataEvent>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<HUDMessageDisplayDataEvent>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventHUDMessageDisplayDataEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkBSTValueRequestEventHUDMessageDisplayDataEventPtrArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_Clear_BSTValueRequestEvent_HUDMessageDisplayDataEvent

// @f4 0x140a442c0  bscore/BSTArray.inl:1188
namespace ns_BSTArray_Clear_BSTValueRequestEvent_HUDQuestVaultBoySwfName {
struct BSTEventSinkBSTValueRequestEventHUDQuestVaultBoySwfName;  // BSTEventSink<BSTValueRequestEvent<HUDQuestVaultBoySwfName>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<HUDQuestVaultBoySwfName>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventHUDQuestVaultBoySwfNamePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkBSTValueRequestEventHUDQuestVaultBoySwfNamePtrArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_Clear_BSTValueRequestEvent_HUDQuestVaultBoySwfName

// @f4 0x140a442f0  bscore/BSTArray.inl:1188
namespace ns_BSTArray_Clear_HasHUDMessagesEvent {
struct BSTEventSinkBSTValueRequestEventHasHUDMessagesEvent;  // BSTEventSink<BSTValueRequestEvent<HasHUDMessagesEvent>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<HasHUDMessagesEvent>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventHasHUDMessagesEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkBSTValueRequestEventHasHUDMessagesEventPtrArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_Clear_HasHUDMessagesEvent

// @f4 0x140a44320  bscore/BSTArray.inl:1188
namespace ns_BSTArray_Clear_BSTValueRequestEvent_ShowingFeaturedItemVaultBoyEvent {
struct BSTEventSinkBSTValueRequestEventShowingFeaturedItemVaultBoyEvent;  // BSTEventSink<BSTValueRequestEvent<ShowingFeaturedItemVaultBoyEvent>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<ShowingFeaturedItemVaultBoyEvent>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventShowingFeaturedItemVaultBoyEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkBSTValueRequestEventShowingFeaturedItemVaultBoyEventPtrArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_Clear_BSTValueRequestEvent_ShowingFeaturedItemVaultBoyEvent

// @f4 0x140a44350  bscore/BSTArray.inl:1188
namespace ns_BSTArray_Clear_BSTEventSink_CanDisplayNextHUDMessage {
struct BSTEventSinkCanDisplayNextHUDMessage;  // BSTEventSink<CanDisplayNextHUDMessage>

// BSTArray<BSTEventSink<CanDisplayNextHUDMessage>*, BSTArrayHeapAllocator>
struct BSTEventSinkCanDisplayNextHUDMessagePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkCanDisplayNextHUDMessagePtrArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_Clear_BSTEventSink_CanDisplayNextHUDMessage

// @f4 0x140a44380  bscore/BSTArray.inl:1188
namespace ns_BSTArray_Clear_BSTEventSink_HUDMessageDisplayDataEvent {
struct BSTEventSinkHUDMessageDisplayDataEvent;  // BSTEventSink<HUDMessageDisplayDataEvent>

// BSTArray<BSTEventSink<HUDMessageDisplayDataEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkHUDMessageDisplayDataEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkHUDMessageDisplayDataEventPtrArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_Clear_BSTEventSink_HUDMessageDisplayDataEvent

// @f4 0x140a443b0  bscore/BSTArray.inl:1188
namespace ns_BSTArray_Clear_BSTEventSink_HUDQuestVaultBoySwfName {
struct BSTEventSinkHUDQuestVaultBoySwfName;  // BSTEventSink<HUDQuestVaultBoySwfName>

// BSTArray<BSTEventSink<HUDQuestVaultBoySwfName>*, BSTArrayHeapAllocator>
struct BSTEventSinkHUDQuestVaultBoySwfNamePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkHUDQuestVaultBoySwfNamePtrArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_Clear_BSTEventSink_HUDQuestVaultBoySwfName

// @f4 0x140a443e0  bscore/BSTArray.inl:1188
namespace ns_BSTArray_BSTEventSink_HasHUDMessagesEvent_BSTArrayHeapAllocator_Clear {
struct BSTEventSinkHasHUDMessagesEvent;  // BSTEventSink<HasHUDMessagesEvent>

// BSTArray<BSTEventSink<HasHUDMessagesEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkHasHUDMessagesEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkHasHUDMessagesEventPtrArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_BSTEventSink_HasHUDMessagesEvent_BSTArrayHeapAllocator_Clear

// @f4 0x140a44410  bscore/BSTArray.inl:1188
namespace ns_BSTArray_Clear_BSTEventSink_ShowingFeaturedItemVaultBoyEvent {
struct BSTEventSinkShowingFeaturedItemVaultBoyEvent;  // BSTEventSink<ShowingFeaturedItemVaultBoyEvent>

// BSTArray<BSTEventSink<ShowingFeaturedItemVaultBoyEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkShowingFeaturedItemVaultBoyEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkShowingFeaturedItemVaultBoyEventPtrArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_Clear_BSTEventSink_ShowingFeaturedItemVaultBoyEvent

// @f4 0x140a44440  bscore/BSTArray.inl:1188
namespace ns_BSTArray_Clear_BSGFxFunctionBase {
// src: reasoned name. An object owned by the array and deleted through its virtual destructor.
class BSGFxFunctionBase {
public:
    virtual ~BSGFxFunctionBase();
};

// A BSTArray of owned object pointers on the engine heap.
struct OwnedItemArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (the clear of a BSTArray that owns its items, one instance of the template). Deletes every
// item, frees the block when asked to, and empties the array.
void BSTArray_Clear_BSGFxFunctionBase(OwnedItemArray* array, bool abFreeMemory)
{
    BSGFxFunctionBase** items = static_cast<BSGFxFunctionBase**>(array->data);
    if (items) {
        uint32_t count = array->size;
        for (uint32_t i = 0; i < count; ++i, ++items) {
            if (*items) {
                delete *items;
            }
        }
        if (abFreeMemory) {
            array->Deallocate();
        }
        array->size = 0;
    }
}
}   // namespace ns_BSTArray_Clear_BSGFxFunctionBase

// @f4 0x140a444c0  bscore/BSTOptional.h:187
namespace ns_BSTOptional_ShowHUDMessageEvent_ClearValue {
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
void BSTOptional_ShowHUDMessageEvent_ClearValue(OptionalStringPairF18* optional)
{
    if (optional->present) {
        BSFixedString_dtor(&optional->second);
        BSFixedString_dtor(&optional->first);
        optional->present = false;
    }
}
}   // namespace ns_BSTOptional_ShowHUDMessageEvent_ClearValue

// @f4 0x140a444f0  bscore/BSTOptional.h:187
namespace ns_BSTOptional_BSFixedString_ClearValue {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    uint8_t unk08;
};

void BSFixedString_dtor(NiAVObject* object);

void BSTOptional_BSFixedString_ClearValue(NiAVObject* apArg1)
{
    if (apArg1->unk08 != 0) {
        BSFixedString_dtor(apArg1);
        apArg1->unk08 = 0;
    }
}
}   // namespace ns_BSTOptional_BSFixedString_ClearValue

// @f4 0x140a44510  bscore/BSTValueEvent.h:392
namespace ns_BSTValueEventSource_CanDisplayNextHUDMessage_ClearValue {

struct StateEventSource
{
    void* eventSourceVtable;
    uint8_t eventValue;
    bool hasEventValue;
    BSSpinLock eventLock;

    void BSTValueEventSource_CanDisplayNextHUDMessage_ClearValue();
};

void BSSpinLock_Lock(BSSpinLock* lock, uint32_t spinCount);
void BSTValueEventSource_CanDisplayNextHUDMessage_BroadcastEvent(StateEventSource* source);

void StateEventSource::BSTValueEventSource_CanDisplayNextHUDMessage_ClearValue()
{
    BSSpinLock* lock = &eventLock;
    BSSpinLock_Lock(lock, 0);
    if (hasEventValue)
        hasEventValue = false;
    BSTValueEventSource_CanDisplayNextHUDMessage_BroadcastEvent(this);
    if (lock)
        lock->Unlock();
}
}   // namespace ns_BSTValueEventSource_CanDisplayNextHUDMessage_ClearValue

// @f4 0x140a44570  bscore/BSTValueEvent.h:392
namespace ns_BSTValueEventSource_HasHUDMessagesEvent_ClearValue {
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

void BSTValueEventSource_HasHUDMessagesEvent_BroadcastEvent(ValueSourceFieldsF9LC* source) throw();  // sends the (now empty) value to the sinks

// src: reasoned name (one instance of the BSTValueEventSource<Event> template; which event is not recorded where
// it can be read). Under the lock, forgets the held value and tells the sinks.
void BSTValueEventSource_HasHUDMessagesEvent_ClearValue(ValueSourceFieldsF9LC* source)
{
    BSAutoSpinLock locker(&source->lock);
    if (source->present) {
        source->present = false;
    }
    BSTValueEventSource_HasHUDMessagesEvent_BroadcastEvent(source);
}
}   // namespace ns_BSTValueEventSource_HasHUDMessagesEvent_ClearValue

// @f4 0x140a447e0  bscore/BSTOptional.h:348
namespace ns_BSTOptional_BSFixedString_Create_HUDMessages {
// src: reasoned name. An optional value constructed in place, with its flag at +0x8.
struct OptionalPlacedF8 {
    char value[0x8];  // 00
    bool present;       // 8
};

void BSFixedString_ctor_2(OptionalPlacedF8* optional);  // constructs the value in place

// src: reasoned name (one instance of an optional emplace template, written out). Constructs the value in place
// (the placement new skips a null target) and marks it held.
void BSTOptional_BSFixedString_Create_HUDMessages(OptionalPlacedF8* optional)
{
    if (optional) {
        BSFixedString_ctor_2(optional);
    }
    optional->present = true;
}
}   // namespace ns_BSTOptional_BSFixedString_Create_HUDMessages

// @f4 0x140a44970  bscore/BSTArray.inl:1452
// src: reasoned name. An object owned through a pointer slot (virtual destructor in slot 0).
class OwnedSlotObject {
public:
    virtual ~OwnedSlotObject();
};

// src: reasoned name. An array of owning pointers whose block is at +0.
struct OwnedSlotArray {
    OwnedSlotObject** data;  // 00
};

// src: reasoned name (one instance of a BSTArray template: destroys count items from the index on, here owning
// pointers, so each one deletes its object).
void BSTArray_DestructItems_BSGFxFunctionBase(OwnedSlotArray* array, uint32_t index, uint32_t count)
{
    OwnedSlotObject** slot = array->data + index;
    if (count) {
        uint64_t i = count;
        do {
            delete *slot;
            ++slot;
        } while (--i);
    }
}

// @f4 0x140a449c0  bscore/BSTOptional.h:368
namespace ns_BSTOptional_ShowHUDMessageEvent_DestructValue {
// src: reasoned layout; mangled destructor symbol in the symbol map
class BSFixedString {
public:
    ~BSFixedString();

    const char* data;
};

struct FixedStringPairSlot {
    BSFixedString first;   // 00
    BSFixedString second;  // 08
    uint64_t extra;        // 10
    bool engaged;          // 18
};

// src: reasoned; no references found, so the placeholder name stays.
// Destroys the two strings in place and marks the slot empty.
void BSTOptional_ShowHUDMessageEvent_DestructValue(FixedStringPairSlot* slot)
{
    slot->second.~BSFixedString();
    slot->first.~BSFixedString();
    slot->engaged = false;
}
}   // namespace ns_BSTOptional_ShowHUDMessageEvent_DestructValue

// @f4 0x140a449f0  bscore/BSTOptional.h:368
namespace ns_BSTOptional_BSFixedString_DestructValue {
// An object with a byte flag at +0x8.  src: reasoned name
struct Object {
    char unknown000[0x8];
    uint8_t flag;

    void BSTOptional_BSFixedString_DestructValue();
};

void BSFixedString_dtor(Object* object);

// Runs the shared step, then sets the flag to 0.
void Object::BSTOptional_BSFixedString_DestructValue()
{
    BSFixedString_dtor(this);
    flag = 0;
}
}   // namespace ns_BSTOptional_BSFixedString_DestructValue

// @f4 0x140a44a10  bscore/BSTValueEvent.h:224
namespace ns_BSTValueEventSink_ShowingFeaturedItemVaultBoyEvent_HasValueAndValueIs {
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
bool BSTValueEventSink_ShowingFeaturedItemVaultBoyEvent_HasValueAndValueIs(ValueEventSinkFields<uint8_t>* sink, const uint8_t* arVal)
{
    BSAutoSpinLock locker(&sink->lock);
    bool same = false;
    if (sink->value.present) {
        same = sink->value.value == *arVal;
    }
    return same;
}
}   // namespace ns_BSTValueEventSink_ShowingFeaturedItemVaultBoyEvent_HasValueAndValueIs

// @f4 0x140a44a90  bscore/bstsingleton.h:197
namespace ns_BSTSingletonSDM_KillSDM_ClearHUDMessagesEvent {
// BSTGlobalEvent::EventSource<ClearHUDMessagesEvent>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceClearHUDMessagesEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceClearHUDMessagesEvent();
};

extern BSTGlobalEvent_EventSourceClearHUDMessagesEvent* BSTSingletonSDMBase_pinstanceS_ClearHUDMessagesEvent;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSTGlobalEvent::EventSource<ClearHUDMessagesEvent>,BSTSingletonSDMOpStaticBuffer>
struct BSTGlobalEvent_EventSourceClearHUDMessagesEventSingleton {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceClearHUDMessagesEventSingleton::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_ClearHUDMessagesEvent) {
        BSTSingletonSDMBase_pinstanceS_ClearHUDMessagesEvent->~BSTGlobalEvent_EventSourceClearHUDMessagesEvent();
        BSTSingletonSDMBase_pinstanceS_ClearHUDMessagesEvent = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDM_KillSDM_ClearHUDMessagesEvent

// @f4 0x140a44ac0  bscore/bstsingleton.h:197
namespace ns_BSTSingletonSDM_KillSDM_BSTValueRequestEvent_CanDisplayNextHUDMessage {
// BSTGlobalEvent::EventSource<BSTValueRequestEvent<CanDisplayNextHUDMessage>>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceBSTValueRequestEventCanDisplayNextHUDMessage {
public:
    virtual ~BSTGlobalEvent_EventSourceBSTValueRequestEventCanDisplayNextHUDMessage();
};

extern BSTGlobalEvent_EventSourceBSTValueRequestEventCanDisplayNextHUDMessage* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_CanDisplayNextHUDMessage;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSTGlobalEvent::EventSource<BSTValueRequestEvent<CanDisplayNextHUDMessage>>,BSTSingletonSDMOpStaticBuffer>
struct BSTGlobalEvent_EventSourceBSTValueRequestEventCanDisplayNextHUDMessageSingleton {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceBSTValueRequestEventCanDisplayNextHUDMessageSingleton::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_CanDisplayNextHUDMessage) {
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_CanDisplayNextHUDMessage->~BSTGlobalEvent_EventSourceBSTValueRequestEventCanDisplayNextHUDMessage();
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_CanDisplayNextHUDMessage = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDM_KillSDM_BSTValueRequestEvent_CanDisplayNextHUDMessage

// @f4 0x140a44af0  bscore/bstsingleton.h:197
namespace ns_BSTSingletonSDM_KillSDM_BSTValueRequestEvent_HUDMessageDisplayDataEvent {
// BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDMessageDisplayDataEvent>>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceBSTValueRequestEventHUDMessageDisplayDataEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceBSTValueRequestEventHUDMessageDisplayDataEvent();
};

extern BSTGlobalEvent_EventSourceBSTValueRequestEventHUDMessageDisplayDataEvent* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HUDMessageDisplayDataEvent;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDMessageDisplayDataEvent>>,BSTSingletonSDMOpStaticBuffer>
struct BSTGlobalEvent_EventSourceBSTValueRequestEventHUDMessageDisplayDataEventSingleton {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceBSTValueRequestEventHUDMessageDisplayDataEventSingleton::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HUDMessageDisplayDataEvent) {
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HUDMessageDisplayDataEvent->~BSTGlobalEvent_EventSourceBSTValueRequestEventHUDMessageDisplayDataEvent();
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HUDMessageDisplayDataEvent = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDM_KillSDM_BSTValueRequestEvent_HUDMessageDisplayDataEvent

// @f4 0x140a44b20  bscore/bstsingleton.h:197
namespace ns_BSTSingletonSDM_KillSDM_BSTValueRequestEvent_HUDQuestVaultBoySwfName {
// BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDQuestVaultBoySwfName>>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceBSTValueRequestEventHUDQuestVaultBoySwfName {
public:
    virtual ~BSTGlobalEvent_EventSourceBSTValueRequestEventHUDQuestVaultBoySwfName();
};

extern BSTGlobalEvent_EventSourceBSTValueRequestEventHUDQuestVaultBoySwfName* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HUDQuestVaultBoySwfName_global;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDQuestVaultBoySwfName>>,BSTSingletonSDMOpStaticBuffer>
struct BSTGlobalEvent_EventSourceBSTValueRequestEventHUDQuestVaultBoySwfNameSingleton {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceBSTValueRequestEventHUDQuestVaultBoySwfNameSingleton::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HUDQuestVaultBoySwfName_global) {
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HUDQuestVaultBoySwfName_global->~BSTGlobalEvent_EventSourceBSTValueRequestEventHUDQuestVaultBoySwfName();
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HUDQuestVaultBoySwfName_global = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDM_KillSDM_BSTValueRequestEvent_HUDQuestVaultBoySwfName

// @f4 0x140a44b50  bscore/bstsingleton.h:197
namespace ns_BSTSingletonSDM_KillSDM_BSTValueRequestEvent_HasHUDMessagesEvent {
// BSTGlobalEvent::EventSource<BSTValueRequestEvent<HasHUDMessagesEvent>>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceBSTValueRequestEventHasHUDMessagesEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceBSTValueRequestEventHasHUDMessagesEvent();
};

extern BSTGlobalEvent_EventSourceBSTValueRequestEventHasHUDMessagesEvent* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HasHUDMessagesEvent;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSTGlobalEvent::EventSource<BSTValueRequestEvent<HasHUDMessagesEvent>>,BSTSingletonSDMOpStaticBuffer>
struct BSTGlobalEvent_EventSourceBSTValueRequestEventHasHUDMessagesEventSingleton {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceBSTValueRequestEventHasHUDMessagesEventSingleton::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HasHUDMessagesEvent) {
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HasHUDMessagesEvent->~BSTGlobalEvent_EventSourceBSTValueRequestEventHasHUDMessagesEvent();
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HasHUDMessagesEvent = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDM_KillSDM_BSTValueRequestEvent_HasHUDMessagesEvent

// @f4 0x140a44b80  bscore/bstsingleton.h:197
namespace ns_BSTSingletonSDM_KillSDM_BSTValueRequestEvent_ShowingFeaturedItemVaultBoyEvent {
// BSTGlobalEvent::EventSource<BSTValueRequestEvent<ShowingFeaturedItemVaultBoyEvent>>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceBSTValueRequestEventShowingFeaturedItemVaultBoyEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceBSTValueRequestEventShowingFeaturedItemVaultBoyEvent();
};

extern BSTGlobalEvent_EventSourceBSTValueRequestEventShowingFeaturedItemVaultBoyEvent* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ShowingFeaturedItemVaultBoyEvent;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSTGlobalEvent::EventSource<BSTValueRequestEvent<ShowingFeaturedItemVaultBoyEvent>>,BSTSingletonSDMOpStaticBuffer>
struct BSTGlobalEvent_EventSourceBSTValueRequestEventShowingFeaturedItemVaultBoyEventSingleton {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceBSTValueRequestEventShowingFeaturedItemVaultBoyEventSingleton::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ShowingFeaturedItemVaultBoyEvent) {
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ShowingFeaturedItemVaultBoyEvent->~BSTGlobalEvent_EventSourceBSTValueRequestEventShowingFeaturedItemVaultBoyEvent();
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ShowingFeaturedItemVaultBoyEvent = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDM_KillSDM_BSTValueRequestEvent_ShowingFeaturedItemVaultBoyEvent

// @f4 0x140a44bb0  bscore/bstsingleton.h:197
namespace ns_BSTSingletonSDM_KillSDM_BSTGlobalEvent_CanDisplayNextHUDMessage {
// BSTGlobalEvent::EventSource<CanDisplayNextHUDMessage>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceCanDisplayNextHUDMessage {
public:
    virtual ~BSTGlobalEvent_EventSourceCanDisplayNextHUDMessage();
};

extern BSTGlobalEvent_EventSourceCanDisplayNextHUDMessage* BSTSingletonSDMBase_pinstanceS_EventSource_CanDisplayNextHUDMessage;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSTGlobalEvent::EventSource<CanDisplayNextHUDMessage>,BSTSingletonSDMOpStaticBuffer>
struct BSTGlobalEvent_EventSourceCanDisplayNextHUDMessageSingleton {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceCanDisplayNextHUDMessageSingleton::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_EventSource_CanDisplayNextHUDMessage) {
        BSTSingletonSDMBase_pinstanceS_EventSource_CanDisplayNextHUDMessage->~BSTGlobalEvent_EventSourceCanDisplayNextHUDMessage();
        BSTSingletonSDMBase_pinstanceS_EventSource_CanDisplayNextHUDMessage = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDM_KillSDM_BSTGlobalEvent_CanDisplayNextHUDMessage

// @f4 0x140a44be0  bscore/bstsingleton.h:197
namespace ns_BSTSingletonSDM_KillSDM_BSTGlobalEvent_HUDMessageDisplayDataEvent {
// BSTGlobalEvent::EventSource<HUDMessageDisplayDataEvent>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceHUDMessageDisplayDataEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceHUDMessageDisplayDataEvent();
};

extern BSTGlobalEvent_EventSourceHUDMessageDisplayDataEvent* BSTSingletonSDMBase_pinstanceS_EventSource_HUDMessageDisplayDataEvent;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSTGlobalEvent::EventSource<HUDMessageDisplayDataEvent>,BSTSingletonSDMOpStaticBuffer>
struct BSTGlobalEvent_EventSourceHUDMessageDisplayDataEventSingleton {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceHUDMessageDisplayDataEventSingleton::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_EventSource_HUDMessageDisplayDataEvent) {
        BSTSingletonSDMBase_pinstanceS_EventSource_HUDMessageDisplayDataEvent->~BSTGlobalEvent_EventSourceHUDMessageDisplayDataEvent();
        BSTSingletonSDMBase_pinstanceS_EventSource_HUDMessageDisplayDataEvent = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDM_KillSDM_BSTGlobalEvent_HUDMessageDisplayDataEvent

// @f4 0x140a44c10  bscore/bstsingleton.h:197
namespace ns_BSTSingletonSDM_KillSDM_BSTGlobalEvent_HUDQuestVaultBoySwfName {
// BSTGlobalEvent::EventSource<HUDQuestVaultBoySwfName>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceHUDQuestVaultBoySwfName {
public:
    virtual ~BSTGlobalEvent_EventSourceHUDQuestVaultBoySwfName();
};

extern BSTGlobalEvent_EventSourceHUDQuestVaultBoySwfName* BSTSingletonSDMBase_pinstanceS_EventSource_HUDQuestVaultBoySwfName;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSTGlobalEvent::EventSource<HUDQuestVaultBoySwfName>,BSTSingletonSDMOpStaticBuffer>
struct BSTGlobalEvent_EventSourceHUDQuestVaultBoySwfNameSingleton {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceHUDQuestVaultBoySwfNameSingleton::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_EventSource_HUDQuestVaultBoySwfName) {
        BSTSingletonSDMBase_pinstanceS_EventSource_HUDQuestVaultBoySwfName->~BSTGlobalEvent_EventSourceHUDQuestVaultBoySwfName();
        BSTSingletonSDMBase_pinstanceS_EventSource_HUDQuestVaultBoySwfName = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDM_KillSDM_BSTGlobalEvent_HUDQuestVaultBoySwfName

// @f4 0x140a44c40  bscore/bstsingleton.h:197
namespace ns_BSTSingletonSDM_KillSDM_BSTGlobalEvent_HasHUDMessagesEvent {
// BSTGlobalEvent::EventSource<HasHUDMessagesEvent>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceHasHUDMessagesEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceHasHUDMessagesEvent();
};

extern BSTGlobalEvent_EventSourceHasHUDMessagesEvent* BSTSingletonSDMBase_pinstanceS_EventSource_HasHUDMessagesEvent_global;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSTGlobalEvent::EventSource<HasHUDMessagesEvent>,BSTSingletonSDMOpStaticBuffer>
struct BSTGlobalEvent_EventSourceHasHUDMessagesEventSingleton {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceHasHUDMessagesEventSingleton::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_EventSource_HasHUDMessagesEvent_global) {
        BSTSingletonSDMBase_pinstanceS_EventSource_HasHUDMessagesEvent_global->~BSTGlobalEvent_EventSourceHasHUDMessagesEvent();
        BSTSingletonSDMBase_pinstanceS_EventSource_HasHUDMessagesEvent_global = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDM_KillSDM_BSTGlobalEvent_HasHUDMessagesEvent

// @f4 0x140a44c70  bscore/bstsingleton.h:197
namespace ns_BSTSingletonSDM_KillSDM_BSTGlobalEvent_ShowingFeaturedItemVaultBoyEvent {
// BSTGlobalEvent::EventSource<ShowingFeaturedItemVaultBoyEvent>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceShowingFeaturedItemVaultBoyEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceShowingFeaturedItemVaultBoyEvent();
};

extern BSTGlobalEvent_EventSourceShowingFeaturedItemVaultBoyEvent* BSTSingletonSDMBase_pinstanceS_EventSource_ShowingFeaturedItemVaultBoyEvent;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSTGlobalEvent::EventSource<ShowingFeaturedItemVaultBoyEvent>,BSTSingletonSDMOpStaticBuffer>
struct BSTGlobalEvent_EventSourceShowingFeaturedItemVaultBoyEventSingleton {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceShowingFeaturedItemVaultBoyEventSingleton::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_EventSource_ShowingFeaturedItemVaultBoyEvent) {
        BSTSingletonSDMBase_pinstanceS_EventSource_ShowingFeaturedItemVaultBoyEvent->~BSTGlobalEvent_EventSourceShowingFeaturedItemVaultBoyEvent();
        BSTSingletonSDMBase_pinstanceS_EventSource_ShowingFeaturedItemVaultBoyEvent = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDM_KillSDM_BSTGlobalEvent_ShowingFeaturedItemVaultBoyEvent

// @f4 0x140a44ca0  bscore/bstsingleton.h:128
namespace ns_BSTSingletonSDMBase_KillSDM_ClearHUDMessagesEvent {
// BSTGlobalEvent::EventSource<ClearHUDMessagesEvent>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceClearHUDMessagesEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceClearHUDMessagesEvent();
};

extern BSTGlobalEvent_EventSourceClearHUDMessagesEvent* BSTSingletonSDMBase_pinstanceS_ClearHUDMessagesEvent;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<ClearHUDMessagesEvent>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<ClearHUDMessagesEvent>>>>
struct BSTGlobalEvent_EventSourceClearHUDMessagesEventSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceClearHUDMessagesEventSDMBase::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_ClearHUDMessagesEvent) {
        BSTSingletonSDMBase_pinstanceS_ClearHUDMessagesEvent->~BSTGlobalEvent_EventSourceClearHUDMessagesEvent();
        BSTSingletonSDMBase_pinstanceS_ClearHUDMessagesEvent = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDMBase_KillSDM_ClearHUDMessagesEvent

// @f4 0x140a44cd0  bscore/bstsingleton.h:128
namespace ns_BSTSingletonSDMBase_KillSDM_BSTValueRequestEvent_CanDisplayNextHUDMessage {
// BSTGlobalEvent::EventSource<BSTValueRequestEvent<CanDisplayNextHUDMessage>>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceBSTValueRequestEventCanDisplayNextHUDMessage {
public:
    virtual ~BSTGlobalEvent_EventSourceBSTValueRequestEventCanDisplayNextHUDMessage();
};

extern BSTGlobalEvent_EventSourceBSTValueRequestEventCanDisplayNextHUDMessage* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_CanDisplayNextHUDMessage;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BSTValueRequestEvent<CanDisplayNextHUDMessage>>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<CanDisplayNextHUDMessage>>>>>
struct BSTGlobalEvent_EventSourceBSTValueRequestEventCanDisplayNextHUDMessageSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceBSTValueRequestEventCanDisplayNextHUDMessageSDMBase::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_CanDisplayNextHUDMessage) {
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_CanDisplayNextHUDMessage->~BSTGlobalEvent_EventSourceBSTValueRequestEventCanDisplayNextHUDMessage();
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_CanDisplayNextHUDMessage = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDMBase_KillSDM_BSTValueRequestEvent_CanDisplayNextHUDMessage

// @f4 0x140a44d00  bscore/bstsingleton.h:128
namespace ns_BSTSingletonSDMBase_KillSDM_BSTValueRequestEvent_HUDMessageDisplayDataEvent {
// BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDMessageDisplayDataEvent>>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceBSTValueRequestEventHUDMessageDisplayDataEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceBSTValueRequestEventHUDMessageDisplayDataEvent();
};

extern BSTGlobalEvent_EventSourceBSTValueRequestEventHUDMessageDisplayDataEvent* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HUDMessageDisplayDataEvent;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDMessageDisplayDataEvent>>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDMessageDisplayDataEvent>>>>>
struct BSTGlobalEvent_EventSourceBSTValueRequestEventHUDMessageDisplayDataEventSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceBSTValueRequestEventHUDMessageDisplayDataEventSDMBase::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HUDMessageDisplayDataEvent) {
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HUDMessageDisplayDataEvent->~BSTGlobalEvent_EventSourceBSTValueRequestEventHUDMessageDisplayDataEvent();
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HUDMessageDisplayDataEvent = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDMBase_KillSDM_BSTValueRequestEvent_HUDMessageDisplayDataEvent

// @f4 0x140a44d30  bscore/bstsingleton.h:128
namespace ns_BSTSingletonSDMBase_KillSDM_BSTValueRequestEvent_HUDQuestVaultBoySwfName {
struct SingletonObject {
    virtual void Destroy(uint32_t releaseMemory);
};

extern SingletonObject* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HUDQuestVaultBoySwfName;

void BSTSingletonSDMBase_KillSDM_BSTValueRequestEvent()
{
    if (BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HUDQuestVaultBoySwfName) {
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HUDQuestVaultBoySwfName->Destroy(0);
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HUDQuestVaultBoySwfName = 0;
    }
}
}   // namespace ns_BSTSingletonSDMBase_KillSDM_BSTValueRequestEvent_HUDQuestVaultBoySwfName

// @f4 0x140a44d60  bscore/bstsingleton.h:128
namespace ns_BSTSingletonSDMBase_KillSDM_BSTValueRequestEvent_HasHUDMessagesEvent {
// BSTGlobalEvent::EventSource<BSTValueRequestEvent<HasHUDMessagesEvent>>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceBSTValueRequestEventHasHUDMessagesEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceBSTValueRequestEventHasHUDMessagesEvent();
};

extern BSTGlobalEvent_EventSourceBSTValueRequestEventHasHUDMessagesEvent* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HasHUDMessagesEvent;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BSTValueRequestEvent<HasHUDMessagesEvent>>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<HasHUDMessagesEvent>>>>>
struct BSTGlobalEvent_EventSourceBSTValueRequestEventHasHUDMessagesEventSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceBSTValueRequestEventHasHUDMessagesEventSDMBase::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HasHUDMessagesEvent) {
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HasHUDMessagesEvent->~BSTGlobalEvent_EventSourceBSTValueRequestEventHasHUDMessagesEvent();
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HasHUDMessagesEvent = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDMBase_KillSDM_BSTValueRequestEvent_HasHUDMessagesEvent

// @f4 0x140a44d90  bscore/bstsingleton.h:128
namespace ns_BSTSingletonSDMBase_KillSDM_BSTValueRequestEvent_ShowingFeaturedItemVaultBoyEvent {
// BSTGlobalEvent::EventSource<BSTValueRequestEvent<ShowingFeaturedItemVaultBoyEvent>>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceBSTValueRequestEventShowingFeaturedItemVaultBoyEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceBSTValueRequestEventShowingFeaturedItemVaultBoyEvent();
};

extern BSTGlobalEvent_EventSourceBSTValueRequestEventShowingFeaturedItemVaultBoyEvent* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ShowingFeaturedItemVaultBoyEvent;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BSTValueRequestEvent<ShowingFeaturedItemVaultBoyEvent>>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<ShowingFeaturedItemVaultBoyEvent>>>>>
struct BSTGlobalEvent_EventSourceBSTValueRequestEventShowingFeaturedItemVaultBoyEventSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceBSTValueRequestEventShowingFeaturedItemVaultBoyEventSDMBase::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ShowingFeaturedItemVaultBoyEvent) {
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ShowingFeaturedItemVaultBoyEvent->~BSTGlobalEvent_EventSourceBSTValueRequestEventShowingFeaturedItemVaultBoyEvent();
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ShowingFeaturedItemVaultBoyEvent = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDMBase_KillSDM_BSTValueRequestEvent_ShowingFeaturedItemVaultBoyEvent

// @f4 0x140a44dc0  bscore/bstsingleton.h:128
namespace ns_BSTSingletonSDMBase_KillSDM_EventSource_CanDisplayNextHUDMessage {
// BSTGlobalEvent::EventSource<CanDisplayNextHUDMessage>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceCanDisplayNextHUDMessage {
public:
    virtual ~BSTGlobalEvent_EventSourceCanDisplayNextHUDMessage();
};

extern BSTGlobalEvent_EventSourceCanDisplayNextHUDMessage* BSTSingletonSDMBase_pinstanceS_EventSource_CanDisplayNextHUDMessage;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<CanDisplayNextHUDMessage>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<CanDisplayNextHUDMessage>>>>
struct BSTGlobalEvent_EventSourceCanDisplayNextHUDMessageSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceCanDisplayNextHUDMessageSDMBase::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_EventSource_CanDisplayNextHUDMessage) {
        BSTSingletonSDMBase_pinstanceS_EventSource_CanDisplayNextHUDMessage->~BSTGlobalEvent_EventSourceCanDisplayNextHUDMessage();
        BSTSingletonSDMBase_pinstanceS_EventSource_CanDisplayNextHUDMessage = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDMBase_KillSDM_EventSource_CanDisplayNextHUDMessage

// @f4 0x140a44df0  bscore/bstsingleton.h:128
namespace ns_BSTSingletonSDMBase_KillSDM_EventSource_HUDMessageDisplayDataEvent {
// BSTGlobalEvent::EventSource<HUDMessageDisplayDataEvent>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceHUDMessageDisplayDataEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceHUDMessageDisplayDataEvent();
};

extern BSTGlobalEvent_EventSourceHUDMessageDisplayDataEvent* BSTSingletonSDMBase_pinstanceS_EventSource_HUDMessageDisplayDataEvent;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<HUDMessageDisplayDataEvent>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<HUDMessageDisplayDataEvent>>>>
struct BSTGlobalEvent_EventSourceHUDMessageDisplayDataEventSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceHUDMessageDisplayDataEventSDMBase::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_EventSource_HUDMessageDisplayDataEvent) {
        BSTSingletonSDMBase_pinstanceS_EventSource_HUDMessageDisplayDataEvent->~BSTGlobalEvent_EventSourceHUDMessageDisplayDataEvent();
        BSTSingletonSDMBase_pinstanceS_EventSource_HUDMessageDisplayDataEvent = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDMBase_KillSDM_EventSource_HUDMessageDisplayDataEvent

// @f4 0x140a44e20  bscore/bstsingleton.h:128
namespace ns_BSTSingletonSDMBase_KillSDM_EventSource_HUDQuestVaultBoySwfName {
// BSTGlobalEvent::EventSource<HUDQuestVaultBoySwfName>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceHUDQuestVaultBoySwfName {
public:
    virtual ~BSTGlobalEvent_EventSourceHUDQuestVaultBoySwfName();
};

extern BSTGlobalEvent_EventSourceHUDQuestVaultBoySwfName* BSTSingletonSDMBase_pinstanceS_EventSource_HUDQuestVaultBoySwfName;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<HUDQuestVaultBoySwfName>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<HUDQuestVaultBoySwfName>>>>
struct BSTGlobalEvent_EventSourceHUDQuestVaultBoySwfNameSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceHUDQuestVaultBoySwfNameSDMBase::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_EventSource_HUDQuestVaultBoySwfName) {
        BSTSingletonSDMBase_pinstanceS_EventSource_HUDQuestVaultBoySwfName->~BSTGlobalEvent_EventSourceHUDQuestVaultBoySwfName();
        BSTSingletonSDMBase_pinstanceS_EventSource_HUDQuestVaultBoySwfName = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDMBase_KillSDM_EventSource_HUDQuestVaultBoySwfName

// @f4 0x140a44e50  bscore/bstsingleton.h:128
namespace ns_BSTSingletonSDMBase_KillSDM_EventSource_HasHUDMessagesEvent {
// BSTGlobalEvent::EventSource<HasHUDMessagesEvent>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceHasHUDMessagesEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceHasHUDMessagesEvent();
};

extern BSTGlobalEvent_EventSourceHasHUDMessagesEvent* BSTSingletonSDMBase_pinstanceS_EventSource_HasHUDMessagesEvent_global;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<HasHUDMessagesEvent>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<HasHUDMessagesEvent>>>>
struct BSTGlobalEvent_EventSourceHasHUDMessagesEventSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceHasHUDMessagesEventSDMBase::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_EventSource_HasHUDMessagesEvent_global) {
        BSTSingletonSDMBase_pinstanceS_EventSource_HasHUDMessagesEvent_global->~BSTGlobalEvent_EventSourceHasHUDMessagesEvent();
        BSTSingletonSDMBase_pinstanceS_EventSource_HasHUDMessagesEvent_global = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDMBase_KillSDM_EventSource_HasHUDMessagesEvent

// @f4 0x140a44e80  bscore/bstsingleton.h:128
namespace ns_BSTSingletonSDMBase_KillSDM_EventSource_ShowingFeaturedItemVaultBoyEvent {
// BSTGlobalEvent::EventSource<ShowingFeaturedItemVaultBoyEvent>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceShowingFeaturedItemVaultBoyEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceShowingFeaturedItemVaultBoyEvent();
};

extern BSTGlobalEvent_EventSourceShowingFeaturedItemVaultBoyEvent* BSTSingletonSDMBase_pinstanceS_EventSource_ShowingFeaturedItemVaultBoyEvent;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<ShowingFeaturedItemVaultBoyEvent>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<ShowingFeaturedItemVaultBoyEvent>>>>
struct BSTGlobalEvent_EventSourceShowingFeaturedItemVaultBoyEventSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceShowingFeaturedItemVaultBoyEventSDMBase::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_EventSource_ShowingFeaturedItemVaultBoyEvent) {
        BSTSingletonSDMBase_pinstanceS_EventSource_ShowingFeaturedItemVaultBoyEvent->~BSTGlobalEvent_EventSourceShowingFeaturedItemVaultBoyEvent();
        BSTSingletonSDMBase_pinstanceS_EventSource_ShowingFeaturedItemVaultBoyEvent = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDMBase_KillSDM_EventSource_ShowingFeaturedItemVaultBoyEvent

// @f4 0x140a44eb0  bscore/BSTArray.inl:1478
namespace ns_BSTArray_MoveItems_ClearHUDMessagesEvent {
struct BSTEventSinkClearHUDMessagesEvent;  // BSTEventSink<ClearHUDMessagesEvent>

// BSTArray<BSTEventSink<ClearHUDMessagesEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkClearHUDMessagesEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkClearHUDMessagesEventPtrArray::MoveItems(uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    BSTArrayBase::MoveItems(data, aiDestIndex, aiSrcIndex, aiCount, sizeof(BSTEventSinkClearHUDMessagesEvent*));
}
}   // namespace ns_BSTArray_MoveItems_ClearHUDMessagesEvent

// @f4 0x140a44ee0  bscore/BSTArray.inl:1478
namespace ns_BSTArray_MoveItems_BSTValueRequestEvent_CanDisplayNextHUDMessage {
struct BSTEventSinkBSTValueRequestEventCanDisplayNextHUDMessage;  // BSTEventSink<BSTValueRequestEvent<CanDisplayNextHUDMessage>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<CanDisplayNextHUDMessage>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventCanDisplayNextHUDMessagePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkBSTValueRequestEventCanDisplayNextHUDMessagePtrArray::MoveItems(uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    BSTArrayBase::MoveItems(data, aiDestIndex, aiSrcIndex, aiCount, sizeof(BSTEventSinkBSTValueRequestEventCanDisplayNextHUDMessage*));
}
}   // namespace ns_BSTArray_MoveItems_BSTValueRequestEvent_CanDisplayNextHUDMessage

// @f4 0x140a44f10  bscore/BSTArray.inl:1478
namespace ns_BSTArray_MoveItems_BSTValueRequestEvent_HUDMessageDisplayDataEvent {
struct BSTEventSinkBSTValueRequestEventHUDMessageDisplayDataEvent;  // BSTEventSink<BSTValueRequestEvent<HUDMessageDisplayDataEvent>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<HUDMessageDisplayDataEvent>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventHUDMessageDisplayDataEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkBSTValueRequestEventHUDMessageDisplayDataEventPtrArray::MoveItems(uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    BSTArrayBase::MoveItems(data, aiDestIndex, aiSrcIndex, aiCount, sizeof(BSTEventSinkBSTValueRequestEventHUDMessageDisplayDataEvent*));
}
}   // namespace ns_BSTArray_MoveItems_BSTValueRequestEvent_HUDMessageDisplayDataEvent

// @f4 0x140a44f40  bscore/BSTArray.inl:1478
namespace ns_BSTArray_MoveItems_BSTValueRequestEvent_HUDQuestVaultBoySwfName {
struct BSTEventSinkBSTValueRequestEventHUDQuestVaultBoySwfName;  // BSTEventSink<BSTValueRequestEvent<HUDQuestVaultBoySwfName>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<HUDQuestVaultBoySwfName>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventHUDQuestVaultBoySwfNamePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkBSTValueRequestEventHUDQuestVaultBoySwfNamePtrArray::MoveItems(uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    BSTArrayBase::MoveItems(data, aiDestIndex, aiSrcIndex, aiCount, sizeof(BSTEventSinkBSTValueRequestEventHUDQuestVaultBoySwfName*));
}
}   // namespace ns_BSTArray_MoveItems_BSTValueRequestEvent_HUDQuestVaultBoySwfName

// @f4 0x140a44f70  bscore/BSTArray.inl:1478
namespace ns_BSTArray_MoveItems_BSTValueRequestEvent_HasHUDMessagesEvent {
struct BSTEventSinkBSTValueRequestEventHasHUDMessagesEvent;  // BSTEventSink<BSTValueRequestEvent<HasHUDMessagesEvent>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<HasHUDMessagesEvent>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventHasHUDMessagesEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkBSTValueRequestEventHasHUDMessagesEventPtrArray::MoveItems(uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    BSTArrayBase::MoveItems(data, aiDestIndex, aiSrcIndex, aiCount, sizeof(BSTEventSinkBSTValueRequestEventHasHUDMessagesEvent*));
}
}   // namespace ns_BSTArray_MoveItems_BSTValueRequestEvent_HasHUDMessagesEvent

// @f4 0x140a44fa0  bscore/BSTArray.inl:1478
namespace ns_BSTArray_MoveItems_BSTValueRequestEvent_ShowingFeaturedItemVaultBoyEvent {
struct BSTEventSinkBSTValueRequestEventShowingFeaturedItemVaultBoyEvent;  // BSTEventSink<BSTValueRequestEvent<ShowingFeaturedItemVaultBoyEvent>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<ShowingFeaturedItemVaultBoyEvent>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventShowingFeaturedItemVaultBoyEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkBSTValueRequestEventShowingFeaturedItemVaultBoyEventPtrArray::MoveItems(uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    BSTArrayBase::MoveItems(data, aiDestIndex, aiSrcIndex, aiCount, sizeof(BSTEventSinkBSTValueRequestEventShowingFeaturedItemVaultBoyEvent*));
}
}   // namespace ns_BSTArray_MoveItems_BSTValueRequestEvent_ShowingFeaturedItemVaultBoyEvent

// @f4 0x140a44fd0  bscore/BSTArray.inl:1478
namespace ns_BSTArray_MoveItems_BSTEventSink_CanDisplayNextHUDMessage {
struct BSTEventSinkCanDisplayNextHUDMessage;  // BSTEventSink<CanDisplayNextHUDMessage>

// BSTArray<BSTEventSink<CanDisplayNextHUDMessage>*, BSTArrayHeapAllocator>
struct BSTEventSinkCanDisplayNextHUDMessagePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkCanDisplayNextHUDMessagePtrArray::MoveItems(uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    BSTArrayBase::MoveItems(data, aiDestIndex, aiSrcIndex, aiCount, sizeof(BSTEventSinkCanDisplayNextHUDMessage*));
}
}   // namespace ns_BSTArray_MoveItems_BSTEventSink_CanDisplayNextHUDMessage

// @f4 0x140a45000  bscore/BSTArray.inl:1478
namespace ns_BSTArray_MoveItems_BSTEventSink_HUDMessageDisplayDataEvent {
struct BSTEventSinkHUDMessageDisplayDataEvent;  // BSTEventSink<HUDMessageDisplayDataEvent>

// BSTArray<BSTEventSink<HUDMessageDisplayDataEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkHUDMessageDisplayDataEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkHUDMessageDisplayDataEventPtrArray::MoveItems(uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    BSTArrayBase::MoveItems(data, aiDestIndex, aiSrcIndex, aiCount, sizeof(BSTEventSinkHUDMessageDisplayDataEvent*));
}
}   // namespace ns_BSTArray_MoveItems_BSTEventSink_HUDMessageDisplayDataEvent

// @f4 0x140a45030  bscore/BSTArray.inl:1478
namespace ns_BSTArray_MoveItems_BSTEventSink_HUDQuestVaultBoySwfName {
struct BSTEventSinkHUDQuestVaultBoySwfName;  // BSTEventSink<HUDQuestVaultBoySwfName>

// BSTArray<BSTEventSink<HUDQuestVaultBoySwfName>*, BSTArrayHeapAllocator>
struct BSTEventSinkHUDQuestVaultBoySwfNamePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkHUDQuestVaultBoySwfNamePtrArray::MoveItems(uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    BSTArrayBase::MoveItems(data, aiDestIndex, aiSrcIndex, aiCount, sizeof(BSTEventSinkHUDQuestVaultBoySwfName*));
}
}   // namespace ns_BSTArray_MoveItems_BSTEventSink_HUDQuestVaultBoySwfName

// @f4 0x140a45060  bscore/BSTArray.inl:1478
namespace ns_BSTArray_MoveItems_BSTEventSink_HasHUDMessagesEvent {
struct BSTEventSinkHasHUDMessagesEvent;  // BSTEventSink<HasHUDMessagesEvent>

// BSTArray<BSTEventSink<HasHUDMessagesEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkHasHUDMessagesEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkHasHUDMessagesEventPtrArray::MoveItems(uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    BSTArrayBase::MoveItems(data, aiDestIndex, aiSrcIndex, aiCount, sizeof(BSTEventSinkHasHUDMessagesEvent*));
}
}   // namespace ns_BSTArray_MoveItems_BSTEventSink_HasHUDMessagesEvent

// @f4 0x140a45090  bscore/BSTArray.inl:1478
namespace ns_BSTArray_MoveItems_BSTEventSink_ShowingFeaturedItemVaultBoyEvent {
struct BSTEventSinkShowingFeaturedItemVaultBoyEvent;  // BSTEventSink<ShowingFeaturedItemVaultBoyEvent>

// BSTArray<BSTEventSink<ShowingFeaturedItemVaultBoyEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkShowingFeaturedItemVaultBoyEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkShowingFeaturedItemVaultBoyEventPtrArray::MoveItems(uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    BSTArrayBase::MoveItems(data, aiDestIndex, aiSrcIndex, aiCount, sizeof(BSTEventSinkShowingFeaturedItemVaultBoyEvent*));
}
}   // namespace ns_BSTArray_MoveItems_BSTEventSink_ShowingFeaturedItemVaultBoyEvent

// @f4 0x140a450c0  bscore/bstevent.h:207
namespace ns_BSTEventSource_BSTValueRequestEvent_HUDMessageDisplayDataEvent_Notify {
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

    void BSTEventSource_BSTValueRequestEvent_HUDMessageDisplayDataEvent_Notify(const UnknownEvent* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown::BSTEventSource_BSTValueRequestEvent_HUDMessageDisplayDataEvent_Notify(const UnknownEvent* arEvent)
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
}   // namespace ns_BSTEventSource_BSTValueRequestEvent_HUDMessageDisplayDataEvent_Notify

// @f4 0x140a453c0  bscore/bstevent.h:207
namespace ns_BSTEventSource_BSTValueRequestEvent_HUDQuestVaultBoySwfName_Notify {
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

    void BSTEventSource_BSTValueRequestEvent_HUDQuestVaultBoySwfName_Notify(const UnknownEvent* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown::BSTEventSource_BSTValueRequestEvent_HUDQuestVaultBoySwfName_Notify(const UnknownEvent* arEvent)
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
}   // namespace ns_BSTEventSource_BSTValueRequestEvent_HUDQuestVaultBoySwfName_Notify

// @f4 0x140a456c0  bscore/bstevent.h:207
namespace ns_BSTEventSource_Notify_ShowingFeaturedItemVaultBoyEvent {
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

    void BSTEventSource_Notify_ShowingFeaturedItemVaultBoyEvent(const UnknownEvent* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown::BSTEventSource_Notify_ShowingFeaturedItemVaultBoyEvent(const UnknownEvent* arEvent)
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
}   // namespace ns_BSTEventSource_Notify_ShowingFeaturedItemVaultBoyEvent

// @f4 0x140a459c0  bscore/bstevent.h:207
namespace ns_BSTEventSource_CanDisplayNextHUDMessage_Notify {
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

    void BSTEventSource_CanDisplayNextHUDMessage_Notify(const UnknownEvent* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown::BSTEventSource_CanDisplayNextHUDMessage_Notify(const UnknownEvent* arEvent)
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
}   // namespace ns_BSTEventSource_CanDisplayNextHUDMessage_Notify

// @f4 0x140a45cc0  bscore/bstevent.h:207
namespace ns_BSTEventSource_HasHUDMessagesEvent_Notify {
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

    void BSTEventSource_HasHUDMessagesEvent_Notify(const UnknownEvent* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown::BSTEventSource_HasHUDMessagesEvent_Notify(const UnknownEvent* arEvent)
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
}   // namespace ns_BSTEventSource_HasHUDMessagesEvent_Notify

// @f4 0x140a46000  bscore/BSTValueEvent.h:294
namespace ns_BSTValueEventSink_HUDMessageDisplayDataEvent_OnEventReceived {
extern "C" void BSSpinLock_Lock(BSSpinLock* self, uint32_t a);
extern "C" void BSTOptional_ShowHUDMessageEvent_SetValue(void* self, void* other);
extern "C" void BSFixedString_dtor(void* self);

struct Lock {
    uint32_t owningThread;
    volatile long lockCount;
};

struct Cls {
    uint8_t unk00[8];
    uint8_t unk08[0x10];
    uint8_t unk18;
    uint8_t unk19[0xf];
    uint8_t unk28;
    uint8_t unk29[7];
    Lock lock30;
};

extern "C" void BSTValueEventSink_HUDMessageDisplayDataEvent_OnEventReceived(Cls* self, Cls* arRHS)
{
    Lock* lock = &self->lock30;
    BSSpinLock_Lock(reinterpret_cast<BSSpinLock*>(lock), 0);
    uint8_t* dst = self->unk08;
    if (arRHS != reinterpret_cast<Cls*>(dst)) {
        if (arRHS->unk18 != 0) {
            BSTOptional_ShowHUDMessageEvent_SetValue(dst, arRHS);
        } else if (dst[0x18] != 0) {
            BSFixedString_dtor(dst + 8);
            BSFixedString_dtor(dst);
            dst[0x18] = 0;
        }
    }
    self->unk28 = 1;
    if (lock != nullptr) {
        long count = lock->lockCount;
        long next = count - 1;
        if (next == 0) {
            lock->owningThread = static_cast<uint32_t>(next);
            _mm_mfence();
            _InterlockedCompareExchange(&lock->lockCount, next, count);
        } else {
            _InterlockedDecrement(&lock->lockCount);
        }
    }
}
}   // namespace ns_BSTValueEventSink_HUDMessageDisplayDataEvent_OnEventReceived

// @f4 0x140a460a0  bscore/BSTValueEvent.h:294
namespace ns_BSTValueEventSink_HUDQuestVaultBoySwfName_OnEventReceived {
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

// src: reasoned name. An optional BSFixedString value: the string and whether there is one.
struct OptionalOneString {
    void* string;   // 00 (a BSFixedString)
    bool present;   // 08
    char pad09[7];  // 09
};

// src: reasoned name. A value-event sink holding one optional string, seen as its fields.
struct OneStringSinkFields {
    void* vtable;             // 00
    OptionalOneString value;  // 08
    bool changed;             // 18
    char pad19[7];            // 19
    BSSpinLock lock;          // 20
};

void BSFixedString_operator_assign(void* string, const void* other) throw();  // the string's assignment
void BSFixedString_ctor_2(void* string, const void* other) throw();  // the string's copy constructor
void BSFixedString_dtor(void* string) throw();                     // the string's destructor

// src: reasoned name (one instance of the BSTValueEventSink<Event> template; which event is not recorded where it
// can be read). Under the lock, takes the value sent (or forgets the held one when the event has none) and marks
// it changed.
void BSTValueEventSink_HUDQuestVaultBoySwfName_OnEventReceived(OneStringSinkFields* sink, const OptionalOneString* arRHS)
{
    BSAutoSpinLock locker(&sink->lock);
    OptionalOneString* held = &sink->value;
    if (arRHS != held) {
        if (arRHS->present) {
            if (held->present) {
                BSFixedString_operator_assign(held, arRHS);
            } else {
                BSFixedString_ctor_2(held, arRHS);
                held->present = true;
            }
        } else if (held->present) {
            BSFixedString_dtor(held);
            held->present = false;
        }
    }
    sink->changed = true;
}
}   // namespace ns_BSTValueEventSink_HUDQuestVaultBoySwfName_OnEventReceived

// @f4 0x140a46140  bscore/BSTValueEvent.h:294
namespace ns_BSTValueEventSink_ShowingFeaturedItemVaultBoyEvent_OnEventReceived {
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

// src: RTTI (ShowingFeaturedItemVaultBoyEvent): the event; its value is one byte.
class ShowingFeaturedItemVaultBoyEvent {
public:
    uint8_t value;
};

// src: reasoned name (BSTValueEventSink<ShowingFeaturedItemVaultBoyEvent>, called from its ProcessEvent at 0x140a46200). Stores the value
// sent and marks it changed, under the sink's lock.
void BSTValueEventSink_ShowingFeaturedItemVaultBoyEvent_OnEventReceived(ValueEventSinkFields<ShowingFeaturedItemVaultBoyEvent>* sink, const OptionalEventValue<ShowingFeaturedItemVaultBoyEvent>* arRHS)
{
    BSAutoSpinLock locker(&sink->lock);
    sink->value = *arRHS;
    sink->changed = true;
}
}   // namespace ns_BSTValueEventSink_ShowingFeaturedItemVaultBoyEvent_OnEventReceived

// @f4 0x140a461e0  bscore/BSTValueEvent.h:210
namespace ns_BSTValueEventSink_HUDMessageDisplayDataEvent_ProcessEvent {
void BSTValueEventSink_HUDMessageDisplayDataEvent_OnEventReceived();

int BSTValueEventSink_HUDMessageDisplayDataEvent_ProcessEvent()
{
    BSTValueEventSink_HUDMessageDisplayDataEvent_OnEventReceived();
    return Continue;
}
}   // namespace ns_BSTValueEventSink_HUDMessageDisplayDataEvent_ProcessEvent

// @f4 0x140a461f0  bscore/BSTValueEvent.h:210
namespace ns_BSTValueEventSink_HUDQuestVaultBoySwfName_ProcessEvent {
void BSTValueEventSink_HUDQuestVaultBoySwfName_OnEventReceived();

int BSTValueEventSink_HUDQuestVaultBoySwfName_ProcessEvent()
{
    BSTValueEventSink_HUDQuestVaultBoySwfName_OnEventReceived();
    return Continue;
}
}   // namespace ns_BSTValueEventSink_HUDQuestVaultBoySwfName_ProcessEvent

// @f4 0x140a46200  bscore/BSTValueEvent.h:210
namespace ns_BSTValueEventSink_ShowingFeaturedItemVaultBoyEvent_ProcessEvent {
void BSTValueEventSink_ShowingFeaturedItemVaultBoyEvent_OnEventReceived();

int BSTValueEventSink_ShowingFeaturedItemVaultBoyEvent_ProcessEvent()
{
    BSTValueEventSink_ShowingFeaturedItemVaultBoyEvent_OnEventReceived();
    return Continue;
}
}   // namespace ns_BSTValueEventSink_ShowingFeaturedItemVaultBoyEvent_ProcessEvent

// @f4 0x140a46210  bscore/BSTValueEvent.h:437
namespace ns_BSTValueEventSource_CanDisplayNextHUDMessage_ProcessEvent {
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

// src: RTTI (slot 1 of BSTValueEventSource<CanDisplayNextHUDMessage>'s vtable, its ProcessEvent for value requests, written out as a
// free function). Under the lock, sends the current value (or "none") straight to the sink that asked; returns
// 0 (continue).
uint32_t BSTValueEventSource_CanDisplayNextHUDMessage_ProcessEvent(BSTValueEventSource<CanDisplayNextHUDMessage>* source, const BSTValueRequestEvent<CanDisplayNextHUDMessage>* arEvent)
{
    BSAutoSpinLock locker(&source->lock);
    ValueEventReceiver<CanDisplayNextHUDMessage>* requester = static_cast<ValueEventReceiver<CanDisplayNextHUDMessage>*>(arEvent->requester);
    if (source->value.present) {
        ValueEventReceiver<CanDisplayNextHUDMessage>::Send(requester, BSTValueEvent<CanDisplayNextHUDMessage>(source->value.value), 0);
    } else {
        ValueEventReceiver<CanDisplayNextHUDMessage>::Send(requester, BSTValueEvent<CanDisplayNextHUDMessage>(), 0);
    }
    return Continue;
}
}   // namespace ns_BSTValueEventSource_CanDisplayNextHUDMessage_ProcessEvent

// @f4 0x140a462b0  bscore/BSTValueEvent.h:437
namespace ns_BSTValueEventSource_HasHUDMessagesEvent_ProcessEvent {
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

// src: RTTI (slot 1 of BSTValueEventSource<HasHUDMessagesEvent>'s vtable, its ProcessEvent for value requests, written out as a
// free function). Under the lock, sends the current value (or "none") straight to the sink that asked; returns
// 0 (continue).
uint32_t BSTValueEventSource_HasHUDMessagesEvent_ProcessEvent(BSTValueEventSource<HasHUDMessagesEvent>* source, const BSTValueRequestEvent<HasHUDMessagesEvent>* arEvent)
{
    BSAutoSpinLock locker(&source->lock);
    ValueEventReceiver<HasHUDMessagesEvent>* requester = static_cast<ValueEventReceiver<HasHUDMessagesEvent>*>(arEvent->requester);
    if (source->value.present) {
        ValueEventReceiver<HasHUDMessagesEvent>::Send(requester, BSTValueEvent<HasHUDMessagesEvent>(source->value.value), 0);
    } else {
        ValueEventReceiver<HasHUDMessagesEvent>::Send(requester, BSTValueEvent<HasHUDMessagesEvent>(), 0);
    }
    return Continue;
}
}   // namespace ns_BSTValueEventSource_HasHUDMessagesEvent_ProcessEvent

// @f4 0x140a46350  bscore/BSTGlobalEvent.h:123
namespace ns_BSTGlobalEvent_EventSource_ClearHUDMessagesEvent_ProcessEvent {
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

struct ClearHUDMessagesEvent;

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

extern BSTGlobalEvent::EventSource<ClearHUDMessagesEvent >* BSTSingletonSDMBase_pinstanceS_ClearHUDMessagesEvent;  // the singleton, in a static buffer

// src: modding community (Buffout 4 PDB)
template <>
BSEventNotifyControl BSTGlobalEvent::EventSource<ClearHUDMessagesEvent >::ProcessEvent(KillSDMEvent& arEvent,
                                                                     BSTEventSource<KillSDMEvent>* apEventSource)
{
    apEventSource->UnregisterSink(this);
    if (BSTSingletonSDMBase_pinstanceS_ClearHUDMessagesEvent) {
        BSTSingletonSDMBase_pinstanceS_ClearHUDMessagesEvent->~EventSource();
        BSTSingletonSDMBase_pinstanceS_ClearHUDMessagesEvent = nullptr;
    }
    return BSEventNotifyControl_Continue;
}
}   // namespace ns_BSTGlobalEvent_EventSource_ClearHUDMessagesEvent_ProcessEvent

// @f4 0x140a46390  bscore/BSTGlobalEvent.h:123
namespace ns_BSTGlobalEvent_EventSource_ProcessEvent_CanDisplayNextHUDMessage {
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
class CanDisplayNextHUDMessage;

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

extern BSTGlobalEvent::EventSource<BSTValueRequestEvent<CanDisplayNextHUDMessage > >* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_CanDisplayNextHUDMessage;  // the singleton, in a static buffer

// src: modding community (Buffout 4 PDB)
template <>
BSEventNotifyControl BSTGlobalEvent::EventSource<BSTValueRequestEvent<CanDisplayNextHUDMessage > >::ProcessEvent(KillSDMEvent& arEvent,
                                                                     BSTEventSource<KillSDMEvent>* apEventSource)
{
    apEventSource->UnregisterSink(this);
    if (BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_CanDisplayNextHUDMessage) {
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_CanDisplayNextHUDMessage->~EventSource();
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_CanDisplayNextHUDMessage = nullptr;
    }
    return BSEventNotifyControl_Continue;
}
}   // namespace ns_BSTGlobalEvent_EventSource_ProcessEvent_CanDisplayNextHUDMessage

// @f4 0x140a463d0  bscore/BSTGlobalEvent.h:123
namespace ns_BSTGlobalEvent_EventSource_ProcessEvent_HUDMessageDisplayDataEvent {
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
class HUDMessageDisplayDataEvent;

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

extern BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDMessageDisplayDataEvent > >* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HUDMessageDisplayDataEvent;  // the singleton, in a static buffer

// src: modding community (Buffout 4 PDB)
template <>
BSEventNotifyControl BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDMessageDisplayDataEvent > >::ProcessEvent(KillSDMEvent& arEvent,
                                                                     BSTEventSource<KillSDMEvent>* apEventSource)
{
    apEventSource->UnregisterSink(this);
    if (BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HUDMessageDisplayDataEvent) {
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HUDMessageDisplayDataEvent->~EventSource();
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HUDMessageDisplayDataEvent = nullptr;
    }
    return BSEventNotifyControl_Continue;
}
}   // namespace ns_BSTGlobalEvent_EventSource_ProcessEvent_HUDMessageDisplayDataEvent

// @f4 0x140a46410  bscore/BSTGlobalEvent.h:123
namespace ns_BSTGlobalEvent_EventSource_ProcessEvent_HUDQuestVaultBoySwfName {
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
class HUDQuestVaultBoySwfName;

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

extern BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDQuestVaultBoySwfName > >* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HUDQuestVaultBoySwfName;  // the singleton, in a static buffer

// src: modding community (Buffout 4 PDB)
template <>
BSEventNotifyControl BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDQuestVaultBoySwfName > >::ProcessEvent(KillSDMEvent& arEvent,
                                                                     BSTEventSource<KillSDMEvent>* apEventSource)
{
    apEventSource->UnregisterSink(this);
    if (BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HUDQuestVaultBoySwfName) {
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HUDQuestVaultBoySwfName->~EventSource();
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HUDQuestVaultBoySwfName = nullptr;
    }
    return BSEventNotifyControl_Continue;
}
}   // namespace ns_BSTGlobalEvent_EventSource_ProcessEvent_HUDQuestVaultBoySwfName

// @f4 0x140a46450  bscore/BSTGlobalEvent.h:123
namespace ns_BSTGlobalEvent_EventSource_ProcessEvent_HasHUDMessagesEvent {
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
class HasHUDMessagesEvent;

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

extern BSTGlobalEvent::EventSource<BSTValueRequestEvent<HasHUDMessagesEvent > >* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HasHUDMessagesEvent;  // the singleton, in a static buffer

// src: modding community (Buffout 4 PDB)
template <>
BSEventNotifyControl BSTGlobalEvent::EventSource<BSTValueRequestEvent<HasHUDMessagesEvent > >::ProcessEvent(KillSDMEvent& arEvent,
                                                                     BSTEventSource<KillSDMEvent>* apEventSource)
{
    apEventSource->UnregisterSink(this);
    if (BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HasHUDMessagesEvent) {
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HasHUDMessagesEvent->~EventSource();
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HasHUDMessagesEvent = nullptr;
    }
    return BSEventNotifyControl_Continue;
}
}   // namespace ns_BSTGlobalEvent_EventSource_ProcessEvent_HasHUDMessagesEvent

// @f4 0x140a46490  bscore/BSTGlobalEvent.h:123
namespace ns_BSTGlobalEvent_EventSource_ProcessEvent_ShowingFeaturedItemVaultBoyEvent {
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
class ShowingFeaturedItemVaultBoyEvent;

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

extern BSTGlobalEvent::EventSource<BSTValueRequestEvent<ShowingFeaturedItemVaultBoyEvent > >* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ShowingFeaturedItemVaultBoyEvent;  // the singleton, in a static buffer

// src: modding community (Buffout 4 PDB)
template <>
BSEventNotifyControl BSTGlobalEvent::EventSource<BSTValueRequestEvent<ShowingFeaturedItemVaultBoyEvent > >::ProcessEvent(KillSDMEvent& arEvent,
                                                                     BSTEventSource<KillSDMEvent>* apEventSource)
{
    apEventSource->UnregisterSink(this);
    if (BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ShowingFeaturedItemVaultBoyEvent) {
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ShowingFeaturedItemVaultBoyEvent->~EventSource();
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ShowingFeaturedItemVaultBoyEvent = nullptr;
    }
    return BSEventNotifyControl_Continue;
}
}   // namespace ns_BSTGlobalEvent_EventSource_ProcessEvent_ShowingFeaturedItemVaultBoyEvent

// @f4 0x140a464d0  bscore/BSTGlobalEvent.h:123
namespace ns_BSTGlobalEvent_EventSource_CanDisplayNextHUDMessage_ProcessEvent {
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

class CanDisplayNextHUDMessage;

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

extern BSTGlobalEvent::EventSource<CanDisplayNextHUDMessage >* BSTSingletonSDMBase_pinstanceS_EventSource_CanDisplayNextHUDMessage;  // the singleton, in a static buffer

// src: modding community (Buffout 4 PDB)
template <>
BSEventNotifyControl BSTGlobalEvent::EventSource<CanDisplayNextHUDMessage >::ProcessEvent(KillSDMEvent& arEvent,
                                                                     BSTEventSource<KillSDMEvent>* apEventSource)
{
    apEventSource->UnregisterSink(this);
    if (BSTSingletonSDMBase_pinstanceS_EventSource_CanDisplayNextHUDMessage) {
        BSTSingletonSDMBase_pinstanceS_EventSource_CanDisplayNextHUDMessage->~EventSource();
        BSTSingletonSDMBase_pinstanceS_EventSource_CanDisplayNextHUDMessage = nullptr;
    }
    return BSEventNotifyControl_Continue;
}
}   // namespace ns_BSTGlobalEvent_EventSource_CanDisplayNextHUDMessage_ProcessEvent

// @f4 0x140a46510  bscore/BSTGlobalEvent.h:123
namespace ns_BSTGlobalEvent_EventSource_HUDMessageDisplayDataEvent_ProcessEvent {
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

class HUDMessageDisplayDataEvent;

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

extern BSTGlobalEvent::EventSource<HUDMessageDisplayDataEvent >* BSTSingletonSDMBase_pinstanceS_EventSource_HUDMessageDisplayDataEvent;  // the singleton, in a static buffer

// src: modding community (Buffout 4 PDB)
template <>
BSEventNotifyControl BSTGlobalEvent::EventSource<HUDMessageDisplayDataEvent >::ProcessEvent(KillSDMEvent& arEvent,
                                                                     BSTEventSource<KillSDMEvent>* apEventSource)
{
    apEventSource->UnregisterSink(this);
    if (BSTSingletonSDMBase_pinstanceS_EventSource_HUDMessageDisplayDataEvent) {
        BSTSingletonSDMBase_pinstanceS_EventSource_HUDMessageDisplayDataEvent->~EventSource();
        BSTSingletonSDMBase_pinstanceS_EventSource_HUDMessageDisplayDataEvent = nullptr;
    }
    return BSEventNotifyControl_Continue;
}
}   // namespace ns_BSTGlobalEvent_EventSource_HUDMessageDisplayDataEvent_ProcessEvent

// @f4 0x140a46550  bscore/BSTGlobalEvent.h:123
namespace ns_BSTGlobalEvent_EventSource_HUDQuestVaultBoySwfName_ProcessEvent {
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

class HUDQuestVaultBoySwfName;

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

extern BSTGlobalEvent::EventSource<HUDQuestVaultBoySwfName >* BSTSingletonSDMBase_pinstanceS_EventSource_HUDQuestVaultBoySwfName;  // the singleton, in a static buffer

// src: modding community (Buffout 4 PDB)
template <>
BSEventNotifyControl BSTGlobalEvent::EventSource<HUDQuestVaultBoySwfName >::ProcessEvent(KillSDMEvent& arEvent,
                                                                     BSTEventSource<KillSDMEvent>* apEventSource)
{
    apEventSource->UnregisterSink(this);
    if (BSTSingletonSDMBase_pinstanceS_EventSource_HUDQuestVaultBoySwfName) {
        BSTSingletonSDMBase_pinstanceS_EventSource_HUDQuestVaultBoySwfName->~EventSource();
        BSTSingletonSDMBase_pinstanceS_EventSource_HUDQuestVaultBoySwfName = nullptr;
    }
    return BSEventNotifyControl_Continue;
}
}   // namespace ns_BSTGlobalEvent_EventSource_HUDQuestVaultBoySwfName_ProcessEvent

// @f4 0x140a46590  bscore/BSTGlobalEvent.h:123
namespace ns_BSTGlobalEvent_EventSource_HasHUDMessagesEvent_ProcessEvent {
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

extern BSTGlobalEvent::EventSource<HasHUDMessagesEvent >* BSTSingletonSDMBase_pinstanceS_EventSource_HasHUDMessagesEvent;  // the singleton, in a static buffer

// src: modding community (Buffout 4 PDB)
template <>
BSEventNotifyControl BSTGlobalEvent::EventSource<HasHUDMessagesEvent >::ProcessEvent(KillSDMEvent& arEvent,
                                                                     BSTEventSource<KillSDMEvent>* apEventSource)
{
    apEventSource->UnregisterSink(this);
    if (BSTSingletonSDMBase_pinstanceS_EventSource_HasHUDMessagesEvent) {
        BSTSingletonSDMBase_pinstanceS_EventSource_HasHUDMessagesEvent->~EventSource();
        BSTSingletonSDMBase_pinstanceS_EventSource_HasHUDMessagesEvent = nullptr;
    }
    return BSEventNotifyControl_Continue;
}
}   // namespace ns_BSTGlobalEvent_EventSource_HasHUDMessagesEvent_ProcessEvent

// @f4 0x140a465d0  bscore/BSTGlobalEvent.h:123
namespace ns_BSTGlobalEvent_EventSource_ShowingFeaturedItemVaultBoyEvent_ProcessEvent {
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

class ShowingFeaturedItemVaultBoyEvent;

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

extern BSTGlobalEvent::EventSource<ShowingFeaturedItemVaultBoyEvent >* BSTSingletonSDMBase_pinstanceS_EventSource_ShowingFeaturedItemVaultBoyEvent;  // the singleton, in a static buffer

// src: modding community (Buffout 4 PDB)
template <>
BSEventNotifyControl BSTGlobalEvent::EventSource<ShowingFeaturedItemVaultBoyEvent >::ProcessEvent(KillSDMEvent& arEvent,
                                                                     BSTEventSource<KillSDMEvent>* apEventSource)
{
    apEventSource->UnregisterSink(this);
    if (BSTSingletonSDMBase_pinstanceS_EventSource_ShowingFeaturedItemVaultBoyEvent) {
        BSTSingletonSDMBase_pinstanceS_EventSource_ShowingFeaturedItemVaultBoyEvent->~EventSource();
        BSTSingletonSDMBase_pinstanceS_EventSource_ShowingFeaturedItemVaultBoyEvent = nullptr;
    }
    return BSEventNotifyControl_Continue;
}
}   // namespace ns_BSTGlobalEvent_EventSource_ShowingFeaturedItemVaultBoyEvent_ProcessEvent

// @f4 0x140a46a80  bscore/bstevent.h:131
namespace ns_BSTEventSource_ClearHUDMessagesEvent_RegisterSink {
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
void BSTEventSource_ClearHUDMessagesEvent_RegisterSink(EventSinkLists* source, void* pSink)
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
}   // namespace ns_BSTEventSource_ClearHUDMessagesEvent_RegisterSink

// @f4 0x140a46c30  bscore/bstevent.h:131
namespace ns_BSTEventSource_RegisterSink_CanDisplayNextHUDMessage {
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
void BSTEventSource_RegisterSink_CanDisplayNextHUDMessage(EventSinkLists* source, void* pSink)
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
}   // namespace ns_BSTEventSource_RegisterSink_CanDisplayNextHUDMessage

// @f4 0x140a46de0  bscore/bstevent.h:131
namespace ns_BSTEventSource_BSTValueRequestEvent_HasHUDMessagesEvent_RegisterSink {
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
void BSTEventSource_BSTValueRequestEvent_HasHUDMessagesEvent_RegisterSink(EventSinkLists* source, void* pSink)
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
}   // namespace ns_BSTEventSource_BSTValueRequestEvent_HasHUDMessagesEvent_RegisterSink

// @f4 0x140a46f90  bscore/bstevent.h:131
namespace ns_BSTEventSource_HUDMessageDisplayDataEvent_RegisterSink {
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
void BSTEventSource_HUDMessageDisplayDataEvent_RegisterSink(EventSinkLists* source, void* pSink)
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
}   // namespace ns_BSTEventSource_HUDMessageDisplayDataEvent_RegisterSink

// @f4 0x140a47140  bscore/bstevent.h:131
namespace ns_BSTEventSource_HUDQuestVaultBoySwfName_RegisterSink {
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
void BSTEventSource_HUDQuestVaultBoySwfName_RegisterSink(EventSinkLists* source, void* pSink)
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
}   // namespace ns_BSTEventSource_HUDQuestVaultBoySwfName_RegisterSink

// @f4 0x140a472f0  bscore/bstevent.h:131
namespace ns_BSTEventSource_ShowingFeaturedItemVaultBoyEvent_RegisterSink {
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
void BSTEventSource_ShowingFeaturedItemVaultBoyEvent_RegisterSink(EventSinkLists* source, void* pSink)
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
}   // namespace ns_BSTEventSource_ShowingFeaturedItemVaultBoyEvent_RegisterSink

// @f4 0x140a474a0  bscore/BSTArray.inl:1146
namespace ns_BSTArray_RemoveFast_ClearHUDMessagesEvent {
void BSTArray_RemoveFast_ClearHUDMessagesEvent(void* storage, uint32_t aiIndex, uint32_t aiHowMany)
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
}   // namespace ns_BSTArray_RemoveFast_ClearHUDMessagesEvent

// @f4 0x140a47500  bscore/BSTArray.inl:1146
namespace ns_BSTArray_RemoveFast_BSTValueRequestEvent_CanDisplayNextHUDMessage {
void BSTArray_RemoveFast_BSTValueRequestEvent_CanDisplayNextHUDMessage(void* storage, uint32_t aiIndex, uint32_t aiHowMany)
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
}   // namespace ns_BSTArray_RemoveFast_BSTValueRequestEvent_CanDisplayNextHUDMessage

// @f4 0x140a47560  bscore/BSTArray.inl:1146
void BSTArray_RemoveFast_BSTValueRequestEvent_HUDMessageDisplayDataEvent(void* storage, uint32_t first, uint32_t count)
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

// @f4 0x140a475c0  bscore/BSTArray.inl:1146
void BSTArray_RemoveFast_BSTValueRequestEvent_HUDQuestVaultBoySwfName(void* storage, uint32_t first, uint32_t count)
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

// @f4 0x140a47620  bscore/BSTArray.inl:1146
namespace ns_BSTArray_RemoveFast_BSTValueRequestEvent_HasHUDMessagesEvent {
void BSTArray_RemoveFast_BSTValueRequestEvent_HasHUDMessagesEvent(void* storage, uint32_t aiIndex, uint32_t aiHowMany)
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
}   // namespace ns_BSTArray_RemoveFast_BSTValueRequestEvent_HasHUDMessagesEvent

// @f4 0x140a47680  bscore/BSTArray.inl:1146
void BSTArray_RemoveFast_BSTValueRequestEvent_ShowingFeaturedItemVaultBoyEvent(void* storage, uint32_t first, uint32_t count)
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

// @f4 0x140a476e0  bscore/BSTArray.inl:1146
void BSTArray_RemoveFast_BSTEventSink_CanDisplayNextHUDMessage(void* storage, uint32_t first, uint32_t count)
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

// @f4 0x140a47740  bscore/BSTArray.inl:1146
namespace ns_BSTArray_RemoveFast_BSTEventSink_HUDMessageDisplayDataEvent {
void BSTArray_RemoveFast_BSTEventSink_HUDMessageDisplayDataEvent(void* storage, uint32_t aiIndex, uint32_t aiHowMany)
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
}   // namespace ns_BSTArray_RemoveFast_BSTEventSink_HUDMessageDisplayDataEvent

// @f4 0x140a477a0  bscore/BSTArray.inl:1146
namespace ns_BSTArray_RemoveFast_BSTEventSink_HUDQuestVaultBoySwfName {
void BSTArray_RemoveFast_BSTEventSink_HUDQuestVaultBoySwfName(void* storage, uint32_t aiIndex, uint32_t aiHowMany)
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
}   // namespace ns_BSTArray_RemoveFast_BSTEventSink_HUDQuestVaultBoySwfName

// @f4 0x140a47800  bscore/BSTArray.inl:1146
void BSTArray_RemoveFast_BSTEventSink_HasHUDMessagesEvent(void* storage, uint32_t first, uint32_t count)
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

// @f4 0x140a47860  bscore/BSTArray.inl:1146
namespace ns_BSTArray_RemoveFast_BSTEventSink_ShowingFeaturedItemVaultBoyEvent {
void BSTArray_RemoveFast_BSTEventSink_ShowingFeaturedItemVaultBoyEvent(void* storage, uint32_t aiIndex, uint32_t aiHowMany)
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
}   // namespace ns_BSTArray_RemoveFast_BSTEventSink_ShowingFeaturedItemVaultBoyEvent

// @f4 0x140a478c0  bscore/BSTOptional.h:242
namespace ns_BSTOptional_ShowHUDMessageEvent_SetValue {

void BSFixedString_ctor_2(BSFixedString* string, const BSFixedString* other);  // BSFixedString's copy constructor
void BSFixedString_operator_assign(BSFixedString* string, const BSFixedString* other);  // BSFixedString's assignment


// Constructs the value in place from the other one, member by member.
inline void ConstructCopy(ShowHUDMessageEvent* self, const ShowHUDMessageEvent* other)
{
    BSFixedString_ctor_2(&self->MessageText, &other->MessageText);
    BSFixedString_ctor_2(&self->SoundName, &other->SoundName);
    self->CanBeThrottled = other->CanBeThrottled;
    self->IsWarningMessage = other->IsWarningMessage;
    self->IsRadioMessage = other->IsRadioMessage;
}

// src: reasoned name. An optional value with its flag at +0x18.
struct Optional_SetValue_s0_s8_110_111_112 {
    ShowHUDMessageEvent value;  // 00
    bool present;  // 18
};

// src: reasoned name (one instance of an optional template, written out). Assigns the value member by member when
// one is held; otherwise constructs it member by member and marks it held.
void BSTOptional_ShowHUDMessageEvent_SetValue(Optional_SetValue_s0_s8_110_111_112* optional, const ShowHUDMessageEvent* arValue)
{
    if (optional->present) {
        BSFixedString_operator_assign(&optional->value.MessageText, &arValue->MessageText);
        BSFixedString_operator_assign(&optional->value.SoundName, &arValue->SoundName);
        optional->value.CanBeThrottled = arValue->CanBeThrottled;
        optional->value.IsWarningMessage = arValue->IsWarningMessage;
        optional->value.IsRadioMessage = arValue->IsRadioMessage;
    } else {
        ConstructCopy(&optional->value, arValue);
        optional->present = true;
    }
}
}   // namespace ns_BSTOptional_ShowHUDMessageEvent_SetValue

// @f4 0x140a47940  bscore/BSTOptional.h:242
namespace ns_BSTOptional_BSFixedString_SetValue_HUDMessages {
// src: reasoned name. An optional value with its flag at +0x8.
struct OptionalAssignedF8 {
    char value[0x8];  // 00
    bool present;       // 8
};

void BSFixedString_operator_assign(OptionalAssignedF8* optional, const void* value);  // assigns over the held value
void BSFixedString_ctor_2(OptionalAssignedF8* optional, const void* value);  // constructs the value in place

// src: reasoned name (one instance of an optional assignment template). Assigns over the held value, or
// constructs it and marks it held when the optional is empty.
void BSTOptional_BSFixedString_SetValue_HUDMessages(OptionalAssignedF8* optional, const void* arValue)
{
    if (optional->present) {
        BSFixedString_operator_assign(optional, arValue);
    } else {
        BSFixedString_ctor_2(optional, arValue);
        optional->present = true;
    }
}
}   // namespace ns_BSTOptional_BSFixedString_SetValue_HUDMessages

// @f4 0x140a47970  bscore/BSTValueEvent.h:353
namespace ns_BSTValueEventSource_CanDisplayNextHUDMessage_SetValueIfDifferent {
typedef volatile long vlong;

extern "C" void BSSpinLock_Lock(BSSpinLock* lock, int kind);
extern "C" void BSTValueEventSource_CanDisplayNextHUDMessage_BroadcastEvent(void* obj);

struct CachedByteOwner
{
    char       unk00[8];
    uint8_t    value;
    bool       flag;
    char       pad[2];
    BSSpinLock lock;
};

bool BSTValueEventSource_CanDisplayNextHUDMessage_SetValueIfDifferent(CachedByteOwner* self, const uint8_t* arValue)
{
    BSSpinLock* lock = &self->lock;
    BSSpinLock_Lock(lock, 0);

    int same = self->flag && self->value == *arValue;
    bool changed = !(unsigned char)same;
    if (changed)
    {
        self->value = *arValue;
        if (!self->flag)
            self->flag = true;
        BSTValueEventSource_CanDisplayNextHUDMessage_BroadcastEvent(self);
    }

    if (lock)
    {
        long count = (long)lock->lockCount;
        if (count - 1 == 0)
        {
            lock->owningThread = 0;
            _mm_mfence();
            _InterlockedCompareExchange((vlong*)&lock->lockCount, 0, count);
        }
        else
        {
            _InterlockedDecrement((vlong*)&lock->lockCount);
        }
    }

    return changed;
}
}   // namespace ns_BSTValueEventSource_CanDisplayNextHUDMessage_SetValueIfDifferent

// @f4 0x140a47af0  bscore/bstevent.h:166
namespace ns_BSTEventSource_ClearHUDMessagesEvent_UnregisterSink {
extern "C" {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void BSTArray_RemoveFast_ClearHUDMessagesEvent(void* array, uint32_t index, uint32_t count);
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
            BSTArray_RemoveFast_ClearHUDMessagesEvent(&sinks, sinkIdx, 1);
        }
    }

    uint32_t regIdx = pendingRegisters.Find(pSink);
    if (regIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pendingRegisters.RemoveFast(regIdx);
    }

    UnlockSpinLock(lock);
}
}   // namespace ns_BSTEventSource_ClearHUDMessagesEvent_UnregisterSink

// @f4 0x140a47c90  bscore/bstevent.h:166
namespace ns_BSTEventSource_UnregisterSink_CanDisplayNextHUDMessage {
extern "C" {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void BSTArray_RemoveFast_BSTValueRequestEvent_CanDisplayNextHUDMessage(void* array, uint32_t index, uint32_t count);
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
            BSTArray_RemoveFast_BSTValueRequestEvent_CanDisplayNextHUDMessage(&sinks, sinkIdx, 1);
        }
    }

    uint32_t regIdx = pendingRegisters.Find(pSink);
    if (regIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pendingRegisters.RemoveFast(regIdx);
    }

    UnlockSpinLock(lock);
}
}   // namespace ns_BSTEventSource_UnregisterSink_CanDisplayNextHUDMessage

// @f4 0x140a47e30  bscore/bstevent.h:166
namespace ns_BSTEventSource_BSTValueRequestEvent_HasHUDMessagesEvent_UnregisterSink {
extern "C" {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void BSTArray_RemoveFast_BSTValueRequestEvent_HasHUDMessagesEvent(void* array, uint32_t index, uint32_t count);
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
            BSTArray_RemoveFast_BSTValueRequestEvent_HasHUDMessagesEvent(&sinks, sinkIdx, 1);
        }
    }

    uint32_t regIdx = pendingRegisters.Find(pSink);
    if (regIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pendingRegisters.RemoveFast(regIdx);
    }

    UnlockSpinLock(lock);
}
}   // namespace ns_BSTEventSource_BSTValueRequestEvent_HasHUDMessagesEvent_UnregisterSink

// @f4 0x140a47fd0  bscore/bstevent.h:166
namespace ns_BSTEventSource_HUDMessageDisplayDataEvent_UnregisterSink {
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
void BSTArray_RemoveFast_BSTEventSink_HUDMessageDisplayDataEvent(ListedObjectArray* array, uint32_t index, uint32_t count);

void BSTEventSource_HUDMessageDisplayDataEvent_UnregisterSink(ObjectLists* lists, ListedObject* pSink)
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
            BSTArray_RemoveFast_BSTEventSink_HUDMessageDisplayDataEvent(&active, index, 1);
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
}   // namespace ns_BSTEventSource_HUDMessageDisplayDataEvent_UnregisterSink

// @f4 0x140a48170  bscore/bstevent.h:166
namespace ns_BSTEventSource_HUDQuestVaultBoySwfName_UnregisterSink {
extern "C" {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void BSTArray_RemoveFast_BSTEventSink_HUDQuestVaultBoySwfName(void* array, uint32_t index, uint32_t count);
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
            BSTArray_RemoveFast_BSTEventSink_HUDQuestVaultBoySwfName(&sinks, sinkIdx, 1);
        }
    }

    uint32_t regIdx = pendingRegisters.Find(pSink);
    if (regIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pendingRegisters.RemoveFast(regIdx);
    }

    UnlockSpinLock(lock);
}
}   // namespace ns_BSTEventSource_HUDQuestVaultBoySwfName_UnregisterSink

// @f4 0x140a48310  bscore/bstevent.h:166
namespace ns_BSTEventSource_ShowingFeaturedItemVaultBoyEvent_UnregisterSink {
extern "C" {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void BSTArray_RemoveFast_BSTEventSink_ShowingFeaturedItemVaultBoyEvent(void* array, uint32_t index, uint32_t count);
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
            BSTArray_RemoveFast_BSTEventSink_ShowingFeaturedItemVaultBoyEvent(&sinks, sinkIdx, 1);
        }
    }

    uint32_t regIdx = pendingRegisters.Find(pSink);
    if (regIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pendingRegisters.RemoveFast(regIdx);
    }

    UnlockSpinLock(lock);
}
}   // namespace ns_BSTEventSource_ShowingFeaturedItemVaultBoyEvent_UnregisterSink

// @f4 0x142a7aae0  bsmain/bspointerhandlemanager.h:615
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_HUDMessages();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_HUDMessages() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_HUDMessages);
}

// @f4 0x142a7ab10  bsmain/bspointerhandlemanager.h:614
void BSReadWriteLock_ctor(void* object);
extern char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock;

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_HUDMessages()
{
    BSReadWriteLock_ctor(&BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}

// @f4 0x142a7ab20  bsresource/BSResourceEntryDB.h:534
union AxisPair
{
    struct Coordinates
    {
        float first;
        float second;
    } coordinates;
    uint64_t packed;
};

struct AffineTransform
{
    AxisPair row0XY;
    AxisPair row0ZW;
    AxisPair row1XY;
    AxisPair row1ZW;
    AxisPair row2XY;
    AxisPair row2ZW;
};

extern AffineTransform Scaleform_Render_Matrix3x4_float_Identity;

void init_Scaleform_Render_Matrix3x4_float_Identity_HUDMessages()
{
    AffineTransform& transform = Scaleform_Render_Matrix3x4_float_Identity;
    transform.row0XY.packed = 0;
    transform.row1XY.packed = 0;
    transform.row2ZW.packed = 0;

    transform.row0XY.coordinates.first = 1.0f;
    transform.row1XY.coordinates.second = 1.0f;
    transform.row2ZW.coordinates.first = 1.0f;

    transform.row0ZW.packed = 0;
    transform.row1ZW.packed = 0;
    transform.row2XY.packed = 0;
}

// @f4 0x142a7ab70  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_HUDMessages {
void atexit_atonexit(void* object);
extern char atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_HUDMessages;

void init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_HUDMessages()
{
    atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_HUDMessages);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_HUDMessages

// @f4 0x142a7ab80  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_HUDMessages {
void atexit_atonexit(void* object);
extern char atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_HUDMessages;

void init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_HUDMessages()
{
    atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_HUDMessages);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_HUDMessages

// @f4 0x142a7ab90  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_HUDMessages[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_HUDMessages()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_HUDMessages, 0);
}

// @f4 0x142bc9590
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

// @f4 0x142bc95f0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_HUDMessages {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_HUDMessages()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_HUDMessages

// @f4 0x142bc9600
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_HUDMessages {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_HUDMessages()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_HUDMessages
