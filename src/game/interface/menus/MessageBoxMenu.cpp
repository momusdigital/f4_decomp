// Functions of game/interface/menus/MessageBoxMenu in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "BSFixedString.h"
#include <intrin.h>
#include "MemoryManager.h"
#include <new>
#include "shared/AllocatorStub.h"
#include "shared/Interface.h"
#include "shared/ManagedObject.h"
#include "shared/NiPtrElem.h"
#include "shared/NiRefObj.h"
#include "shared/SWFToCodeFunctionHandler.h"
#include "shared/RefObject.h"
#include "types/IUIMessageData.h"
#include "types/HUDModeType.h"
#include "types/MenuModeChangeEvent.h"
#include "types/BSGFxShaderFXTarget.h"
#include "enums/BSContainer.h"
#include "enums/BSEventNotifyControl.h"
#include "enums/UI_MESSAGE_TYPE.h"
#include "enums/WARNING_TYPES.h"

// @f4 0x1412ad040  game/interface/menus/MessageBoxMenu.cpp:53
// src: modding community (BSReadWriteLock)
struct BSReadWriteLock
{
    volatile uint32_t writerThread;  // 00
    volatile uint32_t lockCount;     // 04
};

BSReadWriteLock* BSReadWriteLock_ctor(BSReadWriteLock* a_lock);        // BSReadWriteLock ctor
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* a_allocator);           // BSTArrayHeapAllocator ctor
void BSTArrayBase_ctor(BSTArrayBase* a_base);                         // BSTArrayBase ctor

class MessageMenuManager;
extern MessageMenuManager* BSTSingletonSDMBase_pinstanceS_MessageMenuManager;  // the singleton

// src: reasoned name (singleton next to MessageBoxDataPtrArray's functions; lock + array of message boxes)
class MessageMenuManager
{
public:
    MessageMenuManager();

    uint8_t singletonFlag;               // 00
    BSReadWriteLock lock;                // 04
    struct MessageArray
    {
        BSTArrayHeapAllocator allocator; // 00
        BSTArrayBase base;               // 10
    } messages;                          // 10
    uint32_t bufferLength;               // 28
    char buffer[0x22];                   // 2C
};

MessageMenuManager::MessageMenuManager()
{
    BSTSingletonSDMBase_pinstanceS_MessageMenuManager = this;
    *BSReadWriteLock_ctor(&lock);  // the original reads the constructed lock back (its fields are volatile)
    BSTArrayHeapAllocator_ctor(&messages.allocator);
    BSTArrayBase_ctor(&messages.base);
    bufferLength = sizeof(buffer);
    char* p = buffer;
    char* end = p + sizeof(buffer);
    for (; p != end; ++p)
        *p = 0;
}

// @f4 0x1412ada10  game/interface/menus/MessageBoxMenu.cpp:187
namespace ns_MessageMenuManager_CreateOKMessage {
// src: PDB 1.10.155
enum WARNING_TYPES
{
	WARNING_TYPE_NONE = 0
};

class IMessageBoxCallback;

// src: PDB 1.10.155
class MessageMenuManager
{
public:
	void CreateOKMessage(const char *apHeaderText, const char *apBodyText, IMessageBoxCallback *apCallback,
						 WARNING_TYPES aWarningContext, bool aEnsureUnique);
};

extern const char str_OK[];

void MessageMenuManager_Create(MessageMenuManager *apManager, const char *apHeaderText, const char *apBodyText,
				   IMessageBoxCallback *apCallback, WARNING_TYPES aWarningContext, const char *apButton1,
				   const char *apButton2, const char *apButton3, const char *apButton4, bool aEnsureUnique);

// src: PDB 1.10.155
void MessageMenuManager::CreateOKMessage(const char *apHeaderText, const char *apBodyText,
										 IMessageBoxCallback *apCallback, WARNING_TYPES aWarningContext,
										 bool aEnsureUnique)
{
	MessageMenuManager_Create(this, apHeaderText, apBodyText, apCallback, aWarningContext, str_OK, nullptr, nullptr,
				  nullptr, aEnsureUnique);
}
}   // namespace ns_MessageMenuManager_CreateOKMessage

// @f4 0x1412ada60  game/interface/menus/MessageBoxMenu.cpp:200
namespace ns_MessageMenuManager_CreateYesNoMessage {
class IMessageBoxCallback;
enum WARNING_TYPES { kWarningDefault = 0 };

class MessageMenuManager {
public:
    void Create(const char* header, const char* body, IMessageBoxCallback* cb, WARNING_TYPES warn,
                const char* btn1, const char* btn2, const char* btn3, const char* btn4, bool flag);
};

extern "C" {
extern const char str_Yes_2[];
extern const char str_No_2[];
}

extern "C" void MessageMenuManager_CreateYesNoMessage(MessageMenuManager* self, const char* apHeaderText, const char* apBodyText,
                              IMessageBoxCallback* apCallback, WARNING_TYPES aWarningContext, bool abReverse, bool aEnsureUnique) {
    if (!abReverse) {
        self->Create(apHeaderText, apBodyText, apCallback, aWarningContext, str_Yes_2, str_No_2, 0, 0, aEnsureUnique);
    } else {
        self->Create(apHeaderText, apBodyText, apCallback, aWarningContext, str_No_2, str_Yes_2, 0, 0, aEnsureUnique);
    }
}
}   // namespace ns_MessageMenuManager_CreateYesNoMessage

// @f4 0x1412adad0  game/interface/menus/MessageBoxMenu.cpp:69
namespace ns_MessageMenuManager_CanShowMessage {
struct BSReadWriteLock
{
    void BSReadWriteLock_LockForRead() throw();     // LockForWrite
    void BSReadWriteLock_UnlockRead() throw();     // UnlockWrite

    uint32_t writerThread;
    volatile uint32_t lockCount;
};

struct BSAutoWriteLock
{
    explicit BSAutoWriteLock(BSReadWriteLock* lock) throw() : lock(lock) { lock->BSReadWriteLock_LockForRead(); }
    ~BSAutoWriteLock() throw()
    {
        if (lock)
            lock->BSReadWriteLock_UnlockRead();
    }

    BSReadWriteLock* lock;
};

struct Global
{
    char pad00[0xc5];
    uint8_t flagA;     // 0xc5
    uint8_t flagB;     // 0xc6
};

extern Global* tes_2;
extern void* BSTSingletonSDMBase_pinstanceS_UIMessageQueue;

struct MessageMenuManager
{
    bool MessageMenuManager_CanShowMessage(int index);

    char pad00[4];
    BSReadWriteLock MessageRWLock;   // 0x04
    char pad0c[0x20 - 0xc];
    uint32_t MessagesA_iSize;                   // 0x20
    char pad24[0x2c - 0x24];
    uint8_t flags[1];                 // 0x2c
};

bool MessageMenuManager::MessageMenuManager_CanShowMessage(int aWarningContext)
{
    BSAutoWriteLock guard(&MessageRWLock);
    Global* g = tes_2;
    if (g && !g->flagA && !g->flagB)
        return true;
    if (BSTSingletonSDMBase_pinstanceS_UIMessageQueue && (MessagesA_iSize < 0x14 || aWarningContext == WARN_INGAME_MESSAGE) && aWarningContext != MAX_WARNING_TYPES && !flags[aWarningContext])
        return true;
    return false;
}
}   // namespace ns_MessageMenuManager_CanShowMessage

