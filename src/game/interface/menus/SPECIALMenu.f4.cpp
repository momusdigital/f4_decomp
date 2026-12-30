// Functions of game/interface/menus/SPECIALMenu in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <memory>
#include <new>
#include "MemoryManager.h"
#include "BSFixedString.h"
#include "NiPoint3.h"
#include "TESForm.h"
#include <intrin.h>
#include <type_traits>
#include "shared/BSInputEventUser.h"
#include "shared/IMenu.h"
#include "shared/NiRect.h"
#include "shared/SWFToCodeFunctionHandler.h"
#include "shared/NiColor.h"
#include "BSTEventSink.h"
#include "types/UIMessage.h"
#include "types/HUDModeType.h"
#include "types/ControlMap.h"
#include "types/TESFullName.h"
#include "TESObjectREFR.h"
#include "types/NiNode.h"
#include "types/BSGFxShaderFXTarget.h"
#include "enums/UserEvents.h"

// @f4 0x140bb8780  game/interface/menus/SPECIALMenu.cpp:127
namespace ns_SPECIALMenu_ctor {
namespace Scaleform {
// A counted pointer of Scaleform objects.  src: PC_PDB_2019 (class name)
template <class T>
class Ptr {
public:
    T* pObject;
};
namespace GFx {
// A Scaleform movie.  src: PC_PDB_2019 (class name)
class Movie {
public:
    // How a movie fills its view.  src: PC_PDB_2019 (enum name); values src: modding community (CommonLibF4)
    enum ScaleModeType {
        kNoScale = 0,
        kShowAll = 1,
        kExactFit = 2,
        kNoBorder = 3,
    };
};
// A value passed between the game and its Scaleform movies (0x20 bytes).  src: PC_PDB_2019 (layout)
class Value {
public:
    Value() : pObjectInterface(0), Type(0) {}
    void* pObjectInterface;
    uint32_t Type;
    void* pData;
    uint64_t DataAux;
};
}  // namespace GFx
}  // namespace Scaleform

// The colours of the HUD.  src: PC_PDB_2019 (enum name); values src: modding community (CommonLibF4)
enum HUDColorTypes {
    kNoColorMultiplier = 0,
    kMenuNoColorBackground = 1,
    kGameplayHUDColor = 2,
    kHUDColor3 = 3,
};
// The colours of a shaded background.  src: PC_PDB_2019 (enum name); values src: reasoned
enum BackgroundColorTypes {
    kBackgroundColor_Normal = 0,
    kBackgroundColor_HUD = 1,
};

// A display object drawn with the game's shader effects.  src: PC_PDB_2019 (class name)
class BSGFxShaderFXTarget {
public:
    // src: PC_PDB_2019 (bound names)
    void CreateAndSetFiltersToHUD(HUDColorTypes type, float alpha);
    void EnableShadedBackground(BackgroundColorTypes type, float alpha);
    void EnableShadedBackground(const NiColor& color, float alpha);
};

// A movie object the game holds.  src: PC_PDB_2019 (class name)
class BSGFxObject {
public:
    // Makes a T from the arguments and gives it to the pointer.  src: PC_PDB_2019 (bound names)
    template <class T, class A>
    static void make_unique_ptr(std::unique_ptr<T>& pointer, A& argument);
    template <class T, class A, class B>
    static void make_unique_ptr(std::unique_ptr<T>& pointer, A& argument1, B& argument2);
    // Makes a T, held through its base.  src: PC_PDB_2019 (bound name)
    template <class T, class Base, class A>
    static void make_unique_ptr(std::unique_ptr<Base>& pointer, A& argument);
};

// A BSTArray of pointers.  src: PC_PDB_2019 (class name BSTArray)
template <class T>
struct PointerArray : BSTArrayHeapAllocator, BSTArrayBase {
    void push_back(T item)
    {
        uint32_t currentCapacity = capacity;
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
        uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(T));
        new (&static_cast<T*>(data)[index]) T(item);
    }
    // Adds an item when there is room.  src: reasoned
    uint32_t Add(T item)
    {
        uint32_t currentCapacity = capacity;
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
        uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(T));
        if (index != uint32_t(-1)) {
            new (&data[index]) T(item);
        }
        return index;
    }
};

class IMenu;

// Loads the menus' movies.  src: PC_PDB_2019 (class name)
class BSScaleformManager {
public:
    // src: PC_PDB_2019 (bound name)
    bool LoadMovie(IMenu& menu, Scaleform::Ptr<Scaleform::GFx::Movie>& movie, const char* name, const char* rootPath,
        Scaleform::GFx::Movie::ScaleModeType scaleMode, float backgroundAlpha);
};
// The Scaleform manager singleton.  src: PC_PDB_2019 (BSScaleformManager* pinstanceS)
extern BSScaleformManager* BSTSingletonSDMBase_pinstanceS_BSScaleformManager;

// What a message to a menu asks.  src: PC_PDB_2019 (enum name); values src: modding community (CommonLibF4)
enum UI_MESSAGE_TYPE {
    kMessage_Update = 0,
    kMessage_Show = 1,
    kMessage_Reshow = 2,
    kMessage_Hide = 3,
};
// The queue of messages to the menus.  src: PC_PDB_2019 (class name)
class UIMessageQueue {
public:
    // src: PC_PDB_2019 (bound name)
    void AddMessage(const BSFixedString& menu, UI_MESSAGE_TYPE type);
};
// The UI message queue.  src: PC_PDB_2019 (UIMessageQueue* pinstanceS)
extern UIMessageQueue* BSTSingletonSDMBase_pinstanceS_UIMessageQueue;

// The alpha of the shaded objects.  src: reasoned
extern float real_3f800000;

