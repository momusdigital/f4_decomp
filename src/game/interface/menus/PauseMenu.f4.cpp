// Functions of game/interface/menus/PauseMenu in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <memory>
#include <new>
#include "BSSpinLock.h"
#include <intrin.h>
#include "MemoryManager.h"
#include "Setting.h"
#include "shared/BSInputEventUser.h"
#include "shared/IMenu.h"
#include "shared/NiRect.h"
#include "shared/SWFToCodeFunctionHandler.h"
#include "BSFixedString.h"
#include "shared/NiColor.h"
#include "BSTEventSink.h"
#include "shared/BGSSaveLoadManager.h"
#include "fields/PauseMenu.h"
#include "types/UIMessage.h"
#include "types/HUDModeType.h"
#include "types/ControlMap.h"
#include "types/BackgroundScreenModel.h"
#include "types/IUIMessageData.h"
#include "enums/DEFAULT_OBJECT.h"
#include "enums/WARNING_TYPES.h"

// @f4 0x140b7e6d0  game/interface/menus/PauseMenu.cpp:188
#pragma push_macro("SF_INLINE")
namespace ns_PauseMenu_ctor {
// Scaleform's own inline marker (Kernel/SF_Types.h: __forceinline under MSVC).  src: modding community (Scaleform SDK)
#define SF_INLINE __forceinline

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
    SF_INLINE void SetString(const char* v)
    {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
        Type = VT_String;
        mValue.pString = v;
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
    // src: PC_PDB_2019 (bound name)
    void SetMenuCanBeVisible(bool canBeVisible);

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


// The thread's current memory context (which pool new allocations are counted against).  src: reasoned
extern __declspec(thread) uint32_t etMemContextS;
// Sets the thread's memory context for its lifetime.  src: reasoned
class MemoryContextScope {
public:
    explicit MemoryContextScope(uint32_t context) : saved(etMemContextS) { etMemContextS = context; }
    ~MemoryContextScope() { etMemContextS = saved; }
    uint32_t saved;
};

// A mode of the HUD.  src: PC_PDB_2019 (class name)
namespace HUDMode {
    // src: PC_PDB_2019 (bound name)
    const HUDModeType& QPauseMode();
}
// SendHUDMessage::PopHudMode  // src: PC_PDB_2019 0x140ae1ff0 (the Buffout 4 PDB calls it PushHudMode)
void SendHUDMessage_PushHudMode(const HUDModeType& mode);

// The events the player's input sends.  src: PC_PDB_2019 (namespace name)
namespace UserEvents {
    // The input contexts.  src: PC_PDB_2019 (enum name); value src: reasoned
    enum INPUT_CONTEXT_ID {
        kContext_PauseMenu = 21,
    };
}
// The control map.  src: PC_PDB_2019 (ControlMap* pinstanceS)
extern ControlMap* BSTSingletonSDMBase_pinstanceS_ControlMap;

// The menu helpers.  src: PC_PDB_2019 (namespace name)
namespace UIUtils {
    // src: PC_PDB_2019 (bound name)
    void PlayMenuSound(const char* soundName);
}

// The background screen model singleton.  src: PC_PDB_2019 (BackgroundScreenModel* pinstanceS)
extern BackgroundScreenModel* BSTSingletonSDMBase_pinstanceS_BackgroundScreenModel;

// The saves and characters the menus show.  src: PC_PDB_2019 (class name); layout src: reasoned (a flag at +5A)
class UISaveLoadManager {
public:
    uint8_t pad00[0x5a];
    bool listLoaded;   // +5A
};
// The save and load manager singleton.  src: PC_PDB_2019 (UISaveLoadManager* pinstanceS)
extern UISaveLoadManager* BSTSingletonSDMBase_pinstanceS_UISaveLoadManager;

// The 3D models of a menu's items.  src: PC_PDB_2019 (class name)
class Inventory3DManager {
public:
    // src: PC_PDB_2019 (bound name)
    static void SetAllRenderingDisabled(bool disabled);
};

// The VATS screen effect.  src: PC_PDB_2019 (class name)
class VatsEffectControl {
public:
    // src: PC_PDB_2019 (bound name)
    static void Disable(bool immediate);
};
// Whether the VATS screen effect is on, and whether it masks by depth.  src: reasoned
extern bool VatsEffectControl_bEffectEnabled;
extern bool VatsEffectControl_bDepthTestMask;

// The shader the mod menus use.  src: reasoned
class ImageSpaceEffect {
public:
    virtual void VirtualSlot00();
    virtual void VirtualSlot01();
    virtual void VirtualSlot02();
    virtual void VirtualSlot03();
    virtual void VirtualSlot04();
    virtual void VirtualSlot05();
    virtual void VirtualSlot06();
    virtual void VirtualSlot07();
    // Whether the shader is on.  src: reasoned
    virtual bool IsEnabled();
    bool bIsActive;   // +08
};
// The game's render state and counts of opened menus.  src: reasoned
struct MenuCounters {
    uint8_t pad000[0x18];
    struct Shaders {
        uint8_t pad000[0x220];
        ImageSpaceEffect* modMenuShader;   // +220
    }* shaders;                         // +18
    uint8_t pad020[0x190];
    unsigned int uiMenusOpened;         // +1B0
};
extern MenuCounters* ImageSpaceManager_pInstance;

// The controller rumble.  src: PC_PDB_2019 (namespace name)
namespace Rumble {
    // Pauses the rumble while it lives.  src: PC_PDB_2019 (class name)
    class AutoRumblePause {
    public:
        // src: PC_PDB_2019 (bound name)
        AutoRumblePause();
        uint8_t pad00;
    };
}

// The base of the start and pause menus.  src: PC_PDB_2019 (class name)
class StartMenuBase : public GameMenuBase {
public:
    // src: PC_PDB_2019 (bound name)
    StartMenuBase();

protected:
    // src: PC_PDB_2019 (bound name)
    void InitializeMovie();

public:
    uint8_t padE0[0xa0];
    std::unique_ptr<BSGFxShaderFXTarget> pHelpPanelBackground;   // +180  src: PC_PDB_2019 (field name)
    uint8_t pad188[0xa0];
};

// The pause menu.  src: PC_PDB_2019 (class name and field names)
class PauseMenu : public StartMenuBase {
public:
    // src: PC_PDB_2019 (bound name)
    PauseMenu(const UIMessage& arMessage);
    virtual ~PauseMenu();

    std::unique_ptr<BSGFxShaderFXTarget> pHelpTopicList;       // +228
    std::unique_ptr<BSGFxShaderFXTarget> pHelpPanelBrackets;   // +230
    std::unique_ptr<BSGFxShaderFXTarget> pHelpListBrackets;    // +238
    std::unique_ptr<BSGFxShaderFXTarget> pHelpText;            // +240
    std::unique_ptr<BSGFxShaderFXTarget> pHelpTitleText;       // +248
    std::unique_ptr<BSGFxShaderFXTarget> pHelpScrollUp;        // +250
    std::unique_ptr<BSGFxShaderFXTarget> pHelpScrollDown;      // +258
    Rumble::AutoRumblePause RumbleLock;                        // +260
    bool HideScreen3D;                                         // +261
    bool ModMenuShaderWasEnabled;                              // +262
    bool VATSWasEnabled;                                       // +263
    bool VATSDepthTestMask;                                    // +264
    bool QuitToMainMenuQueued;                                 // +265
    bool QuitToDesktopQueued;                                  // +266
    bool NoProfileSelected;                                    // +267
};

// Builds the pause menu: its movie, input context, HUD mode and sound; tells the movie it is the pause menu and may
// quit to the desktop; shows the 3D background, hides the item models, switches off the VATS effect and the mod
// menu shader (keeping their states), counts the opening, and makes the help panel's parts, shaded for the HUD.
// src: PC_PDB_2019 0x140b7e6d0
PauseMenu::PauseMenu(const UIMessage&)
    : HideScreen3D(true), VATSWasEnabled(false), VATSDepthTestMask(false), QuitToMainMenuQueued(false),
      QuitToDesktopQueued(false), NoProfileSelected(false)
{
    MemoryContextScope context(66);
    uiMenuFlags |= 0x400418;
    InitializeMovie();
    ucDepthPriority = 11;
    BSTSingletonSDMBase_pinstanceS_ControlMap->PushInputContext(UserEvents::kContext_PauseMenu);
    SendHUDMessage_PushHudMode(HUDMode::QPauseMode());
    MenuObj.SetMember("pauseMode", Scaleform::GFx::Value(true));
    UIUtils::PlayMenuSound("UIMenuPauseEnter");
    MenuObj.SetMember("allowQuitToDesktop", Scaleform::GFx::Value(true));
    MenuObj.Invoke("SetToMenu", 0, 0, 0);
    BSTSingletonSDMBase_pinstanceS_BackgroundScreenModel->Show(true, false);
    BSTSingletonSDMBase_pinstanceS_UISaveLoadManager->listLoaded = false;
    Inventory3DManager::SetAllRenderingDisabled(true);
    if (VatsEffectControl_bEffectEnabled) {
        VatsEffectControl::Disable(false);
        VATSWasEnabled = true;
        VATSDepthTestMask = VatsEffectControl_bDepthTestMask;
    }
    ImageSpaceEffect* shader = ImageSpaceManager_pInstance->shaders->modMenuShader;
    ModMenuShaderWasEnabled = shader->IsEnabled();
    shader->bIsActive = false;
    ++ImageSpaceManager_pInstance->uiMenusOpened;
    BSGFxObject::make_unique_ptr(pHelpTopicList, MenuObj, "HelpPanel_mc.HelpList_mc");
    shaderFXObjects.push_back(pHelpTopicList.get());
    BSGFxObject::make_unique_ptr(pHelpPanelBrackets, MenuObj, "BackgroundAndBracketsHelpTopic_mc.HelpPanelBrackets_mc");
    shaderFXObjects.push_back(pHelpPanelBrackets.get());
    BSGFxObject::make_unique_ptr(pHelpListBrackets, MenuObj, "HelpPanel_mc.HelpListBrackets_mc");
    shaderFXObjects.push_back(pHelpListBrackets.get());
    BSGFxObject::make_unique_ptr(pHelpText, MenuObj, "BackgroundAndBracketsHelpTopic_mc.HelpText");
    shaderFXObjects.push_back(pHelpText.get());
    BSGFxObject::make_unique_ptr(pHelpTitleText, MenuObj, "BackgroundAndBracketsHelpTopic_mc.HelpTitleText");
    shaderFXObjects.push_back(pHelpTitleText.get());
    BSGFxObject::make_unique_ptr(pHelpScrollUp, MenuObj, "BackgroundAndBracketsHelpTopic_mc.ScrollUp");
    shaderFXObjects.push_back(pHelpScrollUp.get());
    BSGFxObject::make_unique_ptr(pHelpScrollDown, MenuObj, "BackgroundAndBracketsHelpTopic_mc.ScrollDown");
    shaderFXObjects.push_back(pHelpScrollDown.get());
    float alpha = real_3f800000;
    pHelpTopicList->CreateAndSetFiltersToHUD(kHUDColor3, alpha);
    pHelpPanelBrackets->CreateAndSetFiltersToHUD(kHUDColor3, alpha);
    pHelpPanelBackground->CreateAndSetFiltersToHUD(kHUDColor3, alpha);
    pHelpListBrackets->CreateAndSetFiltersToHUD(kHUDColor3, alpha);
    pHelpText->CreateAndSetFiltersToHUD(kHUDColor3, alpha);
    pHelpTitleText->CreateAndSetFiltersToHUD(kHUDColor3, alpha);
    pHelpScrollUp->CreateAndSetFiltersToHUD(kHUDColor3, alpha);
    pHelpScrollDown->CreateAndSetFiltersToHUD(kHUDColor3, alpha);
}
}   // namespace ns_PauseMenu_ctor
#pragma pop_macro("SF_INLINE")

// @f4 0x140b7ee10  game/interface/menus/PauseMenu.cpp:359
namespace ns_PauseMenu_ProcessMessage {
namespace Scaleform {
namespace GFx {
class ObjectInterface;
class Value;
bool Scaleform_GFx_Value_ObjectInterface_GetMember(ObjectInterface *self, void *data, const char *name,
                   Value *value, bool isDisplayObject);
bool Scaleform_GFx_Value_ObjectInterface_Invoke(ObjectInterface *self, void *data, Value *result,
                   const char *name, const Value *args, size_t argCount,
                   bool isDisplayObject);
void Scaleform_GFx_Value_ObjectInterface_ObjectRelease(ObjectInterface *self, Value *value, void *data);

class Value {
public:
  enum ValueType {
    VT_Undefined = 0,
    VT_Boolean = 2,
    VT_String = 6,
    VT_DisplayObject = 10,
    VTC_ManagedBit = 0x40,
    VTC_ConvertBit = 0x80,
    VTC_TypeMask = VTC_ConvertBit | 0x0f
  };
  union ValueUnion {
    bool BValue;
    const char *pString;
    void *pData;
  };

