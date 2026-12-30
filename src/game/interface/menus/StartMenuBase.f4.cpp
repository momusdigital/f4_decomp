// Functions of game/interface/menus/StartMenuBase in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <memory>
#include "BSFixedString.h"
#include "Setting.h"
#include <new>
#include "shared/BSGFxShaderFXTarget.h"
#include "shared/BSInputEventUser.h"
#include "shared/SWFToCodeFunctionHandler.h"
#include "types/ControlMap.h"
#include "types/IUIMessageData.h"

// @f4 0x140bbba70  game/interface/menus/StartMenuBase.cpp:69
namespace ns_StartMenuBase_ctor {
// The engine's optional value.  src: PC_PDB_2019 (class name); layout src: reasoned (the flag after the value)
template <class T>
class BSTOptional {
public:
    BSTOptional() : hasValue(false) {}
    ~BSTOptional()
    {
        if (hasValue) {
            value.~T();
            hasValue = false;
        }
    }
    union {
        T value;
    };
    bool hasValue;
};

namespace Scaleform {
namespace GFx {

// A value passed between the game and its Scaleform movies (0x20 bytes).  src: PC_PDB_2019 (layout)
class Value {
public:
    enum ValueType {
        VT_Undefined = 0,
        VTC_ManagedBit = 0x40,
    };

    // The movie side of a managed value.  src: PC_PDB_2019 (class name)
    class ObjectInterface {
    public:
        // Scaleform::GFx::Value::ObjectInterface::ObjectRelease  // src: PC_PDB_2019 0x1420b9c80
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
    void ReleaseManagedValue()
    {
        pObjectInterface->ObjectRelease(this, pData);
        pObjectInterface = 0;
    }

    ObjectInterface* pObjectInterface;
    ValueType Type;
    void* pData;
    uint64_t DataAux;
};

}  // namespace GFx
}  // namespace Scaleform


// What a menu does while it is open.  src: modding community (CommonLibF4 UI_MENU_FLAGS)
enum UI_MENU_FLAGS : unsigned int {
    kPausesGame = 1 << 0,
    kUsesMenuContext = 1 << 3,
    kTopmostRenderedMenu = 1 << 9,
    kAllowSaving = 1 << 11,
    kCustomRendering = 1 << 15,
    kUsesMovementToDirection = 1 << 27,
};

// A menu.  src: PC_PDB_2019 (class name); layout src: modding community (CommonLibF4: menuFlags at +58)
class IMenu : public SWFToCodeFunctionHandler, public BSInputEventUser {
public:
    uint8_t pad20[0x38];
    unsigned int menuFlags;   // +58
};

// The base of the game's full-screen menus.  src: PC_PDB_2019 (class name); layout src: reasoned (the first member of
// StartMenuBase at +E0)
class GameMenuBase : public IMenu {
protected:
    // src: PC_PDB_2019 (bound names)
    GameMenuBase();
    virtual ~GameMenuBase();
public:
    uint8_t pad5C[0x80];
};

namespace UserEvents {
    // An input context.  src: PC_PDB_2019 (enum name)
    enum INPUT_CONTEXT_ID {
    };
}

// The control map.  src: PC_PDB_2019 (ControlMap* pinstanceS)
extern ControlMap* BSTSingletonSDMBase_pinstanceS_ControlMap;

// Lists and loads saved games.  src: PC_PDB_2019 (class name)
class UISaveLoadManager {
public:
    // src: PC_PDB_2019 (bound name)
    void Shutdown();
};
// The save/load manager.  src: PC_PDB_2019 (UISaveLoadManager* pinstanceS)
extern UISaveLoadManager* BSTSingletonSDMBase_pinstanceS_UISaveLoadManager;

// The menu the main menu and its submenus share.  src: PC_PDB_2019 (class name and layout)
// A game difficulty.  src: PC_PDB_2019 (enum name)
enum DifficultyLevel {
};

class StartMenuBase : public GameMenuBase {
public:
    StartMenuBase();
    virtual ~StartMenuBase();