// A menu.  src: PC_PDB_2019 (class name, bases and field names)
class IMenu : public SWFToCodeFunctionHandler, public BSInputEventUser {
public:
    Scaleform::GFx::Value MenuObj;                         // +20
    Scaleform::Ptr<Scaleform::GFx::Movie> pUIMovie;        // +40
    BSFixedString CustomRendererName;                      // +48
    BSFixedString MenuName;                                // +50
    unsigned int uiMenuFlags;                              // +58
    uint8_t pad5C[8];
    unsigned char ucDepthPriority;                         // +64
    uint8_t pad65[3];
    unsigned int eInputContext;                            // +68
    uint8_t pad6C[4];
};
// A menu with shader-effect objects and a button bar.  src: PC_PDB_2019 (class name)
class GameMenuBase : public IMenu {
protected:
    // src: PC_PDB_2019 (bound names)
    GameMenuBase();
    void SetUpButtonBar(BSGFxShaderFXTarget& buttonBar, const char* name, HUDColorTypes colorType);
    void SetMenuHUDMode(const HUDModeType& mode);

public:
    // src: PC_PDB_2019 (bound name)
    void SetViewportRect(const NiRect<float>& rect);

    PointerArray<BSGFxShaderFXTarget*> shaderFXObjects;    // +70
    std::unique_ptr<BSGFxShaderFXTarget> filterHolder;     // +88  src: modding community (CommonLibF4)
    uint8_t pad90[0x50];
};


// A mode of the HUD.  src: PC_PDB_2019 (class name)
namespace HUDMode {
    // src: PC_PDB_2019 (bound name)
    const HUDModeType& QSpecialMode();
}
// SendHUDMessage::PopHudMode  // src: PC_PDB_2019 0x140ae1ff0 (the Buffout 4 PDB calls it PushHudMode)
void SendHUDMessage_PushHudMode(const HUDModeType& mode);

// The events the player's input sends.  src: PC_PDB_2019 (namespace name)
namespace UserEvents {
    // The input contexts.  src: PC_PDB_2019 (enum name); value src: reasoned
    enum INPUT_CONTEXT_ID {
        kContext_Menu = 3,
    };
}
// The control map.  src: PC_PDB_2019 (ControlMap* pinstanceS)
extern ControlMap* BSTSingletonSDMBase_pinstanceS_ControlMap;

// A handle to a playing sound.  src: PC_PDB_2019 (class name); layout src: modding community (CommonLibF4)
struct BSSoundHandle {
    BSSoundHandle() : soundID(0xffffffff), assumeSuccess(false), state(0) {}
    uint32_t soundID;
    bool assumeSuccess;
    int8_t state;
};

// `anonymous namespace'::LoadValidChars  // src: PC_PDB_2019 0x140bba600 (the characters a name may use)
void LoadValidChars();

// The menu that sets the player's S.P.E.C.I.A.L. and name.  src: PC_PDB_2019 (class name and field names)
class SPECIALMenu : public GameMenuBase {
public:
    // src: PC_PDB_2019 (bound name)
    SPECIALMenu(const UIMessage& arMessage);
    virtual ~SPECIALMenu();

    bool bVirtualKeyboardPendingEvt;                              // +E0
    Scaleform::GFx::Value DataArray;                              // +E8
    BSSoundHandle hPerkSound;                                     // +108
    std::unique_ptr<BSGFxShaderFXTarget> pBackgroundBrackets_mc;  // +110
};

// Builds the S.P.E.C.I.A.L. menu: its input context and movie, the shaded filter holder and background, the button
// bar, the HUD mode and a viewport with a 5% margin; then loads the characters a name may use.
// src: PC_PDB_2019 0x140bb8780
SPECIALMenu::SPECIALMenu(const UIMessage&)
    : bVirtualKeyboardPendingEvt(false)
{
    uiMenuFlags |= 0x84184a9;
    BSTSingletonSDMBase_pinstanceS_ControlMap->PushInputContext(UserEvents::kContext_Menu);
    BSTSingletonSDMBase_pinstanceS_BSScaleformManager->LoadMovie(*this, pUIMovie, "SPECIALMenu", "root1.Menu_mc", Scaleform::GFx::Movie::kNoBorder, 0.0f);
    BSGFxObject::make_unique_ptr(filterHolder, *pUIMovie.pObject, "root1.Menu_mc");
    filterHolder->CreateAndSetFiltersToHUD(kGameplayHUDColor, real_3f800000);
    shaderFXObjects.push_back(filterHolder.get());
    BSGFxObject::make_unique_ptr(pBackgroundBrackets_mc, *filterHolder, "Background_mc");
    pBackgroundBrackets_mc->EnableShadedBackground(kBackgroundColor_HUD, real_3f800000);
    shaderFXObjects.push_back(pBackgroundBrackets_mc.get());
    SetUpButtonBar(*filterHolder, "ButtonHintBar_mc", kGameplayHUDColor);
    SendHUDMessage_PushHudMode(HUDMode::QSpecialMode());
    NiRect<float> renderArea = { 0.05f, 0.95f, 0.05f, 0.95f };
    SetViewportRect(renderArea);
    LoadValidChars();
}
}   // namespace ns_SPECIALMenu_ctor

// @f4 0x140bb89a0  game/interface/menus/SPECIALMenu.cpp:154
namespace ns_SPECIALMenu_dtor {
struct EventSource;
extern EventSource* BSTSingletonSDMBase_pinstanceS_ControlMap;
void ControlMap_PopInputContext(EventSource* source, uint32_t type);
struct MenuTimer;
void BSSoundHandle_Stop(MenuTimer* timer);
struct UIManager;
UIManager* HUDMode_QSpecialMode();
void SendHUDMessage_PopHudMode(UIManager* manager);
struct Value;
void Scaleform_GFx_Value_ObjectInterface_ObjectRelease(void* data, Value* texture, void* allocator);
class IMenu;
void GameMenuBase_dtor(IMenu* menu);

struct Value {
    bool IsManaged() const { return (flags >> 6) & 1; }
    __forceinline void Clear() {
        if (IsManaged()) {
            Scaleform_GFx_Value_ObjectInterface_ObjectRelease(data, this, allocator);
            data = 0;
        }
        flags = 0;
    }
    __forceinline ~Value() { Clear(); }

