// Functions of game/interface/menus/MainMenu in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiRefObject.h"
#include "BSTArray.h"
#include <intrin.h>
#include "MemoryManager.h"
#include "BSTEventSource.h"
#include "types/UIMessage.h"
#include "types/MenuOpenCloseEvent.h"
#include "types/BackgroundScreenModel.h"
#include "types/MoviePlayer.h"
#include "types/BSSystemUtility.h"

// @f4 0x14129ff30  game/interface/menus/MainMenu.cpp:1191
namespace ns_MainMenu_ctor {
// Supporting layout and member names: src: PDB 1.10.155
struct NiTexture;
struct UI;

namespace Scaleform {
namespace GFx {
class Value {
public:
    class ObjectInterface;
    enum ValueType {
        VT_Undefined = 0,
        VT_Boolean = 2,
        VT_DisplayObject = 10,
        VTC_Managed = 0x40,
        VTC_TypeMask = 0x8f
    };
    union ValueUnion {
        bool BValue;
        void* pData;
    };

    Value() : pObjectInterface(nullptr), Type(VT_Undefined) {}
    Value(bool value);
    Value(const Value& rhs);
    ~Value();
    Value& operator=(const Value& rhs);
    void Invoke(const char* name, const Value* args = nullptr, size_t count = 0) const;
    bool IsManaged() const { return (Type & VTC_Managed) != 0; }

    ObjectInterface* pObjectInterface;
    ValueType Type;
    ValueUnion mValue;
    uint64_t DataAux;
};
}
}

using Scaleform::GFx::Value;

struct DynamicString {
    char* pString;
    uint16_t sLen;
    uint16_t sMaxLen;
};

struct FixedString260 {
    char pMemberString[260];
    char* pString;
    uint16_t sLen;
    uint16_t sMaxLen;
};

struct VideoList : BSTArrayHeapAllocator, BSTArrayBase {
    VideoList();
    ~VideoList();
};

namespace BSTextureDB {
struct NameContext {
    char cBuff[260];
    const char* pName;
    explicit NameContext(const char* name);
    ~NameContext();
};
}

struct PlaybackSettings {
    unsigned PreferredAudioTrack;
    const char* pFilename;
    const char* pSuffix;
    unsigned char Options;
    enum {
        PRELOAD = 4,
        MUTE_GAME_AUDIO = 16,
        PAUSE_GAME_MUSIC = 32
    };
};



struct NiTexture : NiRefObject {};

struct TexturePtr {
    NiTexture* m_pObject;
    TexturePtr() : m_pObject(nullptr) {}
    ~TexturePtr()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
};

struct BSScaleformExternalTexture {
    NiTexture* spGamebryoTexture;
    unsigned uiRenderTarget;
    const void* TexturePath;
};

struct StartMenuBase {
    StartMenuBase();

    const void* swfHandlerTable;
    unsigned swfRefCount;
    const void* inputEventUserTable;
    bool inputEventEnabled;
    Value MenuObj;
    void* pUIMovie;
    const void* CustomRendererName;
    const void* MenuName;
    unsigned uiMenuFlags;
    unsigned AdvanceWithoutRenderCount;
    bool bPassesTopMenuTest;
    bool bMenuCanBeVisible;
    bool bHasQuadsForCumstomRenderer;
    bool bHasDoneFirstAdvanceMovie;
    unsigned char ucDepthPriority;
    unsigned eInputContext;
    unsigned char menuState[0x1bc];
};

template <class Event>
struct BSTEventSink {
    const void* eventTable;
};


struct UI {
    unsigned char inputReceiver[0x18];
    BSTEventSource<MenuOpenCloseEvent> openCloseEvents;
};

struct DLCSet {
    unsigned char tablePolicy[12];
    unsigned uiSize;
    unsigned uiFree;
    unsigned uiLastFree;
    const void* pTerminator;
    unsigned char allocatorPolicy[8];
    void* pTable;

