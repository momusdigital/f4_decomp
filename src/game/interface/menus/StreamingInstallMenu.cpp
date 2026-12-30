// Functions of game/interface/menus/StreamingInstallMenu in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSFixedString.h"
#include "Setting.h"
#include <new>
#include "MemoryManager.h"
#include <intrin.h>
#include "shared/AllocatorStub.h"
#include "shared/ManagedObject.h"
#include "shared/NiPtrElem.h"
#include "shared/NiRefObj.h"
#include "shared/DynamicMemoryManagementPol.h"
#include "shared/MessageData.h"
#include "types/IUIMessageData.h"
#include "types/ControlMap.h"
#include "types/StreamingInstallMenu.h"
#include "enums/UI_MESSAGE_TYPE.h"

// @f4 0x140bc58b0  game/interface/menus/StreamingInstallMenu.cpp:124
namespace ns_StreamingInstallMenu_dtor {
void BSTArray_dtor_CreationClubMenu(char*);
void GameMenuBase_dtor(char*);
extern char StreamingInstallMenu_vftable_SWFToCodeFunctionHandler[];
extern char StreamingInstallMenu_vftable_BSInputEventUser[];

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void StreamingInstallMenu_dtor(char* self)
{
    *reinterpret_cast<char**>(((self + 0x128) - 0x128)) = StreamingInstallMenu_vftable_SWFToCodeFunctionHandler;
    *reinterpret_cast<char**>(((self + 0x128) - 0x118)) = StreamingInstallMenu_vftable_BSInputEventUser;
    BSTArray_dtor_CreationClubMenu((self + 0x128));
    char* value2 = *reinterpret_cast<char**>((self + 0x110));
    if (value2 != 0) {
        char* value3 = *reinterpret_cast<char**>(value2);
        (*reinterpret_cast<void (***)(char*, uint32_t)>(value2))[0](value2, 1);
    }
    char* value6 = *reinterpret_cast<char**>((self + 0x108));
    if (value6 != 0) {
        char* value7 = *reinterpret_cast<char**>(value6);
        (*reinterpret_cast<void (***)(char*, uint32_t)>(value6))[0](value6, 1);
    }
    char* value10 = *reinterpret_cast<char**>((self + 0x100));
    if (value10 != 0) {
        char* value11 = *reinterpret_cast<char**>(value10);
        (*reinterpret_cast<void (***)(char*, uint32_t)>(value10))[0](value10, 1);
    }
    char* value14 = *reinterpret_cast<char**>((self + 0xF8));
    if (value14 != 0) {
        char* value15 = *reinterpret_cast<char**>(value14);
        (*reinterpret_cast<void (***)(char*, uint32_t)>(value14))[0](value14, 1);
    }
    char* value18 = *reinterpret_cast<char**>((self + 0xF0));
    if (value18 != 0) {
        char* value19 = *reinterpret_cast<char**>(value18);
        (*reinterpret_cast<void (***)(char*, uint32_t)>(value18))[0](value18, 1);
    }
    char* value22 = *reinterpret_cast<char**>((self + 0xE8));
    if (value22 != 0) {
        char* value23 = *reinterpret_cast<char**>(value22);
        (*reinterpret_cast<void (***)(char*, uint32_t)>(value22))[0](value22, 1);
    }
    GameMenuBase_dtor(self);
}
}   // namespace ns_StreamingInstallMenu_dtor

// @f4 0x140bc5980  game/interface/menus/StreamingInstallMenu.cpp:347
namespace ns_StreamingInstallMenu_ProcessMessage {
namespace Scaleform {
namespace GFx {
// A value passed between the game and its Scaleform movies (0x20 bytes).  src: PC_PDB_2019 (layout)
class Value {
public:
    enum ValueType {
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
    bool IsDisplayObject() const { return (Type & VTC_TypeMask) == VT_DisplayObject; }
    bool Invoke(const char* name, Value* result, const Value* args, unsigned __int64 argCount)
    {
        return pObjectInterface->Invoke(pData, result, name, args, argCount, IsDisplayObject());
    }
    bool Invoke(const char* name, Value* result = 0) { return Invoke(name, result, 0, 0); }

    ObjectInterface* pObjectInterface;
    unsigned int Type;
    void* pData;
    void* DataAux;
};
}  // namespace GFx
}  // namespace Scaleform

// What a UI message asks of a menu.  src: PC_PDB_2019 (enum name); values src: modding community (CommonLibF4)
enum UI_MESSAGE_TYPE {
    kMessage_Show = 1,
    kMessage_Hide = 3,
    kMessage_UserEvent = 6,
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


// The engine's string.  src: PC_PDB_2019 (class name and layout)
template <class C, int N, class Policy>
class BSStringT {
public:
    // src: PC_PDB_2019 (bound names)
    bool Set(const C* text, unsigned __int64 length);
    BSStringT& operator+=(const C* text);
    const C* c_str() const { return pString ? pString : ""; }