    void* data;
    uint32_t flags;
    uint32_t unk0c;
    void* allocator;
    uint64_t unk18;
};


struct OwnedPointer {
    __forceinline ~OwnedPointer() {
        if (object) {
            delete object;
        }
    }

    BSGFxShaderFXTarget* object;
};

class __declspec(novtable) SWFToCodeFunctionHandler {
public:
    __forceinline virtual ~SWFToCodeFunctionHandler() {}

    uint64_t unk08;
};

class __declspec(novtable) BSInputEventUser {
public:
    __forceinline virtual ~BSInputEventUser() {}

    uint64_t unk18;
};

class __declspec(novtable) IMenu : public SWFToCodeFunctionHandler, public BSInputEventUser {
public:
    __forceinline virtual ~IMenu() { GameMenuBase_dtor(this); }
    virtual void OnMenuStart();

    uint8_t unk20[0xc8];
};

class __declspec(novtable) GameMenuBase : public IMenu {
public:
    __forceinline virtual ~GameMenuBase() {}
    virtual void UpdateButtons();
};

class SPECIALMenu : public GameMenuBase {
public:
    __forceinline virtual ~SPECIALMenu() {
        ControlMap_PopInputContext(BSTSingletonSDMBase_pinstanceS_ControlMap, UserEvents::ICI_VIRT_CONTROLLER);
        BSSoundHandle_Stop(reinterpret_cast<MenuTimer*>(&timer));
        SendHUDMessage_PopHudMode(HUDMode_QSpecialMode());
        texture.Clear();
    }

    Value texture;
    uint64_t timer;
    OwnedPointer owned;
};

// src: RTTI (SPECIALMenu dtor body, non-deleting)
void SPECIALMenu_dtor(SPECIALMenu* menu) {
    menu->SPECIALMenu::~SPECIALMenu();
}
}   // namespace ns_SPECIALMenu_dtor

// @f4 0x140bb8a70  game/interface/menus/SPECIALMenu.cpp:351
namespace ns_SPECIALMenu_AdvanceMovie {
namespace Scaleform {
namespace GFx {
// A value passed between the game and its Scaleform movies (0x20 bytes).  src: PC_PDB_2019 (layout)
class Value {
public:
    enum ValueType {
        VT_Undefined = 0,
        VT_Boolean = 2,
        VT_String = 6,
        VT_DisplayObject = 10,
        VTC_ManagedBit = 0x40,
        VTC_TypeMask = 0x8f,
    };
    // The movie side of a managed value.  src: PC_PDB_2019 (class name)
    class ObjectInterface {
    public:
        // src: PC_PDB_2019 (bound names)
        bool Invoke(void* data, Value* result, const char* name, const Value* args, unsigned __int64 argCount,
            bool isDisplayObject);
        void ObjectRelease(Value* value, void* data);
    };

    Value() : pObjectInterface(0), Type(VT_Undefined) {}
    ~Value()
    {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
        Type = VT_Undefined;
    }
    bool IsManagedValue() const { return (Type & VTC_ManagedBit) != 0; }
    bool IsDisplayObject() const { return (Type & VTC_TypeMask) == VT_DisplayObject; }
    void ReleaseManagedValue()
    {
        pObjectInterface->ObjectRelease(this, mValue.pData);
        pObjectInterface = 0;
    }
    void SetString(const char* value)
    {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
        Type = VT_String;
        mValue.pString = value;
    }
    void SetBoolean(bool value)
    {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
        Type = VT_Boolean;
        mValue.BValue = value;
    }
    bool Invoke(const char* name, Value* result, const Value* args, unsigned __int64 argCount)
    {
        return pObjectInterface->Invoke(mValue.pData, result, name, args, argCount, IsDisplayObject());
    }

    ObjectInterface* pObjectInterface;
    ValueType Type;
    union ValueUnion {
        bool BValue;
        const char* pString;
        void* pData;
    } mValue;
    void* DataAux;
};
}  // namespace GFx
}  // namespace Scaleform


// The parts of an NPC form before its name.  src: reasoned (the name at +120)
class TESNPCHead {
public:
    virtual ~TESNPCHead();
    uint8_t pad08[0x118];
};

// An NPC form.  src: PC_PDB_2019 (class name)
class TESNPC : public TESNPCHead, public TESFullName {
};

// An actor.  src: PC_PDB_2019 (class name)
class Actor {
public:
    // src: PC_PDB_2019 (bound name)
    TESNPC* GetNPC() const;
};
// The player.  src: reasoned
extern Actor* pPlayer_2;

// The control map.  src: PC_PDB_2019 (ControlMap* pinstanceS)
extern ControlMap* BSTSingletonSDMBase_pinstanceS_ControlMap;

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
    virtual void ProcessMessage();
    // src: PC_PDB_2019 (bound name)
    virtual void AdvanceMovie(float afTimeDelta, unsigned __int64 auiTime);
    uint8_t pad08[0x18];
    Scaleform::GFx::Value menuObj;   // +20
    uint8_t pad40[0xa0];
};

// The base of the game's menus.  src: PC_PDB_2019 (class name)
class GameMenuBase : public IMenu {
};

// The S.P.E.C.I.A.L. menu.  src: PC_PDB_2019 (class name and layout)
class SPECIALMenu : public GameMenuBase {
public:
    virtual void AdvanceMovie(float afTimeDelta, unsigned __int64 auiTime);

    bool bVirtualKeyboardPendingEvt;       // +E0
};

