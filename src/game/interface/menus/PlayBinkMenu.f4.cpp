// Functions of game/interface/menus/PlayBinkMenu in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <memory>
#include <new>
#include "BSTArray.h"
#include "Setting.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include "shared/BSInputEventUser.h"
#include "shared/IMenu.h"
#include "shared/SWFToCodeFunctionHandler.h"
#include "MemoryManager.h"
#include "shared/NiColor.h"
#include "shared/BSGFxShaderFXTarget.h"
#include "BSTEventSink.h"
#include "BSFixedString.h"
#include "types/HUDModeType.h"
#include "types/IUIMessageData.h"
#include "types/ControlMap.h"
#include "types/UIMessage.h"

// @f4 0x140ba11a0  game/interface/menus/PlayBinkMenu.cpp:86
namespace ns_nsPlayBinkMenu_PlayBink {
extern __declspec(thread) int32_t etMemContextS;
extern unsigned int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer[];


class BSFixedString {
    const char* text;
public:
    BSFixedString(const BSFixedString& source);
};

class UIMessage {
protected:
    UIMessage();
public:
    virtual ~UIMessage();
private:
    uint32_t messageType;
    const char* menuName;
};

enum UI_MESSAGE_TYPE {
    UI_MESSAGE_TYPE_SHOW = 1
};

namespace nsPlayBinkMenu {
    struct InitData {
        BSFixedString Filename;
        uint32_t DataFlags;
    };

    struct InitDataMessage : public UIMessage {
        InitData data;

        explicit InitDataMessage(const InitData& source) : data(source) {}

        static void* operator new(size_t auiSize) {
            return MemoryManager::Instance().Allocate(auiSize, 0, false);
        }
        static void operator delete(void* apMem);
    };

    void PlayBink(const InitData& arInitData);
}

namespace InterfaceStrings {
    const BSFixedString& QPlayBinkMenu();
}

class UIMessageQueue {
public:
    template <typename T>
    void AddMessage(const BSFixedString& arMenuName, UI_MESSAGE_TYPE aeType, std::unique_ptr<T>& aspData);
};

extern UIMessageQueue* BSTSingletonSDMBase_pinstanceS_UIMessageQueue;

struct ScopedMemContext {
    int32_t iPrev;

    explicit ScopedMemContext(int32_t aiContext)
        : iPrev(etMemContextS)
    {
        etMemContextS = aiContext;
    }

    ~ScopedMemContext() {
        etMemContextS = iPrev;
    }
};

// src: PC_PDB_2019 0x140ba11a0
void nsPlayBinkMenu::PlayBink(const nsPlayBinkMenu::InitData& arInitData)
{
    ScopedMemContext kContext(0x42);
    std::unique_ptr<nsPlayBinkMenu::InitDataMessage> spdata(new nsPlayBinkMenu::InitDataMessage(arInitData));
    UIMessageQueue* pQueue = BSTSingletonSDMBase_pinstanceS_UIMessageQueue;
    pQueue->AddMessage(InterfaceStrings::QPlayBinkMenu(), UI_MESSAGE_TYPE_SHOW, spdata);
}
}   // namespace ns_nsPlayBinkMenu_PlayBink