    C* pString;
    uint16_t sLen;
    uint16_t sMaxLen;
};
typedef BSStringT<char, -1, DynamicMemoryManagementPol> BSString;

// A UI message's data of a string, a name and a value.  src: PC_PDB_2019 (class name); layout src: modding community
// (CommonLibF4 BSUIMessageData)
class BSUIMessageData : public IUIMessageData {
public:
    BSString* data;               // +18
    BSFixedString fixedData;      // +20
    union {
        bool b;
        unsigned int u;
        void* p;
    } data2;                      // +28
};

// The game's input contexts.  src: PC_PDB_2019 (namespace name)
namespace UserEvents {
    // src: PC_PDB_2019 (enum name)
    enum INPUT_CONTEXT_ID {
        kContext_Menu = 3,                   // src: reasoned
        kContext_StreamingInstallMenu = 30,  // src: reasoned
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
        static PlaybackSettings Movie_PlaybackSettings_Create(char* name, unsigned char type, char* suffix, unsigned int language);

        uint64_t unknown00[3];
        uint8_t unknownFlag0 : 1;
        uint8_t bLoop : 1;          // src: reasoned
        uint8_t unknownFlag2 : 1;
        uint8_t bSkippable : 1;     // src: reasoned
        uint8_t unknownFlag4 : 1;
        uint8_t unknownFlag5 : 1;
        uint8_t unknownFlag6 : 1;
        uint8_t unknownFlag7 : 1;
        uint8_t pad19[7];
    };
};

// Plays Bink movies.  src: PC_PDB_2019 (class name)
class MoviePlayer {
public:
    // src: PC_PDB_2019 (bound name)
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
    // The file suffixes of the languages.  src: reasoned
    static const char* const BSSysInfoSystemUtility_LanguageStringsA[];
};

// The game's language.  src: PC_PDB_2019 (bound name)
extern SettingT<INISettingCollection> sLanguage;

// The event that starts the install movie, the movie's name and its language suffix, and whether the background
// still shows.  src: reasoned
extern BSFixedString StreamingInstallMenu_MsgThreadHasFinishedPreLoadingVideo;
extern BSString StreamingInstallMenu_VideoToPlay;
extern BSString StreamingInstallMenu_VideoToPlaySuffixToTry;
extern bool StreamingInstallMenu_MovieIsPreLoading;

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
};

// The base of the game's menus.  src: PC_PDB_2019 (class name)
class GameMenuBase : public IMenu {
};

// The menu shown while the game streams its install.  src: PC_PDB_2019 (class name)
class StreamingInstallMenu : public GameMenuBase {
public:
    virtual UI_MESSAGE_RESULTS ProcessMessage(UIMessage& arMessage);
};

// Handles a message to the streaming install menu: its input contexts when it opens or closes, and the event that
// plays the install movie in the game's language and hides the background.
// src: PC_PDB_2019 0x140bc5980
UI_MESSAGE_RESULTS StreamingInstallMenu::ProcessMessage(UIMessage& arMessage)
{
    UI_MESSAGE_RESULTS result = kMessageResult_Handled;
    switch (arMessage.eType) {
    case kMessage_Show:
        BSTSingletonSDMBase_pinstanceS_ControlMap->PopInputContext(UserEvents::kContext_StreamingInstallMenu);
        break;
    case kMessage_Hide:
        BSTSingletonSDMBase_pinstanceS_ControlMap->PopInputContext(UserEvents::kContext_Menu);
        break;
    case kMessage_UserEvent:
        if (arMessage.QData() && static_cast<BSUIMessageData*>(arMessage.QData())->fixedData.pData == StreamingInstallMenu_MsgThreadHasFinishedPreLoadingVideo.pData) {
            BSSystemUtility::QInstance();
            BSSysInfoSystemUtility::QInstance();
            BSSysInfoSystemUtility::LANGUAGE language = BSSysInfoSystemUtility::GetLanguage(sLanguage.uValue.str);
            StreamingInstallMenu_VideoToPlaySuffixToTry.Set("_", 0);
            BSSystemUtility::QInstance();
            BSSysInfoSystemUtility::QInstance();
            StreamingInstallMenu_VideoToPlaySuffixToTry += BSSysInfoSystemUtility::BSSysInfoSystemUtility_LanguageStringsA[language];
            BSSystemUtility::QInstance();
            BSSysInfoSystemUtility::QInstance();
            Movie::PlaybackSettings settings;
            settings = Movie::PlaybackSettings::Movie_PlaybackSettings_Create(const_cast<char*>(StreamingInstallMenu_VideoToPlay.c_str()), 0x30,
                const_cast<char*>(StreamingInstallMenu_VideoToPlaySuffixToTry.c_str()), BSSysInfoSystemUtility::GetEFIGSLanguage(language));
            settings.unknownFlag0 = 1;
            settings.unknownFlag2 = 1;
            settings.unknownFlag6 = 1;
            pMoviePlayer->PlayBackground(settings);
            menuObj.Invoke("HideBackground");
            StreamingInstallMenu_MovieIsPreLoading = false;
        }
        break;
    default:
        result = IMenu::ProcessMessage(arMessage);
        break;
    }
    return result;
}
}   // namespace ns_StreamingInstallMenu_ProcessMessage

// @f4 0x140bc5b70  game/interface/menus/StreamingInstallMenu.cpp:143
namespace ns_StreamingInstallMenu_AdvanceMovie {
struct ObjectInterface;

struct BString {
    char* data;
    uint16_t length;
};

struct Value {
    ObjectInterface* object;
    uint32_t type;
    union {
        uint8_t releaseFlag;
        void* releasePointer;
    };
};

struct StreamingInstallMenu {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    ObjectInterface* MenuObj_pObjectInterface;
    uint32_t MenuObj_Type;
    uint32_t unk2c;
    void* MenuObj_mValue;
    uint64_t MenuObj_DataAux;
    uint64_t pUIMovie;
    uint64_t CustomRendererName;
    uint64_t MenuName;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t ShaderFXObjectsA_pBuffer;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t pFilterHolder__Myptr;
    uint64_t pButtonHintBar_mc;
    uint64_t CachedColorFXInfosA_pBuffer;
    uint64_t unka0;
    uint64_t unka8;
    uint64_t CachedBackgroundFXInfosA_pBuffer;
    uint64_t unkb8;
    uint64_t unkc0;
    uint64_t CachedQuadsLock;
    uint64_t MenuHUDMode_AlignedBuffer;
    uint64_t unkd8;
    uint64_t unke0;
    uint64_t pProgressTextTextbox;
    uint64_t pProgressNumberTextbox;
    uint64_t pProgressPercentCharTextbox;
    uint64_t pFilterHolder;
    uint64_t pLoadingIcon;
    uint64_t pBackgroundScreen;
    uint64_t unk118;
    uint8_t PostIntallationInitialized;
    uint8_t ReadyToStartGame;
};

struct BSGameStreamUtility {
    virtual void unk00();
    virtual void IsChunkInstalled();
    virtual void doInitialize();
    virtual void doDestroy();
    virtual void doGetInstallProgress();
    virtual bool doGetAllGameDataAvailable();
};

struct Movie {
    uint64_t unk00;
    uint64_t pBink;
    uint64_t pTextureSet;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint32_t state;
};

struct MoviePlayer {
    uint64_t unk00;
    uint64_t hMovieLoadingThreadHandle;
    uint64_t hSequenceThreadHandle;
    Movie* currentMovie;
    uint64_t pPausedMovie;
    uint64_t pThreadLoadedMovie;
    uint64_t unk30;
    uint64_t fpThreadLoadCallback;
    uint64_t unk40;
    uint64_t OpenBinkSema_hSemaphore;
    uint8_t bBinkOpenSignaled;
    uint8_t flag51;
};


struct PlaybackSettings {
    void* unk00;
    void* pFilename;
    void* pSuffix;
    uint8_t Options;
};

extern uint8_t StreamingInstallMenu_MovieIsPreLoading;
extern MoviePlayer* pMoviePlayer;
extern const char* BGSMoviePlayer_sIntroSequence_uValue_str;
extern BString StreamingInstallMenu_VideoToPlay;
extern uint16_t StreamingInstallMenu_VideoToPlay_sLen;
extern BString StreamingInstallMenu_VideoToPlaySuffixToTry;
extern const char* sLanguage_uValue_str;
extern const char* BSSysInfoSystemUtility_LanguageStringsA[];
extern char str_empty_15;
extern char str_empty;
extern void* BSTSingletonSDMBase_pinstanceS_UIMessageQueue;

struct GameMenuBase {
    void AdvanceMovie(float elapsed, uint32_t counter);
};

void LocalAdvanceMovie(StreamingInstallMenu* menu, float elapsed, uint32_t counter)
{
    ((GameMenuBase*)menu)->AdvanceMovie(elapsed, counter);
}
void StreamingInstallMenu_UpdateVideoPlaylist(StreamingInstallMenu* menu, float elapsed);
BSGameStreamUtility* BSGameStreamUtility_QInstance();
void Main_StartLoadGameData();
void MoviePlayer_Stop(MoviePlayer* player);
bool Scaleform_GFx_Value_ObjectInterface_Invoke(ObjectInterface* objectInterface, void* context, Value* result, const char* name, const Value* args, uint64_t count, bool flag);
void Scaleform_GFx_Value_ObjectInterface_ObjectRelease(ObjectInterface* objectInterface, Value* value, void* data);
bool BSStringT_char_1_DynamicMemoryManagementPol_Set(BString* string, const char* text, uint64_t length);
void BSSystemUtility_QInstance();
void BSSysInfoSystemUtility_QInstance();
int BSSysInfoSystemUtility_GetLanguage(const char* languageName);
void BSStringT_char_1_DynamicMemoryManagementPol_operator_add_assign(BString* string, const char* suffix);
PlaybackSettings* Movie_PlaybackSettings_Create(MessageData* data, const char* title, uint8_t flags, const char* message, uint32_t count);
void MoviePlayer_ClearPreloaded(MoviePlayer* player);
void MoviePlayer_PlayBackground(MoviePlayer* player, const PlaybackSettings* result);
void* InterfaceStrings_QStreamingInstallMenu();
void UIMessageQueue_AddMessage(void* target, void* value, uint32_t mode);
void MainMenu_OpenMainMenuAfterInstallScreen();

void StreamingInstallMenu_AdvanceMovie(StreamingInstallMenu* menu, float afTimeDelta, uint32_t auiTime)
{
    LocalAdvanceMovie(menu, afTimeDelta, auiTime);
    BSGameStreamUtility* utility = BSGameStreamUtility_QInstance();
    if (!utility->doGetAllGameDataAvailable() || StreamingInstallMenu_MovieIsPreLoading != 0)
        return StreamingInstallMenu_UpdateVideoPlaylist(menu, afTimeDelta);

    if (menu->PostIntallationInitialized == 0)
    {
        Main_StartLoadGameData();
        if (pMoviePlayer)
            MoviePlayer_Stop(pMoviePlayer);

        Scaleform_GFx_Value_ObjectInterface_Invoke(menu->MenuObj_pObjectInterface, menu->MenuObj_mValue, 0, "ShowBackground", 0, 0, (menu->MenuObj_Type & 0x8f) == 0xa);

        Value arg;
        arg.object = 0;
        arg.type = 2;
        arg.releaseFlag = 0;

        Scaleform_GFx_Value_ObjectInterface_Invoke(menu->MenuObj_pObjectInterface, menu->MenuObj_mValue, 0, "SetProgressVisible", &arg, 1, (menu->MenuObj_Type & 0x8f) == 0xa);

        const bool release = ((arg.type >> 6) & 1) != 0;
        menu->PostIntallationInitialized = 1;
        if (release)
            Scaleform_GFx_Value_ObjectInterface_ObjectRelease(arg.object, &arg, arg.releasePointer);
        if (menu->PostIntallationInitialized == 0)
            return;
    }

    Movie* movie = pMoviePlayer->currentMovie;
    bool finished;
    if (movie)
        finished = movie->state == 2;
    else
        finished = false;
    if (!finished)
    {
    if (menu->ReadyToStartGame == 0)
    {
        BSStringT_char_1_DynamicMemoryManagementPol_Set(&StreamingInstallMenu_VideoToPlay, BGSMoviePlayer_sIntroSequence_uValue_str, 0);

        uint32_t textLength;
        if (StreamingInstallMenu_VideoToPlay_sLen == 0xffff)
        {
            char* text = StreamingInstallMenu_VideoToPlay.data;
            textLength = (uint32_t)strlen(text);
        }
        else
        {
            textLength = StreamingInstallMenu_VideoToPlay_sLen;
        }

        if (textLength != 0)
        {
            BSSystemUtility_QInstance();
            BSSysInfoSystemUtility_QInstance();
            int language = BSSysInfoSystemUtility_GetLanguage(sLanguage_uValue_str);
            BSStringT_char_1_DynamicMemoryManagementPol_Set(&StreamingInstallMenu_VideoToPlaySuffixToTry, &str_empty_15, 0);
            BSSystemUtility_QInstance();
            BSSysInfoSystemUtility_QInstance();
            BSStringT_char_1_DynamicMemoryManagementPol_operator_add_assign(&StreamingInstallMenu_VideoToPlaySuffixToTry, BSSysInfoSystemUtility_LanguageStringsA[language]);

            MessageData options;
            PlaybackSettings* result = Movie_PlaybackSettings_Create(&options,
                StreamingInstallMenu_VideoToPlay.data ? StreamingInstallMenu_VideoToPlay.data : &str_empty,
                0x30,
                StreamingInstallMenu_VideoToPlaySuffixToTry.data ? StreamingInstallMenu_VideoToPlaySuffixToTry.data : &str_empty,
                1);

            PlaybackSettings messageResult = *result;
            messageResult.Options |= 4;

            Scaleform_GFx_Value_ObjectInterface_Invoke(menu->MenuObj_pObjectInterface, menu->MenuObj_mValue, 0, "HideBackground", 0, 0, (menu->MenuObj_Type & 0x8f) == 0xa);
            MoviePlayer_ClearPreloaded(pMoviePlayer);
            MoviePlayer_PlayBackground(pMoviePlayer, &messageResult);
        }

        menu->ReadyToStartGame = 1;
    }
    else
    {
        menu->PostIntallationInitialized = 0;
        pMoviePlayer->flag51 = 1;
        void* target = BSTSingletonSDMBase_pinstanceS_UIMessageQueue;
        void* value = InterfaceStrings_QStreamingInstallMenu();
        UIMessageQueue_AddMessage(target, value, UIMT_FORCE_HIDE);
        MainMenu_OpenMainMenuAfterInstallScreen();
    }
    }
}
}   // namespace ns_StreamingInstallMenu_AdvanceMovie

// @f4 0x140bc5e90  game/interface/menus/StreamingInstallMenu.cpp:325
void SWFToCodeFunctionHandler_MapCodeMethodToASFunction(void* target, const char* name, int argument);

// Calls SWFToCodeFunctionHandler_MapCodeMethodToASFunction on target with the name "RequestRefreshInstallProgress" and 0.  src: STRING "RequestRefreshInstallProgress"
void CallRequestRefreshInstallProgress(void* target)
{
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction(target, "RequestRefreshInstallProgress", 0);
}

// @f4 0x140bc5fb0  game/interface/menus/StreamingInstallMenu.cpp:135

extern void* BSTSingletonSDMBase_pinstanceS_UIMessageQueue;

void* InterfaceStrings_QStreamingInstallMenu();
void UIMessageQueue_AddMessage(void*, void*, int);

void StreamingInstallMenu::OpenStreamingInstallMenu()
{
    void* value = BSTSingletonSDMBase_pinstanceS_UIMessageQueue;
    UIMessageQueue_AddMessage(value, InterfaceStrings_QStreamingInstallMenu(), UIMT_SHOW);
}


// @f4 0x140bc5fe0  game/interface/menus/StreamingInstallMenu.cpp:227
namespace ns_StreamingInstallMenu_OnThreadVideoLoaded {
struct BSGameStreamUtility; // src: PDB 1.10.155

struct BSGameStreamUtilityVtbl // src: reasoned
{
    void *pad[5];
    signed char (*doGetAllGameDataAvailable)(BSGameStreamUtility *);
};

struct BSGameStreamUtility // src: PDB 1.10.155
{
    BSGameStreamUtilityVtbl *vtbl;
};

extern BSGameStreamUtility* BSGameStreamUtility_QInstance(void); // BSGameStreamUtility::QInstance // src: PDB 1.10.155
extern const void* InterfaceStrings_QStreamingInstallMenu(void); // InterfaceStrings::QStreamingInstallMenu // src: PDB 1.10.155
extern void BSUIMessageData_SendUIStringMessage(const void*, int, const void*); // BSUIMessageData::SendUIStringMessage // src: PDB 1.10.155
extern void MoviePlayer_Stop(void*); // MoviePlayer::Stop // src: PDB 1.10.155

// Globals from DECLS.txt
extern unsigned char StreamingInstallMenu_MovieIsPreLoading; // StreamingInstallMenu::MovieIsPreLoading // src: PDB 1.10.155
extern unsigned char *StreamingInstallMenu_MsgThreadHasFinishedPreLoadingVideo[]; // StreamingInstallMenu::MsgThreadHasFinishedPreLoadingVideo // src: PDB 1.10.155
extern void *pMoviePlayer; // StreamingInstallMenu::pMoviePlayer // src: PDB 1.10.155

// StreamingInstallMenu::OnThreadVideoLoaded // src: PDB 1.10.155
void __fastcall StreamingInstallMenu_OnThreadVideoLoaded(void)
{
    BSGameStreamUtility *pUtility = BSGameStreamUtility_QInstance();
    if (pUtility->vtbl->doGetAllGameDataAvailable(pUtility))
    {
        StreamingInstallMenu_MovieIsPreLoading = 0;
        if (pMoviePlayer != NULL)
            MoviePlayer_Stop(pMoviePlayer);
    }
    else
    {
        const void *pString = InterfaceStrings_QStreamingInstallMenu();
        BSUIMessageData_SendUIStringMessage(pString, UIMT_USER_EVENT, StreamingInstallMenu_MsgThreadHasFinishedPreLoadingVideo);
    }
}
}   // namespace ns_StreamingInstallMenu_OnThreadVideoLoaded

// @f4 0x140bc63d0  game/interface/menus/StreamingInstallMenu.cpp:389
namespace ns_StreamingInstallMenu_InitializeMovieSources {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager*, uint32_t*) throw();

struct Slot16 {
    void* block;
    uint64_t other;
};

struct SlotArray {
    Slot16* data;
    uint32_t capacity;
    uint32_t pad;
    uint32_t size;
};

struct StreamingInstallMenu {
    char pad[0x128];
    SlotArray RandomMoviePlaylistA;