// Advances the S.P.E.C.I.A.L. menu: when the on-screen keyboard has closed, gives the movie the player's name and
// ends text entry.
// src: PC_PDB_2019 0x140bb8a70
void SPECIALMenu::AdvanceMovie(float afTimeDelta, unsigned __int64 auiTime)
{
    if (bVirtualKeyboardPendingEvt) {
        Scaleform::GFx::Value args[2];
        args[0].SetString(pPlayer_2->GetNPC()->GetFullName());
        args[1].SetBoolean(true);
        menuObj.Invoke("onVirtualKeyboardResult", 0, args, 2);
        BSTSingletonSDMBase_pinstanceS_ControlMap->SetTextEntryMode(false);
        bVirtualKeyboardPendingEvt = false;
    }
    IMenu::AdvanceMovie(afTimeDelta, auiTime);
}
}   // namespace ns_SPECIALMenu_AdvanceMovie

// @f4 0x140bb9260  game/interface/menus/SPECIALMenu.cpp:214
namespace ns_SPECIALMenu_OnVirtualKeyboardCancel {
// src: PC_PDB_2019 0x140bb9260 (SPECIALMenu::OnVirtualKeyboardCancel, Game/Interface/Menus/SPECIALMenu.cpp)
// Tells the menu movie to cancel the name edit, passing the player's current name.

namespace Scaleform {
namespace GFx {

// src: PC_PDB_2019 (Scaleform::GFx::Value, reduced)
class Value
{
public:
    enum ValueType
    {
        VT_Undefined = 0,
        VT_String = 6,
        VT_DisplayObject = 10,
        VTC_ManagedBit = 0x40,
        VTC_ConvertBit = 0x80,
        VTC_TypeMask = VTC_ConvertBit | 0x0F
    };

    // src: PC_PDB_2019 (Scaleform::GFx::Value::ObjectInterface)
    class ObjectInterface
    {
    public:
        bool Invoke(void* pdata, Value* presult, const char* name, const Value* pargs, unsigned __int64 nargs,
                    bool isdobj);
        void ObjectRelease(Value* val, void* pobj);
    };

    Value() : pObjectInterface(0), Type(VT_Undefined) {}
    ~Value()
    {
        if (IsManagedValue())
            ReleaseManagedValue();
        Type = VT_Undefined;
    }

    Value& operator=(const char* ps)
    {
        SetString(ps);
        return *this;
    }

    ValueType GetType() const { return ValueType(Type & VTC_TypeMask); }
    bool IsManagedValue() const { return (Type & VTC_ManagedBit) != 0; }
    bool IsDisplayObject() const { return GetType() == VT_DisplayObject; }
    void ReleaseManagedValue()
    {
        pObjectInterface->ObjectRelease(this, mValue.pData);
        pObjectInterface = 0;
    }
    void SetString(const char* ps)
    {
        if (IsManagedValue())
            ReleaseManagedValue();
        Type = VT_String;
        mValue.pString = ps;
    }
    bool Invoke(const char* name, const Value* pargs, unsigned __int64 nargs)
    {
        return pObjectInterface->Invoke(mValue.pData, 0, name, pargs, nargs, IsDisplayObject());
    }

    ObjectInterface* pObjectInterface;   // 00
    unsigned Type;                       // 08
    union
    {
        const char* pString;
        void* pData;
    } mValue;                            // 10
    unsigned __int64 DataAux;            // 18
};

}   // namespace GFx
}   // namespace Scaleform


// src: PC_PDB_2019 (TESNPC, reduced to its TESFullName part)
class TESNPC
{
public:
    TESFullName* AsFullName() { return reinterpret_cast<TESFullName*>(reinterpret_cast<char*>(this) + 0x120); }
};

// src: PC_PDB_2019 (Actor)
class Actor
{
public:
    TESNPC* GetNPC() const;
};

extern Actor* pPlayer_2;   // PlayerCharacter singleton

// src: PC_PDB_2019 (IMenu / GameMenuBase, reduced)
class GameMenuBase
{
public:
    void* vtable;                         // 00
    char unk08[0x18];                     // 08
    Scaleform::GFx::Value menuObj;        // 20
};

// src: PC_PDB_2019 (SPECIALMenu)
class SPECIALMenu : public GameMenuBase
{
public:
    void OnVirtualKeyboardCancel();
};

void SPECIALMenu::OnVirtualKeyboardCancel()
{
    if (pPlayer_2->GetNPC()->AsFullName()->GetFullName())
    {
        Scaleform::GFx::Value argsA;
        argsA = pPlayer_2->GetNPC()->AsFullName()->GetFullName();
        menuObj.Invoke("CancelVirtualKeyboardNameEdit", &argsA, 1);
    }
}
}   // namespace ns_SPECIALMenu_OnVirtualKeyboardCancel

// @f4 0x140bb9360  game/interface/menus/SPECIALMenu.cpp:377
namespace ns_SPECIALMenu_InitMenu {
struct Value;
struct TESForm;
struct BSString;

extern "C" const char str_empty[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
void Scaleform_GFx_Value_operator_assign(void* target);
void Scaleform_GFx_Movie_CreateObject(void* movie, Value* result, const char* className, const Value* args, uint32_t argCount);
void Scaleform_GFx_Value_ObjectInterface_ObjectRelease(void* objInterface, Value* val, void* data);
bool Scaleform_GFx_Value_ObjectInterface_SetMember(void* objInterface, void* data, const char* name, const Value* val, bool isDisplayObject);
bool Scaleform_GFx_Value_ObjectInterface_PushBack(void* objInterface, void* data, const Value* val);
const char* ActorValueInfo_GetActorValueName(TESForm* form);
void TESDescription_GetDescription(void* description, BSString* out, TESForm* parent);

static inline void HeapFree(void* mem) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Instance_cbuffer.Deallocate(mem, false);
}

struct ActorValueList {
    TESForm* values[0x4A];
};

ActorValueList* BSTSingletonImplicit_ActorValue_QInstance();

struct BSString {
    char* data;
    uint16_t length;
    uint16_t capacity;

