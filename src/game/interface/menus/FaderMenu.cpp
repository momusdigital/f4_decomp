// Functions of game/interface/menus/FaderMenu in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <stdint.h>
#include "Setting.h"
#include <memory>
#include "MemoryManager.h"
#include <new>
#include "shared/AllocatorStub.h"
#include "shared/BSTArrayIterator.h"
#include "shared/EntryManager.h"
#include "shared/LockFields.h"
#include "shared/ManagedObject.h"
#include "shared/NiPtrElem.h"
#include "shared/NiRefObj.h"
#include "shared/BSGFxShaderFXTarget.h"
#include "types/IUIMessageData.h"
#include "shared/NiColorA.h"

// @f4 0x14126d4e0  game/interface/menus/FaderMenu.cpp:83
namespace ns_FaderMenu_dtor {
uint64_t BSTValueEventSource_FaderMenuDisplayState_dtor(uint64_t);
uint64_t GameMenuBase_dtor(uint64_t);
class DispatchInterface_89 {
public:

    virtual uint64_t Invoke(uint32_t) = 0;
};
class BSGFxShaderFXTarget {
public:

    virtual uint64_t Invoke(uint32_t) = 0;
};
struct InterlockedWord4At8 {
    uint8_t precedingFields[8];
    volatile long value;
};
class DispatchInterface_5d {
public:

    virtual uint64_t Invoke(uint32_t) = 0;
};
class IFadeDoneCallback {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t OnFadeComplete() = 0;
};

extern unsigned char FaderMenu_vftable_SWFToCodeFunctionHandler[];
extern unsigned char FaderMenu_vftable_BSInputEventUser[];

struct FaderMenu {
    uint8_t unknown0[224];
    uint64_t FadeRect_mc;
    uint64_t LoadingIcon;
    uint64_t m_FadeCallback;
};

uint64_t FaderMenu_dtor(const FaderMenu* typed1)
{
    *reinterpret_cast<uint64_t*>((reinterpret_cast<uintptr_t>(typed1) + 0xf8) - 0xf8) = reinterpret_cast<uintptr_t>(FaderMenu_vftable_SWFToCodeFunctionHandler);
    *reinterpret_cast<uint64_t*>((reinterpret_cast<uintptr_t>(typed1) + 0xf8) - 0xe8) = reinterpret_cast<uintptr_t>(FaderMenu_vftable_BSInputEventUser);
    BSTValueEventSource_FaderMenuDisplayState_dtor((reinterpret_cast<uintptr_t>(typed1) + 0xf8));
    const uint64_t value491 = typed1->m_FadeCallback;
    if (!(value491 == 0)) {
        const uint64_t value611 = *reinterpret_cast<const uint64_t*>(value491);
        reinterpret_cast<IFadeDoneCallback*>(value491)->OnFadeComplete();
    }
    const uint64_t value671 = typed1->m_FadeCallback;
    if (!(value671 == 0)) {
        const uint32_t atomicValue791 = static_cast<uint32_t>(_InterlockedDecrement(&reinterpret_cast<InterlockedWord4At8*>(value671)->value));
        if (!(atomicValue791 != 0)) {
            const uint64_t value851 = *reinterpret_cast<const uint64_t*>(value671);
            reinterpret_cast<DispatchInterface_5d*>(value671)->Invoke(1);
        }
    }
    const uint64_t value951 = typed1->LoadingIcon;
    if (!(value951 == 0)) {
        const uint64_t value1071 = *reinterpret_cast<const uint64_t*>(value951);
        reinterpret_cast<BSGFxShaderFXTarget*>(value951)->Invoke(1);
    }
    const uint64_t value1171 = typed1->FadeRect_mc;
    if (!(value1171 == 0)) {
        const uint64_t value1291 = *reinterpret_cast<const uint64_t*>(value1171);
        reinterpret_cast<DispatchInterface_89*>(value1171)->Invoke(1);
    }
    return GameMenuBase_dtor(reinterpret_cast<uintptr_t>(typed1));
}
}   // namespace ns_FaderMenu_dtor