// @f4 0x140ba12a0  game/interface/menus/PlayBinkMenu.cpp:107
namespace ns_PlayBinkMenu_ctor {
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

// The engine's shared string.  src: PC_PDB_2019 (class name)
class BSFixedString {
public:
    // src: PC_PDB_2019 (bound names)
    BSFixedString(const BSFixedString& other);
    ~BSFixedString();
    const char* QString() const;
    BSFixedString& operator=(const BSFixedString& other);
    const char* data;
};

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
        new (&data[index]) T(item);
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

class UIMessage;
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

// A menu.  src: PC_PDB_2019 (class name); layout src: modding community (CommonLibF4)
class IMenu : public SWFToCodeFunctionHandler, public BSInputEventUser {
public:
    Scaleform::GFx::Value menuObj;                         // +20
    Scaleform::Ptr<Scaleform::GFx::Movie> uiMovie;         // +40
    BSFixedString menuName;                                // +48
    BSFixedString customRendererName;                      // +50
    unsigned int menuFlags;                                // +58
    uint8_t pad5C[8];
    uint8_t depthPriority;                                 // +64
    uint8_t pad65[3];
    unsigned int inputContext;                             // +68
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
    PointerArray<BSGFxShaderFXTarget*> shaderFXObjects;    // +70
    std::unique_ptr<BSGFxShaderFXTarget> filterHolder;     // +88  src: modding community (CommonLibF4)
    uint8_t pad90[0x50];
};


// The data of a UI message.  src: PC_PDB_2019 (class name)
// A message to a menu.  src: PC_PDB_2019 (class name and field names)
class UIMessage {
public:
    virtual ~UIMessage();
    // The message's data, if any.  src: PC_PDB_2019 (bound name)
    virtual IUIMessageData* QData();
    virtual const IUIMessageData* QData() const;

    BSFixedString Menu;           // +08
    UI_MESSAGE_TYPE eType;        // +10
};

class BinkMovieStoppedPlayingEvent;

namespace nsPlayBinkMenu {
    // What the movie menu was opened with.  src: PC_PDB_2019 (struct name); layout src: reasoned
    struct InitData {
        BSFixedString movieName;   // +00
        uint32_t flags;            // +08  bit 1 skippable, bit 2 pause sound, bit 3 pause music
    };
    // The message that opens the movie menu.  src: reasoned
    class InitMessageData : public IUIMessageData {
    public:
        InitData data;             // +18
    };
}

// The menu that plays a Bink movie.  src: PC_PDB_2019 (class name, bases and field names)
class PlayBinkMenu : public GameMenuBase, public BSTEventSink<BinkMovieStoppedPlayingEvent> {
public:
    // src: PC_PDB_2019 (bound name)
    PlayBinkMenu(const UIMessage& arMessage);
    virtual ~PlayBinkMenu();

    uint64_t LastAdvanceMovieTime;               // +E8
    uint64_t TimeButtonWasPressed;               // +F0
    const nsPlayBinkMenu::InitData MenuInitData; // +F8
};

// Builds the movie menu from the message's data: its movie, the filter holder and the button bar.
// src: PC_PDB_2019 0x140ba12a0
PlayBinkMenu::PlayBinkMenu(const UIMessage& arMessage)
    : LastAdvanceMovieTime(0), TimeButtonWasPressed(0),
      MenuInitData(static_cast<const nsPlayBinkMenu::InitMessageData*>(arMessage.QData())->data)
{
    menuFlags |= 0x48289;
    BSTSingletonSDMBase_pinstanceS_BSScaleformManager->LoadMovie(*this, uiMovie, "PlayBinkMenu", "root1.Menu_mc", Scaleform::GFx::Movie::kShowAll, 0.0f);
    BSGFxObject::make_unique_ptr(filterHolder, *uiMovie.pObject, "root1.Menu_mc");
    SetUpButtonBar(*filterHolder, "ButtonHintBar_mc", kGameplayHUDColor);
}
}   // namespace ns_PlayBinkMenu_ctor

// @f4 0x140ba1410  game/interface/menus/PlayBinkMenu.cpp:157
namespace ns_PlayBinkMenu_ProcessMessage {
namespace Scaleform {
namespace GFx {
// A value passed between the game and its Scaleform movies (0x20 bytes).  src: PC_PDB_2019 (layout)
class Value {
public:
    void* pObjectInterface;
    unsigned int Type;
    void* pData;
    void* DataAux;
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
    kMessage_Hide = 3,
};

// What a menu did with a message.  src: PC_PDB_2019 (enum name); values src: modding community (CommonLibF4)
enum UI_MESSAGE_RESULTS {
    kMessageResult_Handled = 0,
    kMessageResult_Ignore = 1,
    kMessageResult_PassOn = 2,
};


// A message to a menu.  src: PC_PDB_2019 (class name); layout src: modding community (CommonLibF4 UIMessage)
class UIMessage {
public:
    virtual ~UIMessage();
    virtual void Unknown08();
    // The message's data, if any.  src: PC_PDB_2019 (bound name)
    virtual IUIMessageData* QData();