    std::unique_ptr<BSGFxShaderFXTarget> pMainPanel;   // +E0
    std::unique_ptr<BSGFxShaderFXTarget> pVersionText;   // +E8
    std::unique_ptr<BSGFxShaderFXTarget> pMainPanelBackground;   // +F0
    std::unique_ptr<BSGFxShaderFXTarget> pLoadPanelBackground;   // +F8
    std::unique_ptr<BSGFxShaderFXTarget> pLoadPanelBrackets;   // +100
    std::unique_ptr<BSGFxShaderFXTarget> pLoadPanelList;   // +108
    std::unique_ptr<BSGFxShaderFXTarget> pLoadPanelPlayerInfo;   // +110
    std::unique_ptr<BSGFxShaderFXTarget> pConfirmText;   // +118
    std::unique_ptr<BSGFxShaderFXTarget> pLevelText;   // +120
    std::unique_ptr<BSGFxShaderFXTarget> pPlaytimeText;   // +128
    std::unique_ptr<BSGFxShaderFXTarget> pLocationText;   // +130
    std::unique_ptr<BSGFxShaderFXTarget> pLevelMeter;   // +138
    std::unique_ptr<BSGFxShaderFXTarget> pModsLoadedText;   // +140
    std::unique_ptr<BSGFxShaderFXTarget> pSettingsCategoryList;   // +148
    std::unique_ptr<BSGFxShaderFXTarget> pSettingsList;   // +150
    std::unique_ptr<BSGFxShaderFXTarget> pDLCList;   // +158
    std::unique_ptr<BSGFxShaderFXTarget> pLoadingIcon;   // +160
    std::unique_ptr<BSGFxShaderFXTarget> pColorReference;   // +168
    std::unique_ptr<BSGFxShaderFXTarget> pSplashScreenText;   // +170
    std::unique_ptr<BSGFxShaderFXTarget> pControlsPanel;   // +178
    std::unique_ptr<BSGFxShaderFXTarget> pHelpPanelBackground;   // +180
    std::unique_ptr<BSGFxShaderFXTarget> pHelpListBackground;   // +188
    std::unique_ptr<BSGFxShaderFXTarget> pGamerTagPanel;   // +190
    std::unique_ptr<BSGFxShaderFXTarget> pGamerTagText;   // +198
    std::unique_ptr<BSGFxShaderFXTarget> pGamerTagIcon;   // +1A0
    std::unique_ptr<BSGFxShaderFXTarget> pBethesdaLogo;   // +1A8
    std::unique_ptr<BSGFxShaderFXTarget> pCharacterSelectList;   // +1B0
    std::unique_ptr<BSGFxShaderFXTarget> pRemapPrompt;   // +1B8
    std::unique_ptr<BSGFxShaderFXTarget> pSettingGuideText;   // +1C0
    std::unique_ptr<BSGFxShaderFXTarget> pBlackBackground;   // +1C8
    std::unique_ptr<BSGFxShaderFXTarget> pModManager;   // +1D0
    std::unique_ptr<BSGFxShaderFXTarget> pDLCImageSizer;   // +1D8
    std::unique_ptr<BSGFxShaderFXTarget> pDLCPanelBrackets;   // +1E0
    std::unique_ptr<BSGFxShaderFXTarget> pLoginObj;   // +1E8
    std::unique_ptr<BSGFxShaderFXTarget> pMotD;   // +1F0
    BSTOptional<DifficultyLevel> CurrentDisplayDifficultyLevel;   // +1F8
    Scaleform::GFx::Value SaveLoadPanelObj;                     // +200
    bool GameDataReady;                                         // +220
    bool bControlsChanged;                                      // +221
};

// The open start menu, and a flag.  src: reasoned
extern StartMenuBase* StartMenuBase_pMenu_S;
extern bool StartMenuBase_QuittingToMainMenu;

// Opens the start menu: sets its menu flags, pushes its input context and records it as the open start menu.
// src: PC_PDB_2019 0x140bbba70
StartMenuBase::StartMenuBase()
{
    menuFlags |= kPausesGame | kUsesMenuContext | kTopmostRenderedMenu | kAllowSaving | kCustomRendering
        | kUsesMovementToDirection;
    GameDataReady = false;
    bControlsChanged = false;
    BSTSingletonSDMBase_pinstanceS_ControlMap->PushInputContext(UserEvents::INPUT_CONTEXT_ID(3));
    StartMenuBase_pMenu_S = this;
    StartMenuBase_QuittingToMainMenu = false;
}
}   // namespace ns_StartMenuBase_ctor

// @f4 0x140bbbbe0  game/interface/menus/StartMenuBase.cpp:82
namespace ns_StartMenuBase_dtor {
// The engine's optional value.  src: PC_PDB_2019 (class name); layout src: reasoned (the flag after the value)
template <class T>
class BSTOptional {
public:
    BSTOptional() : hasValue(false) {}
    ~BSTOptional()
    {
        if (hasValue) {
            value.~T();
            hasValue = false;
        }
    }
    union {
        T value;
    };
    bool hasValue;
};

namespace Scaleform {
namespace GFx {

// A value passed between the game and its Scaleform movies (0x20 bytes).  src: PC_PDB_2019 (layout)
class Value {
public:
    enum ValueType {
        VT_Undefined = 0,
        VTC_ManagedBit = 0x40,
    };

    // The movie side of a managed value.  src: PC_PDB_2019 (class name)
    class ObjectInterface {
    public:
        // Scaleform::GFx::Value::ObjectInterface::ObjectRelease  // src: PC_PDB_2019 0x1420b9c80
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
    void ReleaseManagedValue()
    {
        pObjectInterface->ObjectRelease(this, pData);
        pObjectInterface = 0;
    }

    ObjectInterface* pObjectInterface;
    ValueType Type;
    void* pData;
    uint64_t DataAux;
};

}  // namespace GFx
}  // namespace Scaleform


// What a menu does while it is open.  src: modding community (CommonLibF4 UI_MENU_FLAGS)
enum UI_MENU_FLAGS : unsigned int {
    kPausesGame = 1 << 0,
    kUsesMenuContext = 1 << 3,
    kTopmostRenderedMenu = 1 << 9,
    kAllowSaving = 1 << 11,
    kCustomRendering = 1 << 15,
    kUsesMovementToDirection = 1 << 27,
};

// A menu.  src: PC_PDB_2019 (class name); layout src: modding community (CommonLibF4: menuFlags at +58)
class IMenu : public SWFToCodeFunctionHandler, public BSInputEventUser {
public:
    uint8_t pad20[0x38];
    unsigned int menuFlags;   // +58
};

// The base of the game's full-screen menus.  src: PC_PDB_2019 (class name); layout src: reasoned (the first member of
// StartMenuBase at +E0)
class GameMenuBase : public IMenu {
protected:
    // src: PC_PDB_2019 (bound names)
    GameMenuBase();
    virtual ~GameMenuBase();
public:
    uint8_t pad5C[0x80];
};

namespace UserEvents {
    // An input context.  src: PC_PDB_2019 (enum name)
    enum INPUT_CONTEXT_ID {
    };
}

// The control map.  src: PC_PDB_2019 (ControlMap* pinstanceS)
extern ControlMap* BSTSingletonSDMBase_pinstanceS_ControlMap;

// Lists and loads saved games.  src: PC_PDB_2019 (class name)
class UISaveLoadManager {
public:
    // src: PC_PDB_2019 (bound name)
    void Shutdown();
};
// The save/load manager.  src: PC_PDB_2019 (UISaveLoadManager* pinstanceS)
extern UISaveLoadManager* BSTSingletonSDMBase_pinstanceS_UISaveLoadManager;

// The menu the main menu and its submenus share.  src: PC_PDB_2019 (class name and layout)
// A game difficulty.  src: PC_PDB_2019 (enum name)
enum DifficultyLevel {
};

class StartMenuBase : public GameMenuBase {
public:
    StartMenuBase();
    virtual ~StartMenuBase();