    void StreamingInstallMenu_InitializeMovieSources();
};

extern void* sStreamInstallVideoPlayList_uValue_str;
extern const char str_empty_32[];
void BSStringUtilities_SplitString_StreamingInstallMenu(void*, const char*, SlotArray*, void*);

void StreamingInstallMenu::StreamingInstallMenu_InitializeMovieSources()
{
    SlotArray* arr = &RandomMoviePlaylistA;
    if (arr->data) {
        uint32_t count = arr->size;
        if (count != 0) {
            Slot16* it = arr->data;
            uint64_t i = count;
            do {
                void* block = it->block;
                if (block) {
                    if (MemoryManager_Instance_uiinitFence != 2)
                        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                    MemoryManager_Instance_cbuffer.Deallocate(block, false);
                    it->block = 0;
                }
                ++it;
                --i;
            } while (i != 0);
        }
        arr->size = 0;
    }
    BSStringUtilities_SplitString_StreamingInstallMenu(sStreamInstallVideoPlayList_uValue_str, str_empty_32, arr, 0);
}
}   // namespace ns_StreamingInstallMenu_InitializeMovieSources

// @f4 0x140bc64a0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_StreamingInstallMenu_lambda_57a8c7e3_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* apList, void* apObject, unsigned int auiValue);