// @f4 0x14126d580  game/interface/menus/FaderMenu.cpp:126
namespace ns_FaderMenu_ProcessMessage {

namespace Scaleform {
namespace GFx {
// A value passed between the game and its Scaleform movies (0x20 bytes).  src: PC_PDB_2019 (layout)
class Value {
public:
    enum ValueType {
        VT_Undefined = 0,
        VT_DisplayObject = 10,
        VTC_TypeMask = 0x8f,
    };
    // The movie side of a managed value.  src: PC_PDB_2019 (class name)
    class ObjectInterface {
    public:
        // src: PC_PDB_2019 (bound name)
        bool Invoke(void* data, Value* result, const char* name, const Value* args, unsigned __int64 argCount,
            bool isDisplayObject);
    };
    ValueType GetType() const { return ValueType(Type & VTC_TypeMask); }
    bool IsUndefined() const { return GetType() == VT_Undefined; }
    bool IsDisplayObject() const { return GetType() == VT_DisplayObject; }
    bool Invoke(const char* name, Value* result, const Value* args, unsigned __int64 argCount)
    {
        return pObjectInterface->Invoke(pData, result, name, args, argCount, IsDisplayObject());
    }
    bool Invoke(const char* name, Value* result = 0) { return Invoke(name, result, 0, 0); }

    ObjectInterface* pObjectInterface;
    ValueType Type;
    void* pData;
    void* DataAux;
};
}  // namespace GFx
}  // namespace Scaleform

// The engine's shared string.  src: PC_PDB_2019 (class name)
class BSFixedString {
public:
    bool operator==(const BSFixedString& other) const { return data == other.data; }
    const char* data;
};

// What a UI message asks of a menu.  src: PC_PDB_2019 (enum name); values src: modding community (CommonLibF4)
enum UI_MESSAGE_TYPE {
    kMessage_Show = 1,
    kMessage_Reshow = 2,
    kMessage_Hide = 3,
};

// What a menu did with a message.  src: PC_PDB_2019 (enum name); values src: modding community (CommonLibF4)
enum UI_MESSAGE_RESULTS {
    kMessageResult_Handled = 0,
    kMessageResult_Ignore = 1,
    kMessageResult_PassOn = 2,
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


class BSString;

// A UI message's data of a string, a name and a value.  src: PC_PDB_2019 (class name); layout src: modding community
// (CommonLibF4 BSUIMessageData)
class BSUIMessageData : public IUIMessageData {
public:
    BSString* data;               // +18
    BSFixedString fixedData;      // +20
};

// What a fade is opened with.  src: PC_PDB_2019 (struct name); layout src: reasoned (the controls flag at +31)
struct FaderData : public IUIMessageData {
    uint8_t pad18[0x19];
    bool blockPlayerInput;        // +31
};

// The names of the game's UI events.  src: PC_PDB_2019 (namespace name)
namespace InterfaceStrings {
    // src: PC_PDB_2019 (bound name)
    const BSFixedString& QClosingAllMenus();
}

// The player's controls.  src: PC_PDB_2019 (class name); layout src: reasoned (a flag at +251)
class PlayerControls {
public:
    uint8_t pad00[0x251];
    bool bBlockPlayerInput;              // +251
};
// The player controls singleton.  src: PC_PDB_2019 (PlayerControls* pinstanceS)
extern PlayerControls* BSTSingletonSDMBase_pinstanceS_PlayerControls;

// Whether a fade may be closed.  src: PC_PDB_2019 (bound name)
extern SettingT<INISettingCollection> bCloseMenu;

// What the fader shows.  src: PC_PDB_2019 (class name)
class FaderMenuDisplayState;

// An event source that keeps the last value it sent.  src: PC_PDB_2019 (class name); layout src: reasoned
template <class T>
class BSTValueEventSource {
public:
    virtual ~BSTValueEventSource();
    // src: PC_PDB_2019 (bound name)
    void ClearValueIfHasValue();
    uint8_t pad08[0x20];
};

// The callback a fade runs when it ends.  src: reasoned (the virtual destructor, the count at +8)
class IFadeDoneCallback {
public:
    virtual ~IFadeDoneCallback();
    volatile long refCount;           // +08
};

// A pointer that keeps its object alive with the object's own count.  src: PC_PDB_2019 (class name)
template <class T>
class BSTSmartPointer {
public:
    void reset()
    {
        T* object = pointer;
        if (object) {
            pointer = 0;
            if (_InterlockedDecrement(&object->refCount) == 0) {
                delete object;
            }
        }
    }
    T* pointer;
};

// The Scaleform callback side of a menu.  src: PC_PDB_2019 (class name and virtual order)
class SWFToCodeFunctionHandler {
public:
    virtual ~SWFToCodeFunctionHandler();
    virtual void Call(void* params);
    virtual void MapCodeObjectFunctions();
};

// A menu.  src: PC_PDB_2019 (class name and virtual order); layout src: reasoned (the movie object at +20)
class IMenu : public SWFToCodeFunctionHandler {
public:
    virtual UI_MESSAGE_RESULTS ProcessMessage(UIMessage& arMessage);
    uint8_t pad08[0x18];
    Scaleform::GFx::Value menuObj;   // +20
    uint8_t pad40[0xa0];
};

// The base of the game's menus.  src: PC_PDB_2019 (class name)
class GameMenuBase : public IMenu {
};

// The screen fade.  src: PC_PDB_2019 (class name and layout)
class FaderMenu : public GameMenuBase {
public:
    // Holds the fade's callback.  src: PC_PDB_2019 (class name)
    class FadeCallbackAccessor : public BSTSmartPointer<IFadeDoneCallback> {
    };

