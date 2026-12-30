// Functions of game/interface/hud/HUDQuickContainerDataModel in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSExtraData.h"
#include "BaseFormComponent.h"
#include "BSIntrusiveRefCounted.h"
#include "BSReadWriteLock.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <intrin.h>
#include <new>
#include <stdint.h>
#include "BSHandleRefObject.h"
#include "NiRefObject.h"
#include "TESForm.h"
#include "TESObjectREFR.h"
#include <atomic>
#include "BSScrapArray.h"
#include "BSTArray_inst.h"
#include "BSTSmallArrayHeapAllocator_8.h"
#include "BSSimpleList.h"
#include "BSFixedString.h"
#include <emmintrin.h>
#include "MemoryManager.h"
#include <cstdint>
#include "shared/ArrayCount.h"
#include "shared/BSTSmallArrayHeapAllocatorCore.h"
#include "shared/BSTValueEventSourceSingleton.h"
#include "shared/BSTValueRequestEvent.h"
#include "shared/BSTValueState.h"
#include "shared/BlockPipboyOpeningEvent.h"
#include "shared/EntryManager.h"
#include "shared/GlobalEventSourceHolder.h"
#include "shared/LockFields.h"
#include "shared/ManagedObject.h"
#include "shared/OptionalSourceValue.h"
#include "shared/OwnerStandIn.h"
#include "shared/Part.h"
#include "shared/RegisteredObject.h"
#include "shared/RolloverSuppressedEvent.h"
#include "shared/SinkFlag.h"
#include "shared/SinkLock.h"
#include "shared/RefPtr.h"
#include "BSTEventSource.h"
#include "shared/RefCounted.h"
#include "shared/BSTValueEventSink.h"
#include "shared/RefBase.h"
#include "types/ScrapHeap.h"
#include "types/BSFixedStringCS.h"
#include "types/ExtraDataList.h"
#include "types/QuickContainerStateData.h"
#include "types/BGSInventoryItem.h"
#include "types/InventoryItemDisplayData.h"
#include "enums/BSContainer.h"
#include "enums/QuickContainerMode.h"
#include "enums/SetValueCondition.h"
#include "enums/UI_MESSAGE_TYPE.h"
#include "types/IMultiActivateUser.h"

// @f4 0x140a8f830  bsmain/BSQueuedResourceCollection.h:216
namespace ns_HUDQuickContainerDataModel_lambda_3917b636_operator_call {
extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool HUDQuickContainerDataModel_lambda_3917b636_operator_call(uint32_t* key, uint64_t* aHandle) {
    if (*aHandle != 0) {
        BSResource_Streamer_RescheduleEntry_NiNode(&BSTSingletonSDMBase_pinstanceS_BSModelDB->field_0200, *aHandle, *key);
    }
    return false;
}
}   // namespace ns_HUDQuickContainerDataModel_lambda_3917b636_operator_call

// @f4 0x140a8f880  bsmain/BSQueuedResourceCollection.h:251
namespace ns_HUDQuickContainerDataModel_lambda_4b841932_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool HUDQuickContainerDataModel_lambda_4b841932_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_HUDQuickContainerDataModel_lambda_4b841932_operator_call

// @f4 0x140a8f8d0  game/interface/hud/HUDQuickContainerDataModel.cpp:101
namespace ns_QuickContainerStateData_ctor_HUDQuickContainerDataModel {
extern "C" uint32_t BSUntypedPointerHandle_21_5_hNull;
extern "C" void BSTArrayBase_ctor(BSTArrayBase* base);

class BSFixedString
{
public:
    const char* data;
    BSFixedString();
};

class BSFixedStringCS
{
public:
    const char* data;
    BSFixedStringCS();
};

struct BSPointerHandle
{
    uint32_t handle;
    BSPointerHandle() : handle(BSUntypedPointerHandle_21_5_hNull) {}
};


struct BSTSmallArrayInventoryItemDisplayData5
{
    uint32_t capacity;
    uint32_t pad04;
    InventoryItemDisplayData inlineData[5];
    BSTArrayBase base;

    BSTSmallArrayInventoryItemDisplayData5()
        : capacity(0x80000000u)
    {
        BSTArrayBase_ctor(&base);
    }
};

enum QuickContainerMode
{
    QuickContainerMode_None = 0
};

struct QuickContainerStateData
{
    BSTSmallArrayInventoryItemDisplayData5 ItemDataA;
    BSPointerHandle hContainerRef;
    BSPointerHandle hInventoryRef;
    BSFixedStringCS AButtonText;
    BSFixedString ContainerName;
    BSFixedStringCS PerkButtonText;
    int32_t SelectedClipIndex;
    QuickContainerMode eMode;
    bool PerkButtonEnabled;
    bool IsNewContainer;
    bool AddedDroppedItems;
    bool IsLocked;
    bool ButtonAEnabled;
    bool ButtonXEnabled;
    bool RefreshContainerSize;
    bool ContainerActivated;

    QuickContainerStateData();
};

// src: PC_PDB_2019 0x140a8f8d0
QuickContainerStateData::QuickContainerStateData()
    : SelectedClipIndex(-1)
    , eMode(QuickContainerMode_None)
    , PerkButtonEnabled(false)
    , IsNewContainer(false)
    , AddedDroppedItems(false)
    , IsLocked(false)
    , ButtonAEnabled(false)
    , ButtonXEnabled(false)
    , RefreshContainerSize(false)
    , ContainerActivated(false)
{
}
}   // namespace ns_QuickContainerStateData_ctor_HUDQuickContainerDataModel

// @f4 0x140a8f960  game/interface/hud/HUDQuickContainerDataModel.cpp:122
namespace ns_QuickContainerStateData_ctor_HUDQuickContainerDataModel_2 {
// src: FNV PathingLocation base/member copy reference; target construction layout and helper bindings independently reconstructed.
struct Base_BSTArray_InventoryItemDisplayData_BSTSmallArrayHeapAllocator_120_ctor_HUDQuickContainerDataModel{void* field0;void* field8;void* field10;void* field18;void* field20;void* field28;void* field30;void* field38;void* field40;void* field48;void* field50;void* field58;void* field60;void* field68;void* field70;void* field78;void* field80;Base_BSTArray_InventoryItemDisplayData_BSTSmallArrayHeapAllocator_120_ctor_HUDQuickContainerDataModel(const Base_BSTArray_InventoryItemDisplayData_BSTSmallArrayHeapAllocator_120_ctor_HUDQuickContainerDataModel&);};
struct Member_BSFixedStringCS_ctor_2{void* value;Member_BSFixedStringCS_ctor_2(const Member_BSFixedStringCS_ctor_2&);};struct Member_BSFixedString_ctor_2{void* value;Member_BSFixedString_ctor_2(const Member_BSFixedString_ctor_2&);};
struct CopyObject:Base_BSTArray_InventoryItemDisplayData_BSTSmallArrayHeapAllocator_120_ctor_HUDQuickContainerDataModel{unsigned field88,field8c;Member_BSFixedStringCS_ctor_2 member90;Member_BSFixedString_ctor_2 member98;Member_BSFixedStringCS_ctor_2 membera0;unsigned fielda8,fieldac;unsigned char flagb0,flagb1,flagb2,flagb3,flagb4,flagb5,flagb6,flagb7;CopyObject(const CopyObject&);};
CopyObject::CopyObject(const CopyObject& arRHS):Base_BSTArray_InventoryItemDisplayData_BSTSmallArrayHeapAllocator_120_ctor_HUDQuickContainerDataModel(arRHS),field88(arRHS.field88),field8c(arRHS.field8c),member90(arRHS.member90),member98(arRHS.member98),membera0(arRHS.membera0),fielda8(arRHS.fielda8),fieldac(arRHS.fieldac),flagb0(arRHS.flagb0),flagb1(arRHS.flagb1),flagb2(arRHS.flagb2),flagb3(arRHS.flagb3),flagb4(arRHS.flagb4),flagb5(arRHS.flagb5),flagb6(arRHS.flagb6),flagb7(arRHS.flagb7){}
}   // namespace ns_QuickContainerStateData_ctor_HUDQuickContainerDataModel_2

// @f4 0x140a8fa60  game/interface/hud/HUDQuickContainerDataModel.cpp:127
namespace ns_QuickContainerStateData_operator_assign {
struct PartA{void* value;void BSFixedStringCS_operator_assign(const PartA*);};struct PartB{void* value;void BSFixedString_operator_assign(const PartB*);};struct Object{void* field0;void* field8;void* field10;void* field18;void* field20;void* field28;void* field30;void* field38;void* field40;void* field48;void* field50;void* field58;void* field60;void* field68;void* field70;void* field78;void* field80;unsigned field88,field8c;PartA first;PartB second;PartA third;unsigned fielda8,fieldac;unsigned char b0,b1,b2,b3,b4,b5,b6,b7;void BSTArray_CopyTo_InventoryItemDisplayData(Object*)const;Object& QuickContainerStateData_operator_assign(const Object&);};Object& Object::QuickContainerStateData_operator_assign(const Object& arRHS){if(this!=&arRHS){arRHS.BSTArray_CopyTo_InventoryItemDisplayData(this);field88=arRHS.field88;field8c=arRHS.field8c;first.BSFixedStringCS_operator_assign(&arRHS.first);second.BSFixedString_operator_assign(&arRHS.second);third.BSFixedStringCS_operator_assign(&arRHS.third);fielda8=arRHS.fielda8;fieldac=arRHS.fieldac;b0=arRHS.b0;b1=arRHS.b1;b2=arRHS.b2;b3=arRHS.b3;b4=arRHS.b4;b5=arRHS.b5;b6=arRHS.b6;b7=arRHS.b7;}return *this;}
}   // namespace ns_QuickContainerStateData_operator_assign

// @f4 0x140a8fb70  game/interface/hud/HUDQuickContainerDataModel.cpp:151
namespace ns_QuickContainerStateData_operator_eq {
uint64_t UIUtils_ArraysEqual_InventoryItemDisplayData();

uint8_t QuickContainerStateData_operator_eq(int64_t argument1,int64_t arRHS)

{
  char inventoryItemDisplayData;

  if (((((*(int *)(argument1 + 0x88) == *(int *)(arRHS + 0x88)) &&
        (*(int *)(argument1 + 0x8c) == *(int *)(arRHS + 0x8c))) &&
       (*(int64_t *)(argument1 + 0x90) == *(int64_t *)(arRHS + 0x90))) &&
      (((*(int64_t *)(argument1 + 0x98) == *(int64_t *)(arRHS + 0x98) &&
        (*(int64_t *)(argument1 + 0xa0) == *(int64_t *)(arRHS + 0xa0))) &&
       ((*(int *)(argument1 + 0xa8) == *(int *)(arRHS + 0xa8) &&
        ((*(int *)(argument1 + 0xac) == *(int *)(arRHS + 0xac) &&
         (*(char *)(argument1 + 0xb0) == *(char *)(arRHS + 0xb0))))))))) &&
     ((*(char *)(argument1 + 0xb1) == *(char *)(arRHS + 0xb1) &&
      (((((*(char *)(argument1 + 0xb2) == *(char *)(arRHS + 0xb2) &&
          (*(char *)(argument1 + 0xb3) == *(char *)(arRHS + 0xb3))) &&
         (*(char *)(argument1 + 0xb4) == *(char *)(arRHS + 0xb4))) &&
        ((*(char *)(argument1 + 0xb5) == *(char *)(arRHS + 0xb5) &&
         (*(char *)(argument1 + 0xb6) == *(char *)(arRHS + 0xb6))))) &&
       (*(char *)(argument1 + 0xb7) == *(char *)(arRHS + 0xb7))))))) {
    inventoryItemDisplayData = (char)(UIUtils_ArraysEqual_InventoryItemDisplayData());
    if (inventoryItemDisplayData != '\0') {
      return static_cast<uint8_t>(1);
    }
  }
  return static_cast<uint8_t>(0);
}
}   // namespace ns_QuickContainerStateData_operator_eq

// @f4 0x140a8fcb0  game/interface/hud/HUDQuickContainerDataModel.cpp:177
namespace ns_QuickContainerStateData_IsStealingMode {
// src: reasoned name. An object with a 32-bit kind at +0xac.
struct QuickContainerStateData {
    char unk00[0xac];
    uint32_t eMode;  // ac
    bool IsStealingMode() const;
};

// src: reasoned name (one instance of a test template). Whether the kind is 6 or 7.
bool QuickContainerStateData::IsStealingMode() const
{
    return eMode - 6 <= 1;
}
}   // namespace ns_QuickContainerStateData_IsStealingMode

// @f4 0x140a8fcd0  game/interface/hud/HUDQuickContainerDataModel.cpp:182
namespace ns_QuickContainerStateData_CanNavigateList {
// QuickContainerStateData_CanNavigateList: whether the 32-bit value at +0x80 is not zero.
// src: reasoned (name unknown)
struct QuickContainerStateData {
    uint64_t unk00;  // 00
    uint64_t ItemDataA_ExtendedBuffer_Core_Buffer;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint32_t ItemDataA_iSize;  // 80

    bool QuickContainerStateData_CanNavigateList();
};

bool QuickContainerStateData::QuickContainerStateData_CanNavigateList()
{
    return ItemDataA_iSize != 0;
}
}   // namespace ns_QuickContainerStateData_CanNavigateList

// @f4 0x140a8fcf0  game/interface/hud/HUDQuickContainerDataModel.cpp:187
namespace ns_QuickContainerStateData_IsBasicContainer {
// src: reasoned name. The fields this function touches.
struct QuickContainerStateData {
    char unk0[0xac];
    uint32_t eMode;  // ac
    bool IsBasicContainer() const;
};

// src: reasoned name. Whether the kind is 6 or 0.
bool QuickContainerStateData::IsBasicContainer() const
{
    uint32_t kind = eMode;
    if (kind == 6 || kind == 0) {
        return true;
    }
    return false;
}
}   // namespace ns_QuickContainerStateData_IsBasicContainer

// @f4 0x140a8fd10  game/interface/hud/HUDQuickContainerDataModel.cpp:192
namespace ns_QuickContainerStateData_ShouldHideItemList {
// src: reasoned name. An object with a 32-bit kind at +0xac.
struct QuickContainerStateData {
    char unk00[0xac];
    uint32_t eMode;  // ac
    bool ShouldHideItemList() const;
};

// src: reasoned name (one instance of a test template). Whether the kind is 4 or 5.
bool QuickContainerStateData::ShouldHideItemList() const
{
    return eMode - 4 <= 1;
}
}   // namespace ns_QuickContainerStateData_ShouldHideItemList

// @f4 0x140a8fd30  game/interface/hud/HUDQuickContainerDataModel.cpp:378
namespace ns_HUDQuickContainerDataModel_ctor {
// Engine types that are not in include/ yet. Layouts follow the offsets the constructor uses.

namespace nsUIDebug {
struct UIDebugLogger_NoOp {};
}

class MenuOpenCloseEvent;
struct HUDModeEvent;
struct OpenContainerMenuEventData;
struct TESContainerChangedEvent;
struct ClearQuickContainerEvent;
class MenuModeChangeEvent;
class QuickContainerStateEvent;
class ViewCasterUpdateEvent;
class IsPipboyActiveEvent;
struct HUDModeInitParams;

class BSInputEventUser {
public:
    BSInputEventUser() : enabled(true) {}
    virtual void ProcessInputEvent();
    bool enabled;
};

template <class T>
class BSTEventSink {
public:
    virtual void HandleEvent(const T& evt);
};

template <class T>
class BSTEventSource {
public:
    void RegisterSink(BSTEventSink<T>* sink);
};

class BSTGlobalEvent {
public:
    template <class T>
    class EventSource {
    public:
        EventSource(void* owner) throw();
    };
};

// Event source reached from a pointer to its BSTGlobalEvent::EventSource wrapper (base at +0x10).
template <class Event>
BSTEventSource<Event>* EventSourceOf(void* wrapper) {
    return reinterpret_cast<BSTEventSource<Event>*>(static_cast<char*>(wrapper) + 0x10);
}

extern "C" void* BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer;
extern "C" void* BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;
extern "C" char BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_RolloverSuppressedEvent;
extern "C" char BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_BlockPipboyOpeningEvent;
extern "C" char BSTSingletonSDMOpStaticBuffer_cBuffer_HUDModeEvent;
extern "C" char BSTSingletonSDMOpStaticBuffer_cBuffer_OpenContainerMenuEventData;
extern "C" char BSTSingletonSDMOpStaticBuffer_cBuffer_ClearQuickContainerEvent;
extern "C" void* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_RolloverSuppressedEvent;
extern "C" void* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_BlockPipboyOpeningEvent;
extern "C" void* BSTSingletonSDMBase_pinstanceS_HUDModeEvent;
extern "C" void* BSTSingletonSDMBase_pinstanceS_OpenContainerMenuEventData;
extern "C" void* BSTSingletonSDMBase_pinstanceS_ClearQuickContainerEvent;

// The global event source of an event type, built in its static buffer the first time it is needed.
template <class Event>
void* GlobalEventSource(void*& instance, char& buffer) {
    void* source = instance;
    if (source == nullptr) {
        source = instance = new (&buffer) BSTGlobalEvent::EventSource<Event>(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer) + 0x10);
    }
    return source;
}

// Event source stored inside the engine's UI object.
template <class Event>
BSTEventSource<Event>* UIEventSource(std::size_t offset) {
    return reinterpret_cast<BSTEventSource<Event>*>(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer) + offset);
}

// Optional value: the value, then whether it is set.
template <class T>
struct BSTOptional {
    BSTOptional() : hasValue(false) {}
    explicit BSTOptional(const T& initial) : value(initial), hasValue(true) {}
    T value;
    bool hasValue;
};

// Reader/writer lock: the writing thread's id and the lock value, both read and written as volatile.
struct BSReadWriteLock {
    volatile uint32_t writerThread;
    volatile uint32_t lockValue;
    BSReadWriteLock() : writerThread(0), lockValue(0) {}
};

template <class T>
class BSTValueEventSource;

template <>
class BSTValueEventSource<QuickContainerStateEvent> {
public:
    BSTValueEventSource() throw();
    unsigned char storage[0xd0];
};

template <>
class BSTValueEventSource<RolloverSuppressedEvent> : public BSTEventSink<BSTValueRequestEvent<RolloverSuppressedEvent> > {
public:
    __forceinline BSTValueEventSource() : optionalValue(false), lock(BSReadWriteLock()) {
        EventSourceOf<BSTValueRequestEvent<RolloverSuppressedEvent> >(GlobalEventSource<BSTValueRequestEvent<RolloverSuppressedEvent> >(BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_RolloverSuppressedEvent, BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_RolloverSuppressedEvent))->RegisterSink(this);
        BroadcastEvent();
    }
    void BroadcastEvent();
    BSTOptional<bool> optionalValue;
    BSReadWriteLock lock;
};

template <>
class BSTValueEventSource<BlockPipboyOpeningEvent> : public BSTEventSink<BSTValueRequestEvent<BlockPipboyOpeningEvent> > {
public:
    __forceinline BSTValueEventSource() : optionalValue(false), lock(BSReadWriteLock()) {
        EventSourceOf<BSTValueRequestEvent<BlockPipboyOpeningEvent> >(GlobalEventSource<BSTValueRequestEvent<BlockPipboyOpeningEvent> >(BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_BlockPipboyOpeningEvent, BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_BlockPipboyOpeningEvent))->RegisterSink(this);
        BroadcastEvent();
    }
    void BroadcastEvent();
    BSTOptional<bool> optionalValue;
    BSReadWriteLock lock;
};


template <>
class BSTValueEventSink<ViewCasterUpdateEvent> {
public:
    BSTValueEventSink() throw();
    unsigned char storage[0x58];
};

template <>
class BSTValueEventSink<IsPipboyActiveEvent> {
public:
    BSTValueEventSink() throw();
    unsigned char storage[0x18];
};

class InventoryUserUIInterface {
public:
    InventoryUserUIInterface() throw();
    unsigned char storage[0x80];
};

class HUDModes {
public:
    explicit HUDModes(const HUDModeInitParams& params) throw();
    unsigned char storage[0x20];
};


namespace InterfaceStrings {
    const BSFixedString& QContainerMenu();
    const BSFixedString& QExamineMenu();
    const BSFixedString& QCraftingMenu();
    const BSFixedString& QPowerArmorModMenu();
    const BSFixedString& QCookingMenu();
    const BSFixedString& QFavoritesMenu();
    const BSFixedString& QPipboyMenu();
    const BSFixedString& QSleepWaitMenu();
};

extern "C" void BSTArrayHeapAllocator_ctor(void* self) throw();
extern "C" void BSTArrayBase_ctor(void* self) throw();

template <class T, class Allocator>
class BSTArray {
public:
    BSTArray() {
        BSTArrayHeapAllocator_ctor(&heap);
        BSTArrayBase_ctor(&count);
    }
    uint32_t Add(const T& item);

    BSTArrayHeapAllocator heap;
    BSTArrayBase count;
};

extern "C" void TESObjectREFR_Events_RegisterForContainerChanged(void* self);
extern "C" void* nsHUDModes_QActivatePromptModesA();

class HUDQuickContainerDataModel : public BSInputEventUser,
                                   public BSTEventSink<MenuOpenCloseEvent>,
                                   public BSTEventSink<HUDModeEvent>,
                                   public BSTEventSink<OpenContainerMenuEventData>,
                                   public BSTEventSink<TESContainerChangedEvent>,
                                   public BSTEventSink<ClearQuickContainerEvent>,
                                   public BSTEventSink<MenuModeChangeEvent>,
                                   public nsUIDebug::UIDebugLogger_NoOp {
public:
    HUDQuickContainerDataModel();

    BSTValueEventSource<QuickContainerStateEvent> QuickContainerState;
    BSTValueEventSource<RolloverSuppressedEvent> RolloverSuppressed;
    BSTValueEventSource<BlockPipboyOpeningEvent> BlockPipboyOpening;
    BSTValueEventSink<ViewCasterUpdateEvent> ViewCasterEvent;
    BSTValueEventSink<IsPipboyActiveEvent> IsPipboyActive;
    InventoryUserUIInterface InvInterface;
    HUDModes ValidHUDModes;
    BSTArray<BSFixedString, BSTArrayHeapAllocator> OverridingMenusA;
    BSTOptional<float> LastRepeatTime;
    int TopItemIndex;
    int SelectedItemIndex;
    int TotalItemCount;
    int ExcludingMenusOpenCounter;
    bool RefreshContainerSize;
    bool ReceivedActivatePress;
    bool NextContainerActivated;
};

// src: PC_PDB_2019 0x140a8fd30
HUDQuickContainerDataModel::HUDQuickContainerDataModel()
    : ValidHUDModes(*static_cast<const HUDModeInitParams*>(nsHUDModes_QActivatePromptModesA()))
{
    TopItemIndex = 0;
    SelectedItemIndex = 0;
    TotalItemCount = 0;
    ExcludingMenusOpenCounter = 0;
    RefreshContainerSize = false;
    ReceivedActivatePress = false;
    NextContainerActivated = false;

    UIEventSource<MenuOpenCloseEvent>(0x18)->RegisterSink(static_cast<BSTEventSink<MenuOpenCloseEvent>*>(this));

    void* hudModeSource = BSTSingletonSDMBase_pinstanceS_HUDModeEvent;
    if (hudModeSource == nullptr) {
        hudModeSource = BSTSingletonSDMBase_pinstanceS_HUDModeEvent = new (&BSTSingletonSDMOpStaticBuffer_cBuffer_HUDModeEvent) BSTGlobalEvent::EventSource<HUDModeEvent>(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer) + 0x10);
    }
    EventSourceOf<HUDModeEvent>(hudModeSource)->RegisterSink(static_cast<BSTEventSink<HUDModeEvent>*>(this));

    void* openContainerSource = BSTSingletonSDMBase_pinstanceS_OpenContainerMenuEventData;
    if (openContainerSource == nullptr) {
        openContainerSource = BSTSingletonSDMBase_pinstanceS_OpenContainerMenuEventData = new (&BSTSingletonSDMOpStaticBuffer_cBuffer_OpenContainerMenuEventData) BSTGlobalEvent::EventSource<OpenContainerMenuEventData>(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer) + 0x10);
    }
    EventSourceOf<OpenContainerMenuEventData>(openContainerSource)->RegisterSink(static_cast<BSTEventSink<OpenContainerMenuEventData>*>(this));

    TESObjectREFR_Events_RegisterForContainerChanged(static_cast<BSTEventSink<TESContainerChangedEvent>*>(this));

    void* clearSource = BSTSingletonSDMBase_pinstanceS_ClearQuickContainerEvent;
    if (clearSource == nullptr) {
        clearSource = BSTSingletonSDMBase_pinstanceS_ClearQuickContainerEvent = new (&BSTSingletonSDMOpStaticBuffer_cBuffer_ClearQuickContainerEvent) BSTGlobalEvent::EventSource<ClearQuickContainerEvent>(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer) + 0x10);
    }
    EventSourceOf<ClearQuickContainerEvent>(clearSource)->RegisterSink(static_cast<BSTEventSink<ClearQuickContainerEvent>*>(this));

    UIEventSource<MenuModeChangeEvent>(0x70)->RegisterSink(static_cast<BSTEventSink<MenuModeChangeEvent>*>(this));

    OverridingMenusA.Add(InterfaceStrings::QContainerMenu());
    OverridingMenusA.Add(InterfaceStrings::QExamineMenu());
    OverridingMenusA.Add(InterfaceStrings::QCraftingMenu());
    OverridingMenusA.Add(InterfaceStrings::QPowerArmorModMenu());
    OverridingMenusA.Add(InterfaceStrings::QCookingMenu());
    OverridingMenusA.Add(InterfaceStrings::QFavoritesMenu());
    OverridingMenusA.Add(InterfaceStrings::QPipboyMenu());
    OverridingMenusA.Add(InterfaceStrings::QSleepWaitMenu());
}
}   // namespace ns_HUDQuickContainerDataModel_ctor

// @f4 0x140a92050  game/interface/hud/HUDQuickContainerDataModel.cpp:683
namespace ns_HUDQuickContainerDataModel_PopulateItemList {
// src: PC_PDB_2019 0x140a92050


struct NiRefObject {
	virtual void v00();
	virtual void DeleteThis();
	unsigned int m_uiRefCount;
};

struct SmartPtr {
	TESObjectREFR* p;
	SmartPtr(TESObjectREFR* a) throw() : p(a) {}
	~SmartPtr() throw() {
		NiRefObject* r = (NiRefObject*)((char*)p + 0x20);
		if ((_InterlockedDecrement((long*)&r->m_uiRefCount) & 0x3ff) == 0)
			r->DeleteThis();
	}
	operator TESObjectREFR*() const { return p; }
};

bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(const unsigned int* apHandle, TESObjectREFR*& arPtr) throw();

struct REFR_LOCK {
	uint8_t pad00[0x10];
	uint8_t flags;
};
struct ExtraLock {
	uint8_t pad00[0x18];
	REFR_LOCK* pLock;
};
const ExtraLock* TESObjectREFR_GetExtraLock_TESObjectREFR_ExtraData_2(const TESObjectREFR* apRef) throw();
REFR_LOCK* TESObjectREFR_GetLock(const TESObjectREFR* apRef) throw();

void BSTArrayBase_ctor(void* apBase) throw();
void BSTArrayBase_dtor(void* apBase) throw();
void BSScrapArrayAllocator_Deallocate(void* apAlloc) throw();

struct TableId;
void TableId_Lookup(TableId* apId) throw();

class BSFixedStringCS {
public:
	void* pData;
	~BSFixedStringCS() throw();
};

class BSTSmallArrayHeapAllocatorCore {
public:
	void Deallocate() throw();
};

struct ScrapAlloc {
	void* heap;
	void* data;
	uint32_t capacity;
	ScrapAlloc() throw() : heap(0), data(0), capacity(0) {}
};

struct ArrBasePod {
	uint32_t size;
};

struct ArrBase {
	uint32_t size;
	ArrBase() throw() { BSTArrayBase_ctor(this); }
	~ArrBase() throw() { BSTArrayBase_dtor(this); }
};

class InventoryUserUIInterfaceEntry;

struct EntryPtrArray {
	ScrapAlloc alloc;
	ArrBase base;
	~EntryPtrArray() throw() {
		if (alloc.data) {
			BSScrapArrayAllocator_Deallocate(&alloc);
			base.size = 0;
		}
	}
	const InventoryUserUIInterfaceEntry*& operator[](uint32_t i) { return ((const InventoryUserUIInterfaceEntry**)alloc.data)[i]; }
};

struct ShortSmallArray {
	uint32_t uiCapacity : 31;
	uint32_t bLocal : 1;
	union { void* heap; char buf[8]; };
	ArrBasePod base;
	void* QData() { return bLocal ? buf : heap; }
};

bool BSTArray_CopyTo_ushort_8(const ShortSmallArray* apSrc, ShortSmallArray& arDst) throw();

struct Handle {
	uint64_t id;
};
void InventoryInterface_Handle_ctor_BGSInventoryInterface(Handle* apThis, const Handle* apOther) throw();

class InventoryUserUIInterfaceEntry {
public:
	Handle handle;
	ShortSmallArray stackA;
	InventoryUserUIInterfaceEntry(const InventoryUserUIInterfaceEntry& rhs) throw() {
		InventoryInterface_Handle_ctor_BGSInventoryInterface(&handle, &rhs.handle);
		stackA.uiCapacity = 0;
		stackA.bLocal = 1;
		BSTArrayBase_ctor(&stackA.base);
		BSTArray_CopyTo_ushort_8(&rhs.stackA, stackA);
	}
	~InventoryUserUIInterfaceEntry() throw() {
		if (stackA.QData()) {
			((BSTSmallArrayHeapAllocatorCore*)&stackA)->Deallocate();
			stackA.base.size = 0;
		}
		BSTArrayBase_dtor(&stackA.base);
		TableId_Lookup((TableId*)&handle);
	}
};

template <int A, int B> class BSUntypedPointerHandle {};
template <class T, class H> class BSPointerHandle {
public:
	unsigned int h;
	BSPointerHandle(unsigned int a) throw() : h(a) {}
	BSPointerHandle(const BSPointerHandle& r) throw() : h(r.h) {}
};

class InventoryItemDisplayData {
public:
	BSFixedStringCS name;
	uint8_t pad08[0x10];
	InventoryItemDisplayData(const char* apText) throw();
	InventoryItemDisplayData(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > aHandle, const InventoryUserUIInterfaceEntry& arEntry) throw();
};

template <int N> class BSTSmallArrayHeapAllocator {};
template <class T, class A> class BSTArray {
public:
	unsigned int Add(T&& arItem) throw();
};
template <class T, int N> class BSTSmallArray : public BSTArray<T, BSTSmallArrayHeapAllocator<N * sizeof(T)> > {};

struct AddEntryFunctor {
	EntryPtrArray* pEntries;
};
void InventoryUserUIInterface_ForEachEntry_lambda_9bc426d7(void* apInterface, AddEntryFunctor& arFunctor) throw();

extern const char str_empty_30[];

template <class T> inline void ClampIdx(T& arVal, T aMin, T aMax) {
	if (arVal > aMax)
		arVal = aMax;
	else if (arVal < aMin)
		arVal = aMin;
}

class HUDQuickContainerDataModel {
public:
	void PopulateItemList(BSTSmallArray<InventoryItemDisplayData, 5>& arDataA);

	uint8_t pad000[0x1b0];
	uint8_t InvInterface[0x58];
	unsigned int ContainerHandle;
	uint8_t pad20c[0x270 - 0x20c];
	int TopItemIndex;
	int SelectedItemIndex;
	int TotalItemCount;
};

void HUDQuickContainerDataModel::PopulateItemList(BSTSmallArray<InventoryItemDisplayData, 5>& arDataA)
{
	unsigned int uiHandle = ContainerHandle;
	TESObjectREFR* pRef = 0;
	BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(&uiHandle, pRef);
	if (!pRef)
		return;
	SmartPtr spcontainer(pRef);

	const REFR_LOCK* pLock = TESObjectREFR_GetExtraLock_TESObjectREFR_ExtraData_2(spcontainer.p) ? TESObjectREFR_GetExtraLock_TESObjectREFR_ExtraData_2(spcontainer.p)->pLock : TESObjectREFR_GetLock(spcontainer.p);
	if (pLock && (pLock->flags & 1)) {
		arDataA.Add(InventoryItemDisplayData("$LockedContainer"));
	} else {
		EntryPtrArray entriesA;
		AddEntryFunctor addEntryFunctor;
		addEntryFunctor.pEntries = &entriesA;
		InventoryUserUIInterface_ForEachEntry_lambda_9bc426d7(InvInterface, addEntryFunctor);

		TotalItemCount = entriesA.base.size;
		if (TotalItemCount > 5) {
			ClampIdx(TopItemIndex, 0, TotalItemCount - 5);
		} else {
			TopItemIndex = 0;
		}

		int iCount = 4 + (TopItemIndex + 4 >= TotalItemCount - 1);
		if (TotalItemCount < iCount)
			iCount = TotalItemCount;
		ClampIdx(SelectedItemIndex, 0, TotalItemCount - 1);

		for (int i = 0; i < iCount; i++) {
			const InventoryUserUIInterfaceEntry* rentry = entriesA[TopItemIndex + i];
			InventoryUserUIInterfaceEntry entry(*rentry);
			arDataA.Add(InventoryItemDisplayData(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >(ContainerHandle), entry));
		}

		if (TopItemIndex + 4 < TotalItemCount - 1)
			arDataA.Add(InventoryItemDisplayData(str_empty_30));
	}
}
}   // namespace ns_HUDQuickContainerDataModel_PopulateItemList

// @f4 0x140a92300  game/interface/hud/HUDQuickContainerDataModel.cpp:745
namespace ns_HUDQuickContainerDataModel_AddTempDroppedItems {
class HUDQuickContainerDataModel;
// src: reasoned name. An object with a list at +0x100.
class ExtraDataList;
struct TESObjectREFR {
    char unk000[0x100];
    ExtraDataList* spExtraList;  // 100
};

// src: reasoned name. What the walk is given: the owner and where to record a find.
struct OwnerFindContext {
    TESObjectREFR* owner;  // 00
    bool* found;          // 08
};

void ExtraDataList_ForEachDroppedItem_lambda_bba0e22e(void* list, OwnerFindContext* context);  // the walk

// src: reasoned name (the first parameter is unused). Whether the walk over the owner's list finds a match.
bool HUDQuickContainerDataModel_AddTempDroppedItems(const HUDQuickContainerDataModel* unused, TESObjectREFR& owner)
{
    bool found = false;
    OwnerFindContext addTempItemsFunctor = {&owner, &found};
    ExtraDataList_ForEachDroppedItem_lambda_bba0e22e(owner.spExtraList, &addTempItemsFunctor);
    return found;
}
}   // namespace ns_HUDQuickContainerDataModel_AddTempDroppedItems

// @f4 0x140a92510  game/interface/hud/HUDQuickContainerDataModel.cpp:1469
namespace ns_HUDQuickContainerDataModel_OnTransfer {
// src: PC_PDB_2019 0x140a92510 (HUDQuickContainerDataModel::OnTransfer, Game/Interface/HUD/HUDQuickContainerDataModel.cpp):
// opens the full container menu for the container the quick-container HUD shows, in the mode that fits its kind.

// src: modding community (NiPointer<T>)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    NiPointer(NiPointer&& arOther) : m_pObject(arOther.m_pObject) { arOther.m_pObject = 0; }
    NiPointer& operator=(NiPointer&& arOther) { T* p = arOther.m_pObject; arOther.m_pObject = 0; m_pObject = p; return *this; }
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    operator T*() const { return m_pObject; }
    T& operator*() const { return *m_pObject; }

    T* m_pObject;
};

// src: PC_PDB_2019 (BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer)
bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(const unsigned int& arHandle, NiPointer<TESObjectREFR>& arSmartPointerOut) throw();

// Reasoned: keeps the reference behind a handle alive while it is used.
struct REFRLock
{
    REFRLock(const unsigned int& arHandle) throw()
    {
        NiPointer<TESObjectREFR> spLookup;
        BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(arHandle, spLookup);
        spRef = static_cast<NiPointer<TESObjectREFR>&&>(spLookup);
    }

    NiPointer<TESObjectREFR> spRef;
};

// src: PC_PDB_2019 (PlayerCharacter)
class PlayerCharacter
{
public:
    bool ActivatePickRef();
};

extern PlayerCharacter* pPlayer_2;   // the player singleton

// src: PC_PDB_2019 (ContainerMenuMode)
enum ContainerMenuMode
{
    CMM_LOOT = 0,
    CMM_TEAMMATE = 1,
    CMM_POWER_ARMOR = 3,
    CMM_TURRET = 4,
    CMM_WORKSHOP = 6,
    CMM_CREATURE = 8
};

// src: PC_PDB_2019 (ContainerMenu)
class ContainerMenu
{
public:
    static void OpenContainerMenu(TESObjectREFR& arRef, ContainerMenuMode aeMode, bool abPickpocket);
};

// src: PC_PDB_2019 (HUDQuickContainerDataModel, reduced: the quick-container state's handle and kind)
class HUDQuickContainerDataModel
{
public:
    void OnTransfer() throw();

private:
    void BeforeOpeningAnotherMenu();

    char unk00[0xd4];
    unsigned int hInventoryRef;    // d4
    char unkd8[0xf4 - 0xd8];
    int iContainerType;            // f4
};

void HUDQuickContainerDataModel::OnTransfer() throw()
{
    REFRLock spinventoryRef(hInventoryRef);
    TESObjectREFR* pinventoryRef = spinventoryRef.spRef;
    if (pinventoryRef) {
        BeforeOpeningAnotherMenu();
        switch (iContainerType) {
        case 0:
            pPlayer_2->ActivatePickRef();
            break;
        case 1:
            ContainerMenu::OpenContainerMenu(*pinventoryRef, CMM_POWER_ARMOR, false);
            break;
        case 3:
            ContainerMenu::OpenContainerMenu(*pinventoryRef, CMM_LOOT, false);
            break;
        case 4:
        case 5:
            ContainerMenu::OpenContainerMenu(*pinventoryRef, CMM_WORKSHOP, false);
            break;
        case 6:
            ContainerMenu::OpenContainerMenu(*pinventoryRef, CMM_TEAMMATE, false);
            break;
        case 2:
        case 7:
            ContainerMenu::OpenContainerMenu(*pinventoryRef, iContainerType == 7 ? CMM_CREATURE : CMM_TURRET, false);
            break;
        }
    }
}
}   // namespace ns_HUDQuickContainerDataModel_OnTransfer

// @f4 0x140a92d60  game/interface/hud/HUDQuickContainerDataModel.cpp:1176
namespace ns_HUDQuickContainerDataModel_TransferBestPowerArmorBattery {
class TESObject;
class TESBoundObject;
class TESObjectREFR;
extern void BSTArrayBase_ctor(BSTArrayBase*);
extern void BSTArrayBase_dtor(BSTArrayBase*);
extern void BSTSmallArrayHeapAllocatorCore_Deallocate(BSTSmallArrayHeapAllocatorCore*);

template <unsigned Bytes> class BSTSmallArrayHeapAllocator {
  public:
    unsigned capacity : 31;
    unsigned local : 1;
    union {
        unsigned *heap;
        unsigned buffer[Bytes / sizeof(unsigned)];
    };
    void Deallocate() { BSTSmallArrayHeapAllocatorCore_Deallocate(reinterpret_cast<BSTSmallArrayHeapAllocatorCore *>(this)); }
};
struct SmallArray {
    BSTSmallArrayHeapAllocator<16> alloc;
    BSTArrayBase base;
    SmallArray() {
        alloc.capacity = 0;
        alloc.local = 1;
        BSTArrayBase_ctor(&base);
    }
    void Clear() {
        if (alloc.local || alloc.heap) {
            alloc.Deallocate();
            base.size = 0;
        }
        BSTArrayBase_dtor(&base);
    }
    void push(unsigned value) {
        BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<16> > functor(&alloc);
        unsigned index = base.AddUninitialized(functor, alloc.capacity, 4);
        if (index != 0xFFFFFFFF) {
            unsigned *p = (alloc.local ? alloc.buffer : alloc.heap) + index;
            if (p)
                *p = value;
        }
    }
};
struct RemoveItemData {
    SmallArray stackData;
    TESBoundObject *object;
    int count;
    int reason;
    TESObjectREFR *otherContainer;
    void *dropLoc;
    void *rotate;
    RemoveItemData(TESBoundObject *apObject, int aiCount, int aeReason, TESObjectREFR *apOther)
        : object(apObject), count(aiCount), reason(aeReason), otherContainer(apOther), dropLoc(0), rotate(0) {}
};

enum REMOVE_TYPE {};
extern const char str_PowerArmorQuickContainerMenu[];
class ExtraDataList {
public:
  mutable long uiRefCount;
  ~ExtraDataList();
  float GetHealthPerc() const throw();
};
class TESObject {
public:
  struct VTable {
    void* precedingMethods[98];
    void (*HandleRemoveItemFromContainer)(TESBoundObject*, TESObjectREFR*);
  };
  VTable* methods;
};
class TESBoundObject : public TESObject {};
namespace BSContainer { enum ForEachResult { Stop, Continue }; }
class BGSInventoryItem {
public:
  struct Stack {
    char stackData[0x10];
    Stack* spNextStack;
    ExtraDataList* spExtra;
  };
  static BGSInventoryItem& GetScratchItem();
  template<class Visitor> BSContainer::ForEachResult ForEachStack(Visitor& visit) const {
    BSContainer::ForEachResult result = BSContainer::Continue;
    for (Stack* stack = spStackData; result == BSContainer::Continue && stack; stack = stack->spNextStack)
      result = visit(*stack);
    return result;
  }
  TESBoundObject* pObject;
  Stack* spStackData;
};
class ReadLock {
public:
  BSReadWriteLock* lock;
  ReadLock(BSReadWriteLock& l) : lock(&l) { lock->LockForRead(); }
  ~ReadLock() { if (lock) lock->UnlockRead(); }
};
class BGSInventoryList {
public:
  char eventSource[0x58];
  struct Items : BSTArrayHeapAllocator, BSTArrayBase {
    struct Iterator {
      BGSInventoryItem* p;
      Iterator(BGSInventoryItem* pos) : p(pos) {}
      BGSInventoryItem& operator*() const { return *p; }
      Iterator& operator++() { ++p; return *this; }
      bool operator!=(const Iterator& rhs) const { return p != rhs.p; }
    };
    bool empty() const { return size == 0; }
    Iterator begin() const { return empty() ? 0 : static_cast<BGSInventoryItem*>(data); }
    Iterator end() const { return empty() ? 0 : static_cast<BGSInventoryItem*>(data) + size; }
  } DataA;
  float fCachedWeight;
  unsigned hOwner;
  BSReadWriteLock RWLock;
};
class TESContainer;
class ObjectRefHandle {
public:
  unsigned value;
  ObjectRefHandle() {}
  ObjectRefHandle(const ObjectRefHandle& h) : value(h.value) {}
};
class TESObjectREFR {
public:
  TESContainer* GetContainer() const;
  template<class Visitor> void ForEachInventoryItem(Visitor&, bool) const;
  struct VTable {
    void* precedingMethods[109];
    ObjectRefHandle* (*RemoveItem)(TESObjectREFR*, ObjectRefHandle*, RemoveItemData&);
  };
  VTable* methods;
  char referenceState[0xf8 - 8];
  BGSInventoryList* pInventoryList;
  void DisableInputForPlayer(const char*, unsigned);
};
class PlayerCharacter : public TESObjectREFR {
public:
  class ScopedInventoryChangeMessageContext {
  public:
    bool state[2];
  };
  void AddPlayerRemoveItemEvent(TESObject*, TESObjectREFR*, TESObjectREFR*, REMOVE_TYPE);
};
extern void PlayerCharacter_ScopedInventoryChangeMessageContext_ctor(PlayerCharacter::ScopedInventoryChangeMessageContext*, bool, bool);
extern void PlayerCharacter_ScopedInventoryChangeMessageContext_dtor(PlayerCharacter::ScopedInventoryChangeMessageContext*);
extern PlayerCharacter* pPlayer_2;
extern float PowerArmor_fNewBatteryCapacity_uValue_str;
namespace PowerArmor { bool IsPowerArmorBattery(const TESBoundObject*) throw(); }
struct BSTSmartPointerIntrusiveRefCount;
template<class T, class RefPolicy> class BSTSmartPointer {
public:
  T* pObject;
  BSTSmartPointer() : pObject(0) {}
  BSTSmartPointer(const BSTSmartPointer& other) : pObject(other.pObject) {
    if (pObject) _InterlockedIncrement(&pObject->uiRefCount);
  }
  ~BSTSmartPointer() { if (pObject && !_InterlockedDecrement(&pObject->uiRefCount)) delete pObject; }
};
namespace PowerArmor {
  void HandleItemTransfer(TESObjectREFR&, TESBoundObject&, bool, BSTSmartPointer<const ExtraDataList, BSTSmartPointerIntrusiveRefCount>) throw(); // Q14: the transfer consumes its temporary without unwind cleanup.
}
class HUDQuickContainerDataModel {
  void TransferBestPowerArmorBattery(TESObjectREFR& arContainer);
};
struct HealthiestBatteryCollector {
  TESBoundObject* battery;
  unsigned bestIndex;
  const BGSInventoryItem* current;
  float health;
  unsigned stackIndex;
  HealthiestBatteryCollector() : battery(0), bestIndex(0), current(0), health(0.0f), stackIndex(0) {}
  BSContainer::ForEachResult operator()(const BGSInventoryItem& item) {
    current = &item;
    stackIndex = 0;
    item.ForEachStack(*this);
    if (health >= PowerArmor_fNewBatteryCapacity_uValue_str) return BSContainer::Stop;
    return BSContainer::Continue;
  }
  BSContainer::ForEachResult operator()(const BGSInventoryItem::Stack& stack) {
    TESBoundObject* object = current->pObject;
    if (PowerArmor::IsPowerArmorBattery(object)) {
      float charge = stack.spExtra->GetHealthPerc();
      if (!(charge >= 0.0f))
        charge = PowerArmor_fNewBatteryCapacity_uValue_str;
      if (charge > health) {
        battery = current->pObject;
        bestIndex = stackIndex;
        health = charge;
      }
    }
    ++stackIndex;
    if (PowerArmor_fNewBatteryCapacity_uValue_str > health) return BSContainer::Continue;
    return BSContainer::Stop;
  }
};
template<class Visitor> __forceinline void VisitInventory(BGSInventoryList& inventory, Visitor& collectBatteries) {
    ReadLock guard(inventory.RWLock);
    for (auto first = inventory.DataA.begin(), end = inventory.DataA.end(); first != end; ++first) {
      if (collectBatteries(*first) != BSContainer::Continue) break;
    }
}
struct ContainerBatteryVisitor {
  BGSInventoryItem& scratch;
  HealthiestBatteryCollector& visitor;
};
class TESContainer {
public:
  template<class Visitor> BSContainer::ForEachResult ForEachContainerObject(Visitor&);
};
template<class Visitor> __forceinline void TESObjectREFR::ForEachInventoryItem(Visitor& visitor, bool skipOriginal) const {
  if (pInventoryList) {
    VisitInventory(*pInventoryList, visitor);
  } else if (!skipOriginal) {
    TESContainer* container = GetContainer();
    if (container) {
      ContainerBatteryVisitor apply = { BGSInventoryItem::GetScratchItem(), visitor };
      container->ForEachContainerObject(apply);
    }
  }
}
// src: PC_PDB_2019 0x140a92d60
void HUDQuickContainerDataModel::TransferBestPowerArmorBattery(TESObjectREFR& arContainer) {
  PlayerCharacter::ScopedInventoryChangeMessageContext scopedMessageContext;
  PlayerCharacter_ScopedInventoryChangeMessageContext_ctor(&scopedMessageContext, true, false);
  HealthiestBatteryCollector collectBatteries;
  pPlayer_2->ForEachInventoryItem(collectBatteries, true);
  if (collectBatteries.battery) {
    PlayerCharacter* player = pPlayer_2;
    player->AddPlayerRemoveItemEvent(collectBatteries.battery, player, &arContainer, static_cast<REMOVE_TYPE>(6));
    unsigned index = collectBatteries.bestIndex;
    RemoveItemData data(collectBatteries.battery, 1, 4, &arContainer);
    if (index != ~0u) data.stackData.push(index);
    {
      ObjectRefHandle handle;
      player = pPlayer_2;
      player->methods->RemoveItem(player, &handle, data);
    }
    collectBatteries.battery->methods->HandleRemoveItemFromContainer(collectBatteries.battery, pPlayer_2);
    PowerArmor::HandleItemTransfer(arContainer, *collectBatteries.battery, false, BSTSmartPointer<const ExtraDataList, BSTSmartPointerIntrusiveRefCount>());
    pPlayer_2->DisableInputForPlayer(str_PowerArmorQuickContainerMenu, 0x924);
    data.stackData.Clear();
  }
  PlayerCharacter_ScopedInventoryChangeMessageContext_dtor(&scopedMessageContext);
}
}   // namespace ns_HUDQuickContainerDataModel_TransferBestPowerArmorBattery

// @f4 0x140a931b0  game/interface/hud/HUDQuickContainerDataModel.cpp:1353
namespace ns_HUDQuickContainerDataModel_GetRolloverSuppressed {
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

// src: reasoned name. An object with a flag at +0x118 guarded by the lock at +0x11c.
struct HUDQuickContainerDataModel {
    char unk00[0x118];
    bool RolloverSuppressed_OptionalValue_AlignedBuffer;            // 118
    char pad[0x3];
    BSSpinLock lock;      // 11c
    bool GetRolloverSuppressed();
};

// src: reasoned name (one instance of a template). Reads the flag under the lock.
bool HUDQuickContainerDataModel::GetRolloverSuppressed()
{
    BSAutoSpinLock locker(&lock);
    return RolloverSuppressed_OptionalValue_AlignedBuffer;
}
}   // namespace ns_HUDQuickContainerDataModel_GetRolloverSuppressed

// @f4 0x140a932e0  game/interface/hud/HUDQuickContainerDataModel.cpp:1372
namespace ns_HUDQuickContainerDataModel_GetPipboyActive {
void BSSpinLock_Lock(BSSpinLock* lock, uint32_t flags);

struct HUDQuickContainerDataModel {
    uint8_t unk000[0x1a0];
    uint8_t IsPipboyActive_EventDataStruct_OptionalValue_AlignedBuffer;
    uint8_t IsPipboyActive_EventDataStruct_OptionalValue_hasValue;
    uint8_t unk1a2[0x1a4 - 0x1a2];
    BSSpinLock lock;
    bool GetPipboyActive();
};

bool HUDQuickContainerDataModel::GetPipboyActive()
{
    BSSpinLock* lock = &this->lock;
    BSSpinLock_Lock(lock, 0);

    bool result = false;
    if (IsPipboyActive_EventDataStruct_OptionalValue_hasValue != 0)
    {
        result = (IsPipboyActive_EventDataStruct_OptionalValue_AlignedBuffer == 1);
    }

    if (lock != 0)
    {
        uint32_t current = lock->lockCount;
        uint32_t remaining = current - 1;
        if (remaining == 0)
        {
            lock->owningThread = remaining;
            _mm_mfence();
            _InterlockedCompareExchange((long*)&lock->lockCount, remaining, current);
        }
        else
        {
            _InterlockedDecrement((long*)&lock->lockCount);
        }
    }

    return result;
}
}   // namespace ns_HUDQuickContainerDataModel_GetPipboyActive

// @f4 0x140a93360  game/interface/hud/HUDQuickContainerDataModel.cpp:200
namespace ns_IsContainerLocked {
class TESObjectREFR; // src: PDB 1.10.155
class TESKey;        // src: PDB 1.10.155
struct REFR_LOCK;    // src: PDB 1.10.155


// src: PDB 1.10.155
struct ExtraLock : BSExtraData
{
	REFR_LOCK* pLock;
};

// src: PDB 1.10.155
struct REFR_LOCK
{
	uint8_t cBaseLevel;
	TESKey* pKey;
	char cFlags;
	uint32_t uiNumTries;
};

// TESObjectREFR::GetExtraLock // src: PDB 1.10.155
ExtraLock* TESObjectREFR_GetExtraLock_TESObjectREFR_ExtraData_2(TESObjectREFR* arContainerRef);
// TESObjectREFR::GetLock // src: PDB 1.10.155
REFR_LOCK* TESObjectREFR_GetLock(TESObjectREFR* arContainerRef);

// `anonymous namespace'::IsContainerLocked // src: PDB 1.10.155
bool IsContainerLocked(TESObjectREFR* arContainerRef)
{
	REFR_LOCK* pLock;
	if (TESObjectREFR_GetExtraLock_TESObjectREFR_ExtraData_2(arContainerRef) != nullptr)
		pLock = TESObjectREFR_GetExtraLock_TESObjectREFR_ExtraData_2(arContainerRef)->pLock;
	else
		pLock = TESObjectREFR_GetLock(arContainerRef);

	if (pLock != nullptr && (pLock->cFlags & 1) != 0)
		return true;
	return false;
}
}   // namespace ns_IsContainerLocked

// @f4 0x140a933b0  game/interface/hud/HUDQuickContainerDataModel.cpp:213
namespace ns_GetAButtonText {
extern uint64_t take_SC;
extern uint64_t enter_SC;
extern uint64_t talk_SC;
extern uint64_t workshop_SC;
extern uint64_t craft_SC;
extern uint64_t steal_SC;

uint64_t* GetAButtonText(int aeMode)
{
    uint64_t* result = 0;
    switch (aeMode)
    {
    case LOOT:
        result = &take_SC;
        break;
    case POWER_ARMOR:
    case TURRET:
        result = &enter_SC;
        break;
    case TEAMMATE:
        result = &talk_SC;
        break;
    case WORKSHOP:
        result = &workshop_SC;
        break;
    case CRAFTING:
        result = &craft_SC;
        break;
    case STEALING:
    case STEALING_POWER_ARMOR:
        result = &steal_SC;
        break;
    }
    return result;
}
}   // namespace ns_GetAButtonText

// @f4 0x140a93440  game/interface/hud/HUDQuickContainerDataModel.cpp:249
namespace ns_OpenContainer {
struct Object;
struct Type1_e0;
struct Local8;

struct Object
{
	char pad00[0xe0];
	Type1_e0* pe0;
	char pade8[0x18];
	unsigned __int64 u100;
};

struct Type1_e0
{
	char pad00[0x1a];
	unsigned char u1a;
};

struct Local8
{
	char pad00[0x8];
};

unsigned int BGSOpenCloseForm_GetOpenState();
unsigned __int64 TESObjectREFR_GetHandle(Object*, void*);
unsigned __int64 ExtraDataList_SetOpenCloseActivateRef(unsigned __int64, unsigned __int64);
unsigned __int64 BGSOpenCloseForm_SetOpenState(Object*, unsigned char, unsigned int);

unsigned __int64 OpenContainer(Object* apThis)
{
	Local8 kLocal8;
	unsigned __int64 v2;
	v2 = (unsigned __int64)apThis->pe0;
	if (apThis->pe0->u1a == 0x1f)
	{
	unsigned int openState = BGSOpenCloseForm_GetOpenState();
	unsigned int v0 = (unsigned int)openState - 3;
	if ((v0))
	{
	if ((v0 - 1))
	{
	return v0 - 1;
	}
	unsigned __int64 u1002 = apThis->u100;
	unsigned __int64 handle = TESObjectREFR_GetHandle(apThis, &kLocal8);
	unsigned __int64 setOpenCloseActivateRef = ExtraDataList_SetOpenCloseActivateRef(u1002, handle);
	return setOpenCloseActivateRef;
	}
	unsigned __int64 setOpenState = BGSOpenCloseForm_SetOpenState(apThis, 1, 0);
	v2 = setOpenState;
	}
	return v2;
}
}   // namespace ns_OpenContainer

// @f4 0x140a934b0  game/interface/hud/HUDQuickContainerDataModel.cpp:277
namespace ns_CloseContainer {
struct ExtraDataList;
struct TESFurniture;

struct BGSKeywordForm
{
    virtual void Unknown0();
    virtual bool HasKeyword(void* apKeyword, void* apArg);
};

struct TESFurniture
{
    char pad00[0x1a];
    unsigned char cFormType;                     // 0x1a
    char pad1b[0xd8 - 0x1b];
    BGSKeywordForm keywordForm;           // 0xd8
    char pade0[0x178 - 0xe0];
    unsigned char cType;                         // 0x178
};

struct TESObjectREFR
{
    char pad00[0xe0];
    TESFurniture* pObjectReference;    // 0xe0
    char pade8[0x100 - 0xe8];
    ExtraDataList* pExtraList;         // 0x100
};

extern "C" unsigned __int64 pPlayer_2;

extern "C" bool TESObjectREFR_IsFurniture(TESObjectREFR* apRef) throw();
extern "C" int BGSOpenCloseForm_GetOpenState(TESObjectREFR* apRef) throw();
extern "C" void BGSOpenCloseForm_SetOpenState(TESObjectREFR* apRef, bool aOpen, bool aForce) throw();
extern "C" unsigned __int64 TESObjectREFR_GetHandle(TESObjectREFR* apRef, unsigned int* apHandle) throw();
extern "C" void ExtraDataList_SetOpenCloseActivateRef(ExtraDataList* apList, unsigned __int64 aHandle) throw();
extern "C" void* PowerArmor_GetFurnitureKeyword() throw();
extern "C" bool TESFurniture_IsWorkbench(TESFurniture* apFurniture, void* apRef) throw();
extern "C" void TESObjectREFR_ReenableInputForPlayer(void* apPlayer) throw();

void CloseContainer(TESObjectREFR* arContainer) // src: PC_PDB_2019 0x140a934b0
{
    TESFurniture* pObjectReference =
        TESObjectREFR_IsFurniture(arContainer) ? arContainer->pObjectReference : nullptr;
    ExtraDataList* pPtr;
    unsigned int handle;

    if (arContainer->pObjectReference->cFormType == 31)
    {
        switch (BGSOpenCloseForm_GetOpenState(arContainer))
        {
        case 1:
            BGSOpenCloseForm_SetOpenState(arContainer, false, false);
            return;
        case 2:
            pPtr = arContainer->pExtraList;
            ExtraDataList_SetOpenCloseActivateRef(pPtr, TESObjectREFR_GetHandle(arContainer, &handle));
            return;
        }
    }
    else if (pObjectReference != nullptr)
    {
        if (pObjectReference->keywordForm.HasKeyword(PowerArmor_GetFurnitureKeyword(), nullptr)
            || (TESFurniture_IsWorkbench(pObjectReference, nullptr) && pObjectReference->cType == 8))
        {
            TESObjectREFR_ReenableInputForPlayer((void*)pPlayer_2);
        }
    }
}
}   // namespace ns_CloseContainer

// @f4 0x140a93730  game/interface/hud/HUDQuickContainerDataModel.cpp:443
namespace ns_HUDQuickContainerDataModel_lambda_fd9b4f0c_operator_call {
class CopySource;
struct CopyResult;

void HUDQuickContainerDataModel_lambda_9da4e5f4_operator_call(CopySource* source, CopyResult* out);  // fills the result from the source

// src: reasoned name. Holds the source.
struct CopySourceHolder {
    CopySource* source;  // 00
};

// src: reasoned name (one instance of a by-value getter). Fills out from the held source and returns it.
CopyResult* HUDQuickContainerDataModel_lambda_fd9b4f0c_operator_call(const CopySourceHolder* holder, CopyResult* out)
{
    HUDQuickContainerDataModel_lambda_9da4e5f4_operator_call(holder->source, out);
    return out;
}
}   // namespace ns_HUDQuickContainerDataModel_lambda_fd9b4f0c_operator_call

// @f4 0x140a93760  game/interface/hud/HUDQuickContainerDataModel.cpp:454
namespace ns_HUDQuickContainerDataModel_lambda_4b60d288_operator_call {
inline long AtomicDecrementXadd(volatile long* v) { long count = _InterlockedExchangeAdd(v, -1) - 1; return count; }

struct BSPointerHandle
{
    BSPointerHandle(const BSPointerHandle& aRhs) throw() : uiHandle(aRhs.uiHandle) {}
    BSPointerHandle& operator=(const BSPointerHandle& aRhs) throw() { uiHandle = aRhs.uiHandle; return *this; }

    uint32_t uiHandle;
};

template <class T>
class BSTOptional
{
public:
    BSTOptional& operator=(const T& aValue) throw()
    {
        if (bHasValue)
            Value = aValue;
        else
        {
            new (&Value) T(aValue);
            bHasValue = true;
        }
        return *this;
    }

    T Value;
    bool bHasValue;
};


struct TESBoundObject
{
    char pad[0x1a];
    uint8_t cFormType;               // 0x1a
};

struct Reference
{
    char pad00[0x20];
    RefBase ref;      // 0x20
    char pad30[0xe0 - 0x30];
    TESBoundObject* info;       // 0xe0
};

struct BSPointerHandle;
struct TESObjectREFR
{
    BSPointerHandle TESObjectREFR_GetHandle();
};

struct Lambda
{
    BSPointerHandle HUDQuickContainerDataModel_lambda_9da4e5f4_operator_call() const;
};

struct Cache
{
    BSTOptional<BSPointerHandle> handle;  // 0x00
    Lambda* getter;                                   // 0x08
};

void BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(const BSPointerHandle* handle, Reference** reference);
TESObjectREFR* Workshop_GetWorkshop(Reference* reference);
bool TESObjectREFR_IsActivationBlocked(TESObjectREFR* part);
bool TESFurniture_IsWorkbench(TESBoundObject* info, void* arg);

// src: PC_PDB_2019 0x140a93760 (HUDQuickContainerDataModel.cpp lambda operator())
struct Getter
{
    Cache* cache;

    BSPointerHandle HUDQuickContainerDataModel_lambda_4b60d288_operator_call() const;
};

BSPointerHandle Getter::HUDQuickContainerDataModel_lambda_4b60d288_operator_call() const
{
    Cache* c = cache;
    if (!c->handle.bHasValue)
    {
        BSPointerHandle handle = c->getter->HUDQuickContainerDataModel_lambda_9da4e5f4_operator_call();
        c->handle = handle;
    }
    BSPointerHandle result(c->handle.Value);
    Reference* spcontainer = 0;
    BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(&result, &spcontainer);
    Reference* ref = spcontainer;
    if (ref->info->cFormType == 0x2a)
    {
        TESObjectREFR* part = Workshop_GetWorkshop(ref);
        if (part && !TESObjectREFR_IsActivationBlocked(part) && ref->info && TESFurniture_IsWorkbench(ref->info, 0))
        {
            result = part->TESObjectREFR_GetHandle();
        }
    }
    RefBase* r = &ref->ref;
    if ((AtomicDecrementXadd(&r->refCount) & 0x3ff) == 0)
        r->Destroy();
    return result;
}
}   // namespace ns_HUDQuickContainerDataModel_lambda_4b60d288_operator_call

// @f4 0x140a93850  game/interface/hud/HUDQuickContainerDataModel.cpp:473
namespace ns_HUDQuickContainerDataModel_lambda_a98a829f_operator_call {
class CopySource;
struct CopyResult;

void HUDQuickContainerDataModel_lambda_4b60d288_operator_call(CopySource* source, CopyResult* out);  // fills the result from the source

// src: reasoned name. Holds the source.
struct CopySourceHolder {
    CopySource* source;  // 00
};

// src: reasoned name (one instance of a by-value getter). Fills out from the held source and returns it.
CopyResult* HUDQuickContainerDataModel_lambda_a98a829f_operator_call(const CopySourceHolder* holder, CopyResult* out)
{
    HUDQuickContainerDataModel_lambda_4b60d288_operator_call(holder->source, out);
    return out;
}
}   // namespace ns_HUDQuickContainerDataModel_lambda_a98a829f_operator_call

// @f4 0x140a93880  game/interface/hud/HUDQuickContainerDataModel.cpp:475
namespace ns_HUDQuickContainerDataModel_lambda_170b21ea_operator_call {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    Object2* m0;
};

struct Object2
{
    int m0;
    unsigned char m4;
    uint8_t pad5[0x3];
    void* m8;
};

struct Object3
{
    void* m0;
};

void BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(void*, void*);
void HUDQuickContainerDataModel_lambda_9da4e5f4_operator_call(void*, void*);

void* HUDQuickContainerDataModel_lambda_170b21ea_operator_call(Object* apArg1, Object3* apArg2)
{
    int tmp;
    Object2* value = apArg1->m0;
    if (value->m4 == 0)
    {
        HUDQuickContainerDataModel_lambda_9da4e5f4_operator_call(value->m8, &tmp);
        if (value->m4 == 0)
        {
            (&value->m0)[0] = tmp;
            value->m4 = 1;
        }
        else
        {
            (&value->m0)[0] = tmp;
        }
    }
    apArg2->m0 = 0;
    BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(value, apArg2);
    return apArg2;
}
}   // namespace ns_HUDQuickContainerDataModel_lambda_170b21ea_operator_call

// @f4 0x140a93930  game/interface/hud/HUDQuickContainerDataModel.cpp:477
namespace ns_HUDQuickContainerDataModel_lambda_7c8da3a7_operator_call {
struct Object;
struct Object2;
struct Object3;
struct Object5;

struct Object
{
    void* m0;
    Object3* m8;
    void* m10;
    Object5* m18;
};

struct Object2
{
    void* m0;
};

struct Object3
{
    uint8_t m0;
    uint8_t m1;
    uint8_t pad2[0x6];
    void* m8;
};

struct Object5
{
    uint32_t m0;
    uint8_t m4;
    uint8_t pad5[0x3];
    void* m8;
};

bool HUDQuickContainerDataModel_ShouldOpenQuickContainer(void*, void*);
void HUDQuickContainerDataModel_lambda_9da4e5f4_operator_call(void*, void*);
Object2* BSTCachedCalculation_lambda_170b21ea_operator_call(void*);

bool HUDQuickContainerDataModel_lambda_7c8da3a7_operator_call(Object* apArg1)
{
    int tmp;
    int tmp2;
    if (BSTCachedCalculation_lambda_170b21ea_operator_call(apArg1->m0)->m0 != 0)
    {
        Object3* value4 = apArg1->m8;
        if (value4->m1 == 0)
        {
            (&value4->m0)[0] = *(uint8_t*)((uint8_t*)value4->m8 + 0x118);
            value4->m1 = 1;
        }
        if (value4->m0 == 0)
        {
            Object5* value6 = apArg1->m18;
            if (value6->m4 == 0)
            {
                Object5* value5 = value6;
                HUDQuickContainerDataModel_lambda_9da4e5f4_operator_call(value5->m8, &tmp);
                int result = (&tmp)[0];
                if (value5->m4 == 0)
                {
                    (&value5->m0)[0] = result;
                    value5->m4 = 1;
                    value6 = value5;
                }
                else
                {
                    (&value5->m0)[0] = result;
                }
            }
            tmp2 = value6->m0;
            if (HUDQuickContainerDataModel_ShouldOpenQuickContainer(apArg1->m10, &tmp2))
            {
                return true;
            }
        }
    }
    return false;
}
}   // namespace ns_HUDQuickContainerDataModel_lambda_7c8da3a7_operator_call

// @f4 0x140a939e0  game/interface/hud/HUDQuickContainerDataModel.cpp:478
namespace ns_HUDQuickContainerDataModel_lambda_af2669b5_operator_call {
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

// src: reasoned name. An object with a flag byte at +0x100 kept under its spin lock at +0x108.
struct LockedFlagOwner_108_100 {
    char unk000[0x100];
    bool flag;  // 100
    char unk101[0x7];
    BSSpinLock lock;  // 108
};

// src: reasoned name. A functor holding the object.
struct LockedFlagReader_108_100 {
    LockedFlagOwner_108_100* owner;  // 00
};

// src: reasoned name (one instance of a functor template). Reads the owner's flag under its lock.
bool HUDQuickContainerDataModel_lambda_af2669b5_operator_call(LockedFlagReader_108_100* reader)
{
    LockedFlagOwner_108_100* owner = reader->owner;
    BSAutoSpinLock locker(&owner->lock);
    return owner->flag;
}
}   // namespace ns_HUDQuickContainerDataModel_lambda_af2669b5_operator_call

// @f4 0x140a93a60  game/interface/hud/HUDQuickContainerDataModel.cpp:479
namespace ns_HUDQuickContainerDataModel_lambda_b5a70c2f_operator_call {
struct CopiedValue;

// src: reasoned name. A source whose value is at +0x48.
struct ValueSource {
    char unk00[0x48];
    char value[1];  // 48
};

void QuickContainerStateData_ctor(CopiedValue* out, const void* value);  // builds the result from the value

// src: reasoned name. Holds the source.
struct ValueSourceHolder {
    ValueSource* source;  // 00
};

// src: reasoned name (one instance of a by-value getter). Builds out from the held source's value and returns it.
CopiedValue* HUDQuickContainerDataModel_lambda_b5a70c2f_operator_call(const ValueSourceHolder* holder, CopiedValue* out)
{
    QuickContainerStateData_ctor(out, holder->source->value);
    return out;
}
}   // namespace ns_HUDQuickContainerDataModel_lambda_b5a70c2f_operator_call

// @f4 0x140a93aa0  game/interface/hud/HUDQuickContainerDataModel.cpp:480
namespace ns_HUDQuickContainerDataModel_lambda_d5b6c110_operator_call {
extern "C" void* BSTCachedCalculation_lambda_b5a70c2f_operator_call(void* self);

struct Cls {
    void* unk00;
};

struct Out {
    uint32_t value;
};

extern "C" Out* HUDQuickContainerDataModel_lambda_d5b6c110_operator_call(Cls* self, Out* out)
{
    void* p = BSTCachedCalculation_lambda_b5a70c2f_operator_call(self->unk00);
    std::atomic_signal_fence(std::memory_order_seq_cst);
    uint32_t v = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(p) + 0x88);
    out->value = v;
    return out;
}
}   // namespace ns_HUDQuickContainerDataModel_lambda_d5b6c110_operator_call

// @f4 0x140a93af0  game/interface/hud/HUDQuickContainerDataModel.cpp:481
namespace ns_HUDQuickContainerDataModel_lambda_f37007fb_operator_call {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    Object3* m0;
    Object2* m8;
};

struct Object2
{
    int m0;
    unsigned char m4;
    uint8_t pad5[0x3];
    void* m8;
};

struct Object3
{
    int m0;
    unsigned char m4;
    uint8_t pad5[0x3];
    void* m8;
};

struct Object4
{
    uint8_t pad0[0x88];
    int m88;
};

void HUDQuickContainerDataModel_lambda_9da4e5f4_operator_call(void*, void*);
Object4* BSTCachedCalculation_lambda_b5a70c2f_operator_call(void*);

bool HUDQuickContainerDataModel_lambda_f37007fb_operator_call(Object* apArg1)
{
    int tmp;
    Object2* value3 = apArg1->m8;
    if (apArg1->m8->m4 == 0)
    {
        Object2* value = apArg1->m8;
        HUDQuickContainerDataModel_lambda_9da4e5f4_operator_call(apArg1->m8->m8, &tmp);
        int result = *(int*)((uint8_t*)&tmp + 0);
        if (value->m4 == 0)
        {
            (&value->m0)[0] = result;
            value->m4 = 1;
        }
        else
        {
            (&value->m0)[0] = result;
        }
        value3 = value;
    }
    Object3* value7 = apArg1->m0;
    if (apArg1->m0->m4 == 0)
    {
        Object3* value4 = apArg1->m0;
        Object4* result2 = BSTCachedCalculation_lambda_b5a70c2f_operator_call(apArg1->m0->m8);
        if (value4->m4 == 0)
        {
            (&value4->m0)[0] = result2->m88;
            value4->m4 = 1;
        }
        else
        {
            (&value4->m0)[0] = result2->m88;
        }
        value7 = value4;
    }
    return (value7->m0 != value3->m0);
}
}   // namespace ns_HUDQuickContainerDataModel_lambda_f37007fb_operator_call

// @f4 0x140a93b80  game/interface/hud/HUDQuickContainerDataModel.cpp:482
namespace ns_HUDQuickContainerDataModel_lambda_148fcaf6_operator_call {
extern "C" void* BSTCachedCalculation_lambda_b5a70c2f_operator_call(void* self);

struct Cls {
    void* unk00;
};

struct Field {
    uint8_t unk00[0x8c];
    uint32_t value;
};

extern "C" uint32_t* HUDQuickContainerDataModel_lambda_148fcaf6_operator_call(Cls* self, uint32_t* out)
{
    Field* p = static_cast<Field*>(BSTCachedCalculation_lambda_b5a70c2f_operator_call(self->unk00));
    std::atomic_signal_fence(std::memory_order_seq_cst);
    uint32_t v = p->value;
    *out = v;
    return out;
}
}   // namespace ns_HUDQuickContainerDataModel_lambda_148fcaf6_operator_call

// @f4 0x140a93bd0  game/interface/hud/HUDQuickContainerDataModel.cpp:483
namespace ns_HUDQuickContainerDataModel_lambda_b0e581fc_operator_call {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    Object4* m0;
    Object2* m8;
};

struct Object2
{
    int m0;
    unsigned char m4;
    uint8_t pad5[0x3];
    void* m8;
};

struct Object3
{
    uint8_t pad0[0x8c];
    int m8c;
};

struct Object4
{
    int m0;
    unsigned char m4;
    uint8_t pad5[0x3];
    void* m8;
};

void HUDQuickContainerDataModel_lambda_4b60d288_operator_call(void*, void*);
Object3* BSTCachedCalculation_lambda_b5a70c2f_operator_call(void*);

bool HUDQuickContainerDataModel_lambda_b0e581fc_operator_call(Object* apArg1)
{
    int tmp;
    Object2* value4 = apArg1->m8;
    if (apArg1->m8->m4 == 0)
    {
        Object2* value = apArg1->m8;
        Object3* result = BSTCachedCalculation_lambda_b5a70c2f_operator_call(apArg1->m8->m8);
        if (value->m4 == 0)
        {
            (&value->m0)[0] = result->m8c;
            value->m4 = 1;
        }
        else
        {
            (&value->m0)[0] = result->m8c;
        }
        value4 = value;
    }
    Object4* value7 = apArg1->m0;
    if (apArg1->m0->m4 == 0)
    {
        Object4* value5 = apArg1->m0;
        HUDQuickContainerDataModel_lambda_4b60d288_operator_call(apArg1->m0->m8, &tmp);
        if (value5->m4 == 0)
        {
            (&value5->m0)[0] = tmp;
            value5->m4 = 1;
        }
        else
        {
            (&value5->m0)[0] = tmp;
        }
        value7 = value5;
    }
    return (value7->m0 != value4->m0);
}
}   // namespace ns_HUDQuickContainerDataModel_lambda_b0e581fc_operator_call

// @f4 0x140a93c60  game/interface/hud/HUDQuickContainerDataModel.cpp:484
namespace ns_HUDQuickContainerDataModel_lambda_0caff04b_operator_call {
// The cached type descriptor of the lazily initialised value.  src: reasoned name
struct TypeDescriptor {
    uint8_t m_pad00[0x88];
    uint32_t m_field88;  // +0x88
};

// The source the descriptor is resolved from.  src: reasoned name
struct DescriptorSource {
    uint8_t m_pad00[0x08];
};

// The lazily initialised state.  src: reasoned name
struct CachedState {
    uint32_t m_value;            // +0x00
    uint8_t m_ready;             // +0x04
    uint8_t m_pad05[3];
    DescriptorSource* m_source;  // +0x08
};

// The wrapper holding the state pointer.  src: reasoned name
struct StateWrapper {
    CachedState* m_state;  // +0x00
};

// Resolves the source to its type descriptor.  src: traced callee
extern "C" TypeDescriptor* BSTCachedCalculation_lambda_b5a70c2f_operator_call(DescriptorSource* source);
// Looks the value up for the state into the caller's slot.  src: traced callee
extern "C" void BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(CachedState* state, void** out);

// Returns the cached value for the state, resolving its type on first use.
// src: reasoned name
void** GetCachedValue(StateWrapper* wrapper, void** out)
{
    CachedState* state = wrapper->m_state;

    if (state->m_ready == 0) {
        uint32_t& value = BSTCachedCalculation_lambda_b5a70c2f_operator_call(state->m_source)->m_field88;
        state->m_value = value;
        if (state->m_ready == 0)
            state->m_ready = 1;
    }

    *out = 0;
    BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(state, out);

    return out;
}
}   // namespace ns_HUDQuickContainerDataModel_lambda_0caff04b_operator_call

// @f4 0x140a93ce0  game/interface/hud/HUDQuickContainerDataModel.cpp:485
namespace ns_HUDQuickContainerDataModel_lambda_0bc2ddee_operator_call {
struct Object;
struct Type1_0;
struct Result1;

struct Object
{
	Type1_0* p0;
	unsigned __int64 u8;
};

struct Member8_Type1_0
{
	char data[0x8];
};

struct Type1_0
{
	unsigned char u0;
	unsigned char u1;
	char pad02[0x6];
	Member8_Type1_0 k8;
};

struct Membera0_Result1
{
	char data[0x8];
};

struct Result1
{
	char pad00[0xa0];
	Membera0_Result1 ka0;
};

unsigned char HUDQuickContainerDataModel_lambda_af2669b5_operator_call(void*);
Result1* BSTCachedCalculation_lambda_b5a70c2f_operator_call(unsigned __int64);
unsigned int BSFixedStringCS_QLength(void*);

unsigned char HUDQuickContainerDataModel_lambda_0bc2ddee_operator_call(Object* apThis)
{
	Type1_0* v0 = apThis->p0;
	if (!v0->u1)
	{
	unsigned char r0 = HUDQuickContainerDataModel_lambda_af2669b5_operator_call(&v0->k8);
	v0->u0 = (unsigned char)r0;
	if (!v0->u1)
	{
	v0->u1 = 1;
	}
	}
	if (v0->u0)
	{
	Result1* r1 = BSTCachedCalculation_lambda_b5a70c2f_operator_call(apThis->u8);
	unsigned int ka02 = BSFixedStringCS_QLength(&r1->ka0);
	if ((unsigned int)ka02)
	{
	return 1;
	}
	}
	return 0;
}
}   // namespace ns_HUDQuickContainerDataModel_lambda_0bc2ddee_operator_call

// @f4 0x140a93d70  game/interface/hud/HUDQuickContainerDataModel.cpp:486
namespace ns_HUDQuickContainerDataModel_lambda_92bc267e_operator_call {
extern "C" bool HUDQuickContainerDataModel_lambda_af2669b5_operator_call(void* self);
extern "C" bool HUDQuickContainerDataModel_lambda_7c8da3a7_operator_call(void* self);

struct Cls {
    void* unk00;
    void* unk08;
};

struct Node {
    uint8_t flag0;
    uint8_t flag1;
    uint8_t unk02[6];
    uint8_t unk08[1];
};

extern "C" bool HUDQuickContainerDataModel_lambda_92bc267e_operator_call(Cls* self)
{
    Node* a = static_cast<Node*>(self->unk00);
    if (a->flag1 == 0) {
        bool r = HUDQuickContainerDataModel_lambda_af2669b5_operator_call(a->unk08);
        a->flag0 = r;
        if (a->flag1 == 0) {
            a->flag1 = 1;
        }
    }
    Node* b = static_cast<Node*>(self->unk08);
    if (b->flag1 == 0) {
        bool r = HUDQuickContainerDataModel_lambda_7c8da3a7_operator_call(b->unk08);
        b->flag0 = r;
        if (b->flag1 == 0) {
            b->flag1 = 1;
        }
    }
    return a->flag0 != b->flag0;
}
}   // namespace ns_HUDQuickContainerDataModel_lambda_92bc267e_operator_call

// @f4 0x140a93e00  game/interface/hud/HUDQuickContainerDataModel.cpp:491
namespace ns_HUDQuickContainerDataModel_lambda_1f69866f_operator_call {
class GlobalCallTarget;
class GlobalCallValue;

extern GlobalCallTarget* BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;  // the target of the call

GlobalCallValue* InterfaceStrings_QSitWaitMenu(void* first, void* second);   // makes the value from the arguments
void UI_GetMenuOpen_BSFixedString(GlobalCallTarget* target, GlobalCallValue* value);  // the call

// src: reasoned name (one instance of a forwarding template). Makes the value from the arguments and passes it to
// 0x142042160 on the global target (read before the first call).
void HUDQuickContainerDataModel_lambda_1f69866f_operator_call(void* first, void* second)
{
    GlobalCallTarget* target = BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;
    UI_GetMenuOpen_BSFixedString(target, InterfaceStrings_QSitWaitMenu(first, second));
}
}   // namespace ns_HUDQuickContainerDataModel_lambda_1f69866f_operator_call

// @f4 0x140a93e30  game/interface/hud/HUDQuickContainerDataModel.cpp:491
namespace ns_HUDQuickContainerDataModel_lambda_1f69866f_helper_func_cdecl {
class GlobalCallTarget;
class GlobalCallValue;

extern GlobalCallTarget* BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;  // the target of the call

GlobalCallValue* InterfaceStrings_QSitWaitMenu(void* first, void* second);   // makes the value from the arguments
void UI_GetMenuOpen_BSFixedString(GlobalCallTarget* target, GlobalCallValue* value);  // the call

// src: reasoned name (one instance of a forwarding template). Makes the value from the arguments and passes it to
// 0x142042160 on the global target (read before the first call).
void HUDQuickContainerDataModel_lambda_1f69866f_helper_func_cdecl(void* first, void* second)
{
    GlobalCallTarget* target = BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;
    UI_GetMenuOpen_BSFixedString(target, InterfaceStrings_QSitWaitMenu(first, second));
}
}   // namespace ns_HUDQuickContainerDataModel_lambda_1f69866f_helper_func_cdecl

// @f4 0x140a93e90  game/interface/hud/HUDQuickContainerDataModel.cpp:492
namespace ns_HUDQuickContainerDataModel_lambda_8bbd63e6_operator_call {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct Object
{
    Object2* m0; // +0x0
    Object3* m8; // +0x8
    void* m10; // +0x10
};

struct Object2
{
    unsigned char m0; // +0x0
    unsigned char m1; // +0x1
    uint8_t pad2[0x6];
    unsigned char m8; // +0x8
};

struct Object3
{
    int m0; // +0x0
    unsigned char m4; // +0x4
    uint8_t pad5[0x3];
    Object4* m8; // +0x8
};

struct Object4
{
    uint8_t pad0[0x88];
    int m88; // +0x88
};

struct Object5
{
    unsigned char m0; // +0x0
};

unsigned char HUDQuickContainerDataModel_lambda_7c8da3a7_operator_call(void*);
Object5* BSTCachedCalculation_lambda_1f69866f_operator_call(void*, void*);

// src: PC_PDB_2019 names this a lambda's operator(), which has no name a source can spell, so the placeholder stays
bool HUDQuickContainerDataModel_lambda_8bbd63e6_operator_call(Object* apArg1)
{
    Object2* value2 = apArg1->m0;
    if (apArg1->m0->m1 == 0)
    {
        Object2* value = apArg1->m0;
        value->m0 = HUDQuickContainerDataModel_lambda_7c8da3a7_operator_call(&apArg1->m0->m8);
        if (value->m1 == 0)
        {
            value->m1 = 1;
        }
        value2 = value;
    }
    if (value2->m0 != 0)
    {
        Object3* value6 = apArg1->m8;
        if (apArg1->m8->m4 == 0)
        {
            Object3* value3 = apArg1->m8;
            apArg1->m8->m0 = apArg1->m8->m8->m88;
            value3->m4 = 1;
            value6 = value3;
        }
        if (value6->m0 == 2 && (BSTCachedCalculation_lambda_1f69866f_operator_call(apArg1->m10, value6))->m0 == 0)
        {
            return true;
        }
    }
    return false;
}
}   // namespace ns_HUDQuickContainerDataModel_lambda_8bbd63e6_operator_call

// @f4 0x140a93f20  game/interface/hud/HUDQuickContainerDataModel.cpp:493
namespace ns_HUDQuickContainerDataModel_lambda_02b2de47_operator_call {
// solved-twin starting_draft (f4decomp maintainers), ported by TW-twin-1 (kylechoidev)

// Returns a copy of the info block (+0x20) of the first entry in the referenced small array (BSTSmallArray layout:
// top bit of the capacity word marks the inline buffer): its BSString text (set via BSStringT_char_1_DynamicMemoryManagementPol_Set, "" when empty),
// counted object, value and flag. Real names unknown.

extern const char str_empty[];   // ""

// src: modding community (BSStringT<char>)
struct LocalBSString
{
    LocalBSString(const LocalBSString& other) : data(0), length(0), capacity(0)
    {
        BSStringT_char_1_DynamicMemoryManagementPol_Set(other.data ? other.data : str_empty, 0);
    }
    void BSStringT_char_1_DynamicMemoryManagementPol_Set(const char* text, uint32_t length) throw();

    char* data;         // 00
    uint16_t length;    // 08
    uint16_t capacity;  // 0a
};

// src: Gamebryo (NiRefObject)
struct LocalNiRefObject
{
    void* vtable;                 // 00
    volatile long m_uiRefCount;   // 08
};

// src: Gamebryo (NiPointer<T> copy)
struct LocalNiPointer
{
    LocalNiPointer(const LocalNiPointer& other) : m_pObject(other.m_pObject)
    {
        if (other.m_pObject)
            _InterlockedIncrement(&other.m_pObject->m_uiRefCount);
    }

    LocalNiRefObject* m_pObject;
};

struct Info
{
    LocalBSString text;          // 00
    LocalNiPointer object;       // 10
    uint32_t value;                  // 18
    bool flag;                       // 1c
};

struct Entry
{
    char unk00[0x20];
    Info info;              // 20
};

struct EntrySmallArray
{
    const Entry& front() const
    {
        const Entry* items = (capacity & 0x80000000) ? (const Entry*)local : (const Entry*)heap;
        return items[0];
    }

    uint32_t capacity;   // 00
    union
    {
        void* heap;      // 08
        char local[8];
    };
};

struct Owner
{
    Info GetFirstInfo() const;

    EntrySmallArray* entries;   // 00
};

Info Owner::GetFirstInfo() const
{
    return entries->front().info;
}
}   // namespace ns_HUDQuickContainerDataModel_lambda_02b2de47_operator_call

// @f4 0x140a93fb0  game/interface/hud/HUDQuickContainerDataModel.cpp:494
namespace ns_HUDQuickContainerDataModel_lambda_b11b1b1d_operator_call {
class NameKeyFB0;
const char** BSTCachedCalculation_lambda_02b2de47_operator_call(NameKeyFB0* key);  // the name slot for the key

extern const char str_empty[];  // the empty text

// src: reasoned name. Returns the held key's name, or the empty text.
const char* HUDQuickContainerDataModel_lambda_b11b1b1d_operator_call(NameKeyFB0* const* holder)
{
    const char* name = *BSTCachedCalculation_lambda_02b2de47_operator_call(*holder);
    const char* result = str_empty;
    if (name) {
        result = name;
    }
    return result;
}
}   // namespace ns_HUDQuickContainerDataModel_lambda_b11b1b1d_operator_call

// @f4 0x140a94000  game/interface/hud/HUDQuickContainerDataModel.cpp:495
namespace ns_HUDQuickContainerDataModel_lambda_37a85bee_operator_call {
struct FeatureControls;
struct PanelState;

extern FeatureControls* BSTSingletonSDMBase_pinstanceS_BSInputEnableManager;
bool BSInputEnableManager_UserEventEnabled(FeatureControls* controls, uint32_t featureMask);

struct PanelOptions
{
    const char* label;
    uint32_t labelCapacity;
    void* presentation;
    uint32_t flags;
    bool enabled;
};

const PanelOptions* BSTCachedCalculation_lambda_02b2de47_operator_call(PanelState* state);

struct CachedAvailability
{
    bool available;
    bool initialized;

    void Set(bool value)
    {
        available = value;
        if (!initialized)
            initialized = true;
    }
};

struct PanelAvailability
{
    CachedAvailability* feature;
    PanelState* panel;
};

bool HUDQuickContainerDataModel_lambda_37a85bee_operator_call(PanelAvailability* state)
{
    CachedAvailability* feature = state->feature;
    if (!feature->initialized)
        feature->Set(BSInputEnableManager_UserEventEnabled(BSTSingletonSDMBase_pinstanceS_BSInputEnableManager, 0xc));

    if (feature->available && BSTCachedCalculation_lambda_02b2de47_operator_call(state->panel)->enabled)
        return true;
    return false;
}
}   // namespace ns_HUDQuickContainerDataModel_lambda_37a85bee_operator_call

// @f4 0x140a940a0  game/interface/hud/HUDQuickContainerDataModel.cpp:501
namespace ns_HUDQuickContainerDataModel_lambda_c31f32b3_operator_call {
struct FlagSlot {
    uint8_t value;
    uint8_t ready;
    uint8_t pad2[6];
    uint8_t payload;
};

unsigned char HUDQuickContainerDataModel_lambda_92bc267e_operator_call(uint8_t* payload);
unsigned char HUDQuickContainerDataModel_lambda_af2669b5_operator_call(uint8_t* payload);
unsigned char HUDQuickContainerDataModel_lambda_7c8da3a7_operator_call(uint8_t* payload);
unsigned char HUDQuickContainerDataModel_lambda_f37007fb_operator_call(uint8_t* payload);
unsigned char HUDQuickContainerDataModel_lambda_b0e581fc_operator_call(uint8_t* payload);

// Evaluates five cached flags, computing each once. src: reasoned from the ready byte and the short-circuit.
class FlagSet {
public:
    FlagSlot* first;
    FlagSlot* second;
    FlagSlot* third;
    FlagSlot* fourth;
    FlagSlot* fifth;
    bool HUDQuickContainerDataModel_lambda_c31f32b3_operator_call();
};

bool FlagSet::HUDQuickContainerDataModel_lambda_c31f32b3_operator_call() {
    FlagSlot* slot = first;
    if (slot->ready == 0) {
        slot->value = HUDQuickContainerDataModel_lambda_92bc267e_operator_call(&slot->payload);
        if (slot->ready == 0)
            slot->ready = 1;
    }
    if (slot->value != 0)
        goto found;

    slot = second;
    if (slot->ready == 0) {
        slot->value = HUDQuickContainerDataModel_lambda_af2669b5_operator_call(&slot->payload);
        if (slot->ready == 0)
            slot->ready = 1;
    }
    if (slot->value == 0)
        goto missing;

    slot = third;
    if (slot->ready == 0) {
        slot->value = HUDQuickContainerDataModel_lambda_7c8da3a7_operator_call(&slot->payload);
        if (slot->ready == 0)
            slot->ready = 1;
    }
    if (slot->value == 0)
        goto missing;

    slot = fourth;
    if (slot->ready == 0) {
        slot->value = HUDQuickContainerDataModel_lambda_f37007fb_operator_call(&slot->payload);
        if (slot->ready == 0)
            slot->ready = 1;
    }
    if (slot->value != 0)
        goto found;

    slot = fifth;
    if (slot->ready == 0) {
        slot->value = HUDQuickContainerDataModel_lambda_b0e581fc_operator_call(&slot->payload);
        if (slot->ready == 0)
            slot->ready = 1;
    }
    if (slot->value != 0)
        goto found;
missing:
    return false;
found:
    return true;
}
}   // namespace ns_HUDQuickContainerDataModel_lambda_c31f32b3_operator_call

// @f4 0x140a941b0  game/interface/hud/HUDQuickContainerDataModel.cpp:522
namespace ns_HUDQuickContainerDataModel_lambda_ed4f5924_operator_call {
extern "C" bool HUDQuickContainerDataModel_lambda_0bc2ddee_operator_call(void* self);
extern "C" bool HUDQuickContainerDataModel_lambda_8bbd63e6_operator_call(void* self);

struct Cls {
    void* unk00;
    void* unk08;
};

struct Node {
    uint8_t flag0;
    uint8_t flag1;
    uint8_t unk02[6];
    uint8_t unk08[1];
};

extern "C" bool HUDQuickContainerDataModel_lambda_ed4f5924_operator_call(Cls* self)
{
    Node* a = static_cast<Node*>(self->unk00);
    if (a->flag1 == 0) {
        bool r = HUDQuickContainerDataModel_lambda_0bc2ddee_operator_call(a->unk08);
        a->flag0 = r;
        if (a->flag1 == 0) {
            a->flag1 = 1;
        }
    }
    Node* b = static_cast<Node*>(self->unk08);
    if (b->flag1 == 0) {
        bool r = HUDQuickContainerDataModel_lambda_8bbd63e6_operator_call(b->unk08);
        b->flag0 = r;
        if (b->flag1 == 0) {
            b->flag1 = 1;
        }
    }
    return a->flag0 != b->flag0;
}
}   // namespace ns_HUDQuickContainerDataModel_lambda_ed4f5924_operator_call

// @f4 0x140a94240  game/interface/hud/HUDQuickContainerDataModel.cpp:523
extern "C" unsigned char HUDQuickContainerDataModel_lambda_c31f32b3_operator_call(void*);
extern "C" unsigned char HUDQuickContainerDataModel_lambda_8bbd63e6_operator_call(void*);
extern "C" unsigned char HUDQuickContainerDataModel_lambda_ed4f5924_operator_call(void*);
unsigned char HUDQuickContainerDataModel_lambda_85629900_operator_call(void* self) {

    unsigned char* node = (unsigned char*)*(void**)self;
    if (!node[1]) {
        node[0] = HUDQuickContainerDataModel_lambda_c31f32b3_operator_call(node + 8);
        if (!node[1]) node[1] = 1;
    }
    unsigned char* target;
    if (node[0]) {
        target = (unsigned char*)*(void**)((char*)self + 8);
        if (!target[1]) target[0] = HUDQuickContainerDataModel_lambda_8bbd63e6_operator_call(target + 8);
    } else {
        target = (unsigned char*)*(void**)((char*)self + 0x10);
        if (!target[1]) target[0] = HUDQuickContainerDataModel_lambda_ed4f5924_operator_call(target + 8);
    }
    if (!target[1]) target[1] = 1;
    return target[0];
}

// @f4 0x140a942e0  game/interface/hud/HUDQuickContainerDataModel.cpp:536
namespace ns_HUDQuickContainerDataModel_lambda_9dd40702_operator_call {
class LinkKey2E0;
class LinkValue2E0;

// src: reasoned name. A pair: the target and the key whose slot is looked up.
struct LinkPair2E0 {
    void* target;      // 00
    LinkKey2E0* key;   // 08
};

LinkValue2E0** BSTCachedCalculation_lambda_170b21ea_operator_call(LinkKey2E0* key);  // the slot for the key
void HUDQuickContainerDataModel_CalculateMode(void* target, LinkValue2E0* value);  // the call

// src: reasoned name. Passes what the key's slot holds to 0x140a91cd0 with the target.
void HUDQuickContainerDataModel_lambda_9dd40702_operator_call(LinkPair2E0* pair)
{
    HUDQuickContainerDataModel_CalculateMode(pair->target, *BSTCachedCalculation_lambda_170b21ea_operator_call(pair->key));
}
}   // namespace ns_HUDQuickContainerDataModel_lambda_9dd40702_operator_call

// @f4 0x140a94320  game/interface/hud/HUDQuickContainerDataModel.cpp:537
namespace ns_HUDQuickContainerDataModel_lambda_db61711d_operator_call {
extern "C" void* BSTCachedCalculation_lambda_170b21ea_operator_call(void* self);
extern "C" uint32_t HUDQuickContainerDataModel_CalculateMode(void* self, void* arg);
extern "C" void* GetAButtonText(uint32_t index);
extern "C" void BSFixedStringCS_ctor_2(void* self, void* arg);

struct Cls {
    uint32_t value;
    uint8_t initialized;
    uint8_t unk_field_1[3];
    void* unk08;
    void* unk10;
};

extern "C" void* HUDQuickContainerDataModel_lambda_db61711d_operator_call(Cls** self, void* arg)
{
    Cls* obj = *self;
    if (obj->initialized == 0) {
        void* p = BSTCachedCalculation_lambda_170b21ea_operator_call(obj->unk10);
        uint32_t v = HUDQuickContainerDataModel_CalculateMode(obj->unk08, *static_cast<void**>(p));
        obj->value = v;
        if (obj->initialized == 0) {
            obj->initialized = 1;
        }
    }
    void* r = GetAButtonText(obj->value);
    BSFixedStringCS_ctor_2(arg, r);
    return arg;
}
}   // namespace ns_HUDQuickContainerDataModel_lambda_db61711d_operator_call

// @f4 0x140a94390  game/interface/hud/HUDQuickContainerDataModel.cpp:538
namespace ns_HUDQuickContainerDataModel_lambda_1881dc9e_operator_call {
extern "C" void* BSTCachedCalculation_lambda_170b21ea_operator_call(void* self);
extern "C" void* TESObjectREFR_GetExtraLock_TESObjectREFR_ExtraData_2(void* self);
extern "C" void* TESObjectREFR_GetLock(void* self);

extern "C" bool HUDQuickContainerDataModel_lambda_1881dc9e_operator_call(void* self)
{
    void* a = BSTCachedCalculation_lambda_170b21ea_operator_call(*reinterpret_cast<void**>(self));
    void* b = *reinterpret_cast<void**>(a);
    void* r = TESObjectREFR_GetExtraLock_TESObjectREFR_ExtraData_2(b);
    void* p;
    if (r != nullptr) {
        p = *reinterpret_cast<void**>(static_cast<uint8_t*>(TESObjectREFR_GetExtraLock_TESObjectREFR_ExtraData_2(b)) + 0x18);
    } else {
        p = TESObjectREFR_GetLock(b);
    }
    if (p != nullptr && (*(static_cast<uint8_t*>(p) + 0x10) & 1) != 0) {
        return true;
    }
    return false;
}
}   // namespace ns_HUDQuickContainerDataModel_lambda_1881dc9e_operator_call

// @f4 0x140a94400  game/interface/hud/HUDQuickContainerDataModel.cpp:539
namespace ns_HUDQuickContainerDataModel_lambda_9477ea5c_operator_call {
class ChainKey;
class ChainLink;
class ChainTarget;

ChainLink* BSTCachedCalculation_lambda_170b21ea_operator_call(ChainKey* key);    // finds the link for the key
void* TESObjectREFR_GetDisplayFullName(ChainTarget* target);  // works on the link's target

// src: reasoned name. Holds a chain key.
struct ChainHolder {
    ChainKey* key;  // 00
};

// src: reasoned name. A link whose first field is its target.
class ChainLink {
public:
    ChainTarget* target;  // 00
};

// src: reasoned name (one instance of a forwarding template). Looks up the held key's link and forwards its target.
void* HUDQuickContainerDataModel_lambda_9477ea5c_operator_call(const ChainHolder* holder)
{
    return TESObjectREFR_GetDisplayFullName(BSTCachedCalculation_lambda_170b21ea_operator_call(holder->key)->target);
}
}   // namespace ns_HUDQuickContainerDataModel_lambda_9477ea5c_operator_call

// @f4 0x140a94440  game/interface/hud/HUDQuickContainerDataModel.cpp:540
namespace ns_HUDQuickContainerDataModel_lambda_9be08046_operator_call {
// src: PC_PDB_2019 0x140a94440 (declaration types; members are read and written at byte offsets)

struct ExtraDataList;

// reference whose extra data list holds the dropped items
struct Ref
{
    uint8_t pad0[0x100];
    ExtraDataList* extraList;  // 100
};

// lazily resolved reference handle; the getter returns itself
struct LazyRef
{
    Ref* ref;  // 00
};

struct Owner
{
    void* vtbl;                  // 00
    uint64_t lazyRef;            // 08
};

// functor handed to the dropped-item walk: target reference and the "added anything" flag
struct DroppedItemFunctor
{
    DroppedItemFunctor(Ref* a_ref, bool* a_added) : ref(a_ref), added(a_added) {}
    Ref* ref;  // 00
    bool* added;         // 08
};

LazyRef* BSTCachedCalculation_lambda_170b21ea_operator_call(uint64_t);
void ExtraDataList_ForEachDroppedItem_lambda_bba0e22e(ExtraDataList*, const DroppedItemFunctor&);

inline bool AddDroppedItems(Ref* a_ref)
{
    bool added = false;
    ExtraDataList_ForEachDroppedItem_lambda_bba0e22e(a_ref->extraList, DroppedItemFunctor(a_ref, &added));
    return added;
}

bool HUDQuickContainerDataModel_lambda_9be08046_operator_call(Owner* self)
{
    return AddDroppedItems(BSTCachedCalculation_lambda_170b21ea_operator_call(self->lazyRef)->ref);
}
}   // namespace ns_HUDQuickContainerDataModel_lambda_9be08046_operator_call

// @f4 0x140a944a0  game/interface/hud/HUDQuickContainerDataModel.cpp:541
namespace ns_HUDQuickContainerDataModel_lambda_b56a7b69_operator_call {
class ByteLookupKey;

// src: reasoned name. The record the lookup returns; the test reads its byte at +0xb2.
struct ByteLookupRecord {
    char unk00[0xb2];
    bool value;  // b2
};

ByteLookupRecord* BSTCachedCalculation_lambda_b5a70c2f_operator_call(ByteLookupKey* key);  // finds the record for the key

// src: reasoned name (one instance of a getter template). Looks the held key up and returns the record's flag.
bool HUDQuickContainerDataModel_lambda_b56a7b69_operator_call(ByteLookupKey** holder)
{
    return BSTCachedCalculation_lambda_b5a70c2f_operator_call(*holder)->value;
}
}   // namespace ns_HUDQuickContainerDataModel_lambda_b56a7b69_operator_call

// @f4 0x140a944e0  game/interface/hud/HUDQuickContainerDataModel.cpp:542
namespace ns_HUDQuickContainerDataModel_lambda_e659b711_operator_call {
// addr: 0x140a944e0
// src: reasoned, PC_PDB_2019 0x140a944e0
// <lambda_e659b7110c1769d5847a9e0dd511195a>::operator()
// HUDQuickContainerDataModel: combines four lazily evaluated, cached conditions.

struct CachedBool
{
    bool value;
    bool hasValue;

    void Assign(bool v) {
        if (hasValue) {
            value = v;
        } else {
            new (&value) bool(v);
            hasValue = true;
        }
    }
};

struct ItemList;

struct QuickContainerEntry
{
    uint8_t pad0[0x100];
    ItemList* list;
};

struct ItemCheck
{
    QuickContainerEntry* entry;
    bool* found;

    ItemCheck(QuickContainerEntry* e, bool* f) : entry(e), found(f) {}
};

struct ItemState
{
    uint8_t pad0[0xb2];
    bool enabled;
};

extern "C" bool HUDQuickContainerDataModel_lambda_c31f32b3_operator_call(void*);
extern "C" bool HUDQuickContainerDataModel_lambda_af2669b5_operator_call(void*);
extern "C" QuickContainerEntry** BSTCachedCalculation_lambda_170b21ea_operator_call(void*);
extern "C" void ExtraDataList_ForEachDroppedItem_lambda_bba0e22e(ItemList*, const ItemCheck&);
extern "C" ItemState* BSTCachedCalculation_lambda_b5a70c2f_operator_call(void*);

struct CalcA
{
    CachedBool cache;
    uint8_t pad2[0x6];
    uint8_t capture[1];

    bool& GetA() {
        if (!cache.hasValue)
            cache.Assign(HUDQuickContainerDataModel_lambda_c31f32b3_operator_call(capture));
        return cache.value;
    }
    bool& GetC() {
        if (!cache.hasValue)
            cache.Assign(HUDQuickContainerDataModel_lambda_af2669b5_operator_call(capture));
        return cache.value;
    }
};

inline bool HasQuickItems(QuickContainerEntry* entry)
{
    bool found = false;
    ExtraDataList_ForEachDroppedItem_lambda_bba0e22e(entry->list, ItemCheck(entry, &found));
    return found;
}

struct CalcB
{
    CachedBool cache;
    uint8_t pad2[0xe];
    void* source;
};

struct CalcD
{
    CachedBool cache;
    uint8_t pad2[0x6];
    void* source;

    bool& Get() {
        if (!cache.hasValue)
            cache.Assign(BSTCachedCalculation_lambda_b5a70c2f_operator_call(source)->enabled);
        return cache.value;
    }
};

struct QuickContainerLambda
{
    CalcA* a;
    CalcB* b;
    CalcA* c;
    CalcD* d;

    bool HUDQuickContainerDataModel_lambda_e659b711_operator_call();
};

bool QuickContainerLambda::HUDQuickContainerDataModel_lambda_e659b711_operator_call()
{
    bool result;
    if (a->GetA())
    {
        CalcB* second = b;
        if (!second->cache.hasValue)
        {
            second->cache.value = HasQuickItems(*BSTCachedCalculation_lambda_170b21ea_operator_call(second->source));
            if (!second->cache.hasValue)
                second->cache.hasValue = true;
        }
        result = second->cache.value;
    }
    else
    {
        result = c->GetC() && d->Get();
    }
    return result;
}
}   // namespace ns_HUDQuickContainerDataModel_lambda_e659b711_operator_call

// @f4 0x140a945f0  game/interface/hud/HUDQuickContainerDataModel.cpp:545
namespace ns_HUDQuickContainerDataModel_lambda_db78e9c7_operator_call {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

struct Object;
struct PlayerCharacter;
struct Object3;

struct Object
{
    void* m0; // +0x0
};

struct PlayerCharacter
{
    virtual void vf0();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void vf5();
    virtual void vf6();
    virtual void InitializeData();
    virtual void ClearData();
    virtual void Load();
    virtual void LoadPartial();
    virtual void LoadEdit();
    virtual void CreateDuplicateForm();
    virtual void AddChange();
    virtual void RemoveChange();
    virtual void FindInFileFast();
    virtual void CheckSaveGame();
    virtual void SaveGame();
    virtual void LoadGame();
    virtual void InitLoadGame();
    virtual void FinishLoadGame();
    virtual void Revert();
    virtual void InitItemImpl();
    virtual void GetRevertFile();
    virtual void GetDescriptionOwnerFile();
    virtual void GetSavedFormType();
    virtual void GetFormDetailedString();
    virtual void GetKnown();
    virtual void GetRandomAnim();
    virtual void GetPlayable();
    virtual void IsHeadingMarker();
    virtual void IsHeadtrackMarker();
    virtual void GetDangerous();
    virtual void QHasCurrents();
    virtual void GetObstacle();
    virtual void QIsLODLandObject();
    virtual void GetOnLocalMap();
    virtual void GetMustUpdate();
    virtual void SetOnLocalMap();
    virtual void GetIgnoredBySandbox();
    virtual void SetDelete();
    virtual void SetAltered();
    virtual void SaveObjectBound();
    virtual void LoadObjectBound();
    virtual void SavePreviewTransform();
    virtual void LoadPreviewTransform();
    virtual void IsBoundObject();
    virtual void IsObject();
    virtual void IsMagicItem();
    virtual void IsWater();
    virtual void vf50();
    virtual void vf51();
    virtual void GetRefCount();
    virtual void GetTextForParsedSubTag();
    virtual void Copy();
    virtual void BelongsInGroup();
    virtual void CreateGroupData();
    virtual void GetFormEditorIDLength();
    virtual void GetFormEditorID();
    virtual void SetFormEditorID();
    virtual void IsParentForm();
    virtual void IsParentFormTree();
    virtual void IsFormTypeChild();
    virtual void LoopingActivate();
    virtual void Activate();
    virtual void SetFormID();
    virtual void GetObjectTypeName();
    virtual void QAvailableInGame();
    virtual void GetObjectTemplate();
    virtual void GetPreviewTransform();
    virtual void GetSoundTagComponent();
    virtual void GetFilledSlots();
    virtual void GetFilledSlotsImpl();
    virtual void GetDesirability();
    virtual void Predestroy();
    virtual void PreModelLoaderQueueing();
    virtual void vf76();
    virtual void vf77();
    virtual void IsTalking();
    virtual void ForceEditorLocation();
    virtual void Update3DPosition();
    virtual void UpdateSoundCallBack();
    virtual void SetDialoguewithPlayer();
    virtual void AddDynamicIdleCRC();
    virtual void GetPreviousDynamicIdleCRCS();
    virtual void GetFullLODRef();
    virtual void SetFullLODRef();
    virtual void GetSequencer();
    virtual void QCanUpdateSync();
    virtual void GetAllowPromoteToPersistent();
    virtual void DoesFloat();
    virtual void CheckForCurrentAliasPackage();
    virtual void GetCurrentScene();
    virtual void SetCurrentScene();
    virtual void UpdateInDialogue();
    virtual void GetExclusiveBranch();
    virtual void SetExclusiveBranch();
    virtual void StopCurrentDialogue();
    virtual void FadeCurrentDialogue();
    virtual void PauseCurrentDialogue();
    virtual void ResumeCurrentDialogue();
    virtual void SetActorCause();
    virtual void GetActorCause();
    virtual void GetActorWidthOrRefDiameter();
    virtual void GetActorHeightOrRefBound();
    virtual void GetStartingAngle();
    virtual void GetStartingLocation();
    virtual void SetStartingPosition();
    virtual void UpdateRefLight();
    virtual void RemoveItem();
    virtual void AddWornOutfitImpl();
    virtual void AddWornItem();
    virtual void vf112();
    virtual void vf113();
    virtual void SetEquipStateLocked();
    virtual void SendContainerChangedEvent();
    virtual void UnequipArmorFromSlot();
    virtual void RemoveAllObjectsWorn();
    virtual void PostRemoveWornObject();
    virtual void Set3DUpdateFlag();
    virtual void ClearAll3DUpdateFlags();
    virtual void AdjustItemWeight();
    virtual void AddObjecttoContainer();
    virtual void GetLookingAtLocation();
    virtual void GetMagicCaster();
    virtual void GetMagicTarget();
    virtual void IsChild();
    virtual void GetTemplateActorBase();
    virtual void SetTemplateActorBase();
    virtual void GetFaceNodeSkinned();
    virtual void GetFaceNode();
    virtual void ClampToGround();
    virtual void DetachHavok();
    virtual void InitHavok();
    virtual void Load3D();
    virtual void Release3DRelatedData();
    virtual void Set3D();
    virtual void ShouldBackgroundClone();
    virtual void IsReadyForAttach();
    virtual void vf139();
    virtual void vf140();
    virtual void GetFullyLoaded3D();
    virtual void Is3rdPersonVisible();
    virtual void PopulateGraphProjectsToLoad();
    virtual void GetTESModel();
    virtual void GetVisualsRace();
    virtual void GetPhysicsTransform();
    virtual void GetBoundMin();
    virtual void GetBoundMax();
    virtual void GetBehaviorRootNameOverrides();
    virtual void GetBehaviorRootNameReplacement();
    virtual void GetBehaviorRootData();
    virtual void OnHeadInitialized();
    virtual void InitNonNPCAnimation();
    virtual void CheckAndFixSkinAndBoneOrder();
    virtual void ModifyAnimationUpdateData();
    virtual void ShouldSaveAnimationOnUnloading();
    virtual void ShouldSaveAnimationOnSaving();
    virtual void ShouldPerformRevert();
    virtual void UpdateAnimation();
    virtual void CollectPickNodes();
    virtual void vf161();
    virtual void vf162();
    virtual void GetCurrentBiped();
    virtual void SetBiped();
    virtual void AttachWeapon();
    virtual void RemoveWeapon();
    virtual void CreateInventoryList();
    virtual void DestroyInventoryList();
    virtual void SetRunsInLow();
    virtual void SetObjectReference();
    virtual void MoveHavok();
    virtual void GetLinearVelocity();
    virtual void ApplyMovementDelta();
    virtual void SetActionComplete();
    virtual void SetMovementComplete();
    virtual void Disable();
    virtual void ResetInventory();
    virtual void GetCurrent3D();
    virtual void vf179();
    virtual void vf180();
    virtual void vf181();
    virtual void vf182();
    virtual void OnAddCellPerformQueueReference();
    virtual void DoMoveToHigh();
    virtual void TryMoveToMiddleLow();
    virtual void TryChangeSkyCellActorsProcessLevel();
    virtual void SetDisplayGeometry();
    virtual void TryUpdateActorLastSeenTime();
    virtual void SaveGameTest();
    virtual void GetSaveParentCell();
    virtual void SetParentCell();
    virtual void IsDead();
    virtual void ProcessInWater();
    virtual void ApplyCurrent();
    virtual void GetDecalGroup();
    virtual void InitDefaultWornImpl();
    virtual void HasKeywordHelper();
    virtual void PlayPickUpSound();
    virtual void GetHeading();
    virtual void SetAvoidanceDisabled();
    virtual void DrawWeaponMagicHands();
    virtual void SetPosition();
    virtual void KillDying();
    virtual void Resurrect();
    virtual void PutActorInChairBedQuick();
    virtual void PutActorOnMountQuick();
    virtual void Update();
    virtual void UpdateNoAI();
    virtual void UpdateMotionDrivenState();
    virtual void UpdateCharacterControllerSimulationSettings();
    virtual void PotentiallyFixRagdollState();
    virtual void UpdateNonRenderSafe();
    virtual void ShouldHandleEquipNow();
    virtual void SetCrimeGoldValue();
    virtual void ModCrimeGoldValue();
    virtual void RemoveCrimeGoldValue();
    virtual void GetCrimeGoldValue();
    virtual void GoToPrison();
    virtual void ServePrisonTime();
    virtual void PayFine();
    virtual void GetCurrentEyeLevel();
    virtual void SetInDialoguewithPlayer();
    virtual void GetCannibal();
    virtual void SetCannibal();
    virtual void GetVampireFeed();
    virtual void SetVampireFeed();
    virtual void InitiateVampireFeedPackage();
    virtual void InitiateCannibalPackage();
    virtual void GetEyeHeading();
    virtual void GetEyeAngles();
    virtual void GetEyeVector();
    virtual void SetRefraction();
    virtual void GetAcrobatics();
    virtual void Get3DUpdateFlag();
    virtual void DropObject();
    virtual void PickUpObject();
    virtual void AttachArrow();
    virtual void DetachArrow();
    virtual void ReloadWeapon();
    virtual void UseAmmo();
    virtual void CalculateCachedOwnerIsInCombatantFaction();
    virtual void GetCombatGroup();
    virtual void SetCombatGroup();
    virtual void CheckValidTarget();
    virtual void InitiateDialogue();
    virtual void EndDialogue();
    virtual void SetUpTalkingActivatorActor();
    virtual void InitiateFlee();
    virtual void InitiateGetUpPackage();
    virtual void PutCreatedPackage();
    virtual void UpdateAlpha();
    virtual void SetAlpha();
    virtual void GetAlpha();
    virtual unsigned char IsInCombat();
};

struct Object3
{
    void* m0; // +0x0
};

extern PlayerCharacter* pPlayer_2;
unsigned char TESFurniture_CanUseForCombat(void*);
unsigned char TESObjectREFR_IsFurniture(void*);
Object3* BSTCachedCalculation_lambda_170b21ea_operator_call(void*);

// src: PC_PDB_2019 names this a lambda's operator(), which has no name a source can spell, so the placeholder stays
bool HUDQuickContainerDataModel_lambda_db78e9c7_operator_call(Object* apArg1)
{
    void* value = apArg1->m0;
    if (((pPlayer_2->IsInCombat() != 0 && BSTCachedCalculation_lambda_170b21ea_operator_call(value)->m0 != 0) && TESObjectREFR_IsFurniture(BSTCachedCalculation_lambda_170b21ea_operator_call(value)->m0) != 0) && TESFurniture_CanUseForCombat(BSTCachedCalculation_lambda_170b21ea_operator_call(apArg1->m0)->m0) == 0)
    {
        return true;
    }
    return false;
}
}   // namespace ns_HUDQuickContainerDataModel_lambda_db78e9c7_operator_call

// @f4 0x140a94850  game/interface/hud/HUDQuickContainerDataModel.cpp:614
namespace ns_HUDQuickContainerDataModel_lambda_7fcb73db_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSInputEnableManager;
int BSInputEnableManager_UserEventEnabled(void* source, int mode);

struct ThreadState
{
    uint8_t unk00;
    uint8_t unk01;
};

struct Queue
{
    uint8_t unk00[0x80];
    int enabled;
};

struct Owner
{
    uint8_t unk00[0x10];
    int* counters;
};

struct Handle
{
    Queue* queue;
    ThreadState* state;
};

int HUDQuickContainerDataModel_lambda_7fcb73db_operator_call(Handle* handle)
{
    Queue* queue = handle->queue;
    if (queue->enabled != 0)
    {
        ThreadState* state = handle->state;
        if (state->unk01 == 0)
        {
            uint8_t result = (uint8_t)BSInputEnableManager_UserEventEnabled(BSTSingletonSDMBase_pinstanceS_BSInputEnableManager, 0xc);
            state->unk00 = result;
            if (state->unk01 == 0)
                state->unk01 = 1;
        }

        if (state->unk00 != 0)
        {
            int* counters = (int*)((Owner*)handle)->counters;
            return counters[0x274 / 4] - counters[0x270 / 4];
        }
    }

    return -1;
}
}   // namespace ns_HUDQuickContainerDataModel_lambda_7fcb73db_operator_call

// @f4 0x140a948f0  game/interface/hud/HUDQuickContainerDataModel.cpp:618
namespace ns_HUDQuickContainerDataModel_lambda_8f1d8f8f_operator_call {
// A lazily evaluated flag with its initialisation state.  src: reasoned name
struct LazyFlag {
    uint8_t value;    // +0x00
    uint8_t ready;    // +0x01
    char pad02[0x06];
    char payload;     // +0x08
};

// The state block cleared at the end.  src: reasoned name
struct RunState {
    char pad00[0x282];
    uint8_t pending;  // +0x282
};

// The object evaluated here.  src: reasoned name
struct RunInfo {
    char pad00[0xb7];
    uint8_t flag;     // +0xb7
};

// The owner of the lazily evaluated flags.  src: reasoned name
struct RunOwner {
    LazyFlag* first;    // +0x00
    LazyFlag* second;   // +0x08
    void* extra;        // +0x10
    RunState* state;    // +0x18
};

uint8_t HUDQuickContainerDataModel_lambda_c31f32b3_operator_call(void* payload);
uint8_t HUDQuickContainerDataModel_lambda_af2669b5_operator_call(void* payload);
RunInfo* BSTCachedCalculation_lambda_b5a70c2f_operator_call(void* object);

// Evaluates one lazy flag, computing it on first use.  src: reasoned name
static inline uint8_t Evaluate(LazyFlag* flag, uint8_t (*compute)(void*))
{
    if (!flag->ready) {
        flag->value = compute(&flag->payload);
        if (!flag->ready)
            flag->ready = 1;
    }
    return flag->value;
}

// Tells whether the run should continue, clearing the pending bit.  src: reasoned name
bool HUDQuickContainerDataModel_lambda_8f1d8f8f_operator_call(RunOwner* self)
{
    bool result;

    if (Evaluate(self->first, HUDQuickContainerDataModel_lambda_c31f32b3_operator_call) != 0)
        goto fail;
    if (Evaluate(self->second, HUDQuickContainerDataModel_lambda_af2669b5_operator_call) != 0 && BSTCachedCalculation_lambda_b5a70c2f_operator_call(self->extra)->flag != 0)
        goto succeed;
    if (self->state->pending == 0)
        goto fail;

succeed:
    result = true;
    goto done;

fail:
    result = false;

done:
    self->state->pending = 0;
    return result;
}
}   // namespace ns_HUDQuickContainerDataModel_lambda_8f1d8f8f_operator_call

// @f4 0x140a949d0  game/interface/hud/HUDQuickContainerDataModel.cpp:630
namespace ns_HUDQuickContainerDataModel_lambda_e3098e7f_operator_call {
// Item data with size at offset 0x80 // src: PDB 1.10.155
struct ItemData {
    char pad[0x80];
    unsigned int iSize;
};

// State object: result byte, ready byte, then a pointer at offset 8 // src: PDB 1.10.155
struct CachedState {
    char result;
    char ready;
    char pad2[6];
    void* pLock;
};

// Lambda capture for HUDQuickContainerDataModel // src: PDB 1.10.155
struct LambdaCapture {
    CachedState* pState;
    void* pLock;
    ItemData* pItem;
};

extern "C" bool __fastcall HUDQuickContainerDataModel_lambda_af2669b5_operator_call(void*);
extern "C" ItemData* __fastcall BSTCachedCalculation_lambda_b5a70c2f_operator_call(void*);

bool __fastcall HUDQuickContainerDataModel_lambda_e3098e7f_operator_call(LambdaCapture* capture) {
    CachedState* state = capture->pState;
    if (!state->ready) {
        state->result = HUDQuickContainerDataModel_lambda_af2669b5_operator_call(&state->pLock);
        if (!state->ready) {
            state->ready = 1;
        }
    }
    if (state->result) {
        ItemData* calcResult = BSTCachedCalculation_lambda_b5a70c2f_operator_call(capture->pLock);
        if (calcResult->iSize < capture->pItem->iSize) {
            return true;
        }
    }
    return false;
}
}   // namespace ns_HUDQuickContainerDataModel_lambda_e3098e7f_operator_call

// @f4 0x140a94a60  game/interface/hud/HUDQuickContainerDataModel.cpp:631
namespace ns_HUDQuickContainerDataModel_lambda_54702566_operator_call {
struct Object;
struct Type1_0;
struct Type2_8;

struct Object
{
	Type1_0* p0;
	Type2_8* p8;
};

struct Type1_0
{
	char pad00[0x280];
	unsigned char u280;
};

struct Member8_Type2_8
{
	char data[0x8];
};

struct Type2_8
{
	unsigned char u0;
	unsigned char u1;
	char pad02[0x6];
	Member8_Type2_8 k8;
};

unsigned char HUDQuickContainerDataModel_lambda_e3098e7f_operator_call(void*);

unsigned char HUDQuickContainerDataModel_lambda_54702566_operator_call(Object* apThis)
{
	if (!apThis->p0->u280)
	{
	Type2_8* v0 = apThis->p8;
	if (!v0->u1)
	{
	unsigned char r0 = HUDQuickContainerDataModel_lambda_e3098e7f_operator_call(&apThis->p8->k8);
	v0->u0 = (unsigned char)r0;
	if (!v0->u1)
	{
	v0->u1 = 1;
	}
	}
	if (!v0->u0)
	{
	return 0;
	}
	}
	return 1;
}
}   // namespace ns_HUDQuickContainerDataModel_lambda_54702566_operator_call

// @f4 0x140a94b20  game/interface/hud/HUDQuickContainerDataModel.cpp:547
namespace ns_HUDQuickContainerDataModel_lambda_2f38d4d2_operator_call {
// src: reasoned name. Holds a pointer to the object tested.
struct TestedObjectSlot {
    void* object;  // 00
};

TestedObjectSlot* BSTCachedCalculation_lambda_170b21ea_operator_call(void* source);  // the slot for the source
bool TESObjectREFR_IsFurniture(void* object);               // the test

// src: reasoned name. Holds the source.
struct TestedSourceHolder {
    void* source;  // 00
};

// src: reasoned name (one instance of a condition template). Whether the source has an object and it passes the
// test.
bool HUDQuickContainerDataModel_lambda_2f38d4d2_operator_call(TestedSourceHolder* holder)
{
    return BSTCachedCalculation_lambda_170b21ea_operator_call(holder->source)->object && TESObjectREFR_IsFurniture(BSTCachedCalculation_lambda_170b21ea_operator_call(holder->source)->object);
}
}   // namespace ns_HUDQuickContainerDataModel_lambda_2f38d4d2_operator_call

// @f4 0x140a94b70  game/interface/hud/HUDQuickContainerDataModel.cpp:671
namespace ns_HUDQuickContainerDataModel_lambda_c8b619b8_operator_call {
class CheckedForm;

// src: reasoned name. What is checked: a form pointer first.
struct CheckedHolder {
    CheckedForm* form;  // 00
};

bool InventoryUserUIUtils_IsValidItem_uint(CheckedHolder* holder, uint32_t kind);  // the first check
bool TESContainer_IsGold(CheckedForm* form);                      // the second check

// src: reasoned name (one instance of a template; the first parameter is unused). Whether either check passes.
bool HUDQuickContainerDataModel_lambda_c8b619b8_operator_call(void* owner, CheckedHolder* arItem, uint32_t auiStackID)
{
    if (InventoryUserUIUtils_IsValidItem_uint(arItem, auiStackID) || TESContainer_IsGold(arItem->form)) {
        return true;
    }
    return false;
}
}   // namespace ns_HUDQuickContainerDataModel_lambda_c8b619b8_operator_call

// @f4 0x140a94bb0  game/interface/hud/HUDQuickContainerDataModel.cpp:673
namespace ns_HUDQuickContainerDataModel_lambda_c8b619b8_helper_func_cdecl {
bool InventoryUserUIUtils_IsValidItem_uint(void* object);  // the first test
bool TESContainer_IsGold(void* target);  // the second test

// src: reasoned name. True when the object passes 0x140aed530 or its target passes 0x14014f320.
bool HUDQuickContainerDataModel_lambda_c8b619b8_helper_func_cdecl(void** arItem)
{
    if (InventoryUserUIUtils_IsValidItem_uint(arItem) || TESContainer_IsGold(*arItem)) {
        return true;
    }
    return false;
}
}   // namespace ns_HUDQuickContainerDataModel_lambda_c8b619b8_helper_func_cdecl

// @f4 0x140a94c10  game/interface/hud/HUDQuickContainerDataModel.cpp:698
namespace ns_HUDQuickContainerDataModel_lambda_9bc426d7_operator_call {
// src: PC_PDB_2019 0x140a94c10 (declaration types; members are read and written at byte offsets)

extern uint8_t BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];
bool BGSInventoryInterface_IsValidHandle(uint8_t*);
uint32_t BSTArrayBase_AddUninitialized(uint8_t*, uint8_t*, uint32_t, uint32_t);

uint32_t HUDQuickContainerDataModel_lambda_9bc426d7_operator_call(uint64_t self, uint64_t arEntry)
{
    uint64_t l18[2];
    bool validHandle;
    uint64_t t1;
    uint32_t t2;
    uint32_t addUninitialized;
    validHandle = BGSInventoryInterface_IsValidHandle((uint8_t*)arEntry);
    if (((uint8_t)validHandle != (uint8_t)0x0)) {
        t1 = *(uint64_t*)((uint8_t*)(uint8_t*)self);
        t2 = *(uint32_t*)((uint8_t*)(uint8_t*)t1 + 0x10);
        *(uint64_t*)(l18) = (uint64_t)BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
        *(uint64_t*)((uint8_t*)l18 + 0x8) = t1;
        addUninitialized = BSTArrayBase_AddUninitialized((uint8_t*)(t1 + (uint64_t)0x18), ((uint8_t*)l18), t2, 8);
        if (((*(uint64_t*)((uint8_t*)(uint8_t*)t1 + 0x8) + ((uint64_t)addUninitialized * (uint64_t)8)) != (uint64_t)0)) {
            *(uint64_t*)((uint8_t*)(uint8_t*)(*(uint64_t*)((uint8_t*)(uint8_t*)t1 + 0x8) + ((uint64_t)addUninitialized * (uint64_t)8))) = arEntry;
            return BSContainer::Continue;
        } else {
            return BSContainer::Continue;
        }
    } else {
        return BSContainer::Continue;
    }
}
}   // namespace ns_HUDQuickContainerDataModel_lambda_9bc426d7_operator_call

// @f4 0x140a94cb0  game/interface/hud/HUDQuickContainerDataModel.cpp:750
namespace ns_HUDQuickContainerDataModel_lambda_bba0e22e_operator_call {
struct Arg1;
struct Localm18;
struct Object;
struct Type3_8;

struct Arg1
{
	char pad00[0x10];
	unsigned int u10;
	char pad14[0xcc];
	unsigned __int64 ue0;
	char pade8[0x18];
	unsigned __int64 u100;
};

struct Localm18
{
	char pad00[0x10];
};

struct Object
{
	unsigned __int64 u0;
	Type3_8* p8;
};

struct Type3_8
{
	unsigned char u0;
};

unsigned char ExtraDataList_GetIsPlayableDroppedWeapon(Arg1*);
void BGSInventoryItem_ctor_ExtraDataList(void*, unsigned __int64, unsigned __int64, unsigned int);
void TESObjectREFR_AddTemporaryInventoryItem(unsigned __int64, void*);
void BGSInventoryItem_dtor(void*);

unsigned int HUDQuickContainerDataModel_lambda_bba0e22e_operator_call(Object* apThis, Arg1* arRef)
{
	Localm18 newItem;
	unsigned char isPlayableDroppedWeapon = ExtraDataList_GetIsPlayableDroppedWeapon(arRef);
	if ((unsigned char)isPlayableDroppedWeapon)
	{
	unsigned int u102 = arRef->u10;
	if (!((unsigned char)(u102 >> 0xb) & 1))
	{
	if (!((unsigned char)(u102 >> 5) & 1))
	{
	BGSInventoryItem_ctor_ExtraDataList(&newItem, arRef->ue0, arRef->u100, 1);
	TESObjectREFR_AddTemporaryInventoryItem(apThis->u0, &newItem);
	apThis->p8->u0 = 1;
	BGSInventoryItem_dtor(&newItem);
	}
	}
	}
	return BSContainer::Continue;
}
}   // namespace ns_HUDQuickContainerDataModel_lambda_bba0e22e_operator_call

// @f4 0x140a94d50  game/interface/hud/HUDQuickContainerDataModel.cpp:952
namespace ns_HUDQuickContainerDataModel_lambda_511d3e05_operator_call {
struct Object;
struct Arg1;

struct Object
{
	unsigned __int64 u0;
};

struct Arg1
{
	unsigned __int64 u0;
};

void BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(unsigned __int64);

Arg1* HUDQuickContainerDataModel_lambda_511d3e05_operator_call(Object* apThis, Arg1* apArg1)
{
	unsigned __int64 v0 = apThis->u0;
	apArg1->u0 = 0;
	BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(v0);
	return apArg1;
}
}   // namespace ns_HUDQuickContainerDataModel_lambda_511d3e05_operator_call

// @f4 0x140a94e10  game/interface/hud/HUDQuickContainerDataModel.cpp:960
namespace ns_HUDQuickContainerDataModel_lambda_5a817d1a_operator_call {
class LookupKey4E10;
void** BSTCachedCalculation_lambda_511d3e05_operator_call(LookupKey4E10* key);  // the slot for the key
void* TESObjectREFR_HasContainer(void* object);  // what the object refers to

// src: reasoned name. Whether the object in the held key's slot refers to something.
bool HUDQuickContainerDataModel_lambda_5a817d1a_operator_call(LookupKey4E10* const* holder)
{
    return TESObjectREFR_HasContainer(*BSTCachedCalculation_lambda_511d3e05_operator_call(*holder)) != 0;
}
}   // namespace ns_HUDQuickContainerDataModel_lambda_5a817d1a_operator_call

// @f4 0x140a94ec0  game/interface/hud/HUDQuickContainerDataModel.cpp:966
namespace ns_HUDQuickContainerDataModel_lambda_f3285d06_operator_call {
struct Object;
struct Result1;

struct Object
{
	unsigned __int64 u0;
};

struct Result1
{
	unsigned __int64 u0;
};

extern unsigned __int64 pPlayer_2;
unsigned __int64 PlayerCharacter_GetActorDoingPlayerCommand(unsigned __int64);
Result1* BSTCachedCalculation_lambda_511d3e05_operator_call(unsigned __int64);
unsigned char PlayerCharacter_CloseEnoughForPlayerToActivate(unsigned __int64, unsigned __int64);

unsigned char HUDQuickContainerDataModel_lambda_f3285d06_operator_call(Object* apThis)
{
	unsigned __int64 actorDoingPlayerCommand = PlayerCharacter_GetActorDoingPlayerCommand(pPlayer_2);
	if (actorDoingPlayerCommand)
	{
	Result1* r1 = BSTCachedCalculation_lambda_511d3e05_operator_call(apThis->u0);
	unsigned char r2 = PlayerCharacter_CloseEnoughForPlayerToActivate(pPlayer_2, r1->u0);
	unsigned __int64 v0 = r2;
	if (!(unsigned char)v0)
	{
	return 1;
	}
	}
	return 0;
}
}   // namespace ns_HUDQuickContainerDataModel_lambda_f3285d06_operator_call

// @f4 0x140a94f20  game/interface/hud/HUDQuickContainerDataModel.cpp:969
namespace ns_HUDQuickContainerDataModel_lambda_fe182d9d_operator_call {
extern void* pPlayer_2;

extern "C" void* BSTCachedCalculation_lambda_511d3e05_operator_call(void* value) throw();
extern "C" void* PowerArmor_GetFurnitureKeyword() throw();
extern "C" bool TESObjectREFR_HasUsersOtherThan(void* refr, void* actor, bool check) throw();

struct QuickContainerFilter
{
    uint8_t pad00[8];
    bool (*matches)(void* self, void* keyword, bool allow);
};

struct QuickContainerEntry
{
    void* object;
    uint8_t pad08[0x48];
    QuickContainerFilter* filter;
};

struct QuickContainerLambda
{
    void* source;
    bool operator()() const throw();
};

// src: PC_PDB_2019 0x140a94f20
bool QuickContainerLambda::operator()() const throw()
{
    QuickContainerEntry* entry = (QuickContainerEntry*)BSTCachedCalculation_lambda_511d3e05_operator_call(source);
    QuickContainerEntry* object = (QuickContainerEntry*)entry->object;
    QuickContainerFilter* filter = object->filter;
    void* keyword = PowerArmor_GetFurnitureKeyword();
    if (filter->matches((uint8_t*)object + 0x50, keyword, false))
    {
        void* actor = pPlayer_2;
        void* refr = *(void**)BSTCachedCalculation_lambda_511d3e05_operator_call(source);
        if (TESObjectREFR_HasUsersOtherThan(refr, actor, false))
        {
            return true;
        }
    }
    return false;
}
}   // namespace ns_HUDQuickContainerDataModel_lambda_fe182d9d_operator_call

// @f4 0x140a94ff0  game/interface/hud/HUDQuickContainerDataModel.cpp:977
namespace ns_HUDQuickContainerDataModel_lambda_88e080b2_operator_call {
class ChainKey;
class ChainLink;
class ChainTarget;

ChainLink* BSTCachedCalculation_lambda_511d3e05_operator_call(ChainKey* key);    // finds the link for the key
void* TESObjectREFR_IsFurniture(ChainTarget* target);  // works on the link's target

// src: reasoned name. Holds a chain key.
struct ChainHolder {
    ChainKey* key;  // 00
};

// src: reasoned name. A link whose first field is its target.
class ChainLink {
public:
    ChainTarget* target;  // 00
};

// src: reasoned name (one instance of a forwarding template). Looks up the held key's link and forwards its target.
void* HUDQuickContainerDataModel_lambda_88e080b2_operator_call(const ChainHolder* holder)
{
    return TESObjectREFR_IsFurniture(BSTCachedCalculation_lambda_511d3e05_operator_call(holder->key)->target);
}
}   // namespace ns_HUDQuickContainerDataModel_lambda_88e080b2_operator_call

// @f4 0x140a95020  game/interface/hud/HUDQuickContainerDataModel.cpp:979
namespace ns_HUDQuickContainerDataModel_lambda_ea1c383d_operator_call {
struct Object;
struct Result0;
struct Type2_0;
struct Type3_e0;

struct Object
{
	unsigned __int64 u0;
};

struct Result0
{
	Type2_0* p0;
};

struct Type2_0
{
	char pad00[0xe0];
	Type3_e0* pe0;
};

struct Type3_e0
{
	char pad00[0x178];
	unsigned char u178;
};

Result0* BSTCachedCalculation_lambda_511d3e05_operator_call(unsigned __int64);
unsigned char TESFurniture_IsWorkbench(Type3_e0*, unsigned int);

unsigned char HUDQuickContainerDataModel_lambda_ea1c383d_operator_call(Object* apThis)
{
	Result0* r0 = BSTCachedCalculation_lambda_511d3e05_operator_call(apThis->u0);
	Type3_e0* pe02 = r0->p0->pe0;
	unsigned char workbench = TESFurniture_IsWorkbench(pe02, 0);
	unsigned __int64 v1 = workbench;
	if ((unsigned char)v1)
	{
	if (pe02->u178 == 8)
	{
	return 1;
	}
	}
	return 0;
}
}   // namespace ns_HUDQuickContainerDataModel_lambda_ea1c383d_operator_call

// @f4 0x140a95090  game/interface/hud/HUDQuickContainerDataModel.cpp:983
namespace ns_HUDQuickContainerDataModel_lambda_d6589927_operator_call {
uint64_t BSTCachedCalculation_lambda_511d3e05_operator_call(uint64_t);
uint64_t TESObjectREFR_IsFurniture(uint64_t);
uint64_t TESFurniture_IsWorkbench(uint64_t, uint64_t);

uint8_t HUDQuickContainerDataModel_lambda_d6589927_operator_call(uint64_t *self)

{
  char *destination1;
  int64_t value2;
  uint64_t *value3;
  int64_t *value4;
  char value5;

  destination1 = (char *)*self;
  if (destination1[1] == '\0') {
    value3 = (uint64_t *)BSTCachedCalculation_lambda_511d3e05_operator_call((uint64_t)(*(uint64_t *)(destination1 + 8)));
    value5 = (char)(TESObjectREFR_IsFurniture((uint64_t)(*value3)));
    *destination1 = value5;
    if (destination1[1] == '\0') {
      destination1[1] = '\x01';
    }
  }
  if (*destination1 != '\0') {
    value4 = (int64_t *)BSTCachedCalculation_lambda_511d3e05_operator_call((uint64_t)(*(uint64_t *)self[1]));
    value2 = *(int64_t *)(*value4 + 0xe0);
    value5 = (char)(TESFurniture_IsWorkbench((uint64_t)(value2),(uint64_t)(0)));
    if ((value5 != '\0') && (*(char *)(value2 + 0x178) == '\b')) {
      return 1;
    }
  }
  return 0;
}
}   // namespace ns_HUDQuickContainerDataModel_lambda_d6589927_operator_call

// @f4 0x140a95140  game/interface/hud/HUDQuickContainerDataModel.cpp:985
namespace ns_HUDQuickContainerDataModel_lambda_5a6b4f60_operator_call {
struct Object;
struct Result0;
struct Type2_8;

struct Object
{
	unsigned __int64 u0;
	Type2_8* p8;
};

struct Result0
{
	unsigned __int64 u0;
};

struct Member8_Type2_8
{
	char data[0x8];
};

struct Type2_8
{
	unsigned char u0;
	unsigned char u1;
	char pad02[0x6];
	Member8_Type2_8 k8;
};

Result0* BSTCachedCalculation_lambda_511d3e05_operator_call(unsigned __int64);
unsigned char TESObjectREFR_IsActivationBlocked(unsigned __int64);
unsigned char HUDQuickContainerDataModel_lambda_d6589927_operator_call(void*);

unsigned char HUDQuickContainerDataModel_lambda_5a6b4f60_operator_call(Object* apThis)
{
	Result0* r0 = BSTCachedCalculation_lambda_511d3e05_operator_call(apThis->u0);
	unsigned char r1 = TESObjectREFR_IsActivationBlocked(r0->u0);
	if ((unsigned char)r1)
	{
	Type2_8* v0 = apThis->p8;
	if (!v0->u1)
	{
	unsigned char r2 = HUDQuickContainerDataModel_lambda_d6589927_operator_call(&apThis->p8->k8);
	v0->u0 = (unsigned char)r2;
	if (!v0->u1)
	{
	v0->u1 = 1;
	}
	}
	if (!v0->u0)
	{
	return 1;
	}
	}
	return 0;
}
}   // namespace ns_HUDQuickContainerDataModel_lambda_5a6b4f60_operator_call

// @f4 0x140a951b0  game/interface/hud/HUDQuickContainerDataModel.cpp:986
namespace ns_HUDQuickContainerDataModel_lambda_d010c338_operator_call {
// Block whose word at 0x10 carries the flag in bit 23.
struct FlagBlock
{
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t word;  // 0x10
};

FlagBlock** BSTCachedCalculation_lambda_511d3e05_operator_call(void* object);

// Tells whether the flag of the state found through the object's key is set.
bool HUDQuickContainerDataModel_lambda_d010c338_operator_call(void** object)
{
    FlagBlock* block = *BSTCachedCalculation_lambda_511d3e05_operator_call(*object);
    if ((block->word >> 0x17) & 1)
        return true;
    return false;
}
}   // namespace ns_HUDQuickContainerDataModel_lambda_d010c338_operator_call

// @f4 0x140a951f0  game/interface/hud/HUDQuickContainerDataModel.cpp:987
namespace ns_HUDQuickContainerDataModel_lambda_95a50307_operator_call {
class LookupKey;
class LinkedObject;

// src: reasoned name. A record that points at a linked object at +0x100.
struct LinkRecord {
    char unk000[0x100];
    LinkedObject* linked;  // 100
};

// src: reasoned name. What the lookup returns: a pointer to the record.
struct LinkRecordRef {
    LinkRecord* record;
};

LinkRecordRef* BSTCachedCalculation_lambda_511d3e05_operator_call(LookupKey* key);  // finds the record for the key
void* ExtraDataList_IsActivateParentOnly(LinkedObject* object);     // works on the linked object

// src: reasoned name. Holds a lookup key.
struct LookupHolder {
    LookupKey* key;  // 00
};

// src: reasoned name (one instance of a forwarding getter). Forwards the held key's linked object.
void* HUDQuickContainerDataModel_lambda_95a50307_operator_call(const LookupHolder* holder)
{
    return ExtraDataList_IsActivateParentOnly(BSTCachedCalculation_lambda_511d3e05_operator_call(holder->key)->record->linked);
}
}   // namespace ns_HUDQuickContainerDataModel_lambda_95a50307_operator_call

// @f4 0x140a95380  game/interface/hud/HUDQuickContainerDataModel.cpp:1008
namespace ns_HUDQuickContainerDataModel_lambda_5a79f59d_operator_call {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;
struct Object7;
struct Object8;
struct Object9;
struct Object10;
struct Object11;
struct Object12;
struct Object13;
struct Object14;
struct Object15;
struct Object16;

struct Object
{
    Object2* m0; // +0x0
    Object4* m8; // +0x8
    Object5* m10; // +0x10
    Object7* m18; // +0x18
    Object8* m20; // +0x20
    void* m28; // +0x28
    Object11* m30; // +0x30
    Object13* m38; // +0x38
    Object14* m40; // +0x40
    Object15* m48; // +0x48
};

struct Object2
{
    unsigned char m0; // +0x0
    unsigned char m1; // +0x1
};

struct Object3
{
    uint8_t pad0[0x134];
    int m134; // +0x134
    uint8_t pad138[0xbb0];
    int mce8; // +0xce8
};

struct Object4
{
    unsigned char m0; // +0x0
    unsigned char m1; // +0x1
};

struct Object5
{
    unsigned char m0; // +0x0
    unsigned char m1; // +0x1
    uint8_t pad2[0x6];
    void* m8; // +0x8
};

struct Object6
{
    Object12* m0; // +0x0
};

struct Object7
{
    unsigned char m0; // +0x0
    unsigned char m1; // +0x1
    uint8_t pad2[0x6];
    unsigned char m8; // +0x8
};

struct Object8
{
    unsigned char m0; // +0x0
    unsigned char m1; // +0x1
    uint8_t pad2[0x6];
    Object9* m8; // +0x8
};

struct Object9
{
    uint8_t pad0[0x118];
    unsigned char m118; // +0x118
};

struct Object10
{
    unsigned char m0; // +0x0
};

struct Object11
{
    unsigned char m0; // +0x0
    unsigned char m1; // +0x1
    uint8_t pad2[0x6];
    void* m8; // +0x8
};

struct Object12
{
    uint8_t pad0[0x10];
    int m10; // +0x10
    uint8_t pad14[0xec];
    void* m100; // +0x100
};

struct Object13
{
    unsigned char m0; // +0x0
    unsigned char m1; // +0x1
    uint8_t pad2[0x6];
    void* m8; // +0x8
};

struct Object14
{
    unsigned char m0; // +0x0
    unsigned char m1; // +0x1
    uint8_t pad2[0x6];
    void* m8; // +0x8
};

struct Object15
{
    unsigned char m0; // +0x0
    unsigned char m1; // +0x1
    uint8_t pad2[0x6];
    Object16* m8; // +0x8
};

struct Object16
{
    uint8_t pad0[0x250];
    unsigned char m250; // +0x250
};

extern Object3* pPlayer_2;
extern void* BSTSingletonSDMBase_pinstanceS_UIMessageQueue;
unsigned char ExtraDataList_IsActivateParentOnly(void*);
unsigned char HUDQuickContainerDataModel_GetPipboyActive(void*);
unsigned char HUDQuickContainerDataModel_lambda_fe182d9d_operator_call(void*);
Object6* BSTCachedCalculation_lambda_511d3e05_operator_call(void*);
Object10* BSTCachedCalculation_lambda_5a6b4f60_operator_call(void*, void*);
void* PlayerCharacter_GetActorDoingPlayerCommand(void*);
unsigned char PlayerCharacter_CloseEnoughForPlayerToActivate(void*, void*);
unsigned char UIMessageQueue_HasMessage_BSTArray(void*, void*, int);

bool HUDQuickContainerDataModel_lambda_5a79f59d_operator_call(Object* apArg1)
{
    Object2* value4;
    Object2* value;
    unsigned int value2;
    bool value3;
    void* value51;
    Object4* value7;
    Object4* value5;
    bool value6;
    void* value50;
    Object5* value13;
    Object5* value8;
    void* result;
    Object6* result2;
    unsigned char result3;
    void* value48;
    void* value49;
    Object7* value16;
    Object7* value14;
    unsigned char result4;
    void* value46;
    void* value47;
    Object8* value20;
    Object8* value17;
    void* value18;
    int value19;
    void* value44;
    void* value45;
    Object10* result5;
    void* value42;
    void* value43;
    Object11* value26;
    Object11* value22;
    Object6* result6;
    void* value24;
    unsigned int value25;
    void* value40;
    void* value41;
    Object13* value30;
    Object13* value27;
    Object6* result7;
    unsigned char result8;
    void* value38;
    void* value39;
    Object14* value33;
    Object14* value31;
    unsigned char result9;
    void* value37;
    Object15* value36;
    Object15* value34;
    unsigned char result10;
    value4 = apArg1->m0;
    if (apArg1->m0->m1 == 0)
    {
        value = apArg1->m0;
        value2 = (((unsigned int)pPlayer_2->m134 >> 0xe) & 0xf) - 6;
        apArg1->m0->m0 = ((((((unsigned int)pPlayer_2->m134 >> 0xe) & 0xf) - 6) & 0xfffffffd) == 0);
        value3 = ((((((unsigned int)pPlayer_2->m134 >> 0xe) & 0xf) - 6) & 0xfffffffd) == 0);
        value->m1 = 1;
        value4 = value;
    }
    value51 = apArg1;
    if (value4->m0 == 0)
    {
        value7 = apArg1->m8;
        if (apArg1->m8->m1 == 0)
        {
            value5 = apArg1->m8;
            apArg1->m8->m0 = (pPlayer_2->mce8 == 1);
            value6 = (pPlayer_2->mce8 == 1);
            value5->m1 = 1;
            value7 = value5;
        }
        value50 = apArg1;
        if (value7->m0 == 0)
        {
            value13 = apArg1->m10;
            if (apArg1->m10->m1 == 0)
            {
                value8 = apArg1->m10;
                result = PlayerCharacter_GetActorDoingPlayerCommand(pPlayer_2);
                unsigned char value12;
                if (result != 0)
                {
                    result2 = BSTCachedCalculation_lambda_511d3e05_operator_call(value8->m8);
                    result3 = PlayerCharacter_CloseEnoughForPlayerToActivate(pPlayer_2, result2->m0);
                    if (result3 != 0)
                    {
                        goto L_aa;
                    }
                    value12 = 1;
                }
                else
                {
                    L_aa: ;
                    value12 = 0;
                }
                value8->m0 = value12;
                if (value8->m1 == 0)
                {
                    value8->m1 = 1;
                }
                value13 = value8;
            }
            value48 = apArg1;
            value49 = value13;
            if (value13->m0 == 0)
            {
                value16 = apArg1->m18;
                if (apArg1->m18->m1 == 0)
                {
                    value14 = apArg1->m18;
                    result4 = HUDQuickContainerDataModel_lambda_fe182d9d_operator_call(&apArg1->m18->m8);
                    value14->m0 = result4;
                    if (value14->m1 == 0)
                    {
                        value14->m1 = 1;
                    }
                    value16 = value14;
                }
                value46 = apArg1;
                value47 = value16;
                if (value16->m0 == 0)
                {
                    value20 = apArg1->m20;
                    if (apArg1->m20->m1 == 0)
                    {
                        value17 = apArg1->m20;
                        value18 = apArg1->m20->m8;
                        apArg1->m20->m0 = apArg1->m20->m8->m118;
                        value19 = apArg1->m20->m8->m118;
                        value17->m1 = 1;
                        value20 = value17;
                    }
                    value44 = apArg1;
                    value45 = value16;
                    if (value20->m0 == 0)
                    {
                        result5 = (Object10*)(BSTCachedCalculation_lambda_5a6b4f60_operator_call(apArg1->m28, value20));
                        value42 = apArg1;
                        value43 = value16;
                        if (result5->m0 == 0)
                        {
                            value26 = apArg1->m30;
                            if (apArg1->m30->m1 == 0)
                            {
                                value22 = apArg1->m30;
                                result6 = BSTCachedCalculation_lambda_511d3e05_operator_call(apArg1->m30->m8);
                                value24 = result6->m0;
                                value22->m0 = ((unsigned int)result6->m0->m10 >> 0x17) & 1;
                                if (value22->m1 == 0)
                                {
                                    value25 = ((unsigned int)result6->m0->m10 >> 0x17) & 1;
                                    value22->m1 = 1;
                                }
                                value26 = value22;
                            }
                            value40 = apArg1;
                            value41 = value26;
                            if (value26->m0 == 0)
                            {
                                value30 = apArg1->m38;
                                if (apArg1->m38->m1 == 0)
                                {
                                    value27 = apArg1->m38;
                                    result7 = BSTCachedCalculation_lambda_511d3e05_operator_call(apArg1->m38->m8);
                                    result8 = ExtraDataList_IsActivateParentOnly(result7->m0->m100);
                                    value27->m0 = result8;
                                    if (value27->m1 == 0)
                                    {
                                        value27->m1 = 1;
                                    }
                                    value30 = value27;
                                }
                                value38 = apArg1;
                                value39 = value30;
                                if (value30->m0 == 0)
                                {
                                    value33 = apArg1->m40;
                                    if (apArg1->m40->m1 == 0)
                                    {
                                        value31 = apArg1->m40;
                                        result9 = HUDQuickContainerDataModel_GetPipboyActive(apArg1->m40->m8);
                                        value31->m0 = result9;
                                        if (value31->m1 == 0)
                                        {
                                            value31->m1 = 1;
                                        }
                                        value33 = value31;
                                    }
                                    value37 = apArg1;
                                    if (value33->m0 == 0)
                                    {
                                        value36 = apArg1->m48;
                                        if (apArg1->m48->m1 == 0)
                                        {
                                            value34 = apArg1->m48;
                                            result10 = UIMessageQueue_HasMessage_BSTArray(BSTSingletonSDMBase_pinstanceS_UIMessageQueue, &apArg1->m48->m8->m250, 1);
                                            value34->m0 = result10;
                                            if (value34->m1 == 0)
                                            {
                                                value34->m1 = 1;
                                            }
                                            value36 = value34;
                                        }
                                        if (value36->m0 == 0)
                                        {
                                            return false;
                                        }
                                        value37 = value36;
                                    }
                                    value38 = value37;
                                    value39 = value33;
                                }
                                value40 = value38;
                                value41 = value39;
                            }
                            value42 = value40;
                            value43 = value41;
                        }
                        value44 = value42;
                        value45 = value43;
                    }
                    value46 = value44;
                    value47 = value45;
                }
                value48 = value46;
                value49 = value47;
            }
            value50 = value48;
        }
        value51 = value50;
    }
    return true;
}
}   // namespace ns_HUDQuickContainerDataModel_lambda_5a79f59d_operator_call

// @f4 0x140a955a0  game/interface/hud/HUDQuickContainerDataModel.cpp:1010
namespace ns_HUDQuickContainerDataModel_lambda_0aa34b34_operator_call {
class FormKey;

// src: modding community (TESForm: form type byte at +0x1a)
struct TESForm {
    char unk00[0x1a];
    uint8_t formType;  // 1a
};

// src: reasoned name. A record that points at its form at +0xe0.
struct FormRecord {
    char unk00[0xe0];
    TESForm* form;  // e0
};

// src: reasoned name. What the lookup returns: a pointer to the record.
struct FormRecordRef {
    FormRecord* record;
};

FormRecordRef* BSTCachedCalculation_lambda_511d3e05_operator_call(FormKey* key);  // finds the record for the key

// src: reasoned name. Holds a key.
struct FormHolder {
    FormKey* key;  // 00
};

// src: reasoned name. Returns the form type of the held key's record's form.
uint8_t HUDQuickContainerDataModel_lambda_0aa34b34_operator_call(const FormHolder* holder)
{
    return BSTCachedCalculation_lambda_511d3e05_operator_call(holder->key)->record->form->formType;
}
}   // namespace ns_HUDQuickContainerDataModel_lambda_0aa34b34_operator_call

// @f4 0x140a957a0  game/interface/hud/HUDQuickContainerDataModel.cpp:1052
namespace ns_HUDQuickContainerDataModel_lambda_1da150df_operator_call {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;
struct Object7;
struct Object8;
struct Object9;
struct Object10;

struct Object
{
    void* m0;
    Object3* m8;
    Object5* m10;
    Object6* m18;
    Object7* m20;
    Object9* m28;
    Object10* m30;
};

struct Object2
{
    void* m0;
};

struct Object3
{
    unsigned char m0;
    unsigned char m1;
    uint8_t pad2[0x6];
    Object4* m8;
};

struct Object4
{
    uint8_t pad0[0x24c];
    unsigned char m24c;
};

struct Object5
{
    unsigned char m0;
    unsigned char m1;
    uint8_t pad2[0x6];
    void* m8;
};

struct Object6
{
    unsigned char m0;
    unsigned char m1;
    uint8_t pad2[0x6];
    unsigned char m8;
};

struct Object7
{
    unsigned char m0;
    unsigned char m1;
};

struct Object8
{
    uint8_t pad0[0xc0];
    int mc0;
    uint8_t padc4[0x1c];
    unsigned char me0;
};

struct Object9
{
    unsigned char m0;
    unsigned char m1;
};

struct Object10
{
    unsigned char m0;
    unsigned char m1;
    uint8_t pad2[0x6];
    void* m8;
};

extern Object8* BSTSingletonSDMBase_pinstanceS_MultiActivateManager;
void* TESObjectREFR_HasContainer(void*);
unsigned char HUDQuickContainerDataModel_lambda_5a79f59d_operator_call(void*);
unsigned char HUDQuickContainerDataModel_lambda_7523a3a4_operator_call(void*, void*);
Object2* BSTCachedCalculation_lambda_511d3e05_operator_call(void*);

bool HUDQuickContainerDataModel_lambda_1da150df_operator_call(Object* apArg1)
{
    Object2* result = BSTCachedCalculation_lambda_511d3e05_operator_call(apArg1->m0);
    if (result->m0 != 0)
    {
        Object3* value5 = apArg1->m8;
        if (value5->m1 == 0)
        {
            (&value5->m0)[0] = value5->m8->m24c;
            value5->m1 = 1;
        }
        if (value5->m0 != 0)
        {
            Object5* value9 = apArg1->m10;
            if (apArg1->m10->m1 == 0)
            {
                Object5* value6 = apArg1->m10;
                Object2* result2 = BSTCachedCalculation_lambda_511d3e05_operator_call(apArg1->m10->m8);
                void* result3 = TESObjectREFR_HasContainer(result2->m0);
                value6->m0 = (result3 != 0);
                if (value6->m1 == 0)
                {
                    value6->m1 = 1;
                }
                value9 = value6;
            }
            void* value23 = value9;
            if (value9->m0 != 0)
            {
                Object6* value12 = apArg1->m18;
                if (apArg1->m18->m1 == 0)
                {
                    Object6* value10 = apArg1->m18;
                    unsigned char result4 = HUDQuickContainerDataModel_lambda_5a79f59d_operator_call(&apArg1->m18->m8);
                    value10->m0 = result4;
                    if (value10->m1 == 0)
                    {
                        value10->m1 = 1;
                    }
                    value12 = value10;
                }
                void* value22 = value12;
                if (value12->m0 == 0)
                {
                    Object7* value15 = apArg1->m20;
                    if (apArg1->m20->m1 == 0)
                    {
                        Object7* value13 = apArg1->m20;
                        apArg1->m20->m0 = BSTSingletonSDMBase_pinstanceS_MultiActivateManager->me0;
                        value13->m1 = 1;
                        value15 = value13;
                    }
                    if (value15->m0 != 0)
                    {
                        Object9* value18 = apArg1->m28;
                        if (apArg1->m28->m1 == 0)
                        {
                            Object9* value16 = apArg1->m28;
                            apArg1->m28->m0 = (BSTSingletonSDMBase_pinstanceS_MultiActivateManager->mc0 == 2);
                            value16->m1 = 1;
                            value18 = value16;
                        }
                        if (value18->m0 == 0)
                        {
                            return false;
                        }
                    }
                    Object10* value21 = apArg1->m30;
                    if (apArg1->m30->m1 == 0)
                    {
                        Object10* value19 = apArg1->m30;
                        unsigned char result5 = HUDQuickContainerDataModel_lambda_7523a3a4_operator_call(apArg1->m30->m8, value15);
                        value19->m0 = result5;
                        if (value19->m1 == 0)
                        {
                            value19->m1 = 1;
                        }
                        value21 = value19;
                    }
                    if (value21->m0 != 0)
                    {
                        return true;
                    }
                    value22 = value21;
                }
                value23 = value22;
            }
        }
    }
    return false;
}
}   // namespace ns_HUDQuickContainerDataModel_lambda_1da150df_operator_call

// @f4 0x140a95920  game/interface/hud/HUDQuickContainerDataModel.cpp:1030
namespace ns_HUDQuickContainerDataModel_lambda_edeabe2b_operator_call {
// The accepting filter at +0x50 and the value at +0x100.  src: reasoned name
struct Target
{
    uint8_t pad000[0x50];
    struct
    {
        virtual void slot0();
        virtual bool slot1(void* argument, void* value);
    } filter;   // +0x50
    uint8_t pad058[0xa8];
    void*   field100;   // +0x100
};

// The holder whose pointers are dereferenced.  src: reasoned name
struct Holder
{
    Target** field0;   // +0x00
    void**   field8;   // +0x08
};

extern "C" void* ExtraDataList_GetInstanceData(void* value);

// Reports whether the target's filter accepts the holder's argument.  src: reasoned name
bool HUDQuickContainerDataModel_lambda_edeabe2b_operator_call(Holder* self)
{
    if (*self->field0 != NULL && *self->field8 != NULL)
    {
        void* value = ExtraDataList_GetInstanceData((*self->field0)->field100);
        if ((*self->field0)->filter.slot1(*self->field8, value))
            return true;
    }
    return false;
}
}   // namespace ns_HUDQuickContainerDataModel_lambda_edeabe2b_operator_call

// @f4 0x140a959a0  game/interface/hud/HUDQuickContainerDataModel.cpp:1101
namespace ns_HUDQuickContainerDataModel_lambda_c4ac2de4_operator_call {
// Collector callback: adds the reported item's amount (+0x20) to the captured total and appends the reported
// 32-bit value to the captured BSTSmallArray (16 bytes inline); keeps going (returns 1). Real names unknown.

// The heap-or-inline block of a BSTSmallArray: the top bit of the capacity word marks the inline buffer.
// src: RTTI (BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<16> > vtable)
template <uint32_t N>
class BSTSmallArrayHeapAllocator
{
public:
    uint32_t capacity;
    union
    {
        void* heap;
        char local[N];
    };
};

class ValueSmallArray : public BSTSmallArrayHeapAllocator<16>, public BSTArrayBase
{
public:
    void push_back(uint32_t value)
    {
        BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<16> > functor(this);
        uint32_t index = AddUninitialized(functor, capacity & 0x7FFFFFFF, sizeof(uint32_t));
        if (index != 0xFFFFFFFF) {
            uint32_t* items = (capacity & 0x80000000) ? (uint32_t*)local : (uint32_t*)heap;
            new (&items[index]) uint32_t(value);
        }
    }
};

struct Item
{
    char unk00[0x20];
    int32_t amount;   // 20
};

struct LocalCollector
{
    int operator()(const Item& item, uint32_t value) const;

    int32_t* total;                       // 00
    ValueSmallArray* values;     // 08
};

int LocalCollector::operator()(const Item& item, uint32_t value) const
{
    *total += item.amount;
    values->push_back(value);
    return 1;
}
}   // namespace ns_HUDQuickContainerDataModel_lambda_c4ac2de4_operator_call

// @f4 0x140a95a50  game/interface/hud/HUDQuickContainerDataModel.cpp:1133
namespace ns_HUDQuickContainerDataModel_lambda_b0f377e1_operator_call {
// Collector callback: appends each reported 32-bit value to the captured BSTSmallArray (16 bytes inline) and
// keeps going (returns 1). Real names unknown.

// The heap-or-inline block of a BSTSmallArray: the top bit of the capacity word marks the inline buffer.
// src: RTTI (BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<16> > vtable)
template <uint32_t N>
class BSTSmallArrayHeapAllocator
{
public:
    uint32_t capacity;
    union
    {
        void* heap;
        char local[N];
    };
};

class ValueSmallArray : public BSTSmallArrayHeapAllocator<16>, public BSTArrayBase
{
public:
    void push_back(uint32_t value)
    {
        BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<16> > functor(this);
        uint32_t index = AddUninitialized(functor, capacity & 0x7FFFFFFF, sizeof(uint32_t));
        if (index != 0xFFFFFFFF) {
            uint32_t* items = (capacity & 0x80000000) ? (uint32_t*)local : (uint32_t*)heap;
            new (&items[index]) uint32_t(value);
        }
    }
};

struct LocalCollector
{
    int operator()(void* source, uint32_t value) const;

    ValueSmallArray* values;
};

int LocalCollector::operator()(void* source, uint32_t value) const
{
    values->push_back(value);
    return 1;
}
}   // namespace ns_HUDQuickContainerDataModel_lambda_b0f377e1_operator_call

// @f4 0x140a95b10  bsmain/BSQueuedResourceCollection.h:216
namespace ns_HUDQuickContainerDataModel_lambda_af38984a_operator_call {
extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool HUDQuickContainerDataModel_lambda_af38984a_operator_call(uint32_t* key, uint64_t* aHandle) {
    if (*aHandle != 0) {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(&BSTSingletonSDMBase_pinstanceS_BShkbHkxDB->field_0200, *aHandle, *key);
    }
    return false;
}
}   // namespace ns_HUDQuickContainerDataModel_lambda_af38984a_operator_call

// @f4 0x140a95b90  bsmain/BSQueuedResourceCollection.h:216
namespace ns_HUDQuickContainerDataModel_lambda_aa231539_operator_call {
extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool HUDQuickContainerDataModel_lambda_aa231539_operator_call(uint32_t* key, uint64_t* aHandle) {
    if (*aHandle != 0) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(&BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB->field_0200, *aHandle, *key);
    }
    return false;
}
}   // namespace ns_HUDQuickContainerDataModel_lambda_aa231539_operator_call

// @f4 0x140a95c10  bsmain/BSQueuedResourceCollection.h:216
extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool HUDQuickContainerDataModel_lambda_a15344ec_operator_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry_NiNode(&BSTSingletonSDMBase_pinstanceS_BSModelDB->field_0200, *value, *key);
    }
    return false;
}

// @f4 0x140a95c90  bsmain/BSQueuedResourceCollection.h:216
namespace ns_HUDQuickContainerDataModel_lambda_75442c76_operator_call {
extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_BSTextureDB;
void BSResource_Streamer_RescheduleEntry_NiTexture(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool HUDQuickContainerDataModel_lambda_75442c76_operator_call(uint32_t* key, uint64_t* aHandle) {
    if (*aHandle != 0) {
        BSResource_Streamer_RescheduleEntry_NiTexture(&BSTSingletonSDMBase_pinstanceS_BSTextureDB->field_0200, *aHandle, *key);
    }
    return false;
}
}   // namespace ns_HUDQuickContainerDataModel_lambda_75442c76_operator_call

// @f4 0x140a95d10  bsmain/BSQueuedResourceCollection.h:216
namespace ns_HUDQuickContainerDataModel_lambda_f73edb67_operator_call {
extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_BSMaterialDB;
void BSResource_Streamer_RescheduleEntry_BSShaderData(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool HUDQuickContainerDataModel_lambda_f73edb67_operator_call(uint32_t* key, uint64_t* aHandle) {
    if (*aHandle != 0) {
        BSResource_Streamer_RescheduleEntry_BSShaderData(&BSTSingletonSDMBase_pinstanceS_BSMaterialDB->field_0200, *aHandle, *key);
    }
    return false;
}
}   // namespace ns_HUDQuickContainerDataModel_lambda_f73edb67_operator_call

// @f4 0x140a95da0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_HUDQuickContainerDataModel_lambda_e7be69d2_operator_call {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

extern EntryManager* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, Entry* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool HUDQuickContainerDataModel_lambda_e7be69d2_operator_call(void* context, Entry** aHandle)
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
}   // namespace ns_HUDQuickContainerDataModel_lambda_e7be69d2_operator_call

// @f4 0x140a95df0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_HUDQuickContainerDataModel_lambda_e7be69d2_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool HUDQuickContainerDataModel_lambda_e7be69d2_helper_func_cdecl(ManagedObject* const& aHandle)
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
}   // namespace ns_HUDQuickContainerDataModel_lambda_e7be69d2_helper_func_cdecl

// @f4 0x140a95e70  bsmain/BSQueuedResourceCollection.h:251
namespace ns_HUDQuickContainerDataModel_lambda_4cbd9047_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool HUDQuickContainerDataModel_lambda_4cbd9047_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_HUDQuickContainerDataModel_lambda_4cbd9047_operator_call

// @f4 0x140a95e90  bsmain/BSQueuedResourceCollection.h:251
namespace ns_HUDQuickContainerDataModel_lambda_4cbd9047_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* manager, void* object);

// Hands the object to the global manager and reports success.
bool HUDQuickContainerDataModel_lambda_4cbd9047_helper_func_cdecl(void* aHandle) {
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_HUDQuickContainerDataModel_lambda_4cbd9047_helper_func_cdecl

// @f4 0x140a95ec0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_HUDQuickContainerDataModel_lambda_77a6e7ef_operator_call {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

extern EntryManager* BSTSingletonSDMBase_pinstanceS_BSModelDB;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, Entry* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool HUDQuickContainerDataModel_lambda_77a6e7ef_operator_call(void* context, Entry** aHandle)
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
}   // namespace ns_HUDQuickContainerDataModel_lambda_77a6e7ef_operator_call

// @f4 0x140a95f10  bsmain/BSQueuedResourceCollection.h:251
namespace ns_HUDQuickContainerDataModel_lambda_77a6e7ef_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool HUDQuickContainerDataModel_lambda_77a6e7ef_helper_func_cdecl(ManagedObject* const& aHandle)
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
}   // namespace ns_HUDQuickContainerDataModel_lambda_77a6e7ef_helper_func_cdecl

// @f4 0x140a95f70  bsmain/BSQueuedResourceCollection.h:251
namespace ns_HUDQuickContainerDataModel_lambda_127c4e59_operator_call {
// The singleton is BSResource::EntryDB for BSTextureDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSTextureDB;
extern void BSResource_EntryDB_BSTextureDB_DBTraits_Force(void* database, void** handle);

bool HUDQuickContainerDataModel_lambda_127c4e59_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSTextureDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_BSTextureDB, aHandle);
    return true;
}
}   // namespace ns_HUDQuickContainerDataModel_lambda_127c4e59_operator_call

// @f4 0x140a95f90  bsmain/BSQueuedResourceCollection.h:251
extern void* BSTSingletonSDMBase_pinstanceS_BSTextureDB;
void BSResource_EntryDB_BSTextureDB_DBTraits_Force(void* manager, void* object);

// Hands the object to the global manager and reports success.
bool HUDQuickContainerDataModel_lambda_127c4e59_helper_func_cdecl(void* object) {
    BSResource_EntryDB_BSTextureDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_BSTextureDB, object);
    return true;
}

// @f4 0x140a95fc0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_HUDQuickContainerDataModel_lambda_c05f8b97_operator_call {
// The singleton is BSResource::EntryDB for BSMaterialDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSMaterialDB;
extern void BSResource_EntryDB_BSMaterialDB_DBTraits_Force(void* database, void** handle);

bool HUDQuickContainerDataModel_lambda_c05f8b97_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSMaterialDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_BSMaterialDB, aHandle);
    return true;
}
}   // namespace ns_HUDQuickContainerDataModel_lambda_c05f8b97_operator_call

// @f4 0x140a95fe0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_HUDQuickContainerDataModel_lambda_c05f8b97_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BSMaterialDB;
void BSResource_EntryDB_BSMaterialDB_DBTraits_Force(void* manager, void* object);

// Hands the object to the global manager and reports success.
bool HUDQuickContainerDataModel_lambda_c05f8b97_helper_func_cdecl(void* aHandle) {
    BSResource_EntryDB_BSMaterialDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_BSMaterialDB, aHandle);
    return true;
}
}   // namespace ns_HUDQuickContainerDataModel_lambda_c05f8b97_helper_func_cdecl

// @f4 0x140a96050  game/interface/InventoryUserUIInterface.h:105
namespace ns_HUDQuickContainerDataModel_lambda_9e6bff8b_operator_call {
// A small array of 16-bit indices that keeps up to four of them inline.  src: reasoned name
struct SmallIndexArray {
    const uint16_t* Data() const {
        return (capacity & 0x80000000) ? inlineData : heapData;
    }

    uint32_t capacity;
    union {
        uint16_t* heapData;
        uint16_t inlineData[4];
    };
    uint32_t size;
};

// The owner of the index list.  src: reasoned name
struct IndexListOwner {
    void* vtable;
    SmallIndexArray indices;
};

int HUDQuickContainerDataModel_lambda_c4ac2de4_operator_call(void* context, void* item, uint32_t position);

// Visits every item, forwarding only those whose position is in the owner's index list.  src: reasoned name
struct IndexedItemVisitor {
    int operator()(void* item);

    IndexListOwner* owner;
    uint32_t* nextIndex;
    uint32_t* position;
    void* context;
};

int IndexedItemVisitor::operator()(void* item)
{
    int result = 1;
    if (owner->indices.Data()[*nextIndex] == *position) {
        result = HUDQuickContainerDataModel_lambda_c4ac2de4_operator_call(context, item, *position);
        ++*nextIndex;
        if (result == 1 && *nextIndex == owner->indices.size) {
            result = 0;
        }
    }
    ++*position;
    return result;
}
}   // namespace ns_HUDQuickContainerDataModel_lambda_9e6bff8b_operator_call

// @f4 0x140a960f0  game/interface/InventoryUserUIInterface.h:105
namespace ns_HUDQuickContainerDataModel_lambda_49a499ea_operator_call {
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

uint32_t HUDQuickContainerDataModel_lambda_b0f377e1_operator_call(VisitContext* context, void* item, uint32_t position);  // visits the item

// src: reasoned name (one instance of a functor template). Visits the item when its position is the next listed
// index, stopping (0) once the list is used up; counts the position either way and returns 1 to go on.
uint32_t HUDQuickContainerDataModel_lambda_49a499ea_operator_call(IndexListVisitor* visitor, void* arStack)
{
    uint32_t result = 1;
    if (visitor->list->data()[*visitor->next] == *visitor->position) {
        result = HUDQuickContainerDataModel_lambda_b0f377e1_operator_call(visitor->context, arStack, *visitor->position);
        ++*visitor->next;
        if (result == 1 && *visitor->next == visitor->list->size) {
            result = 0;
        }
    }
    ++*visitor->position;
    return result;
}
}   // namespace ns_HUDQuickContainerDataModel_lambda_49a499ea_operator_call

// @f4 0x140a96190  shared/tesforms/world/TESObjectREFR.h:1015
namespace ns_HUDQuickContainerDataModel_lambda_c6d52081_operator_call {
// Per-item callback: 1 for no item. Otherwise points the first captured object at the item's data (and gives its
// child the item's count, at least 1), hands it to the second captured object (+0x10, with its +0x1c reset) for
// BGSInventoryItem_ForEachStack_HealthiestBatteryCollector, and returns whether the threshold PowerArmor_fNewBatteryCapacity_uValue_str is above the result (+0x18). Real names unknown.

extern const float PowerArmor_fNewBatteryCapacity_uValue_str;

struct Item
{
    uint32_t count;   // 00
    void* data;       // 08
};

struct Child
{
    char unk00[0x20];
    uint32_t count;   // 20
};

struct First
{
    void Set(void* newData, uint32_t count)
    {
        data = newData;
        if (child)
            child->count = count < 1 ? 1 : count;
    }

    void* data;              // 00
    Child* child;   // 08
};

struct Second;
void BGSInventoryItem_ForEachStack_HealthiestBatteryCollector(First* first, Second* second);

struct Second
{
    bool Evaluate(First* newFirst)
    {
        first = newFirst;
        unk1c = 0;
        BGSInventoryItem_ForEachStack_HealthiestBatteryCollector(newFirst, this);
        return PowerArmor_fNewBatteryCapacity_uValue_str > result;
    }

    char unk00[0x10];
    First* first;   // 10
    float result;            // 18
    uint32_t unk1c;          // 1c
};


struct Callback
{
    uint32_t operator()(const Item* item) const;

    First* first;     // 00
    Second* second;   // 08
};

uint32_t Callback::operator()(const Item* item) const
{
    uint32_t result = 1;
    if (item) {
        first->Set(item->data, item->count);
        result = second->Evaluate(first);
    }
    return result;
}
}   // namespace ns_HUDQuickContainerDataModel_lambda_c6d52081_operator_call

// @f4 0x140a96a70  game/interface/UIUtils.h:86
namespace ns_UIUtils_ArraysEqual_InventoryItemDisplayData {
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

// src: reasoned name. One 0x18-byte element of the compared arrays.
struct CompareElement18 {
    char bytes[0x18];
};

bool InventoryItemDisplayData_operator_eq(const CompareElement18* left, const CompareElement18* right);  // whether two elements are equal

// A small array of 0x18-byte elements keeping up to 0x78 bytes inline (count at +0x80).
struct SmallElementArray78 : public BSTSmallArrayHeapAllocator<0x78>, public BSTArrayBase {
};

// src: reasoned name (BSTSmallArray<T>::operator==, one instance of the template). Whether both arrays have the
// same count and equal elements in order.
bool UIUtils_ArraysEqual_InventoryItemDisplayData(const SmallElementArray78* arLHS, const SmallElementArray78* arRHS)
{
    bool equal = arLHS->size == arRHS->size;
    for (uint32_t i = 0; equal && i < arLHS->size; ++i) {
        const CompareElement18* theirs = (arRHS->capacityAndFlag & 0x80000000)
                                             ? reinterpret_cast<const CompareElement18*>(arRHS->inlineData)
                                             : static_cast<const CompareElement18*>(arRHS->heapData);
        const CompareElement18* ours = (arLHS->capacityAndFlag & 0x80000000)
                                           ? reinterpret_cast<const CompareElement18*>(arLHS->inlineData)
                                           : static_cast<const CompareElement18*>(arLHS->heapData);
        equal = InventoryItemDisplayData_operator_eq(&ours[i], &theirs[i]);
    }
    return equal;
}
}   // namespace ns_UIUtils_ArraysEqual_InventoryItemDisplayData

// @f4 0x140a96af0  bscore/BSTOptional.h:106
namespace ns_ConditionalClearValue_BSTValueEventSource_QuickContainerStateEvent {
// The object whose state is refreshed; its type is not in the shared headers.
struct TrackedObject;

void BSTValueEventSource_QuickContainerStateEvent_ClearValue(TrackedObject* object);
bool BSTValueEventSource_QuickContainerStateEvent_QHasValue(TrackedObject* object);

bool ConditionalClearValue_BSTValueEventSource_QuickContainerStateEvent(TrackedObject* arContainer, int aeCondition) {
    if (aeCondition && !BSTValueEventSource_QuickContainerStateEvent_QHasValue(arContainer))
        return false;
    BSTValueEventSource_QuickContainerStateEvent_ClearValue(arContainer);
    return true;
}
}   // namespace ns_ConditionalClearValue_BSTValueEventSource_QuickContainerStateEvent

// @f4 0x140a96b20  bscore/BSTOptional.h:48
namespace ns_ConditionalSetValue_BSTValueEventSource_QuickContainerStateEvent {
void BSTValueEventSource_QuickContainerStateEvent_SetValue(void* first, void* second, uint32_t mode);  // the mode-0 step
bool BSTValueEventSource_QuickContainerStateEvent_SetValueIfDifferent(void* first, void* second, uint32_t mode);  // every other mode

// src: reasoned name (one instance of a template). Mode 0 runs 0x140aa5f10 and succeeds; other modes go to 0x140aa60e0.
bool ConditionalSetValue_BSTValueEventSource_QuickContainerStateEvent(void* arContainer, void* arValue, uint32_t aeCondition)
{
    if (aeCondition == SET_VALUE) {
        BSTValueEventSource_QuickContainerStateEvent_SetValue(arContainer, arValue, aeCondition);
        return true;
    }
    return BSTValueEventSource_QuickContainerStateEvent_SetValueIfDifferent(arContainer, arValue, aeCondition);
}
}   // namespace ns_ConditionalSetValue_BSTValueEventSource_QuickContainerStateEvent

// @f4 0x140a97280  bscore/BSTArray.inl:1352
namespace ns_BSTArray_ConstructItems_IsPipboyActiveEvent {
// src: reasoned name. A pointer-sized item stored in a BSTArray block.
struct PointerSlotItem {
    void* value;
};

// src: reasoned name. An array whose block is at +0.
struct PointerSlotArray {
    PointerSlotItem* data;  // 00
};

// src: reasoned name (one instance of an array template: constructs count copies of the value from the index on,
// as BSTArray does after making room).
void BSTArray_ConstructItems_IsPipboyActiveEvent(PointerSlotArray* array, uint32_t aiStartIndex, uint32_t aiCount, const PointerSlotItem* aP0)
{
    PointerSlotItem* slot = array->data + aiStartIndex;
    if (aiCount) {
        uint64_t i = aiCount;
        do {
            new (slot) PointerSlotItem(*aP0);
            ++slot;
        } while (--i);
    }
}
}   // namespace ns_BSTArray_ConstructItems_IsPipboyActiveEvent

// @f4 0x140a972b0  bscore/BSTArray.inl:1352
namespace ns_BSTArray_ConstructItems_MenuModeChangeEvent {
// src: reasoned name. A pointer-sized item stored in a BSTArray block.
struct PointerSlotItem {
    void* value;
};

// src: reasoned name. An array whose block is at +0.
struct PointerSlotArray {
    PointerSlotItem* data;  // 00
};

// src: reasoned name (one instance of an array template: constructs count copies of the value from the index on,
// as BSTArray does after making room).
void BSTArray_ConstructItems_MenuModeChangeEvent(PointerSlotArray* array, uint32_t aiStartIndex, uint32_t aiCount, const PointerSlotItem* aP0)
{
    PointerSlotItem* slot = array->data + aiStartIndex;
    if (aiCount) {
        uint64_t i = aiCount;
        do {
            new (slot) PointerSlotItem(*aP0);
            ++slot;
        } while (--i);
    }
}
}   // namespace ns_BSTArray_ConstructItems_MenuModeChangeEvent

// @f4 0x140a972e0  bscore/BSTArray.inl:1352
namespace ns_BSTArray_ConstructItems_QuickContainerStateRequiresUpdate {
// src: reasoned name. A pointer-sized item stored in a BSTArray block.
struct PointerSlotItem {
    void* value;
};

// src: reasoned name. An array whose block is at +0.
struct PointerSlotArray {
    PointerSlotItem* data;  // 00
};

// src: reasoned name (one instance of an array template: constructs count copies of the value from the index on,
// as BSTArray does after making room).
void BSTArray_ConstructItems_QuickContainerStateRequiresUpdate(PointerSlotArray* array, uint32_t aiStartIndex, uint32_t aiCount, const PointerSlotItem* aP0)
{
    PointerSlotItem* slot = array->data + aiStartIndex;
    if (aiCount) {
        uint64_t i = aiCount;
        do {
            new (slot) PointerSlotItem(*aP0);
            ++slot;
        } while (--i);
    }
}
}   // namespace ns_BSTArray_ConstructItems_QuickContainerStateRequiresUpdate

// @f4 0x140a97310  bscore/BSTArray.inl:1352
namespace ns_BSTArray_ConstructItems_RolloverSuppressedEvent {
// src: reasoned name. A pointer-sized item stored in a BSTArray block.
struct PointerSlotItem {
    void* value;
};

// src: reasoned name. An array whose block is at +0.
struct PointerSlotArray {
    PointerSlotItem* data;  // 00
};

// src: reasoned name (one instance of an array template: constructs count copies of the value from the index on,
// as BSTArray does after making room).
void BSTArray_ConstructItems_RolloverSuppressedEvent(PointerSlotArray* array, uint32_t aiStartIndex, uint32_t aiCount, const PointerSlotItem* aP0)
{
    PointerSlotItem* slot = array->data + aiStartIndex;
    if (aiCount) {
        uint64_t i = aiCount;
        do {
            new (slot) PointerSlotItem(*aP0);
            ++slot;
        } while (--i);
    }
}
}   // namespace ns_BSTArray_ConstructItems_RolloverSuppressedEvent

// @f4 0x140a97340  bscore/BSTArray.inl:1352
namespace ns_BSTArray_ConstructItems_Stack_4 {
class BGSInventoryItem {
public:
    class Stack;
};
class ScrapHeap;
template<class T, unsigned N>
class BSTSmallArray {
public:
    BSTSmallArray(const BSTSmallArray&);
private:
    unsigned capacityAndFlags;
    union { T* heap; T local[N]; };
    unsigned size;
};
typedef BSTSmallArray<unsigned short, 4> StackIndices;
extern void BSTArray_unsigned_short_BSTSmallArrayHeapAllocator_8_ctor_HUDQuickContainerDataModel(StackIndices*, const StackIndices&) throw();
template<>
inline StackIndices::BSTSmallArray(const StackIndices& other) { BSTArray_unsigned_short_BSTSmallArrayHeapAllocator_8_ctor_HUDQuickContainerDataModel(this, other); }

template<class A, class B>
struct BSTTuple {
    A first;
    B second;
};
typedef BSTTuple<const BGSInventoryItem::Stack*, StackIndices> StackEntry;

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    template<class P> void ConstructItems(unsigned aiStartIndex, unsigned aiCount, P aP0);
};

template<class T, class Allocator>
template<class P>
// src: PC_PDB_2019 0x140a97340
void BSTArray<T, Allocator>::ConstructItems(unsigned aiStartIndex, unsigned aiCount, P aP0) {
    T* next = static_cast<T*>(this->data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        new (next) T(aP0);
}

template void BSTArray<StackEntry, BSScrapArrayAllocator>::ConstructItems<const StackEntry&>(
    unsigned, unsigned, const StackEntry&);
}   // namespace ns_BSTArray_ConstructItems_Stack_4

// @f4 0x140a973a0  bscore/BSTArray.inl:1352
namespace ns_BSTArray_ConstructItems_InventoryItemDisplayData {

class InventoryItemDisplayData;
extern InventoryItemDisplayData* InventoryItemDisplayData_ctor_InventoryUserUIInterface_2(InventoryItemDisplayData*, const InventoryItemDisplayData&) throw();

class InventoryItemDisplayData {
public:
    InventoryItemDisplayData(const InventoryItemDisplayData& other) throw() { InventoryItemDisplayData_ctor_InventoryUserUIInterface_2(this, other); }
private:
    BSFixedStringCS itemName;
    unsigned itemCount;
    unsigned equipState;
    unsigned filterFlag;
    bool isLegendary;
    bool isFavorite;
    bool isTaggedForSearch;
    bool isBetterThanEquippedItem;
};

template <unsigned int Bytes> class BSTSmallArrayHeapAllocator {
protected:
    unsigned int capacity;
    union {
        void* heap;
        unsigned char local[Bytes];
    };

    void* GetData() {
        return (capacity & 0x80000000u) ? local : heap;
    }
};

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    template<class P> void ConstructItems(unsigned aiStartIndex, unsigned aiCount, P aP0);
};

typedef BSTArray<InventoryItemDisplayData, BSTSmallArrayHeapAllocator<120> > InventoryArray;

template <>
template <>
// src: PC_PDB_2019 0x140a973a0
void InventoryArray::ConstructItems<const InventoryItemDisplayData&>(
    unsigned aiStartIndex, unsigned aiCount, const InventoryItemDisplayData& aP0)
{
    InventoryItemDisplayData* next = static_cast<InventoryItemDisplayData*>(GetData()) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        new (next) InventoryItemDisplayData(aP0);
}
}   // namespace ns_BSTArray_ConstructItems_InventoryItemDisplayData

// @f4 0x140a97400  bscore/BSTArray.inl:1352
namespace ns_BSTArray_ConstructItems_InventoryUserUIInterfaceEntry {
class InventoryInterface {
public:
    struct Handle {
        unsigned id;
        void InventoryInterface_Handle_ctor_BGSInventoryInterface(const Handle&) throw();
    };
};

struct StackIndices {
    unsigned capacity;
    union {
        unsigned char local[4];
        unsigned char* heap;
    };
    BSTArrayBase base;
    void BSTArray_CopyTo_ushort_8(StackIndices&) const throw();
};
void BSTArrayBase_ctor(BSTArrayBase*) throw();

class InventoryUserUIInterfaceEntry {
    InventoryInterface::Handle invHandle;
    StackIndices stackIndex;
public:
    InventoryUserUIInterfaceEntry(const InventoryUserUIInterfaceEntry& entry) {
        invHandle.InventoryInterface_Handle_ctor_BGSInventoryInterface(entry.invHandle);
        stackIndex.capacity = 0x80000000u;
        BSTArrayBase_ctor(&stackIndex.base);
        entry.stackIndex.BSTArray_CopyTo_ushort_8(stackIndex);
    }
};

template<class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
    template<class P> void ConstructItems(unsigned aiStartIndex, unsigned aiCount, P aP0);
};

template<> template<>
// src: PC_PDB_2019 0x140a97400
void BSTArray<InventoryUserUIInterfaceEntry>::ConstructItems<const InventoryUserUIInterfaceEntry&>(
    unsigned aiStartIndex, unsigned aiCount, const InventoryUserUIInterfaceEntry& aP0)
{
    InventoryUserUIInterfaceEntry* next = static_cast<InventoryUserUIInterfaceEntry*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        new (next) InventoryUserUIInterfaceEntry(aP0);
}
}   // namespace ns_BSTArray_ConstructItems_InventoryUserUIInterfaceEntry

// @f4 0x140a97600  bscore/BSTArray.inl:166
namespace ns_BSTArray_CopyTo_InventoryItemDisplayData {
class BSFixedStringCS
{
public:
    BSFixedStringCS& operator=(const BSFixedStringCS& arOther);

private:
    const char* pData;
};

class InventoryItemDisplayData
{
public:
    BSFixedStringCS itemName;  // 0x00
    uint32_t uiItemCount;      // 0x08
    uint32_t uiEquipState;     // 0x0C
    uint32_t uiFilterFlag;     // 0x10
    bool bLegendary;           // 0x14
    bool bFavorite;            // 0x15
    bool bTaggedForSearch;     // 0x16
    bool bBetterThanEquipped;  // 0x17
};

template <unsigned int N>
class BSTSmallArrayHeapAllocator
{
public:
    uint32_t QCapacity() const { return uiCapacity; }

    const void* QBuffer() const
    {
        return bLocal ? localBuffer : pHeapBuffer;
    }

    void* QBuffer()
    {
        return bLocal ? localBuffer : pHeapBuffer;
    }

private:
    uint32_t uiCapacity : 31;
    uint32_t bLocal : 1;
    union
    {
        void* pHeapBuffer;
        char localBuffer[N];
    };
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    struct const_iterator
    {
        const_iterator(const T* apCurrent) : pCurrent(apCurrent) {}

        const T& operator*() const { return *pCurrent; }
        const_iterator& operator++()
        {
            ++pCurrent;
            return *this;
        }

        bool operator!=(const const_iterator& arOther) const { return pCurrent != arOther.pCurrent; }

        const T* pCurrent;
    };

    const_iterator begin() const
    {
        return const_iterator(size == 0 ? 0 : static_cast<const T*>(Allocator::QBuffer()));
    }

    const_iterator end() const
    {
        return const_iterator(size == 0 ? 0 : static_cast<const T*>(Allocator::QBuffer()) + size);
    }

    T& operator[](uint32_t auiIndex) { return static_cast<T*>(Allocator::QBuffer())[auiIndex]; }

    uint32_t Add(const T& arItem);
    bool SetSize(uint32_t auiSize);

    template <class T2, class Allocator2>
    bool CopyTo(BSTArray<T2, Allocator2>& arDestArray) const;
};

// src: PC_PDB_2019 0x140a97600
template <>
template <>
bool BSTArray<InventoryItemDisplayData, BSTSmallArrayHeapAllocator<120> >::CopyTo<
    InventoryItemDisplayData, BSTSmallArrayHeapAllocator<120> >(
        BSTArray<InventoryItemDisplayData, BSTSmallArrayHeapAllocator<120> >& arDestArray) const
{
    bool bResult = false;
    if (arDestArray.size >= size) {
        uint32_t uiIndex = 0;
        for (auto& rItem : *this)
            arDestArray[uiIndex++] = rItem;
        arDestArray.SetSize(size);
        bResult = true;
    } else {
        const uint32_t uiCapacity = arDestArray.QCapacity();
        if (uiCapacity >= size ||
            arDestArray.SetAllocSize(BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<120> >(&arDestArray),
                                      uiCapacity, size, sizeof(InventoryItemDisplayData))) {
            const uint32_t uiDestSize = arDestArray.size;
            uint32_t uiIndex = 0;
            for (auto& rItem : *this) {
                if (uiIndex < uiDestSize)
                    arDestArray[uiIndex++] = rItem;
                else
                    arDestArray.Add(rItem);
            }
            bResult = true;
        }
    }
    return bResult;
}
}   // namespace ns_BSTArray_CopyTo_InventoryItemDisplayData

// @f4 0x140a978b0  bscore/bstarrayalg.h:197
namespace ns_Find_InvInterfaceStateChangeEvent_ArrayEqualFunctor {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t Find_InvInterfaceStateChangeEvent_ArrayEqualFunctor(BSTPointerArray* arArray, void* const* arValue, uint32_t aiStartIndex) {
    int32_t index = -1;
    for (uint32_t i = aiStartIndex; i < arArray->base.size && index == -1; ++i) {
        if (static_cast<void**>(arArray->allocator.data)[i] == *arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_InvInterfaceStateChangeEvent_ArrayEqualFunctor

// @f4 0x140a97900  bscore/bstarrayalg.h:220
namespace ns_Find_BSTEventSink_InvInterfaceStateChangeEvent {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t Find_BSTEventSink_InvInterfaceStateChangeEvent(PointerArray* arArray, void* const& arValue)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < arArray->size && index == -1; ++i) {
        if (arArray->elements[i] == arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTEventSink_InvInterfaceStateChangeEvent

// @f4 0x140a97950  bscore/bstarrayalg.h:197
namespace ns_Find_OpenContainerMenuEventData_ArrayEqualFunctor {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t Find_OpenContainerMenuEventData_ArrayEqualFunctor(BSTPointerArray* arArray, void* const* arValue, uint32_t aiStartIndex) {
    int32_t index = -1;
    for (uint32_t i = aiStartIndex; i < arArray->base.size && index == -1; ++i) {
        if (static_cast<void**>(arArray->allocator.data)[i] == *arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_OpenContainerMenuEventData_ArrayEqualFunctor

// @f4 0x140a979a0  bscore/bstarrayalg.h:220
namespace ns_Find_BSTEventSink_OpenContainerMenuEventData {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t Find_BSTEventSink_OpenContainerMenuEventData(PointerArray* arArray, void* const& arValue)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < arArray->size && index == -1; ++i) {
        if (arArray->elements[i] == arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTEventSink_OpenContainerMenuEventData

// @f4 0x140a979f0  bscore/bstarrayalg.h:197
namespace ns_Find_BSTValueRequestEvent_BlockPipboyOpeningEvent_ArrayEqualFunctor {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t Find_BSTValueRequestEvent_BlockPipboyOpeningEvent_ArrayEqualFunctor(BSTPointerArray* arArray, void* const* arValue, uint32_t aiStartIndex) {
    int32_t index = -1;
    for (uint32_t i = aiStartIndex; i < arArray->base.size && index == -1; ++i) {
        if (static_cast<void**>(arArray->allocator.data)[i] == *arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTValueRequestEvent_BlockPipboyOpeningEvent_ArrayEqualFunctor

// @f4 0x140a97a40  bscore/bstarrayalg.h:220
namespace ns_Find_BSTEventSink_BSTValueRequestEvent_BlockPipboyOpeningEvent {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t Find_BSTEventSink_BSTValueRequestEvent_BlockPipboyOpeningEvent(PointerArray* arArray, void* const& arValue)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < arArray->size && index == -1; ++i) {
        if (arArray->elements[i] == arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTEventSink_BSTValueRequestEvent_BlockPipboyOpeningEvent

// @f4 0x140a97a90  bscore/bstarrayalg.h:197
namespace ns_Find_BSTValueRequestEvent_IsPipboyActiveEvent_ArrayEqualFunctor {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t Find_BSTValueRequestEvent_IsPipboyActiveEvent_ArrayEqualFunctor(BSTPointerArray* arArray, void* const* arValue, uint32_t aiStartIndex) {
    int32_t index = -1;
    for (uint32_t i = aiStartIndex; i < arArray->base.size && index == -1; ++i) {
        if (static_cast<void**>(arArray->allocator.data)[i] == *arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTValueRequestEvent_IsPipboyActiveEvent_ArrayEqualFunctor

// @f4 0x140a97ae0  bscore/bstarrayalg.h:220
namespace ns_Find_BSTEventSink_BSTValueRequestEvent_IsPipboyActiveEvent {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t Find_BSTEventSink_BSTValueRequestEvent_IsPipboyActiveEvent(PointerArray* arArray, void* const& arValue)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < arArray->size && index == -1; ++i) {
        if (arArray->elements[i] == arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTEventSink_BSTValueRequestEvent_IsPipboyActiveEvent

// @f4 0x140a97b30  bscore/bstarrayalg.h:197
namespace ns_Find_BSTValueRequestEvent_RolloverSuppressedEvent_ArrayEqualFunctor {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t Find_BSTValueRequestEvent_RolloverSuppressedEvent_ArrayEqualFunctor(BSTPointerArray* arArray, void* const* arValue, uint32_t aiStartIndex) {
    int32_t index = -1;
    for (uint32_t i = aiStartIndex; i < arArray->base.size && index == -1; ++i) {
        if (static_cast<void**>(arArray->allocator.data)[i] == *arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTValueRequestEvent_RolloverSuppressedEvent_ArrayEqualFunctor

// @f4 0x140a97b80  bscore/bstarrayalg.h:220
namespace ns_Find_BSTEventSink_BSTValueRequestEvent_RolloverSuppressedEvent {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t Find_BSTEventSink_BSTValueRequestEvent_RolloverSuppressedEvent(PointerArray* arArray, void* const& arValue)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < arArray->size && index == -1; ++i) {
        if (arArray->elements[i] == arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTEventSink_BSTValueRequestEvent_RolloverSuppressedEvent

// @f4 0x140a97bd0  bscore/bstarrayalg.h:197
namespace ns_Find_BlockPipboyOpeningEvent_ArrayEqualFunctor {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t Find_BlockPipboyOpeningEvent_ArrayEqualFunctor(BSTPointerArray* arArray, void* const* arValue, uint32_t aiStartIndex) {
    int32_t index = -1;
    for (uint32_t i = aiStartIndex; i < arArray->base.size && index == -1; ++i) {
        if (static_cast<void**>(arArray->allocator.data)[i] == *arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BlockPipboyOpeningEvent_ArrayEqualFunctor

// @f4 0x140a97c20  bscore/bstarrayalg.h:220
namespace ns_Find_BSTEventSink_BlockPipboyOpeningEvent {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t Find_BSTEventSink_BlockPipboyOpeningEvent(PointerArray* arArray, void* const& arValue)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < arArray->size && index == -1; ++i) {
        if (arArray->elements[i] == arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTEventSink_BlockPipboyOpeningEvent

// @f4 0x140a97c70  bscore/bstarrayalg.h:197
namespace ns_Find_IsPipboyActiveEvent_ArrayEqualFunctor {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t Find_IsPipboyActiveEvent_ArrayEqualFunctor(BSTPointerArray* arArray, void* const* arValue, uint32_t aiStartIndex) {
    int32_t index = -1;
    for (uint32_t i = aiStartIndex; i < arArray->base.size && index == -1; ++i) {
        if (static_cast<void**>(arArray->allocator.data)[i] == *arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_IsPipboyActiveEvent_ArrayEqualFunctor

// @f4 0x140a97cc0  bscore/bstarrayalg.h:220
namespace ns_Find_BSTEventSink_IsPipboyActiveEvent {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t Find_BSTEventSink_IsPipboyActiveEvent(PointerArray* arArray, void* const& arValue)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < arArray->size && index == -1; ++i) {
        if (arArray->elements[i] == arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTEventSink_IsPipboyActiveEvent

// @f4 0x140a97d10  bscore/bstarrayalg.h:197
namespace ns_Find_MenuModeChangeEvent_ArrayEqualFunctor {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t Find_MenuModeChangeEvent_ArrayEqualFunctor(BSTPointerArray* arArray, void* const* arValue, uint32_t aiStartIndex) {
    int32_t index = -1;
    for (uint32_t i = aiStartIndex; i < arArray->base.size && index == -1; ++i) {
        if (static_cast<void**>(arArray->allocator.data)[i] == *arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_MenuModeChangeEvent_ArrayEqualFunctor

// @f4 0x140a97d60  bscore/bstarrayalg.h:220
namespace ns_Find_BSTEventSink_MenuModeChangeEvent {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t Find_BSTEventSink_MenuModeChangeEvent(PointerArray* arArray, void* const& arValue)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < arArray->size && index == -1; ++i) {
        if (arArray->elements[i] == arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTEventSink_MenuModeChangeEvent

// @f4 0x140a97db0  bscore/bstarrayalg.h:197
namespace ns_Find_QuickContainerStateRequiresUpdate_ArrayEqualFunctor {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t Find_QuickContainerStateRequiresUpdate_ArrayEqualFunctor(BSTPointerArray* arArray, void* const* arValue, uint32_t aiStartIndex) {
    int32_t index = -1;
    for (uint32_t i = aiStartIndex; i < arArray->base.size && index == -1; ++i) {
        if (static_cast<void**>(arArray->allocator.data)[i] == *arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_QuickContainerStateRequiresUpdate_ArrayEqualFunctor

// @f4 0x140a97e00  bscore/bstarrayalg.h:220
namespace ns_Find_BSTEventSink_QuickContainerStateRequiresUpdate {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t Find_BSTEventSink_QuickContainerStateRequiresUpdate(PointerArray* arArray, void* const& arValue)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < arArray->size && index == -1; ++i) {
        if (arArray->elements[i] == arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTEventSink_QuickContainerStateRequiresUpdate

// @f4 0x140a97e50  bscore/bstarrayalg.h:197
namespace ns_Find_RolloverSuppressedEvent_ArrayEqualFunctor {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t Find_RolloverSuppressedEvent_ArrayEqualFunctor(BSTPointerArray* arArray, void* const* arValue, uint32_t aiStartIndex) {
    int32_t index = -1;
    for (uint32_t i = aiStartIndex; i < arArray->base.size && index == -1; ++i) {
        if (static_cast<void**>(arArray->allocator.data)[i] == *arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_RolloverSuppressedEvent_ArrayEqualFunctor

// @f4 0x140a97ea0  bscore/bstarrayalg.h:220
namespace ns_Find_BSTEventSink_RolloverSuppressedEvent {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t Find_BSTEventSink_RolloverSuppressedEvent(PointerArray* arArray, void* const& arValue)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < arArray->size && index == -1; ++i) {
        if (arArray->elements[i] == arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTEventSink_RolloverSuppressedEvent

// @f4 0x140a97ef0  bscore/bstarrayalg.inl:262
namespace ns_FindFirstGreaterEqualSorted_HUDQuickContainerDataModel {
// Strict ordering comparator used by QuickSort and the sorted array searches.  src: PC_PDB_2019 (class key)
template <class T>
struct ArrayQuickSortFunctor
{
    int operator()(const T& arLeft, const T& arRight) const
    {
        if (arLeft > arRight)
            return 1;
        if (arRight > arLeft)
            return -1;
        return 0;
    }
};

template <class T, class SortFunctor, class Allocator, class Key>
unsigned int FindFirstGreaterEqualSorted(const BSTArray<T, Allocator>& arArray, const Key& arValue, const SortFunctor& arFunctor);

// src: PC_PDB_2019 0x140a97ef0
template <>
unsigned int FindFirstGreaterEqualSorted<unsigned short, ArrayQuickSortFunctor<unsigned short>, BSTSmallArrayHeapAllocator<8>, unsigned short>(
    const BSTArray<unsigned short, BSTSmallArrayHeapAllocator<8> >& arArray,
    const unsigned short& arValue,
    const ArrayQuickSortFunctor<unsigned short>& arFunctor)
{
    int iResult = -1;
    int iLow = 0;
    unsigned int uiSize = arArray.size;
    if (!uiSize)
    {
        iResult = iLow;
    }
    else
    {
        // Q14: binding the loop bounds to inner locals before the binary search keeps iResult in r8d and the buffer in r10.
        int iMin = iLow;
        int iMax = uiSize - 1;
        while (iMin <= iMax && iResult == -1)
        {
            int iMid = iMin + ((iMax - iMin) >> 1);
            const unsigned short* pBuffer = (*reinterpret_cast<const uint32_t*>(arArray.ExtendedBuffer) & 0x80000000u)
                ? reinterpret_cast<const unsigned short*>(arArray.ExtendedBuffer + 8)
                : *reinterpret_cast<const unsigned short* const*>(arArray.ExtendedBuffer + 8);
            int iCmp = arFunctor(arValue, pBuffer[static_cast<unsigned int>(iMid)]);
            if (iCmp < 0)
                iMax = iMid - 1;
            else if (iCmp > 0)
                iMin = iMid + 1;
            else
                iResult = iMid;
        }
        if (iResult == -1)
            iResult = iMin;
    }
    return iResult;
}
}   // namespace ns_FindFirstGreaterEqualSorted_HUDQuickContainerDataModel

// @f4 0x140a97f80  bscore/bstarrayalg.inl:210
namespace ns_FindFirstGreaterEqualSorted_ushort_ArrayQuickSortFunctor_BSTSmallArrayHeapAllocator_8_bool {
// The heap block of a BSTArray that keeps up to N bytes of elements inside the array object.
// Layout: capacity at +0, its top bit set while the elements use the local buffer at +8.
template <unsigned int N>
class BSTSmallArrayHeapAllocator {
public:
    const void* GetData() const {
        return (uiCapacity & 0x80000000u) ? &kData : kData.pHeapBuffer;
    }

    uint32_t uiCapacity;
    union Data {
        void* pHeapBuffer;
        char cLocalBuffer[N];
    } kData;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    const T& operator[](unsigned int index) const {
        return static_cast<const T*>(this->GetData())[index];
    }
};

template <class T>
struct ArrayQuickSortFunctor {
    int operator()(const T& left, const T& right) const {
        if (left > right)
            return 1;
        if (right > left)
            return -1;
        return 0;
    }
};

// src: PC_PDB_2019 0x140a97f80
template <class T, class Functor, class Allocator, class V>
unsigned int FindFirstGreaterEqualSorted(const BSTArray<T, Allocator>& arArray, const V& arValue,
                                         const Functor& arFunctor, bool& arbFoundExact)
{
    unsigned int found = 0xffffffffu;
    arbFoundExact = false;
    if (!arArray.size) {
        found = 0;
    } else {
        int low = 0;
        int high = arArray.size - 1;
        while (low <= high && found == 0xffffffffu) {
            int mid = low + ((high - low) >> 1);
            int comparison = arFunctor(arValue, arArray[mid]);
            if (comparison < 0)
                high = mid - 1;
            else if (comparison > 0)
                low = mid + 1;
            else {
                found = mid;
                arbFoundExact = true;
            }
        }
        if (found == 0xffffffffu)
            found = low;
    }
    return found;
}

template unsigned int FindFirstGreaterEqualSorted<unsigned short, ArrayQuickSortFunctor<unsigned short>,
    BSTSmallArrayHeapAllocator<8>, unsigned short>(const BSTArray<unsigned short, BSTSmallArrayHeapAllocator<8> >&,
    const unsigned short&, const ArrayQuickSortFunctor<unsigned short>&, bool&);
}   // namespace ns_FindFirstGreaterEqualSorted_ushort_ArrayQuickSortFunctor_BSTSmallArrayHeapAllocator_8_bool

// @f4 0x140a98030  bscore/bstarrayalg.inl:262
namespace ns_FindFirstGreaterEqualSorted_InventoryUserUIInterfaceEntry_InventoryUserUIUtils {
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    uint32_t QSize() const { return size; }
    bool QEmpty() const { return size == 0; }
    const T& operator[](unsigned int index) const { return static_cast<const T*>(this->data)[index]; }
};

class InventoryUserUIInterfaceEntry {
public:
    unsigned int hInvHandle;
    unsigned short usStackIndexA[4];
    unsigned char remainder[20];
};
class InventoryUserUIUtils {
public:
    class ItemSorter {
    public:
        int operator()(const InventoryUserUIInterfaceEntry&, const InventoryUserUIInterfaceEntry&) const;
        unsigned char sorterState[152];
        bool sortByCategory;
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

// src: PC_PDB_2019 0x140a98030
template <>
unsigned int FindFirstGreaterEqualSorted<InventoryUserUIInterfaceEntry, InventoryUserUIUtils::ItemSorter, BSTArrayHeapAllocator, InventoryUserUIInterfaceEntry>(
    const BSTArray<InventoryUserUIInterfaceEntry, BSTArrayHeapAllocator>& arr,
    const InventoryUserUIInterfaceEntry& value,
    const InventoryUserUIUtils::ItemSorter& sorter)
{
    bool foundExact = false;
    return FindFirstGreaterEqualSortedImpl(arr, value, sorter, foundExact);
}
}   // namespace ns_FindFirstGreaterEqualSorted_InventoryUserUIInterfaceEntry_InventoryUserUIUtils

// @f4 0x140a980e0  bscore/bstarrayalg.inl:210
namespace ns_FindFirstGreaterEqualSorted_InventoryUserUIInterfaceEntry_InventoryUserUIUtils_ItemSorter_bool {
class InventoryUserUIInterfaceEntry {
public:
    uint64_t hInvHandle;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
};

namespace InventoryUserUIUtils {
class ItemSorter {
public:
    int operator()(const InventoryUserUIInterfaceEntry& arA, const InventoryUserUIInterfaceEntry& arB) const;
};
}

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    const T& operator[](uint32_t auiIndex) const {
        return static_cast<const T*>(data)[auiIndex];
    }
};

// src: PC_PDB_2019 0x140a980e0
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
    InventoryUserUIUtils::ItemSorter,
    BSTArrayHeapAllocator,
    InventoryUserUIInterfaceEntry>(
    const BSTArray<InventoryUserUIInterfaceEntry, BSTArrayHeapAllocator>& arArray,
    const InventoryUserUIInterfaceEntry& arValue,
    const InventoryUserUIUtils::ItemSorter& arFunctor,
    bool& arbFoundExact);
}   // namespace ns_FindFirstGreaterEqualSorted_InventoryUserUIInterfaceEntry_InventoryUserUIUtils_ItemSorter_bool

// @f4 0x140a98190  bscore/BSTArray.h:712
namespace ns_BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_6e1e0665 {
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

uint32_t HUDQuickContainerDataModel_lambda_6e1e0665_operator_call(void* context, Entry* entry);

// Calls the check for each entry in order and stops at the first result other than 1.
uint32_t BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_6e1e0665(EntryArray* entries, void* functor)
{
    uint32_t result = 1;
    for (Entry& entry : *entries) {
        result = HUDQuickContainerDataModel_lambda_6e1e0665_operator_call(functor, &entry);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace ns_BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_6e1e0665

// @f4 0x140a98200  shared/misc/BGSInventoryList.h:151
namespace ns_BGSInventoryList_ForEach_lambda_6e1e0665 {

// Holds a read lock for its lifetime.
class BSAutoReadLock {
public:
    explicit BSAutoReadLock(BSReadWriteLock* lock) : lock(lock) { lock->LockForRead(); }
    ~BSAutoReadLock()
    {
        if (lock) {
            lock->UnlockRead();
        }
    }

    BSReadWriteLock* lock;
};

class LockedVisitor;

struct LockedContainer;

// Walks the guarded container with the visitor. The game keeps no unwind state across this call, so it is
// declared as not throwing.
void BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_6e1e0665(LockedContainer* container, LockedVisitor& visitor) throw();

// src: reasoned name. An owner keeping a container at +0x58 behind a reader/writer lock at +0x78.
struct BGSInventoryList {
    char unk00[0x58];
    char container[0x20];  // 58
    BSReadWriteLock lock;  // 78
    void ForEach(LockedVisitor& visitor);
};

// src: reasoned name (one instance of a locked-container visit template). Visits the container while holding the
// read lock.
void BGSInventoryList::ForEach(LockedVisitor& arFunctor)
{
    BSAutoReadLock locker(&lock);
    BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_6e1e0665(reinterpret_cast<LockedContainer*>(container), arFunctor);
}
}   // namespace ns_BGSInventoryList_ForEach_lambda_6e1e0665

// @f4 0x140a98250  bscore/BSTArray.h:688
namespace ns_BSTArray_ForEach_HealthiestBatteryCollector {
namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
    };
}

class TESBoundObject;

// src: modding community (BSTArray over the shared allocator and base)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    class const_iterator
    {
    public:
        explicit const_iterator(const T* apItem) : pItem(apItem) {}
        bool operator!=(const const_iterator& arRhs) const { return pItem != arRhs.pItem; }
        const_iterator& operator++()
        {
            ++pItem;
            return *this;
        }
        const T& operator*() const { return *pItem; }

        const T* pItem;
    };

    const_iterator begin() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(data)); }
    const_iterator end() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(data) + size); }
};

// src: PC_PDB_2019 (BGSInventoryItem, 16 bytes)
class BGSInventoryItem
{
public:
    TESBoundObject* pObject;
    void* pStackData;
};

namespace
{
    // Finds the power armor battery stack with the most charge.  src: PC_PDB_2019 (HealthiestBatteryCollector; layout
    // from its use: the current item at 0x10, the best charge at 0x18, the stack index at 0x1c)
    class HealthiestBatteryCollector
    {
    public:
        BSContainer::ForEachResult operator()(const BGSInventoryItem& arItem);

        const BGSInventoryItem* pBestItem;
        unsigned int uiBestStackID;
        unsigned int uiPad0C;
        const BGSInventoryItem* pCurrItem;
        float fBestHealth;
        unsigned int uiStackID;
    };
}

extern const float PowerArmor_fNewBatteryCapacity_uValue_str;   // the full battery charge (100)

BSContainer::ForEachResult BGSInventoryItem_ForEachStack_HealthiestBatteryCollector(const BGSInventoryItem& arItem, HealthiestBatteryCollector& arFunctor);   // BGSInventoryItem::ForEachStack<HealthiestBatteryCollector>

// Visits the item's stacks; stops once a full battery was found.
inline BSContainer::ForEachResult HealthiestBatteryCollector::operator()(const BGSInventoryItem& arItem)
{
    pCurrItem = &arItem;
    uiStackID = 0;
    BGSInventoryItem_ForEachStack_HealthiestBatteryCollector(arItem, *this);
    if (fBestHealth < PowerArmor_fNewBatteryCapacity_uValue_str)
        return BSContainer::Continue;
    return BSContainer::Stop;
}

// BSTArray<BGSInventoryItem>::ForEach<HealthiestBatteryCollector>: visits the items until the functor stops.
// src: PC_PDB_2019 0x140a98250
BSContainer::ForEachResult BSTArray_ForEach_HealthiestBatteryCollector(const BSTArray<BGSInventoryItem>& arItems, HealthiestBatteryCollector& functor)
{
    BSContainer::ForEachResult eResult = BSContainer::Continue;
    for (BSTArray<BGSInventoryItem>::const_iterator it = arItems.begin(), itEnd = arItems.end(); it != itEnd; ++it)
    {
        eResult = functor(*it);
        if (eResult != BSContainer::Continue)
            break;
    }
    return eResult;
}
}   // namespace ns_BSTArray_ForEach_HealthiestBatteryCollector

// @f4 0x140a982d0  shared/misc/BGSInventoryList.h:147
namespace ns_BGSInventoryList_ForEach_HealthiestBatteryCollector {

// Holds a read lock for its lifetime.
class BSAutoReadLock {
public:
    explicit BSAutoReadLock(BSReadWriteLock* lock) : lock(lock) { lock->LockForRead(); }
    ~BSAutoReadLock()
    {
        if (lock) {
            lock->UnlockRead();
        }
    }

    BSReadWriteLock* lock;
};

class LockedVisitor;

struct LockedContainer;

// Walks the guarded container with the visitor. The game keeps no unwind state across this call, so it is
// declared as not throwing.
void BSTArray_ForEach_HealthiestBatteryCollector(LockedContainer* container, LockedVisitor& visitor) throw();

// src: reasoned name. An owner keeping a container at +0x58 behind a reader/writer lock at +0x78.
struct BGSInventoryList {
    char unk00[0x58];
    char container[0x20];  // 58
    BSReadWriteLock lock;  // 78
    void ForEach(LockedVisitor& visitor);
};

// src: reasoned name (one instance of a locked-container visit template). Visits the container while holding the
// read lock.
void BGSInventoryList::ForEach(LockedVisitor& arFunctor)
{
    BSAutoReadLock locker(&lock);
    BSTArray_ForEach_HealthiestBatteryCollector(reinterpret_cast<LockedContainer*>(container), arFunctor);
}
}   // namespace ns_BGSInventoryList_ForEach_HealthiestBatteryCollector

// @f4 0x140a98320  shared/formcomponents/TESContainer.h:183
namespace ns_TESContainer_ForEachContainerObject_lambda_8fb24c64 {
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

uint32_t HUDQuickContainerDataModel_lambda_6e1e0665_operator_call(void* owner, BGSInventoryItem* target);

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
        result = HUDQuickContainerDataModel_lambda_6e1e0665_operator_call(holder->owner, holder->target);
    }
    return result;
}
// Applies each record in the list to the holder's target until one step returns something other than 1.
uint32_t TESContainer_ForEachContainerObject_lambda_8fb24c64(TESContainer* list, Holder* arFunc)
{
    uint32_t result = 1;
    for (uint32_t index = 0; index < list->uiNumContainerObjects; ++index) {
        result = ApplyRecord(list->pContainerObjectsA[index], arFunc);
        if (result != 1)
            index = list->uiNumContainerObjects;
    }
    return result;
}
}   // namespace ns_TESContainer_ForEachContainerObject_lambda_8fb24c64

// @f4 0x140a983b0  shared/formcomponents/TESContainer.h:183
namespace ns_TESContainer_ForEachContainerObject_lambda_c6d52081 {
namespace BSContainer {enum ForEachResult{kStop,kContinue};}
struct BSTSmartPointerIntrusiveRefCount;
template<class T,class Manager=BSTSmartPointerIntrusiveRefCount>class BSTSmartPointer {public:T* pPtr;};
class TESBoundObject;
class BGSInventoryItem {
public:
 class Stack:public BSIntrusiveRefCounted {public:virtual ~Stack();BSTSmartPointer<Stack> spNextStack;BSTSmartPointer<ExtraDataList> spExtra;unsigned int uiCount;unsigned short usFlags;};
 TESBoundObject* pObject;BSTSmartPointer<Stack> spStackData;
};
class ContainerObject {public:unsigned int uiCount;TESBoundObject* pObject;};
class TESContainer:public BaseFormComponent {
public:ContainerObject** pContainerObjectsA;unsigned int uiNumContainerObjects;
 template<class F>BSContainer::ForEachResult ForEachContainerObject(const F&);
};
namespace {
class HealthiestBatteryCollector {
public:TESBoundObject* pBestObj;unsigned int uiBestStackID;const BGSInventoryItem* pCurrItem;float fBestHealth;unsigned int uiStackID;
};
}
// BGSInventoryItem::ForEachStack<HealthiestBatteryCollector>, whose name is not yet bound.
BSContainer::ForEachResult BGSInventoryItem_ForEachStack_HealthiestBatteryCollector(const BGSInventoryItem*,HealthiestBatteryCollector&);
extern float PowerArmor_fNewBatteryCapacity_uValue_str;
struct ItemBatteryVisitor {
 mutable HealthiestBatteryCollector collector;
 BSContainer::ForEachResult operator()(const BGSInventoryItem& item)const {
  collector.pCurrItem=&item;collector.uiStackID=0;
  BGSInventoryItem_ForEachStack_HealthiestBatteryCollector(&item,collector);
  return static_cast<BSContainer::ForEachResult>(PowerArmor_fNewBatteryCapacity_uValue_str>collector.fBestHealth);
 }
};
struct ContainerBatteryVisitor {
 BGSInventoryItem& item;ItemBatteryVisitor& functor;
 BSContainer::ForEachResult operator()(const ContainerObject* entry)const {
  BSContainer::ForEachResult result=BSContainer::kContinue;
  if(entry) {
   unsigned int count=entry->uiCount;
   BGSInventoryItem& current=item;
   current.pObject=entry->pObject;
   if(current.spStackData.pPtr)current.spStackData.pPtr->uiCount=count<1?1:count;
   result=functor(item);
  }
  return result;
 }
};
// src: PC_PDB_2019 0x140a983b0
// src: reasoned name for the container battery visitor and captures
template<>
BSContainer::ForEachResult TESContainer::ForEachContainerObject<ContainerBatteryVisitor>(const ContainerBatteryVisitor& arFunc) {
 using namespace BSContainer;
 ForEachResult result=kContinue;
 for(unsigned int i=0;i<uiNumContainerObjects;++i) {
  result=arFunc(pContainerObjectsA[i]);
  if(result!=kContinue)i=uiNumContainerObjects;
 }
 return result;
}
}   // namespace ns_TESContainer_ForEachContainerObject_lambda_c6d52081

// @f4 0x140a98470  shared/extradata/ExtraDataList.h:1110
namespace ns_ExtraDataList_ForEachDroppedItem_lambda_bba0e22e {
// ExtraDataList_ForEachDroppedItem_lambda_bba0e22e: ExtraDataList::ForEachDroppedItem<lambda>  // src: PC_PDB_2019 0x140a98470

struct TESObjectREFR;

struct DropItemHandle
{
    unsigned int iBits;
};

typedef BSSimpleList<DropItemHandle> DroppedItemList;

struct BSPointerHandleSmartPointer
{
    TESObjectREFR* m_pObject;
};

struct DropItemFunc
{
    void* arContainer;
    bool* addedTempItem;
};

// BSHandleRefObject subobject of TESObjectREFR. // src: PDB 1.10.155
struct BSHandleRefObject
{
    virtual void ReleaseRef() {}
    virtual void DeleteThis() {}
    volatile long m_uiRefCount; // +8
};

// Layout of TESObjectREFR for the fields this walk touches. // src: PDB 1.10.155
class TESBoundObject;
struct TESObjectREFR
{
    char pad0[0x10];
    unsigned int iFormFlags; // +0x10
    char pad1[0x0c];
    BSHandleRefObject handleRefObject; // +0x20
    char pad2[0xb0];
    TESBoundObject* dataObjectReference; // +0xe0
    char pad3[0x18];
    ExtraDataList* extraListPtr; // +0x100
};


extern "C" {
DroppedItemList* ExtraDataList_GetDroppedItemList(void* extraDataList);
__declspec(noalias) void BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(unsigned int* handle, BSPointerHandleSmartPointer* out);
bool ExtraDataList_GetIsPlayableDroppedWeapon(TESObjectREFR* object);
void BGSInventoryItem_ctor_ExtraDataList(void* item, void* form, void* extraList, unsigned int count);
void TESObjectREFR_AddTemporaryInventoryItem(void* container, void* item);
void BGSInventoryItem_dtor(void* item);
void BSSimpleList_RemoveAll(void* list, void* unused1, void* unused2);
void MemoryManager_UpdateInitState(void* cbuffer, unsigned int* fence);
void MemoryManager_Deallocate(void* cbuffer, void* ptr, bool useTempAllocator);
}

extern unsigned char MemoryManager_Instance_cbuffer[];
extern unsigned MemoryManager_Instance_uiinitFence;

void ExtraDataList_ForEachDroppedItem_lambda_bba0e22e(void* thisPtr, const DropItemFunc* arFunc)
{
    DroppedItemList* dropped = ExtraDataList_GetDroppedItemList(thisPtr);
    if (dropped != nullptr)
    {
        DropItemHandle href;
        BSPointerHandleSmartPointer spref;
        while (dropped != nullptr)
        {
            if (dropped->m_item.iBits == 0)
                break;

            href.iBits = dropped->m_item.iBits;
            spref.m_pObject = nullptr;
            BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(&href.iBits, &spref);
            TESObjectREFR* object = spref.m_pObject;
            if (object != nullptr)
            {
                if (ExtraDataList_GetIsPlayableDroppedWeapon(object))
                {
                    unsigned int formFlags = object->iFormFlags;
                    unsigned char batteryFlag = (unsigned char)((formFlags >> 11) & 1);
                    unsigned char questFlag = (unsigned char)((formFlags >> 5) & 1);
                    if (batteryFlag == 0 && questFlag == 0)
                    {
                        BGSInventoryItem item;
                        BGSInventoryItem_ctor_ExtraDataList(&item, object->dataObjectReference, object->extraListPtr, 1);
                        TESObjectREFR_AddTemporaryInventoryItem(arFunc->arContainer, &item);
                        *arFunc->addedTempItem = true;
                        BGSInventoryItem_dtor(&item);
                    }
                }

                dropped = dropped->m_pkNext;
                BSHandleRefObject* refObject = &object->handleRefObject;
                if ((_InterlockedDecrement(&refObject->m_uiRefCount) & 0x3ff) == 0)
                    refObject->DeleteThis();
            }
            else
            {
                DroppedItemList* next = dropped->m_pkNext;
                if (next != nullptr)
                {
                    dropped->m_pkNext = next->m_pkNext;
                    dropped->m_item.iBits = next->m_item.iBits;
                    next->m_pkNext = nullptr;
                    BSSimpleList_RemoveAll(next, nullptr, nullptr);
                    if (MemoryManager_Instance_uiinitFence != 2)
                        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, next, false);
                }
                else
                {
                    dropped->m_item.iBits = 0;
                }
            }
        }
    }
}
}   // namespace ns_ExtraDataList_ForEachDroppedItem_lambda_bba0e22e

// @f4 0x140a985c0  game/interface/InventoryUserUIInterface.h:188
namespace ns_InventoryUserUIInterface_ForEachEntry_lambda_9bc426d7 {
// BSTArrayAllocatorFunctor<BSScrapArrayAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

class ScrapHeap;

// The scrap-heap block of a BSScrapArray.  src: PC_PDB_2019 (layout)
class BSScrapArrayAllocator {
public:
    ScrapHeap* pScrapHeap;
    void* pBuffer;
    uint32_t uiAllocSize;
};

// A BSTArrayAllocatorFunctor<BSScrapArrayAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSScrapArrayAllocator* allocator;
};

// BGSInventoryInterface.  src: f4decomp_symbols.json (BGSInventoryInterface::IsValidHandle)
class BGSInventoryInterface {
public:
    static bool IsValidHandle(const uint32_t& handle);
};

// A BSTSmallArray<unsigned short, 4>: the capacity with a "local storage" flag in the top bit, then the items.
struct Unknown_StackIndexArray {
    uint32_t capacityAndFlag;
    union {
        uint16_t* heap;
        uint16_t local[4];
    };
    BSTArrayBase base;
};

// InventoryUserUIInterfaceEntry: an inventory handle and the indices of its stacks.
// src: PC_PDB_2019 InventoryUserUIInterfaceEntry (layout)
struct Unknown_Entry {
    uint32_t hInvHandle;
    Unknown_StackIndexArray usStackIndexA;
};

// A BSScrapArray<const InventoryUserUIInterfaceEntry*>.
class Unknown_EntryList : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    void Add(const Unknown_Entry* const& item)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), uiAllocSize, sizeof(const Unknown_Entry*));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        new (static_cast<const Unknown_Entry**>(pBuffer) + index) const Unknown_Entry*(item);
    }
};

// The lambda's capture: the list, by reference.
struct Unknown_Lambda {
    Unknown_EntryList& entries;
};

// A position in the array.
class Unknown_Iterator {
public:
    explicit Unknown_Iterator(Unknown_Entry* item) : item(item) {}
    Unknown_Entry& operator*() const { return *item; }
    Unknown_Iterator& operator++()
    {
        ++item;
        return *this;
    }
    bool operator!=(const Unknown_Iterator& other) const { return item != other.item; }

    Unknown_Entry* item;
};

// A BSTArray<InventoryUserUIInterfaceEntry, BSTArrayHeapAllocator>.
class Unknown_Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    Unknown_Iterator begin()
    {
        Unknown_Entry* first = nullptr;
        if (size) {
            first = static_cast<Unknown_Entry*>(data);
        }
        return Unknown_Iterator(first);
    }
    Unknown_Iterator end()
    {
        Unknown_Entry* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<Unknown_Entry*>(data) + size;
        }
        return Unknown_Iterator(last);
    }
};

// A BSTArray<BSTEventSink<InvInterfaceStateChangeEvent>*, BSTArrayHeapAllocator>.
class Unknown_SinkArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// BSTEventSource<InvInterfaceStateChangeEvent>: its lock, sinks, pending sinks and notification depth.
struct Unknown_EventSource {
    BSSpinLock lock;
    Unknown_SinkArray sinks;
    Unknown_SinkArray pendingRegisters;
    Unknown_SinkArray pendingUnregisters;
    int8_t notifying;
};

// InventoryUserUIInterface.  src: PC_PDB_2019 InventoryUserUIInterface (layout)
class InventoryUserUIInterface {
public:
    // InventoryUserUIInterface::ForEachEntry<lambda>  src: PC_PDB_2019 0x140a985c0
    void ForEachEntry(Unknown_Lambda& arForEachFunc);

    Unknown_EventSource eventSource;
    uint32_t hInventoryRef;
    Unknown_Array StackedEntriesA;
    bool bEntriesInvalid;
};

// Collects every entry with a valid handle, stopping when the entries become invalid.
void InventoryUserUIInterface::ForEachEntry(Unknown_Lambda& arForEachFunc)
{
    for (auto& entry : StackedEntriesA) {
        if (bEntriesInvalid) {
            break;
        }
        if (BGSInventoryInterface::IsValidHandle(entry.hInvHandle)) {
            arForEachFunc.entries.Add(&entry);
        }
    }
}
}   // namespace ns_InventoryUserUIInterface_ForEachEntry_lambda_9bc426d7

// @f4 0x140a98690  game/interface/InventoryUserUIInterface.h:95
namespace ns_InventoryUserUIInterfaceEntry_ForEachEntryStack_lambda_b0f377e1 {
struct Handle
{
    uint64_t value;
};

struct BGSInventoryItem;
struct BGSInventoryInterface;

extern BGSInventoryInterface* BSTSingletonSDMBase_pinstanceS_BGSInventoryInterface;

const BGSInventoryItem* BGSInventoryInterface_RequestInventoryItem(BGSInventoryInterface* interface, const Handle& handle);

struct lambda_9e6bff8b1a74fabc665ec2088b6c2eac
{
    const Handle* handle;
    uint32_t* itemStackID;
    uint32_t* ourStackID;
    const void* functor;
};

void BGSInventoryItem_ForEachStack_lambda_49a499ea(const BGSInventoryItem* item, const lambda_9e6bff8b1a74fabc665ec2088b6c2eac& functor);

struct InventoryUserUIInterfaceEntry
{
    Handle hInvHandle;
    uint8_t usStackIndexA[24];

    void ForEachEntryStack(const void* arFunctor) const;
};

void InventoryUserUIInterfaceEntry::ForEachEntryStack(const void* arFunctor) const
{
    const BGSInventoryItem* item = BGSInventoryInterface_RequestInventoryItem(BSTSingletonSDMBase_pinstanceS_BGSInventoryInterface, hInvHandle);
    if (item) {
        uint32_t uiourStackID = 0;
        uint32_t uiitemStackID = 0;
        lambda_9e6bff8b1a74fabc665ec2088b6c2eac functor;
        functor.handle = &hInvHandle;
        functor.itemStackID = &uiourStackID;
        functor.ourStackID = &uiitemStackID;
        functor.functor = arFunctor;
        BGSInventoryItem_ForEachStack_lambda_49a499ea(item, functor);
    }
}
}   // namespace ns_InventoryUserUIInterfaceEntry_ForEachEntryStack_lambda_b0f377e1

// @f4 0x140a98700  game/interface/InventoryUserUIInterface.h:95
namespace ns_InventoryUserUIInterfaceEntry_ForEachEntryStack_lambda_c4ac2de4 {
struct Handle
{
    uint64_t value;
};

struct BGSInventoryItem;
struct BGSInventoryInterface;

extern BGSInventoryInterface* BSTSingletonSDMBase_pinstanceS_BGSInventoryInterface;

const BGSInventoryItem* BGSInventoryInterface_RequestInventoryItem(BGSInventoryInterface* interface, const Handle& handle);

struct lambda_9e6bff8b1a74fabc665ec2088b6c2eac
{
    const Handle* handle;
    uint32_t* itemStackID;
    uint32_t* ourStackID;
    const void* functor;
};

void BGSInventoryItem_ForEachStack_lambda_9e6bff8b(const BGSInventoryItem* item, const lambda_9e6bff8b1a74fabc665ec2088b6c2eac& functor);

struct InventoryUserUIInterfaceEntry
{
    Handle hInvHandle;
    uint8_t usStackIndexA[24];

    void ForEachEntryStack(const void* arFunctor) const;
};

// src: PC_PDB_2019 0x140a98700
void InventoryUserUIInterfaceEntry::ForEachEntryStack(const void* arFunctor) const
{
    const BGSInventoryItem* item = BGSInventoryInterface_RequestInventoryItem(BSTSingletonSDMBase_pinstanceS_BGSInventoryInterface, hInvHandle);
    if (item) {
        uint32_t uiourStackID = 0;
        uint32_t uiitemStackID = 0;
        lambda_9e6bff8b1a74fabc665ec2088b6c2eac functor;
        functor.handle = &hInvHandle;
        functor.itemStackID = &uiourStackID;
        functor.ourStackID = &uiitemStackID;
        functor.functor = arFunctor;
        BGSInventoryItem_ForEachStack_lambda_9e6bff8b(item, functor);
    }
}
}   // namespace ns_InventoryUserUIInterfaceEntry_ForEachEntryStack_lambda_c4ac2de4

// @f4 0x140a98af0  shared/misc/BGSInventoryItem.h:265
namespace ns_BGSInventoryItem_ForEachStack_lambda_49a499ea {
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
extern "C" ForEachResult HUDQuickContainerDataModel_lambda_b0f377e1_operator_call(const ItemFunctor* apThis, Stack& arStack, uint32_t auiStackID);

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
ForEachResult BGSInventoryItem_ForEachStack_lambda_49a499ea(const BGSInventoryItem* apItem, const Lambda& arFunctor)
{
	ForEachResult result = kContinue;
	Stack* s = apItem->spStackData;
	do {
		if (!s) break;
		ForEachResult res = kContinue;
		const SmallArrayUInt16& indices = arFunctor.entry.usStackIndexA;
		const uint16_t* pIndex = indices.uiUsingInternalBuffer ? indices.Buffer.InternalA : indices.Buffer.pExternal;
		if (pIndex[arFunctor.uiourStackID] == arFunctor.uiitemStackID) {
			res = HUDQuickContainerDataModel_lambda_b0f377e1_operator_call(&arFunctor.functor, *s, arFunctor.uiitemStackID);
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
}   // namespace ns_BGSInventoryItem_ForEachStack_lambda_49a499ea

// @f4 0x140a98ba0  shared/misc/BGSInventoryItem.h:265
namespace ns_BGSInventoryItem_ForEachStack_lambda_9e6bff8b {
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
extern "C" ForEachResult HUDQuickContainerDataModel_lambda_c4ac2de4_operator_call(const ItemFunctor* apThis, Stack& arStack, uint32_t auiStackID);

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
ForEachResult BGSInventoryItem_ForEachStack_lambda_9e6bff8b(const BGSInventoryItem* apItem, const Lambda& arFunctor)
{
	ForEachResult result = kContinue;
	Stack* s = apItem->spStackData;
	do {
		if (!s) break;
		ForEachResult res = kContinue;
		const SmallArrayUInt16& indices = arFunctor.entry.usStackIndexA;
		const uint16_t* pIndex = indices.uiUsingInternalBuffer ? indices.Buffer.InternalA : indices.Buffer.pExternal;
		if (pIndex[arFunctor.uiourStackID] == arFunctor.uiitemStackID) {
			res = HUDQuickContainerDataModel_lambda_c4ac2de4_operator_call(&arFunctor.functor, *s, arFunctor.uiitemStackID);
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
}   // namespace ns_BGSInventoryItem_ForEachStack_lambda_9e6bff8b

// @f4 0x140a98cf0  bscore/bstsingleton.h:186
namespace ns_BSTSingletonSDM_InitSDM_OpenContainerMenuEventData {
extern unsigned char BSTSingletonSDMOpStaticBuffer_cBuffer_OpenContainerMenuEventData[];
extern void* BSTSingletonSDMBase_pinstanceS_OpenContainerMenuEventData;
void* BSTGlobalEvent_EventSource_OpenContainerMenuEventData_ctor(void*, void*);

void BSTSingletonSDM_InitSDM_OpenContainerMenuEventData(void* aArg1)
{
    if (BSTSingletonSDMBase_pinstanceS_OpenContainerMenuEventData == 0)
    {
        BSTSingletonSDMBase_pinstanceS_OpenContainerMenuEventData = BSTGlobalEvent_EventSource_OpenContainerMenuEventData_ctor(BSTSingletonSDMOpStaticBuffer_cBuffer_OpenContainerMenuEventData, aArg1);
    }
}
}   // namespace ns_BSTSingletonSDM_InitSDM_OpenContainerMenuEventData

// @f4 0x140a98d20  bscore/bstsingleton.h:186
namespace ns_BSTSingletonSDM_InitSDM_BSTValueRequestEvent_BlockPipboyOpeningEvent {
extern unsigned char BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_BlockPipboyOpeningEvent[];
extern void* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_BlockPipboyOpeningEvent;
void* BSTGlobalEvent_EventSource_ctor_BlockPipboyOpeningEvent(void*, void*);

void BSTSingletonSDM_InitSDM_BSTValueRequestEvent_BlockPipboyOpeningEvent(void* aArg1)
{
    if (BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_BlockPipboyOpeningEvent == 0)
    {
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_BlockPipboyOpeningEvent = BSTGlobalEvent_EventSource_ctor_BlockPipboyOpeningEvent(BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_BlockPipboyOpeningEvent, aArg1);
    }
}
}   // namespace ns_BSTSingletonSDM_InitSDM_BSTValueRequestEvent_BlockPipboyOpeningEvent

// @f4 0x140a98d50  bscore/bstsingleton.h:186
namespace ns_BSTSingletonSDM_InitSDM_BSTValueRequestEvent_IsPipboyActiveEvent {
extern unsigned char BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_IsPipboyActiveEvent[];
extern void* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_IsPipboyActiveEvent;
void* BSTGlobalEvent_EventSource_BSTValueRequestEvent_IsPipboyActiveEvent_ctor(void*, void*);

void BSTSingletonSDM_InitSDM_BSTValueRequestEvent_IsPipboyActiveEvent(void* aArg1)
{
    if (BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_IsPipboyActiveEvent == 0)
    {
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_IsPipboyActiveEvent = BSTGlobalEvent_EventSource_BSTValueRequestEvent_IsPipboyActiveEvent_ctor(BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_IsPipboyActiveEvent, aArg1);
    }
}
}   // namespace ns_BSTSingletonSDM_InitSDM_BSTValueRequestEvent_IsPipboyActiveEvent

// @f4 0x140a98d80  bscore/bstsingleton.h:186
extern unsigned char BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_RolloverSuppressedEvent[];
extern void* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_RolloverSuppressedEvent;
void* BSTGlobalEvent_EventSource_ctor_RolloverSuppressedEvent(void*, void*);

void BSTSingletonSDM_InitSDM_BSTValueRequestEvent_RolloverSuppressedEvent(void* apArg1)
{
    if (BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_RolloverSuppressedEvent == 0)
    {
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_RolloverSuppressedEvent = BSTGlobalEvent_EventSource_ctor_RolloverSuppressedEvent(BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_RolloverSuppressedEvent, apArg1);
    }
}

// @f4 0x140a98db0  bscore/bstsingleton.h:186
namespace ns_BSTSingletonSDM_InitSDM_BSTGlobalEvent_BlockPipboyOpeningEvent {
extern unsigned char BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_BlockPipboyOpeningEvent[];
extern void* BSTSingletonSDMBase_pinstanceS_EventSource_BlockPipboyOpeningEvent;
void* BSTGlobalEvent_EventSource_BlockPipboyOpeningEvent_ctor(void*, void*);

void BSTSingletonSDM_InitSDM_BSTGlobalEvent_BlockPipboyOpeningEvent(void* aArg1)
{
    if (BSTSingletonSDMBase_pinstanceS_EventSource_BlockPipboyOpeningEvent == 0)
    {
        BSTSingletonSDMBase_pinstanceS_EventSource_BlockPipboyOpeningEvent = BSTGlobalEvent_EventSource_BlockPipboyOpeningEvent_ctor(BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_BlockPipboyOpeningEvent, aArg1);
    }
}
}   // namespace ns_BSTSingletonSDM_InitSDM_BSTGlobalEvent_BlockPipboyOpeningEvent

// @f4 0x140a98de0  bscore/bstsingleton.h:186
namespace ns_BSTSingletonSDM_InitSDM_BSTGlobalEvent_IsPipboyActiveEvent {
extern unsigned char BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_IsPipboyActiveEvent[];
extern void* BSTSingletonSDMBase_pinstanceS_EventSource_IsPipboyActiveEvent;
void* BSTGlobalEvent_EventSource_IsPipboyActiveEvent_ctor(void*, void*);

void BSTSingletonSDM_InitSDM_BSTGlobalEvent_IsPipboyActiveEvent(void* aArg1)
{
    if (BSTSingletonSDMBase_pinstanceS_EventSource_IsPipboyActiveEvent == 0)
    {
        BSTSingletonSDMBase_pinstanceS_EventSource_IsPipboyActiveEvent = BSTGlobalEvent_EventSource_IsPipboyActiveEvent_ctor(BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_IsPipboyActiveEvent, aArg1);
    }
}
}   // namespace ns_BSTSingletonSDM_InitSDM_BSTGlobalEvent_IsPipboyActiveEvent

// @f4 0x140a98e10  bscore/bstsingleton.h:186
namespace ns_BSTSingletonSDM_InitSDM_BSTGlobalEvent_QuickContainerStateRequiresUpdate {
struct KillSDMEventSource; // src: PDB 1.10.155

extern void* BSTSingletonSDMBase_pinstanceS_EventSource_QuickContainerStateRequiresUpdate;
extern unsigned char BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_QuickContainerStateRequiresUpdate[];

void* BSTGlobalEvent_EventSource_QuickContainerStateRequiresUpdate_ctor(void* cBuffer, KillSDMEventSource* aArg1);

// src: PDB 1.10.155
// BSTSingletonSDM<BSTGlobalEvent::EventSource<QuickContainerStateRequiresUpdate>,BSTSingletonSDMOpStaticBuffer>::InitSDM<BSTGlobalEvent::KillSDMEventSource *>
void BSTSingletonSDM_InitSDM_BSTGlobalEvent_QuickContainerStateRequiresUpdate(KillSDMEventSource* aArg1)
{
    if (BSTSingletonSDMBase_pinstanceS_EventSource_QuickContainerStateRequiresUpdate == nullptr) {
        BSTSingletonSDMBase_pinstanceS_EventSource_QuickContainerStateRequiresUpdate = BSTGlobalEvent_EventSource_QuickContainerStateRequiresUpdate_ctor(BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_QuickContainerStateRequiresUpdate, aArg1);
    }
}
}   // namespace ns_BSTSingletonSDM_InitSDM_BSTGlobalEvent_QuickContainerStateRequiresUpdate

// @f4 0x140a98e40  bscore/bstsingleton.h:186
namespace ns_BSTSingletonSDM_InitSDM_BSTGlobalEvent_RolloverSuppressedEvent {
extern unsigned char BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_RolloverSuppressedEvent[];
extern void* BSTSingletonSDMBase_pinstanceS_EventSource_RolloverSuppressedEvent;
void* BSTGlobalEvent_EventSource_RolloverSuppressedEvent_ctor(void*, void*);

void BSTSingletonSDM_InitSDM_BSTGlobalEvent_RolloverSuppressedEvent(void* aArg1)
{
    if (BSTSingletonSDMBase_pinstanceS_EventSource_RolloverSuppressedEvent == 0)
    {
        BSTSingletonSDMBase_pinstanceS_EventSource_RolloverSuppressedEvent = BSTGlobalEvent_EventSource_RolloverSuppressedEvent_ctor(BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_RolloverSuppressedEvent, aArg1);
    }
}
}   // namespace ns_BSTSingletonSDM_InitSDM_BSTGlobalEvent_RolloverSuppressedEvent

// @f4 0x140a98e70  bscore/bstsingleton.h:111
namespace ns_BSTSingletonSDMBase_InitSDM_OpenContainerMenuEventData {
extern unsigned char BSTSingletonSDMOpStaticBuffer_cBuffer_OpenContainerMenuEventData[];
extern void* BSTSingletonSDMBase_pinstanceS_OpenContainerMenuEventData;
void* BSTGlobalEvent_EventSource_OpenContainerMenuEventData_ctor(void*, void*);

void BSTSingletonSDMBase_InitSDM_OpenContainerMenuEventData(void* aArg1)
{
    if (BSTSingletonSDMBase_pinstanceS_OpenContainerMenuEventData == 0)
    {
        BSTSingletonSDMBase_pinstanceS_OpenContainerMenuEventData = BSTGlobalEvent_EventSource_OpenContainerMenuEventData_ctor(BSTSingletonSDMOpStaticBuffer_cBuffer_OpenContainerMenuEventData, aArg1);
    }
}
}   // namespace ns_BSTSingletonSDMBase_InitSDM_OpenContainerMenuEventData

// @f4 0x140a98ea0  bscore/bstsingleton.h:111
namespace ns_BSTSingletonSDMBase_InitSDM_BSTValueRequestEvent_BlockPipboyOpeningEvent {
extern unsigned char BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_BlockPipboyOpeningEvent[];
extern void* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_BlockPipboyOpeningEvent;
void* BSTGlobalEvent_EventSource_ctor_BlockPipboyOpeningEvent(void*, void*);

void BSTSingletonSDMBase_InitSDM_BSTValueRequestEvent_BlockPipboyOpeningEvent(void* aArg1)
{
    if (BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_BlockPipboyOpeningEvent == 0)
    {
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_BlockPipboyOpeningEvent = BSTGlobalEvent_EventSource_ctor_BlockPipboyOpeningEvent(BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_BlockPipboyOpeningEvent, aArg1);
    }
}
}   // namespace ns_BSTSingletonSDMBase_InitSDM_BSTValueRequestEvent_BlockPipboyOpeningEvent

// @f4 0x140a98ed0  bscore/bstsingleton.h:111
namespace ns_BSTSingletonSDMBase_InitSDM_BSTValueRequestEvent_IsPipboyActiveEvent {
extern unsigned char BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_IsPipboyActiveEvent[];
extern void* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_IsPipboyActiveEvent;
void* BSTGlobalEvent_EventSource_BSTValueRequestEvent_IsPipboyActiveEvent_ctor(void*, void*);

void BSTSingletonSDMBase_InitSDM_BSTValueRequestEvent_IsPipboyActiveEvent(void* aArg1)
{
    if (BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_IsPipboyActiveEvent == 0)
    {
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_IsPipboyActiveEvent = BSTGlobalEvent_EventSource_BSTValueRequestEvent_IsPipboyActiveEvent_ctor(BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_IsPipboyActiveEvent, aArg1);
    }
}
}   // namespace ns_BSTSingletonSDMBase_InitSDM_BSTValueRequestEvent_IsPipboyActiveEvent

// @f4 0x140a98f00  bscore/bstsingleton.h:111
namespace ns_BSTSingletonSDMBase_InitSDM_BSTValueRequestEvent_RolloverSuppressedEvent {
extern unsigned char BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_RolloverSuppressedEvent[];
extern void* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_RolloverSuppressedEvent;
void* BSTGlobalEvent_EventSource_ctor_RolloverSuppressedEvent(void*, void*);

void BSTSingletonSDMBase_InitSDM_BSTValueRequestEvent_RolloverSuppressedEvent(void* aArg1)
{
    if (BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_RolloverSuppressedEvent == 0)
    {
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_RolloverSuppressedEvent = BSTGlobalEvent_EventSource_ctor_RolloverSuppressedEvent(BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_RolloverSuppressedEvent, aArg1);
    }
}
}   // namespace ns_BSTSingletonSDMBase_InitSDM_BSTValueRequestEvent_RolloverSuppressedEvent

// @f4 0x140a98f30  bscore/bstsingleton.h:111
namespace ns_BSTSingletonSDMBase_InitSDM_EventSource_BlockPipboyOpeningEvent {
extern unsigned char BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_BlockPipboyOpeningEvent[];
extern void* BSTSingletonSDMBase_pinstanceS_EventSource_BlockPipboyOpeningEvent;
void* BSTGlobalEvent_EventSource_BlockPipboyOpeningEvent_ctor(void*, void*);

void BSTSingletonSDMBase_InitSDM_EventSource_BlockPipboyOpeningEvent(void* aArg1)
{
    if (BSTSingletonSDMBase_pinstanceS_EventSource_BlockPipboyOpeningEvent == 0)
    {
        BSTSingletonSDMBase_pinstanceS_EventSource_BlockPipboyOpeningEvent = BSTGlobalEvent_EventSource_BlockPipboyOpeningEvent_ctor(BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_BlockPipboyOpeningEvent, aArg1);
    }
}
}   // namespace ns_BSTSingletonSDMBase_InitSDM_EventSource_BlockPipboyOpeningEvent

// @f4 0x140a98f60  bscore/bstsingleton.h:111
namespace ns_BSTSingletonSDMBase_InitSDM_EventSource_IsPipboyActiveEvent {
extern unsigned char BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_IsPipboyActiveEvent[];
extern void* BSTSingletonSDMBase_pinstanceS_EventSource_IsPipboyActiveEvent;
void* BSTGlobalEvent_EventSource_IsPipboyActiveEvent_ctor(void*, void*);

void BSTSingletonSDMBase_InitSDM_EventSource_IsPipboyActiveEvent(void* aArg1)
{
    if (BSTSingletonSDMBase_pinstanceS_EventSource_IsPipboyActiveEvent == 0)
    {
        BSTSingletonSDMBase_pinstanceS_EventSource_IsPipboyActiveEvent = BSTGlobalEvent_EventSource_IsPipboyActiveEvent_ctor(BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_IsPipboyActiveEvent, aArg1);
    }
}
}   // namespace ns_BSTSingletonSDMBase_InitSDM_EventSource_IsPipboyActiveEvent

// @f4 0x140a98f90  bscore/bstsingleton.h:111
namespace ns_BSTSingletonSDMBase_InitSDM_EventSource_QuickContainerStateRequiresUpdate {
extern unsigned char BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_QuickContainerStateRequiresUpdate[];
extern void* BSTSingletonSDMBase_pinstanceS_EventSource_QuickContainerStateRequiresUpdate;
void* BSTGlobalEvent_EventSource_QuickContainerStateRequiresUpdate_ctor(void*, void*);

void BSTSingletonSDMBase_InitSDM_EventSource_QuickContainerStateRequiresUpdate(void* aArg1)
{
    if (BSTSingletonSDMBase_pinstanceS_EventSource_QuickContainerStateRequiresUpdate == 0)
    {
        BSTSingletonSDMBase_pinstanceS_EventSource_QuickContainerStateRequiresUpdate = BSTGlobalEvent_EventSource_QuickContainerStateRequiresUpdate_ctor(BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_QuickContainerStateRequiresUpdate, aArg1);
    }
}
}   // namespace ns_BSTSingletonSDMBase_InitSDM_EventSource_QuickContainerStateRequiresUpdate

// @f4 0x140a98fc0  bscore/bstsingleton.h:111
namespace ns_BSTSingletonSDMBase_InitSDM_EventSource_RolloverSuppressedEvent {
extern unsigned char BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_RolloverSuppressedEvent[];
extern void* BSTSingletonSDMBase_pinstanceS_EventSource_RolloverSuppressedEvent;
void* BSTGlobalEvent_EventSource_RolloverSuppressedEvent_ctor(void*, void*);

void BSTSingletonSDMBase_InitSDM_EventSource_RolloverSuppressedEvent(void* aArg1)
{
    if (BSTSingletonSDMBase_pinstanceS_EventSource_RolloverSuppressedEvent == 0)
    {
        BSTSingletonSDMBase_pinstanceS_EventSource_RolloverSuppressedEvent = BSTGlobalEvent_EventSource_RolloverSuppressedEvent_ctor(BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_RolloverSuppressedEvent, aArg1);
    }
}
}   // namespace ns_BSTSingletonSDMBase_InitSDM_EventSource_RolloverSuppressedEvent

// @f4 0x140a98ff0  bscore/bstarrayalg.h:305
namespace ns_IsInArray_InvInterfaceStateChangeEvent_ArrayEqualFunctor {
struct RegistryEntry;

struct RegistryEntries
{
    RegistryEntry** entries;
    uint32_t capacity;
    uint32_t storageFlags;
    uint32_t count;

    RegistryEntry* At(uint32_t index) const
    {
        return entries[index];
    }
};

bool IsInArray_InvInterfaceStateChangeEvent(const RegistryEntries* arArray, RegistryEntry* const& arValue)
{
    const uint32_t count = arArray->count;
    int32_t match = -1;
    for (uint32_t index = 0; index < count; ++index)
    {
        if (match != -1)
            break;
        if (arArray->At(index) == arValue)
            match = index;
    }
    return match != -1;
}
}   // namespace ns_IsInArray_InvInterfaceStateChangeEvent_ArrayEqualFunctor

// @f4 0x140a99050  bscore/bstarrayalg.h:310
namespace ns_IsInArray_BSTEventSink_InvInterfaceStateChangeEvent {
struct BSTEventSinkInvInterfaceStateChangeEvent;  // BSTEventSink<InvInterfaceStateChangeEvent>

// BSTArray<BSTEventSink<InvInterfaceStateChangeEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkInvInterfaceStateChangeEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray(BSTEventSinkInvInterfaceStateChangeEventPtrArray& arArray, BSTEventSinkInvInterfaceStateChangeEvent*& arValue)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkInvInterfaceStateChangeEvent**>(arArray.data)[i] == arValue) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_BSTEventSink_InvInterfaceStateChangeEvent

// @f4 0x140a990b0  bscore/bstarrayalg.h:305
namespace ns_IsInArray_OpenContainerMenuEventData_ArrayEqualFunctor {
struct BSTEventSinkOpenContainerMenuEventData;  // BSTEventSink<OpenContainerMenuEventData>

// BSTArray<BSTEventSink<OpenContainerMenuEventData>*, BSTArrayHeapAllocator>
struct BSTEventSinkOpenContainerMenuEventDataPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<OpenContainerMenuEventData>*, BSTEventSink<OpenContainerMenuEventData>*>: tells whether two items are the same.
struct BSTEventSinkOpenContainerMenuEventDataEqualFunctor {
    bool operator()(const BSTEventSinkOpenContainerMenuEventData* a, const BSTEventSinkOpenContainerMenuEventData* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray(BSTEventSinkOpenContainerMenuEventDataPtrArray& arArray, BSTEventSinkOpenContainerMenuEventData*& arValue, BSTEventSinkOpenContainerMenuEventDataEqualFunctor& arFunctor)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (arFunctor(static_cast<BSTEventSinkOpenContainerMenuEventData**>(arArray.data)[i], arValue)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_OpenContainerMenuEventData_ArrayEqualFunctor

// @f4 0x140a99110  bscore/bstarrayalg.h:310
namespace ns_IsInArray_BSTEventSink_OpenContainerMenuEventData {
struct BSTEventSinkOpenContainerMenuEventData;  // BSTEventSink<OpenContainerMenuEventData>

// BSTArray<BSTEventSink<OpenContainerMenuEventData>*, BSTArrayHeapAllocator>
struct BSTEventSinkOpenContainerMenuEventDataPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray(BSTEventSinkOpenContainerMenuEventDataPtrArray& arArray, BSTEventSinkOpenContainerMenuEventData*& arValue)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkOpenContainerMenuEventData**>(arArray.data)[i] == arValue) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_BSTEventSink_OpenContainerMenuEventData

// @f4 0x140a99170  bscore/bstarrayalg.h:305
namespace ns_IsInArray_BSTValueRequestEvent_BlockPipboyOpeningEvent_ArrayEqualFunctor {
struct BSTEventSinkBSTValueRequestEventBlockPipboyOpeningEvent;  // BSTEventSink<BSTValueRequestEvent<BlockPipboyOpeningEvent>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<BlockPipboyOpeningEvent>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventBlockPipboyOpeningEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<BSTValueRequestEvent<BlockPipboyOpeningEvent>>*, BSTEventSink<BSTValueRequestEvent<BlockPipboyOpeningEvent>>*>: tells whether two items are the same.
struct BSTEventSinkBSTValueRequestEventBlockPipboyOpeningEventEqualFunctor {
    bool operator()(const BSTEventSinkBSTValueRequestEventBlockPipboyOpeningEvent* a, const BSTEventSinkBSTValueRequestEventBlockPipboyOpeningEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray(BSTEventSinkBSTValueRequestEventBlockPipboyOpeningEventPtrArray& arArray, BSTEventSinkBSTValueRequestEventBlockPipboyOpeningEvent*& arValue, BSTEventSinkBSTValueRequestEventBlockPipboyOpeningEventEqualFunctor& arFunctor)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (arFunctor(static_cast<BSTEventSinkBSTValueRequestEventBlockPipboyOpeningEvent**>(arArray.data)[i], arValue)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_BSTValueRequestEvent_BlockPipboyOpeningEvent_ArrayEqualFunctor

// @f4 0x140a991d0  bscore/bstarrayalg.h:310
namespace ns_IsInArray_BSTEventSink_BSTValueRequestEvent_BlockPipboyOpeningEvent {
struct BSTEventSinkBSTValueRequestEventBlockPipboyOpeningEvent;  // BSTEventSink<BSTValueRequestEvent<BlockPipboyOpeningEvent>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<BlockPipboyOpeningEvent>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventBlockPipboyOpeningEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray(BSTEventSinkBSTValueRequestEventBlockPipboyOpeningEventPtrArray& arArray, BSTEventSinkBSTValueRequestEventBlockPipboyOpeningEvent*& arValue)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkBSTValueRequestEventBlockPipboyOpeningEvent**>(arArray.data)[i] == arValue) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_BSTEventSink_BSTValueRequestEvent_BlockPipboyOpeningEvent

// @f4 0x140a99230  bscore/bstarrayalg.h:305
namespace ns_IsInArray_BSTValueRequestEvent_IsPipboyActiveEvent_ArrayEqualFunctor {
struct BSTEventSinkBSTValueRequestEventIsPipboyActiveEvent;  // BSTEventSink<BSTValueRequestEvent<IsPipboyActiveEvent>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<IsPipboyActiveEvent>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventIsPipboyActiveEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<BSTValueRequestEvent<IsPipboyActiveEvent>>*, BSTEventSink<BSTValueRequestEvent<IsPipboyActiveEvent>>*>: tells whether two items are the same.
struct BSTEventSinkBSTValueRequestEventIsPipboyActiveEventEqualFunctor {
    bool operator()(const BSTEventSinkBSTValueRequestEventIsPipboyActiveEvent* a, const BSTEventSinkBSTValueRequestEventIsPipboyActiveEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray(BSTEventSinkBSTValueRequestEventIsPipboyActiveEventPtrArray& arArray, BSTEventSinkBSTValueRequestEventIsPipboyActiveEvent*& arValue, BSTEventSinkBSTValueRequestEventIsPipboyActiveEventEqualFunctor& arFunctor)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (arFunctor(static_cast<BSTEventSinkBSTValueRequestEventIsPipboyActiveEvent**>(arArray.data)[i], arValue)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_BSTValueRequestEvent_IsPipboyActiveEvent_ArrayEqualFunctor

// @f4 0x140a99290  bscore/bstarrayalg.h:310
namespace ns_IsInArray_BSTEventSink_BSTValueRequestEvent_IsPipboyActiveEvent {
struct BSTEventSinkBSTValueRequestEventIsPipboyActiveEvent;  // BSTEventSink<BSTValueRequestEvent<IsPipboyActiveEvent>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<IsPipboyActiveEvent>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventIsPipboyActiveEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray(BSTEventSinkBSTValueRequestEventIsPipboyActiveEventPtrArray& arArray, BSTEventSinkBSTValueRequestEventIsPipboyActiveEvent*& arValue)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkBSTValueRequestEventIsPipboyActiveEvent**>(arArray.data)[i] == arValue) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_BSTEventSink_BSTValueRequestEvent_IsPipboyActiveEvent

// @f4 0x140a992f0  bscore/bstarrayalg.h:305
namespace ns_IsInArray_BSTValueRequestEvent_RolloverSuppressedEvent_ArrayEqualFunctor {
struct BSTEventSinkBSTValueRequestEventRolloverSuppressedEvent;  // BSTEventSink<BSTValueRequestEvent<RolloverSuppressedEvent>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<RolloverSuppressedEvent>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventRolloverSuppressedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<BSTValueRequestEvent<RolloverSuppressedEvent>>*, BSTEventSink<BSTValueRequestEvent<RolloverSuppressedEvent>>*>: tells whether two items are the same.
struct BSTEventSinkBSTValueRequestEventRolloverSuppressedEventEqualFunctor {
    bool operator()(const BSTEventSinkBSTValueRequestEventRolloverSuppressedEvent* a, const BSTEventSinkBSTValueRequestEventRolloverSuppressedEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray(BSTEventSinkBSTValueRequestEventRolloverSuppressedEventPtrArray& arArray, BSTEventSinkBSTValueRequestEventRolloverSuppressedEvent*& arValue, BSTEventSinkBSTValueRequestEventRolloverSuppressedEventEqualFunctor& arFunctor)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (arFunctor(static_cast<BSTEventSinkBSTValueRequestEventRolloverSuppressedEvent**>(arArray.data)[i], arValue)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_BSTValueRequestEvent_RolloverSuppressedEvent_ArrayEqualFunctor

// @f4 0x140a99350  bscore/bstarrayalg.h:310
namespace ns_IsInArray_BSTEventSink_BSTValueRequestEvent_RolloverSuppressedEvent {
struct BSTEventSinkBSTValueRequestEventRolloverSuppressedEvent;  // BSTEventSink<BSTValueRequestEvent<RolloverSuppressedEvent>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<RolloverSuppressedEvent>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventRolloverSuppressedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray(BSTEventSinkBSTValueRequestEventRolloverSuppressedEventPtrArray& arArray, BSTEventSinkBSTValueRequestEventRolloverSuppressedEvent*& arValue)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkBSTValueRequestEventRolloverSuppressedEvent**>(arArray.data)[i] == arValue) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_BSTEventSink_BSTValueRequestEvent_RolloverSuppressedEvent

// @f4 0x140a993b0  bscore/bstarrayalg.h:305
namespace ns_IsInArray_BlockPipboyOpeningEvent_ArrayEqualFunctor {
struct BSTEventSinkBlockPipboyOpeningEvent;  // BSTEventSink<BlockPipboyOpeningEvent>

// BSTArray<BSTEventSink<BlockPipboyOpeningEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBlockPipboyOpeningEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<BlockPipboyOpeningEvent>*, BSTEventSink<BlockPipboyOpeningEvent>*>: tells whether two items are the same.
struct BSTEventSinkBlockPipboyOpeningEventEqualFunctor {
    bool operator()(const BSTEventSinkBlockPipboyOpeningEvent* a, const BSTEventSinkBlockPipboyOpeningEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray(BSTEventSinkBlockPipboyOpeningEventPtrArray& arArray, BSTEventSinkBlockPipboyOpeningEvent*& arValue, BSTEventSinkBlockPipboyOpeningEventEqualFunctor& arFunctor)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (arFunctor(static_cast<BSTEventSinkBlockPipboyOpeningEvent**>(arArray.data)[i], arValue)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_BlockPipboyOpeningEvent_ArrayEqualFunctor

// @f4 0x140a99410  bscore/bstarrayalg.h:310
namespace ns_IsInArray_BSTEventSink_BlockPipboyOpeningEvent {
struct BSTEventSinkBlockPipboyOpeningEvent;  // BSTEventSink<BlockPipboyOpeningEvent>

// BSTArray<BSTEventSink<BlockPipboyOpeningEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBlockPipboyOpeningEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray(BSTEventSinkBlockPipboyOpeningEventPtrArray& arArray, BSTEventSinkBlockPipboyOpeningEvent*& arValue)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkBlockPipboyOpeningEvent**>(arArray.data)[i] == arValue) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_BSTEventSink_BlockPipboyOpeningEvent

// @f4 0x140a99470  bscore/bstarrayalg.h:305
namespace ns_IsInArray_IsPipboyActiveEvent_ArrayEqualFunctor {
struct BSTEventSinkIsPipboyActiveEvent;  // BSTEventSink<IsPipboyActiveEvent>

// BSTArray<BSTEventSink<IsPipboyActiveEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkIsPipboyActiveEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<IsPipboyActiveEvent>*, BSTEventSink<IsPipboyActiveEvent>*>: tells whether two items are the same.
struct BSTEventSinkIsPipboyActiveEventEqualFunctor {
    bool operator()(const BSTEventSinkIsPipboyActiveEvent* a, const BSTEventSinkIsPipboyActiveEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray(BSTEventSinkIsPipboyActiveEventPtrArray& arArray, BSTEventSinkIsPipboyActiveEvent*& arValue, BSTEventSinkIsPipboyActiveEventEqualFunctor& arFunctor)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (arFunctor(static_cast<BSTEventSinkIsPipboyActiveEvent**>(arArray.data)[i], arValue)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_IsPipboyActiveEvent_ArrayEqualFunctor

// @f4 0x140a994d0  bscore/bstarrayalg.h:310
namespace ns_IsInArray_BSTEventSink_IsPipboyActiveEvent {
struct RegistryEntry;

struct RegistryEntries
{
    RegistryEntry** entries;
    uint32_t capacity;
    uint32_t storageFlags;
    uint32_t count;

    RegistryEntry* At(uint32_t index) const
    {
        return entries[index];
    }
};

bool IsInArray_IsPipboyActiveEvent(const RegistryEntries* arArray, RegistryEntry* const& arValue)
{
    const uint32_t count = arArray->count;
    int32_t match = -1;
    for (uint32_t index = 0; index < count; ++index)
    {
        if (match != -1)
            break;
        if (arArray->At(index) == arValue)
            match = index;
    }
    return match != -1;
}
}   // namespace ns_IsInArray_BSTEventSink_IsPipboyActiveEvent

// @f4 0x140a99530  bscore/bstarrayalg.h:305
namespace ns_IsInArray_MenuModeChangeEvent_ArrayEqualFunctor {
struct BSTEventSinkMenuModeChangeEvent;  // BSTEventSink<MenuModeChangeEvent>

// BSTArray<BSTEventSink<MenuModeChangeEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkMenuModeChangeEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<MenuModeChangeEvent>*, BSTEventSink<MenuModeChangeEvent>*>: tells whether two items are the same.
struct BSTEventSinkMenuModeChangeEventEqualFunctor {
    bool operator()(const BSTEventSinkMenuModeChangeEvent* a, const BSTEventSinkMenuModeChangeEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray(BSTEventSinkMenuModeChangeEventPtrArray& arArray, BSTEventSinkMenuModeChangeEvent*& arValue, BSTEventSinkMenuModeChangeEventEqualFunctor& arFunctor)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (arFunctor(static_cast<BSTEventSinkMenuModeChangeEvent**>(arArray.data)[i], arValue)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_MenuModeChangeEvent_ArrayEqualFunctor

// @f4 0x140a99590  bscore/bstarrayalg.h:310
namespace ns_IsInArray_BSTEventSink_MenuModeChangeEvent {
struct BSTEventSinkMenuModeChangeEvent;  // BSTEventSink<MenuModeChangeEvent>

// BSTArray<BSTEventSink<MenuModeChangeEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkMenuModeChangeEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray(BSTEventSinkMenuModeChangeEventPtrArray& arArray, BSTEventSinkMenuModeChangeEvent*& arValue)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkMenuModeChangeEvent**>(arArray.data)[i] == arValue) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_BSTEventSink_MenuModeChangeEvent

// @f4 0x140a995f0  bscore/bstarrayalg.h:305
namespace ns_IsInArray_QuickContainerStateRequiresUpdate_ArrayEqualFunctor {
struct BSTEventSinkQuickContainerStateRequiresUpdate;  // BSTEventSink<QuickContainerStateRequiresUpdate>

// BSTArray<BSTEventSink<QuickContainerStateRequiresUpdate>*, BSTArrayHeapAllocator>
struct BSTEventSinkQuickContainerStateRequiresUpdatePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<QuickContainerStateRequiresUpdate>*, BSTEventSink<QuickContainerStateRequiresUpdate>*>: tells whether two items are the same.
struct BSTEventSinkQuickContainerStateRequiresUpdateEqualFunctor {
    bool operator()(const BSTEventSinkQuickContainerStateRequiresUpdate* a, const BSTEventSinkQuickContainerStateRequiresUpdate* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray(BSTEventSinkQuickContainerStateRequiresUpdatePtrArray& arArray, BSTEventSinkQuickContainerStateRequiresUpdate*& arValue, BSTEventSinkQuickContainerStateRequiresUpdateEqualFunctor& arFunctor)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (arFunctor(static_cast<BSTEventSinkQuickContainerStateRequiresUpdate**>(arArray.data)[i], arValue)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_QuickContainerStateRequiresUpdate_ArrayEqualFunctor

// @f4 0x140a99650  bscore/bstarrayalg.h:310
namespace ns_IsInArray_BSTEventSink_QuickContainerStateRequiresUpdate {
struct BSTEventSinkQuickContainerStateRequiresUpdate;  // BSTEventSink<QuickContainerStateRequiresUpdate>

// BSTArray<BSTEventSink<QuickContainerStateRequiresUpdate>*, BSTArrayHeapAllocator>
struct BSTEventSinkQuickContainerStateRequiresUpdatePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray(BSTEventSinkQuickContainerStateRequiresUpdatePtrArray& arArray, BSTEventSinkQuickContainerStateRequiresUpdate*& arValue)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkQuickContainerStateRequiresUpdate**>(arArray.data)[i] == arValue) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_BSTEventSink_QuickContainerStateRequiresUpdate

// @f4 0x140a996b0  bscore/bstarrayalg.h:305
namespace ns_IsInArray_RolloverSuppressedEvent_ArrayEqualFunctor {
struct BSTEventSinkRolloverSuppressedEvent;  // BSTEventSink<RolloverSuppressedEvent>

// BSTArray<BSTEventSink<RolloverSuppressedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkRolloverSuppressedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<RolloverSuppressedEvent>*, BSTEventSink<RolloverSuppressedEvent>*>: tells whether two items are the same.
struct BSTEventSinkRolloverSuppressedEventEqualFunctor {
    bool operator()(const BSTEventSinkRolloverSuppressedEvent* a, const BSTEventSinkRolloverSuppressedEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray(BSTEventSinkRolloverSuppressedEventPtrArray& arArray, BSTEventSinkRolloverSuppressedEvent*& arValue, BSTEventSinkRolloverSuppressedEventEqualFunctor& arFunctor)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (arFunctor(static_cast<BSTEventSinkRolloverSuppressedEvent**>(arArray.data)[i], arValue)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_RolloverSuppressedEvent_ArrayEqualFunctor

// @f4 0x140a99710  bscore/bstarrayalg.h:310
namespace ns_IsInArray_BSTEventSink_RolloverSuppressedEvent {
struct BSTEventSinkRolloverSuppressedEvent;  // BSTEventSink<RolloverSuppressedEvent>

// BSTArray<BSTEventSink<RolloverSuppressedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkRolloverSuppressedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray(BSTEventSinkRolloverSuppressedEventPtrArray& arArray, BSTEventSinkRolloverSuppressedEvent*& arValue)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkRolloverSuppressedEvent**>(arArray.data)[i] == arValue) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_BSTEventSink_RolloverSuppressedEvent

// @f4 0x140a99770  bscore/BSTGlobalEvent.h:86
namespace ns_BSTGlobalEvent_Notify_BSTValueRequestEvent_IsPipboyActiveEvent {
struct Manager {
    char pad00[0x10];
    char items[1];  // 10
};

struct Source {
    char pad00[0x10];
    char data[1];   // 10
};

// The lazily created manager, the source it is built from, and the creator.
extern Manager* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_IsPipboyActiveEvent;
extern Source* BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer;
extern char BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_IsPipboyActiveEvent[];
Manager* BSTGlobalEvent_EventSource_BSTValueRequestEvent_IsPipboyActiveEvent_ctor(void* storage, void* source);
void BSTEventSource_BSTValueRequestEvent_IsPipboyActiveEvent_Notify(void* items, void* item);

// Add `item` to the manager, creating the manager on first use.
void BSTGlobalEvent_Notify_BSTValueRequestEvent_IsPipboyActiveEvent(void* arEvent)
{
    Manager* manager = BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_IsPipboyActiveEvent;
    if (manager == NULL)
    {
        manager = BSTGlobalEvent_EventSource_BSTValueRequestEvent_IsPipboyActiveEvent_ctor(BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_IsPipboyActiveEvent, BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer->data);
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_IsPipboyActiveEvent = manager;
    }
    BSTEventSource_BSTValueRequestEvent_IsPipboyActiveEvent_Notify(manager->items, arEvent);
}
}   // namespace ns_BSTGlobalEvent_Notify_BSTValueRequestEvent_IsPipboyActiveEvent

// @f4 0x140a997c0  bscore/BSTGlobalEvent.h:86
namespace ns_BSTGlobalEvent_Notify_BSTValueRequestEvent_ViewCasterUpdateEvent {
struct Manager {
    char pad00[0x10];
    char items[1];  // 10
};

struct Source {
    char pad00[0x10];
    char data[1];   // 10
};

// The lazily created manager, the source it is built from, and the creator.
extern Manager* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ViewCasterUpdateEvent;
extern Source* BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer;
extern char BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_ViewCasterUpdateEvent[];
Manager* BSTGlobalEvent_EventSource_ctor_ViewCasterUpdateEvent(void* storage, void* source);
void BSTEventSource_BSTValueRequestEvent_ViewCasterUpdateEvent_Notify(void* items, void* item);

// Add `item` to the manager, creating the manager on first use.
void BSTGlobalEvent_Notify_BSTValueRequestEvent_ViewCasterUpdateEvent(void* arEvent)
{
    Manager* manager = BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ViewCasterUpdateEvent;
    if (manager == NULL)
    {
        manager = BSTGlobalEvent_EventSource_ctor_ViewCasterUpdateEvent(BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_ViewCasterUpdateEvent, BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer->data);
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ViewCasterUpdateEvent = manager;
    }
    BSTEventSource_BSTValueRequestEvent_ViewCasterUpdateEvent_Notify(manager->items, arEvent);
}
}   // namespace ns_BSTGlobalEvent_Notify_BSTValueRequestEvent_ViewCasterUpdateEvent

// @f4 0x140a99810  bscore/BSTGlobalEvent.h:86
namespace ns_BSTGlobalEvent_Notify_BlockPipboyOpeningEvent {
struct Manager {
    char pad00[0x10];
    char items[1];  // 10
};

struct Source {
    char pad00[0x10];
    char data[1];   // 10
};

// The lazily created manager, the source it is built from, and the creator.
extern Manager* BSTSingletonSDMBase_pinstanceS_EventSource_BlockPipboyOpeningEvent;
extern Source* BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer;
extern char BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_BlockPipboyOpeningEvent[];
Manager* BSTGlobalEvent_EventSource_BlockPipboyOpeningEvent_ctor(void* storage, void* source);
void BSTEventSource_BlockPipboyOpeningEvent_Notify(void* items, void* item);

// Add `item` to the manager, creating the manager on first use.
void BSTGlobalEvent_Notify_BlockPipboyOpeningEvent(void* arEvent)
{
    Manager* manager = BSTSingletonSDMBase_pinstanceS_EventSource_BlockPipboyOpeningEvent;
    if (manager == NULL)
    {
        manager = BSTGlobalEvent_EventSource_BlockPipboyOpeningEvent_ctor(BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_BlockPipboyOpeningEvent, BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer->data);
        BSTSingletonSDMBase_pinstanceS_EventSource_BlockPipboyOpeningEvent = manager;
    }
    BSTEventSource_BlockPipboyOpeningEvent_Notify(manager->items, arEvent);
}
}   // namespace ns_BSTGlobalEvent_Notify_BlockPipboyOpeningEvent

// @f4 0x140a99860  bscore/BSTGlobalEvent.h:86
namespace ns_BSTGlobalEvent_Notify_QuickContainerStateEvent {
struct Manager {
    char pad00[0x10];
    char items[1];  // 10
};

struct Source {
    char pad00[0x10];
    char data[1];   // 10
};

// The lazily created manager, the source it is built from, and the creator.
extern Manager* BSTSingletonSDMBase_pinstanceS_EventSource_QuickContainerStateEvent;
extern Source* BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer;
extern char BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_QuickContainerStateEvent[];
Manager* BSTGlobalEvent_EventSource_QuickContainerStateEvent_ctor(void* storage, void* source);
void BSTEventSource_QuickContainerStateEvent_Notify(void* items, void* item);

// Add `item` to the manager, creating the manager on first use.
void BSTGlobalEvent_Notify_QuickContainerStateEvent(void* arEvent)
{
    Manager* manager = BSTSingletonSDMBase_pinstanceS_EventSource_QuickContainerStateEvent;
    if (manager == NULL)
    {
        manager = BSTGlobalEvent_EventSource_QuickContainerStateEvent_ctor(BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_QuickContainerStateEvent, BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer->data);
        BSTSingletonSDMBase_pinstanceS_EventSource_QuickContainerStateEvent = manager;
    }
    BSTEventSource_QuickContainerStateEvent_Notify(manager->items, arEvent);
}
}   // namespace ns_BSTGlobalEvent_Notify_QuickContainerStateEvent

// @f4 0x140a998b0  bscore/BSTGlobalEvent.h:86
namespace ns_BSTGlobalEvent_Notify_QuickContainerStateRequiresUpdate {
struct Pool;
struct Item;

// An object whose working part sits at +0x10.  src: reasoned name
struct Owner {
    char unknown000[0x10];
    Part part;
};

extern Owner* BSTSingletonSDMBase_pinstanceS_EventSource_QuickContainerStateRequiresUpdate;
extern Owner* BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer;
extern Pool BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_QuickContainerStateRequiresUpdate;
Owner* BSTGlobalEvent_EventSource_QuickContainerStateRequiresUpdate_ctor(Pool* pool, Part* part);
void BSTEventSource_QuickContainerStateRequiresUpdate_Notify(Part* part, Item* item);

// Creates the global on first use, then hands it the item.
void BSTGlobalEvent_Notify_QuickContainerStateRequiresUpdate(Item* arEvent)
{
    if (!BSTSingletonSDMBase_pinstanceS_EventSource_QuickContainerStateRequiresUpdate)
        BSTSingletonSDMBase_pinstanceS_EventSource_QuickContainerStateRequiresUpdate = BSTGlobalEvent_EventSource_QuickContainerStateRequiresUpdate_ctor(&BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_QuickContainerStateRequiresUpdate, &BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer->part);
    BSTEventSource_QuickContainerStateRequiresUpdate_Notify(&BSTSingletonSDMBase_pinstanceS_EventSource_QuickContainerStateRequiresUpdate->part, arEvent);
}
}   // namespace ns_BSTGlobalEvent_Notify_QuickContainerStateRequiresUpdate

// @f4 0x140a99900  bscore/BSTGlobalEvent.h:86
namespace ns_BSTGlobalEvent_Notify_RolloverSuppressedEvent {
struct Manager {
    char pad00[0x10];
    char items[1];  // 10
};

struct Source {
    char pad00[0x10];
    char data[1];   // 10
};

// The lazily created manager, the source it is built from, and the creator.
extern Manager* BSTSingletonSDMBase_pinstanceS_EventSource_RolloverSuppressedEvent;
extern Source* BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer;
extern char BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_RolloverSuppressedEvent[];
Manager* BSTGlobalEvent_EventSource_RolloverSuppressedEvent_ctor(void* storage, void* source);
void BSTEventSource_RolloverSuppressedEvent_Notify(void* items, void* item);

// Add `item` to the manager, creating the manager on first use.
void BSTGlobalEvent_Notify_RolloverSuppressedEvent(void* arEvent)
{
    Manager* manager = BSTSingletonSDMBase_pinstanceS_EventSource_RolloverSuppressedEvent;
    if (manager == NULL)
    {
        manager = BSTGlobalEvent_EventSource_RolloverSuppressedEvent_ctor(BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_RolloverSuppressedEvent, BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer->data);
        BSTSingletonSDMBase_pinstanceS_EventSource_RolloverSuppressedEvent = manager;
    }
    BSTEventSource_RolloverSuppressedEvent_Notify(manager->items, arEvent);
}
}   // namespace ns_BSTGlobalEvent_Notify_RolloverSuppressedEvent

// @f4 0x140a99b80  bscore/bstarrayalg.inl:372
namespace ns_SortedFind_ushort {
template <uint32_t N> class BSTSmallArrayHeapAllocator;
template <class T, class Allocator> class BSTArray;
template <class T> struct ArrayQuickSortFunctor;

template <uint32_t N>
struct SmallArrayLayout
{
    uint32_t capacityAndFlags;
    union
    {
        void* heap;
        uint8_t local[N];
    } data;

    const void* GetData() const
    {
        return (capacityAndFlags & 0x80000000u) ? data.local : data.heap;
    }
};

template <class T, class Allocator>
struct SortedArrayLayout : SmallArrayLayout<8>, BSTArrayBase
{
    const T& operator[](uint32_t index) const
    {
        return static_cast<const T*>(SmallArrayLayout<8>::GetData())[index];
    }

    uint32_t GetSize() const
    {
        return size;
    }
};

template <class T, class Allocator>
inline bool FindInsertIndex(
    const SortedArrayLayout<T, Allocator>& arArray,
    const T& arValue,
    uint32_t& auiIndex)
{
    auiIndex = 0xFFFFFFFFu;
    bool bFound = false;

    if (arArray.GetSize() == 0)
    {
        auiIndex = 0;
    }
    else
    {
        int32_t iLow = 0;
        int32_t iHigh = static_cast<int32_t>(arArray.GetSize()) - 1;
        while (iLow <= iHigh && auiIndex == 0xFFFFFFFFu)
        {
            int32_t iMid = iLow + ((iHigh - iLow) >> 1);
            const T& rMid = arArray[static_cast<uint32_t>(iMid)];
            if (arValue <= rMid)
            {
                if (rMid > arValue)
                {
                    iHigh = iMid - 1;
                }
                else
                {
                    auiIndex = static_cast<uint32_t>(iMid);
                    bFound = true;
                }
            }
            else
            {
                iLow = iMid + 1;
            }
        }
        if (auiIndex == 0xFFFFFFFFu)
        {
            auiIndex = static_cast<uint32_t>(iLow);
        }
    }

    return bFound;
}

template <class T, class Functor, class Allocator, class Value>
unsigned int SortedFind(const BSTArray<T, Allocator>& arArray, const Value& arValue, const Functor& arFunctor);

// src: PC_PDB_2019 0x140a99b80
template <>
unsigned int SortedFind<unsigned short, ArrayQuickSortFunctor<unsigned short>, BSTSmallArrayHeapAllocator<8>, unsigned short>(
    const BSTArray<unsigned short, BSTSmallArrayHeapAllocator<8> >& arArray,
    const unsigned short& arValue,
    const ArrayQuickSortFunctor<unsigned short>& arFunctor)
{
    uint32_t uiResult = 0xFFFFFFFFu;
    const SortedArrayLayout<unsigned short, BSTSmallArrayHeapAllocator<8> >& view =
        *static_cast<const SortedArrayLayout<unsigned short, BSTSmallArrayHeapAllocator<8> >*>(static_cast<const void*>(&arArray));
    return FindInsertIndex(view, arValue, uiResult) ? uiResult : 0xFFFFFFFFu;
}

}   // namespace ns_SortedFind_ushort

// @f4 0x140a99c30  bscore/bstarrayalg.inl:381
namespace ns_SortedFind_unsigned_short_BSTSmallArrayHeapAllocator_8 {
template <uint32_t N>
class BSTSmallArrayHeapAllocator
{
public:
    const void* GetData() const
    {
        return (m_uiCapacityAndFlags & 0x80000000u) ? m_kData.aLocal : m_kData.pHeap;
    }

    uint32_t m_uiCapacityAndFlags;
    union
    {
        void* pHeap;
        uint8_t aLocal[N];
    } m_kData;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    const T& operator[](uint32_t auiIndex) const
    {
        return static_cast<const T*>(Allocator::GetData())[auiIndex];
    }

    uint32_t GetSize() const
    {
        return size;
    }
};

template <class T, class Allocator>
inline bool FindInsertIndex(
    const BSTArray<T, Allocator>& arArray,
    const T& arValue,
    uint32_t& auiIndex)
{
    auiIndex = 0xFFFFFFFFu;
    bool bFound = false;

    if (arArray.GetSize() == 0)
    {
        auiIndex = 0;
    }
    else
    {
        int32_t iLow = 0;
        int32_t iHigh = static_cast<int32_t>(arArray.GetSize()) - 1;
        while (iLow <= iHigh && auiIndex == 0xFFFFFFFFu)
        {
            int32_t iMid = iLow + ((iHigh - iLow) >> 1);
            const T& rMid = arArray[static_cast<uint32_t>(iMid)];
            if (arValue <= rMid)
            {
                if (rMid > arValue)
                {
                    iHigh = iMid - 1;
                }
                else
                {
                    auiIndex = static_cast<uint32_t>(iMid);
                    bFound = true;
                }
            }
            else
            {
                iLow = iMid + 1;
            }
        }
        if (auiIndex == 0xFFFFFFFFu)
        {
            auiIndex = static_cast<uint32_t>(iLow);
        }
    }

    return bFound;
}

template <class T, class Allocator>
unsigned int SortedFind(const BSTArray<T, Allocator>& arArray, const T& arValue);

// src: PC_PDB_2019 0x140a99c30
template <>
unsigned int SortedFind<unsigned short, BSTSmallArrayHeapAllocator<8> >(
    const BSTArray<unsigned short, BSTSmallArrayHeapAllocator<8> >& arArray,
    const unsigned short& arValue)
{
    uint32_t uiResult = 0xFFFFFFFFu;
    return FindInsertIndex(arArray, arValue, uiResult) ? uiResult : 0xFFFFFFFFu;
}
}   // namespace ns_SortedFind_unsigned_short_BSTSmallArrayHeapAllocator_8

// @f4 0x140a99ce0  bscore/bstarrayalg.inl:336
namespace ns_SortedInsert_ushort {
class SortedArray;

extern int32_t FindFirstGreaterEqualSorted_ushort(const SortedArray* entries, const uint16_t& entry);
extern void BSTArray_unsigned_short_BSTSmallArrayHeapAllocator_8_Insert(SortedArray* entries, uint32_t index, const uint16_t& entry);

int32_t SortedInsert_ushort(SortedArray* arArray, const uint16_t& arValue)
{
    const int32_t index = FindFirstGreaterEqualSorted_ushort(arArray, arValue);
    if (index != -1)
        BSTArray_unsigned_short_BSTSmallArrayHeapAllocator_8_Insert(arArray, index, arValue);
    return index;
}
}   // namespace ns_SortedInsert_ushort

// @f4 0x140a99d20  bscore/bstarrayalg.inl:346
namespace ns_SortedInsert_unsigned_short_BSTSmallArrayHeapAllocator_8 {
template<unsigned N>
class BSTSmallArrayHeapAllocator {
protected:
    unsigned capacity;
    union {
        void* heap;
        unsigned char local[N];
    } storage;
    void* GetData() {
        if (capacity & 0x80000000u)
            return storage.local;
        return storage.heap;
    }
};
template<class T, class Allocator> class BSTArray : public Allocator, public BSTArrayBase {
public:
    T& operator[](unsigned i) { return static_cast<T*>(this->GetData())[i]; }
    void BSTArray_unsigned_short_BSTSmallArrayHeapAllocator_8_Insert(unsigned index, const T& value);
};

template<class T, class Allocator>
// src: PC_PDB_2019 0x140a99d20
unsigned SortedInsert(BSTArray<T, Allocator>& arArray, const T& arValue)
{
    unsigned index = ~0u;
    if (arArray.size == 0) {
        index = 0;
    } else {
        int low = 0;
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
        arArray.BSTArray_unsigned_short_BSTSmallArrayHeapAllocator_8_Insert(index, arValue);
    return index;
}

template unsigned SortedInsert(BSTArray<unsigned short, BSTSmallArrayHeapAllocator<8> >&, const unsigned short&);
}   // namespace ns_SortedInsert_unsigned_short_BSTSmallArrayHeapAllocator_8

// @f4 0x140a99dc0  bscore/bstarrayalg.inl:336
namespace ns_SortedInsert_InventoryUserUIUtils {
class SortedArray;
struct ArrayEntry;
class EntryOrder;

extern int32_t FindFirstGreaterEqualSorted_InventoryUserUIUtils(const SortedArray* entries, const ArrayEntry& entry, const EntryOrder& compare);
extern void BSTArray_InventoryUserUIInterfaceEntry_BSTArrayHeapAllocator_Insert(SortedArray* entries, uint32_t index, const ArrayEntry& entry);

int32_t SortedInsert_InventoryUserUIUtils(SortedArray* arArray, const ArrayEntry& arValue, const EntryOrder& arFunctor)
{
    const int32_t index = FindFirstGreaterEqualSorted_InventoryUserUIUtils(arArray, arValue, arFunctor);
    if (index != -1)
        BSTArray_InventoryUserUIInterfaceEntry_BSTArrayHeapAllocator_Insert(arArray, index, arValue);
    return index;
}
}   // namespace ns_SortedInsert_InventoryUserUIUtils

// @f4 0x140a99ee0  game/interface/InventoryUserUIInterface.h:179
namespace ns_InventoryUserUIInterface_UpdateInventory_Full_lambda_c8b619b8 {
struct InventoryUserUIInterface;

struct InventoryUserUIInterface
{
	char pad00[0x78];
	unsigned char bEntriesInvalid;
    void UpdateInventory_Full(unsigned __int64 auiArg1, unsigned __int64 auiArg2);
};

unsigned __int64 InventoryUserUIInterface_ClearEntries();
unsigned __int64 InventoryUserUIInterface_AddEntries_lambda_c8b619b8(InventoryUserUIInterface*, unsigned __int64, unsigned __int64);

void InventoryUserUIInterface::UpdateInventory_Full(unsigned __int64 arValidationFunc, unsigned __int64 arSortingFunc)
{
	unsigned __int64 clearEntries = InventoryUserUIInterface_ClearEntries();
	unsigned __int64 v0 = clearEntries;
	unsigned __int64 c8b619b = InventoryUserUIInterface_AddEntries_lambda_c8b619b8(this, arValidationFunc, arSortingFunc);
	unsigned __int64 v1 = c8b619b;
	bEntriesInvalid = 0;
}
}   // namespace ns_InventoryUserUIInterface_UpdateInventory_Full_lambda_c8b619b8

// @f4 0x140a99fa0  bscore/BSScrapArray.inl:23
namespace ns_BSScrapArray_InventoryUserUIInterfaceEntry_ctor_HUDQuickContainerDataModel {
// Stand-in (Q5 flagged until include/ has the class).
class Cls {
public:
    void* f00;          // +0x00
    void* f08;          // +0x08
    uint32_t f10;       // +0x10
    char pad[4];        // +0x14 .. +0x17 (Q4 debt)
    void* f18;          // +0x18

    Cls* BSScrapArray_InventoryUserUIInterfaceEntry_ctor_HUDQuickContainerDataModel();
};

extern void BSTArrayBase_ctor(void*);

Cls* Cls::BSScrapArray_InventoryUserUIInterfaceEntry_ctor_HUDQuickContainerDataModel()
{
    f00 = 0;
    f08 = 0;
    f10 = 0;
    BSTArrayBase_ctor(&f18);
    return this;
}
}   // namespace ns_BSScrapArray_InventoryUserUIInterfaceEntry_ctor_HUDQuickContainerDataModel

// @f4 0x140a99fd0  bscore/BSScrapArray.inl:23
namespace ns_BSScrapArray_ctor_BGSInventoryItem {
// Stand-in (Q5 flagged until include/ has the class).
class Cls {
public:
    void* f00;          // +0x00
    void* f08;          // +0x08
    uint32_t f10;       // +0x10
    char pad[4];        // +0x14 .. +0x17 (Q4 debt)
    void* f18;          // +0x18

    Cls* BSScrapArray_ctor_BGSInventoryItem();
};

extern void BSTArrayBase_ctor(void*);

Cls* Cls::BSScrapArray_ctor_BGSInventoryItem()
{
    f00 = 0;
    f08 = 0;
    f10 = 0;
    BSTArrayBase_ctor(&f18);
    return this;
}
}   // namespace ns_BSScrapArray_ctor_BGSInventoryItem

// @f4 0x140a9a000  bscore/BSTArray.inl:102
namespace ns_BSTArray_unsigned_short_BSTSmallArrayHeapAllocator_8_ctor_HUDQuickContainerDataModel {
// BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<8> > and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_8_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<8> >, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTSmallArrayHeapAllocatorCore* allocator;
};

// src: f4decomp_symbols.json (BSTArrayBase::BSTArrayBase, BSTArrayBase::InitialReserve)
void BSTArrayBase_ctor(BSTArrayBase* base) throw();
bool BSTArrayBase_InitialReserve(BSTArrayBase* base, Unknown_Functor& functor, uint32_t count, uint32_t itemSize);

// A position in the array.
class Unknown_Iterator {
public:
    explicit Unknown_Iterator(const uint16_t* item) : item(item) {}
    const uint16_t& operator*() const { return *item; }
    Unknown_Iterator& operator++()
    {
        ++item;
        return *this;
    }
    bool operator!=(const Unknown_Iterator& other) const { return item != other.item; }

    const uint16_t* item;
};

// A BSTArray<unsigned short, BSTSmallArrayHeapAllocator<8> >.  src: PC_PDB_2019 0x140a9a000
class Unknown_Array {
public:
    uint16_t* GetData()
    {
        uint16_t* pData;
        if (allocator.capacityAndFlag & 0x80000000) {
            pData = reinterpret_cast<uint16_t*>(&local);
        } else {
            pData = heap;
        }
        return pData;
    }
    const uint16_t* GetData() const
    {
        const uint16_t* pData;
        if (allocator.capacityAndFlag & 0x80000000) {
            pData = reinterpret_cast<const uint16_t*>(&local);
        } else {
            pData = heap;
        }
        return pData;
    }

    Unknown_Iterator begin() const
    {
        const uint16_t* first;
        if (base.size == 0) {
            first = nullptr;
        } else {
            first = GetData();
        }
        return Unknown_Iterator(first);
    }
    Unknown_Iterator end() const
    {
        const uint16_t* last;
        if (base.size == 0) {
            last = nullptr;
        } else {
            last = GetData() + base.size;
        }
        return Unknown_Iterator(last);
    }

    void InitialReserve(uint32_t count)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_8_vftable;
        functor.allocator = &allocator;
        BSTArrayBase_InitialReserve(&base, functor, count, sizeof(uint16_t));
    }

    void Add(const uint16_t& item)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_8_vftable;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacityAndFlag & 0x7fffffff, sizeof(uint16_t));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != 0xffffffff) {
            new (&GetData()[index]) uint16_t(item);
        }
    }

    // Copies aCopy.
    Unknown_Array* BSTArray_unsigned_short_BSTSmallArrayHeapAllocator_8_ctor_HUDQuickContainerDataModel(const Unknown_Array& aCopy);

    BSTSmallArrayHeapAllocatorCore allocator;
    union {
        uint16_t* heap;
        uint8_t local[8];
    };
    BSTArrayBase base;
};

Unknown_Array* Unknown_Array::BSTArray_unsigned_short_BSTSmallArrayHeapAllocator_8_ctor_HUDQuickContainerDataModel(const Unknown_Array& aCopy)
{
    allocator.capacityAndFlag = 0x80000000;
    BSTArrayBase_ctor(&base);
    InitialReserve(aCopy.base.size);
    for (auto& item : aCopy) {
        Add(item);
    }
    return this;
}
}   // namespace ns_BSTArray_unsigned_short_BSTSmallArrayHeapAllocator_8_ctor_HUDQuickContainerDataModel

// @f4 0x140a9a120  bscore/BSTArray.inl:43
namespace ns_BSTArray_unsigned_short_BSTSmallArrayHeapAllocator_8_ctor_HUDQuickContainerDataModel_2 {
void BSTArrayBase_ctor(void*);

void* BSTArray_unsigned_short_BSTSmallArrayHeapAllocator_8_ctor_HUDQuickContainerDataModel_2(void* apArg1)
{
    *(int*)apArg1 = 0x80000000;
    BSTArrayBase_ctor((char*)apArg1 + 0x10);
    return apArg1;
}
}   // namespace ns_BSTArray_unsigned_short_BSTSmallArrayHeapAllocator_8_ctor_HUDQuickContainerDataModel_2

// @f4 0x140a9a150  bscore/BSTArray.inl:43
namespace ns_BSTArray_ctor_InvInterfaceStateChangeEvent {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_InvInterfaceStateChangeEvent(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_ctor_InvInterfaceStateChangeEvent

// @f4 0x140a9a170  bscore/BSTArray.inl:43
namespace ns_BSTArray_ctor_OpenContainerMenuEventData {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_OpenContainerMenuEventData(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_ctor_OpenContainerMenuEventData

// @f4 0x140a9a190  bscore/BSTArray.inl:43
namespace ns_BSTArray_ctor_BlockPipboyOpeningEvent {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_BlockPipboyOpeningEvent(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_ctor_BlockPipboyOpeningEvent

// @f4 0x140a9a1b0  bscore/BSTArray.inl:43
namespace ns_BSTArray_ctor_IsPipboyActiveEvent {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_IsPipboyActiveEvent(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_ctor_IsPipboyActiveEvent

// @f4 0x140a9a1d0  bscore/BSTArray.inl:43
namespace ns_BSTArray_ctor_RolloverSuppressedEvent {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_RolloverSuppressedEvent(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_ctor_RolloverSuppressedEvent

// @f4 0x140a9a1f0  bscore/BSTArray.inl:43
namespace ns_BSTArray_BSTEventSink_BlockPipboyOpeningEvent_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_BSTEventSink_BlockPipboyOpeningEvent_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_BSTEventSink_BlockPipboyOpeningEvent_BSTArrayHeapAllocator_ctor

// @f4 0x140a9a210  bscore/BSTArray.inl:43
namespace ns_BSTArray_BSTEventSink_IsPipboyActiveEvent_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_BSTEventSink_IsPipboyActiveEvent_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_BSTEventSink_IsPipboyActiveEvent_BSTArrayHeapAllocator_ctor

// @f4 0x140a9a230  bscore/BSTArray.inl:43
namespace ns_BSTArray_ctor_BSTEventSink_QuickContainerStateRequiresUpdate {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_BSTEventSink_QuickContainerStateRequiresUpdate(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_ctor_BSTEventSink_QuickContainerStateRequiresUpdate

// @f4 0x140a9a250  bscore/BSTArray.inl:43
namespace ns_BSTArray_BSTEventSink_RolloverSuppressedEvent_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_BSTEventSink_RolloverSuppressedEvent_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_BSTEventSink_RolloverSuppressedEvent_BSTArrayHeapAllocator_ctor

// @f4 0x140a9a270  bscore/BSTArray.inl:43
namespace ns_BSTArray_InventoryUserUIInterfaceEntry_BSScrapArrayAllocator_ctor_HUDQuickContainerDataModel {
// Stand-in (Q5 flagged until include/ has the class).
class Cls {
public:
    void* f00;          // +0x00
    void* f08;          // +0x08
    uint32_t f10;       // +0x10
    char pad[4];        // +0x14 .. +0x17 (Q4 debt)
    void* f18;          // +0x18

    Cls* BSTArray_InventoryUserUIInterfaceEntry_BSScrapArrayAllocator_ctor_HUDQuickContainerDataModel();
};

extern void BSTArrayBase_ctor(void*);

Cls* Cls::BSTArray_InventoryUserUIInterfaceEntry_BSScrapArrayAllocator_ctor_HUDQuickContainerDataModel()
{
    f00 = 0;
    f08 = 0;
    f10 = 0;
    BSTArrayBase_ctor(&f18);
    return this;
}
}   // namespace ns_BSTArray_InventoryUserUIInterfaceEntry_BSScrapArrayAllocator_ctor_HUDQuickContainerDataModel

// @f4 0x140a9a2a0  bscore/BSTArray.inl:43
namespace ns_BSTArray_ctor_ushort {
// Stand-in (Q5 flagged until include/ has the class).
class Cls {
public:
    void* f00;          // +0x00
    void* f08;          // +0x08
    uint32_t f10;       // +0x10
    char pad[4];        // +0x14 .. +0x17 (Q4 debt)
    void* f18;          // +0x18

    Cls* BSTArray_ctor_ushort();
};

extern void BSTArrayBase_ctor(void*);

Cls* Cls::BSTArray_ctor_ushort()
{
    f00 = 0;
    f08 = 0;
    f10 = 0;
    BSTArrayBase_ctor(&f18);
    return this;
}
}   // namespace ns_BSTArray_ctor_ushort

// @f4 0x140a9a2d0  bscore/BSTArray.inl:43
namespace ns_BSTArray_ctor_MultiActivateManager {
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

// A small array keeping up to 0x80 bytes inline (count after the inline space).
struct SmallArray80 : public BSTSmallArrayHeapAllocator<0x80>, public BSTArrayBase {
};

void BSTArrayBase_ctor(BSTArrayBase* base);  // BSTArrayBase's constructor (empty)

// src: reasoned name (BSTSmallArray<T>::BSTSmallArray, one instance of the template, written out as a free
// function). Starts empty with the items stored inline.
SmallArray80* BSTArray_ctor_MultiActivateManager(SmallArray80* array)
{
    array->capacityAndFlag = 0x80000000;
    BSTArrayBase_ctor(array);
    return array;
}
}   // namespace ns_BSTArray_ctor_MultiActivateManager

// @f4 0x140a9a430  bscore/BSTArray.inl:43
namespace ns_BSTArray_InventoryItemDisplayData_BSTSmallArrayHeapAllocator_120_ctor_HUDQuickContainerDataModel_2 {
extern "C" {
    void BSTArrayBase_ctor(void* param);
}

void* BSTArray_InventoryItemDisplayData_BSTSmallArrayHeapAllocator_120_ctor_HUDQuickContainerDataModel_2(void* self) {
    *(int32_t*)self = 0x80000000;
    BSTArrayBase_ctor((uint8_t*)self + 0x80);
    return self;
}
}   // namespace ns_BSTArray_InventoryItemDisplayData_BSTSmallArrayHeapAllocator_120_ctor_HUDQuickContainerDataModel_2

// @f4 0x140a9a460  bscore/BSTArray.inl:43
namespace ns_BSTArray_InventoryUserUIInterfaceEntry_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_InventoryUserUIInterfaceEntry_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_InventoryUserUIInterfaceEntry_BSTArrayHeapAllocator_ctor

// @f4 0x140a9ac40  bscore/bstevent.h:126
namespace ns_BSTEventSource_InvInterfaceStateChangeEvent_ctor {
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
struct LockedLists140A9AC40 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140A9AC40();
};

// Starts unlocked with empty lists.
LockedLists140A9AC40::LockedLists140A9AC40() : flag(false)
{
}
}   // namespace ns_BSTEventSource_InvInterfaceStateChangeEvent_ctor

// @f4 0x140a9acb0  bscore/bstevent.h:126
namespace ns_BSTEventSource_OpenContainerMenuEventData_ctor {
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
struct LockedLists140A9ACB0 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140A9ACB0();
};

// Starts unlocked with empty lists.
LockedLists140A9ACB0::LockedLists140A9ACB0() : flag(false)
{
}
}   // namespace ns_BSTEventSource_OpenContainerMenuEventData_ctor

// @f4 0x140a9ad20  bscore/bstevent.h:126
namespace ns_BSTEventSource_BSTValueRequestEvent_BlockPipboyOpeningEvent_ctor {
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
struct LockedLists140A9AD20 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140A9AD20();
};

// Starts unlocked with empty lists.
LockedLists140A9AD20::LockedLists140A9AD20() : flag(false)
{
}
}   // namespace ns_BSTEventSource_BSTValueRequestEvent_BlockPipboyOpeningEvent_ctor

// @f4 0x140a9ad90  bscore/bstevent.h:126
namespace ns_BSTEventSource_BSTValueRequestEvent_IsPipboyActiveEvent_ctor {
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
struct LockedLists140A9AD90 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140A9AD90();
};

// Starts unlocked with empty lists.
LockedLists140A9AD90::LockedLists140A9AD90() : flag(false)
{
}
}   // namespace ns_BSTEventSource_BSTValueRequestEvent_IsPipboyActiveEvent_ctor

// @f4 0x140a9ae00  bscore/bstevent.h:126
namespace ns_BSTEventSource_BSTValueRequestEvent_RolloverSuppressedEvent_ctor {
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
struct LockedLists140A9AE00 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140A9AE00();
};

// Starts unlocked with empty lists.
LockedLists140A9AE00::LockedLists140A9AE00() : flag(false)
{
}
}   // namespace ns_BSTEventSource_BSTValueRequestEvent_RolloverSuppressedEvent_ctor

// @f4 0x140a9ae70  bscore/bstevent.h:126
namespace ns_BSTEventSource_BlockPipboyOpeningEvent_ctor {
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
struct LockedLists140A9AE70 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140A9AE70();
};

// Starts unlocked with empty lists.
LockedLists140A9AE70::LockedLists140A9AE70() : flag(false)
{
}
}   // namespace ns_BSTEventSource_BlockPipboyOpeningEvent_ctor

// @f4 0x140a9aee0  bscore/bstevent.h:126
namespace ns_BSTEventSource_IsPipboyActiveEvent_ctor {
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
struct LockedLists140A9AEE0 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140A9AEE0();
};

// Starts unlocked with empty lists.
LockedLists140A9AEE0::LockedLists140A9AEE0() : flag(false)
{
}
}   // namespace ns_BSTEventSource_IsPipboyActiveEvent_ctor

// @f4 0x140a9af50  bscore/bstevent.h:126
namespace ns_BSTEventSource_QuickContainerStateRequiresUpdate_ctor {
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
struct LockedLists140A9AF50 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140A9AF50();
};

// Starts unlocked with empty lists.
LockedLists140A9AF50::LockedLists140A9AF50() : flag(false)
{
}
}   // namespace ns_BSTEventSource_QuickContainerStateRequiresUpdate_ctor

// @f4 0x140a9afc0  bscore/bstevent.h:126
namespace ns_BSTEventSource_RolloverSuppressedEvent_ctor {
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
struct LockedLists140A9AFC0 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140A9AFC0();
};

// Starts unlocked with empty lists.
LockedLists140A9AFC0::LockedLists140A9AFC0() : flag(false)
{
}
}   // namespace ns_BSTEventSource_RolloverSuppressedEvent_ctor

// @f4 0x140a9b060  bscore/BSTOptional.h:155
namespace ns_BSTOptional_QuickContainerStateData_ctor_HUDQuickContainerDataModel {
// src: reasoned name. An optional value constructed in place, with its flag at +0xb8.
struct OptionalInPlaceFb8 {
    char value[0xb8];  // 00
    bool present;       // b8
};

void QuickContainerStateData_ctor(OptionalInPlaceFb8* optional);  // constructs the value in place

// src: reasoned name (one instance of an optional constructor template). Constructs the value and marks it held.
OptionalInPlaceFb8* BSTOptional_QuickContainerStateData_ctor_HUDQuickContainerDataModel(OptionalInPlaceFb8* optional)
{
    optional->present = false;
    QuickContainerStateData_ctor(optional);
    optional->present = true;
    return optional;
}
}   // namespace ns_BSTOptional_QuickContainerStateData_ctor_HUDQuickContainerDataModel

// @f4 0x140a9b4b0  bscore/BSTSmallArray.inl:165
namespace ns_BSTSmallArray_unsigned_short_4_ctor_HUDQuickContainerDataModel {
void BSTArray_unsigned_short_BSTSmallArrayHeapAllocator_8_ctor_HUDQuickContainerDataModel(void* apThis);

void* BSTSmallArray_unsigned_short_4_ctor_HUDQuickContainerDataModel(void* apThis)
{
	BSTArray_unsigned_short_BSTSmallArrayHeapAllocator_8_ctor_HUDQuickContainerDataModel(apThis);
	return apThis;
}
}   // namespace ns_BSTSmallArray_unsigned_short_4_ctor_HUDQuickContainerDataModel

// @f4 0x140a9b4d0  bscore/BSTSmallArray.inl:129
namespace ns_BSTSmallArray_unsigned_short_4_ctor_HUDQuickContainerDataModel_2 {
void BSTArrayBase_ctor(void*);

void* BSTSmallArray_unsigned_short_4_ctor_HUDQuickContainerDataModel_2(void* apArg1)
{
    *(int*)apArg1 = 0x80000000;
    BSTArrayBase_ctor((char*)apArg1 + 0x10);
    return apArg1;
}
}   // namespace ns_BSTSmallArray_unsigned_short_4_ctor_HUDQuickContainerDataModel_2

// @f4 0x140a9b500  bscore/BSTSmallArray.inl:129
namespace ns_BSTSmallArray_MultiActivateManager_ButtonInfo_4_ctor {
extern "C" void BSTArrayBase_ctor(void* obj);

struct TargetObject {
    uint32_t status; // 0x00
    uint32_t unk04;  // 0x04
    uint64_t unk08;  // 0x08
    uint64_t unk10;  // 0x10
    uint64_t unk18;  // 0x18
    uint64_t unk20;  // 0x20
    uint64_t unk28;  // 0x28
    uint64_t unk30;  // 0x30
    uint64_t unk38;  // 0x38
    uint64_t unk40;  // 0x40
    uint64_t unk48;  // 0x48
    uint64_t unk50;  // 0x50
    uint64_t unk58;  // 0x58
    uint64_t unk60;  // 0x60
    uint64_t unk68;  // 0x68
    uint64_t unk70;  // 0x70
    uint64_t unk78;  // 0x78
    uint64_t unk80;  // 0x80
    uint64_t subObject; // 0x88
};

// src: reasoned from the 0x80000000 sentinel store and the sub-object constructor at +0x88
TargetObject* initialize(TargetObject* self) {
    self->status = 0x80000000u;
    BSTArrayBase_ctor(&self->subObject);
    return self;
}
}   // namespace ns_BSTSmallArray_MultiActivateManager_ButtonInfo_4_ctor

// @f4 0x140a9b530  bscore/BSTSmallArray.inl:165
namespace ns_BSTSmallArray_InventoryItemDisplayData_5_ctor_HUDQuickContainerDataModel {
void BSTArray_InventoryItemDisplayData_BSTSmallArrayHeapAllocator_120_ctor_HUDQuickContainerDataModel(void* apThis);

void* BSTSmallArray_InventoryItemDisplayData_5_ctor_HUDQuickContainerDataModel(void* apThis)
{
	BSTArray_InventoryItemDisplayData_BSTSmallArrayHeapAllocator_120_ctor_HUDQuickContainerDataModel(apThis);
	return apThis;
}
}   // namespace ns_BSTSmallArray_InventoryItemDisplayData_5_ctor_HUDQuickContainerDataModel

// @f4 0x140a9b550  bscore/BSTSmallArray.inl:129
namespace ns_BSTSmallArray_InventoryItemDisplayData_5_ctor_HUDQuickContainerDataModel_2 {
extern "C" {
    void BSTArrayBase_ctor(void* param);
}

void* BSTSmallArray_InventoryItemDisplayData_5_ctor_HUDQuickContainerDataModel_2(void* self) {
    *(int32_t*)self = 0x80000000;
    BSTArrayBase_ctor((uint8_t*)self + 0x80);
    return self;
}
}   // namespace ns_BSTSmallArray_InventoryItemDisplayData_5_ctor_HUDQuickContainerDataModel_2

// @f4 0x140a9b5d0  bscore/bsttuple.h:31
namespace ns_BSTTuple_BGSInventoryItem_Stack_BSTSmallArray_unsigned_short_4_ctor_HUDQuickContainerDataModel {

// Assigns the reference-counted pointer member at offset 8 from another object.
void BSTArray_unsigned_short_BSTSmallArrayHeapAllocator_8_ctor_HUDQuickContainerDataModel(RefPtr* self, const RefPtr* rhs);

struct RefCountedHolder {
    int64_t unk00;
    RefPtr unk08;
};

// Copy assignment: copies the first member and assigns the counted pointer.
RefCountedHolder* BSTTuple_BGSInventoryItem_Stack_BSTSmallArray_unsigned_short_4_ctor_HUDQuickContainerDataModel(RefCountedHolder* self, const RefCountedHolder* arOtherPair)
{
    self->unk00 = arOtherPair->unk00;
    BSTArray_unsigned_short_BSTSmallArrayHeapAllocator_8_ctor_HUDQuickContainerDataModel(&self->unk08, &arOtherPair->unk08);
    return self;
}
}   // namespace ns_BSTTuple_BGSInventoryItem_Stack_BSTSmallArray_unsigned_short_4_ctor_HUDQuickContainerDataModel

// @f4 0x140a9b600  bscore/bsttuple.h:29
namespace ns_BSTTuple_BGSInventoryItem_Stack_BSTSmallArray_unsigned_short_4_ctor_HUDQuickContainerDataModel_2 {
struct Member18
{
	char data[0x8];
};

struct Object
{
	char pad00[0x8];
	unsigned int u8;
	char pad0c[0xc];
	Member18 k18;
};
void BSTArrayBase_ctor(void* apThis);

Object* BSTTuple_BGSInventoryItem_Stack_BSTSmallArray_unsigned_short_4_ctor_HUDQuickContainerDataModel_2(Object* apThis)
{
	apThis->u8 = 0x80000000;
	BSTArrayBase_ctor(&apThis->k18);
	return apThis;
}
}   // namespace ns_BSTTuple_BGSInventoryItem_Stack_BSTSmallArray_unsigned_short_4_ctor_HUDQuickContainerDataModel_2

// @f4 0x140a9b630  bscore/BSTValueEvent.h:133
namespace ns_BSTValueEvent_QuickContainerStateData_ctor {
// src: reasoned name. An optional value constructed in place, with its flag at +0xb8.
struct OptionalInPlaceFb8 {
    char value[0xb8];  // 00
    bool present;       // b8
};

void QuickContainerStateData_ctor(OptionalInPlaceFb8* optional);  // constructs the value in place

// src: reasoned name (one instance of an optional constructor template). Constructs the value and marks it held.
OptionalInPlaceFb8* BSTValueEvent_QuickContainerStateData_ctor(OptionalInPlaceFb8* optional)
{
    optional->present = false;
    QuickContainerStateData_ctor(optional);
    optional->present = true;
    return optional;
}
}   // namespace ns_BSTValueEvent_QuickContainerStateData_ctor

// @f4 0x140a9b670  bscore/BSTValueEvent.h:192
namespace ns_BSTValueEventSink_IsPipboyActiveEvent_ctor {
// Value event IsPipboyActiveEvent.  src: RTTI
class IsPipboyActiveEvent {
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

extern GlobalEventSourceHolder* BSTSingletonSDMBase_pinstanceS_EventSource_IsPipboyActiveEvent;
extern GlobalEventSourceHolder* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_IsPipboyActiveEvent;
extern char BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_IsPipboyActiveEvent[];
extern char BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_IsPipboyActiveEvent[];
extern char* BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer;

GlobalEventSourceHolder* BSTGlobalEvent_EventSource_IsPipboyActiveEvent_ctor(void* buffer, void* manager);
GlobalEventSourceHolder* BSTGlobalEvent_EventSource_BSTValueRequestEvent_IsPipboyActiveEvent_ctor(void* buffer, void* manager);
void BSTEventSource_IsPipboyActiveEvent_RegisterSink(void* source, BSTEventSink<IsPipboyActiveEvent>* sink);
void BSTEventSource_BSTValueRequestEvent_IsPipboyActiveEvent_Notify(void* source, BSTValueRequestEvent<IsPipboyActiveEvent>* event);

template <>
BSTValueEventSink<IsPipboyActiveEvent>::BSTValueEventSink()
{
    GlobalEventSourceHolder* holder = BSTSingletonSDMBase_pinstanceS_EventSource_IsPipboyActiveEvent;
    if (!holder) {
        holder = BSTGlobalEvent_EventSource_IsPipboyActiveEvent_ctor(BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_IsPipboyActiveEvent, BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer + 0x10);
        BSTSingletonSDMBase_pinstanceS_EventSource_IsPipboyActiveEvent = holder;
    }
    BSTEventSource_IsPipboyActiveEvent_RegisterSink(holder->source, this);

    BSTValueRequestEvent<IsPipboyActiveEvent> request;
    request.sink = this;
    GlobalEventSourceHolder* requestHolder = BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_IsPipboyActiveEvent;
    if (!requestHolder) {
        requestHolder = BSTGlobalEvent_EventSource_BSTValueRequestEvent_IsPipboyActiveEvent_ctor(BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_IsPipboyActiveEvent, BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer + 0x10);
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_IsPipboyActiveEvent = requestHolder;
    }
    BSTEventSource_BSTValueRequestEvent_IsPipboyActiveEvent_Notify(requestHolder->source, &request);
}
}   // namespace ns_BSTValueEventSink_IsPipboyActiveEvent_ctor

// @f4 0x140a9b720  bscore/BSTValueEvent.h:192
namespace ns_BSTValueEventSink_ViewCasterUpdateEvent_ctor {
// vtable of BSTValueEventSink<ViewCasterUpdateEvent> (src: RTTI)
extern const void* const BSTValueEventSink_ViewCasterUpdateEvent_vftable[];

// The sink's vtable slot.  src: RTTI (stored first by the constructor)
struct SinkVtableSlot {
    const void* const* vtable;
    SinkVtableSlot() : vtable(BSTValueEventSink_ViewCasterUpdateEvent_vftable) {}
};

// BSTValueEventSink<ViewCasterUpdateEvent>: an event sink that keeps the last value it was sent.  src: RTTI
class BSTValueEventSink_ViewCasterUpdateEvent {
public: // members
    BSTValueEventSink_ViewCasterUpdateEvent();

    SinkVtableSlot vtable;
    uint8_t value[56];
    SinkFlag hasValue;
    uint8_t pad41[7];
    SinkFlag pending;
    uint8_t pad49[7];
    SinkLock lock;
};

// the value event source and the value request source this sink registers with, created on first use
extern char* BSTSingletonSDMBase_pinstanceS_EventSource_ViewCasterUpdateEvent;
extern char* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ViewCasterUpdateEvent;
extern uint8_t BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_ViewCasterUpdateEvent[];
extern uint8_t BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_ViewCasterUpdateEvent[];
extern char* BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer;
char* BSTGlobalEvent_EventSource_ViewCasterUpdateEvent_ctor(void* storage, void* heap);
char* BSTGlobalEvent_EventSource_ctor_ViewCasterUpdateEvent(void* storage, void* heap);
// register the sink with the event source; queue the sink for the current value
void BSTEventSource_ViewCasterUpdateEvent_RegisterSink(void* source, BSTValueEventSink_ViewCasterUpdateEvent* sink);
void BSTEventSource_BSTValueRequestEvent_ViewCasterUpdateEvent_Notify(void* source, BSTValueEventSink_ViewCasterUpdateEvent** sink);

// src: RTTI: constructor of BSTValueEventSink<ViewCasterUpdateEvent> (registers with the value event source)
BSTValueEventSink_ViewCasterUpdateEvent::BSTValueEventSink_ViewCasterUpdateEvent()
{
    char* source = BSTSingletonSDMBase_pinstanceS_EventSource_ViewCasterUpdateEvent;
    if (!source) {
        source = BSTGlobalEvent_EventSource_ViewCasterUpdateEvent_ctor(BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_ViewCasterUpdateEvent, BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer + 0x10);
        BSTSingletonSDMBase_pinstanceS_EventSource_ViewCasterUpdateEvent = source;
    }
    BSTEventSource_ViewCasterUpdateEvent_RegisterSink(source + 0x10, this);
    BSTValueEventSink_ViewCasterUpdateEvent* self = this;
    char* requests = BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ViewCasterUpdateEvent;
    if (!requests) {
        requests = BSTGlobalEvent_EventSource_ctor_ViewCasterUpdateEvent(BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_ViewCasterUpdateEvent, BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer + 0x10);
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ViewCasterUpdateEvent = requests;
    }
    BSTEventSource_BSTValueRequestEvent_ViewCasterUpdateEvent_Notify(requests + 0x10, &self);
}
}   // namespace ns_BSTValueEventSink_ViewCasterUpdateEvent_ctor

// @f4 0x140a9b7d0  bscore/BSTValueEvent.h:332
namespace ns_BSTValueEventSource_BlockPipboyOpeningEvent_ctor {
// The event type the source holds.  src: RTTI
class BlockPipboyOpeningEvent {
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

extern EventHub* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_BlockPipboyOpeningEvent;
extern char BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_BlockPipboyOpeningEvent;
extern HubKey* BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer;
EventHub* BSTGlobalEvent_EventSource_ctor_BlockPipboyOpeningEvent(void* storage, void* key);
void BSTEventSource_BSTValueRequestEvent_BlockPipboyOpeningEvent_RegisterSink(void* dispatcher, void* sink);

// An event source that remembers the last value it sent.  src: RTTI
template <class T>
class BSTValueEventSource {
public:
    BSTValueEventSource(const T& initial);
    virtual void Notify();

    OptionalValue<T> current;
    SourceLock lock;
};

void BSTValueEventSource_BlockPipboyOpeningEvent_BroadcastEvent(BSTValueEventSource<BlockPipboyOpeningEvent>* source);

// Starts holding the initial value, registers with the hub's dispatcher and sends the value.
template <>
BSTValueEventSource<BlockPipboyOpeningEvent>::BSTValueEventSource(const BlockPipboyOpeningEvent& initial)
    : current(initial)
{
    if (!BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_BlockPipboyOpeningEvent)
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_BlockPipboyOpeningEvent = BSTGlobalEvent_EventSource_ctor_BlockPipboyOpeningEvent(&BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_BlockPipboyOpeningEvent, BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer->key);
    BSTEventSource_BSTValueRequestEvent_BlockPipboyOpeningEvent_RegisterSink(BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_BlockPipboyOpeningEvent->dispatcher, this);
    BSTValueEventSource_BlockPipboyOpeningEvent_BroadcastEvent(this);
}
}   // namespace ns_BSTValueEventSource_BlockPipboyOpeningEvent_ctor

// @f4 0x140a9b850  bscore/BSTValueEvent.h:323
namespace ns_BSTValueEventSource_QuickContainerStateEvent_ctor {
extern "C" void* BSTValueEventSource_QuickContainerStateEvent_vftable[];
extern "C" uint8_t* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_QuickContainerStateEvent;
extern "C" uint8_t* BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer;
extern "C" uint8_t BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_QuickContainerStateEvent[];
extern "C" uint8_t* BSTGlobalEvent_EventSource_ctor_QuickContainerStateEvent(void* guard, uint8_t* arg);
extern "C" void BSTEventSource_RegisterSink_QuickContainerStateEvent(void* mgrPlus10, void* self);
extern "C" void BSTValueEventSource_QuickContainerStateEvent_BroadcastEvent(void* self);

struct PadBase {
    uint8_t pad00[0xb8];
    uint8_t flag;
    PadBase() { flag = 0; }
};

struct EventSink {
    void* vtbl;
    EventSink() { vtbl = BSTValueEventSource_QuickContainerStateEvent_vftable; }
};

struct EventSource : EventSink, PadBase {
    uint8_t pad_mid[0x7];
    LockFields lock;
    EventSource();
};

// Constructs the 7_BSTValueEventSource_VQuickContainerStateEvent_ value event source and registers it with its manager.
// src: reasoned name
EventSource::EventSource()
{
    if (!BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_QuickContainerStateEvent) {
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_QuickContainerStateEvent = BSTGlobalEvent_EventSource_ctor_QuickContainerStateEvent(BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_QuickContainerStateEvent, BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer + 0x10);
    }
    BSTEventSource_RegisterSink_QuickContainerStateEvent(BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_QuickContainerStateEvent + 0x10, this);
    BSTValueEventSource_QuickContainerStateEvent_BroadcastEvent(this);
}
}   // namespace ns_BSTValueEventSource_QuickContainerStateEvent_ctor

// @f4 0x140a9b8d0  bscore/BSTValueEvent.h:332
namespace ns_BSTValueEventSource_RolloverSuppressedEvent_ctor {
// The event type the source holds.  src: RTTI
class RolloverSuppressedEvent {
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

extern EventHub* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_RolloverSuppressedEvent;
extern char BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_RolloverSuppressedEvent;
extern HubKey* BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer;
EventHub* BSTGlobalEvent_EventSource_ctor_RolloverSuppressedEvent(void* storage, void* key);
void BSTEventSource_BSTValueRequestEvent_RolloverSuppressedEvent_RegisterSink(void* dispatcher, void* sink);

// An event source that remembers the last value it sent.  src: RTTI
template <class T>
class BSTValueEventSource {
public:
    BSTValueEventSource(const T& initial);
    virtual void Notify();

    OptionalValue<T> current;
    SourceLock lock;
};

void BSTValueEventSource_RolloverSuppressedEvent_BroadcastEvent(BSTValueEventSource<RolloverSuppressedEvent>* source);

// Starts holding the initial value, registers with the hub's dispatcher and sends the value.
template <>
BSTValueEventSource<RolloverSuppressedEvent>::BSTValueEventSource(const RolloverSuppressedEvent& initial)
    : current(initial)
{
    if (!BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_RolloverSuppressedEvent)
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_RolloverSuppressedEvent = BSTGlobalEvent_EventSource_ctor_RolloverSuppressedEvent(&BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_RolloverSuppressedEvent, BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer->key);
    BSTEventSource_BSTValueRequestEvent_RolloverSuppressedEvent_RegisterSink(BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_RolloverSuppressedEvent->dispatcher, this);
    BSTValueEventSource_RolloverSuppressedEvent_BroadcastEvent(this);
}
}   // namespace ns_BSTValueEventSource_RolloverSuppressedEvent_ctor

// @f4 0x140a9bfc0
namespace ns_MultiActivateManager_ButtonInfo_ctor_HUDQuickContainerDataModel {
uint64_t BSStringT_char_1_DynamicMemoryManagementPol_Set(uint64_t, uint64_t, uint32_t);
struct InterlockedWord4At8 {
    uint8_t precedingFields[8];
    volatile long value;
};

extern unsigned char str_empty[];

uint64_t MultiActivateManager_ButtonInfo_ctor_HUDQuickContainerDataModel(uint64_t self, uint64_t arg2)
{
    *reinterpret_cast<uint64_t*>(self) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint32_t*>(self + 0x8) = 0;
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(arg2);
    BSStringT_char_1_DynamicMemoryManagementPol_Set(self, (value3 != 0) ? value3 : reinterpret_cast<uintptr_t>(str_empty), 0);
    const uint64_t value5 = *reinterpret_cast<const uint64_t*>(arg2 + 0x10);
    *reinterpret_cast<uint64_t*>(self + 0x10) = value5;
    const uint64_t value7 = *reinterpret_cast<const uint64_t*>(arg2 + 0x10);
    if (value7 == 0) {
        const uint32_t value8 = *reinterpret_cast<const uint32_t*>(arg2 + 0x18);
        *reinterpret_cast<uint32_t*>(self + 0x18) = value8;
        const uint8_t value10 = *reinterpret_cast<const uint8_t*>(arg2 + 0x1c);
        *reinterpret_cast<uint8_t*>(self + 0x1c) = static_cast<uint8_t>(static_cast<uint32_t>(value10));
        return self;
    }
    _InterlockedIncrement(&reinterpret_cast<InterlockedWord4At8*>(value7)->value);
    const uint32_t value9 = *reinterpret_cast<const uint32_t*>(arg2 + 0x18);
    *reinterpret_cast<uint32_t*>(self + 0x18) = value9;
    const uint8_t value11 = *reinterpret_cast<const uint8_t*>(arg2 + 0x1c);
    *reinterpret_cast<uint8_t*>(self + 0x1c) = static_cast<uint8_t>(static_cast<uint32_t>(value11));
    return self;
}
}   // namespace ns_MultiActivateManager_ButtonInfo_ctor_HUDQuickContainerDataModel

// @f4 0x140a9c060  game/interface/InventoryUserUIInterface.h:170
namespace ns_InventoryUserUIInterface_ctor {
// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(void* array);
// BSTArrayHeapAllocator::BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_ctor(void* allocator);

// An array on the heap.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct BSTArray {
    BSTArray() { BSTArrayHeapAllocator_ctor(&allocator); BSTArrayBase_ctor(&base); }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// A lock that many readers or one writer can hold.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct BSReadWriteLock {
    BSReadWriteLock() : writerThread(0), lockCount(0) {}

    volatile uint32_t writerThread;
    volatile uint32_t lockCount;
};

// The inventory lists the inventory menus show.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
class InventoryUserUIInterface {
public:
    InventoryUserUIInterface();

    BSReadWriteLock lock;
    BSTArray items;
    BSTArray changedItems;
    BSTArray removedItems;
    bool dirty;
    // The category list and the count it was built from.  src: reasoned
    struct Categories {
        Categories() : stamp(0) {}

        uint32_t stamp;
        BSTArray list;
    } categories;
    bool enabled;
};

// src: modding community (Buffout 4 PDB)
InventoryUserUIInterface::InventoryUserUIInterface() : dirty(false), enabled(true)
{
}
}   // namespace ns_InventoryUserUIInterface_ctor

// @f4 0x140a9c0f0  game/interface/InventoryUserUIInterface.h:60
namespace ns_InventoryUserUIInterfaceEntry_ctor_HUDQuickContainerDataModel {
extern "C" void InventoryInterface_Handle_ctor_BGSInventoryInterface(void* self);
extern "C" void BSTArrayBase_ctor(void* self);
extern "C" void BSTArray_CopyTo_ushort_8(void* a, void* b);

struct InventoryUserUIInterfaceEntry {
    uint8_t unk00[8];
    uint32_t size;
    uint32_t pad0c;
    uint8_t unk10[8];
};

extern "C" InventoryUserUIInterfaceEntry* InventoryUserUIInterfaceEntry_ctor_HUDQuickContainerDataModel(InventoryUserUIInterfaceEntry* self, void* arData)
{
    InventoryInterface_Handle_ctor_BGSInventoryInterface(self);
    self->size = 0x80000000U;
    BSTArrayBase_ctor(reinterpret_cast<uint8_t*>(self) + 0x18);
    BSTArray_CopyTo_ushort_8(reinterpret_cast<uint8_t*>(arData) + 8, &self->size);
    return self;
}
}   // namespace ns_InventoryUserUIInterfaceEntry_ctor_HUDQuickContainerDataModel

// @f4 0x140a9c140  game/interface/InventoryUserUIInterface.h:57
namespace ns_InventoryUserUIInterfaceEntry_ctor_BSPointerHandle {
extern "C" void InventoryInterface_Handle_ctor_TESBoundObject(void* self, void* src);
extern "C" void BSTArrayBase_ctor(void* self);
extern "C" void InventoryUserUIInterfaceEntry_AddStackID(void* self, uint32_t value);

struct Cls {
    uint8_t unk00[8];
    uint32_t capacity;
    uint8_t unk0c[0xc];
    uint32_t size;
    uint32_t pad1c;
    void* data;
};

extern "C" Cls* InventoryUserUIInterfaceEntry_ctor_BSPointerHandle(Cls* self, uint32_t* ahRef, uint32_t apObj, uint32_t auiStackID)
{
    uint32_t v = *ahRef;
    InventoryInterface_Handle_ctor_TESBoundObject(self, &v);
    self->capacity = 0x80000000U;
    BSTArrayBase_ctor(&self->size);
    InventoryUserUIInterfaceEntry_AddStackID(self, auiStackID);
    return self;
}
}   // namespace ns_InventoryUserUIInterfaceEntry_ctor_BSPointerHandle

// @f4 0x140a9c190  game/interface/InventoryUserUIInterface.h:453
namespace ns_InventoryUserUIUtils_ItemSorter_ctor {
// src: reasoned name. The fields this function touches.
struct ItemSorter {
    char unk0[0x98];
    bool SortByCategory;  // 98
};

void InventoryUserUIUtils_ItemChangeComparator_ctor_InventoryUserUIInterface(ItemSorter* record);  // sets up the base part

// src: reasoned name. Sets up the base part, stores the flag and returns the record (a constructor, written out).
ItemSorter* InventoryUserUIUtils_ItemSorter_ctor(ItemSorter* record, bool aSortByCategory)
{
    InventoryUserUIUtils_ItemChangeComparator_ctor_InventoryUserUIInterface(record);
    record->SortByCategory = aSortByCategory;
    return record;
}
}   // namespace ns_InventoryUserUIUtils_ItemSorter_ctor

// @f4 0x140a9c1c0  game/interface/hud/HUDQuickContainerDataModel.h:111
namespace ns_QuickContainerStateEvent_ctor {
// src: reasoned name. An optional value constructed in place, with its flag at +0xb8.
struct QuickContainerStateEvent {
    char value[0xb8];  // 00
    bool OptionalValue_hasValue;       // b8
};

void QuickContainerStateData_ctor(QuickContainerStateEvent* optional);  // constructs the value in place

// src: reasoned name (one instance of an optional constructor template). Constructs the value and marks it held.
QuickContainerStateEvent* QuickContainerStateEvent_ctor(QuickContainerStateEvent* optional)
{
    optional->OptionalValue_hasValue = false;
    QuickContainerStateData_ctor(optional);
    optional->OptionalValue_hasValue = true;
    return optional;
}
}   // namespace ns_QuickContainerStateEvent_ctor

// @f4 0x140a9c230
namespace ns_BSScrapArray_InventoryUserUIInterfaceEntry_dtor_HUDQuickContainerDataModel {
struct InventoryUserUIInterfaceEntry;  // InventoryUserUIInterfaceEntry
class ScrapHeap;

// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);

// BSTArray<InventoryUserUIInterfaceEntry*, BSScrapArrayAllocator>
struct InventoryUserUIInterfaceEntryPtrArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    void BSScrapArray_InventoryUserUIInterfaceEntry_dtor_HUDQuickContainerDataModel();  // BSScrapArray::~BSScrapArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructor.
void InventoryUserUIInterfaceEntryPtrArrayScrap::BSScrapArray_InventoryUserUIInterfaceEntry_dtor_HUDQuickContainerDataModel()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
}
}   // namespace ns_BSScrapArray_InventoryUserUIInterfaceEntry_dtor_HUDQuickContainerDataModel

// @f4 0x140a9c270  bscore/BSTArray.inl:155
namespace ns_BSTArray_unsigned_short_BSTSmallArrayHeapAllocator_8_dtor {
// An array that keeps a few items inline: the top bit of the first word says which storage is live.  src: modding community (BSTSmallArray)
struct SmallArray {
    uint32_t capacity;
    uint32_t unknown004;
    union {
        void* heap;
        char local[8];
    } storage;
    BSTArrayBase base;

    void BSTArray_unsigned_short_BSTSmallArrayHeapAllocator_8_dtor();
};

void BSTSmallArrayHeapAllocatorCore_Deallocate(SmallArray* array);
// The count's destructor.  src: BSTArray.h note
void BSTArrayBase_dtor(BSTArrayBase* base);

// Frees the storage if there is any, empties the array and destroys the count.
void SmallArray::BSTArray_unsigned_short_BSTSmallArrayHeapAllocator_8_dtor()
{
    void* data = (capacity & 0x80000000) ? storage.local : storage.heap;
    if (data) {
        BSTSmallArrayHeapAllocatorCore_Deallocate(this);
        base.size = 0;
    }
    BSTArrayBase_dtor(&base);
}
}   // namespace ns_BSTArray_unsigned_short_BSTSmallArrayHeapAllocator_8_dtor

// @f4 0x140a9c2b0  bscore/BSTArray.inl:155
namespace ns_BSTArray_dtor_InvInterfaceStateChangeEvent {
struct BSTEventSinkInvInterfaceStateChangeEvent;  // BSTEventSink<InvInterfaceStateChangeEvent>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<InvInterfaceStateChangeEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkInvInterfaceStateChangeEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_InvInterfaceStateChangeEvent();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkInvInterfaceStateChangeEventPtrArray::BSTArray_dtor_InvInterfaceStateChangeEvent()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_dtor_InvInterfaceStateChangeEvent

// @f4 0x140a9c2f0  bscore/BSTArray.inl:155
namespace ns_BSTArray_dtor_OpenContainerMenuEventData {
struct BSTEventSinkOpenContainerMenuEventData;  // BSTEventSink<OpenContainerMenuEventData>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<OpenContainerMenuEventData>*, BSTArrayHeapAllocator>
struct BSTEventSinkOpenContainerMenuEventDataPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_OpenContainerMenuEventData();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkOpenContainerMenuEventDataPtrArray::BSTArray_dtor_OpenContainerMenuEventData()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_dtor_OpenContainerMenuEventData

// @f4 0x140a9c330  bscore/BSTArray.inl:155
namespace ns_BSTArray_dtor_BlockPipboyOpeningEvent {
struct BSTEventSinkBSTValueRequestEventBlockPipboyOpeningEvent;  // BSTEventSink<BSTValueRequestEvent<BlockPipboyOpeningEvent>>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<BSTValueRequestEvent<BlockPipboyOpeningEvent>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventBlockPipboyOpeningEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_BlockPipboyOpeningEvent();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkBSTValueRequestEventBlockPipboyOpeningEventPtrArray::BSTArray_dtor_BlockPipboyOpeningEvent()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_dtor_BlockPipboyOpeningEvent

// @f4 0x140a9c370  bscore/BSTArray.inl:155
namespace ns_BSTArray_dtor_IsPipboyActiveEvent {
struct BSTEventSinkBSTValueRequestEventIsPipboyActiveEvent;  // BSTEventSink<BSTValueRequestEvent<IsPipboyActiveEvent>>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<BSTValueRequestEvent<IsPipboyActiveEvent>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventIsPipboyActiveEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_IsPipboyActiveEvent();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkBSTValueRequestEventIsPipboyActiveEventPtrArray::BSTArray_dtor_IsPipboyActiveEvent()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_dtor_IsPipboyActiveEvent

// @f4 0x140a9c3b0  bscore/BSTArray.inl:155
namespace ns_BSTArray_dtor_RolloverSuppressedEvent {
struct BSTEventSinkBSTValueRequestEventRolloverSuppressedEvent;  // BSTEventSink<BSTValueRequestEvent<RolloverSuppressedEvent>>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<BSTValueRequestEvent<RolloverSuppressedEvent>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventRolloverSuppressedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_RolloverSuppressedEvent();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkBSTValueRequestEventRolloverSuppressedEventPtrArray::BSTArray_dtor_RolloverSuppressedEvent()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_dtor_RolloverSuppressedEvent

// @f4 0x140a9c3f0  bscore/BSTArray.inl:155
namespace ns_BSTArray_BSTEventSink_BlockPipboyOpeningEvent_BSTArrayHeapAllocator_dtor {
struct BSTEventSinkBlockPipboyOpeningEvent;  // BSTEventSink<BlockPipboyOpeningEvent>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<BlockPipboyOpeningEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBlockPipboyOpeningEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_BSTEventSink_BlockPipboyOpeningEvent_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkBlockPipboyOpeningEventPtrArray::BSTArray_BSTEventSink_BlockPipboyOpeningEvent_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_BSTEventSink_BlockPipboyOpeningEvent_BSTArrayHeapAllocator_dtor

// @f4 0x140a9c430  bscore/BSTArray.inl:155
namespace ns_BSTArray_BSTEventSink_IsPipboyActiveEvent_BSTArrayHeapAllocator_dtor {
struct BSTEventSinkIsPipboyActiveEvent;  // BSTEventSink<IsPipboyActiveEvent>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<IsPipboyActiveEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkIsPipboyActiveEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_BSTEventSink_IsPipboyActiveEvent_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkIsPipboyActiveEventPtrArray::BSTArray_BSTEventSink_IsPipboyActiveEvent_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_BSTEventSink_IsPipboyActiveEvent_BSTArrayHeapAllocator_dtor

// @f4 0x140a9c470  bscore/BSTArray.inl:155
namespace ns_BSTArray_dtor_BSTEventSink_QuickContainerStateRequiresUpdate {
struct BSTEventSinkQuickContainerStateRequiresUpdate;  // BSTEventSink<QuickContainerStateRequiresUpdate>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<QuickContainerStateRequiresUpdate>*, BSTArrayHeapAllocator>
struct BSTEventSinkQuickContainerStateRequiresUpdatePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_BSTEventSink_QuickContainerStateRequiresUpdate();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkQuickContainerStateRequiresUpdatePtrArray::BSTArray_dtor_BSTEventSink_QuickContainerStateRequiresUpdate()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_dtor_BSTEventSink_QuickContainerStateRequiresUpdate

// @f4 0x140a9c4b0  bscore/BSTArray.inl:155
namespace ns_BSTArray_BSTEventSink_RolloverSuppressedEvent_BSTArrayHeapAllocator_dtor {
struct BSTEventSinkRolloverSuppressedEvent;  // BSTEventSink<RolloverSuppressedEvent>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<RolloverSuppressedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkRolloverSuppressedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_BSTEventSink_RolloverSuppressedEvent_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkRolloverSuppressedEventPtrArray::BSTArray_BSTEventSink_RolloverSuppressedEvent_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_BSTEventSink_RolloverSuppressedEvent_BSTArrayHeapAllocator_dtor

// @f4 0x140a9c4f0  bscore/BSTArray.inl:155
namespace ns_BSTArray_InventoryUserUIInterfaceEntry_BSScrapArrayAllocator_dtor_HUDQuickContainerDataModel {
struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void BSTArray_InventoryUserUIInterfaceEntry_BSScrapArrayAllocator_dtor_HUDQuickContainerDataModel();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSTArray_InventoryUserUIInterfaceEntry_BSScrapArrayAllocator_dtor_HUDQuickContainerDataModel()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace ns_BSTArray_InventoryUserUIInterfaceEntry_BSScrapArrayAllocator_dtor_HUDQuickContainerDataModel

// @f4 0x140a9c520  bscore/BSTArray.inl:155
namespace ns_BSTArray_BSTTuple_float_TESForm_BSTArrayHeapAllocator_dtor {
struct BSTTupleFloatTESForm;  // BSTTuple<float,TESForm*>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTTuple<float,TESForm*>, BSTArrayHeapAllocator>
struct BSTTupleFloatTESFormArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_BSTTuple_float_TESForm_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTTupleFloatTESFormArray::BSTArray_BSTTuple_float_TESForm_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_BSTTuple_float_TESForm_BSTArrayHeapAllocator_dtor

// @f4 0x140a9c560  bscore/BSTArray.inl:155
namespace ns_BSTArray_dtor_ushort {
// src: PC_PDB_2019 0x140a9c560
// BSTArray<BSTTuple<const BGSInventoryItem::Stack*, BSTSmallArray<unsigned short,4> >, BSScrapArrayAllocator>
// ::~BSTArray() (Game/Interface/HUD/HUDQuickContainerDataModel.cpp): destroys the tuples (each frees its small
// array), frees the scrap storage and the BSTArrayBase part.

// BSTArrayBase destructor (not declared by the shared header yet).
void BSTArrayBase_dtor(BSTArrayBase* base);

// src: PC_PDB_2019 (BSScrapArrayAllocator)
class ScrapHeap;
class BSScrapArrayAllocator
{
public:
    void* GetBuffer() const { return pData; }
    void Deallocate();

    ScrapHeap* pScrapHeap;       // 00
    void* pData;            // 08
    unsigned int uiCapacity;// 10
};

// src: PC_PDB_2019 (BSTSmallArrayHeapAllocatorCore)
class BSTSmallArrayHeapAllocatorCore
{
public:
    void Deallocate();

    unsigned int uiCapacity : 31;    // 00
    unsigned int bLocal : 1;
};

// src: PC_PDB_2019 (BSTSmallArrayHeapAllocator<N>: N bytes of local storage, heap beyond that)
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
    ~BSTArray()
    {
        if (this->GetBuffer()) {
            unsigned int count = this->size;
            T* items = (T*)this->GetBuffer();
            for (unsigned int i = 0; i < count; ++i)
                items[i].~T();
            this->Deallocate();
            this->size = 0;
        }
        BSTArrayBase_dtor(this);
    }
};

// src: PC_PDB_2019 (BSTSmallArray<T, N>)
template <class T, unsigned int N>
class BSTSmallArray : public BSTArray<T, BSTSmallArrayHeapAllocator<sizeof(T) * N> >
{
};

// src: PC_PDB_2019 (BSTTuple<T1, T2>)
template <class T1, class T2>
struct BSTTuple
{
    T1 first;
    T2 second;
};

class BGSInventoryItem
{
public:
    class Stack;
};

template class BSTArray<BSTTuple<const BGSInventoryItem::Stack*, BSTSmallArray<unsigned short, 4> >, BSScrapArrayAllocator>;
}   // namespace ns_BSTArray_dtor_ushort

// @f4 0x140a9c5f0  bscore/BSTArray.inl:155
namespace ns_BSTArray_dtor_MultiActivateManager {
struct InlineByteArray128 {
  uint32_t capacityFlags;
  union Storage {
    void *heap;
    uint8_t inlineBytes[128];
  } storage;
  BSTArrayBase elements;
  void *Data() {
    return capacityFlags & 0x80000000 ? storage.inlineBytes : storage.heap;
  }
};
static_assert(offsetof(InlineByteArray128, elements) == 0x88,
              "inline array layout");
extern void BSTArray_DestructItems_MultiActivateManager(InlineByteArray128 *array, uint32_t begin,
                          uint32_t end);
extern void BSTSmallArrayHeapAllocatorCore_Deallocate(InlineByteArray128 *array);
extern void BSTArrayBase_dtor(BSTArrayBase *array);
// src: reasoned — destroys the live inline-array range and releases its
// storage.
void DestroyInlineByteArray128(InlineByteArray128 *array) {
  if (array->Data()) {
    BSTArray_DestructItems_MultiActivateManager(array, 0, array->elements.size);
    BSTSmallArrayHeapAllocatorCore_Deallocate(array);
    array->elements.size = 0;
  }
  BSTArrayBase_dtor(&array->elements);
}
}   // namespace ns_BSTArray_dtor_MultiActivateManager

// @f4 0x140a9c640  bscore/BSTArray.inl:155
namespace ns_BSTArray_InventoryUserUIInterfaceEntry_BSTArrayHeapAllocator_dtor {
void BSTArray_InventoryUserUIInterfaceEntry_BSTArrayHeapAllocator_Clear(void*, unsigned char);
void BSTArrayBase_dtor(unsigned char*);
void BSTArrayHeapAllocator_dtor(void*);

void BSTArray_InventoryUserUIInterfaceEntry_BSTArrayHeapAllocator_dtor(void* apArg1)
{
    BSTArray_InventoryUserUIInterfaceEntry_BSTArrayHeapAllocator_Clear(apArg1, 1);
    BSTArrayBase_dtor(reinterpret_cast<unsigned char*>(apArg1) + 0x10);
    BSTArrayHeapAllocator_dtor(apArg1);
}
}   // namespace ns_BSTArray_InventoryUserUIInterfaceEntry_BSTArrayHeapAllocator_dtor

// @f4 0x140a9c7b0
namespace ns_BSTCachedCalculation_lambda_02b2de47_dtor {
extern "C" {
    void MultiActivateManager_ButtonInfo_dtor(void* param);
}

void BSTCachedCalculation_lambda_02b2de47_dtor(void* param) {
    if (((uint8_t*)param)[0x20] != 0) {
        MultiActivateManager_ButtonInfo_dtor(param);
        ((uint8_t*)param)[0x20] = 0;
    }
}
}   // namespace ns_BSTCachedCalculation_lambda_02b2de47_dtor

// @f4 0x140a9c800
namespace ns_BSTCachedCalculation_lambda_0caff04b_dtor {
class NiRefObject
{
public:
    virtual void unknown000();
    virtual void DeleteThis();

    long m_uiRefCount;
};

struct InnerObject
{
    uint8_t unknown000[0x20];
    NiRefObject counted;
};

struct Object
{
    InnerObject* inner;
    bool flag;
};

void BSTCachedCalculation_lambda_0caff04b_dtor(Object* object)
{
    if (object->flag)
    {
        InnerObject* inner = object->inner;
        if (inner != NULL)
        {
            NiRefObject* counted = &inner->counted;
            if ((_InterlockedDecrement(&counted->m_uiRefCount) & 0x3FF) == 0)
                counted->DeleteThis();
        }
        object->flag = false;
    }
}
}   // namespace ns_BSTCachedCalculation_lambda_0caff04b_dtor

// @f4 0x140a9c850
namespace ns_BSTCachedCalculation_lambda_170b21ea_dtor {
// src: modding community (BSHandleRefObject: a reference count in the low 10 bits at +8, deleted through virtual
// slot 1 when it drops to zero).
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    long m_uiRefCount;  // 08
};

// src: reasoned name. An object whose handle-counted part sits at +0x20.
struct HandleCountedObject20 {
    char unk00[0x20];
    NiRefObject handlePart;  // 20
};

// src: reasoned name. An optional counted handle: the object and whether there is one.
struct OptionalHandleRef {
    HandleCountedObject20* object;  // 00
    bool present;                   // 08
};

// src: reasoned name (one instance of an optional reset template). Drops the handle reference when one is held
// (deleting the object at a zero count) and clears the flag.
void BSTCachedCalculation_lambda_170b21ea_dtor(OptionalHandleRef* optional)
{
    if (optional->present) {
        HandleCountedObject20* object = optional->object;
        if (object) {
            NiRefObject* part = &object->handlePart;
            if (((_InterlockedExchangeAdd(&part->m_uiRefCount, -1) - 1) & 0x3ff) == 0) {
                part->DeleteThis();
            }
        }
        optional->present = false;
    }
}
}   // namespace ns_BSTCachedCalculation_lambda_170b21ea_dtor

// @f4 0x140a9c920
struct BSTCachedCalculation_lambda_511d3e05_dtor_Counter {
    virtual void Unknown00();
    virtual void Destroy();
    uint32_t refCount;
};

struct BSTCachedCalculation_lambda_511d3e05_dtor_Object {
    uint8_t base[0x20];
    BSTCachedCalculation_lambda_511d3e05_dtor_Counter counter;
};

struct BSTCachedCalculation_lambda_511d3e05_dtor_Optional {
    BSTCachedCalculation_lambda_511d3e05_dtor_Object* object;
    uint8_t hasValue;
};

// Clears the optional: drops the held reference, destroying the object when the count reaches zero, and marks it empty.
void BSTCachedCalculation_lambda_511d3e05_dtor(BSTCachedCalculation_lambda_511d3e05_dtor_Optional* optional)
{
    if (optional->hasValue) {
        BSTCachedCalculation_lambda_511d3e05_dtor_Object* object = optional->object;
        if (object) {
            BSTCachedCalculation_lambda_511d3e05_dtor_Counter* counter = &object->counter;
            if ((_InterlockedDecrement((long*)&counter->refCount) & 0x3ff) == 0) {
                counter->Destroy();
            }
        }
        optional->hasValue = 0;
    }
}

// @f4 0x140a9cae0
namespace ns_BSTCachedCalculation_lambda_b5a70c2f_dtor {
// src: reasoned name. An optional holding a value whose base part (0x90 bytes) is followed by three strings.
struct OptionalStringRecord {
    char base[0x90];   // 00  destroyed by 0x140a8c770
    void* string90;    // 90
    void* string98;    // 98
    void* stringA0;    // A0
    char unkA8[0x10];  // A8
    bool present;      // B8
};

void BSFixedStringCS_dtor(void* string);  // BSFixedString's destructor
void BSFixedString_dtor(void* string);  // BSFixedString's destructor (releases the handle)
void BSTArray_InventoryItemDisplayData_BSTSmallArrayHeapAllocator_120_dtor(void* record);  // destroys the base part

// src: reasoned name (one instance of an optional's reset, written out as a free function). When it holds a value,
// destroys the three strings (last first) and the base part, then marks it empty.
void BSTCachedCalculation_lambda_b5a70c2f_dtor(OptionalStringRecord* optional)
{
    if (optional->present) {
        BSFixedStringCS_dtor(&optional->stringA0);
        BSFixedString_dtor(&optional->string98);
        BSFixedStringCS_dtor(&optional->string90);
        BSTArray_InventoryItemDisplayData_BSTSmallArrayHeapAllocator_120_dtor(optional);
        optional->present = false;
    }
}
}   // namespace ns_BSTCachedCalculation_lambda_b5a70c2f_dtor

// @f4 0x140a9cba0
namespace ns_BSTCachedCalculation_lambda_db61711d_dtor {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    uint8_t unk08;
};

void BSFixedStringCS_dtor(NiAVObject* object);

void BSTCachedCalculation_lambda_db61711d_dtor(NiAVObject* apArg1)
{
    if (apArg1->unk08 != 0) {
        BSFixedStringCS_dtor(apArg1);
        apArg1->unk08 = 0;
    }
}
}   // namespace ns_BSTCachedCalculation_lambda_db61711d_dtor

// @f4 0x140a9cd20
namespace ns_BSTEventSource_InvInterfaceStateChangeEvent_dtor {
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
void BSTEventSource_InvInterfaceStateChangeEvent_dtor(Object* object) {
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
}   // namespace ns_BSTEventSource_InvInterfaceStateChangeEvent_dtor

// @f4 0x140a9cdc0
namespace ns_BSTEventSource_OpenContainerMenuEventData_dtor {
struct ArrayStorage;
struct ArrayCount;

void BSTArrayHeapAllocator_Deallocate(ArrayStorage* storage) throw();
void BSTArrayHeapAllocator_dtor(ArrayStorage* storage) throw();
void BSTArrayBase_dtor(ArrayCount* size) throw();

struct ArrayStorage
{
    void* entries;
    uint32_t capacity;

    ~ArrayStorage() throw()
    {
        BSTArrayHeapAllocator_dtor(this);
    }
};

struct ArrayCount
{
    uint32_t count;

    ~ArrayCount() throw()
    {
        BSTArrayBase_dtor(this);
    }
};

struct BufferArray : ArrayStorage, ArrayCount
{
    __forceinline ~BufferArray() throw()
    {
        if (entries)
        {
            BSTArrayHeapAllocator_Deallocate(this);
            count = 0;
        }
    }
};

struct EffectBuffers
{
    void* owner;
    BufferArray pending;
    BufferArray active;
    BufferArray retired;

    __forceinline ~EffectBuffers() throw() {}
    void BSTEventSource_OpenContainerMenuEventData_dtor();
};

void EffectBuffers::BSTEventSource_OpenContainerMenuEventData_dtor()
{
    this->EffectBuffers::~EffectBuffers();
}
}   // namespace ns_BSTEventSource_OpenContainerMenuEventData_dtor

// @f4 0x140a9ce60
namespace ns_BSTEventSource_BSTValueRequestEvent_BlockPipboyOpeningEvent_dtor {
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
void BSTEventSource_BSTValueRequestEvent_BlockPipboyOpeningEvent_dtor(Object* object) {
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
}   // namespace ns_BSTEventSource_BSTValueRequestEvent_BlockPipboyOpeningEvent_dtor

// @f4 0x140a9cf00
namespace ns_BSTEventSource_BSTValueRequestEvent_IsPipboyActiveEvent_dtor {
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
void BSTEventSource_BSTValueRequestEvent_IsPipboyActiveEvent_dtor(Object* object) {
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
}   // namespace ns_BSTEventSource_BSTValueRequestEvent_IsPipboyActiveEvent_dtor

// @f4 0x140a9cfa0
namespace ns_BSTEventSource_BSTValueRequestEvent_RolloverSuppressedEvent_dtor {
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
void BSTEventSource_BSTValueRequestEvent_RolloverSuppressedEvent_dtor(Object* object) {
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
}   // namespace ns_BSTEventSource_BSTValueRequestEvent_RolloverSuppressedEvent_dtor

// @f4 0x140a9d040
namespace ns_BSTEventSource_BlockPipboyOpeningEvent_dtor {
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
void BSTEventSource_BlockPipboyOpeningEvent_dtor(Object* object) {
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
}   // namespace ns_BSTEventSource_BlockPipboyOpeningEvent_dtor

// @f4 0x140a9d0e0
namespace ns_BSTEventSource_IsPipboyActiveEvent_dtor {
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
void BSTEventSource_IsPipboyActiveEvent_dtor(Object* object) {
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
}   // namespace ns_BSTEventSource_IsPipboyActiveEvent_dtor

// @f4 0x140a9d180
namespace ns_BSTEventSource_QuickContainerStateRequiresUpdate_dtor {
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
void BSTEventSource_QuickContainerStateRequiresUpdate_dtor(Object* object) {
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
}   // namespace ns_BSTEventSource_QuickContainerStateRequiresUpdate_dtor

// @f4 0x140a9d220
namespace ns_BSTEventSource_RolloverSuppressedEvent_dtor {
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
void BSTEventSource_RolloverSuppressedEvent_dtor(Object* object) {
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
}   // namespace ns_BSTEventSource_RolloverSuppressedEvent_dtor

// @f4 0x140a9d2e0  bscore/BSTOptional.h:178
extern "C" {
    void MultiActivateManager_ButtonInfo_dtor(void* param);
}

void BSTOptional_MultiActivateManager_ButtonInfo_dtor(void* param) {
    if (((uint8_t*)param)[0x20] != 0) {
        MultiActivateManager_ButtonInfo_dtor(param);
        ((uint8_t*)param)[0x20] = 0;
    }
}

// @f4 0x140a9d300  bscore/BSTOptional.h:178
namespace ns_BSTOptional_dtor {
// src: modding community (BSHandleRefObject: a reference count in the low 10 bits at +8, deleted through virtual
// slot 1 when it drops to zero).
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    long m_uiRefCount;  // 08
};

// src: reasoned name. An object whose handle-counted part sits at +0x20.
struct HandleCountedObject20 {
    char unk00[0x20];
    NiRefObject handlePart;  // 20
};

// src: reasoned name. An optional counted handle: the object and whether there is one.
struct OptionalHandleRef {
    HandleCountedObject20* object;  // 00
    bool present;                   // 08
};

// src: reasoned name (one instance of an optional reset template). Drops the handle reference when one is held
// (deleting the object at a zero count) and clears the flag.
void BSTOptional_dtor(OptionalHandleRef* optional)
{
    if (optional->present) {
        HandleCountedObject20* object = optional->object;
        if (object) {
            NiRefObject* part = &object->handlePart;
            if (((_InterlockedExchangeAdd(&part->m_uiRefCount, -1) - 1) & 0x3ff) == 0) {
                part->DeleteThis();
            }
        }
        optional->present = false;
    }
}
}   // namespace ns_BSTOptional_dtor

// @f4 0x140a9d4f0
namespace ns_BSTSmallArray_unsigned_short_4_dtor {
// An array that keeps a few items inline: the top bit of the first word says which storage is live.  src: modding community (BSTSmallArray)
struct SmallArray {
    uint32_t capacity;
    uint32_t unknown004;
    union {
        void* heap;
        char local[8];
    } storage;
    BSTArrayBase base;

    void BSTSmallArray_unsigned_short_4_dtor();
};

void BSTSmallArrayHeapAllocatorCore_Deallocate(SmallArray* array);
// The count's destructor.  src: BSTArray.h note
void BSTArrayBase_dtor(BSTArrayBase* base);

// Frees the storage if there is any, empties the array and destroys the count.
void SmallArray::BSTSmallArray_unsigned_short_4_dtor()
{
    void* data = (capacity & 0x80000000) ? storage.local : storage.heap;
    if (data) {
        BSTSmallArrayHeapAllocatorCore_Deallocate(this);
        base.size = 0;
    }
    BSTArrayBase_dtor(&base);
}
}   // namespace ns_BSTSmallArray_unsigned_short_4_dtor

// @f4 0x140a9d530
namespace ns_BSTSmallArray_MultiActivateManager_ButtonInfo_4_dtor {
struct InlineByteArray128 {
  uint32_t capacityFlags;
  union Storage {
    void *heap;
    uint8_t inlineBytes[128];
  } storage;
  BSTArrayBase elements;
  void *Data() {
    return capacityFlags & 0x80000000 ? storage.inlineBytes : storage.heap;
  }
};
static_assert(offsetof(InlineByteArray128, elements) == 0x88,
              "inline array layout");
extern void BSTArray_DestructItems_MultiActivateManager(InlineByteArray128 *array, uint32_t begin,
                          uint32_t end);
extern void BSTSmallArrayHeapAllocatorCore_Deallocate(InlineByteArray128 *array);
extern void BSTArrayBase_dtor(BSTArrayBase *array);
// src: reasoned — destroys the live inline-array range and releases its
// storage.
void DestroyAlternateInlineByteArray128(InlineByteArray128 *array) {
  if (array->Data()) {
    BSTArray_DestructItems_MultiActivateManager(array, 0, array->elements.size);
    BSTSmallArrayHeapAllocatorCore_Deallocate(array);
    array->elements.size = 0;
  }
  BSTArrayBase_dtor(&array->elements);
}
}   // namespace ns_BSTSmallArray_MultiActivateManager_ButtonInfo_4_dtor

// @f4 0x140a9d5a0
namespace ns_BSTTuple_BGSInventoryItem_Stack_BSTSmallArray_unsigned_short_4_dtor {
struct Inner
{
    uint32_t flags;
    uint8_t unknown004[0x4];
    void* pointer;
    uint32_t value;
};

struct Object
{
    uint8_t unknown000[0x8];
    Inner inner;
};

void BSTSmallArrayHeapAllocatorCore_Deallocate(Inner* inner);
void BSTArrayBase_dtor(uint32_t* value);

void BSTTuple_BGSInventoryItem_Stack_BSTSmallArray_unsigned_short_4_dtor(Object* object)
{
    Inner* inner = &object->inner;
    void* target = (inner->flags & 0x80000000) != 0 ? (void*)&inner->pointer : inner->pointer;
    if (target != NULL)
    {
        BSTSmallArrayHeapAllocatorCore_Deallocate(inner);
        inner->value = 0;
    }
    BSTArrayBase_dtor(&inner->value);
}
}   // namespace ns_BSTTuple_BGSInventoryItem_Stack_BSTSmallArray_unsigned_short_4_dtor

// @f4 0x140a9d5e0
namespace ns_BSTValueEvent_QuickContainerStateData_dtor {
// src: reasoned name. An optional holding a value whose base part (0x90 bytes) is followed by three strings.
struct OptionalStringRecord {
    char base[0x90];   // 00  destroyed by 0x140a8c770
    void* string90;    // 90
    void* string98;    // 98
    void* stringA0;    // A0
    char unkA8[0x10];  // A8
    bool present;      // B8
};

void BSFixedStringCS_dtor(void* string);  // BSFixedString's destructor
void BSFixedString_dtor(void* string);  // BSFixedString's destructor (releases the handle)
void BSTArray_InventoryItemDisplayData_BSTSmallArrayHeapAllocator_120_dtor(void* record);  // destroys the base part

// src: reasoned name (one instance of an optional's reset, written out as a free function). When it holds a value,
// destroys the three strings (last first) and the base part, then marks it empty.
void BSTValueEvent_QuickContainerStateData_dtor(OptionalStringRecord* optional)
{
    if (optional->present) {
        BSFixedStringCS_dtor(&optional->stringA0);
        BSFixedString_dtor(&optional->string98);
        BSFixedStringCS_dtor(&optional->string90);
        BSTArray_InventoryItemDisplayData_BSTSmallArrayHeapAllocator_120_dtor(optional);
        optional->present = false;
    }
}
}   // namespace ns_BSTValueEvent_QuickContainerStateData_dtor

// @f4 0x140a9d630  bscore/BSTValueEvent.h:201
namespace ns_BSTValueEventSink_IsPipboyActiveEvent_dtor {
struct PipboyActiveSink
{
    const void* volatile dispatch;
    bool active;
    bool hasValue;
};

struct PipboyActiveSource;
struct PipboyEventState
{
    const void* dispatch;
    uint64_t eventState;
    PipboyActiveSource* Source()
    {
        return reinterpret_cast<PipboyActiveSource*>(this + 1);
    }
};

extern PipboyEventState* BSTSingletonSDMBase_pinstanceS_EventSource_IsPipboyActiveEvent;
extern const char BSTValueEventSink_IsPipboyActiveEvent_vftable;
extern const char BSTEventSink_IsPipboyActiveEvent_vftable;
void BSTEventSource_IsPipboyActiveEvent_UnregisterSink(PipboyActiveSource* source, PipboyActiveSink* sink);

void BSTValueEventSink_IsPipboyActiveEvent_dtor(PipboyActiveSink* sink)
{
    sink->dispatch = &BSTValueEventSink_IsPipboyActiveEvent_vftable;
    if (PipboyEventState* events = BSTSingletonSDMBase_pinstanceS_EventSource_IsPipboyActiveEvent)
        BSTEventSource_IsPipboyActiveEvent_UnregisterSink(events->Source(), sink);
    if (sink->hasValue)
        sink->hasValue = false;
    sink->dispatch = &BSTEventSink_IsPipboyActiveEvent_vftable;
}
}   // namespace ns_BSTValueEventSink_IsPipboyActiveEvent_dtor

// @f4 0x140a9d680  bscore/BSTValueEvent.h:201
namespace ns_BSTValueEventSink_ViewCasterUpdateEvent_dtor {
extern "C" void* BSTValueEventSink_ViewCasterUpdateEvent_vftable;
extern "C" void* BSTEventSink_ViewCasterUpdateEvent_vftable;
extern "C" void* BSTSingletonSDMBase_pinstanceS_EventSource_ViewCasterUpdateEvent;
extern "C" void BSTEventSource_ViewCasterUpdateEvent_UnregisterSink(void* self, void* sink);

struct BSTValueEventSink {
    void* vtable;
    uint8_t unk08[0x30];
    uint8_t f38;
    uint8_t unk39[7];
    uint8_t f40;
};

extern "C" void BSTValueEventSink_ViewCasterUpdateEvent_dtor(BSTValueEventSink* self)
{
    self->vtable = &BSTValueEventSink_ViewCasterUpdateEvent_vftable;
    void* p = BSTSingletonSDMBase_pinstanceS_EventSource_ViewCasterUpdateEvent;
    if (p != nullptr) {
        BSTEventSource_ViewCasterUpdateEvent_UnregisterSink(reinterpret_cast<uint8_t*>(p) + 0x10, self);
    }
    if (self->f40 != 0) {
        if (self->f38 != 0) {
            self->f38 = 0;
        }
        self->f40 = 0;
    }
    self->vtable = &BSTEventSink_ViewCasterUpdateEvent_vftable;
}
}   // namespace ns_BSTValueEventSink_ViewCasterUpdateEvent_dtor

// @f4 0x140a9d6d0  bscore/BSTValueEvent.h:343
namespace ns_BSTValueEventSource_BlockPipboyOpeningEvent_dtor {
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

extern BSTValueEventSourceSingleton<BSTValueRequestEvent<BlockPipboyOpeningEvent>>* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_BlockPipboyOpeningEvent;  // where requests come from

void BSTEventSource_UnregisterSink_BlockPipboyOpeningEvent(void* eventSource, void* sink) throw();                   // removes the sink from the request source
void BSTValueEventSource_BlockPipboyOpeningEvent_BroadcastEvent(BSTValueEventSource<BlockPipboyOpeningEvent>* source) throw();  // sends the (now empty) value

// Stops answering requests, then empties the value and tells the sinks, under the lock.
template <>
__forceinline BSTValueEventSource<BlockPipboyOpeningEvent>::~BSTValueEventSource()
{
    if (BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_BlockPipboyOpeningEvent) {
        BSTEventSource_UnregisterSink_BlockPipboyOpeningEvent(BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_BlockPipboyOpeningEvent->eventSource, this);
    }
    {
        BSAutoSpinLock locker(&lock);
        value.Reset();
        BSTValueEventSource_BlockPipboyOpeningEvent_BroadcastEvent(this);
    }
}

// src: RTTI (BSTValueEventSource<BlockPipboyOpeningEvent>'s destructor, written out as a free function).
void BSTValueEventSource_BlockPipboyOpeningEvent_dtor(BSTValueEventSource<BlockPipboyOpeningEvent>* source)
{
    source->BSTValueEventSource<BlockPipboyOpeningEvent>::~BSTValueEventSource();
}
}   // namespace ns_BSTValueEventSource_BlockPipboyOpeningEvent_dtor

// @f4 0x140a9d760  bscore/BSTValueEvent.h:343
namespace ns_BSTValueEventSource_QuickContainerStateEvent_dtor {
// BSTValueEventSource<QuickContainerStateEvent>::~BSTValueEventSource<QuickContainerStateEvent>
//   src: PC_PDB_2019 0x140a9d760
// Drops the requested value events of a HUD quick container: the source leaves the global request-event
// source, the pending value is cleared, and the class falls back to its base vtable.

// Member destroys that stay out of line in the game.
void BSTArray_InventoryItemDisplayData_BSTSmallArrayHeapAllocator_120_dtor(void *items);  // ~BSTArray<InventoryItemDisplayData, BSTSmallArrayHeapAllocator<120> >
void BSFixedStringCS_dtor(void *text);   // ~BSFixedStringCS
void BSFixedString_dtor(void *text);   // ~BSFixedString
void BSTValueEventSource_QuickContainerStateEvent_ClearValue(void *source); // BSTValueEventSource<QuickContainerStateEvent>::ClearValue
void BSTEventSource_UnregisterSink_QuickContainerStateEvent(void *source, void *sink); // BSTEventSource<BSTValueRequestEvent<QuickContainerStateEvent> >::UnregisterSink

extern const unsigned char BSTEventSink_BSTValueRequestEvent_QuickContainerStateEvent_vftable[]; // vtable of BSTEventSink<BSTValueRequestEvent<QuickContainerStateEvent> >
extern const unsigned char BSTValueEventSource_QuickContainerStateEvent_vftable[]; // vtable of BSTValueEventSource<QuickContainerStateEvent>
extern unsigned __int64 BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_QuickContainerStateEvent; // pinstanceS of the global request-event source


struct BSTOptional { // src: PDB 1.10.155
    union {
        __declspec(align(8)) unsigned char AlignedBuffer[184];
        QuickContainerStateData Value;
    };
    bool hasValue;
};

class BSTValueEventSource { // src: PDB 1.10.155
public:
    void BSTValueEventSource_QuickContainerStateEvent_dtor();

    void *__vftable;            // 0x000
    BSTOptional OptionalValue;  // 0x008
    BSSpinLock DataLock;        // 0x0C8
};

void BSTValueEventSource::BSTValueEventSource_QuickContainerStateEvent_dtor() {
    BSTOptional *optionalValue = &this->OptionalValue;

    this->__vftable = (void *)BSTValueEventSource_QuickContainerStateEvent_vftable;
    if (BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_QuickContainerStateEvent)
        BSTEventSource_UnregisterSink_QuickContainerStateEvent((void *)(BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_QuickContainerStateEvent + 0x10), this);
    BSTValueEventSource_QuickContainerStateEvent_ClearValue(this);
    if (optionalValue->hasValue) {
        BSFixedStringCS_dtor(&optionalValue->Value.PerkButtonText);
        BSFixedString_dtor(&optionalValue->Value.ContainerName);
        BSFixedStringCS_dtor(&optionalValue->Value.AButtonText);
        BSTArray_InventoryItemDisplayData_BSTSmallArrayHeapAllocator_120_dtor(&optionalValue->Value.ItemDataA);
        optionalValue->hasValue = false;
    }
    this->__vftable = (void *)BSTEventSink_BSTValueRequestEvent_QuickContainerStateEvent_vftable;
}
}   // namespace ns_BSTValueEventSource_QuickContainerStateEvent_dtor

// @f4 0x140a9d7f0  bscore/BSTValueEvent.h:343
namespace ns_BSTValueEventSource_RolloverSuppressedEvent_dtor {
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

extern BSTValueEventSourceSingleton<BSTValueRequestEvent<RolloverSuppressedEvent>>* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_RolloverSuppressedEvent;  // where requests come from

void BSTEventSource_UnregisterSink_RolloverSuppressedEvent(void* eventSource, void* sink) throw();                   // removes the sink from the request source
void BSTValueEventSource_RolloverSuppressedEvent_BroadcastEvent(BSTValueEventSource<RolloverSuppressedEvent>* source) throw();  // sends the (now empty) value

// Stops answering requests, then empties the value and tells the sinks, under the lock.
template <>
__forceinline BSTValueEventSource<RolloverSuppressedEvent>::~BSTValueEventSource()
{
    if (BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_RolloverSuppressedEvent) {
        BSTEventSource_UnregisterSink_RolloverSuppressedEvent(BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_RolloverSuppressedEvent->eventSource, this);
    }
    {
        BSAutoSpinLock locker(&lock);
        value.Reset();
        BSTValueEventSource_RolloverSuppressedEvent_BroadcastEvent(this);
    }
}

// src: RTTI (BSTValueEventSource<RolloverSuppressedEvent>'s destructor, written out as a free function).
void BSTValueEventSource_RolloverSuppressedEvent_dtor(BSTValueEventSource<RolloverSuppressedEvent>* source)
{
    source->BSTValueEventSource<RolloverSuppressedEvent>::~BSTValueEventSource();
}
}   // namespace ns_BSTValueEventSource_RolloverSuppressedEvent_dtor

// @f4 0x140a9d880
namespace ns_BSTGlobalEvent_EventSource_OpenContainerMenuEventData_dtor {
void BSTEventSource_OpenContainerMenuEventData_dtor(void* member);
extern const char BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable[];
extern void* BSTSingletonSDMBase_pinstanceS_OpenContainerMenuEventData;

void BSTGlobalEvent_EventSource_OpenContainerMenuEventData_dtor(RegisteredObject* self)
{
    BSTEventSource_OpenContainerMenuEventData_dtor(&self->cleanupMember);
    self->dispatch = BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable;
    BSTSingletonSDMBase_pinstanceS_OpenContainerMenuEventData = nullptr;
}
}   // namespace ns_BSTGlobalEvent_EventSource_OpenContainerMenuEventData_dtor

// @f4 0x140a9d8b0
namespace ns_BSTGlobalEvent_EventSource_dtor_BlockPipboyOpeningEvent {
void BSTEventSource_BSTValueRequestEvent_BlockPipboyOpeningEvent_dtor(void* member);
extern const char BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable[];
extern void* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_BlockPipboyOpeningEvent;

void BSTGlobalEvent_EventSource_dtor_BlockPipboyOpeningEvent(RegisteredObject* self)
{
    BSTEventSource_BSTValueRequestEvent_BlockPipboyOpeningEvent_dtor(&self->cleanupMember);
    self->dispatch = BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable;
    BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_BlockPipboyOpeningEvent = nullptr;
}
}   // namespace ns_BSTGlobalEvent_EventSource_dtor_BlockPipboyOpeningEvent

// @f4 0x140a9d8e0
namespace ns_BSTGlobalEvent_EventSource_BSTValueRequestEvent_IsPipboyActiveEvent_dtor {
void BSTEventSource_BSTValueRequestEvent_IsPipboyActiveEvent_dtor(void* member);
extern const char BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable[];
extern void* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_IsPipboyActiveEvent;

void BSTGlobalEvent_EventSource_BSTValueRequestEvent_IsPipboyActiveEvent_dtor(RegisteredObject* self)
{
    BSTEventSource_BSTValueRequestEvent_IsPipboyActiveEvent_dtor(&self->cleanupMember);
    self->dispatch = BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable;
    BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_IsPipboyActiveEvent = nullptr;
}
}   // namespace ns_BSTGlobalEvent_EventSource_BSTValueRequestEvent_IsPipboyActiveEvent_dtor

// @f4 0x140a9d910
namespace ns_BSTGlobalEvent_EventSource_dtor_RolloverSuppressedEvent {
namespace BSTGlobalEvent
{
struct KillSDMEvent;
}

template <class Event>
class BSTEventSink
{
public:
    virtual ~BSTEventSink() {}
    virtual int ProcessEvent(const Event& event, void* source) = 0;
};

class BehaviorGraphSpecificDataLookupSingleton;
extern BehaviorGraphSpecificDataLookupSingleton* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_RolloverSuppressedEvent; // singleton instance

struct BSTSingletonSDMOpStaticBuffer;

template <class T, class Op>
struct BSTSingletonSDM {
    ~BSTSingletonSDM() { BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_RolloverSuppressedEvent = nullptr; }
};

struct SpecificDataLookupMap;
void BSTEventSource_BSTValueRequestEvent_RolloverSuppressedEvent_dtor(SpecificDataLookupMap* lookup) throw();

struct SpecificDataLookupMap {
    ~SpecificDataLookupMap() { BSTEventSource_BSTValueRequestEvent_RolloverSuppressedEvent_dtor(this); }
    void* entries[6];
};

class BehaviorGraphSpecificDataLookupSingleton
    : public BSTSingletonSDM<BehaviorGraphSpecificDataLookupSingleton, BSTSingletonSDMOpStaticBuffer>,
      public BSTEventSink<BSTGlobalEvent::KillSDMEvent>
{
public:
    int ProcessEvent(const BSTGlobalEvent::KillSDMEvent& event, void* source);

    uint64_t unknown08;
    SpecificDataLookupMap lookup;
};

// src: RTTI (BehaviorGraphSpecificDataLookupSingleton, BSTEventSink<BSTGlobalEvent::KillSDMEvent>, BSTSingletonSDM)
void DestroyBehaviorGraphSpecificDataLookupSingleton(BehaviorGraphSpecificDataLookupSingleton* singleton)
{
    singleton->BehaviorGraphSpecificDataLookupSingleton::~BehaviorGraphSpecificDataLookupSingleton();
}
}   // namespace ns_BSTGlobalEvent_EventSource_dtor_RolloverSuppressedEvent

// @f4 0x140a9d940
namespace ns_BSTGlobalEvent_EventSource_BlockPipboyOpeningEvent_dtor {
void BSTEventSource_BlockPipboyOpeningEvent_dtor(void* member);
extern const char BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable[];
extern void* BSTSingletonSDMBase_pinstanceS_EventSource_BlockPipboyOpeningEvent;

void BSTGlobalEvent_EventSource_BlockPipboyOpeningEvent_dtor(RegisteredObject* self)
{
    BSTEventSource_BlockPipboyOpeningEvent_dtor(&self->cleanupMember);
    self->dispatch = BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable;
    BSTSingletonSDMBase_pinstanceS_EventSource_BlockPipboyOpeningEvent = nullptr;
}
}   // namespace ns_BSTGlobalEvent_EventSource_BlockPipboyOpeningEvent_dtor

// @f4 0x140a9d970
namespace ns_BSTGlobalEvent_EventSource_IsPipboyActiveEvent_dtor {
void BSTEventSource_IsPipboyActiveEvent_dtor(void* member);
extern const char BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable[];
extern void* BSTSingletonSDMBase_pinstanceS_EventSource_IsPipboyActiveEvent;

void BSTGlobalEvent_EventSource_IsPipboyActiveEvent_dtor(RegisteredObject* self)
{
    BSTEventSource_IsPipboyActiveEvent_dtor(&self->cleanupMember);
    self->dispatch = BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable;
    BSTSingletonSDMBase_pinstanceS_EventSource_IsPipboyActiveEvent = nullptr;
}
}   // namespace ns_BSTGlobalEvent_EventSource_IsPipboyActiveEvent_dtor

// @f4 0x140a9d9a0
namespace ns_BSTGlobalEvent_EventSource_QuickContainerStateRequiresUpdate_dtor {
void BSTEventSource_QuickContainerStateRequiresUpdate_dtor(void* member);
extern const char BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable[];
extern void* BSTSingletonSDMBase_pinstanceS_EventSource_QuickContainerStateRequiresUpdate;

void BSTGlobalEvent_EventSource_QuickContainerStateRequiresUpdate_dtor(RegisteredObject* self)
{
    BSTEventSource_QuickContainerStateRequiresUpdate_dtor(&self->cleanupMember);
    self->dispatch = BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable;
    BSTSingletonSDMBase_pinstanceS_EventSource_QuickContainerStateRequiresUpdate = nullptr;
}
}   // namespace ns_BSTGlobalEvent_EventSource_QuickContainerStateRequiresUpdate_dtor

// @f4 0x140a9d9d0
namespace ns_BSTGlobalEvent_EventSource_RolloverSuppressedEvent_dtor {
struct BSSpinLock
{
    uint32_t OwningThread;
    uint32_t uiLockCount;
};

struct KillEventSource
{
    const void* sinkVtable;
    void* globalEventSource;
    BSSpinLock source;
};

extern const void* const BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable[];
extern KillEventSource* BSTSingletonSDMBase_pinstanceS_EventSource_RolloverSuppressedEvent;
void BSTEventSource_RolloverSuppressedEvent_dtor(BSSpinLock* source);

void BSTGlobalEvent_EventSource_RolloverSuppressedEvent_dtor(KillEventSource* eventSource)
{
    BSTEventSource_RolloverSuppressedEvent_dtor(&eventSource->source);
    eventSource->sinkVtable = BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable;
    BSTSingletonSDMBase_pinstanceS_EventSource_RolloverSuppressedEvent = 0;
}
}   // namespace ns_BSTGlobalEvent_EventSource_RolloverSuppressedEvent_dtor

// @f4 0x140a9da60
namespace ns_MultiActivateManager_ButtonInfo_dtor {
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(void* manager, int* state);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

class IMultiActivateUser
{
public:
    virtual ~IMultiActivateUser();
    volatile long refCount;   // 0x08
};

struct ButtonInfo
{
    void* TextStr_pString;            // 0
    uint64_t pad8;
    IMultiActivateUser* spCallbackObj;   // 0x10
    void MultiActivateManager_ButtonInfo_dtor();
};

void ButtonInfo::MultiActivateManager_ButtonInfo_dtor()
{
    IMultiActivateUser* r = spCallbackObj;
    if (r && _InterlockedDecrement(&r->refCount) == 0)
        delete r;
    void* mem = TextStr_pString;
    if (mem) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, mem, false);
        TextStr_pString = 0;
    }
}
}   // namespace ns_MultiActivateManager_ButtonInfo_dtor

// @f4 0x140a9dad0
namespace ns_InventoryUserUIInterface_dtor {
void BSTArray_InventoryUserUIInterfaceEntry_BSTArrayHeapAllocator_Clear(void* apArray, bool abClear);              // BSTArray<...>::Clear
void BSTArrayBase_dtor(BSTArrayBase* apBase);                     // BSTArrayBase::~BSTArrayBase
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* apAllocator);       // BSTArrayHeapAllocator::~BSTArrayHeapAllocator
void BSTEventSource_InvInterfaceStateChangeEvent_dtor(void* apThis);                             // BSTEventSource<InvInterfaceStateChangeEvent>::~BSTEventSource

// InventoryUserUIInterface  // src: PDB 1.10.155
struct InventoryUserUIInterface
{
    char base[0x60];                    // BSTEventSource<InvInterfaceStateChangeEvent>
    struct StackedEntriesArray
    {
        BSTArrayHeapAllocator allocator;   // 0x60
        BSTArrayBase arrayBase;            // 0x70
    } StackedEntriesA;
};

// InventoryUserUIInterface::~InventoryUserUIInterface  // src: PDB 1.10.155
void InventoryUserUIInterface_dtor(InventoryUserUIInterface* apThis)
{
    BSTArray_InventoryUserUIInterfaceEntry_BSTArrayHeapAllocator_Clear(&apThis->StackedEntriesA, true);
    BSTArrayBase_dtor(&apThis->StackedEntriesA.arrayBase);
    BSTArrayHeapAllocator_dtor(&apThis->StackedEntriesA.allocator);
    BSTEventSource_InvInterfaceStateChangeEvent_dtor(apThis);
}
}   // namespace ns_InventoryUserUIInterface_dtor

// @f4 0x140a9db10
namespace ns_InventoryUserUIInterfaceEntry_dtor {
struct SmallArray;
void BSTSmallArrayHeapAllocatorCore_Deallocate(SmallArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// A small array: capacity with an inline-storage flag, data, count.  src: reasoned name
struct SmallArray {
    uint32_t capacity;
    char unknown004[4];
    void* data;
    ArrayCount count;

    void* Data() { return (capacity & 0x80000000) ? (void*)&data : data; }
    void Destroy()
    {
        if (Data()) {
            BSTSmallArrayHeapAllocatorCore_Deallocate(this);
            count.size = 0;
        }
        BSTArrayBase_dtor(&count);
    }
};

// src: reasoned name
struct InventoryUserUIInterfaceEntry {
    void** vtable;
    SmallArray usStackIndexA;
};

void InventoryInterface_Handle_dtor(InventoryUserUIInterfaceEntry* object);

// Frees the array, then runs the base teardown.
void InventoryUserUIInterfaceEntry_dtor(InventoryUserUIInterfaceEntry* object)
{
    object->usStackIndexA.Destroy();
    InventoryInterface_Handle_dtor(object);
}
}   // namespace ns_InventoryUserUIInterfaceEntry_dtor

// @f4 0x140a9db60
namespace ns_InventoryUserUIUtils_ItemChangeComparator_dtor {
struct ItemChangeComparator : BSTArrayHeapAllocator { BSTArrayBase base; };
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(ItemChangeComparator* self);
// Frees the array's block, zeroes its size, and runs the base destructors.
void InventoryUserUIUtils_ItemChangeComparator_dtor(ItemChangeComparator* self)
{
    if (self->data) {
        self->Deallocate();
        self->base.size = 0;
    }
    BSTArrayBase_dtor(&self->base);
    BSTArrayHeapAllocator_dtor(self);
}
}   // namespace ns_InventoryUserUIUtils_ItemChangeComparator_dtor

// @f4 0x140a9dba0
namespace ns_InventoryUserUIUtils_ItemSorter_dtor {
struct ItemSorter : BSTArrayHeapAllocator { BSTArrayBase base; };
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(ItemSorter* self);
// Frees the array's block, zeroes its size, and runs the base destructors.
void InventoryUserUIUtils_ItemSorter_dtor(ItemSorter* self)
{
    if (self->data) {
        self->Deallocate();
        self->base.size = 0;
    }
    BSTArrayBase_dtor(&self->base);
    BSTArrayHeapAllocator_dtor(self);
}
}   // namespace ns_InventoryUserUIUtils_ItemSorter_dtor

// @f4 0x140a9dbe0
namespace ns_QuickContainerStateEvent_dtor {
// src: reasoned name. An optional holding a value whose base part (0x90 bytes) is followed by three strings.
struct QuickContainerStateEvent {
    char base[0x90];   // 00  destroyed by 0x140a8c770
    void* string90;    // 90
    void* string98;    // 98
    void* stringA0;    // A0
    char unkA8[0x10];  // A8
    bool OptionalValue_hasValue;      // B8
};

void BSFixedStringCS_dtor(void* string);  // BSFixedString's destructor
void BSFixedString_dtor(void* string);  // BSFixedString's destructor (releases the handle)
void BSTArray_InventoryItemDisplayData_BSTSmallArrayHeapAllocator_120_dtor(void* record);  // destroys the base part

// src: reasoned name (one instance of an optional's reset, written out as a free function). When it holds a value,
// destroys the three strings (last first) and the base part, then marks it empty.
void QuickContainerStateEvent_dtor(QuickContainerStateEvent* optional)
{
    if (optional->OptionalValue_hasValue) {
        BSFixedStringCS_dtor(&optional->stringA0);
        BSFixedString_dtor(&optional->string98);
        BSFixedStringCS_dtor(&optional->string90);
        BSTArray_InventoryItemDisplayData_BSTSmallArrayHeapAllocator_120_dtor(optional);
        optional->OptionalValue_hasValue = false;
    }
}
}   // namespace ns_QuickContainerStateEvent_dtor

// @f4 0x140a9dc50  bscore/BSTOptional.h:200
namespace ns_BSTOptional_ViewCasterUpdateData_operator_assign {
extern "C" void BSTOptional_ViewCasterUpdateData_SetValue(void* self, void* other);

struct Obj {
    uint8_t unk00[0x30];
    uint8_t unk30;
    uint8_t unk31[7];
    uint8_t unk38;
};

extern "C" Obj* BSTOptional_ViewCasterUpdateData_operator_assign(Obj* self, Obj* arRHS)
{
    if (arRHS != self) {
        if (arRHS->unk38 != 0) {
            BSTOptional_ViewCasterUpdateData_SetValue(self, arRHS);
            return self;
        }
        if (self->unk38 != 0) {
            if (self->unk30 != 0) {
                self->unk30 = 0;
            }
            self->unk38 = 0;
        }
    }
    return self;
}
}   // namespace ns_BSTOptional_ViewCasterUpdateData_operator_assign

// @f4 0x140a9dc90  bssystem/BSTSmartPointer.h:194
namespace ns_BSTSmartPointer_operator_assign_HUDQuickContainerDataModel {
// A reference-counted object; slot 0 is its deleting destructor.
struct IMultiActivateUser {
    virtual void DeleteThis(uint32_t flags);
    long uiRefCount;  // 08
};

// NiPointer / BSTSmartPointer.
struct SmartPointer {
    IMultiActivateUser* object;

    SmartPointer* BSTSmartPointer_operator_assign_HUDQuickContainerDataModel(const SmartPointer& other);
};

// operator=: take a reference to the other pointer's object and release the old one.
SmartPointer* SmartPointer::BSTSmartPointer_operator_assign_HUDQuickContainerDataModel(const SmartPointer& aRhs)
{
    IMultiActivateUser* newObject = aRhs.object;
    IMultiActivateUser* oldObject = object;
    if (newObject != oldObject)
    {
        if (newObject != NULL)
        {
            _InterlockedIncrement(&newObject->uiRefCount);
        }
        object = newObject;
        if (oldObject != NULL && _InterlockedDecrement(&oldObject->uiRefCount) == 0)
        {
            oldObject->DeleteThis(1);
        }
    }
    return this;
}
}   // namespace ns_BSTSmartPointer_operator_assign_HUDQuickContainerDataModel

// @f4 0x140a9dcd0
namespace ns_MultiActivateManager_ButtonInfo_operator_assign {
extern "C" void BSStringT_char_1_DynamicMemoryManagementPol_Set(void* self, void* name, uint32_t flags);
extern "C" char str_empty;

struct Cls {
    void* unk00;
    void* unk08;
    void* unk10;
    uint32_t unk18;
    uint8_t unk1c;
};


extern "C" Cls* MultiActivateManager_ButtonInfo_operator_assign(Cls* self, Cls* other)
{
    void* rax = other->unk00;
    void* rdx = &str_empty;
    if (rax != nullptr) {
        rdx = rax;
    }
    BSStringT_char_1_DynamicMemoryManagementPol_Set(self, rdx, 0);

    void* src = other->unk10;
    void* dst = self->unk10;
    if (src != dst) {
        if (src != nullptr) {
            _InterlockedIncrement(&reinterpret_cast<RefCounted*>(src)->refCount);
        }
        self->unk10 = src;
        if (dst != nullptr) {
            if (_InterlockedDecrement(&reinterpret_cast<RefCounted*>(dst)->refCount) == 0) {
                delete reinterpret_cast<IMultiActivateUser*>(dst);
            }
        }
    }

    self->unk18 = other->unk18;
    self->unk1c = other->unk1c;
    return self;
}
}   // namespace ns_MultiActivateManager_ButtonInfo_operator_assign

// @f4 0x140a9dd50
namespace ns_InventoryItemDisplayData_operator_assign {
struct Arg1;
struct Object;

struct Arg1
{
	char pad00[0x8];
	unsigned int u8;
	unsigned int uc;
	unsigned int u10;
	unsigned char u14;
	unsigned char u15;
	unsigned char u16;
	unsigned char u17;
};

struct Object
{
	char pad00[0x8];
	unsigned int u8;
	unsigned int uc;
	unsigned int u10;
	unsigned char u14;
	unsigned char u15;
	unsigned char u16;
	unsigned char u17;
};

void BSFixedStringCS_operator_assign();

Object* InventoryItemDisplayData_operator_assign(Object* apThis, Arg1* apArg1)
{
	BSFixedStringCS_operator_assign();
	apThis->u8 = apArg1->u8;
	apThis->uc = apArg1->uc;
	apThis->u10 = apArg1->u10;
	apThis->u14 = (unsigned char)apArg1->u14;
	apThis->u15 = (unsigned char)apArg1->u15;
	apThis->u16 = (unsigned char)apArg1->u16;
	apThis->u17 = (unsigned char)apArg1->u17;
	return apThis;
}
}   // namespace ns_InventoryItemDisplayData_operator_assign

// @f4 0x140a9e350  bscore/bstcachedcalculation.h:54
namespace ns_BSTCachedCalculation_lambda_0aa34b34_operator_call {
uint64_t BSTCachedCalculation_lambda_511d3e05_operator_call(uint64_t, uint64_t, uint64_t, uint64_t);

uint64_t BSTCachedCalculation_lambda_0aa34b34_operator_call(uint64_t self, uint64_t arg2, uint64_t arg3, uint64_t arg4)
{
    const uint8_t value1 = *reinterpret_cast<const uint8_t*>(self + 0x4);
    if (!(value1 != 0)) {
        const uint64_t value2 = *reinterpret_cast<const uint64_t*>(self + 0x8);
        const uint64_t callResult1 = BSTCachedCalculation_lambda_511d3e05_operator_call(value2, arg2, arg3, arg4);
        const uint8_t value4 = *reinterpret_cast<const uint8_t*>(self + 0x4);
        const uint64_t value5 = *reinterpret_cast<const uint64_t*>(callResult1);
        const uint64_t value6 = *reinterpret_cast<const uint64_t*>(value5 + 0xe0);
        const uint8_t value7 = *reinterpret_cast<const uint8_t*>(value6 + 0x1a);
        *reinterpret_cast<uint32_t*>(self) = static_cast<uint32_t>(value7);
        if (!(value4 != 0)) {
            *reinterpret_cast<uint8_t*>(self + 0x4) = 1;
            return self;
        }
        return self;
    }
    return self;
}
}   // namespace ns_BSTCachedCalculation_lambda_0aa34b34_operator_call

// @f4 0x140a9e3a0  bscore/bstcachedcalculation.h:54
// _lambda_0bc2ddeec78ea1263cd251be689ab170_: computes the value (its type has no name in C++).
struct Calculation0bc2ddeec78ea1263cd251be689ab170 {
    void* owner;  // the captured object

    // _lambda_0bc2ddeec78ea1263cd251be689ab170_::operator()  // src: modding community (Buffout 4 PDB)
    bool HUDQuickContainerDataModel_lambda_0bc2ddee_operator_call();
};

// BSTCachedCalculation<_lambda_0bc2ddeec78ea1263cd251be689ab170_>: a value computed on first use.
struct CachedCalculation0bc2ddeec78ea1263cd251be689ab170 {
    bool value;
    bool cached;
    Calculation0bc2ddeec78ea1263cd251be689ab170 calculation;

    // BSTCachedCalculation::operator()  // src: modding community (Buffout 4 PDB)
    bool& BSTCachedCalculation_lambda_0bc2ddee_operator_call();
};

// Computes the value the first time and returns it.
bool& CachedCalculation0bc2ddeec78ea1263cd251be689ab170::BSTCachedCalculation_lambda_0bc2ddee_operator_call()
{
    if (!cached) {
        value = calculation.HUDQuickContainerDataModel_lambda_0bc2ddee_operator_call();
        if (!cached) {
            cached = true;
        }
    }
    return value;
}

// @f4 0x140a9e410  bscore/bstcachedcalculation.h:54
namespace ns_BSTCachedCalculation_lambda_0caff04b_operator_call {
// addr: 0x140a9e410
// src: reasoned, PC_PDB_2019 0x140a9e410
// BSTCachedCalculation<lambda>::operator() from HUDQuickContainerDataModel.

struct BSHandleRefObject {
    virtual void V00();
    virtual void DeleteThis();
    volatile long m_uiRefCount;
};

struct TESObjectREFR {
    char pad00[0x20];
    BSHandleRefObject handleRef;
};

struct NiPointer {
    TESObjectREFR* m_pObject;

    NiPointer() throw() : m_pObject(0) {}
    NiPointer(const NiPointer& a_rhs) throw() : m_pObject(a_rhs.m_pObject) {
        if (a_rhs.m_pObject) {
            _InterlockedIncrement(&a_rhs.m_pObject->handleRef.m_uiRefCount);
        }
        m_pObject = a_rhs.m_pObject;
    }
    ~NiPointer() throw() {
        if (m_pObject) {
            BSHandleRefObject* ref = &m_pObject->handleRef;
            if ((_InterlockedDecrement(&ref->m_uiRefCount) & 0x3ff) == 0) {
                ref->DeleteThis();
            }
        }
    }
    NiPointer& operator=(const NiPointer& a_rhs) throw() {
        if (m_pObject != a_rhs.m_pObject) {
            TESObjectREFR* old = m_pObject;
            if (a_rhs.m_pObject) {
                _InterlockedIncrement(&a_rhs.m_pObject->handleRef.m_uiRefCount);
            }
            m_pObject = a_rhs.m_pObject;
            if (old) {
                BSHandleRefObject* ref = &old->handleRef;
                if ((_InterlockedDecrement(&ref->m_uiRefCount) & 0x3ff) == 0) {
                    ref->DeleteThis();
                }
            }
        }
        return *this;
    }
};

struct Source {
    char pad00[0x88];
    uint32_t handle;
};

Source* BSTCachedCalculation_lambda_b5a70c2f_operator_call(void* a_source);

struct HandleCalc {
    uint32_t value;
    bool cached;
    void* source;

    uint32_t& operator()() {
        if (!cached) {
            const uint32_t& result = BSTCachedCalculation_lambda_b5a70c2f_operator_call(source)->handle;
            if (cached) {
                value = result;
            } else {
                new (&value) uint32_t(result);
                cached = true;
            }
        }
        return value;
    }
};

bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(const uint32_t& a_handle, NiPointer& a_out) throw();

struct RefCalc {
    NiPointer value;
    bool cached;
    HandleCalc* source;

    NiPointer& BSTCachedCalculation_lambda_0caff04b_operator_call();
};

NiPointer& RefCalc::BSTCachedCalculation_lambda_0caff04b_operator_call()
{
    if (!cached) {
        const uint32_t& handle = (*source)();
        NiPointer result;
        BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(handle, result);
        if (cached) {
            value = result;
        } else {
            new (&value) NiPointer(result);
            cached = true;
        }
    }
    return value;
}
}   // namespace ns_BSTCachedCalculation_lambda_0caff04b_operator_call

// @f4 0x140a9e500  bscore/bstcachedcalculation.h:54
namespace ns_BSTCachedCalculation_lambda_148fcaf6_operator_call {
class CacheSource;

// src: reasoned name. What the lookup returns; the cached value is its field at +0x8c.
struct CacheRecord_8c {
    char unk00[0x8c];
    uint32_t field;  // 8c
};

CacheRecord_8c* BSTCachedCalculation_lambda_b5a70c2f_operator_call(CacheSource* source);  // finds the record for the source

// src: reasoned name. A value cached from the record of the source held at +8.
struct CachedFieldU32_8c {
    uint32_t value;  // 00
    bool present;    // 04
    char unk05[3];
    CacheSource* source;  // 08
};

// Stores the value into the cache, constructing it when it was empty (an optional-style assignment).
inline void AssignCached(CachedFieldU32_8c* cache, const uint32_t& value)
{
    if (cache->present) {
        cache->value = value;
    } else {
        cache->value = value;
        cache->present = true;
    }
}

// src: reasoned name (one instance of a lazy cache template). Reads the record's field the first time and returns
// the cache.
CachedFieldU32_8c* BSTCachedCalculation_lambda_148fcaf6_operator_call(CachedFieldU32_8c* cache)
{
    if (!cache->present) {
        AssignCached(cache, BSTCachedCalculation_lambda_b5a70c2f_operator_call(cache->source)->field);
    }
    return cache;
}
}   // namespace ns_BSTCachedCalculation_lambda_148fcaf6_operator_call

// @f4 0x140a9e540  bscore/bstcachedcalculation.h:54
namespace ns_BSTCachedCalculation_lambda_170b21ea_operator_call {
// addr: 0x140a9e540
// src: reasoned from disassembly; PC_PDB_2019 0x140a9e540 (cached calculation call operator)

struct BSHandleRefObject {
    virtual void V00();
    virtual void DeleteThis();
    volatile long m_uiRefCount;
};

struct TESObjectREFR {
    char pad00[0x20];
    BSHandleRefObject handleRef;
};

struct NiPointer {
    TESObjectREFR* m_pObject;
};

struct CachedHandle {
    uint32_t value;
    bool valid;
    void* source;
};

struct CachedCalc {
    NiPointer result;
    bool initialized;
    CachedHandle* cache;
};

uint32_t HUDQuickContainerDataModel_lambda_9da4e5f4_operator_call(void* source, uint32_t* out) throw();
bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(CachedHandle* handle, NiPointer& out) throw();

CachedCalc* BSTCachedCalculation_lambda_170b21ea_operator_call(CachedCalc* self)
{
    if (!self->initialized) {
        CachedHandle* c = self->cache;
        if (!c->valid) {
            uint32_t v;
            HUDQuickContainerDataModel_lambda_9da4e5f4_operator_call(c->source, &v);
            uint8_t* raw = reinterpret_cast<uint8_t*>(c);
            if (!raw[4]) {
                c->value = v;
                raw[4] = 1;
            } else {
                c->value = v;
            }
        }
        NiPointer np;
        np.m_pObject = 0;
        BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(c, np);
        if (self->initialized) {
            TESObjectREFR* old = self->result.m_pObject;
            if (old != np.m_pObject) {
                if (np.m_pObject)
                    _InterlockedIncrement(&np.m_pObject->handleRef.m_uiRefCount);
                self->result.m_pObject = np.m_pObject;
                if (old) {
                    BSHandleRefObject* r = &old->handleRef;
                    if ((_InterlockedDecrement(&r->m_uiRefCount) & 0x3ff) == 0)
                        r->DeleteThis();
                }
            }
        } else {
            self->result.m_pObject = np.m_pObject;
            if (np.m_pObject)
                _InterlockedIncrement(&np.m_pObject->handleRef.m_uiRefCount);
            self->result.m_pObject = np.m_pObject;
            self->initialized = true;
        }
        if (np.m_pObject) {
            BSHandleRefObject* r = &np.m_pObject->handleRef;
            if ((_InterlockedDecrement(&r->m_uiRefCount) & 0x3ff) == 0)
                r->DeleteThis();
        }
    }
    return self;
}
}   // namespace ns_BSTCachedCalculation_lambda_170b21ea_operator_call

// @f4 0x140a9e650  bscore/bstcachedcalculation.h:54
namespace ns_BSTCachedCalculation_lambda_1881dc9e_operator_call {
extern "C" void* BSTCachedCalculation_lambda_170b21ea_operator_call(void* self);
extern "C" void* TESObjectREFR_GetExtraLock_TESObjectREFR_ExtraData_2(void* self);
extern "C" void* TESObjectREFR_GetLock(void* self);

struct Cls {
    uint8_t unk00;
    uint8_t unk01;
    uint8_t unk02[6];
    void* unk08;
};

extern "C" Cls* BSTCachedCalculation_lambda_1881dc9e_operator_call(Cls* self)
{
    if (self->unk01 == 0) {
        void* p = BSTCachedCalculation_lambda_170b21ea_operator_call(self->unk08);
        void* rdi = *static_cast<void**>(p);
        void* rax = TESObjectREFR_GetExtraLock_TESObjectREFR_ExtraData_2(rdi);
        if (rax != nullptr) {
            rax = TESObjectREFR_GetExtraLock_TESObjectREFR_ExtraData_2(rdi);
            rax = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(rax) + 0x18);
        } else {
            rax = TESObjectREFR_GetLock(rdi);
        }
        uint8_t al;
        if (rax != nullptr && (*(reinterpret_cast<uint8_t*>(rax) + 0x10) & 1) != 0) {
            al = 1;
        } else {
            al = 0;
        }
        self->unk00 = al;
        if (self->unk01 == 0) {
            self->unk01 = 1;
        }
    }
    return self;
}
}   // namespace ns_BSTCachedCalculation_lambda_1881dc9e_operator_call

// @f4 0x140a9e6d0  bscore/bstcachedcalculation.h:54
namespace ns_BSTCachedCalculation_lambda_1da150df_operator_call {
// _lambda_1da150df81d4fdeeaf99c21bc593b428_: computes the value (its type has no name in C++).
struct Calculation1da150df81d4fdeeaf99c21bc593b428 {
    void* owner;  // the captured object

    // _lambda_1da150df81d4fdeeaf99c21bc593b428_::operator()  // src: modding community (Buffout 4 PDB)
    bool HUDQuickContainerDataModel_lambda_1da150df_operator_call();
};

// BSTCachedCalculation<_lambda_1da150df81d4fdeeaf99c21bc593b428_>: a value computed on first use.
struct CachedCalculation1da150df81d4fdeeaf99c21bc593b428 {
    bool value;
    bool cached;
    Calculation1da150df81d4fdeeaf99c21bc593b428 calculation;

    // BSTCachedCalculation::operator()  // src: modding community (Buffout 4 PDB)
    bool& BSTCachedCalculation_lambda_1da150df_operator_call();
};

// Computes the value the first time and returns it.
bool& CachedCalculation1da150df81d4fdeeaf99c21bc593b428::BSTCachedCalculation_lambda_1da150df_operator_call()
{
    if (!cached) {
        value = calculation.HUDQuickContainerDataModel_lambda_1da150df_operator_call();
        if (!cached) {
            cached = true;
        }
    }
    return value;
}
}   // namespace ns_BSTCachedCalculation_lambda_1da150df_operator_call

// @f4 0x140a9e710  bscore/bstcachedcalculation.h:54
uint64_t InterfaceStrings_QSitWaitMenu();
uint64_t UI_GetMenuOpen_BSFixedString(uint64_t, uint64_t);

extern uint64_t BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;

uint64_t BSTCachedCalculation_lambda_1f69866f_operator_call(uint64_t self)
{
    const uint8_t value61 = *reinterpret_cast<const uint8_t*>(self + 0x1);
    if (!(value61 != 0)) {
        const uint64_t value201 = BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;
        const uint64_t callResult271 = InterfaceStrings_QSitWaitMenu();
        const uint64_t callResult381 = UI_GetMenuOpen_BSFixedString(value201, callResult271);
        const uint8_t value431 = *reinterpret_cast<const uint8_t*>(self + 0x1);
        *reinterpret_cast<uint8_t*>(self) = static_cast<uint8_t>(callResult381);
        if (!(value431 != 0)) {
            *reinterpret_cast<uint8_t*>(self + 0x1) = 1;
        }
    }
    return self;
}

// @f4 0x140a9e760  bscore/bstcachedcalculation.h:54
namespace ns_BSTCachedCalculation_lambda_2e7a72e8_operator_call {
class CachedByteKey;

uint8_t HUDQuickContainerDataModel_lambda_5a8bd09f_operator_call(CachedByteKey* key);  // the byte for the key

// src: reasoned name. A byte cached on first use from the record of the key at +8.
struct LookupCachedByteV {
    uint8_t value;       // 00
    bool present;        // 01
    char unk02[6];       // 02
    CachedByteKey* key;  // 08
};

// Stores the value into the cache, constructing it when it was empty (an optional-style assignment).
inline void AssignLookupCachedByteVV(LookupCachedByteV* cache, uint8_t value)
{
    if (cache->present) {
        cache->value = value;
    } else {
        cache->value = value;
        cache->present = true;
    }
}

// src: reasoned name (one instance of a lazy cache template). Looks the byte up the first time and returns the
// cache.
LookupCachedByteV* BSTCachedCalculation_lambda_2e7a72e8_operator_call(LookupCachedByteV* cache)
{
    if (!cache->present) {
        AssignLookupCachedByteVV(cache, HUDQuickContainerDataModel_lambda_5a8bd09f_operator_call(cache->key));
    }
    return cache;
}
}   // namespace ns_BSTCachedCalculation_lambda_2e7a72e8_operator_call

// @f4 0x140a9e7a0  bscore/bstcachedcalculation.h:54
namespace ns_BSTCachedCalculation_lambda_2f38d4d2_operator_call {
extern void** BSTCachedCalculation_lambda_170b21ea_operator_call(void* holder);
extern bool TESObjectREFR_IsFurniture(void* item);

struct LazyResult {
    bool value;
    bool computed;
    uint8_t reserved02[6];
    void* source;
};

LazyResult* BSTCachedCalculation_lambda_2f38d4d2_operator_call(LazyResult* self) {
    if (!self->computed) {
        bool result;
        if (*BSTCachedCalculation_lambda_170b21ea_operator_call(self->source) != nullptr && TESObjectREFR_IsFurniture(*BSTCachedCalculation_lambda_170b21ea_operator_call(self->source))) {
            result = true;
        } else {
            result = false;
        }
        self->value = result;
        if (!self->computed) {
            self->computed = true;
        }
    }
    return self;
}
}   // namespace ns_BSTCachedCalculation_lambda_2f38d4d2_operator_call

// @f4 0x140a9e800  bscore/bstcachedcalculation.h:54
namespace ns_BSTCachedCalculation_lambda_340334c4_operator_call {
// src: reasoned name. The object asked (virtual slot 192).
class Actor {
public:
    virtual void Unk00();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void Unk05();
    virtual void Unk06();
    virtual void InitializeData();
    virtual void ClearData();
    virtual void Load();
    virtual void LoadPartial();
    virtual void LoadEdit();
    virtual void CreateDuplicateForm();
    virtual void AddChange();
    virtual void RemoveChange();
    virtual void FindInFileFast();
    virtual void CheckSaveGame();
    virtual void SaveGame();
    virtual void LoadGame();
    virtual void InitLoadGame();
    virtual void FinishLoadGame();
    virtual void Revert();
    virtual void InitItemImpl();
    virtual void GetRevertFile();
    virtual void GetDescriptionOwnerFile();
    virtual void GetSavedFormType();
    virtual void GetFormDetailedString();
    virtual void GetKnown();
    virtual void GetRandomAnim();
    virtual void GetPlayable();
    virtual void IsHeadingMarker();
    virtual void IsHeadtrackMarker();
    virtual void GetDangerous();
    virtual void QHasCurrents();
    virtual void GetObstacle();
    virtual void QIsLODLandObject();
    virtual void GetOnLocalMap();
    virtual void GetMustUpdate();
    virtual void SetOnLocalMap();
    virtual void GetIgnoredBySandbox();
    virtual void SetDelete();
    virtual void SetAltered();
    virtual void SaveObjectBound();
    virtual void LoadObjectBound();
    virtual void SavePreviewTransform();
    virtual void LoadPreviewTransform();
    virtual void IsBoundObject();
    virtual void IsObject();
    virtual void IsMagicItem();
    virtual void IsWater();
    virtual void Unk32();
    virtual void Unk33();
    virtual void GetRefCount();
    virtual void GetTextForParsedSubTag();
    virtual void Copy();
    virtual void BelongsInGroup();
    virtual void CreateGroupData();
    virtual void GetFormEditorIDLength();
    virtual void GetFormEditorID();
    virtual void SetFormEditorID();
    virtual void IsParentForm();
    virtual void IsParentFormTree();
    virtual void IsFormTypeChild();
    virtual void LoopingActivate();
    virtual void Activate();
    virtual void SetFormID();
    virtual void GetObjectTypeName();
    virtual void QAvailableInGame();
    virtual void GetObjectTemplate();
    virtual void GetPreviewTransform();
    virtual void GetSoundTagComponent();
    virtual void GetFilledSlots();
    virtual void GetFilledSlotsImpl();
    virtual void GetDesirability();
    virtual void Predestroy();
    virtual void PreModelLoaderQueueing();
    virtual void Unk4C();
    virtual void Unk4D();
    virtual void IsTalking();
    virtual void ForceEditorLocation();
    virtual void Update3DPosition();
    virtual void UpdateSoundCallBack();
    virtual void SetDialoguewithPlayer();
    virtual void AddDynamicIdleCRC();
    virtual void GetPreviousDynamicIdleCRCS();
    virtual void GetFullLODRef();
    virtual void SetFullLODRef();
    virtual void GetSequencer();
    virtual void QCanUpdateSync();
    virtual void GetAllowPromoteToPersistent();
    virtual void DoesFloat();
    virtual void CheckForCurrentAliasPackage();
    virtual void GetCurrentScene();
    virtual void SetCurrentScene();
    virtual void UpdateInDialogue();
    virtual void GetExclusiveBranch();
    virtual void SetExclusiveBranch();
    virtual void StopCurrentDialogue();
    virtual void FadeCurrentDialogue();
    virtual void PauseCurrentDialogue();
    virtual void ResumeCurrentDialogue();
    virtual void SetActorCause();
    virtual void GetActorCause();
    virtual void GetActorWidthOrRefDiameter();
    virtual void GetActorHeightOrRefBound();
    virtual void GetStartingAngle();
    virtual void GetStartingLocation();
    virtual void SetStartingPosition();
    virtual void UpdateRefLight();
    virtual void RemoveItem();
    virtual void AddWornOutfitImpl();
    virtual void AddWornItem();
    virtual void Unk70();
    virtual void Unk71();
    virtual void SetEquipStateLocked();
    virtual void SendContainerChangedEvent();
    virtual void UnequipArmorFromSlot();
    virtual void RemoveAllObjectsWorn();
    virtual void PostRemoveWornObject();
    virtual void Set3DUpdateFlag();
    virtual void ClearAll3DUpdateFlags();
    virtual void AdjustItemWeight();
    virtual void AddObjecttoContainer();
    virtual void GetLookingAtLocation();
    virtual void GetMagicCaster();
    virtual void GetMagicTarget();
    virtual void IsChild();
    virtual void GetTemplateActorBase();
    virtual void SetTemplateActorBase();
    virtual void GetFaceNodeSkinned();
    virtual void GetFaceNode();
    virtual void ClampToGround();
    virtual void DetachHavok();
    virtual void InitHavok();
    virtual void Load3D();
    virtual void Release3DRelatedData();
    virtual void Set3D();
    virtual void ShouldBackgroundClone();
    virtual void IsReadyForAttach();
    virtual void Unk8B();
    virtual void Unk8C();
    virtual void GetFullyLoaded3D();
    virtual void Is3rdPersonVisible();
    virtual void PopulateGraphProjectsToLoad();
    virtual void GetTESModel();
    virtual void GetVisualsRace();
    virtual void GetPhysicsTransform();
    virtual void GetBoundMin();
    virtual void GetBoundMax();
    virtual void GetBehaviorRootNameOverrides();
    virtual void GetBehaviorRootNameReplacement();
    virtual void GetBehaviorRootData();
    virtual void OnHeadInitialized();
    virtual void InitNonNPCAnimation();
    virtual void CheckAndFixSkinAndBoneOrder();
    virtual void ModifyAnimationUpdateData();
    virtual void ShouldSaveAnimationOnUnloading();
    virtual void ShouldSaveAnimationOnSaving();
    virtual void ShouldPerformRevert();
    virtual void UpdateAnimation();
    virtual void CollectPickNodes();
    virtual void UnkA1();
    virtual void UnkA2();
    virtual void GetCurrentBiped();
    virtual void SetBiped();
    virtual void AttachWeapon();
    virtual void RemoveWeapon();
    virtual void CreateInventoryList();
    virtual void DestroyInventoryList();
    virtual void SetRunsInLow();
    virtual void SetObjectReference();
    virtual void MoveHavok();
    virtual void GetLinearVelocity();
    virtual void ApplyMovementDelta();
    virtual void SetActionComplete();
    virtual void SetMovementComplete();
    virtual void Disable();
    virtual void ResetInventory();
    virtual void GetCurrent3D();
    virtual void UnkB3();
    virtual void UnkB4();
    virtual void UnkB5();
    virtual void UnkB6();
    virtual void OnAddCellPerformQueueReference();
    virtual void DoMoveToHigh();
    virtual void TryMoveToMiddleLow();
    virtual void TryChangeSkyCellActorsProcessLevel();
    virtual void SetDisplayGeometry();
    virtual void TryUpdateActorLastSeenTime();
    virtual void SaveGameTest();
    virtual void GetSaveParentCell();
    virtual void SetParentCell();
    virtual bool GetFlag(bool option);  // C0 (reasoned name)
};

// src: reasoned name. A bool computed on first use.
struct LazyFlagSrc {
    bool value;    // 00
    bool present;  // 01
    char unk02[6];
    Actor** source;  // 08
};

// Stores the value into the cache, constructing it when it was empty (an optional-style assignment).
inline void AssignCached(LazyFlagSrc* cache, bool value)
{
    if (cache->present) {
        cache->value = value;
    } else {
        cache->value = value;
        cache->present = true;
    }
}

// src: reasoned name (one instance of a lazy cache template). Asks the source (with the option set) the first time
// and returns the cache.
LazyFlagSrc* BSTCachedCalculation_lambda_340334c4_operator_call(LazyFlagSrc* cache)
{
    if (!cache->present) {
        AssignCached(cache, (*cache->source)->GetFlag(true));
    }
    return cache;
}
}   // namespace ns_BSTCachedCalculation_lambda_340334c4_operator_call

// @f4 0x140a9e840  bscore/bstcachedcalculation.h:54
namespace ns_BSTCachedCalculation_lambda_37a85bee_operator_call {
// The source the byte is computed from.  src: reasoned name
struct Source {
    char unknown000[1];
};

// A lazily computed byte: value, a ready flag, then the source at +0x08.  src: reasoned name
struct CachedByte {
    uint8_t value;
    bool ready;
    char unknown002[6];
    Source source;

    CachedByte* BSTCachedCalculation_lambda_37a85bee_operator_call();
};

uint8_t HUDQuickContainerDataModel_lambda_37a85bee_operator_call(Source* source);

// Computes the value the first time only.
CachedByte* CachedByte::BSTCachedCalculation_lambda_37a85bee_operator_call()
{
    if (!ready) {
        value = HUDQuickContainerDataModel_lambda_37a85bee_operator_call(&source);
        if (!ready)
            ready = true;
    }
    return this;
}
}   // namespace ns_BSTCachedCalculation_lambda_37a85bee_operator_call

// @f4 0x140a9e8b0  bscore/bstcachedcalculation.h:54
namespace ns_BSTCachedCalculation_lambda_511d3e05_operator_call {
struct Object;
struct Object2;
struct Object3;
struct NiRefObject;
struct Object5;

struct Object
{
    Object3* m0;
    unsigned char m8;
    uint8_t pad9[0x7];
    void* m10;
};

struct Object2
{
    uint8_t pad0[0x20];
    unsigned char m20;
    uint8_t pad21[0x7];
    int m28;
};

struct Object3
{
    uint8_t pad0[0x20];
    unsigned char m20;
};

struct NiRefObject
{
    virtual void vf0();
    virtual void* DeleteThis();
    int m_uiRefCount;
};

struct Object5
{
    virtual void vf0();
    virtual void* DeleteThis();
    int m_uiRefCount;
};

void BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(void*, void*);

Object* BSTCachedCalculation_lambda_511d3e05_operator_call(Object* apArg1)
{
    Object2* tmp;
    void* value;
    void* result;
    Object3* value4;
    void* value3;
    NiRefObject* sub;
    long result2;
    void* result3;
    Object5* sub2;
    if (apArg1->m8 == 0)
    {
        value = apArg1->m10;
        tmp = 0;
        BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(value, &tmp);
        result = (void*)0;
        if (apArg1->m8 != 0)
        {
            if (apArg1->m0 == (void*)tmp)
            {
                goto L_94;
            }
            value4 = apArg1->m0;
            if (tmp != 0)
            {
                value3 = apArg1->m0;
                _InterlockedIncrement((long*)&tmp->m28);
                value4 = (Object3*)value3;
            }
            apArg1->m0 = (Object3*)tmp;
            if (value4 == 0)
            {
                goto L_94;
            }
            sub = (NiRefObject*)&value4->m20;
            result2 = _InterlockedExchangeAdd((long*)&sub->m_uiRefCount, -1);
            if (((result2 - 1) & 0x3ff) == 0)
            {
                result3 = sub->DeleteThis();
            }
        }
        else
        {
            apArg1->m0 = (Object3*)tmp;
            if (tmp != 0)
            {
                _InterlockedIncrement((long*)&tmp->m28);
            }
            apArg1->m0 = (Object3*)tmp;
            apArg1->m8 = 1;
        }
L_94:
        if (tmp != 0)
        {
            sub2 = (Object5*)&tmp->m20;
            if (((_InterlockedExchangeAdd((long*)&sub2->m_uiRefCount, -1) - 1) & 0x3ff) == 0)
            {
                sub2->DeleteThis();
            }
        }
    }
    return apArg1;
}
}   // namespace ns_BSTCachedCalculation_lambda_511d3e05_operator_call

// @f4 0x140a9e980  bscore/bstcachedcalculation.h:54
namespace ns_BSTCachedCalculation_lambda_52a60ba7_operator_call {
class CachedByteKey;

uint8_t HUDQuickContainerDataModel_lambda_db78e9c7_operator_call(CachedByteKey* key);  // the byte for the key

// src: reasoned name. A byte cached on first use from the record of the key at +8.
struct LookupCachedByteV {
    uint8_t value;       // 00
    bool present;        // 01
    char unk02[6];       // 02
    CachedByteKey* key;  // 08
};

// Stores the value into the cache, constructing it when it was empty (an optional-style assignment).
inline void AssignLookupCachedByteVV(LookupCachedByteV* cache, uint8_t value)
{
    if (cache->present) {
        cache->value = value;
    } else {
        cache->value = value;
        cache->present = true;
    }
}

// src: reasoned name (one instance of a lazy cache template). Looks the byte up the first time and returns the
// cache.
LookupCachedByteV* BSTCachedCalculation_lambda_52a60ba7_operator_call(LookupCachedByteV* cache)
{
    if (!cache->present) {
        AssignLookupCachedByteVV(cache, HUDQuickContainerDataModel_lambda_db78e9c7_operator_call(cache->key));
    }
    return cache;
}
}   // namespace ns_BSTCachedCalculation_lambda_52a60ba7_operator_call

// @f4 0x140a9e9c0  bscore/bstcachedcalculation.h:54
namespace ns_BSTCachedCalculation_lambda_54702566_operator_call {
// addr: 0x140a9e9c0
// src: reasoned from PC_PDB_2019 0x140a9e9c0
// BSTCachedCalculation<<lambda_547025661f76f7e43c054b6dfb7c0651> >::operator()

extern "C" bool HUDQuickContainerDataModel_lambda_e3098e7f_operator_call(void* self);

struct NestedCalc {
    bool value;
    bool calculated;
    char pad[6];
    char lambda;
};

struct OwnerData {
    char pad[0x280];
    bool flag;
};

struct CachedCalc {
    bool value;
    bool calculated;
    char pad[6];
    OwnerData* owner;
    NestedCalc* nested;
};

bool& BSTCachedCalculation_lambda_54702566_operator_call(CachedCalc* self) {
    if (!self->calculated) {
        // inlined nested cached calculation: compute once, then read its value
        NestedCalc* n;
        bool result = self->owner->flag
            || (n = self->nested,
                n->calculated
                    || (n->value = HUDQuickContainerDataModel_lambda_e3098e7f_operator_call(&n->lambda),
                        n->calculated || (n->calculated = true)),
                n->value);
        self->value = result;
        if (!self->calculated)
            self->calculated = true;
    }
    return self->value;
}
}   // namespace ns_BSTCachedCalculation_lambda_54702566_operator_call

// @f4 0x140a9ea30  bscore/bstcachedcalculation.h:54
namespace ns_BSTCachedCalculation_lambda_5a6b4f60_operator_call {
// BSTCachedCalculation_lambda_5a6b4f60_operator_call: BSTCachedCalculation<lambda>::operator() (PDB 1.10.155)

struct ActivationSource {};
struct RefrResult {
    TESObjectREFR* refr;
};
RefrResult* BSTCachedCalculation_lambda_511d3e05_operator_call(ActivationSource* source);

struct InnerSource {};
struct InnerCached {
    bool value;
    bool cached;
    char reserved[6];
    InnerSource source;
};
bool HUDQuickContainerDataModel_lambda_d6589927_operator_call(InnerSource* source);

struct OuterCached {
    bool value;
    bool cached;
    char reserved[6];
    ActivationSource* source;
    InnerCached* inner;
};

OuterCached* BSTCachedCalculation_lambda_5a6b4f60_operator_call(OuterCached* self) {
    if (self->cached)
        goto done;

    bool result;
    if (BSTCachedCalculation_lambda_511d3e05_operator_call(self->source)->refr->IsActivationBlocked()) {
        InnerCached* inner = self->inner;
        if (!inner->cached) {
            inner->value = HUDQuickContainerDataModel_lambda_d6589927_operator_call(&inner->source);
            if (!inner->cached)
                inner->cached = true;
        }
        if (inner->value != 0)
            goto set_false;
        result = true;
    } else {
    set_false:
        result = false;
    }

    self->value = result;
    if (!self->cached)
        self->cached = true;

done:
    return self;
}
}   // namespace ns_BSTCachedCalculation_lambda_5a6b4f60_operator_call

// @f4 0x140a9eab0  bscore/bstcachedcalculation.h:54
namespace ns_BSTCachedCalculation_lambda_5a79f59d_operator_call {
// The source the byte is computed from.  src: reasoned name
struct Source {
    char unknown000[1];
};

// A lazily computed byte: value, a ready flag, then the source at +0x08.  src: reasoned name
struct CachedByte {
    uint8_t value;
    bool ready;
    char unknown002[6];
    Source source;

    CachedByte* BSTCachedCalculation_lambda_5a79f59d_operator_call();
};

uint8_t HUDQuickContainerDataModel_lambda_5a79f59d_operator_call(Source* source);

// Computes the value the first time only.
CachedByte* CachedByte::BSTCachedCalculation_lambda_5a79f59d_operator_call()
{
    if (!ready) {
        value = HUDQuickContainerDataModel_lambda_5a79f59d_operator_call(&source);
        if (!ready)
            ready = true;
    }
    return this;
}
}   // namespace ns_BSTCachedCalculation_lambda_5a79f59d_operator_call

// @f4 0x140a9eaf0  bscore/bstcachedcalculation.h:54
namespace ns_BSTCachedCalculation_lambda_5a817d1a_operator_call {
extern "C" void* BSTCachedCalculation_lambda_511d3e05_operator_call(void* self);
extern "C" void* TESObjectREFR_HasContainer(void* self);

struct BSTCachedCalculation_lambda_5a817d1a_operator_call_Struct {
    uint8_t unk00;
    uint8_t unk01;
    uint32_t unk_field_1;
    uint64_t unk08;
};

extern "C" BSTCachedCalculation_lambda_5a817d1a_operator_call_Struct* BSTCachedCalculation_lambda_5a817d1a_operator_call(BSTCachedCalculation_lambda_5a817d1a_operator_call_Struct* self)
{
    if (self->unk01 == 0) {
        void* p = BSTCachedCalculation_lambda_511d3e05_operator_call(reinterpret_cast<void*>(self->unk08));
        void* r = TESObjectREFR_HasContainer(*reinterpret_cast<void**>(p));
        self->unk00 = (r != nullptr) ? 1 : 0;
        if (self->unk01 == 0) {
            self->unk01 = 1;
        }
    }
    return self;
}
}   // namespace ns_BSTCachedCalculation_lambda_5a817d1a_operator_call

// @f4 0x140a9eb40  bscore/bstcachedcalculation.h:54
namespace ns_BSTCachedCalculation_lambda_69cb218b_operator_call {
class CachedByteKey;

uint8_t HUDQuickContainerDataModel_lambda_8f1d8f8f_operator_call(CachedByteKey* key);  // the byte for the key

// src: reasoned name. A byte cached on first use from the record of the key at +8.
struct LookupCachedByteV {
    uint8_t value;       // 00
    bool present;        // 01
    char unk02[6];       // 02
    CachedByteKey* key;  // 08
};

// Stores the value into the cache, constructing it when it was empty (an optional-style assignment).
inline void AssignLookupCachedByteVV(LookupCachedByteV* cache, uint8_t value)
{
    if (cache->present) {
        cache->value = value;
    } else {
        cache->value = value;
        cache->present = true;
    }
}

// src: reasoned name (one instance of a lazy cache template). Looks the byte up the first time and returns the
// cache.
LookupCachedByteV* BSTCachedCalculation_lambda_69cb218b_operator_call(LookupCachedByteV* cache)
{
    if (!cache->present) {
        AssignLookupCachedByteVV(cache, HUDQuickContainerDataModel_lambda_8f1d8f8f_operator_call(cache->key));
    }
    return cache;
}
}   // namespace ns_BSTCachedCalculation_lambda_69cb218b_operator_call

// @f4 0x140a9eb80  bscore/bstcachedcalculation.h:54
namespace ns_BSTCachedCalculation_lambda_741ff5bc_operator_call {
extern "C" void* BSTSingletonSDMBase_pinstanceS_UIMessageQueue;
extern "C" uint8_t UIMessageQueue_HasMessage_BSTArray(void* self, void* ptr, uint32_t flag);

struct Cls {
    uint8_t unk00;
    uint8_t unk01;
    uint8_t unk02[6];
    void* unk08;
};

extern "C" Cls* BSTCachedCalculation_lambda_741ff5bc_operator_call(Cls* self)
{
    if (self->unk01 == 0) {
        void* p = static_cast<uint8_t*>(self->unk08) + 0x250;
        self->unk00 = UIMessageQueue_HasMessage_BSTArray(BSTSingletonSDMBase_pinstanceS_UIMessageQueue, p, UIMT_SHOW);
        if (self->unk01 == 0) {
            self->unk01 = 1;
        }
    }
    return self;
}
}   // namespace ns_BSTCachedCalculation_lambda_741ff5bc_operator_call

// @f4 0x140a9ebf0  bscore/bstcachedcalculation.h:54
namespace ns_BSTCachedCalculation_lambda_7c8da3a7_operator_call {
// The source the byte is computed from.  src: reasoned name
struct Source {
    char unknown000[1];
};

// A lazily computed byte: value, a ready flag, then the source at +0x08.  src: reasoned name
struct CachedByte {
    uint8_t value;
    bool ready;
    char unknown002[6];
    Source source;

    CachedByte* BSTCachedCalculation_lambda_7c8da3a7_operator_call();
};

uint8_t HUDQuickContainerDataModel_lambda_7c8da3a7_operator_call(Source* source);

// Computes the value the first time only.
CachedByte* CachedByte::BSTCachedCalculation_lambda_7c8da3a7_operator_call()
{
    if (!ready) {
        value = HUDQuickContainerDataModel_lambda_7c8da3a7_operator_call(&source);
        if (!ready)
            ready = true;
    }
    return this;
}
}   // namespace ns_BSTCachedCalculation_lambda_7c8da3a7_operator_call

// @f4 0x140a9ec30  bscore/bstcachedcalculation.h:54
namespace ns_BSTCachedCalculation_lambda_7fcb73db_operator_call {
// src: reasoned name. The key a cached value is computed from (held in place at +8 of the cache).
struct CacheKey {
    void* data;
};

uint32_t HUDQuickContainerDataModel_lambda_7fcb73db_operator_call(CacheKey* key);  // computes the value for the key

// src: reasoned name. A cached value computed on first use from the key at +8.
struct CachedWord {
    uint32_t value;  // 00
    bool present;    // 04
    char unk05[3];
    CacheKey key;  // 08
};

// Stores the value into the cache, constructing it when it was empty (an optional-style assignment).
inline void AssignCached(CachedWord* cache, uint32_t value)
{
    if (cache->present) {
        cache->value = value;
    } else {
        cache->value = value;
        cache->present = true;
    }
}

// src: reasoned name (one instance of a lazy cache template). Computes the value the first time and returns the
// cache.
CachedWord* BSTCachedCalculation_lambda_7fcb73db_operator_call(CachedWord* cache)
{
    if (!cache->present) {
        AssignCached(cache, HUDQuickContainerDataModel_lambda_7fcb73db_operator_call(&cache->key));
    }
    return cache;
}
}   // namespace ns_BSTCachedCalculation_lambda_7fcb73db_operator_call

// @f4 0x140a9ec70  bscore/bstcachedcalculation.h:54
namespace ns_BSTCachedCalculation_lambda_85629900_operator_call {
// The source the byte is computed from.  src: reasoned name
struct Source {
    char unknown000[1];
};

// A lazily computed byte: value, a ready flag, then the source at +0x08.  src: reasoned name
struct CachedByte {
    uint8_t value;
    bool ready;
    char unknown002[6];
    Source source;

    CachedByte* BSTCachedCalculation_lambda_85629900_operator_call();
};

uint8_t HUDQuickContainerDataModel_lambda_85629900_operator_call(Source* source);

// Computes the value the first time only.
CachedByte* CachedByte::BSTCachedCalculation_lambda_85629900_operator_call()
{
    if (!ready) {
        value = HUDQuickContainerDataModel_lambda_85629900_operator_call(&source);
        if (!ready)
            ready = true;
    }
    return this;
}
}   // namespace ns_BSTCachedCalculation_lambda_85629900_operator_call

// @f4 0x140a9ecb0  bscore/bstcachedcalculation.h:54
namespace ns_BSTCachedCalculation_lambda_88e080b2_operator_call {
class LazySource;
void* const* BSTCachedCalculation_lambda_511d3e05_operator_call(LazySource* source);  // the slot for the source
bool TESObjectREFR_IsFurniture(void* object);  // the test

// src: reasoned name. A value computed on first use, and whether it has been.
struct LazyFlag_1_b_src {
    bool value;  // 00
    bool present;  // 1
    char unk2[0x6];
    LazySource* source;  // 08
};

// Stores the value into the cache, constructing it when it was empty (an optional-style assignment).
inline void AssignCached(LazyFlag_1_b_src* cache, bool value)
{
    if (cache->present) {
        cache->value = value;
    } else {
        cache->value = value;
        cache->present = true;
    }
}

// src: reasoned name (one instance of a lazy cache template). Computes the value the first time and returns the
// cache.
LazyFlag_1_b_src* BSTCachedCalculation_lambda_88e080b2_operator_call(LazyFlag_1_b_src* cache)
{
    if (!cache->present) {
        AssignCached(cache, TESObjectREFR_IsFurniture(*BSTCachedCalculation_lambda_511d3e05_operator_call(cache->source)));
    }
    return cache;
}
}   // namespace ns_BSTCachedCalculation_lambda_88e080b2_operator_call

// @f4 0x140a9ecf0  bscore/bstcachedcalculation.h:54
namespace ns_BSTCachedCalculation_lambda_8bbd63e6_operator_call {
// The source the byte is computed from.  src: reasoned name
struct Source {
    char unknown000[1];
};

// A lazily computed byte: value, a ready flag, then the source at +0x08.  src: reasoned name
struct CachedByte {
    uint8_t value;
    bool ready;
    char unknown002[6];
    Source source;

    CachedByte* BSTCachedCalculation_lambda_8bbd63e6_operator_call();
};

uint8_t HUDQuickContainerDataModel_lambda_8bbd63e6_operator_call(Source* source);

// Computes the value the first time only.
CachedByte* CachedByte::BSTCachedCalculation_lambda_8bbd63e6_operator_call()
{
    if (!ready) {
        value = HUDQuickContainerDataModel_lambda_8bbd63e6_operator_call(&source);
        if (!ready)
            ready = true;
    }
    return this;
}
}   // namespace ns_BSTCachedCalculation_lambda_8bbd63e6_operator_call

// @f4 0x140a9ed30  bscore/bstcachedcalculation.h:54
namespace ns_BSTCachedCalculation_lambda_92bc267e_operator_call {
// The source the byte is computed from.  src: reasoned name
struct Source {
    char unknown000[1];
};

// A lazily computed byte: value, a ready flag, then the source at +0x08.  src: reasoned name
struct CachedByte {
    uint8_t value;
    bool ready;
    char unknown002[6];
    Source source;

    CachedByte* BSTCachedCalculation_lambda_92bc267e_operator_call();
};

uint8_t HUDQuickContainerDataModel_lambda_92bc267e_operator_call(Source* source);

// Computes the value the first time only.
CachedByte* CachedByte::BSTCachedCalculation_lambda_92bc267e_operator_call()
{
    if (!ready) {
        value = HUDQuickContainerDataModel_lambda_92bc267e_operator_call(&source);
        if (!ready)
            ready = true;
    }
    return this;
}
}   // namespace ns_BSTCachedCalculation_lambda_92bc267e_operator_call

// @f4 0x140a9ed70  bscore/bstcachedcalculation.h:54
namespace ns_BSTCachedCalculation_lambda_9477ea5c_operator_call {
class CacheSource;
class CachedObject;

// src: reasoned name. A pointer cached from a two-step lookup on the source held at +0x10.
struct CachedLookup {
    CachedObject* value;  // 00
    bool present;         // 08
    char unk09[7];        // 09
    CacheSource* source;  // 10
};

CachedObject** BSTCachedCalculation_lambda_170b21ea_operator_call(CacheSource* source);  // finds the slot for the source
CachedObject* TESObjectREFR_GetDisplayFullName(CachedObject* object);   // resolves what the slot holds

// Stores the value into the cache, constructing it when it was empty (an optional-style assignment).
inline void AssignCached(CachedLookup* cache, CachedObject* const& value)
{
    if (cache->present) {
        cache->value = value;
    } else {
        cache->value = value;
        cache->present = true;
    }
}

// src: reasoned name (one instance of a lazy cache template). Looks the value up the first time and returns the
// cache.
CachedLookup* BSTCachedCalculation_lambda_9477ea5c_operator_call(CachedLookup* cache)
{
    if (!cache->present) {
        AssignCached(cache, TESObjectREFR_GetDisplayFullName(*BSTCachedCalculation_lambda_170b21ea_operator_call(cache->source)));
    }
    return cache;
}
}   // namespace ns_BSTCachedCalculation_lambda_9477ea5c_operator_call

// @f4 0x140a9edb0  bscore/bstcachedcalculation.h:54
namespace ns_BSTCachedCalculation_lambda_95a50307_operator_call {
extern "C" void* BSTCachedCalculation_lambda_511d3e05_operator_call(void* self);
extern "C" uint8_t ExtraDataList_IsActivateParentOnly(void* self);

struct BSTCachedCalculation_lambda_95a50307_operator_call_Struct
{
    uint8_t unk00;
    uint8_t unk01;
    uint64_t unk08;
};

extern "C" BSTCachedCalculation_lambda_95a50307_operator_call_Struct* BSTCachedCalculation_lambda_95a50307_operator_call(BSTCachedCalculation_lambda_95a50307_operator_call_Struct* self)
{
    if (self->unk01 == 0)
    {
        void* p = BSTCachedCalculation_lambda_511d3e05_operator_call(reinterpret_cast<void*>(self->unk08));
        void* q = *reinterpret_cast<void**>(p);
        void* r = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(q) + 0x100);
        uint8_t result = ExtraDataList_IsActivateParentOnly(r);
        self->unk00 = result;
        if (self->unk01 == 0)
        {
            self->unk01 = 1;
        }
    }
    return self;
}
}   // namespace ns_BSTCachedCalculation_lambda_95a50307_operator_call

// @f4 0x140a9ee00  bscore/bstcachedcalculation.h:54
namespace ns_BSTCachedCalculation_lambda_9be08046_operator_call {
// addr: 0x140a9ee00
// src: reasoned, PC_PDB_2019 0x140a9ee00
// BSTCachedCalculation<lambda>::operator() from HUDQuickContainerDataModel.

struct Container;
Container** BSTCachedCalculation_lambda_170b21ea_operator_call(void* a_source);

struct ContainerScanFunctor
{
    ContainerScanFunctor(Container* a_container, bool& a_result) : container(a_container), result(&a_result) {}
    Container* container;
    bool* result;
};

struct ItemList
{
    void ExtraDataList_ForEachDroppedItem_lambda_bba0e22e(const ContainerScanFunctor& a_functor);
};

struct Container
{
    char pad[0x100];
    ItemList* list;   // 100
};

struct CachedQuickContainerCalc
{
    bool value;     // 00
    bool cached;    // 01
    char pad02[0xE];
    void* source;   // 10

    // operator()
    bool& BSTCachedCalculation_lambda_9be08046_operator_call();
};

inline bool HasQuickItems(Container* a_container)
{
    bool found = false;
    a_container->list->ExtraDataList_ForEachDroppedItem_lambda_bba0e22e(ContainerScanFunctor(a_container, found));
    return found;
}

bool& CachedQuickContainerCalc::BSTCachedCalculation_lambda_9be08046_operator_call()
{
    if (!cached) {
        value = HasQuickItems(*BSTCachedCalculation_lambda_170b21ea_operator_call(source));
        if (!cached) {
            cached = true;
        }
    }
    return value;
}
}   // namespace ns_BSTCachedCalculation_lambda_9be08046_operator_call

// @f4 0x140a9ee70  bscore/bstcachedcalculation.h:54
namespace ns_BSTCachedCalculation_lambda_9dd40702_operator_call {
extern "C" void* BSTCachedCalculation_lambda_170b21ea_operator_call(void* self);
extern "C" int HUDQuickContainerDataModel_CalculateMode(void* self, void* key);

extern "C" void* BSTCachedCalculation_lambda_9dd40702_operator_call(void* self)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self);
    if (p[4] == 0) {
        void* result = BSTCachedCalculation_lambda_170b21ea_operator_call(*reinterpret_cast<void**>(p + 0x10));
        int value = HUDQuickContainerDataModel_CalculateMode(*reinterpret_cast<void**>(p + 8), *reinterpret_cast<void**>(result));
        *reinterpret_cast<int*>(p) = value;
        if (p[4] == 0) {
            p[4] = 1;
        }
    }
    return self;
}
}   // namespace ns_BSTCachedCalculation_lambda_9dd40702_operator_call

// @f4 0x140a9eec0  bscore/bstcachedcalculation.h:54
namespace ns_BSTCachedCalculation_lambda_a98a829f_operator_call {
extern "C" uint32_t HUDQuickContainerDataModel_lambda_4b60d288_operator_call(void* self, uint32_t* out);

struct Cls {
    uint32_t unk00;
    uint8_t unk04;
    uint8_t unk05;
    uint16_t unk06;
    void* unk08;
};

extern "C" Cls* BSTCachedCalculation_lambda_a98a829f_operator_call(Cls* self)
{
    if (self->unk04 == 0) {
        uint32_t val;
        HUDQuickContainerDataModel_lambda_4b60d288_operator_call(self->unk08, &val);
        uint32_t v = val;
        std::atomic_signal_fence(std::memory_order_seq_cst);
        bool flag = (self->unk04 == 0);
        self->unk00 = v;
        if (flag) {
            self->unk04 = 1;
        }
    }
    return self;
}
}   // namespace ns_BSTCachedCalculation_lambda_a98a829f_operator_call

// @f4 0x140a9ef30  bscore/bstcachedcalculation.h:54
namespace ns_BSTCachedCalculation_lambda_af2669b5_operator_call {
// The source the byte is computed from.  src: reasoned name
struct Source {
    char unknown000[1];
};

// A lazily computed byte: value, a ready flag, then the source at +0x08.  src: reasoned name
struct CachedByte {
    uint8_t value;
    bool ready;
    char unknown002[6];
    Source source;

    CachedByte* BSTCachedCalculation_lambda_af2669b5_operator_call();
};

uint8_t HUDQuickContainerDataModel_lambda_af2669b5_operator_call(Source* source);

// Computes the value the first time only.
CachedByte* CachedByte::BSTCachedCalculation_lambda_af2669b5_operator_call()
{
    if (!ready) {
        value = HUDQuickContainerDataModel_lambda_af2669b5_operator_call(&source);
        if (!ready)
            ready = true;
    }
    return this;
}
}   // namespace ns_BSTCachedCalculation_lambda_af2669b5_operator_call

// @f4 0x140a9ef70  bscore/bstcachedcalculation.h:54
namespace ns_BSTCachedCalculation_lambda_b0e581fc_operator_call {
// The source the byte is computed from.  src: reasoned name
struct Source {
    char unknown000[1];
};

// A lazily computed byte: value, a ready flag, then the source at +0x08.  src: reasoned name
struct CachedByte {
    uint8_t value;
    bool ready;
    char unknown002[6];
    Source source;

    CachedByte* BSTCachedCalculation_lambda_b0e581fc_operator_call();
};

uint8_t HUDQuickContainerDataModel_lambda_b0e581fc_operator_call(Source* source);

// Computes the value the first time only.
CachedByte* CachedByte::BSTCachedCalculation_lambda_b0e581fc_operator_call()
{
    if (!ready) {
        value = HUDQuickContainerDataModel_lambda_b0e581fc_operator_call(&source);
        if (!ready)
            ready = true;
    }
    return this;
}
}   // namespace ns_BSTCachedCalculation_lambda_b0e581fc_operator_call

// @f4 0x140a9efb0  bscore/bstcachedcalculation.h:54
namespace ns_BSTCachedCalculation_lambda_b11b1b1d_operator_call {
struct FixedName
{
    const char* data;

    const char* c_str() const { return data ? data : ""; }
};

struct NameSource;

const FixedName& BSTCachedCalculation_lambda_02b2de47_operator_call(NameSource* source);

// Value plus an engaged flag: assignment overwrites an engaged value, otherwise constructs it and sets the flag.
template <class T>
struct Optional
{
    T value;
    bool engaged;

    Optional& operator=(const T& other)
    {
        if (engaged)
            value = other;
        else
        {
            value = other;
            engaged = true;
        }
        return *this;
    }
};

// Name fetched from its source on first use and kept.
struct CachedName
{
    Optional<const char*> name;
    NameSource* source;

    CachedName* BSTCachedCalculation_lambda_b11b1b1d_operator_call();
};

CachedName* CachedName::BSTCachedCalculation_lambda_b11b1b1d_operator_call()
{
    if (!name.engaged)
        name = BSTCachedCalculation_lambda_02b2de47_operator_call(source).c_str();
    return this;
}
}   // namespace ns_BSTCachedCalculation_lambda_b11b1b1d_operator_call

// @f4 0x140a9f000  bscore/bstcachedcalculation.h:54
namespace ns_BSTCachedCalculation_lambda_b56a7b69_operator_call {
// src: reasoned name. The record the lookup returns; its byte at +0xb2 is cached.
struct CachedByteSourceRecordb2 {
    char unk00[0xb2];
    uint8_t value;   // b2
};

class CachedByteKey;

CachedByteSourceRecordb2* BSTCachedCalculation_lambda_b5a70c2f_operator_call(CachedByteKey* key);  // the record for the key

// src: reasoned name. A byte cached on first use from the record of the key at +8.
struct LookupCachedByte {
    uint8_t value;       // 00
    bool present;        // 01
    char unk02[6];       // 02
    CachedByteKey* key;  // 08
};

// Stores the value into the cache, constructing it when it was empty (an optional-style assignment).
inline void AssignLookupCachedByte(LookupCachedByte* cache, uint8_t value)
{
    if (cache->present) {
        cache->value = value;
    } else {
        cache->value = value;
        cache->present = true;
    }
}

// src: reasoned name (one instance of a lazy cache template). Looks the byte up the first time and returns the
// cache.
LookupCachedByte* BSTCachedCalculation_lambda_b56a7b69_operator_call(LookupCachedByte* cache)
{
    if (!cache->present) {
        AssignLookupCachedByte(cache, BSTCachedCalculation_lambda_b5a70c2f_operator_call(cache->key)->value);
    }
    return cache;
}
}   // namespace ns_BSTCachedCalculation_lambda_b56a7b69_operator_call

// @f4 0x140a9f040  bscore/bstcachedcalculation.h:54
namespace ns_BSTCachedCalculation_lambda_b5a70c2f_operator_call {
extern "C" void QuickContainerStateData_ctor(void* self, const void* other);
extern "C" void QuickContainerStateData_operator_assign(void* self, const void* other);
extern "C" void BSFixedStringCS_dtor(void* self);
extern "C" void BSFixedString_dtor(void* self);
extern "C" void BSTArray_InventoryItemDisplayData_BSTSmallArrayHeapAllocator_120_dtor(void* self);

struct Cls {
    uint8_t unk00[0xb8];
    uint8_t unk_b8;
    uint8_t unk_b9[7];
    void* unk_c0;
};

extern "C" void* BSTCachedCalculation_lambda_b5a70c2f_operator_call(Cls* self)
{
    if (self->unk_b8 == 0) {
        uint8_t buf[0xc0];
        QuickContainerStateData_ctor(buf, reinterpret_cast<uint8_t*>(self->unk_c0) + 0x48);
        if (self->unk_b8 != 0) {
            QuickContainerStateData_operator_assign(self, buf);
        } else {
            QuickContainerStateData_ctor(self, buf);
            self->unk_b8 = 1;
        }
        BSFixedStringCS_dtor(buf + 0xa0);
        BSFixedString_dtor(buf + 0x98);
        BSFixedStringCS_dtor(buf + 0x90);
        BSTArray_InventoryItemDisplayData_BSTSmallArrayHeapAllocator_120_dtor(buf);
    }
    return self;
}
}   // namespace ns_BSTCachedCalculation_lambda_b5a70c2f_operator_call

// @f4 0x140a9f0d0  bscore/bstcachedcalculation.h:54
namespace ns_BSTCachedCalculation_lambda_c31f32b3_operator_call {
// The source the byte is computed from.  src: reasoned name
struct Source {
    char unknown000[1];
};

// A lazily computed byte: value, a ready flag, then the source at +0x08.  src: reasoned name
struct CachedByte {
    uint8_t value;
    bool ready;
    char unknown002[6];
    Source source;

    CachedByte* BSTCachedCalculation_lambda_c31f32b3_operator_call();
};

uint8_t HUDQuickContainerDataModel_lambda_c31f32b3_operator_call(Source* source);

// Computes the value the first time only.
CachedByte* CachedByte::BSTCachedCalculation_lambda_c31f32b3_operator_call()
{
    if (!ready) {
        value = HUDQuickContainerDataModel_lambda_c31f32b3_operator_call(&source);
        if (!ready)
            ready = true;
    }
    return this;
}
}   // namespace ns_BSTCachedCalculation_lambda_c31f32b3_operator_call

// @f4 0x140a9f110  bscore/bstcachedcalculation.h:54
namespace ns_BSTCachedCalculation_lambda_ceaaa464_operator_call {
class CachedByteKey;

uint8_t HUDQuickContainerDataModel_lambda_7523a3a4_operator_call(CachedByteKey* key);  // the byte for the key

// src: reasoned name. A byte cached on first use from the record of the key at +8.
struct LookupCachedByteV {
    uint8_t value;       // 00
    bool present;        // 01
    char unk02[6];       // 02
    CachedByteKey* key;  // 08
};

// Stores the value into the cache, constructing it when it was empty (an optional-style assignment).
inline void AssignLookupCachedByteVV(LookupCachedByteV* cache, uint8_t value)
{
    if (cache->present) {
        cache->value = value;
    } else {
        cache->value = value;
        cache->present = true;
    }
}

// src: reasoned name (one instance of a lazy cache template). Looks the byte up the first time and returns the
// cache.
LookupCachedByteV* BSTCachedCalculation_lambda_ceaaa464_operator_call(LookupCachedByteV* cache)
{
    if (!cache->present) {
        AssignLookupCachedByteVV(cache, HUDQuickContainerDataModel_lambda_7523a3a4_operator_call(cache->key));
    }
    return cache;
}
}   // namespace ns_BSTCachedCalculation_lambda_ceaaa464_operator_call

// @f4 0x140a9f150  bscore/bstcachedcalculation.h:54
namespace ns_BSTCachedCalculation_lambda_d010c338_operator_call {
class LazySource;

// src: reasoned name. The object found through the slot: its flags word at +0x10.
struct SlotFlags {
    char unk00[0x10];
    uint32_t flags;  // 10
};

void* const* BSTCachedCalculation_lambda_511d3e05_operator_call(LazySource* source);  // the slot for the source

// src: reasoned name. A bool computed on first use from the source held at +8.
struct LazySlotBit {
    bool value;           // 00
    bool present;         // 01
    char unk02[6];
    LazySource* source;   // 08
};

// Stores the value into the cache, constructing it when it was empty (an optional-style assignment).
inline void AssignCached(LazySlotBit* cache, bool value)
{
    if (cache->present) {
        cache->value = value;
    } else {
        cache->value = value;
        cache->present = true;
    }
}

// src: reasoned name (one instance of a lazy cache template). Reads bit 23 of the found object's flags the first
// time and returns the cache.
LazySlotBit* BSTCachedCalculation_lambda_d010c338_operator_call(LazySlotBit* cache)
{
    if (!cache->present) {
        AssignCached(cache, (static_cast<SlotFlags*>(*BSTCachedCalculation_lambda_511d3e05_operator_call(cache->source))->flags >> 23) & 1);
    }
    return cache;
}
}   // namespace ns_BSTCachedCalculation_lambda_d010c338_operator_call

// @f4 0x140a9f1c0  bscore/bstcachedcalculation.h:54
namespace ns_BSTCachedCalculation_lambda_d5b6c110_operator_call {
class CacheSource;

// src: reasoned name. What the lookup returns; the cached value is its field at +0x88.
struct CacheRecord_88 {
    char unk00[0x88];
    uint32_t field;  // 88
};

CacheRecord_88* BSTCachedCalculation_lambda_b5a70c2f_operator_call(CacheSource* source);  // finds the record for the source

// src: reasoned name. A value cached from the record of the source held at +8.
struct CachedFieldU32_88 {
    uint32_t value;  // 00
    bool present;    // 04
    char unk05[3];
    CacheSource* source;  // 08
};

// Stores the value into the cache, constructing it when it was empty (an optional-style assignment).
inline void AssignCached(CachedFieldU32_88* cache, const uint32_t& value)
{
    if (cache->present) {
        cache->value = value;
    } else {
        cache->value = value;
        cache->present = true;
    }
}

// src: reasoned name (one instance of a lazy cache template). Reads the record's field the first time and returns
// the cache.
CachedFieldU32_88* BSTCachedCalculation_lambda_d5b6c110_operator_call(CachedFieldU32_88* cache)
{
    if (!cache->present) {
        AssignCached(cache, BSTCachedCalculation_lambda_b5a70c2f_operator_call(cache->source)->field);
    }
    return cache;
}
}   // namespace ns_BSTCachedCalculation_lambda_d5b6c110_operator_call

// @f4 0x140a9f200  bscore/bstcachedcalculation.h:54
namespace ns_BSTCachedCalculation_lambda_d6589927_operator_call {
// The source the byte is computed from.  src: reasoned name
struct Source {
    char unknown000[1];
};

// A lazily computed byte: value, a ready flag, then the source at +0x08.  src: reasoned name
struct CachedByte {
    uint8_t value;
    bool ready;
    char unknown002[6];
    Source source;

    CachedByte* BSTCachedCalculation_lambda_d6589927_operator_call();
};

uint8_t HUDQuickContainerDataModel_lambda_d6589927_operator_call(Source* source);

// Computes the value the first time only.
CachedByte* CachedByte::BSTCachedCalculation_lambda_d6589927_operator_call()
{
    if (!ready) {
        value = HUDQuickContainerDataModel_lambda_d6589927_operator_call(&source);
        if (!ready)
            ready = true;
    }
    return this;
}
}   // namespace ns_BSTCachedCalculation_lambda_d6589927_operator_call

// @f4 0x140a9f260  bscore/bstcachedcalculation.h:54
namespace ns_BSTCachedCalculation_lambda_db61711d_operator_call {
struct Object;
struct Type1_10;
struct Result0;
struct Local8;

struct Object
{
	char pad00[0x8];
	unsigned char u8;
	char pad09[0x7];
	Type1_10* p10;
};

struct Type1_10
{
	unsigned int u0;
	unsigned char u4;
	char pad05[0x3];
	unsigned __int64 u8;
	unsigned __int64 u10;
};

struct Result0
{
	unsigned __int64 u0;
};

struct Local8
{
	char pad00[0x8];
};

Result0* BSTCachedCalculation_lambda_170b21ea_operator_call(unsigned __int64);
unsigned int HUDQuickContainerDataModel_CalculateMode(unsigned __int64, unsigned __int64);
unsigned __int64 GetAButtonText(unsigned int);
void BSFixedStringCS_ctor_2(void*, unsigned __int64);
void BSFixedStringCS_operator_assign_2(Object*, void*);
void BSFixedStringCS_dtor(void*);
void BSFixedStringCS_ctor_3(Object*, void*);

Object* BSTCachedCalculation_lambda_db61711d_operator_call(Object* apThis)
{
	Local8 kLocal8;
	if (!apThis->u8)
	{
	Type1_10* p102 = apThis->p10;
	if (!p102->u4)
	{
	Result0* u102 = BSTCachedCalculation_lambda_170b21ea_operator_call(p102->u10);
	unsigned int r1 = HUDQuickContainerDataModel_CalculateMode(p102->u8, u102->u0);
	p102->u0 = (unsigned int)r1;
	if (!p102->u4)
	{
	p102->u4 = 1;
	}
	}
	unsigned __int64 r2 = GetAButtonText(p102->u0);
	BSFixedStringCS_ctor_2(&kLocal8, r2);
	if (apThis->u8)
	{
	BSFixedStringCS_operator_assign_2(apThis, &kLocal8);
	BSFixedStringCS_dtor(&kLocal8);
	return apThis;
	}
	BSFixedStringCS_ctor_3(apThis, &kLocal8);
	apThis->u8 = 1;
	BSFixedStringCS_dtor(&kLocal8);
	}
	return apThis;
}
}   // namespace ns_BSTCachedCalculation_lambda_db61711d_operator_call

// @f4 0x140a9f300  bscore/bstcachedcalculation.h:54
namespace ns_BSTCachedCalculation_lambda_e3098e7f_operator_call {
// The source the byte is computed from.  src: reasoned name
struct Source {
    char unknown000[1];
};

// A lazily computed byte: value, a ready flag, then the source at +0x08.  src: reasoned name
struct CachedByte {
    uint8_t value;
    bool ready;
    char unknown002[6];
    Source source;

    CachedByte* BSTCachedCalculation_lambda_e3098e7f_operator_call();
};

uint8_t HUDQuickContainerDataModel_lambda_e3098e7f_operator_call(Source* source);

// Computes the value the first time only.
CachedByte* CachedByte::BSTCachedCalculation_lambda_e3098e7f_operator_call()
{
    if (!ready) {
        value = HUDQuickContainerDataModel_lambda_e3098e7f_operator_call(&source);
        if (!ready)
            ready = true;
    }
    return this;
}
}   // namespace ns_BSTCachedCalculation_lambda_e3098e7f_operator_call

// @f4 0x140a9f340  bscore/bstcachedcalculation.h:54
namespace ns_BSTCachedCalculation_lambda_e659b711_operator_call {
// The source the byte is computed from.  src: reasoned name
struct Source {
    char unknown000[1];
};

// A lazily computed byte: value, a ready flag, then the source at +0x08.  src: reasoned name
struct CachedByte {
    uint8_t value;
    bool ready;
    char unknown002[6];
    Source source;

    CachedByte* BSTCachedCalculation_lambda_e659b711_operator_call();
};

uint8_t HUDQuickContainerDataModel_lambda_e659b711_operator_call(Source* source);

// Computes the value the first time only.
CachedByte* CachedByte::BSTCachedCalculation_lambda_e659b711_operator_call()
{
    if (!ready) {
        value = HUDQuickContainerDataModel_lambda_e659b711_operator_call(&source);
        if (!ready)
            ready = true;
    }
    return this;
}
}   // namespace ns_BSTCachedCalculation_lambda_e659b711_operator_call

// @f4 0x140a9f380  bscore/bstcachedcalculation.h:54
namespace ns_BSTCachedCalculation_lambda_ed4f5924_operator_call {
// The source the byte is computed from.  src: reasoned name
struct Source {
    char unknown000[1];
};

// A lazily computed byte: value, a ready flag, then the source at +0x08.  src: reasoned name
struct CachedByte {
    uint8_t value;
    bool ready;
    char unknown002[6];
    Source source;

    CachedByte* BSTCachedCalculation_lambda_ed4f5924_operator_call();
};

uint8_t HUDQuickContainerDataModel_lambda_ed4f5924_operator_call(Source* source);

// Computes the value the first time only.
CachedByte* CachedByte::BSTCachedCalculation_lambda_ed4f5924_operator_call()
{
    if (!ready) {
        value = HUDQuickContainerDataModel_lambda_ed4f5924_operator_call(&source);
        if (!ready)
            ready = true;
    }
    return this;
}
}   // namespace ns_BSTCachedCalculation_lambda_ed4f5924_operator_call

// @f4 0x140a9f3c0  bscore/bstcachedcalculation.h:54
namespace ns_BSTCachedCalculation_lambda_edeabe2b_operator_call {
// addr: 0x140a9f3c0
// src: PC_PDB_2019 0x140a9f3c0
// src: reasoned from disassembly
class TBO_InstanceData;
struct ExtraDataListBase { char pad[8]; };
class ExtraDataList : public ExtraDataListBase { public: TBO_InstanceData* GetInstanceData() const; };
struct TESObjectREFR { virtual void v0(); virtual bool Check(void* a, TBO_InstanceData* b); };
struct Obj { char pad[0x50]; TESObjectREFR sub; char pad2[0xA8]; ExtraDataList* extra; };
struct Cache { bool value; bool valid; Obj** a; void** b; };
bool* BSTCachedCalculation_lambda_edeabe2b_operator_call(Cache* self)
{
    if (!self->valid) {
        auto calc = [](Cache* c) -> bool {
            if (*c->a && *c->b) {
                TBO_InstanceData* inst = (*c->a)->extra->GetInstanceData();
                if ((*c->a)->sub.Check(*c->b, inst))
                    return true;
            }
            return false;
        };
        self->value = calc(self);
        if (!self->valid)
            self->valid = true;
    }
    return &self->value;
}
}   // namespace ns_BSTCachedCalculation_lambda_edeabe2b_operator_call

// @f4 0x140a9f440  bscore/bstcachedcalculation.h:54
namespace ns_BSTCachedCalculation_lambda_f3285d06_operator_call {
// Lazily evaluated flag: on first use, true when the manager (pPlayer_2) has a current entry and does not report
// the item's key (BSTCachedCalculation_lambda_511d3e05_operator_call of +8) via PlayerCharacter_CloseEnoughForPlayerToActivate; the result is cached. Real names unknown.

struct Manager;
extern Manager* pPlayer_2;
void* PlayerCharacter_GetActorDoingPlayerCommand(Manager* manager);
bool PlayerCharacter_CloseEnoughForPlayerToActivate(Manager* manager, void* key);

struct Item;
void** BSTCachedCalculation_lambda_511d3e05_operator_call(Item* item);

struct LazyFlag
{
    LazyFlag& Evaluate();
    bool Compute() const
    {
        if (PlayerCharacter_GetActorDoingPlayerCommand(pPlayer_2) && !PlayerCharacter_CloseEnoughForPlayerToActivate(pPlayer_2, *BSTCachedCalculation_lambda_511d3e05_operator_call(item)))
            return true;
        return false;
    }

    bool value;             // 00
    bool evaluated;         // 01
    Item* item;    // 08
};

LazyFlag& LazyFlag::Evaluate()
{
    if (!evaluated) {
        value = Compute();
        if (!evaluated)
            evaluated = true;
    }
    return *this;
}
}   // namespace ns_BSTCachedCalculation_lambda_f3285d06_operator_call

// @f4 0x140a9f4a0  bscore/bstcachedcalculation.h:54
namespace ns_BSTCachedCalculation_lambda_f37007fb_operator_call {
// The source the byte is computed from.  src: reasoned name
struct Source {
    char unknown000[1];
};

// A lazily computed byte: value, a ready flag, then the source at +0x08.  src: reasoned name
struct CachedByte {
    uint8_t value;
    bool ready;
    char unknown002[6];
    Source source;

    CachedByte* BSTCachedCalculation_lambda_f37007fb_operator_call();
};

uint8_t HUDQuickContainerDataModel_lambda_f37007fb_operator_call(Source* source);

// Computes the value the first time only.
CachedByte* CachedByte::BSTCachedCalculation_lambda_f37007fb_operator_call()
{
    if (!ready) {
        value = HUDQuickContainerDataModel_lambda_f37007fb_operator_call(&source);
        if (!ready)
            ready = true;
    }
    return this;
}
}   // namespace ns_BSTCachedCalculation_lambda_f37007fb_operator_call

// @f4 0x140a9f530  bscore/bstcachedcalculation.h:54
namespace ns_BSTCachedCalculation_lambda_f59d5141_operator_call {
class LazySource;
class LazyGlobalOwner;
extern LazyGlobalOwner* BSTSingletonSDMBase_pinstanceS_BSInputEnableManager;  // the object asked

bool BSInputEnableManager_UserEventEnabled(LazyGlobalOwner* owner, uint32_t which);  // the test

// src: reasoned name. A value computed on first use, and whether it has been.
struct LazyFlag_1_b {
    bool value;  // 00
    bool present;  // 1
};

// Stores the value into the cache, constructing it when it was empty (an optional-style assignment).
inline void AssignCached(LazyFlag_1_b* cache, bool value)
{
    if (cache->present) {
        cache->value = value;
    } else {
        cache->value = value;
        cache->present = true;
    }
}

// src: reasoned name (one instance of a lazy cache template). Computes the value the first time and returns the
// cache.
LazyFlag_1_b* BSTCachedCalculation_lambda_f59d5141_operator_call(LazyFlag_1_b* cache)
{
    if (!cache->present) {
        AssignCached(cache, BSInputEnableManager_UserEventEnabled(BSTSingletonSDMBase_pinstanceS_BSInputEnableManager, 12));
    }
    return cache;
}
}   // namespace ns_BSTCachedCalculation_lambda_f59d5141_operator_call

// @f4 0x140a9f570  bscore/bstcachedcalculation.h:54
namespace ns_BSTCachedCalculation_lambda_f7e23cd0_operator_call {
// src: reasoned name. The global object asked (virtual slot 254).
class PlayerCharacter {
public:
    virtual void Unk00();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void Unk05();
    virtual void Unk06();
    virtual void InitializeData();
    virtual void ClearData();
    virtual void Load();
    virtual void LoadPartial();
    virtual void LoadEdit();
    virtual void CreateDuplicateForm();
    virtual void AddChange();
    virtual void RemoveChange();
    virtual void FindInFileFast();
    virtual void CheckSaveGame();
    virtual void SaveGame();
    virtual void LoadGame();
    virtual void InitLoadGame();
    virtual void FinishLoadGame();
    virtual void Revert();
    virtual void InitItemImpl();
    virtual void GetRevertFile();
    virtual void GetDescriptionOwnerFile();
    virtual void GetSavedFormType();
    virtual void GetFormDetailedString();
    virtual void GetKnown();
    virtual void GetRandomAnim();
    virtual void GetPlayable();
    virtual void IsHeadingMarker();
    virtual void IsHeadtrackMarker();
    virtual void GetDangerous();
    virtual void QHasCurrents();
    virtual void GetObstacle();
    virtual void QIsLODLandObject();
    virtual void GetOnLocalMap();
    virtual void GetMustUpdate();
    virtual void SetOnLocalMap();
    virtual void GetIgnoredBySandbox();
    virtual void SetDelete();
    virtual void SetAltered();
    virtual void SaveObjectBound();
    virtual void LoadObjectBound();
    virtual void SavePreviewTransform();
    virtual void LoadPreviewTransform();
    virtual void IsBoundObject();
    virtual void IsObject();
    virtual void IsMagicItem();
    virtual void IsWater();
    virtual void Unk32();
    virtual void Unk33();
    virtual void GetRefCount();
    virtual void GetTextForParsedSubTag();
    virtual void Copy();
    virtual void BelongsInGroup();
    virtual void CreateGroupData();
    virtual void GetFormEditorIDLength();
    virtual void GetFormEditorID();
    virtual void SetFormEditorID();
    virtual void IsParentForm();
    virtual void IsParentFormTree();
    virtual void IsFormTypeChild();
    virtual void LoopingActivate();
    virtual void Activate();
    virtual void SetFormID();
    virtual void GetObjectTypeName();
    virtual void QAvailableInGame();
    virtual void GetObjectTemplate();
    virtual void GetPreviewTransform();
    virtual void GetSoundTagComponent();
    virtual void GetFilledSlots();
    virtual void GetFilledSlotsImpl();
    virtual void GetDesirability();
    virtual void Predestroy();
    virtual void PreModelLoaderQueueing();
    virtual void Unk4C();
    virtual void Unk4D();
    virtual void IsTalking();
    virtual void ForceEditorLocation();
    virtual void Update3DPosition();
    virtual void UpdateSoundCallBack();
    virtual void SetDialoguewithPlayer();
    virtual void AddDynamicIdleCRC();
    virtual void GetPreviousDynamicIdleCRCS();
    virtual void GetFullLODRef();
    virtual void SetFullLODRef();
    virtual void GetSequencer();
    virtual void QCanUpdateSync();
    virtual void GetAllowPromoteToPersistent();
    virtual void DoesFloat();
    virtual void CheckForCurrentAliasPackage();
    virtual void GetCurrentScene();
    virtual void SetCurrentScene();
    virtual void UpdateInDialogue();
    virtual void GetExclusiveBranch();
    virtual void SetExclusiveBranch();
    virtual void StopCurrentDialogue();
    virtual void FadeCurrentDialogue();
    virtual void PauseCurrentDialogue();
    virtual void ResumeCurrentDialogue();
    virtual void SetActorCause();
    virtual void GetActorCause();
    virtual void GetActorWidthOrRefDiameter();
    virtual void GetActorHeightOrRefBound();
    virtual void GetStartingAngle();
    virtual void GetStartingLocation();
    virtual void SetStartingPosition();
    virtual void UpdateRefLight();
    virtual void RemoveItem();
    virtual void AddWornOutfitImpl();
    virtual void AddWornItem();
    virtual void Unk70();
    virtual void Unk71();
    virtual void SetEquipStateLocked();
    virtual void SendContainerChangedEvent();
    virtual void UnequipArmorFromSlot();
    virtual void RemoveAllObjectsWorn();
    virtual void PostRemoveWornObject();
    virtual void Set3DUpdateFlag();
    virtual void ClearAll3DUpdateFlags();
    virtual void AdjustItemWeight();
    virtual void AddObjecttoContainer();
    virtual void GetLookingAtLocation();
    virtual void GetMagicCaster();
    virtual void GetMagicTarget();
    virtual void IsChild();
    virtual void GetTemplateActorBase();
    virtual void SetTemplateActorBase();
    virtual void GetFaceNodeSkinned();
    virtual void GetFaceNode();
    virtual void ClampToGround();
    virtual void DetachHavok();
    virtual void InitHavok();
    virtual void Load3D();
    virtual void Release3DRelatedData();
    virtual void Set3D();
    virtual void ShouldBackgroundClone();
    virtual void IsReadyForAttach();
    virtual void Unk8B();
    virtual void Unk8C();
    virtual void GetFullyLoaded3D();
    virtual void Is3rdPersonVisible();
    virtual void PopulateGraphProjectsToLoad();
    virtual void GetTESModel();
    virtual void GetVisualsRace();
    virtual void GetPhysicsTransform();
    virtual void GetBoundMin();
    virtual void GetBoundMax();
    virtual void GetBehaviorRootNameOverrides();
    virtual void GetBehaviorRootNameReplacement();
    virtual void GetBehaviorRootData();
    virtual void OnHeadInitialized();
    virtual void InitNonNPCAnimation();
    virtual void CheckAndFixSkinAndBoneOrder();
    virtual void ModifyAnimationUpdateData();
    virtual void ShouldSaveAnimationOnUnloading();
    virtual void ShouldSaveAnimationOnSaving();
    virtual void ShouldPerformRevert();
    virtual void UpdateAnimation();
    virtual void CollectPickNodes();
    virtual void UnkA1();
    virtual void UnkA2();
    virtual void GetCurrentBiped();
    virtual void SetBiped();
    virtual void AttachWeapon();
    virtual void RemoveWeapon();
    virtual void CreateInventoryList();
    virtual void DestroyInventoryList();
    virtual void SetRunsInLow();
    virtual void SetObjectReference();
    virtual void MoveHavok();
    virtual void GetLinearVelocity();
    virtual void ApplyMovementDelta();
    virtual void SetActionComplete();
    virtual void SetMovementComplete();
    virtual void Disable();
    virtual void ResetInventory();
    virtual void GetCurrent3D();
    virtual void UnkB3();
    virtual void UnkB4();
    virtual void UnkB5();
    virtual void UnkB6();
    virtual void OnAddCellPerformQueueReference();
    virtual void DoMoveToHigh();
    virtual void TryMoveToMiddleLow();
    virtual void TryChangeSkyCellActorsProcessLevel();
    virtual void SetDisplayGeometry();
    virtual void TryUpdateActorLastSeenTime();
    virtual void SaveGameTest();
    virtual void GetSaveParentCell();
    virtual void SetParentCell();
    virtual void IsDead();
    virtual void ProcessInWater();
    virtual void ApplyCurrent();
    virtual void GetDecalGroup();
    virtual void InitDefaultWornImpl();
    virtual void HasKeywordHelper();
    virtual void PlayPickUpSound();
    virtual void GetHeading();
    virtual void SetAvoidanceDisabled();
    virtual void DrawWeaponMagicHands();
    virtual void SetPosition();
    virtual void KillDying();
    virtual void Resurrect();
    virtual void PutActorInChairBedQuick();
    virtual void PutActorOnMountQuick();
    virtual void Update();
    virtual void UpdateNoAI();
    virtual void UpdateMotionDrivenState();
    virtual void UpdateCharacterControllerSimulationSettings();
    virtual void PotentiallyFixRagdollState();
    virtual void UpdateNonRenderSafe();
    virtual void ShouldHandleEquipNow();
    virtual void SetCrimeGoldValue();
    virtual void ModCrimeGoldValue();
    virtual void RemoveCrimeGoldValue();
    virtual void GetCrimeGoldValue();
    virtual void GoToPrison();
    virtual void ServePrisonTime();
    virtual void PayFine();
    virtual void GetCurrentEyeLevel();
    virtual void SetInDialoguewithPlayer();
    virtual void GetCannibal();
    virtual void SetCannibal();
    virtual void GetVampireFeed();
    virtual void SetVampireFeed();
    virtual void InitiateVampireFeedPackage();
    virtual void InitiateCannibalPackage();
    virtual void GetEyeHeading();
    virtual void GetEyeAngles();
    virtual void GetEyeVector();
    virtual void SetRefraction();
    virtual void GetAcrobatics();
    virtual void Get3DUpdateFlag();
    virtual void DropObject();
    virtual void PickUpObject();
    virtual void AttachArrow();
    virtual void DetachArrow();
    virtual void ReloadWeapon();
    virtual void UseAmmo();
    virtual void CalculateCachedOwnerIsInCombatantFaction();
    virtual void GetCombatGroup();
    virtual void SetCombatGroup();
    virtual void CheckValidTarget();
    virtual void InitiateDialogue();
    virtual void EndDialogue();
    virtual void SetUpTalkingActivatorActor();
    virtual void InitiateFlee();
    virtual void InitiateGetUpPackage();
    virtual void PutCreatedPackage();
    virtual void UpdateAlpha();
    virtual void SetAlpha();
    virtual void GetAlpha();
    virtual bool GetFlag();  // FE (reasoned name)
};

extern PlayerCharacter* pPlayer_2;  // the object asked

// src: reasoned name. A bool computed on first use.
struct LazyFlagGlobal {
    bool value;    // 00
    bool present;  // 01
};

// Stores the value into the cache, constructing it when it was empty (an optional-style assignment).
inline void AssignCached(LazyFlagGlobal* cache, bool value)
{
    if (cache->present) {
        cache->value = value;
    } else {
        cache->value = value;
        cache->present = true;
    }
}

// src: reasoned name (one instance of a lazy cache template). Asks the global object the first time and returns the
// cache.
LazyFlagGlobal* BSTCachedCalculation_lambda_f7e23cd0_operator_call(LazyFlagGlobal* cache)
{
    if (!cache->present) {
        AssignCached(cache, pPlayer_2->GetFlag());
    }
    return cache;
}
}   // namespace ns_BSTCachedCalculation_lambda_f7e23cd0_operator_call

// @f4 0x140a9f5b0  bscore/bstcachedcalculation.h:54
namespace ns_BSTCachedCalculation_lambda_fd9b4f0c_operator_call {
extern "C" uint32_t HUDQuickContainerDataModel_lambda_9da4e5f4_operator_call(void* self, uint32_t* out);

struct Cls {
    uint32_t unk00;
    uint8_t unk04;
    uint8_t unk05;
    uint16_t unk06;
    void* unk08;
};

extern "C" Cls* BSTCachedCalculation_lambda_fd9b4f0c_operator_call(Cls* self)
{
    if (self->unk04 == 0) {
        uint32_t val;
        HUDQuickContainerDataModel_lambda_9da4e5f4_operator_call(self->unk08, &val);
        uint32_t v = val;
        std::atomic_signal_fence(std::memory_order_seq_cst);
        bool flag = (self->unk04 == 0);
        self->unk00 = v;
        if (flag) {
            self->unk04 = 1;
        }
    }
    return self;
}
}   // namespace ns_BSTCachedCalculation_lambda_fd9b4f0c_operator_call

// @f4 0x140a9f5f0  bscore/bstcachedcalculation.h:54
namespace ns_BSTCachedCalculation_lambda_fe182d9d_operator_call {
// The source the byte is computed from.  src: reasoned name
struct Source {
    char unknown000[1];
};

// A lazily computed byte: value, a ready flag, then the source at +0x08.  src: reasoned name
struct CachedByte {
    uint8_t value;
    bool ready;
    char unknown002[6];
    Source source;

    CachedByte* BSTCachedCalculation_lambda_fe182d9d_operator_call();
};

uint8_t HUDQuickContainerDataModel_lambda_fe182d9d_operator_call(Source* source);

// Computes the value the first time only.
CachedByte* CachedByte::BSTCachedCalculation_lambda_fe182d9d_operator_call()
{
    if (!ready) {
        value = HUDQuickContainerDataModel_lambda_fe182d9d_operator_call(&source);
        if (!ready)
            ready = true;
    }
    return this;
}
}   // namespace ns_BSTCachedCalculation_lambda_fe182d9d_operator_call

// @f4 0x140a9f630  bscore/bstcachedcalculation.h:54
namespace ns_BSTCachedCalculation_lambda_fe8ac9a1_operator_call {
class CachedByteKey;

uint8_t HUDQuickContainerDataModel_GetPipboyActive(CachedByteKey* key);  // the byte for the key

// src: reasoned name. A byte cached on first use from the record of the key at +8.
struct LookupCachedByteV {
    uint8_t value;       // 00
    bool present;        // 01
    char unk02[6];       // 02
    CachedByteKey* key;  // 08
};

// Stores the value into the cache, constructing it when it was empty (an optional-style assignment).
inline void AssignLookupCachedByteVV(LookupCachedByteV* cache, uint8_t value)
{
    if (cache->present) {
        cache->value = value;
    } else {
        cache->value = value;
        cache->present = true;
    }
}

// src: reasoned name (one instance of a lazy cache template). Looks the byte up the first time and returns the
// cache.
LookupCachedByteV* BSTCachedCalculation_lambda_fe8ac9a1_operator_call(LookupCachedByteV* cache)
{
    if (!cache->present) {
        AssignLookupCachedByteVV(cache, HUDQuickContainerDataModel_GetPipboyActive(cache->key));
    }
    return cache;
}
}   // namespace ns_BSTCachedCalculation_lambda_fe8ac9a1_operator_call

// @f4 0x140a9f690  game/interface/hud/HUDQuickContainerDataModel.cpp:322
namespace ns_HealthiestBatteryCollector_operator_call_HUDQuickContainerDataModel {
extern "C" void BGSInventoryItem_ForEachStack_HealthiestBatteryCollector(void* a, void* b);

struct Cls {
    uint8_t unk00[0x10];
    void* unk10;
    float unk18;
    uint32_t unk1c;
};

extern "C" uint32_t HealthiestBatteryCollector_operator_call_HUDQuickContainerDataModel(Cls* self, void* arItem)
{
    self->unk10 = arItem;
    self->unk1c = 0;
    BGSInventoryItem_ForEachStack_HealthiestBatteryCollector(arItem, self);
    return 100.0f > self->unk18;
}
}   // namespace ns_HealthiestBatteryCollector_operator_call_HUDQuickContainerDataModel

// @f4 0x140a9f6d0  game/interface/hud/HUDQuickContainerDataModel.cpp:333
namespace ns_HealthiestBatteryCollector_operator_call_Stack {
uint64_t PowerArmor_IsPowerArmorBattery(uint64_t);
float ExtraDataList_GetHealthPerc(uint64_t);

extern float PowerArmor_fNewBatteryCapacity_uValue_str;

uint64_t HealthiestBatteryCollector_operator_call_Stack(uint64_t arg1, uint64_t arStack)
{
    const uint64_t value101 = *reinterpret_cast<const uint64_t*>(arg1 + 0x10);
    const uint64_t value201 = *reinterpret_cast<const uint64_t*>(value101);
    const uint64_t callResult231 = PowerArmor_IsPowerArmorBattery(value201);
    if (!(static_cast<uint8_t>(callResult231) == 0)) {
        const uint64_t value321 = *reinterpret_cast<const uint64_t*>(arStack + 0x18);
        const float callResult361 = ExtraDataList_GetHealthPerc(value321);
        if (callResult361 >= _mm_cvtss_f32(_mm_setzero_ps())) {
            const float value571 = *reinterpret_cast<const float*>(arg1 + 0x18);
            if (!(!(callResult361 > value571))) {
                const uint64_t value631 = *reinterpret_cast<const uint64_t*>(arg1 + 0x10);
                const uint64_t value671 = *reinterpret_cast<const uint64_t*>(value631);
                const uint32_t value701 = *reinterpret_cast<const uint32_t*>(arg1 + 0x1c);
                *reinterpret_cast<float*>(arg1 + 0x18) = callResult361;
                *reinterpret_cast<uint32_t*>(arg1 + 0x8) = value701;
                *reinterpret_cast<uint64_t*>(arg1) = value671;
            }
        } else {
            const float value491 = PowerArmor_fNewBatteryCapacity_uValue_str;
            const float value571 = *reinterpret_cast<const float*>(arg1 + 0x18);
            if (!(!(value491 > value571))) {
                const uint64_t value631 = *reinterpret_cast<const uint64_t*>(arg1 + 0x10);
                const uint64_t value671 = *reinterpret_cast<const uint64_t*>(value631);
                const uint32_t value701 = *reinterpret_cast<const uint32_t*>(arg1 + 0x1c);
                *reinterpret_cast<float*>(arg1 + 0x18) = value491;
                *reinterpret_cast<uint32_t*>(arg1 + 0x8) = value701;
                *reinterpret_cast<uint64_t*>(arg1) = value671;
            }
        }
    }
    *reinterpret_cast<uint32_t*>(arg1 + 0x1c) = (*reinterpret_cast<const uint32_t*>(arg1 + 0x1c) + 1);
    const float value871 = PowerArmor_fNewBatteryCapacity_uValue_str;
    const float value971 = *reinterpret_cast<const float*>(arg1 + 0x18);
    return static_cast<uint8_t>(value871 > value971);
}
}   // namespace ns_HealthiestBatteryCollector_operator_call_Stack

// @f4 0x140a9f790
namespace ns_BSTArrayAllocatorFunctor_scalar_deleting_dtor_BSTSmallArrayHeapAllocator_120 {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t BSTArrayBase_IAllocatorFunctor_vftable[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* BSTArrayAllocatorFunctor_scalar_deleting_dtor_BSTSmallArrayHeapAllocator_120(void** self, uint32_t flags) {
    *self = BSTArrayBase_IAllocatorFunctor_vftable;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_BSTArrayAllocatorFunctor_scalar_deleting_dtor_BSTSmallArrayHeapAllocator_120

// @f4 0x140a9f7e0
namespace ns_BSTEventSink_ClearQuickContainerEvent_scalar_deleting_dtor {
// The game's heap: a lazily initialised singleton (state 2 = ready).
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

struct ClearQuickContainerEvent;

// src: RTTI (BSTEventSink<ClearQuickContainerEvent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}

	void* BSTEventSink_ClearQuickContainerEvent_scalar_deleting_dtor(unsigned int flags);
};

template <>
void* BSTEventSink<ClearQuickContainerEvent>::BSTEventSink_ClearQuickContainerEvent_scalar_deleting_dtor(unsigned int flags)
{
	this->BSTEventSink::~BSTEventSink();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_BSTEventSink_ClearQuickContainerEvent_scalar_deleting_dtor

// @f4 0x140a9f830
namespace ns_BSTEventSink_OpenContainerMenuEventData_scalar_deleting_dtor {
// The game's heap: a lazily initialised singleton (state 2 = ready).
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

struct OpenContainerMenuEventData;

// src: RTTI (BSTEventSink<OpenContainerMenuEventData>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}

	void* BSTEventSink_OpenContainerMenuEventData_scalar_deleting_dtor(unsigned int flags);
};

template <>
void* BSTEventSink<OpenContainerMenuEventData>::BSTEventSink_OpenContainerMenuEventData_scalar_deleting_dtor(unsigned int flags)
{
	this->BSTEventSink::~BSTEventSink();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_BSTEventSink_OpenContainerMenuEventData_scalar_deleting_dtor

// @f4 0x140a9f880
namespace ns_BSTEventSink_TESContainerChangedEvent_scalar_deleting_dtor {
// The game's heap: a lazily initialised singleton (state 2 = ready).
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

struct TESContainerChangedEvent;

// src: RTTI (BSTEventSink<TESContainerChangedEvent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}

	void* BSTEventSink_TESContainerChangedEvent_scalar_deleting_dtor(unsigned int flags);
};

template <>
void* BSTEventSink<TESContainerChangedEvent>::BSTEventSink_TESContainerChangedEvent_scalar_deleting_dtor(unsigned int flags)
{
	this->BSTEventSink::~BSTEventSink();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_BSTEventSink_TESContainerChangedEvent_scalar_deleting_dtor

// @f4 0x140a9f8d0
namespace ns_BSTEventSink_scalar_deleting_dtor_BlockPipboyOpeningEvent {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t BSTEventSink_BSTValueRequestEvent_BlockPipboyOpeningEvent_vftable[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* BSTEventSink_scalar_deleting_dtor_BlockPipboyOpeningEvent(void** self, uint32_t flags) {
    *self = BSTEventSink_BSTValueRequestEvent_BlockPipboyOpeningEvent_vftable;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_BSTEventSink_scalar_deleting_dtor_BlockPipboyOpeningEvent

// @f4 0x140a9f920
namespace ns_BSTEventSink_scalar_deleting_dtor_QuickContainerStateEvent {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t BSTEventSink_BSTValueRequestEvent_QuickContainerStateEvent_vftable[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* BSTEventSink_scalar_deleting_dtor_QuickContainerStateEvent(void** self, uint32_t flags) {
    *self = BSTEventSink_BSTValueRequestEvent_QuickContainerStateEvent_vftable;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_BSTEventSink_scalar_deleting_dtor_QuickContainerStateEvent

// @f4 0x140a9f970
namespace ns_BSTEventSink_scalar_deleting_dtor_RolloverSuppressedEvent {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t BSTEventSink_BSTValueRequestEvent_RolloverSuppressedEvent_vftable[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* BSTEventSink_scalar_deleting_dtor_RolloverSuppressedEvent(void** self, uint32_t flags) {
    *self = BSTEventSink_BSTValueRequestEvent_RolloverSuppressedEvent_vftable;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_BSTEventSink_scalar_deleting_dtor_RolloverSuppressedEvent

// @f4 0x140a9f9c0
namespace ns_BSTEventSink_IsPipboyActiveEvent_scalar_deleting_dtor {
// The game's heap: a lazily initialised singleton (state 2 = ready).
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

class IsPipboyActiveEvent;

// src: RTTI (BSTEventSink<IsPipboyActiveEvent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}

	void* BSTEventSink_IsPipboyActiveEvent_scalar_deleting_dtor(unsigned int flags);
};

template <>
void* BSTEventSink<IsPipboyActiveEvent>::BSTEventSink_IsPipboyActiveEvent_scalar_deleting_dtor(unsigned int flags)
{
	this->BSTEventSink::~BSTEventSink();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_BSTEventSink_IsPipboyActiveEvent_scalar_deleting_dtor

// @f4 0x140a9fa10
namespace ns_BSTEventSink_MenuModeChangeEvent_scalar_deleting_dtor {
// The game's heap: a lazily initialised singleton (state 2 = ready).
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

class MenuModeChangeEvent;

// src: RTTI (BSTEventSink<MenuModeChangeEvent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}

	void* BSTEventSink_MenuModeChangeEvent_scalar_deleting_dtor(unsigned int flags);
};

template <>
void* BSTEventSink<MenuModeChangeEvent>::BSTEventSink_MenuModeChangeEvent_scalar_deleting_dtor(unsigned int flags)
{
	this->BSTEventSink::~BSTEventSink();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_BSTEventSink_MenuModeChangeEvent_scalar_deleting_dtor

// @f4 0x140a9fa60
namespace ns_BSTEventSink_ViewCasterUpdateEvent_scalar_deleting_dtor {
// The game's heap: a lazily initialised singleton (state 2 = ready).
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

class ViewCasterUpdateEvent;

// src: RTTI (BSTEventSink<ViewCasterUpdateEvent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}

	void* BSTEventSink_ViewCasterUpdateEvent_scalar_deleting_dtor(unsigned int flags);
};

template <>
void* BSTEventSink<ViewCasterUpdateEvent>::BSTEventSink_ViewCasterUpdateEvent_scalar_deleting_dtor(unsigned int flags)
{
	this->BSTEventSink::~BSTEventSink();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_BSTEventSink_ViewCasterUpdateEvent_scalar_deleting_dtor

// @f4 0x140a9fab0
namespace ns_BSTTuple_scalar_deleting_dtor_BGSInventoryItem {
struct MemoryManager;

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

// Small-array block: one pointer inline (flag bit 31 set), otherwise on the heap.
struct SmallPointerAllocator
{
    uint32_t capacityAndFlags;
    uint32_t pad04;
    union
    {
        void** heapItems;
        void* localItems[1];
    };  // 0x08

    void** data() { return (capacityAndFlags & 0x80000000) ? localItems : heapItems; }
};

void BSTSmallArrayHeapAllocatorCore_Deallocate(SmallPointerAllocator* allocator);
void BSTArrayBase_dtor(uint32_t* arrayBase);

// Small pointer array: the block followed by the element count.
struct SmallPointerArray
{
    SmallPointerAllocator allocator;  // 0x00
    uint32_t size;                    // 0x10

    ~SmallPointerArray()
    {
        if (allocator.data())
        {
            BSTSmallArrayHeapAllocatorCore_Deallocate(&allocator);
            size = 0;
        }
        BSTArrayBase_dtor(&size);
    }
};

// Heap object holding a small pointer array.
struct PointerListHolder
{
    void* owner;
    SmallPointerArray items;  // 0x08

    PointerListHolder* BSTTuple_scalar_deleting_dtor_BGSInventoryItem(uint32_t flags);
};

// Deleting destructor: frees the array's heap block, then the holder itself when asked to.
PointerListHolder* PointerListHolder::BSTTuple_scalar_deleting_dtor_BGSInventoryItem(uint32_t flags)
{
    items.~SmallPointerArray();
    if (flags & 1)
        GameHeapFree(this);
    return this;
}
}   // namespace ns_BSTTuple_scalar_deleting_dtor_BGSInventoryItem

// @f4 0x140a9fb40
namespace ns_BSTValueEventSink_IsPipboyActiveEvent_scalar_deleting_dtor {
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

// src: RTTI (IsPipboyActiveEvent): the event; its value is one byte.
class IsPipboyActiveEvent {
public:
    uint8_t value;
};

extern BSTValueEventSourceSingleton<IsPipboyActiveEvent>* BSTSingletonSDMBase_pinstanceS_EventSource_IsPipboyActiveEvent;  // the event's value source

void BSTEventSource_IsPipboyActiveEvent_UnregisterSink(void* eventSource, void* sink) throw();  // removes the sink from the event source

// Takes the sink off the value source and forgets the value it holds.
template <>
inline BSTValueEventSink<IsPipboyActiveEvent>::~BSTValueEventSink()
{
    if (BSTSingletonSDMBase_pinstanceS_EventSource_IsPipboyActiveEvent) {
        BSTEventSource_IsPipboyActiveEvent_UnregisterSink(BSTSingletonSDMBase_pinstanceS_EventSource_IsPipboyActiveEvent->eventSource, this);
    }
    if (hasValue) {
        hasValue = false;
    }
}

// src: RTTI (slot 0 of BSTValueEventSink<IsPipboyActiveEvent>'s vtable: its scalar deleting destructor, written out).
// Destroys the sink and returns its memory to the engine heap when bit 0 of flags is set.
BSTValueEventSink<IsPipboyActiveEvent>* BSTValueEventSink_IsPipboyActiveEvent_scalar_deleting_dtor(BSTValueEventSink<IsPipboyActiveEvent>* sink, uint32_t flags)
{
    sink->BSTValueEventSink<IsPipboyActiveEvent>::~BSTValueEventSink();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(sink, false);
    }
    return sink;
}
}   // namespace ns_BSTValueEventSink_IsPipboyActiveEvent_scalar_deleting_dtor

// @f4 0x140a9fbd0
namespace ns_BSTValueEventSink_ViewCasterUpdateEvent_scalar_deleting_dtor {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x30];
    unsigned char m38; // +0x38
    uint8_t pad39[0x7];
    unsigned char m40; // +0x40
};

struct Object2
{
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
};

extern Object2* BSTSingletonSDMBase_pinstanceS_EventSource_ViewCasterUpdateEvent;
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char BSTEventSink_ViewCasterUpdateEvent_vftable[];
extern unsigned char BSTValueEventSink_ViewCasterUpdateEvent_vftable[];
extern unsigned char MemoryManager_Instance_cbuffer[];
void* BSTEventSource_ViewCasterUpdateEvent_UnregisterSink(void*, void*);
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);

void* BSTValueEventSink_ViewCasterUpdateEvent_scalar_deleting_dtor(Object* apArg1, int apArg2)
{
    apArg1->m0 = BSTValueEventSink_ViewCasterUpdateEvent_vftable;
    if (BSTSingletonSDMBase_pinstanceS_EventSource_ViewCasterUpdateEvent != 0)
    {
        BSTEventSource_ViewCasterUpdateEvent_UnregisterSink(&BSTSingletonSDMBase_pinstanceS_EventSource_ViewCasterUpdateEvent->m10, apArg1);
    }
    if (apArg1->m40 != 0)
    {
        if (apArg1->m38 != 0)
        {
            apArg1->m38 = 0;
        }
        apArg1->m40 = 0;
    }
    apArg1->m0 = BSTEventSink_ViewCasterUpdateEvent_vftable;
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
}   // namespace ns_BSTValueEventSink_ViewCasterUpdateEvent_scalar_deleting_dtor

// @f4 0x140a9fc70
namespace ns_BSTValueEventSource_BlockPipboyOpeningEvent_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void BSTValueEventSource_BlockPipboyOpeningEvent_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* BSTValueEventSource_BlockPipboyOpeningEvent_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSTValueEventSource_BlockPipboyOpeningEvent_dtor(apArg1, apArg2);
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
}   // namespace ns_BSTValueEventSource_BlockPipboyOpeningEvent_scalar_deleting_dtor

// @f4 0x140a9fcd0
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void BSTValueEventSource_QuickContainerStateEvent_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* BSTValueEventSource_QuickContainerStateEvent_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSTValueEventSource_QuickContainerStateEvent_dtor(apArg1, apArg2);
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

// @f4 0x140a9fd30
namespace ns_BSTValueEventSource_RolloverSuppressedEvent_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void BSTValueEventSource_RolloverSuppressedEvent_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* BSTValueEventSource_RolloverSuppressedEvent_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSTValueEventSource_RolloverSuppressedEvent_dtor(apArg1, apArg2);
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
}   // namespace ns_BSTValueEventSource_RolloverSuppressedEvent_scalar_deleting_dtor

// @f4 0x140a9fd90
namespace ns_BSTGlobalEvent_EventSource_scalar_deleting_dtor_OpenContainerMenuEventData {
extern void* BSTSingletonSDMBase_pinstanceS_OpenContainerMenuEventData;
extern const void* const BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable[];
void BSTEventSource_OpenContainerMenuEventData_dtor(void* object);
extern unsigned char MemoryManager_Instance_cbuffer[];
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* allocator, int* initializationState);
void MemoryManager_Deallocate(void* allocator, void* storage, bool aligned);

// src: RTTI EventSourceOfOpenContainerMenuEventData; REASONED destroys the object and conditionally releases its storage.
void* DeleteEventSourceOfOpenContainerMenuEventData(void* object, uint32_t flags) {
    BSTEventSource_OpenContainerMenuEventData_dtor(static_cast<unsigned char*>(object) + 0x10);
    *static_cast<const void* const**>(object) = BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable;
    BSTSingletonSDMBase_pinstanceS_OpenContainerMenuEventData = nullptr;
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_BSTGlobalEvent_EventSource_scalar_deleting_dtor_OpenContainerMenuEventData

// @f4 0x140a9fe00
namespace ns_BSTGlobalEvent_EventSource_scalar_deleting_dtor_BlockPipboyOpeningEvent {
extern void* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_BlockPipboyOpeningEvent;
extern const void* const BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable[];
void BSTEventSource_BSTValueRequestEvent_BlockPipboyOpeningEvent_dtor(void* object);
extern unsigned char MemoryManager_Instance_cbuffer[];
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* allocator, int* initializationState);
void MemoryManager_Deallocate(void* allocator, void* storage, bool aligned);

// src: RTTI BSTGlobalEventEventSourceBSTValueRequestEventBlockPipboyOpeningEvent; REASONED destroys the object and conditionally releases its storage.
void* DeleteBSTGlobalEventEventSourceBSTValueRequestEventBlockPipboyOpeningEvent(void* object, uint32_t flags) {
    BSTEventSource_BSTValueRequestEvent_BlockPipboyOpeningEvent_dtor(static_cast<unsigned char*>(object) + 0x10);
    *static_cast<const void* const**>(object) = BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable;
    BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_BlockPipboyOpeningEvent = nullptr;
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_BSTGlobalEvent_EventSource_scalar_deleting_dtor_BlockPipboyOpeningEvent

// @f4 0x140a9fe70
namespace ns_BSTGlobalEvent_EventSource_scalar_deleting_dtor_IsPipboyActiveEvent {
extern void* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_IsPipboyActiveEvent;
extern const void* const BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable[];
void BSTEventSource_BSTValueRequestEvent_IsPipboyActiveEvent_dtor(void* object);
extern unsigned char MemoryManager_Instance_cbuffer[];
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* allocator, int* initializationState);
void MemoryManager_Deallocate(void* allocator, void* storage, bool aligned);

// src: RTTI BSTGlobalEventEventSourceBSTValueRequestEventIsPipboyActiveEvent; REASONED destroys the object and conditionally releases its storage.
void* DeleteBSTGlobalEventEventSourceBSTValueRequestEventIsPipboyActiveEvent(void* object, uint32_t flags) {
    BSTEventSource_BSTValueRequestEvent_IsPipboyActiveEvent_dtor(static_cast<unsigned char*>(object) + 0x10);
    *static_cast<const void* const**>(object) = BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable;
    BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_IsPipboyActiveEvent = nullptr;
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_BSTGlobalEvent_EventSource_scalar_deleting_dtor_IsPipboyActiveEvent

// @f4 0x140a9fee0
namespace ns_BSTGlobalEvent_EventSource_scalar_deleting_dtor_RolloverSuppressedEvent {
extern void* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_RolloverSuppressedEvent;
extern const void* const BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable[];
void BSTEventSource_BSTValueRequestEvent_RolloverSuppressedEvent_dtor(void* object);
extern unsigned char MemoryManager_Instance_cbuffer[];
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* allocator, int* initializationState);
void MemoryManager_Deallocate(void* allocator, void* storage, bool aligned);

// src: RTTI BSTGlobalEventEventSourceBSTValueRequestEventRolloverSuppressedEvent; REASONED destroys the object and conditionally releases its storage.
void* DeleteBSTGlobalEventEventSourceBSTValueRequestEventRolloverSuppressedEvent(void* object, uint32_t flags) {
    BSTEventSource_BSTValueRequestEvent_RolloverSuppressedEvent_dtor(static_cast<unsigned char*>(object) + 0x10);
    *static_cast<const void* const**>(object) = BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable;
    BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_RolloverSuppressedEvent = nullptr;
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_BSTGlobalEvent_EventSource_scalar_deleting_dtor_RolloverSuppressedEvent

// @f4 0x140a9ff50
namespace ns_BSTGlobalEvent_EventSource_BlockPipboyOpeningEvent_scalar_deleting_dtor {
extern void* BSTSingletonSDMBase_pinstanceS_EventSource_BlockPipboyOpeningEvent;
extern const void* const BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable[];
void BSTEventSource_BlockPipboyOpeningEvent_dtor(void* object);
extern unsigned char MemoryManager_Instance_cbuffer[];
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* allocator, int* initializationState);
void MemoryManager_Deallocate(void* allocator, void* storage, bool aligned);

// src: RTTI EventSourceOfBlockPipboyOpeningEvent; REASONED destroys the object and conditionally releases its storage.
void* DeleteEventSourceOfBlockPipboyOpeningEvent(void* object, uint32_t flags) {
    BSTEventSource_BlockPipboyOpeningEvent_dtor(static_cast<unsigned char*>(object) + 0x10);
    *static_cast<const void* const**>(object) = BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable;
    BSTSingletonSDMBase_pinstanceS_EventSource_BlockPipboyOpeningEvent = nullptr;
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_BSTGlobalEvent_EventSource_BlockPipboyOpeningEvent_scalar_deleting_dtor

// @f4 0x140a9ffc0
namespace ns_BSTGlobalEvent_EventSource_IsPipboyActiveEvent_scalar_deleting_dtor {
// vftable of BSTEventSink<BSTGlobalEvent::KillSDMEvent>.  src: RTTI
extern const void* const BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable[];

// The global heap and its singleton state (2 = initialised).
extern char MemoryManager_Instance_cbuffer[];
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* heap, int* state);
void MemoryManager_Deallocate(void* heap, void* block, bool aligned);

// The event source's singleton pointer.
extern void* BSTSingletonSDMBase_pinstanceS_EventSource_IsPipboyActiveEvent;

struct LocalEventSource {
    const void* const* vftable;  // 00
    char pad08[8];
    char source[0x50];           // 10 (BSTEventSource)

    LocalEventSource* BSTGlobalEvent_EventSource_IsPipboyActiveEvent_scalar_deleting_dtor(uint32_t flags);
};
// BSTEventSource destructor.
void BSTEventSource_IsPipboyActiveEvent_dtor(void* source);

// src: RTTI - BSTGlobalEvent::EventSource<BSTValueRequestEvent<ExperienceMeterDisplayEvent> >, virtual function
// slot 0: scalar deleting destructor; clears the singleton.
LocalEventSource* LocalEventSource::BSTGlobalEvent_EventSource_IsPipboyActiveEvent_scalar_deleting_dtor(uint32_t flags)
{
    BSTEventSource_IsPipboyActiveEvent_dtor(source);
    vftable = BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable;
    BSTSingletonSDMBase_pinstanceS_EventSource_IsPipboyActiveEvent = NULL;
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
}   // namespace ns_BSTGlobalEvent_EventSource_IsPipboyActiveEvent_scalar_deleting_dtor

// @f4 0x140aa0030
namespace ns_BSTGlobalEvent_EventSource_scalar_deleting_dtor_QuickContainerStateRequiresUpdate {
extern void* BSTSingletonSDMBase_pinstanceS_EventSource_QuickContainerStateRequiresUpdate;
extern const void* const BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable[];
void BSTEventSource_QuickContainerStateRequiresUpdate_dtor(void* object);
extern unsigned char MemoryManager_Instance_cbuffer[];
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* allocator, int* initializationState);
void MemoryManager_Deallocate(void* allocator, void* storage, bool aligned);

// src: RTTI EventSourceOfQuickContainerStateRequiresUpdate; REASONED destroys the object and conditionally releases its storage.
void* DeleteEventSourceOfQuickContainerStateRequiresUpdate(void* object, uint32_t flags) {
    BSTEventSource_QuickContainerStateRequiresUpdate_dtor(static_cast<unsigned char*>(object) + 0x10);
    *static_cast<const void* const**>(object) = BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable;
    BSTSingletonSDMBase_pinstanceS_EventSource_QuickContainerStateRequiresUpdate = nullptr;
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_BSTGlobalEvent_EventSource_scalar_deleting_dtor_QuickContainerStateRequiresUpdate

// @f4 0x140aa00a0
extern void* BSTSingletonSDMBase_pinstanceS_EventSource_RolloverSuppressedEvent;
extern const void* const BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable[];
void BSTEventSource_RolloverSuppressedEvent_dtor(void* object);
extern unsigned char MemoryManager_Instance_cbuffer[];
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* allocator, int* initializationState);
void MemoryManager_Deallocate(void* allocator, void* storage, bool aligned);

// src: RTTI EventSourceOfRolloverSuppressedEvent; REASONED destroys the object and conditionally releases its storage.
void* DeleteEventSourceOfRolloverSuppressedEvent(void* object, uint32_t flags) {
    BSTEventSource_RolloverSuppressedEvent_dtor(static_cast<unsigned char*>(object) + 0x10);
    *static_cast<const void* const**>(object) = BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable;
    BSTSingletonSDMBase_pinstanceS_EventSource_RolloverSuppressedEvent = nullptr;
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}

// @f4 0x140aa0110
namespace ns_MultiActivateManager_ButtonInfo_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MultiActivateManager_ButtonInfo_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* MultiActivateManager_ButtonInfo_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    MultiActivateManager_ButtonInfo_dtor(apArg1, apArg2);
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
}   // namespace ns_MultiActivateManager_ButtonInfo_scalar_deleting_dtor

// @f4 0x140aa0170
namespace ns_HUDQuickContainerDataModel_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void HUDQuickContainerDataModel_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* HUDQuickContainerDataModel_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    HUDQuickContainerDataModel_dtor(apArg1, apArg2);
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
}   // namespace ns_HUDQuickContainerDataModel_scalar_deleting_dtor

// @f4 0x140aa01d0
namespace ns_InventoryUserUIInterfaceEntry_scalar_deleting_dtor {
class MemoryManager
{
    friend class InventoryUserUIInterfaceEntry;

public:
    void Deallocate(void* apMemory, bool abAligned);

protected:
    static void UpdateInitState(char* apBuffer, unsigned int* apInitFence);
};

extern MemoryManager MemoryManager_Instance_cbuffer;     // MemoryManager cbuffer
extern unsigned int MemoryManager_Instance_uiinitFence;      // uiinitFence

namespace InventoryInterface
{
    class Handle
    {
    public:
        ~Handle() throw();

        uint32_t id;
    };
}

class BSTSmallArrayHeapAllocatorCore
{
public:
    void Deallocate() throw();

    uint32_t uiCapacity;        // 0x00 (bit 31: local storage)
    char pad04[4];
};

template <uint32_t N>
class BSTSmallArrayHeapAllocator : public BSTSmallArrayHeapAllocatorCore
{
public:
    void* QBuffer() { return (uiCapacity & 0x80000000) ? Local : Heap; }

    union
    {
        void* Heap;
        char Local[N];
    };
};

// BSTArrayBase with its out-of-line (protected) destructor 0x141b10fc0.
class BSTArrayBase_dtor_ : public BSTArrayBase
{
public:
    ~BSTArrayBase_dtor_() throw();
};

template <class T, uint32_t N>
class BSTSmallArray : public BSTSmallArrayHeapAllocator<N * sizeof(T)>, public BSTArrayBase_dtor_
{
public:
    ~BSTSmallArray() throw()
    {
        if (this->QBuffer())
        {
            this->Deallocate();
            this->size = 0;
        }
    }
};

class InventoryUserUIInterfaceEntry
{
public:
    static void operator delete(void* apMemory)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager::UpdateInitState((char*)&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Instance_cbuffer.Deallocate(apMemory, false);
    }

    void* InventoryUserUIInterfaceEntry_scalar_deleting_dtor(uint32_t auiFlags);

    InventoryInterface::Handle hInvHandle;              // 0x00
    BSTSmallArray<unsigned short, 4> usStackIndexA;     // 0x08
};

// src: PC_PDB_2019 0x140aa01d0 (InventoryUserUIInterfaceEntry::`scalar deleting destructor')
void* InventoryUserUIInterfaceEntry::InventoryUserUIInterfaceEntry_scalar_deleting_dtor(uint32_t auiFlags)
{
    this->InventoryUserUIInterfaceEntry::~InventoryUserUIInterfaceEntry();
    if (auiFlags & 1)
        operator delete(this);
    return this;
}
}   // namespace ns_InventoryUserUIInterfaceEntry_scalar_deleting_dtor

// @f4 0x140aa0280  bscore/BSTArray.inl:584
namespace ns_BSTArray_unsigned_short_BSTSmallArrayHeapAllocator_8_Add {
extern void* BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_8_vftable;
extern uint32_t BSTArrayBase_AddUninitialized(void* pArrayBase, void* pFunctor, uint32_t uiCapacity, uint32_t uiElemSize);

struct Functor {
    void* vftable;
    void* allocator;
};

struct SmallArray {
    uint32_t m_o0;
    uint32_t m_pad;
    uint16_t* m_o8;
    uint8_t m_o10;
};

uint32_t BSTArray_unsigned_short_BSTSmallArrayHeapAllocator_8_Add(SmallArray* pThis, uint16_t* aValue) {
    Functor functor;
    functor.vftable = &BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_8_vftable;
    functor.allocator = pThis;

    uint32_t idx = BSTArrayBase_AddUninitialized(&pThis->m_o10, &functor, pThis->m_o0 & 0x7FFFFFFF, 2);
    if (idx != 0xFFFFFFFF) {
        uint16_t* pData = (pThis->m_o0 & 0x80000000) ? (uint16_t*)&pThis->m_o8 : pThis->m_o8;
        uint16_t* pElem = pData + idx;
        if (pElem) {
            *pElem = *aValue;
        }
    }
    return idx;
}
}   // namespace ns_BSTArray_unsigned_short_BSTSmallArrayHeapAllocator_8_Add

// @f4 0x140aa0300  bscore/BSTArray.inl:584
namespace ns_BSTArray_Add_InvInterfaceStateChangeEvent {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t BSTArray_Add_InvInterfaceStateChangeEvent(PointerArray* array, void* const& aValue) {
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
}   // namespace ns_BSTArray_Add_InvInterfaceStateChangeEvent

// @f4 0x140aa0360  bscore/BSTArray.inl:584
namespace ns_BSTArray_Add_OpenContainerMenuEventData {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t BSTArray_Add_OpenContainerMenuEventData(PointerArray* array, void* const& aValue) {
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
}   // namespace ns_BSTArray_Add_OpenContainerMenuEventData

// @f4 0x140aa03c0  bscore/BSTArray.inl:584
namespace ns_BSTArray_Add_BlockPipboyOpeningEvent {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t BSTArray_Add_BlockPipboyOpeningEvent(PointerArray* array, void* const& aValue) {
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
}   // namespace ns_BSTArray_Add_BlockPipboyOpeningEvent

// @f4 0x140aa0420  bscore/BSTArray.inl:584
namespace ns_BSTArray_Add_IsPipboyActiveEvent {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t BSTArray_Add_IsPipboyActiveEvent(PointerArray* array, void* const& aValue) {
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
}   // namespace ns_BSTArray_Add_IsPipboyActiveEvent

// @f4 0x140aa0480  bscore/BSTArray.inl:584
namespace ns_BSTArray_Add_RolloverSuppressedEvent {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t BSTArray_Add_RolloverSuppressedEvent(PointerArray* array, void* const& aValue) {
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
}   // namespace ns_BSTArray_Add_RolloverSuppressedEvent

// @f4 0x140aa04e0  bscore/BSTArray.inl:584
namespace ns_BSTArray_BSTEventSink_BlockPipboyOpeningEvent_BSTArrayHeapAllocator_Add {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t BSTArray_BSTEventSink_BlockPipboyOpeningEvent_BSTArrayHeapAllocator_Add(PointerArray* array, void* const& aValue) {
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
}   // namespace ns_BSTArray_BSTEventSink_BlockPipboyOpeningEvent_BSTArrayHeapAllocator_Add

// @f4 0x140aa0540  bscore/BSTArray.inl:584
namespace ns_BSTArray_BSTEventSink_IsPipboyActiveEvent_BSTArrayHeapAllocator_Add {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t BSTArray_BSTEventSink_IsPipboyActiveEvent_BSTArrayHeapAllocator_Add(PointerArray* array, void* const& aValue) {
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
}   // namespace ns_BSTArray_BSTEventSink_IsPipboyActiveEvent_BSTArrayHeapAllocator_Add

// @f4 0x140aa05a0  bscore/BSTArray.inl:584
namespace ns_BSTArray_BSTEventSink_MenuModeChangeEvent_BSTArrayHeapAllocator_Add {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t BSTArray_BSTEventSink_MenuModeChangeEvent_BSTArrayHeapAllocator_Add(PointerArray* array, void* const& aValue) {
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
}   // namespace ns_BSTArray_BSTEventSink_MenuModeChangeEvent_BSTArrayHeapAllocator_Add

// @f4 0x140aa0600  bscore/BSTArray.inl:584
namespace ns_BSTArray_Add_BSTEventSink_QuickContainerStateRequiresUpdate {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t BSTArray_Add_BSTEventSink_QuickContainerStateRequiresUpdate(PointerArray* array, void* const& aValue) {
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
}   // namespace ns_BSTArray_Add_BSTEventSink_QuickContainerStateRequiresUpdate

// @f4 0x140aa0660  bscore/BSTArray.inl:584
namespace ns_BSTArray_BSTEventSink_RolloverSuppressedEvent_BSTArrayHeapAllocator_Add {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t BSTArray_BSTEventSink_RolloverSuppressedEvent_BSTArrayHeapAllocator_Add(PointerArray* array, void* const& aValue) {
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
}   // namespace ns_BSTArray_BSTEventSink_RolloverSuppressedEvent_BSTArrayHeapAllocator_Add

// @f4 0x140aa06c0  bscore/BSTArray.inl:602
namespace ns_BSTArray_InventoryUserUIInterfaceEntry_BSScrapArrayAllocator_Add_HUDQuickContainerDataModel {
// BSScrapArrayAllocator: the heap block of a scrap array.  src: RTTI (class key)
class ScrapHeap;
class BSScrapArrayAllocator
{
public:
    ScrapHeap* heap;
    void** elements;
    uint32_t capacity;
};

typedef BSTArrayAllocatorFunctor<BSScrapArrayAllocator> ScrapAllocatorFunctor;

// BSTArray<void*, BSScrapArrayAllocator>
struct ScrapPointerArray : BSScrapArrayAllocator
{
    BSTArrayBase count;
};

// Appends a pointer and hands back its index.
uint32_t BSTArray_InventoryUserUIInterfaceEntry_BSScrapArrayAllocator_Add_HUDQuickContainerDataModel(ScrapPointerArray* array, void* const& amValue)
{
    const uint32_t available = array->capacity;
    ScrapAllocatorFunctor allocator(array);
    const uint32_t index = array->count.AddUninitialized(allocator, available, sizeof(amValue));
    new (array->elements + index) void*(amValue);
    return index;
}
}   // namespace ns_BSTArray_InventoryUserUIInterfaceEntry_BSScrapArrayAllocator_Add_HUDQuickContainerDataModel

// @f4 0x140aa0720  bscore/BSTArray.inl:584
namespace ns_BSTArray_Add_Stack_4 {
// BSTArrayAllocatorFunctor<BSScrapArrayAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// The scrap-heap block of a BSScrapArray.  src: f4decomp_symbols.json (BSScrapArrayAllocator::Deallocate)
class BSScrapArrayAllocator {
public:
    ScrapHeap* pHeap;
    void* pBuffer;
    uint32_t uiBufferSize;
};

// A BSTArrayAllocatorFunctor<BSScrapArrayAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSScrapArrayAllocator* allocator;
};

class Unknown_Stack;
class Unknown_Indices;

// BSTArray<unsigned short,BSTSmallArrayHeapAllocator<8> >::BSTArray(const BSTArray&)  src: f4decomp_symbols.json
void BSTArray_unsigned_short_BSTSmallArrayHeapAllocator_8_ctor_HUDQuickContainerDataModel(Unknown_Indices* array, const Unknown_Indices* other) throw();

// A BSTSmallArray<unsigned short,4>: up to four indices kept in place, more on the heap.
// src: PC_PDB_2019 BSTSmallArray<unsigned short,4>
class Unknown_Indices {
public:
    Unknown_Indices(const Unknown_Indices& other) { BSTArray_unsigned_short_BSTSmallArrayHeapAllocator_8_ctor_HUDQuickContainerDataModel(this, &other); }

    uint32_t capacityAndFlag;
    void* heapOrLocal;
    BSTArrayBase base;
};

// An inventory stack and the indices that belong to it.
// src: PC_PDB_2019 BSTTuple<BGSInventoryItem::Stack const *,BSTSmallArray<unsigned short,4> >
struct Unknown_Tuple {
    Unknown_Tuple(const Unknown_Tuple& other) : first(other.first), second(other.second) {}

    const Unknown_Stack* first;
    Unknown_Indices second;
};

// A BSScrapArray of stack/index pairs.
class Unknown_Array : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    // Adds a copy of aValue and returns its index.
    // src: PC_PDB_2019 0x140aa0720 (BSTArray<BSTTuple<BGSInventoryItem::Stack const *,BSTSmallArray<unsigned short,4> >,BSScrapArrayAllocator>::Add)
    uint32_t BSTArray_Add_Stack_4(const Unknown_Tuple& aValue);
};

uint32_t Unknown_Array::BSTArray_Add_Stack_4(const Unknown_Tuple& aValue)
{
    Unknown_Functor functor;
    functor.vtable = BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
    functor.allocator = this;
    uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), uiBufferSize, sizeof(Unknown_Tuple));
    functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
    if (index != 0xffffffff) {
        new (static_cast<Unknown_Tuple*>(pBuffer) + index) Unknown_Tuple(aValue);
    }
    return index;
}
}   // namespace ns_BSTArray_Add_Stack_4

// @f4 0x140aa07b0  bscore/BSTArray.inl:602
namespace ns_BSTArray_InventoryItemDisplayData_BSTSmallArrayHeapAllocator_120_Add_HUDQuickContainerDataModel {
extern void* BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_120_vftable;
extern void* BSTArrayBase_IAllocatorFunctor_vftable;
extern uint32_t __fastcall BSTArrayBase_AddUninitialized(void* a1, void* a2, uint32_t a3, uint32_t a4);
extern void __fastcall InventoryItemDisplayData_ctor_InventoryUserUIInterface_2(void* a1, void* a2);

struct Functor {
    void* m_o0;
    void* m_o8;
};

uint32_t __fastcall BSTArray_InventoryItemDisplayData_BSTSmallArrayHeapAllocator_120_Add(void* pThis, void* amValue) {
    Functor functor;
    functor.m_o0 = &BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_120_vftable;
    functor.m_o8 = pThis;
    uint32_t cap = *reinterpret_cast<uint32_t*>(pThis) & 0x7fffffffu;
    uint32_t idx = BSTArrayBase_AddUninitialized(static_cast<uint8_t*>(pThis) + 0x80, &functor, cap, 0x18);
    functor.m_o0 = &BSTArrayBase_IAllocatorFunctor_vftable;
    uint8_t* base = (*reinterpret_cast<uint32_t*>(pThis) & 0x80000000u)
        ? (static_cast<uint8_t*>(pThis) + 8)
        : *reinterpret_cast<uint8_t**>(static_cast<uint8_t*>(pThis) + 8);
    uint8_t* elem = base + static_cast<uint64_t>(idx) * 0x18;
    if (elem) {
        InventoryItemDisplayData_ctor_InventoryUserUIInterface_2(elem, amValue);
    }
    return idx;
}
}   // namespace ns_BSTArray_InventoryItemDisplayData_BSTSmallArrayHeapAllocator_120_Add_HUDQuickContainerDataModel
