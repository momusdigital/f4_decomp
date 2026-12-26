// src/f4staging/f4blk_140b70000_e_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSFixedString.h"
#include "BSTArray.h"
#include <memory>
#include <new>

// @f4 0x140b7e6d0
#pragma push_macro("SF_INLINE")
namespace f4m_140b7e6d0 {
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
// A colour.  src: PC_PDB_2019 (class name); layout src: modding community (CommonLibF4)
class NiColor {
public:
    NiColor(float r, float g, float b) : r(r), g(g), b(b) {}
    float r;
    float g;
    float b;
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
            new (&static_cast<T*>(data)[index]) T(item);
        }
        return index;
    }
};

// A rectangle.  src: PC_PDB_2019 (struct name); layout src: modding community (CommonLibF4)
template <class T>
struct NiRect {
    T left;
    T right;
    T top;
    T bottom;
};

class UIMessage;
class IMenu;
class HUDModeType;

// Loads the menus' movies.  src: PC_PDB_2019 (class name)
class BSScaleformManager {
public:
    // src: PC_PDB_2019 (bound name)
    bool LoadMovie(IMenu& menu, Scaleform::Ptr<Scaleform::GFx::Movie>& movie, const char* name, const char* rootPath,
        Scaleform::GFx::Movie::ScaleModeType scaleMode, float backgroundAlpha);
};
// The Scaleform manager singleton.  src: PC_PDB_2019 (BSScaleformManager* pinstanceS)
extern BSScaleformManager* DAT_1458de410;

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
extern UIMessageQueue* DAT_1458d0ac8;

// The alpha of the shaded objects.  src: reasoned
extern float DAT_142c48d60;

// The Scaleform callback side of a menu.  src: PC_PDB_2019 (class name)
class SWFToCodeFunctionHandler {
public:
    virtual ~SWFToCodeFunctionHandler();
    uint8_t pad08[8];
};
// An object that takes input events.  src: PC_PDB_2019 (class name)
class BSInputEventUser {
public:
    virtual ~BSInputEventUser();
    bool inputEventHandlingEnabled;
};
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

// A receiver of one kind of event.  src: PC_PDB_2019 (class name)
template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink();
};

// The thread's current memory context (which pool new allocations are counted against).  src: reasoned
extern __declspec(thread) uint32_t DAT_146a8c9c0;
// Sets the thread's memory context for its lifetime.  src: reasoned
class MemoryContextScope {
public:
    explicit MemoryContextScope(uint32_t context) : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~MemoryContextScope() { DAT_146a8c9c0 = saved; }
    uint32_t saved;
};

// A mode of the HUD.  src: PC_PDB_2019 (class name)
namespace HUDMode {
    // src: PC_PDB_2019 (bound name)
    const HUDModeType& QPauseMode();
}
// SendHUDMessage::PopHudMode  // src: PC_PDB_2019 0x140ae1ff0 (the Buffout 4 PDB calls it PushHudMode)
void FUN_140ae1ff0(const HUDModeType& mode);

// The events the player's input sends.  src: PC_PDB_2019 (namespace name)
namespace UserEvents {
    // The input contexts.  src: PC_PDB_2019 (enum name); value src: reasoned
    enum INPUT_CONTEXT_ID {
        kContext_PauseMenu = 21,
    };
}
// The map of the game's controls.  src: PC_PDB_2019 (class name)
class ControlMap {
public:
    // src: PC_PDB_2019 (bound name)
    void PushInputContext(UserEvents::INPUT_CONTEXT_ID context);
};
// The control map.  src: PC_PDB_2019 (ControlMap* pinstanceS)
extern ControlMap* DAT_1459da210;

// The menu helpers.  src: PC_PDB_2019 (namespace name)
namespace UIUtils {
    // src: PC_PDB_2019 (bound name)
    void PlayMenuSound(const char* soundName);
}

// The 3D background behind the start and pause menus.  src: PC_PDB_2019 (class name)
class BackgroundScreenModel {
public:
    // src: PC_PDB_2019 (bound name)
    void Show(bool show, bool immediate);
};
// The background screen model singleton.  src: PC_PDB_2019 (BackgroundScreenModel* pinstanceS)
extern BackgroundScreenModel* DAT_145a5f890;