    virtual UI_MESSAGE_RESULTS ProcessMessage(UIMessage& arMessage);

protected:
    // src: PC_PDB_2019 (bound name)
    void InitFade(const FaderData& data, bool show);

public:
    std::unique_ptr<BSGFxShaderFXTarget> FadeRect_mc;               // +E0
    std::unique_ptr<BSGFxShaderFXTarget> LoadingIcon;               // +E8
    FadeCallbackAccessor m_FadeCallback;                            // +F0
    BSTValueEventSource<FaderMenuDisplayState> FaderDisplayState;   // +F8
    bool bFadeIsVisible;                                            // +120
    bool bFadeIsBlack;                                              // +121
    bool bFadeIsActive;                                             // +122
    bool bRemainVisible;                                            // +123
    bool bBlockPlayerInput;                                         // +124
};

// Handles a message to the fader: opening it (starts the fade, unless one runs, and may lock the player's controls),
// reopening it, and closing it (unless all menus close at once), which clears the fade and unlocks the controls.
// src: PC_PDB_2019 0x14126d580
UI_MESSAGE_RESULTS FaderMenu::ProcessMessage(UIMessage& arMessage)
{
    UI_MESSAGE_RESULTS result = kMessageResult_PassOn;
    switch (arMessage.eType) {
    case kMessage_Show:
        if (!menuObj.IsDisplayObject()) {
            result = kMessageResult_Ignore;
        } else if (arMessage.QData()) {
            const FaderData* data = static_cast<const FaderData*>(arMessage.QData());
            if (!bFadeIsActive) {
                InitFade(*data, true);
                result = kMessageResult_Handled;
            }
            bBlockPlayerInput = data->blockPlayerInput;
            if (bBlockPlayerInput) {
                BSTSingletonSDMBase_pinstanceS_PlayerControls->bBlockPlayerInput = true;
            }
        }
        break;
    case kMessage_Reshow:
        if (bCloseMenu.uValue.b && arMessage.QData()) {
            InitFade(*static_cast<const FaderData*>(arMessage.QData()), false);
            result = kMessageResult_Handled;
        }
        break;
    case kMessage_Hide:
        if (!bCloseMenu.uValue.b
            || arMessage.QData() && static_cast<BSUIMessageData*>(arMessage.QData())->fixedData == InterfaceStrings::QClosingAllMenus()) {
            result = kMessageResult_Ignore;
            break;
        }
        FaderDisplayState.ClearValueIfHasValue();
        bFadeIsVisible = false;
        bFadeIsActive = false;
        m_FadeCallback.reset();
        result = kMessageResult_Handled;
        if (bBlockPlayerInput) {
            BSTSingletonSDMBase_pinstanceS_PlayerControls->bBlockPlayerInput = false;
        }
        break;
    }
    return result;
}
}   // namespace ns_FaderMenu_ProcessMessage

// @f4 0x14126d9b0  game/interface/menus/FaderMenu.cpp:88
void SWFToCodeFunctionHandler_MapCodeMethodToASFunction(void*, const char*, int);

void FaderMenu_MapCodeObjectFunctions(void* apArg1)
{
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction(apArg1, "onFadeDone", 0);
}

// @f4 0x14126dab0  game/interface/menus/FaderMenu.cpp:36
namespace ns_FaderMenu_FadeCallbackAccessor_dtor {
// Reference-counted object (NiRefObject-style: virtual destructor first, count at +8).
class IFadeDoneCallback
{
public:
    virtual ~IFadeDoneCallback();
    virtual void Stop();

