// Functions of game/interface/menus/LockpickingMenu in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <stdint.h>
#include <new>
#include "BSScrapArray.h"
#include <intrin.h>
#include "NiPoint3.h"
#include <math.h>
#include "Setting.h"
#include "BSSpinLock.h"
#include "BSFixedString.h"
#include "shared/AllocatorStub.h"
#include "shared/BSTArrayIterator.h"
#include "shared/EntryManager.h"
#include "shared/ManagedObject.h"
#include "shared/NiPtrElem.h"
#include "shared/NiRefObj.h"
#include "shared/InputEvent.h"
#include "shared/SWFToCodeFunctionHandler.h"
#include "types/ImageSpaceManager.h"
#include "types/NiControllerSequence.h"
#include "types/BSInputDeviceManager.h"
#include "types/UIMessage.h"
#include "types/LockpickingMenu.h"
#include "types/NiControllerManager.h"
#include "enums/UI_MESSAGE_RESULTS.h"
#include "enums/UI_MESSAGE_TYPE.h"

// @f4 0x14129bef0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_LockpickingMenu_lambda_3917b636_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* apList, void* apObject, unsigned int auiValue);

bool LockpickingMenu_lambda_3917b636_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_NiNode(BSTSingletonSDMBase_pinstanceS_BSModelDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_LockpickingMenu_lambda_3917b636_operator_call

// @f4 0x14129bf40  bsmain/BSQueuedResourceCollection.h:251
namespace ns_LockpickingMenu_lambda_4b841932_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool LockpickingMenu_lambda_4b841932_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_LockpickingMenu_lambda_4b841932_operator_call

// @f4 0x14129bfb0  bsmain/Setting.h:704
struct MaskResponder14b5 {
    virtual void open();
    virtual void close();
    virtual void sync();
    virtual unsigned char consult(void* arg);   // 0x18
};

struct FlagHolder14b5 {
    unsigned char* flags;            // 0x00
    MaskResponder14b5* consulted;    // 0x08
};

int LockpickingMenu_lambda_b4f61d57_operator_call(FlagHolder14b5* self, void* unused, void* arg)
{
    if (arg != NULL) {
        void* a = arg;
        MaskResponder14b5* responder = self->consulted;
        unsigned char* flags = self->flags;
        unsigned char answer = responder->consult(a);
        *flags &= answer;
    }
    return true;
}

// @f4 0x14129c010  bsmain/Setting.h:728
// LockpickingMenu_lambda_8070c6ed_operator_call: a for-each callback: asks the checker at +0x08 about each item (its virtual function 4) and ANDs the
// answer into the result flag at +0x00. Always asks to continue (returns 1).
// src: reasoned (name unknown)

struct Item;

class Checker {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual bool Unk04(Item* a_item);  // 20
};

struct Callback {
    bool*              result;   // 00
    Checker* checker;  // 08

    uint32_t LockpickingMenu_lambda_8070c6ed_operator_call(void* a_key, Item* a_item);
};

uint32_t Callback::LockpickingMenu_lambda_8070c6ed_operator_call(void* a_key, Item* a_item)
{
    if (a_item) {
        *result &= checker->Unk04(a_item);
    }
    return 1;
}

// @f4 0x14129c050  game/interface/menus/LockpickingMenu.cpp:110
namespace ns_LocksPicked_RegisterSink {
struct Object;
struct Owner;
Owner* LocksPicked_QEventSource(Object* object);
void BSTEventSource_LocksPicked_Event_RegisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void LocksPicked_RegisterSink(Object* apSink)
{
    BSTEventSource_LocksPicked_Event_RegisterSink(LocksPicked_QEventSource(apSink), apSink);
}
}   // namespace ns_LocksPicked_RegisterSink

// @f4 0x14129c080  game/interface/menus/LockpickingMenu.cpp:115
namespace ns_LocksPicked_UnregisterSink {
struct Object;
struct Owner;
Owner* LocksPicked_QEventSource(Object* object);
void BSTEventSource_LocksPicked_Event_UnregisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void LocksPicked_UnregisterSink(Object* apSink)
{
    BSTEventSource_LocksPicked_Event_UnregisterSink(LocksPicked_QEventSource(apSink), apSink);
}
}   // namespace ns_LocksPicked_UnregisterSink

// @f4 0x14129c5a0  game/interface/menus/LockpickingMenu.cpp:237
namespace ns_LockpickingMenu_dtor {
extern "C" {
extern const unsigned char LockpickingMenu_vftable_SWFToCodeFunctionHandler[];
extern const unsigned char LockpickingMenu_vftable_BSInputEventUser[];
extern struct EntryDB* BSTSingletonSDMBase_pinstanceS_BSModelDB;
extern void* BSTSingletonSDMBase_pinstanceS_UIMessageQueue;
extern void* LockpickingMenu_pLockTarget_S;
extern struct ImageSpaceManager* ImageSpaceManager_pInstance;
}

struct ReleaseBucket
{
    void* entries[3];
};

struct EntryDB
{
    char pad0[0x88700];
    ReleaseBucket ReleaseQueueBuckets[512];
    volatile unsigned int uiStep;
};


struct NiObjectVftable
{
    void (*destructor)(void*);
    void (*deleteThis)(void*);
};

struct NiRefObject
{
    NiObjectVftable* vftable;
    volatile long refCount;
};

struct LockpickingMenu
{
    const void* primaryVftable;
    char pad008[8];
    const void* inputVftable;
    char pad018[0x168 - 0x18];
    void* hLockModelEntry;
    void* hPickModelEntry;
    NiRefObject* spLockRoot;
    char pad180[0x1b6 - 0x180];
    bool VATSWasEnabled;
    bool VATSDepthTestMask;
    char pad1b8[8];

    ~LockpickingMenu();  // src: PC_PDB_2019 0x14129c5a0
};

extern "C" {
void LockpickingMenu_CleanupMenu(LockpickingMenu* self);
const char* InterfaceStrings_QVignetteMenu();
void UIMessageQueue_AddMessage(void* queue, const char* message, int messageType);
void VatsEffectControl_Enable(bool enable, bool depthMask);
bool BSResource_EntryDBBaseUtil_ReleaseEntryAction(void* entry);
void BSResource_EntryQueue_Push_NiNode(void* bucket, void* entry);
void GameMenuBase_dtor(LockpickingMenu* self);
}

LockpickingMenu::~LockpickingMenu()
{
    this->primaryVftable = LockpickingMenu_vftable_SWFToCodeFunctionHandler;
    this->inputVftable = LockpickingMenu_vftable_BSInputEventUser;

    NiRefObject* lockRoot = this->spLockRoot;
    if (lockRoot != nullptr)
    {
        this->spLockRoot = nullptr;
        unsigned int newRefCount = _InterlockedDecrement(&lockRoot->refCount);
        if (newRefCount == 0)
            lockRoot->vftable->deleteThis(lockRoot);
    }

    LockpickingMenu_CleanupMenu(this);
    LockpickingMenu_pLockTarget_S = nullptr;

    void* queue = BSTSingletonSDMBase_pinstanceS_UIMessageQueue;
    const char* vignette = InterfaceStrings_QVignetteMenu();
    UIMessageQueue_AddMessage(queue, vignette, UIMT_HIDE);

    --ImageSpaceManager_pInstance->ForceNoBokehDepthOfField;

    if (this->VATSWasEnabled)
        VatsEffectControl_Enable(false, this->VATSDepthTestMask);

    NiRefObject* remainingRoot = this->spLockRoot;
    if (remainingRoot != nullptr)
    {
        unsigned int remainingRefCount = _InterlockedDecrement(&remainingRoot->refCount);
        if (remainingRefCount == 0)
            remainingRoot->vftable->deleteThis(remainingRoot);
    }

    void* pickEntry = this->hPickModelEntry;
    if (pickEntry != nullptr)
    {
        EntryDB* entryDb = BSTSingletonSDMBase_pinstanceS_BSModelDB;
        if (BSResource_EntryDBBaseUtil_ReleaseEntryAction(pickEntry))
        {
            unsigned int bucketIndex = entryDb->uiStep + 511;
            bucketIndex &= 0x1ff;
            BSResource_EntryQueue_Push_NiNode(&entryDb->ReleaseQueueBuckets[bucketIndex], pickEntry);
        }
    }

    void* lockEntry = this->hLockModelEntry;
    if (lockEntry != nullptr)
    {
        EntryDB* entryDb = BSTSingletonSDMBase_pinstanceS_BSModelDB;
        if (BSResource_EntryDBBaseUtil_ReleaseEntryAction(lockEntry))
        {
            unsigned int bucketIndex = entryDb->uiStep + 511;
            bucketIndex &= 0x1ff;
            BSResource_EntryQueue_Push_NiNode(&entryDb->ReleaseQueueBuckets[bucketIndex], lockEntry);
        }
    }

    GameMenuBase_dtor(this);
}
}   // namespace ns_LockpickingMenu_dtor

// @f4 0x14129c700  game/interface/menus/LockpickingMenu.cpp:255
namespace ns_LockpickingMenu_ProcessMessage {
extern __declspec(thread) uint32_t etMemContextS;


struct ScopedLockMenuMemory {
    uint32_t previous;

    ScopedLockMenuMemory() throw() : previous(etMemContextS)
    {
        etMemContextS = 0x42;
    }

    ~ScopedLockMenuMemory() throw()
    {
        etMemContextS = previous;
    }
};

struct LockpickingMenu {
    int ProcessMessage(UIMessage& message);
};

void LockpickingMenu_CreateSweetSpot(LockpickingMenu* menu) throw();
int IMenu_ProcessMessage(LockpickingMenu* menu, UIMessage* message) throw();

int LockpickingMenu::ProcessMessage(UIMessage& arMessage)
{
    ScopedLockMenuMemory memory;
    switch (arMessage.eType) {
    case UIMT_SHOW:
        LockpickingMenu_CreateSweetSpot(this);
        return UIMR_HANDLED;
    default:
        return IMenu_ProcessMessage(this, &arMessage);
    }
}
}   // namespace ns_LockpickingMenu_ProcessMessage

// @f4 0x14129c8f0  game/interface/menus/LockpickingMenu.cpp:968
namespace ns_LockpickingMenu_ShouldHandleEvent {
// src: RTTI (LockpickingMenu : IMenu : SWFToCodeFunctionHandler, BSInputEventUser; this is BSInputEventUser slot 1)
// and modding community (BSInputEventUser slot 1 = ShouldHandleEvent). The lock-picking menu takes input only while
// its menu flag 0x80000 is set, the menu passes IsMenuDisplayEnabled, the pick is ready and neither break nor exit is pending.


// src: RTTI (BSInputEventUser)
class BSInputEventUser
{
public:
    virtual ~BSInputEventUser();
    virtual bool ShouldHandleEvent(const InputEvent* event) = 0;

    bool inputEventHandlingEnabled;   // 08
};

// src: RTTI (IMenu)
class IMenu : public SWFToCodeFunctionHandler, public BSInputEventUser
{
public:
    bool IsMenuDisplayEnabled();

    char unk20[0x58 - 0x20];
    uint32_t menuFlags;               // 58
    uint32_t AdvanceWithoutRenderCount_Value;                   // 5c
};

// src: RTTI (LockpickingMenu)
class LockpickingMenu : public IMenu
{
public:
    bool ShouldHandleEvent(const InputEvent* event);

    char unk60[0x1b0 - 0x60];
    bool pickReady;                   // 1b0
    bool pickBreaking;                // 1b1
    char unk1b2[0x1b4 - 0x1b2];
    bool exiting;                     // 1b4
};

bool LockpickingMenu::ShouldHandleEvent(const InputEvent* event)
{
    if ((menuFlags & 0x80000) > 0 && IsMenuDisplayEnabled() && pickReady && !pickBreaking && !exiting)
        return true;
    return false;
}
}   // namespace ns_LockpickingMenu_ShouldHandleEvent

// @f4 0x14129c940  game/interface/menus/LockpickingMenu.cpp:1012
namespace ns_LockpickingMenu_HandleEvent_ThumbstickEvent {
class LockpickingMenu;

// src: modding community (ButtonEvent: slot 2 gives the control name; +0x24 marks it handled, the value at +0x38)
class ThumbstickEvent {
public:
    virtual void v00();
    virtual void HasIDCode();
    virtual const BSFixedString* QUserEvent();

    uint8_t unk08[0x1c];
    uint32_t eHandled;   // 24
    uint8_t unk28[0x10];
    float fXValue;        // 38
};

// src: RTTI (LockpickingMenu's input handler base at +0x10)
class LockpickingInputHandler;

// src: RTTI (LockpickingMenu's input handler base at +0x10); fields from this function
struct LockpickingInputHandlerView {
    uint8_t unk000[0x1a2];
    bool unk1A2;   // 1A2 (set: the rotate control is ignored)
};

extern const void* strRotatePick;   // the rotate control (a BSFixedString)
extern const void* strRotateLock;   // the pick control (a BSFixedString)
extern float fPickRotationSpeed_uValue_str;         // the rotate speed
extern float appTimer_fRealTimeDelta;         // the frame time
void LockpickingMenu_RotateLockpick(LockpickingMenu* menu, float amount);   // rotates the lock
void LockpickingMenu_RotateLockInputHelper(LockpickingMenu* menu, float value);    // turns the pick

// src: RTTI (slot 4 of LockpickingMenu's vtable for its input handler at +0x10); the function's name is not known.
// Rotates the lock by the cubed thumbstick value (scaled by speed and frame time) for the rotate control, or turns the
// pick for the pick control, and marks the event handled.
void LockpickingMenu_HandleEvent_ThumbstickEvent(LockpickingInputHandler* handler, ThumbstickEvent* apEvent)
{
    if (!reinterpret_cast<LockpickingInputHandlerView*>(handler)->unk1A2 &&
        *reinterpret_cast<const void* const*>(apEvent->QUserEvent()) == strRotatePick) {
        float value = apEvent->fXValue;
        LockpickingMenu_RotateLockpick(reinterpret_cast<LockpickingMenu*>(reinterpret_cast<char*>(handler) - 0x10), value * value * value * fPickRotationSpeed_uValue_str * appTimer_fRealTimeDelta);
        apEvent->eHandled = 2;
        return;
    }
    if (*reinterpret_cast<const void* const*>(apEvent->QUserEvent()) == strRotateLock) {
        LockpickingMenu_RotateLockInputHelper(reinterpret_cast<LockpickingMenu*>(reinterpret_cast<char*>(handler) - 0x10), apEvent->fXValue);
    }
    apEvent->eHandled = 2;
}
}   // namespace ns_LockpickingMenu_HandleEvent_ThumbstickEvent

// @f4 0x14129c9f0  game/interface/menus/LockpickingMenu.cpp:1055
namespace ns_LockpickingMenu_HandleEvent_MouseMoveEvent {
class LockpickingMenu;

// src: modding community (BSFixedString: one pooled string pointer, compared by pointer)
struct LockpickControlName {
    const char* data;
};

extern LockpickControlName strRotatePick;  // the control the menu turns the pick with
extern float fPickMouseRotationSpeed_uValue_str;               // mouse-to-pick scale
extern float appTimer_fRealTimeDelta;               // pick sensitivity setting

// src: modding community (MouseMoveEvent: InputEvent with the handled state at +0x24, mouse X at +0x38; slot 2
// gives the user-event name)
class LockpickMouseMoveEvent {
public:
    virtual void Slot00();
    virtual void HasIDCode();
    virtual const LockpickControlName* GetUserEvent();  // slot 2

    uint8_t unk08[0x1c];
    int handled;     // 24 (2 = stop)
    uint8_t unk28[0x10];
    int mouseInputX; // 38
};

// src: RTTI (.?AVLockpickingMenu@@: its BSInputEventUser part is at +0x10); fields from this function
struct LockpickingMenuInputView {
    uint8_t unk000[0x1a2];
    bool busy;  // 1A2 (LockpickingMenu + 1B2)
};

void LockpickingMenu_RotateLockpick(LockpickingMenu* menu, float delta);  // turns the pick

// src: modding community (BSInputEventUser::OnMouseMoveEvent, slot 6) and RTTI (LockpickingMenu). Turns the pick by
// the horizontal mouse move when the move is the pick control and the menu is not busy; the event stops here.
void OnMouseMoveEvent(LockpickingMenuInputView* input, LockpickMouseMoveEvent* apEvent)
{
    if (!input->busy) {
        if (apEvent->GetUserEvent()->data == strRotatePick.data) {
            LockpickingMenu_RotateLockpick(reinterpret_cast<LockpickingMenu*>(reinterpret_cast<char*>(input) - 0x10),
                          (float)apEvent->mouseInputX * fPickMouseRotationSpeed_uValue_str * appTimer_fRealTimeDelta);
        }
    }
    apEvent->handled = 2;
}
}   // namespace ns_LockpickingMenu_HandleEvent_MouseMoveEvent

// @f4 0x14129ca70  game/interface/menus/LockpickingMenu.cpp:978
namespace ns_LockpickingMenu_HandleEvent_ButtonEvent {
class BSFixedString;

// src: modding community (ButtonEvent: slot 2 gives the control name; +0x24 marks it handled, the value at +0x38)
class ButtonEvent {
public:
    virtual void v00();
    virtual void HasIDCode();
    virtual const BSFixedString* QUserEvent();

    uint8_t unk08[0x1c];
    uint32_t eHandled;   // 24
    uint8_t unk28[0x10];
    float fValue;        // 38
};

// src: RTTI (LockpickingMenu's input handler base at +0x10)
class LockpickingInputHandler;

extern const void* strRotateLock;   // the control handled here (a BSFixedString)
void LockpickingMenu_RotateLockInputHelper(LockpickingMenu* menu, float value);                                   // turns the pick
bool IMenu_ShouldHandleEvent(LockpickingInputHandler* handler, ButtonEvent* event);       // the base check
void IMenu_HandleEvent(LockpickingInputHandler* handler, ButtonEvent* event);       // the base handling

// src: RTTI (slot 8 of LockpickingMenu's vtable for its input handler at +0x10); the function's name is not known.
// For its control, turns the pick by the event's value and marks the event handled; other events go to the base.
void LockpickingMenu_HandleEvent_ButtonEvent(LockpickingInputHandler* handler, ButtonEvent* apEvent)
{
    if (*reinterpret_cast<const void* const*>(apEvent->QUserEvent()) == strRotateLock) {
        LockpickingMenu_RotateLockInputHelper(reinterpret_cast<LockpickingMenu*>(reinterpret_cast<char*>(handler) - 0x10), apEvent->fValue);
        apEvent->eHandled = 2;
        return;
    }
    if (IMenu_ShouldHandleEvent(handler, apEvent)) {
        IMenu_HandleEvent(handler, apEvent);
    }
}
}   // namespace ns_LockpickingMenu_HandleEvent_ButtonEvent

// @f4 0x14129cae0  game/interface/menus/LockpickingMenu.cpp:991
namespace ns_LockpickingMenu_OnButtonEventRelease {
void BSFixedString_ctor_char(char**, const char*);
void atexit_atonexit(char*);
char* InterfaceStrings_QLockpickingMenu(char*);
void UIMessageQueue_AddMessage(char*, char*, uint32_t);
extern char atexit_UserEvents_QCancel_CancelStr[];
extern char* BSTSingletonSDMBase_pinstanceS_UIMessageQueue;
extern char* UserEvents_QCancel_CancelStr;
extern char* uiUnlockDoorDelayTimer;
extern uint32_t UserEvents_QCancel_local_static_guard;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
bool LockpickingMenu_OnButtonEventRelease(char* self, char* arEventName)
{
    uint32_t value1 = UserEvents_QCancel_local_static_guard;
    if ((value1 & 1) == 0) {
        uint32_t value2 = value1 | 1;
        UserEvents_QCancel_local_static_guard = value2;
        BSFixedString_ctor_char(&UserEvents_QCancel_CancelStr, "Cancel");
        atexit_atonexit(atexit_UserEvents_QCancel_CancelStr);
    }
    char* value6 = UserEvents_QCancel_CancelStr;
    char* value7 = *reinterpret_cast<char**>(arEventName);
    if (value7 == value6) {
        char* value8 = uiUnlockDoorDelayTimer;
        if (value8 == 0) {
            char* value9 = BSTSingletonSDMBase_pinstanceS_UIMessageQueue;
            char* result10 = InterfaceStrings_QLockpickingMenu(value6);
            UIMessageQueue_AddMessage(value9, result10, UIMT_HIDE);
            return true;
        }
        return false;
    }
    return false;
}
}   // namespace ns_LockpickingMenu_OnButtonEventRelease

// @f4 0x14129d2b0  game/interface/menus/LockpickingMenu.cpp:403
namespace ns_LockpickingMenu_CleanupMenu {
struct LockpickingMenu;

struct Member168_Object
{
	char data[0x8];
};

struct Member170_Object
{
	char data[0x28];
};

struct BSSoundHandle
{
	char data[0x18];
};

struct LockpickingMenu
{
	char pad00[0x168];
	Member168_Object hLockModel;
	Member170_Object hPickModel;
	BSSoundHandle hPickTensionSound;
	unsigned char bModelsInit;
	char pad1b1[0x2];
	unsigned char bMenuCleanedUp;
    void CleanupMenu();
};

extern unsigned int LockpickingMenu_uiPickDamageRumbleID_S;
extern unsigned int LockpickingMenu_uiRotateLockRumbleID_S;
extern unsigned int LockpickingMenu_eLockLevel_S;
void Rumble_ModifyContinuous(unsigned int, float);
unsigned __int64 HUDMode_QLockpickingMode();
void SendHUDMessage_PopHudMode(unsigned __int64);
void BSSoundHandle_Release(void*, unsigned char);
unsigned __int64 InterfaceStrings_QLockpickingMenu3D();
unsigned __int64 Interface3D_Renderer_GetByName(unsigned __int64);
void Interface3D_Renderer_Release(unsigned __int64);
void BSResource_RHandleType_operator_assign_NiPointer_NiNode_BSModelDB_BGSGrassManager_2(void*, unsigned int);

void LockpickingMenu::CleanupMenu()
{
	if (!bMenuCleanedUp)
	{
	Rumble_ModifyContinuous(LockpickingMenu_uiPickDamageRumbleID_S, 0.0f);
	Rumble_ModifyContinuous(LockpickingMenu_uiRotateLockRumbleID_S, 0.0f);
	unsigned __int64 lockpickingMode = HUDMode_QLockpickingMode();
	SendHUDMessage_PopHudMode(lockpickingMode);
	BSSoundHandle_Release(&hPickTensionSound, 1);
	unsigned __int64 lockpickingMenu3D = InterfaceStrings_QLockpickingMenu3D();
	unsigned __int64 byName = Interface3D_Renderer_GetByName(lockpickingMenu3D);
	if (byName)
	{
	Interface3D_Renderer_Release(byName);
	}
	LockpickingMenu_eLockLevel_S = 9;
	BSResource_RHandleType_operator_assign_NiPointer_NiNode_BSModelDB_BGSGrassManager_2(&hPickModel, 0);
	BSResource_RHandleType_operator_assign_NiPointer_NiNode_BSModelDB_BGSGrassManager_2(&hLockModel, 0);
	bModelsInit = 0;
	bMenuCleanedUp = 1;
	return;
	}
	bMenuCleanedUp = 1;
}
}   // namespace ns_LockpickingMenu_CleanupMenu

// @f4 0x14129d370  game/interface/menus/LockpickingMenu.cpp:474
namespace ns_LockpickingMenu_GetLockCenterOffset {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

class LockpickingMenu
{
public:
    NiPoint3 GetLockCenterOffset();

    uint8_t unknown000[0x18c];
    float fLockAngle;
    uint8_t unknown190[0x30];
};

extern float fLockMaxAngle_uValue_str;
extern float DEG_TO_RAD_LockpickingMenu;
extern float fLockCenterOffset_uValue_str;

NiPoint3 LockpickingMenu::GetLockCenterOffset()
{
    NiPoint3 result;
    float angle = (fLockMaxAngle_uValue_str - fLockAngle) * DEG_TO_RAD_LockpickingMenu;
    result.x = cosf(angle) * fLockCenterOffset_uValue_str;
    result.y = 0.0f * fLockCenterOffset_uValue_str;
    result.z = sinf(angle) * fLockCenterOffset_uValue_str;
    return result;
}
}   // namespace ns_LockpickingMenu_GetLockCenterOffset

// @f4 0x14129d7e0  game/interface/menus/LockpickingMenu.cpp:883
namespace ns_LockpickingMenu_ResetLock {
void LockpickingMenu_PlayPickIntroAnimation(float);
void LockpickingMenu_UpdateAnimations(char*);
void LockpickingMenu_RotateLockpickModel(char*, float);
void LockpickingMenu_SendLockInfoToMenu(char*);
extern float real_42c80000;
extern float LockpickingMenu_fPickHealth_S;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void LockpickingMenu_ResetLock(char* self)
{
    float value1 = real_42c80000;
    LockpickingMenu_fPickHealth_S = value1;
    *((self + 0x1B2)) = 0;
    LockpickingMenu_PlayPickIntroAnimation(value1);
    LockpickingMenu_UpdateAnimations(self);
    float value4 = *reinterpret_cast<float*>((self + 0x188));
    LockpickingMenu_RotateLockpickModel(self, value4);
    LockpickingMenu_SendLockInfoToMenu(self);
}
}   // namespace ns_LockpickingMenu_ResetLock

// @f4 0x14129d850  game/interface/menus/LockpickingMenu.cpp:277
namespace ns_LockpickingMenu_PlayPickIntroAnimation {
// LockpickingMenu_PlayPickIntroAnimation: lockpicking start: when the player carries bobby pins (or the alternate pick
// item), begins picking and plays "UILockpickingEnter"; otherwise shows the no-picks message
// and closes the menu.

struct DefaultObjectList
{
    unsigned char pad00[0x48];
    void* alternatePick;
};

DefaultObjectList* BSTSingletonImplicit_BGSDefaultObjectManager_QInstance();

struct PickPlayer;

extern PickPlayer* pPlayer_2;
extern void* pLockpick;
extern void* sOutOfLockpicks_uValue_str;

int TESObjectREFR_GetInventoryObjectCount(PickPlayer* a_player, void* a_item);
void SendHUDMessage_ShowHUDMessage(void* a_message, void* a_unk, bool a_flag1, bool a_flag2);
void UIUtils_PlayMenuSound_char(const char* a_sound);

void* InterfaceStrings_QLockpickingMenu();

struct MenuQueue
{
    void UIMessageQueue_AddMessage(void* a_menu, unsigned int a_action);
};

extern MenuQueue* BSTSingletonSDMBase_pinstanceS_UIMessageQueue;

class NiControllerManager;
class NiControllerSequence;
struct LockpickingMenu
{
    void LockpickingMenu_PlayPickIntroAnimation();
    void LockpickingMenu_PlayAnimation(void* a_lock, void* a_target);

    unsigned char pad000[0x138];
    NiControllerManager* lock;
    NiControllerSequence* target;
};

void LockpickingMenu::LockpickingMenu_PlayPickIntroAnimation()
{
    void* alternate = BSTSingletonImplicit_BGSDefaultObjectManager_QInstance()->alternatePick;
    if (TESObjectREFR_GetInventoryObjectCount(pPlayer_2, pLockpick) || (alternate && TESObjectREFR_GetInventoryObjectCount(pPlayer_2, alternate))) {
        LockpickingMenu_PlayAnimation(lock, target);
        UIUtils_PlayMenuSound_char("UILockpickingEnter");
        return;
    }
    SendHUDMessage_ShowHUDMessage(sOutOfLockpicks_uValue_str, 0, true, true);
    MenuQueue* queue = BSTSingletonSDMBase_pinstanceS_UIMessageQueue;
    queue->UIMessageQueue_AddMessage(InterfaceStrings_QLockpickingMenu(), UIMT_HIDE);
}
}   // namespace ns_LockpickingMenu_PlayPickIntroAnimation

// @f4 0x14129db60  game/interface/menus/LockpickingMenu.cpp:486
namespace ns_LockpickingMenu_PlayAnimation {
extern float real_3f800000;

void NiControllerSequence_Activate(void* p, int a, bool b, float d, float e, long long f, bool g);

struct LockpickingMenu
{
    char pad0[0x120];
    NiControllerManager* pLockAnimManager;
    char pad128[0x30];
    void* pCurrPickAnim;
    void* pCurrLockAnim;
    char pad168[0x18];
    int fCurrPickAnimElapsedSecs;
    int fCurrLockAnimElapsedSecs;
    char pad188[0x29];
    bool bAnimating;
    void PlayAnimation(NiControllerManager* key, NiControllerSequence* obj);
};

void LockpickingMenu::PlayAnimation(NiControllerManager* apAnimManager, NiControllerSequence* apAnim)
{
    if (!apAnimManager)
        return;
    if (!apAnim)
        return;

    NiControllerSequence_Activate(apAnim, 0, true, real_3f800000, 0.0f, 0, false);

    if (apAnimManager == pLockAnimManager)
    {
        pCurrLockAnim = apAnim;
        fCurrLockAnimElapsedSecs = 0;
    }
    else
    {
        pCurrPickAnim = apAnim;
        fCurrPickAnimElapsedSecs = 0;
    }
    bAnimating = true;
}
}   // namespace ns_LockpickingMenu_PlayAnimation

// @f4 0x14129ddd0  game/interface/menus/LockpickingMenu.cpp:553
namespace ns_LockpickingMenu_OnAnimationFinished {

enum DEFAULT_OBJECT { kTutorialPad = 0x118, kTutorialKbd = 0x117 };

class TutorialMenu
{
public:
    static void OpenTutorialMenu(DEFAULT_OBJECT aeObject);
};

extern BSInputDeviceManager* BSTSingletonSDMBase_pinstanceS_BSInputDeviceManager;

class LockpickingMenu
{
public:
    char pad000[0x128];
    NiControllerSequence* pAnimA;      // +0x128
    NiControllerSequence* pSeqA;       // +0x130
    char pad138[0x8];
    NiControllerSequence* pAnimB;      // +0x140
    NiControllerSequence* pSeqB;       // +0x148
    NiControllerSequence* pAnimReset;  // +0x150
    char pad158[0x5c];
    bool bTutorialShown;               // +0x1b4
protected:
    void ResetLock();
    void OnAnimationFinished(NiControllerSequence* apAnimComplete);
};

void LockpickingMenu::OnAnimationFinished(NiControllerSequence* apAnimComplete)
{
    if (apAnimComplete == pAnimA)
    {
        pSeqA->Activate(0, true, 1.0f, 0.0f, 0, false);
        if (BSTSingletonSDMBase_pinstanceS_BSInputDeviceManager->QUsingGamepad())
            TutorialMenu::OpenTutorialMenu(kTutorialPad);
        else
            TutorialMenu::OpenTutorialMenu(kTutorialKbd);
        bTutorialShown = true;
    }
    else if (apAnimComplete == pAnimB)
    {
        pSeqB->Activate(0, true, 1.0f, 0.0f, 0, false);
    }
    else if (apAnimComplete == pAnimReset)
    {
        ResetLock();
    }
}
}   // namespace ns_LockpickingMenu_OnAnimationFinished

// @f4 0x14129ea50  game/interface/menus/LockpickingMenu.cpp:691
namespace ns_LockpickingMenu_RotateLockModel {
// src: RTTI / symbols in the executable
extern "C" void NiControllerSequence_SetPhase(void* self, float phase, bool immediate);
extern "C" void NiAVObject_Update(void* target, const void* request);
extern const float fLockMaxAngle_uValue_str;

struct NiControllerSequence
{
    char   pad[0x48];
    float  m_fBeginKeyTime;
    float  m_fEndKeyTime;
};
struct Forwarder
{
    char   pad[0x20];
    void*  target;
};
struct LockpickingMenu
{
    char       pad[0x130];
    NiControllerSequence*       pLockRotateAnim;
    char       pad2[0x168 - 0x138];
    Forwarder* hLockModel;
    void RotateLockModel(float angle);
};
struct Request
{
    float    f00;
    uint64_t f08;
    uint64_t f10;
    uint32_t f18;
};

void LockpickingMenu::RotateLockModel(float afAngle)
{
    if (!hLockModel || !hLockModel->target)
        return;
    NiControllerSequence* seq = pLockRotateAnim;
    Request UpdateData;
    *(float*)((char*)&UpdateData + 0x00) = 0.0f;
    *(uint64_t*)((char*)&UpdateData + 0x08) = 0;
    *(uint64_t*)((char*)&UpdateData + 0x10) = 1;
    *(uint32_t*)((char*)&UpdateData + 0x18) = 0;
    if (!seq)
        return;
    float ratio = afAngle / fLockMaxAngle_uValue_str;
    float phase = (seq->m_fEndKeyTime - seq->m_fBeginKeyTime) * ratio + seq->m_fBeginKeyTime;
    NiControllerSequence_SetPhase(seq, phase, false);
    NiAVObject_Update(hLockModel->target, &UpdateData);
}
}   // namespace ns_LockpickingMenu_RotateLockModel

// @f4 0x14129eb90  game/interface/menus/LockpickingMenu.cpp:768
namespace ns_LockpickingMenu_CheckForLockpickingCrime {
extern SettingT<GameSettingCollection> sLockpickingCaught;

class TESForm {
public:
  char formState[0x1a];
  unsigned char formType;
};
class TESBoundObject : public TESForm {};
class TESObjectCELL {
public:
  TESForm *GetOwner() const throw();
};
class DoorTeleportData {
public:
  TESObjectCELL *GetTeleportCell() throw();
};
class TESObjectREFR : public TESForm {
public:
  TESForm *GetOwner() const throw();
  DoorTeleportData *GetTeleport() const throw();
  char refState[0xe0 - sizeof(TESForm)];
  TESBoundObject *pObjectReference;
};
struct TESFaction {
  char pad[0xa0];
  unsigned short CrimeData_Crimevalues_iEscapeCrimeGold;
};
class Actor : public TESObjectREFR {
public:
  void TrespassAlarm(TESObjectREFR *apRef, TESForm *apOwnership, int aiCrime) throw();
};
class PlayerCharacter : public Actor {
public:
  void SetEscaping(bool abFlag, bool abEscaped) throw();
  char playerState[0xa28 - sizeof(Actor)];
  TESFaction *pPrison;
};
class ProcessLists {
public:
  int RequestHighestDetectionLevelAgainstActor(Actor *apActor, unsigned int &aruiLOSCount) throw();
};
class TBO_InstanceData {
public:
  virtual ~TBO_InstanceData();
  long refCount;
};
class BGSObjectInstance {
public:
  TESForm *object;
  TBO_InstanceData *instanceData;
  BGSObjectInstance(TESForm *, TBO_InstanceData *) throw();
  ~BGSObjectInstance() {
    TBO_InstanceData *p = instanceData;
    if (p && !_InterlockedDecrement(&p->refCount))
      delete p;
  }
};
class BGSEntryPoint {
public:
  enum ENTRY_POINT : int { kLockpickingCrimeChance = 0x56 };
  static bool HandleEntryPoint(ENTRY_POINT, Actor *, ...) throw();
};
namespace BSRandom {
float Float0To1() throw();
}
namespace SendHUDMessage {
void ShowHUDMessage(const char *apcMessageA, const char *apcSoundA, bool abThrottle, bool abWarning) throw();
}
int FormatTextBuffer(char *apDest, unsigned __int64 auiSize, const char *apFormat, ...) throw();

extern TESObjectREFR *LockpickingMenu_pLockTarget_S;
extern PlayerCharacter *pPlayer_2;
extern ProcessLists *BSTSingletonSDMBase_pinstanceS_ProcessLists;

class LockpickingMenu {
public:
  char menuState[0x1b5];
  bool bCrimeDetected;

protected:
  bool CheckForLockpickingCrime();
};

// src: PC_PDB_2019 0x14129eb90
bool LockpickingMenu::CheckForLockpickingCrime() {
  TESForm *pOwner = LockpickingMenu_pLockTarget_S->GetOwner();
  if (!pOwner && LockpickingMenu_pLockTarget_S->pObjectReference->formType == 0x20) {
    DoorTeleportData *pTeleport = LockpickingMenu_pLockTarget_S->GetTeleport();
    if (pTeleport) {
      TESObjectCELL *pCell = pTeleport->GetTeleportCell();
      if (pCell)
        pOwner = pCell->GetOwner();
    }
  }
  if (pOwner) {
    unsigned int uiLOSCount = 1;
    if (pOwner && BSTSingletonSDMBase_pinstanceS_ProcessLists->RequestHighestDetectionLevelAgainstActor(pPlayer_2, uiLOSCount) > 0) {
      float fchance = 1.0f;
      BGSObjectInstance lockInstance(LockpickingMenu_pLockTarget_S, 0);
      BGSEntryPoint::HandleEntryPoint(BGSEntryPoint::kLockpickingCrimeChance, pPlayer_2, &lockInstance, &fchance);
      if (!(BSRandom::Float0To1() >= fchance)) {
        PlayerCharacter *pPlayer = pPlayer_2;
        if (pPlayer->pPrison && pPlayer->pPrison->CrimeData_Crimevalues_iEscapeCrimeGold > 0) {
          pPlayer->SetEscaping(true, false);
        } else {
          pPlayer->TrespassAlarm(LockpickingMenu_pLockTarget_S, pOwner, -1);
          char strTemp[260];
          FormatTextBuffer(strTemp, 260, "%s", sLockpickingCaught.uValue.str);
          SendHUDMessage::ShowHUDMessage(strTemp, 0, true, true);
        }
        bCrimeDetected = true;
      }
    }
  }
  return bCrimeDetected;
}
}   // namespace ns_LockpickingMenu_CheckForLockpickingCrime

// @f4 0x14129ed50  game/interface/menus/LockpickingMenu.cpp:103
namespace ns_LocksPicked_QEventSource {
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
extern unsigned int S20_LockpickingMenu;
extern EventSource evtSource_LockpickingMenu;
void atexit_LocksPicked_anonymous_namespace_QEventSource_evtSource();
int atexit_atonexit(void (*apFunc)());
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* apThis);
void BSTArrayBase_ctor(BSTArrayBase* apThis);

inline void InitArray(Array* apArray)
{
	BSTArrayHeapAllocator_ctor(&apArray->kAlloc);
	BSTArrayBase_ctor(&apArray->kBase);
}

EventSource* LocksPicked_QEventSource()
{
	if (!(S20_LockpickingMenu & 1))
	{
		S20_LockpickingMenu |= 1;
		evtSource_LockpickingMenu.kLock.owningThread = 0;
		evtSource_LockpickingMenu.kLock.lockCount = 0;
		(void)evtSource_LockpickingMenu.kLock;
		InitArray(&evtSource_LockpickingMenu.kSinks);
		InitArray(&evtSource_LockpickingMenu.kPendingRegister);
		InitArray(&evtSource_LockpickingMenu.kPendingUnregister);
		evtSource_LockpickingMenu.ucNotifying = 0;
		atexit_atonexit(atexit_LocksPicked_anonymous_namespace_QEventSource_evtSource);
	}
	return &evtSource_LockpickingMenu;
}
}   // namespace ns_LocksPicked_QEventSource