    BSFixedString menu;           // +08
    UI_MESSAGE_TYPE type;         // +10
};



// The Scaleform callback side of a menu.  src: PC_PDB_2019 (class name and virtual order)
class SWFToCodeFunctionHandler {
public:
    virtual ~SWFToCodeFunctionHandler();
    virtual void Call(const Scaleform::GFx::FunctionHandler::Params& params);
    virtual void MapCodeObjectFunctions();
};

// The string memory policy with a buffer inside the string.  src: PC_PDB_2019 (class name); layout src: reasoned (the
// string's pointer after 0x108 bytes)
class FixedLengthMemoryManagementPol {
public:
    char buffer[0x108];
};

// The engine's string.  src: PC_PDB_2019 (class name and layout)
template <class C, int N, class Policy>
class BSStringT : public Policy {
public:
    BSStringT() : pString(0), sLen(0), sMaxLen(0) {}
    // src: PC_PDB_2019 (bound names)
    bool Set(const C* text, uint64_t length);
    BSStringT& operator+=(const C* text);
    const C* c_str() const { return pString ? pString : ""; }

    C* pString;
    uint16_t sLen;
    uint16_t sMaxLen;
};

// The game's input contexts.  src: PC_PDB_2019 (namespace name)
namespace UserEvents {
    // src: PC_PDB_2019 (enum name)
    enum INPUT_CONTEXT_ID {
        kContext_Menu = 3,          // src: reasoned
        kContext_PlayBinkMenu = 30, // src: reasoned
    };
}

// The control map.  src: PC_PDB_2019 (ControlMap* pinstanceS)
extern ControlMap* BSTSingletonSDMBase_pinstanceS_ControlMap;

// A Bink movie.  src: PC_PDB_2019 (class name)
class Movie {
public:
    // How a movie plays.  src: PC_PDB_2019 (struct name); layout src: reasoned (32 bytes, flags at +18)
    struct PlaybackSettings {
        // Movie::PlaybackSettings::Create  // src: PC_PDB_2019 0x142483730
        static PlaybackSettings Create(char* name, unsigned char type, char* suffix, unsigned int language);

