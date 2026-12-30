// Functions of game/ai/movement/PlayerControls in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSReadWriteLock.h"
#include "BSTArray.h"
#include <stdint.h>
#include "BSSpinLock.h"
#include <intrin.h>
#include <emmintrin.h>
#include <stddef.h>
#include <float.h>
#include "MemoryManager.h"
#include <new>
#include "Setting.h"
#include <cstdint>
#include "BSScrapArray.h"
#include "BSHandleRefObject.h"
#include "NiPointer.h"
#include "shared/BGSObjectInstance.h"
#include "shared/BGSSaveLoadBuffer.h"
#include "shared/BSTArrayIterator.h"
#include "shared/Collector.h"
#include "shared/EntryManager.h"
#include "shared/FixedString.h"
#include "shared/FlagValue.h"
#include "shared/Form.h"
#include "shared/HandleOwner.h"
#include "shared/ManagedObject.h"
#include "shared/NiPtrElem.h"
#include "shared/NiRefObj.h"
#include "shared/Part.h"
#include "shared/PointerPair.h"
#include "shared/InputEvent.h"
#include "TESObjectREFR.h"
#include "BSTSingletonImplicit.h"
#include "shared/BGSEquipIndex.h"
#include "AIProcess.h"
#include "fields/PlayerControls.h"
#include "fields/PlayerCharacter.h"
#include "Actor.h"
#include "types/BGSAction.h"
#include "types/ControlMap.h"
#include "types/EquippedWeapon.h"
#include "TESForm.h"
#include "types/BGSEquipSlot.h"
#include "types/EquippedItemData.h"
#include "types/EquippedItem.h"
#include "BSFixedString.h"
#include "shared/BGSDefaultObjectManager.h"
#include "types/MenuModeChangeEvent.h"
#include "enums/BSContainer.h"
#include "enums/BSEventNotifyControl.h"
#include "enums/DEFAULT_OBJECT.h"
#include "enums/INPUT_DEVICE.h"
#include "enums/INPUT_EVENT_TYPE.h"
#include "enums/PLAYER_ACTION.h"
#include "enums/UserEvents.h"
#include "types/ActionInput.h"
#include "types/PlayerControls.h"

// @f4 0x140f421e0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_PlayerControls_lambda_3917b636_operator_call {
// Opaque entry of the global handle store.
struct HandleEntry;

// The store keeps its entry table 0x200 bytes into the global object.
extern HandleEntry* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_Streamer_RescheduleEntry_NiNode(void* table, void* entry, uint32_t key);

// Drops the handle held through the pointer to pointer when it is set.
bool PlayerControls_lambda_3917b636_operator_call(HandleOwner* owner, void** aHandle)
{
    void* entry = *aHandle;
    if (entry)
    {
        BSResource_Streamer_RescheduleEntry_NiNode((char*)BSTSingletonSDMBase_pinstanceS_BSModelDB + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace ns_PlayerControls_lambda_3917b636_operator_call

// @f4 0x140f42230  bsmain/BSQueuedResourceCollection.h:251
namespace ns_PlayerControls_lambda_4b841932_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool PlayerControls_lambda_4b841932_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_PlayerControls_lambda_4b841932_operator_call

// @f4 0x140f42290  game/ai/AIProcess.h:1380
namespace ns_PlayerControls_lambda_55013b95_operator_call {
struct Target;
void BSTArray_EquippedItem_BSScrapArrayAllocator_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int PlayerControls_lambda_55013b95_operator_call(Target** slot)
{
    BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*slot);
    return BSContainer::Continue;
}
}   // namespace ns_PlayerControls_lambda_55013b95_operator_call

// @f4 0x140f422c0  game/ai/AIProcess.h:1395
namespace ns_PlayerControls_lambda_7a8198e0_operator_call {
struct Target;
void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int PlayerControls_lambda_7a8198e0_operator_call(Target** slot)
{
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(*slot);
    return BSContainer::Continue;
}
}   // namespace ns_PlayerControls_lambda_7a8198e0_operator_call

// @f4 0x140f422e0  game/ai/movement/PlayerControls.cpp:201
namespace ns_SpellAttack_RegisterSink {
struct Object;
struct Owner;
Owner* SpellAttack_QEventSource(Object* object);
void BSTEventSource_SpellAttack_Event_RegisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void SpellAttack_RegisterSink(Object* apSink)
{
    BSTEventSource_SpellAttack_Event_RegisterSink(SpellAttack_QEventSource(apSink), apSink);
}
}   // namespace ns_SpellAttack_RegisterSink

// @f4 0x140f42310  game/ai/movement/PlayerControls.cpp:206
namespace ns_SpellAttack_UnregisterSink {
struct Object;
struct Owner;
Owner* SpellAttack_QEventSource(Object* object);
void BSTEventSource_SpellAttack_Event_UnregisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void SpellAttack_UnregisterSink(Object* apSink)
{
    BSTEventSource_SpellAttack_Event_UnregisterSink(SpellAttack_QEventSource(apSink), apSink);
}
}   // namespace ns_SpellAttack_UnregisterSink

// @f4 0x140f425e0  game/ai/movement/PlayerControls.cpp:254
namespace ns_PlayerControls_dtor {
class MenuOpenCloseEvent;
class MenuModeChangeEvent;
struct TESFurnitureEvent;
class UserEventEnabledEvent;
class QuickContainerStateEvent;

class BSInputEventReceiver {
public:
    virtual void Receive();
private:
    int receiverIndex;
};

template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink() throw() {}
    virtual void ProcessEvent();
};

void IMovementInterface_dtor(void*) throw();

class __declspec(novtable) IMovementPlayerControls {
public:
    virtual void SetMovement();
    ~IMovementPlayerControls() throw() {
        IMovementInterface_dtor(this);
    }
};

class PlayerControls;
extern PlayerControls* BSTSingletonSDMBase_pinstanceS_PlayerControls;

class PlayerControlsRegistration {
protected:
    ~PlayerControlsRegistration() throw() {
        BSTSingletonSDMBase_pinstanceS_PlayerControls = 0;
    }
};


struct MenuEventSources {
    unsigned char prefix[0x18];
    unsigned char openClose[0x58];
    unsigned char changeMode[8];
};

struct QuickContainerEventSource {
    unsigned char prefix[0x10];
    unsigned char events[8];
};

extern BSReadWriteLock nsPlayerControls_HeldStateHandlerArrayLock, nsPlayerControls_HandlerArrayLock;
extern MenuEventSources* BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;
extern void* BSTSingletonSDMBase_pinstanceS_BSInputEnableManager;
extern QuickContainerEventSource* BSTSingletonSDMBase_pinstanceS_EventSource_QuickContainerStateEvent;

void BSReadWriteLock_LockForWrite(BSReadWriteLock*);
void BSReadWriteLock_UnlockWrite(BSReadWriteLock*);
void BSTArrayBase_dtor(BSTArrayBase*) throw();
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator*) throw();

struct PlayerControlArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void Clear() {
        if (allocator.data) {
            allocator.Deallocate();
            base.size = 0;
        }
    }
    ~PlayerControlArray() throw() {
        Clear();
        BSTArrayBase_dtor(&base);
        BSTArrayHeapAllocator_dtor(&allocator);
    }
};

void BSTEventSource_QuickContainerStateEvent_UnregisterSink(void*, BSTEventSink<QuickContainerStateEvent>*);
void BSTEventSource_MenuModeChangeEvent_UnregisterSink(void*, BSTEventSink<MenuModeChangeEvent>*);
void BSTEventSource_MenuOpenCloseEvent_UnregisterSink(void*, BSTEventSink<MenuOpenCloseEvent>*);
void TESObjectREFR_Events_UnregisterForFurniture(BSTEventSink<TESFurnitureEvent>*);
void BSInputEnableManager_UnregisterForUserEventEnabled(void*, BSTEventSink<UserEventEnabledEvent>*);
void PlayerControls_UnregisterHandlers(PlayerControls*);

class PlayerControls : public BSInputEventReceiver,
                       public BSTEventSink<MenuOpenCloseEvent>,
                       public BSTEventSink<MenuModeChangeEvent>,
                       private PlayerControlsRegistration,
                       public BSTEventSink<TESFurnitureEvent>,
                       public BSTEventSink<UserEventEnabledEvent>,
                       public IMovementPlayerControls,
                       public BSTEventSink<QuickContainerStateEvent> {
public:
    virtual ~PlayerControls() throw();
    virtual void Receive();
    virtual void ProcessEvent();
    virtual void SetMovement();

private:
    unsigned char inputState[0x50];
    PlayerControlArray handlers;
    PlayerControlArray pending;
    unsigned char controlData[0x100];
    PlayerControlArray menuHandlers;
};

PlayerControls::~PlayerControls() throw()
{
    PlayerControls_UnregisterHandlers(this);

    BSReadWriteLock_LockForWrite(&nsPlayerControls_HeldStateHandlerArrayLock);
    pending.Clear();
    BSReadWriteLock_UnlockWrite(&nsPlayerControls_HeldStateHandlerArrayLock);

    BSReadWriteLock_LockForWrite(&nsPlayerControls_HandlerArrayLock);
    handlers.Clear();
    BSReadWriteLock_UnlockWrite(&nsPlayerControls_HandlerArrayLock);

    QuickContainerEventSource* quickContainer = BSTSingletonSDMBase_pinstanceS_EventSource_QuickContainerStateEvent;
    if (quickContainer)
        BSTEventSource_QuickContainerStateEvent_UnregisterSink(&quickContainer->events, this);

    BSTEventSource_MenuModeChangeEvent_UnregisterSink(&BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer->changeMode, this);
    BSTEventSource_MenuOpenCloseEvent_UnregisterSink(&BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer->openClose, this);
    TESObjectREFR_Events_UnregisterForFurniture(this);
    BSInputEnableManager_UnregisterForUserEventEnabled(BSTSingletonSDMBase_pinstanceS_BSInputEnableManager, this);
}
}   // namespace ns_PlayerControls_dtor

// @f4 0x140f42820  game/ai/movement/PlayerControls.cpp:2730
namespace ns_PlayerControls_ProcessEvent_MenuOpenCloseEvent {
struct BSFixedString
{
    const char* data;
};

struct ToggleRunHandler
{
    const char* name;
    uint8_t InputEventHandlingEnabled;
};

struct ButtonEvent
{
    void** vtable;
    int32_t eDevice;
    int32_t _DeviceID;
    int32_t eEventType;
    uint64_t pNext;
    int32_t uiTimeCode;
    int32_t eHandled;
    BSFixedString name;
    int32_t iIDCode;
    uint8_t bDisabled;
    uint64_t field38;
};

struct ActivateHandler
{
    virtual void unk00();
    virtual void ShouldHandleEvent();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void dispatch(ButtonEvent* event);
};

struct PlayerControls
{
    uint8_t field00[0x78];
    uint8_t field78;
    uint8_t field79[0x18f];
    ToggleRunHandler* pToggleRunHandler;
    ActivateHandler* pActivateHandler;

    int ProcessEvent(const ToggleRunHandler& arEvent, void* source);
};

extern void* pPlayer_2;
extern void* BSTSingletonSDMBase_pinstanceS_PlayerControls;
extern uint32_t BSFixedString_QEmptyString_local_static_guard;
extern BSFixedString BSFixedString_QEmptyString_empty;
extern const char str_empty[];
extern char atexit_BSFixedString_QEmptyString_empty[];
extern void* IDEvent_vftable[];
extern void* ButtonEvent_vftable[];

extern "C" BSFixedString* InterfaceStrings_QDialogueMenu();
extern "C" bool Actor_GetWantSprinting(void* actor);
extern "C" void PlayerControls_DoAction(void* controls, int32_t action, int32_t priority);
extern "C" void atexit_atonexit(void* cleanup);
extern "C" void* UserEvents_QForceRelease();
extern "C" BSFixedString* InterfaceStrings_QSitWaitMenu();
extern "C" void BSFixedString_ctor_char(BSFixedString* string, const char* text);
extern "C" void BSFixedString_ctor_2(BSFixedString* string, const BSFixedString* other);
extern "C" void BSFixedString_operator_assign(BSFixedString* string, const void* value);
extern "C" void BSFixedString_dtor(BSFixedString* string);

// src: PC_PDB_2019 0x140f42820
int PlayerControls::ProcessEvent(const ToggleRunHandler& arEvent, void*)
{
    BSFixedString* dialogueMenu = InterfaceStrings_QDialogueMenu();
    if (arEvent.name == dialogueMenu->data && arEvent.InputEventHandlingEnabled != 0)
    {
        if (Actor_GetWantSprinting(pPlayer_2))
            PlayerControls_DoAction(BSTSingletonSDMBase_pinstanceS_PlayerControls, DO_ACTION_SPRINT_STOP, ActionInput::AP_TRY);

        field78 = 0;

        ButtonEvent releaseEvent;
        releaseEvent.vtable = IDEvent_vftable;

        uint32_t state = BSFixedString_QEmptyString_local_static_guard;

        releaseEvent.eDevice = ID_NONE;
        releaseEvent._DeviceID = 0;
        releaseEvent.eEventType = IET_NONE;
        releaseEvent.pNext = 0;
        releaseEvent.uiTimeCode = -1;
        releaseEvent.eHandled = 0;

        if (!(state & 1))
        {
            BSFixedString_QEmptyString_local_static_guard = state | 1;
            BSFixedString_ctor_char(&BSFixedString_QEmptyString_empty, str_empty);
            atexit_atonexit(atexit_BSFixedString_QEmptyString_empty);
        }

        BSFixedString_ctor_2(&releaseEvent.name, &BSFixedString_QEmptyString_empty);

        releaseEvent.vtable = ButtonEvent_vftable;
        releaseEvent.iIDCode = -1;
        releaseEvent.bDisabled = 0;
        releaseEvent.field38 = 0;
        releaseEvent.eEventType = IET_BUTTON;

        void* releaseName = UserEvents_QForceRelease();
        BSFixedString_operator_assign(&releaseEvent.name, releaseName);
        pActivateHandler->dispatch(&releaseEvent);
        BSFixedString_dtor(&releaseEvent.name);
    }

    BSFixedString* sitWaitMenu = InterfaceStrings_QSitWaitMenu();
    if (arEvent.name == sitWaitMenu->data)
        pToggleRunHandler->InputEventHandlingEnabled = (arEvent.InputEventHandlingEnabled == 0);
    return Continue;
}
}   // namespace ns_PlayerControls_ProcessEvent_MenuOpenCloseEvent

// @f4 0x140f42980  game/ai/movement/PlayerControls.cpp:364
namespace ns_PlayerControls_ProcessEvent_MenuModeChangeEvent {
uint64_t PlayerControls_SetupHeldStatesForForceRelease(uint64_t);

uint32_t PlayerControls_ProcessEvent_MenuModeChangeEvent(uint64_t self, const MenuModeChangeEvent* arEvent)
{
    const uint8_t value1 = arEvent->bEnteringMenuMode;
    if (!(value1 == 0)) {
        PlayerControls_SetupHeldStatesForForceRelease((self + 0xffffffffffffffe8ULL));
        return Continue;
    }
    *reinterpret_cast<uint8_t*>(self + 0x74) = 1;
    return Continue;
}
}   // namespace ns_PlayerControls_ProcessEvent_MenuModeChangeEvent

// @f4 0x140f429b0  game/ai/movement/PlayerControls.cpp:2795
namespace ns_PlayerControls_ProcessEvent_TESFurnitureEvent {
extern uint64_t pPlayer_2;

uint32_t PlayerControls_ProcessEvent_TESFurnitureEvent(uint64_t self, uint64_t arEvent)
{
    const uint64_t value1 = pPlayer_2;
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arEvent);
    if (!(value2 != value1)) {
        const uint32_t value3 = *reinterpret_cast<const uint32_t*>(arEvent + 0x10);
        if (!(value3 != 0)) {
            *reinterpret_cast<uint8_t*>(self + 0x68) = static_cast<uint8_t>(0);
            return Continue;
        }
        return Continue;
    }
    return Continue;
}
}   // namespace ns_PlayerControls_ProcessEvent_TESFurnitureEvent

// @f4 0x140f429e0  game/ai/movement/PlayerControls.cpp:2807
namespace ns_PlayerControls_ProcessEvent_UserEventEnabledEvent {
extern "C" void PlayerControls_DoAction(void* self, int a, int b);

extern "C" int PlayerControls_ProcessEvent_UserEventEnabledEvent(void* self, uint8_t* arEvent)
{
    if ((arEvent[4] & 1) != 0 && (arEvent[0] & 1) == 0) {
        PlayerControls_DoAction(reinterpret_cast<uint8_t*>(self) - 0x28, DO_ACTION_SPRINT_STOP, ActionInput::AP_TRY);
        *(reinterpret_cast<uint8_t*>(self) + 0x60) = 0;
    }
    return Continue;
}
}   // namespace ns_PlayerControls_ProcessEvent_UserEventEnabledEvent

// @f4 0x140f42a20  game/ai/movement/PlayerControls.cpp:2764
namespace ns_PlayerControls_ProcessEvent_QuickContainerStateEvent {

void BSReadWriteLock_LockForRead(BSReadWriteLock* lock) throw();  // BSReadWriteLock::LockForRead
void BSReadWriteLock_UnlockRead(BSReadWriteLock* lock) throw();  // BSReadWriteLock::UnlockRead

// src: modding community (BSAutoReadLock: locks for reading for its lifetime)
struct BSAutoReadLock {
    explicit BSAutoReadLock(BSReadWriteLock* lock) : lock(lock) { BSReadWriteLock_LockForRead(lock); }
    ~BSAutoReadLock()
    {
        if (lock) {
            BSReadWriteLock_UnlockRead(lock);
        }
    }

    BSReadWriteLock* lock;
};

// src: reasoned layout from this function: a player input handler (the flag at +0x18 the event sets)
struct ControlsInputHandlerView {
    uint8_t unk00[0x18];
    bool enabled;  // 18
};

// src: reasoned layout from this function: the event (its byte at +0xB8)
struct QuickContainerStateEvent {
    uint8_t unk00[0xb8];
    bool OptionalValue_hasValue;  // B8
};

extern BSReadWriteLock nsPlayerControls_HeldStateHandlerArrayLock;  // guards the player's input handlers

// src: RTTI (.?AVPlayerControls@@); fields from this function
struct PlayerControls {
    void* vtable;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    ControlsInputHandlerView** handlers;  // 58 (BSTArray data)
    uint32_t Data_PrevMoveVec_y;             // 60
    uint32_t Data_PrevLookVec_x;
    uint32_t Data_PrevLookVec_y;                // 68
};

// src: modding community (BSTEventSink::ProcessEvent, slot 1) and RTTI (PlayerControls). Under the handlers' read
// lock, sets every input handler's flag at +0x18 from the event; continues the event (0).
int ProcessEvent(PlayerControls* controls, const QuickContainerStateEvent& arEvent, void* source)
{
    bool enable = arEvent.OptionalValue_hasValue;
    BSAutoReadLock locker(&nsPlayerControls_HeldStateHandlerArrayLock);
    ControlsInputHandlerView** it = controls->Data_PrevLookVec_y == 0 ? 0 : controls->handlers;
    ControlsInputHandlerView** end = controls->Data_PrevLookVec_y == 0 ? 0 : controls->handlers + controls->Data_PrevLookVec_y;
    for (; it != end; ++it) {
        (*it)->enabled = enable;
    }
    return Continue;
}
}   // namespace ns_PlayerControls_ProcessEvent_QuickContainerStateEvent

// @f4 0x140f42b80  game/ai/movement/PlayerControls.cpp:715
// Tests the global object's state.  src: reasoned name
extern "C" bool BSInputDeviceManager_IsGamepadConnected(void* object);

// The global object the test runs against.  src: reasoned name
extern "C" void* BSTSingletonSDMBase_pinstanceS_BSInputDeviceManager;

// The holder consulted when the global test fails.  src: reasoned name
struct TestHolder {
    char pad89[0x89];
    uint8_t flag;  // +0x89
};

// True when the global object reports the state or the holder's flag is set.
bool PlayerControls_QIsRunning(TestHolder* self)
{
    return BSInputDeviceManager_IsGamepadConnected(BSTSingletonSDMBase_pinstanceS_BSInputDeviceManager) || self->flag != 0;
}

// @f4 0x140f42bc0  game/ai/movement/PlayerControls.cpp:723
namespace ns_PlayerControls_ClearLerpGraph {
// src: PC_PDB_2019 0x140f42bc0

class PlayerControls {
public:
    enum LERP_GRAPH {
        LERP_GRAPH_0 = 0,
        LERP_GRAPH_1 = 1,
        LERP_GRAPH_2 = 2
    };

#pragma pack(push, 4)
    struct Point {
        union {
            struct {
                float x;
                float y;
            };
            uint64_t raw;
        };
    };

    struct LerpGraph {
        Point m_points[10];
    };
#pragma pack(pop)

    uint32_t m_unk0[48];
    uint32_t m_graphCounts[3];
    LerpGraph m_graphs[3];

    void ClearLerpGraph(LERP_GRAPH aGraph);
};

void PlayerControls::ClearLerpGraph(LERP_GRAPH aeGraphID) {
    if ((uint32_t)aeGraphID > ::PlayerControls::LG_LOOKING) {
        aeGraphID = LERP_GRAPH_0;
    }

    m_graphCounts[aeGraphID] = 1;
    Point* pts = m_graphs[aeGraphID].m_points;
    for (int i = 1; i < 10; ++i) {
        pts[i].raw = 0x7f7fffff7f7fffffULL;
    }
    pts[0].raw = 0;
    pts[m_graphCounts[aeGraphID]].x = 1.0f;
    pts[m_graphCounts[aeGraphID]].y = 1.0f;
}
}   // namespace ns_PlayerControls_ClearLerpGraph

// @f4 0x140f42c50  game/ai/movement/PlayerControls.cpp:808
struct CurvePoint {
    float x;
    float y;
};

struct CurveTable {
    char unk00[0xc0];
    unsigned int pointCount[3];
    CurvePoint points[3][10];

    bool AddPoint(int curve, float x, float y);
};

// src: reasoned name (appends a point and keeps a (1,1) end sentinel)
bool CurveTable::AddPoint(int curve, float x, float y)
{
    if ((unsigned int)curve > 2)
        curve = 0;
    CurvePoint* row = points[curve];
    if (pointCount[curve] + 1 < 10) {
        row[pointCount[curve]].x = x;
        row[pointCount[curve]].y = y;
        ++pointCount[curve];
        row[pointCount[curve]].x = 1.0f;
        row[pointCount[curve]].y = 1.0f;
        return true;
    }
    return false;
}

// @f4 0x140f42cd0  game/ai/movement/PlayerControls.cpp:842
struct CurveSample {
    float input, output;
};

struct SampleTable {
    char controlState[0xc0];
    unsigned segmentCount[3];
    CurveSample samples[3][10];
};

float PlayerControls_GetLerpGraphValue(const SampleTable& table, int channel, float input)
{
    if (static_cast<unsigned>(channel) > 2)
        channel = 0;
    const CurveSample* samples = table.samples[channel];
    unsigned count = table.segmentCount[channel];
    float value = 0.0f;
    bool found = false;
    for (unsigned i = 0; i < count && !found; ++i) {
        float low = samples[i].input;
        if (input >= low && !(input > samples[i + 1].input)) {
            float startValue = samples[i].output;
            float fraction = (input - low) / (samples[i + 1].input - low);
            value = fraction * (samples[i + 1].output - startValue) + startValue;
            found = true;
        }
    }
    return value;
}

// @f4 0x140f42ef0  game/ai/movement/PlayerControls.cpp:2404
namespace ns_PlayerControls_CanPerformAction {
// Private types until the shared headers define them.
enum DEFAULT_OBJECT { DEFAULT_OBJECT_NONE = 0 };

class BSFixedString {
public:
    const char* data;
    BSFixedString() throw();
    ~BSFixedString() throw();
};


class ActionInput {
public:
    enum ACTIONPRIORITY { PRIORITY_NONE = 0 };
    struct Data {
        float value;
    };
protected:
    ActionInput(ACTIONPRIORITY priority, TESObjectREFR* source, BGSAction* action, TESObjectREFR* target, Data data) throw();
public:
    virtual ~ActionInput() throw();
    char body[0x20];
};

struct ActionStrings {
    BSFixedString eventName;
    BSFixedString targetName;
    int stateA;
    long long extraA;
    long long extraB;
    int stateB;
    int reserved;
    int enabled;
    ActionStrings() : stateA(0), extraA(0), extraB(0), stateB(0), enabled(1) {}
};

struct BGSActionData : ActionInput, ActionStrings {
    BGSActionData(ActionInput::ACTIONPRIORITY priority, TESObjectREFR* source, BGSAction* action, TESObjectREFR* target, ActionInput::Data data)
        : ActionInput(priority, source, action, target, data) {}
    virtual ~BGSActionData() {}
};

struct TESActionData : BGSActionData {
    TESActionData(ActionInput::ACTIONPRIORITY priority, TESObjectREFR* source, BGSAction* action, TESObjectREFR* target, ActionInput::Data data)
        : BGSActionData(priority, source, action, target, data) {}
    virtual bool DoIt() throw();
};

extern TESObjectREFR* pPlayer_2;
namespace AnimationSystemUtils {
bool WillEventChangeState(const TESObjectREFR& ref, const BSFixedString& evt) throw();
}

struct PlayerControls {
    bool CanPerformAction(DEFAULT_OBJECT aeAction) const;
};

// src: PC_PDB_2019 0x140f42ef0
bool PlayerControls::CanPerformAction(DEFAULT_OBJECT aeAction) const {
    BGSDefaultObjectManager& manager = BSTSingletonImplicit<BGSDefaultObjectManager>::QInstance();
    BGSAction* action = manager.objects[aeAction];
    ActionInput::Data data = {0.0f};
    TESActionData actionData(static_cast<ActionInput::ACTIONPRIORITY>(2), pPlayer_2, action, 0, data);
    bool result = false;
    if (actionData.DoIt())
        result = AnimationSystemUtils::WillEventChangeState(*pPlayer_2, actionData.eventName);
    return result;
}
}   // namespace ns_PlayerControls_CanPerformAction

// @f4 0x140f435a0  game/ai/movement/PlayerControls.cpp:382
namespace ns_PlayerControls_SetupHeldStatesForForceRelease {
// The lock that guards the pending list.  src: reasoned name
extern "C" BSSpinLock nsPlayerControls_HeldStateHandlerArrayLock;

// Takes the spin lock.  src: traced callee
extern "C" void BSReadWriteLock_LockForRead(BSSpinLock* pLock);
// Releases the spin lock.  src: traced callee
extern "C" void BSReadWriteLock_UnlockRead(BSSpinLock* pLock);

// One queued entry: the pending flag at +0x20 and the touched flag at +0x21.
// src: reasoned name
struct PendingEntry {
    uint8_t m_pad00[0x20];
    uint8_t m_uc20;  // +0x20
    uint8_t m_uc21;  // +0x21
};

// The owner of the list.  src: reasoned name
struct PlayerControls {
    uint8_t m_pad000[0x8d];
    uint8_t Data_bSetupHeldStatesForRelease;             // +0x08d
    uint8_t m_pad8e[0x1a];      // +0x08e
    PendingEntry** HeldStateHandlersA_pBuffer;      // +0x0a8
    uint8_t m_padB0[0x08];      // +0x0b0
    uint32_t HeldStateHandlersA_iSize;            // +0x0b8
    uint8_t m_padBC[0x194];     // +0x0bc
    uint8_t bNotifyingHandlers;            // +0x250
    void SetupHeldStatesForForceRelease();
};

// Marks every queued entry that is pending as touched.
// src: reasoned name
void PlayerControls::SetupHeldStatesForForceRelease()
{
    if (bNotifyingHandlers == 0)
    {
        BSSpinLock* pLock = &nsPlayerControls_HeldStateHandlerArrayLock;
        BSReadWriteLock_LockForRead(pLock);

        PendingEntry** pEnd = NULL;
        PendingEntry** pBegin = NULL;
        if (HeldStateHandlersA_iSize != 0)
            pBegin = HeldStateHandlersA_pBuffer;
        if (HeldStateHandlersA_iSize != 0)
            pEnd = HeldStateHandlersA_pBuffer + HeldStateHandlersA_iSize;

        for (PendingEntry** p = pBegin; p != pEnd; ++p)
        {
            PendingEntry* pEntry = *p;
            if (pEntry->m_uc20 != 0)
                pEntry->m_uc21 = 1;
        }

        BSReadWriteLock_UnlockRead(pLock);
        return;
    }

    Data_bSetupHeldStatesForRelease = 1;
}
}   // namespace ns_PlayerControls_SetupHeldStatesForForceRelease

// @f4 0x140f437a0  game/ai/movement/PlayerControls.cpp:2786
struct PlayerControls_ClearTogglePOV_Data
{
    uint8_t  unk00[0x30];
    uint8_t  value;  // 0x30
    uint8_t  value2; // 0x31
};

// Reasoned: clears the flag at 0x8a and the data's value (0x238 -> 0x30).
struct PlayerControls_ClearTogglePOV_Object
{
    void PlayerControls_ClearTogglePOV();

    uint8_t             unk000[0x8a];
    bool                flag; // 0x8a
    uint8_t             unk08B[0x1ad];
    PlayerControls_ClearTogglePOV_Data* data; // 0x238
};

void PlayerControls_ClearTogglePOV_Object::PlayerControls_ClearTogglePOV()
{
    PlayerControls_ClearTogglePOV_Data* d = data;
    flag = false;
    if (d)
    {
        d->value = 0;
        d->value2 = 0;
    }
}

// @f4 0x140f437d0  game/ai/movement/PlayerControls.cpp:568
namespace ns_PlayerControls_SetCameraAutoRotation {
struct PlayerControls;

struct PlayerControls
{
	char pad00[0x254];
	float CameraAutoRotationX;
	float CameraAutoRotationY;
    void SetCameraAutoRotation(float afArg1, float afArg2);
};

void PlayerControls::SetCameraAutoRotation(float aDirectionX, float aDirectionY)
{
	CameraAutoRotationX = aDirectionX;
	CameraAutoRotationY = aDirectionY;
}
}   // namespace ns_PlayerControls_SetCameraAutoRotation

// @f4 0x140f43bf0  game/ai/movement/PlayerControls.cpp:2820
namespace ns_PlayerControls_ResetRightAttackHeldSeconds {
// The part's setting at +0x60.  src: reasoned name
struct AttackBlockHandler {
    char unknown000[0x60];
    uint32_t setting;
};

// An object with an optional part at +0x220.  src: reasoned name
struct PlayerControls {
    char unknown000[0x220];
    AttackBlockHandler* pAttackHandler;

    void PlayerControls_ResetRightAttackHeldSeconds();
};

// Sets the part's setting to 3212836864, if there is a part.
void PlayerControls::PlayerControls_ResetRightAttackHeldSeconds()
{
    if (pAttackHandler)
        pAttackHandler->setting = 3212836864;
}
}   // namespace ns_PlayerControls_ResetRightAttackHeldSeconds