bool StreamingInstallMenu_lambda_57a8c7e3_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_StreamingInstallMenu_lambda_57a8c7e3_operator_call

// @f4 0x140bc6520  bsmain/BSQueuedResourceCollection.h:216
namespace ns_StreamingInstallMenu_lambda_b0f77f72_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* apList, void* apObject, unsigned int auiValue);

bool StreamingInstallMenu_lambda_b0f77f72_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_BSAnimationDBData(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_StreamingInstallMenu_lambda_b0f77f72_operator_call

// @f4 0x140bc65b0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_StreamingInstallMenu_lambda_798da265_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool StreamingInstallMenu_lambda_798da265_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_StreamingInstallMenu_lambda_798da265_operator_call

// @f4 0x140bc65d0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_StreamingInstallMenu_lambda_798da265_helper_func_cdecl {
struct EventSource;
struct EventSink;

extern EventSource* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(EventSource* source, EventSink* sink);

// Hands the sink to the global source; always succeeds.
bool StreamingInstallMenu_lambda_798da265_helper_func_cdecl(EventSink* aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_StreamingInstallMenu_lambda_798da265_helper_func_cdecl

// @f4 0x140bc6620  bsmain/BSQueuedResourceCollection.h:251
namespace ns_StreamingInstallMenu_lambda_71253a6e_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool StreamingInstallMenu_lambda_71253a6e_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_StreamingInstallMenu_lambda_71253a6e_operator_call

// @f4 0x140bc6670  bsmain/BSQueuedResourceCollection.h:251
namespace ns_StreamingInstallMenu_lambda_71253a6e_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool StreamingInstallMenu_lambda_71253a6e_helper_func_cdecl(ManagedObject* const& aHandle)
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
}   // namespace ns_StreamingInstallMenu_lambda_71253a6e_helper_func_cdecl

// @f4 0x140bc6990  bsmenu/components/BSGFxObject.h:91
namespace ns_BSGFxObject_make_unique_ptr_Movie_30 {
struct BSGFxShaderFXTarget {
    virtual void* Destroy(uint32_t flags);
};

struct Holder {
    BSGFxShaderFXTarget* object;

    Holder(BSGFxShaderFXTarget* value) : object(value) {}

    void Replace(const Holder& other)
    {
        if (this != &other) {
            if (other.object != object) {
                if (object)
                    object->Destroy(1);
                object = other.object;
            }
        } else if (other.object) {
            other.object->Destroy(1);
        }
    }
};

extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(void* heap, void* state);
void* MemoryManager_Allocate(void* heap, uint64_t size, uint32_t alignment, bool flag);
BSGFxShaderFXTarget* BSGFxShaderFXTarget_ctor_Movie(void* memory, void* first, void* second);

// Replaces the owned object of a holder with a newly created one.
void BSGFxObject_make_unique_ptr_Movie_30(Holder* arPointer, void* arParam1, void* arParam2)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0xb0, 0, false);
    arPointer->Replace(Holder(memory ? BSGFxShaderFXTarget_ctor_Movie(memory, arParam1, arParam2) : 0));
}
}   // namespace ns_BSGFxObject_make_unique_ptr_Movie_30