    BSString() : data(0), length(0), capacity(0) {}

    ~BSString() {
        if (data) {
            HeapFree(data);
            data = 0;
        }
    }

    const char* c_str() const {
        return data ? data : str_empty;
    }
};

struct Value {
    void* pObjectInterface;
    uint32_t type;
    union {
        const char* pString;
        void* pData;
    } value;
    void* dataAux;

    Value() : pObjectInterface(0), type(0) {}

    ~Value() {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
        type = 0;
    }

    bool IsManagedValue() const {
        return (bool)((type >> 6) & 1);
    }

    void ReleaseManagedValue() {
        Scaleform_GFx_Value_ObjectInterface_ObjectRelease(pObjectInterface, this, value.pData);
        pObjectInterface = 0;
    }

    bool IsArray() const {
        return (type & 0x8F) == 9;
    }

    bool IsDisplayObject() const {
        return (type & 0x8F) == 0x0A;
    }

    Value& operator=(const char* str) {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
        type = 6;
        value.pString = str;
        return *this;
    }

    bool SetMember(const char* name, const Value& val) {
        return Scaleform_GFx_Value_ObjectInterface_SetMember(pObjectInterface, value.pData, name, &val, IsDisplayObject());
    }

    bool PushBack(const Value& val) {
        return Scaleform_GFx_Value_ObjectInterface_PushBack(pObjectInterface, value.pData, &val);
    }
};

struct SPECIALMenu {
    uint8_t pad00[0x40];
    void* pUIMovie;
    uint8_t pad48[0xA0];
    uint8_t intro[8];
    void InitMenu(Value* list);
};

// src: STRING "$SpecialIntroText"
void SPECIALMenu::InitMenu(Value* arDataArray) {
    if (arDataArray->IsArray()) {
        Value newItemObj;
        Value tempVal;
        BSString cdesc;

        Scaleform_GFx_Value_operator_assign(intro);

        Scaleform_GFx_Movie_CreateObject(pUIMovie, &newItemObj, 0, 0, 0);
        tempVal = "$SpecialIntroText";
        newItemObj.SetMember("description", tempVal);
        arDataArray->PushBack(newItemObj);

        Scaleform_GFx_Movie_CreateObject(pUIMovie, &newItemObj, 0, 0, 0);
        tempVal = ActorValueInfo_GetActorValueName(BSTSingletonImplicit_ActorValue_QInstance()->values[0x49]);
        newItemObj.SetMember("text", tempVal);
        TESDescription_GetDescription((uint8_t*)BSTSingletonImplicit_ActorValue_QInstance()->values[0x49] + 0x30, &cdesc, 0);
        tempVal = cdesc.c_str();
        newItemObj.SetMember("description", tempVal);
        arDataArray->PushBack(newItemObj);

        Scaleform_GFx_Movie_CreateObject(pUIMovie, &newItemObj, 0, 0, 0);
        tempVal = ActorValueInfo_GetActorValueName(BSTSingletonImplicit_ActorValue_QInstance()->values[0x2E]);
        newItemObj.SetMember("text", tempVal);
        TESDescription_GetDescription((uint8_t*)BSTSingletonImplicit_ActorValue_QInstance()->values[0x2E] + 0x30, &cdesc, 0);
        tempVal = cdesc.c_str();
        newItemObj.SetMember("description", tempVal);
        arDataArray->PushBack(newItemObj);

        Scaleform_GFx_Movie_CreateObject(pUIMovie, &newItemObj, 0, 0, 0);
        tempVal = ActorValueInfo_GetActorValueName(BSTSingletonImplicit_ActorValue_QInstance()->values[0x18]);
        newItemObj.SetMember("text", tempVal);
        TESDescription_GetDescription((uint8_t*)BSTSingletonImplicit_ActorValue_QInstance()->values[0x18] + 0x30, &cdesc, 0);
        tempVal = cdesc.c_str();
        newItemObj.SetMember("description", tempVal);
        arDataArray->PushBack(newItemObj);

        Scaleform_GFx_Movie_CreateObject(pUIMovie, &newItemObj, 0, 0, 0);
        tempVal = ActorValueInfo_GetActorValueName(BSTSingletonImplicit_ActorValue_QInstance()->values[0x11]);
        newItemObj.SetMember("text", tempVal);
        TESDescription_GetDescription((uint8_t*)BSTSingletonImplicit_ActorValue_QInstance()->values[0x11] + 0x30, &cdesc, 0);
        tempVal = cdesc.c_str();
        newItemObj.SetMember("description", tempVal);
        arDataArray->PushBack(newItemObj);

        Scaleform_GFx_Movie_CreateObject(pUIMovie, &newItemObj, 0, 0, 0);
        tempVal = ActorValueInfo_GetActorValueName(BSTSingletonImplicit_ActorValue_QInstance()->values[0x20]);
        newItemObj.SetMember("text", tempVal);
        TESDescription_GetDescription((uint8_t*)BSTSingletonImplicit_ActorValue_QInstance()->values[0x20] + 0x30, &cdesc, 0);
        tempVal = cdesc.c_str();
        newItemObj.SetMember("description", tempVal);
        arDataArray->PushBack(newItemObj);

        Scaleform_GFx_Movie_CreateObject(pUIMovie, &newItemObj, 0, 0, 0);
        tempVal = ActorValueInfo_GetActorValueName(BSTSingletonImplicit_ActorValue_QInstance()->values[0x03]);
        newItemObj.SetMember("text", tempVal);
        TESDescription_GetDescription((uint8_t*)BSTSingletonImplicit_ActorValue_QInstance()->values[0x03] + 0x30, &cdesc, 0);
        tempVal = cdesc.c_str();
        newItemObj.SetMember("description", tempVal);
        arDataArray->PushBack(newItemObj);

        Scaleform_GFx_Movie_CreateObject(pUIMovie, &newItemObj, 0, 0, 0);
        tempVal = ActorValueInfo_GetActorValueName(BSTSingletonImplicit_ActorValue_QInstance()->values[0x28]);
        newItemObj.SetMember("text", tempVal);
        TESDescription_GetDescription((uint8_t*)BSTSingletonImplicit_ActorValue_QInstance()->values[0x28] + 0x30, &cdesc, 0);
        tempVal = cdesc.c_str();
        newItemObj.SetMember("description", tempVal);
        arDataArray->PushBack(newItemObj);
    }
}
}   // namespace ns_SPECIALMenu_InitMenu