  Value() : pObjectInterface(0), Type(VT_Undefined) {}
  ~Value() {
    if (IsManagedValue())
      ReleaseManagedValue();
    Type = VT_Undefined;
  }
  bool IsManagedValue() const {
    return ((static_cast<uint32_t>(Type) >> 6) & 1) != 0;
  }
  bool IsDisplayObject() const {
    return (Type & VTC_TypeMask) == VT_DisplayObject;
  }
  bool IsBool() const { return (Type & VTC_TypeMask) == VT_Boolean; }
  bool GetBool() const { return mValue.BValue; }
  void ReleaseManagedValue() {
    Scaleform_GFx_Value_ObjectInterface_ObjectRelease(pObjectInterface, this, mValue.pData);
    pObjectInterface = 0;
  }
  __forceinline void SetString(const char *s) {
    if (IsManagedValue())
      ReleaseManagedValue();
    Type = VT_String;
    mValue.pString = s;
  }
  __forceinline void SetBoolean(bool b) {
    if (IsManagedValue())
      ReleaseManagedValue();
    Type = VT_Boolean;
    mValue.BValue = b;
  }
  bool GetMember(const char *name, Value *value) const {
    return Scaleform_GFx_Value_ObjectInterface_GetMember(pObjectInterface, mValue.pData, name, value,
                         IsDisplayObject());
  }
  bool Invoke(const char *name, Value *result, const Value *args,
              size_t argCount) {
    return Scaleform_GFx_Value_ObjectInterface_Invoke(pObjectInterface, mValue.pData, result, name, args,
                         argCount, IsDisplayObject());
  }