// The saves and characters the menus show.  src: PC_PDB_2019 (class name); layout src: reasoned (a flag at +5A)
class UISaveLoadManager {
public:
    uint8_t pad00[0x5a];
    bool listLoaded;   // +5A
};
// The save and load manager singleton.  src: PC_PDB_2019 (UISaveLoadManager* pinstanceS)
extern UISaveLoadManager* DAT_1459da208;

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
extern bool DAT_1458df4c0;
extern bool DAT_1458df4c3;

// The shader the mod menus use.  src: reasoned
class ModMenuShader {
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
    bool enabled;   // +08
};
// The game's render state and counts of opened menus.  src: reasoned
struct MenuCounters {
    uint8_t pad000[0x18];
    struct Shaders {
        uint8_t pad000[0x220];
        ModMenuShader* modMenuShader;   // +220
    }* shaders;                         // +18
    uint8_t pad020[0x190];
    unsigned int uiMenusOpened;         // +1B0
};
extern MenuCounters* DAT_1467220e8;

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
    DAT_1459da210->PushInputContext(UserEvents::kContext_PauseMenu);
    FUN_140ae1ff0(HUDMode::QPauseMode());
    MenuObj.SetMember("pauseMode", Scaleform::GFx::Value(true));
    UIUtils::PlayMenuSound("UIMenuPauseEnter");
    MenuObj.SetMember("allowQuitToDesktop", Scaleform::GFx::Value(true));
    MenuObj.Invoke("SetToMenu", 0, 0, 0);
    DAT_145a5f890->Show(true, false);
    DAT_1459da208->listLoaded = false;
    Inventory3DManager::SetAllRenderingDisabled(true);
    if (DAT_1458df4c0) {
        VatsEffectControl::Disable(false);
        VATSWasEnabled = true;
        VATSDepthTestMask = DAT_1458df4c3;
    }
    ModMenuShader* shader = DAT_1467220e8->shaders->modMenuShader;
    ModMenuShaderWasEnabled = shader->IsEnabled();
    shader->enabled = false;
    ++DAT_1467220e8->uiMenusOpened;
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
    float alpha = DAT_142c48d60;
    pHelpTopicList->CreateAndSetFiltersToHUD(kHUDColor3, alpha);
    pHelpPanelBrackets->CreateAndSetFiltersToHUD(kHUDColor3, alpha);
    pHelpPanelBackground->CreateAndSetFiltersToHUD(kHUDColor3, alpha);
    pHelpListBrackets->CreateAndSetFiltersToHUD(kHUDColor3, alpha);
    pHelpText->CreateAndSetFiltersToHUD(kHUDColor3, alpha);
    pHelpTitleText->CreateAndSetFiltersToHUD(kHUDColor3, alpha);
    pHelpScrollUp->CreateAndSetFiltersToHUD(kHUDColor3, alpha);
    pHelpScrollDown->CreateAndSetFiltersToHUD(kHUDColor3, alpha);
}
}   // namespace f4m_140b7e6d0
#pragma pop_macro("SF_INLINE")