    std::unique_ptr<BSGFxShaderFXTarget> pMainPanel;   // +E0
    std::unique_ptr<BSGFxShaderFXTarget> pVersionText;   // +E8
    std::unique_ptr<BSGFxShaderFXTarget> pMainPanelBackground;   // +F0
    std::unique_ptr<BSGFxShaderFXTarget> pLoadPanelBackground;   // +F8
    std::unique_ptr<BSGFxShaderFXTarget> pLoadPanelBrackets;   // +100
    std::unique_ptr<BSGFxShaderFXTarget> pLoadPanelList;   // +108
    std::unique_ptr<BSGFxShaderFXTarget> pLoadPanelPlayerInfo;   // +110
    std::unique_ptr<BSGFxShaderFXTarget> pConfirmText;   // +118
    std::unique_ptr<BSGFxShaderFXTarget> pLevelText;   // +120
    std::unique_ptr<BSGFxShaderFXTarget> pPlaytimeText;   // +128
    std::unique_ptr<BSGFxShaderFXTarget> pLocationText;   // +130
    std::unique_ptr<BSGFxShaderFXTarget> pLevelMeter;   // +138
    std::unique_ptr<BSGFxShaderFXTarget> pModsLoadedText;   // +140
    std::unique_ptr<BSGFxShaderFXTarget> pSettingsCategoryList;   // +148
    std::unique_ptr<BSGFxShaderFXTarget> pSettingsList;   // +150
    std::unique_ptr<BSGFxShaderFXTarget> pDLCList;   // +158
    std::unique_ptr<BSGFxShaderFXTarget> pLoadingIcon;   // +160
    std::unique_ptr<BSGFxShaderFXTarget> pColorReference;   // +168
    std::unique_ptr<BSGFxShaderFXTarget> pSplashScreenText;   // +170
    std::unique_ptr<BSGFxShaderFXTarget> pControlsPanel;   // +178
    std::unique_ptr<BSGFxShaderFXTarget> pHelpPanelBackground;   // +180
    std::unique_ptr<BSGFxShaderFXTarget> pHelpListBackground;   // +188
    std::unique_ptr<BSGFxShaderFXTarget> pGamerTagPanel;   // +190
    std::unique_ptr<BSGFxShaderFXTarget> pGamerTagText;   // +198
    std::unique_ptr<BSGFxShaderFXTarget> pGamerTagIcon;   // +1A0
    std::unique_ptr<BSGFxShaderFXTarget> pBethesdaLogo;   // +1A8
    std::unique_ptr<BSGFxShaderFXTarget> pCharacterSelectList;   // +1B0
    std::unique_ptr<BSGFxShaderFXTarget> pRemapPrompt;   // +1B8
    std::unique_ptr<BSGFxShaderFXTarget> pSettingGuideText;   // +1C0
    std::unique_ptr<BSGFxShaderFXTarget> pBlackBackground;   // +1C8
    std::unique_ptr<BSGFxShaderFXTarget> pModManager;   // +1D0
    std::unique_ptr<BSGFxShaderFXTarget> pDLCImageSizer;   // +1D8
    std::unique_ptr<BSGFxShaderFXTarget> pDLCPanelBrackets;   // +1E0
    std::unique_ptr<BSGFxShaderFXTarget> pLoginObj;   // +1E8
    std::unique_ptr<BSGFxShaderFXTarget> pMotD;   // +1F0
    BSTOptional<DifficultyLevel> CurrentDisplayDifficultyLevel;   // +1F8
    Scaleform::GFx::Value SaveLoadPanelObj;                     // +200
    bool GameDataReady;                                         // +220
    bool bControlsChanged;                                      // +221
};

// The open start menu, and a flag.  src: reasoned
extern StartMenuBase* StartMenuBase_pMenu_S;
extern bool StartMenuBase_QuittingToMainMenu;

// Closes the start menu: drops its input context, shuts the save list down and frees its movie parts.
// src: PC_PDB_2019 0x140bbbbe0
StartMenuBase::~StartMenuBase()
{
    StartMenuBase_pMenu_S = 0;
    BSTSingletonSDMBase_pinstanceS_ControlMap->PopInputContext(UserEvents::INPUT_CONTEXT_ID(3));
    UISaveLoadManager* saveLoadManager = BSTSingletonSDMBase_pinstanceS_UISaveLoadManager;
    if (saveLoadManager) {
        saveLoadManager->Shutdown();
    }
}
}   // namespace ns_StartMenuBase_dtor

// @f4 0x140bbc4b0  game/interface/menus/StartMenuBase.cpp:343
namespace ns_StartMenuBase_ProcessMessage {
namespace Scaleform {
namespace GFx {
// A value passed between the game and its Scaleform movies (0x20 bytes).  src: PC_PDB_2019 (layout)
class Value {
public:
    enum ValueType {
        VT_Undefined = 0,
        VT_UInt = 4,
        VT_String = 6,
        VT_DisplayObject = 10,
        VTC_ManagedBit = 0x40,
        VTC_TypeMask = 0x8f,
    };

    // The movie side of a managed value.  src: PC_PDB_2019 (class name)
    class ObjectInterface {
    public:
        // src: PC_PDB_2019 (bound names)
        void ObjectRelease(Value* value, void* data);
        bool Invoke(void* data, Value* result, const char* name, const Value* args, unsigned __int64 argCount,
            bool isDisplayObject);
    };

