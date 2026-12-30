// Functions of game/interface/menus/MultiActivateMenu in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSIntrusiveRefCounted.h"
#include <memory>
#include <stdint.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <type_traits>
#include "BSFixedString.h"
#include "Setting.h"
#include <intrin.h>
#include <new>
#include "MemoryManager.h"
#include "shared/AllocatorStub.h"
#include "shared/BSTArrayIterator.h"
#include "shared/DynamicMemoryManagementPol.h"
#include "shared/HandleEntry.h"
#include "shared/HandleRefObject.h"
#include "shared/ManagedObject.h"
#include "shared/ReadWriteLock.h"
#include "shared/SourceStruct.h"
#include "BSTArray_inst.h"
#include "NiRefObject.h"
#include "shared/BSTValueRequestEvent.h"
#include "BSTEventSink.h"
#include "types/UI.h"
#include "types/UIMessageQueue.h"
#include "types/MultiActivateManager.h"
#include "types/IUIMessageData.h"
#include "types/PlayerControls.h"
#include "types/MultiActivateMenu.h"
#include "types/CompanionListener.h"
#include "enums/BSEventNotifyControl.h"
#include "enums/INPUT_EVENT_TYPE.h"
#include "enums/UI_MESSAGE_TYPE.h"
#include "enums/UserEvents.h"

// @f4 0x140b7a790  bsmain/BSModelDB.h:365
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* MultiActivateMenu_lambda_3763db3e_ctor(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}

// @f4 0x140b7a7b0  bsmain/BSModelDB.h:365
extern "C" void BSTSmartPointerPrivate_IfHelperDummy();

struct HolderStub
{
    void **current;
    void **slot;

    // src: reasoned name - picks the handler by whether the current entry and the new one are set, and stores the new
    // entry into the slot when the two picks agree.
    bool MultiActivateMenu_lambda_3763db3e_operator_call(void **item);
};