        uint64_t unknown00[3];
        uint8_t unknownFlag0 : 1;
        uint8_t bLoop : 1;          // src: reasoned
        uint8_t unknownFlag2 : 1;
        uint8_t bSkippable : 1;     // src: reasoned
        uint8_t unknownFlags : 4;
    };
};

// Plays Bink movies.  src: PC_PDB_2019 (class name); virtual names src: PC_PDB_2019 (BGSMoviePlayer's vtable), the
// first two reasoned (beside PauseMusic and UnPauseMusic)
class MoviePlayer {
public:
    virtual ~MoviePlayer();
    virtual void PauseSound() = 0;
    virtual void UnPauseSound() = 0;
    virtual void PauseMusic() = 0;
    virtual void UnPauseMusic() = 0;
    // src: PC_PDB_2019 (bound names)
    void Stop();
    bool PlayBackground(const Movie::PlaybackSettings& settings);
};
// The movie player.  src: reasoned
extern MoviePlayer* pMoviePlayer;

// System information.  src: PC_PDB_2019 (class name)
class BSSystemUtility {
public:
    // src: PC_PDB_2019 (bound name)
    static BSSystemUtility& QInstance();
};
class BSSysInfoSystemUtility {
public:
    // The game's languages.  src: PC_PDB_2019 (enum name)
    enum LANGUAGE {
    };
    // src: PC_PDB_2019 (bound names)
    static BSSysInfoSystemUtility& QInstance();
    static LANGUAGE GetLanguage(const char* const name);
    static LANGUAGE GetEFIGSLanguage(LANGUAGE language);
    // The file suffix of a language.  src: reasoned (the table the inlined accessor reads)
    static const char* GetLanguageSuffix(LANGUAGE language)
    {
        BSSystemUtility::QInstance();
        QInstance();
        return BSSysInfoSystemUtility_LanguageStringsA[language];
    }
    static const char* const BSSysInfoSystemUtility_LanguageStringsA[];
};

// The game's language.  src: PC_PDB_2019 (bound name)
extern SettingT<INISettingCollection> sLanguage;

struct BinkMovieStoppedPlayingEvent;


// A source of one event.  src: PC_PDB_2019 (class name)
template <class Event>
class BSTEventSource {
public:
    // src: PC_PDB_2019 (bound names)
    void RegisterSink(BSTEventSink<Event>* sink);
    void UnregisterSink(BSTEventSink<Event>* sink);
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
// The movie event's source, made on first use, and its storage.  src: PC_PDB_2019 (pinstanceS and cBuffer of
// BSTGlobalEvent::EventSource<BinkMovieStoppedPlayingEvent>)
extern BSTGlobalEvent::EventSource<BinkMovieStoppedPlayingEvent>* BSTSingletonSDMBase_pinstanceS_BinkMovieStoppedPlayingEvent;
extern uint64_t BSTSingletonSDMOpStaticBuffer_cBuffer_BinkMovieStoppedPlayingEvent[];


// The movie event's source.  src: reasoned (made in place on first use)
__forceinline BSTGlobalEvent::EventSource<BinkMovieStoppedPlayingEvent>* GetBinkMovieStoppedPlayingEventSource()
{
    if (!BSTSingletonSDMBase_pinstanceS_BinkMovieStoppedPlayingEvent) {
        BSTSingletonSDMBase_pinstanceS_BinkMovieStoppedPlayingEvent = new (BSTSingletonSDMOpStaticBuffer_cBuffer_BinkMovieStoppedPlayingEvent) BSTGlobalEvent::EventSource<BinkMovieStoppedPlayingEvent>(BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer->eventSources);
    }
    return BSTSingletonSDMBase_pinstanceS_BinkMovieStoppedPlayingEvent;
}

// A movie played over the game ended.  src: reasoned
extern bool Main_bGameSystemsShouldUpdate;

// A menu.  src: PC_PDB_2019 (class name and virtual order)
class IMenu : public SWFToCodeFunctionHandler {
public:
    virtual UI_MESSAGE_RESULTS ProcessMessage(UIMessage& message);
    uint8_t pad08[0xd8];
};

namespace nsPlayBinkMenu {
    // What the movie menu was opened with.  src: PC_PDB_2019 (struct name); layout src: reasoned
    struct InitData {
        BSFixedString movieName;   // +00
        uint32_t flags;            // +08  bit 1 skippable, bit 2 pause sound, bit 3 pause music
    };
}

// The menu that plays a Bink movie.  src: PC_PDB_2019 (class name and layout)
class PlayBinkMenu : public IMenu, public BSTEventSink<BinkMovieStoppedPlayingEvent> {
public:
    virtual UI_MESSAGE_RESULTS ProcessMessage(UIMessage& message);