// @f4 0x140f43c10  game/ai/movement/PlayerControls.cpp:2827
namespace ns_PlayerControls_GetRightAttackHeldSeconds {
// src: reasoned name
struct Member {
    char unknown000[1];
};

// The part's value at +0x60.  src: reasoned name
struct AttackBlockHandler {
    char unknown000[0x60];
    float value;
};

// An object with an optional part at +0x220.  src: reasoned name
struct PlayerControls {
    char unknown000[0x220];
    AttackBlockHandler* part;

    float PlayerControls_GetRightAttackHeldSeconds() const;
};

// The part's value, or the default when there is no part.
float PlayerControls::PlayerControls_GetRightAttackHeldSeconds() const
{
    return part ? part->value : -1.0f;
}
}   // namespace ns_PlayerControls_GetRightAttackHeldSeconds

// @f4 0x140f43c40  game/ai/movement/PlayerControls.cpp:2833
namespace ns_PlayerControls_GetRightAttackLastHeldSeconds {
// src: reasoned name
struct Member {
    char unknown000[1];
};

// The part's value at +0x64.  src: reasoned name
struct AttackBlockHandler {
    char unknown000[0x64];
    float value;
};

// An object with an optional part at +0x220.  src: reasoned name
struct PlayerControls {
    char unknown000[0x220];
    AttackBlockHandler* part;

    float PlayerControls_GetRightAttackLastHeldSeconds() const;
};

// The part's value, or the default when there is no part.
float PlayerControls::PlayerControls_GetRightAttackLastHeldSeconds() const
{
    return part ? part->value : -1.0f;
}
}   // namespace ns_PlayerControls_GetRightAttackLastHeldSeconds

// @f4 0x140f43c70  game/ai/movement/PlayerControls.cpp:2839
// src: REASONED checks for a nonzero member only if the outer pointer is present.
bool HasOptionalByteAt220Offset73(const uint8_t* const* fields) {
    const uint8_t* values = fields[68];
    if (values && values[115]) {
        return true;
    }
    return false;
}

// @f4 0x140f43c90  game/ai/movement/PlayerControls.cpp:2845
// src: REASONED checks for a nonzero member only if the outer pointer is present.
bool HasOptionalByteAt220Offset72(const uint8_t* const* fields) {
    const uint8_t* values = fields[68];
    if (values && values[114]) {
        return true;
    }
    return false;
}

// @f4 0x140f43cb0  game/ai/movement/PlayerControls.cpp:2656
namespace ns_PlayerControls_RegisterActor {
typedef BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> HeapAllocatorFunctor;

// The engine's heap-backed array of handles.  src: reasoned name
class IdArray : public BSTArrayHeapAllocator {
public:
    BSTArrayBase base;    // 0x10

    inline void Append(uint32_t const& id)
    {
        HeapAllocatorFunctor allocator(this);
        uint32_t index = base.AddUninitialized(allocator, capacity, sizeof(uint32_t));
        if (index != UINT32_MAX)
        {
            uint32_t* slot = static_cast<uint32_t*>(data) + index;
            if (slot)
                *slot = id;
        }
    }
};

void BSSpinLock_Lock(BSSpinLock* lock, uint32_t spins);

// Holds the handles of one collection.  src: reasoned name
class PlayerControls {
public:
    uint8_t unk0000[0x1C0];   // 0x000, fields this function does not touch
    IdArray ActionInterestedActorA;              // 0x1C0
    BSSpinLock lock;          // 0x1D8
public:
    void RegisterActor(uint32_t const& id);
};

// Holds the spin lock for the length of one operation.  src: reasoned name
class LockScope {
public:
    BSSpinLock* lock;

    inline void Enter(BSSpinLock& target)
    {
        lock = &target;
        BSSpinLock_Lock(lock, 0);
    }

    inline void Leave()
    {
        if (lock)
        {
            long* count = (long*)&lock->lockCount;
            long depth = *count;
            long remaining = depth - 1;
            if (remaining == 0)
            {
                lock->owningThread = static_cast<uint32_t>(remaining);
                _mm_mfence();
                _InterlockedCompareExchange(count, remaining, depth);
            }
            else
            {
                _InterlockedDecrement(count);
            }
        }
    }
};

void PlayerControls::RegisterActor(uint32_t const& arHandle)
{
    LockScope scope;
    scope.Enter(lock);
    ActionInterestedActorA.Append(arHandle);
    scope.Leave();
}
}   // namespace ns_PlayerControls_RegisterActor

// @f4 0x140f43e60  game/ai/movement/PlayerControls.cpp:2676
namespace ns_PlayerControls_SaveGame {
// src: PC_PDB_2019 0x140f43e60 (function name, parameter and local names)
// src: PDB 1.10.155 (class, member, method and parameter names, bases, layouts, the save helpers' layering)

// src: PDB 1.10.155 (members, the virtual destructor, SaveDataEndian, ExpandBuffer, the SaveData overload used here
// and SaveSimpleData, with their parameters); SaveData writes a value of its own size directly and hands any other
// size to SaveDataEndian, and SaveSimpleData grows the buffer when needed, as the game's own copies of them do
// (SaveData for bool 0x140006c00, SaveSimpleData<bool> 0x140002410)
class BGSSaveGameBuffer
{
public:
    virtual ~BGSSaveGameBuffer();

    void SaveDataEndian(const void* apData, unsigned int auiSize, unsigned int auiElementSize,
                        unsigned int aiUnusuedMetaDataArg);

    void SaveData(const bool* apData, unsigned int auiSize, unsigned int aiUnusuedMetaDataArg)
    {
        if (auiSize == sizeof(bool))
            SaveSimpleData(*apData);
        else
            SaveDataEndian(apData, auiSize, sizeof(bool), aiUnusuedMetaDataArg);
    }

    template <class T>
    void SaveSimpleData(T aData)
    {
        unsigned int newPosition = iBufferPosition + sizeof(T);
        if (newPosition > iBufferSize)
            ExpandBuffer(newPosition);
        *(Buffer.pBuffer + iBufferPosition) = aData;
        iBufferPosition = newPosition;
    }

protected:
    void ExpandBuffer(unsigned int);

    BGSSaveLoadBuffer Buffer;
    unsigned int iBufferSize;
    unsigned int iBufferPosition;
};

// src: PDB 1.10.155 (the virtual destructor, member; the size, 0x28)
class HeldStateHandler
{
public:
    virtual ~HeldStateHandler();

    uint8_t unknown008[0x18];
    bool bHeldStateActive;
    uint8_t unknown021[0x7];
};

// src: PDB 1.10.155 (base)
struct SprintHandler : public HeldStateHandler
{
};

// src: PDB 1.10.155 (base)
struct AttackBlockHandler : public HeldStateHandler
{
};

// src: PDB 1.10.155 (base)
struct RunHandler : public HeldStateHandler
{
};

// src: PDB 1.10.155 (members, SaveGame; the size, 0x260)
class PlayerControls
{
public:
    void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const;

private:
    uint8_t unknown000[0x1F0];
    SprintHandler* pSprintHandler;
    uint8_t unknown1f8[0x28];
    AttackBlockHandler* pAttackHandler;
    RunHandler* pRunHandler;
    uint8_t unknown230[0x30];
};

// Saves whether the sprint, attack and run inputs are held. The metadata argument is unused by these writes and the
// game's code shows no value for it: written 0.
void PlayerControls::SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const
{
    bool bflag = pSprintHandler->bHeldStateActive;
    apSaveGameBuffer->SaveData(&bflag, sizeof(bflag), 0);
    bflag = pAttackHandler->bHeldStateActive;
    apSaveGameBuffer->SaveData(&bflag, sizeof(bflag), 0);
    bflag = pRunHandler->bHeldStateActive;
    apSaveGameBuffer->SaveData(&bflag, sizeof(bflag), 0);
}
}   // namespace ns_PlayerControls_SaveGame

// @f4 0x140f43f30  game/ai/movement/PlayerControls.cpp:2691
namespace ns_PlayerControls_LoadGame {
uint64_t BGSLoadGameBuffer_LoadDataEndian(uint64_t, uint64_t, uint32_t, uint32_t);
class HeldStateHandler {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual void ReservedSlot9() = 0;
    virtual void ReservedSlot10() = 0;
    virtual uint64_t SetHeldStateActive(uint32_t) = 0;
};
class AttackBlockHandler {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual void ReservedSlot9() = 0;
    virtual void ReservedSlot10() = 0;
    virtual uint64_t SetHeldStateActive(uint32_t) = 0;
};
class DispatchInterface_85 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual void ReservedSlot9() = 0;
    virtual void ReservedSlot10() = 0;
    virtual uint64_t SetHeldStateActive(uint32_t) = 0;
};
uint64_t PlayerControls_SetupHeldStatesForForceRelease(uint64_t);

uint64_t PlayerControls_LoadGame(uint64_t self, uint64_t apLoadGameBuffer)
{
    uint8_t outputValue1;
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, reinterpret_cast<uintptr_t>(&outputValue1), 1, 1);
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(self + 0x1f0);
    const uint8_t value3 = outputValue1;
    reinterpret_cast<HeldStateHandler*>(value2)->SetHeldStateActive(static_cast<uint32_t>(value3));
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, reinterpret_cast<uintptr_t>(&outputValue1), 1, 1);
    const uint64_t value7 = *reinterpret_cast<const uint64_t*>(self + 0x220);
    const uint8_t value8 = outputValue1;
    reinterpret_cast<AttackBlockHandler*>(value7)->SetHeldStateActive(static_cast<uint32_t>(value8));
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, reinterpret_cast<uintptr_t>(&outputValue1), 1, 1);
    const uint64_t value12 = *reinterpret_cast<const uint64_t*>(self + 0x228);
    const uint8_t value13 = outputValue1;
    reinterpret_cast<DispatchInterface_85*>(value12)->SetHeldStateActive(static_cast<uint32_t>(value13));
    const uint64_t callResult7 = PlayerControls_SetupHeldStatesForForceRelease(self);
    return callResult7;
}
}   // namespace ns_PlayerControls_LoadGame

// @f4 0x140f43fe0  game/ai/movement/PlayerControls.cpp:2710
// PlayerControls_FinishLoadGame: sets a bool flag at far offset 0x8c.
// src: reasoned â€” immediate byte store to an unknown owner (Q4).
void PlayerControls_FinishLoadGame(void* self) { ((fields::PlayerControls *)self)->Data_bCheckHeldStates = true; }

// @f4 0x140f43ff0  game/ai/movement/PlayerControls.cpp:2719
namespace ns_PlayerControls_Revert {
struct PlayerControls;
class SprintHandler;
class AttackBlockHandler;
class RunHandler;

struct PlayerControls
{
	char pad00[0x1f0];
	SprintHandler* pSprintHandler;
	char pad1f8[0x28];
	AttackBlockHandler* pAttackHandler;
	RunHandler* pRunHandler;
    void Revert();
};

class SprintHandler
{

public:
	virtual void V0();
	virtual void ShouldHandleEvent();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual void V6();
	virtual void V7();
	virtual void V8();
	virtual void PerFrameUpdate();
	virtual void UpdateHeldStateActive();
	virtual void SetHeldStateActive(unsigned int);
};

class AttackBlockHandler
{

public:
	virtual void V0();
	virtual void ShouldHandleEvent();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual void V6();
	virtual void V7();
	virtual void V8();
	virtual void PerFrameUpdate();
	virtual void UpdateHeldStateActive();
	virtual void SetHeldStateActive(unsigned int);
};

class RunHandler
{

public:
	virtual void V0();
	virtual void ShouldHandleEvent();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual void V6();
	virtual void V7();
	virtual void V8();
	virtual void PerFrameUpdate();
	virtual void UpdateHeldStateActive();
	virtual void SetHeldStateActive(unsigned int);
};

void PlayerControls::Revert()
{
	pSprintHandler->SetHeldStateActive(0);
	pAttackHandler->SetHeldStateActive(0);
	pRunHandler->SetHeldStateActive(0);
}
}   // namespace ns_PlayerControls_Revert

// @f4 0x140f44040  game/ai/movement/PlayerControls.cpp:748
namespace ns_PlayerControls_InitLerpGraph {
extern int FormatTextBuffer(char*, size_t, const char*, ...);
extern "C" __declspec(dllimport) int __cdecl _stricmp(const char*, const char*);
extern char pcsettingNameA[512];
extern const char* LerpGraphConfigNameA[3];
struct Setting {
    virtual ~Setting();
    union { int i; float f; const char* text; } value;
    const char* name;
};
struct SettingNode {
    Setting* item;
    SettingNode* next;
    Setting* find(const char* key) {
        Setting* setting = 0;
        for (SettingNode* node = this; node && (node->next || node->item); node = node->next) {
            setting = node->item;
            if (_stricmp(setting->name, key) == 0)
                break;
            setting = 0;
        }
        return setting;
    }
};
extern MemoryManager MemoryManager_Instance_cbuffer;
extern unsigned MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(MemoryManager*, unsigned*);
extern void* MemoryManager_Allocate(MemoryManager*, size_t, size_t, bool);
extern char INISettingCollection_vftable;
struct INISettingCollection {
    const void* methods;
    char path[260];
    void* handle;
    SettingNode settings;
    INISettingCollection() : handle(0) {
        path[0] = 0;
        settings.item = 0;
        settings.next = 0;
        methods = &INISettingCollection_vftable;
    }
    static void* operator new(size_t size) throw() {
        if (MemoryManager_Instance_uiinitFence != 2) MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, size, 0, false);
    }
    static void operator delete(void*);
    static INISettingCollection* GetSingleton();
};
extern INISettingCollection* SettingT_INISettingCollection_pCollection;
extern void SettingT_INISettingCollection_InitCollection();
inline INISettingCollection* INISettingCollection::GetSingleton() {
    if (!SettingT_INISettingCollection_pCollection) SettingT_INISettingCollection_pCollection = new INISettingCollection;
    return SettingT_INISettingCollection_pCollection;
}
struct ControlGraph {
    float coordinates[20];
    float& x(unsigned i) { return coordinates[static_cast<size_t>(i) * 2]; }
    float& y(unsigned i) { return coordinates[static_cast<size_t>(i) * 2 + 1]; }
};
struct PlayerControls {
    char inputReceiverAndEventSinks[0x44];
    char controlsData[0x4c];
    struct HandlerList {
        void** entries;
        unsigned capacity, allocatorState, size;
    } handlers, heldStateHandlers;
    unsigned topGraphPoint[3];
    ControlGraph graphPoints[3];
    void ResetControlGraph(int graph) {
        if (static_cast<unsigned>(graph) > 2) graph = 0;
        ControlGraph& values = graphPoints[graph];
        topGraphPoint[graph] = 1;
        for (unsigned i = 0; i < 20; ++i)
            values.coordinates[i] = FLT_MAX;
        values.x(0) = values.y(0) = 0.0f;
        values.x(topGraphPoint[graph]) = 1.0f;
        values.y(topGraphPoint[graph]) = 1.0f;
    }
    void LoadControlGraph(int which);
};

// src: reasoned from PlayerControls graph layout and control setting names
void PlayerControls::LoadControlGraph(int aeGraphID) {
    if (static_cast<unsigned>(aeGraphID) > 2) aeGraphID = ::PlayerControls::LG_MOVEMENT_THIRD;
    ResetControlGraph(aeGraphID);
    ControlGraph& points = graphPoints[aeGraphID];
    FormatTextBuffer(pcsettingNameA, 512, "iNum%sGraphSettings:Controls", LerpGraphConfigNameA[aeGraphID]);
    SettingT_INISettingCollection_InitCollection();
    Setting* count = SettingT_INISettingCollection_pCollection->settings.find(pcsettingNameA);
    if (count) topGraphPoint[aeGraphID] = count->value.i + 1;
    points.x(0) = points.y(0) = 0.0f;
    points.x(topGraphPoint[aeGraphID]) = 1.0f;
    points.y(topGraphPoint[aeGraphID]) = 1.0f;
    for (unsigned i = 1; i < topGraphPoint[aeGraphID]; ++i) {
        FormatTextBuffer(pcsettingNameA, 512, "f%sGraphX%u:Controls", LerpGraphConfigNameA[aeGraphID], i);
        Setting* x = INISettingCollection::GetSingleton()->settings.find(pcsettingNameA);
        if (x) points.x(i) = x->value.f;
        FormatTextBuffer(pcsettingNameA, 512, "f%sGraphY%u:Controls", LerpGraphConfigNameA[aeGraphID], i);
        Setting* y = INISettingCollection::GetSingleton()->settings.find(pcsettingNameA);
        if (y) points.y(i) = y->value.f;
    }
}
}   // namespace ns_PlayerControls_InitLerpGraph

// @f4 0x140f445b0  game/ai/movement/PlayerControls.cpp:339
namespace ns_PlayerControls_ShouldProcessPlayerInput {
struct UIMessageQueue {
    uint8_t unk00[0x1e0];
    uint32_t pending;
};
extern UIMessageQueue* BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;
struct MenuName;
MenuName* InterfaceStrings_QScopeMenu();
bool UI_GetMenuOpen_BSFixedString(UIMessageQueue* queue, MenuName* name);

struct PlayerCharacter {
    uint8_t unk00[0x130];
    uint32_t flags130;
    uint32_t flags134;

    bool IsInWorkshop() const { return (flags134 >> 21) & 1; }
};
extern PlayerCharacter* pPlayer_2;
bool PlayerCharacter_GetAIControlledFromPosition(PlayerCharacter* player);
bool PlayerCharacter_GetAIControlledToPosition(PlayerCharacter* player);

extern ControlMap* BSTSingletonSDMBase_pinstanceS_PlayerCamera;
bool PlayerCamera_QCameraEquals(ControlMap* map, uint32_t context);
bool Actor_GetKillQueued();
bool BuildABot_QEnabled();

struct TaskQueue {
    bool IsBusy() const { return count != 0; }

    uint8_t unk00[0x30];
    uint32_t count;
};
struct TaskManager {
    uint8_t unk00[0x18];
    TaskQueue* queue;
};
extern TaskManager* pMoviePlayer;

struct GameState {
    uint8_t unk00[0x1a8];
    uint32_t loading;
    uint8_t unk1ac[0x1a];
    bool fading;
    bool saving;
};
extern GameState* BSTSingletonSDMBase_pinstanceS_PipboyManager;

struct PlayerControls {
    bool PlayerControls_ShouldProcessPlayerInput();

    uint8_t unk00[0x251];
    bool bBlockPlayerInput;
};

// True when the menu may open now.
bool PlayerControls::PlayerControls_ShouldProcessPlayerInput() {
    UIMessageQueue* queue = BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;
    if (queue->pending > 0) {
        return false;
    }
    if (bBlockPlayerInput && !UI_GetMenuOpen_BSFixedString(queue, InterfaceStrings_QScopeMenu())) {
        return false;
    }
    if (PlayerCharacter_GetAIControlledFromPosition(pPlayer_2)) {
        return false;
    }
    if (PlayerCharacter_GetAIControlledToPosition(pPlayer_2)) {
        return false;
    }
    if (pPlayer_2->IsInWorkshop() && !PlayerCamera_QCameraEquals(BSTSingletonSDMBase_pinstanceS_PlayerCamera, 3)) {
        return false;
    }
    if (pPlayer_2->flags130 & 0x1e0000) {
        return false;
    }
    if (Actor_GetKillQueued()) {
        return false;
    }
    TaskQueue* tasks = pMoviePlayer->queue;
    bool busy = tasks ? tasks->IsBusy() : false;
    if (busy) {
        return false;
    }
    if (BuildABot_QEnabled()) {
        return false;
    }
    GameState* state = BSTSingletonSDMBase_pinstanceS_PipboyManager;
    if (state->fading || state->saving || state->loading) {
        return false;
    }
    return true;
}
}   // namespace ns_PlayerControls_ShouldProcessPlayerInput

// @f4 0x140f45350  game/ai/movement/PlayerControls.cpp:2572
namespace ns_PlayerControls_UnregisterHandlers {
struct PlayerInputHandler {
    virtual ~PlayerInputHandler();
};

struct PlayerControls {
    uint8_t unknown00[0x1e0];
    PlayerInputHandler* movementHandler;
    PlayerInputHandler* lookHandler;
    PlayerInputHandler* sprintHandler;
    PlayerInputHandler* readyWeaponHandler;
    PlayerInputHandler* autoMoveHandler;
    PlayerInputHandler* toggleRunHandler;
    PlayerInputHandler* activateHandler;
    PlayerInputHandler* jumpHandler;
    PlayerInputHandler* attackHandler;
    PlayerInputHandler* runHandler;
    PlayerInputHandler* sneakHandler;
    PlayerInputHandler* togglePOVHandler;
    PlayerInputHandler* meleeThrowHandler;
    PlayerInputHandler* grabRotationHandler;

    void ClearInputHandlers();
};

void PlayerControls_UnregisterHandler(PlayerControls* controls, PlayerInputHandler* handler);

static inline void DeleteHandler(PlayerInputHandler*& handler) {
    delete handler;
    handler = 0;
}

// src: CommonLibF4 PlayerControls handler fields and the two passes that unregister and delete them.
void PlayerControls::ClearInputHandlers() {
    PlayerControls_UnregisterHandler(this, movementHandler);
    PlayerControls_UnregisterHandler(this, lookHandler);
    PlayerControls_UnregisterHandler(this, readyWeaponHandler);
    PlayerControls_UnregisterHandler(this, autoMoveHandler);
    PlayerControls_UnregisterHandler(this, toggleRunHandler);
    PlayerControls_UnregisterHandler(this, activateHandler);
    PlayerControls_UnregisterHandler(this, jumpHandler);
    PlayerControls_UnregisterHandler(this, sprintHandler);
    PlayerControls_UnregisterHandler(this, grabRotationHandler);
    PlayerControls_UnregisterHandler(this, attackHandler);
    PlayerControls_UnregisterHandler(this, runHandler);
    PlayerControls_UnregisterHandler(this, sneakHandler);
    PlayerControls_UnregisterHandler(this, togglePOVHandler);
    PlayerControls_UnregisterHandler(this, meleeThrowHandler);

    DeleteHandler(movementHandler);
    DeleteHandler(lookHandler);
    DeleteHandler(sprintHandler);
    DeleteHandler(readyWeaponHandler);
    DeleteHandler(autoMoveHandler);
    DeleteHandler(toggleRunHandler);
    DeleteHandler(grabRotationHandler);
    DeleteHandler(activateHandler);
    DeleteHandler(jumpHandler);
    DeleteHandler(attackHandler);
    DeleteHandler(runHandler);
    DeleteHandler(sneakHandler);
    DeleteHandler(togglePOVHandler);
    DeleteHandler(meleeThrowHandler);
}
}   // namespace ns_PlayerControls_UnregisterHandlers

// @f4 0x140f455e0  game/ai/movement/PlayerControls.cpp:2609
namespace ns_PlayerControls_RegisterHandler {
extern unsigned char BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern unsigned char nsPlayerControls_HandlerArrayLock[];
extern unsigned char nsPlayerControls_HeldStateHandlerArrayLock[];

void BSReadWriteLock_UnlockWrite(void*);
void BSReadWriteLock_LockForWrite(void*);
unsigned int BSTArrayBase_AddUninitialized(void*, void*, unsigned int, int);

struct PlayerInputHandler {
    uint64_t unk0;
    uint8_t flags;
};

struct HeldStateHandler {
    uint64_t unk0;
};

class PtrArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void** items() const { return (void**)data; }
};

class PlayerControls {
public:
    uint8_t pad0[0x90];
    PtrArray HandlersA;
    PtrArray HeldStateHandlersA;
    void RegisterHandler(PlayerInputHandler* apHandler, bool abIsHeldStateHandler);
};

void PlayerControls::RegisterHandler(PlayerInputHandler* apHandler, bool abIsHeldStateHandler)
{
    uint32_t foundA = 0xffffffff;
    uint32_t indexA;
    PtrArray* handlers = (PtrArray*)((uint8_t*)this + 0x90);
    indexA = 0;
    uint32_t countA = handlers->size;
    for (uint32_t i = 0; i < countA; i++) {
        if (0xffffffff != foundA)
            break;
        if (handlers->items()[i] == apHandler)
            foundA = indexA;
        indexA++;
    }
    if (foundA != 0xffffffff)
        goto skipA;

    apHandler->flags = 1;
    BSReadWriteLock_LockForWrite(nsPlayerControls_HandlerArrayLock);
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(handlers);
        auto t1 = handlers->capacity;
        uint32_t index = handlers->AddUninitialized(functor, t1, 8);
        ((void**)&functor)[0] = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        if (index != 0xffffffff) {
            void** slot = handlers->items() + index;
            if (slot)
                *slot = apHandler;
        }
    }
    BSReadWriteLock_UnlockWrite(nsPlayerControls_HandlerArrayLock);

skipA:

    if (abIsHeldStateHandler) {
        BSReadWriteLock_LockForWrite(nsPlayerControls_HeldStateHandlerArrayLock);
        PtrArray* __restrict held = (PtrArray*)((uint8_t*)this + 0xa8);
        unsigned int countB = held->size;
        uint32_t foundB = 0xffffffff;
        uint32_t indexB = 0;
        for (uint32_t i = 0; i < countB; i++) {
            if (0xffffffff != foundB)
                break;
            if (held->items()[i] == apHandler)
                foundB = indexB;
            indexB++;
        }
        if (0xffffffff != foundB)
            goto skipB;
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(held);
            uint32_t index = held->AddUninitialized(functor, held->capacity, 8);
            ((void**)&functor)[0] = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
            void** slot = held->items() + index;
            if (slot)
                *slot = apHandler;
        }
    skipB:
        BSReadWriteLock_UnlockWrite(nsPlayerControls_HeldStateHandlerArrayLock);
    }
}
}   // namespace ns_PlayerControls_RegisterHandler

// @f4 0x140f45d10  game/ai/movement/PlayerControls.cpp:194
namespace ns_SpellAttack_QEventSource {
struct Array
{
	BSTArrayHeapAllocator kAlloc;
	BSTArrayBase kBase;
};
struct EventSource
{
	volatile BSSpinLock kLock;
	Array kSinks;
	Array kPendingRegister;
	Array kPendingUnregister;
	uint8_t ucNotifying;
};
extern unsigned int S3_PlayerControls;
extern EventSource evtSource_PlayerControls;
void atexit_SpellAttack_anonymous_namespace_QEventSource_evtSource();
int atexit_atonexit(void (*apFunc)());
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* apThis);
void BSTArrayBase_ctor(BSTArrayBase* apThis);

inline void InitArray(Array* apArray)
{
	BSTArrayHeapAllocator_ctor(&apArray->kAlloc);
	BSTArrayBase_ctor(&apArray->kBase);
}

EventSource* SpellAttack_QEventSource()
{
	if (!(S3_PlayerControls & 1))
	{
		S3_PlayerControls |= 1;
		evtSource_PlayerControls.kLock.owningThread = 0;
		evtSource_PlayerControls.kLock.lockCount = 0;
		(void)evtSource_PlayerControls.kLock;
		InitArray(&evtSource_PlayerControls.kSinks);
		InitArray(&evtSource_PlayerControls.kPendingRegister);
		InitArray(&evtSource_PlayerControls.kPendingUnregister);
		evtSource_PlayerControls.ucNotifying = 0;
		atexit_atonexit(atexit_SpellAttack_anonymous_namespace_QEventSource_evtSource);
	}
	return &evtSource_PlayerControls;
}
}   // namespace ns_SpellAttack_QEventSource

// @f4 0x140f45db0  game/ai/movement/PlayerControls.cpp:211
namespace ns_SpellAttack_NotifyOfSpellAttack {
class MagicItem;
void* SpellAttack_QEventSource();
void BSTEventSource_SpellAttack_Event_Notify(void* apThis, void** apValue);

void SpellAttack_NotifyOfSpellAttack(MagicItem* apValue)
{
	void* pValue = apValue;
	BSTEventSource_SpellAttack_Event_Notify(SpellAttack_QEventSource(), &pValue);
}
}   // namespace ns_SpellAttack_NotifyOfSpellAttack

// @f4 0x140f461b0  game/ai/movement/PlayerControls.cpp:1162
namespace ns_PlayerControls_lambda_165fdcca_operator_call {
extern "C" void* pPlayer_2;
extern "C" bool Actor_IsAttacking(void* self, uint32_t value);

struct PlayerControls_lambda_165fdcca_operator_call_Struct {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint32_t unk18;
};

extern "C" int PlayerControls_lambda_165fdcca_operator_call(void* self, PlayerControls_lambda_165fdcca_operator_call_Struct* arWeapon)
{
    void* ptr = reinterpret_cast<void*>(arWeapon->unk00);
    if (ptr != nullptr) {
        uint8_t v = *(reinterpret_cast<uint8_t*>(ptr) + 0x2CF);
        if (static_cast<uint8_t>(v - 0xA) <= 1) {
            if (Actor_IsAttacking(pPlayer_2, arWeapon->unk18)) {
                return BSContainer::Stop;
            }
        }
    }
    return BSContainer::Continue;
}
}   // namespace ns_PlayerControls_lambda_165fdcca_operator_call

// @f4 0x140f46200  game/ai/movement/PlayerControls.cpp:1162
namespace ns_PlayerControls_lambda_165fdcca_helper_func_cdecl {
extern "C" void* pPlayer_2;
extern "C" bool Actor_IsAttacking(void* self, uint32_t value);

struct EquippedWeapon {
    TESForm* Item_pObject;
    uint8_t unk08[0x10];
    uint32_t EquipIndex;
};

extern "C" int PlayerControls_lambda_165fdcca_helper_func_cdecl(EquippedWeapon* arWeapon)
{
    void* p = arWeapon->Item_pObject;
    if (p != nullptr) {
        uint8_t v = *(static_cast<uint8_t*>(p) + 0x2cf);
        if (v == 0xa || v == 0xb) {
            if (Actor_IsAttacking(pPlayer_2, arWeapon->EquipIndex)) {
                return BSContainer::Stop;
            }
        }
    }
    return BSContainer::Continue;
}
}   // namespace ns_PlayerControls_lambda_165fdcca_helper_func_cdecl

// @f4 0x140f46480  bsmain/BSQueuedResourceCollection.h:216
namespace ns_PlayerControls_lambda_18a6df62_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* apList, void* apObject, unsigned int auiValue);

bool PlayerControls_lambda_18a6df62_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_PlayerControls_lambda_18a6df62_operator_call

// @f4 0x140f46500  bsmain/BSQueuedResourceCollection.h:216
namespace ns_PlayerControls_lambda_97775867_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* apList, void* apObject, unsigned int auiValue);

bool PlayerControls_lambda_97775867_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_NiNode(BSTSingletonSDMBase_pinstanceS_BSModelDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_PlayerControls_lambda_97775867_operator_call

// @f4 0x140f46580  bsmain/BSQueuedResourceCollection.h:216
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* apList, void* apObject, unsigned int auiValue);