// @f4 0x1412adbb0  game/interface/menus/MessageBoxMenu.cpp:255
namespace ns_MessageMenuManager_DisableCurrentWarningContext {
struct SelectionState {
    uint8_t selectionContext[0x28];
    int32_t activeIndex;
};

extern SelectionState* BSTSingletonSDMBase_pinstanceS_MessageMenuManager;

struct MessageMenuManager {
    uint8_t selectionContext[0x2c];
    bool marked[34];

    void MessageMenuManager_DisableCurrentWarningContext();
};

void MessageMenuManager::MessageMenuManager_DisableCurrentWarningContext() {
    const int32_t index = BSTSingletonSDMBase_pinstanceS_MessageMenuManager->activeIndex;
    if (index != 34) {
        marked[index] = true;
    }
}
}   // namespace ns_MessageMenuManager_DisableCurrentWarningContext

// @f4 0x1412adbd0  game/interface/menus/MessageBoxMenu.cpp:230
namespace ns_MessageMenuManager_ShowMessages {
extern "C" void* BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;
extern "C" void* BSTSingletonSDMBase_pinstanceS_UIMessageQueue;
extern "C" void* InterfaceStrings_QLoadingMenu();
extern "C" bool UI_GetMenuOpen_BSFixedString(void* a, void* b);
extern "C" void* InterfaceStrings_QMessageBoxMenu();
extern "C" void UIMessageQueue_AddMessage(void* a, void* b, uint32_t c);

extern "C" void MessageMenuManager_ShowMessages(MessageMenuManager* self)
{
    if (*reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(self) + 0x20) == 0) {
        return;
    }
    void* rbx = BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;
    void* rax = InterfaceStrings_QLoadingMenu();
    if (UI_GetMenuOpen_BSFixedString(rbx, rax)) {
        return;
    }
    void* rbx2 = BSTSingletonSDMBase_pinstanceS_UIMessageQueue;
    void* rax2 = InterfaceStrings_QMessageBoxMenu();
    UIMessageQueue_AddMessage(rbx2, rax2, UIMT_SHOW);
}
}   // namespace ns_MessageMenuManager_ShowMessages

// @f4 0x1412adc30  game/interface/menus/MessageBoxMenu.cpp:210
namespace ns_MessageMenuManager_GetNextMessage {
void BSReadWriteLock_LockForWrite(BSSpinLock* lock);
void BSReadWriteLock_UnlockWrite(BSSpinLock* lock);

class MessageBoxData
{
public:
    virtual ~MessageBoxData();

    void* Menu;
    void* unk10;
    void* strHeaderText_pString;
    void* unk20;
    void* strBodyText_pString;
    void* unk30;
    void* kButtonText_pBuffer;
    void* unk40;
    void* unk48;
    int32_t _WarningContext;
};

struct EventArray : BSTArrayHeapAllocator, BSTArrayBase
{
    MessageBoxData* PopBack()
    {
        uint32_t last = size - 1;
        MessageBoxData* item = static_cast<MessageBoxData**>(data)[last];
        size = last;
        return item;
    }
};

struct SpinLockScope
{
    BSSpinLock* lock;
};

struct MessageMenuManager
{
    MessageBoxData* MessageMenuManager_GetNextMessage();

    uint32_t unk00;
    BSSpinLock lock;
    EventArray events;
    uint32_t CurrentWarningContext;
    bool discarded[0x22];
};

// Pops queued events until one whose type is not discarded; discarded ones are deleted.
MessageBoxData* MessageMenuManager::MessageMenuManager_GetNextMessage()
{
    SpinLockScope scope = { &lock };
    BSReadWriteLock_LockForWrite(scope.lock);
    MessageBoxData* item = 0;
    while (!item && events.size != 0) {
        item = events.PopBack();
        if (item) {
            int32_t kind = item->_WarningContext;
            if (kind != 0x22 && discarded[kind]) {
                delete item;
                item = 0;
            }
        }
    }
    if (scope.lock) {
        BSReadWriteLock_UnlockWrite(scope.lock);
    }
    return item;
}
}   // namespace ns_MessageMenuManager_GetNextMessage

// @f4 0x1412addd0  game/interface/menus/MessageBoxMenu.cpp:286
namespace ns_MessageBoxMenu_dtor {
void BSTEventSource_MenuModeChangeEvent_UnregisterSink(char*, char*);
void GameMenuBase_dtor(char*);
extern char BSTEventSink_MenuModeChangeEvent_vftable[];
extern char MessageBoxMenu_vftable_SWFToCodeFunctionHandler[];
extern char MessageBoxMenu_vftable_BSInputEventUser[];
extern char MessageBoxMenu_vftable[];
extern char* BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
void MessageBoxMenu_dtor(char* self)
{
    *reinterpret_cast<char**>(self) = MessageBoxMenu_vftable_SWFToCodeFunctionHandler;
    *reinterpret_cast<char**>((self + 0x10)) = MessageBoxMenu_vftable_BSInputEventUser;
    *reinterpret_cast<char**>((self + 0xE0)) = MessageBoxMenu_vftable;
    char* v1 = BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;
    BSTEventSource_MenuModeChangeEvent_UnregisterSink((v1 + 0x70), (self + 0xE0));
    *reinterpret_cast<char**>((self + 0xE0)) = BSTEventSink_MenuModeChangeEvent_vftable;
    GameMenuBase_dtor(self);
}
}   // namespace ns_MessageBoxMenu_dtor

// @f4 0x1412ade40  game/interface/menus/MessageBoxMenu.cpp:336
void SWFToCodeFunctionHandler_MapCodeMethodToASFunction(void*, const char*, int);

void MessageBoxMenu_MapCodeObjectFunctions(void* apArg1)
{
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction(apArg1, "onButtonPress", 0);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction(apArg1, "PlayFocusSound", 1);
}

// @f4 0x1412ade80  game/interface/menus/MessageBoxMenu.cpp:345
// src: PC_PDB_2019 0x1412ade80 (Scaleform::GFx::Value, layout reduced to the fields read)
struct GFxValue {
    void* pObjectInterface;  // src: reasoned
    uint32_t Type;           // src: reasoned
    uint32_t pad;            // src: reasoned
    uint32_t mValue;         // src: reasoned
};

// src: PC_PDB_2019 0x1412ade80 (Scaleform::GFx::FunctionHandler::Params)
struct LocalParams {
    void* pRetVal;
    void* pMovie;
    void* pThis;
    void* pArgsWithThisRef;
    GFxValue* pArgs;
    uint32_t ArgCount;
    uint32_t pad;
    uint32_t pUserData;  // src: reasoned (only the low dword is read)
};

extern const char* sMenuFocusSoundFile_uValue_str;
extern uint32_t uMenuPreESMAttenmB_uValue_str;

struct LocalMessageBoxMenu;
void MessageBoxMenu_OnButtonPress(LocalMessageBoxMenu* menu, uint32_t buttonIndex);  // src: PC_PDB_2019 MessageBoxMenu::OnButtonPress
void UIUtils_PlayMenuSound_PreESM(const char* name, uint32_t flags);                      // src: PC_PDB_2019 UIUtils::PlayMenuSound_PreESM

struct LocalMessageBoxMenu {
    void MessageBoxMenu_Call(const LocalParams& params);
};

// src: PC_PDB_2019 0x1412ade80 (MessageBoxMenu::Call)
void LocalMessageBoxMenu::MessageBoxMenu_Call(const LocalParams& params) {
    switch (params.pUserData) {
    case 0:
        if (params.ArgCount == 1) {
            GFxValue* arg = params.pArgs;
            uint32_t type = arg->Type & 0x8f;
            if (type == 4) {
                MessageBoxMenu_OnButtonPress(this, arg->mValue);
            } else if (type == 3) {
                MessageBoxMenu_OnButtonPress(this, arg->mValue);
            }
        }
        break;
    case 1:
        UIUtils_PlayMenuSound_PreESM(sMenuFocusSoundFile_uValue_str, uMenuPreESMAttenmB_uValue_str);
        break;
    }
}