bool HolderStub::MultiActivateMenu_lambda_3763db3e_operator_call(void **item)
{
    void *existing = (*this->current == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;
    void *incoming = (*item == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;

    if (incoming == existing)
        *this->slot = item;

    return *this->slot == 0;
}

// @f4 0x140b7a7f0  bsmain/BSQueuedResourceCollection.h:216
// Copies the tracked counter into this cell and returns the cell.
unsigned int* MultiActivateMenu_lambda_3917b636_ctor(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}

// @f4 0x140b7a800  bsmain/BSQueuedResourceCollection.h:216
namespace ns_MultiActivateMenu_lambda_3917b636_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* apList, void* apObject, unsigned int auiValue);

bool MultiActivateMenu_lambda_3917b636_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_NiNode(BSTSingletonSDMBase_pinstanceS_BSModelDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_MultiActivateMenu_lambda_3917b636_operator_call

// @f4 0x140b7a850  bsmain/BSQueuedResourceCollection.h:251
namespace ns_MultiActivateMenu_lambda_4b841932_operator_call {
struct Asset
{
    void* vtable;
    uint32_t resourceMetadata;
    volatile uint32_t referenceState;
};

struct AssetRegistry
{
    void* registryState;
};

struct AssetManager
{
    std::aligned_storage<0x100, 8>::type managerState;
    AssetRegistry registry;
};

extern AssetManager* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(AssetRegistry* registry, Asset* asset);

bool MultiActivateMenu_lambda_4b841932_operator_call(const void*, Asset* const& aHandle)
{
    Asset* asset = aHandle;
    AssetManager* manager = BSTSingletonSDMBase_pinstanceS_BSModelDB;
    const uint32_t kindMask = 0x70000000u;
    const uint32_t kindStep = 0x10000000u;
    const uint32_t kind = asset->referenceState & kindMask;
    // The first two reference states can be registered.
    if (((kind - kindStep) & ~kindStep) == 0)
    {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(&manager->registry, asset);
        (void)asset->referenceState;
    }
    return true;
}
}   // namespace ns_MultiActivateMenu_lambda_4b841932_operator_call

// @f4 0x140b7abf0  game/interface/menus/MultiActivateMenu.cpp:119
namespace ns_MultiActivateManager_ProcessEvent_MenuOpenCloseEvent {


extern UI* BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;  // the UI singleton (modding community: UI::GetSingleton)


extern UIMessageQueue* BSTSingletonSDMBase_pinstanceS_UIMessageQueue;  // the UI message queue (modding community: UIMessageQueue::GetSingleton)

// src: reasoned layout from this function: the menu event (the menu's name first)
struct MenuOpenCloseEvent {
    const void* MenuName;   // 00 (a BSFixedString)
};

const BSFixedString& InterfaceStrings_QMultiActivateMenu();                 // the multi-activate menu's name
bool nsMultiActivateMenu_CanShowMenu();                                 // whether the menu stays up
void MultiActivateManager_ClearButtons(MultiActivateManager* manager);    // clears the manager's choices

// src: RTTI (slot 1 of MultiActivateManager's vtable, its event sink); the function's name is not known. For an
// event about another menu, unless the menu stays up, clears the choices and hides the open multi-activate menu
// (message 3). Continues the event chain (0).
uint32_t MultiActivateManager_ProcessEvent(MultiActivateManager* manager, const MenuOpenCloseEvent* arEvent)
{
    if (arEvent->MenuName != *reinterpret_cast<const void* const*>(&InterfaceStrings_QMultiActivateMenu()) && !nsMultiActivateMenu_CanShowMenu()) {
        MultiActivateManager_ClearButtons(manager);
        UI* ui = BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;
        if (ui->GetMenuOpen(InterfaceStrings_QMultiActivateMenu())) {
            UIMessageQueue* queue = BSTSingletonSDMBase_pinstanceS_UIMessageQueue;
            queue->AddMessage(InterfaceStrings_QMultiActivateMenu(), UIMT_HIDE);
        }
    }
    return Continue;
}
}   // namespace ns_MultiActivateManager_ProcessEvent_MenuOpenCloseEvent

// @f4 0x140b7b560  game/interface/menus/MultiActivateMenu.cpp:52
namespace ns_MultiActivateManager_ButtonInfo_ctor_MultiActivateMenu {
struct BSStringT
{
    char* data;
    uint16_t length;
    uint16_t maxLength;

    void Set(const char* text, uint32_t size);
};

struct ButtonInfo
{
    BSStringT name;
    void* spCallbackObj;
    uint32_t eButtonIndex;
    bool unk1C;

    ButtonInfo* MultiActivateManager_ButtonInfo_ctor_MultiActivateMenu();
};

ButtonInfo* ButtonInfo::MultiActivateManager_ButtonInfo_ctor_MultiActivateMenu()
{
    name.data = 0;
    name.length = 0;
    name.maxLength = 0;
    name.Set("", 0);
    spCallbackObj = 0;
    eButtonIndex = 4;
    unk1C = true;
    return this;
}
}   // namespace ns_MultiActivateManager_ButtonInfo_ctor_MultiActivateMenu

// @f4 0x140b7b5b0  game/interface/menus/MultiActivateMenu.cpp:61
namespace ns_MultiActivateManager_ButtonInfo_ctor_BUTTON_INDEX {
// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(void* array);
// BSTArrayHeapAllocator::BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_ctor(void* allocator);


// The empty string.  src: reasoned (.rdata)
extern const char str_empty[];

// A string that owns its characters.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
class BSStringT {
public:
    BSStringT() : data(0), length(0), capacity(0) { Set(str_empty, 0); }

    // BSStringT<char,-1,DynamicMemoryManagementPol>::Set  // src: modding community (Buffout 4 PDB)
    void Set(const char* text, uint64_t length);

    char* data;
    uint16_t length;
    uint16_t capacity;
};

namespace MultiActivateManager {
enum BUTTON_INDEX {
};
}

namespace MultiActivateManager {
// One button of a choice between several activations.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
class ButtonInfo {
public:
    ButtonInfo(BUTTON_INDEX index);

    BSStringT text;
    void* activation;
    BUTTON_INDEX index;
    bool enabled;
};

// src: modding community (Buffout 4 PDB)
ButtonInfo::ButtonInfo(BUTTON_INDEX index) : activation(0), index(index), enabled(true)
{
}
}
}   // namespace ns_MultiActivateManager_ButtonInfo_ctor_BUTTON_INDEX

// @f4 0x140b7b600  game/interface/menus/MultiActivateMenu.cpp:66
namespace ns_MultiActivateManager_ButtonInfo_operator_eq {
extern const char str_empty[];
extern "C" __declspec(dllimport) int __cdecl _stricmp(const char*, const char*);

struct MultiActivateManager {
    struct ButtonInfo {
        const char* TextStr_ptr;
        uint8_t pad08[8];
        void* spCallbackObj;
        uint32_t eButtonIndex;
        bool IsEnabled;
        uint8_t pad1D[3];

        bool operator==(ButtonInfo const& aOther) const;
    };
};

// src: PC_PDB_2019 0x140b7b600
bool MultiActivateManager::ButtonInfo::operator==(ButtonInfo const& aOther) const
{
    if (eButtonIndex == aOther.eButtonIndex)
    {
        const char* otherText = aOther.TextStr_ptr;
        const char* emptyText = str_empty;
        if (otherText)
            emptyText = otherText;

        const char* thisText = TextStr_ptr;
        const char* cmpText = str_empty;
        if (thisText)
            cmpText = thisText;

        int cmpResult = 0;
        if (emptyText)
            cmpResult = _stricmp(cmpText, emptyText);
        else if (thisText)
            cmpResult = 1;

        if (cmpResult == 0)
        {
            if (IsEnabled == aOther.IsEnabled)
            {
                if (spCallbackObj == aOther.spCallbackObj)
                {
                    return true;
                }
            }
        }
    }
    return false;
}
}   // namespace ns_MultiActivateManager_ButtonInfo_operator_eq

// @f4 0x140b7b690  game/interface/menus/MultiActivateMenu.cpp:252
namespace ns_MultiActivateManager_CopyOutButtonDataArray {
void BSReadWriteLock_LockForRead(ReadWriteLock* lock) throw();  // lock for reading
void BSReadWriteLock_UnlockRead(ReadWriteLock* lock);          // unlock after reading

// Holds a read lock for the lifetime of the scope.
struct ReadLockGuard {
    explicit ReadLockGuard(ReadWriteLock* lock) : lock(lock) { BSReadWriteLock_LockForRead(lock); }
    ~ReadLockGuard() { if (lock) BSReadWriteLock_UnlockRead(lock); }
    ReadWriteLock* lock;
};

struct MultiActivateManager {
    char pad00[0x14];
    ReadWriteLock lock;  // 14
    char pad1c[0x1c];
    char items[0x20];             // 38

    void MultiActivateManager_CopyOutButtonDataArray(void* argument);
};
// Work on the items with `argument`.
void BSTArray_CopyTo_MultiActivateManager(void* items, void* argument) throw();

// Run BSTArray_CopyTo_MultiActivateManager on the items under the read lock.
void MultiActivateManager::MultiActivateManager_CopyOutButtonDataArray(void* arOutButtonsA)
{
    ReadLockGuard guard(&lock);
    BSTArray_CopyTo_MultiActivateManager(items, arOutButtonsA);
}
}   // namespace ns_MultiActivateManager_CopyOutButtonDataArray

// @f4 0x140b7b950  game/interface/menus/MultiActivateMenu.cpp:290
namespace ns_MultiActivateMenu_dtor {
extern uint8_t MultiActivateMenu_vftable_SWFToCodeFunctionHandler;
extern uint8_t MultiActivateMenu_vftable_BSInputEventUser;
extern void* BSTSingletonSDMBase_pinstanceS_ControlMap;
extern void* BSTSingletonSDMBase_pinstanceS_PlayerControls;

void ControlMap_PopInputContext(void* object, int index);
void SendHUDMessage_PopHudMode(void* object);
void PlayerControls_SetCameraAutoRotation(void* object, float a, float b);
void GameMenuBase_dtor(void* object);

void* HUDMode_QDialogueMode();

struct MultiActivateMenu
{
    void* codeFunctionHandlerVtable;
    uint64_t unk08;
    void* inputEventUserVtable;
};

void MultiActivateMenu_dtor(MultiActivateMenu* self)
{
    self->codeFunctionHandlerVtable = &MultiActivateMenu_vftable_SWFToCodeFunctionHandler;
    self->inputEventUserVtable = &MultiActivateMenu_vftable_BSInputEventUser;

    void* global210 = BSTSingletonSDMBase_pinstanceS_ControlMap;
    if (global210 != 0)
        ControlMap_PopInputContext(global210, UserEvents::ICI_MULTI_ACTIVATE);

    void* created = HUDMode_QDialogueMode();
    SendHUDMessage_PopHudMode(created);

    void* global218 = BSTSingletonSDMBase_pinstanceS_PlayerControls;
    if (global218 != 0)
        PlayerControls_SetCameraAutoRotation(global218, 0.0f, 0.0f);

    return GameMenuBase_dtor(self);
}
}   // namespace ns_MultiActivateMenu_dtor

// @f4 0x140b7b9c0  game/interface/menus/MultiActivateMenu.cpp:305
namespace ns_MultiActivateMenu_ProcessMessage {
namespace Scaleform {
namespace GFx {
// A value passed between the game and its Scaleform movies (0x20 bytes).  src: PC_PDB_2019 (layout)
class Value {
public:
    enum ValueType {
        VT_DisplayObject = 10,
        VTC_TypeMask = 0x8f,
    };

    bool IsDisplayObject() const { return (Type & VTC_TypeMask) == VT_DisplayObject; }

    void* pObjectInterface;
    ValueType Type;
    union ValueUnion {
        void* pData;
    } mValue;
    unsigned __int64 DataAux;
};
}  // namespace GFx
}  // namespace Scaleform

// What a UI message asks of a menu.  src: PC_PDB_2019 (enum name); values src: modding community (CommonLibF4)
enum UI_MESSAGE_TYPE {
    kMessage_Show = 1,
    kMessage_Reshow = 2,
};

// What a menu did with a message.  src: PC_PDB_2019 (enum name); values src: modding community (CommonLibF4)
enum UI_MESSAGE_RESULTS {
    kMessageResult_Handled = 0,
};


// A message to a menu.  src: PC_PDB_2019 (class name and layout)
class UIMessage {
public:
    virtual ~UIMessage();
    virtual void Unknown08();
    // The message's data, if any.  src: PC_PDB_2019 (bound name)
    virtual IUIMessageData* QData();

    BSFixedString Menu;           // +08
    UI_MESSAGE_TYPE eType;        // +10
};

// Keeps the choices of an object with several activations.  src: PC_PDB_2019 (class name)
class MultiActivateManager {
public:
    // src: PC_PDB_2019 (bound name)
    void SetButtonData(Scaleform::GFx::Value& menuObj) const;
};
// The multi-activate manager.  src: PC_PDB_2019 (MultiActivateManager* pinstanceS)
extern MultiActivateManager* BSTSingletonSDMBase_pinstanceS_MultiActivateManager;

// The Scaleform callback side of a menu.  src: PC_PDB_2019 (class name and virtual order)
class SWFToCodeFunctionHandler {
public:
    virtual ~SWFToCodeFunctionHandler();
    virtual void Call(void* params);
    virtual void MapCodeObjectFunctions();
};

// A menu.  src: PC_PDB_2019 (class name and virtual order); layout src: modding community (CommonLibF4 IMenu)
class IMenu : public SWFToCodeFunctionHandler {
public:
    virtual UI_MESSAGE_RESULTS ProcessMessage(UIMessage& arMessage);
    uint8_t pad08[0x18];
    Scaleform::GFx::Value menuObj;    // +20
};

// The base of the game's menus.  src: PC_PDB_2019 (class name)
class GameMenuBase : public IMenu {
};

// The menu of an object's several activations.  src: PC_PDB_2019 (class name)
class MultiActivateMenu : public GameMenuBase {
public:
    virtual UI_MESSAGE_RESULTS ProcessMessage(UIMessage& arMessage);
};

// Handles a message to the multi-activate menu: opening or reopening it fills its buttons from the manager; other
// messages go to the base menu.
// src: PC_PDB_2019 0x140b7b9c0
UI_MESSAGE_RESULTS MultiActivateMenu::ProcessMessage(UIMessage& arMessage)
{
    UI_MESSAGE_RESULTS result = kMessageResult_Handled;
    switch (arMessage.eType) {
    case kMessage_Show:
    case kMessage_Reshow:
        if (menuObj.IsDisplayObject()) {
            BSTSingletonSDMBase_pinstanceS_MultiActivateManager->SetButtonData(menuObj);
        }
        break;
    default:
        result = IMenu::ProcessMessage(arMessage);
        break;
    }
    return result;
}
}   // namespace ns_MultiActivateMenu_ProcessMessage

// @f4 0x140b7ba10  game/interface/menus/MultiActivateMenu.cpp:326
void SWFToCodeFunctionHandler_MapCodeMethodToASFunction(void*, const char*, int);

void MultiActivateMenu_MapCodeObjectFunctions(void* apArg1)
{
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction(apArg1, "registerObjects", 0);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction(apArg1, "onButtonRelease", 1);
}

// @f4 0x140b7ba50  game/interface/menus/MultiActivateMenu.cpp:335
namespace ns_MultiActivateMenu_Call {
struct Value {
    char unknown0[8];
    unsigned Type;
    char unknown1[4];
    unsigned mValue_IValue;
};

struct Params {
    char unknown0[0x20];
    const Value* pArgs;
    unsigned ArgCount;
    char unknown1[4];
    unsigned command;
};

struct MultiActivateMenu;
extern MultiActivateMenu* BSTSingletonSDMBase_pinstanceS_MultiActivateManager;
void MultiActivateManager_OnButtonRelease(MultiActivateMenu*, unsigned);

struct MultiActivateMenu {
    void Call(const Params& request);
};

void MultiActivateMenu::Call(const Params& params)
{
    switch (params.command) {
    case 1:
        if (params.ArgCount == 1 && (params.pArgs->Type & 0x8f) == 4) {
            MultiActivateManager_OnButtonRelease(BSTSingletonSDMBase_pinstanceS_MultiActivateManager, params.pArgs->mValue_IValue);
        }
        break;
    }
}
}   // namespace ns_MultiActivateMenu_Call

// @f4 0x140b7ba90  game/interface/menus/MultiActivateMenu.cpp:368
namespace ns_MultiActivateMenu_ShouldHandleEvent {
struct InputEvent {
    char pad[0x10];
    int eEventType;
};
struct Owner;
struct Manager;

extern Manager* BSTSingletonSDMBase_pinstanceS_BSInputDeviceManager;
bool BSInputDeviceManager_QUsingGamepad(Manager* m);
bool IMenu_ShouldHandleEvent(Owner* o, InputEvent* e);

bool MultiActivateMenu_ShouldHandleEvent(Owner* self, InputEvent* apEvent) {
    if (apEvent->eEventType != IET_CURSOR_MOVE || BSInputDeviceManager_QUsingGamepad(BSTSingletonSDMBase_pinstanceS_BSInputDeviceManager)) {
        if (!IMenu_ShouldHandleEvent(self, apEvent))
            return false;
    }
    return true;
}
}   // namespace ns_MultiActivateMenu_ShouldHandleEvent

// @f4 0x140b7baf0  game/interface/menus/MultiActivateMenu.cpp:377
class CursorMoveEvent
{
public:
    char inputEventData[0x24];
    mutable int handled;
    char cursorEventData[0x10];
    int x;
    int y;
};



extern SettingT<INISettingCollection> bUseDialogueCursor;
extern SettingT<INISettingCollection> fDialogueScreenDivider;
extern SettingT<INISettingCollection> fDialogueScreenBottomDivider;
extern SettingT<INISettingCollection> fDialogueMaxCursorLookSpeed;
extern unsigned int BSGraphics_gState_uiScreenWidth; // Screen width.
extern unsigned int BSGraphics_gState_uiScreenHeight; // Screen height.
extern PlayerControls* BSTSingletonSDMBase_pinstanceS_PlayerControls;

// src: PC_PDB_2019 (shared symbol map)
void MultiActivateMenu::HandleEvent(const CursorMoveEvent* event)
{
    if (bUseDialogueCursor.uValue.b) {
        const unsigned int width = BSGraphics_gState_uiScreenWidth;
        const int sideBorder = static_cast<int>(width * fDialogueScreenDivider.uValue.f);
        const int x = event->x;
        float horizontal;
        if (x <= sideBorder) {
            horizontal = static_cast<float>(sideBorder - x) / static_cast<float>(sideBorder) * -1.0f;
        } else if (x >= static_cast<int>(width) - sideBorder) {
            horizontal = static_cast<float>(x - static_cast<int>(width) + sideBorder) / static_cast<float>(sideBorder);
        } else {
            horizontal = 0.0f;
        }

        const float horizontalSpeed = fDialogueMaxCursorLookSpeed.uValue.f * horizontal;
        const unsigned int height = BSGraphics_gState_uiScreenHeight;
        const int topBorder = static_cast<int>(height * fDialogueScreenDivider.uValue.f);
        const int bottomBorder = static_cast<int>(height * fDialogueScreenBottomDivider.uValue.f);
        float vertical;
        const int y = event->y;
        if (y <= topBorder) {
            vertical = static_cast<float>(topBorder - y) / static_cast<float>(topBorder);
        } else if (y >= static_cast<int>(height) - bottomBorder) {
            vertical = static_cast<float>(y - static_cast<int>(height) + bottomBorder) / static_cast<float>(bottomBorder) * -1.0f;
        } else {
            vertical = 0.0f;
        }
        BSTSingletonSDMBase_pinstanceS_PlayerControls->SetCameraAutoRotation(horizontalSpeed, fDialogueMaxCursorLookSpeed.uValue.f * vertical);
    } else {
        BSTSingletonSDMBase_pinstanceS_PlayerControls->SetCameraAutoRotation(0.0f, 0.0f);
    }
    event->handled = 1;
}

// @f4 0x140b7bc80  game/interface/menus/MultiActivateMenu.cpp:82
namespace ns_nsMultiActivateMenu_CanShowMenu {
extern "C" void* BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;
extern "C" void* InterfaceStrings_QDialogueMenu();
extern "C" void* InterfaceStrings_QVATSMenu();
extern "C" bool UI_GetMenuOpen_BSFixedString(void* a, void* b);

struct Cls {
    uint8_t unk00[0x1e0];
    uint32_t count1e0;
};

extern "C" bool nsMultiActivateMenu_CanShowMenu()
{
    Cls* obj = static_cast<Cls*>(BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer);
    if (!UI_GetMenuOpen_BSFixedString(obj, InterfaceStrings_QDialogueMenu())) {
        obj = static_cast<Cls*>(BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer);
        if (!UI_GetMenuOpen_BSFixedString(obj, InterfaceStrings_QVATSMenu())) {
            obj = static_cast<Cls*>(BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer);
            if (obj->count1e0 <= 0) {
                return true;
            }
        }
    }
    return false;
}
}   // namespace ns_nsMultiActivateMenu_CanShowMenu

// @f4 0x140b7bd00  bsmain/BSQueuedResourceCollection.h:216
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* apList, void* apObject, unsigned int auiValue);

bool MultiActivateMenu_lambda_23f757a2_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_BSAnimationDBData(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB + 0x200, *appObject, *apValue);
	return false;
}