bool PlayerControls_lambda_aa92a9eb_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_BSAnimationDBData(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB + 0x200, *appObject, *apValue);
	return false;
}

// @f4 0x140f46600  bsmain/BSQueuedResourceCollection.h:216
namespace ns_PlayerControls_lambda_1880f90e_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSTextureDB;
void BSResource_Streamer_RescheduleEntry_NiTexture(void* apList, void* apObject, unsigned int auiValue);

bool PlayerControls_lambda_1880f90e_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_NiTexture(BSTSingletonSDMBase_pinstanceS_BSTextureDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_PlayerControls_lambda_1880f90e_operator_call

// @f4 0x140f46680  bsmain/BSQueuedResourceCollection.h:216
namespace ns_PlayerControls_lambda_402ffcb5_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSMaterialDB;
void BSResource_Streamer_RescheduleEntry_BSShaderData(void* apList, void* apObject, unsigned int auiValue);

bool PlayerControls_lambda_402ffcb5_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_BSShaderData(BSTSingletonSDMBase_pinstanceS_BSMaterialDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_PlayerControls_lambda_402ffcb5_operator_call

// @f4 0x140f46710  bsmain/BSQueuedResourceCollection.h:251
namespace ns_PlayerControls_lambda_ec10ff87_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool PlayerControls_lambda_ec10ff87_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_PlayerControls_lambda_ec10ff87_operator_call

// @f4 0x140f46730  bsmain/BSQueuedResourceCollection.h:251
namespace ns_PlayerControls_lambda_ec10ff87_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* owner, void* entry);

bool PlayerControls_lambda_ec10ff87_helper_func_cdecl(void* aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_PlayerControls_lambda_ec10ff87_helper_func_cdecl

// @f4 0x140f46760  bsmain/BSQueuedResourceCollection.h:251
namespace ns_PlayerControls_lambda_397c4bca_operator_call {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

extern EntryManager* BSTSingletonSDMBase_pinstanceS_BSModelDB;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, Entry* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool PlayerControls_lambda_397c4bca_operator_call(void* context, Entry** aHandle)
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
}   // namespace ns_PlayerControls_lambda_397c4bca_operator_call

// @f4 0x140f467b0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_PlayerControls_lambda_397c4bca_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool PlayerControls_lambda_397c4bca_helper_func_cdecl(ManagedObject* const& aHandle)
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
}   // namespace ns_PlayerControls_lambda_397c4bca_helper_func_cdecl

// @f4 0x140f46830  bsmain/BSQueuedResourceCollection.h:251
namespace ns_PlayerControls_lambda_9e891d3c_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool PlayerControls_lambda_9e891d3c_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_PlayerControls_lambda_9e891d3c_operator_call

// @f4 0x140f46880  bsmain/BSQueuedResourceCollection.h:251
namespace ns_PlayerControls_lambda_9e891d3c_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool PlayerControls_lambda_9e891d3c_helper_func_cdecl(ManagedObject* const& aHandle)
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
}   // namespace ns_PlayerControls_lambda_9e891d3c_helper_func_cdecl

// @f4 0x140f46900  bsmain/BSQueuedResourceCollection.h:251
namespace ns_PlayerControls_lambda_03ef0bf6_operator_call {
// The singleton is BSResource::EntryDB for BSTextureDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSTextureDB;
extern void BSResource_EntryDB_BSTextureDB_DBTraits_Force(void* database, void** handle);

bool PlayerControls_lambda_03ef0bf6_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSTextureDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_BSTextureDB, aHandle);
    return true;
}
}   // namespace ns_PlayerControls_lambda_03ef0bf6_operator_call

// @f4 0x140f46920  bsmain/BSQueuedResourceCollection.h:251
namespace ns_PlayerControls_lambda_03ef0bf6_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BSTextureDB;
void BSResource_EntryDB_BSTextureDB_DBTraits_Force(void* owner, void* entry);

bool PlayerControls_lambda_03ef0bf6_helper_func_cdecl(void* aHandle)
{
    BSResource_EntryDB_BSTextureDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_BSTextureDB, aHandle);
    return true;
}
}   // namespace ns_PlayerControls_lambda_03ef0bf6_helper_func_cdecl

// @f4 0x140f46950  bsmain/BSQueuedResourceCollection.h:251
namespace ns_PlayerControls_lambda_30167f07_operator_call {
// The singleton is BSResource::EntryDB for BSMaterialDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSMaterialDB;
extern void BSResource_EntryDB_BSMaterialDB_DBTraits_Force(void* database, void** handle);

bool PlayerControls_lambda_30167f07_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSMaterialDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_BSMaterialDB, aHandle);
    return true;
}
}   // namespace ns_PlayerControls_lambda_30167f07_operator_call

// @f4 0x140f46970  bsmain/BSQueuedResourceCollection.h:251
namespace ns_PlayerControls_lambda_30167f07_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BSMaterialDB;
void BSResource_EntryDB_BSMaterialDB_DBTraits_Force(void* owner, void* entry);

bool PlayerControls_lambda_30167f07_helper_func_cdecl(void* aHandle)
{
    BSResource_EntryDB_BSMaterialDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_BSMaterialDB, aHandle);
    return true;
}
}   // namespace ns_PlayerControls_lambda_30167f07_helper_func_cdecl

// @f4 0x140f469c0  game/ai/AIProcess.h:1441
namespace ns_PlayerControls_lambda_bc01fd13_operator_call {
struct Target;

// A callback's captured state: the wanted type and where the result goes.  src: reasoned name
struct TypeMatcher {
    const uint8_t* type;
    Target** target;
};

void BSTArray_EquippedItem_BSScrapArrayAllocator_Add(Target* target, Form** slot);

// Passes the form to the target when it has the wanted type; always continues.
int PlayerControls_lambda_bc01fd13_operator_call(TypeMatcher* matcher, Form** arEquippedItem)
{
    if ((*arEquippedItem)->formType == *matcher->type)
        BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*matcher->target, arEquippedItem);
    return BSContainer::Continue;
}
}   // namespace ns_PlayerControls_lambda_bc01fd13_operator_call

// @f4 0x140f46a00  game/ai/AIProcess.h:1453
namespace ns_PlayerControls_lambda_47f80438_operator_call {

// BSTArray<EquippedWeapon,BSScrapArrayAllocator>::Add
extern "C" void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(void* aArray, const EquippedWeapon* aItem);

// An equipped item holds its weapon object at offset 0.
struct EquippedItem {
    TESForm* pObject;
};

// <lambda_47f804386400cda8f7c0a7d7dcd8ec72>::operator()  // src: PDB 1.10.155
__int64 PlayerControls_lambda_47f80438_operator_call(EquippedItem* arEquippedItem, const EquippedWeapon* a2)
{
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(*(void**)arEquippedItem->pObject, a2);
    return BSContainer::Continue;
}
}   // namespace ns_PlayerControls_lambda_47f80438_operator_call

// @f4 0x140f46a30  game/ai/AIProcess.h:1453
namespace ns_PlayerControls_lambda_e75f3b23_operator_call {
extern "C" unsigned __int64 pPlayer_2;


extern "C" bool Actor_IsAttacking(void* apActor, BGSEquipIndex aEquipIndex);  // Actor::IsAttacking  // src: PDB 1.10.155

// src: PDB 1.10.155 (TESObjectWEAP::Data::eType sits at offset 0x2cf)
struct TESObjectWEAP {
    unsigned char pad[0x2cf];
    char type;
};


// <lambda_e75f3b231a2440cb42b1ad1732580a28>::operator()  // src: PDB 1.10.155
int PlayerControls_lambda_e75f3b23_operator_call(const void* pLambda, const EquippedItem* arEquippedItem)
{
    TESObjectWEAP* pWeapon = (TESObjectWEAP*)arEquippedItem->Item.pObject;
    return pWeapon == nullptr
        || (unsigned char)(pWeapon->type - 10) > 1
        || !Actor_IsAttacking((void*)pPlayer_2, arEquippedItem->EquipIndex);
}
}   // namespace ns_PlayerControls_lambda_e75f3b23_operator_call

// @f4 0x140f46ac0  game/ai/AIProcess.h:1441
namespace ns_PlayerControls_lambda_bb56411c_operator_call {

void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(void* collector, Form** form);

struct Functor
{
    const uint8_t* formType;
    Collector** collector;

    uint32_t operator()(Form** form) const
    {
        if ((*form)->formType == *formType)
            BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add((*collector)->unk00, form);
        return 1;
    }
};

uint32_t PlayerControls_lambda_bb56411c_operator_call(Functor* self, Form** arEquippedItem)
{
    return (*self)(arEquippedItem);
}
}   // namespace ns_PlayerControls_lambda_bb56411c_operator_call

// @f4 0x140f46b20  game/ai/AIProcess.h:1441
namespace ns_PlayerControls_lambda_1e2adfbd_operator_call {
// Visitor: stops (0) at the first entry whose form has the wanted form type, whose state (+0x2cf) is 10 or 11 and
// whose ID (+0x18 of the entry) the manager in pPlayer_2 accepts (Actor_IsAttacking); otherwise continues (1).
// Real names unknown.

struct Form
{
    char unk000[0x1a];
    uint8_t formType;   // 01a
    char unk01b[0x2cf - 0x1b];
    uint8_t state;      // 2cf
};

struct Entry
{
    Form* form;   // 00
    char unk08[0x18 - 0x08];
    uint32_t id;           // 18
};

struct Manager;
extern Manager* pPlayer_2;
bool Actor_IsAttacking(Manager* manager, uint32_t id);

struct LocalVisitor
{
    uint32_t operator()(const Entry& entry) const;

    const uint8_t* formType;   // 00
};

uint32_t LocalVisitor::operator()(const Entry& entry) const
{
    Form* form = entry.form->formType == *formType ? entry.form : 0;
    if (form && (form->state == 10 || form->state == 11) && Actor_IsAttacking(pPlayer_2, entry.id))
        return 0;
    return 1;
}
}   // namespace ns_PlayerControls_lambda_1e2adfbd_operator_call

// @f4 0x140f46c40  game/ai/movement/PlayerControls.cpp:2564
struct VirtualObject
{
    virtual void unknown000(int value);
};

struct ObjectHolder
{
    VirtualObject* object;
};

void DeleteAndClear_ActivateHandler(ObjectHolder* holder)
{
    VirtualObject* object = holder->object;
    if (object != NULL)
        object->unknown000(1);
    holder->object = NULL;
}

// @f4 0x140f46c70  game/ai/movement/PlayerControls.cpp:2564
namespace ns_DeleteAndClear_AttackBlockHandler {
// DeleteAndClear_AttackBlockHandler: deletes the object it holds (through its virtual destructor) and clears the pointer.
// src: reasoned (name unknown)
class AttackBlockHandler {
public:
    virtual ~AttackBlockHandler();
};

struct Object {
    AttackBlockHandler* object;  // 00

    void DeleteAndClear_AttackBlockHandler();
};

void Object::DeleteAndClear_AttackBlockHandler()
{
    delete object;
    object = 0;
}
}   // namespace ns_DeleteAndClear_AttackBlockHandler

// @f4 0x140f46ca0  game/ai/movement/PlayerControls.cpp:2564
namespace ns_DeleteAndClear_AutoMoveHandler {
// Object owned through a base pointer; deleted through its virtual destructor.
class AutoMoveHandler
{
public:
    virtual ~AutoMoveHandler();
};

// Sole owner of an object.
struct OwnedObjectPtr
{
    AutoMoveHandler* object;

    void DeleteAndClear_AutoMoveHandler();
};

// Deletes the owned object, if any, and clears the pointer.
void OwnedObjectPtr::DeleteAndClear_AutoMoveHandler()
{
    if (object)
        delete object;
    object = 0;
}
}   // namespace ns_DeleteAndClear_AutoMoveHandler

// @f4 0x140f46cd0  game/ai/movement/PlayerControls.cpp:2564
namespace ns_DeleteAndClear_GrabRotationHandler {
// DeleteAndClear_GrabRotationHandler: deletes the object it holds (through its virtual destructor) and clears the pointer.
// src: reasoned (name unknown)
class GrabRotationHandler {
public:
    virtual ~GrabRotationHandler();
};

struct Object {
    GrabRotationHandler* object;  // 00

    void DeleteAndClear_GrabRotationHandler();
};

void Object::DeleteAndClear_GrabRotationHandler()
{
    delete object;
    object = 0;
}
}   // namespace ns_DeleteAndClear_GrabRotationHandler

// @f4 0x140f46d00  game/ai/movement/PlayerControls.cpp:2564
namespace ns_DeleteAndClear_JumpHandler {
// DeleteAndClear_JumpHandler: deletes the object it holds (through its virtual destructor) and clears the pointer.
// src: reasoned (name unknown)
class JumpHandler {
public:
    virtual ~JumpHandler();
};

struct Object {
    JumpHandler* object;  // 00

    void DeleteAndClear_JumpHandler();
};

void Object::DeleteAndClear_JumpHandler()
{
    delete object;
    object = 0;
}
}   // namespace ns_DeleteAndClear_JumpHandler

// @f4 0x140f46d30  game/ai/movement/PlayerControls.cpp:2564
namespace ns_DeleteAndClear_LookHandler {
// DeleteAndClear_LookHandler: deletes the object it holds (through its virtual destructor) and clears the pointer.
// src: reasoned (name unknown)
class LookHandler {
public:
    virtual ~LookHandler();
};

struct Object {
    LookHandler* object;  // 00

    void DeleteAndClear_LookHandler();
};

void Object::DeleteAndClear_LookHandler()
{
    delete object;
    object = 0;
}
}   // namespace ns_DeleteAndClear_LookHandler

// @f4 0x140f46d60  game/ai/movement/PlayerControls.cpp:2564
namespace ns_DeleteAndClear_MeleeThrowHandler {
// An object owned through a single pointer and destroyed through its virtual destructor.
class MeleeThrowHandler
{
public:
    virtual ~MeleeThrowHandler();
};

// Deletes the owned object, if any, and clears the owning pointer.
void DeleteAndClear_MeleeThrowHandler(MeleeThrowHandler** arpThing)
{
    if (*arpThing)
        delete *arpThing;
    *arpThing = 0;
}
}   // namespace ns_DeleteAndClear_MeleeThrowHandler

// @f4 0x140f46d90  game/ai/movement/PlayerControls.cpp:2564
namespace ns_DeleteAndClear_MovementHandler {
// DeleteAndClear_MovementHandler: deletes the object it holds (through its virtual destructor) and clears the pointer.
// src: reasoned (name unknown)
class MovementHandler {
public:
    virtual ~MovementHandler();
};

struct Object {
    MovementHandler* object;  // 00

    void DeleteAndClear_MovementHandler();
};

void Object::DeleteAndClear_MovementHandler()
{
    delete object;
    object = 0;
}
}   // namespace ns_DeleteAndClear_MovementHandler

// @f4 0x140f46dc0  game/ai/movement/PlayerControls.cpp:2564
namespace ns_DeleteAndClear_ReadyWeaponHandler {
// DeleteAndClear_ReadyWeaponHandler: deletes the object it holds (through its virtual destructor) and clears the pointer.
// src: reasoned (name unknown)
class ReadyWeaponHandler {
public:
    virtual ~ReadyWeaponHandler();
};

struct Object {
    ReadyWeaponHandler* object;  // 00

    void DeleteAndClear_ReadyWeaponHandler();
};

void Object::DeleteAndClear_ReadyWeaponHandler()
{
    delete object;
    object = 0;
}
}   // namespace ns_DeleteAndClear_ReadyWeaponHandler

// @f4 0x140f46df0  game/ai/movement/PlayerControls.cpp:2564
namespace ns_DeleteAndClear_RunHandler {
// DeleteAndClear_RunHandler: deletes the object it holds (through its virtual destructor) and clears the pointer.
// src: reasoned (name unknown)
class RunHandler {
public:
    virtual ~RunHandler();
};

struct Object {
    RunHandler* object;  // 00

    void DeleteAndClear_RunHandler();
};

void Object::DeleteAndClear_RunHandler()
{
    delete object;
    object = 0;
}
}   // namespace ns_DeleteAndClear_RunHandler

// @f4 0x140f46e20  game/ai/movement/PlayerControls.cpp:2564
namespace ns_DeleteAndClear_SneakHandler {
// DeleteAndClear_SneakHandler: deletes the object it holds (through its virtual destructor) and clears the pointer.
// src: reasoned (name unknown)
class SneakHandler {
public:
    virtual ~SneakHandler();
};

struct Object {
    SneakHandler* object;  // 00

    void DeleteAndClear_SneakHandler();
};

void Object::DeleteAndClear_SneakHandler()
{
    delete object;
    object = 0;
}
}   // namespace ns_DeleteAndClear_SneakHandler

// @f4 0x140f46e50  game/ai/movement/PlayerControls.cpp:2564
namespace ns_DeleteAndClear_SprintHandler {
// DeleteAndClear_SprintHandler: deletes the object it holds (through its virtual destructor) and clears the pointer.
// src: reasoned (name unknown)
class SprintHandler {
public:
    virtual ~SprintHandler();
};

struct Object {
    SprintHandler* object;  // 00

    void DeleteAndClear_SprintHandler();
};

void Object::DeleteAndClear_SprintHandler()
{
    delete object;
    object = 0;
}
}   // namespace ns_DeleteAndClear_SprintHandler

// @f4 0x140f46e80  game/ai/movement/PlayerControls.cpp:2564
namespace ns_DeleteAndClear_TogglePOVHandler {
// DeleteAndClear_TogglePOVHandler: deletes the object it holds (through its virtual destructor) and clears the pointer.
// src: reasoned (name unknown)
class TogglePOVHandler {
public:
    virtual ~TogglePOVHandler();
};

struct Object {
    TogglePOVHandler* object;  // 00

    void DeleteAndClear_TogglePOVHandler();
};

void Object::DeleteAndClear_TogglePOVHandler()
{
    delete object;
    object = 0;
}
}   // namespace ns_DeleteAndClear_TogglePOVHandler

// @f4 0x140f46eb0  game/ai/movement/PlayerControls.cpp:2564
namespace ns_DeleteAndClear_ToggleRunHandler {
// DeleteAndClear_ToggleRunHandler: deletes the object it holds (through its virtual destructor) and clears the pointer.
// src: reasoned (name unknown)
class ToggleRunHandler {
public:
    virtual ~ToggleRunHandler();
};

struct Object {
    ToggleRunHandler* object;  // 00

    void DeleteAndClear_ToggleRunHandler();
};

void Object::DeleteAndClear_ToggleRunHandler()
{
    delete object;
    object = 0;
}
}   // namespace ns_DeleteAndClear_ToggleRunHandler

// @f4 0x140f46ee0  bscore/bstarrayalg.h:197
struct Arr { void* data; uint8_t unknown8[8]; uint32_t count; };
// Finds the first slot at or after start matching the key, returning its index or -1.
int Find_SpellAttack_Event_ArrayEqualFunctor(Arr* arr, void* key, uint32_t start)
{
    int result = -1;
    uint32_t count = arr->count;
    for (uint32_t i = start; i < count && result == -1; ++i) {
        if (((void**)arr->data)[i] == *(void**)key)
            result = i;
    }
    return result;
}