    void Initialize(const void* terminator)
    {
        uiLastFree = uiFree = uiSize = 0;
        pTable = nullptr;
        pTerminator = terminator;
    }
};

class MainMenu : public StartMenuBase, public BSTEventSink<MenuOpenCloseEvent> {
public:
    explicit MainMenu(const UIMessage&);
    enum {
        MMEC_NO_EXIT = 0,
        kDisablePauseMenu = 0x80,
        kUpdateUsesCursor = 0x400,
        ICI_MAINMENU = 0x18,
        kDLCCount = 7
    };
    unsigned eMainMenuExitCondition;
    DLCSet OwnedDLC;
    uint64_t CreationTime;
    int iQueuedLoadIndex;
    bool bChoseContinue;
    bool bQueueStartNewGame;
    bool bQueueContinueGame;
    bool bCreditScreen;
    bool UserEngaged;
    bool bMainBinkShown;
    bool bAllowSkip;
    bool DebounceMainListPress;
    bool NativeConsolePanelIsOpen;
    bool ShouldDebounceMainListPress;
    BSScaleformExternalTexture GamerIconTexture;
    BSScaleformExternalTexture DLCImageTextures[kDLCCount * 2];
};

extern "C" {
extern const char str_empty[];
extern const char str_empty_15[];
extern const char str_empty_32[];
extern const unsigned char MainMenu_vftable_SWFToCodeFunctionHandler[];
extern const unsigned char MainMenu_vftable_BSInputEventUser[];
extern const unsigned char MainMenu_vftable[];
extern const char str_UpdateBnetStatus[];
extern const char str_SetToSplashScreen[];
extern const char str_Grey[];
extern const char str_Textures_Interface_DLCBannerDLC0_u_s_dds[];
extern const char* const BSSysInfoSystemUtility_LanguageStringsA[];
extern unsigned char BSTScatterTableKernel_deadbeef_uint_BSTSetKeyValuePolicy[];
extern const char* sLanguage_uValue_str;
extern const char* sStreamInstallVideoPlayList_uValue_str;
extern const char* BGSMoviePlayer_sIntroSequence_uValue_str;
extern float BGSMoviePlayer_fChancesToPlayAlternateIntro_uValue_str;
extern bool LoginFunctions_bUpdateCreationClubAvailability;
extern bool LoginFunctions_bCreationClubAvailable;
extern bool nsMainMenu_bInitialLoad;
extern bool MainMenu_bShowIntroBink;
extern const char* sMainMenuMusic_uValue_str;
extern unsigned short uMainMenuMusicAttnmB_uValue_str;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern unsigned MemoryManager_Instance_uiinitFence;
extern UI* BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;
extern BackgroundScreenModel* BSTSingletonSDMBase_pinstanceS_BackgroundScreenModel;
extern unsigned StartMenuBase_DLC_DataVersion;
extern bool nsMainMenu_MenuReadyForInput;
extern unsigned short nsMainMenu_MainMusicAttenuation;
extern bool MainMenu_bNewGameSelected;
extern bool MainMenu_bLoadFromMainMenu;
extern FixedString260 nsMainMenu_strMainMenuMusicFilename;
extern Value LoginFunctions_ManagerObj;
extern MoviePlayer* pMoviePlayer;

void BSStringT_char_260_FixedLengthMemoryManagementPol_operator_add_assign(FixedString260*, const char*);
void BSStringT_char_260_FixedLengthMemoryManagementPol_Set(FixedString260*, const char*, uint32_t);
int BSsprintf_char_uint64(char*, size_t, const char*, ...);
void BSStringT_char_1_DynamicMemoryManagementPol_Set(DynamicString*, const char*, uint32_t);
void BSTEventSource_MenuOpenCloseEvent_RegisterSink(BSTEventSource<MenuOpenCloseEvent>*, BSTEventSink<MenuOpenCloseEvent>*);
void BackgroundScreenModel_Show(BackgroundScreenModel*, bool, bool);
void BSTArray_dtor_CreationClubMenu(VideoList*);
void StartMenuBase_InitializeMovie(StartMenuBase*);
void MainMenu_ShowEngagementPrompt(MainMenu*);
void MainMenu_ShowMenu(MainMenu*);
void BSStringUtilities_Split(const char*, const char*, VideoList&, bool);
BSSystemUtility* BSSystemUtility_QInstance();
void MemoryManager_Deallocate(MemoryManager*, void*, bool);
void MemoryManager_UpdateInitState(MemoryManager*, unsigned*);
void BSTArrayBase_ctor(BSTArrayBase*);
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator*);
unsigned BSRandom_UnsignedInt_uint(unsigned);
float BSRandom_Float0To1();
int BSTextureDB_Demand(const char*, TexturePtr&, bool, bool, unsigned, bool, bool, bool);
bool Scaleform_GFx_Value_ObjectInterface_Invoke(Value::ObjectInterface*, void*, Value*, const char*, const Value*, size_t, bool);
void Scaleform_GFx_Value_ObjectInterface_ObjectAddRef(Value::ObjectInterface*, Value*, void*);
void Scaleform_GFx_Value_ObjectInterface_ObjectRelease(Value::ObjectInterface*, Value*, void*);
void BSScaleformExternalTexture_ctor(BSScaleformExternalTexture*);
void BSScaleformExternalTexture_SetTexture(BSScaleformExternalTexture*, NiTexture*);
PlaybackSettings* Movie_PlaybackSettings_Create(PlaybackSettings*, const char*, unsigned char, const char*, unsigned);
void MoviePlayer_PlayBackground(MoviePlayer*, const PlaybackSettings&);
void BSSysInfoSystemUtility_QInstance();
int BSSysInfoSystemUtility_GetLanguage(const char*);
unsigned BSSysInfoSystemUtility_GetEFIGSLanguage(int);
}