  ObjectInterface *pObjectInterface;
  ValueType Type;
  ValueUnion mValue;
  uint64_t DataAux;
};
} // namespace GFx
} // namespace Scaleform
using Scaleform::GFx::Value;

extern const char *BSFixedString_QString(const void *self);
extern unsigned BSFixedString_QLength(const void *self);

struct BSFixedString {
public:
  bool operator==(const BSFixedString &rhs) const { return data == rhs.data; }
  const char *QString() const { return BSFixedString_QString(this); }
  unsigned QLength() const { return BSFixedString_QLength(this); }
  const char *data;
};

enum UI_MESSAGE_RESULTS { kHandled = 0, kIgnore = 1, kPassOn = 2 };
enum UI_MESSAGE_TYPE {
  kUpdate = 0,
  kShow = 1,
  kHide = 3,
  kScaleformEvent = 5,
  kMessage = 6
};

struct UIMessageData {
  char pad00[0x20];
  BSFixedString str;
  bool flag;
};

class UIMessage {
public:
  virtual ~UIMessage();
  virtual void Unk_01();
  virtual UIMessageData *GetData();
  uint64_t pad08;
  UI_MESSAGE_TYPE type;
};

class UIMessageQueue {
public:
  void AddMessage(const struct BSFixedString &arMenu, int aeType);
};
class MessageMenuManager;
class BSSystemUtility;
class BackgroundScreenModel;
class PlayerCharacter;
class IMessageBoxCallback;

extern const BSFixedString &UserEvents_QCancel();
extern const BSFixedString &InterfaceStrings_QPauseMenu();

extern const BSFixedString &InterfaceStrings_QMainMenu();
extern void UIMessageQueue_AddMessage(UIMessageQueue *self, const BSFixedString &arMenu,
                          int aeType);
inline void UIMessageQueue::AddMessage(const BSFixedString &arMenu,
                                       int aeType) {
  UIMessageQueue_AddMessage(this, arMenu, aeType);
}
extern bool BGSSaveLoadManager_IsSavingAllowed(BGSSaveLoadManager *self);
extern void *operator_new(size_t aSize);
extern void MessageMenuManager_CreateYesNoMessage(MessageMenuManager *self, const char *apHeaderText,
                          const char *apBodyText,
                          IMessageBoxCallback *apCallback, int aWarningContext,
                          bool abReverse, bool aEnsureUnique);
extern void MessageMenuManager_CreateOKMessage(MessageMenuManager *self, const char *apHeaderText,
                          const char *apBodyText,
                          IMessageBoxCallback *apCallback, int aWarningContext,
                          bool aEnsureUnique);
extern BSSystemUtility &BSSystemUtility_QInstance();
extern void BGSSaveLoadManager_QueueBuildSaveGameList(BGSSaveLoadManager *self, void *apTaskFinishedCB);
extern void Workshop_ForceCloseWorkshop();
extern void PauseMenu_QuitToMainMenu(void *self);
extern const BSFixedString &QQuitToDesktop();
extern void BGSSaveLoadManager_QueueSaveLoadTask(BGSSaveLoadManager *self, int aeQueuedTask);
extern bool StartMenuBase_ShouldUpdateModManager(void *self);
extern void StartMenuBase_AttemptCloseModManager(void *self);
extern void BookMenu_SetBookVisibility(bool aVisible);
extern void BackgroundScreenModel_Hide(BackgroundScreenModel *self);
extern void PlayerCharacter_TogglePlayingTimeFreezing(PlayerCharacter *self, bool freeze);
extern void UIUtils_KillScreenEffects();
extern void TutorialMenu_OpenTutorialMenu(int formal);
extern void PauseMenu_CheckIfSaveLoadPossible(void *self);
extern const BSFixedString &InterfaceStrings_QShowJournal();
extern const BSFixedString &InterfaceStrings_QJournalSetttingsSaved();
extern const BSFixedString &InterfaceStrings_QRefreshMenu();
extern const BSFixedString &InterfaceStrings_QPauseMenuBackOutFromLoadGame();
extern void PauseMenu_OnBackOutFromLoadGame(void *self, bool aToMainState);

extern UIMessageQueue *BSTSingletonSDMBase_pinstanceS_UIMessageQueue;
extern MessageMenuManager *BSTSingletonSDMBase_pinstanceS_MessageMenuManager;
extern BGSSaveLoadManager *pSaveLoadManager;
extern BackgroundScreenModel *BSTSingletonSDMBase_pinstanceS_BackgroundScreenModel;
extern PlayerCharacter *pPlayer_2;
extern BSFixedString TogglePauseFS;
extern bool bSaveGameOnQuitToMainMenu_uValue_str;
extern bool bQuitConfirmed;
extern int BSGraphics_gState_TaaDisableCounter;
extern const char str_empty[];
extern const void *NoExitSaveQuitConfirmCallBack_vftable[];
extern const void *NoExitSaveQuitToDesktopConfirmCallBack_vftable[];
extern const void *nsPauseMenu_UserDisengagedCallback_vftable[];
extern __declspec(thread) unsigned etMemContextS;

struct MemoryContext {
  unsigned previous;
  MemoryContext(unsigned category) : previous(etMemContextS) {
    etMemContextS = category;
  }
  ~MemoryContext() { etMemContextS = previous; }
};

struct PauseCallback {
  const void *const *vtable;
  int field;
};

inline PauseCallback *MakeCallback(void *storage, const void *const *table) {
  PauseCallback *callback = static_cast<PauseCallback *>(storage);
  callback->field = 0;
  callback->vtable = table;
  return callback;
}

class IMenu {
public:
  virtual UI_MESSAGE_RESULTS ProcessMessage(UIMessage &arMessage);
  char pad08[0x18];
  Value menuObj;
  char pad40[0x228 - 0x40];
};

class StartMenuBase : public IMenu {
public:
  virtual UI_MESSAGE_RESULTS ProcessMessage(UIMessage &arMessage);
};

class PauseMenu : public StartMenuBase {
public:
  virtual UI_MESSAGE_RESULTS ProcessMessage(UIMessage &arMessage);
  char pad228[0x261 - 0x228];
  bool HideScreen3D;
  char pad262[3];
  bool QuitToMainMenuQueued;
  bool QuitToDesktopQueued;
  bool NoProfileSelected;
};

// src: PC_PDB_2019 0x140b7ee10
UI_MESSAGE_RESULTS PauseMenu::ProcessMessage(UIMessage &arMessage) {
  MemoryContext context(0x42);
  UI_MESSAGE_RESULTS returnVal = StartMenuBase::ProcessMessage(arMessage);
  switch (arMessage.type) {
  case kUpdate: {
    if (arMessage.GetData()) {
      UIMessageData *data = arMessage.GetData();
      if (data->str == InterfaceStrings_QShowJournal()) {
        menuObj.Invoke("ShowMenu", 0, 0, 0);
      } else if (data->str == InterfaceStrings_QJournalSetttingsSaved()) {
        menuObj.Invoke("onSettingsSaved", 0, 0, 0);
      } else if (data->str == InterfaceStrings_QRefreshMenu()) {
        PauseMenu_CheckIfSaveLoadPossible(this);
      } else if (data->str == InterfaceStrings_QPauseMenuBackOutFromLoadGame()) {
        PauseMenu_OnBackOutFromLoadGame(this, arMessage.GetData()->flag);
      } else {
        returnVal = kPassOn;
      }
    }
    break;
  }
  case kShow:
    if (pPlayer_2)
      PlayerCharacter_TogglePlayingTimeFreezing(pPlayer_2, true);
    UIUtils_KillScreenEffects();
    TutorialMenu_OpenTutorialMenu(DO_HELP_JOURNAL);
    PauseMenu_CheckIfSaveLoadPossible(this);
    BookMenu_SetBookVisibility(false);
    ++BSGraphics_gState_TaaDisableCounter;
    break;
  case kHide:
    BookMenu_SetBookVisibility(true);
    if (HideScreen3D && BSTSingletonSDMBase_pinstanceS_BackgroundScreenModel)
      BackgroundScreenModel_Hide(BSTSingletonSDMBase_pinstanceS_BackgroundScreenModel);
    if (pPlayer_2)
      PlayerCharacter_TogglePlayingTimeFreezing(pPlayer_2, false);
    break;
  case kScaleformEvent: {
    Value value;
    menuObj.GetMember("shouldIgnoreInput", &value);
    bool ignoreInput = value.IsBool() && value.GetBool();
    if (ignoreInput)
      returnVal = kHandled;
    else
      returnVal = IMenu::ProcessMessage(arMessage);
    break;
  }
  case kMessage: {
    UIMessageData *data = arMessage.GetData();
    if (data) {
      if (data->str == TogglePauseFS) {
        Value params[2];
        Value result;
        params[0].SetString(UserEvents_QCancel().QString());
        params[1].SetBoolean(false);
        menuObj.Invoke("ProcessUserEvent", &result, params, 2);
        if (result.IsBool() && !result.GetBool()) {
          UIMessageQueue *queue = BSTSingletonSDMBase_pinstanceS_UIMessageQueue;
          queue->AddMessage(InterfaceStrings_QPauseMenu(), 3);
        }
      } else if (data->str == InterfaceStrings_QMainMenu()) {
        if (!QuitToMainMenuQueued && bSaveGameOnQuitToMainMenu_uValue_str && pSaveLoadManager &&
            !BGSSaveLoadManager_IsSavingAllowed(pSaveLoadManager) && !bQuitConfirmed) {
          if (!NoProfileSelected) {
            void *storage = operator_new(16);
 PauseCallback *cb = storage ? MakeCallback(storage, NoExitSaveQuitConfirmCallBack_vftable) : 0;
            MessageMenuManager_CreateYesNoMessage(BSTSingletonSDMBase_pinstanceS_MessageMenuManager, str_empty, "$sNoExitSaveQuitConfirm",
                          (IMessageBoxCallback *)cb, WARN_MENUS, false, false);
          } else {
            void *storage = operator_new(16);
 PauseCallback *cb = storage ? MakeCallback(storage, NoExitSaveQuitConfirmCallBack_vftable) : 0;
            MessageMenuManager_CreateOKMessage(BSTSingletonSDMBase_pinstanceS_MessageMenuManager, str_empty, "$sNoExitSaveQuit",
                          (IMessageBoxCallback *)cb, WARN_MENUS, false);
          }
          menuObj.Invoke("ReturnToMainState", 0, 0, 0);
        } else if (!QuitToMainMenuQueued) {
          if (*((char *)&BSSystemUtility_QInstance() + 0xe4))
            BGSSaveLoadManager_QueueBuildSaveGameList(pSaveLoadManager, 0);
          QuitToMainMenuQueued = true;
          if (bSaveGameOnQuitToMainMenu_uValue_str && pSaveLoadManager && BGSSaveLoadManager_IsSavingAllowed(pSaveLoadManager))
            menuObj.Invoke("SetSavingText", 0, 0, 0);
        } else {
          QuitToMainMenuQueued = false;
          Workshop_ForceCloseWorkshop();
          PauseMenu_QuitToMainMenu(this);
        }
        bQuitConfirmed = false;
      } else if (data->str == QQuitToDesktop()) {
        if (!QuitToDesktopQueued && bSaveGameOnQuitToMainMenu_uValue_str && pSaveLoadManager &&
            !BGSSaveLoadManager_IsSavingAllowed(pSaveLoadManager) && !bQuitConfirmed) {
          void *storage = operator_new(16);
 PauseCallback *cb = storage ? MakeCallback(storage, NoExitSaveQuitToDesktopConfirmCallBack_vftable) : 0;
          MessageMenuManager_CreateYesNoMessage(BSTSingletonSDMBase_pinstanceS_MessageMenuManager, str_empty,
                        "$sNoExitSaveQuitToDesktopConfirm",
                        (IMessageBoxCallback *)cb, WARN_MENUS, false, false);
          menuObj.Invoke("ReturnToMainState", 0, 0, 0);
        } else if (!QuitToDesktopQueued) {
          QuitToDesktopQueued = true;
          if (bSaveGameOnQuitToMainMenu_uValue_str && pSaveLoadManager && BGSSaveLoadManager_IsSavingAllowed(pSaveLoadManager))
            menuObj.Invoke("SetSavingText", 0, 0, 0);
        } else {
          QuitToDesktopQueued = false;
          BGSSaveLoadManager_QueueSaveLoadTask(pSaveLoadManager, BGSSaveLoadManager::QUEUED_SAVE_AND_QUIT_TO_DESKTOP);
        }
      } else if (data->str.QLength() == 0 && !data->flag) {
        if (StartMenuBase_ShouldUpdateModManager(this))
          StartMenuBase_AttemptCloseModManager(this);
        NoProfileSelected = true;
        void *storage = operator_new(16);
 PauseCallback *cb = storage ? MakeCallback(storage, nsPauseMenu_UserDisengagedCallback_vftable) : 0;
        MessageMenuManager_CreateOKMessage(BSTSingletonSDMBase_pinstanceS_MessageMenuManager, str_empty, "$NoProfileSelected",
                      (IMessageBoxCallback *)cb, WARN_SAVELOAD, false);
      }
    }
    break;
  }
  default:
    returnVal = IMenu::ProcessMessage(arMessage);
    break;
  }
  return returnVal;
}
}   // namespace ns_PauseMenu_ProcessMessage

// @f4 0x140b7f980  game/interface/menus/PauseMenu.cpp:786
namespace ns_PauseMenu_TogglePauseMenu {
class BSFixedString {
public:
    BSFixedString& operator=(const BSFixedString& other);

private:
    const char* entry;
};

enum UI_MESSAGE_TYPE { kShow = 1, kHide = 3, kUserEvent = 6 };
enum MEM_CONTEXT { kUIContext = 0x42 };
extern __declspec(thread) MEM_CONTEXT etMemContextS;

class AutoMemContext {
public:
    explicit AutoMemContext(MEM_CONTEXT context) : previous(etMemContextS)
    {
        etMemContextS = context;
    }
    ~AutoMemContext() { etMemContextS = previous; }

private:
    MEM_CONTEXT previous;
};

class UIMessage {
public:
    virtual ~UIMessage();

private:
    BSFixedString menu;
    UI_MESSAGE_TYPE type;
};


class BSUIMessageData : public IUIMessageData {
public:
    virtual ~BSUIMessageData();