    Value(unsigned int value) : pObjectInterface(0), Type(VT_UInt) { mValue.UIValue = value; }
    Value(const char* value) : pObjectInterface(0), Type(VT_String) { mValue.pString = value; }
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
    bool Invoke(const char* name, Value* result, const Value* args, unsigned __int64 argCount)
    {
        return pObjectInterface->Invoke(mValue.pData, result, name, args, argCount, IsDisplayObject());
    }

    ObjectInterface* pObjectInterface;
    ValueType Type;
    union ValueUnion {
        unsigned int UIValue;
        const char* pString;
        void* pData;
    } mValue;
    unsigned __int64 DataAux;
};
}  // namespace GFx
}  // namespace Scaleform

// What a UI message asks of a menu.  src: PC_PDB_2019 (enum name); values src: modding community (CommonLibF4)
enum UI_MESSAGE_TYPE {
    kMessage_Show = 1,
    kMessage_ScaleformEvent = 5,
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

// The game's build number shown next to its version.  src: reasoned
extern unsigned int iUpdateESMVersion_uValue_str;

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
    // Slots 4 to 19, which this function does not use.  src: reasoned (placeholders)
    virtual void VirtualSlot04();
    virtual void VirtualSlot05();
    virtual void VirtualSlot06();
    virtual void VirtualSlot07();
    virtual void VirtualSlot08();
    virtual void VirtualSlot09();
    virtual void VirtualSlot10();
    virtual void VirtualSlot11();
    virtual void VirtualSlot12();
    virtual void VirtualSlot13();
    virtual void VirtualSlot14();
    virtual void VirtualSlot15();
    virtual void VirtualSlot16();
    virtual void VirtualSlot17();
    virtual void VirtualSlot18();
    virtual void VirtualSlot19();
    uint8_t pad08[0x18];
    Scaleform::GFx::Value menuObj;    // +20
};

// The base of the game's menus.  src: PC_PDB_2019 (class name)
class GameMenuBase : public IMenu {
};

// The base of the start and pause menus.  src: PC_PDB_2019 (class name and virtual order)
class StartMenuBase : public GameMenuBase {
public:
    virtual UI_MESSAGE_RESULTS ProcessMessage(UIMessage& arMessage);
    // src: PC_PDB_2019 (names of PauseMenu's slots 20 and 21)
    virtual void DoLoadGame(int index) = 0;
    virtual void InitMainList() = 0;
};

// Handles a message to the start or pause menu: opening it fills the main list and shows the game's version; a
// Scaleform event is taken as handled; other messages go to the base menu.
// src: PC_PDB_2019 0x140bbc4b0
UI_MESSAGE_RESULTS StartMenuBase::ProcessMessage(UIMessage& arMessage)
{
    UI_MESSAGE_RESULTS result = kMessageResult_Handled;
    switch (arMessage.eType) {
    case kMessage_Show: {
        InitMainList();
        Scaleform::GFx::Value paramList[2] = { "1.10.163.0", iUpdateESMVersion_uValue_str };
        menuObj.Invoke("SetVersionText", 0, paramList, 2);
        break;
    }
    case kMessage_ScaleformEvent:
        break;
    default:
        result = IMenu::ProcessMessage(arMessage);
        break;
    }
    return result;
}
}   // namespace ns_StartMenuBase_ProcessMessage

// @f4 0x140bbc5d0  game/interface/menus/StartMenuBase.cpp:371
#pragma push_macro("SF_INLINE")
namespace ns_StartMenuBase_Call {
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


// What a UI message asks of a menu.  src: PC_PDB_2019 (enum name); values src: modding community (CommonLibF4)
enum UI_MESSAGE_TYPE {
    kMessage_Show = 1,
};

// The queue of messages to menus.  src: PC_PDB_2019 (class name)
class UIMessageQueue {
public:
    // src: PC_PDB_2019 (bound name)
    void AddMessage(const BSFixedString& menu, UI_MESSAGE_TYPE type);
};
// The message queue singleton.  src: reasoned
extern UIMessageQueue* BSTSingletonSDMBase_pinstanceS_UIMessageQueue;

namespace InterfaceStrings {
    // src: PC_PDB_2019 (bound name)
    const BSFixedString& QCreationClubMenu();
}

// The game's helpers for menus.  src: PC_PDB_2019 (namespace name)
namespace UIUtils {
    // src: PC_PDB_2019 (bound name)
    void PlayMenuSound_PreESM(const char* sound, unsigned int attenuation);
}

// The menu sounds and the screenshot timers.  src: PC_PDB_2019 (bound names)
extern SettingT<INISettingCollection> sMenuOKSoundFile;
extern SettingT<INISettingCollection> sMenuCancelSoundFile;
extern SettingT<INISettingCollection> sMenuFocusSoundFile;
extern SettingT<INISettingCollection> uMenuPreESMAttenmB;
extern SettingT<INISettingCollection> uScreenshotSlowDelayTimer;
extern SettingT<INISettingCollection> uScreenshotFastDelayTimer;
// The Pip-Boy colour.  src: PC_PDB_2019 (bound names)
extern SettingT<INIPrefSettingCollection> fPipboyEffectColorR;
extern SettingT<INIPrefSettingCollection> fPipboyEffectColorG;
extern SettingT<INIPrefSettingCollection> fPipboyEffectColorB;

// A movie object drawn with the game's shader effects.  src: PC_PDB_2019 (class name)
class BSGFxShaderFXTarget {
public:
    virtual ~BSGFxShaderFXTarget();
    // src: PC_PDB_2019 (bound names)
    void SetBackgroundEnabled(bool enabled);
    void CreateAndSetFiltersToColor(unsigned int red, unsigned int green, unsigned int blue, float brightness);
};

// Lists and loads saved games.  src: PC_PDB_2019 (class name)
class UISaveLoadManager {
public:
    // src: PC_PDB_2019 (bound names)
    void FillCharacterList(Scaleform::GFx::Movie& movie, Scaleform::GFx::Value& list);
    void DeleteSave(int index);
    void SetCurrentCharacter(uint64_t id);
    uint64_t GetContinueCharacter() const;
};
// The save/load manager.  src: PC_PDB_2019 (UISaveLoadManager* pinstanceS)
extern UISaveLoadManager* BSTSingletonSDMBase_pinstanceS_UISaveLoadManager;

// Saves and loads games.  src: PC_PDB_2019 (class name); layout src: modding community (CommonLibF4: a hash map
// whose capacity and free count are at +7C and +80)
class BGSSaveLoadManager {
public:
    // src: PC_PDB_2019 (bound name)
    void FillPlayerIDNameMap();
    // The saved players' names by id.  src: modding community (CommonLibF4 BSTScatterTable layout)
    struct PlayerIDNameMap {
        unsigned int size() const { return capacity - free; }
        uint64_t pad00;
        uint32_t pad08;
        uint32_t capacity;
        uint32_t free;
    };