    uint64_t LastAdvanceMovieTime;               // +E8
    uint64_t TimeButtonWasPressed;               // +F0
    const nsPlayBinkMenu::InitData MenuInitData; // +F8
};

// Handles a message to the movie menu: opening it (input contexts, paused sound and music, the movie's file for the
// game's language, playback), closing it (the movie stops, everything is restored).
// src: PC_PDB_2019 0x140ba1410
UI_MESSAGE_RESULTS PlayBinkMenu::ProcessMessage(UIMessage& arMessage)
{
    UI_MESSAGE_RESULTS result;
    switch (arMessage.type) {
    case kMessage_Show: {
        BSTSingletonSDMBase_pinstanceS_ControlMap->PushInputContext(UserEvents::kContext_Menu);
        BSTSingletonSDMBase_pinstanceS_ControlMap->PushInputContext(UserEvents::kContext_PlayBinkMenu);
        if (static_cast<bool>((MenuInitData.flags >> 2) & 1)) {
            pMoviePlayer->PauseSound();
        }
        if (static_cast<bool>((MenuInitData.flags >> 3) & 1)) {
            pMoviePlayer->PauseMusic();
        }
        BSSysInfoSystemUtility::LANGUAGE language = BSSysInfoSystemUtility::GetLanguage(sLanguage.uValue.str);
        BSStringT<char, 260, FixedLengthMemoryManagementPol> suffix;
        suffix.Set("_", 0);
        suffix += BSSysInfoSystemUtility::GetLanguageSuffix(language);
        BSSystemUtility::QInstance();
        BSSysInfoSystemUtility::QInstance();
        const char* suffixText = suffix.c_str();
        Movie::PlaybackSettings settings = Movie::PlaybackSettings::Create(const_cast<char*>(MenuInitData.movieName.QString()), 4,
            const_cast<char*>(suffixText), BSSysInfoSystemUtility::GetEFIGSLanguage(language));
        if (static_cast<bool>((MenuInitData.flags >> 1) & 1)) {
            settings.bSkippable = 1;
        } else {
            settings.bSkippable = 0;
        }
        settings.bLoop = false;
        GetBinkMovieStoppedPlayingEventSource()->source.RegisterSink(this);
        pMoviePlayer->PlayBackground(settings);
        result = kMessageResult_Handled;
        break;
    }
    case kMessage_Hide:
        pMoviePlayer->Stop();
        {
            BSTEventSink<BinkMovieStoppedPlayingEvent>* sink = this;
            if (BSTSingletonSDMBase_pinstanceS_BinkMovieStoppedPlayingEvent) {
                BSTSingletonSDMBase_pinstanceS_BinkMovieStoppedPlayingEvent->source.UnregisterSink(sink);
            }
        }
        if (static_cast<bool>((MenuInitData.flags >> 2) & 1)) {
            pMoviePlayer->UnPauseSound();
        }
        if (static_cast<bool>((MenuInitData.flags >> 3) & 1)) {
            pMoviePlayer->UnPauseMusic();
        }
        Main_bGameSystemsShouldUpdate = true;
        BSTSingletonSDMBase_pinstanceS_ControlMap->PopInputContext(UserEvents::kContext_Menu);
        BSTSingletonSDMBase_pinstanceS_ControlMap->PopInputContext(UserEvents::kContext_PlayBinkMenu);
        result = kMessageResult_Handled;
        break;
    default:
        result = IMenu::ProcessMessage(arMessage);
        break;
    }
    return result;
}
}   // namespace ns_PlayBinkMenu_ProcessMessage

// @f4 0x140ba16b0  game/interface/menus/PlayBinkMenu.cpp:140
namespace ns_PlayBinkMenu_AdvanceMovie {
namespace Scaleform {
namespace GFx {
// A value passed between the game and its Scaleform movies (0x20 bytes).  src: PC_PDB_2019 (layout)
class Value {
public:
    enum ValueType {
        VT_Undefined = 0,
        VT_Boolean = 2,
        VT_DisplayObject = 10,
        VTC_ManagedBit = 0x40,
        VTC_TypeMask = 0x8f,
    };

    // The movie side of a managed value.  src: PC_PDB_2019 (class name)
    class ObjectInterface {
    public:
        // src: PC_PDB_2019 (bound names)
        void ObjectRelease(Value* value, void* data);
        bool SetMember(void* data, const char* name, const Value& value, bool isDisplayObject);
    };

    Value(bool value) : pObjectInterface(0), Type(VT_Boolean) { mValue.BValue = value; }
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
    bool SetMember(const char* name, const Value& value)
    {
        return pObjectInterface->SetMember(mValue.pData, name, value, IsDisplayObject());
    }

