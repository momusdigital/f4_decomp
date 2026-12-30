// Functions of game/interface/menus/SPECIALMenu in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSIntrusiveRefCounted.h"
#include <intrin.h>
#include "BSTArray.h"
#include <new>
#include "Setting.h"
#include <string.h>
#include <ctype.h>
#include "MemoryManager.h"
#include "BSSpinLock.h"
#include "shared/AllocatorStub.h"
#include "shared/BSTArrayIterator.h"
#include "shared/EventSourceSpinLock.h"
#include "shared/ManagedObject.h"
#include "shared/NiPtrElem.h"
#include "shared/NiRefObj.h"
#include "types/ControlMap.h"
#include "types/TESFullName.h"
#include "BSFixedString.h"
#include "enums/UI_MESSAGE_TYPE.h"

// @f4 0x140bb85b0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_SPECIALMenu_lambda_3917b636_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* apList, void* apObject, unsigned int auiValue);

bool SPECIALMenu_lambda_3917b636_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_NiNode(BSTSingletonSDMBase_pinstanceS_BSModelDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_SPECIALMenu_lambda_3917b636_operator_call

// @f4 0x140bb8600  bsmain/BSQueuedResourceCollection.h:251
namespace ns_SPECIALMenu_lambda_4b841932_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool SPECIALMenu_lambda_4b841932_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_SPECIALMenu_lambda_4b841932_operator_call

// @f4 0x140bb8650  game/interface/menus/SPECIALMenu.cpp:587
namespace ns_SPECIALMenuEvent_RegisterSink {
struct Object;
struct Owner;
Owner* SPECIALMenuEvent_QSource(Object* object);
void BSTEventSource_SPECIALMenuEvent_NameChangedEvent_RegisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void SPECIALMenuEvent_RegisterSink(Object* apSink)
{
    BSTEventSource_SPECIALMenuEvent_NameChangedEvent_RegisterSink(SPECIALMenuEvent_QSource(apSink), apSink);
}
}   // namespace ns_SPECIALMenuEvent_RegisterSink

// @f4 0x140bb8680  game/interface/menus/SPECIALMenu.cpp:592
struct Object;
struct Owner;
Owner* SPECIALMenuEvent_QSource(Object* object);
void BSTEventSource_SPECIALMenuEvent_NameChangedEvent_UnregisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void SPECIALMenuEvent_UnregisterSink(Object* object)
{
    BSTEventSource_SPECIALMenuEvent_NameChangedEvent_UnregisterSink(SPECIALMenuEvent_QSource(object), object);
}

// @f4 0x140bb86b0  game/interface/menus/SPECIALMenu.cpp:597
namespace ns_SPECIALMenuEvent_Notify {
char* SPECIALMenuEvent_QSource();
void BSTEventSource_SPECIALMenuEvent_NameChangedEvent_Notify(char*, void*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void SPECIALMenuEvent_Notify(char* apFullName, bool abCommitted)
{
    struct Local20 {
        char* f0;
        uint8_t f8;
    };
    Local20 out1;
    out1.f0 = apFullName;
    out1.f8 = abCommitted;
    char* result1 = SPECIALMenuEvent_QSource();
    BSTEventSource_SPECIALMenuEvent_NameChangedEvent_Notify(result1, &out1);
}
}   // namespace ns_SPECIALMenuEvent_Notify

// @f4 0x140bb86e0  game/interface/menus/SPECIALMenu.cpp:602
namespace ns_SPECIALMenuEvent_QSource {
extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
extern void BSTArrayBase_ctor(BSTArrayBase* base);
extern "C" int atexit_atonexit(void (*function)());

// BSTArray<BSTEventSink<Event>*>: heap allocator, then the element count.  src: modding community
struct EventSinkArray {
    EventSinkArray() { BSTArrayHeapAllocator_ctor(&allocator); BSTArrayBase_ctor(&base); }
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// BSTEventSource<Event> (0x58 bytes); one copy of the template per event type.  src: modding community (layout)
class BSTEventSource_140bb86e0 {
public:
    BSTEventSource_140bb86e0() : notifying(false) {}
    EventSourceSpinLock lock;
    EventSinkArray sinks;
    EventSinkArray pendingRegisters;
    EventSinkArray pendingUnregisters;
    bool notifying;
};

extern uint32_t S3_SPECIALMenu;
extern BSTEventSource_140bb86e0 eventSource;
void atexit_SPECIALMenuEvent_QSource_eventSource();

// src: reasoned name (function-local static BSTEventSource<Event> singleton: guarded construction, atexit destructor)
BSTEventSource_140bb86e0* GetEventSource_140bb86e0()
{
    if (!(S3_SPECIALMenu & 1)) {
        S3_SPECIALMenu |= 1;
        eventSource.BSTEventSource_140bb86e0::BSTEventSource_140bb86e0();
        atexit_atonexit(atexit_SPECIALMenuEvent_QSource_eventSource);
    }
    return &eventSource;
}
}   // namespace ns_SPECIALMenuEvent_QSource

// @f4 0x140bb8c10  game/interface/menus/SPECIALMenu.cpp:314
namespace ns_SPECIALMenu_OnButtonEventRelease {
struct BSStringPoolEntry_140bb8c10;


struct SPECIALMenu {
    uint64_t pad00[4];
    void* MenuObj_pObjectInterface;
    uint32_t MenuObj_Type;
    uint32_t pad2C;
    void* MenuObj_mValue;
};

struct Value {
    void* object;
    uint32_t type;
    uint32_t pad0C;
    union {
        uint8_t boolean;
        void* pointer;
    } data;
};

extern BSFixedString UserEvents_QYButton_YButtonStr;
extern uint32_t UserEvents_QYButton_local_static_guard;
extern BSFixedString UserEvents_QXButton_XButtonStr;
extern uint32_t UserEvents_QXButton_local_static_guard;
extern uint8_t atexit_UserEvents_QYButton_YButtonStr;
extern uint8_t atexit_UserEvents_QXButton_XButtonStr;
extern const char str_editingName[];
extern const char str_YButton[];
extern const char str_XButton[];
extern const char str_IncrementPoints[];

extern "C" BSFixedString* BSFixedString_ctor_char(BSFixedString* str, const char* text);
extern "C" void atexit_atonexit(void* obj);
extern "C" bool Scaleform_GFx_Value_ObjectInterface_GetMember(void* objectInterface, void* movieRoot, const char* name, Value* value, bool isDisplay);
extern "C" void SPECIALMenu_ConfirmReset(SPECIALMenu* menu);
extern "C" void SPECIALMenu_TryAccept(SPECIALMenu* menu);
extern "C" const BSFixedString* UserEvents_QAccept();
extern "C" const BSFixedString* UserEvents_QCancel();
extern "C" bool Scaleform_GFx_Value_ObjectInterface_Invoke(void* objectInterface, void* movieRoot, Value* result, const char* name, const Value* args, uint64_t count, bool isDisplay);
extern "C" void Scaleform_GFx_Value_ObjectInterface_ObjectRelease(void* object, Value* value, void* data);

bool SPECIALMenu_OnButtonEventRelease(SPECIALMenu* menu, const BSFixedString& arEventName)
{
    bool handled = true;
    Value editingName;
    editingName.object = 0;
    editingName.type = 0;
    Scaleform_GFx_Value_ObjectInterface_GetMember(menu->MenuObj_pObjectInterface, menu->MenuObj_mValue, str_editingName, &editingName, (menu->MenuObj_Type & 0x8F) == 0xA);

    if (!(UserEvents_QYButton_local_static_guard & 1)) {
        UserEvents_QYButton_local_static_guard |= 1;
        BSFixedString_ctor_char(&UserEvents_QYButton_YButtonStr, str_YButton);
        atexit_atonexit(&atexit_UserEvents_QYButton_YButtonStr);
    }
    if (arEventName.pData == UserEvents_QYButton_YButtonStr.pData) {
        if (!editingName.data.boolean)
            SPECIALMenu_ConfirmReset(menu);
    } else {
        if (!(UserEvents_QXButton_local_static_guard & 1)) {
            UserEvents_QXButton_local_static_guard |= 1;
            BSFixedString_ctor_char(&UserEvents_QXButton_XButtonStr, str_XButton);
            atexit_atonexit(&atexit_UserEvents_QXButton_XButtonStr);
        }
        if (arEventName.pData == UserEvents_QXButton_XButtonStr.pData) {
            if (!editingName.data.boolean)
                SPECIALMenu_TryAccept(menu);
        } else if (arEventName.pData == UserEvents_QAccept()->pData) {
            if (!editingName.data.boolean)
                Scaleform_GFx_Value_ObjectInterface_Invoke(menu->MenuObj_pObjectInterface, menu->MenuObj_mValue, 0, str_IncrementPoints, 0, 0, (menu->MenuObj_Type & 0x8F) == 0xA);
        } else if (arEventName.pData == UserEvents_QCancel()->pData) {
            if (!editingName.data.boolean)
                Scaleform_GFx_Value_ObjectInterface_Invoke(menu->MenuObj_pObjectInterface, menu->MenuObj_mValue, 0, "DecrementPoints", 0, 0, (menu->MenuObj_Type & 0x8F) == 0xA);
        } else {
            handled = false;
        }
    }

    if ((uint8_t)(editingName.type >> 6) & 1)
        Scaleform_GFx_Value_ObjectInterface_ObjectRelease(editingName.object, &editingName, editingName.data.pointer);

    return handled;
}
}   // namespace ns_SPECIALMenu_OnButtonEventRelease

// @f4 0x140bb8dc0  game/interface/menus/SPECIALMenu.cpp:164
void SWFToCodeFunctionHandler_MapCodeMethodToASFunction(void*, const char*, int);

void SPECIALMenu_MapCodeObjectFunctions(void* apArg1)
{
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction(apArg1, "initMenu", 0);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction(apArg1, "modValue", 1);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction(apArg1, "startEditText", 2);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction(apArg1, "endEditText", 3);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction(apArg1, "tryCloseMenu", 4);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction(apArg1, "playSound", 5);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction(apArg1, "PlayPerkSound", 6);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction(apArg1, "StopPerkSound", 7);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction(apArg1, "confirmResetPoints", 8);
}

// @f4 0x140bb8e90  game/interface/menus/SPECIALMenu.cpp:241
#pragma push_macro("SF_INLINE")
namespace ns_SPECIALMenu_Call {
// Scaleform's own inline marker (Kernel/SF_Types.h: __forceinline under MSVC).  src: modding community (Scaleform SDK)
#define SF_INLINE __forceinline

namespace Scaleform {
namespace GFx {

// A value passed between the game and its Scaleform movies (0x20 bytes).  src: PC_PDB_2019 (layout)
class Value {
public:
    enum ValueType {
        VT_Undefined = 0,
        VT_Boolean = 2,
        VT_Int = 3,
        VT_UInt = 4,
        VT_Number = 5,
        VT_String = 6,
        VT_Array = 9,
        VT_DisplayObject = 10,
        VTC_ManagedBit = 0x40,
        VTC_ConvertBit = 0x80,
        VTC_TypeMask = VTC_ConvertBit | 0x0F,
    };

    union ValueUnion {
        double NValue;
        bool BValue;
        int IValue;
        unsigned int UIValue;
        const char* pString;
        const char** pStringManaged;
        void* pData;
    };

    // The movie side of a managed value.  src: PC_PDB_2019 (class name)
    class ObjectInterface {
    public:
        virtual ~ObjectInterface();
        // src: PC_PDB_2019 (bound names)
        bool GetMember(void* data, const char* name, Value* value, bool isDisplayObject) const;
        bool SetMember(void* data, const char* name, const Value& value, bool isDisplayObject);
        bool GetElement(void* data, unsigned int index, Value* value) const;
        unsigned int GetArraySize(void* data) const;
        bool RemoveElements(void* data, unsigned int index, int count);
        bool PushBack(void* data, const Value& value);
        bool Invoke(void* data, Value* result, const char* name, const Value* args, uint64_t argCount, bool isDisplayObject);
        // src: PC_PDB_2019 (bound name)
        void ObjectAddRef(Value* value, void* data);
        // Scaleform::GFx::Value::ObjectInterface::ObjectRelease  // src: PC_PDB_2019 0x1420b9c80
        void ObjectRelease(Value* value, void* data);

        // The movie the values belong to.  src: modding community (Scaleform SDK: pMovieRoot)
        class Movie* pMovieRoot;
    };

    Value() : pObjectInterface(0), Type(VT_Undefined) {}
    Value(bool v) : pObjectInterface(0), Type(VT_Boolean) { mValue.BValue = v; }
    Value(int v) : pObjectInterface(0), Type(VT_Int) { mValue.IValue = v; }
    Value(unsigned int v) : pObjectInterface(0), Type(VT_UInt) { mValue.UIValue = v; }
    Value(double v) : pObjectInterface(0), Type(VT_Number) { mValue.NValue = v; }
    Value(const char* v) : pObjectInterface(0), Type(VT_String) { mValue.pString = v; }
    Value(const Value& src) : pObjectInterface(0), Type(src.Type), mValue(src.mValue), DataAux(src.DataAux)
    {
        if (src.IsManagedValue()) {
            AcquireManagedValue(src);
        }
    }
    // src: PC_PDB_2019 (bound name; the game keeps it out of line)
    const Value& operator=(const Value& src);
    void AcquireManagedValue(const Value& src)
    {
        pObjectInterface = src.pObjectInterface;
        pObjectInterface->ObjectAddRef(this, mValue.pData);
    }
    ~Value()
    {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
        Type = VT_Undefined;
    }

    ValueType GetType() const { return ValueType(Type & VTC_TypeMask); }
    bool IsBool() const { return GetType() == VT_Boolean; }
    bool IsDisplayObject() const { return GetType() == VT_DisplayObject; }
    bool IsManagedValue() const { return (Type & VTC_ManagedBit) != 0; }

    bool IsString() const { return GetType() == VT_String; }
    bool IsUInt() const { return GetType() == VT_UInt; }
    bool IsInt() const { return GetType() == VT_Int; }
    bool IsNumber() const { return GetType() == VT_Number; }
    bool IsArray() const { return GetType() == VT_Array; }
    bool GetBool() const { return mValue.BValue; }
    int GetInt() const { return mValue.IValue; }
    unsigned int GetUInt() const { return mValue.UIValue; }
    double GetNumber() const { return mValue.NValue; }
    SF_INLINE const char* GetString() const { return IsManagedValue() ? *mValue.pStringManaged : mValue.pString; }

    bool GetMember(const char* name, Value* value) const
    {
        return pObjectInterface->GetMember(mValue.pData, name, value, IsDisplayObject());
    }
    bool SetMember(const char* name, const Value& value)
    {
        return pObjectInterface->SetMember(mValue.pData, name, value, IsDisplayObject());
    }

    bool GetElement(unsigned int index, Value* value) const
    {
        return pObjectInterface->GetElement(mValue.pData, index, value);
    }
    unsigned int GetArraySize() const { return pObjectInterface->GetArraySize(mValue.pData); }
    bool RemoveElements(unsigned int index, int count = -1)
    {
        return pObjectInterface->RemoveElements(mValue.pData, index, count);
    }
    bool RemoveElement(unsigned int index) { return RemoveElements(index, 1); }
    SF_INLINE void SetUInt(unsigned int v)
    {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
        Type = VT_UInt;
        mValue.UIValue = v;
    }
    SF_INLINE void SetNumber(double v)
    {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
        Type = VT_Number;
        mValue.NValue = v;
    }
    SF_INLINE void SetBoolean(bool v)
    {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
        Type = VT_Boolean;
        mValue.BValue = v;
    }
    bool PushBack(const Value& value) { return pObjectInterface->PushBack(mValue.pData, value); }
    bool Invoke(const char* name, Value* result, const Value* args, uint64_t argCount)
    {
        return pObjectInterface->Invoke(mValue.pData, result, name, args, argCount, IsDisplayObject());
    }

    void ReleaseManagedValue()
    {
        pObjectInterface->ObjectRelease(this, mValue.pData);
        pObjectInterface = 0;
    }

    ObjectInterface* pObjectInterface;
    ValueType Type;
    ValueUnion mValue;
    uint64_t DataAux;
};

class Movie;

// A call from a movie into game code.  src: PC_PDB_2019 (class name and layout)
class FunctionHandler {
public:
    struct Params {
        Value* pRetVal;
        Movie* pMovie;
        Value* pThis;
        Value* pArgsWithThisRef;
        Value* pArgs;
        unsigned int ArgCount;
        void* pUserData;
    };
};

}  // namespace GFx
}  // namespace Scaleform

// The SPECIAL points a new character gets.  src: PC_PDB_2019 (bound name)
extern SettingT<GameSettingCollection> uSPECIALPoints;

// The control map.  src: PC_PDB_2019 (ControlMap* pinstanceS)
extern ControlMap* BSTSingletonSDMBase_pinstanceS_ControlMap;

// The on-screen keyboard.  src: PC_PDB_2019 (class name)
class BSVirtualKeyboardDevice {
public:
    // What the keyboard shows and where its text goes.  src: modding community (CommonLibF4 kbInfo); layout src:
    // reasoned (the stores below)
    struct kbInfo {
        kbInfo() : startingText(0), doneCallback(0), cancelCallback(0), userParam(0), maxChars(64), screenWidth(0),
            bReserved(false), bPassword(false) {}
        const char* startingText;
        void (*doneCallback)(void* userParam, const char* text);
        void (*cancelCallback)(void* userParam);
        void* userParam;
        unsigned int maxChars;
        unsigned int screenWidth;
        bool bReserved;
        bool bPassword;
    };
    virtual ~BSVirtualKeyboardDevice();
    virtual void Poll();
    virtual void Shutdown();
    virtual void IsConnected();
    virtual void Unknown20();
    virtual void ClearInputState();
    virtual void Start(const kbInfo& info);
};

// The input devices.  src: PC_PDB_2019 (class name)
class BSInputDeviceManager {
public:
    // src: PC_PDB_2019 (bound name)
    BSVirtualKeyboardDevice* QVkeyboard();
};
// The input device manager singleton.  src: reasoned
extern BSInputDeviceManager* BSTSingletonSDMBase_pinstanceS_BSInputDeviceManager;

// The game's helpers for menus.  src: PC_PDB_2019 (namespace name)
class ActorValueInfo;
namespace UIUtils {
    // src: PC_PDB_2019 (bound names)
    void PlayMenuSound(const char* sound);
    const ActorValueInfo& GetSPECIALActorValueInfo(unsigned int index);
}

// Something with actor values.  src: PC_PDB_2019 (class name); virtual order src: modding community (CommonLibF4)
class ActorValueOwner {
public:
    virtual ~ActorValueOwner();
    virtual float GetActorValue(const ActorValueInfo& info);
    virtual float GetPermanentActorValue(const ActorValueInfo& info);
    virtual float GetBaseActorValue(const ActorValueInfo& info);
    virtual void SetBaseActorValue(const ActorValueInfo& info, float value);
};


// A character form.  src: PC_PDB_2019 (class name); layout src: reasoned (the name component at +120)
class TESNPC {
public:
    uint8_t pad000[0x120];
    TESFullName fullName;   // +120
};

// An actor.  src: PC_PDB_2019 (class name); layout src: reasoned (the actor values at +58)
class Actor {
public:
    // src: PC_PDB_2019 (bound name)
    TESNPC* GetNPC() const;
    uint8_t pad00[0x58];
    ActorValueOwner actorValues;   // +58
};

// The player.  src: PC_PDB_2019 (class name)
class PlayerCharacter : public Actor {
};
// The player singleton.  src: reasoned
extern PlayerCharacter* pPlayer_2;

// A handle on a playing sound.  src: PC_PDB_2019 (class name); layout src: modding community (CommonLibF4)
class BSSoundHandle {
public:
    // BSSoundHandle::Stop  // src: PC_PDB_2019 0x141ac8110
    bool BSSoundHandle_Stop();
    bool Stop() { return BSSoundHandle_Stop(); }

    uint32_t soundID;
    bool assumeSuccess;
    uint8_t state;
};

// The character's SPECIAL menu.  src: PC_PDB_2019 (class name); layout src: reasoned (the uses below)
class SPECIALMenu {
public:
    virtual void Call(const Scaleform::GFx::FunctionHandler::Params& params);
    // src: PC_PDB_2019 (bound name)
    void SetPlayerName(const char* name);
protected:
    // src: PC_PDB_2019 (bound names)
    void InitMenu(Scaleform::GFx::Value& menuObj);
    void UpdateMenu();
    void TryAccept();
    void ConfirmReset();
    void PlayPerkSound(const char* sound);

    uint8_t pad08[0x100];
    BSSoundHandle hPerkSound;   // +108
};

// The keyboard's callbacks for the player's name; unnamed in the game's symbols.  src: reasoned
void SPECIALMenu_VirtualKeyboardDone(void* userParam, const char* text);
void SPECIALMenu_VirtualKeyboardUserCancelled(void* userParam);

// Handles a call from the SPECIAL menu's movie: sets the menu up, changes one SPECIAL value, asks for and sets the
// player's name, accepts or resets the menu, and plays and stops its sounds.
// src: PC_PDB_2019 0x140bb8e90
void SPECIALMenu::Call(const Scaleform::GFx::FunctionHandler::Params& params)
{
    switch (static_cast<int>(reinterpret_cast<intptr_t>(params.pUserData))) {
    case 0:
        InitMenu(params.pArgs[0]);
        UpdateMenu();
        params.pRetVal->SetUInt(uSPECIALPoints.uValue.u);
        break;
    case 1:
        if (params.ArgCount == 2 && params.pArgs[0].IsInt() && params.pArgs[1].IsInt()) {
            const ActorValueInfo& info = UIUtils::GetSPECIALActorValueInfo(params.pArgs[0].GetInt() - 1);
            ActorValueOwner& owner = pPlayer_2->actorValues;
            int change = params.pArgs[1].GetInt();
            owner.SetBaseActorValue(info, owner.GetBaseActorValue(info) + static_cast<float>(change));
        }
        UpdateMenu();
        break;
    case 2: {
        BSTSingletonSDMBase_pinstanceS_ControlMap->SetTextEntryMode(true);
        params.pRetVal->SetBoolean(true);
        BSVirtualKeyboardDevice::kbInfo info;
        info.userParam = this;
        info.startingText = pPlayer_2->GetNPC()->fullName.GetFullName();
        info.doneCallback = SPECIALMenu_VirtualKeyboardDone;
        info.cancelCallback = SPECIALMenu_VirtualKeyboardUserCancelled;
        BSTSingletonSDMBase_pinstanceS_BSInputDeviceManager->QVkeyboard()->Start(info);
        break;
    }
    case 3:
        if (params.ArgCount == 1 && params.pArgs[0].IsString()) {
            SetPlayerName(params.pArgs[0].GetString());
        }
        BSTSingletonSDMBase_pinstanceS_ControlMap->SetTextEntryMode(false);
        break;
    case 4:
        TryAccept();
        break;
    case 5:
        UIUtils::PlayMenuSound(params.pArgs[0].GetString());
        break;
    case 8:
        ConfirmReset();
        break;
    case 6:
        if (params.ArgCount == 1 && params.pArgs[0].IsString()) {
            PlayPerkSound(params.pArgs[0].GetString());
        }
        break;
    case 7:
        hPerkSound.Stop();
        break;
    }
}
}   // namespace ns_SPECIALMenu_Call
#pragma pop_macro("SF_INLINE")

// @f4 0x140bb9160  game/interface/menus/SPECIALMenu.cpp:498
namespace ns_SPECIALMenu_SetPlayerName {
struct TESActorBase {
    virtual void Method0();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void Method5();
    virtual void Method6();
    virtual void InitializeData();
    virtual void ClearData();
    virtual void Load();
    virtual void LoadPartial();
    virtual void LoadEdit();
    virtual void CreateDuplicateForm();
    virtual void Update(uint32_t);
    void* SourceFiles;
    void* f010;
    void* f018;
    void* f020;
    void* f028;
    void* f030;
    void* ObjectTemplate_ItemA_pBuffer;
    void* f040;
    void* f048;
    void* f050;
    void* PreviewTransform_pTransform;
    void* SoundTagComponent;
    void* f068;
    void* f070;
    void* f078;
    void* f080;
    void* pDeathItem;
    void* pVoiceType;
    void* pBaseTemplateForm;
    void* ppTemplateFormA;
    void* pLegendChance;
    void* pLegendTemplate;
    void* FactionsA_pBuffer;
    void* f0C0;
    void* f0C8;
    void* f0D0;
    void* pContainerObjectsA;
    void* f0E0;
    void* f0E8;
    void* pSpellData;
    void* f0F8;
    void* f100;
    void* f108;
    void* AIPackList_listPackages_m_item;
    void* AIPackList_listPackages_m_pkNext;
    void* f120;
    void* strFullName;
};
struct Event { void* value; bool flag; };
extern void* pPlayer_2;
extern __declspec(thread) int etMemContextS;
TESActorBase* Actor_GetNPC(void*);
void BGSLocalizedString_SetString(void*, void*);
void* SPECIALMenuEvent_QSource();
void BSTEventSource_SPECIALMenuEvent_NameChangedEvent_Notify(void*, Event*);
void SPECIALMenu_SetPlayerName(void*, void* astrNewName)
{
    TESActorBase* object = Actor_GetNPC(pPlayer_2);
    int saved = etMemContextS;
    etMemContextS = 0x62;
    BGSLocalizedString_SetString(&object->strFullName, astrNewName);
    etMemContextS = saved;
    Actor_GetNPC(pPlayer_2)->Update(0x20);
    Event event = { astrNewName, false };
    BSTEventSource_SPECIALMenuEvent_NameChangedEvent_Notify(SPECIALMenuEvent_QSource(), &event);
}
}   // namespace ns_SPECIALMenu_SetPlayerName

// @f4 0x140bb9220  game/interface/menus/SPECIALMenu.cpp:180
namespace ns_SPECIALMenu_VirtualKeyboardDone {
class SPECIALMenu
{
public:
    void SetPlayerName(const char* playerName);

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38, unk40, unk48, unk50, unk58;
    uint64_t unk60, unk68, unk70, unk78, unk80, unk88, unk90, unk98, unka0, unka8, unkb0, unkb8;
    uint64_t unkc0, unkc8, unkd0, unkd8;
    bool nameEntryDone;     // 0xe0
};

// Called by the virtual keyboard when the name entry ends; no text means that nothing was entered.
void SPECIALMenu_VirtualKeyboardDone(SPECIALMenu* apData, const char* apEnteredText)
{
    apData->nameEntryDone = true;
    if (apEnteredText)
        apData->SetPlayerName(apEnteredText);
}
}   // namespace ns_SPECIALMenu_VirtualKeyboardDone

// @f4 0x140bb9240  game/interface/menus/SPECIALMenu.cpp:200
namespace ns_SPECIALMenu_VirtualKeyboardUserCancelled {
// Same code as 0x1414d8440 (matched). Original name unknown.

void SPECIALMenu_OnVirtualKeyboardCancel(void* apThis);

void SPECIALMenu_VirtualKeyboardUserCancelled(void* apData)
{
	if (apData)
		SPECIALMenu_OnVirtualKeyboardCancel(apData);
}
}   // namespace ns_SPECIALMenu_VirtualKeyboardUserCancelled

// @f4 0x140bb9c40  game/interface/menus/SPECIALMenu.cpp:454
namespace ns_SPECIALMenu_UpdateMenu {
struct Movie;
struct MovieValue;
struct ObjectInterface { void* methods; Movie* movie; };
bool Scaleform_GFx_Value_ObjectInterface_SetMember(ObjectInterface*, void*, const char*, const MovieValue*, bool);
void Scaleform_GFx_Value_ObjectInterface_ObjectRelease(ObjectInterface*, MovieValue*, void*);
bool Scaleform_GFx_Value_ObjectInterface_GetElement(ObjectInterface*, void*, uint32_t, MovieValue*);

struct MovieValue {
    ObjectInterface* objectInterface;
    enum ValueType { Undefined, Boolean = 2, UInt = 4, Number = 5, String = 6, Array = 9, DisplayObject = 10, Mask = 0x8f };
    ValueType type;
    union {
        bool boolean;
        uint32_t integer;
        double number;
        const char* string;
        const char** managedString;
        void* object;
    } data;
    void* movieState;

    MovieValue() : objectInterface(0), type(Undefined) {}
    bool IsManaged() const { return (static_cast<uint8_t>(static_cast<uint32_t>(type) >> 6) & 1) != 0; }
    ValueType Type() const { return static_cast<ValueType>(type & Mask); }
    void Set(const char* member, MovieValue& value) {
        Scaleform_GFx_Value_ObjectInterface_SetMember(objectInterface, data.object, member, &value, Type() == DisplayObject);
    }
    void Clear() {
        if (IsManaged()) {
            Scaleform_GFx_Value_ObjectInterface_ObjectRelease(objectInterface, this, data.object);
            objectInterface = 0;
        }
        type = Undefined;
    }
    void AssignString(const char* value) {
        Clear();
        type = String;
        data.string = value;
    }
    void AssignUInt(uint32_t value) {
        Clear();
        type = UInt;
        data.integer = value;
    }
    bool At(uint32_t index, MovieValue& value) const { return Scaleform_GFx_Value_ObjectInterface_GetElement(objectInterface, data.object, index, &value); }
};

struct ActorValueInfo;
struct ActorValues {
    ActorValueInfo* absorbChance;
    ActorValueInfo* actionPoints;
    ActorValueInfo* aggression;
    ActorValueInfo* agility;
    ActorValueInfo* aimStability;
    ActorValueInfo* alchemy;
    ActorValueInfo* animationMult;
    ActorValueInfo* armorPerks;
    ActorValueInfo* assistance;
    ActorValueInfo* attackDamageMult;
    ActorValueInfo* blindness;
    ActorValueInfo* block;
    ActorValueInfo* bloodyMess;
    ActorValueInfo* bowSpeedBonus;
    ActorValueInfo* bowStaggerBonus;
    ActorValueInfo* brainCondition;
    ActorValueInfo* carryWeight;
    ActorValueInfo* charisma;
    ActorValueInfo* combatHealthRegenMult;
    ActorValueInfo* confidence;
    ActorValueInfo* critChance;
    ActorValueInfo* damageResist;
    ActorValueInfo* deafness;
    ActorValueInfo* enchanting;
    ActorValueInfo* endurance;
    ActorValueInfo* enduranceCondition;
    ActorValueInfo* experience;
    ActorValueInfo* health;
    ActorValueInfo* healRateMult;
    ActorValueInfo* idleChatterTimeMin;
    ActorValueInfo* idleChatterTimeMax;
    ActorValueInfo* ignoreCrippledLimbs;
    ActorValueInfo* intelligence;
    ActorValueInfo* invisibility;
    ActorValueInfo* kARMA;
    ActorValueInfo* leftAttackCondition;
    ActorValueInfo* leftItemCharge;
    ActorValueInfo* leftMobilityCondition;
    ActorValueInfo* leftWeaponSpeedMult;
    ActorValueInfo* lockpicking;
    ActorValueInfo* luck;
    ActorValueInfo* mass;
    ActorValueInfo* meleeDamage;
    ActorValueInfo* morality;
    ActorValueInfo* movementNoiseMult;
    ActorValueInfo* nightEye;
    ActorValueInfo* perception;
    ActorValueInfo* perceptionCondition;
    ActorValueInfo* pickpocket;
    ActorValueInfo* poisonResist;
    ActorValueInfo* powerArmorBattery;
    ActorValueInfo* powerArmorHeadCondition;
    ActorValueInfo* powerArmorTorsoCondition;
    ActorValueInfo* powerArmorLeftArmCondition;
    ActorValueInfo* powerArmorRightArmCondition;
    ActorValueInfo* powerArmorLeftLegCondition;
    ActorValueInfo* powerArmorRightLegCondition;
    ActorValueInfo* radHealthMax;
    ActorValueInfo* rads;
    ActorValueInfo* fatigueAPMax;
    ActorValueInfo* fatigue;
    ActorValueInfo* reflectDamage;
    ActorValueInfo* conditionRate;
    ActorValueInfo* rightAttackCondition;
    ActorValueInfo* rightItemCharge;
    ActorValueInfo* rightMobilityCondition;
    ActorValueInfo* rotationSpeedCondition;
    ActorValueInfo* shieldPerks;
    ActorValueInfo* shoutRecoveryMult;
    ActorValueInfo* sneak;
    ActorValueInfo* speechcraft;
    ActorValueInfo* speedMult;
    ActorValueInfo* unusedStamina;
    ActorValueInfo* strength;
};
struct ActorValueOwner {
    virtual ~ActorValueOwner();
    virtual float GetValue(ActorValueInfo*);
    virtual float GetPermanentValue(ActorValueInfo*);
    virtual float GetBaseValue(ActorValueInfo*);
};
struct Player { unsigned char referenceBase[0x58]; ActorValueOwner values; };
extern Player* pPlayer_2;
struct FullName;
struct FullNameMethods {
    void* componentMethods[8];
    const char* (*getName)(FullName*);
};
struct FullName { FullNameMethods* methods; };
struct ActorBase { unsigned char actorBaseData[0x120]; FullName name; };
ActorBase* Actor_GetNPC(Player*);
ActorValues* BSTSingletonImplicit_ActorValue_QInstance();
    struct SPECIALMenu { unsigned char menuBase[0xe8]; MovieValue entries;
    void UpdateMenu();
};

void SPECIALMenu::UpdateMenu() {
    if (entries.Type() != MovieValue::Array) return;
    MovieValue listObj, tempVal;
    entries.At(0, listObj);
    FullName& name = Actor_GetNPC(pPlayer_2)->name;
    tempVal.AssignString(name.methods->getName(&name));
    listObj.Set("text", tempVal);
    entries.At(1, listObj);
    {
        ActorValueOwner& owner = pPlayer_2->values;
        ActorValueInfo* stat = BSTSingletonImplicit_ActorValue_QInstance()->strength;
        tempVal.AssignUInt(static_cast<uint32_t>(owner.GetBaseValue(stat)));
    }
    listObj.Set("value", tempVal);
    entries.At(2, listObj);
    {
        ActorValueOwner& owner = pPlayer_2->values;
        ActorValueInfo* stat = BSTSingletonImplicit_ActorValue_QInstance()->perception;
        tempVal.AssignUInt(static_cast<uint32_t>(owner.GetBaseValue(stat)));
    }
    listObj.Set("value", tempVal);
    entries.At(3, listObj);
    {
        ActorValueOwner& owner = pPlayer_2->values;
        ActorValueInfo* stat = BSTSingletonImplicit_ActorValue_QInstance()->endurance;
        tempVal.AssignUInt(static_cast<uint32_t>(owner.GetBaseValue(stat)));
    }
    listObj.Set("value", tempVal);
    entries.At(4, listObj);
    {
        ActorValueOwner& owner = pPlayer_2->values;
        ActorValueInfo* stat = BSTSingletonImplicit_ActorValue_QInstance()->charisma;
        tempVal.AssignUInt(static_cast<uint32_t>(owner.GetBaseValue(stat)));
    }
    listObj.Set("value", tempVal);
    entries.At(5, listObj);
    {
        ActorValueOwner& owner = pPlayer_2->values;
        ActorValueInfo* stat = BSTSingletonImplicit_ActorValue_QInstance()->intelligence;
        tempVal.AssignUInt(static_cast<uint32_t>(owner.GetBaseValue(stat)));
    }
    listObj.Set("value", tempVal);
    entries.At(6, listObj);
    {
        ActorValueOwner& owner = pPlayer_2->values;
        ActorValueInfo* stat = BSTSingletonImplicit_ActorValue_QInstance()->agility;
        tempVal.AssignUInt(static_cast<uint32_t>(owner.GetBaseValue(stat)));
    }
    listObj.Set("value", tempVal);
    entries.At(7, listObj);
    {
        ActorValueOwner& owner = pPlayer_2->values;
        ActorValueInfo* stat = BSTSingletonImplicit_ActorValue_QInstance()->luck;
        tempVal.AssignUInt(static_cast<uint32_t>(owner.GetBaseValue(stat)));
    }
    listObj.Set("value", tempVal);
    tempVal.Clear();
    listObj.Clear();
}
}   // namespace ns_SPECIALMenu_UpdateMenu

// @f4 0x140bba170  game/interface/menus/SPECIALMenu.cpp:568
struct SPECIALMenu;
struct Object2;

struct SPECIALMenu
{
    uint8_t pad0[0x108];
    unsigned char m108; // +0x108
    void PlayPerkSound(void* apArg2);
};

struct Object2
{
    uint8_t pad0[0x20];
    unsigned char m20; // +0x20
};

Object2* BGSAudio_GetSoundDescriptor_char(void*, void*);
void BSSoundHandle_Play(void*);
void BSSoundHandle_Stop(void*);
void* BSAudioManager_QInstance();
void BSAudioManager_GetSoundHandle(void*, void*, void*, float, int, __int64);

void SPECIALMenu::PlayPerkSound(void* apArg2)
{
    Object2* result = (Object2*)(BGSAudio_GetSoundDescriptor_char(apArg2, apArg2));
    BSSoundHandle_Stop(&m108);
    if (result != 0)
    {
        BSAudioManager_GetSoundHandle((BSAudioManager_QInstance()), &m108, &result->m20, 0.0f, 0x10u, 0);
        BSSoundHandle_Play(&m108);
    }
}

// @f4 0x140bba600  game/interface/menus/SPECIALMenu.cpp:55
struct BSResourceNiBinaryStream {
    struct Functions {
        void (*destroy)(BSResourceNiBinaryStream*);
        bool (*valid)(BSResourceNiBinaryStream*);
    } *functions;
    size_t streamPosition;
    void* stream;
    void* buffer;
    size_t position;
    unsigned lastError;
    bool valid() { return functions->valid(this); }
    void BSResourceNiBinaryStream_ctor_char(const char* path, bool writeable, void* location, bool flag);
    int GetLine(char* dst, unsigned size, int delimiter);
    void BSResourceNiBinaryStream_dtor();
};
extern char pValidChars[512];
extern const char* sValidNameCharsFile_uValue_str;
static char* findNameKey(char* line, char* key) {
    int lineLength = int(strlen(line));
    int keyLength = int(strlen(key));

    for (int start = 0; start < lineLength - keyLength + 1; ++start) {
        int j;
        for (j = 0; j < keyLength; ++j)
            if (tolower(line[start + j]) != tolower(key[j]))
                break;
        if (j == keyLength)
            return line + start;
    }
    return 0;
}
// The configuration option is named "validNameChars".
extern const char str_validNameChars[15];
void LoadValidChars() {
    char key[sizeof(str_validNameChars)];
    memcpy(key, str_validNameChars, sizeof(key));
    if (!pValidChars[0] && *sValidNameCharsFile_uValue_str) {
        BSResourceNiBinaryStream stream;
        stream.BSResourceNiBinaryStream_ctor_char(sValidNameCharsFile_uValue_str, 0, 0, false);
        if (stream.valid()) {
            char line[1024];
            bool found = false;
            while (!found && stream.GetLine(line, sizeof(line), '\n')) {
                char* keyAt = findNameKey(line, key);
                if (!keyAt) continue;
                keyAt += sizeof(key) - 1;
                if (strlen(keyAt) < sizeof(pValidChars)) {
                    strcpy_s(pValidChars, sizeof(pValidChars), keyAt);
                    found = true;
                }
            }
        }
        stream.BSResourceNiBinaryStream_dtor();
    }
}

// @f4 0x140bba850  game/interface/menus/SPECIALMenu.cpp:100
extern void* BSTSingletonSDMBase_pinstanceS_UIMessageQueue;

void* InterfaceStrings_QSPECIALMenu();
void UIMessageQueue_AddMessage(void*, void*, int);

void nsSPECIALMenu_ShowMenu()
{
    void* value = BSTSingletonSDMBase_pinstanceS_UIMessageQueue;
    UIMessageQueue_AddMessage(value, InterfaceStrings_QSPECIALMenu(), UIMT_SHOW);
}

// @f4 0x140bba890  bsmain/BSQueuedResourceCollection.h:216
namespace ns_SPECIALMenu_lambda_eda7781f_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* apList, void* apObject, unsigned int auiValue);

bool SPECIALMenu_lambda_eda7781f_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_SPECIALMenu_lambda_eda7781f_operator_call

// @f4 0x140bba910  bsmain/BSQueuedResourceCollection.h:216
namespace ns_SPECIALMenu_lambda_ab9564da_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* apList, void* apObject, unsigned int auiValue);

bool SPECIALMenu_lambda_ab9564da_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_BSAnimationDBData(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_SPECIALMenu_lambda_ab9564da_operator_call

// @f4 0x140bba9a0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_SPECIALMenu_lambda_3d52713a_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool SPECIALMenu_lambda_3d52713a_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_SPECIALMenu_lambda_3d52713a_operator_call

// @f4 0x140bba9c0  bsmain/BSQueuedResourceCollection.h:251
struct EventSource;
struct EventSink;

extern EventSource* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(EventSource* source, EventSink* sink);

// Hands the sink to the global source; always succeeds.
bool SPECIALMenu_lambda_3d52713a_helper_func_cdecl(EventSink* sink)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, sink);
    return true;
}