// @f4 0x140bba210  game/interface/menus/SPECIALMenu.cpp:506
namespace ns_SPECIALMenu_ConfirmReset {
class MemoryManager
{
public:
    static MemoryManager& GetSingleton();
    void* Allocate(size_t size, unsigned int alignment, bool aligned);

protected:
    static void UpdateInitState(char* buffer, unsigned int* initFence);
};

extern unsigned int MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;

inline MemoryManager& MemoryManager::GetSingleton()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        UpdateInitState(reinterpret_cast<char*>(&MemoryManager_Instance_cbuffer), &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Instance_cbuffer;
}

namespace Scaleform { namespace GFx {

class Value
{
public:
    enum ValueType
    {
        VT_Undefined = 0,
        VT_DisplayObject = 10,
        VT_TypeMask = 0x8f,
        VT_ManagedBit = 0x40
    };

    class ObjectInterface
    {
    public:
        bool GetMember(void* pdata, const char* name, Value* pval, bool isdobj) const;
        void ObjectRelease(Value* val, void* pobj);
    };

    Value() : pObjectInterface(0), Type(VT_Undefined) {}
    ~Value()
    {
        if (IsManagedValue())
            ReleaseManagedValue();
    }

    bool IsManagedValue() const { return (static_cast<uint8_t>(Type >> 6) & 1) != 0; }
    bool IsDisplayObject() const { return (Type & VT_TypeMask) == VT_DisplayObject; }
    bool GetBool() const { return mValue.BValue; }

    bool GetMember(const char* name, Value* pval) const
    {
        return pObjectInterface->GetMember(mValue.pData, name, pval, IsDisplayObject());
    }

    void ReleaseManagedValue()
    {
        pObjectInterface->ObjectRelease(this, mValue.pData);
        pObjectInterface = 0;
    }

    union ValueUnion
    {
        double NValue;
        bool BValue;
        const char* pString;
        void* pData;
    };

    ObjectInterface* pObjectInterface;
    unsigned int Type;
    ValueUnion mValue;
    size_t DataAux;
};

} }

class BSIntrusiveRefCounted
{
public:
    BSIntrusiveRefCounted() : uiRefCount(0) {}
    unsigned int uiRefCount;
};

class IMessageBoxCallback : public BSIntrusiveRefCounted
{
public:
    virtual ~IMessageBoxCallback();
    virtual void operator()(unsigned char buttonIndex) = 0;

    void* operator new(size_t size) { return MemoryManager::GetSingleton().Allocate(size, 0, false); }
    void operator delete(void* memory);
};

enum WARNING_TYPES
{
};

class MessageMenuManager
{
public:
    void Create(const char* pHeader, const char* pBody, IMessageBoxCallback* pCallback, WARNING_TYPES eWarningType,
        const char* pButton1, const char* pButton2, const char* pButton3, const char* pButton4, bool bAllowRepeat);


};

extern MessageMenuManager* BSTSingletonSDMBase_pinstanceS_MessageMenuManager;



class IMenu : public SWFToCodeFunctionHandler, public BSInputEventUser
{
public:
    Scaleform::GFx::Value menuObj;
};

class GameMenuBase : public IMenu
{
};

class SPECIALMenu : public GameMenuBase
{
protected:
    void ConfirmReset();
};

namespace nsSPECIALMenu {

class ConfirmResetPointsCallback : public IMessageBoxCallback
{
public:
    ConfirmResetPointsCallback(Scaleform::GFx::Value* apMenuObj) : pMenuObj(apMenuObj) {}
    virtual ~ConfirmResetPointsCallback();
    virtual void operator()(unsigned char buttonIndex);

    Scaleform::GFx::Value* pMenuObj;
};

}

// src: PC_PDB_2019 0x140bba210
void SPECIALMenu::ConfirmReset()
{
    Scaleform::GFx::Value ret;
    menuObj.GetMember("isDirty", &ret);
    if (ret.GetBool())
    {
        BSTSingletonSDMBase_pinstanceS_MessageMenuManager->Create("", "$SpecialConfirmResetPoints",
            new nsSPECIALMenu::ConfirmResetPointsCallback(&menuObj), static_cast<WARNING_TYPES>(0x1a), "$OK",
            "$Cancel", 0, 0, false);
    }
}
}   // namespace ns_SPECIALMenu_ConfirmReset

// @f4 0x140bba330  game/interface/menus/SPECIALMenu.cpp:519
namespace ns_SPECIALMenu_TryAccept {

class TESActorBaseComponents : public TESForm // src: RTTI, with the component offset recovered from the calls
{
    // The bounds and actor data, container, spell list, and AI components precede TESFullName.
    std::aligned_storage<0x100, 8>::type actorComponents;
};

class TESActorBase : public TESActorBaseComponents, public TESFullName {}; // src: RTTI
class TESNPC : public TESActorBase {}; // src: RTTI

class Actor : public TESObjectREFR // src: PC_PDB_2019 0x140da4320
{
public:
    TESNPC* GetNPC() const;
};

namespace Scaleform { namespace GFx {
class Value // src: PC_PDB_2019 member names, inline bodies as in the other matched Scaleform users
{
public:
    enum ValueType {
        TypeUndefined = 0, TypeDisplayObject = 10, ManagedFlag = 0x40, TypeMask = 0x8f
    };
    class ObjectInterface
    {
    public:
        bool GetMember(void*, const char*, Value*, bool) const;
        bool Invoke(void*, Value*, const char*, const Value*, unsigned __int64, bool);
        void ObjectRelease(Value*, void*);
    };