    uint32_t uiRefCount;      // 0x08
};

template <class T>
class SmartPointer
{
public:
    ~SmartPointer() throw()
    {
        T* pointer = object;
        if (pointer && _InterlockedDecrement((long*)&pointer->uiRefCount) == 0)
            delete pointer;
    }

    T* object;
};

// Owns a running object: stops it, then drops the reference.
class FadeCallbackAccessor
{
public:
    ~FadeCallbackAccessor() throw()
    {
        if (object.object)
            object.object->Stop();
    }

    SmartPointer<IFadeDoneCallback> object;
};

void FaderMenu_FadeCallbackAccessor_dtor(FadeCallbackAccessor* handle)
{
    handle->~FadeCallbackAccessor();
}
}   // namespace ns_FaderMenu_FadeCallbackAccessor_dtor

// @f4 0x14126db00  game/interface/menus/FaderMenu.cpp:42
namespace ns_FaderMenu_FadeCallbackAccessor_Set {
struct IFadeDoneCallback {
    virtual void FUN_0000(int flag);
    virtual void FUN_0008();
    volatile long refCount;
};

extern "C" void FaderMenu_FadeCallbackAccessor_Set(IFadeDoneCallback** self, IFadeDoneCallback** arCallback)
{
    IFadeDoneCallback* old = *self;
    if (old != nullptr) {
        old->FUN_0008();
    }
    IFadeDoneCallback* src = *arCallback;
    IFadeDoneCallback* cur = *self;
    if (src != cur) {
        if (src != nullptr) {
            _InterlockedIncrement(&src->refCount);
        }
        *self = src;
        if (cur != nullptr) {
            if (_InterlockedDecrement(&cur->refCount) == 0) {
                cur->FUN_0000(1);
            }
        }
    }
}
}   // namespace ns_FaderMenu_FadeCallbackAccessor_Set

// @f4 0x14126deb0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_FaderMenu_lambda_15a60b39_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* apList, void* apObject, unsigned int auiValue);

bool FaderMenu_lambda_15a60b39_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_BSAnimationDBData(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_FaderMenu_lambda_15a60b39_operator_call

// @f4 0x14126df30  bsmain/BSQueuedResourceCollection.h:216
namespace ns_FaderMenu_lambda_a305c010_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* apList, void* apObject, unsigned int auiValue);

bool FaderMenu_lambda_a305c010_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_FaderMenu_lambda_a305c010_operator_call

// @f4 0x14126dfc0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_FaderMenu_lambda_9b56ccc8_operator_call {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

extern EntryManager* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, Entry* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool FaderMenu_lambda_9b56ccc8_operator_call(void* context, Entry** aHandle)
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
}   // namespace ns_FaderMenu_lambda_9b56ccc8_operator_call

// @f4 0x14126e010  bsmain/BSQueuedResourceCollection.h:251
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FaderMenu_lambda_9b56ccc8_helper_func_cdecl(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}

// @f4 0x14126e090  bsmain/BSQueuedResourceCollection.h:251
namespace ns_FaderMenu_lambda_1f88eee2_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool FaderMenu_lambda_1f88eee2_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_FaderMenu_lambda_1f88eee2_operator_call

// @f4 0x14126e0b0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_FaderMenu_lambda_1f88eee2_helper_func_cdecl {
// The engine-wide object the registration is sent to.
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* registry, void* item);