// @f4 0x14129edf0  game/interface/menus/LockpickingMenu.cpp:120
namespace ns_LocksPicked_NotifyOfLockPicked {
// An empty tag object.
struct Event {
};
// Get the target.
void* LocksPicked_QEventSource();
void BSTEventSource_LocksPicked_Event_Notify(void* target, const Event& tag);

void LocksPicked_NotifyOfLockPicked()
{
    BSTEventSource_LocksPicked_Event_Notify(LocksPicked_QEventSource(), Event());
}
}   // namespace ns_LocksPicked_NotifyOfLockPicked

// @f4 0x14129ee30  bsmain/BSQueuedResourceCollection.h:216
namespace ns_LockpickingMenu_lambda_5e52271f_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* apList, void* apObject, unsigned int auiValue);

bool LockpickingMenu_lambda_5e52271f_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_BSAnimationDBData(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_LockpickingMenu_lambda_5e52271f_operator_call

// @f4 0x14129eeb0  bsmain/BSQueuedResourceCollection.h:216
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* apList, void* apObject, unsigned int auiValue);

bool LockpickingMenu_lambda_3e70bee1_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB + 0x200, *appObject, *apValue);
	return false;
}

// @f4 0x14129ef60  bsmain/BSQueuedResourceCollection.h:251
namespace ns_LockpickingMenu_lambda_cea219aa_operator_call {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

extern EntryManager* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, Entry* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool LockpickingMenu_lambda_cea219aa_operator_call(void* context, Entry** aHandle)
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
}   // namespace ns_LockpickingMenu_lambda_cea219aa_operator_call