// @f4 0x140bc6a50  bsmenu/tmenufactory.h:39
namespace ns_TMenuFactory_StreamingInstallMenu_g_pStreamingInstallMenuNameA_ctor {
struct UI;
struct UIPool;
struct Menu;
struct Registration;
struct Argument;

extern UI* BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;
extern UIPool BSTSingletonSDMOpStaticBuffer_UI_QBuffer_cBuffer;
UI* UI_ctor(UIPool* pool);
Menu* TMenuFactory_CreateMenu_StreamingInstallMenu(Argument* argument);
void UI_RegisterMenu(UI* ui, const char* name, Menu* (*create)(Argument*), Argument* argument);

// Registers the StreamingInstallMenu creator with the UI, creating the UI on first use.  src: STRING "StreamingInstallMenu"
Registration* TMenuFactory_StreamingInstallMenu_g_pStreamingInstallMenuNameA_ctor(Registration* registration, Argument* apfStaticUpdate)
{
    if (!BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer)
        BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer = UI_ctor(&BSTSingletonSDMOpStaticBuffer_UI_QBuffer_cBuffer);
    UI_RegisterMenu(BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer, "StreamingInstallMenu", TMenuFactory_CreateMenu_StreamingInstallMenu, apfStaticUpdate);
    return registration;
}
}   // namespace ns_TMenuFactory_StreamingInstallMenu_g_pStreamingInstallMenuNameA_ctor