    uint8_t pad00[0x70];
    PlayerIDNameMap playerIDNameMap;   // +70
};
// The save/load manager singleton.  src: reasoned
extern BGSSaveLoadManager* pSaveLoadManager;

// The game's loaded data.  src: PC_PDB_2019 (class name)
class TESDataHandler {
public:
    // src: PC_PDB_2019 (bound name)
    bool CheckModsLoaded(bool everModded);
};
// The data handler.  src: PC_PDB_2019 (TESDataHandler* pinstanceS)
extern TESDataHandler* BSTSingletonSDMBase_pinstanceS_TESDataHandler;

// Sent when the menus' colour changes.  src: PC_PDB_2019 (struct name); layout src: reasoned (one byte, false)
struct ColorUpdateEvent {
    bool bFromSettings;
};

// A source of one event.  src: PC_PDB_2019 (class name)
template <class Event>
class BSTEventSource {
public:
    // src: PC_PDB_2019 (bound name)
    void Notify(const Event& event);
};

// The game's global event sources.  src: PC_PDB_2019 (class name); layout src: reasoned (the list of sources at +10)
class BSTGlobalEvent {
public:
    // One global event source.  src: PC_PDB_2019 (class name); layout src: reasoned (the source at +10)
    template <class Event>
    class EventSource {
    public:
        // src: PC_PDB_2019 (bound name)
        EventSource(void* sourceList);
        uint8_t pad00[0x10];
        BSTEventSource<Event> source;   // +10
    };

    uint8_t pad00[0x10];
    uint8_t eventSources[8];   // +10
};
// The global event singleton.  src: PC_PDB_2019 (BSTGlobalEvent* pinstanceS)
extern BSTGlobalEvent* BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer;
// The colour event's source, made on first use, and its storage.  src: PC_PDB_2019 (pinstanceS and cBuffer of
// BSTGlobalEvent::EventSource<ColorUpdateEvent>)
extern BSTGlobalEvent::EventSource<ColorUpdateEvent>* BSTSingletonSDMBase_pinstanceS_ColorUpdateEvent;
extern uint64_t BSTSingletonSDMOpStaticBuffer_cBuffer_ColorUpdateEvent[];

// The colour event's source.  src: reasoned (made in place on first use)
__forceinline BSTGlobalEvent::EventSource<ColorUpdateEvent>* GetColorUpdateEventSource()
{
    if (!BSTSingletonSDMBase_pinstanceS_ColorUpdateEvent) {
        BSTSingletonSDMBase_pinstanceS_ColorUpdateEvent = new (BSTSingletonSDMOpStaticBuffer_cBuffer_ColorUpdateEvent) BSTGlobalEvent::EventSource<ColorUpdateEvent>(BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer->eventSources);
    }
    return BSTSingletonSDMBase_pinstanceS_ColorUpdateEvent;
}

// The Scaleform callback side of a menu.  src: PC_PDB_2019 (class name and virtual order)
class SWFToCodeFunctionHandler {
public:
    virtual ~SWFToCodeFunctionHandler();
    virtual void Call(const Scaleform::GFx::FunctionHandler::Params& params);
    virtual void MapCodeObjectFunctions();
};

// A menu.  src: PC_PDB_2019 (class name); virtual order src: PC_PDB_2019 (the vtable's names) and modding community
// (CommonLibF4 IMenu)
class IMenu : public SWFToCodeFunctionHandler {
public:
    virtual void ProcessMessage();
    virtual void AdvanceMovie(float timeDelta, uint64_t time);
    virtual void PreDisplay();
    virtual void PostDisplay();
    virtual bool PassesRenderConditionText();
    virtual void SetIsTopButtonBar(bool isTopButtonBar);
    virtual void OnMenuStackChanged();
    virtual void OnMenuDisplayStateChanged();
    virtual void OnAddedToMenuStack();
    virtual void OnRemovedFromMenuStack();
    virtual bool CanAdvanceMovie(bool pauseMenuShowing);
    virtual bool CanHandleWhenDisabled();
    virtual bool OnButtonEventRelease();
    virtual bool CacheShaderFXQuadsForRenderer_Impl();
    virtual void TransferCachedShaderFXQuadsForRenderer();
    virtual void SetViewportRect();
    virtual void AppendShaderFXInfos();
};

// The menu the main menu and the pause menu share.  src: PC_PDB_2019 (class name and member names); virtual names
// src: PC_PDB_2019 (the vtables) and modding community (CommonLibF4: GetIsMenuReady)
class StartMenuBase : public IMenu {
public:
    virtual void Call(const Scaleform::GFx::FunctionHandler::Params& params);
    virtual void DoLoadGame(int index);
    virtual void InitMainList();
    virtual bool GetIsMenuReady();
protected:
    // src: PC_PDB_2019 (bound names)
    void ModManager_Call(const Scaleform::GFx::FunctionHandler::Params& params);
    void PrepSaveGameScreenshot(int index, Scaleform::GFx::Value& entry);
    void CheckForValidSavedGame(Scaleform::GFx::Value& entry, int index);
    void SendGameplayOptions(Scaleform::GFx::Value& options);
    void SendDisplayOptions(Scaleform::GFx::Value& options);
    void SendAudioOptions(Scaleform::GFx::Value& options);
    void SendInputMappings(Scaleform::GFx::Value& mappings);
    void ResetControlsToDefaults();
    void StartRemapMode(const char* eventName, Scaleform::GFx::Value& entry);
    void SaveSettings();
    void OnSettingsValueChange(unsigned int id, double value);
    bool GetHasSavedGames() const;

