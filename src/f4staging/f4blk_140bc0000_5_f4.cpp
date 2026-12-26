// src/f4staging/f4blk_140bc0000_5_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSFixedString.h"
#include "BSTArray.h"
#include <memory>
#include <new>

// @f4 0x140bc5530
namespace f4m_140bc5530 {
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

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10d00(void* array);
// BSTArrayHeapAllocator::BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b10fd0(void* allocator);
// The engine's dynamic array.  src: PC_PDB_2019 (class name)
template <class T, class Allocator>
class BSTArray {
public:
    BSTArray() { FUN_141b10fd0(&allocator); FUN_141b10d00(&base); }
    Allocator allocator;
    BSTArrayBase base;
};
// The engine's string.  src: PC_PDB_2019 (class name)
template <class T, int Size, class Policy>
class BSStringT;
class DynamicMemoryManagementPol;

// The seconds before the install menu plays its next movie.  src: reasoned
extern unsigned int DAT_143782890;
// A flag the install menu clears when it opens.  src: reasoned
extern bool DAT_145a68bd0;

// The menu shown while the game installs from a stream.  src: PC_PDB_2019 (class name and field names)
class StreamingInstallMenu : public GameMenuBase {
public:
    // src: PC_PDB_2019 (bound name)
    StreamingInstallMenu(const UIMessage& arMessage);
    virtual ~StreamingInstallMenu();

    bool isLoopingBinkShown;                                           // +E0
    std::unique_ptr<BSGFxShaderFXTarget> pProgressTextTextbox;         // +E8
    std::unique_ptr<BSGFxShaderFXTarget> pProgressNumberTextbox;       // +F0
    std::unique_ptr<BSGFxShaderFXTarget> pProgressPercentCharTextbox;  // +F8
    std::unique_ptr<BSGFxShaderFXTarget> pFilterHolder;                // +100
    std::unique_ptr<BSGFxShaderFXTarget> pLoadingIcon;                 // +108
    std::unique_ptr<BSGFxShaderFXTarget> pBackgroundScreen;            // +110
    unsigned short MoviePlayIndex;                                     // +118
    float MovieDelayTimer;                                             // +11C
    bool PostIntallationInitialized;                                   // +120
    bool ReadyToStartGame;                                             // +121
    float MovieDelayTimerConfig;                                       // +124
    BSTArray<BSStringT<char, -1, DynamicMemoryManagementPol>, BSTArrayHeapAllocator> RandomMoviePlaylistA;  // +128
};

// Builds the install menu: its timers and movie, then the progress text fields, the loading icon and the background,
// shaded for the HUD.
// src: PC_PDB_2019 0x140bc5530
StreamingInstallMenu::StreamingInstallMenu(const UIMessage&)
    : isLoopingBinkShown(false), MoviePlayIndex(0)
{
    uiMenuFlags |= 0x8281;
    DAT_145a68bd0 = false;
    eInputContext = 24;
    MovieDelayTimerConfig = static_cast<float>(DAT_143782890);
    MovieDelayTimer = MovieDelayTimerConfig;
    PostIntallationInitialized = false;
    ReadyToStartGame = false;
    if (DAT_1458de410->LoadMovie(*this, pUIMovie, "StreamingInstallMenu", "root1.FilterHolder_mc.Menu_mc",
            Scaleform::GFx::Movie::kNoBorder, 0.0f)) {
        BSGFxObject::make_unique_ptr(pFilterHolder, *pUIMovie.pObject, "root1.FilterHolder_mc.Menu_mc");
        BSGFxObject::make_unique_ptr(pProgressTextTextbox, MenuObj, "ProgressText_tf");
        shaderFXObjects.push_back(pProgressTextTextbox.get());
        BSGFxObject::make_unique_ptr(pProgressNumberTextbox, MenuObj, "ProgressNumber_tf");
        shaderFXObjects.push_back(pProgressNumberTextbox.get());
        BSGFxObject::make_unique_ptr(pProgressPercentCharTextbox, MenuObj, "ProgressPercentChar_tf");
        shaderFXObjects.push_back(pProgressPercentCharTextbox.get());
        BSGFxObject::make_unique_ptr(pLoadingIcon, MenuObj, "VaultTecLoading_mc");
        shaderFXObjects.push_back(pLoadingIcon.get());
        BSGFxObject::make_unique_ptr(pBackgroundScreen, MenuObj, "Background_mc");
        shaderFXObjects.push_back(pBackgroundScreen.get());
        float alpha = DAT_142c48d60;
        pProgressTextTextbox->CreateAndSetFiltersToHUD(kGameplayHUDColor, alpha);
        pProgressNumberTextbox->CreateAndSetFiltersToHUD(kGameplayHUDColor, alpha);
        pProgressPercentCharTextbox->CreateAndSetFiltersToHUD(kGameplayHUDColor, alpha);
        pLoadingIcon->CreateAndSetFiltersToHUD(kGameplayHUDColor, alpha);
        pBackgroundScreen->CreateAndSetFiltersToHUD(kMenuNoColorBackground, alpha);
    }
}
}   // namespace f4m_140bc5530