    void* data;
    BSFixedString text;
    unsigned int value;
};

class UIMessageDataFactory {
public:
    template <class T>
    static std::unique_ptr<T> CreateT();
};

class UIMessageQueue {
public:
    void AddMessage(const BSFixedString& menu, UI_MESSAGE_TYPE type);

    template <class T>
    void AddMessage(const BSFixedString& menu, UI_MESSAGE_TYPE type, std::unique_ptr<T>& message);
};

class UI {
public:
    bool GetMenuOpen(const BSFixedString& menu);
    bool IsPauseMenuDisabled() const { return pauseMenuDisableCount > 0; }

private:
    char beforePauseMenuDisableCount[0x1e8];
    unsigned int pauseMenuDisableCount;
};

class PlayerCharacter {
public:
    bool QIsBusyActivatingTeleportDoor() const;
};

class StartMenuBase {
protected:
    static bool QIsInRemapMode();
};

class PauseMenu : public StartMenuBase {
public:
    static void TogglePauseMenu();
};

namespace InterfaceStrings {
const BSFixedString& QPauseMenu();
const BSFixedString& QFavoritesMenu();
}

extern "C" UI* BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;
extern "C" UIMessageQueue* BSTSingletonSDMBase_pinstanceS_UIMessageQueue;
extern "C" PlayerCharacter* pPlayer_2;
extern "C" const BSFixedString TogglePauseFS;

// src: PC_PDB_2019 0x140b7f980
void PauseMenu::TogglePauseMenu()
{
    AutoMemContext context(kUIContext);
    if (QIsInRemapMode() || BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer->IsPauseMenuDisabled() ||
        pPlayer_2->QIsBusyActivatingTeleportDoor())
        return;
    UI* ui = BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;
    const BSFixedString& pauseMenu = InterfaceStrings::QPauseMenu();
    if (ui->GetMenuOpen(pauseMenu)) {
        std::unique_ptr<BSUIMessageData> pdata = UIMessageDataFactory::CreateT<BSUIMessageData>();
        pdata->text = TogglePauseFS;
        UIMessageQueue* queue = BSTSingletonSDMBase_pinstanceS_UIMessageQueue;
        const BSFixedString& menu = InterfaceStrings::QPauseMenu();
        queue->AddMessage(menu, kUserEvent, pdata);
    } else {
        UIMessageQueue* queue = BSTSingletonSDMBase_pinstanceS_UIMessageQueue;
        const BSFixedString& favorites = InterfaceStrings::QFavoritesMenu();
        queue->AddMessage(favorites, kHide);
        queue = BSTSingletonSDMBase_pinstanceS_UIMessageQueue;
        const BSFixedString& menu = InterfaceStrings::QPauseMenu();
        queue->AddMessage(menu, kShow);
    }
}
}   // namespace ns_PauseMenu_TogglePauseMenu

// @f4 0x140b7fac0  game/interface/menus/PauseMenu.cpp:322
#pragma push_macro("SF_INLINE")
namespace ns_PauseMenu_InitMainList {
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
        VT_String = 6,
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
    Value(const char* v) : pObjectInterface(0), Type(VT_String) { mValue.pString = v; }
    Value(const Value& src) : pObjectInterface(0), Type(src.Type), mValue(src.mValue), DataAux(src.DataAux)
    {
        if (src.IsManagedValue()) {
            AcquireManagedValue(src);
        }
    }
    Value& operator=(const Value& src)
    {
        if (this != &src) {
            if (IsManagedValue()) {
                ReleaseManagedValue();
            }
            Type = src.Type;
            mValue = src.mValue;
            DataAux = src.DataAux;
            if (src.IsManagedValue()) {
                AcquireManagedValue(src);
            }
        }
        return *this;
    }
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
    bool IsString() const { return GetType() == VT_String; }
    bool IsDisplayObject() const { return GetType() == VT_DisplayObject; }
    bool IsManagedValue() const { return (Type & VTC_ManagedBit) != 0; }