// @f4 0x140f46f30  bscore/bstarrayalg.h:220
namespace ns_Find_BSTEventSink_SpellAttack_Event {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t Find_BSTEventSink_SpellAttack_Event(PointerArray* arArray, void* const& arValue)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < arArray->size && index == -1; ++i) {
        if (arArray->elements[i] == arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTEventSink_SpellAttack_Event

// @f4 0x140f46f80  bscore/bstarrayalg.h:197
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t Find_HeldStateHandler(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}

// @f4 0x140f46fd0  bscore/bstarrayalg.h:220
// A qword array with its element count.  The element data pointer is at offset 0
// and the count at offset 0x10; the layout follows from the search's accesses.
struct QwordArray {
    uint64_t* data;    // +0x00
    uint64_t unk08;    // +0x08
    uint32_t count;    // +0x10
};

// Returns the index of the first element equal to *value, or -1 if absent.
int Find_HeldStateHandler_BSTArrayHeapAllocator_PlayerInputHandler(QwordArray* array, uint64_t* value) {
    int found = -1;
    uint32_t i = 0;
    while (i < array->count && found == -1) {
        if (array->data[i] == *value) {
            found = static_cast<int>(i);
        }
        ++i;
    }
    return found;
}

// @f4 0x140f47020  bscore/bstarrayalg.h:197
struct PointerSearchArray
{
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// src: reasoned name; searches pointer entries from a supplied starting index.
unsigned int FindPointerEntryFromIndex(PointerSearchArray* array, void* const* value,
                                       unsigned int start)
{
    unsigned int result = 0xffffffffu;
    for (unsigned int index = start;
         index < array->base.size && result == 0xffffffffu; ++index) {
        if (static_cast<void**>(array->allocator.data)[index] == *value)
            result = index;
    }
    return result;
}

// @f4 0x140f47070  bscore/bstarrayalg.h:220
namespace ns_Find_PlayerInputHandler_BSTArrayHeapAllocator_PlayerInputHandler {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t Find_PlayerInputHandler_BSTArrayHeapAllocator_PlayerInputHandler(PointerArray* arArray, void* const& arValue)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < arArray->size && index == -1; ++i) {
        if (arArray->elements[i] == arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_PlayerInputHandler_BSTArrayHeapAllocator_PlayerInputHandler

// @f4 0x140f470c0  bscore/BSTArray.h:712
namespace ns_BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_1e2adfbd {
namespace BSContainer {
enum ForEachResult {
    kStop = 0,
    kContinue = 1
};
} // namespace BSContainer

struct Actor;
extern Actor* pPlayer_2;
extern bool Actor_IsAttacking(const Actor* actor, uint32_t equipIndex);

struct EquippedObject {
    uint8_t pad0[0x1a];
    uint8_t formType;
    uint8_t pad1B[0x2b4];
    uint8_t weaponType;
};

struct EquippedItem {
    EquippedObject* object;
    uint8_t pad8[0x10];
    uint32_t equipIndex;
    uint8_t pad1C[0xc];
};

struct CheckAttackingFunctor {
    const uint8_t* targetType;

    BSContainer::ForEachResult operator()(const EquippedItem& item) const {
        if (item.object->formType == *targetType) {
            EquippedObject* obj = item.object;
            if (obj && (obj->weaponType == 10 || obj->weaponType == 11)) {
                if (Actor_IsAttacking(pPlayer_2, item.equipIndex)) {
                    return BSContainer::kStop;
                }
            }
        }
        return BSContainer::kContinue;
    }
};

struct EquippedItemArray {
    EquippedItem* data;
    uint32_t capacity;
    uint32_t padC;
    uint32_t size;

    struct const_iterator {
        const EquippedItem* ptr;
        const_iterator(const EquippedItem* p) : ptr(p) {}
        bool operator!=(const const_iterator& o) const { return ptr != o.ptr; }
        const_iterator& operator++() { ++ptr; return *this; }
        const EquippedItem& operator*() const { return *ptr; }
    };

    const_iterator begin() const {
        return const_iterator(size == 0 ? nullptr : data);
    }

    const_iterator end() const {
        return const_iterator(size == 0 ? nullptr : data + size);
    }

    // src: PC_PDB_2019 0x140f470c0
    BSContainer::ForEachResult BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_1e2adfbd(const CheckAttackingFunctor& functor) const;
};

BSContainer::ForEachResult EquippedItemArray::BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_1e2adfbd(
    const CheckAttackingFunctor& functor) const {
    BSContainer::ForEachResult result = BSContainer::kContinue;
    const_iterator it = begin();
    const_iterator last = end();
    for (; it != last; ++it) {
        if (functor(*it) == BSContainer::kStop) {
            result = BSContainer::kStop;
            break;
        }
    }
    return result;
}
}   // namespace ns_BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_1e2adfbd

// @f4 0x140f47170  bscore/BSTArray.h:712
namespace ns_BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_ba930967 {
// BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_ba930967: hands each item of an array whose object has the filter's type to PlayerControls_lambda_77ee99e2_operator_call with the filter's
// target, stopping with that result when it is anything but 1 (continue); 1 otherwise. The array, its items and the
// filter are private stand-ins; BSTArray's begin/end are written as the shared header's fields allow.

struct TypedObject
{
    uint8_t unknown000[0x1a];
    uint8_t type;
};

struct Item
{
    TypedObject* object;
    uint8_t unknown008[0x20];
};

class Target;

uint32_t PlayerControls_lambda_77ee99e2_operator_call(Target* target, Item* item);

struct TypeFilter
{
    uint32_t operator()(Item& item) const
    {
        return item.object->type == *type ? PlayerControls_lambda_77ee99e2_operator_call(*target, &item) : 1;
    }

    const uint8_t* type;
    Target** target;
};

struct ItemArray
{
    bool empty() const { return base.size == 0; }
    Item* begin() { return empty() ? 0 : static_cast<Item*>(allocator.data); }
    Item* end() { return empty() ? 0 : static_cast<Item*>(allocator.data) + base.size; }

    uint32_t BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_ba930967(TypeFilter& filter);

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

uint32_t ItemArray::BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_ba930967(TypeFilter& functor)
{
    uint32_t result = 1;
    for (Item& item : *this)
    {
        result = functor(item);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace ns_BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_ba930967

// @f4 0x140f47210  game/ai/AIProcess.h:1438
namespace ns_AIProcess_ForEachEquippedItem_lambda_d7ee3447 {
// addr: 0x140d23300
// src: public symbol name, PC_PDB_2019 0x140d23300
// AIProcess::ForEachEquippedItem<lambda>(aeFormType, arFunctor): walks the equipped
// items under the equip lock and calls the functor for every item of the given form type.

namespace BSContainer {
enum ForEachResult : __int32 {
	Stop = 0x0,
	Continue = 0x1,
	SkipChildren = 0x2,
};
}

struct LocalAIProcess;

struct TESForm {
	__int64 pad0;
	__int64 pad8;
	__int64 pad10;
	unsigned __int16 pad18;
	unsigned char ucFormType;
};

struct EquippedItem {
	TESForm* pObject;
	__int64 pad8;
	__int64 pad10;
	__int64 pad18;
	__int64 pad20;
};

struct EquippedItemArray {
	EquippedItem* pData;
	unsigned int uiCapacity;
	unsigned int pad0c;
	unsigned int uiSize;
};

struct Lambda_1214fe9eccfa2beaaceb14232bf98925 {
};

struct Lambda_46c95da931c95f837b881d834a372dc9 {
	const Lambda_1214fe9eccfa2beaaceb14232bf98925* arFunctor;
};

BSSpinLock* __fastcall AIProcess_GetEquippedItemArrayLock(LocalAIProcess* thisPtr);
EquippedItemArray* __fastcall AIProcess_GetEquippedItemArray(LocalAIProcess* thisPtr);

BSContainer::ForEachResult __fastcall PlayerControls_lambda_77ee99e2_operator_call(
	const Lambda_1214fe9eccfa2beaaceb14232bf98925* arFunctor,
	EquippedItem* arItem);

BSContainer::ForEachResult __fastcall AIProcess_ForEachEquippedItem_lambda_d7ee3447(
	LocalAIProcess* thisPtr,
	unsigned char aeFormType,
	const Lambda_46c95da931c95f837b881d834a372dc9& arFunctor)
{
	BSSpinLock* pLock = AIProcess_GetEquippedItemArrayLock(thisPtr);
	if (pLock) {
		pLock->Lock();
	}
	EquippedItemArray* pItems = AIProcess_GetEquippedItemArray(thisPtr);
	BSContainer::ForEachResult result;
	if (!pItems) {
		result = BSContainer::Continue;
	} else {
		result = BSContainer::Continue;
		EquippedItem* pIter = nullptr;
		if (pItems->uiSize) {
			pIter = pItems->pData;
		}
		EquippedItem* pEnd = pItems->uiSize == 0 ? nullptr : pItems->pData + pItems->uiSize;
		for (; pIter != pEnd; ++pIter) {
			if (pIter->pObject->ucFormType == aeFormType) {
				result = PlayerControls_lambda_77ee99e2_operator_call(arFunctor.arFunctor, pIter);
			} else {
				result = BSContainer::Continue;
			}
			if (result != BSContainer::Continue) {
				break;
			}
		}
	}
	if (pLock) {
		pLock->Unlock();
	}
	return result;
}
}   // namespace ns_AIProcess_ForEachEquippedItem_lambda_d7ee3447

// @f4 0x140f47300  game/ai/AIProcess.h:1438
namespace ns_AIProcess_ForEachEquippedItem_lambda_e75f3b23 {
BSSpinLock* AIProcess_GetEquippedItemArrayLock(void* object);
void* AIProcess_GetEquippedItemArray(void* object);
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
uint32_t BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_1e2adfbd(void* object, PointerPair* pair);

uint32_t AIProcess_ForEachEquippedItem_lambda_e75f3b23(void* object, FlagValue aeFormType, void* arFunctor)
{
    BSSpinLock* lock = AIProcess_GetEquippedItemArrayLock(object);
    if (lock) {
        BSSpinLock_Lock(lock, NULL);
    }
    uint32_t result;
    void* target = AIProcess_GetEquippedItemArray(object);
    if (target) {
        PointerPair pair = { &aeFormType, arFunctor };
        result = BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_1e2adfbd(target, &pair);
    } else {
        result = 1;
    }
    if (lock) {
        uint32_t lockCount = lock->lockCount;
        if (lockCount - 1 == 0) {
            lock->owningThread = 0;
            _mm_mfence();
            _InterlockedCompareExchange((long*)&lock->lockCount, 0, lockCount);
        } else {
            _InterlockedDecrement((long*)&lock->lockCount);
        }
    }
    return result;
}
}   // namespace ns_AIProcess_ForEachEquippedItem_lambda_e75f3b23

// @f4 0x140f473b0  game/ai/AIProcess.h:1452
namespace ns_AIProcess_ForEachEquippedWeapon_lambda_165fdcca {
// Stand-in (Q5 flagged until include/ has the class).
class AIProcess {
public:
    uint32_t f00;       // +0x00
    long refc;          // +0x04
public:
    int ForEachEquippedWeapon(void* arFunctor);
};

extern void* AIProcess_GetEquippedItemArrayLock(void*);
extern void BSSpinLock_Lock(void*, int);
extern void* AIProcess_GetEquippedItemArray(void*);
extern int BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_1e2adfbd(void*, void**);

int AIProcess::ForEachEquippedWeapon(void* arFunctor)
{
    void* q = arFunctor;
    char c = '+';
    AIProcess* obj = (AIProcess*)AIProcess_GetEquippedItemArrayLock(this);
    if (obj) {
        BSSpinLock_Lock(obj, 0);
    }
    int res;
    void* t = AIProcess_GetEquippedItemArray(this);
    if (t) {
        void* pr[2] = { &c, &q };
        res = BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_1e2adfbd(t, pr);
    } else {
        res = 1;
    }
    if (obj) {
        long old = obj->refc;
        long nw = old - 1;
        if (nw == 0) {
            obj->f00 = 0;
            _mm_mfence();
            _InterlockedCompareExchange(&obj->refc, 0, old);
        } else {
            _InterlockedDecrement(&obj->refc);
        }
    }
    return res;
}
}   // namespace ns_AIProcess_ForEachEquippedWeapon_lambda_165fdcca

// @f4 0x140f47450  game/ai/AIProcess.h:1452
namespace ns_AIProcess_ForEachEquippedWeapon_lambda_77ee99e2 {
// Walks the equipped weapons of the process, calling back for the given list.
int AIProcess_ForEachEquippedItem_lambda_d7ee3447(void* process, uint8_t listId, const void** callbackSlot);

// Visit the equipped weapons of one list, passing the caller's callback through.
int AIProcess_ForEachEquippedWeapon_lambda_77ee99e2(void* process, const void* callback)
{
    const void* slot = callback;
    return AIProcess_ForEachEquippedItem_lambda_d7ee3447(process, 0x2b, &slot);
}
}   // namespace ns_AIProcess_ForEachEquippedWeapon_lambda_77ee99e2

// @f4 0x140f47470  bscore/bstarrayalg.h:305
namespace ns_IsInArray_SpellAttack_Event_ArrayEqualFunctor {
struct BSTEventSinkSpellAttack_Event;  // BSTEventSink<SpellAttack::Event>

// BSTArray<BSTEventSink<SpellAttack::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkSpellAttack_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<SpellAttack::Event>*, BSTEventSink<SpellAttack::Event>*>: tells whether two items are the same.
struct BSTEventSinkSpellAttack_EventEqualFunctor {
    bool operator()(const BSTEventSinkSpellAttack_Event* a, const BSTEventSinkSpellAttack_Event* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray(BSTEventSinkSpellAttack_EventPtrArray& arArray, BSTEventSinkSpellAttack_Event*& arValue, BSTEventSinkSpellAttack_EventEqualFunctor& arFunctor)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (arFunctor(static_cast<BSTEventSinkSpellAttack_Event**>(arArray.data)[i], arValue)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_SpellAttack_Event_ArrayEqualFunctor

// @f4 0x140f474d0  bscore/bstarrayalg.h:310
namespace ns_IsInArray_BSTEventSink_SpellAttack_Event {
struct BSTEventSinkSpellAttack_Event;  // BSTEventSink<SpellAttack::Event>

// BSTArray<BSTEventSink<SpellAttack::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkSpellAttack_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray(BSTEventSinkSpellAttack_EventPtrArray& arArray, BSTEventSinkSpellAttack_Event*& arValue)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkSpellAttack_Event**>(arArray.data)[i] == arValue) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_BSTEventSink_SpellAttack_Event

// @f4 0x140f47530  bscore/BSTGlobalEvent.h:86
namespace ns_BSTGlobalEvent_Notify_MeleeAttackJustReleasedEvent {
struct Pool;
struct Item;

// An object whose working part sits at +0x10.  src: reasoned name
struct Owner {
    char unknown000[0x10];
    Part part;
};

extern Owner* BSTSingletonSDMBase_pinstanceS_MeleeAttackJustReleasedEvent;
extern Owner* BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer;
extern Pool BSTSingletonSDMOpStaticBuffer_cBuffer_MeleeAttackJustReleasedEvent;
Owner* BSTGlobalEvent_EventSource_MeleeAttackJustReleasedEvent_ctor(Pool* pool, Part* part);
void BSTEventSource_MeleeAttackJustReleasedEvent_Notify(Part* part, Item* item);

// Creates the global on first use, then hands it the item.
void BSTGlobalEvent_Notify_MeleeAttackJustReleasedEvent(Item* arEvent)
{
    if (!BSTSingletonSDMBase_pinstanceS_MeleeAttackJustReleasedEvent)
        BSTSingletonSDMBase_pinstanceS_MeleeAttackJustReleasedEvent = BSTGlobalEvent_EventSource_MeleeAttackJustReleasedEvent_ctor(&BSTSingletonSDMOpStaticBuffer_cBuffer_MeleeAttackJustReleasedEvent, &BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer->part);
    BSTEventSource_MeleeAttackJustReleasedEvent_Notify(&BSTSingletonSDMBase_pinstanceS_MeleeAttackJustReleasedEvent->part, arEvent);
}
}   // namespace ns_BSTGlobalEvent_Notify_MeleeAttackJustReleasedEvent

// @f4 0x140f47590  bscore/BSTArray.inl:43
namespace ns_BSTArray_BSTEventSink_SpellAttack_Event_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_BSTEventSink_SpellAttack_Event_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_BSTEventSink_SpellAttack_Event_BSTArrayHeapAllocator_ctor

// @f4 0x140f475b0  bscore/BSTArray.inl:43
namespace ns_BSTArray_HeldStateHandler_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_HeldStateHandler_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_HeldStateHandler_BSTArrayHeapAllocator_ctor

// @f4 0x140f475d0  bscore/BSTArray.inl:43
namespace ns_BSTArray_PlayerInputHandler_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_PlayerInputHandler_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_PlayerInputHandler_BSTArrayHeapAllocator_ctor

// @f4 0x140f47670  bscore/bstevent.h:126
namespace ns_BSTEventSource_SpellAttack_Event_ctor {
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
struct LockedLists140F47670 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140F47670();
};

// Starts unlocked with empty lists.
LockedLists140F47670::LockedLists140F47670() : flag(false)
{
}
}   // namespace ns_BSTEventSource_SpellAttack_Event_ctor

// @f4 0x140f47790  game/ai/movement/PlayerControls.cpp:1049
namespace ns_AttackBlockHandler_ctor {
class BSFixedString
{
public:
    BSFixedString(void* arg) throw();
    const char* pData;
};

class AttackBlockHandler
{
public:
    AttackBlockHandler(void* owner);
    virtual ~AttackBlockHandler();

    bool enabled;                       // 0x08
    void* owner;                        // 0x10
    bool flag18;                        // 0x18
    char pad19[7];
    bool b20;
    bool b21;                    // 0x20
    char pad22[6];
    void* ptr28;                        // 0x28
    BSFixedString name;   // 0x30
    void* ptr38;
    void* ptr40;
    void* ptr48;
    uint32_t i50;
    uint32_t pad54;
    void* ptr58;
    uint32_t i60;
    float fRightAttackLastHeldSeconds;
    void* ptr68;
    void* ptr70;
    bool b78;
};

AttackBlockHandler::AttackBlockHandler(void* arData)
    : enabled(true), owner(arData), flag18(false), b20(false), b21(false), ptr28(0), name(arData),
      ptr38(0), ptr40(0), ptr48(0), i50(0), ptr58(0), i60(0), fRightAttackLastHeldSeconds(-1.0f), ptr68(0), ptr70(0), b78(false)
{
}
}   // namespace ns_AttackBlockHandler_ctor

// @f4 0x140f47930  game/ai/movement/PlayerControls.h:102
namespace ns_PlayerControlsData_ctor {
struct PlayerControlsData;

struct PlayerControlsData
{
    void* MoveInputVec; // +0x0
    void* LookInputVec; // +0x8
    void* LookInputVecNormalized; // +0x10
    void* PrevMoveVec; // +0x18
    void* PrevLookVec; // +0x20
    float RotationSpeedSpring_Position_x; // +0x28
    float RotationSpeedSpring_Position_y; // +0x2c
    float RotationSpeedSpring_Position_z; // +0x30
    float RotationSpeedSpring_Velocity_x; // +0x34
    float RotationSpeedSpring_Velocity_y; // +0x38
    float RotationSpeedSpring_Velocity_z; // +0x3c
    __int64 m40; // +0x40
    uint8_t bCheckHeldStates;
    uint8_t bSetupHeldStatesForRelease; // +0x48
};

extern float NiPoint3_INFINITY_POINT3;
extern float NiPoint3_INFINITY_POINT3_y;
extern float NiPoint3_INFINITY_POINT3_z;
extern float NiPoint3_ZERO;
extern float NiPoint3_ZERO_y;
extern float NiPoint3_ZERO_z;
extern void* NiPoint2_ZERO;

PlayerControlsData* PlayerControlsData_ctor(PlayerControlsData* apArg1)
{
    apArg1->MoveInputVec = NiPoint2_ZERO;
    apArg1->LookInputVec = NiPoint2_ZERO;
    apArg1->LookInputVecNormalized = NiPoint2_ZERO;
    apArg1->PrevMoveVec = NiPoint2_ZERO;
    apArg1->PrevLookVec = NiPoint2_ZERO;
    apArg1->RotationSpeedSpring_Position_x = NiPoint3_ZERO;
    apArg1->RotationSpeedSpring_Position_y = NiPoint3_ZERO_y;
    apArg1->RotationSpeedSpring_Position_z = NiPoint3_ZERO_z;
    apArg1->RotationSpeedSpring_Velocity_x = NiPoint3_ZERO;
    apArg1->RotationSpeedSpring_Velocity_y = NiPoint3_ZERO_y;
    (&apArg1->RotationSpeedSpring_Velocity_z)[0] = NiPoint3_ZERO_z;
    apArg1->m40 = 0x3f800000;
    apArg1->bCheckHeldStates = 0x0; apArg1->bSetupHeldStatesForRelease = 0x0;
    apArg1->RotationSpeedSpring_Position_x = NiPoint3_INFINITY_POINT3;
    apArg1->RotationSpeedSpring_Position_y = NiPoint3_INFINITY_POINT3_y;
    apArg1->RotationSpeedSpring_Position_z = NiPoint3_INFINITY_POINT3_z;
    return apArg1;
}
}   // namespace ns_PlayerControlsData_ctor

// @f4 0x140f479f0  game/ai/movement/PlayerControls.h:111
namespace ns_PlayerInputHandler_ctor {
struct PlayerInputHandler;

struct PlayerInputHandler
{
	void** pVtable;
	unsigned char InputEventHandlingEnabled;
	char pad09[0x7];
	unsigned __int64 rData;
	unsigned char InQuickContainer;
};

extern void* PlayerInputHandler_vftable[];

PlayerInputHandler* PlayerInputHandler_ctor(PlayerInputHandler* apThis, unsigned __int64 arData)
{
	apThis->InputEventHandlingEnabled = 1;
	apThis->rData = arData;
	apThis->pVtable = PlayerInputHandler_vftable;
	apThis->InQuickContainer = 0;
	return apThis;
}
}   // namespace ns_PlayerInputHandler_ctor

// @f4 0x140f47a10  game/ai/movement/PlayerControls.cpp:1807
namespace ns_ReadyWeaponHandler_ctor {
struct ReadyWeaponHandler;

struct ReadyWeaponHandler
{
	void** pVtable;
	unsigned char InputEventHandlingEnabled;
	char pad09[0x7];
	unsigned __int64 rData;
	unsigned char InQuickContainer;
	char pad19[0x7];
	unsigned char bActionTaken;
};

extern void* ReadyWeaponHandler_vftable[];

ReadyWeaponHandler* ReadyWeaponHandler_ctor(ReadyWeaponHandler* apThis, unsigned __int64 arData)
{
	apThis->InputEventHandlingEnabled = 1;
	apThis->rData = arData;
	apThis->pVtable = ReadyWeaponHandler_vftable;
	apThis->InQuickContainer = 0;
	apThis->bActionTaken = 0;
	return apThis;
}
}   // namespace ns_ReadyWeaponHandler_ctor

// @f4 0x140f47a30  game/ai/movement/PlayerControls.cpp:2156
namespace ns_RunHandler_ctor {
struct PlayerControlsData;

class PlayerInputHandler
{
public:
    PlayerInputHandler(PlayerControlsData* d) : enabled(true), data(d) {}
    virtual ~PlayerInputHandler();

    bool                enabled; // 0x08
    PlayerControlsData* data;    // 0x10
};

// Reasoned: run handler constructor.
class RunHandler : public PlayerInputHandler
{
public:
    RunHandler(PlayerControlsData* d);
    virtual ~RunHandler();

    bool     active; // 0x18
    uint8_t  unk19[7];
    uint8_t  countLow;  // 0x20
    uint8_t  countHigh; // 0x21
    uint8_t  unk22[6];
    bool     extra;     // 0x28
};

RunHandler::RunHandler(PlayerControlsData* arData) : PlayerInputHandler(arData), active(false), countLow(0), countHigh(0), extra(false)
{
}
}   // namespace ns_RunHandler_ctor

// @f4 0x140f47a60  game/ai/movement/PlayerControls.cpp:2210
namespace ns_SneakHandler_ctor {
struct SneakHandler;

struct SneakHandler
{
	void** pVtable;
	unsigned char InputEventHandlingEnabled;
	char pad09[0x7];
	unsigned __int64 rData;
	unsigned char InQuickContainer;
};

extern void* SneakHandler_vftable[];

SneakHandler* SneakHandler_ctor(SneakHandler* apThis, unsigned __int64 arData)
{
	apThis->InputEventHandlingEnabled = 1;
	apThis->rData = arData;
	apThis->pVtable = SneakHandler_vftable;
	apThis->InQuickContainer = 0;
	return apThis;
}
}   // namespace ns_SneakHandler_ctor

// @f4 0x140f47a80  game/ai/movement/PlayerControls.cpp:998
namespace ns_SprintHandler_ctor {
struct PlayerControlsData;

class PlayerInputHandler
{
public:
    PlayerInputHandler(PlayerControlsData* d) : enabled(true), data(d) {}
    virtual ~PlayerInputHandler();

    bool                enabled; // 0x08
    PlayerControlsData* data;    // 0x10
};

// Reasoned: sprint handler constructor.
class SprintHandler : public PlayerInputHandler
{
public:
    SprintHandler(PlayerControlsData* d);
    virtual ~SprintHandler();

    bool     active; // 0x18
    uint8_t  unk19[7];
    uint8_t  countLow;  // 0x20
    uint8_t  countHigh; // 0x21
};

SprintHandler::SprintHandler(PlayerControlsData* arData) : PlayerInputHandler(arData), active(false), countLow(0), countHigh(0)
{
}
}   // namespace ns_SprintHandler_ctor

// @f4 0x140f47aa0  game/ai/movement/PlayerControls.cpp:2232
namespace ns_TogglePOVHandler_ctor {
struct PlayerControlsData;

// src: RTTI (class names and keys)
class BSInputEventUser
{
public:
    BSInputEventUser() : inputEventHandlingEnabled(true) {}
    virtual ~BSInputEventUser();

    bool inputEventHandlingEnabled;     // 0x08
};

struct PlayerInputHandler : public BSInputEventUser
{
    PlayerInputHandler(PlayerControlsData& data) : data(data), inhibited(false) {}

    PlayerControlsData& data;           // 0x10
    bool inhibited;                     // 0x18
};

// A pointer that starts out null.
struct Pointer
{
    Pointer() : pointer(0) {}
    void* pointer;
};

// src: RTTI
struct TogglePOVHandler : public PlayerInputHandler
{
    TogglePOVHandler(PlayerControlsData& data);

    bool a20; bool b21;                   // 0x20
    Pointer value28;                   // 0x28
    bool a30; bool b31;                   // 0x30
};

TogglePOVHandler::TogglePOVHandler(PlayerControlsData& arData) : PlayerInputHandler(arData), a20(false), b21(false), a30(false), b31(false)
{
}
}   // namespace ns_TogglePOVHandler_ctor

// @f4 0x140f47ad0  game/ai/movement/PlayerControls.cpp:2138
namespace ns_ToggleRunHandler_ctor {
struct ToggleRunHandler;

struct ToggleRunHandler
{
	void** pVtable;
	unsigned char InputEventHandlingEnabled;
	char pad09[0x7];
	unsigned __int64 rData;
	unsigned char InQuickContainer;
};

extern void* ToggleRunHandler_vftable[];

ToggleRunHandler* ToggleRunHandler_ctor(ToggleRunHandler* apThis, unsigned __int64 arData)
{
	apThis->InputEventHandlingEnabled = 1;
	apThis->rData = arData;
	apThis->pVtable = ToggleRunHandler_vftable;
	apThis->InQuickContainer = 0;
	return apThis;
}
}   // namespace ns_ToggleRunHandler_ctor

// @f4 0x140f47af0  bscore/BSTArray.inl:155
namespace ns_BSTArray_BSTEventSink_SpellAttack_Event_BSTArrayHeapAllocator_dtor {
struct BSTEventSinkSpellAttack_Event;  // BSTEventSink<SpellAttack::Event>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<SpellAttack::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkSpellAttack_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_BSTEventSink_SpellAttack_Event_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkSpellAttack_EventPtrArray::BSTArray_BSTEventSink_SpellAttack_Event_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_BSTEventSink_SpellAttack_Event_BSTArrayHeapAllocator_dtor

// @f4 0x140f47b30  bscore/BSTArray.inl:155
namespace ns_BSTArray_HeldStateHandler_BSTArrayHeapAllocator_dtor {
struct HeldStateHandler;  // HeldStateHandler
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<HeldStateHandler*, BSTArrayHeapAllocator>
struct HeldStateHandlerPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_HeldStateHandler_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void HeldStateHandlerPtrArray::BSTArray_HeldStateHandler_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_HeldStateHandler_BSTArrayHeapAllocator_dtor

// @f4 0x140f47b70  bscore/BSTArray.inl:155
namespace ns_BSTArray_PlayerInputHandler_BSTArrayHeapAllocator_dtor {
struct PlayerInputHandler;  // PlayerInputHandler
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<PlayerInputHandler*, BSTArrayHeapAllocator>
struct PlayerInputHandlerPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_PlayerInputHandler_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void PlayerInputHandlerPtrArray::BSTArray_PlayerInputHandler_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_PlayerInputHandler_BSTArrayHeapAllocator_dtor

// @f4 0x140f47c30
namespace ns_BSTEventSource_SpellAttack_Event_dtor {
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
void BSTEventSource_SpellAttack_Event_dtor(Object* object) {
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
}   // namespace ns_BSTEventSource_SpellAttack_Event_dtor

// @f4 0x140f47d00
namespace ns_ActivateHandler_dtor {
extern "C" int BSInputEnableLayer_DecRef(void* self);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" void* BSInputEventUser_vftable;
extern "C" int MemoryManager_Instance_uiinitFence;
extern "C" int MemoryManager_Instance_cbuffer;

class BSInputEnableLayer;
struct ActivateHandler
{
    void* vtable;
    uint64_t unk08;
    uint64_t rData;
    uint64_t unk18;
    uint64_t unk20;
    BSInputEnableLayer* spInputLayer;
};

extern "C" void ActivateHandler_dtor(ActivateHandler* self)
{
    void* ptr = self->spInputLayer;
    if (ptr != nullptr) {
        if (BSInputEnableLayer_DecRef(ptr) == 0) {
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, ptr, false);
        }
    }
    self->vtable = &BSInputEventUser_vftable;
}
}   // namespace ns_ActivateHandler_dtor

// @f4 0x140f47d80
namespace ns_AttackBlockHandler_dtor {
void BSFixedString_dtor(char*);
extern char BSInputEventUser_vftable[];

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
void AttackBlockHandler_dtor(char* self)
{
    BSFixedString_dtor((self + 0x30));
    *reinterpret_cast<char**>(self) = BSInputEventUser_vftable;
}
}   // namespace ns_AttackBlockHandler_dtor

// @f4 0x140f47e80
namespace ns_TogglePOVHandler_dtor {
extern "C" int BSInputEnableLayer_DecRef(void* self);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" void* BSInputEventUser_vftable;
extern "C" int MemoryManager_Instance_uiinitFence;
extern "C" int MemoryManager_Instance_cbuffer;

class BSInputEnableLayer;
struct TogglePOVHandler
{
    void* vtable;
    uint64_t unk08;
    uint64_t rData;
    uint64_t unk18;
    uint64_t unk20;
    BSInputEnableLayer* spInputLayer;
};

extern "C" void TogglePOVHandler_dtor(TogglePOVHandler* self)
{
    void* ptr = self->spInputLayer;
    if (ptr != nullptr) {
        if (BSInputEnableLayer_DecRef(ptr) == 0) {
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, ptr, false);
        }
    }
    self->vtable = &BSInputEventUser_vftable;
}
}   // namespace ns_TogglePOVHandler_dtor

// @f4 0x140f48080
namespace ns_ActivateHandler_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

struct ActivateHandler;

void ActivateHandler_dtor(ActivateHandler* object);  // ActivateHandler's destructor

// src: RTTI (slot 0 of ActivateHandler's vtable, .?AUActivateHandler@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(ActivateHandler* object, unsigned int flags)
{
    ActivateHandler_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_ActivateHandler_scalar_deleting_dtor

// @f4 0x140f480e0
namespace ns_AttackBlockHandler_scalar_deleting_dtor {
struct MemoryManager
{
    static MemoryManager& GetSingleton();
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t      MemoryManager_Instance_uiinitFence; // 2 once the heap is initialised

void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned); // frees a block

inline MemoryManager& MemoryManager::GetSingleton()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Instance_cbuffer;
}

struct BSFixedString
{
    void BSFixedString_dtor(); // destructor

    const char* data;
};

// src: RTTI
class BSInputEventUser
{
public:
    virtual ~BSInputEventUser() {}

    uint8_t unk08[0x28];
};

struct AttackBlockHandler : BSInputEventUser
{
    AttackBlockHandler* AttackBlockHandler_scalar_deleting_dtor(uint32_t flags);

    BSFixedString name; // 0x30
};

// Deleting destructor: releases the name, runs the base destructor and frees the object when bit 0 is set.
AttackBlockHandler* AttackBlockHandler::AttackBlockHandler_scalar_deleting_dtor(uint32_t flags)
{
    name.BSFixedString_dtor();
    this->BSInputEventUser::~BSInputEventUser();
    if (flags & 1)
    {
        MemoryManager_Deallocate(&MemoryManager::GetSingleton(), this, false);
    }
    return this;
}
}   // namespace ns_AttackBlockHandler_scalar_deleting_dtor

// @f4 0x140f48150
namespace ns_AutoMoveHandler_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

// src: RTTI (.?AVBSInputEventUser@@)
class BSInputEventUser {
public:
    virtual ~BSInputEventUser() {}
};

// src: RTTI (.?AVPlayerInputHandler@@)
class PlayerInputHandler : public BSInputEventUser {
public:
    virtual ~PlayerInputHandler() {}
};

// src: RTTI (.?AUAutoMoveHandler@@)
struct AutoMoveHandler : public PlayerInputHandler {
public:
    virtual ~AutoMoveHandler() {}

    void* ScalarDeletingDestructor(unsigned int flags);
};

// src: RTTI (slot 0 of AutoMoveHandler's vtable: its scalar deleting destructor, written out). Runs the destructor chain,
// which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* AutoMoveHandler::ScalarDeletingDestructor(unsigned int flags)
{
    this->AutoMoveHandler::~AutoMoveHandler();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(this, false);
    }
    return this;
}
}   // namespace ns_AutoMoveHandler_scalar_deleting_dtor

// @f4 0x140f481a0
namespace ns_GrabRotationHandler_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

// src: RTTI (.?AVBSInputEventUser@@)
class BSInputEventUser {
public:
    virtual ~BSInputEventUser() {}
};

// src: RTTI (.?AVPlayerInputHandler@@)
class PlayerInputHandler : public BSInputEventUser {
public:
    virtual ~PlayerInputHandler() {}
};

// src: RTTI (.?AVHeldStateHandler@@)
class HeldStateHandler : public PlayerInputHandler {
public:
    virtual ~HeldStateHandler() {}
};

// src: RTTI (.?AUGrabRotationHandler@@)
struct GrabRotationHandler : public HeldStateHandler {
public:
    virtual ~GrabRotationHandler() {}

    void* ScalarDeletingDestructor(unsigned int flags);
};

// src: RTTI (slot 0 of GrabRotationHandler's vtable: its scalar deleting destructor, written out). Runs the destructor chain,
// which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* GrabRotationHandler::ScalarDeletingDestructor(unsigned int flags)
{
    this->GrabRotationHandler::~GrabRotationHandler();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(this, false);
    }
    return this;
}
}   // namespace ns_GrabRotationHandler_scalar_deleting_dtor

// @f4 0x140f481f0
namespace ns_HeldStateHandler_scalar_deleting_dtor {
// The game's heap: a lazily initialised singleton (state 2 = ready).
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

// src: RTTI (BSInputEventUser, vtable slot 0 is its scalar deleting destructor)
class BSInputEventUser
{
public:
	virtual ~BSInputEventUser() {}

	void* HeldStateHandler_scalar_deleting_dtor(unsigned int flags);
};

void* BSInputEventUser::HeldStateHandler_scalar_deleting_dtor(unsigned int flags)
{
	this->BSInputEventUser::~BSInputEventUser();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_HeldStateHandler_scalar_deleting_dtor

// @f4 0x140f48240
namespace ns_IMovementPlayerControls_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

struct IMovementPlayerControls;

void IMovementInterface_dtor(IMovementPlayerControls* object);  // IMovementPlayerControls's destructor

// src: RTTI (slot 0 of IMovementPlayerControls's vtable, .?AUIMovementPlayerControls@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(IMovementPlayerControls* object, unsigned int flags)
{
    IMovementInterface_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_IMovementPlayerControls_scalar_deleting_dtor

// @f4 0x140f482a0
namespace ns_JumpHandler_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

// src: RTTI (.?AVBSInputEventUser@@)
class BSInputEventUser {
public:
    virtual ~BSInputEventUser() {}
};

// src: RTTI (.?AVPlayerInputHandler@@)
class PlayerInputHandler : public BSInputEventUser {
public:
    virtual ~PlayerInputHandler() {}
};

// src: RTTI (.?AUJumpHandler@@)
struct JumpHandler : public PlayerInputHandler {
public:
    virtual ~JumpHandler() {}

    void* ScalarDeletingDestructor(unsigned int flags);
};

// src: RTTI (slot 0 of JumpHandler's vtable: its scalar deleting destructor, written out). Runs the destructor chain,
// which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* JumpHandler::ScalarDeletingDestructor(unsigned int flags)
{
    this->JumpHandler::~JumpHandler();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(this, false);
    }
    return this;
}
}   // namespace ns_JumpHandler_scalar_deleting_dtor

// @f4 0x140f482f0
namespace ns_LookHandler_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

// src: RTTI (.?AVBSInputEventUser@@)
class BSInputEventUser {
public:
    virtual ~BSInputEventUser() {}
};

// src: RTTI (.?AVPlayerInputHandler@@)
class PlayerInputHandler : public BSInputEventUser {
public:
    virtual ~PlayerInputHandler() {}
};

// src: RTTI (.?AULookHandler@@)
struct LookHandler : public PlayerInputHandler {
public:
    virtual ~LookHandler() {}

    void* ScalarDeletingDestructor(unsigned int flags);
};

// src: RTTI (slot 0 of LookHandler's vtable: its scalar deleting destructor, written out). Runs the destructor chain,
// which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* LookHandler::ScalarDeletingDestructor(unsigned int flags)
{
    this->LookHandler::~LookHandler();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(this, false);
    }
    return this;
}
}   // namespace ns_LookHandler_scalar_deleting_dtor

// @f4 0x140f48340
namespace ns_MeleeThrowHandler_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

// src: RTTI (.?AVBSInputEventUser@@)
class BSInputEventUser {
public:
    virtual ~BSInputEventUser() {}
};

// src: RTTI (.?AVPlayerInputHandler@@)
class PlayerInputHandler : public BSInputEventUser {
public:
    virtual ~PlayerInputHandler() {}
};

// src: RTTI (.?AVHeldStateHandler@@)
class HeldStateHandler : public PlayerInputHandler {
public:
    virtual ~HeldStateHandler() {}
};

// src: RTTI (.?AUMeleeThrowHandler@@)
struct MeleeThrowHandler : public HeldStateHandler {
public:
    virtual ~MeleeThrowHandler() {}

    void* ScalarDeletingDestructor(unsigned int flags);
};

// src: RTTI (slot 0 of MeleeThrowHandler's vtable: its scalar deleting destructor, written out). Runs the destructor chain,
// which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* MeleeThrowHandler::ScalarDeletingDestructor(unsigned int flags)
{
    this->MeleeThrowHandler::~MeleeThrowHandler();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(this, false);
    }
    return this;
}
}   // namespace ns_MeleeThrowHandler_scalar_deleting_dtor

// @f4 0x140f48390
namespace ns_MovementHandler_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

// src: RTTI (.?AVBSInputEventUser@@)
class BSInputEventUser {
public:
    virtual ~BSInputEventUser() {}
};

// src: RTTI (.?AVPlayerInputHandler@@)
class PlayerInputHandler : public BSInputEventUser {
public:
    virtual ~PlayerInputHandler() {}
};

// src: RTTI (.?AUMovementHandler@@)
struct MovementHandler : public PlayerInputHandler {
public:
    virtual ~MovementHandler() {}

    void* ScalarDeletingDestructor(unsigned int flags);
};

// src: RTTI (slot 0 of MovementHandler's vtable: its scalar deleting destructor, written out). Runs the destructor chain,
// which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* MovementHandler::ScalarDeletingDestructor(unsigned int flags)
{
    this->MovementHandler::~MovementHandler();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(this, false);
    }
    return this;
}
}   // namespace ns_MovementHandler_scalar_deleting_dtor

// @f4 0x140f483e0
namespace ns_PlayerControls_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void PlayerControls_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* PlayerControls_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    PlayerControls_dtor(apArg1, apArg2);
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
}   // namespace ns_PlayerControls_scalar_deleting_dtor

// @f4 0x140f48440
namespace ns_PlayerInputHandler_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

// src: RTTI (.?AVBSInputEventUser@@)
class BSInputEventUser {
public:
    virtual ~BSInputEventUser() {}
};

// src: RTTI (.?AVPlayerInputHandler@@)
class PlayerInputHandler : public BSInputEventUser {
public:
    virtual ~PlayerInputHandler() {}

    void* ScalarDeletingDestructor(unsigned int flags);
};

// src: RTTI (slot 0 of PlayerInputHandler's vtable: its scalar deleting destructor, written out). Runs the destructor chain,
// which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* PlayerInputHandler::ScalarDeletingDestructor(unsigned int flags)
{
    this->PlayerInputHandler::~PlayerInputHandler();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(this, false);
    }
    return this;
}
}   // namespace ns_PlayerInputHandler_scalar_deleting_dtor

// @f4 0x140f48490
namespace ns_ReadyWeaponHandler_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

// src: RTTI (.?AVBSInputEventUser@@)
class BSInputEventUser {
public:
    virtual ~BSInputEventUser() {}
};

// src: RTTI (.?AVPlayerInputHandler@@)
class PlayerInputHandler : public BSInputEventUser {
public:
    virtual ~PlayerInputHandler() {}
};

// src: RTTI (.?AUReadyWeaponHandler@@)
struct ReadyWeaponHandler : public PlayerInputHandler {
public:
    virtual ~ReadyWeaponHandler() {}

    void* ScalarDeletingDestructor(unsigned int flags);
};

// src: RTTI (slot 0 of ReadyWeaponHandler's vtable: its scalar deleting destructor, written out). Runs the destructor chain,
// which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ReadyWeaponHandler::ScalarDeletingDestructor(unsigned int flags)
{
    this->ReadyWeaponHandler::~ReadyWeaponHandler();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(this, false);
    }
    return this;
}
}   // namespace ns_ReadyWeaponHandler_scalar_deleting_dtor

// @f4 0x140f484e0
namespace ns_RunHandler_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

// src: RTTI (.?AVBSInputEventUser@@)
class BSInputEventUser {
public:
    virtual ~BSInputEventUser() {}
};

// src: RTTI (.?AVPlayerInputHandler@@)
class PlayerInputHandler : public BSInputEventUser {
public:
    virtual ~PlayerInputHandler() {}
};

// src: RTTI (.?AVHeldStateHandler@@)
class HeldStateHandler : public PlayerInputHandler {
public:
    virtual ~HeldStateHandler() {}
};

// src: RTTI (.?AURunHandler@@)
struct RunHandler : public HeldStateHandler {
public:
    virtual ~RunHandler() {}