// @f4 0x1412adee0  game/interface/menus/MessageBoxMenu.cpp:294
namespace ns_MessageBoxMenu_ProcessMessage {
// What a UI message asks of a menu.  src: PC_PDB_2019 (enum name); values src: modding community (CommonLibF4)
enum UI_MESSAGE_TYPE {
    kMessage_Show = 1,
    kMessage_Hide = 3,
};

// What a menu did with a message.  src: PC_PDB_2019 (enum name); values src: modding community (CommonLibF4)
enum UI_MESSAGE_RESULTS {
    kMessageResult_Handled = 0,
    kMessageResult_Ignore = 1,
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

// A kind of HUD mode.  src: PC_PDB_2019 (class name)

// The HUD's modes.  src: PC_PDB_2019 (namespace name)
namespace HUDMode {
    // src: PC_PDB_2019 (bound name)
    const HUDModeType& QMessageMode();
}

// SendHUDMessage::PushHudMode  // src: modding community (Buffout 4 PDB) 0x140ae1ff0
void SendHUDMessage_PushHudMode(const HUDModeType& mode);
// SendHUDMessage::PopHudMode  // src: modding community (Buffout 4 PDB) 0x140ae2030
void SendHUDMessage_PopHudMode(const HUDModeType& mode);

// Keeps the message boxes waiting to be shown.  src: PC_PDB_2019 (class name); layout src: reasoned (the count at +20)
class MessageMenuManager {
public:
    uint8_t pad00[0x20];
    unsigned int count;           // +20: how many messages wait
};
// The message menu manager.  src: PC_PDB_2019 (MessageMenuManager* pinstanceS)
extern MessageMenuManager* BSTSingletonSDMBase_pinstanceS_MessageMenuManager;
// Whether message boxes are held back.  src: reasoned
extern bool TES_bLoadingMenuOpen;


// A menu.  src: PC_PDB_2019 (class name and virtual order)
class IMenu : public SWFToCodeFunctionHandler {
public:
    virtual UI_MESSAGE_RESULTS ProcessMessage(UIMessage& arMessage);
};

// The base of the game's menus.  src: PC_PDB_2019 (class name)
class GameMenuBase : public IMenu {
};

// The message box.  src: PC_PDB_2019 (class name)
class MessageBoxMenu : public GameMenuBase {
public:
    virtual UI_MESSAGE_RESULTS ProcessMessage(UIMessage& arMessage);

protected:
    // src: PC_PDB_2019 (bound name)
    void ShowMessage();
};

// Handles a message to the message box: opening it, when a message waits and boxes are not held back, sets the HUD's
// message mode and shows the message; closing it shows the next message instead while one waits, or ends the
// message mode.
// src: PC_PDB_2019 0x1412adee0
UI_MESSAGE_RESULTS MessageBoxMenu::ProcessMessage(UIMessage& arMessage)
{
    switch (arMessage.eType) {
    case kMessage_Show:
        if (BSTSingletonSDMBase_pinstanceS_MessageMenuManager->count == 0 || TES_bLoadingMenuOpen) {
            return kMessageResult_Ignore;
        }
        SendHUDMessage_PushHudMode(HUDMode::QMessageMode());
        ShowMessage();
        return kMessageResult_Handled;
    case kMessage_Hide:
        if (BSTSingletonSDMBase_pinstanceS_MessageMenuManager->count != 0) {
            ShowMessage();
            return kMessageResult_Ignore;
        }
        SendHUDMessage_PopHudMode(HUDMode::QMessageMode());
        return kMessageResult_Handled;
    default:
        return IMenu::ProcessMessage(arMessage);
    }
}
}   // namespace ns_MessageBoxMenu_ProcessMessage

// @f4 0x1412adf70  game/interface/menus/MessageBoxMenu.cpp:483
namespace ns_MessageBoxMenu_ProcessEvent {
struct MovieInterface;
struct MovieValue;
struct MovieEventSource;

struct MenuObject
{
    MovieInterface* movie;
    uint32_t valueType;
    void* object;
};

struct MessageBoxMenuBase
{
    MenuObject root;
    uint8_t menuState[0xa8];
};


struct MenuInvalidationSink
{
    const void* dispatch;

    uint32_t MessageBoxMenu_ProcessEvent(const MenuModeChangeEvent& event, MovieEventSource* source);
};

struct MessageBoxMenu
{
    MessageBoxMenuBase menu;
    MenuInvalidationSink sink;
};

bool Scaleform_GFx_Value_ObjectInterface_Invoke(MovieInterface* movie, void* object, MovieValue* result,
                   const char* method, const MovieValue* arguments, size_t count,
                   bool displayObject);

uint32_t MenuInvalidationSink::MessageBoxMenu_ProcessEvent(const MenuModeChangeEvent& arEvent, MovieEventSource* source)
{
    if (arEvent.bEnteringMenuMode)
    {
        const char* menuAddress = reinterpret_cast<const char*>(this) - offsetof(MessageBoxMenu, sink);
        const MenuObject& root = reinterpret_cast<const MessageBoxMenu*>(menuAddress)->menu.root;
        const bool displayObject = (root.valueType & 0x8f) == 0x0a;
        Scaleform_GFx_Value_ObjectInterface_Invoke(root.movie, root.object, 0, "InvalidateMenu", 0, 0, displayObject);
    }
    return Continue;
}
}   // namespace ns_MessageBoxMenu_ProcessEvent

// @f4 0x1412ae720  game/interface/menus/MessageBoxMenu.cpp:38
struct nsMessageBoxMenu_MessageDataCompare_Item
{
    uint8_t unk00[0x60];
    int32_t order; // 0x60
};

// Reasoned: three-way comparison by order (0x60).
int32_t nsMessageBoxMenu_MessageDataCompare(const nsMessageBoxMenu_MessageDataCompare_Item* a, const nsMessageBoxMenu_MessageDataCompare_Item* b)
{
    if (a->order > b->order)
        return 1;
    return b->order > a->order ? -1 : 0;
}

// @f4 0x1412ae750  game/interface/menus/MessageBoxMenu.cpp:393
namespace ns_GetMenuModeMenuNames {
extern "C" void atexit_atonexit(void(*)());
extern uint32_t S9_MessageBoxMenu;
extern uint8_t UseMenuModeIfOpenA_S[];
extern uint32_t UseMenuModeIfOpenA_S_iAllocSize;
extern uint8_t UseMenuModeIfOpenA_S_iSize[];
extern uint8_t BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern uint8_t BSTArrayBase_IAllocatorFunctor_vftable;
void BSTArrayHeapAllocator_ctor(void*);
void BSTArrayBase_ctor(void*);
void BSTArrayBase_InitialReserve(void*, void*, int, int);
int BSTArrayBase_AddUninitialized(void*, void*, int, int);
extern "C" void BSFixedString_ctor_2(void* dest, const void* src);
void atexit_anonymous_namespace_GetMenuModeMenuNames_UseMenuModeIfOpenA_S();
extern "C" void* InterfaceStrings_QBarterMenu();
extern "C" void* InterfaceStrings_QContainerMenu();
extern "C" void* InterfaceStrings_QExamineMenu();
extern "C" void* InterfaceStrings_QLockpickingMenu();
extern "C" void* InterfaceStrings_QMainMenu();
extern "C" void* InterfaceStrings_QPauseMenu();
extern "C" void* InterfaceStrings_QSPECIALMenu();
extern "C" void* InterfaceStrings_QSleepWaitMenu();
extern "C" void* InterfaceStrings_QTerminalMenu() throw();
extern "C" void* InterfaceStrings_QWorkshopMenu();

void* GetMenuModeMenuNames()
{
    uint32_t init = S9_MessageBoxMenu;
    void** vftable = (void**)&BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
    if ((init & 1) == 0) {
        S9_MessageBoxMenu = init | 1;
        BSTArrayHeapAllocator_ctor(&UseMenuModeIfOpenA_S);
        BSTArrayBase_ctor(&UseMenuModeIfOpenA_S_iSize);
        void* functor[2];
        functor[0] = vftable;
        functor[1] = &UseMenuModeIfOpenA_S;
        BSTArrayBase_InitialReserve(&UseMenuModeIfOpenA_S_iSize, functor, 10, 8);
        atexit_atonexit(atexit_anonymous_namespace_GetMenuModeMenuNames_UseMenuModeIfOpenA_S);
    }
    if (*(uint32_t*)&UseMenuModeIfOpenA_S_iSize == 0) {
        void* name;
        uint32_t index;
        void* functor[2];
        void* base;

        name = InterfaceStrings_QBarterMenu();
        functor[0] = vftable;
        functor[1] = &UseMenuModeIfOpenA_S;
        index = BSTArrayBase_AddUninitialized(&UseMenuModeIfOpenA_S_iSize, functor, UseMenuModeIfOpenA_S_iAllocSize, 8);
        functor[0] = (void*)&BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != 0xffffffff) {
            base = (uint8_t*)*(void**)&UseMenuModeIfOpenA_S + (uint64_t)index * 8;
            if (base != nullptr) BSFixedString_ctor_2(base, name);
        }

        name = InterfaceStrings_QContainerMenu();
        functor[0] = vftable;
        functor[1] = &UseMenuModeIfOpenA_S;
        index = BSTArrayBase_AddUninitialized(&UseMenuModeIfOpenA_S_iSize, functor, UseMenuModeIfOpenA_S_iAllocSize, 8);
        functor[0] = (void*)&BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != 0xffffffff) {
            base = (uint8_t*)*(void**)&UseMenuModeIfOpenA_S + (uint64_t)index * 8;
            if (base != nullptr) BSFixedString_ctor_2(base, name);
        }