    bool GetBool() const { return mValue.BValue; }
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
    void SetBoolean(bool v)
    {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
        Type = VT_Boolean;
        mValue.BValue = v;
    }
    bool IsUndefined() const { return GetType() == VT_Undefined; }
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

}  // namespace GFx
}  // namespace Scaleform

// The thread's current memory context (which pool new allocations are counted against).  src: reasoned
extern __declspec(thread) uint32_t etMemContextS;

// Sets the thread's memory context for its lifetime.  src: reasoned
struct MemoryContextScope {
    explicit MemoryContextScope(uint32_t context) : saved(etMemContextS) { etMemContextS = context; }
    ~MemoryContextScope() { etMemContextS = saved; }
    uint32_t saved;
};

// Saves and loads games.  src: PC_PDB_2019 (class name)
class BGSSaveLoadManager {
public:
    // src: PC_PDB_2019 (bound names)
    bool IsSavingAllowed() const;
    bool IsLoadingAllowed() const;
};
// The save/load manager singleton.  src: reasoned
extern BGSSaveLoadManager* pSaveLoadManager;

// A game difficulty.  src: PC_PDB_2019 (enum name)
enum DifficultyLevel {
    kDifficultySurvival = 6,   // src: reasoned (the pause menu turns saving off for it)
};