// Registers the caller's object with the engine-wide registry and reports success.
bool FaderMenu_lambda_1f88eee2_helper_func_cdecl(void* aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_FaderMenu_lambda_1f88eee2_helper_func_cdecl

// @f4 0x14126e0f0  bscore/BSTGlobalEvent.h:86
namespace ns_BSTGlobalEvent_Notify_FaderMenuDisplayState {
struct Manager {
    char pad00[0x10];
    char items[1];  // 10
};

struct Source {
    char pad00[0x10];
    char data[1];   // 10
};

// The lazily created manager, the source it is built from, and the creator.
extern Manager* BSTSingletonSDMBase_pinstanceS_EventSource_FaderMenuDisplayState;
extern Source* BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer;
extern char BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_FaderMenuDisplayState[];
Manager* BSTGlobalEvent_EventSource_FaderMenuDisplayState_ctor(void* storage, void* source);
void BSTEventSource_FaderMenuDisplayState_Notify(void* items, void* item);

// Add `item` to the manager, creating the manager on first use.
void BSTGlobalEvent_Notify_FaderMenuDisplayState(void* arEvent)
{
    Manager* manager = BSTSingletonSDMBase_pinstanceS_EventSource_FaderMenuDisplayState;
    if (manager == NULL)
    {
        manager = BSTGlobalEvent_EventSource_FaderMenuDisplayState_ctor(BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_FaderMenuDisplayState, BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer->data);
        BSTSingletonSDMBase_pinstanceS_EventSource_FaderMenuDisplayState = manager;
    }
    BSTEventSource_FaderMenuDisplayState_Notify(manager->items, arEvent);
}
}   // namespace ns_BSTGlobalEvent_Notify_FaderMenuDisplayState

// @f4 0x14126e260  bscore/BSTValueEvent.h:323
namespace ns_BSTValueEventSource_FaderMenuDisplayState_ctor {
extern "C" void* BSTValueEventSource_FaderMenuDisplayState_vftable[];
extern "C" uint8_t* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_FaderMenuDisplayState;
extern "C" uint8_t* BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer;
extern "C" uint8_t BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_FaderMenuDisplayState[];
extern "C" uint8_t* BSTGlobalEvent_EventSource_ctor_FaderMenuDisplayState(void* guard, uint8_t* arg);
extern "C" void BSTEventSource_BSTValueRequestEvent_FaderMenuDisplayState_RegisterSink(void* mgrPlus10, void* self);
extern "C" void BSTValueEventSource_FaderMenuDisplayState_BroadcastEvent(void* self);

struct PadBase {
    uint8_t pad00[0x10];
    uint8_t flag;
    PadBase() { flag = 0; }
};

struct EventSink {
    void* vtbl;
    EventSink() { vtbl = BSTValueEventSource_FaderMenuDisplayState_vftable; }
};

struct EventSource : EventSink, PadBase {
    uint8_t pad_mid[0x3];
    LockFields lock;
    EventSource();
};

// Constructs the 7_BSTValueEventSource_VFaderMenuDisplayState_6B value event source and registers it with its manager.
// src: reasoned name
EventSource::EventSource()
{
    if (!BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_FaderMenuDisplayState) {
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_FaderMenuDisplayState = BSTGlobalEvent_EventSource_ctor_FaderMenuDisplayState(BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_FaderMenuDisplayState, BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer + 0x10);
    }
    BSTEventSource_BSTValueRequestEvent_FaderMenuDisplayState_RegisterSink(BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_FaderMenuDisplayState + 0x10, this);
    BSTValueEventSource_FaderMenuDisplayState_BroadcastEvent(this);
}
}   // namespace ns_BSTValueEventSource_FaderMenuDisplayState_ctor

// @f4 0x14126e2d0  bsmenu/tmenufactory.h:39
namespace ns_TMenuFactory_FaderMenu_g_pFaderMenuNameA_ctor {
extern unsigned char g_pFaderMenuNameA[];
extern void* BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;
extern unsigned char BSTSingletonSDMOpStaticBuffer_UI_QBuffer_cBuffer[];

void TMenuFactory_FaderMenu_g_pFaderMenuNameA_CreateMenu();
void* UI_ctor(void*);
void UI_RegisterMenu(void*, void*, void (*)(), void*);

void* TMenuFactory_FaderMenu_g_pFaderMenuNameA_ctor(void* object, void* apfStaticUpdate)
{
    if (BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer == 0) {
        BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer = UI_ctor(BSTSingletonSDMOpStaticBuffer_UI_QBuffer_cBuffer);
    }
    UI_RegisterMenu(BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer, g_pFaderMenuNameA, TMenuFactory_FaderMenu_g_pFaderMenuNameA_CreateMenu, apfStaticUpdate);
    return object;
}
}   // namespace ns_TMenuFactory_FaderMenu_g_pFaderMenuNameA_ctor

// @f4 0x14126e3e0  bscore/BSTValueEvent.h:343
namespace ns_BSTValueEventSource_FaderMenuDisplayState_dtor {
extern "C" void* BSTValueEventSource_FaderMenuDisplayState_vftable[];
extern "C" void* BSTEventSink_BSTValueRequestEvent_FaderMenuDisplayState_vftable[];
extern "C" uint8_t* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_FaderMenuDisplayState;
extern "C" void BSTEventSource_BSTValueRequestEvent_FaderMenuDisplayState_UnregisterSink(void* mgr, void* sink);
extern "C" void BSSpinLock_Lock(BSSpinLock* lock, uint32_t arg);
extern "C" void BSTValueEventSource_FaderMenuDisplayState_BroadcastEvent(void* self);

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
        vtbl = BSTEventSink_BSTValueRequestEvent_FaderMenuDisplayState_vftable;
    }
};