    void* ScalarDeletingDestructor(unsigned int flags);
};

// src: RTTI (slot 0 of RunHandler's vtable: its scalar deleting destructor, written out). Runs the destructor chain,
// which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* RunHandler::ScalarDeletingDestructor(unsigned int flags)
{
    this->RunHandler::~RunHandler();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(this, false);
    }
    return this;
}
}   // namespace ns_RunHandler_scalar_deleting_dtor

// @f4 0x140f48530
namespace ns_SneakHandler_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

// src: RTTI (.?AVBSInputEventUser@@)
class BSInputEventUser {
public:
    virtual ~BSInputEventUser() {}
};

// src: RTTI (.?AVPlayerInputHandler@@)
class PlayerInputHandler : public BSInputEventUser {
public:
    virtual ~PlayerInputHandler() {}
};

// src: RTTI (.?AUSneakHandler@@)
struct SneakHandler : public PlayerInputHandler {
public:
    virtual ~SneakHandler() {}

    void* ScalarDeletingDestructor(unsigned int flags);
};

// src: RTTI (slot 0 of SneakHandler's vtable: its scalar deleting destructor, written out). Runs the destructor chain,
// which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* SneakHandler::ScalarDeletingDestructor(unsigned int flags)
{
    this->SneakHandler::~SneakHandler();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(this, false);
    }
    return this;
}
}   // namespace ns_SneakHandler_scalar_deleting_dtor

// @f4 0x140f48580
namespace ns_SprintHandler_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

// src: RTTI (.?AVBSInputEventUser@@)
class BSInputEventUser {
public:
    virtual ~BSInputEventUser() {}
};

// src: RTTI (.?AVPlayerInputHandler@@)
class PlayerInputHandler : public BSInputEventUser {
public:
    virtual ~PlayerInputHandler() {}
};

// src: RTTI (.?AVHeldStateHandler@@)
class HeldStateHandler : public PlayerInputHandler {
public:
    virtual ~HeldStateHandler() {}
};

// src: RTTI (.?AUSprintHandler@@)
struct SprintHandler : public HeldStateHandler {
public:
    virtual ~SprintHandler() {}

    void* ScalarDeletingDestructor(unsigned int flags);
};

// src: RTTI (slot 0 of SprintHandler's vtable: its scalar deleting destructor, written out). Runs the destructor chain,
// which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* SprintHandler::ScalarDeletingDestructor(unsigned int flags)
{
    this->SprintHandler::~SprintHandler();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(this, false);
    }
    return this;
}
}   // namespace ns_SprintHandler_scalar_deleting_dtor

// @f4 0x140f485d0
namespace ns_TogglePOVHandler_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

struct TogglePOVHandler;

void TogglePOVHandler_dtor(TogglePOVHandler* object);  // TogglePOVHandler's destructor

// src: RTTI (slot 0 of TogglePOVHandler's vtable, .?AUTogglePOVHandler@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(TogglePOVHandler* object, unsigned int flags)
{
    TogglePOVHandler_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_TogglePOVHandler_scalar_deleting_dtor

// @f4 0x140f48630
namespace ns_ToggleRunHandler_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

// src: RTTI (.?AVBSInputEventUser@@)
class BSInputEventUser {
public:
    virtual ~BSInputEventUser() {}
};

// src: RTTI (.?AVPlayerInputHandler@@)
class PlayerInputHandler : public BSInputEventUser {
public:
    virtual ~PlayerInputHandler() {}
};

// src: RTTI (.?AUToggleRunHandler@@)
struct ToggleRunHandler : public PlayerInputHandler {
public:
    virtual ~ToggleRunHandler() {}

    void* ScalarDeletingDestructor(unsigned int flags);
};

// src: RTTI (slot 0 of ToggleRunHandler's vtable: its scalar deleting destructor, written out). Runs the destructor chain,
// which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ToggleRunHandler::ScalarDeletingDestructor(unsigned int flags)
{
    this->ToggleRunHandler::~ToggleRunHandler();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(this, false);
    }
    return this;
}
}   // namespace ns_ToggleRunHandler_scalar_deleting_dtor

// @f4 0x140f48680  bscore/BSTArray.inl:584
namespace ns_BSTArray_BSTEventSink_SpellAttack_Event_BSTArrayHeapAllocator_Add {
// The same machine code as BSTArray<BSTEventSink<AnimationDataCleanupEvent>*,BSTArrayHeapAllocator>::Add(BSTEventSink<AnimationDataCleanupEvent>*&) (0x14002e2d0); the declarations below are named after that copy's types.

struct BSTEventSinkAnimationDataCleanupEvent;  // BSTEventSink<AnimationDataCleanupEvent>

// BSTArray<BSTEventSink<AnimationDataCleanupEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkAnimationDataCleanupEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t BSTArray_BSTEventSink_SpellAttack_Event_BSTArrayHeapAllocator_Add(BSTEventSinkAnimationDataCleanupEvent* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkAnimationDataCleanupEventPtrArray::BSTArray_BSTEventSink_SpellAttack_Event_BSTArrayHeapAllocator_Add(BSTEventSinkAnimationDataCleanupEvent* const& aValue)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkAnimationDataCleanupEvent*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkAnimationDataCleanupEvent**>(data)[index]) BSTEventSinkAnimationDataCleanupEvent*(aValue);
    }
    return index;
}
}   // namespace ns_BSTArray_BSTEventSink_SpellAttack_Event_BSTArrayHeapAllocator_Add

// @f4 0x140f486e0  bscore/BSTArray.inl:602
// The element type: the array holds pointers to keywords.
struct Keyword;

// The array object: the heap block and its capacity, followed by the element count.
struct KeywordPointerArray
{
    BSTArrayHeapAllocator storage;  // 0x00
    BSTArrayBase base;              // 0x10
};

// Appends one keyword pointer, growing the array first when it is full, and returns its index.
uint32_t BSTArray_HeldStateHandler_BSTArrayHeapAllocator_Add(KeywordPointerArray* array, Keyword* const& keyword)
{
    const uint32_t capacity = array->storage.capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(&array->storage);
    const uint32_t index = array->base.AddUninitialized(allocator, capacity, 8);
    new (static_cast<Keyword**>(array->storage.data) + index) Keyword*(keyword);
    return index;
}

// @f4 0x140f48740  bscore/BSTArray.inl:584
namespace ns_BSTArray_PlayerInputHandler_BSTArrayHeapAllocator_Add {
struct PlayerInputHandler;  // PlayerInputHandler

// BSTArray<PlayerInputHandler*, BSTArrayHeapAllocator>
struct PlayerInputHandlerPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(PlayerInputHandler* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t PlayerInputHandlerPtrArray::Add(PlayerInputHandler* const& aValue)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(PlayerInputHandler*));
    if (index != (uint32_t)-1) {
        new (&static_cast<PlayerInputHandler**>(data)[index]) PlayerInputHandler*(aValue);
    }
    return index;
}
}   // namespace ns_BSTArray_PlayerInputHandler_BSTArrayHeapAllocator_Add

// @f4 0x140f487a0  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_SpellAttack {
struct BSTEventSinkSpellAttack_Event;  // BSTEventSink<SpellAttack::Event>

// BSTArray<BSTEventSink<SpellAttack::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkSpellAttack_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkSpellAttack_EventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkSpellAttack_Event*));
}
}   // namespace ns_BSTArray_AddUninitialized_SpellAttack

// @f4 0x140f487e0  bscore/BSTArray.inl:731
namespace ns_BSTArray_HeldStateHandler_BSTArrayHeapAllocator_AddUninitialized {
struct HeldStateHandler;  // HeldStateHandler

// BSTArray<HeldStateHandler*, BSTArrayHeapAllocator>
struct HeldStateHandlerPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t HeldStateHandlerPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(HeldStateHandler*));
}
}   // namespace ns_BSTArray_HeldStateHandler_BSTArrayHeapAllocator_AddUninitialized

// @f4 0x140f48820  bscore/BSTArray.inl:731
namespace ns_BSTArray_PlayerInputHandler_BSTArrayHeapAllocator_AddUninitialized {
struct PlayerInputHandler;  // PlayerInputHandler

// BSTArray<PlayerInputHandler*, BSTArrayHeapAllocator>
struct PlayerInputHandlerPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t PlayerInputHandlerPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(PlayerInputHandler*));
}
}   // namespace ns_BSTArray_PlayerInputHandler_BSTArrayHeapAllocator_AddUninitialized

// @f4 0x140f48870  game/ai/movement/PlayerControls.cpp:1405
namespace ns_AttackBlockHandler_CastSpell {
struct HeldStateHandler
{
    uint8_t pad00[0x28];
};


enum POWER_ATTACK_STATE : uint32_t
{
    POWER_ATTACK_NONE = 0
};

struct SettingT_INISettingCollection;

struct ActorMagicCaster;

struct AttackBlockHandler
{
    HeldStateHandler base00;
    uint64_t uiDualAttackStartTime;
    BSFixedString strDebounceEvent;
    POWER_ATTACK_STATE eCheckForPowerAttack;
    uint32_t uiNumPowerAttacks;
    SettingT_INISettingCollection* pInitialDelay;
    SettingT_INISettingCollection* pSubsequentDelay;
    float fAttackTimer;
    uint64_t uiRightAttackTimestamp;
    float fRightAttackHeldSeconds;
    float fRightAttackLastHeldSeconds;
    float fRightAttackLatchEngage;
    float fRightAttackLatchRelease;
    bool bDebounce;
    bool bCastAttemptMade;
    bool bLeftAttackButtonHeld;
    bool bRightAttackButtonHeld;
    bool bRightAttackQueued;
    bool bRightAttackPrevFrame;
    bool bSetAttackTimer;
    bool bCheckPostMeleeActions;
    bool bCheckPostThrowActions;
    uint8_t pad79[7];

    void CastSpell(ActorMagicCaster* apCaster, bool abDual);
};

struct MagicCaster
{
    virtual void unk00();
    virtual void Update();
    virtual void CastSpellImmediate();
    virtual void FindTouchTarget();
    virtual void RequestCastImpl();
    virtual void StartChargeImpl();
    virtual void StartReadyImpl();
    virtual void StartCastImpl();
    virtual void FinishCastImpl();
    virtual void InterruptCastImpl();
    virtual void SpellCast();
    virtual void CheckCast();
    virtual void GetCasterStatsObject();
    virtual void GetCasterAsActor();
    virtual void GetCasterObjectReference();
    virtual void GetMagicNode();
    virtual void ClearMagicNode();
    virtual void SetCurrentSpellImpl();
    virtual void SelectSpellImpl();
    virtual void DeselectSpellImpl();
    virtual void SetSkipCheckCast();
    virtual void SetCastingTimerForCharge();
    virtual int GetCastingIndex();
};

struct ActorMagicCaster : MagicCaster
{
    uint8_t pad48[0x208];
};

struct MagicItem;
struct PlayerCharacter;
struct BSTEventSource_SpellAttackEvent;

struct SpellAttackEvent
{
    MagicItem* item;
};

struct PlayerCharacterData
{
    uint8_t pad00[0x3e8];
    MagicItem** entries;
};

extern PlayerCharacterData* pPlayer_2;

extern "C" bool Actor_DualCastSpell(Actor* actor, TESObjectREFR* target);
extern "C" bool MagicCaster_CastSpell(MagicCaster* caster, MagicItem* item, TESObjectREFR* target, bool dual);
extern "C" bool MagicItem_IsSelfTargetedOnly(MagicItem* item);
extern "C" void PlayerCharacter_AddPlayerAction(PlayerCharacter* player, int action, TESObjectREFR* target);
extern "C" BSTEventSource_SpellAttackEvent* SpellAttack_QEventSource();
extern "C" void BSTEventSource_SpellAttack_Event_Notify(BSTEventSource_SpellAttackEvent* source, const SpellAttackEvent& event);

// src: PC_PDB_2019 0x140f48870
void AttackBlockHandler::CastSpell(ActorMagicCaster* apCaster, bool abDual)
{
    PlayerCharacterData* playerData = pPlayer_2;
    MagicItem* item = *((MagicItem**)((uint8_t*)playerData + 0x3e8 + (int64_t)apCaster->GetCastingIndex() * 8));
    bool dual = abDual;
    ActorMagicCaster* caster = apCaster;
    if (dual)
        Actor_DualCastSpell((Actor*)pPlayer_2, nullptr);
    else
        MagicCaster_CastSpell(caster, item, nullptr, false);
    bCastAttemptMade = true;
    bool selfTargeted = MagicItem_IsSelfTargetedOnly(item);
    if (selfTargeted)
        PlayerCharacter_AddPlayerAction((PlayerCharacter*)pPlayer_2, PLAYER_ACTION_CAST_SELF_SPELL, nullptr);
    else
        PlayerCharacter_AddPlayerAction((PlayerCharacter*)pPlayer_2, PLAYER_ACTION_CAST_PROJECTILE_SPELL, nullptr);
    SpellAttackEvent event;
    event.item = item;
    BSTEventSource_SpellAttack_Event_Notify(SpellAttack_QEventSource(), event);
}
}   // namespace ns_AttackBlockHandler_CastSpell

// @f4 0x140f48ba0  bscore/BSTArray.inl:1188
namespace ns_BSTArray_BSTEventSink_SpellAttack_Event_BSTArrayHeapAllocator_Clear {
struct BSTEventSinkSpellAttack_Event;  // BSTEventSink<SpellAttack::Event>

// BSTArray<BSTEventSink<SpellAttack::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkSpellAttack_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkSpellAttack_EventPtrArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_BSTEventSink_SpellAttack_Event_BSTArrayHeapAllocator_Clear

// @f4 0x140f48bd0  bscore/BSTArray.inl:1188
namespace ns_BSTArray_HeldStateHandler_BSTArrayHeapAllocator_Clear {
struct HeldStateHandler;  // HeldStateHandler

// BSTArray<HeldStateHandler*, BSTArrayHeapAllocator>
struct HeldStateHandlerPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void HeldStateHandlerPtrArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_HeldStateHandler_BSTArrayHeapAllocator_Clear

// @f4 0x140f48c00  bscore/BSTArray.inl:1188
namespace ns_BSTArray_PlayerInputHandler_BSTArrayHeapAllocator_Clear {
struct PlayerInputHandler;  // PlayerInputHandler

// BSTArray<PlayerInputHandler*, BSTArrayHeapAllocator>
struct PlayerInputHandlerPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void PlayerInputHandlerPtrArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_PlayerInputHandler_BSTArrayHeapAllocator_Clear

// @f4 0x140f48c70  bscore/BSTArray.inl:1452
namespace ns_BSTArray_DestructItems_SpellAttack {
// Does nothing (an empty override or callback).
void BSTArray_DestructItems_SpellAttack()
{
}
}   // namespace ns_BSTArray_DestructItems_SpellAttack

// @f4 0x140f48c80  bscore/BSTArray.inl:1452
// Does nothing (an empty override or callback).
void BSTArray_HeldStateHandler_BSTArrayHeapAllocator_DestructItems()
{
}

// @f4 0x140f48c90  bscore/BSTArray.inl:1452
// Does nothing (an empty override or callback).
void BSTArray_PlayerInputHandler_BSTArrayHeapAllocator_DestructItems()
{
}

// @f4 0x140f48ca0  game/ai/movement/PlayerControls.cpp:2093
extern "C" void* BSTSingletonSDMBase_pinstanceS_BSInputEnableManager;
extern "C" void BSInputEnableManager_AllocateNewLayer(void* a, void* b, const char* name);
extern "C" void BSInputEnableManager_EnableUserEvent(void* a, uint32_t id, uint32_t flags, uint32_t zero, int mode);

extern "C" void ActivateHandler_DisableInput(void* self)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self);
    void** slot = reinterpret_cast<void**>(p + 0x28);
    if (*slot == nullptr) {
        BSInputEnableManager_AllocateNewLayer(BSTSingletonSDMBase_pinstanceS_BSInputEnableManager, slot, "Activation Handler Disable");
        void* obj = *slot;
        if (obj != nullptr) {
            uint32_t id = *reinterpret_cast<uint32_t*>(obj);
            BSInputEnableManager_EnableUserEvent(BSTSingletonSDMBase_pinstanceS_BSInputEnableManager, id, 0x100, 0, UserEvents::SENDER_MENU);
        }
    }
}

// @f4 0x140f49050  game/ai/movement/PlayerControls.cpp:1910
namespace ns_ActivateHandler_HandleEvent {
class ButtonEvent;
// Reference-counted base whose count shares its low 10 bits with handle bookkeeping.
struct BSHandleRefObject {
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();
    volatile long refCount;

    void DecRefHandle()
    {
        if ((_InterlockedDecrement(&refCount) & 0x3FF) == 0)
            DeleteThis();
    }
};

struct TESObjectREFR;

struct TESObjectREFR_Vtbl {
    void* unk000[0x188 / 8];
    bool (*Check188)(TESObjectREFR* self);
};

// A world reference: form data first, handle-counted base at +0x20.
struct TESObjectREFR {
    TESObjectREFR_Vtbl* vtbl;
    uint8_t unk08[0x18];
    BSHandleRefObject handleRef;
};

struct ActivateHandler {
    uint8_t unk00[0x34];
    bool bProcessingLoopingActivate;
};

struct Settings {
    uint8_t unk000[0xcf2];
    uint8_t flagsCF2;
};

extern void* BSTSingletonSDMBase_pinstanceS_BSInputEnableManager;
extern void* BSTSingletonSDMBase_pinstanceS_ViewCaster;
extern Settings* pPlayer_2;
extern void* sCharGenControlsDisabled_uValue_str;

bool BSInputEnableManager_OtherEventEnabled(void* manager, int mode);
uint32_t* ViewCasterBase_QActivatePickRef(void* source, uint32_t* handle);
void BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(uint32_t* handle, TESObjectREFR** ref);
bool TESObjectREFR_IsFurniture(TESObjectREFR* ref);
void ActivateHandler_HandleNormalActivate(ActivateHandler* menu, void* arg);
void ActivateHandler_HandleLoopingActivate(ActivateHandler* menu, void* arg);
void SendHUDMessage_ShowHUDMessage(void* sound, void* arg1, bool arg2, bool arg3);

// Runs one of two handlers depending on the looked-up reference's state; when the check fails,
// plays a notification instead if the setting asks for it.
void ActivateHandler_HandleEvent(ActivateHandler* menu, void* apEvent)
{
    if (BSInputEnableManager_OtherEventEnabled(BSTSingletonSDMBase_pinstanceS_BSInputEnableManager, 2)) {
        uint32_t handle;
        uint32_t* playerHandle = ViewCasterBase_QActivatePickRef(BSTSingletonSDMBase_pinstanceS_ViewCaster, &handle);
        TESObjectREFR* sppickRef = 0;
        BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(playerHandle, &sppickRef);
        TESObjectREFR* ref = sppickRef;
        bool useAlternate = ref && ref->vtbl->Check188(ref) && !TESObjectREFR_IsFurniture(ref);
        if (!menu->bProcessingLoopingActivate && !useAlternate)
            ActivateHandler_HandleNormalActivate(menu, apEvent);
        else
            ActivateHandler_HandleLoopingActivate(menu, apEvent);
        if (ref)
            ref->handleRef.DecRefHandle();
    } else if (pPlayer_2->flagsCF2 & 4) {
        SendHUDMessage_ShowHUDMessage(sCharGenControlsDisabled_uValue_str, 0, true, true);
    }
}
}   // namespace ns_ActivateHandler_HandleEvent

// @f4 0x140f49770  game/ai/movement/PlayerControls.cpp:962
namespace ns_LookHandler_HandleEvent_MouseMoveEvent {
// LookHandler::HandleEvent(const MouseMoveEvent*): mouse look. When the mouse moves more than 0.05 on either axis
// while the camera-side check allows it (BSTSingletonSDMBase_pinstanceS_MenuTopicManager, MenuTopicManager_StopRotation) and the player is in the state PlayerCharacter_QUpdatingDialogueRotation
// tests, PlayerCharacter_StopRotation runs on the player. Unless the player is in that state, the mouse's x and y movement (y turned
// upside down) become the look input in the player controls' data. The event is marked handled.
// src: modding community (CommonLibF4: BSInputEventUser's mouse-move HandleEvent is vtable slot 6; the event's
// handled field)

// The mouse moved.  src: modding community (InputEvent / MouseMoveEvent layout)
struct MouseMoveEvent {
    uint64_t unk00;    // 00
    uint64_t unk08;    // 08
    uint64_t unk10;    // 10
    uint64_t pNext;    // 18
    uint32_t uiTimeCode;    // 20
    uint32_t eHandled;  // 24: 1 = handled
    uint64_t strUserEvent;    // 28
    uint32_t iIDCode;   // 30
    uint32_t unk34;    // 34
    int32_t  iMouseInputX;        // 38: movement in mouse units
    int32_t  iMouseInputY;        // 3C
};

// The player controls' shared input state.  src: modding community (PlayerControlsData)
struct PlayerControlsData {
    uint64_t MoveInputVec;  // 00
    float    LookInputVec_x;  // 08
    float    LookInputVec_y;  // 0C
};

struct Player {
    bool PlayerCharacter_QUpdatingDialogueRotation();  // (reasoned) a state in which the stick does not look around
    void PlayerCharacter_StopRotation();
};

struct CameraSide {
    bool MenuTopicManager_StopRotation();

    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint32_t unk48;  // 48
    bool     active; // 4C
};

extern Player*     pPlayer_2;  // the player
extern CameraSide* BSTSingletonSDMBase_pinstanceS_MenuTopicManager;

// Handles the look controls.  src: RTTI
class LookHandler {
public:
    virtual void HandleEvent(MouseMoveEvent* a_event);

    uint64_t                     unk08;  // 08
    PlayerControlsData* data;   // 10
};

void LookHandler::HandleEvent(MouseMoveEvent* apEvent)
{
    if (BSTSingletonSDMBase_pinstanceS_MenuTopicManager->active && (static_cast<float>(apEvent->iMouseInputX) > 0.05f || static_cast<float>(apEvent->iMouseInputY) > 0.05f) && pPlayer_2->PlayerCharacter_QUpdatingDialogueRotation() &&
        BSTSingletonSDMBase_pinstanceS_MenuTopicManager->MenuTopicManager_StopRotation()) {
        pPlayer_2->PlayerCharacter_StopRotation();
    }
    if (!pPlayer_2->PlayerCharacter_QUpdatingDialogueRotation()) {
        data->LookInputVec_x = static_cast<float>(apEvent->iMouseInputX);
        data->LookInputVec_y = -static_cast<float>(apEvent->iMouseInputY);
    }
    apEvent->eHandled = 1;
}
}   // namespace ns_LookHandler_HandleEvent_MouseMoveEvent

// @f4 0x140f49d60  game/ai/movement/PlayerControls.cpp:921
struct TargetContainer
{
    uint8_t unk00[0x10];
    struct InnerData
    {
        uint32_t field00;
        uint32_t field04;
    } *inner;
};

struct SourceData
{
    uint8_t unk00[0x24];
    uint32_t field24;
    uint32_t field28;
    uint32_t field2c;
    uint32_t field30;
    uint32_t field34;
    uint32_t field38;
    uint32_t field3c;
};

extern "C" void MovementHandler_HandleEvent_ThumbstickEvent(TargetContainer* dest, SourceData* src)
{
    dest->inner->field00 = src->field38;
    dest->inner->field04 = src->field3c;
    src->field24 = 1;
}

// @f4 0x140f4afe0  game/ai/movement/PlayerControls.cpp:1373
namespace ns_AttackBlockHandler_HandlePowerAttacks {
enum DEFAULT_OBJECT
{
};

namespace ActionInput
{
    enum ACTIONPRIORITY
    {
        ACTIONPRIORITY_2 = 2,
    };
}

// src: PC_PDB_2019 (PlayerControls)
class PlayerControls
{
public:
    bool DoAction(DEFAULT_OBJECT aeAction, ActionInput::ACTIONPRIORITY aePriority);
};

extern PlayerControls* BSTSingletonSDMBase_pinstanceS_PlayerControls;   // PlayerControls::pinstance

// The power attack action for each attack kind (values from the default object list).
static const DEFAULT_OBJECT ACTION_POWER_ATTACK = static_cast<DEFAULT_OBJECT>(0x18a);
static const DEFAULT_OBJECT ACTION_POWER_ATTACK_1 = static_cast<DEFAULT_OBJECT>(0x3a);
static const DEFAULT_OBJECT ACTION_POWER_ATTACK_2 = static_cast<DEFAULT_OBJECT>(0x3b);
static const DEFAULT_OBJECT ACTION_POWER_ATTACK_3 = static_cast<DEFAULT_OBJECT>(0x3c);

// src: PC_PDB_2019 (AttackBlockHandler, 128 bytes)
class AttackBlockHandler
{
protected:
    void HandlePowerAttacks(float afHeldSecs);

public:
    // Which power attack to check for (value names assumed).
    enum POWER_ATTACK_STATE
    {
        POWER_ATTACK_STATE_1 = 1,
        POWER_ATTACK_STATE_2 = 2,
        POWER_ATTACK_STATE_3 = 3,
    };

    char cData00[0x38];                                 // HeldStateHandler base, uiDualAttackStartTime, strDebounceEvent
    POWER_ATTACK_STATE eCheckForPowerAttack;            // 0x38
    unsigned int uiNumPowerAttacks;                     // 0x3c
    SettingT<INISettingCollection>* pInitialDelay;      // 0x40
    SettingT<INISettingCollection>* pSubsequentDelay;   // 0x48
};

// Starts another power attack each time the attack button has been held past the next delay.
// src: PC_PDB_2019 0x140f4afe0
void AttackBlockHandler::HandlePowerAttacks(float afHeldSecs)
{
    float fTime = afHeldSecs;
    if (uiNumPowerAttacks != 0)
        fTime -= pInitialDelay->uValue.f;
    if (uiNumPowerAttacks > 1)
        fTime -= static_cast<float>(uiNumPowerAttacks - 1) * pSubsequentDelay->uValue.f;
    if ((uiNumPowerAttacks == 0 && fTime > pInitialDelay->uValue.f) || (uiNumPowerAttacks != 0 && fTime > pSubsequentDelay->uValue.f))
    {
        DEFAULT_OBJECT eAction = ACTION_POWER_ATTACK;
        switch (eCheckForPowerAttack)
        {
        case POWER_ATTACK_STATE_1:
            eAction = ACTION_POWER_ATTACK_1;
            break;
        case POWER_ATTACK_STATE_2:
            eAction = ACTION_POWER_ATTACK_2;
            break;
        case POWER_ATTACK_STATE_3:
            eAction = ACTION_POWER_ATTACK_3;
            break;
        }
        BSTSingletonSDMBase_pinstanceS_PlayerControls->DoAction(eAction, ActionInput::ACTIONPRIORITY_2);
        ++uiNumPowerAttacks;
    }
}
}   // namespace ns_AttackBlockHandler_HandlePowerAttacks

// @f4 0x140f4b390  game/ai/movement/PlayerControls.cpp:1157
namespace ns_AttackBlockHandler_IsPlayerThrowingWeapon {
// src: PC_PDB_2019 0x140f4b390

extern unsigned __int64 pPlayer_2;

struct EquippedItems;

extern "C" void BSSpinLock_Lock(BSSpinLock* lock, uint32_t spinCount);
extern "C" BSSpinLock* AIProcess_GetEquippedItemArrayLock(AIProcess* process);
extern "C" EquippedItems* AIProcess_GetEquippedItemArray(AIProcess* process);

struct WeaponTest { bool found; };
struct EquippedItemVisitor {
    const unsigned char* aeFormType;
    WeaponTest** test;
};
extern "C" int BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_1e2adfbd(EquippedItems* items, const EquippedItemVisitor* visitor);

struct PlayerObject {
    char pad[0x300];
    AIProcess* pCurrentProcess;
};

typedef volatile long InterlockedLong;

struct BSAutoLock {
    BSAutoLock(BSSpinLock* lock) : lock(lock)
    {
        if (lock)
            BSSpinLock_Lock(lock, 0);
    }
    ~BSAutoLock()
    {
        if (lock) {
            uint32_t count = lock->lockCount;
            uint32_t previous = count - 1;
            if (previous == 0) {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange(reinterpret_cast<InterlockedLong*>(&lock->lockCount), previous, count);
            } else {
                _InterlockedDecrement(reinterpret_cast<InterlockedLong*>(&lock->lockCount));
            }
        }
    }
    BSSpinLock* lock;
};

class AttackBlockHandler {
public:
    bool IsPlayerThrowingWeapon();
};

bool AttackBlockHandler::IsPlayerThrowingWeapon() {
    PlayerObject* player = reinterpret_cast<PlayerObject*>(pPlayer_2);
    AIProcess* process = player->pCurrentProcess;
    bool result;

    if (process) {
        unsigned char formType = 0x2b;
        WeaponTest test = {};
        WeaponTest* capture = &test;
        int found;

        {
            BSAutoLock guard(AIProcess_GetEquippedItemArrayLock(process));
            EquippedItems* items = AIProcess_GetEquippedItemArray(process);
            if (items) {
                EquippedItemVisitor visitor;
                visitor.aeFormType = &formType;
                visitor.test = &capture;
                found = BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_1e2adfbd(items, &visitor);
            } else {
                found = 1;
            }
        }

        result = found == 0;
    } else {
        result = false;
    }
    return result;
}
}   // namespace ns_AttackBlockHandler_IsPlayerThrowingWeapon

// @f4 0x140f4b460  bscore/BSTArray.inl:1478
namespace ns_BSTArray_BSTEventSink_SpellAttack_Event_BSTArrayHeapAllocator_MoveItems {
struct BSTEventSinkSpellAttack_Event;  // BSTEventSink<SpellAttack::Event>

// BSTArray<BSTEventSink<SpellAttack::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkSpellAttack_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkSpellAttack_EventPtrArray::MoveItems(uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    BSTArrayBase::MoveItems(data, aiDestIndex, aiSrcIndex, aiCount, sizeof(BSTEventSinkSpellAttack_Event*));
}
}   // namespace ns_BSTArray_BSTEventSink_SpellAttack_Event_BSTArrayHeapAllocator_MoveItems