// @f4 0x14129efb0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_LockpickingMenu_lambda_cea219aa_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool LockpickingMenu_lambda_cea219aa_helper_func_cdecl(ManagedObject* const& aHandle)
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
}   // namespace ns_LockpickingMenu_lambda_cea219aa_helper_func_cdecl

// @f4 0x14129f030  bsmain/BSQueuedResourceCollection.h:251
namespace ns_LockpickingMenu_lambda_c16bfc13_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool LockpickingMenu_lambda_c16bfc13_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_LockpickingMenu_lambda_c16bfc13_operator_call

// @f4 0x14129f050  bsmain/BSQueuedResourceCollection.h:251
namespace ns_LockpickingMenu_lambda_c16bfc13_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* owner, void* entry);

bool LockpickingMenu_lambda_c16bfc13_helper_func_cdecl(void* aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_LockpickingMenu_lambda_c16bfc13_helper_func_cdecl

// @f4 0x14129f100  bscore/bstarrayalg.h:197
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t Find_LocksPicked_Event_ArrayEqualFunctor(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}

// @f4 0x14129f150  bscore/bstarrayalg.h:220
namespace ns_Find_BSTEventSink_LocksPicked_Event {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t Find_BSTEventSink_LocksPicked_Event(PointerArray* arArray, void* const& arValue)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < arArray->size && index == -1; ++i) {
        if (arArray->elements[i] == arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTEventSink_LocksPicked_Event

// @f4 0x14129f1a0  bscore/bstarrayalg.h:305
namespace ns_IsInArray_LocksPicked_Event_ArrayEqualFunctor {
struct BSTEventSinkLocksPicked_Event;  // BSTEventSink<LocksPicked::Event>

// BSTArray<BSTEventSink<LocksPicked::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkLocksPicked_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<LocksPicked::Event>*, BSTEventSink<LocksPicked::Event>*>: tells whether two items are the same.
struct BSTEventSinkLocksPicked_EventEqualFunctor {
    bool operator()(const BSTEventSinkLocksPicked_Event* a, const BSTEventSinkLocksPicked_Event* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray(BSTEventSinkLocksPicked_EventPtrArray& arArray, BSTEventSinkLocksPicked_Event*& arValue, BSTEventSinkLocksPicked_EventEqualFunctor& arFunctor)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (arFunctor(static_cast<BSTEventSinkLocksPicked_Event**>(arArray.data)[i], arValue)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_LocksPicked_Event_ArrayEqualFunctor

// @f4 0x14129f200  bscore/bstarrayalg.h:310
namespace ns_IsInArray_BSTEventSink_LocksPicked_Event {
struct BSTEventSinkLocksPicked_Event;  // BSTEventSink<LocksPicked::Event>

// BSTArray<BSTEventSink<LocksPicked::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkLocksPicked_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray(BSTEventSinkLocksPicked_EventPtrArray& arArray, BSTEventSinkLocksPicked_Event*& arValue)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkLocksPicked_Event**>(arArray.data)[i] == arValue) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_BSTEventSink_LocksPicked_Event

// @f4 0x14129f260  bscore/BSTArray.inl:43
extern "C" {
void BSTArrayHeapAllocator_ctor(void* self);
void BSTArrayBase_ctor(void* self);
}

// BSTArray_BSTEventSink_LocksPicked_Event_BSTArrayHeapAllocator_ctor: construct the array allocator and base, then return it.
void* BSTArray_BSTEventSink_LocksPicked_Event_BSTArrayHeapAllocator_ctor(void* array)
{
    BSTArrayHeapAllocator_ctor(array);
    BSTArrayBase_ctor((char*)array + 0x10);
    return array;
}

// @f4 0x14129f2a0  bscore/bstevent.h:126
namespace ns_BSTEventSource_LocksPicked_Event_ctor {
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
struct LockedLists14129F2A0 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists14129F2A0();
};

// Starts unlocked with empty lists.
LockedLists14129F2A0::LockedLists14129F2A0() : flag(false)
{
}
}   // namespace ns_BSTEventSource_LocksPicked_Event_ctor

// @f4 0x14129f310  bsmenu/tmenufactory.h:39
namespace ns_TMenuFactory_LockpickingMenu_g_pLockpickingMenuNameA_ctor {
struct UI;
struct UIPool;
struct Menu;
struct Registration;
struct Argument;

extern UI* BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;
extern UIPool BSTSingletonSDMOpStaticBuffer_UI_QBuffer_cBuffer;
UI* UI_ctor(UIPool* pool);
Menu* TMenuFactory_LockpickingMenu_g_pLockpickingMenuNameA_CreateMenu(Argument* argument);
void UI_RegisterMenu(UI* ui, const char* name, Menu* (*create)(Argument*), Argument* argument);

// Registers the LockpickingMenu creator with the UI, creating the UI on first use.  src: STRING "LockpickingMenu"
Registration* TMenuFactory_LockpickingMenu_g_pLockpickingMenuNameA_ctor(Registration* registration, Argument* apfStaticUpdate)
{
    if (!BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer)
        BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer = UI_ctor(&BSTSingletonSDMOpStaticBuffer_UI_QBuffer_cBuffer);
    UI_RegisterMenu(BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer, "LockpickingMenu", TMenuFactory_LockpickingMenu_g_pLockpickingMenuNameA_CreateMenu, apfStaticUpdate);
    return registration;
}
}   // namespace ns_TMenuFactory_LockpickingMenu_g_pLockpickingMenuNameA_ctor

// @f4 0x14129f370  bscore/BSTArray.inl:155
namespace ns_BSTArray_BSTEventSink_LocksPicked_Event_BSTArrayHeapAllocator_dtor {
struct BSTEventSinkLocksPicked_Event;  // BSTEventSink<LocksPicked::Event>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<LocksPicked::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkLocksPicked_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_BSTEventSink_LocksPicked_Event_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkLocksPicked_EventPtrArray::BSTArray_BSTEventSink_LocksPicked_Event_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_BSTEventSink_LocksPicked_Event_BSTArrayHeapAllocator_dtor

// @f4 0x14129f3d0
namespace ns_BSTEventSource_LocksPicked_Event_dtor {
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// A BSTArray on the heap allocator.
struct HeapArray
{
    BSTArrayHeapAllocator allocator;  // 0x00
    BSTArrayBase base;                // 0x10
    uint32_t pad14;

    // Frees the storage and runs the base destructors.
    void Destroy()
    {
        if (allocator.data)
        {
            allocator.Deallocate();
            base.size = 0;
        }
        BSTArrayBase_dtor(&base);
        BSTArrayHeapAllocator_dtor(&allocator);
    }
};

struct ThreeArrays
{
    void* owner;        // 0x00
    HeapArray first;    // 0x08
    HeapArray second;   // 0x20
    HeapArray third;    // 0x38

    void BSTEventSource_LocksPicked_Event_dtor();
};

// Destructor: releases the arrays in reverse order of declaration.
void ThreeArrays::BSTEventSource_LocksPicked_Event_dtor()
{
    third.Destroy();
    second.Destroy();
    first.Destroy();
}
}   // namespace ns_BSTEventSource_LocksPicked_Event_dtor

// @f4 0x14129f4e0
extern "C" void LockpickingMenu_dtor(void *obj);

extern "C" AllocatorStub *Scaleform_Memory_pGlobalHeap;

struct ObjectStub
{
    // src: reasoned name - runs the base teardown and then, when the flag asks, returns the block to the global allocator.
    void *LockpickingMenu_scalar_deleting_dtor(unsigned int flag);
};

void *ObjectStub::LockpickingMenu_scalar_deleting_dtor(unsigned int flag)
{
    LockpickingMenu_dtor(this);

    if (flag & 1)
        Scaleform_Memory_pGlobalHeap->Free(this);

    return this;
}

// @f4 0x14129f520  bscore/BSTArray.inl:584
namespace ns_BSTArray_BSTEventSink_LocksPicked_Event_BSTArrayHeapAllocator_Add {
struct BSTEventSinkLocksPicked_Event;  // BSTEventSink<LocksPicked::Event>

// BSTArray<BSTEventSink<LocksPicked::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkLocksPicked_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(BSTEventSinkLocksPicked_Event* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkLocksPicked_EventPtrArray::Add(BSTEventSinkLocksPicked_Event* const& aValue)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkLocksPicked_Event*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkLocksPicked_Event**>(data)[index]) BSTEventSinkLocksPicked_Event*(aValue);
    }
    return index;
}
}   // namespace ns_BSTArray_BSTEventSink_LocksPicked_Event_BSTArrayHeapAllocator_Add

// @f4 0x14129f580  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_LocksPicked {
struct BSTEventSinkLocksPicked_Event;  // BSTEventSink<LocksPicked::Event>

// BSTArray<BSTEventSink<LocksPicked::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkLocksPicked_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkLocksPicked_EventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkLocksPicked_Event*));
}
}   // namespace ns_BSTArray_AddUninitialized_LocksPicked

// @f4 0x14129f5c0  bscore/BSTArray.inl:1188
namespace ns_BSTArray_BSTEventSink_LocksPicked_Event_BSTArrayHeapAllocator_Clear {
struct BSTEventSinkLocksPicked_Event;  // BSTEventSink<LocksPicked::Event>

// BSTArray<BSTEventSink<LocksPicked::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkLocksPicked_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkLocksPicked_EventPtrArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_BSTEventSink_LocksPicked_Event_BSTArrayHeapAllocator_Clear

// @f4 0x14129f670  bscore/BSTArray.inl:1452
namespace ns_BSTArray_DestructItems_LocksPicked {
// Does nothing (an empty override or callback).
void BSTArray_DestructItems_LocksPicked()
{
}
}   // namespace ns_BSTArray_DestructItems_LocksPicked

// @f4 0x14129f680  bsgraphics/BSGraphicsState.h:140
extern float real_3faaaaab;

bool BSGraphics_State_GetWideScreen(uint64_t self)
{
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(self + 0x78);
    const uint32_t value2 = *reinterpret_cast<const uint32_t*>(self + 0x7c);
    const float value3 = real_3faaaaab;
    return (static_cast<float>(static_cast<int64_t>(static_cast<uint64_t>(value1))) / static_cast<float>(static_cast<int64_t>(static_cast<uint64_t>(value2)))) > value3;
}

// @f4 0x14129f6b0  bscore/BSTArray.inl:1478
namespace ns_BSTArray_BSTEventSink_LocksPicked_Event_BSTArrayHeapAllocator_MoveItems {
struct BSTEventSinkLocksPicked_Event;  // BSTEventSink<LocksPicked::Event>

// BSTArray<BSTEventSink<LocksPicked::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkLocksPicked_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkLocksPicked_EventPtrArray::MoveItems(uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    BSTArrayBase::MoveItems(data, aiDestIndex, aiSrcIndex, aiCount, sizeof(BSTEventSinkLocksPicked_Event*));
}
}   // namespace ns_BSTArray_BSTEventSink_LocksPicked_Event_BSTArrayHeapAllocator_MoveItems

// @f4 0x14129f6e0  bscore/bstevent.h:207
namespace ns_BSTEventSource_LocksPicked_Event_Notify {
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

    void BSTEventSource_LocksPicked_Event_Notify(const UnknownEvent* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown::BSTEventSource_LocksPicked_Event_Notify(const UnknownEvent* arEvent)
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
}   // namespace ns_BSTEventSource_LocksPicked_Event_Notify

// @f4 0x14129fa00  bscore/bstevent.h:131
namespace ns_BSTEventSource_LocksPicked_Event_RegisterSink {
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
void BSTEventSource_LocksPicked_Event_RegisterSink(RegistrationLists* lists, void* pSink)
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
	lists->lock.Unlock();
}
}   // namespace ns_BSTEventSource_LocksPicked_Event_RegisterSink

// @f4 0x14129fbb0  bscore/BSTArray.inl:1146
void BSTArray_BSTEventSink_LocksPicked_Event_BSTArrayHeapAllocator_RemoveFast(void* storage, uint32_t first, uint32_t count)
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

// @f4 0x14129fc30  bscore/bstevent.h:166
namespace ns_BSTEventSource_LocksPicked_Event_UnregisterSink {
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

void BSTArray_BSTEventSink_LocksPicked_Event_BSTArrayHeapAllocator_RemoveFast(SinkArray* list, uint32_t index, uint32_t count);

// Removes a sink (or queues the removal while an event is being sent) and drops it from the pending additions.
void BSTEventSource_LocksPicked_Event_UnregisterSink(EventSinkLists* source, void* pSink)
{
    if (!pSink)
        return;
    BSSpinLock_Lock(&source->lock, 0);
    if (source->notifying > 0)
    {
        SinkArray* list = &source->pendingUnregisters;
        if (source->pendingUnregisters.Find(pSink) == 0xFFFFFFFF)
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
        uint32_t found = list->Find(pSink);
        if (found != 0xFFFFFFFF)
            BSTArray_BSTEventSink_LocksPicked_Event_BSTArrayHeapAllocator_RemoveFast(list, found, 1);
    }
    uint32_t index = source->pendingRegisters.Find(pSink);
    if (index != 0xFFFFFFFF)
        source->pendingRegisters.RemoveAt(index);
    source->lock.Unlock();
}
}   // namespace ns_BSTEventSource_LocksPicked_Event_UnregisterSink

// @f4 0x142acce90  bsmain/bspointerhandlemanager.h:615
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_LockpickingMenu {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_LockpickingMenu();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_LockpickingMenu() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_LockpickingMenu);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_LockpickingMenu

// @f4 0x142accec0  bsmain/bspointerhandlemanager.h:614
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_LockpickingMenu()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}

// @f4 0x142acced0  bscore/bstsingleton.h:138
union Pair { float f[2]; uint64_t q; };

extern Pair Scaleform_Render_Matrix3x4_float_Identity;
extern uint64_t Scaleform_Render_Matrix3x4_float_Identity_M_0_2;
extern Pair Scaleform_Render_Matrix3x4_float_Identity_M_1_0;
extern uint64_t Scaleform_Render_Matrix3x4_float_Identity_M_1_2;
extern uint64_t Scaleform_Render_Matrix3x4_float_Identity_M_2_0;
extern Pair Scaleform_Render_Matrix3x4_float_Identity_M_2_2;

void init_Scaleform_Render_Matrix3x4_float_Identity_LockpickingMenu()
{
    Scaleform_Render_Matrix3x4_float_Identity.q = 0;
    Scaleform_Render_Matrix3x4_float_Identity_M_1_0.q = 0;
    Scaleform_Render_Matrix3x4_float_Identity_M_2_2.q = 0;
    Scaleform_Render_Matrix3x4_float_Identity.f[0] = 1.0f;
    Scaleform_Render_Matrix3x4_float_Identity_M_1_0.f[1] = 1.0f;
    Scaleform_Render_Matrix3x4_float_Identity_M_2_2.f[0] = 1.0f;
    Scaleform_Render_Matrix3x4_float_Identity_M_0_2 = 0;
    Scaleform_Render_Matrix3x4_float_Identity_M_1_2 = 0;
    Scaleform_Render_Matrix3x4_float_Identity_M_2_0 = 0;
}

// @f4 0x142accf20  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_LockpickingMenu {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_LockpickingMenu();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_LockpickingMenu()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_LockpickingMenu);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_LockpickingMenu

// @f4 0x142accf30  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_LockpickingMenu {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_LockpickingMenu();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_LockpickingMenu()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_LockpickingMenu);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_LockpickingMenu

// @f4 0x142accf40  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_LockpickingMenu {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_LockpickingMenu();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_LockpickingMenu()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_LockpickingMenu);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_LockpickingMenu

// @f4 0x142accf50  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_LockpickingMenu {
void atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_LockpickingMenu();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_LockpickingMenu()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_LockpickingMenu);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_LockpickingMenu

// @f4 0x142accf60  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_LockpickingMenu {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_LockpickingMenu();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_LockpickingMenu()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_LockpickingMenu);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_LockpickingMenu

// @f4 0x142accf70  bsresource/bsresourcestreamer.h:162
void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_LockpickingMenu();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_LockpickingMenu()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_LockpickingMenu);
}