inline Value::Value(bool value) : pObjectInterface(nullptr), Type(VT_Boolean)
{
    mValue.BValue = value;
}

inline Value::Value(const Value& rhs) : pObjectInterface(nullptr), Type(rhs.Type), mValue(rhs.mValue), DataAux(rhs.DataAux)
{
    if (rhs.IsManaged()) {
        pObjectInterface = rhs.pObjectInterface;
        Scaleform_GFx_Value_ObjectInterface_ObjectAddRef(pObjectInterface, this, mValue.pData);
    }
}

inline Value::~Value()
{
    if (IsManaged()) {
        Scaleform_GFx_Value_ObjectInterface_ObjectRelease(pObjectInterface, this, mValue.pData);
        pObjectInterface = nullptr;
    }
    Type = VT_Undefined;
}

inline Value& Value::operator=(const Value& rhs)
{
    if (this != &rhs) {
        if (IsManaged()) {
            Scaleform_GFx_Value_ObjectInterface_ObjectRelease(pObjectInterface, this, mValue.pData);
            pObjectInterface = nullptr;
        }
        Type = rhs.Type;
        mValue = rhs.mValue;
        DataAux = rhs.DataAux;
        if (rhs.IsManaged()) {
            pObjectInterface = rhs.pObjectInterface;
            Scaleform_GFx_Value_ObjectInterface_ObjectAddRef(pObjectInterface, this, mValue.pData);
        }
    }
    return *this;
}

inline void Value::Invoke(const char* name, const Value* args, size_t count) const
{
    Scaleform_GFx_Value_ObjectInterface_Invoke(pObjectInterface, mValue.pData, nullptr, name, args, count,
        (Type & VTC_TypeMask) == VT_DisplayObject);
}

inline VideoList::VideoList()
{
    BSTArrayHeapAllocator_ctor(this);
    BSTArrayBase_ctor(this);
}

inline VideoList::~VideoList()
{
    BSTArray_dtor_CreationClubMenu(this);
}