// @f4 0x140f4b490  bscore/BSTArray.inl:1478
namespace ns_BSTArray_HeldStateHandler_BSTArrayHeapAllocator_MoveItems {
struct HeldStateHandler;  // HeldStateHandler

// BSTArray<HeldStateHandler*, BSTArrayHeapAllocator>
struct HeldStateHandlerPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void HeldStateHandlerPtrArray::MoveItems(uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    BSTArrayBase::MoveItems(data, aiDestIndex, aiSrcIndex, aiCount, sizeof(HeldStateHandler*));
}
}   // namespace ns_BSTArray_HeldStateHandler_BSTArrayHeapAllocator_MoveItems

// @f4 0x140f4b4c0  bscore/BSTArray.inl:1478
namespace ns_BSTArray_PlayerInputHandler_BSTArrayHeapAllocator_MoveItems {
struct PlayerInputHandler;  // PlayerInputHandler

// BSTArray<PlayerInputHandler*, BSTArrayHeapAllocator>
struct PlayerInputHandlerPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void PlayerInputHandlerPtrArray::MoveItems(uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    BSTArrayBase::MoveItems(data, aiDestIndex, aiSrcIndex, aiCount, sizeof(PlayerInputHandler*));
}
}   // namespace ns_BSTArray_PlayerInputHandler_BSTArrayHeapAllocator_MoveItems

// @f4 0x140f4b4f0  bscore/bstevent.h:207
namespace ns_BSTEventSource_SpellAttack_Event_Notify {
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

    void BSTEventSource_SpellAttack_Event_Notify(const UnknownEvent* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown::BSTEventSource_SpellAttack_Event_Notify(const UnknownEvent* arEvent)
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
}   // namespace ns_BSTEventSource_SpellAttack_Event_Notify

// @f4 0x140f4b7f0  bscore/bstevent.h:207
namespace ns_BSTEventSource_MeleeAttackJustReleasedEvent_Notify {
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

    void BSTEventSource_MeleeAttackJustReleasedEvent_Notify(const UnknownEvent* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown::BSTEventSource_MeleeAttackJustReleasedEvent_Notify(const UnknownEvent* arEvent)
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
}   // namespace ns_BSTEventSource_MeleeAttackJustReleasedEvent_Notify

// @f4 0x140f4bcf0  game/ai/movement/PlayerControls.h:114
namespace ns_PlayerInputHandler_PerFrameUpdate {
class PlayerInputHandler;

// src: RTTI (slot 9 of PlayerInputHandler's vtable, shared with 13 other vtables); the function's name is not known. It does nothing (an empty virtual function).
void PlayerInputHandler_PerFrameUpdate(PlayerInputHandler* object)
{
}
}   // namespace ns_PlayerInputHandler_PerFrameUpdate

// @f4 0x140f4bdd0  bsdevices/UserEventDefines.h:104
namespace ns_UserEvents_QAutoMove {
extern int UserEvents_QAutoMove_local_static_guard;
extern unsigned char UserEvents_QAutoMove_AutoMoveStr[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_UserEvents_QAutoMove_AutoMoveStr();

void* UserEvents_QAutoMove()
{
    if ((UserEvents_QAutoMove_local_static_guard & 1) == 0)
    {
        UserEvents_QAutoMove_local_static_guard = UserEvents_QAutoMove_local_static_guard | 1;
        BSFixedString_ctor_char(UserEvents_QAutoMove_AutoMoveStr, "AutoMove");
        atexit_atonexit(atexit_UserEvents_QAutoMove_AutoMoveStr);
    }
    return UserEvents_QAutoMove_AutoMoveStr;
}
}   // namespace ns_UserEvents_QAutoMove

// @f4 0x140f4be40  bsdevices/UserEventDefines.h:121
namespace ns_UserEvents_QDualAttack {
// The function-local static BSFixedString "DualAttack" and its guard bits.
extern FixedString UserEvents_QDualAttack_DualAttackStr;
extern uint32_t UserEvents_QDualAttack_local_static_guard;
// BSFixedString constructor from a C string.
void BSFixedString_ctor_char(FixedString* string, const char* text);
// At-exit destructor of the static string.
void atexit_UserEvents_QDualAttack_DualAttackStr();
int atexit_atonexit(void (*function)());

// src: string "DualAttack" - the shared "DualAttack" fixed string, created on first use.
const FixedString& UserEvents_QDualAttack()
{
    if ((UserEvents_QDualAttack_local_static_guard & 1) == 0)
    {
        UserEvents_QDualAttack_local_static_guard |= 1;
        BSFixedString_ctor_char(&UserEvents_QDualAttack_DualAttackStr, "DualAttack");
        atexit_atonexit(atexit_UserEvents_QDualAttack_DualAttackStr);
    }
    return UserEvents_QDualAttack_DualAttackStr;
}
}   // namespace ns_UserEvents_QDualAttack

// @f4 0x140f4bea0  bsdevices/UserEventDefines.h:123
namespace ns_UserEvents_QForceRelease {
extern int UserEvents_QForceRelease_local_static_guard;
extern unsigned char UserEvents_QForceRelease_ForceReleaseStr[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_UserEvents_QForceRelease_ForceReleaseStr();

void* UserEvents_QForceRelease()
{
    if ((UserEvents_QForceRelease_local_static_guard & 1) == 0)
    {
        UserEvents_QForceRelease_local_static_guard = UserEvents_QForceRelease_local_static_guard | 1;
        BSFixedString_ctor_char(UserEvents_QForceRelease_ForceReleaseStr, "ForceRelease");
        atexit_atonexit(atexit_UserEvents_QForceRelease_ForceReleaseStr);
    }
    return UserEvents_QForceRelease_ForceReleaseStr;
}
}   // namespace ns_UserEvents_QForceRelease

// @f4 0x140f4bf30  bsdevices/UserEventDefines.h:135
namespace ns_UserEvents_QMelee {
extern int UserEvents_QMelee_local_static_guard;
extern unsigned char UserEvents_QMelee_MeleeStr[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_UserEvents_QMelee_MeleeStr();

void* UserEvents_QMelee()
{
    if ((UserEvents_QMelee_local_static_guard & 1) == 0)
    {
        UserEvents_QMelee_local_static_guard = UserEvents_QMelee_local_static_guard | 1;
        BSFixedString_ctor_char(UserEvents_QMelee_MeleeStr, "Melee");
        atexit_atonexit(atexit_UserEvents_QMelee_MeleeStr);
    }
    return UserEvents_QMelee_MeleeStr;
}
}   // namespace ns_UserEvents_QMelee

// @f4 0x140f4bf90  bsdevices/UserEventDefines.h:158
namespace ns_UserEvents_QPrimaryAttack {
extern int UserEvents_QPrimaryAttack_local_static_guard;
extern unsigned char UserEvents_QPrimaryAttack_PrimaryAttackStr[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_UserEvents_QPrimaryAttack_PrimaryAttackStr();

void* UserEvents_QPrimaryAttack()
{
    if ((UserEvents_QPrimaryAttack_local_static_guard & 1) == 0)
    {
        UserEvents_QPrimaryAttack_local_static_guard = UserEvents_QPrimaryAttack_local_static_guard | 1;
        BSFixedString_ctor_char(UserEvents_QPrimaryAttack_PrimaryAttackStr, "PrimaryAttack");
        atexit_atonexit(atexit_UserEvents_QPrimaryAttack_PrimaryAttackStr);
    }
    return UserEvents_QPrimaryAttack_PrimaryAttackStr;
}
}   // namespace ns_UserEvents_QPrimaryAttack

// @f4 0x140f4c040  bsdevices/UserEventDefines.h:197
namespace ns_UserEvents_QRun {
extern int UserEvents_QRun_local_static_guard;
extern unsigned char UserEvents_QRun_RunStr[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_UserEvents_QRun_RunStr();

void* UserEvents_QRun()
{
    if ((UserEvents_QRun_local_static_guard & 1) == 0)
    {
        UserEvents_QRun_local_static_guard = UserEvents_QRun_local_static_guard | 1;
        BSFixedString_ctor_char(UserEvents_QRun_RunStr, "Run");
        atexit_atonexit(atexit_UserEvents_QRun_RunStr);
    }
    return UserEvents_QRun_RunStr;
}
}   // namespace ns_UserEvents_QRun

// @f4 0x140f4c0a0  bsdevices/UserEventDefines.h:200
namespace ns_UserEvents_QSecondaryAttack {
extern int UserEvents_QSecondaryAttack_local_static_guard;
extern unsigned char UserEvents_QSecondaryAttack_SecondaryAttackStr[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_UserEvents_QSecondaryAttack_SecondaryAttackStr();

void* UserEvents_QSecondaryAttack()
{
    if ((UserEvents_QSecondaryAttack_local_static_guard & 1) == 0)
    {
        UserEvents_QSecondaryAttack_local_static_guard = UserEvents_QSecondaryAttack_local_static_guard | 1;
        BSFixedString_ctor_char(UserEvents_QSecondaryAttack_SecondaryAttackStr, "SecondaryAttack");
        atexit_atonexit(atexit_UserEvents_QSecondaryAttack_SecondaryAttackStr);
    }
    return UserEvents_QSecondaryAttack_SecondaryAttackStr;
}
}   // namespace ns_UserEvents_QSecondaryAttack

// @f4 0x140f4c100  bsdevices/UserEventDefines.h:202
namespace ns_UserEvents_QSneak {
extern int UserEvents_QSneak_local_static_guard;
extern unsigned char UserEvents_QSneak_SneakStr[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_UserEvents_QSneak_SneakStr();

void* UserEvents_QSneak()
{
    if ((UserEvents_QSneak_local_static_guard & 1) == 0)
    {
        UserEvents_QSneak_local_static_guard = UserEvents_QSneak_local_static_guard | 1;
        BSFixedString_ctor_char(UserEvents_QSneak_SneakStr, "Sneak");
        atexit_atonexit(atexit_UserEvents_QSneak_SneakStr);
    }
    return UserEvents_QSneak_SneakStr;
}
}   // namespace ns_UserEvents_QSneak

// @f4 0x140f4c160  bsdevices/UserEventDefines.h:204
namespace ns_UserEvents_QSprint {
extern int UserEvents_QSprint_local_static_guard;
extern unsigned char UserEvents_QSprint_SprintStr[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_UserEvents_QSprint_SprintStr();

void* UserEvents_QSprint()
{
    if ((UserEvents_QSprint_local_static_guard & 1) == 0)
    {
        UserEvents_QSprint_local_static_guard = UserEvents_QSprint_local_static_guard | 1;
        BSFixedString_ctor_char(UserEvents_QSprint_SprintStr, "Sprint");
        atexit_atonexit(atexit_UserEvents_QSprint_SprintStr);
    }
    return UserEvents_QSprint_SprintStr;
}
}   // namespace ns_UserEvents_QSprint

// @f4 0x140f4c1c0  bsdevices/UserEventDefines.h:209
namespace ns_UserEvents_QToggleAlwaysRun {
extern int UserEvents_QToggleAlwaysRun_local_static_guard;
extern unsigned char UserEvents_QToggleAlwaysRun_ToggleAlwaysRunStr[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_UserEvents_QToggleAlwaysRun_ToggleAlwaysRunStr();

void* UserEvents_QToggleAlwaysRun()
{
    if ((UserEvents_QToggleAlwaysRun_local_static_guard & 1) == 0)
    {
        UserEvents_QToggleAlwaysRun_local_static_guard = UserEvents_QToggleAlwaysRun_local_static_guard | 1;
        BSFixedString_ctor_char(UserEvents_QToggleAlwaysRun_ToggleAlwaysRunStr, "ToggleAlwaysRun");
        atexit_atonexit(atexit_UserEvents_QToggleAlwaysRun_ToggleAlwaysRunStr);
    }
    return UserEvents_QToggleAlwaysRun_ToggleAlwaysRunStr;
}
}   // namespace ns_UserEvents_QToggleAlwaysRun

// @f4 0x140f4c230  game/ai/movement/PlayerControls.cpp:2104
namespace ns_ActivateHandler_ReenableInput {
extern "C" int BSInputEnableLayer_DecRef(void* self);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" void* MemoryManager_Instance_cbuffer;

class BSInputEnableLayer;
struct ActivateHandler {
    uint8_t unk00[0x28];
    BSInputEnableLayer* spInputLayer;
};

extern "C" void ActivateHandler_ReenableInput(ActivateHandler* self)
{
    void* p = self->spInputLayer;
    if (p == nullptr) {
        return;
    }
    self->spInputLayer = nullptr;
    if (BSInputEnableLayer_DecRef(p) != 0) {
        return;
    }
    if (MemoryManager_Instance_uiinitFence != 2U) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, p, false);
}
}   // namespace ns_ActivateHandler_ReenableInput

// @f4 0x140f4c290  bscore/bstevent.h:131
namespace ns_BSTEventSource_SpellAttack_Event_RegisterSink {
struct PointerArray
{
	BSTArrayHeapAllocator allocator;
	BSTArrayBase base;

	__forceinline uint32_t Find(void* item) const
	{
		uint32_t index = 0xFFFFFFFF;
		for (uint32_t i = 0; i < base.size && index == 0xFFFFFFFF; ++i)
		{
			if (static_cast<void**>(allocator.data)[i] == item)
				index = i;
		}
		return index;
	}

	__forceinline void PushBack(void* item)
	{
		BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
		uint32_t index = base.AddUninitialized(functor, allocator.capacity, sizeof(void*));
		if (index != 0xFFFFFFFF)
			new (&static_cast<void**>(allocator.data)[index]) void*(item);
	}

	__forceinline void AddUnique(void* item)
	{
		if (Find(item) == 0xFFFFFFFF)
			PushBack(item);
	}

	__forceinline void RemoveAt(uint32_t index)
	{
		uint32_t size = base.size;
		uint32_t after = size - index - 1;
		uint32_t count = after < 1 ? after : 1;
		base.MoveItems(allocator.data, index, size - count, count, sizeof(void*));
		--base.size;
	}
};

void BSSpinLock_Lock(BSSpinLock* lock, uint32_t pauseCount);

struct RegistrationLists
{
	BSSpinLock lock;
	PointerArray inactive;
	PointerArray active;
	PointerArray pending;
	uint8_t useActive;
};

// Registers item in the active or inactive list (once) and drops it from the pending list.
void BSTEventSource_SpellAttack_Event_RegisterSink(RegistrationLists* lists, void* pSink)
{
	if (!pSink)
		return;
	BSSpinLock_Lock(&lists->lock, 0);
	if (lists->useActive > 0)
		lists->active.AddUnique(pSink);
	else
		lists->inactive.AddUnique(pSink);
	uint32_t index = lists->pending.Find(pSink);
	if (index != 0xFFFFFFFF)
		lists->pending.RemoveAt(index);
	uint32_t count = lists->lock.lockCount;
	if (count - 1 == 0)
	{
		lists->lock.owningThread = 0;
		_mm_mfence();
		_InterlockedCompareExchange((long*)&lists->lock.lockCount, 0, count);
	}
	else
	{
		_InterlockedDecrement((long*)&lists->lock.lockCount);
	}
}
}   // namespace ns_BSTEventSource_SpellAttack_Event_RegisterSink

// @f4 0x140f4c440  bscore/BSTArray.inl:1146
namespace ns_BSTArray_BSTEventSink_SpellAttack_Event_BSTArrayHeapAllocator_RemoveFast {
void BSTArray_BSTEventSink_SpellAttack_Event_BSTArrayHeapAllocator_RemoveFast(void* storage, uint32_t aiIndex, uint32_t aiHowMany)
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
}   // namespace ns_BSTArray_BSTEventSink_SpellAttack_Event_BSTArrayHeapAllocator_RemoveFast

// @f4 0x140f4c4a0  bscore/BSTArray.inl:1146
void BSTArray_HeldStateHandler_BSTArrayHeapAllocator_RemoveFast(void* storage, uint32_t first, uint32_t count)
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

// @f4 0x140f4c500  bscore/BSTArray.inl:1146
void BSTArray_PlayerInputHandler_BSTArrayHeapAllocator_RemoveFast(void* storage, uint32_t first, uint32_t count)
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

// @f4 0x140f4c590  game/ai/movement/PlayerControls.cpp:1079
// Reasoned: sets the flag at 0x20; turning it off clears the value at 0x72.
struct AttackBlockHandler_SetHeldStateActive_Object
{
    void AttackBlockHandler_SetHeldStateActive(bool on);

    uint8_t  unk00[0x20];
    bool     enabled; // 0x20
    uint8_t  unk21[0x51];
    uint8_t  value;   // 0x72
    uint8_t  value2;  // 0x73
};

void AttackBlockHandler_SetHeldStateActive_Object::AttackBlockHandler_SetHeldStateActive(bool on)
{
    enabled = on;
    if (!on)
    {
        value = 0;
        value2 = 0;
    }
}

// @f4 0x140f4c5a0  game/ai/movement/PlayerControls.h:137
namespace ns_HeldStateHandler_SetHeldStateActive {
struct HeldStateHandler
{
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
    int unk14;
    int unk18;
    int unk1c;
    unsigned char bHeldStateActive;
};
void HeldStateHandler_SetHeldStateActive(HeldStateHandler* record, bool abFlag)
{
    record->bHeldStateActive = abFlag;
}
}   // namespace ns_HeldStateHandler_SetHeldStateActive

// @f4 0x140f4c5b0  game/ai/movement/PlayerControls.h:116
namespace ns_PlayerInputHandler_SetInQuickContainer {
struct PlayerInputHandler
{
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
    int unk14;
    unsigned char InQuickContainer;
    void SetInQuickContainer(bool value);
};
void PlayerInputHandler::SetInQuickContainer(bool aInQuickContainer)
{
    InQuickContainer = aInQuickContainer;
}
}   // namespace ns_PlayerInputHandler_SetInQuickContainer

// @f4 0x140f4c5c0  bsdevices/BSInputEvent.h:399
struct BSInputEventUser
{
    int unk00;
    int unk04;
    unsigned char InputEventHandlingEnabled;
    void SetInputEventHandlingEnabled(bool value);
};
void BSInputEventUser::SetInputEventHandlingEnabled(bool value)
{
    InputEventHandlingEnabled = value;
}

// @f4 0x140f4c5d0  game/ai/PlayerCharacter.h:875
// src: reasoned - copy int from arg2 into 0xa5c
void PlayerCharacter_SetLoopingActivateRef(void* self, void* other)
{
    *(int *)&((fields::PlayerCharacter *)self)->hLoopingActivateRef_iBits = *(int*)other;
}

// @f4 0x140f4c5e0  game/ai/movement/PlayerControls.h:140
namespace ns_HeldStateHandler_SetTriggerForceRelease {
struct HeldStateHandler
{
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
    int unk14;
    int unk18;
    int unk1c;
    unsigned char bHeldStateActive;
    unsigned char bTriggerReleaseEvent;
    void SetTriggerForceRelease(bool value);
};
void HeldStateHandler::SetTriggerForceRelease(bool abProcRelease)
{
    bTriggerReleaseEvent = abProcRelease;
}
}   // namespace ns_HeldStateHandler_SetTriggerForceRelease

// @f4 0x140f4c5f0  game/ai/movement/PlayerControls.cpp:1901
namespace ns_ActivateHandler_ShouldHandleEvent {
// ActivateHandler::ShouldHandleEvent: whether an input event is the "Activate" user event or, while the handler's flag
// at +0x18 is set, the user event UserEvents_QQCTakeItem names.
// src: modding community (CommonLibF4: BSInputEventUser::ShouldHandleEvent is vtable slot 1; InputEvent::QUserEvent is
// slot 2); the string in the executable
//
// The game keeps the event name in a function-local static (`static const BSFixedString name("Activate");`). It is written
// out here as the compiler builds it (a guard bit, the constructor, its release queued with atexit), because the
// checker can only bind the release routine by its address.

// A pooled, reference-counted string; equal strings share one pointer.  src: modding community
class BSFixedString {
public:
    BSFixedString(const char* a_string);

    bool operator==(const BSFixedString& a_other) const { return data == a_other.data; }

    const char* data;  // 00
};

// An input event: a button, a stick, a mouse move.  src: RTTI; slot order from CommonLibF4
class InputEvent {
public:
    virtual ~InputEvent();
    virtual bool                 HasIDCode() const;
    virtual const BSFixedString& QUserEvent() const;  // 10: the user event name ("Activate", "Jump", ...)
};

extern uint32_t      UserEvents_QActivate_local_static_guard;  // guard bits of the static below
extern BSFixedString UserEvents_QActivate_ActivateStr;  // the static "Activate"
int  atexit_atonexit(void (*a_func)());  // atexit
void atexit_UserEvents_QActivate_ActivateStr();                  // releases the static at exit

const BSFixedString& UserEvents_QQCTakeItem();  // another user event name (a static, like the one below)

// Handles the activate control.  src: RTTI
class ActivateHandler {
public:
    virtual bool ShouldHandleEvent(const InputEvent* a_event);

    uint64_t unk08;     // 08
    uint64_t rData;     // 10
    bool     altEvent;  // 18 (reasoned)
};

bool ActivateHandler::ShouldHandleEvent(const InputEvent* apEvent)
{
    if (!(UserEvents_QActivate_local_static_guard & 1)) {
        UserEvents_QActivate_local_static_guard |= 1;
        UserEvents_QActivate_ActivateStr.BSFixedString::BSFixedString("Activate");
        atexit_atonexit(atexit_UserEvents_QActivate_ActivateStr);
    }
    return apEvent->QUserEvent() == UserEvents_QActivate_ActivateStr || (altEvent && apEvent->QUserEvent() == UserEvents_QQCTakeItem());
}
}   // namespace ns_ActivateHandler_ShouldHandleEvent

// @f4 0x140f4c680  game/ai/movement/PlayerControls.cpp:1061
namespace ns_AttackBlockHandler_ShouldHandleEvent {
// AttackBlockHandler::ShouldHandleEvent: while the fighting controls are enabled (BSInputEnableManager_UserEventEnabled with 0x40 on
// BSTSingletonSDMBase_pinstanceS_BSInputEnableManager), whether an input event is the "SecondaryAttack" user event or the one UserEvents_QPrimaryAttack names.
// src: modding community (CommonLibF4: BSInputEventUser::ShouldHandleEvent is vtable slot 1; InputEvent::QUserEvent is
// slot 2); the string in the executable
//
// The game keeps the event name in a function-local static (`static const BSFixedString name("SecondaryAttack");`). It is written
// out here as the compiler builds it (a guard bit, the constructor, its release queued with atexit), because the
// checker can only bind the release routine by its address.

// A pooled, reference-counted string; equal strings share one pointer.  src: modding community
class BSFixedString {
public:
    BSFixedString(const char* a_string);

    bool operator==(const BSFixedString& a_other) const { return data == a_other.data; }

    const char* data;  // 00
};

// An input event: a button, a stick, a mouse move.  src: RTTI; slot order from CommonLibF4
class InputEvent {
public:
    virtual ~InputEvent();
    virtual bool                 HasIDCode() const;
    virtual const BSFixedString& QUserEvent() const;  // 10: the user event name ("SecondaryAttack", "Jump", ...)
};

extern uint32_t      UserEvents_QSecondaryAttack_local_static_guard;  // guard bits of the static below
extern BSFixedString UserEvents_QSecondaryAttack_SecondaryAttackStr;  // the static "SecondaryAttack"
int  atexit_atonexit(void (*a_func)());  // atexit
void atexit_UserEvents_QSecondaryAttack_SecondaryAttackStr();                  // releases the static at exit

struct InputEnableManager {
    bool BSInputEnableManager_UserEventEnabled(uint32_t a_controls);  // whether these controls are enabled (reasoned)
};

extern InputEnableManager* BSTSingletonSDMBase_pinstanceS_BSInputEnableManager;
const BSFixedString& UserEvents_QPrimaryAttack();  // another user event name (a static, like the one below)

// Handles the attack and block controls.  src: RTTI
class AttackBlockHandler {
public:
    virtual bool ShouldHandleEvent(const InputEvent* a_event);
};

bool AttackBlockHandler::ShouldHandleEvent(const InputEvent* apEvent)
{
    if (BSTSingletonSDMBase_pinstanceS_BSInputEnableManager->BSInputEnableManager_UserEventEnabled(0x40)) {
        if (!(UserEvents_QSecondaryAttack_local_static_guard & 1)) {
            UserEvents_QSecondaryAttack_local_static_guard |= 1;
            UserEvents_QSecondaryAttack_SecondaryAttackStr.BSFixedString::BSFixedString("SecondaryAttack");
            atexit_atonexit(atexit_UserEvents_QSecondaryAttack_SecondaryAttackStr);
        }
        if (apEvent->QUserEvent() == UserEvents_QSecondaryAttack_SecondaryAttackStr || apEvent->QUserEvent() == UserEvents_QPrimaryAttack()) {
            return true;
        }
    }
    return false;
}
}   // namespace ns_AttackBlockHandler_ShouldHandleEvent

// @f4 0x140f4c720  game/ai/movement/PlayerControls.cpp:2123
namespace ns_AutoMoveHandler_ShouldHandleEvent {
struct AutoMoveHandler;
extern "C" void BSFixedString_ctor_char(void* self, const char* str);
extern "C" void atexit_atonexit(void* self);

extern "C" uint32_t UserEvents_QAutoMove_local_static_guard;
extern "C" uint64_t UserEvents_QAutoMove_AutoMoveStr;
extern "C" uint8_t atexit_UserEvents_QAutoMove_AutoMoveStr;
extern "C" const char str_AutoMove[];

struct InputEvent {
    virtual void unk00();
    virtual void HasIDCode();
    virtual uint64_t* QUserEvent();
};

extern "C" bool AutoMoveHandler_ShouldHandleEvent(AutoMoveHandler* param_rcx, InputEvent* apEvent)
{
    if ((UserEvents_QAutoMove_local_static_guard & 1) == 0) {
        UserEvents_QAutoMove_local_static_guard |= 1;
        BSFixedString_ctor_char(&UserEvents_QAutoMove_AutoMoveStr, str_AutoMove);
        atexit_atonexit(&atexit_UserEvents_QAutoMove_AutoMoveStr);
    }
    uint64_t* result = apEvent->QUserEvent();
    return *result == UserEvents_QAutoMove_AutoMoveStr;
}
}   // namespace ns_AutoMoveHandler_ShouldHandleEvent

// @f4 0x140f4c780  game/ai/movement/PlayerControls.cpp:1778
namespace ns_GrabRotationHandler_ShouldHandleEvent {
// GrabRotationHandler::ShouldHandleEvent: while the player is holding something (the handle at +0xCE8 of the player,
// pPlayer_2, is set), whether an input event is "SecondaryAttack" or one of the two events UserEvents_QPrimaryAttack and
// UserEvents_QSprint name.
// src: modding community (CommonLibF4: BSInputEventUser::ShouldHandleEvent is vtable slot 1; InputEvent::QUserEvent is
// slot 2); the string in the executable
//
// The game keeps the event name in a function-local static (`static const BSFixedString name("SecondaryAttack");`). It is written
// out here as the compiler builds it (a guard bit, the constructor, its release queued with atexit), because the
// checker can only bind the release routine by its address.

// A pooled, reference-counted string; equal strings share one pointer.  src: modding community
class BSFixedString {
public:
    BSFixedString(const char* a_string);

    bool operator==(const BSFixedString& a_other) const { return data == a_other.data; }