        name = InterfaceStrings_QExamineMenu();
        functor[0] = vftable;
        functor[1] = &UseMenuModeIfOpenA_S;
        index = BSTArrayBase_AddUninitialized(&UseMenuModeIfOpenA_S_iSize, functor, UseMenuModeIfOpenA_S_iAllocSize, 8);
        functor[0] = (void*)&BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != 0xffffffff) {
            base = (uint8_t*)*(void**)&UseMenuModeIfOpenA_S + (uint64_t)index * 8;
            if (base != nullptr) BSFixedString_ctor_2(base, name);
        }

        name = InterfaceStrings_QLockpickingMenu();
        functor[0] = vftable;
        functor[1] = &UseMenuModeIfOpenA_S;
        index = BSTArrayBase_AddUninitialized(&UseMenuModeIfOpenA_S_iSize, functor, UseMenuModeIfOpenA_S_iAllocSize, 8);
        functor[0] = (void*)&BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != 0xffffffff) {
            base = (uint8_t*)*(void**)&UseMenuModeIfOpenA_S + (uint64_t)index * 8;
            if (base != nullptr) BSFixedString_ctor_2(base, name);
        }

        name = InterfaceStrings_QMainMenu();
        functor[0] = vftable;
        functor[1] = &UseMenuModeIfOpenA_S;
        index = BSTArrayBase_AddUninitialized(&UseMenuModeIfOpenA_S_iSize, functor, UseMenuModeIfOpenA_S_iAllocSize, 8);
        functor[0] = (void*)&BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != 0xffffffff) {
            base = (uint8_t*)*(void**)&UseMenuModeIfOpenA_S + (uint64_t)index * 8;
            if (base != nullptr) BSFixedString_ctor_2(base, name);
        }

        name = InterfaceStrings_QPauseMenu();
        functor[0] = vftable;
        functor[1] = &UseMenuModeIfOpenA_S;
        index = BSTArrayBase_AddUninitialized(&UseMenuModeIfOpenA_S_iSize, functor, UseMenuModeIfOpenA_S_iAllocSize, 8);
        functor[0] = (void*)&BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != 0xffffffff) {
            base = (uint8_t*)*(void**)&UseMenuModeIfOpenA_S + (uint64_t)index * 8;
            if (base != nullptr) BSFixedString_ctor_2(base, name);
        }

        name = InterfaceStrings_QSPECIALMenu();
        functor[0] = vftable;
        functor[1] = &UseMenuModeIfOpenA_S;
        index = BSTArrayBase_AddUninitialized(&UseMenuModeIfOpenA_S_iSize, functor, UseMenuModeIfOpenA_S_iAllocSize, 8);
        functor[0] = (void*)&BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != 0xffffffff) {
            base = (uint8_t*)*(void**)&UseMenuModeIfOpenA_S + (uint64_t)index * 8;
            if (base != nullptr) BSFixedString_ctor_2(base, name);
        }

        name = InterfaceStrings_QSleepWaitMenu();
        functor[0] = vftable;
        functor[1] = &UseMenuModeIfOpenA_S;
        index = BSTArrayBase_AddUninitialized(&UseMenuModeIfOpenA_S_iSize, functor, UseMenuModeIfOpenA_S_iAllocSize, 8);
        functor[0] = (void*)&BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != 0xffffffff) {
            base = (uint8_t*)*(void**)&UseMenuModeIfOpenA_S + (uint64_t)index * 8;
            if (base != nullptr) BSFixedString_ctor_2(base, name);
        }

        name = InterfaceStrings_QTerminalMenu();
        functor[0] = vftable;
        functor[1] = &UseMenuModeIfOpenA_S;
        index = BSTArrayBase_AddUninitialized(&UseMenuModeIfOpenA_S_iSize, functor, UseMenuModeIfOpenA_S_iAllocSize, 8);
        functor[0] = (void*)&BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != 0xffffffff) {
            base = (uint8_t*)*(void**)&UseMenuModeIfOpenA_S + (uint64_t)index * 8;
            if (base != nullptr) BSFixedString_ctor_2(base, name);
        }

        name = InterfaceStrings_QWorkshopMenu();
        functor[0] = vftable;
        functor[1] = &UseMenuModeIfOpenA_S;
        index = BSTArrayBase_AddUninitialized(&UseMenuModeIfOpenA_S_iSize, functor, UseMenuModeIfOpenA_S_iAllocSize, 8);
        functor[0] = (void*)&BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != 0xffffffff) {
            base = (uint8_t*)*(void**)&UseMenuModeIfOpenA_S + (uint64_t)index * 8;
            if (base != nullptr) BSFixedString_ctor_2(base, name);
        }
    }
    return &UseMenuModeIfOpenA_S;
}
}   // namespace ns_GetMenuModeMenuNames

// @f4 0x1412aeb50  bsmain/BSQueuedResourceCollection.h:216
namespace ns_MessageBoxMenu_lambda_3330387d_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* apList, void* apObject, unsigned int auiValue);