// @f4 0x140bc6ac0
namespace ns_StreamingInstallMenu_scalar_deleting_dtor {
extern "C" void StreamingInstallMenu_dtor(void *obj);

extern "C" AllocatorStub *Scaleform_Memory_pGlobalHeap;

struct StreamingInstallMenu
{
    // src: reasoned name - runs the base teardown and then, when the flag asks, returns the block to the global allocator.
    void *StreamingInstallMenu_scalar_deleting_dtor(unsigned int flag);
};

void *StreamingInstallMenu::StreamingInstallMenu_scalar_deleting_dtor(unsigned int flag)
{
    StreamingInstallMenu_dtor(this);

    if (flag & 1)
        Scaleform_Memory_pGlobalHeap->Free(this);

    return this;
}
}   // namespace ns_StreamingInstallMenu_scalar_deleting_dtor

// @f4 0x140bc6b00  bscore/BSTArray.inl:602
namespace ns_BSTArray_Add_StreamingInstallMenu {
struct Tag {};

struct Value
{
    void* unk00;
    uint16_t unk08;
    uint16_t unk0a;
};

struct ValueArray : BSTArrayHeapAllocator, BSTArrayBase
{
};

uint32_t BSTArray_Add_StreamingInstallMenu(ValueArray* array, Value* amValue, Tag)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(array);
    const uint32_t index = array->AddUninitialized(allocator, array->capacity, sizeof(Value));
    Value* slot = static_cast<Value*>(array->data) + index;
    if (slot)
    {
        slot->unk00 = 0;
        slot->unk08 = amValue->unk08;
        slot->unk0a = amValue->unk0a;
        void* oldPointer = amValue->unk00;
        amValue->unk00 = 0;
        slot->unk00 = oldPointer;
        amValue->unk08 = 0;
        amValue->unk0a = 0;
    }
    return index;
}
}   // namespace ns_BSTArray_Add_StreamingInstallMenu