    uint8_t pad08[0x38];
    Scaleform::GFx::Movie* uiMovie;   // +40
    uint8_t pad48[0xa8];
    std::unique_ptr<BSGFxShaderFXTarget> pMainPanelBackground;   // +F0
    std::unique_ptr<BSGFxShaderFXTarget> pLoadPanelBackground;   // +F8
    uint8_t pad100[0x68];
    std::unique_ptr<BSGFxShaderFXTarget> pColorReference;   // +168
    uint8_t pad170[0x10];
    std::unique_ptr<BSGFxShaderFXTarget> pHelpPanelBackground;   // +180
    std::unique_ptr<BSGFxShaderFXTarget> pHelpListBackground;   // +188
    uint8_t pad190[0x70];
    Scaleform::GFx::Value SaveLoadPanelObj;   // +200
    bool GameDataReady;                       // +220
    bool bControlsChanged;                    // +221
};

// Handles a call from the start menus' movie: saved games and screenshots, menu sounds, the settings lists and
// their changes, the menu colour, the character list and the questions the movie asks; the mod manager's calls last.
// src: PC_PDB_2019 0x140bbc5d0
void StartMenuBase::Call(const Scaleform::GFx::FunctionHandler::Params& params)
{
    switch (static_cast<int>(reinterpret_cast<intptr_t>(params.pUserData))) {
    case 4: {
        SaveLoadPanelObj = params.pArgs[0];
        Scaleform::GFx::Value paramList[2] = {
            Scaleform::GFx::Value(uScreenshotSlowDelayTimer.uValue.u),
            Scaleform::GFx::Value(uScreenshotFastDelayTimer.uValue.u)
        };
        SaveLoadPanelObj.Invoke("ConfigureScreenshotDelayTimer", 0, paramList, 2);
        break;
    }
    case 12:
        if (params.ArgCount == 2 && params.pArgs[0].IsInt()) {
            PrepSaveGameScreenshot(params.pArgs[0].GetInt(), params.pArgs[1]);
        }
        break;
    case 13:
        if (params.ArgCount == 2 && params.pArgs[1].IsInt()) {
            CheckForValidSavedGame(params.pArgs[0], params.pArgs[1].GetInt());
        }
        break;
    case 16:
        UIUtils::PlayMenuSound_PreESM(sMenuOKSoundFile.uValue.str, uMenuPreESMAttenmB.uValue.u);
        break;
    case 17:
        UIUtils::PlayMenuSound_PreESM(sMenuCancelSoundFile.uValue.str, uMenuPreESMAttenmB.uValue.u);
        break;
    case 18:
        UIUtils::PlayMenuSound_PreESM(sMenuFocusSoundFile.uValue.str, uMenuPreESMAttenmB.uValue.u);
        break;
    case 19:
        if (params.ArgCount == 1 && params.pArgs[0].IsInt()) {
            BSTSingletonSDMBase_pinstanceS_UISaveLoadManager->DeleteSave(params.pArgs[0].GetInt());
        }
        break;
    case 20:
        if (params.ArgCount == 2 && params.pArgs[0].IsUInt() && params.pArgs[1].IsBool()) {
            bool enabled = params.pArgs[1].GetBool();
            switch (params.pArgs[0].GetUInt()) {
            case 0:
                pMainPanelBackground->SetBackgroundEnabled(enabled);
                break;
            case 1:
                pLoadPanelBackground->SetBackgroundEnabled(enabled);
                break;
            case 2:
                pHelpPanelBackground->SetBackgroundEnabled(enabled);
                break;
            case 3:
                pHelpListBackground->SetBackgroundEnabled(enabled);
                break;
            }
        }
        break;
    case 21:
        if (params.ArgCount == 1 && params.pArgs[0].IsArray()) {
            SendGameplayOptions(params.pArgs[0]);
        }
        break;
    case 22:
        if (params.ArgCount == 1 && params.pArgs[0].IsArray()) {
            SendDisplayOptions(params.pArgs[0]);
        }
        break;
    case 23:
        if (params.ArgCount == 1 && params.pArgs[0].IsArray()) {
            SendAudioOptions(params.pArgs[0]);
        }
        break;
    case 24:
        if (params.ArgCount == 1 && params.pArgs[0].IsArray()) {
            SendInputMappings(params.pArgs[0]);
        }
        break;
    case 25:
        ResetControlsToDefaults();
        break;
    case 26:
        if (params.ArgCount == 2 && params.pArgs[0].IsString() && params.pArgs[1].IsArray()) {
            StartRemapMode(params.pArgs[0].GetString(), params.pArgs[1]);
            bControlsChanged = true;
        }
        break;
    case 27:
        SaveSettings();
        break;
    case 28:
        if (params.ArgCount == 2 && params.pArgs[0].IsUInt() && params.pArgs[1].IsNumber()) {
            OnSettingsValueChange(params.pArgs[0].GetUInt(), params.pArgs[1].GetNumber());
        }
        break;
    case 29:
        ColorUpdateEvent event;
        event = ColorUpdateEvent();
        GetColorUpdateEventSource()->source.Notify(event);
        break;
    case 30:
        pColorReference->CreateAndSetFiltersToColor(
            static_cast<unsigned int>(fPipboyEffectColorR.uValue.f * 255.0f),
            static_cast<unsigned int>(fPipboyEffectColorG.uValue.f * 255.0f),
            static_cast<unsigned int>(fPipboyEffectColorB.uValue.f * 255.0f), 1.0f);
        break;
    case 7:
        if (params.ArgCount == 1 && params.pArgs[0].IsArray()) {
            BSTSingletonSDMBase_pinstanceS_UISaveLoadManager->FillCharacterList(*uiMovie, params.pArgs[0]);
        }
        break;
    case 34:
        if (params.ArgCount == 1) {
            uint64_t id = 0;
            if (params.pArgs[0].GetType() == Scaleform::GFx::Value::VT_Number) {
                double number = params.pArgs[0].GetNumber();
                id = *reinterpret_cast<uint64_t*>(&number);
            } else if (params.pArgs[0].GetType() == Scaleform::GFx::Value::VT_Int) {
                id = params.pArgs[0].GetInt();
            }
            BSTSingletonSDMBase_pinstanceS_UISaveLoadManager->SetCurrentCharacter(id);
        }
        break;
    case 35:
        params.pRetVal->SetBoolean(GetIsMenuReady());
        break;
    case 36:
        params.pRetVal->SetBoolean(GetHasSavedGames());
        break;
    case 37: {
        uint64_t id = BSTSingletonSDMBase_pinstanceS_UISaveLoadManager->GetContinueCharacter();
        params.pRetVal->SetNumber(*reinterpret_cast<double*>(&id));
        break;
    }
    case 38:
        pSaveLoadManager->FillPlayerIDNameMap();
        params.pRetVal->SetBoolean(pSaveLoadManager->playerIDNameMap.size() > 1);
        break;
    case 41:
        params.pRetVal->SetBoolean(BSTSingletonSDMBase_pinstanceS_TESDataHandler && BSTSingletonSDMBase_pinstanceS_TESDataHandler->CheckModsLoaded(false));
        break;
    case 32:
        params.pRetVal->SetBoolean(true);
        break;
    case 43: {
        UIMessageQueue* queue = BSTSingletonSDMBase_pinstanceS_UIMessageQueue;
        queue->AddMessage(InterfaceStrings::QCreationClubMenu(), kMessage_Show);
        break;
    }
    }
    ModManager_Call(params);
}
}   // namespace ns_StartMenuBase_Call
#pragma pop_macro("SF_INLINE")

// @f4 0x140bbcfd0  game/interface/menus/StartMenuBase.cpp:783
namespace ns_StartMenuBase_OnRightStickInput {
// src: PC_PDB_2019 0x140bbcfd0

// The engine's per-thread allocation tag, at offset 0x9c0 of the thread-local block.
// src: reasoned name
extern "C" __declspec(thread) int etMemContextS;

namespace Scaleform
{
namespace GFx
{

// One ActionScript value. Only the layout and the members this unit touches are declared.
// src: PC_PDB_2019 (Scaleform::GFx::Value)
class Value
{
public:
	// The interface a value hands member calls to.
	// src: PC_PDB_2019 (Scaleform::GFx::Value::ObjectInterface)
	class ObjectInterface
	{
	public:
		bool Invoke(void* pthis, Value* pRetVal, const char* pMethodName,
			const Value* pArgs, unsigned __int64 nArgs, bool bDisplayObject);
		void ObjectRelease(Value* pValue, void* pData);
	};