    const char* data;  // 00
};

// An input event: a button, a stick, a mouse move.  src: RTTI; slot order from CommonLibF4
class InputEvent {
public:
    virtual ~InputEvent();
    virtual bool                 HasIDCode() const;
    virtual const BSFixedString& QUserEvent() const;  // 10: the user event name ("SecondaryAttack", "Jump", ...)
};

extern uint32_t      UserEvents_QSecondaryAttack_local_static_guard;  // guard bits of the static below
extern BSFixedString UserEvents_QSecondaryAttack_SecondaryAttackStr;  // the static "SecondaryAttack"
int  atexit_atonexit(void (*a_func)());  // atexit
void atexit_UserEvents_QSecondaryAttack_SecondaryAttackStr();                  // releases the static at exit

// The player; only the handle of the object being grabbed is used here.  src: RTTI (PlayerCharacter)
struct LocalPlayerCharacter {
    uint64_t unk000;  // 000
    uint64_t unk008;  // 008
    uint64_t unk010;  // 010
    uint64_t unk018;  // 018
    uint64_t unk020;  // 020
    uint64_t unk028;  // 028
    uint64_t unk030;  // 030
    uint64_t unk038;  // 038
    uint64_t unk040;  // 040
    uint64_t unk048;  // 048
    uint64_t unk050;  // 050
    uint64_t unk058;  // 058
    uint64_t unk060;  // 060
    uint64_t unk068;  // 068
    uint64_t unk070;  // 070
    uint64_t unk078;  // 078
    uint64_t unk080;  // 080
    uint64_t unk088;  // 088
    uint64_t unk090;  // 090
    uint64_t unk098;  // 098
    uint64_t unk0A0;  // 0A0
    uint64_t unk0A8;  // 0A8
    uint64_t unk0B0;  // 0B0
    uint64_t unk0B8;  // 0B8
    uint64_t unk0C0;  // 0C0
    uint64_t unk0C8;  // 0C8
    uint64_t unk0D0;  // 0D0
    uint64_t unk0D8;  // 0D8
    uint64_t unk0E0;  // 0E0
    uint64_t unk0E8;  // 0E8
    uint64_t unk0F0;  // 0F0
    uint64_t unk0F8;  // 0F8
    uint64_t unk100;  // 100
    uint64_t unk108;  // 108
    uint64_t unk110;  // 110
    uint64_t unk118;  // 118
    uint64_t unk120;  // 120
    uint64_t unk128;  // 128
    uint64_t unk130;  // 130
    uint64_t unk138;  // 138
    uint64_t unk140;  // 140
    uint64_t unk148;  // 148
    uint64_t unk150;  // 150
    uint64_t unk158;  // 158
    uint64_t unk160;  // 160
    uint64_t unk168;  // 168
    uint64_t unk170;  // 170
    uint64_t unk178;  // 178
    uint64_t unk180;  // 180
    uint64_t unk188;  // 188
    uint64_t unk190;  // 190
    uint64_t unk198;  // 198
    uint64_t unk1A0;  // 1A0
    uint64_t unk1A8;  // 1A8
    uint64_t unk1B0;  // 1B0
    uint64_t unk1B8;  // 1B8
    uint64_t unk1C0;  // 1C0
    uint64_t unk1C8;  // 1C8
    uint64_t unk1D0;  // 1D0
    uint64_t unk1D8;  // 1D8
    uint64_t unk1E0;  // 1E0
    uint64_t unk1E8;  // 1E8
    uint64_t unk1F0;  // 1F0
    uint64_t unk1F8;  // 1F8
    uint64_t unk200;  // 200
    uint64_t unk208;  // 208
    uint64_t unk210;  // 210
    uint64_t unk218;  // 218
    uint64_t unk220;  // 220
    uint64_t unk228;  // 228
    uint64_t unk230;  // 230
    uint64_t unk238;  // 238
    uint64_t unk240;  // 240
    uint64_t unk248;  // 248
    uint64_t unk250;  // 250
    uint64_t unk258;  // 258
    uint64_t unk260;  // 260
    uint64_t unk268;  // 268
    uint64_t unk270;  // 270
    uint64_t unk278;  // 278
    uint64_t unk280;  // 280
    uint64_t unk288;  // 288
    uint64_t unk290;  // 290
    uint64_t unk298;  // 298
    uint64_t unk2A0;  // 2A0
    uint64_t unk2A8;  // 2A8
    uint64_t unk2B0;  // 2B0
    uint64_t unk2B8;  // 2B8
    uint64_t unk2C0;  // 2C0
    uint64_t unk2C8;  // 2C8
    uint64_t unk2D0;  // 2D0
    uint64_t unk2D8;  // 2D8
    uint64_t unk2E0;  // 2E0
    uint64_t unk2E8;  // 2E8
    uint64_t unk2F0;  // 2F0
    uint64_t unk2F8;  // 2F8
    uint64_t unk300;  // 300
    uint64_t unk308;  // 308
    uint64_t unk310;  // 310
    uint64_t unk318;  // 318
    uint64_t unk320;  // 320
    uint64_t unk328;  // 328
    uint64_t unk330;  // 330
    uint64_t unk338;  // 338
    uint64_t unk340;  // 340
    uint64_t unk348;  // 348
    uint64_t unk350;  // 350
    uint64_t unk358;  // 358
    uint64_t unk360;  // 360
    uint64_t unk368;  // 368
    uint64_t unk370;  // 370
    uint64_t unk378;  // 378
    uint64_t unk380;  // 380
    uint64_t unk388;  // 388
    uint64_t unk390;  // 390
    uint64_t unk398;  // 398
    uint64_t unk3A0;  // 3A0
    uint64_t unk3A8;  // 3A8
    uint64_t unk3B0;  // 3B0
    uint64_t unk3B8;  // 3B8
    uint64_t unk3C0;  // 3C0
    uint64_t unk3C8;  // 3C8
    uint64_t unk3D0;  // 3D0
    uint64_t unk3D8;  // 3D8
    uint64_t unk3E0;  // 3E0
    uint64_t unk3E8;  // 3E8
    uint64_t unk3F0;  // 3F0
    uint64_t unk3F8;  // 3F8
    uint64_t unk400;  // 400
    uint64_t unk408;  // 408
    uint64_t unk410;  // 410
    uint64_t unk418;  // 418
    uint64_t unk420;  // 420
    uint64_t unk428;  // 428
    uint64_t unk430;  // 430
    uint64_t unk438;  // 438
    uint64_t unk440;  // 440
    uint64_t unk448;  // 448
    uint64_t unk450;  // 450
    uint64_t unk458;  // 458
    uint64_t unk460;  // 460
    uint64_t unk468;  // 468
    uint64_t unk470;  // 470
    uint64_t unk478;  // 478
    uint64_t unk480;  // 480
    uint64_t unk488;  // 488
    uint64_t unk490;  // 490
    uint64_t unk498;  // 498
    uint64_t unk4A0;  // 4A0
    uint64_t unk4A8;  // 4A8
    uint64_t unk4B0;  // 4B0
    uint64_t unk4B8;  // 4B8
    uint64_t unk4C0;  // 4C0
    uint64_t unk4C8;  // 4C8
    uint64_t unk4D0;  // 4D0
    uint64_t unk4D8;  // 4D8
    uint64_t unk4E0;  // 4E0
    uint64_t unk4E8;  // 4E8
    uint64_t unk4F0;  // 4F0
    uint64_t unk4F8;  // 4F8
    uint64_t unk500;  // 500
    uint64_t unk508;  // 508
    uint64_t unk510;  // 510
    uint64_t unk518;  // 518
    uint64_t unk520;  // 520
    uint64_t unk528;  // 528
    uint64_t unk530;  // 530
    uint64_t unk538;  // 538
    uint64_t unk540;  // 540
    uint64_t unk548;  // 548
    uint64_t unk550;  // 550
    uint64_t unk558;  // 558
    uint64_t unk560;  // 560
    uint64_t unk568;  // 568
    uint64_t unk570;  // 570
    uint64_t unk578;  // 578
    uint64_t unk580;  // 580
    uint64_t unk588;  // 588
    uint64_t unk590;  // 590
    uint64_t unk598;  // 598
    uint64_t unk5A0;  // 5A0
    uint64_t unk5A8;  // 5A8
    uint64_t unk5B0;  // 5B0
    uint64_t unk5B8;  // 5B8
    uint64_t unk5C0;  // 5C0
    uint64_t unk5C8;  // 5C8
    uint64_t unk5D0;  // 5D0
    uint64_t unk5D8;  // 5D8
    uint64_t unk5E0;  // 5E0
    uint64_t unk5E8;  // 5E8
    uint64_t unk5F0;  // 5F0
    uint64_t unk5F8;  // 5F8
    uint64_t unk600;  // 600
    uint64_t unk608;  // 608
    uint64_t unk610;  // 610
    uint64_t unk618;  // 618
    uint64_t unk620;  // 620
    uint64_t unk628;  // 628
    uint64_t unk630;  // 630
    uint64_t unk638;  // 638
    uint64_t unk640;  // 640
    uint64_t unk648;  // 648
    uint64_t unk650;  // 650
    uint64_t unk658;  // 658
    uint64_t unk660;  // 660
    uint64_t unk668;  // 668
    uint64_t unk670;  // 670
    uint64_t unk678;  // 678
    uint64_t unk680;  // 680
    uint64_t unk688;  // 688
    uint64_t unk690;  // 690
    uint64_t unk698;  // 698
    uint64_t unk6A0;  // 6A0
    uint64_t unk6A8;  // 6A8
    uint64_t unk6B0;  // 6B0
    uint64_t unk6B8;  // 6B8
    uint64_t unk6C0;  // 6C0
    uint64_t unk6C8;  // 6C8
    uint64_t unk6D0;  // 6D0
    uint64_t unk6D8;  // 6D8
    uint64_t unk6E0;  // 6E0
    uint64_t unk6E8;  // 6E8
    uint64_t unk6F0;  // 6F0
    uint64_t unk6F8;  // 6F8
    uint64_t unk700;  // 700
    uint64_t unk708;  // 708
    uint64_t unk710;  // 710
    uint64_t unk718;  // 718
    uint64_t unk720;  // 720
    uint64_t unk728;  // 728
    uint64_t unk730;  // 730
    uint64_t unk738;  // 738
    uint64_t unk740;  // 740
    uint64_t unk748;  // 748
    uint64_t unk750;  // 750
    uint64_t unk758;  // 758
    uint64_t unk760;  // 760
    uint64_t unk768;  // 768
    uint64_t unk770;  // 770
    uint64_t unk778;  // 778
    uint64_t unk780;  // 780
    uint64_t unk788;  // 788
    uint64_t unk790;  // 790
    uint64_t unk798;  // 798
    uint64_t unk7A0;  // 7A0
    uint64_t unk7A8;  // 7A8
    uint64_t unk7B0;  // 7B0
    uint64_t unk7B8;  // 7B8
    uint64_t unk7C0;  // 7C0
    uint64_t unk7C8;  // 7C8
    uint64_t unk7D0;  // 7D0
    uint64_t unk7D8;  // 7D8
    uint64_t unk7E0;  // 7E0
    uint64_t unk7E8;  // 7E8
    uint64_t unk7F0;  // 7F0
    uint64_t unk7F8;  // 7F8
    uint64_t unk800;  // 800
    uint64_t unk808;  // 808
    uint64_t unk810;  // 810
    uint64_t unk818;  // 818
    uint64_t unk820;  // 820
    uint64_t unk828;  // 828
    uint64_t unk830;  // 830
    uint64_t unk838;  // 838
    uint64_t unk840;  // 840
    uint64_t unk848;  // 848
    uint64_t unk850;  // 850
    uint64_t unk858;  // 858
    uint64_t unk860;  // 860
    uint64_t unk868;  // 868
    uint64_t unk870;  // 870
    uint64_t unk878;  // 878
    uint64_t unk880;  // 880
    uint64_t unk888;  // 888
    uint64_t unk890;  // 890
    uint64_t unk898;  // 898
    uint64_t unk8A0;  // 8A0
    uint64_t unk8A8;  // 8A8
    uint64_t unk8B0;  // 8B0
    uint64_t unk8B8;  // 8B8
    uint64_t unk8C0;  // 8C0
    uint64_t unk8C8;  // 8C8
    uint64_t unk8D0;  // 8D0
    uint64_t unk8D8;  // 8D8
    uint64_t unk8E0;  // 8E0
    uint64_t unk8E8;  // 8E8
    uint64_t unk8F0;  // 8F0
    uint64_t unk8F8;  // 8F8
    uint64_t unk900;  // 900
    uint64_t unk908;  // 908
    uint64_t unk910;  // 910
    uint64_t unk918;  // 918
    uint64_t unk920;  // 920
    uint64_t unk928;  // 928
    uint64_t unk930;  // 930
    uint64_t unk938;  // 938
    uint64_t unk940;  // 940
    uint64_t unk948;  // 948
    uint64_t unk950;  // 950
    uint64_t unk958;  // 958
    uint64_t unk960;  // 960
    uint64_t unk968;  // 968
    uint64_t unk970;  // 970
    uint64_t unk978;  // 978
    uint64_t unk980;  // 980
    uint64_t unk988;  // 988
    uint64_t unk990;  // 990
    uint64_t unk998;  // 998
    uint64_t unk9A0;  // 9A0
    uint64_t unk9A8;  // 9A8
    uint64_t unk9B0;  // 9B0
    uint64_t unk9B8;  // 9B8
    uint64_t unk9C0;  // 9C0
    uint64_t unk9C8;  // 9C8
    uint64_t unk9D0;  // 9D0
    uint64_t unk9D8;  // 9D8
    uint64_t unk9E0;  // 9E0
    uint64_t unk9E8;  // 9E8
    uint64_t unk9F0;  // 9F0
    uint64_t unk9F8;  // 9F8
    uint64_t unkA00;  // A00
    uint64_t unkA08;  // A08
    uint64_t unkA10;  // A10
    uint64_t unkA18;  // A18
    uint64_t unkA20;  // A20
    uint64_t unkA28;  // A28
    uint64_t unkA30;  // A30
    uint64_t unkA38;  // A38
    uint64_t unkA40;  // A40
    uint64_t unkA48;  // A48
    uint64_t unkA50;  // A50
    uint64_t unkA58;  // A58
    uint64_t unkA60;  // A60
    uint64_t unkA68;  // A68
    uint64_t unkA70;  // A70
    uint64_t unkA78;  // A78
    uint64_t unkA80;  // A80
    uint64_t unkA88;  // A88
    uint64_t unkA90;  // A90
    uint64_t unkA98;  // A98
    uint64_t unkAA0;  // AA0
    uint64_t unkAA8;  // AA8
    uint64_t unkAB0;  // AB0
    uint64_t unkAB8;  // AB8
    uint64_t unkAC0;  // AC0
    uint64_t unkAC8;  // AC8
    uint64_t unkAD0;  // AD0
    uint64_t unkAD8;  // AD8
    uint64_t unkAE0;  // AE0
    uint64_t unkAE8;  // AE8
    uint64_t unkAF0;  // AF0
    uint64_t unkAF8;  // AF8
    uint64_t unkB00;  // B00
    uint64_t unkB08;  // B08
    uint64_t unkB10;  // B10
    uint64_t unkB18;  // B18
    uint64_t unkB20;  // B20
    uint64_t unkB28;  // B28
    uint64_t unkB30;  // B30
    uint64_t unkB38;  // B38
    uint64_t unkB40;  // B40
    uint64_t unkB48;  // B48
    uint64_t unkB50;  // B50
    uint64_t unkB58;  // B58
    uint64_t unkB60;  // B60
    uint64_t unkB68;  // B68
    uint64_t unkB70;  // B70
    uint64_t unkB78;  // B78
    uint64_t unkB80;  // B80
    uint64_t unkB88;  // B88
    uint64_t unkB90;  // B90
    uint64_t unkB98;  // B98
    uint64_t unkBA0;  // BA0
    uint64_t unkBA8;  // BA8
    uint64_t unkBB0;  // BB0
    uint64_t unkBB8;  // BB8
    uint64_t unkBC0;  // BC0
    uint64_t unkBC8;  // BC8
    uint64_t unkBD0;  // BD0
    uint64_t unkBD8;  // BD8
    uint64_t unkBE0;  // BE0
    uint64_t unkBE8;  // BE8
    uint64_t unkBF0;  // BF0
    uint64_t unkBF8;  // BF8
    uint64_t unkC00;  // C00
    uint64_t unkC08;  // C08
    uint64_t unkC10;  // C10
    uint64_t unkC18;  // C18
    uint64_t unkC20;  // C20
    uint64_t unkC28;  // C28
    uint64_t unkC30;  // C30
    uint64_t unkC38;  // C38
    uint64_t unkC40;  // C40
    uint64_t unkC48;  // C48
    uint64_t unkC50;  // C50
    uint64_t unkC58;  // C58
    uint64_t unkC60;  // C60
    uint64_t unkC68;  // C68
    uint64_t unkC70;  // C70
    uint64_t unkC78;  // C78
    uint64_t unkC80;  // C80
    uint64_t unkC88;  // C88
    uint64_t unkC90;  // C90
    uint64_t unkC98;  // C98
    uint64_t unkCA0;  // CA0
    uint64_t unkCA8;  // CA8
    uint64_t unkCB0;  // CB0
    uint64_t unkCB8;  // CB8
    uint64_t unkCC0;  // CC0
    uint64_t unkCC8;  // CC8
    uint64_t unkCD0;  // CD0
    uint64_t unkCD8;  // CD8
    uint64_t unkCE0;  // CE0
    uint32_t grabbedHandle;  // CE8 (reasoned)
};

extern LocalPlayerCharacter* pPlayer_2;  // the player
const BSFixedString& UserEvents_QPrimaryAttack();  // the "PrimaryAttack" user event name
const BSFixedString& UserEvents_QSprint();  // another user event name

// Handles turning a grabbed object.  src: RTTI
class GrabRotationHandler {
public:
    virtual bool ShouldHandleEvent(const InputEvent* a_event);
};

bool GrabRotationHandler::ShouldHandleEvent(const InputEvent* apEvent)
{
    if (pPlayer_2->grabbedHandle) {
        if (!(UserEvents_QSecondaryAttack_local_static_guard & 1)) {
            UserEvents_QSecondaryAttack_local_static_guard |= 1;
            UserEvents_QSecondaryAttack_SecondaryAttackStr.BSFixedString::BSFixedString("SecondaryAttack");
            atexit_atonexit(atexit_UserEvents_QSecondaryAttack_SecondaryAttackStr);
        }
        if (apEvent->QUserEvent() == UserEvents_QSecondaryAttack_SecondaryAttackStr || apEvent->QUserEvent() == UserEvents_QPrimaryAttack() ||
            apEvent->QUserEvent() == UserEvents_QSprint()) {
            return true;
        }
    }
    return false;
}
}   // namespace ns_GrabRotationHandler_ShouldHandleEvent

// @f4 0x140f4c840  game/ai/movement/PlayerControls.cpp:2182
namespace ns_JumpHandler_ShouldHandleEvent {
// JumpHandler::ShouldHandleEvent: whether an input event is the "Jump" user event.
// src: modding community (CommonLibF4: BSInputEventUser::ShouldHandleEvent is vtable slot 1; InputEvent::QUserEvent is
// slot 2); the string in the executable
//
// The game keeps the event name in a function-local static (`static const BSFixedString look("Jump");`). It is written
// out here as the compiler builds it (a guard bit, the constructor, its release queued with atexit), because the
// checker can only bind the release routine by its address.

// A pooled, reference-counted string; equal strings share one pointer.  src: modding community
class BSFixedString {
public:
    BSFixedString(const char* a_string);

    bool operator==(const BSFixedString& a_other) const { return data == a_other.data; }

    const char* data;  // 00
};

// An input event: a button, a stick, a mouse move.  src: RTTI; slot order from CommonLibF4
class InputEvent {
public:
    virtual ~InputEvent();
    virtual bool                 HasIDCode() const;
    virtual const BSFixedString& QUserEvent() const;  // 10: the user event name ("Jump", "Jump", ...)
};

extern uint32_t      UserEvents_QJump_local_static_guard;  // guard bits of the static below
extern BSFixedString UserEvents_QJump_JumpStr;  // the static "Jump"
int  atexit_atonexit(void (*a_func)());  // atexit
void atexit_UserEvents_QJump_JumpStr();                  // releases the static at exit

// Handles one kind of player input.  src: RTTI
class JumpHandler {
public:
    virtual bool ShouldHandleEvent(const InputEvent* a_event);
};

bool JumpHandler::ShouldHandleEvent(const InputEvent* apEvent)
{
    if (!(UserEvents_QJump_local_static_guard & 1)) {
        UserEvents_QJump_local_static_guard |= 1;
        UserEvents_QJump_JumpStr.BSFixedString::BSFixedString("Jump");
        atexit_atonexit(atexit_UserEvents_QJump_JumpStr);
    }
    return apEvent->QUserEvent() == UserEvents_QJump_JumpStr;
}
}   // namespace ns_JumpHandler_ShouldHandleEvent

// @f4 0x140f4c8a0  game/ai/movement/PlayerControls.cpp:935
namespace ns_LookHandler_ShouldHandleEvent {
// LookHandler::ShouldHandleEvent: whether an input event is the "Look" user event.
// src: modding community (CommonLibF4: BSInputEventUser::ShouldHandleEvent is vtable slot 1; InputEvent::QUserEvent is
// slot 2); the string in the executable
//
// The game keeps the event name in a function-local static (`static const BSFixedString name("Look");`). It is written
// out here as the compiler builds it (a guard bit, the constructor, its release queued with atexit), because the
// checker can only bind the release routine by its address.

// A pooled, reference-counted string; equal strings share one pointer.  src: modding community
class BSFixedString {
public:
    BSFixedString(const char* a_string);

    bool operator==(const BSFixedString& a_other) const { return data == a_other.data; }

    const char* data;  // 00
};

// An input event: a button, a stick, a mouse move.  src: RTTI; slot order from CommonLibF4
class InputEvent {
public:
    virtual ~InputEvent();
    virtual bool                 HasIDCode() const;
    virtual const BSFixedString& QUserEvent() const;  // 10: the user event name ("Look", "Jump", ...)
};

extern uint32_t      UserEvents_QLook_local_static_guard;  // guard bits of the static below
extern BSFixedString UserEvents_QLook_LookStr;  // the static "Look"
int  atexit_atonexit(void (*a_func)());  // atexit
void atexit_UserEvents_QLook_LookStr();                  // releases the static at exit

// Handles one kind of player input.  src: RTTI
class LookHandler {
public:
    virtual bool ShouldHandleEvent(const InputEvent* a_event);
};

bool LookHandler::ShouldHandleEvent(const InputEvent* apEvent)
{
    if (!(UserEvents_QLook_local_static_guard & 1)) {
        UserEvents_QLook_local_static_guard |= 1;
        UserEvents_QLook_LookStr.BSFixedString::BSFixedString("Look");
        atexit_atonexit(atexit_UserEvents_QLook_LookStr);
    }
    return apEvent->QUserEvent() == UserEvents_QLook_LookStr;
}
}   // namespace ns_LookHandler_ShouldHandleEvent

// @f4 0x140f4c900  game/ai/movement/PlayerControls.cpp:2318
namespace ns_MeleeThrowHandler_ShouldHandleEvent {
// MeleeThrowHandler::ShouldHandleEvent: whether an input event is the "Melee" user event.
// src: modding community (CommonLibF4: BSInputEventUser::ShouldHandleEvent is vtable slot 1; InputEvent::QUserEvent is
// slot 2); the string in the executable
//
// The game keeps the event name in a function-local static (`static const BSFixedString look("Melee");`). It is written
// out here as the compiler builds it (a guard bit, the constructor, its release queued with atexit), because the
// checker can only bind the release routine by its address.

// A pooled, reference-counted string; equal strings share one pointer.  src: modding community
class BSFixedString {
public:
    BSFixedString(const char* a_string);

    bool operator==(const BSFixedString& a_other) const { return data == a_other.data; }

    const char* data;  // 00
};

// An input event: a button, a stick, a mouse move.  src: RTTI; slot order from CommonLibF4
class InputEvent {
public:
    virtual ~InputEvent();
    virtual bool                 HasIDCode() const;
    virtual const BSFixedString& QUserEvent() const;  // 10: the user event name ("Melee", "Jump", ...)
};

extern uint32_t      UserEvents_QMelee_local_static_guard;  // guard bits of the static below
extern BSFixedString UserEvents_QMelee_MeleeStr;  // the static "Melee"
int  atexit_atonexit(void (*a_func)());  // atexit
void atexit_UserEvents_QMelee_MeleeStr();                  // releases the static at exit

// Handles one kind of player input.  src: RTTI
class MeleeThrowHandler {
public:
    virtual bool ShouldHandleEvent(const InputEvent* a_event);
};

bool MeleeThrowHandler::ShouldHandleEvent(const InputEvent* apEvent)
{
    if (!(UserEvents_QMelee_local_static_guard & 1)) {
        UserEvents_QMelee_local_static_guard |= 1;
        UserEvents_QMelee_MeleeStr.BSFixedString::BSFixedString("Melee");
        atexit_atonexit(atexit_UserEvents_QMelee_MeleeStr);
    }
    return apEvent->QUserEvent() == UserEvents_QMelee_MeleeStr;
}
}   // namespace ns_MeleeThrowHandler_ShouldHandleEvent

// @f4 0x140f4c960  game/ai/movement/PlayerControls.cpp:887
namespace ns_MovementHandler_ShouldHandleEvent {
struct MovementHandler;
struct InputEvent;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct InputEvent
{
    virtual void vf0();
    virtual void HasIDCode();
    virtual Object2* QUserEvent();
};

struct Object2
{
    void* m0; // +0x0
};

struct Object3
{
    void* m0; // +0x0
};

struct Object4
{
    void* m0; // +0x0
};

struct Object5
{
    void* m0; // +0x0
};

extern int UserEvents_QBack_local_static_guard;
extern int UserEvents_QForward_local_static_guard;
extern void* UserEvents_QBack_BackStr;
extern void* UserEvents_QForward_ForwardStr;
Object5* UserEvents_QMove(void*);
Object3* UserEvents_QStrafeLeft(void*);
Object4* UserEvents_QStrafeRight(void*);
void* BSFixedString_ctor_char(void*, const char*);
void* atexit_atonexit(void (*)());
void atexit_UserEvents_QBack_BackStr();
void atexit_UserEvents_QForward_ForwardStr();

bool MovementHandler_ShouldHandleEvent(MovementHandler* apArg1, InputEvent* apEvent)
{
    if ((UserEvents_QForward_local_static_guard & 1) == 0)
    {
        UserEvents_QForward_local_static_guard = UserEvents_QForward_local_static_guard | 1;
        BSFixedString_ctor_char(&UserEvents_QForward_ForwardStr, "Forward");
        atexit_atonexit(atexit_UserEvents_QForward_ForwardStr);
    }
    Object2* result3 = apEvent->QUserEvent();
    if (result3->m0 != UserEvents_QForward_ForwardStr)
    {
        if ((UserEvents_QBack_local_static_guard & 1) == 0)
        {
            UserEvents_QBack_local_static_guard = UserEvents_QBack_local_static_guard | 1;
            BSFixedString_ctor_char(&UserEvents_QBack_BackStr, "Back");
            atexit_atonexit(atexit_UserEvents_QBack_BackStr);
        }
        Object2* result6 = apEvent->QUserEvent();
        if (result6->m0 != UserEvents_QBack_BackStr)
        {
            Object3* result7 = UserEvents_QStrafeLeft(UserEvents_QBack_BackStr);
            Object2* result8 = apEvent->QUserEvent();
            Object5* value14 = (Object5*)result7;
            if (result8->m0 != result7->m0)
            {
                Object4* result9 = UserEvents_QStrafeRight(result7->m0);
                Object2* result10 = apEvent->QUserEvent();
                Object5* value13 = (Object5*)result9;
                if (result10->m0 != result9->m0)
                {
                    Object5* result11 = UserEvents_QMove(result9->m0);
                    Object2* result12 = apEvent->QUserEvent();
                    if (result12->m0 != result11->m0)
                    {
                        return false;
                    }
                    value13 = result11;
                }
                value14 = value13;
            }
        }
    }
    return true;
}
}   // namespace ns_MovementHandler_ShouldHandleEvent

// @f4 0x140f4ca70  game/ai/movement/PlayerControls.cpp:1810
namespace ns_ReadyWeaponHandler_ShouldHandleEvent {
// ReadyWeaponHandler::ShouldHandleEvent: whether an input event is the "ReadyWeapon" user event.
// src: modding community (CommonLibF4: BSInputEventUser::ShouldHandleEvent is vtable slot 1; InputEvent::QUserEvent is
// slot 2); the string in the executable
//
// The game keeps the event name in a function-local static (`static const BSFixedString look("ReadyWeapon");`). It is written
// out here as the compiler builds it (a guard bit, the constructor, its release queued with atexit), because the
// checker can only bind the release routine by its address.

// A pooled, reference-counted string; equal strings share one pointer.  src: modding community
class BSFixedString {
public:
    BSFixedString(const char* a_string);

    bool operator==(const BSFixedString& a_other) const { return data == a_other.data; }

    const char* data;  // 00
};

// An input event: a button, a stick, a mouse move.  src: RTTI; slot order from CommonLibF4
class InputEvent {
public:
    virtual ~InputEvent();
    virtual bool                 HasIDCode() const;
    virtual const BSFixedString& QUserEvent() const;  // 10: the user event name ("ReadyWeapon", "Jump", ...)
};

extern uint32_t      UserEvents_QReadyWeapon_local_static_guard;  // guard bits of the static below
extern BSFixedString UserEvents_QReadyWeapon_ReadyWeaponStr;  // the static "ReadyWeapon"
int  atexit_atonexit(void (*a_func)());  // atexit
void atexit_UserEvents_QReadyWeapon_ReadyWeaponStr();                  // releases the static at exit

// Handles one kind of player input.  src: RTTI
class ReadyWeaponHandler {
public:
    virtual bool ShouldHandleEvent(const InputEvent* a_event);
};

bool ReadyWeaponHandler::ShouldHandleEvent(const InputEvent* apEvent)
{
    if (!(UserEvents_QReadyWeapon_local_static_guard & 1)) {
        UserEvents_QReadyWeapon_local_static_guard |= 1;
        UserEvents_QReadyWeapon_ReadyWeaponStr.BSFixedString::BSFixedString("ReadyWeapon");
        atexit_atonexit(atexit_UserEvents_QReadyWeapon_ReadyWeaponStr);
    }
    return apEvent->QUserEvent() == UserEvents_QReadyWeapon_ReadyWeaponStr;
}
}   // namespace ns_ReadyWeaponHandler_ShouldHandleEvent

// @f4 0x140f4cad0  game/ai/movement/PlayerControls.cpp:2159
namespace ns_RunHandler_ShouldHandleEvent {
// RunHandler::ShouldHandleEvent: whether an input event is the "Run" user event.
// src: modding community (CommonLibF4: BSInputEventUser::ShouldHandleEvent is vtable slot 1; InputEvent::QUserEvent is
// slot 2); the string in the executable
//
// The game keeps the event name in a function-local static (`static const BSFixedString name("Run");`). It is written
// out here as the compiler builds it (a guard bit, the constructor, its release queued with atexit), because the
// checker can only bind the release routine by its address.

// A pooled, reference-counted string; equal strings share one pointer.  src: modding community
class BSFixedString {
public:
    BSFixedString(const char* a_string);

    bool operator==(const BSFixedString& a_other) const { return data == a_other.data; }