bool MessageBoxMenu_lambda_3330387d_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_BSAnimationDBData(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_MessageBoxMenu_lambda_3330387d_operator_call

// @f4 0x1412aebd0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_MessageBoxMenu_lambda_2d7773e0_operator_call {
struct Entry;
struct EntryTable;

struct Registry
{
    uint8_t registryState[0x200];
    EntryTable* GetTable()
    {
        return reinterpret_cast<EntryTable*>(this + 1);
    }
};

extern Registry* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(EntryTable* table, Entry* entry, uint32_t key);

bool MessageBoxMenu_lambda_2d7773e0_operator_call(const uint32_t* key, Entry* const* aHandle)
{
    Entry* value = *aHandle;
    if (value)
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB->GetTable(), value, *key);
    return false;
}
}   // namespace ns_MessageBoxMenu_lambda_2d7773e0_operator_call

// @f4 0x1412aec60  bsmain/BSQueuedResourceCollection.h:251
namespace ns_MessageBoxMenu_lambda_5d3e0a15_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool MessageBoxMenu_lambda_5d3e0a15_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_MessageBoxMenu_lambda_5d3e0a15_operator_call

// @f4 0x1412aecb0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_MessageBoxMenu_lambda_5d3e0a15_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool MessageBoxMenu_lambda_5d3e0a15_helper_func_cdecl(ManagedObject* const& aHandle)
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
}   // namespace ns_MessageBoxMenu_lambda_5d3e0a15_helper_func_cdecl

// @f4 0x1412aed30  bsmain/BSQueuedResourceCollection.h:251
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool MessageBoxMenu_lambda_148d110e_operator_call(void*, void** handle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, handle);
    return true;
}

// @f4 0x1412aed50  bsmain/BSQueuedResourceCollection.h:251
namespace ns_MessageBoxMenu_lambda_148d110e_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* owner, void* entry);

bool MessageBoxMenu_lambda_148d110e_helper_func_cdecl(void* aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_MessageBoxMenu_lambda_148d110e_helper_func_cdecl

// @f4 0x1412aeea0  bscore/bstarrayalg.h:137
namespace ns_ClearArray_MessageBoxData_BSTArrayHeapAllocator {
// ClearArray_MessageBoxData_BSTArrayHeapAllocator: deletes every item an array points to; then, when the array has a buffer, empties it and, when asked,
// also gives the buffer back. The items are a private polymorphic stand-in; the array uses the shared include/ types.

class MessageBoxData
{
public:
    virtual ~MessageBoxData();
};

struct ItemArray
{
    MessageBoxData** begin() { return base.size == 0 ? 0 : static_cast<MessageBoxData**>(allocator.data); }
    MessageBoxData** end() { return base.size == 0 ? 0 : static_cast<MessageBoxData**>(allocator.data) + base.size; }

    void ClearArray_MessageBoxData_BSTArrayHeapAllocator(bool release);

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

void ItemArray::ClearArray_MessageBoxData_BSTArrayHeapAllocator(bool abFreeMemory)
{
    for (MessageBoxData* item : *this)
        delete item;
    if (allocator.data)
    {
        if (abFreeMemory)
            allocator.Deallocate();
        base.size = 0;
    }
}
}   // namespace ns_ClearArray_MessageBoxData_BSTArrayHeapAllocator

// @f4 0x1412aef60  bscore/bstarrayalg.inl:262
namespace ns_FindFirstGreaterEqualSorted_MessageBoxData {
// addr: 0x140cf51f0
// src: Fallout 4 PC_PDB_2019 0x140cf51f0 (FindFirstGreaterEqualSorted, BGSSaveLoadFileEntry pointer array with a comparison function)

class BGSSaveLoadFileEntry;

struct LocalBSTArray {
    BGSSaveLoadFileEntry** data;
    uint32_t capacity;
    uint32_t pad0c;
    uint32_t size;

    BGSSaveLoadFileEntry* const& operator[](uint32_t auiIndex) const { return data[auiIndex]; }
};

// Binary search of a sorted array with a three-way comparison (value against element): the index of an equal
// element, else the index where the value would be inserted.
unsigned int FindFirstGreaterEqualSorted_MessageBoxData(const LocalBSTArray& arArray, BGSSaveLoadFileEntry* const& arValue,
                           int (&arFunctor)(BGSSaveLoadFileEntry*, BGSSaveLoadFileEntry*))
{
    int iFound = -1;
    int iLow = 0;
    if (arArray.size == 0) {
        iFound = iLow;
    } else {
        int iHigh = static_cast<int>(arArray.size) - 1;
        while (iLow <= iHigh && iFound == -1) {
            const int iMid = ((iHigh - iLow) >> 1) + iLow;
            const int iResult = arFunctor(arValue, arArray[iMid]);
            if (iResult > 0) {
                iLow = iMid + 1;
            } else if (iResult < 0) {
                iHigh = iMid - 1;
            } else {
                iFound = iMid;
            }
        }
        if (iFound == -1) {
            iFound = iLow;
        }
    }
    return iFound;
}
}   // namespace ns_FindFirstGreaterEqualSorted_MessageBoxData

// @f4 0x1412af000  bscore/bstarrayalg.inl:210
namespace ns_FindFirstGreaterEqualSorted_MessageBoxData_int_bool {
// solved-twin starting_draft (f4decomp maintainers), ported by TW-twin-1 (kylechoidev)

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    unsigned int GetSize() const { return size; }

    const T& operator[](unsigned int index) const {
        return static_cast<const T*>(this->data)[index];
    }
};

class BGSSaveLoadFileEntry;
typedef int CompareSaveEntries(BGSSaveLoadFileEntry*, BGSSaveLoadFileEntry*);

// src: PC_PDB_2019 0x1412af000
template <class T, class Compare, class Allocator, class Key>
unsigned int FindFirstGreaterEqualSorted(const BSTArray<T, Allocator>& arArray,
    const Key& arValue, const Compare& arFunctor, bool& arbFoundExact);

template <>
unsigned int FindFirstGreaterEqualSorted<BGSSaveLoadFileEntry*, CompareSaveEntries, BSTArrayHeapAllocator, BGSSaveLoadFileEntry*>(const BSTArray<BGSSaveLoadFileEntry*, BSTArrayHeapAllocator>& arArray,
    BGSSaveLoadFileEntry* const& arValue, CompareSaveEntries& arFunctor, bool& arbFoundExact) {
    arbFoundExact = false;
    int match = -1;
    int lower = 0;
    const unsigned int count = arArray.GetSize();
    if (count == 0) {
        match = lower;
    } else {
        int upper = count - 1;
        while (lower <= upper && match == -1) {
            int middle = lower + ((upper - lower) >> 1);
            int comparison = arFunctor(arValue, arArray[middle]);
            if (comparison > 0) {
                lower = middle + 1;
            } else if (comparison < 0) {
                upper = middle - 1;
            } else {
                match = middle;
                arbFoundExact = true;
            }
        }
        if (match == -1)
            match = lower;
    }

    return match;
}
}   // namespace ns_FindFirstGreaterEqualSorted_MessageBoxData_int_bool

// @f4 0x1412af0a0  bscore/BSTArray.h:676
namespace ns_BSTArray_ForEach_MessageBoxData {
class MessageBoxData
{
public:
    virtual void unknown000(int value);
};

class ItemArray
{
public:
    bool empty() const { return count == 0; }
    MessageBoxData** begin() const { return empty() ? 0 : data; }
    MessageBoxData** end() const { return empty() ? 0 : data + count; }

    uint32_t BSTArray_ForEach_MessageBoxData();

    MessageBoxData** data;
    uint8_t unknown010[0x8];
    uint32_t count;
};

uint32_t ItemArray::BSTArray_ForEach_MessageBoxData()
{
    for (MessageBoxData* item : *this)
    {
        if (item != 0)
            item->unknown000(1);
    }
    return BSContainer::Continue;
}
}   // namespace ns_BSTArray_ForEach_MessageBoxData

// @f4 0x1412af100  bscore/bstarrayalg.inl:336
namespace ns_SortedInsert_MessageBoxData {
class SortedPointerArray;
class ArrayEntry;
typedef int (*EntryCompare)(const ArrayEntry*, const ArrayEntry*);

extern int32_t FindFirstGreaterEqualSorted_MessageBoxData(const SortedPointerArray* entries, ArrayEntry* const& entry, EntryCompare compare);
extern void BSTArray_MessageBoxData_BSTArrayHeapAllocator_Insert(SortedPointerArray* entries, uint32_t index, ArrayEntry* const& entry);

int32_t SortedInsert_MessageBoxData(SortedPointerArray* arArray, ArrayEntry* const& arValue, EntryCompare arFunctor)
{
    const int32_t index = FindFirstGreaterEqualSorted_MessageBoxData(arArray, arValue, arFunctor);
    if (index != -1)
        BSTArray_MessageBoxData_BSTArrayHeapAllocator_Insert(arArray, index, arValue);
    return index;
}
}   // namespace ns_SortedInsert_MessageBoxData

// @f4 0x1412af140  bsmenu/components/BSGFxObject.h:73
namespace ns_BSGFxObject_make_unique_ptr_MessageBoxMenu {
extern "C" void MemoryManager_UpdateInitState(void* owner, void* lock);
extern "C" void* MemoryManager_Allocate(void* self, uint64_t size, uint32_t a3, bool a4);
extern "C" void* MessageBoxMenu_FXMessageBoxMenu_ctor(void* object, void* arg2);
extern "C" uint8_t MemoryManager_Instance_cbuffer[];
extern "C" uint32_t MemoryManager_Instance_uiinitFence;

// A reference-counted object.  src: reasoned name
struct BSGFxShaderFXTarget
{
    void (**m_pVtable)(void* self, int flags);  // 0x00
};

// A pointer that owns a reference.  src: reasoned name
struct RefPtr
{
    BSGFxShaderFXTarget* m_pObject;

    RefPtr(BSGFxShaderFXTarget* p = NULL) : m_pObject(p) {}

    RefPtr& operator=(const RefPtr& rhs)
    {
        if (this != &rhs)
        {
            BSGFxShaderFXTarget* p = rhs.m_pObject;
            if (p != m_pObject)
            {
                if (m_pObject)
                    m_pObject->m_pVtable[0](m_pObject, 1);
                m_pObject = p;
            }
        }
        else
        {
            if (rhs.m_pObject)
                rhs.m_pObject->m_pVtable[0](rhs.m_pObject, 1);
        }
        return *this;
    }
};

// src: reasoned name — creates the object and stores it in the pointer.
void BSGFxObject_make_unique_ptr_MessageBoxMenu(RefPtr* self, void* arParam1)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    BSGFxShaderFXTarget* object = (BSGFxShaderFXTarget*)MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 0x210, 0, false);
    if (object)
        object = (BSGFxShaderFXTarget*)MessageBoxMenu_FXMessageBoxMenu_ctor(object, arParam1);
    else
        object = NULL;

    RefPtr temp(object);
    *self = temp;
}
}   // namespace ns_BSGFxObject_make_unique_ptr_MessageBoxMenu