// @f4 0x140bbaa10  bsmain/BSQueuedResourceCollection.h:251
namespace ns_SPECIALMenu_lambda_6cad098c_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool SPECIALMenu_lambda_6cad098c_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_SPECIALMenu_lambda_6cad098c_operator_call

// @f4 0x140bbaa60  bsmain/BSQueuedResourceCollection.h:251
namespace ns_SPECIALMenu_lambda_6cad098c_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool SPECIALMenu_lambda_6cad098c_helper_func_cdecl(ManagedObject* const& aHandle)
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
}   // namespace ns_SPECIALMenu_lambda_6cad098c_helper_func_cdecl

// @f4 0x140bbaaf0  bscore/bstarrayalg.h:197
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t Find_SPECIALMenuEvent_NameChangedEvent_ArrayEqualFunctor(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}

// @f4 0x140bbab40  bscore/bstarrayalg.h:220
namespace ns_Find_BSTEventSink_SPECIALMenuEvent_NameChangedEvent {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t Find_BSTEventSink_SPECIALMenuEvent_NameChangedEvent(PointerArray* arArray, void* const& arValue)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < arArray->size && index == -1; ++i) {
        if (arArray->elements[i] == arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTEventSink_SPECIALMenuEvent_NameChangedEvent

// @f4 0x140bbab90  bscore/bstarrayalg.h:305
namespace ns_IsInArray_SPECIALMenuEvent_NameChangedEvent_ArrayEqualFunctor {
struct BSTEventSinkSPECIALMenuEvent_NameChangedEvent;  // BSTEventSink<SPECIALMenuEvent::NameChangedEvent>

// BSTArray<BSTEventSink<SPECIALMenuEvent::NameChangedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkSPECIALMenuEvent_NameChangedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<SPECIALMenuEvent::NameChangedEvent>*, BSTEventSink<SPECIALMenuEvent::NameChangedEvent>*>: tells whether two items are the same.
struct BSTEventSinkSPECIALMenuEvent_NameChangedEventEqualFunctor {
    bool operator()(const BSTEventSinkSPECIALMenuEvent_NameChangedEvent* a, const BSTEventSinkSPECIALMenuEvent_NameChangedEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray(BSTEventSinkSPECIALMenuEvent_NameChangedEventPtrArray& arArray, BSTEventSinkSPECIALMenuEvent_NameChangedEvent*& arValue, BSTEventSinkSPECIALMenuEvent_NameChangedEventEqualFunctor& arFunctor)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (arFunctor(static_cast<BSTEventSinkSPECIALMenuEvent_NameChangedEvent**>(arArray.data)[i], arValue)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_SPECIALMenuEvent_NameChangedEvent_ArrayEqualFunctor

// @f4 0x140bbabf0  bscore/bstarrayalg.h:310
namespace ns_IsInArray_BSTEventSink_SPECIALMenuEvent_NameChangedEvent {
struct BSTEventSinkSPECIALMenuEvent_NameChangedEvent;  // BSTEventSink<SPECIALMenuEvent::NameChangedEvent>

// BSTArray<BSTEventSink<SPECIALMenuEvent::NameChangedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkSPECIALMenuEvent_NameChangedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray(BSTEventSinkSPECIALMenuEvent_NameChangedEventPtrArray& arArray, BSTEventSinkSPECIALMenuEvent_NameChangedEvent*& arValue)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkSPECIALMenuEvent_NameChangedEvent**>(arArray.data)[i] == arValue) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_BSTEventSink_SPECIALMenuEvent_NameChangedEvent

// @f4 0x140bbac50  bsmenu/components/BSGFxObject.h:91
namespace ns_BSGFxObject_make_unique_ptr_char_14 {
struct BSGFxShaderFXTarget {
    virtual void* Destroy(unsigned int flags);
};

BSGFxShaderFXTarget* BSGFxShaderFXTarget_ctor_Value_char(void* memory, void* source, void* argument);
void* MemoryManager_Allocate(void* heap, unsigned __int64 size, unsigned int alignment, bool flag);
void MemoryManager_UpdateInitState(void* heap, void* state);
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

// Constructs a new object from a source and stores it in a smart-pointer slot, releasing the old one.
void BSGFxObject_make_unique_ptr_char_14(BSGFxShaderFXTarget** arPointer, char* arParam1, void* arParam2)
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
}   // namespace ns_BSGFxObject_make_unique_ptr_char_14

// @f4 0x140bbad20  bscore/BSTArray.inl:43
namespace ns_BSTArray_ctor_SPECIALMenuEvent {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_SPECIALMenuEvent(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_ctor_SPECIALMenuEvent

// @f4 0x140bbad60  bscore/bstevent.h:126
namespace ns_BSTEventSource_SPECIALMenuEvent_NameChangedEvent_ctor {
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
struct LockedLists140BBAD60 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140BBAD60();
};

// Starts unlocked with empty lists.
LockedLists140BBAD60::LockedLists140BBAD60() : flag(false)
{
}
}   // namespace ns_BSTEventSource_SPECIALMenuEvent_NameChangedEvent_ctor

// @f4 0x140bbadd0  bsmenu/tmenufactory.h:39
namespace ns_TMenuFactory_SPECIALMenu_g_pSPECIALMenuNameA_ctor {
struct UI;
struct UIPool;
struct Menu;
struct Registration;
struct Argument;

extern UI* BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;
extern UIPool BSTSingletonSDMOpStaticBuffer_UI_QBuffer_cBuffer;
UI* UI_ctor(UIPool* pool);
Menu* TMenuFactory_SPECIALMenu_g_pSPECIALMenuNameA_CreateMenu(Argument* argument);
void UI_RegisterMenu(UI* ui, const char* name, Menu* (*create)(Argument*), Argument* argument);

// Registers the SPECIALMenu creator with the UI, creating the UI on first use.  src: STRING "SPECIALMenu"
Registration* TMenuFactory_SPECIALMenu_g_pSPECIALMenuNameA_ctor(Registration* registration, Argument* apfStaticUpdate)
{
    if (!BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer)
        BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer = UI_ctor(&BSTSingletonSDMOpStaticBuffer_UI_QBuffer_cBuffer);
    UI_RegisterMenu(BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer, "SPECIALMenu", TMenuFactory_SPECIALMenu_g_pSPECIALMenuNameA_CreateMenu, apfStaticUpdate);
    return registration;
}
}   // namespace ns_TMenuFactory_SPECIALMenu_g_pSPECIALMenuNameA_ctor

// @f4 0x140bbae60  bscore/BSTArray.inl:155
namespace ns_BSTArray_dtor_SPECIALMenuEvent {
struct BSTEventSinkSPECIALMenuEvent_NameChangedEvent;  // BSTEventSink<SPECIALMenuEvent::NameChangedEvent>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<SPECIALMenuEvent::NameChangedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkSPECIALMenuEvent_NameChangedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_SPECIALMenuEvent();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkSPECIALMenuEvent_NameChangedEventPtrArray::BSTArray_dtor_SPECIALMenuEvent()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_dtor_SPECIALMenuEvent

// @f4 0x140bbaec0
namespace ns_BSTEventSource_SPECIALMenuEvent_NameChangedEvent_dtor {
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
void BSTEventSource_SPECIALMenuEvent_NameChangedEvent_dtor(Object* object) {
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
}   // namespace ns_BSTEventSource_SPECIALMenuEvent_NameChangedEvent_dtor

// @f4 0x140bbafc0  game/interface/menus/SPECIALMenu.cpp:112
namespace ns_nsSPECIALMenu_ConfirmResetPointsCallback_operator_call {
// Scaleform GFx::Value layout: object interface, type tag, object data.
struct GFxValue {
    void* objectInterface;
    unsigned int type;
    void* data;

    bool IsDisplayObject() const { return (type & 0x8f) == 0xa; }
};

struct ConfirmResetPointsCallback {
    char base[0x10];
    GFxValue* root;
};

// GFx::Value::ObjectInterface::Invoke(data, result, name, args, count, isDisplayObject)
extern void Scaleform_GFx_Value_ObjectInterface_Invoke(void* objectInterface, void* data, void* result,
                          const char* name, void* args, size_t count,
                          bool isDisplayObject);

static void Invoke(GFxValue* value, const char* name)
{
    Scaleform_GFx_Value_ObjectInterface_Invoke(value->objectInterface, value->data, NULL, name, NULL, 0,
                  value->IsDisplayObject());
}

void nsSPECIALMenu_ConfirmResetPointsCallback_operator_call(ConfirmResetPointsCallback* callback, bool acButtonPressed)
{
    if (!acButtonPressed)
        Invoke(callback->root, "ResetPoints");
    else
        Invoke(callback->root, "CancelReset");
}
}   // namespace ns_nsSPECIALMenu_ConfirmResetPointsCallback_operator_call

// @f4 0x140bbb020
namespace ns_nsSPECIALMenu_ConfirmResetPointsCallback_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed


// src: RTTI (.?AVIMessageBoxCallback@@)
class IMessageBoxCallback : public BSIntrusiveRefCounted {
public:
    virtual ~IMessageBoxCallback() {}
};

// src: RTTI (.?AVConfirmResetPointsCallback@nsSPECIALMenu@@)
namespace nsSPECIALMenu {
    class ConfirmResetPointsCallback : public IMessageBoxCallback {
    public:
        virtual ~ConfirmResetPointsCallback() {}
    };
}

// src: RTTI (slot 0 of nsSPECIALMenu::ConfirmResetPointsCallback's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(nsSPECIALMenu::ConfirmResetPointsCallback* object, unsigned int flags)
{
    object->nsSPECIALMenu::ConfirmResetPointsCallback::~ConfirmResetPointsCallback();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_nsSPECIALMenu_ConfirmResetPointsCallback_scalar_deleting_dtor

// @f4 0x140bbb070
extern "C" void SPECIALMenu_dtor(void *obj);

extern "C" AllocatorStub *Scaleform_Memory_pGlobalHeap;

struct ObjectStub
{
    // src: reasoned name - runs the base teardown and then, when the flag asks, returns the block to the global allocator.
    void *SPECIALMenu_scalar_deleting_dtor(unsigned int flag);
};

void *ObjectStub::SPECIALMenu_scalar_deleting_dtor(unsigned int flag)
{
    SPECIALMenu_dtor(this);

    if (flag & 1)
        Scaleform_Memory_pGlobalHeap->Free(this);

    return this;
}

// @f4 0x140bbb0b0  bscore/BSTArray.inl:584
namespace ns_BSTArray_Add_SPECIALMenuEvent {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t BSTArray_Add_SPECIALMenuEvent(PointerArray* array, void* const& aValue) {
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
}   // namespace ns_BSTArray_Add_SPECIALMenuEvent

// @f4 0x140bbb110  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_SPECIALMenuEvent {
struct BSTEventSinkSPECIALMenuEvent_NameChangedEvent;  // BSTEventSink<SPECIALMenuEvent::NameChangedEvent>

// BSTArray<BSTEventSink<SPECIALMenuEvent::NameChangedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkSPECIALMenuEvent_NameChangedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkSPECIALMenuEvent_NameChangedEventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkSPECIALMenuEvent_NameChangedEvent*));
}
}   // namespace ns_BSTArray_AddUninitialized_SPECIALMenuEvent

// @f4 0x140bbb150  bscore/BSTArray.inl:1188
namespace ns_BSTArray_Clear_SPECIALMenuEvent {
struct BSTEventSinkSPECIALMenuEvent_NameChangedEvent;  // BSTEventSink<SPECIALMenuEvent::NameChangedEvent>

// BSTArray<BSTEventSink<SPECIALMenuEvent::NameChangedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkSPECIALMenuEvent_NameChangedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkSPECIALMenuEvent_NameChangedEventPtrArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_Clear_SPECIALMenuEvent

// @f4 0x140bbb200  bscore/BSTArray.inl:1452
// Does nothing (an empty override or callback).
void BSTArray_DestructItems_SPECIALMenuEvent()
{
}

// @f4 0x140bbb210  bscore/BSTArray.inl:1478
namespace ns_BSTArray_MoveItems_SPECIALMenuEvent {
struct BSTEventSinkSPECIALMenuEvent_NameChangedEvent;  // BSTEventSink<SPECIALMenuEvent::NameChangedEvent>

// BSTArray<BSTEventSink<SPECIALMenuEvent::NameChangedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkSPECIALMenuEvent_NameChangedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkSPECIALMenuEvent_NameChangedEventPtrArray::MoveItems(uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    BSTArrayBase::MoveItems(data, aiDestIndex, aiSrcIndex, aiCount, sizeof(BSTEventSinkSPECIALMenuEvent_NameChangedEvent*));
}
}   // namespace ns_BSTArray_MoveItems_SPECIALMenuEvent

// @f4 0x140bbb240  bscore/bstevent.h:207
namespace ns_BSTEventSource_SPECIALMenuEvent_NameChangedEvent_Notify {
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

    void BSTEventSource_SPECIALMenuEvent_NameChangedEvent_Notify(const UnknownEvent* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown::BSTEventSource_SPECIALMenuEvent_NameChangedEvent_Notify(const UnknownEvent* arEvent)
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
}   // namespace ns_BSTEventSource_SPECIALMenuEvent_NameChangedEvent_Notify

// @f4 0x140bbb540  shared/ai/ActorValue.h:223
namespace ns_ActorValue_QINTELLIGENCE {
// ActorValue_QINTELLIGENCE: the pointer at +0x100 of the object BSTSingletonImplicit_ActorValue_QInstance returns.
// src: reasoned (name unknown)
struct Inner {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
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
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint64_t unkB8;  // B8
    uint64_t unkC0;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    uint64_t unkE0;  // E0
    uint64_t unkE8;  // E8
    uint64_t unkF0;  // F0
    uint64_t unkF8;  // F8
    void*    value;  // 100
};

Inner* BSTSingletonImplicit_ActorValue_QInstance();

void* ActorValue_QINTELLIGENCE()
{
    return BSTSingletonImplicit_ActorValue_QInstance()->value;
}
}   // namespace ns_ActorValue_QINTELLIGENCE

// @f4 0x140bbb560  bscore/bstevent.h:131
namespace ns_BSTEventSource_SPECIALMenuEvent_NameChangedEvent_RegisterSink {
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
void BSTEventSource_SPECIALMenuEvent_NameChangedEvent_RegisterSink(RegistrationLists* lists, void* pSink)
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
}   // namespace ns_BSTEventSource_SPECIALMenuEvent_NameChangedEvent_RegisterSink

// @f4 0x140bbb710  bscore/BSTArray.inl:1146
namespace ns_BSTArray_RemoveFast_SPECIALMenuEvent {
void BSTArray_RemoveFast_SPECIALMenuEvent(void* storage, uint32_t aiIndex, uint32_t aiHowMany)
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
}   // namespace ns_BSTArray_RemoveFast_SPECIALMenuEvent

// @f4 0x140bbb770  bscore/bstevent.h:166
namespace ns_BSTEventSource_SPECIALMenuEvent_NameChangedEvent_UnregisterSink {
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
void BSTArray_RemoveFast_SPECIALMenuEvent(ListedObjectArray* array, uint32_t index, uint32_t count);

void BSTEventSource_SPECIALMenuEvent_NameChangedEvent_UnregisterSink(ObjectLists* lists, ListedObject* pSink)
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
            BSTArray_RemoveFast_SPECIALMenuEvent(&active, index, 1);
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
}   // namespace ns_BSTEventSource_SPECIALMenuEvent_NameChangedEvent_UnregisterSink

// @f4 0x142a8a7a0  bsmain/bspointerhandlemanager.h:615
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_SPECIALMenu {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_SPECIALMenu();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_SPECIALMenu() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_SPECIALMenu);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_SPECIALMenu

// @f4 0x142a8a7d0  bsmain/bspointerhandlemanager.h:614
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_SPECIALMenu()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}

// @f4 0x142a8a7e0  bsresource/BSResourceEntryDB.h:534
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

// @f4 0x142a8a830  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_SPECIALMenu {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_SPECIALMenu();

void init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_SPECIALMenu()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_SPECIALMenu);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_SPECIALMenu

// @f4 0x142a8a840  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_SPECIALMenu {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_SPECIALMenu();

void init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_SPECIALMenu()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_SPECIALMenu);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_SPECIALMenu

// @f4 0x142a8a850  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_SPECIALMenu {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_SPECIALMenu();

void init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_SPECIALMenu()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_SPECIALMenu);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_SPECIALMenu

// @f4 0x142a8a860  bscore/bscoremath.h:47
extern float DEG_1_SPECIALMenu;
extern float DEG_15_SPECIALMenu;

// Derives one global setting from another at startup.
void init_DEG_15_SPECIALMenu()
{
    DEG_15_SPECIALMenu = DEG_1_SPECIALMenu * 15.0f;
}

// @f4 0x142a8a880  bscore/bscoremath.h:44
namespace ns_init_DEG_1_SPECIALMenu {
extern float DEG_TO_RAD_SPECIALMenu;
extern float DEG_1_SPECIALMenu;

void init_DEG_1_SPECIALMenu()
{
    DEG_1_SPECIALMenu = DEG_TO_RAD_SPECIALMenu;
}
}   // namespace ns_init_DEG_1_SPECIALMenu

// @f4 0x142a8a8a0  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_SPECIALMenu[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_SPECIALMenu()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_SPECIALMenu, 0);
}

// @f4 0x142a8a8b0  bshavok/bhkconvert.h:58
namespace ns_init_bhkConvert_fBS2HkScaleSC_SPECIALMenu {
extern float fHk2BSScaleSC_SPECIALMenu;
extern float fBS2HkScaleSC_SPECIALMenu;

// Derives one global setting from another at startup.
void init_bhkConvert_fBS2HkScaleSC_SPECIALMenu()
{
    fBS2HkScaleSC_SPECIALMenu = 1.0f / fHk2BSScaleSC_SPECIALMenu;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_SPECIALMenu

// @f4 0x142a8a8d0  bspathfinding/MovementDefines.h:247
extern float DEG_15_SPECIALMenu;
extern float fMaxAngleToConsiderForwardC_SPECIALMenu;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_SPECIALMenu()
{
    fMaxAngleToConsiderForwardC_SPECIALMenu = DEG_15_SPECIALMenu;
}

// @f4 0x142a8a8f0  bspathfinding/MovementDefines.h:205
namespace ns_init_Movement_Constants_fSmallAngleS_SPECIALMenu {
extern float DEG_1_SPECIALMenu;
extern float fSmallAngleS_SPECIALMenu;

void init_Movement_Constants_fSmallAngleS_SPECIALMenu()
{
    fSmallAngleS_SPECIALMenu = DEG_1_SPECIALMenu;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_SPECIALMenu

// @f4 0x142a8a910  bspathfinding/MovementDefines.h:208
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_SPECIALMenu {
extern float DEG_1_SPECIALMenu;
extern float fSmallAngleSpeedS_SPECIALMenu;

void init_Movement_Constants_fSmallAngleSpeedS_SPECIALMenu()
{
    fSmallAngleSpeedS_SPECIALMenu = DEG_1_SPECIALMenu;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_SPECIALMenu

// @f4 0x142a8a930  game/interface/menus/SPECIALMenu.cpp:41
// InitSPECIALMenuUI: lazily create the shared UI object in its static storage,
// then register the SPECIAL menu page with its callback.
// src: reasoned name from the "SPECIALMenu" argument and the registration callee.
extern "C" {
extern void* BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;   // singleton instance pointer
extern char  BSTSingletonSDMOpStaticBuffer_UI_QBuffer_cBuffer[]; // in-place storage for the singleton
void* UI_ctor(void* p); // construct the object at p
void  UI_RegisterMenu(void* obj, const char* page, void (*cb)(void*), int flags);
void  TMenuFactory_SPECIALMenu_g_pSPECIALMenuNameA_CreateMenu(void* obj); // callback invoked for the menu page
}

void InitSPECIALMenuUI()
{
    void* obj = BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;
    if (!obj)
    {
        obj = UI_ctor(BSTSingletonSDMOpStaticBuffer_UI_QBuffer_cBuffer);
        BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer = obj;
    }
    UI_RegisterMenu(obj, "SPECIALMenu", TMenuFactory_SPECIALMenu_g_pSPECIALMenuNameA_CreateMenu, 0);
}

// @f4 0x142a8a970  game/interface/menus/SPECIALMenu.cpp:46


extern __declspec(thread) unsigned int etMemContextS;   // memory context id of the running thread
extern INISettingCollection* SettingT_INISettingCollection_pCollection;   // the INISettingCollection singleton
extern Setting sSalesmanActorID;   // INISetting "sSalesmanActorID:Interface"
void SettingT_INISettingCollection_InitCollection();   // creates the INISettingCollection singleton on first use
void atexit_sSalesmanActorID();   // the setting's atexit destructor
int atexit_atonexit(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "sSalesmanActorID:Interface": registers it with the INISettingCollection.
// src: STRING "sSalesmanActorID:Interface" (the key of the setting at sSalesmanActorID)
void InitINISetting_sSalesmanActorID_Interface()
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Add(&sSalesmanActorID);
    etMemContextS = uiSaved;
    atexit_atonexit(atexit_sSalesmanActorID);
}

// @f4 0x142a8a9d0  game/interface/menus/SPECIALMenu.cpp:52
namespace ns_init_sValidNameCharsFile {


extern __declspec(thread) unsigned int etMemContextS;   // memory context id of the running thread
extern INISettingCollection* SettingT_INISettingCollection_pCollection;   // the INISettingCollection singleton
extern Setting sValidNameCharsFile;   // INISetting "sValidNameCharsFile:General"
void SettingT_INISettingCollection_InitCollection();   // creates the INISettingCollection singleton on first use
void atexit_sValidNameCharsFile();   // the setting's atexit destructor
int atexit_atonexit(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "sValidNameCharsFile:General": registers it with the INISettingCollection.
// src: STRING "sValidNameCharsFile:General" (the key of the setting at sValidNameCharsFile)
void InitINISetting_sValidNameCharsFile_General()
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Add(&sValidNameCharsFile);
    etMemContextS = uiSaved;
    atexit_atonexit(atexit_sValidNameCharsFile);
}
}   // namespace ns_init_sValidNameCharsFile

// @f4 0x142a8aa30  bshavok/bhkconvert.h:61
namespace ns_init_bhkConvert_vBS2HkScaleSC_SPECIALMenu {
extern float fBS2HkScaleSC_SPECIALMenu;
extern float vBS2HkScaleSC_SPECIALMenu;
extern float vBS2HkScaleSC_m128_f32_1_SPECIALMenu;
extern float vBS2HkScaleSC_m128_f32_2_SPECIALMenu;

// Fills three global settings from one at startup.
void init_bhkConvert_vBS2HkScaleSC_SPECIALMenu()
{
    vBS2HkScaleSC_SPECIALMenu = fBS2HkScaleSC_SPECIALMenu;
    vBS2HkScaleSC_m128_f32_1_SPECIALMenu = fBS2HkScaleSC_SPECIALMenu;
    vBS2HkScaleSC_m128_f32_2_SPECIALMenu = fBS2HkScaleSC_SPECIALMenu;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_SPECIALMenu

// @f4 0x142a8aa60  bshavok/bhkconvert.h:55
namespace ns_init_bhkConvert_vHk2BSScaleSC_SPECIALMenu {
extern float fHk2BSScaleSC_SPECIALMenu;
extern float vHk2BSScaleSC_SPECIALMenu;
extern float vHk2BSScaleSC_m128_f32_1_SPECIALMenu;
extern float vHk2BSScaleSC_m128_f32_2_SPECIALMenu;

// Fills three global settings from one at startup.
void init_bhkConvert_vHk2BSScaleSC_SPECIALMenu()
{
    vHk2BSScaleSC_SPECIALMenu = fHk2BSScaleSC_SPECIALMenu;
    vHk2BSScaleSC_m128_f32_1_SPECIALMenu = fHk2BSScaleSC_SPECIALMenu;
    vHk2BSScaleSC_m128_f32_2_SPECIALMenu = fHk2BSScaleSC_SPECIALMenu;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_SPECIALMenu

// @f4 0x142bcfeb0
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

// @f4 0x142bcff10
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_SPECIALMenu {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_SPECIALMenu()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_SPECIALMenu

// @f4 0x142bcff20
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_SPECIALMenu {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_SPECIALMenu()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_SPECIALMenu

// @f4 0x142bcff30
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_SPECIALMenu {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_SPECIALMenu()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_SPECIALMenu

// @f4 0x142bcff40
namespace ns_atexit_SPECIALMenuEvent_QSource_eventSource {
struct ElementArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

void BSTArray_DestructItems_SPECIALMenuEvent(BSTArrayHeapAllocator* allocator, uint32_t first, uint32_t count);
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

extern ElementArray eventSource_pPendingUnregistersA_pBuffer_SPECIALMenu;
extern ElementArray eventSource_pPendingRegistersA_pBuffer_SPECIALMenu;
extern ElementArray eventSource_pSinksA_pBuffer_SPECIALMenu;

// Releases the elements and storage of an array, then runs its member destructors.
inline void DestroyArray(ElementArray* array) {
    if (array->allocator.data) {
        BSTArray_DestructItems_SPECIALMenuEvent(&array->allocator, 0, array->base.size);
        array->allocator.Deallocate();
        array->base.size = 0;
    }
    BSTArrayBase_dtor(&array->base);
    BSTArrayHeapAllocator_dtor(&array->allocator);
}

// Exit-time teardown of three static arrays.
void atexit_SPECIALMenuEvent_QSource_eventSource() {
    DestroyArray(&eventSource_pPendingUnregistersA_pBuffer_SPECIALMenu);
    DestroyArray(&eventSource_pPendingRegistersA_pBuffer_SPECIALMenu);
    DestroyArray(&eventSource_pSinksA_pBuffer_SPECIALMenu);
}
}   // namespace ns_atexit_SPECIALMenuEvent_QSource_eventSource

// @f4 0x142bd0030
namespace ns_atexit_sSalesmanActorID {
class Setting;

void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_INISettingCollection_InitCollection();
        SettingT_INISettingCollection_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "sSalesmanActorID:Interface".
extern SettingT<INISettingCollection> sSalesmanActorID;

// Exit-time destructor of the INI setting "sSalesmanActorID:Interface".  src: STRING "sSalesmanActorID:Interface" (the setting's key)
void DestroyINISetting_sSalesmanActorID_Interface()
{
    sSalesmanActorID.~SettingT();
}
}   // namespace ns_atexit_sSalesmanActorID

// @f4 0x142bd0070
namespace ns_atexit_sValidNameCharsFile {
class Setting;

void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_INISettingCollection_InitCollection();
        SettingT_INISettingCollection_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "sValidNameCharsFile:General".
extern SettingT<INISettingCollection> sValidNameCharsFile;

// Exit-time destructor of the INI setting "sValidNameCharsFile:General".  src: STRING "sValidNameCharsFile:General" (the setting's key)
void DestroyINISetting_sValidNameCharsFile_General()
{
    sValidNameCharsFile.~SettingT();
}
}   // namespace ns_atexit_sValidNameCharsFile