    ObjectInterface* pObjectInterface;
    ValueType Type;
    union ValueUnion {
        bool BValue;
        void* pData;
    } mValue;
    unsigned __int64 DataAux;
};
}  // namespace GFx
}  // namespace Scaleform

// How long after a button press the movie can be skipped, in milliseconds.  src: PC_PDB_2019 (setting name)
extern SettingT<INISettingCollection> uPlayBinkMenuSkipWindow;

// A playing Bink movie.  src: reasoned (the field the player reads)
struct Movie {
    uint8_t pad00[0x30];
    unsigned int ePlayingState;      // +30
};

// Plays Bink movies.  src: PC_PDB_2019 (class name); layout src: reasoned
class MoviePlayer {
public:
    // Whether a movie is playing.  src: reasoned
    bool IsPlaying() const { return movie && movie->ePlayingState && !paused; }

    virtual ~MoviePlayer();
    uint8_t pad08[0x10];
    Movie* movie;             // +18
    uint8_t pad20[0x21];
    bool paused;                  // +41
};
// The movie player.  src: reasoned
extern MoviePlayer* pMoviePlayer;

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
    virtual void ProcessMessage(void* message);
    // src: PC_PDB_2019 (bound name)
    virtual void AdvanceMovie(float afTimeDelta, unsigned __int64 auiTime);
    uint8_t pad08[0x18];
    Scaleform::GFx::Value menuObj;    // +20
    uint8_t pad40[0xa8];
};

// The menu that plays a Bink movie.  src: PC_PDB_2019 (class name and layout)
class PlayBinkMenu : public IMenu {
public:
    virtual void AdvanceMovie(float afTimeDelta, unsigned __int64 auiTime);

    uint64_t LastAdvanceMovieTime;               // +E8
    uint64_t TimeButtonWasPressed;               // +F0
};

// Advances the movie menu and keeps the time; once the movie is not playing, or the skip window after a button
// press has passed, the press is forgotten and the movie no longer offers to confirm a skip.
// src: PC_PDB_2019 0x140ba16b0
void PlayBinkMenu::AdvanceMovie(float aTimeDelta, unsigned __int64 aTime)
{
    IMenu::AdvanceMovie(aTimeDelta, aTime);
    LastAdvanceMovieTime = aTime;
    MoviePlayer* player = pMoviePlayer;
    bool windowPassed = aTime - TimeButtonWasPressed > uPlayBinkMenuSkipWindow.uValue.u;
    if (!player->IsPlaying() || (TimeButtonWasPressed && windowPassed)) {
        TimeButtonWasPressed = 0;
        Scaleform::GFx::Value allowConfirm(false);
        menuObj.SetMember("allowConfirm", allowConfirm);
    }
}
}   // namespace ns_PlayBinkMenu_AdvanceMovie

// @f4 0x140ba1c20  bsmenu/UIMessageQueue.h:69
namespace ns_UIMessageQueue_AddMessage_nsPlayBinkMenu_InitDataMessage {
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
}   // namespace ns_UIMessageQueue_AddMessage_nsPlayBinkMenu_InitDataMessage

// @f4 0x140ba20c0  bscore/BSTGlobalEvent.h:112
namespace ns_BSTGlobalEvent_EventSource_BinkMovieStoppedPlayingEvent_ctor {
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);
void BSTEventSource_BSTGlobalEvent_KillSDMEvent_RegisterSink(void* manager, void* source);

namespace BSTGlobalEvent {
    struct KillSDMEvent;
    template <class T> class EventSource;
}
struct BinkMovieStoppedPlayingEvent;


struct EventSourceSingleton {
    EventSourceSingleton();