// @f4 0x140b7bd80  bsmain/BSQueuedResourceCollection.h:216
namespace ns_MultiActivateMenu_lambda_27d1fb0e_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* apList, void* apObject, unsigned int auiValue);

bool MultiActivateMenu_lambda_27d1fb0e_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_MultiActivateMenu_lambda_27d1fb0e_operator_call

// @f4 0x140b7be10  bsmain/BSQueuedResourceCollection.h:251
namespace ns_MultiActivateMenu_lambda_cd6cdcbe_operator_call {
struct Item
{
    uint8_t  unk00[0x0C];
    volatile uint32_t flags; // 0x0C, bits 28-30: state
};

struct Manager
{
    uint8_t unk000[0x100];
    uint8_t queue[1]; // 0x100
};

extern Manager* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* queue, Item* item);

struct Visitor
{
    bool MultiActivateMenu_lambda_cd6cdcbe_operator_call(Item* const& item);
};

// Queues items in state 1 or 2; always asks to continue.
bool Visitor::MultiActivateMenu_lambda_cd6cdcbe_operator_call(Item* const& aHandle)
{
    Item* current = aHandle;
    Manager* manager = BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
    uint32_t state = current->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager->queue, current);
        current->flags; // read again and dropped in the original
    }
    return true;
}
}   // namespace ns_MultiActivateMenu_lambda_cd6cdcbe_operator_call

// @f4 0x140b7be60  bsmain/BSQueuedResourceCollection.h:251
namespace ns_MultiActivateMenu_lambda_cd6cdcbe_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool MultiActivateMenu_lambda_cd6cdcbe_helper_func_cdecl(ManagedObject* const& aHandle)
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
}   // namespace ns_MultiActivateMenu_lambda_cd6cdcbe_helper_func_cdecl

// @f4 0x140b7bee0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_MultiActivateMenu_lambda_a3ddd793_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool MultiActivateMenu_lambda_a3ddd793_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_MultiActivateMenu_lambda_a3ddd793_operator_call

// @f4 0x140b7bf00  bsmain/BSQueuedResourceCollection.h:251
namespace ns_MultiActivateMenu_lambda_a3ddd793_helper_func_cdecl {
struct EventSource;
struct EventSink;

extern EventSource* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(EventSource* source, EventSink* sink);

// Hands the sink to the global source; always succeeds.
bool MultiActivateMenu_lambda_a3ddd793_helper_func_cdecl(EventSink* aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_MultiActivateMenu_lambda_a3ddd793_helper_func_cdecl

// @f4 0x140b7bf80  bscore/BSTArray.inl:629
namespace ns_BSTArray_Add_ActivateChoiceListener {
struct ActivateChoiceListener {
    void* field_00;
    unsigned int uiRefCount;
};

struct RefPointer {
    RefPointer(ActivateChoiceListener* source) : object(source)
    {
        if (object) {
            _InterlockedIncrement(reinterpret_cast<long*>(&object->uiRefCount));
        }
    }
    ActivateChoiceListener* object;
};

struct RefArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends a reference-counted pointer to an array, taking a reference, and returns its index.
unsigned int BSTArray_Add_ActivateChoiceListener(RefArray* array, ActivateChoiceListener* aP0)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    unsigned int index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xFFFFFFFF) {
        new (&static_cast<RefPointer*>(array->allocator.data)[index]) RefPointer(aP0);
    }
    return index;
}
}   // namespace ns_BSTArray_Add_ActivateChoiceListener

// @f4 0x140b7bff0  bscore/BSTArray.inl:629
namespace ns_BSTArray_Add_CompanionListener {

struct RefPointer {
    RefPointer(CompanionListener* source) : object(source)
    {
        if (object) {
            _InterlockedIncrement(reinterpret_cast<long*>(&object->uiRefCount));
        }
    }
    CompanionListener* object;
};

struct RefArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends a reference-counted pointer to an array, taking a reference, and returns its index.
unsigned int BSTArray_Add_CompanionListener(RefArray* array, CompanionListener* aP0)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    unsigned int index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xFFFFFFFF) {
        new (&static_cast<RefPointer*>(array->allocator.data)[index]) RefPointer(aP0);
    }
    return index;
}
}   // namespace ns_BSTArray_Add_CompanionListener

// @f4 0x140b7c060  game/interface/UIUtils.h:86
namespace ns_UIUtils_ArraysEqual_MultiActivateManager {
extern "C" int (*imp_stricmp)(const char*, const char*);

struct ButtonInfo
{
    const char* name;
    uint64_t unk08;
    uint64_t unk10;
    uint32_t unk18;
    uint8_t unk1c;
};

struct ButtonArray
{
    uint32_t flags;
    uint32_t unk04;
    union
    {
        ButtonInfo* heapItems;
        ButtonInfo inlineItems[4];
    };
    uint32_t count;

    __forceinline const ButtonInfo* data() const
    {
        if (flags & 0x80000000u)
            return inlineItems;
        return heapItems;
    }
};

bool UIUtils_ArraysEqual_MultiActivateManager(const ButtonArray* arLHS, const ButtonArray* arRHS)
{
    uint32_t rightCount = arRHS->count;
    bool equal = arLHS->count == rightCount;
    uint32_t index = 0;

    while (equal && index < arLHS->count)
    {
        const ButtonInfo* rhsData = arRHS->data();
        const ButtonInfo* lhsData = arLHS->data();
        const ButtonInfo* rhsItem = rhsData + index;
        const ButtonInfo* lhsItem = lhsData + index;

        if (lhsItem->unk18 == rhsItem->unk18)
        {
            const char* rhsText = rhsItem->name ? rhsItem->name : "";
            const char* lhsText = lhsItem->name ? lhsItem->name : "";

            if (rhsText)
            {
                if ((*imp_stricmp)(lhsText, rhsText) != 0)
                    goto mismatch;
            }
            else
            {
                if (lhsItem->name != 0)
                    goto mismatch;
            }

            if (lhsItem->unk1c == rhsItem->unk1c && lhsItem->unk10 == rhsItem->unk10)
            {
                equal = true;
                goto next;
            }
        }

    mismatch:
        equal = false;

    next:
        ++index;
    }

    return equal;
}
}   // namespace ns_UIUtils_ArraysEqual_MultiActivateManager

// @f4 0x140b7c270  bscore/BSTArray.inl:166
namespace ns_BSTArray_CopyTo_MultiActivateManager {
// src: PC_PDB_2019 0x140b7c270


template <class CharT, int N, class Policy>
class BSStringT : public Policy {
public:
    bool Set(const CharT* apString, unsigned __int64 auiLength);
    const CharT* c_str() const { return pString ? pString : ""; }
    BSStringT& operator=(const BSStringT& arString) {
        Set(arString.c_str(), 0);
        return *this;
    }

    CharT* pString;
    unsigned short usLength;
    unsigned short usMaxLength;
};

template <class T>
class NiPointer {
public:
    NiPointer& operator=(const NiPointer& arPointer) {
        if (arPointer.pObject != pObject) {
            T* pOld = pObject;
            T* pNew = arPointer.pObject;
            if (pNew) _InterlockedIncrement((long*)&pNew->m_uiRefCount);
            pObject = pNew;
            if (pOld && !_InterlockedDecrement((long*)&pOld->m_uiRefCount)) delete pOld;
        }
        return *this;
    }

    T* pObject;
};

namespace MultiActivateManager {
    struct ButtonInfo {
        BSStringT<char, -1, DynamicMemoryManagementPol> sText;
        NiPointer<NiRefObject> spObject;
        unsigned int uiIndex;
        bool bEnabled;
    };
}

template <unsigned int SIZE>
class BSTSmallArrayHeapAllocator {
public:
    void* QBuffer() { return bLocal ? LocalBuffer : pHeapBuffer; }
    const void* QBuffer() const { return bLocal ? LocalBuffer : pHeapBuffer; }

    unsigned int uiCapacity : 31;
    unsigned int bLocal : 1;
    union {
        void* pHeapBuffer;
        char LocalBuffer[SIZE];
    };
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    typedef const T* const_iterator;

    const_iterator begin() const { if (!size) return 0; return (const T*)this->QBuffer(); }
    const_iterator end() const { if (!size) return 0; return (const T*)this->QBuffer() + size; }
    T& operator[](uint32_t auiIndex) { return ((T*)this->QBuffer())[auiIndex]; }

    bool SetSize(uint32_t auiSize);
    uint32_t Add(const T& arItem);

    template <class T2, class A2>
    bool CopyTo(BSTArray<T2, A2>& arDestArray) const;
};

template <class T, class Allocator>
template <class T2, class A2>
bool BSTArray<T, Allocator>::CopyTo(BSTArray<T2, A2>& arDestArray) const {
    bool bResult = false;
    if (arDestArray.size >= size) {
        uint32_t i = 0;
        for (const T& arItem : *this)
            arDestArray[i++] = arItem;
        arDestArray.SetSize(size);
        bResult = true;
    } else {
        const uint32_t uiCapacity = arDestArray.uiCapacity;
        if (uiCapacity >= size ||
            arDestArray.SetAllocSize(BSTArrayAllocatorFunctor<A2>(&arDestArray), uiCapacity, size, sizeof(T2))) {
            const uint32_t uiDestSize = arDestArray.size;
            uint32_t i = 0;
            for (const T& arItem : *this) {
                if (i < uiDestSize)
                    arDestArray[i++] = arItem;
                else
                    arDestArray.Add(arItem);
            }
            bResult = true;
        }
    }
    return bResult;
}

template bool BSTArray<MultiActivateManager::ButtonInfo, BSTSmallArrayHeapAllocator<128> >::CopyTo<MultiActivateManager::ButtonInfo, BSTSmallArrayHeapAllocator<128> >(BSTArray<MultiActivateManager::ButtonInfo, BSTSmallArrayHeapAllocator<128> >& arDestArray) const;
}   // namespace ns_BSTArray_CopyTo_MultiActivateManager

// @f4 0x140b7c480  bscore/BSTGlobalEvent.h:86
namespace ns_BSTGlobalEvent_Notify_MultiActivateUseRolloverEvent {
struct Manager {
    char pad00[0x10];
    char items[1];  // 10
};

struct Source {
    char pad00[0x10];
    char data[1];   // 10
};

// The lazily created manager, the source it is built from, and the creator.
extern Manager* BSTSingletonSDMBase_pinstanceS_EventSource_MultiActivateUseRolloverEvent;
extern Source* BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer;
extern char BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_MultiActivateUseRolloverEvent[];
Manager* BSTGlobalEvent_EventSource_MultiActivateUseRolloverEvent_ctor(void* storage, void* source);
void BSTEventSource_MultiActivateUseRolloverEvent_Notify(void* items, void* item);

// Add `item` to the manager, creating the manager on first use.
void BSTGlobalEvent_Notify_MultiActivateUseRolloverEvent(void* arEvent)
{
    Manager* manager = BSTSingletonSDMBase_pinstanceS_EventSource_MultiActivateUseRolloverEvent;
    if (manager == NULL)
    {
        manager = BSTGlobalEvent_EventSource_MultiActivateUseRolloverEvent_ctor(BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_MultiActivateUseRolloverEvent, BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer->data);
        BSTSingletonSDMBase_pinstanceS_EventSource_MultiActivateUseRolloverEvent = manager;
    }
    BSTEventSource_MultiActivateUseRolloverEvent_Notify(manager->items, arEvent);
}
}   // namespace ns_BSTGlobalEvent_Notify_MultiActivateUseRolloverEvent

// @f4 0x140b7c5b0  bscore/BSTArray.inl:43
namespace ns_BSTArray_ctor_BGSEntryPointFunctionDataActivateChoice {
void BSTArrayBase_ctor(void*);

void* BSTArray_ctor_BGSEntryPointFunctionDataActivateChoice(void* apArg1)
{
    *reinterpret_cast<int32_t*>(apArg1) = 0x80000000;
    BSTArrayBase_ctor(reinterpret_cast<uint8_t*>(apArg1) + 0x28);
    return apArg1;
}
}   // namespace ns_BSTArray_ctor_BGSEntryPointFunctionDataActivateChoice