// @f4 0x1412af200  bscore/BSTArray.inl:43
extern "C" {
void BSTArrayHeapAllocator_ctor(void* self);
void BSTArrayBase_ctor(void* self);
}

// BSTArray_MessageBoxData_BSTArrayHeapAllocator_ctor: construct the array allocator and base, then return it.
void* BSTArray_MessageBoxData_BSTArrayHeapAllocator_ctor(void* array)
{
    BSTArrayHeapAllocator_ctor(array);
    BSTArrayBase_ctor((char*)array + 0x10);
    return array;
}

// @f4 0x1412af2c0  bsmenu/tmenufactory.h:39
namespace ns_TMenuFactory_MessageBoxMenu_g_pMessageBoxMenuNameA_ctor {
struct UI;
struct UIPool;
struct Menu;
struct Registration;
struct Argument;

extern UI* BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;
extern UIPool BSTSingletonSDMOpStaticBuffer_UI_QBuffer_cBuffer;
UI* UI_ctor(UIPool* pool);
Menu* TMenuFactory_MessageBoxMenu_g_pMessageBoxMenuNameA_CreateMenu(Argument* argument);
void UI_RegisterMenu(UI* ui, const char* name, Menu* (*create)(Argument*), Argument* argument);

// Registers the MessageBoxMenu creator with the UI, creating the UI on first use.  src: STRING "MessageBoxMenu"
Registration* TMenuFactory_MessageBoxMenu_g_pMessageBoxMenuNameA_ctor(Registration* registration, Argument* apfStaticUpdate)
{
    if (!BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer)
        BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer = UI_ctor(&BSTSingletonSDMOpStaticBuffer_UI_QBuffer_cBuffer);
    UI_RegisterMenu(BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer, "MessageBoxMenu", TMenuFactory_MessageBoxMenu_g_pMessageBoxMenuNameA_CreateMenu, apfStaticUpdate);
    return registration;
}
}   // namespace ns_TMenuFactory_MessageBoxMenu_g_pMessageBoxMenuNameA_ctor

// @f4 0x1412af320  game/interface/UIMessageData.h:169
namespace ns_MessageBoxData_ctor {
extern const char str_empty[];
struct BSStringT;
void BSStringT_char_1_DynamicMemoryManagementPol_Set(BSStringT* text, const char* source, unsigned int maxLen) throw();
struct BSStringT {
    BSStringT() throw() {}
    BSStringT(const BSStringT* source) throw() : pString(0), sLen(0) { BSStringT_char_1_DynamicMemoryManagementPol_Set(this, source->pString ? source->pString : str_empty, 0); }
    char* pString;      // 0x00
    uint32_t sLen;      // 0x08
};

class UIDataBase_UIMessage_ctor
{
public:
    UIDataBase_UIMessage_ctor() throw();
    virtual ~UIDataBase_UIMessage_ctor() throw();
    uint8_t pad[0x10];
};

struct ButtonList {
    void* data;
    uint64_t pad[2];
    void BSTArray_ctor_MessageBoxMenu(const ButtonList* other) throw();
};


struct SmartRef {
    RefObject* object;
};

class MessageBoxData : public UIDataBase_UIMessage_ctor
{
public:
    MessageBoxData(const BSStringT* title, const BSStringT* message, const ButtonList* buttons,
        const SmartRef& callback, int a, int b, uint8_t c, uint8_t d) throw();
    virtual ~MessageBoxData() throw();

    BSStringT title;      // 0x18
    BSStringT message;    // 0x28
    ButtonList buttons;   // 0x38
    int a;                          // 0x50
    SmartRef callback;    // 0x58
    int b;                          // 0x60
    uint8_t c;                      // 0x64
    uint8_t d;                      // 0x65
};

MessageBoxData::MessageBoxData(const BSStringT* arHeader, const BSStringT* arBody,
    const ButtonList* arButtonText, const SmartRef& arCallback, int aWarningContext, int aeDepth, uint8_t abModal, uint8_t abEnsureUnique) throw()
    : title(arHeader), message(arBody)
{
    buttons.BSTArray_ctor_MessageBoxMenu(arButtonText);
    a = aWarningContext;
    callback.object = arCallback.object;
    if (arCallback.object)
        _InterlockedIncrement(&arCallback.object->refCount);
    b = aeDepth;
    c = abModal;
    d = abEnsureUnique;
}
}   // namespace ns_MessageBoxData_ctor