// @f4 0x140bc5eb0
namespace f4m_140bc5eb0 {
namespace Scaleform {
namespace GFx {
class Movie;

// A value passed between the game and its Scaleform movies (0x20 bytes).  src: PC_PDB_2019 (layout)
class Value {
public:
    enum ValueType {
        VT_Undefined = 0,
        VT_Number = 5,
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
    void SetNumber(double value)
    {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
        Type = VT_Number;
        mValue.NValue = value;
    }
    bool Invoke(const char* name, Value* result, const Value* args, unsigned __int64 argCount)
    {
        return pObjectInterface->Invoke(mValue.pData, result, name, args, argCount, IsDisplayObject());
    }

    ObjectInterface* pObjectInterface;
    ValueType Type;
    union ValueUnion {
        double NValue;
        void* pData;
    } mValue;
    unsigned __int64 DataAux;
};

// A Scaleform callback.  src: PC_PDB_2019 (class name)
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

// The platform's game streaming (install while playing).  src: PC_PDB_2019 (class name)
class BSGameStreamUtility {
public:
    // src: PC_PDB_2019 (bound name)
    static BSGameStreamUtility& QInstance();
    virtual ~BSGameStreamUtility();
    // Slots 1 to 3, which this function does not use.  src: reasoned (placeholders)
    virtual void VirtualSlot01();
    virtual void VirtualSlot02();
    virtual void VirtualSlot03();
    // How much of the game is installed, from 0 to 1.  src: reasoned (slot 4)
    virtual float VirtualSlot04();
};

// The Scaleform callback side of a menu.  src: PC_PDB_2019 (class name and virtual order)
class SWFToCodeFunctionHandler {
public:
    virtual ~SWFToCodeFunctionHandler();
    virtual void Call(const Scaleform::GFx::FunctionHandler::Params& params);
    virtual void MapCodeObjectFunctions();
};

// A menu.  src: PC_PDB_2019 (class name and virtual order); layout src: modding community (CommonLibF4 IMenu)
class IMenu : public SWFToCodeFunctionHandler {
public:
    uint8_t pad08[0x18];
    Scaleform::GFx::Value menuObj;    // +20
    uint8_t pad40[0xa0];
};

// The base of the game's menus.  src: PC_PDB_2019 (class name)
class GameMenuBase : public IMenu {
};

// The menu shown while the game installs.  src: PC_PDB_2019 (class name and layout)
class StreamingInstallMenu : public GameMenuBase {
public:
    virtual void Call(const Scaleform::GFx::FunctionHandler::Params& params);

    uint8_t padE0[0x40];
    bool PostIntallationInitialized;  // +120
    bool ReadyToStartGame;            // +121
};

// Answers the install menu's movie: until the game is ready to start, its first callback asks for the install
// progress, sent back (at most 1) to SetInstallProgress.
// src: PC_PDB_2019 0x140bc5eb0
void StreamingInstallMenu::Call(const Scaleform::GFx::FunctionHandler::Params& params)
{
    if (static_cast<int>(reinterpret_cast<intptr_t>(params.pUserData)) == 0 && !ReadyToStartGame) {
        Scaleform::GFx::Value progressValue;
        float progress = BSGameStreamUtility::QInstance().VirtualSlot04();
        if (progress >= 1.0f) {
            progress = 1.0f;
        }
        progressValue.SetNumber(progress);
        menuObj.Invoke("SetInstallProgress", 0, &progressValue, 1);
    }
}
}   // namespace f4m_140bc5eb0