// @f4 0x140b7c5e0  bscore/BSTArray.inl:43
namespace ns_BSTArray_ctor_IMultiActivateUser {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_IMultiActivateUser(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_ctor_IMultiActivateUser

// @f4 0x140b7c710  bscore/BSTSmallArray.inl:129
namespace ns_BSTSmallArray_BGSEntryPointFunctionDataActivateChoice_4_ctor {
void BSTArrayBase_ctor(void*);

void* BSTSmallArray_BGSEntryPointFunctionDataActivateChoice_4_ctor(void* apArg1)
{
    *reinterpret_cast<int32_t*>(apArg1) = 0x80000000;
    BSTArrayBase_ctor(reinterpret_cast<uint8_t*>(apArg1) + 0x28);
    return apArg1;
}
}   // namespace ns_BSTSmallArray_BGSEntryPointFunctionDataActivateChoice_4_ctor

// @f4 0x140b7c780  bscore/BSTValueEvent.h:332
namespace ns_BSTValueEventSource_CompanionMenuEnabled_ctor {
// The event type the source holds.  src: RTTI
class CompanionMenuEnabled {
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

extern EventHub* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_CompanionMenuEnabled;
extern char BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_CompanionMenuEnabled;
extern HubKey* BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer;
EventHub* BSTGlobalEvent_EventSource_ctor_CompanionMenuEnabled(void* storage, void* key);
void BSTEventSource_BSTValueRequestEvent_CompanionMenuEnabled_RegisterSink(void* dispatcher, void* sink);

// An event source that remembers the last value it sent.  src: RTTI
template <class T>
class BSTValueEventSource {
public:
    BSTValueEventSource(const T& initial);
    virtual void Notify();

    OptionalValue<T> current;
    SourceLock lock;
};

void BSTValueEventSource_CompanionMenuEnabled_BroadcastEvent(BSTValueEventSource<CompanionMenuEnabled>* source);

// Starts holding the initial value, registers with the hub's dispatcher and sends the value.
template <>
BSTValueEventSource<CompanionMenuEnabled>::BSTValueEventSource(const CompanionMenuEnabled& initial)
    : current(initial)
{
    if (!BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_CompanionMenuEnabled)
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_CompanionMenuEnabled = BSTGlobalEvent_EventSource_ctor_CompanionMenuEnabled(&BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_CompanionMenuEnabled, BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer->key);
    BSTEventSource_BSTValueRequestEvent_CompanionMenuEnabled_RegisterSink(BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_CompanionMenuEnabled->dispatcher, this);
    BSTValueEventSource_CompanionMenuEnabled_BroadcastEvent(this);
}
}   // namespace ns_BSTValueEventSource_CompanionMenuEnabled_ctor

// @f4 0x140b7c800  bscore/BSTValueEvent.h:323
namespace ns_BSTValueEventSource_MultiActivateUseRolloverEvent_ctor {
// src: PC_PDB_2019 0x140b7c800
// BSTValueEventSource<MultiActivateUseRolloverEvent>::BSTValueEventSource (Game/Interface/Menus/MultiActivateMenu.cpp):
// starts with no value, listens for value requests on the global event source of
// BSTValueRequestEvent<MultiActivateUseRolloverEvent> (created on first use) and broadcasts its (empty) value.

enum MultiActivateRolloverMode
{
};

// src: PC_PDB_2019 (MultiActivateUseRolloverEvent)
class MultiActivateUseRolloverEvent
{
};



// src: PC_PDB_2019 (BSTEventSource<T>, reduced)
template <class T>
class BSTEventSource
{
public:
    void RegisterSink(BSTEventSink<T>* apSink) throw();
};

// src: PC_PDB_2019 (BSTOptional<T>)
template <class T>
class BSTOptional
{
public:
    BSTOptional() : bHasValue(false) {}

    T Value;          // 00
    bool bHasValue;   // 04
};

// src: PC_PDB_2019 (BSTGlobalEvent, reduced)
class BSTGlobalEvent
{
public:
    struct EventSourceList
    {
        void* pData;
    };

    template <class T>
    class EventSource
    {
    public:
        EventSource(void* apEventSources) throw();

        static EventSource* GetSingleton();

        char unk00[0x10];
        BSTEventSource<T> Source;   // 10
    };

    char unk00[0x10];
    EventSourceList EventSources;   // 10
};

extern BSTGlobalEvent* BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer;   // BSTGlobalEvent::pinstanceS
extern BSTGlobalEvent::EventSource<BSTValueRequestEvent<MultiActivateUseRolloverEvent> >* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_MultiActivateUseRolloverEvent;   // its pinstanceS
extern char BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_MultiActivateUseRolloverEvent[];   // its cBuffer (the singleton lives in this static buffer)

template <>
inline BSTGlobalEvent::EventSource<BSTValueRequestEvent<MultiActivateUseRolloverEvent> >*
BSTGlobalEvent::EventSource<BSTValueRequestEvent<MultiActivateUseRolloverEvent> >::GetSingleton()
{
    if (!BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_MultiActivateUseRolloverEvent) {
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_MultiActivateUseRolloverEvent = new (BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_MultiActivateUseRolloverEvent) EventSource(&BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer->EventSources);
    }
    return BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_MultiActivateUseRolloverEvent;
}

// BSSpinLock as the game constructs it (its inline constructor clears both fields; include/BSSpinLock.h has no
// constructor, so it is supplied here by a derived type with the same layout).
struct ConstructedSpinLock : public BSSpinLock
{
    ConstructedSpinLock()
    {
        owningThread = 0;
        lockCount = 0;
    }
};

template <class T>
class BSTValueEventSource : public BSTEventSink<BSTValueRequestEvent<T> >
{
public:
    BSTValueEventSource();

    void BroadcastEvent() throw();

    BSTOptional<MultiActivateRolloverMode> OptionalValue;   // 08
    ConstructedSpinLock DataLock;                           // 10
};

template <class T>
BSTValueEventSource<T>::BSTValueEventSource()
{
    BSTGlobalEvent::EventSource<BSTValueRequestEvent<T> >::GetSingleton()->Source.RegisterSink(this);
    BroadcastEvent();
}

template BSTValueEventSource<MultiActivateUseRolloverEvent>::BSTValueEventSource();
}   // namespace ns_BSTValueEventSource_MultiActivateUseRolloverEvent_ctor

// @f4 0x140b7c870  bsmenu/tmenufactory.h:39
namespace ns_TMenuFactory_MultiActivateMenu_g_pMultiActivateMenuNameA_ctor {
struct UI;
struct UIPool;
struct Menu;
struct Registration;
struct Argument;

extern UI* BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;
extern UIPool BSTSingletonSDMOpStaticBuffer_UI_QBuffer_cBuffer;
UI* UI_ctor(UIPool* pool);
Menu* TMenuFactory_MultiActivateMenu_g_pMultiActivateMenuNameA_CreateMenu(Argument* argument);
void UI_RegisterMenu(UI* ui, const char* name, Menu* (*create)(Argument*), Argument* argument);

// Registers the MultiActivateMenu creator with the UI, creating the UI on first use.  src: STRING "MultiActivateMenu"
Registration* TMenuFactory_MultiActivateMenu_g_pMultiActivateMenuNameA_ctor(Registration* registration, Argument* apfStaticUpdate)
{
    if (!BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer)
        BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer = UI_ctor(&BSTSingletonSDMOpStaticBuffer_UI_QBuffer_cBuffer);
    UI_RegisterMenu(BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer, "MultiActivateMenu", TMenuFactory_MultiActivateMenu_g_pMultiActivateMenuNameA_CreateMenu, apfStaticUpdate);
    return registration;
}
}   // namespace ns_TMenuFactory_MultiActivateMenu_g_pMultiActivateMenuNameA_ctor

// @f4 0x140b7c8d0  game/ai/ActivateChoiceListener.h:26
namespace ns_ActivateChoiceListener_ctor {
struct Member38
{
	char data[0x8];
};

struct ActivateChoiceListener
{
	void** pVtable;
	volatile unsigned int u8;
	char pad0c[0x4];
	volatile unsigned int u10;
	char pad14[0x24];
	Member38 k38;
	volatile unsigned int u40;
};
extern void* ActivateChoiceListener_vftable[];
void BSTArrayBase_ctor(void* apThis);

ActivateChoiceListener* ActivateChoiceListener_ctor(ActivateChoiceListener* apThis)
{
	apThis->u8 = 0;
	apThis->pVtable = ActivateChoiceListener_vftable;
	apThis->u10 = 0x80000000;
	BSTArrayBase_ctor(&apThis->k38);
	apThis->u40 = 0;
	return apThis;
}
}   // namespace ns_ActivateChoiceListener_ctor

// @f4 0x140b7c9e0  bscore/BSTArray.inl:155
namespace ns_BSTArray_dtor_BGSEntryPointFunctionDataActivateChoice {
struct Object
{
    uint32_t flags;
    uint8_t unknown004[0x4];
    void* pointer;
    uint8_t unknown010[0x18];
    uint32_t value;
};

void BSTSmallArrayHeapAllocatorCore_Deallocate(Object* object);
void BSTArrayBase_dtor(uint32_t* value);

void BSTArray_dtor_BGSEntryPointFunctionDataActivateChoice(Object* object)
{
    void* target = (object->flags & 0x80000000) != 0 ? (void*)&object->pointer : object->pointer;
    if (target != NULL)
    {
        BSTSmallArrayHeapAllocatorCore_Deallocate(object);
        object->value = 0;
    }
    BSTArrayBase_dtor(&object->value);
}
}   // namespace ns_BSTArray_dtor_BGSEntryPointFunctionDataActivateChoice

// @f4 0x140b7ca20  bscore/BSTArray.inl:155
namespace ns_BSTArray_dtor_IMultiActivateUser {
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// An object kept alive by an intrusive reference count.
struct IMultiActivateUser {
    virtual ~IMultiActivateUser();

    long uiRefCount;  // 08
};

// A BSTArray of reference-counted pointers.
struct RefCountedItemArray {
    BSTArrayHeapAllocator allocator;  // 00
    BSTArrayBase base;                // 10
};

void BSTArray_dtor_IMultiActivateUser(RefCountedItemArray* array)
{
    IMultiActivateUser** items = static_cast<IMultiActivateUser**>(array->allocator.data);
    if (items) {
        uint32_t count = array->base.size;
        if (count) {
            for (uint64_t i = count; i != 0; --i) {
                IMultiActivateUser* item = *items;
                if (item && _InterlockedDecrement(&item->uiRefCount) == 0) {
                    delete item;
                }
                ++items;
            }
        }
        array->allocator.Deallocate();
        array->base.size = 0;
    }
    BSTArrayBase_dtor(&array->base);
    BSTArrayHeapAllocator_dtor(&array->allocator);
}
}   // namespace ns_BSTArray_dtor_IMultiActivateUser

// @f4 0x140b7cb60
namespace ns_BSTSmallArray_BGSEntryPointFunctionDataActivateChoice_4_dtor {
// BSTSmallArray_BGSEntryPointFunctionDataActivateChoice_4_dtor: the destructor body of a small array: frees its block and zeroes the count if it has one, then destroys the BSTArrayBase part (BSTArrayBase_dtor).
// src: reasoned (the shape of BSTArray with a small-array allocator; BSTArrayBase from the shared header)

// The allocator: bit 31 of its word says the inline buffer is in use; otherwise +0x08 holds the heap block.
struct SmallArrayAllocator {
    void* Data() { return (flags & 0x80000000) ? &local : heap; }
    void  BSTSmallArrayHeapAllocatorCore_Deallocate();  // frees the block

    uint32_t flags;  // 00
    uint32_t unk04;  // 04
    union {
        void*    heap;   // 08
        uint64_t local;  // 08, the start of the inline buffer
    };
    uint64_t buffer10;  // 10
    uint64_t buffer18;  // 18
    uint64_t buffer20;  // 20
};

void BSTArrayBase_dtor(BSTArrayBase* a_base);  // BSTArrayBase's destructor

struct SmallArray {
    void BSTSmallArray_BGSEntryPointFunctionDataActivateChoice_4_dtor();

    SmallArrayAllocator allocator;  // 00
    BSTArrayBase              base;       // 28
};

void SmallArray::BSTSmallArray_BGSEntryPointFunctionDataActivateChoice_4_dtor()
{
    if (allocator.Data()) {
        allocator.BSTSmallArrayHeapAllocatorCore_Deallocate();
        base.size = 0;
    }
    BSTArrayBase_dtor(&base);
}
}   // namespace ns_BSTSmallArray_BGSEntryPointFunctionDataActivateChoice_4_dtor

// @f4 0x140b7cbb0  bscore/BSTValueEvent.h:343
namespace ns_BSTValueEventSource_CompanionMenuEnabled_dtor {
extern "C" void* BSTValueEventSource_CompanionMenuEnabled_vftable[];
extern "C" void* BSTEventSink_BSTValueRequestEvent_CompanionMenuEnabled_vftable[];
extern "C" uint8_t* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_CompanionMenuEnabled;
extern "C" void BSTEventSource_BSTValueRequestEvent_CompanionMenuEnabled_UnregisterSink(void* mgr, void* sink);
extern "C" void BSSpinLock_Lock(BSSpinLock* lock, uint32_t arg);
extern "C" void BSTValueEventSource_CompanionMenuEnabled_BroadcastEvent(void* self);

struct AutoSpinLock {
    BSSpinLock* lock;
    AutoSpinLock(BSSpinLock* l) : lock(l) {
        BSSpinLock_Lock(l, 0);
    }
    ~AutoSpinLock() {
        if (lock) {
            uint32_t old = lock->lockCount;
            uint32_t next = old - 1;
            if (next == 0) {
                lock->owningThread = next;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, next, old);
            } else {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }
};

struct FlagWrap {
    uint8_t val;
    ~FlagWrap() {
        if (val) val = 0;
    }
};

struct EventSink {
    void* vtbl;
    ~EventSink() {
        vtbl = BSTEventSink_BSTValueRequestEvent_CompanionMenuEnabled_vftable;
    }
};

struct EventSource : EventSink {
    uint8_t pad08[0x1];
    FlagWrap flag28;
    uint8_t padMid[0x2];
    BSSpinLock lock;

    ~EventSource();
};

// Unregisters and clears the VCompanionMenuEnabled value event source under spin-lock.
// src: reasoned name
EventSource::~EventSource()
{
    vtbl = BSTValueEventSource_CompanionMenuEnabled_vftable;
    if (BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_CompanionMenuEnabled) {
        BSTEventSource_BSTValueRequestEvent_CompanionMenuEnabled_UnregisterSink(BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_CompanionMenuEnabled + 0x10, this);
    }
    {
        AutoSpinLock guard(&lock);
        if (flag28.val) flag28.val = 0;
        BSTValueEventSource_CompanionMenuEnabled_BroadcastEvent(this);
    }
}
}   // namespace ns_BSTValueEventSource_CompanionMenuEnabled_dtor

// @f4 0x140b7cc40  bscore/BSTValueEvent.h:343
namespace ns_BSTValueEventSource_MultiActivateUseRolloverEvent_dtor {
extern "C" void* BSTValueEventSource_MultiActivateUseRolloverEvent_vftable[];
extern "C" void* BSTEventSink_BSTValueRequestEvent_MultiActivateUseRolloverEvent_vftable[];
extern "C" uint8_t* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_MultiActivateUseRolloverEvent;
extern "C" void BSTEventSource_UnregisterSink_MultiActivateUseRolloverEvent(void* mgr, void* sink);
extern "C" void BSSpinLock_Lock(BSSpinLock* lock, uint32_t arg);
extern "C" void BSTValueEventSource_MultiActivateUseRolloverEvent_BroadcastEvent(void* self);

struct AutoSpinLock {
    BSSpinLock* lock;
    AutoSpinLock(BSSpinLock* l) : lock(l) {
        BSSpinLock_Lock(l, 0);
    }
    ~AutoSpinLock() {
        if (lock) {
            uint32_t old = lock->lockCount;
            uint32_t next = old - 1;
            if (next == 0) {
                lock->owningThread = next;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, next, old);
            } else {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }
};

struct FlagWrap {
    uint8_t val;
    ~FlagWrap() {
        if (val) val = 0;
    }
};

struct EventSink {
    void* vtbl;
    ~EventSink() {
        vtbl = BSTEventSink_BSTValueRequestEvent_MultiActivateUseRolloverEvent_vftable;
    }
};

struct EventSource : EventSink {
    uint8_t pad08[0x4];
    FlagWrap flag28;
    uint8_t padMid[0x3];
    BSSpinLock lock;

    ~EventSource();
};

// Unregisters and clears the VMultiActivateUseRolloverEvent value event source under spin-lock.
// src: reasoned name
EventSource::~EventSource()
{
    vtbl = BSTValueEventSource_MultiActivateUseRolloverEvent_vftable;
    if (BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_MultiActivateUseRolloverEvent) {
        BSTEventSource_UnregisterSink_MultiActivateUseRolloverEvent(BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_MultiActivateUseRolloverEvent + 0x10, this);
    }
    {
        AutoSpinLock guard(&lock);
        if (flag28.val) flag28.val = 0;
        BSTValueEventSource_MultiActivateUseRolloverEvent_BroadcastEvent(this);
    }
}
}   // namespace ns_BSTValueEventSource_MultiActivateUseRolloverEvent_dtor

// @f4 0x140b7cd30  game/interface/CompanionListener.h:24
namespace ns_CompanionListener_dtor {
struct Member18
{
	char data[0x8];
};

struct CompanionListener
{
	void** pVtable;
	char pad08[0x10];
	Member18 _IsEnabled;
};
extern void* CompanionListener_vftable[];
void BSTValueEventSource_CompanionMenuEnabled_dtor(void* apThis);
extern void* IMultiActivateUser_vftable[];

void CompanionListener_dtor(CompanionListener* apThis)
{
	apThis->pVtable = CompanionListener_vftable;
	BSTValueEventSource_CompanionMenuEnabled_dtor(&apThis->_IsEnabled);
	apThis->pVtable = IMultiActivateUser_vftable;
}
}   // namespace ns_CompanionListener_dtor

// @f4 0x140b7cea0
namespace ns_BSTEventSink_PickRefUpdateEvent_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

struct PickRefUpdateEvent;

template <class TEvent> class BSTEventSink;

// src: RTTI (.?AV?$BSTEventSink@UPickRefUpdateEvent@@@@)
template <>
class BSTEventSink<PickRefUpdateEvent> {
public:
    virtual ~BSTEventSink() {}
};

// src: RTTI (slot 0 of BSTEventSink<PickRefUpdateEvent>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTEventSink<PickRefUpdateEvent>* object, unsigned int flags)
{
    object->BSTEventSink<PickRefUpdateEvent>::~BSTEventSink();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_BSTEventSink_PickRefUpdateEvent_scalar_deleting_dtor

// @f4 0x140b7cef0
namespace ns_BSTEventSink_scalar_deleting_dtor_CompanionMenuEnabled {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CompanionMenuEnabled;

template <class TEvent> class BSTEventSink;

template <class T> class BSTValueRequestEvent;

// src: RTTI (.?AV?$BSTEventSink@V?$BSTValueRequestEvent@VCompanionMenuEnabled@@@@@@)
template <>
class BSTEventSink<BSTValueRequestEvent<CompanionMenuEnabled>> {
public:
    virtual ~BSTEventSink() {}
};

// src: RTTI (slot 0 of BSTEventSink<BSTValueRequestEvent<CompanionMenuEnabled>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTEventSink<BSTValueRequestEvent<CompanionMenuEnabled>>* object, unsigned int flags)
{
    object->BSTEventSink<BSTValueRequestEvent<CompanionMenuEnabled>>::~BSTEventSink();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_BSTEventSink_scalar_deleting_dtor_CompanionMenuEnabled

// @f4 0x140b7cf40
namespace ns_BSTEventSink_scalar_deleting_dtor_MultiActivateUseRolloverEvent {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class MultiActivateUseRolloverEvent;

template <class TEvent> class BSTEventSink;

template <class T> class BSTValueRequestEvent;

// src: RTTI (.?AV?$BSTEventSink@V?$BSTValueRequestEvent@VMultiActivateUseRolloverEvent@@@@@@)
template <>
class BSTEventSink<BSTValueRequestEvent<MultiActivateUseRolloverEvent>> {
public:
    virtual ~BSTEventSink() {}
};

// src: RTTI (slot 0 of BSTEventSink<BSTValueRequestEvent<MultiActivateUseRolloverEvent>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTEventSink<BSTValueRequestEvent<MultiActivateUseRolloverEvent>>* object, unsigned int flags)
{
    object->BSTEventSink<BSTValueRequestEvent<MultiActivateUseRolloverEvent>>::~BSTEventSink();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_BSTEventSink_scalar_deleting_dtor_MultiActivateUseRolloverEvent

// @f4 0x140b7cf90
namespace ns_BSTSmartPointer_scalar_deleting_dtor_IMultiActivateUser {
// IMultiActivateUser: vtable at offset 0, refCount at offset 8 // src: PDB 1.10.155
struct IMultiActivateUser {
    volatile long refCount; // BSIntrusiveRefCounted::refCount at offset 8 // src: PDB 1.10.155

    virtual void dtr_IMultiActivateUser(int a1) {} // scalar deleting destructor at vtable slot 0 // src: PDB 1.10.155
};

struct BSTSmartPointer_IntrusiveRefCount { // src: PDB 1.10.155
    IMultiActivateUser* pPtr;
};

void __fastcall MemoryManager_UpdateInitState(char* a1, unsigned int* a2); // MemoryManager::UpdateInitState // src: PDB 1.10.155
void __fastcall MemoryManager_Deallocate(void* a1, void* a2, int a3); // MemoryManager::Deallocate // src: PDB 1.10.155

extern unsigned char MemoryManager_Instance_cbuffer[]; // MemoryManager::Instance::`2'::cbuffer // src: PDB 1.10.155
extern unsigned int MemoryManager_Instance_uiinitFence; // MemoryManager::Instance::`2'::uiinitFence // src: PDB 1.10.155

// BSTSmartPointer<IMultiActivateUser,BSTSmartPointerIntrusiveRefCount>::`scalar deleting destructor' // src: PDB 1.10.155
BSTSmartPointer_IntrusiveRefCount* __fastcall BSTSmartPointer_scalar_deleting_dtor_IMultiActivateUser(
    BSTSmartPointer_IntrusiveRefCount* thisPtr, int a2)
{
    IMultiActivateUser* pPtr = thisPtr->pPtr;
    if (pPtr != nullptr) {
        long remaining = _InterlockedDecrement(&pPtr->refCount);
        if (remaining == 0) {
            pPtr->dtr_IMultiActivateUser(1);
        }
    }
    if (a2 & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState((char*)MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, thisPtr, 0);
    }
    return thisPtr;
}
}   // namespace ns_BSTSmartPointer_scalar_deleting_dtor_IMultiActivateUser

// @f4 0x140b7d000
namespace ns_BSTValueEventSource_CompanionMenuEnabled_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CompanionMenuEnabled;

template <class T> class BSTValueEventSource;

void BSTValueEventSource_CompanionMenuEnabled_dtor(BSTValueEventSource<CompanionMenuEnabled>* object);  // BSTValueEventSource<CompanionMenuEnabled>'s destructor

// src: RTTI (slot 0 of BSTValueEventSource<CompanionMenuEnabled>'s vtable, .?AV?$BSTValueEventSource@VCompanionMenuEnabled@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTValueEventSource<CompanionMenuEnabled>* object, unsigned int flags)
{
    BSTValueEventSource_CompanionMenuEnabled_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_BSTValueEventSource_CompanionMenuEnabled_scalar_deleting_dtor

// @f4 0x140b7d060
namespace ns_BSTValueEventSource_MultiActivateUseRolloverEvent_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class MultiActivateUseRolloverEvent;

template <class T> class BSTValueEventSource;

void BSTValueEventSource_MultiActivateUseRolloverEvent_dtor(BSTValueEventSource<MultiActivateUseRolloverEvent>* object);  // BSTValueEventSource<MultiActivateUseRolloverEvent>'s destructor

// src: RTTI (slot 0 of BSTValueEventSource<MultiActivateUseRolloverEvent>'s vtable, .?AV?$BSTValueEventSource@VMultiActivateUseRolloverEvent@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTValueEventSource<MultiActivateUseRolloverEvent>* object, unsigned int flags)
{
    BSTValueEventSource_MultiActivateUseRolloverEvent_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_BSTValueEventSource_MultiActivateUseRolloverEvent_scalar_deleting_dtor

// @f4 0x140b7d160
namespace ns_CompanionListener_scalar_deleting_dtor {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* apManager, int* apState);

struct Member18
{
	char data[0x8];
};

struct CompanionListener
{
	void** pVtable;
	char pad08[0x10];
	Member18 _IsEnabled;
};
extern void* CompanionListener_vftable[];
void BSTValueEventSource_CompanionMenuEnabled_dtor(void* apThis);
extern void* IMultiActivateUser_vftable[];

CompanionListener* CompanionListener_scalar_deleting_dtor(CompanionListener* apThis, unsigned int auiFlags)
{
	apThis->pVtable = CompanionListener_vftable;
	BSTValueEventSource_CompanionMenuEnabled_dtor(&apThis->_IsEnabled);
	apThis->pVtable = IMultiActivateUser_vftable;
	if (auiFlags & 1)
	{
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Instance_cbuffer.Deallocate(apThis, false);
	}
	return apThis;
}
}   // namespace ns_CompanionListener_scalar_deleting_dtor

// @f4 0x140b7d1d0
namespace ns_IMultiActivateUser_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed


// src: RTTI (.?AVIMultiActivateUser@@)
class IMultiActivateUser : public BSIntrusiveRefCounted {
public:
    virtual ~IMultiActivateUser() {}
};

// src: RTTI (slot 0 of IMultiActivateUser's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(IMultiActivateUser* object, unsigned int flags)
{
    object->IMultiActivateUser::~IMultiActivateUser();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_IMultiActivateUser_scalar_deleting_dtor

// @f4 0x140b7d220
namespace ns_MultiActivateManager_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class MultiActivateManager;

void MultiActivateManager_dtor(MultiActivateManager* object);  // MultiActivateManager's destructor

// src: RTTI (slot 0 of MultiActivateManager's vtable, .?AVMultiActivateManager@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(MultiActivateManager* object, unsigned int flags)
{
    MultiActivateManager_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_MultiActivateManager_scalar_deleting_dtor

// @f4 0x140b7d280
namespace ns_MultiActivateMenu_scalar_deleting_dtor {
extern "C" void MultiActivateMenu_dtor(void *obj);

extern "C" AllocatorStub *Scaleform_Memory_pGlobalHeap;

struct MultiActivateMenu
{
    // src: reasoned name - runs the base teardown and then, when the flag asks, returns the block to the global allocator.
    void *MultiActivateMenu_scalar_deleting_dtor(unsigned int flag);
};

void *MultiActivateMenu::MultiActivateMenu_scalar_deleting_dtor(unsigned int flag)
{
    MultiActivateMenu_dtor(this);

    if (flag & 1)
        Scaleform_Memory_pGlobalHeap->Free(this);

    return this;
}
}   // namespace ns_MultiActivateMenu_scalar_deleting_dtor

// @f4 0x140b7d2e0  bscore/BSTArray.inl:584
extern void* BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_128_vftable;
extern uint32_t BSTArrayBase_AddUninitialized(void* base, void* functor, uint32_t capacity, uint32_t elemSize);
extern void BSTArray_ConstructItems_MultiActivateManager(void* arr, uint32_t idx, uint32_t count, void* src);

struct Functor {
    void* vftable;
    void* alloc;
};

uint32_t BSTArray_Add_MultiActivateManager(void* rcx, void* rdx) {
    uint32_t cap = *(uint32_t*)rcx & 0x7FFFFFFFu;
    Functor functor;
    functor.vftable = &BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_128_vftable;
    functor.alloc = rcx;
    uint32_t idx = BSTArrayBase_AddUninitialized((char*)rcx + 0x88, &functor, cap, 0x20);
    if (idx != 0xFFFFFFFFu) {
        BSTArray_ConstructItems_MultiActivateManager(rcx, idx, 1, rdx);
    }
    return idx;
}

// @f4 0x140b7d360  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_MultiActivateManager {
// The block of a BSTSmallArray: a few items inline, the top bit of the capacity says which storage is live.
// src: RTTI (class key and template argument); layout: modding community
template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacity;
    uint32_t unknown004;
    char storage[N];
};

// src: modding community (BSTSmallArray layout)
class Array : public BSTSmallArrayHeapAllocator<0x80>, public BSTArrayBase {
public:
    uint32_t BSTArray_AddUninitialized_MultiActivateManager();
};

// Makes room for one more item; returns its index.
uint32_t Array::BSTArray_AddUninitialized_MultiActivateManager()
{
    uint32_t oldCapacity = capacity & 0x7fffffff;
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<0x80> > functor(this);
    return AddUninitialized(functor, oldCapacity, 32);
}
}   // namespace ns_BSTArray_AddUninitialized_MultiActivateManager

// @f4 0x140b7d3a0  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_IMultiActivateUser {
struct BSTSmartPointerIMultiActivateUserBSTSmartPointerIntrusiveRefCount;  // BSTSmartPointer<IMultiActivateUser,BSTSmartPointerIntrusiveRefCount>

// BSTArray<BSTSmartPointer<IMultiActivateUser,BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>
struct BSTSmartPointerIMultiActivateUserBSTSmartPointerIntrusiveRefCountArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTSmartPointerIMultiActivateUserBSTSmartPointerIntrusiveRefCountArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 8  /* sizeof(BSTSmartPointer<IMultiActivateUser,BSTSmartPointerIntrusiveRefCount>) */);
}
}   // namespace ns_BSTArray_AddUninitialized_IMultiActivateUser

// @f4 0x140b7d4b0  bscore/BSTArray.inl:1188
struct RefCountedObject {
    virtual void DeleteThis(uint32_t flags);
    uint32_t refCount;
};

struct RefCountedArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

void BSTArray_Clear_IMultiActivateUser(RefCountedArray* array, bool freeMemory)
{
    if (array->allocator.data) {
        uint32_t count = array->base.size;
        if (count != 0) {
            size_t remaining = count;
            RefCountedObject** entry = static_cast<RefCountedObject**>(array->allocator.data);
            do {
                RefCountedObject* object = *entry;
                if (object && _InterlockedDecrement(reinterpret_cast<long*>(&object->refCount)) == 0) {
                    object->DeleteThis(1);
                }
                ++entry;
            } while (--remaining != 0);
        }
        if (freeMemory) {
            array->allocator.Deallocate();
        }
        array->base.size = 0;
    }
}

// @f4 0x140b7d590  bscore/BSTValueEvent.h:392
namespace ns_BSTValueEventSource_MultiActivateUseRolloverEvent_ClearValue {
extern "C" {
    void BSSpinLock_Lock(BSSpinLock* lock, uint32_t arg);
    void BSTValueEventSource_MultiActivateUseRolloverEvent_BroadcastEvent(void* obj);
}

struct LockGuard {
    BSSpinLock* lock;
    LockGuard(BSSpinLock* l) : lock(l) { BSSpinLock_Lock(l, 0); }
    ~LockGuard() {
        if (lock) {
            uint32_t old = lock->lockCount;
            uint32_t next = old - 1;
            if (next == 0) {
                lock->owningThread = next;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, next, old);
            } else {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }
};

struct Obj {
    uint8_t pad00[0xc];
    uint8_t flag;
    uint8_t pad_mid[0x3];
    BSSpinLock lock;

    // Acquires the object spinlock, clears dirty flag, and calls reset helper.
    // src: reasoned name
    void LockedReset();
};

void Obj::LockedReset() {
    LockGuard guard(&lock);
    if (flag) {
        flag = 0;
    }
    BSTValueEventSource_MultiActivateUseRolloverEvent_BroadcastEvent(this);
}
}   // namespace ns_BSTValueEventSource_MultiActivateUseRolloverEvent_ClearValue

// @f4 0x140b7d5f0  bscore/BSTArray.inl:1313
namespace ns_BSTArray_ConstructDefaultItems_MultiActivateManager {
// src: reasoned name (BSTSmallArray construct-range shape): default-constructs count 32-byte records starting at
// index: an empty string (data/size cleared, then set to ""), no pointer, value 4, flag set.

extern const char str_empty[];   // ""

struct BSString;
void BSStringT_char_1_DynamicMemoryManagementPol_Set(BSString* string, const char* text, uint32_t length) throw();   // Set

// src: reasoned name (BSStringT-style: data pointer, size)
struct BSString
{
    BSString() : data(0), size(0) { BSStringT_char_1_DynamicMemoryManagementPol_Set(this, str_empty, 0); }

    char* data;       // 00
    uint32_t size;    // 08
};

struct Record
{
    Record() : object(0), value(4), enabled(true) {}

    BSString name;   // 00
    void* object;             // 10
    uint32_t value;           // 18
    bool enabled;             // 1c
};

struct RecordSmallArray
{
    Record* GetData() { return (capacity & 0x80000000) ? (Record*)&inlineData : heapData; }
    void ConstructItems(uint32_t index, uint32_t count);

    uint32_t capacity;                  // 00
    union {
        Record* heapData;      // 08
        char inlineData[0x20];          // 08
    };
};

void RecordSmallArray::ConstructItems(uint32_t aiStartIndex, uint32_t aiCount)
{
    Record* item = GetData() + aiStartIndex;
    for (uint32_t i = 0; i < aiCount; ++i) {
        ::new (item) Record();
        ++item;
    }
}
}   // namespace ns_BSTArray_ConstructDefaultItems_MultiActivateManager

// @f4 0x140b7d6f0  bscore/BSTArray.inl:1452
namespace ns_BSTArray_DestructItems_IMultiActivateUser {
class NiRefObject
{
public:
    virtual ~NiRefObject();

    volatile long refCount;  // 08

    void DecRefCount()
    {
        if (_InterlockedDecrement(&refCount) == 0) {
            delete this;
        }
    }
};

struct RefObjectPtrArray
{
    NiRefObject** data;  // 00
};

void BSTArray_DestructItems_IMultiActivateUser(RefObjectPtrArray* a_array, uint32_t aiStartIndex, uint32_t aiCount)
{
    NiRefObject** iter = a_array->data + aiStartIndex;
    for (uint32_t i = 0; i < aiCount; ++i) {
        NiRefObject* object = iter[i];
        if (object) {
            object->DecRefCount();
        }
    }
}
}   // namespace ns_BSTArray_DestructItems_IMultiActivateUser

// @f4 0x140b7d740  bscore/bstevent.h:207
namespace ns_BSTEventSource_MultiActivateUseRolloverEvent_Notify {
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

    void BSTEventSource_MultiActivateUseRolloverEvent_Notify(const UnknownEvent* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown::BSTEventSource_MultiActivateUseRolloverEvent_Notify(const UnknownEvent* arEvent)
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
}   // namespace ns_BSTEventSource_MultiActivateUseRolloverEvent_Notify

// @f4 0x140b7dbc0  bscore/bstevent.h:131
namespace ns_BSTEventSource_BSTValueRequestEvent_CompanionMenuEnabled_RegisterSink {
extern "C" void BSSpinLock_Lock(BSSpinLock* lock, const char* name);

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
        uint32_t moveCount = (tailCount < removeCount) ? tailCount : removeCount;
        base.MoveItems(data, index, count - moveCount, moveCount, sizeof(T));
        base.size -= removeCount;
    }
};

struct BSTEventSink;

// BSTEventSource<T>  // src: modding community
class BSTEventSource {
public:
    BSSpinLock lock;
    BSTArray<BSTEventSink*> sinks;
    BSTArray<BSTEventSink*> pendingRegisters;
    BSTArray<BSTEventSink*> pendingUnregisters;
    uint8_t notifying;

    // BSTEventSource<T>::RegisterSink instantiation; exact owner unverified
    void RegisterSink(BSTEventSink* sink);
};

void BSTEventSource::RegisterSink(BSTEventSink* pSink) {
    if (!pSink) {
        return;
    }

    LockSpinLock(lock);

    if (notifying > 0) {
        if (pendingRegisters.Find(pSink) == BSTArray<BSTEventSink*>::kInvalidIndex) {
            pendingRegisters.Push(pSink);
        }
    } else {
        if (sinks.Find(pSink) == BSTArray<BSTEventSink*>::kInvalidIndex) {
            sinks.Push(pSink);
        }
    }

    uint32_t unregIdx = pendingUnregisters.Find(pSink);
    if (unregIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pendingUnregisters.RemoveFast(unregIdx);
    }

    UnlockSpinLock(lock);
}
}   // namespace ns_BSTEventSource_BSTValueRequestEvent_CompanionMenuEnabled_RegisterSink

// @f4 0x140b7dd70  bscore/bstevent.h:131
namespace ns_BSTEventSource_RegisterSink_MultiActivateUseRolloverEvent {
extern "C" void BSSpinLock_Lock(BSSpinLock* lock, const char* name);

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
        uint32_t moveCount = (tailCount < removeCount) ? tailCount : removeCount;
        base.MoveItems(data, index, count - moveCount, moveCount, sizeof(T));
        base.size -= removeCount;
    }
};

struct BSTEventSink;

// BSTEventSource<T>  // src: modding community
class BSTEventSource {
public:
    BSSpinLock lock;
    BSTArray<BSTEventSink*> sinks;
    BSTArray<BSTEventSink*> pendingRegisters;
    BSTArray<BSTEventSink*> pendingUnregisters;
    uint8_t notifying;

    // BSTEventSource<T>::RegisterSink instantiation; exact owner unverified
    void RegisterSink(BSTEventSink* sink);
};

void BSTEventSource::RegisterSink(BSTEventSink* pSink) {
    if (!pSink) {
        return;
    }

    LockSpinLock(lock);

    if (notifying > 0) {
        if (pendingRegisters.Find(pSink) == BSTArray<BSTEventSink*>::kInvalidIndex) {
            pendingRegisters.Push(pSink);
        }
    } else {
        if (sinks.Find(pSink) == BSTArray<BSTEventSink*>::kInvalidIndex) {
            sinks.Push(pSink);
        }
    }

    uint32_t unregIdx = pendingUnregisters.Find(pSink);
    if (unregIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pendingUnregisters.RemoveFast(unregIdx);
    }

    UnlockSpinLock(lock);
}
}   // namespace ns_BSTEventSource_RegisterSink_MultiActivateUseRolloverEvent

// @f4 0x140b7df20  bscore/BSTArray.inl:451
namespace ns_BSTArray_SetAllocSize_MultiActivateManager {
struct MultiActivateManager_ButtonInfo;  // MultiActivateManager::ButtonInfo

// A BSTArray block that keeps up to LocalSize bytes in the object itself.  src: RTTI
template <uint32_t LocalSize>
class BSTSmallArrayHeapAllocator {
public:
    // The capacity without the "items are local" flag (the top bit).  src: reasoned
    uint32_t GetCapacity() const { return capacityAndFlag & 0x7FFFFFFF; }

    uint32_t capacityAndFlag;
    union {
        void* heapData;
        uint8_t localData[LocalSize];
    };
};
// BSTArrayBase::SetAllocSize  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_SetAllocSize(BSTArrayBase& array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t newSize, uint32_t itemSize);

// BSTArray<MultiActivateManager::ButtonInfo, BSTSmallArrayHeapAllocator<128>>
struct MultiActivateManager_ButtonInfoArraySmall128 : BSTSmallArrayHeapAllocator<128>, BSTArrayBase {
    void SetAllocSize(uint32_t newSize);  // BSTArray::SetAllocSize  // src: modding community (Buffout 4 PDB)
};

// Grows or shrinks the block to room for newSize items.
void MultiActivateManager_ButtonInfoArraySmall128::SetAllocSize(uint32_t aiAllocSize)
{
    uint32_t currentCapacity = GetCapacity();
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<128>> allocator(this);
    BSTArrayBase_SetAllocSize(*this, allocator, currentCapacity, aiAllocSize, 32  /* sizeof(MultiActivateManager::ButtonInfo) */);
}
}   // namespace ns_BSTArray_SetAllocSize_MultiActivateManager

// @f4 0x140b7df60  bscore/BSTArray.inl:380
namespace bst_ss {

struct SmallAlloc {
    uint32_t capacityAndFlags;
    uint32_t pad04;
    union {
        void* heapData;
        uint64_t inlineData[16];
    };
    __forceinline void* Data() {
        return (capacityAndFlags & 0x80000000u) ? inlineData : heapData;
    }
    __forceinline uint32_t Capacity() const {
        return capacityAndFlags & 0x7FFFFFFFu;
    }
};

struct Arr {
    SmallAlloc alloc;
    BSTArrayBase base;
};

} // namespace bst_ss

extern "C" bool BSTSmallArrayHeapAllocatorCore_Allocate(bst_ss::SmallAlloc* alloc, uint32_t count, uint32_t itemSize, uint32_t inlineBytes);
extern "C" bool BSTSmallArrayHeapAllocatorCore_Reallocate(bst_ss::SmallAlloc* alloc, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize, uint32_t inlineBytes);
extern "C" void BSTArray_DestructItems_MultiActivateManager(bst_ss::Arr* self, uint32_t startIdx, uint32_t count);
extern "C" void BSTArray_ConstructDefaultItems_MultiActivateManager(bst_ss::Arr* self, uint32_t startIdx, uint32_t count);

extern "C" bool BSTArray_SetSize_MultiActivateManager(bst_ss::Arr* self, uint32_t newSize) {
    bool ok = true;
    if (newSize == 0) {
        if (self->alloc.Data()) {
            BSTArray_DestructItems_MultiActivateManager(self, 0, self->base.size);
            self->base.size = 0;
        }
    } else if (newSize == self->base.size) {
        ok = true;
    } else {
        uint32_t oldSize = self->base.size;
        uint32_t cap = self->alloc.Capacity();
        if (newSize > cap) {
            if (cap == 0) {
                ok = BSTSmallArrayHeapAllocatorCore_Allocate(&self->alloc, newSize, 32, 128);
            } else {
                ok = BSTSmallArrayHeapAllocatorCore_Reallocate(&self->alloc, newSize, oldSize, 0, 0, 32, 128);
            }
            if (ok) {
                BSTArray_ConstructDefaultItems_MultiActivateManager(self, self->base.size, newSize - self->base.size);
            }
        } else if (newSize < oldSize) {
            BSTArray_DestructItems_MultiActivateManager(self, newSize, oldSize - newSize);
        } else {
            BSTArray_ConstructDefaultItems_MultiActivateManager(self, oldSize, newSize - oldSize);
        }
    }
    if (ok) {
        self->base.size = newSize;
    }
    return ok;
}

// @f4 0x140b7e050  bscore/BSTValueEvent.h:367
namespace ns_BSTValueEventSource_MultiActivateUseRolloverEvent_SetValue {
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

// src: reasoned name. An object keeping an optional 32-bit value at +8 (flag at +0xc) under its spin lock at
// +0x10.
struct LockedWordSource_10_c {
    char unk000[0x8];
    uint32_t value;  // 8
    bool present;  // C
    char unk00D[0x3];
    BSSpinLock lock;  // 10
};

void BSTValueEventSource_MultiActivateUseRolloverEvent_BroadcastEvent(LockedWordSource_10_c* source) throw();  // tells the sinks

// src: reasoned name (one instance of a template). Under the lock, stores the value (constructing the optional when it
// was empty) and tells the sinks.
void BSTValueEventSource_MultiActivateUseRolloverEvent_SetValue(LockedWordSource_10_c* source, const uint32_t* arValue)
{
    BSAutoSpinLock locker(&source->lock);
    if (source->present) {
        source->value = *arValue;
    } else {
        source->value = *arValue;
        source->present = true;
    }
    BSTValueEventSource_MultiActivateUseRolloverEvent_BroadcastEvent(source);
}
}   // namespace ns_BSTValueEventSource_MultiActivateUseRolloverEvent_SetValue

// @f4 0x140b7e0d0  bscore/bstevent.h:166
namespace ns_BSTEventSource_BSTValueRequestEvent_CompanionMenuEnabled_UnregisterSink {
extern "C" {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void BSTArray_RemoveFast_BSTValueRequestEvent_CompanionMenuEnabled(void* array, uint32_t index, uint32_t count);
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

// BSTEventSource<T>  // src: modding community
class BSTEventSource {
public:
    BSSpinLock lock;
    BSTArray<BSTEventSink*> sinks;
    BSTArray<BSTEventSink*> pendingRegisters;
    BSTArray<BSTEventSink*> pendingUnregisters;
    uint8_t notifying;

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
            BSTArray_RemoveFast_BSTValueRequestEvent_CompanionMenuEnabled(&sinks, sinkIdx, 1);
        }
    }

    uint32_t regIdx = pendingRegisters.Find(pSink);
    if (regIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pendingRegisters.RemoveFast(regIdx);
    }

    UnlockSpinLock(lock);
}
}   // namespace ns_BSTEventSource_BSTValueRequestEvent_CompanionMenuEnabled_UnregisterSink

// @f4 0x140b7e270  bscore/bstevent.h:166
namespace ns_BSTEventSource_UnregisterSink_MultiActivateUseRolloverEvent {
extern "C" {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void BSTArray_RemoveFast_BSTValueRequestEvent_MultiActivateUseRolloverEvent(void* array, uint32_t index, uint32_t count);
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

// BSTEventSource<T>  // src: modding community
class BSTEventSource {
public:
    BSSpinLock lock;
    BSTArray<BSTEventSink*> sinks;
    BSTArray<BSTEventSink*> pendingRegisters;
    BSTArray<BSTEventSink*> pendingUnregisters;
    uint8_t notifying;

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
            BSTArray_RemoveFast_BSTValueRequestEvent_MultiActivateUseRolloverEvent(&sinks, sinkIdx, 1);
        }
    }

    uint32_t regIdx = pendingRegisters.Find(pSink);
    if (regIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pendingRegisters.RemoveFast(regIdx);
    }

    UnlockSpinLock(lock);
}
}   // namespace ns_BSTEventSource_UnregisterSink_MultiActivateUseRolloverEvent

// @f4 0x140b7e410  game/interface/menus/MultiActivateMenu.h:92
namespace ns_IMultiActivateUser_UpdatePickRef {
class IMultiActivateUser;

// src: RTTI (slot 1 of IMultiActivateUser's vtable); the function's name is not known. It does nothing (an empty virtual function).
void IMultiActivateUser_UpdatePickRef(IMultiActivateUser* object)
{
}
}   // namespace ns_IMultiActivateUser_UpdatePickRef

// @f4 0x140b7e420  bscore/BSTArray.inl:286
namespace ns_BSTArray_begin_MultiActivateUseRolloverEvent {
// Stand-in for the paired owner record (Q5 flagged until include/ has the class).
struct Owner {
    void* unk00;       // +0x00
    void* unk08;       // +0x08
    uint32_t f10;      // +0x10
};

void* BSTArray_begin_MultiActivateUseRolloverEvent(Owner* self, void** dst)
{
    if (self->f10 == 0) {
        *dst = 0;
        return dst;
    }
    *dst = self->unk00;
    return dst;
}
}   // namespace ns_BSTArray_begin_MultiActivateUseRolloverEvent

// @f4 0x140b7e440  bscore/BSTArray.inl:286
namespace ns_BSTArray_begin_MultiActivateMenu {
struct TaggedPointer
{
    uint32_t flags;
    uint8_t unknown004[0x4];
    void* value;
    uint8_t unknown010[0x78];
    uint32_t unknown088;
};

uint64_t* BSTArray_begin_MultiActivateMenu(TaggedPointer* object, uint64_t* result)
{
    if (object->unknown088 == 0)
    {
        *result = 0;
        return result;
    }
    if ((object->flags & 0x80000000u) != 0)
        *result = (uint64_t)&object->value;
    else
        *result = (uint64_t)object->value;
    return result;
}
}   // namespace ns_BSTArray_begin_MultiActivateMenu

// @f4 0x140b7e470  bscore/BSTArray.inl:276
namespace ns_BSTArray_begin_MultiActivateMenu_2 {
struct TaggedPointer
{
    uint32_t flags;
    uint8_t unknown004[0x4];
    void* value;
    uint8_t unknown010[0x78];
    uint32_t unknown088;
};

uint64_t* BSTArray_begin_MultiActivateMenu_2(TaggedPointer* object, uint64_t* result)
{
    if (object->unknown088 == 0)
    {
        *result = 0;
        return result;
    }
    if ((object->flags & 0x80000000u) != 0)
        *result = (uint64_t)&object->value;
    else
        *result = (uint64_t)object->value;
    return result;
}
}   // namespace ns_BSTArray_begin_MultiActivateMenu_2

// @f4 0x140b7e4a0  bscore/BSTArray.inl:286
namespace ns_BSTArray_begin_BSTSmartPointer {
// Stand-in for the paired owner record (Q5 flagged until include/ has the class).
struct Owner {
    void* unk00;       // +0x00
    void* unk08;       // +0x08
    uint32_t f10;      // +0x10
};

void* BSTArray_begin_BSTSmartPointer(Owner* self, void** dst)
{
    if (self->f10 == 0) {
        *dst = 0;
        return dst;
    }
    *dst = self->unk00;
    return dst;
}
}   // namespace ns_BSTArray_begin_BSTSmartPointer

// @f4 0x140b7e4c0  bscore/BSTArray.inl:308
extern "C" uint64_t* BSTArray_end_MultiActivateUseRolloverEvent(SourceStruct* self, uint64_t* dest) {
    uint32_t count = self->unk_0x10;

    if (count == 0) {
        *dest = 0;
    } else {
        uint64_t vtable_ptr = *reinterpret_cast<uint64_t*>(self);
        uint64_t offset = static_cast<uint64_t>(count) * 8;
        *dest = vtable_ptr + offset;
    }

    return dest;
}

// @f4 0x140b7e4f0  bscore/BSTArray.inl:308
// Resolves an element pointer from a small-array handle: writes the address
// of the indexed 32-byte element to the output slot and returns that slot.
// src: reasoned name from the small-array layout and stride

struct Element
{
    unsigned long long field00;
    unsigned long long field08;
    unsigned long long field10;
    unsigned long long field18;
};

struct ElementArray
{
    BSTArrayBase base; // +0x00
    union
    {
        void* data;                // +0x08, external storage
        Element inlineData[4];     // +0x08, four inline elements
    };
    unsigned int index; // +0x88
};

Element** BSTArray_end_MultiActivateMenu(ElementArray* array, Element** out)
{
    if (array->index == 0)
    {
        *out = 0;
        return out;
    }

    Element* base;
    if (array->base.size & 0x80000000u)
        base = array->inlineData;
    else
        base = (Element*)array->data;

    *out = base + array->index;
    return out;
}

// @f4 0x140b7e540  bscore/BSTArray.inl:297
namespace ns_BSTArray_end_MultiActivateMenu_2 {
struct Cls {
    uint32_t flags;
    uint8_t unk04[4];
    void* data;
    uint8_t unk10[0x78];
    uint32_t size;
};

extern "C" void** BSTArray_end_MultiActivateMenu_2(Cls* self, void** result)
{
    uint32_t count = self->size;
    if (count == 0) {
        *result = nullptr;
        return result;
    }
    void* base;
    if (self->flags & 0x80000000U) {
        base = reinterpret_cast<uint8_t*>(self) + 8;
    } else {
        base = self->data;
    }
    *result = static_cast<uint8_t*>(base) + (static_cast<uint64_t>(count) << 5);
    return result;
}
}   // namespace ns_BSTArray_end_MultiActivateMenu_2

// @f4 0x140b7e590  bscore/BSTArray.inl:308
extern "C" uint64_t* BSTArray_end_IMultiActivateUser(SourceStruct* self, uint64_t* dest) {
    uint32_t count = self->unk_0x10;

    if (count == 0) {
        *dest = 0;
    } else {
        uint64_t vtable_ptr = *reinterpret_cast<uint64_t*>(self);
        uint64_t offset = static_cast<uint64_t>(count) * 8;
        *dest = vtable_ptr + offset;
    }

    return dest;
}

// @f4 0x142a86750  bscore/bscoremath.h:47
namespace ns_init_DEG_15_MultiActivateMenu {
extern float DEG_1_MultiActivateMenu;
extern float DEG_15_MultiActivateMenu;

// Derives one global setting from another at startup.
void init_DEG_15_MultiActivateMenu()
{
    DEG_15_MultiActivateMenu = DEG_1_MultiActivateMenu * 15.0f;
}
}   // namespace ns_init_DEG_15_MultiActivateMenu

// @f4 0x142a86770  bscore/bscoremath.h:44
namespace ns_init_DEG_1_MultiActivateMenu {
extern float DEG_TO_RAD_MultiActivateMenu;
extern float DEG_1_MultiActivateMenu;

void init_DEG_1_MultiActivateMenu()
{
    DEG_1_MultiActivateMenu = DEG_TO_RAD_MultiActivateMenu;
}
}   // namespace ns_init_DEG_1_MultiActivateMenu

// @f4 0x142a86790  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_MultiActivateMenu[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_MultiActivateMenu()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_MultiActivateMenu, 0);
}

// @f4 0x142a867a0  bshavok/bhkconvert.h:58
extern float fHk2BSScaleSC_MultiActivateMenu;
extern float fBS2HkScaleSC_MultiActivateMenu;

// Derives one global setting from another at startup.
void init_bhkConvert_fBS2HkScaleSC_MultiActivateMenu()
{
    fBS2HkScaleSC_MultiActivateMenu = 1.0f / fHk2BSScaleSC_MultiActivateMenu;
}

// @f4 0x142a867c0  bspathfinding/MovementDefines.h:247
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_MultiActivateMenu {
extern float DEG_15_MultiActivateMenu;
extern float fMaxAngleToConsiderForwardC_MultiActivateMenu;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_MultiActivateMenu()
{
    fMaxAngleToConsiderForwardC_MultiActivateMenu = DEG_15_MultiActivateMenu;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_MultiActivateMenu

// @f4 0x142a867e0  bspathfinding/MovementDefines.h:205
namespace ns_init_Movement_Constants_fSmallAngleS_MultiActivateMenu {
extern float DEG_1_MultiActivateMenu;
extern float fSmallAngleS_MultiActivateMenu;

void init_Movement_Constants_fSmallAngleS_MultiActivateMenu()
{
    fSmallAngleS_MultiActivateMenu = DEG_1_MultiActivateMenu;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_MultiActivateMenu

// @f4 0x142a86800  bspathfinding/MovementDefines.h:208
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_MultiActivateMenu {
extern float DEG_1_MultiActivateMenu;
extern float fSmallAngleSpeedS_MultiActivateMenu;

void init_Movement_Constants_fSmallAngleSpeedS_MultiActivateMenu()
{
    fSmallAngleSpeedS_MultiActivateMenu = DEG_1_MultiActivateMenu;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_MultiActivateMenu

// @f4 0x142a86820  game/interface/menus/MultiActivateMenu.cpp:39
extern "C" void* BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;
extern "C" char BSTSingletonSDMOpStaticBuffer_UI_QBuffer_cBuffer;
extern "C" void* UI_ctor(void* p);
extern "C" void UI_RegisterMenu(void* p, const char* name, void (*fn)(), int flags);
extern "C" void TMenuFactory_MultiActivateMenu_g_pMultiActivateMenuNameA_CreateMenu();

void init_g_MultiActivateMenuFactory()
{
    void* p = BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;
    if (!p) {
        p = UI_ctor(&BSTSingletonSDMOpStaticBuffer_UI_QBuffer_cBuffer);
        BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer = p;
    }
    UI_RegisterMenu(p, "MultiActivateMenu", TMenuFactory_MultiActivateMenu_g_pMultiActivateMenuNameA_CreateMenu, 0);
}

// @f4 0x142a86860  bshavok/bhkconvert.h:61
namespace ns_init_bhkConvert_vBS2HkScaleSC_MultiActivateMenu {
extern float fBS2HkScaleSC_MultiActivateMenu;
extern float vBS2HkScaleSC_MultiActivateMenu;
extern float vBS2HkScaleSC_m128_f32_1_MultiActivateMenu;
extern float vBS2HkScaleSC_m128_f32_2_MultiActivateMenu;

// Fills three global settings from one at startup.
void init_bhkConvert_vBS2HkScaleSC_MultiActivateMenu()
{
    vBS2HkScaleSC_MultiActivateMenu = fBS2HkScaleSC_MultiActivateMenu;
    vBS2HkScaleSC_m128_f32_1_MultiActivateMenu = fBS2HkScaleSC_MultiActivateMenu;
    vBS2HkScaleSC_m128_f32_2_MultiActivateMenu = fBS2HkScaleSC_MultiActivateMenu;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_MultiActivateMenu

// @f4 0x142a86890  bshavok/bhkconvert.h:55
namespace ns_init_bhkConvert_vHk2BSScaleSC_MultiActivateMenu {
extern float fHk2BSScaleSC_MultiActivateMenu;
extern float vHk2BSScaleSC_MultiActivateMenu;
extern float vHk2BSScaleSC_m128_f32_1_MultiActivateMenu;
extern float vHk2BSScaleSC_m128_f32_2_MultiActivateMenu;

// Fills three global settings from one at startup.
void init_bhkConvert_vHk2BSScaleSC_MultiActivateMenu()
{
    vHk2BSScaleSC_MultiActivateMenu = fHk2BSScaleSC_MultiActivateMenu;
    vHk2BSScaleSC_m128_f32_1_MultiActivateMenu = fHk2BSScaleSC_MultiActivateMenu;
    vHk2BSScaleSC_m128_f32_2_MultiActivateMenu = fHk2BSScaleSC_MultiActivateMenu;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_MultiActivateMenu

// @f4 0x142bce350
// The handle table: 0x200000 entries ending at 0x1458cd038.
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[0x200000];

// At exit: release every entry of the handle table, last to first.
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_MultiActivateMenu()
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