	enum ValueType
	{
		VT_Undefined     = 0,
		VT_Null          = 1,
		VT_Boolean       = 2,
		VT_Int           = 3,
		VT_UInt          = 4,
		VT_Number        = 5,
		VT_String        = 6,
		VT_StringW       = 7,
		VT_Object        = 8,
		VT_Array         = 9,
		VT_DisplayObject = 10
	};

	Value(double anNumber) : pInterface(0), Type(VT_Number), NValue(anNumber) {}

	~Value()
	{
		if ((unsigned char)(Type >> 6) & 1)
		{
			pInterface->ObjectRelease(this, pData);
			pInterface = 0;
		}
		Type = 0;
	}

	bool Invoke(const char* pMethodName, Value* pArgs, unsigned __int64 nArgs,
		Value* pRetVal = 0)
	{
		return pInterface->Invoke(pData, pRetVal, pMethodName, pArgs, nArgs,
			(Type & 0x8F) == (unsigned)VT_DisplayObject);
	}

	ObjectInterface* pInterface;   // +0x00
	unsigned int Type;             // +0x08
	unsigned int unk00C;           // +0x0c
	union
	{
		double NValue;             // +0x10
		void* pData;
		const char* pString;
	};
	void* pExtra;                  // +0x18
};

} // namespace GFx
} // namespace Scaleform

// Marks the thread's allocation tag for the lifetime of the object.
// src: reasoned name
class AllocTagScope
{
public:
	explicit AllocTagScope(int aTag) : m_oldTag(etMemContextS) { etMemContextS = aTag; }
	~AllocTagScope() { etMemContextS = m_oldTag; }

private:
	int m_oldTag;
};

// src: PC_PDB_2019 0x140bbcfd0
class StartMenuBase
{
public:
	char pad000[0x20];