struct EventSource : EventSink {
    uint8_t pad08[0x10];
    FlagWrap flag28;
    uint8_t padMid[0x3];
    BSSpinLock lock;

    ~EventSource();
};

// Unregisters and clears the VFaderMenuDisplayState value event source under spin-lock.
// src: reasoned name
EventSource::~EventSource()
{
    vtbl = BSTValueEventSource_FaderMenuDisplayState_vftable;
    if (BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_FaderMenuDisplayState) {
        BSTEventSource_BSTValueRequestEvent_FaderMenuDisplayState_UnregisterSink(BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_FaderMenuDisplayState + 0x10, this);
    }
    {
        AutoSpinLock guard(&lock);
        if (flag28.val) flag28.val = 0;
        BSTValueEventSource_FaderMenuDisplayState_BroadcastEvent(this);
    }
}
}   // namespace ns_BSTValueEventSource_FaderMenuDisplayState_dtor

// @f4 0x14126e480  bssystem/BSTSmartPointer.h:194
namespace ns_BSTSmartPointer_operator_assign_FaderMenu {
// A reference-counted object; slot 0 is its deleting destructor.
struct IFadeDoneCallback {
    virtual void DeleteThis(uint32_t flags);
    long uiRefCount;  // 08
};

// NiPointer / BSTSmartPointer.
struct SmartPointer {
    IFadeDoneCallback* object;

    SmartPointer* BSTSmartPointer_operator_assign_FaderMenu(const SmartPointer& other);
};

// operator=: take a reference to the other pointer's object and release the old one.
SmartPointer* SmartPointer::BSTSmartPointer_operator_assign_FaderMenu(const SmartPointer& aRhs)
{
    IFadeDoneCallback* newObject = aRhs.object;
    IFadeDoneCallback* oldObject = object;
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
}   // namespace ns_BSTSmartPointer_operator_assign_FaderMenu

// @f4 0x14126e4c0  bssystem/BSTSmartPointer.h:175
namespace ns_BSTSmartPointer_operator_assign_FaderMenu_2 {
struct IFadeDoneCallback
{
	virtual void* Dtor(unsigned int auiFlags);
	long uiRefCount;
};

IFadeDoneCallback** BSTSmartPointer_operator_assign_FaderMenu_2(IFadeDoneCallback** apThis, IFadeDoneCallback* apRhs)
{
	IFadeDoneCallback* pOld = *apThis;
	if (apRhs != pOld)
	{
		if (apRhs)
			_InterlockedIncrement(&apRhs->uiRefCount);
		*apThis = apRhs;
		if (pOld && !_InterlockedDecrement(&pOld->uiRefCount))
			pOld->Dtor(1);
	}
	return apThis;
}
}   // namespace ns_BSTSmartPointer_operator_assign_FaderMenu_2

// @f4 0x14126e568
namespace ns_FaderMenu_vector_deleting_dtor {
struct FaderMenuPrimaryBase {
    virtual ~FaderMenuPrimaryBase();
    char pad[0x8];
};

struct FaderMenuSecondaryBase {
    virtual ~FaderMenuSecondaryBase();
};

class FaderMenu : public FaderMenuPrimaryBase, public FaderMenuSecondaryBase {
public:
    // src: RTTI 0x14126e568
    virtual ~FaderMenu();
};


template <class T>
void InstantiateVtable() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable<FaderMenu>();
}   // namespace ns_FaderMenu_vector_deleting_dtor

// @f4 0x14126e580
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class FaderMenuDisplayState;

template <class TEvent> class BSTEventSink;

template <class T> class BSTValueRequestEvent;

// src: RTTI (.?AV?$BSTEventSink@V?$BSTValueRequestEvent@VFaderMenuDisplayState@@@@@@)
template <>
class BSTEventSink<BSTValueRequestEvent<FaderMenuDisplayState>> {
public:
    virtual ~BSTEventSink() {}
};

// src: RTTI (slot 0 of BSTEventSink<BSTValueRequestEvent<FaderMenuDisplayState>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTEventSink<BSTValueRequestEvent<FaderMenuDisplayState>>* object, unsigned int flags)
{
    object->BSTEventSink<BSTValueRequestEvent<FaderMenuDisplayState>>::~BSTEventSink();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}

// @f4 0x14126e5d0
namespace ns_BSTValueEventSource_FaderMenuDisplayState_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void BSTValueEventSource_FaderMenuDisplayState_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* BSTValueEventSource_FaderMenuDisplayState_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSTValueEventSource_FaderMenuDisplayState_dtor(apArg1, apArg2);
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
}   // namespace ns_BSTValueEventSource_FaderMenuDisplayState_scalar_deleting_dtor