// @f4 0x142a8be00  bsmain/bspointerhandlemanager.h:615
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_StreamingInstallMenu {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_StreamingInstallMenu();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_StreamingInstallMenu() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_StreamingInstallMenu);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_StreamingInstallMenu

// @f4 0x142a8be30  bsmain/bspointerhandlemanager.h:614
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_StreamingInstallMenu()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}

// @f4 0x142a8be40  bsresource/BSResourceEntryDB.h:534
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

// @f4 0x142a8be90  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_StreamingInstallMenu {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_StreamingInstallMenu();

void init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_StreamingInstallMenu()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_StreamingInstallMenu);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_StreamingInstallMenu

// @f4 0x142a8bea0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_StreamingInstallMenu {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_StreamingInstallMenu();

void init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_StreamingInstallMenu()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_StreamingInstallMenu);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_StreamingInstallMenu

// @f4 0x142a8beb0  game/interface/menus/StreamingInstallMenu.cpp:69
namespace ns_init_StreamingInstallMenu_MsgThreadHasFinishedPreLoadingVideo {
class BSFixedString;

extern BSFixedString StreamingInstallMenu_MsgThreadHasFinishedPreLoadingVideo;
extern BSFixedString* BSFixedString_ctor_char(BSFixedString* string, const char* text);
extern int atexit_atonexit(void (*callback)());
extern void atexit_StreamingInstallMenu_MsgThreadHasFinishedPreLoadingVideo();

// src: The initializer's string literal supplies the name.
void InitializeMsgFinishedPreLoadingVideoFixedString()
{
    BSFixedString_ctor_char(&StreamingInstallMenu_MsgThreadHasFinishedPreLoadingVideo, "MsgFinishedPreLoadingVideo");
    atexit_atonexit(atexit_StreamingInstallMenu_MsgThreadHasFinishedPreLoadingVideo);
}
}   // namespace ns_init_StreamingInstallMenu_MsgThreadHasFinishedPreLoadingVideo