	Scaleform::GFx::Value menuObj;   // +0x20

protected:
	void OnRightStickInput(float afXDelta, float afYDelta);
};

// src: PC_PDB_2019 0x140bbcfd0
void StartMenuBase::OnRightStickInput(float afXDelta, float afYDelta)
{
	AllocTagScope tag(0x42);

	Scaleform::GFx::Value params[2] = { afXDelta, afYDelta };
	menuObj.Invoke("OnRightStickInput", params, 2);
}
}   // namespace ns_StartMenuBase_OnRightStickInput

// @f4 0x142a8ac20  game/interface/menus/StartMenuBase.cpp:56
namespace ns_init_sMenuCancelSoundFile {
// src: PC_PDB_2019 0x142a8ac20: sMenuCancelSoundFile. One definition, two functions: its dynamic initializer 0x142a8ac20 and its atexit
// destructor 0x142bd0140.
SettingT<INISettingCollection> sMenuCancelSoundFile("sMenuCancelSoundFile:General", "Sound\\FX\\UI\\General\\UI_General_Cancel.wav");
}   // namespace ns_init_sMenuCancelSoundFile

// @f4 0x142a8ac80  game/interface/menus/StartMenuBase.cpp:57
namespace ns_init_sMenuFocusSoundFile {
// src: PC_PDB_2019 0x142a8ac80: sMenuFocusSoundFile. One definition, two functions: its dynamic initializer 0x142a8ac80 and its atexit
// destructor 0x142bd0180.
SettingT<INISettingCollection> sMenuFocusSoundFile("sMenuFocusSoundFile:General", "Sound\\FX\\UI\\General\\UI_General_Focus.wav");
}   // namespace ns_init_sMenuFocusSoundFile

// @f4 0x142a8ace0  game/interface/menus/StartMenuBase.cpp:55
namespace ns_init_sMenuOKSoundFile {
// src: PC_PDB_2019 0x142a8ace0: sMenuOKSoundFile. One definition, two functions: its dynamic initializer 0x142a8ace0 and its atexit
// destructor 0x142bd01c0.
SettingT<INISettingCollection> sMenuOKSoundFile("sMenuOKSoundFile:General", "Sound\\FX\\UI\\General\\UI_General_OK.wav");
}   // namespace ns_init_sMenuOKSoundFile

// @f4 0x142a8ad40  game/interface/menus/StartMenuBase.cpp:58
// src: PC_PDB_2019 0x142a8ad40: uMenuPreESMAttenmB. One definition, two functions: its dynamic initializer 0x142a8ad40 and its atexit
// destructor 0x142bd0200.
SettingT<INISettingCollection> uMenuPreESMAttenmB("uMenuPreESMAttenmB:General", 1000u);

// @f4 0x142a8ada0  game/interface/menus/StartMenuBase.cpp:60
namespace ns_init_uScreenshotFastDelayTimer {
// src: PC_PDB_2019 0x142a8ada0: uScreenshotFastDelayTimer. One definition, two functions: its dynamic initializer 0x142a8ada0 and its atexit
// destructor 0x142bd0240.
SettingT<INISettingCollection> uScreenshotFastDelayTimer("uScreenshotFastDelayTimer:General", 200u);
}   // namespace ns_init_uScreenshotFastDelayTimer

// @f4 0x142a8ae00  game/interface/menus/StartMenuBase.cpp:59
namespace ns_init_uScreenshotSlowDelayTimer {
// src: PC_PDB_2019 0x142a8ae00: uScreenshotSlowDelayTimer. One definition, two functions: its dynamic initializer 0x142a8ae00 and its atexit
// destructor 0x142bd0280.
SettingT<INISettingCollection> uScreenshotSlowDelayTimer("uScreenshotSlowDelayTimer:General", 5000u);
}   // namespace ns_init_uScreenshotSlowDelayTimer

// @f4 0x142bd0140
namespace ns_atexit_sMenuCancelSoundFile {
// src: PC_PDB_2019 0x142a8ac20: sMenuCancelSoundFile. One definition, two functions: its dynamic initializer 0x142a8ac20 and its atexit
// destructor 0x142bd0140.
SettingT<INISettingCollection> sMenuCancelSoundFile("sMenuCancelSoundFile:General", "Sound\\FX\\UI\\General\\UI_General_Cancel.wav");
}   // namespace ns_atexit_sMenuCancelSoundFile

// @f4 0x142bd0180
// src: PC_PDB_2019 0x142a8ac80: sMenuFocusSoundFile. One definition, two functions: its dynamic initializer 0x142a8ac80 and its atexit
// destructor 0x142bd0180.
SettingT<INISettingCollection> sMenuFocusSoundFile("sMenuFocusSoundFile:General", "Sound\\FX\\UI\\General\\UI_General_Focus.wav");

// @f4 0x142bd01c0
namespace ns_atexit_sMenuOKSoundFile {
// src: PC_PDB_2019 0x142a8ace0: sMenuOKSoundFile. One definition, two functions: its dynamic initializer 0x142a8ace0 and its atexit
// destructor 0x142bd01c0.
SettingT<INISettingCollection> sMenuOKSoundFile("sMenuOKSoundFile:General", "Sound\\FX\\UI\\General\\UI_General_OK.wav");
}   // namespace ns_atexit_sMenuOKSoundFile

// @f4 0x142bd0200
namespace ns_atexit_uMenuPreESMAttenmB {
// src: PC_PDB_2019 0x142a8ad40: uMenuPreESMAttenmB. One definition, two functions: its dynamic initializer 0x142a8ad40 and its atexit
// destructor 0x142bd0200.
SettingT<INISettingCollection> uMenuPreESMAttenmB("uMenuPreESMAttenmB:General", 1000u);
}   // namespace ns_atexit_uMenuPreESMAttenmB

// @f4 0x142bd0240
namespace ns_atexit_uScreenshotFastDelayTimer {
// src: PC_PDB_2019 0x142a8ada0: uScreenshotFastDelayTimer. One definition, two functions: its dynamic initializer 0x142a8ada0 and its atexit
// destructor 0x142bd0240.
SettingT<INISettingCollection> uScreenshotFastDelayTimer("uScreenshotFastDelayTimer:General", 200u);
}   // namespace ns_atexit_uScreenshotFastDelayTimer

// @f4 0x142bd0280
// src: PC_PDB_2019 0x142a8ae00: uScreenshotSlowDelayTimer. One definition, two functions: its dynamic initializer 0x142a8ae00 and its atexit
// destructor 0x142bd0280.
SettingT<INISettingCollection> uScreenshotSlowDelayTimer("uScreenshotSlowDelayTimer:General", 5000u);