// src: PC_PDB_2019 0x14129ff30
MainMenu::MainMenu(const UIMessage&)
{
    eMainMenuExitCondition = MMEC_NO_EXIT;
    swfHandlerTable = MainMenu_vftable_SWFToCodeFunctionHandler;
    inputEventUserTable = MainMenu_vftable_BSInputEventUser;
    BSTEventSink<MenuOpenCloseEvent>* sink = this;
    sink->eventTable = MainMenu_vftable;
    OwnedDLC.Initialize(BSTScatterTableKernel_deadbeef_uint_BSTSetKeyValuePolicy);
    CreationTime = 0;
    iQueuedLoadIndex = -1;
    bChoseContinue = false;
    bQueueStartNewGame = false;
    bQueueContinueGame = false;
    bCreditScreen = false;
    UserEngaged = false;
    bMainBinkShown = false;
    bAllowSkip = false;
    DebounceMainListPress = false;
    NativeConsolePanelIsOpen = false;
    ShouldDebounceMainListPress = true;
    BSScaleformExternalTexture* gamerIcon = &GamerIconTexture;
    BSScaleformExternalTexture_ctor(gamerIcon);
    BSScaleformExternalTexture* banner = DLCImageTextures;
    for (int remaining = kDLCCount * 2 - 1; remaining >= 0; --remaining)
        BSScaleformExternalTexture_ctor(banner++);

    MainMenu_bNewGameSelected = false;
    MainMenu_bLoadFromMainMenu = true;
    nsMainMenu_MenuReadyForInput = false;
    BSStringT_char_260_FixedLengthMemoryManagementPol_Set(&nsMainMenu_strMainMenuMusicFilename, sMainMenuMusic_uValue_str, 0);
    nsMainMenu_MainMusicAttenuation = uMainMenuMusicAttnmB_uValue_str;
    uiMenuFlags |= kDisablePauseMenu;
    ucDepthPriority = 14;
    eInputContext = ICI_MAINMENU;
    if (!nsMainMenu_bInitialLoad)
        uiMenuFlags |= kUpdateUsesCursor;
    bAllowSkip = !(nsMainMenu_bInitialLoad && MainMenu_bShowIntroBink && nsMainMenu_bInitialLoad);
    StartMenuBase_InitializeMovie(this);

    Value& menu = MenuObj;
    LoginFunctions_ManagerObj = menu;
    Value args[2];
    args[0] = Value(false);
    args[1] = Value(false);
    LoginFunctions_ManagerObj.Invoke(str_UpdateBnetStatus, args, 2);
    LoginFunctions_bUpdateCreationClubAvailability = true;
    LoginFunctions_bCreationClubAvailable = true;
    if (BSSystemUtility_QInstance()->UserEngaged)
        MainMenu_ShowMenu(this);
    else if (!nsMainMenu_bInitialLoad)
        MainMenu_ShowEngagementPrompt(this);
    else
        menu.Invoke(str_SetToSplashScreen);

    if (MainMenu_bShowIntroBink && nsMainMenu_bInitialLoad) {
        DynamicString videoToPlay;
        videoToPlay.pString = nullptr;
        videoToPlay.sLen = 0;
        videoToPlay.sMaxLen = 0;
        BSStringT_char_1_DynamicMemoryManagementPol_Set(&videoToPlay, BGSMoviePlayer_sIntroSequence_uValue_str, 0);
        const float alternateIntroChance = BGSMoviePlayer_fChancesToPlayAlternateIntro_uValue_str;
        if (!(BSRandom_Float0To1() >= alternateIntroChance)) {
            VideoList alternateVideoA;
            BSStringUtilities_Split(sStreamInstallVideoPlayList_uValue_str, str_empty_32, alternateVideoA, false);
            if (alternateVideoA.size) {
                size_t index = BSRandom_UnsignedInt_uint(alternateVideoA.size);
                const char* path = "";
                const DynamicString* pick = reinterpret_cast<const DynamicString*>(
                    static_cast<const char*>(alternateVideoA.data) + index * sizeof(DynamicString));
                if (pick->pString)
                    path = pick->pString;
                BSStringT_char_1_DynamicMemoryManagementPol_Set(&videoToPlay, path, 0);
            }
        }

        char* videoPath = videoToPlay.pString;
        const uint16_t storedLength = videoToPlay.sLen;
        unsigned length = storedLength == static_cast<uint16_t>(-1)
            ? static_cast<unsigned>(strlen(videoPath))
            : storedLength;
        if (length) {
            BSSystemUtility_QInstance();
            BSSysInfoSystemUtility_QInstance();
            int language = BSSysInfoSystemUtility_GetLanguage(sLanguage_uValue_str);
            FixedString260 suffix;
            suffix.pString = nullptr;
            suffix.sLen = 0;
            suffix.sMaxLen = 0;
            BSStringT_char_260_FixedLengthMemoryManagementPol_Set(&suffix, str_empty_15, 0);
            BSSystemUtility_QInstance();
            BSSysInfoSystemUtility_QInstance();
            BSStringT_char_260_FixedLengthMemoryManagementPol_operator_add_assign(&suffix, BSSysInfoSystemUtility_LanguageStringsA[language]);
            BSSystemUtility_QInstance();
            BSSysInfoSystemUtility_QInstance();
            const char* languageSuffix = suffix.pString ? suffix.pString : "";
            const char* sztexBuf = videoPath ? videoPath : str_empty;
            unsigned audioTrack = BSSysInfoSystemUtility_GetEFIGSLanguage(language);
            PlaybackSettings defaults;
            PlaybackSettings settings = *Movie_PlaybackSettings_Create(&defaults, sztexBuf,
                PlaybackSettings::PAUSE_GAME_MUSIC | PlaybackSettings::MUTE_GAME_AUDIO, languageSuffix, audioTrack);
            settings.Options |= PlaybackSettings::PRELOAD;
            MoviePlayer_PlayBackground(pMoviePlayer, settings);
        }
        MainMenu_bShowIntroBink = false;
        if (videoPath) {
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, videoPath, false);
        }
    }

    BackgroundScreenModel_Show(BSTSingletonSDMBase_pinstanceS_BackgroundScreenModel, true, false);
    BSScaleformExternalTexture_SetTexture(gamerIcon, nullptr);
    if (StartMenuBase_DLC_DataVersion >= 4) {
        TexturePtr sptexture;
        for (unsigned index = 0; index < kDLCCount * 2; ++index) {
            char sztexBuf[260];
            unsigned dlc = index % kDLCCount + 1;
            BSsprintf_char_uint64(sztexBuf, sizeof(sztexBuf), str_Textures_Interface_DLCBannerDLC0_u_s_dds, dlc,
                index > dlc ? str_Grey : "");
            BSTextureDB::NameContext ctx(sztexBuf);
            if (BSTextureDB_Demand(ctx.pName, sptexture, true, false, 0, false, false, true) == 0)
                BSScaleformExternalTexture_SetTexture(&DLCImageTextures[index], sptexture.m_pObject);
        }
    }
    BSTEventSource_MenuOpenCloseEvent_RegisterSink(&BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer->openCloseEvents, sink);
}
}   // namespace ns_MainMenu_ctor