// The player.  src: PC_PDB_2019 (class name)
class PlayerCharacter {
public:
    // src: PC_PDB_2019 (bound name)
    DifficultyLevel GetDifficultyLevel() const;
};
// The player singleton.  src: reasoned
extern PlayerCharacter* pPlayer_2;

// The pause menu.  src: PC_PDB_2019 (class name); layout src: modding community (CommonLibF4: IMenu::menuObj at +20)
class PauseMenu {
public:
    void InitMainList();

    uint8_t pad00[0x20];
    Scaleform::GFx::Value menuObj;   // +20
};

// Fills the pause menu's main list: which entries are enabled (saving only when the game allows it and the
// difficulty is not survival, loading when the game allows it).
// src: PC_PDB_2019 0x140b7fac0
void PauseMenu::InitMainList()
{
    MemoryContextScope memoryContext(0x42);
    Scaleform::GFx::Value propsList[7];
    propsList[0].SetBoolean(true);
    propsList[1].SetBoolean(false);
    propsList[2].SetBoolean(false);
    propsList[3].SetBoolean(false);
    propsList[4].SetBoolean(pSaveLoadManager && pSaveLoadManager->IsSavingAllowed()
        && pPlayer_2->GetDifficultyLevel() != kDifficultySurvival);
    propsList[5].SetBoolean(pSaveLoadManager && pSaveLoadManager->IsLoadingAllowed());
    propsList[6].SetBoolean(true);
    if (!menuObj.IsUndefined()) {
        menuObj.Invoke("InitList", 0, propsList, 7);
    }
}
}   // namespace ns_PauseMenu_InitMainList
#pragma pop_macro("SF_INLINE")