// @f4 0x1412af400  bscore/BSTArray.inl:155
namespace ns_BSTArray_MessageBoxData_BSTArrayHeapAllocator_dtor {
void BSTArrayBase_dtor(BSTArrayBase* base);               // destructor
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator); // destructor

// A BSTArray whose elements need no destruction.
struct Array : BSTArrayHeapAllocator, BSTArrayBase
{
    void BSTArray_MessageBoxData_BSTArrayHeapAllocator_dtor();
};

// Destructor: frees the storage.
void Array::BSTArray_MessageBoxData_BSTArrayHeapAllocator_dtor()
{
    if (data)
    {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_MessageBoxData_BSTArrayHeapAllocator_dtor

// @f4 0x1412af490
namespace ns_MessageBoxMenu_FXMessageBoxMenu_dtor {
struct Memberb0
{
	char data[0xb0];
};


struct FXMessageBoxMenu
{
	char pad00[0xb0];
	Memberb0 kb0;
	BSGFxShaderFXTarget k160;
};
void BSGFxShaderFXTarget_dtor(void* apThis);

void MessageBoxMenu_FXMessageBoxMenu_dtor(FXMessageBoxMenu* apThis)
{
	BSGFxShaderFXTarget_dtor(&apThis->k160);
	BSGFxShaderFXTarget_dtor(&apThis->kb0);
	BSGFxShaderFXTarget_dtor(apThis);
}
}   // namespace ns_MessageBoxMenu_FXMessageBoxMenu_dtor

// @f4 0x1412af4c0
namespace ns_MessageBoxData_dtor {
extern const unsigned char IUIMessageData_vftable[];
extern unsigned char MemoryManager_Instance_cbuffer[];
extern unsigned int MemoryManager_Instance_uiinitFence;

extern void BSTArray_dtor_CreationClubMenu(void* array);                                      // BSTArray<BSStringT>::~BSTArray  // src: PDB 1.10.155
extern void MemoryManager_UpdateInitState(void* buffer, unsigned int* fence);                // MemoryManager::UpdateInitState  // src: PDB 1.10.155
extern void MemoryManager_Deallocate(void* buffer, void* ptr, bool zero);               // MemoryManager::Deallocate  // src: PDB 1.10.155
extern void UIMessage_dtor(void* thisPtr);                                    // UIMessage::~UIMessage  // src: PDB 1.10.155

struct IMessageBoxCallback {
    virtual void Destroy(unsigned int flags);
    volatile long refCount;
};

template <class T>
struct BSTSmartPointer {
    T* pPtr;
};

struct BSString {
    char* pString;
    uint16_t length;
    uint16_t maxLength;
};

struct MessageBoxData {
    const void* vtable;                                                      // 0x00
    char pad08[0x10];                                                        // 0x08
    BSString strHeaderText;                                                  // 0x18
    BSString strBodyText;                                                    // 0x28
    char kButtonText[0x18];                                                  // 0x38
    uint32_t warningContext;                                                 // 0x50
    BSTSmartPointer<IMessageBoxCallback> pCallback;                          // 0x58
};

// MessageBoxData::~MessageBoxData  // src: PDB 1.10.155
void MessageBoxData_dtor(MessageBoxData* thisPtr)
{
    IMessageBoxCallback* callback = thisPtr->pCallback.pPtr;
    if (callback != nullptr && _InterlockedDecrement(&callback->refCount) == 0) {
        callback->Destroy(1);
    }

    BSTArray_dtor_CreationClubMenu(&thisPtr->kButtonText);

    char* bodyString = thisPtr->strBodyText.pString;
    if (bodyString != nullptr) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, bodyString, false);
        thisPtr->strBodyText.pString = nullptr;
    }

    char* headerString = thisPtr->strHeaderText.pString;
    if (headerString != nullptr) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, headerString, false);
        thisPtr->strHeaderText.pString = nullptr;
    }

    thisPtr->vtable = IUIMessageData_vftable;
    UIMessage_dtor(thisPtr);
}
}   // namespace ns_MessageBoxData_dtor

// @f4 0x1412af590  bssystem/BSTSmartPointer.h:194
// A reference-counted object; slot 0 is its deleting destructor.
struct RefCounted {
    virtual void DeleteThis(uint32_t flags);
    long refCount;  // 08
};

// NiPointer / BSTSmartPointer.
struct SmartPointer {
    RefCounted* object;

    SmartPointer* BSTSmartPointer_operator_assign_IMessageBoxCallback(const SmartPointer& other);
};

// operator=: take a reference to the other pointer's object and release the old one.
SmartPointer* SmartPointer::BSTSmartPointer_operator_assign_IMessageBoxCallback(const SmartPointer& other)
{
    RefCounted* newObject = other.object;
    RefCounted* oldObject = object;
    if (newObject != oldObject)
    {
        if (newObject != NULL)
        {
            _InterlockedIncrement(&newObject->refCount);
        }
        object = newObject;
        if (oldObject != NULL && _InterlockedDecrement(&oldObject->refCount) == 0)
        {
            oldObject->DeleteThis(1);
        }
    }
    return this;
}

// @f4 0x1412af650  bscore/bstarrayalg.h:114
int BSContainer_ArrayElementDeleter_MessageBoxData_operator_call(void* owner, Interface* object)
{
    if (object != NULL)
    {
        object->unknown000(1);
    }
    return 1;
}

// @f4 0x1412af674
namespace ns_MessageBoxMenu_FXMessageBoxMenu_vector_deleting_dtor {
namespace MessageBoxMenu {

struct FXMessageBoxMenuPrimaryBase {
    virtual ~FXMessageBoxMenuPrimaryBase();
    char pad[0x48];
};

struct FXMessageBoxMenuSecondaryBase {
    virtual ~FXMessageBoxMenuSecondaryBase();
};

class FXMessageBoxMenu : public FXMessageBoxMenuPrimaryBase, public FXMessageBoxMenuSecondaryBase {
public:
    // src: RTTI 0x1412af674
    virtual ~FXMessageBoxMenu();
};

} // namespace MessageBoxMenu

template <class T>
void InstantiateVtable() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable<MessageBoxMenu::FXMessageBoxMenu>();
}   // namespace ns_MessageBoxMenu_FXMessageBoxMenu_vector_deleting_dtor

// @f4 0x1412af680
namespace ns_MessageBoxMenu_vector_deleting_dtor {
struct ThunkPrimaryBase {
    virtual ~ThunkPrimaryBase();
    virtual void MessageBoxMenu_scalar_deleting_dtor();
    char pad[0x8];
};

struct ThunkSecondaryBase {
    virtual void MessageBoxMenu_scalar_deleting_dtor();
};

class MessageBoxMenu : public ThunkPrimaryBase, public ThunkSecondaryBase {
public:
    // src: RTTI 0x1412af680
    virtual void MessageBoxMenu_scalar_deleting_dtor();
};

template <class T>
void InstantiateVtable() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable<MessageBoxMenu>();
}   // namespace ns_MessageBoxMenu_vector_deleting_dtor

// @f4 0x1412af6a0
namespace ns_MessageBoxMenu_FXMessageBoxMenu_scalar_deleting_dtor {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* apManager, int* apState);

struct BSGFxShaderFXTarget
{
	char data[0xb0];
};


struct FXMessageBoxMenu
{
	char pad00[0xb0];
	BSGFxShaderFXTarget BGRect_mc;
	BSGFxShaderFXTarget BGRectBlack_mc;
};
void BSGFxShaderFXTarget_dtor(void* apThis);