    uint8_t unk08;
};

extern BSTGlobalEvent::EventSource<BinkMovieStoppedPlayingEvent>* BSTSingletonSDMBase_pinstanceS_BinkMovieStoppedPlayingEvent;

struct EventSinkArray {
    EventSinkArray() {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct EventSourceLock {
    EventSourceLock() {
        lock.owningThread = 0;
        lock.lockCount = 0;
    }

    volatile BSSpinLock lock;
};

template <class Event>
struct BSTEventSource {
    BSTEventSource() : notifying(false) {}

    EventSourceLock lock;
    EventSinkArray sinks;
    EventSinkArray pendingRegisters;
    EventSinkArray pendingUnregisters;
    bool notifying;
};

namespace BSTGlobalEvent {
    template <>
    class EventSource<BinkMovieStoppedPlayingEvent> : public EventSourceSingleton, public BSTEventSink<KillSDMEvent>, public BSTEventSource<BinkMovieStoppedPlayingEvent> {
    public:
        EventSource(void* manager);
        virtual ~EventSource();
    };
}

inline EventSourceSingleton::EventSourceSingleton() {
    BSTSingletonSDMBase_pinstanceS_BinkMovieStoppedPlayingEvent = static_cast<BSTGlobalEvent::EventSource<BinkMovieStoppedPlayingEvent>*>(this);
}

// src: RTTI (vtable)
BSTGlobalEvent::EventSource<BinkMovieStoppedPlayingEvent>::EventSource(void* manager) {
    BSTEventSource_BSTGlobalEvent_KillSDMEvent_RegisterSink(manager, this);
}
}   // namespace ns_BSTGlobalEvent_EventSource_BinkMovieStoppedPlayingEvent_ctor

// @f4 0x140ba2720  bsmenu/tmenufactory.h:49
namespace ns_TMenuFactory_PlayBinkMenu_g_pPlayBinkMenuNameA_CreateMenu {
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
class PlayBinkMenu : public IMenu {
public:
    // PlayBinkMenu::PlayBinkMenu(UIMessage&)  // src: modding community (Buffout 4 PDB)
    PlayBinkMenu* PlayBinkMenu_ctor(UIMessage& message);
};

// src: modding community (Buffout 4 PDB)
extern char* g_pPlayBinkMenuName;

// Makes the menu named MenuName.  src: modding community (Buffout 4 PDB)
template <class T, char** MenuName>
class TMenuFactory {
public:
    static IMenu* CreateMenu(UIMessage& message);
};

// Allocates and constructs a PlayBinkMenu.  src: modding community (Buffout 4 PDB)
template <>
IMenu* TMenuFactory<PlayBinkMenu, &g_pPlayBinkMenuName>::CreateMenu(UIMessage& arMessage)
{
    MemoryContextScope context(66);
    void* memory = Scaleform_Memory_pGlobalHeap->Alloc(0x108);  // sizeof(PlayBinkMenu)
    if (memory) {
        return static_cast<PlayBinkMenu*>(memory)->PlayBinkMenu_ctor(arMessage);
    }
    return 0;
}
}   // namespace ns_TMenuFactory_PlayBinkMenu_g_pPlayBinkMenuNameA_CreateMenu

// @f4 0x142a89e10  game/interface/menus/PlayBinkMenu.cpp:103
namespace ns_init_uPlayBinkMenuSkipWindow {
// src: PC_PDB_2019 0x142a89e10: uPlayBinkMenuSkipWindow. One definition, two functions: its dynamic initializer 0x142a89e10 and its atexit
// destructor 0x142bcfad0.
SettingT<INISettingCollection> uPlayBinkMenuSkipWindow("uPlayBinkMenuSkipWindow:Interface", 3000u);
}   // namespace ns_init_uPlayBinkMenuSkipWindow

// @f4 0x142bcfad0
// src: PC_PDB_2019 0x142a89e10: uPlayBinkMenuSkipWindow. One definition, two functions: its dynamic initializer 0x142a89e10 and its atexit
// destructor 0x142bcfad0.
SettingT<INISettingCollection> uPlayBinkMenuSkipWindow("uPlayBinkMenuSkipWindow:Interface", 3000u);