    Value() : pObjectInterface(0), Type(TypeUndefined) {}
    ~Value()
    {
        if (IsManagedValue())
            ReleaseManagedValue();
    }
    int GetInt() const { return mValue.IValue; }
    bool GetMember(const char* name, Value* result) const
    {
        return pObjectInterface->GetMember(mValue.pData, name, result, IsDisplayObject());
    }
    bool Invoke(const char* name, Value* result = 0)
    {
        return pObjectInterface->Invoke(mValue.pData, result, name, 0, 0, IsDisplayObject());
    }
protected:
    void ReleaseManagedValue()
    {
        pObjectInterface->ObjectRelease(this, mValue.pData);
        pObjectInterface = 0;
    }

private:
    bool IsManagedValue() const { return (Type & ManagedFlag) != 0; }
    bool IsDisplayObject() const { return (Type & TypeMask) == TypeDisplayObject; }
    union ValueUnion { int IValue; void* pData; };
    ObjectInterface* pObjectInterface;
    ValueType Type;
    ValueUnion mValue;
    unsigned __int64 DataAux;
};
}}


class BSScaleformMovie;
class BSWFToCodeFunctionHandler // src: RTTI and modding community
{
public:
    virtual ~BSWFToCodeFunctionHandler();

private:
    BSScaleformMovie* movie;
};

class IMenu : public BSWFToCodeFunctionHandler, public BSInputEventUser // src: modding community
{
protected:
    Scaleform::GFx::Value stage;
};

class GameMenuBase : public IMenu {}; // src: RTTI

class SPECIALMenu : public GameMenuBase // src: PC_PDB_2019 0x140bba330
{
protected:
    void TryAccept();
};

class IMessageBoxCallback;
enum WARNING_TYPES { WARNING_SPECIAL_MENU = 0x1a }; // src: reasoned from the validation messages
class MessageMenuManager // src: PC_PDB_2019 0x1412ad190
{
public:
    void Create(const char* title, const char* message, IMessageBoxCallback* callback,
                WARNING_TYPES type, const char* button1, const char* button2,
                const char* button3, const char* button4, bool modal);
};

namespace SPECIALMenuEvent {
struct NameChangedEvent // src: PC_PDB_2019 0x140bbb240, with fields inferred from the notification
{
    const char* name;
    bool accepted;
};
}

template <class Event>
class BSTEventSource // src: PC_PDB_2019 0x140bbb240
{
public:
    void Notify(const Event& event);
};

namespace InterfaceStrings {
const BSFixedString& QSPECIALMenu(); // src: PC_PDB_2019 0x14204c3f0
}

enum UI_MESSAGE_TYPE { kHide = 3 }; // src: modding community
class UIMessageQueue // src: PC_PDB_2019 0x14204cb90
{
public:
    void AddMessage(const BSFixedString& menu, UI_MESSAGE_TYPE type);
};

class TESCamera;
enum CameraStates { kDialogue = 12 }; // src: modding community
class BSIntrusiveRefCounted // src: modding community
{
public:
    void IncRef() { _InterlockedIncrement(&uiRefCount); }
    long DecRef() { return _InterlockedDecrement(&uiRefCount); }

    long uiRefCount;
};

class TESCameraState : public BSIntrusiveRefCounted, public BSInputEventUser // src: RTTI and modding community
{
public:
    virtual ~TESCameraState();

private:
    TESCamera* camera;

public:
    CameraStates stateID;
};

class DialogueCameraState : public TESCameraState // src: PC_PDB_2019 0x14083b340
{
public:
    void ForceBackToLastSpeaker(unsigned int speaker);
};

template <class T>
struct BSTSmartPointerIntrusiveRefCount // src: modding community
{
    static void Acquire(T* ptr) { ptr->IncRef(); }
    static void Release(T* ptr)
    {
        if (ptr->DecRef() == 0)
            delete ptr;
    }
};

template <class T, template <class> class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer // src: modding community
{
public:
    BSTSmartPointer(const BSTSmartPointer& aOther)
    {
        T* pObject = aOther.pPtr;
        pPtr = pObject;
        if (aOther.pPtr)
            RefManager<T>::Acquire(pObject);
    }
    ~BSTSmartPointer()
    {
        T* pObject = pPtr;
        if (pObject)
            RefManager<T>::Release(pObject);
    }

    T* pPtr;
};

class TESCamera // src: RTTI and modding community
{
public:
    virtual ~TESCamera();