// @f4 0x140b80020  game/interface/menus/PauseMenu.cpp:740
namespace ns_PauseMenu_OnBackOutFromLoadGame {
class PauseMenu;
extern __declspec(thread) uint32_t etMemContextS;
extern float fLoadGameFadeSecs_uValue_str;
void SendUIMessage_StartLoadingScreenFade(bool, float, void*, float);
void Scaleform_GFx_Value_ObjectInterface_Invoke(void*, void*, void*, const char*, void*, int64_t, uint8_t);
extern "C" void* IMenu_SetMenuCanBeVisible(void*, unsigned char);

struct TlsScope
{
    uint32_t prev;
    TlsScope(uint32_t value) { prev = etMemContextS; etMemContextS = value; }
    ~TlsScope() { etMemContextS = prev; }
};

void PauseMenu_OnBackOutFromLoadGame(PauseMenu* self, bool aToMainState)
{
    TlsScope scope(0x42);
    IMenu_SetMenuCanBeVisible(self, 1);
    *((uint8_t*)self + 0x261) = 1;
    SendUIMessage_StartLoadingScreenFade(false, fLoadGameFadeSecs_uValue_str, (void*)0, 0.0f);
    const uint32_t& flags = *(uint32_t *)&((fields::PauseMenu *)self)->MenuObj_Type;
    void* obj30 = *(void**)((uint8_t*)self + 0x30);
    void* movie = *(void* *)&((fields::PauseMenu *)self)->MenuObj_pObjectInterface;
    if (aToMainState)
        Scaleform_GFx_Value_ObjectInterface_Invoke(movie, obj30, (void*)0, "ReturnToMainState", (void*)0, 0,
                      (uint8_t)((flags & 0x8f) == 0xa));
    else
        Scaleform_GFx_Value_ObjectInterface_Invoke(movie, obj30, (void*)0, "BackOutFromLoadGame", (void*)0, 0,
                      (uint8_t)((flags & 0x8f) == 0xa));
}
}   // namespace ns_PauseMenu_OnBackOutFromLoadGame

// @f4 0x140b80ae0  bsmenu/UIMessageQueue.h:69
namespace ns_UIMessageQueue_AddMessage_BSUIMessageData {
template <uint32_t Size>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacity;
    union {
        void* heapData;
        char localData[Size];
    };
};


struct SmallArray {
    BSTSmallArrayHeapAllocator<512> allocator;
    BSTArrayBase base;
};

struct UIMessageQueue {
    char field_000[8];
    SmallArray MessagesA;
    BSSpinLock lock;
    void AddMessage(void* source, int count, UIMessage** objectSlot);
};