FXMessageBoxMenu* MessageBoxMenu_FXMessageBoxMenu_scalar_deleting_dtor(FXMessageBoxMenu* apThis, unsigned int auiFlags)
{
	BSGFxShaderFXTarget_dtor(&apThis->BGRectBlack_mc);
	BSGFxShaderFXTarget_dtor(&apThis->BGRect_mc);
	BSGFxShaderFXTarget_dtor(apThis);
	if (auiFlags & 1)
	{
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Instance_cbuffer.Deallocate(apThis, false);
	}
	return apThis;
}
}   // namespace ns_MessageBoxMenu_FXMessageBoxMenu_scalar_deleting_dtor

// @f4 0x1412af710
namespace ns_MessageBoxData_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MessageBoxData_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* MessageBoxData_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    MessageBoxData_dtor(apArg1, apArg2);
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
}   // namespace ns_MessageBoxData_scalar_deleting_dtor

// @f4 0x1412af770
namespace ns_MessageBoxMenu_scalar_deleting_dtor {
extern "C" void MessageBoxMenu_dtor(void *obj);

extern "C" AllocatorStub *Scaleform_Memory_pGlobalHeap;

struct MessageBoxMenu
{
    // src: reasoned name - runs the base teardown and then, when the flag asks, returns the block to the global allocator.
    void *MessageBoxMenu_scalar_deleting_dtor(unsigned int flag);
};

void *MessageBoxMenu::MessageBoxMenu_scalar_deleting_dtor(unsigned int flag)
{
    MessageBoxMenu_dtor(this);

    if (flag & 1)
        Scaleform_Memory_pGlobalHeap->Free(this);

    return this;
}
}   // namespace ns_MessageBoxMenu_scalar_deleting_dtor

// @f4 0x1412af7c0  bscore/BSTArray.inl:1188
namespace ns_BSTArray_MessageBoxData_BSTArrayHeapAllocator_Clear {
struct MessageBoxData;  // MessageBoxData

// BSTArray<MessageBoxData*, BSTArrayHeapAllocator>
struct MessageBoxDataPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void MessageBoxDataPtrArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_MessageBoxData_BSTArrayHeapAllocator_Clear

// @f4 0x1412af890  bscore/BSTArray.inl:745
namespace ns_BSTArray_MessageBoxData_BSTArrayHeapAllocator_Insert {
struct PtrArray : public BSTArrayHeapAllocator
{
    BSTArrayBase base;          // 0x10
};

bool BSTArrayBase_InsertUninitialized(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& allocator, void* data, uint32_t capacity, uint32_t index, uint32_t itemSize);

bool BSTArray_MessageBoxData_BSTArrayHeapAllocator_Insert(PtrArray* array, uint32_t aiIndex, void** aValue)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(array);
    bool inserted = BSTArrayBase_InsertUninitialized(&array->base, functor, array->data, array->capacity, aiIndex, sizeof(void*));
    if (inserted)
        new (&((void**)array->data)[aiIndex]) (void*)(*aValue);
    return inserted;
}
}   // namespace ns_BSTArray_MessageBoxData_BSTArrayHeapAllocator_Insert

// @f4 0x1412af900  bscore/BSTArray.inl:1024
namespace ns_BSTArray_MessageBoxData_BSTArrayHeapAllocator_InsertUninitialized {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void BSTArray_MessageBoxData_BSTArrayHeapAllocator_InsertUninitialized(uint32_t count);
};

void BSTArrayBase_InsertUninitialized(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, void* data, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Changes the array to the count, growing through the allocator.
void Array::BSTArray_MessageBoxData_BSTArrayHeapAllocator_InsertUninitialized(uint32_t aiIndex)
{
    uint32_t oldCapacity = capacity;
    void* oldData = data;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    BSTArrayBase_InsertUninitialized(this, functor, oldData, oldCapacity, aiIndex, 8);
}
}   // namespace ns_BSTArray_MessageBoxData_BSTArrayHeapAllocator_InsertUninitialized

// @f4 0x142ace880  bsmain/bspointerhandlemanager.h:615
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_MessageBoxMenu {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_MessageBoxMenu();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_MessageBoxMenu() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_MessageBoxMenu);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_MessageBoxMenu

// @f4 0x142ace8b0  bsmain/bspointerhandlemanager.h:614
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_MessageBoxMenu {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_MessageBoxMenu()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_MessageBoxMenu

// @f4 0x142ace8c0  bsresource/BSResourceEntryDB.h:534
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

// @f4 0x142ace910  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_MessageBoxMenu {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_MessageBoxMenu();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_MessageBoxMenu()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_MessageBoxMenu);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_MessageBoxMenu

// @f4 0x142ace920  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_MessageBoxMenu {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_MessageBoxMenu();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_MessageBoxMenu()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_MessageBoxMenu);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_MessageBoxMenu

// @f4 0x142ace930  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_MessageBoxMenu[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_MessageBoxMenu()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_MessageBoxMenu, 0);
}

// @f4 0x142ace940  game/interface/menus/MessageBoxMenu.cpp:27
namespace ns_init_g_MessageBoxMenuFactory {
struct MenuRegistry;

extern MenuRegistry* BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;
extern char BSTSingletonSDMOpStaticBuffer_UI_QBuffer_cBuffer;

MenuRegistry* UI_ctor(void* source);
void TMenuFactory_MessageBoxMenu_g_pMessageBoxMenuNameA_CreateMenu();
void UI_RegisterMenu(MenuRegistry* registry, const char* name, void (*creator)(), void* arg);

// Registers the "MessageBoxMenu" creator with the lazily fetched registry.
void init_g_MessageBoxMenuFactory()
{
    if (!BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer)
        BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer = UI_ctor(&BSTSingletonSDMOpStaticBuffer_UI_QBuffer_cBuffer);
    UI_RegisterMenu(BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer, "MessageBoxMenu", TMenuFactory_MessageBoxMenu_g_pMessageBoxMenuNameA_CreateMenu, 0);
}
}   // namespace ns_init_g_MessageBoxMenuFactory

// @f4 0x142bf51d0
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

// @f4 0x142bf5230
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_MessageBoxMenu {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_MessageBoxMenu()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_MessageBoxMenu

// @f4 0x142bf5240
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_MessageBoxMenu {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_MessageBoxMenu()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_MessageBoxMenu

// @f4 0x142bf5250
extern "C" void BSFixedString_dtor(void* self);
extern "C" void BSTArrayBase_dtor(void* self);
extern "C" void BSTArrayHeapAllocator_dtor(void* self);

extern "C" void* UseMenuModeIfOpenA_S;
extern "C" uint32_t UseMenuModeIfOpenA_S_iSize;

extern "C" void atexit_anonymous_namespace_GetMenuModeMenuNames_UseMenuModeIfOpenA_S()
{
    void* data = UseMenuModeIfOpenA_S;
    if (data != nullptr) {
        uint32_t size = UseMenuModeIfOpenA_S_iSize;
        if (size != 0) {
            uint8_t* p = static_cast<uint8_t*>(data);
            for (uint32_t i = 0; i < size; ++i) {
                BSFixedString_dtor(p);
                p += 8;
            }
        }
        reinterpret_cast<BSTArrayHeapAllocator*>(&UseMenuModeIfOpenA_S)->Deallocate();
        UseMenuModeIfOpenA_S_iSize = 0;
    }
    BSTArrayBase_dtor(&UseMenuModeIfOpenA_S_iSize);
    BSTArrayHeapAllocator_dtor(&UseMenuModeIfOpenA_S);
}