    float yawInput;
    float pitchInput;
    NiPoint3 translationInput;
    float zoomInput;
    NiNode* cameraRoot;
    BSTSmartPointer<TESCameraState> currentState;
};

class PlayerCamera : public TESCamera // src: PC_PDB_2019 0x14124e7f0
{
    bool QCameraEquals(unsigned int state) const;
    friend class SPECIALMenu;
};

extern Actor* pPlayer_2;
extern MessageMenuManager* BSTSingletonSDMBase_pinstanceS_MessageMenuManager;
extern const char str_empty[];
extern const char str_OK[];
extern const char pValidChars[];
extern const char* sSalesmanActorID_uValue_str;
extern UIMessageQueue* BSTSingletonSDMBase_pinstanceS_UIMessageQueue;
extern PlayerCamera* BSTSingletonSDMBase_pinstanceS_PlayerCamera;

// SPECIALMenuEvent::QSource; the symbol map binds this address under another name.
BSTEventSource<SPECIALMenuEvent::NameChangedEvent>& SPECIALMenuEvent_QSource();

extern "C" __declspec(dllimport) size_t __cdecl strspn(const char* str, const char* charset);
extern "C" __declspec(dllimport) unsigned long __cdecl strtoul(const char* str, char** endptr, int radix);

// src: PC_PDB_2019 0x140bba330
void SPECIALMenu::TryAccept()
{
    if (pPlayer_2->GetNPC()->GetFullNameLength() == 0)
    {
        BSTSingletonSDMBase_pinstanceS_MessageMenuManager->Create(str_empty, "$SpecialNameEmpty", 0, WARNING_SPECIAL_MENU, str_OK, 0, 0, 0, false);
        return;
    }

    if (strspn(pPlayer_2->GetNPC()->GetFullName(), pValidChars) != pPlayer_2->GetNPC()->GetFullNameLength())
    {
        BSTSingletonSDMBase_pinstanceS_MessageMenuManager->Create(str_empty, "$SpecialNameCharacter", 0, WARNING_SPECIAL_MENU, str_OK, 0, 0, 0, false);
        return;
    }

    Scaleform::GFx::Value ret;
    stage.GetMember("pointsRemaining", &ret);
    if (ret.GetInt() > 0)
    {
        BSTSingletonSDMBase_pinstanceS_MessageMenuManager->Create(str_empty, "$SpecialPointsRemaining", 0, WARNING_SPECIAL_MENU, str_OK, 0, 0, 0, false);
    }
    else
    {
        SPECIALMenuEvent::NameChangedEvent event;
        event.name = pPlayer_2->GetBaseFullName();
        event.accepted = true;
        SPECIALMenuEvent_QSource().Notify(event);

        UIMessageQueue* queue = BSTSingletonSDMBase_pinstanceS_UIMessageQueue;
        queue->AddMessage(InterfaceStrings::QSPECIALMenu(), kHide);
        stage.Invoke("onExitButtonClicked");

        if (BSTSingletonSDMBase_pinstanceS_PlayerCamera->QCameraEquals(kDialogue))
        {
            BSTSmartPointer<TESCameraState> spState(BSTSingletonSDMBase_pinstanceS_PlayerCamera->currentState);
            if (spState.pPtr && spState.pPtr->stateID == kDialogue)
            {
                unsigned int speaker = 0;
                if (*sSalesmanActorID_uValue_str)
                    speaker = strtoul(sSalesmanActorID_uValue_str, 0, 16);
                static_cast<DialogueCameraState*>(spState.pPtr)->ForceBackToLastSpeaker(speaker);
            }
        }
    }
}
}   // namespace ns_SPECIALMenu_TryAccept

// @f4 0x140bbb180  bsmenu/tmenufactory.h:49
namespace ns_TMenuFactory_SPECIALMenu_g_pSPECIALMenuNameA_CreateMenu {
namespace Scaleform {

class SysAllocPaged;
class AllocInfo;

// A Scaleform memory heap.  src: modding community (CommonLibF4)
class MemoryHeap {
public:
    struct HeapDesc;
    class LimitHandler;

    virtual ~MemoryHeap();
    virtual void CreateArena(uint64_t arena, SysAllocPaged* sysAlloc) = 0;
    virtual void DestroyArena(uint64_t arena) = 0;
    virtual bool ArenaIsEmpty(uint64_t arena) = 0;
    virtual MemoryHeap* CreateHeap(const char* name, const HeapDesc& desc) = 0;
    virtual void SetLimitHandler(LimitHandler* handler) = 0;
    virtual void SetLimit(uint64_t newLimit) = 0;
    virtual void AddRef() = 0;
    virtual void Release() = 0;
    virtual void* Alloc(uint64_t size, const AllocInfo* info = 0) = 0;
    virtual void* Alloc(uint64_t size, uint64_t align, const AllocInfo* info = 0) = 0;
};

}

// Scaleform::Memory::pGlobalHeap, the heap Scaleform objects are allocated from (set by
// Scaleform::MemoryHeap::CreateRootHeapMH).  src: modding community (Buffout 4 PDB)
extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

// The thread's current memory context (which pool new allocations are counted against).  src: reasoned
extern __declspec(thread) uint32_t etMemContextS;

// Sets the thread's memory context for its lifetime.  src: reasoned
struct MemoryContextScope {
    explicit MemoryContextScope(uint32_t context) : saved(etMemContextS) { etMemContextS = context; }
    ~MemoryContextScope() { etMemContextS = saved; }
    uint32_t saved;
};

// src: RTTI (class key)
class UIMessage;

// src: RTTI (class key)
class SPECIALMenu : public IMenu {
public:
    // SPECIALMenu::SPECIALMenu(UIMessage&)  // src: modding community (Buffout 4 PDB)
    SPECIALMenu* SPECIALMenu_ctor(UIMessage& message);
};

// src: modding community (Buffout 4 PDB)
extern char* g_pSPECIALMenuName;

// Makes the menu named MenuName.  src: modding community (Buffout 4 PDB)
template <class T, char** MenuName>
class TMenuFactory {
public:
    static IMenu* CreateMenu(UIMessage& message);
};

// Allocates and constructs a SPECIALMenu.  src: modding community (Buffout 4 PDB)
template <>
IMenu* TMenuFactory<SPECIALMenu, &g_pSPECIALMenuName>::CreateMenu(UIMessage& arMessage)
{
    MemoryContextScope context(66);
    void* memory = Scaleform_Memory_pGlobalHeap->Alloc(0x118);  // sizeof(SPECIALMenu)
    if (memory) {
        return static_cast<SPECIALMenu*>(memory)->SPECIALMenu_ctor(arMessage);
    }
    return 0;
}
}   // namespace ns_TMenuFactory_SPECIALMenu_g_pSPECIALMenuNameA_CreateMenu