// @f4 0x14126e630
namespace ns_FaderMenu_scalar_deleting_dtor {
extern "C" void FaderMenu_dtor(void *obj);

extern "C" AllocatorStub *Scaleform_Memory_pGlobalHeap;

struct FaderMenu
{
    // src: reasoned name - runs the base teardown and then, when the flag asks, returns the block to the global allocator.
    void *FaderMenu_scalar_deleting_dtor(unsigned int flag);
};

void *FaderMenu::FaderMenu_scalar_deleting_dtor(unsigned int flag)
{
    FaderMenu_dtor(this);

    if (flag & 1)
        Scaleform_Memory_pGlobalHeap->Free(this);

    return this;
}
}   // namespace ns_FaderMenu_scalar_deleting_dtor

// @f4 0x14126e780  bscore/BSTValueEvent.h:392
namespace ns_BSTValueEventSource_FaderMenuDisplayState_ClearValue {
extern "C" {
    void BSSpinLock_Lock(BSSpinLock* lock, uint32_t arg);
    void BSTValueEventSource_FaderMenuDisplayState_BroadcastEvent(void* obj);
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
    uint8_t pad00[0x18];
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
    BSTValueEventSource_FaderMenuDisplayState_BroadcastEvent(this);
}
}   // namespace ns_BSTValueEventSource_FaderMenuDisplayState_ClearValue

// @f4 0x14126e900  bscore/bstevent.h:207
namespace ns_BSTEventSource_FaderMenuDisplayState_Notify {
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

    void BSTEventSource_FaderMenuDisplayState_Notify(const UnknownEvent* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown::BSTEventSource_FaderMenuDisplayState_Notify(const UnknownEvent* arEvent)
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
}   // namespace ns_BSTEventSource_FaderMenuDisplayState_Notify

// @f4 0x14126ecc0  bscore/bstevent.h:131
namespace ns_BSTEventSource_BSTValueRequestEvent_FaderMenuDisplayState_RegisterSink {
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
void BSTEventSource_BSTValueRequestEvent_FaderMenuDisplayState_RegisterSink(RegistrationLists* lists, void* pSink)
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
}   // namespace ns_BSTEventSource_BSTValueRequestEvent_FaderMenuDisplayState_RegisterSink

// @f4 0x14126ef30  bscore/BSTValueEvent.h:353
namespace ns_BSTValueEventSource_FaderMenuDisplayState_SetValueIfDifferent {
struct BSSpinLock;
void BSSpinLock_Lock(BSSpinLock* lock, uint32_t spinCount);

struct BSSpinLock
{
    uint32_t OwningThread;
    long uiLockCount;