// @f4 0x142a8bee0  game/interface/menus/StreamingInstallMenu.cpp:65
namespace ns_init_StreamingInstallMenu_VideoToPlay {
extern unsigned char str_empty[];
extern unsigned char StreamingInstallMenu_VideoToPlay[];
void BSStringT_char_1_DynamicMemoryManagementPol_Set(void*, void*, int);
void atexit_atonexit(void (*)());
void atexit_StreamingInstallMenu_VideoToPlay();

void init_StreamingInstallMenu_VideoToPlay()
{
    BSStringT_char_1_DynamicMemoryManagementPol_Set(StreamingInstallMenu_VideoToPlay, str_empty, 0);
    atexit_atonexit(atexit_StreamingInstallMenu_VideoToPlay);
}
}   // namespace ns_init_StreamingInstallMenu_VideoToPlay

// @f4 0x142a8bf10  game/interface/menus/StreamingInstallMenu.cpp:66
namespace ns_init_StreamingInstallMenu_VideoToPlaySuffixToTry {
extern unsigned char str_empty[];
extern unsigned char StreamingInstallMenu_VideoToPlaySuffixToTry[];
void BSStringT_char_1_DynamicMemoryManagementPol_Set(void*, void*, int);
void atexit_atonexit(void (*)());
void atexit_StreamingInstallMenu_VideoToPlaySuffixToTry();

void init_StreamingInstallMenu_VideoToPlaySuffixToTry()
{
    BSStringT_char_1_DynamicMemoryManagementPol_Set(StreamingInstallMenu_VideoToPlaySuffixToTry, str_empty, 0);
    atexit_atonexit(atexit_StreamingInstallMenu_VideoToPlaySuffixToTry);
}
}   // namespace ns_init_StreamingInstallMenu_VideoToPlaySuffixToTry

// @f4 0x142a8bf40  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_StreamingInstallMenu[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_StreamingInstallMenu()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_StreamingInstallMenu, 0);
}

// @f4 0x142a8bfb0  game/interface/menus/StreamingInstallMenu.cpp:41
namespace ns_init_g_StreamingInstallMenuFactory {
extern void* BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;
extern char BSTSingletonSDMOpStaticBuffer_UI_QBuffer_cBuffer;
void* UI_ctor(const char* registry);
uint64_t UI_RegisterMenu(void* manager, const char* name, void* callback, int flags);
void TMenuFactory_CreateMenu_StreamingInstallMenu();

uint64_t init_g_StreamingInstallMenuFactory()
{
    if (!BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer)
    {
        BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer = UI_ctor(&BSTSingletonSDMOpStaticBuffer_UI_QBuffer_cBuffer);
    }

    return UI_RegisterMenu(BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer, "StreamingInstallMenu", (void*)&TMenuFactory_CreateMenu_StreamingInstallMenu, 0);
}
}   // namespace ns_init_g_StreamingInstallMenuFactory

// @f4 0x142bd0b50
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

// @f4 0x142bd0bb0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_StreamingInstallMenu {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_StreamingInstallMenu()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_StreamingInstallMenu

// @f4 0x142bd0bc0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_StreamingInstallMenu {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_StreamingInstallMenu()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_StreamingInstallMenu

// @f4 0x142bd0bd0
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char StreamingInstallMenu_MsgThreadHasFinishedPreLoadingVideo;
void BSFixedString_dtor(void *object);

void atexit_StreamingInstallMenu_MsgThreadHasFinishedPreLoadingVideo() { BSFixedString_dtor(&StreamingInstallMenu_MsgThreadHasFinishedPreLoadingVideo); }

// @f4 0x142bd0be0
namespace ns_atexit_StreamingInstallMenu_VideoToPlay {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
extern void* StreamingInstallMenu_VideoToPlay;
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void atexit_StreamingInstallMenu_VideoToPlay()
{
    void* rbx = StreamingInstallMenu_VideoToPlay;
    if (rbx != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, rbx, 0);
        StreamingInstallMenu_VideoToPlay = 0;
    }
}
}   // namespace ns_atexit_StreamingInstallMenu_VideoToPlay

// @f4 0x142bd0c40
namespace ns_atexit_StreamingInstallMenu_VideoToPlaySuffixToTry {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
extern void* StreamingInstallMenu_VideoToPlaySuffixToTry;
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void atexit_StreamingInstallMenu_VideoToPlaySuffixToTry()
{
    void* rbx = StreamingInstallMenu_VideoToPlaySuffixToTry;
    if (rbx != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, rbx, 0);
        StreamingInstallMenu_VideoToPlaySuffixToTry = 0;
    }
}
}   // namespace ns_atexit_StreamingInstallMenu_VideoToPlaySuffixToTry