// @f4 0x140b7ee10
namespace f4m_140b7ee10 {
namespace Scaleform {
namespace GFx {
class ObjectInterface;
class Value;
bool FUN_1420a8060(ObjectInterface *self, void *data, const char *name,
                   Value *value, bool isDisplayObject);
bool FUN_1420b1d20(ObjectInterface *self, void *data, Value *result,
                   const char *name, const Value *args, size_t argCount,
                   bool isDisplayObject);
void FUN_1420b9c80(ObjectInterface *self, Value *value, void *data);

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
    FUN_1420b9c80(pObjectInterface, this, mValue.pData);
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
    return FUN_1420a8060(pObjectInterface, mValue.pData, name, value,
                         IsDisplayObject());
  }
  bool Invoke(const char *name, Value *result, const Value *args,
              size_t argCount) {
    return FUN_1420b1d20(pObjectInterface, mValue.pData, result, name, args,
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

extern const char *FUN_141b41fe0(const void *self);
extern unsigned FUN_141b42170(const void *self);

struct BSFixedString {
public:
  bool operator==(const BSFixedString &rhs) const { return data == rhs.data; }
  const char *QString() const { return FUN_141b41fe0(this); }
  unsigned QLength() const { return FUN_141b42170(this); }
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
class BGSSaveLoadManager;
class BSSystemUtility;
class BackgroundScreenModel;
class PlayerCharacter;
class IMessageBoxCallback;

extern const BSFixedString &FUN_140b03dc0();
extern const BSFixedString &FUN_14204bc10();

extern const BSFixedString &FUN_14204b970();
extern void FUN_14204cb90(UIMessageQueue *self, const BSFixedString &arMenu,
                          int aeType);
inline void UIMessageQueue::AddMessage(const BSFixedString &arMenu,
                                       int aeType) {
  FUN_14204cb90(this, arMenu, aeType);
}
extern bool FUN_140cee3d0(BGSSaveLoadManager *self);
extern void *FUN_1400030d0(size_t aSize);
extern void FUN_1412ada60(MessageMenuManager *self, const char *apHeaderText,
                          const char *apBodyText,
                          IMessageBoxCallback *apCallback, int aWarningContext,
                          bool abReverse, bool aEnsureUnique);
extern void FUN_1412ada10(MessageMenuManager *self, const char *apHeaderText,
                          const char *apBodyText,
                          IMessageBoxCallback *apCallback, int aWarningContext,
                          bool aEnsureUnique);
extern BSSystemUtility &FUN_1414813f0();
extern void FUN_140cf1390(BGSSaveLoadManager *self, void *apTaskFinishedCB);
extern void FUN_140217d30();
extern void FUN_140b7ff70(void *self);
extern const BSFixedString &FUN_140b81b10();
extern void FUN_140cf1220(BGSSaveLoadManager *self, int aeQueuedTask);
extern bool FUN_140b60460(void *self);
extern void FUN_140b60480(void *self);
extern void FUN_141258a20(bool aVisible);
extern void FUN_1409e5ba0(BackgroundScreenModel *self);
extern void FUN_140b81bc0(PlayerCharacter *self, bool freeze);
extern void FUN_1412c0b80();
extern void FUN_1412b5640(int formal);
extern void FUN_140b7fce0(void *self);
extern const BSFixedString &FUN_14204c210();
extern const BSFixedString &FUN_14204b5b0();
extern const BSFixedString &FUN_14204c150();
extern const BSFixedString &FUN_14204bc70();
extern void FUN_140b80020(void *self, bool aToMainState);

extern UIMessageQueue *DAT_1458d0ac8;
extern MessageMenuManager *DAT_1458d0ae8;
extern BGSSaveLoadManager *DAT_145a735c8;
extern BackgroundScreenModel *DAT_145a5f890;
extern PlayerCharacter *DAT_145aa4388;
extern BSFixedString DAT_145a67dc8;
extern bool DAT_143780d28;
extern bool DAT_145a67da1;
extern int DAT_146541f9c;
extern const char DAT_142c4bb83[];
extern const void *DAT_142d21460[];
extern const void *DAT_142d21478[];
extern const void *DAT_142d21448[];
extern __declspec(thread) unsigned DAT_146a8c9c0;

struct MemoryContext {
  unsigned previous;
  MemoryContext(unsigned category) : previous(DAT_146a8c9c0) {
    DAT_146a8c9c0 = category;
  }
  ~MemoryContext() { DAT_146a8c9c0 = previous; }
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
      if (data->str == FUN_14204c210()) {
        menuObj.Invoke("ShowMenu", 0, 0, 0);
      } else if (data->str == FUN_14204b5b0()) {
        menuObj.Invoke("onSettingsSaved", 0, 0, 0);
      } else if (data->str == FUN_14204c150()) {
        FUN_140b7fce0(this);
      } else if (data->str == FUN_14204bc70()) {
        FUN_140b80020(this, arMessage.GetData()->flag);
      } else {
        returnVal = kPassOn;
      }
    }
    break;
  }
  case kShow:
    if (DAT_145aa4388)
      FUN_140b81bc0(DAT_145aa4388, true);
    FUN_1412c0b80();
    FUN_1412b5640(0x126);
    FUN_140b7fce0(this);
    FUN_141258a20(false);
    ++DAT_146541f9c;
    break;
  case kHide:
    FUN_141258a20(true);
    if (HideScreen3D && DAT_145a5f890)
      FUN_1409e5ba0(DAT_145a5f890);
    if (DAT_145aa4388)
      FUN_140b81bc0(DAT_145aa4388, false);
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
      if (data->str == DAT_145a67dc8) {
        Value params[2];
        Value result;
        params[0].SetString(FUN_140b03dc0().QString());
        params[1].SetBoolean(false);
        menuObj.Invoke("ProcessUserEvent", &result, params, 2);
        if (result.IsBool() && !result.GetBool()) {
          UIMessageQueue *queue = DAT_1458d0ac8;
          queue->AddMessage(FUN_14204bc10(), 3);
        }
      } else if (data->str == FUN_14204b970()) {
        if (!QuitToMainMenuQueued && DAT_143780d28 && DAT_145a735c8 &&
            !FUN_140cee3d0(DAT_145a735c8) && !DAT_145a67da1) {
          if (!NoProfileSelected) {
            void *storage = FUN_1400030d0(16);
 PauseCallback *cb = storage ? MakeCallback(storage, DAT_142d21460) : 0;
            FUN_1412ada60(DAT_1458d0ae8, DAT_142c4bb83, "$sNoExitSaveQuitConfirm",
                          (IMessageBoxCallback *)cb, 0x14, false, false);
          } else {
            void *storage = FUN_1400030d0(16);
 PauseCallback *cb = storage ? MakeCallback(storage, DAT_142d21460) : 0;
            FUN_1412ada10(DAT_1458d0ae8, DAT_142c4bb83, "$sNoExitSaveQuit",
                          (IMessageBoxCallback *)cb, 0x14, false);
          }
          menuObj.Invoke("ReturnToMainState", 0, 0, 0);
        } else if (!QuitToMainMenuQueued) {
          if (*((char *)&FUN_1414813f0() + 0xe4))
            FUN_140cf1390(DAT_145a735c8, 0);
          QuitToMainMenuQueued = true;
          if (DAT_143780d28 && DAT_145a735c8 && FUN_140cee3d0(DAT_145a735c8))
            menuObj.Invoke("SetSavingText", 0, 0, 0);
        } else {
          QuitToMainMenuQueued = false;
          FUN_140217d30();
          FUN_140b7ff70(this);
        }
        DAT_145a67da1 = false;
      } else if (data->str == FUN_140b81b10()) {
        if (!QuitToDesktopQueued && DAT_143780d28 && DAT_145a735c8 &&
            !FUN_140cee3d0(DAT_145a735c8) && !DAT_145a67da1) {
          void *storage = FUN_1400030d0(16);
 PauseCallback *cb = storage ? MakeCallback(storage, DAT_142d21478) : 0;
          FUN_1412ada60(DAT_1458d0ae8, DAT_142c4bb83,
                        "$sNoExitSaveQuitToDesktopConfirm",
                        (IMessageBoxCallback *)cb, 0x14, false, false);
          menuObj.Invoke("ReturnToMainState", 0, 0, 0);
        } else if (!QuitToDesktopQueued) {
          QuitToDesktopQueued = true;
          if (DAT_143780d28 && DAT_145a735c8 && FUN_140cee3d0(DAT_145a735c8))
            menuObj.Invoke("SetSavingText", 0, 0, 0);
        } else {
          QuitToDesktopQueued = false;
          FUN_140cf1220(DAT_145a735c8, 0x10000);
        }
      } else if (data->str.QLength() == 0 && !data->flag) {
        if (FUN_140b60460(this))
          FUN_140b60480(this);
        NoProfileSelected = true;
        void *storage = FUN_1400030d0(16);
 PauseCallback *cb = storage ? MakeCallback(storage, DAT_142d21448) : 0;
        FUN_1412ada10(DAT_1458d0ae8, DAT_142c4bb83, "$NoProfileSelected",
                      (IMessageBoxCallback *)cb, 6, false);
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
}   // namespace f4m_140b7ee10