    const char* data;  // 00
};

// An input event: a button, a stick, a mouse move.  src: RTTI; slot order from CommonLibF4
class InputEvent {
public:
    virtual ~InputEvent();
    virtual bool                 HasIDCode() const;
    virtual const BSFixedString& QUserEvent() const;  // 10: the user event name ("Run", "Jump", ...)
};

extern uint32_t      UserEvents_QRun_local_static_guard;  // guard bits of the static below
extern BSFixedString UserEvents_QRun_RunStr;  // the static "Run"
int  atexit_atonexit(void (*a_func)());  // atexit
void atexit_UserEvents_QRun_RunStr();                  // releases the static at exit

// Handles one kind of player input.  src: RTTI
class RunHandler {
public:
    virtual bool ShouldHandleEvent(const InputEvent* a_event);
};

bool RunHandler::ShouldHandleEvent(const InputEvent* apEvent)
{
    if (!(UserEvents_QRun_local_static_guard & 1)) {
        UserEvents_QRun_local_static_guard |= 1;
        UserEvents_QRun_RunStr.BSFixedString::BSFixedString("Run");
        atexit_atonexit(atexit_UserEvents_QRun_RunStr);
    }
    return apEvent->QUserEvent() == UserEvents_QRun_RunStr;
}
}   // namespace ns_RunHandler_ShouldHandleEvent

// @f4 0x140f4cb30  game/ai/movement/PlayerControls.cpp:2213
namespace ns_SneakHandler_ShouldHandleEvent {
struct SneakHandler;
extern const char str_Sneak[];        // "Sneak"
extern unsigned __int64 UserEvents_QSneak_SneakStr;    // the SneakStr handle
extern unsigned UserEvents_QSneak_local_static_guard;            // its one-time-initialization guard
extern unsigned __int64 BSTSingletonSDMBase_pinstanceS_PlayerCamera;    // PlayerCamera singleton storage

void BSFixedString_ctor_char(__int64, __int64);     // BSFixedString::BSFixedString(const char*)  // src: PDB 1.10.155
void atexit_atonexit(__int64);              // register an atexit callback
void atexit_UserEvents_QSneak_SneakStr();                     // dynamic atexit destructor for SneakStr  // src: PDB 1.10.155
bool PlayerCamera_QCameraEquals(unsigned __int64, int);// PlayerCamera::QCameraEquals  // src: PDB 1.10.155

// An eight-byte string handle holding one const char*. // src: CommonLibF4
struct BSFixedString
{
	const char* pData;
};

// The first three virtual slots of the input-event interface. // src: PDB 1.10.155
struct InputEvent
{
	virtual void slot00() = 0;
	virtual void HasIDCode() = 0;
	virtual BSFixedString* QUserEvent() = 0;  // +0x10
};

// SneakHandler::ShouldHandleEvent  // src: PDB 1.10.155
bool SneakHandler_ShouldHandleEvent(SneakHandler* self, InputEvent* apEvent)
{
	if ((UserEvents_QSneak_local_static_guard & 1) == 0)
	{
		UserEvents_QSneak_local_static_guard |= 1;
		BSFixedString_ctor_char((__int64)&UserEvents_QSneak_SneakStr, (__int64)str_Sneak);
		atexit_atonexit((__int64)&atexit_UserEvents_QSneak_SneakStr);
	}
	return apEvent->QUserEvent()->pData == (const char*)UserEvents_QSneak_SneakStr
		&& !PlayerCamera_QCameraEquals(BSTSingletonSDMBase_pinstanceS_PlayerCamera, 12);
}
}   // namespace ns_SneakHandler_ShouldHandleEvent

// @f4 0x140f4cc60  game/ai/movement/PlayerControls.cpp:2235
namespace ns_TogglePOVHandler_ShouldHandleEvent {
class InputEvent;
struct BSStringPool;

struct BSFixedString
{
  BSStringPool *pData;
};


struct TogglePOVHandler
{
  bool ShouldHandleEvent(InputEvent *apEvent);  // src: PDB 1.10.155
};

extern const char str_TogglePOV[];
extern unsigned __int64 UserEvents_QTogglePOV_TogglePOVStr;
extern unsigned int UserEvents_QTogglePOV_local_static_guard;

extern void BSFixedString_ctor_char(void *aString, const void *aSource);
extern void atexit_atonexit(void (*aFunc)());
extern void atexit_UserEvents_QTogglePOV_TogglePOVStr();

bool TogglePOVHandler::ShouldHandleEvent(InputEvent *apEvent)
{
  unsigned guard = UserEvents_QTogglePOV_local_static_guard;
  if ((guard & 1) == 0)
  {
    UserEvents_QTogglePOV_local_static_guard = guard | 1;
    BSFixedString_ctor_char((void *)&UserEvents_QTogglePOV_TogglePOVStr, str_TogglePOV);
    atexit_atonexit(atexit_UserEvents_QTogglePOV_TogglePOVStr);
  }
  void **vtable = *(void ***)apEvent;
  const BSFixedString *pUserEvent = ((const BSFixedString *(*)(InputEvent *))(vtable[2]))(apEvent);
  return pUserEvent->pData == *(BSStringPool **)&UserEvents_QTogglePOV_TogglePOVStr;
}
}   // namespace ns_TogglePOVHandler_ShouldHandleEvent

// @f4 0x140f4ccc0  game/ai/movement/PlayerControls.cpp:2141
namespace ns_ToggleRunHandler_ShouldHandleEvent {
// ToggleRunHandler::ShouldHandleEvent: whether an input event is the "ToggleAlwaysRun" user event.
// src: modding community (CommonLibF4: BSInputEventUser::ShouldHandleEvent is vtable slot 1; InputEvent::QUserEvent is
// slot 2); the string in the executable
//
// The game keeps the event name in a function-local static (`static const BSFixedString look("ToggleAlwaysRun");`). It is written
// out here as the compiler builds it (a guard bit, the constructor, its release queued with atexit), because the
// checker can only bind the release routine by its address.

// A pooled, reference-counted string; equal strings share one pointer.  src: modding community
class BSFixedString {
public:
    BSFixedString(const char* a_string);

    bool operator==(const BSFixedString& a_other) const { return data == a_other.data; }

    const char* data;  // 00
};

// An input event: a button, a stick, a mouse move.  src: RTTI; slot order from CommonLibF4
class InputEvent {
public:
    virtual ~InputEvent();
    virtual bool                 HasIDCode() const;
    virtual const BSFixedString& QUserEvent() const;  // 10: the user event name ("ToggleAlwaysRun", "Jump", ...)
};

extern uint32_t      UserEvents_QToggleAlwaysRun_local_static_guard;  // guard bits of the static below
extern BSFixedString UserEvents_QToggleAlwaysRun_ToggleAlwaysRunStr;  // the static "ToggleAlwaysRun"
int  atexit_atonexit(void (*a_func)());  // atexit
void atexit_UserEvents_QToggleAlwaysRun_ToggleAlwaysRunStr();                  // releases the static at exit

// Handles one kind of player input.  src: RTTI
class ToggleRunHandler {
public:
    virtual bool ShouldHandleEvent(const InputEvent* a_event);
};

bool ToggleRunHandler::ShouldHandleEvent(const InputEvent* apEvent)
{
    if (!(UserEvents_QToggleAlwaysRun_local_static_guard & 1)) {
        UserEvents_QToggleAlwaysRun_local_static_guard |= 1;
        UserEvents_QToggleAlwaysRun_ToggleAlwaysRunStr.BSFixedString::BSFixedString("ToggleAlwaysRun");
        atexit_atonexit(atexit_UserEvents_QToggleAlwaysRun_ToggleAlwaysRunStr);
    }
    return apEvent->QUserEvent() == UserEvents_QToggleAlwaysRun_ToggleAlwaysRunStr;
}
}   // namespace ns_ToggleRunHandler_ShouldHandleEvent

// @f4 0x140f4cd20  bscore/bstevent.h:166
namespace ns_BSTEventSource_SpellAttack_Event_UnregisterSink {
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
void BSTArray_BSTEventSink_SpellAttack_Event_BSTArrayHeapAllocator_RemoveFast(ListedObjectArray* array, uint32_t index, uint32_t count);

void BSTEventSource_SpellAttack_Event_UnregisterSink(ObjectLists* lists, ListedObject* pSink)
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
            BSTArray_BSTEventSink_SpellAttack_Event_BSTArrayHeapAllocator_RemoveFast(&active, index, 1);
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
}   // namespace ns_BSTEventSource_SpellAttack_Event_UnregisterSink

// @f4 0x140f4d090  game/ai/movement/PlayerControls.cpp:1072
struct TargetStruct
{
    uint8_t unk00[0x20];
    uint8_t unk20;
    uint8_t unk21[0x51];
};

extern "C" void AttackBlockHandler_UpdateHeldStateActive(TargetStruct* self)
{
    if (self->unk21[0x51] == 0 && self->unk21[0x52] == 0)
    {
        self->unk20 = 0;
    }
    else
    {
        self->unk20 = 1;
    }
}

// @f4 0x140f4d0b0  bspathfinding/MovementUtils.h:156
float fmodf_2(float, float);

extern float real_c0490fdb;
extern float real_40490fdb;
extern float real_40c90fdb;

struct ObservedLayout1 {
    float field0;
    float field4;
    float field8;
};

float MovementUtils_WrapEulerAngleVector(ObservedLayout1* typed1)
{
    const float value61 = typed1->field0;
    const float value151 = real_c0490fdb;
    const float value371 = real_40490fdb;
    const float value451 = real_40c90fdb;
    if (!(!(value61 > value371))) {
        const float callResult671 = fmodf_2((value61 - value151), value451);
        typed1->field0 = (callResult671 - value371);
    } else {
        if (!(value61 >= value151)) {
            const float callResult911 = fmodf_2((value61 - value151), value451);
            typed1->field0 = (callResult911 + value371);
        }
    }
    const float value1041 = typed1->field4;
    if (!(!(value1041 > value371))) {
        const float callResult1221 = fmodf_2((value1041 - value151), value451);
        typed1->field4 = (callResult1221 - value371);
    } else {
        if (!(value1041 >= value151)) {
            const float callResult1461 = fmodf_2((value1041 - value151), value451);
            typed1->field4 = (callResult1461 + value371);
        }
    }
    const float value1601 = typed1->field8;
    if (!(!(value1601 > value371))) {
        const float callResult1781 = fmodf_2((value1601 - value151), value451);
        typed1->field8 = (callResult1781 - value371);
        return (callResult1781 - value371);
    } else {
        if (!(value1601 >= value151)) {
            const float callResult2021 = fmodf_2((value1601 - value151), value451);
            typed1->field8 = (callResult2021 + value371);
            return (callResult2021 + value371);
        } else {
            return value1601;
        }
    }
}

// @f4 0x142ab0180  bsmain/bspointerhandlemanager.h:615
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_PlayerControls();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_PlayerControls() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_PlayerControls);
}

// @f4 0x142ab01b0  bsmain/bspointerhandlemanager.h:614
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_PlayerControls {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_PlayerControls()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_PlayerControls

// @f4 0x142ab01c0  bscore/bstsingleton.h:138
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

// @f4 0x142ab0210  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_PlayerControls {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_PlayerControls();

void init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_PlayerControls()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_PlayerControls);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_PlayerControls

// @f4 0x142ab0220  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_PlayerControls {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_PlayerControls();

void init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_PlayerControls()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_PlayerControls);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_PlayerControls

// @f4 0x142ab0230  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSShaderData_PlayerControls {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSShaderData_PlayerControls();

void init_BSResource_StreamerTraits_MaxKeyValue_BSShaderData_PlayerControls()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSShaderData_PlayerControls);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSShaderData_PlayerControls

// @f4 0x142ab0240  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_PlayerControls {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_PlayerControls();

void init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_PlayerControls()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_PlayerControls);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_PlayerControls

// @f4 0x142ab0250  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiNode_PlayerControls {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiNode_PlayerControls();

void init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiNode_PlayerControls()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiNode_PlayerControls);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiNode_PlayerControls

// @f4 0x142ab0260  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiTexture_PlayerControls {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiTexture_PlayerControls();

void init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiTexture_PlayerControls()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiTexture_PlayerControls);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiTexture_PlayerControls

// @f4 0x142ab0270  bsmain/BSAttachTechniques.h:86
namespace ns_init_BSAttachTechniques_AttachTechniqueM_PlayerControls {
void atexit_atonexit(void (*)());
void atexit_BSAttachTechniques_AttachTechniqueM_PlayerControls();

void init_BSAttachTechniques_AttachTechniqueM_PlayerControls()
{
    atexit_atonexit(atexit_BSAttachTechniques_AttachTechniqueM_PlayerControls);
}
}   // namespace ns_init_BSAttachTechniques_AttachTechniqueM_PlayerControls

// @f4 0x142ab0280  bscore/bscoremath.h:47
namespace ns_init_DEG_15_PlayerControls {
extern float DEG_1_PlayerControls;
extern float DEG_15_PlayerControls;

// Derives one global setting from another at startup.
void init_DEG_15_PlayerControls()
{
    DEG_15_PlayerControls = DEG_1_PlayerControls * 15.0f;
}
}   // namespace ns_init_DEG_15_PlayerControls

// @f4 0x142ab02a0  bscore/bscoremath.h:56
namespace ns_init_DEG_180_PlayerControls {
extern float DEG_1_PlayerControls;
extern float DEG_180_PlayerControls;

// Derives one global setting from another at startup.
void init_DEG_180_PlayerControls()
{
    DEG_180_PlayerControls = DEG_1_PlayerControls * 180.0f;
}
}   // namespace ns_init_DEG_180_PlayerControls

// @f4 0x142ab02c0  bscore/bscoremath.h:44
namespace ns_init_DEG_1_PlayerControls {
extern float DEG_TO_RAD_PlayerControls;
extern float DEG_1_PlayerControls;

void init_DEG_1_PlayerControls()
{
    DEG_1_PlayerControls = DEG_TO_RAD_PlayerControls;
}
}   // namespace ns_init_DEG_1_PlayerControls

// @f4 0x142ab02e0  bscore/bscoremath.h:52
namespace ns_init_DEG_90_PlayerControls {
extern float DEG_1_PlayerControls;
extern float DEG_90_PlayerControls;

// Derives one global setting from another at startup.
void init_DEG_90_PlayerControls()
{
    DEG_90_PlayerControls = DEG_1_PlayerControls * 90.0f;
}
}   // namespace ns_init_DEG_90_PlayerControls

// @f4 0x142ab0300  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_PlayerControls[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_PlayerControls()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_PlayerControls, 0);
}

// @f4 0x142ab0380  game/ai/movement/PlayerControls.cpp:184
namespace ns_init_nsPlayerControls_HandlerArrayLock {
extern unsigned char nsPlayerControls_HandlerArrayLock[];
void BSReadWriteLock_ctor(void*);

void init_nsPlayerControls_HandlerArrayLock()
{
    BSReadWriteLock_ctor(nsPlayerControls_HandlerArrayLock);
}
}   // namespace ns_init_nsPlayerControls_HandlerArrayLock

// @f4 0x142ab0390  game/ai/movement/PlayerControls.cpp:185
extern unsigned char nsPlayerControls_HeldStateHandlerArrayLock[];
void BSReadWriteLock_ctor(void*);

void init_nsPlayerControls_HeldStateHandlerArrayLock()
{
    BSReadWriteLock_ctor(nsPlayerControls_HeldStateHandlerArrayLock);
}

// @f4 0x142ab0410  game/ai/movement/PlayerControls.cpp:93
namespace ns_init_bAlwaysRunByDefault_G {


extern __declspec(thread) unsigned int etMemContextS;   // memory context id of the running thread
extern INIPrefSettingCollection* SettingT_INIPrefSettingCollection_pCollection;   // the INIPrefSettingCollection singleton
extern Setting bAlwaysRunByDefault_G;   // INIPrefSetting "bAlwaysRunByDefault:Controls"
void SettingT_INIPrefSettingCollection_InitCollection();   // creates the INIPrefSettingCollection singleton on first use
void atexit_bAlwaysRunByDefault_G();   // the setting's atexit destructor
int atexit_atonexit(void (*apFunc)());   // atexit

// Dynamic initializer of the INIPrefSetting "bAlwaysRunByDefault:Controls": registers it with the INIPrefSettingCollection.
// src: STRING "bAlwaysRunByDefault:Controls" (the key of the setting at bAlwaysRunByDefault_G)
void InitINIPrefSetting_bAlwaysRunByDefault_Controls()
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_INIPrefSettingCollection_InitCollection();
    SettingT_INIPrefSettingCollection_pCollection->Add(&bAlwaysRunByDefault_G);
    etMemContextS = uiSaved;
    atexit_atonexit(atexit_bAlwaysRunByDefault_G);
}
}   // namespace ns_init_bAlwaysRunByDefault_G

// @f4 0x142ab0670  bshavok/bhkconvert.h:58
namespace ns_init_bhkConvert_fBS2HkScaleSC_PlayerControls {
extern float fHk2BSScaleSC_PlayerControls;
extern float fBS2HkScaleSC_PlayerControls;

// Derives one global setting from another at startup.
void init_bhkConvert_fBS2HkScaleSC_PlayerControls()
{
    fBS2HkScaleSC_PlayerControls = 1.0f / fHk2BSScaleSC_PlayerControls;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_PlayerControls

// @f4 0x142ab07e0  game/ai/movement/PlayerControls.cpp:97
namespace ns_init_fGamepadHeadingSensitivity_G {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void Add(void*);
};

extern Object* SettingT_INIPrefSettingCollection_pCollection;
extern __declspec(thread) int etMemContextS;
extern float fGamepadHeadingSensitivityDefault_uValue_str;
extern float fGamepadHeadingSensitivity_G_uValue_str;
extern unsigned char fGamepadHeadingSensitivity_G[];
void SettingT_INIPrefSettingCollection_InitCollection(float);
void atexit_atonexit(void (*)());
void atexit_fGamepadHeadingSensitivity_G();

void init_fGamepadHeadingSensitivity_G()
{
    fGamepadHeadingSensitivity_G_uValue_str = fGamepadHeadingSensitivityDefault_uValue_str;
    int value = etMemContextS;
    etMemContextS = 0x63;
    SettingT_INIPrefSettingCollection_InitCollection(fGamepadHeadingSensitivityDefault_uValue_str);
    SettingT_INIPrefSettingCollection_pCollection->Add(fGamepadHeadingSensitivity_G);
    etMemContextS = value;
    atexit_atonexit(atexit_fGamepadHeadingSensitivity_G);
}
}   // namespace ns_init_fGamepadHeadingSensitivity_G

// @f4 0x142ab0e80  bspathfinding/MovementDefines.h:247
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_PlayerControls {
extern float DEG_15_PlayerControls;
extern float fMaxAngleToConsiderForwardC_PlayerControls;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_PlayerControls()
{
    fMaxAngleToConsiderForwardC_PlayerControls = DEG_15_PlayerControls;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_PlayerControls

// @f4 0x142ab0ea0  bsanimation/AnimationSpeedInformation.h:148
namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_PlayerControls {
extern float DEG_15_PlayerControls;
extern float fMaxDirectionAngleDifferenceToDetermineAlignedSC_PlayerControls;

void init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_PlayerControls()
{
    fMaxDirectionAngleDifferenceToDetermineAlignedSC_PlayerControls = DEG_15_PlayerControls;
}
}   // namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_PlayerControls

// @f4 0x142ab12b0  bspathfinding/MovementDefines.h:205
namespace ns_init_Movement_Constants_fSmallAngleS_PlayerControls {
extern float DEG_1_PlayerControls;
extern float fSmallAngleS_PlayerControls;

void init_Movement_Constants_fSmallAngleS_PlayerControls()
{
    fSmallAngleS_PlayerControls = DEG_1_PlayerControls;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_PlayerControls

// @f4 0x142ab12d0  bspathfinding/MovementDefines.h:208
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_PlayerControls {
extern float DEG_1_PlayerControls;
extern float fSmallAngleSpeedS_PlayerControls;

void init_Movement_Constants_fSmallAngleSpeedS_PlayerControls()
{
    fSmallAngleSpeedS_PlayerControls = DEG_1_PlayerControls;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_PlayerControls

// @f4 0x142ab1660  bshavok/bhkconvert.h:61
namespace ns_init_bhkConvert_vBS2HkScaleSC_PlayerControls {
extern float fBS2HkScaleSC_PlayerControls;
extern float vBS2HkScaleSC_PlayerControls;
extern float vBS2HkScaleSC_m128_f32_1_PlayerControls;
extern float vBS2HkScaleSC_m128_f32_2_PlayerControls;

// Fills three global settings from one at startup.
void init_bhkConvert_vBS2HkScaleSC_PlayerControls()
{
    vBS2HkScaleSC_PlayerControls = fBS2HkScaleSC_PlayerControls;
    vBS2HkScaleSC_m128_f32_1_PlayerControls = fBS2HkScaleSC_PlayerControls;
    vBS2HkScaleSC_m128_f32_2_PlayerControls = fBS2HkScaleSC_PlayerControls;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_PlayerControls

// @f4 0x142ab1690  bshavok/bhkconvert.h:55
namespace ns_init_bhkConvert_vHk2BSScaleSC_PlayerControls {
extern float fHk2BSScaleSC_PlayerControls;
extern float vHk2BSScaleSC_PlayerControls;
extern float vHk2BSScaleSC_m128_f32_1_PlayerControls;
extern float vHk2BSScaleSC_m128_f32_2_PlayerControls;

// Fills three global settings from one at startup.
void init_bhkConvert_vHk2BSScaleSC_PlayerControls()
{
    vHk2BSScaleSC_PlayerControls = fHk2BSScaleSC_PlayerControls;
    vHk2BSScaleSC_m128_f32_1_PlayerControls = fHk2BSScaleSC_PlayerControls;
    vHk2BSScaleSC_m128_f32_2_PlayerControls = fHk2BSScaleSC_PlayerControls;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_PlayerControls

// @f4 0x142be57f0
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

// @f4 0x142be5850
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_PlayerControls {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_PlayerControls()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_PlayerControls

// @f4 0x142be5860
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_PlayerControls {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_PlayerControls()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_PlayerControls

// @f4 0x142be5870
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSShaderData_PlayerControls {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSShaderData_PlayerControls()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSShaderData_PlayerControls

// @f4 0x142be5880
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_PlayerControls {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_PlayerControls()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_PlayerControls

// @f4 0x142be5890
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiNode_PlayerControls {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiNode_PlayerControls()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiNode_PlayerControls

// @f4 0x142be58a0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiTexture_PlayerControls {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiTexture_PlayerControls()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiTexture_PlayerControls

// @f4 0x142be58b0
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char AttachTechniqueM_at_8_PlayerControls;
void BSTScatterTableBase_dtor_BSAttachTechniques(void *object);

void atexit_BSAttachTechniques_AttachTechniqueM_PlayerControls() { BSTScatterTableBase_dtor_BSAttachTechniques(&AttachTechniqueM_at_8_PlayerControls); }

// @f4 0x142be58c0
namespace ns_atexit_UserEvents_QAutoMove_AutoMoveStr {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char UserEvents_QAutoMove_AutoMoveStr;
void BSFixedString_dtor(void *object);

void atexit_UserEvents_QAutoMove_AutoMoveStr() { BSFixedString_dtor(&UserEvents_QAutoMove_AutoMoveStr); }
}   // namespace ns_atexit_UserEvents_QAutoMove_AutoMoveStr

// @f4 0x142be58d0
namespace ns_atexit_UserEvents_QDualAttack_DualAttackStr {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char UserEvents_QDualAttack_DualAttackStr;
void BSFixedString_dtor(void *object);

void atexit_UserEvents_QDualAttack_DualAttackStr() { BSFixedString_dtor(&UserEvents_QDualAttack_DualAttackStr); }
}   // namespace ns_atexit_UserEvents_QDualAttack_DualAttackStr

// @f4 0x142be5920
namespace ns_atexit_UserEvents_QForceRelease_ForceReleaseStr {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char UserEvents_QForceRelease_ForceReleaseStr;
void BSFixedString_dtor(void *object);

void atexit_UserEvents_QForceRelease_ForceReleaseStr() { BSFixedString_dtor(&UserEvents_QForceRelease_ForceReleaseStr); }
}   // namespace ns_atexit_UserEvents_QForceRelease_ForceReleaseStr

// @f4 0x142be5970
namespace ns_atexit_UserEvents_QMelee_MeleeStr {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char UserEvents_QMelee_MeleeStr;
void BSFixedString_dtor(void *object);

void atexit_UserEvents_QMelee_MeleeStr() { BSFixedString_dtor(&UserEvents_QMelee_MeleeStr); }
}   // namespace ns_atexit_UserEvents_QMelee_MeleeStr

// @f4 0x142be5980
namespace ns_atexit_UserEvents_QPrimaryAttack_PrimaryAttackStr {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char UserEvents_QPrimaryAttack_PrimaryAttackStr;
void BSFixedString_dtor(void *object);

void atexit_UserEvents_QPrimaryAttack_PrimaryAttackStr() { BSFixedString_dtor(&UserEvents_QPrimaryAttack_PrimaryAttackStr); }
}   // namespace ns_atexit_UserEvents_QPrimaryAttack_PrimaryAttackStr

// @f4 0x142be5990
namespace ns_atexit_UserEvents_QRun_RunStr {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char UserEvents_QRun_RunStr;
void BSFixedString_dtor(void *object);

void atexit_UserEvents_QRun_RunStr() { BSFixedString_dtor(&UserEvents_QRun_RunStr); }
}   // namespace ns_atexit_UserEvents_QRun_RunStr

// @f4 0x142be59a0
namespace ns_atexit_UserEvents_QSecondaryAttack_SecondaryAttackStr {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char UserEvents_QSecondaryAttack_SecondaryAttackStr;
void BSFixedString_dtor(void *object);

void atexit_UserEvents_QSecondaryAttack_SecondaryAttackStr() { BSFixedString_dtor(&UserEvents_QSecondaryAttack_SecondaryAttackStr); }
}   // namespace ns_atexit_UserEvents_QSecondaryAttack_SecondaryAttackStr

// @f4 0x142be59b0
namespace ns_atexit_UserEvents_QSneak_SneakStr {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char UserEvents_QSneak_SneakStr;
void BSFixedString_dtor(void *object);

void atexit_UserEvents_QSneak_SneakStr() { BSFixedString_dtor(&UserEvents_QSneak_SneakStr); }
}   // namespace ns_atexit_UserEvents_QSneak_SneakStr

// @f4 0x142be59c0
namespace ns_atexit_UserEvents_QSprint_SprintStr {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char UserEvents_QSprint_SprintStr;
void BSFixedString_dtor(void *object);

void atexit_UserEvents_QSprint_SprintStr() { BSFixedString_dtor(&UserEvents_QSprint_SprintStr); }
}   // namespace ns_atexit_UserEvents_QSprint_SprintStr

// @f4 0x142be59d0
namespace ns_atexit_UserEvents_QToggleAlwaysRun_ToggleAlwaysRunStr {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char UserEvents_QToggleAlwaysRun_ToggleAlwaysRunStr;
void BSFixedString_dtor(void *object);

void atexit_UserEvents_QToggleAlwaysRun_ToggleAlwaysRunStr() { BSFixedString_dtor(&UserEvents_QToggleAlwaysRun_ToggleAlwaysRunStr); }
}   // namespace ns_atexit_UserEvents_QToggleAlwaysRun_ToggleAlwaysRunStr

// @f4 0x142be59e0
namespace ns_atexit_bAlwaysRunByDefault_G {


extern INIPrefSettingCollection* SettingT_INIPrefSettingCollection_pCollection;
extern void* bAlwaysRunByDefault_G;
extern unsigned char SettingT_INIPrefSettingCollection_vftable[];
void SettingT_INIPrefSettingCollection_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "bAlwaysRunByDefault:Controls" (the key of the setting at bAlwaysRunByDefault_G)
void DestroyINIPrefSetting_bAlwaysRunByDefault_Controls()
{
	bAlwaysRunByDefault_G = SettingT_INIPrefSettingCollection_vftable;
	SettingT_INIPrefSettingCollection_InitCollection();
	SettingT_INIPrefSettingCollection_pCollection->Remove(reinterpret_cast<Setting*>(&bAlwaysRunByDefault_G));
	Setting_dtor(&bAlwaysRunByDefault_G);
}
}   // namespace ns_atexit_bAlwaysRunByDefault_G

// @f4 0x142be5ae0
namespace ns_atexit_SpellAttack_anonymous_namespace_QEventSource_evtSource {
struct ElementArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

void BSTArray_DestructItems_SpellAttack(BSTArrayHeapAllocator* allocator, uint32_t first, uint32_t count);
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

extern ElementArray evtSource_pPendingUnregistersA_pBuffer_PlayerControls;
extern ElementArray evtSource_pPendingRegistersA_pBuffer_PlayerControls;
extern ElementArray evtSource_pSinksA_pBuffer_PlayerControls;

// Releases the elements and storage of an array, then runs its member destructors.
inline void DestroyArray(ElementArray* array) {
    if (array->allocator.data) {
        BSTArray_DestructItems_SpellAttack(&array->allocator, 0, array->base.size);
        array->allocator.Deallocate();
        array->base.size = 0;
    }
    BSTArrayBase_dtor(&array->base);
    BSTArrayHeapAllocator_dtor(&array->allocator);
}

// Exit-time teardown of three static arrays.
void atexit_SpellAttack_anonymous_namespace_QEventSource_evtSource() {
    DestroyArray(&evtSource_pPendingUnregistersA_pBuffer_PlayerControls);
    DestroyArray(&evtSource_pPendingRegistersA_pBuffer_PlayerControls);
    DestroyArray(&evtSource_pSinksA_pBuffer_PlayerControls);
}
}   // namespace ns_atexit_SpellAttack_anonymous_namespace_QEventSource_evtSource

// @f4 0x142be5cd0
namespace ns_atexit_fGamepadHeadingSensitivityDefault {


extern INISettingCollection* SettingT_INISettingCollection_pCollection;
extern void* fGamepadHeadingSensitivityDefault;
extern unsigned char SettingT_INISettingCollection_vftable[];
void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "fGamepadHeadingSensitivityDefault:Controls" (the key of the setting at fGamepadHeadingSensitivityDefault)
void DestroyINISetting_fGamepadHeadingSensitivityDefault_Controls()
{
	fGamepadHeadingSensitivityDefault = SettingT_INISettingCollection_vftable;
	SettingT_INISettingCollection_InitCollection();
	SettingT_INISettingCollection_pCollection->Remove(reinterpret_cast<Setting*>(&fGamepadHeadingSensitivityDefault));
	Setting_dtor(&fGamepadHeadingSensitivityDefault);
}
}   // namespace ns_atexit_fGamepadHeadingSensitivityDefault

// @f4 0x142be5d10
namespace ns_atexit_fGamepadHeadingSensitivity_G {


extern INIPrefSettingCollection* SettingT_INIPrefSettingCollection_pCollection;
extern void* fGamepadHeadingSensitivity_G;
extern unsigned char SettingT_INIPrefSettingCollection_vftable[];
void SettingT_INIPrefSettingCollection_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "fGamepadHeadingSensitivity:Controls" (the key of the setting at fGamepadHeadingSensitivity_G)
void DestroyINIPrefSetting_fGamepadHeadingSensitivity_Controls()
{
	fGamepadHeadingSensitivity_G = SettingT_INIPrefSettingCollection_vftable;
	SettingT_INIPrefSettingCollection_InitCollection();
	SettingT_INIPrefSettingCollection_pCollection->Remove(reinterpret_cast<Setting*>(&fGamepadHeadingSensitivity_G));
	Setting_dtor(&fGamepadHeadingSensitivity_G);
}
}   // namespace ns_atexit_fGamepadHeadingSensitivity_G

// @f4 0x142be6150
namespace ns_atexit_fMouseHeadingSensitivity_G {


extern INIPrefSettingCollection* SettingT_INIPrefSettingCollection_pCollection;
extern void* fMouseHeadingSensitivity_G;
extern unsigned char SettingT_INIPrefSettingCollection_vftable[];
void SettingT_INIPrefSettingCollection_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "fMouseHeadingSensitivity:Controls" (the key of the setting at fMouseHeadingSensitivity_G)
void DestroyINIPrefSetting_fMouseHeadingSensitivity_Controls()
{
	fMouseHeadingSensitivity_G = SettingT_INIPrefSettingCollection_vftable;
	SettingT_INIPrefSettingCollection_InitCollection();
	SettingT_INIPrefSettingCollection_pCollection->Remove(reinterpret_cast<Setting*>(&fMouseHeadingSensitivity_G));
	Setting_dtor(&fMouseHeadingSensitivity_G);
}
}   // namespace ns_atexit_fMouseHeadingSensitivity_G

// @f4 0x142be64d0
namespace ns_atexit_AttackBlockHandler_CheckForDualAttackInput_strFirstButtonEvent {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char AttackBlockHandler_CheckForDualAttackInput_strFirstButtonEvent;
void BSFixedString_dtor(void *object);

void atexit_AttackBlockHandler_CheckForDualAttackInput_strFirstButtonEvent() { BSFixedString_dtor(&AttackBlockHandler_CheckForDualAttackInput_strFirstButtonEvent); }
}   // namespace ns_atexit_AttackBlockHandler_CheckForDualAttackInput_strFirstButtonEvent

// @f4 0x142be64e0
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char strReverseDirAnim;
void BSFixedString_dtor(void *object);

void atexit_PlayerControls_HandleMovementInput_strReverseDirAnim() { BSFixedString_dtor(&strReverseDirAnim); }