void BSSpinLock_Lock(BSSpinLock* lock, int spin);
void UIMessage_SetMenuAndType(UIMessage* object, void* source, int count);

struct SpinLockGuard {
    BSSpinLock* lock;
    SpinLockGuard(BSSpinLock* target) : lock(target) { BSSpinLock_Lock(lock, 0); }
    ~SpinLockGuard()
    {
        if (lock) {
            lock->Unlock();
        }
    }
};

// Hands an object to a helper, then appends it to the container's array under the lock.
void UIMessageQueue::AddMessage(void* arMenu, int aeType, UIMessage** aspMessage)
{
    SpinLockGuard guard(&lock);
    UIMessage_SetMenuAndType(*aspMessage, arMenu, aeType);
    UIMessage* object = *aspMessage;
    *aspMessage = 0;
    SmallArray* array = &MessagesA;
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<512> > functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity & 0x7fffffff, 8);
    UIMessage** data = (array->allocator.capacity & 0x80000000) ? reinterpret_cast<UIMessage**>(&array->allocator.localData) : static_cast<UIMessage**>(array->allocator.heapData);
    UIMessage** slot = &data[index];
    if (slot)
        *slot = object;
    else if (object)
        delete object;
}
}   // namespace ns_UIMessageQueue_AddMessage_BSUIMessageData

// @f4 0x140b80bd0  bsmenu/IUIMessageData.h:32
namespace ns_UIMessageDataFactory_CreateT_BSUIMessageData {
extern char MemoryManager_Instance_cbuffer[];
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* heap, int* state);

static inline void* HeapAllocate(uint64_t size)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return ((MemoryManager*)MemoryManager_Instance_cbuffer)->Allocate(size, 0, false);
}

class UIMessageBase_UIMessage_ctor {
public:
    UIMessageBase_UIMessage_ctor();
    virtual ~UIMessageBase_UIMessage_ctor();
    uint64_t unk08;
    uint64_t unk10;
};

class BSFixedString {
public:
    BSFixedString();
    const char* pData;
};

class BSUIMessageData : public UIMessageBase_UIMessage_ctor {
public:
    BSUIMessageData() : pString(0), unk28(0) {}
    void* operator new(size_t, void* where) { return where; }
    void operator delete(void*, void*) {}
    virtual ~BSUIMessageData();
    uint64_t pString;
    BSFixedString name;
    uint32_t unk28;
};

struct MessageResult {
    MessageResult(BSUIMessageData* d) : data(d) {}
    BSUIMessageData* data;
};

MessageResult UIMessageDataFactory_CreateT_BSUIMessageData()
{
    void* block = HeapAllocate(0x30);
    BSUIMessageData* msg = 0;
    if (block)
        msg = new (block) BSUIMessageData();
    return MessageResult(msg);
}
}   // namespace ns_UIMessageDataFactory_CreateT_BSUIMessageData

// @f4 0x140b819c0  bsmenu/tmenufactory.h:49
namespace ns_TMenuFactory_PauseMenu_g_pPauseMenuNameA_CreateMenu {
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
class PauseMenu : public IMenu {
public:
    // PauseMenu::PauseMenu(UIMessage&)  // src: modding community (Buffout 4 PDB)
    PauseMenu* PauseMenu_ctor(UIMessage& message);
};

// src: modding community (Buffout 4 PDB)
extern char* g_pPauseMenuName;

// Makes the menu named MenuName.  src: modding community (Buffout 4 PDB)
template <class T, char** MenuName>
class TMenuFactory {
public:
    static IMenu* CreateMenu(UIMessage& message);
};

// Allocates and constructs a PauseMenu.  src: modding community (Buffout 4 PDB)
template <>
IMenu* TMenuFactory<PauseMenu, &g_pPauseMenuName>::CreateMenu(UIMessage& arMessage)
{
    MemoryContextScope context(66);
    void* memory = Scaleform_Memory_pGlobalHeap->Alloc(0x268);  // sizeof(PauseMenu)
    if (memory) {
        return static_cast<PauseMenu*>(memory)->PauseMenu_ctor(arMessage);
    }
    return 0;
}
}   // namespace ns_TMenuFactory_PauseMenu_g_pPauseMenuNameA_CreateMenu

// @f4 0x142a86a20  game/interface/menus/PauseMenu.cpp:79
namespace ns_init_bSaveGameOnQuitToMainMenu {
// src: PC_PDB_2019 0x142a86a20: bSaveGameOnQuitToMainMenu. One definition, two functions: its dynamic initializer 0x142a86a20 and its atexit
// destructor 0x142bce4b0.
SettingT<INISettingCollection> bSaveGameOnQuitToMainMenu("bSaveGameOnQuitToMainMenu:General", true);
}   // namespace ns_init_bSaveGameOnQuitToMainMenu

// @f4 0x142bce4b0
// src: PC_PDB_2019 0x142a86a20: bSaveGameOnQuitToMainMenu. One definition, two functions: its dynamic initializer 0x142a86a20 and its atexit
// destructor 0x142bce4b0.
SettingT<INISettingCollection> bSaveGameOnQuitToMainMenu("bSaveGameOnQuitToMainMenu:General", true);

// @f4 0x142bce4f0
// src: PC_PDB_2019 0x142a86aa0: fLoadGameFadeSecs. One definition, two functions: its dynamic initializer 0x142a86aa0 and its atexit
// destructor 0x142bce4f0.
SettingT<INISettingCollection> fLoadGameFadeSecs("fLoadGameFadeSecs:General", 1.0f);