    void Leave()
    {
        const long count = uiLockCount;
        if (count - 1 == 0)
        {
            OwningThread = 0;
            _mm_mfence();
            _InterlockedCompareExchange(&uiLockCount, 0, count);
        }
        else
        {
            _InterlockedDecrement(&uiLockCount);
        }
    }
};

struct UpdateAccess
{
    BSSpinLock* lock;

    void Enter(BSSpinLock& target)
    {
        lock = &target;
        BSSpinLock_Lock(lock, 0);
    }

    void Leave()
    {
        if (lock)
            lock->Leave();
    }
};


struct OptionalRectangle
{
    NiColorA bounds;
    bool valid;
};

struct Viewport
{
    virtual ~Viewport();
    OptionalRectangle rectangle;
    BSSpinLock lock;

    bool BSTValueEventSource_FaderMenuDisplayState_SetValueIfDifferent(const NiColorA& bounds);
};

bool BSTOptional_NiColorA_SetValueIfDifferent(OptionalRectangle* current, const NiColorA& bounds);
void BSTValueEventSource_FaderMenuDisplayState_BroadcastEvent(Viewport* viewport);

bool Viewport::BSTValueEventSource_FaderMenuDisplayState_SetValueIfDifferent(const NiColorA& arValue)
{
    UpdateAccess access;
    access.Enter(lock);

    const bool changed = BSTOptional_NiColorA_SetValueIfDifferent(&rectangle, arValue);
    if (changed)
        BSTValueEventSource_FaderMenuDisplayState_BroadcastEvent(this);

    access.Leave();
    return changed;
}
}   // namespace ns_BSTValueEventSource_FaderMenuDisplayState_SetValueIfDifferent

// @f4 0x14126efc0  bscore/bstevent.h:166
namespace ns_BSTEventSource_BSTValueRequestEvent_FaderMenuDisplayState_UnregisterSink {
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
void BSTArray_RemoveFast_BSTValueRequestEvent_FaderMenuDisplayState(ListedObjectArray* array, uint32_t index, uint32_t count);

void BSTEventSource_BSTValueRequestEvent_FaderMenuDisplayState_UnregisterSink(ObjectLists* lists, ListedObject* pSink)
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
            BSTArray_RemoveFast_BSTValueRequestEvent_FaderMenuDisplayState(&active, index, 1);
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
}   // namespace ns_BSTEventSource_BSTValueRequestEvent_FaderMenuDisplayState_UnregisterSink

// @f4 0x142ac8860  bsmain/bspointerhandlemanager.h:615
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_FaderMenu {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_FaderMenu();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_FaderMenu() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_FaderMenu);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_FaderMenu

// @f4 0x142ac8890  bsmain/bspointerhandlemanager.h:614
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_FaderMenu()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}

// @f4 0x142ac88a0  bsresource/BSResourceEntryDB.h:534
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

// @f4 0x142ac88f0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_FaderMenu {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_FaderMenu();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_FaderMenu()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_FaderMenu);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_FaderMenu

// @f4 0x142ac8900  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_FaderMenu {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_FaderMenu();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_FaderMenu()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_FaderMenu);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_FaderMenu

// @f4 0x142ac8910  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_FaderMenu[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_FaderMenu()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_FaderMenu, 0);
}

// @f4 0x142ac8980  game/interface/menus/FaderMenu.cpp:20
extern void* BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;
extern char BSTSingletonSDMOpStaticBuffer_UI_QBuffer_cBuffer;
void* UI_ctor(const char* registry);
uint64_t UI_RegisterMenu(void* manager, const char* name, void* callback, int flags);
void TMenuFactory_FaderMenu_g_pFaderMenuNameA_CreateMenu();

uint64_t init_g_FaderMenuFactory()
{
    if (!BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer)
    {
        BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer = UI_ctor(&BSTSingletonSDMOpStaticBuffer_UI_QBuffer_cBuffer);
    }

    return UI_RegisterMenu(BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer, "FaderMenu", (void*)&TMenuFactory_FaderMenu_g_pFaderMenuNameA_CreateMenu, 0);
}

// @f4 0x142bf1790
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

// @f4 0x142bf17f0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_FaderMenu {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_FaderMenu()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_FaderMenu

// @f4 0x142bf1800
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_FaderMenu {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_FaderMenu()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_FaderMenu