// @f4 0x142accf80  bscore/bscoremath.h:47
namespace ns_init_DEG_15_LockpickingMenu {
extern float DEG_1_LockpickingMenu;
extern float real_41700000;
extern float DEG_15_LockpickingMenu;

void init_DEG_15_LockpickingMenu()
{
	DEG_15_LockpickingMenu = real_41700000 * DEG_1_LockpickingMenu;
}
}   // namespace ns_init_DEG_15_LockpickingMenu

// @f4 0x142accfa0  bscore/bscoremath.h:44
namespace ns_init_DEG_1_LockpickingMenu {
extern float DEG_TO_RAD_LockpickingMenu;
extern float DEG_1_LockpickingMenu;

void init_DEG_1_LockpickingMenu()
{
    DEG_1_LockpickingMenu = DEG_TO_RAD_LockpickingMenu;
}
}   // namespace ns_init_DEG_1_LockpickingMenu

// @f4 0x142accfc0  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_LockpickingMenu[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_LockpickingMenu()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_LockpickingMenu, 0);
}

// @f4 0x142accfd0  bshavok/bhkconvert.h:58
namespace ns_init_bhkConvert_fBS2HkScaleSC_LockpickingMenu {
extern float fHk2BSScaleSC_LockpickingMenu;
extern float fBS2HkScaleSC_LockpickingMenu;

float init_bhkConvert_fBS2HkScaleSC_LockpickingMenu()
{
    fBS2HkScaleSC_LockpickingMenu = 1.0f / fHk2BSScaleSC_LockpickingMenu;
    return 1.0f / fHk2BSScaleSC_LockpickingMenu;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_LockpickingMenu

// @f4 0x142acd760  bspathfinding/MovementDefines.h:247
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_LockpickingMenu {
extern float DEG_15_LockpickingMenu;
extern float fMaxAngleToConsiderForwardC_LockpickingMenu;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_LockpickingMenu()
{
    fMaxAngleToConsiderForwardC_LockpickingMenu = DEG_15_LockpickingMenu;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_LockpickingMenu

// @f4 0x142acd8d0  bspathfinding/MovementDefines.h:205
namespace ns_init_Movement_Constants_fSmallAngleS_LockpickingMenu {
extern float DEG_1_LockpickingMenu;
extern float fSmallAngleS_LockpickingMenu;

void init_Movement_Constants_fSmallAngleS_LockpickingMenu()
{
    fSmallAngleS_LockpickingMenu = DEG_1_LockpickingMenu;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_LockpickingMenu

// @f4 0x142acd8f0  bspathfinding/MovementDefines.h:208
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_LockpickingMenu {
extern float DEG_1_LockpickingMenu;
extern float fSmallAngleSpeedS_LockpickingMenu;

void init_Movement_Constants_fSmallAngleSpeedS_LockpickingMenu()
{
    fSmallAngleSpeedS_LockpickingMenu = DEG_1_LockpickingMenu;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_LockpickingMenu

// @f4 0x142acd980  game/interface/menus/LockpickingMenu.cpp:57
extern void* BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;
extern char BSTSingletonSDMOpStaticBuffer_UI_QBuffer_cBuffer;
void* UI_ctor(const char* registry);
uint64_t UI_RegisterMenu(void* manager, const char* name, void* callback, int flags);
void TMenuFactory_LockpickingMenu_g_pLockpickingMenuNameA_CreateMenu();

uint64_t init_g_LockpickingMenuFactory()
{
    if (!BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer)
    {
        BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer = UI_ctor(&BSTSingletonSDMOpStaticBuffer_UI_QBuffer_cBuffer);
    }

    return UI_RegisterMenu(BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer, "LockpickingMenu", (void*)&TMenuFactory_LockpickingMenu_g_pLockpickingMenuNameA_CreateMenu, 0);
}

// @f4 0x142acd9c0  game/interface/menus/LockpickingMenu.cpp:130
namespace ns_init_strDebugMode {
class BSFixedString;

extern BSFixedString strDebugMode;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_strDebugMode();
extern int atexit_atonexit(void (*cleanup)());

void init_strDebugMode()
{
    BSFixedString_ctor_char(&strDebugMode, "DebugMode");
    atexit_atonexit(atexit_strDebugMode);
}
}   // namespace ns_init_strDebugMode

// @f4 0x142acd9f0  game/interface/menus/LockpickingMenu.cpp:129
namespace ns_init_strForceLock {
class BSFixedString;

extern BSFixedString strForceLock;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_strForceLock();
extern int atexit_atonexit(void (*cleanup)());

void init_strForceLock()
{
    BSFixedString_ctor_char(&strForceLock, "ForceLock");
    atexit_atonexit(atexit_strForceLock);
}
}   // namespace ns_init_strForceLock

// @f4 0x142acda20  game/interface/menus/LockpickingMenu.cpp:128
namespace ns_init_strRotateLock {
class BSFixedString;

extern BSFixedString strRotateLock;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_strRotateLock();
extern int atexit_atonexit(void (*cleanup)());

void init_strRotateLock()
{
    BSFixedString_ctor_char(&strRotateLock, "RotateLock");
    atexit_atonexit(atexit_strRotateLock);
}
}   // namespace ns_init_strRotateLock

// @f4 0x142acda50  game/interface/menus/LockpickingMenu.cpp:127
namespace ns_init_strRotatePick {
class BSFixedString;

extern BSFixedString strRotatePick;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_strRotatePick();
extern int atexit_atonexit(void (*cleanup)());

void init_strRotatePick()
{
    BSFixedString_ctor_char(&strRotatePick, "RotatePick");
    atexit_atonexit(atexit_strRotatePick);
}
}   // namespace ns_init_strRotatePick

// @f4 0x142acda80  bshavok/bhkconvert.h:61
namespace ns_init_bhkConvert_vBS2HkScaleSC_LockpickingMenu {
extern float fBS2HkScaleSC_LockpickingMenu;
extern float vBS2HkScaleSC_LockpickingMenu;
extern float vBS2HkScaleSC_m128_f32_1_LockpickingMenu;
extern float vBS2HkScaleSC_m128_f32_2_LockpickingMenu;

void init_bhkConvert_vBS2HkScaleSC_LockpickingMenu()
{
	vBS2HkScaleSC_LockpickingMenu = fBS2HkScaleSC_LockpickingMenu;
	vBS2HkScaleSC_m128_f32_1_LockpickingMenu = fBS2HkScaleSC_LockpickingMenu;
	vBS2HkScaleSC_m128_f32_2_LockpickingMenu = fBS2HkScaleSC_LockpickingMenu;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_LockpickingMenu

// @f4 0x142acdab0  bshavok/bhkconvert.h:55
namespace ns_init_bhkConvert_vHk2BSScaleSC_LockpickingMenu {
extern float fHk2BSScaleSC_LockpickingMenu;
extern float vHk2BSScaleSC_LockpickingMenu;
extern float vHk2BSScaleSC_m128_f32_1_LockpickingMenu;
extern float vHk2BSScaleSC_m128_f32_2_LockpickingMenu;

void init_bhkConvert_vHk2BSScaleSC_LockpickingMenu()
{
	vHk2BSScaleSC_LockpickingMenu = fHk2BSScaleSC_LockpickingMenu;
	vHk2BSScaleSC_m128_f32_1_LockpickingMenu = fHk2BSScaleSC_LockpickingMenu;
	vHk2BSScaleSC_m128_f32_2_LockpickingMenu = fHk2BSScaleSC_LockpickingMenu;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_LockpickingMenu

// @f4 0x142bf4090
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

// @f4 0x142bf40f0
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_LockpickingMenu()
{
}

// @f4 0x142bf4100
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_LockpickingMenu {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_LockpickingMenu()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_LockpickingMenu

// @f4 0x142bf4110
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_LockpickingMenu {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_LockpickingMenu()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_LockpickingMenu

// @f4 0x142bf4120
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_LockpickingMenu {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_LockpickingMenu()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_LockpickingMenu

// @f4 0x142bf4130
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_LockpickingMenu {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_LockpickingMenu()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_LockpickingMenu

// @f4 0x142bf4140
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_LockpickingMenu {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_LockpickingMenu()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_LockpickingMenu

// @f4 0x142bf4150
namespace ns_atexit_LocksPicked_anonymous_namespace_QEventSource_evtSource {
struct ElementArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

void BSTArray_DestructItems_LocksPicked(BSTArrayHeapAllocator* allocator, uint32_t first, uint32_t count);
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

extern ElementArray evtSource_pPendingUnregistersA_pBuffer_LockpickingMenu;
extern ElementArray evtSource_pPendingRegistersA_pBuffer_LockpickingMenu;
extern ElementArray evtSource_pSinksA_pBuffer_LockpickingMenu;

// Releases the elements and storage of an array, then runs its member destructors.
inline void DestroyArray(ElementArray* array) {
    if (array->allocator.data) {
        BSTArray_DestructItems_LocksPicked(&array->allocator, 0, array->base.size);
        array->allocator.Deallocate();
        array->base.size = 0;
    }
    BSTArrayBase_dtor(&array->base);
    BSTArrayHeapAllocator_dtor(&array->allocator);
}

// Exit-time teardown of three static arrays.
void atexit_LocksPicked_anonymous_namespace_QEventSource_evtSource() {
    DestroyArray(&evtSource_pPendingUnregistersA_pBuffer_LockpickingMenu);
    DestroyArray(&evtSource_pPendingRegistersA_pBuffer_LockpickingMenu);
    DestroyArray(&evtSource_pSinksA_pBuffer_LockpickingMenu);
}
}   // namespace ns_atexit_LocksPicked_anonymous_namespace_QEventSource_evtSource

// @f4 0x142bf4640


extern INISettingCollection* SettingT_INISettingCollection_pCollection;
extern void* fLockpickingBrightness;
extern unsigned char SettingT_INISettingCollection_vftable[];
void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "fLockpickingBrightness:Interface" (the key of the setting at fLockpickingBrightness)
void DestroyINISetting_fLockpickingBrightness_Interface()
{
	fLockpickingBrightness = SettingT_INISettingCollection_vftable;
	SettingT_INISettingCollection_InitCollection();
	SettingT_INISettingCollection_pCollection->Remove(reinterpret_cast<Setting*>(&fLockpickingBrightness));
	Setting_dtor(&fLockpickingBrightness);
}

// @f4 0x142bf4780
namespace ns_atexit_strDebugMode {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char strDebugMode;
void BSFixedString_dtor(void *object);

void atexit_strDebugMode() { BSFixedString_dtor(&strDebugMode); }
}   // namespace ns_atexit_strDebugMode

// @f4 0x142bf4790
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char strForceLock;
void BSFixedString_dtor(void *object);

void atexit_strForceLock() { BSFixedString_dtor(&strForceLock); }

// @f4 0x142bf47a0
namespace ns_atexit_strRotateLock {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char strRotateLock;
void BSFixedString_dtor(void *object);

void atexit_strRotateLock() { BSFixedString_dtor(&strRotateLock); }
}   // namespace ns_atexit_strRotateLock

// @f4 0x142bf47b0
namespace ns_atexit_strRotatePick {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char strRotatePick;
void BSFixedString_dtor(void *object);

void atexit_strRotatePick() { BSFixedString_dtor(&strRotatePick); }
}   // namespace ns_atexit_strRotatePick
