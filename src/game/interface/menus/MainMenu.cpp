// Functions of game/interface/menus/MainMenu in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include <stdint.h>
#include "BSSpinLock.h"
#include <intrin.h>
#include "Setting.h"
#include <stdio.h>
#include "MemoryManager.h"
#include <vector>
#include <functional>
#include <string.h>
#include <memory>
#include <xutility>
#include "BSFixedString.h"
#include "shared/AllocatorStub.h"
#include "shared/BSISoundCategory.h"
#include "shared/CopyableBlock.h"
#include "shared/HandleOwner.h"
#include "shared/ManagedObject.h"
#include "shared/NiPtrElem.h"
#include "shared/NiRefObj.h"
#include "shared/RefStub.h"
#include "shared/Thunk.h"
#include "TESForm.h"
#include "BSTEventSink.h"
#include "BSScaleformExternalTexture.h"
#include "BSSoundHandle.h"
#include "types/BGSSoundCategory.h"
#include "types/MainMenu.h"
#include "enums/BSEventNotifyControl.h"
#include "enums/BSGraphics.h"
#include "enums/BSPlatform.h"
#include "enums/BSPlatform_BizInt.h"
#include "enums/BSPlatform_Logger.h"
#include "enums/UI_MESSAGE_TYPE.h"
#include "enums/WARNING_TYPES.h"

// @f4 0x14129fe90  bsmain/BSQueuedResourceCollection.h:216
namespace ns_MainMenu_lambda_3917b636_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* apList, void* apObject, unsigned int auiValue);

bool MainMenu_lambda_3917b636_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_NiNode(BSTSingletonSDMBase_pinstanceS_BSModelDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_MainMenu_lambda_3917b636_operator_call

// @f4 0x14129fee0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_MainMenu_lambda_4b841932_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool MainMenu_lambda_4b841932_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_MainMenu_lambda_4b841932_operator_call

// @f4 0x1412a05c0  game/interface/menus/MainMenu.cpp:1338
namespace ns_MainMenu_dtor {
struct MenuResource;
struct MenuResourceBinding
{
    MenuResource* resource;
    void* resourceSource;
    const char* resourceName;
};

struct MenuEventDispatcher;
struct MenuOpenCloseSink
{
    const void* vtable;
};

struct MenuEventRegistry;
struct MenuServices;
struct MenuCatalog;
struct MenuItemTable;

extern const void* MainMenu_vftable_SWFToCodeFunctionHandler;
extern const void* MainMenu_vftable_BSInputEventUser;
extern const void* MainMenu_vftable;
extern const void* BSTEventSink_MenuOpenCloseEvent_vftable;
extern MenuServices* pMoviePlayer;
extern MenuCatalog* BSTSingletonSDMBase_pinstanceS_BackgroundScreenModel;
extern MenuEventRegistry* BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;

void LoginFunctions_Cleanup();
void MoviePlayer_Stop(MenuServices* services);
void AppResourceCaching_Pause();
void BackgroundScreenModel_Hide(MenuCatalog* catalog);
void BSScaleformExternalTexture_SetTexture(MenuResourceBinding* binding, MenuResource* resource);
void BSTEventSource_MenuOpenCloseEvent_UnregisterSink(MenuEventDispatcher* dispatcher, MenuOpenCloseSink* sink);
void BSScaleformExternalTexture_dtor(MenuResourceBinding* binding);
void BSTScatterTableBase_dtor_uint_BSTSetKeyValuePolicy(MenuItemTable* items);

struct MainMenu
{
    const void* vtable;
    void* referenceState;
    const void* inputHandlerVtable;

    MenuOpenCloseSink* OpenCloseSink() { return reinterpret_cast<MenuOpenCloseSink*>(Bytes() + 0x228); }
    MenuItemTable* Items() { return reinterpret_cast<MenuItemTable*>(Bytes() + 0x240); }
    MenuResourceBinding* Bindings() { return reinterpret_cast<MenuResourceBinding*>(Bytes() + 0x280); }

    void MainMenu_dtor();

private:
    char* Bytes() { return reinterpret_cast<char*>(this); }
};

void StartMenuBase_dtor(MainMenu* menu);

void MainMenu::MainMenu_dtor()
{
    vtable = &MainMenu_vftable_SWFToCodeFunctionHandler;
    inputHandlerVtable = &MainMenu_vftable_BSInputEventUser;
    OpenCloseSink()->vtable = &MainMenu_vftable;

    LoginFunctions_Cleanup();
    if (pMoviePlayer)
        MoviePlayer_Stop(pMoviePlayer);
    AppResourceCaching_Pause();
    BackgroundScreenModel_Hide(BSTSingletonSDMBase_pinstanceS_BackgroundScreenModel);

    BSScaleformExternalTexture_SetTexture(Bindings(), 0);
    MenuEventDispatcher* dispatcher =
        reinterpret_cast<MenuEventDispatcher*>(reinterpret_cast<char*>(BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer) + 0x18);
    BSTEventSource_MenuOpenCloseEvent_UnregisterSink(dispatcher, OpenCloseSink());

    const int childBindingCount = 14;
    MenuResourceBinding* binding = Bindings() + 1 + childBindingCount;
    for (int remaining = childBindingCount - 1; remaining >= 0; --remaining)
        BSScaleformExternalTexture_dtor(--binding);

    BSScaleformExternalTexture_dtor(Bindings());
    BSTScatterTableBase_dtor_uint_BSTSetKeyValuePolicy(Items());
    OpenCloseSink()->vtable = &BSTEventSink_MenuOpenCloseEvent_vftable;
    StartMenuBase_dtor(this);
}
}   // namespace ns_MainMenu_dtor

// @f4 0x1412a06c0  game/interface/menus/MainMenu.cpp:1845
void StartMenuBase_MapCodeObjectFunctions();
void SWFToCodeFunctionHandler_MapCodeMethodToASFunction(char*, const char*, uint32_t);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void MainMenu_MapCodeObjectFunctions(char* self)
{
    StartMenuBase_MapCodeObjectFunctions();
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction(self, "ShowCreditMenu", 0x35);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction(self, "ShowChangeUser", 0x36);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction(self, "ShowPlatformHelp", 0x37);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction(self, "IsDLCReady", 0x39);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction(self, "PopulateDLCList", 0x3A);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction(self, "PurchaseDLC", 0x3B);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction(self, "DeleteDLC", 0x3C);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction(self, "ReturnFromDLC", 0x3D);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction(self, "InitLoginObject", 0x3E);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction(self, "CClubBlockedByPermissions", 0x3F);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction(self, "CClubBlockedByBnet", 0x40);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction(self, "ModsBlockedByBnet", 0x41);
}

// @f4 0x1412a0e20  game/interface/menus/MainMenu.cpp:1400
namespace ns_MainMenu_AdvanceMovie {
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
        uint8_t pad19[7];
    };
};

// A movie being played.  src: reasoned (the state at +30)
struct PlayingMovie {
    uint8_t pad00[0x30];
    int state;                      // +30, 2 while it plays
};

// Plays Bink movies.  src: PC_PDB_2019 (class name); layout src: reasoned (the playing movie at +18)
class MoviePlayer {
public:
    // src: PC_PDB_2019 (bound name)
    bool PlayBackground(const Movie::PlaybackSettings& settings);

    uint8_t pad00[0x18];
    PlayingMovie* currentMovie;     // +18
};
// The movie player.  src: reasoned
extern MoviePlayer* pMoviePlayer;

// System information.  src: PC_PDB_2019 (class name); layout src: reasoned (a flag at +E4)
class BSSystemUtility {
public:
    // src: PC_PDB_2019 (bound name)
    static BSSystemUtility& QInstance();
    uint8_t pad00[0xe4];
    bool UserEngaged;                 // +E4
};

// A form's name.  src: PC_PDB_2019 (class name); layout src: reasoned (0x10 bytes)
class TESFullName {
public:
    virtual ~TESFullName();
    const char* fullName;
};
// The game's audio.  src: PC_PDB_2019 (namespace name)
namespace BGSAudio {
    // BGSAudio::QMasterSoundCategory  // src: PC_PDB_2019 0x14082fc20
    BGSSoundCategory* QMasterSoundCategory();
}

// The main menu's music.  src: reasoned
extern BSSoundHandle nsMainMenu_hMainMenuMusicHandle;
// The music's category was set.  src: reasoned
extern bool nsMainMenu_MusicCategoryApplied;

// src: PC_PDB_2019 (bound names)
extern SettingT<INISettingCollection> uMainMenuDelayBeforeAllowSkip;
extern SettingT<INISettingCollection> bTEMPEnableMainMenuBink;
extern SettingT<INISettingCollection> bPlayMainMenuMusic;

// The main menu's music.  src: PC_PDB_2019 (namespace name)
namespace nsMainMenu {
    // src: PC_PDB_2019 (bound name)
    void TriggerMainMenuMusic();
}
// The Bethesda.net login.  src: PC_PDB_2019 (namespace name)
namespace LoginFunctions {
    // src: PC_PDB_2019 (bound name)
    void Update();
}
// The game's main loop.  src: PC_PDB_2019 (class name)
class Main {
public:
    // src: PC_PDB_2019 (bound name)
    static bool GetCanLoad();
};

// The Scaleform callback side of a menu.  src: PC_PDB_2019 (class name and virtual order)
class SWFToCodeFunctionHandler {
public:
    virtual ~SWFToCodeFunctionHandler();
    virtual void Call(void* params);
    virtual void MapCodeObjectFunctions();
};

// A menu.  src: PC_PDB_2019 (class name and virtual order)
class IMenu : public SWFToCodeFunctionHandler {
public:
    virtual void ProcessMessage();
    virtual void AdvanceMovie(float afTimeDelta, unsigned __int64 auiTime);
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

// The base of the game's menus.  src: PC_PDB_2019 (class name)
class GameMenuBase : public IMenu {
};

// The base of the main and pause menus.  src: PC_PDB_2019 (class name and virtual order)
class StartMenuBase : public GameMenuBase {
public:
    virtual void AdvanceMovie(float afTimeDelta, unsigned __int64 auiTime);
    virtual void DoLoadGame(int saveIndex);

    uint8_t pad08[0x218];
    bool GameDataReady;                 // +220, src: reasoned
    uint8_t pad221[7];
};

struct MenuOpenCloseEvent;


// The main menu.  src: PC_PDB_2019 (class name and layout)
class MainMenu : public StartMenuBase, public BSTEventSink<MenuOpenCloseEvent> {
public:
    virtual void AdvanceMovie(float afTimeDelta, unsigned __int64 auiTime);

protected:
    // src: PC_PDB_2019 (bound names)
    void StartNewGame();
    void ContinueLastSavedGame();

private:
    void InvokeSetAllowSkip(bool allowSkip, bool binkPlaying);
    void ShowMenu();

public:
    uint8_t pad230[0x38];
    unsigned __int64 CreationTime;   // +268
    int iQueuedLoadIndex;            // +270
    bool bChoseContinue;             // +274
    bool bQueueStartNewGame;         // +275
    bool bQueueContinueGame;         // +276
    bool bCreditScreen;              // +277
    bool UserEngaged;                // +278
    bool bMainBinkShown;             // +279
    bool bAllowSkip;                 // +27A
};

// Advances the main menu: lets the intro be skipped after a delay, starts the looping background movie and the music,
// then starts a pending load, new game or continue, and sets the music's sound category once.
// src: PC_PDB_2019 0x1412a0e20
void MainMenu::AdvanceMovie(float afTimeDelta, unsigned __int64 auiTime)
{
    StartMenuBase::AdvanceMovie(afTimeDelta, auiTime);
    if (CreationTime == 0) {
        CreationTime = auiTime;
    } else if (!BSSystemUtility::QInstance().UserEngaged && !bAllowSkip
               && auiTime - CreationTime >= uMainMenuDelayBeforeAllowSkip.uValue.u) {
        bAllowSkip = true;
        InvokeSetAllowSkip(true, bMainBinkShown);
    }
    if (bTEMPEnableMainMenuBink.uValue.b
        && !(pMoviePlayer->currentMovie && pMoviePlayer->currentMovie->state == 2) && !bMainBinkShown) {
        Movie::PlaybackSettings settings;
        settings = Movie::PlaybackSettings::Create(("MainMenuLoop.bk2"), 0x30, 0, 1);
        settings.bLoop = 1;
        settings.unknownFlag2 = 1;
        pMoviePlayer->PlayBackground(settings);
        bMainBinkShown = true;
        if (!BSSystemUtility::QInstance().UserEngaged) {
            InvokeSetAllowSkip(true, true);
        }
    }
    if (bMainBinkShown && bPlayMainMenuMusic.uValue.b && !nsMainMenu_hMainMenuMusicHandle.IsValid()) {
        nsMainMenu::TriggerMainMenuMusic();
    }
    LoginFunctions::Update();
    if (Main::GetCanLoad()) {
        if (iQueuedLoadIndex >= 0) {
            DoLoadGame(iQueuedLoadIndex);
            iQueuedLoadIndex = -1;
            ShowMenu();
        } else if (bQueueStartNewGame) {
            bQueueStartNewGame = false;
            StartNewGame();
        } else if (bQueueContinueGame) {
            bQueueContinueGame = false;
            ContinueLastSavedGame();
        }
    }
    if (GameDataReady && !nsMainMenu_MusicCategoryApplied) {
        nsMainMenu_hMainMenuMusicHandle.SetSoundCategory(BGSAudio::QMasterSoundCategory(), 1000);
        nsMainMenu_MusicCategoryApplied = true;
    }
}
}   // namespace ns_MainMenu_AdvanceMovie

// @f4 0x1412a1cb0  game/interface/menus/MainMenu.cpp:2368
namespace ns_MainMenu_OpenMainMenu {
extern "C" uint8_t nsMainMenu_bInitialLoad;
extern "C" uint8_t LoadingMenu_bLoadingToMainMenu_S;
extern "C" void* StartMenuBase_pMenu_S;
extern "C" void* BSTSingletonSDMBase_pinstanceS_UIMessageQueue;
extern "C" void* InterfaceStrings_QMainMenu();
extern "C" void UIMessageQueue_AddMessage(void* a, void* b, uint32_t c);

extern "C" void MainMenu_OpenMainMenu(bool abInitialMainMenu)
{
    nsMainMenu_bInitialLoad = abInitialMainMenu;
    if (StartMenuBase_pMenu_S == nullptr) {
        void* rbx = BSTSingletonSDMBase_pinstanceS_UIMessageQueue;
        void* rax = InterfaceStrings_QMainMenu();
        UIMessageQueue_AddMessage(rbx, rax, UIMT_SHOW);
        LoadingMenu_bLoadingToMainMenu_S = 1;
    }
}
}   // namespace ns_MainMenu_OpenMainMenu

// @f4 0x1412a1d00  game/interface/menus/MainMenu.cpp:2381

extern bool nsMainMenu_bInitialLoad;
extern uint8_t MainMenu_bShowIntroBink;
extern void* BSTSingletonSDMBase_pinstanceS_UIMessageQueue;
extern void* StartMenuBase_pMenu_S;
extern bool LoadingMenu_bLoadingToMainMenu_S;

void* InterfaceStrings_QMainMenu();
void UIMessageQueue_AddMessage(void*, void*, int);

void MainMenu::OpenMainMenuAfterInstallScreen()
{
    nsMainMenu_bInitialLoad = true;
    MainMenu_bShowIntroBink = 0;
    if (StartMenuBase_pMenu_S == 0) {
        void* value = BSTSingletonSDMBase_pinstanceS_UIMessageQueue;
        UIMessageQueue_AddMessage(value, InterfaceStrings_QMainMenu(), UIMT_SHOW);
        LoadingMenu_bLoadingToMainMenu_S = true;
    }
}


// @f4 0x1412a1d60  game/interface/menus/MainMenu.cpp:2541
namespace ns_MainMenu_ProcessEvent {
class BSSystemUtility;
class MainMenu;
namespace BSPlatform {
class BSBethesdaPlatform;
namespace BizInt {
enum ClientTrackingEventType {};
}
}
namespace Scaleform {
namespace GFx {
class Value;
}
}
namespace InterfaceStrings { BSFixedString const & QConsoleNativeUIMenu(); }
namespace InterfaceStrings { BSFixedString const & QCreationClubMenu(); }
uint32_t MainMenu_ProcessEvent(uint8_t *self,uint8_t *a1,uint8_t *a2);
namespace BSPlatform {
class BSBethesdaPlatform {
public:
    void SubmitBizIntClientTrackingEvent(BSPlatform::BizInt::ClientTrackingEventType);
};
}
namespace Scaleform {
namespace GFx {
class Value {
public:
    class ObjectInterface;
    class ObjectInterface {
    public:
        bool Invoke(void *, Scaleform::GFx::Value *, char const *, Scaleform::GFx::Value const *, unsigned __int64, bool);
    };
};
}
}
class BSSystemUtility {
public:
    static BSSystemUtility & QInstance();
    bool GetUserSignedIn() const;
};
class MainMenu {
    friend uint32_t MainMenu_ProcessEvent(uint8_t *self,uint8_t *a1,uint8_t *a2);
public:
    void UpdateDLCList(bool);
protected:
    void ShowGamerTagAndIcon(bool);
    void EnableModManagerMusic(bool);
};

extern uint8_t * sMainMenuMusic_uValue_str;
extern uint16_t uMainMenuMusicFadeTimeMS_uValue_str;
extern uint16_t uMainMenuMusicAttnmB_uValue_str;
extern uint8_t nsMainMenu_hMainMenuMusicHandle;
extern uint8_t * BSTSingletonSDMBase_pinstanceS_BSPlatform;
extern uint8_t nsMainMenu_MusicCategoryApplied;
extern uint16_t nsMainMenu_MainMusicAttenuation;
extern uint8_t nsMainMenu_strMainMenuMusicFilename;
bool BSStringT_char_260_FixedLengthMemoryManagementPol_Set(uint8_t *, char *, uint64_t);

uint32_t MainMenu_ProcessEvent(uint8_t *self,uint8_t *arEvent,uint8_t *a2)
{
    uint8_t MVar1;
    bool v2;
    uint8_t *v3;
    uint8_t *this_00;

    v3 = ((uint8_t *)&(InterfaceStrings::QConsoleNativeUIMenu()));
    if (*(int64_t *)arEvent == *(int64_t *)v3) {
        MVar1 = *(uint8_t *)(arEvent + 8);
        self[0x54] = MVar1;
        if (MVar1 == (uint8_t)0x0) {
            ((MainMenu *)(self + -0x228))->UpdateDLCList(false);
            return Continue;
        }
    }
    else {
        v3 = ((uint8_t *)&(InterfaceStrings::QCreationClubMenu()));
        if (*(int64_t *)arEvent == *(int64_t *)v3) {
            if ((arEvent[8] != (uint8_t)0x0) && (((MainMenu *)(self + -0x228))->EnableModManagerMusic(true), arEvent[8] != (uint8_t)0x0)) {
                return Continue;
            }
            this_00 = ((uint8_t *)&(BSSystemUtility::QInstance()));
            v2 = ((BSSystemUtility *)(this_00))->GetUserSignedIn();
            if (v2) {
                ((MainMenu *)(self + -0x228))->ShowGamerTagAndIcon(true);
                ((Scaleform::GFx::Value::ObjectInterface *)(*(uint8_t **)(self + -0x208)))->Invoke((void *)(*(uint8_t **)(self + -0x1f8)), (Scaleform::GFx::Value *)((uint8_t *)0x0), (char const *)("ReturnToMainState"), (Scaleform::GFx::Value const *)((uint8_t *)0x0), 0, (*(uint32_t *)(self + -0x200) & 0x8f) == 10);
            }
            ((BSSoundHandle *)((uint8_t *)&nsMainMenu_hMainMenuMusicHandle))->FadeOutAndRelease(uMainMenuMusicFadeTimeMS_uValue_str);
            nsMainMenu_MusicCategoryApplied = 0;
            BSStringT_char_260_FixedLengthMemoryManagementPol_Set((uint8_t *)&nsMainMenu_strMainMenuMusicFilename, (char *)(sMainMenuMusic_uValue_str),0);
            nsMainMenu_MainMusicAttenuation = uMainMenuMusicAttnmB_uValue_str;
            ((BSPlatform::BSBethesdaPlatform *)(BSTSingletonSDMBase_pinstanceS_BSPlatform))->SubmitBizIntClientTrackingEvent((BSPlatform::BizInt::ClientTrackingEventType)(0));
        }
    }
    return Continue;
}
}   // namespace ns_MainMenu_ProcessEvent

// @f4 0x1412a1ea0  game/interface/menus/MainMenu.cpp:2571
namespace ns_MainMenu_UpdateDLCList {
struct MovieValue {
    void* data;
    uint32_t type;
    bool NeedsRelease() const { return ((type >> 6) & 1) != 0; }
};

struct MainMenu {
    char pad[0x20];
    void* MenuObj_pObjectInterface;
    uint32_t MenuObj_Type;
    char pad2[4];
    void* MenuObj_mValue;
    void UpdateDLCList(bool flag);
};

union ArgSlot {
    uint8_t flag;
    uint64_t raw;
    uint64_t wide[2];
};

void Scaleform_GFx_Value_ObjectInterface_Invoke(void* movie, void* object, void* unused, const char* name, MovieValue* result, uint64_t argc, bool isBool);
void Scaleform_GFx_Value_ObjectInterface_ObjectRelease(void* data, MovieValue* value, uint64_t arg);

// Calls the "updateDLCList" movie method with the given flag.
void MainMenu::UpdateDLCList(bool aSelectedOnly)
{
    ArgSlot arg;
    arg.flag = aSelectedOnly;
    MovieValue result;
    result.data = 0;
    result.type = 2;
    bool isBool = (MenuObj_Type & 0x8f) == 10;
    Scaleform_GFx_Value_ObjectInterface_Invoke(MenuObj_pObjectInterface, MenuObj_mValue, 0, "updateDLCList", &result, 1, isBool);
    if (result.NeedsRelease()) {
        Scaleform_GFx_Value_ObjectInterface_ObjectRelease(result.data, &result, arg.raw);
    }
}
}   // namespace ns_MainMenu_UpdateDLCList

// @f4 0x1412a2280  game/interface/menus/MainMenu.cpp:2343


extern unsigned __int64 BSTSingletonSDMBase_pinstanceS_UISaveLoadManager;
void AppResourceCaching_Pause();
void Main_DoBeforeNewOrLoad();
void UISaveLoadManager_LoadSavedGame(unsigned __int64, unsigned int);

void MainMenu::DoLoadGame(int auiArg1)
{
	AppResourceCaching_Pause();
	eMainMenuExitCondition = 3;
	Main_DoBeforeNewOrLoad();
	UISaveLoadManager_LoadSavedGame(BSTSingletonSDMBase_pinstanceS_UISaveLoadManager, (unsigned int)auiArg1);
}


// @f4 0x1412a22d0  game/interface/menus/MainMenu.cpp:2455
namespace ns_MainMenu_GetIsMenuReady {
extern uint8_t nsMainMenu_MenuReadyForInput;

uint32_t MainMenu_GetIsMenuReady()
{
    return nsMainMenu_MenuReadyForInput;
}
}   // namespace ns_MainMenu_GetIsMenuReady

// @f4 0x1412a22e0  game/interface/menus/MainMenu.cpp:2313
namespace ns_MainMenu_CreateContinueConfirmation {
void Scaleform_GFx_Value_ObjectInterface_Invoke(char*, char*, uint32_t, const char*, char*, char*, uint8_t);
extern char* StartMenuBase_pMenu_S;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void MainMenu_CreateContinueConfirmation()
{
    char* value1 = StartMenuBase_pMenu_S;
    uint32_t value2 = *reinterpret_cast<uint32_t*>((value1 + 0x28));
    char* value3 = *reinterpret_cast<char**>((value1 + 0x30));
    char* value4 = *reinterpret_cast<char**>((value1 + 0x20));
    uint32_t value5 = value2 & 0x8f;
    bool value6 = value5 == 0xA;
    Scaleform_GFx_Value_ObjectInterface_Invoke(value4, value3, 0, "ConfirmContinue", 0, 0, value6);
}
}   // namespace ns_MainMenu_CreateContinueConfirmation

// @f4 0x1412a2330  game/interface/menus/MainMenu.cpp:2320
namespace ns_MainMenu_ContinueLastSavedGame {
struct MainMenu;

struct MainMenu
{
	char pad00[0x230];
	unsigned int eMainMenuExitCondition;
	char pad234[0x40];
	unsigned char bChoseContinue;
    void ContinueLastSavedGame();
};

extern unsigned __int64 BSTSingletonSDMBase_pinstanceS_UISaveLoadManager;
extern unsigned char Main_bGameSystemsShouldUpdate;
unsigned char UISaveLoadManager_ContinueLastSavedGame(unsigned __int64);
void AppResourceCaching_Pause();
unsigned __int64 Main_DoBeforeNewOrLoad();
unsigned __int64 InterfaceStrings_QRefreshMenu();
unsigned __int64 InterfaceStrings_QMainMenu();
void BSUIMessageData_SendUIStringBoolMessage(unsigned __int64, unsigned int, unsigned __int64, unsigned char);
void UISaveLoadManager_ResetSaveList(unsigned __int64);

void MainMenu::ContinueLastSavedGame()
{
	bChoseContinue = 1;
	unsigned char continueLastSavedGame = UISaveLoadManager_ContinueLastSavedGame(BSTSingletonSDMBase_pinstanceS_UISaveLoadManager);
	if ((unsigned char)continueLastSavedGame)
	{
	eMainMenuExitCondition = 2;
	AppResourceCaching_Pause();
	unsigned __int64 doBeforeNewOrLoad = Main_DoBeforeNewOrLoad();
	unsigned __int64 v0 = doBeforeNewOrLoad;
	Main_bGameSystemsShouldUpdate = 1;
	return;
	}
	unsigned __int64 refreshMenu = InterfaceStrings_QRefreshMenu();
	unsigned __int64 v1 = refreshMenu;
	unsigned __int64 mainMenu = InterfaceStrings_QMainMenu();
	BSUIMessageData_SendUIStringBoolMessage(mainMenu, UIMT_UPDATE, v1, 1);
	UISaveLoadManager_ResetSaveList(BSTSingletonSDMBase_pinstanceS_UISaveLoadManager);
}
}   // namespace ns_MainMenu_ContinueLastSavedGame

// @f4 0x1412a23e0  game/interface/menus/MainMenu.cpp:2265
struct Form {
    uint8_t unk00[0x1a];
    uint8_t type;                   // 0x1a
};

struct Player {
    uint8_t unk000[0xe02];
    uint8_t unkE02Bits0 : 6;
    bool flagged : 1;               // bit 6 of 0xE02
    uint8_t unkE02Bit7 : 1;
};


extern const char* sCharGenQuest_G_uValue_str;
extern const char str_x_2[];
extern uint8_t Main_bGameSystemsShouldUpdate;
extern uint8_t EyeTrackingService_bLookAtCamera;
extern uint8_t MainMenu_bNewGameSelected;
extern void* BSTSingletonSDMBase_pinstanceS_TESDataHandler;
extern Player* pPlayer_2;
extern void* pSaveLoadManager;

void Main_DoBeforeNewOrLoad(MainMenu* screen);
Form* TESForm_GetFormByNumericID(uint32_t formId);
bool TESQuest_EnsureQuestStarted(Form* form, uint8_t* flag, bool option);
bool TESDataHandler_CheckModsLoaded(void* manager, void* unused);
void BGSSaveLoadManager_CreateNewPlayerID(void* object);
void SendHUDMessage_ShowHUD();

void MainMenu::StartNewGame()
{
    Main_DoBeforeNewOrLoad(this);
    Main_bGameSystemsShouldUpdate = 1;
    uint32_t formId = 0;
    sscanf_s(sCharGenQuest_G_uValue_str, str_x_2, &formId);
    Form* form = TESForm_GetFormByNumericID(formId);
    if (form && form->type == 0x50) {
        uint8_t flag = 0;
        if (TESQuest_EnsureQuestStarted(form, &flag, true)) {
            Player* player = pPlayer_2;
            player->flagged = TESDataHandler_CheckModsLoaded(BSTSingletonSDMBase_pinstanceS_TESDataHandler, 0);
            BGSSaveLoadManager_CreateNewPlayerID(pSaveLoadManager);
            SendHUDMessage_ShowHUD();
            eMainMenuExitCondition = 1;
        }
    }
    MainMenu_bNewGameSelected = 1;
    EyeTrackingService_bLookAtCamera = 1;
}

// @f4 0x1412a24d0  game/interface/menus/MainMenu.cpp:1820
namespace ns_MainMenu_ShowGamerTagAndIcon {
void Scaleform_GFx_Value_ObjectInterface_ObjectAddRef(void* pInterface, void* pValue, void* pData);
void Scaleform_GFx_Value_ObjectInterface_ObjectRelease(void* pInterface, void* pValue, void* pData);

// Scaleform::GFx::Value (engine layout): object interface, value type, string/number
// storage and auxiliary data.
class Value
{
public:
    enum ValueType
    {
        kUndefined,
        kNull,
        kBoolean,
        kInt,
        kUInt,
        kNumber,
        kString,
        kStringW,
        kObject,
        kArray,
        kDisplayObject,
        kClosure,
        kOrphanedBit = 1 << 5,
        kManagedBit = 1 << 6,
        kConvertBit = 1 << 7,
        kTypeMask = kConvertBit | 0x0F
    };

    union ValueUnion
    {
        const char* pString;
        void* pStringManaged;
        void* data;
    };

    Value() : pObjectInterface(nullptr), Type(kUndefined) { mValue.data = nullptr; }

    void* pObjectInterface;
    unsigned int Type;
    ValueUnion mValue;
    unsigned __int64 DataAux;
};


class MainMenu
{
public:
    unsigned char reserved00[0x20];
    Value MenuObj;
    unsigned char reserved40[0x240];
    BSScaleformExternalTexture GamerIconTexture;
    unsigned char reserved298[0x150];

protected:
    void ShowGamerTagAndIcon(bool abShow);  // src: PC_PDB_2019 0x1412a24d0
};

struct BSSystemUtility;

struct AutoScrapBuffer
{
    void* pPtr;
};


struct NiTexture
{
    unsigned char reserved[0x38];
    void* pRendererTexture;
};

extern const char str_empty[];
extern const char str_ShowGamerTagAndIcon[];
extern const char* sGamerIconTextureName_uValue_str;
extern unsigned char BSGraphics_gRenderer[];

BSSystemUtility* BSSystemUtility_QInstance();
void MemoryManager_AutoScrapBuffer_ctor(AutoScrapBuffer* buffer);
void MemoryManager_AutoScrapBuffer_dtor(AutoScrapBuffer* buffer);
BSFixedString* BSFixedString_ctor_char(BSFixedString* name, const char* text);
void BSFixedString_dtor(BSFixedString* name);
NiTexture* NiTexture_CreateEmpty(BSFixedString* name, bool a2, bool a3);
void* BSGraphics_Renderer_CreateTextureFromBuffer(void* renderer, int width, int height, const void* pixels, bool a5, bool a6,
                    int usage, int format, bool a9);
void Scaleform_GFx_Value_ObjectInterface_Invoke(void* pInterface, void* pData, void* pResult, const char* pName,
                   const Value* pArgs, unsigned __int64 numArgs, bool isDisplayObject);
void BSScaleformExternalTexture_SetTexture(BSScaleformExternalTexture* texture, NiTexture* source);
void BSSystemUtility_GetUserNameA(BSSystemUtility* utility, char* name, unsigned int capacity);
bool BSSystemUtility_GetUserIcon(BSSystemUtility* utility, AutoScrapBuffer* pixels, int* width, int* height);

void MainMenu::ShowGamerTagAndIcon(bool abShow)
{
    Value GamerTagParams;

    GamerTagParams.mValue.pString = str_empty;
    GamerTagParams.pObjectInterface = nullptr;
    GamerTagParams.Type = Value::kString;
    if (abShow) {
        char cGamerTag[0x100];

        BSSystemUtility_GetUserNameA(BSSystemUtility_QInstance(), cGamerTag, 0x100);

        Value val;
        val.Type = Value::kString;
        val.pObjectInterface = nullptr;
        val.mValue.pString = cGamerTag;

        if (((unsigned char)(GamerTagParams.Type >> 6) & 1) != 0) {
            Scaleform_GFx_Value_ObjectInterface_ObjectRelease(GamerTagParams.pObjectInterface, &GamerTagParams,
                          GamerTagParams.mValue.data);
            GamerTagParams.pObjectInterface = nullptr;
        }
        GamerTagParams.Type = val.Type;
        GamerTagParams.mValue = val.mValue;
        GamerTagParams.DataAux = val.DataAux;
        if (((unsigned char)(val.Type >> 6) & 1) != 0) {
            GamerTagParams.pObjectInterface = val.pObjectInterface;
            Scaleform_GFx_Value_ObjectInterface_ObjectAddRef(GamerTagParams.pObjectInterface, &GamerTagParams,
                          GamerTagParams.mValue.data);
        }
        if (((unsigned char)(val.Type >> 6) & 1) != 0)
            Scaleform_GFx_Value_ObjectInterface_ObjectRelease(val.pObjectInterface, &val, val.mValue.data);

        int width = 0;
        int height = 0;
        AutoScrapBuffer image;
        MemoryManager_AutoScrapBuffer_ctor(&image);
        if (BSSystemUtility_GetUserIcon(BSSystemUtility_QInstance(), &image, &width, &height)) {
            BSFixedString textureName;
            BSFixedString* name = BSFixedString_ctor_char(&textureName, sGamerIconTextureName_uValue_str);
            NiTexture* texture = NiTexture_CreateEmpty(name, false, false);
            BSFixedString_dtor(&textureName);
            texture->pRendererTexture = BSGraphics_Renderer_CreateTextureFromBuffer(
                BSGraphics_gRenderer, width, height, image.pPtr, false, false, BSGraphics::USAGE_DEFAULT, BSGraphics::FORMAT_R8G8B8A8_UNORM, false);
            BSScaleformExternalTexture_SetTexture(&this->GamerIconTexture, texture);
        }
        MemoryManager_AutoScrapBuffer_dtor(&image);
    }

    Scaleform_GFx_Value_ObjectInterface_Invoke(this->MenuObj.pObjectInterface, this->MenuObj.mValue.pStringManaged, nullptr,
                  str_ShowGamerTagAndIcon, &GamerTagParams, 1,
                  (this->MenuObj.Type & Value::kTypeMask) == Value::kDisplayObject);

    if (((unsigned char)(GamerTagParams.Type >> 6) & 1) != 0)
        Scaleform_GFx_Value_ObjectInterface_ObjectRelease(GamerTagParams.pObjectInterface, &GamerTagParams,
                      GamerTagParams.mValue.data);
}
}   // namespace ns_MainMenu_ShowGamerTagAndIcon

// @f4 0x1412a26f0  game/interface/menus/MainMenu.cpp:1491
namespace ns_MainMenu_UserValidatedCB {
char* InterfaceStrings_QMainMenu();
void BSUIMessageData_SendUIStringBoolMessage(char*, uint32_t, char*, uint8_t);
extern char MainMenu_ValidateUserFinishedFS[];

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void MainMenu_UserValidatedCB(bool abOperationResult)
{
    char* result1 = InterfaceStrings_QMainMenu();
    BSUIMessageData_SendUIStringBoolMessage(result1, UIMT_USER_EVENT, MainMenu_ValidateUserFinishedFS, abOperationResult);
}
}   // namespace ns_MainMenu_UserValidatedCB

// @f4 0x1412a2730  game/interface/menus/MainMenu.cpp:1498
namespace ns_MainMenu_LoadSavesCB {
char* InterfaceStrings_QMainMenu();
void BSUIMessageData_SendUIStringBoolMessage(char*, uint32_t, char*, uint8_t);
extern char MainMenu_LoadSaveListFinishedFS[];

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void MainMenu_LoadSavesCB(bool abOperationResult)
{
    char* result1 = InterfaceStrings_QMainMenu();
    BSUIMessageData_SendUIStringBoolMessage(result1, UIMT_USER_EVENT, MainMenu_LoadSaveListFinishedFS, abOperationResult);
}
}   // namespace ns_MainMenu_LoadSavesCB

// @f4 0x1412a2770  game/interface/menus/MainMenu.cpp:2527
namespace ns_MainMenu_SaveSettings_Derived {
void PlayerCharacter_SetDifficultyLevel(char*, uint32_t, uint32_t, uint32_t);
extern char* pPlayer_2;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void MainMenu_SaveSettings_Derived(char* self)
{
    uint8_t value1 = *((self + 0x1FC));
    if (value1 != 0) {
        uint32_t value2 = *reinterpret_cast<uint32_t*>((self + 0x1F8));
        char* value3 = pPlayer_2;
        PlayerCharacter_SetDifficultyLevel(value3, value2, 0, 0);
        uint8_t value5 = *((self + 0x1FC));
        if (value5 != 0) {
            *((self + 0x1FC)) = 0;
        }
    }
}
}   // namespace ns_MainMenu_SaveSettings_Derived

// @f4 0x1412a27c0  game/interface/menus/MainMenu.cpp:2578
namespace ns_MainMenu_EnableModManagerMusic {

struct BSString
{
    uint8_t data[0x10];
};

struct MainMenuMusicPlatform
{
    uint8_t data[0x10];
};

struct LocalMainMenu
{
    uint8_t data[0x1000];
};

extern BSSoundHandle nsMainMenu_hMainMenuMusicHandle;
extern uint16_t uMainMenuMusicFadeTimeMS_uValue_str;
extern uint8_t nsMainMenu_MusicCategoryApplied;
extern BSString nsMainMenu_strMainMenuMusicFilename;
extern uint16_t nsMainMenu_MainMusicAttenuation;
extern uint16_t uModMenuMusicAttnmB_uValue_str;
extern const char* sMainMenuMusic_uValue_str;
extern uint16_t uMainMenuMusicAttnmB_uValue_str;
extern MainMenuMusicPlatform* BSTSingletonSDMBase_pinstanceS_BSPlatform;
extern uint8_t lambda_1472f570_operator_call_helper[];

extern "C" bool BSSoundHandle_FadeOutAndRelease(void* handle, uint16_t sound);
extern "C" uint32_t BSRandom_UnsignedInt_uint_2(uint32_t minValue, uint32_t maxValue);
extern "C" bool BSStringT_char_260_FixedLengthMemoryManagementPol_Set(void* target, const char* value, size_t length);
extern "C" void* BSStringT_char_260_FixedLengthMemoryManagementPol_operator_add_assign(void* target, const char* value);
extern "C" void BSPlatform_BSBethesdaPlatform_SubmitBizIntClientTrackingEvent(void* platform, uint32_t eventType);

class MainMenu
{
public:
    void EnableModManagerMusic(bool abEnable);
};

// src: PC_PDB_2019 0x1412a27c0
void MainMenu::EnableModManagerMusic(bool abEnable)
{
    bool enabled = abEnable;
    BSSoundHandle_FadeOutAndRelease(&nsMainMenu_hMainMenuMusicHandle, uMainMenuMusicFadeTimeMS_uValue_str);
    nsMainMenu_MusicCategoryApplied = 0;
    if (enabled)
    {
        uint32_t index = BSRandom_UnsignedInt_uint_2(0, 13);
        BSStringT_char_260_FixedLengthMemoryManagementPol_Set(&nsMainMenu_strMainMenuMusicFilename, "\\Data\\Music\\", 0);
        switch (index)
        {
        case 0:
            BSStringT_char_260_FixedLengthMemoryManagementPol_operator_add_assign(&nsMainMenu_strMainMenuMusicFilename, "MUS_Explore_Coast_Day_01.xwm");
            break;
        case 1:
            BSStringT_char_260_FixedLengthMemoryManagementPol_operator_add_assign(&nsMainMenu_strMainMenuMusicFilename, "MUS_Explore_Coast_Day_02.xwm");
            break;
        case 2:
            BSStringT_char_260_FixedLengthMemoryManagementPol_operator_add_assign(&nsMainMenu_strMainMenuMusicFilename, "MUS_Explore_Coast_Day_03.xwm");
            break;
        case 3:
            BSStringT_char_260_FixedLengthMemoryManagementPol_operator_add_assign(&nsMainMenu_strMainMenuMusicFilename, "MUS_Explore_Day_01.xwm");
            break;
        case 4:
            BSStringT_char_260_FixedLengthMemoryManagementPol_operator_add_assign(&nsMainMenu_strMainMenuMusicFilename, "MUS_Explore_Day_02.xwm");
            break;
        case 5:
            BSStringT_char_260_FixedLengthMemoryManagementPol_operator_add_assign(&nsMainMenu_strMainMenuMusicFilename, "MUS_Explore_Day_03.xwm");
            break;
        case 6:
            BSStringT_char_260_FixedLengthMemoryManagementPol_operator_add_assign(&nsMainMenu_strMainMenuMusicFilename, "MUS_Explore_Day_04.xwm");
            break;
        case 7:
            BSStringT_char_260_FixedLengthMemoryManagementPol_operator_add_assign(&nsMainMenu_strMainMenuMusicFilename, "MUS_Explore_Foothills_Day_01.xwm");
            break;
        case 8:
            BSStringT_char_260_FixedLengthMemoryManagementPol_operator_add_assign(&nsMainMenu_strMainMenuMusicFilename, "MUS_Explore_Foothills_Day_02.xwm");
            break;
        case 9:
            BSStringT_char_260_FixedLengthMemoryManagementPol_operator_add_assign(&nsMainMenu_strMainMenuMusicFilename, "MUS_Explore_Night_01.xwm");
            break;
        case 10:
            BSStringT_char_260_FixedLengthMemoryManagementPol_operator_add_assign(&nsMainMenu_strMainMenuMusicFilename, "MUS_Explore_Night_02.xwm");
            break;
        case 11:
            BSStringT_char_260_FixedLengthMemoryManagementPol_operator_add_assign(&nsMainMenu_strMainMenuMusicFilename, "MUS_Explore_Urban_Day_01.xwm");
            break;
        case 12:
            BSStringT_char_260_FixedLengthMemoryManagementPol_operator_add_assign(&nsMainMenu_strMainMenuMusicFilename, "MUS_Explore_Urban_Day_02.xwm");
            break;
        case 13:
            BSStringT_char_260_FixedLengthMemoryManagementPol_operator_add_assign(&nsMainMenu_strMainMenuMusicFilename, "MUS_Explore_Urban_Day_03.xwm");
            break;
        }
    }
    else
    {
        BSStringT_char_260_FixedLengthMemoryManagementPol_Set(&nsMainMenu_strMainMenuMusicFilename, sMainMenuMusic_uValue_str, 0);
        uint16_t disabledValue = uMainMenuMusicAttnmB_uValue_str;
        MainMenuMusicPlatform* platform = BSTSingletonSDMBase_pinstanceS_BSPlatform;
        nsMainMenu_MainMusicAttenuation = disabledValue;
        BSPlatform_BSBethesdaPlatform_SubmitBizIntClientTrackingEvent(platform, BSPlatform::BizInt::OpenMainMenu);
        return;
    }
    nsMainMenu_MainMusicAttenuation = uModMenuMusicAttnmB_uValue_str;
}
}   // namespace ns_MainMenu_EnableModManagerMusic

// @f4 0x1412a2940  game/interface/menus/MainMenu.cpp:2181
namespace ns_MainMenu_CheckSaveDevice {
// src: PC_PDB_2019 0x1412a2940 (declaration types; members are read and written at byte offsets)

extern uint64_t BSTSingletonSDMBase_pinstanceS_MessageMenuManager;
extern uint64_t BSTSingletonSDMBase_pinstanceS_UISaveLoadManager;
extern uint64_t pSaveLoadManager;
extern uint8_t str_empty[];
extern uint8_t nsMainMenu_DeviceSelectCallback_vftable[];
extern uint8_t str_SaveGameDeviceError[];
extern uint8_t str_SaveGameOutOfDiskSpace[];
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t MemoryManager_Instance_uiinitFence[];
int32_t UISaveLoadManager_CanSaveOnCurrentDevice(uint8_t*);
uint8_t* MemoryManager_Allocate(uint8_t*, uint64_t, uint32_t, bool);
void BGSSaveLoadManager_ConvertSaveGames(uint8_t*);
void MessageMenuManager_CreateOKMessage(uint8_t*, uint8_t*, uint8_t*, uint8_t*, int32_t, bool);
void MemoryManager_UpdateInitState(uint8_t*, uint8_t*);

bool MainMenu_CheckSaveDevice()
{
    uint8_t* v0;
    int32_t canSaveOnCurrentDevice;
    uint8_t* allocate;
    canSaveOnCurrentDevice = UISaveLoadManager_CanSaveOnCurrentDevice((uint8_t*)BSTSingletonSDMBase_pinstanceS_UISaveLoadManager);
    if (((uint32_t)canSaveOnCurrentDevice == 1)) {
        if ((*(uint32_t*)MemoryManager_Instance_uiinitFence != 2)) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, MemoryManager_Instance_uiinitFence);
        }
        allocate = MemoryManager_Allocate(MemoryManager_Instance_cbuffer, (uint64_t)(0 + 0x10), 0, false);
        if (((uint64_t)allocate != (uint64_t)0)) {
            *(uint32_t*)(allocate + 0x8) = 0;
            *(uint64_t*)(allocate) = (uint64_t)nsMainMenu_DeviceSelectCallback_vftable;
            v0 = allocate;
        } else {
            v0 = 0;
        }
        MessageMenuManager_CreateOKMessage((uint8_t*)BSTSingletonSDMBase_pinstanceS_MessageMenuManager, str_empty, str_SaveGameDeviceError, v0, WARN_SAVELOAD, false);
        return false;
    } else {
        if (((uint32_t)canSaveOnCurrentDevice == 2)) {
            MessageMenuManager_CreateOKMessage((uint8_t*)BSTSingletonSDMBase_pinstanceS_MessageMenuManager, str_empty, str_SaveGameOutOfDiskSpace, 0, WARN_SAVELOAD, false);
        }
        BGSSaveLoadManager_ConvertSaveGames((uint8_t*)pSaveLoadManager);
        return true;
    }
}
}   // namespace ns_MainMenu_CheckSaveDevice

// @f4 0x1412a2a20  game/interface/menus/MainMenu.cpp:2463
namespace ns_MainMenu_RefreshUser {
extern void* BSTSingletonSDMBase_pinstanceS_BSInputDeviceManager;

void MainMenu_lambda_2018f1bf_helper_func_cdecl();
void* BSSystemUtility_QInstance();
void* BSInputDeviceManager_QGamepad(void*);
void BSSystemUtility_DisplaySelectUserDialogAsync(void*, void (*)());
uint8_t BSSystemUtility_SetUserFromController(void*, void*);

void MainMenu_RefreshUser()
{
    if (BSSystemUtility_SetUserFromController(BSSystemUtility_QInstance(), BSInputDeviceManager_QGamepad(BSTSingletonSDMBase_pinstanceS_BSInputDeviceManager)) == 0) {
        BSSystemUtility_DisplaySelectUserDialogAsync(BSSystemUtility_QInstance(), MainMenu_lambda_2018f1bf_helper_func_cdecl);
    }
}
}   // namespace ns_MainMenu_RefreshUser

// @f4 0x1412a2a70  game/interface/menus/MainMenu.cpp:2481
namespace ns_MainMenu_ShowEngagementPrompt {
// src: PC_PDB_2019 0x1412a2a70
extern __declspec(thread) unsigned int etMemContextS; // the calling thread's current memory context
extern bool nsMainMenu_MenuReadyForInput;

struct MemoryContextScope
{
    MemoryContextScope(unsigned int context) : previous(etMemContextS) { etMemContextS = context; }
    ~MemoryContextScope() { etMemContextS = previous; }
    unsigned int previous;
};

namespace Scaleform { namespace GFx {

class Value
{
public:
    enum ValueType { VT_DisplayObject = 10, VT_TypeMask = 0x8F };
    class ObjectInterface
    {
    public:
        bool Invoke(void* pdata, Value* presult, const char* name, const Value* pargs, unsigned __int64 nargs, bool isdobj) throw();
    };
    union ValueUnion { void* pData; };
    ObjectInterface* pObjectInterface;
    unsigned int Type;
    ValueUnion mValue;
    void* DataAux;

    bool IsDisplayObject() const { return (Type & VT_TypeMask) == VT_DisplayObject; }
    bool Invoke(const char* name, Value* presult = 0)
    {
        return pObjectInterface->Invoke(mValue.pData, presult, name, 0, 0, IsDisplayObject());
    }
};

}}

class BSSystemUtility
{
public:
    static BSSystemUtility& QInstance() throw();
    char pad[0xe4];
    bool bShowingEngagementPrompt; // +0xe4
};

class MainMenu
{
public:
    char pad00[0x20];
    Scaleform::GFx::Value MenuObj;   // +0x20
    char pad40[0x27a - 0x40];
    bool bAllowSkip;                 // +0x27a
    char pad27b[2];
    bool bShowingEngagementPrompt;   // +0x27d
private:
    void InvokeSetAllowSkip(bool abAllowSkip, bool abForce) throw();
    void ShowEngagementPrompt();
};

void MainMenu::ShowEngagementPrompt()
{
    MemoryContextScope scope(0x44);
    bShowingEngagementPrompt = true;
    BSSystemUtility::QInstance().bShowingEngagementPrompt = false;
    nsMainMenu_MenuReadyForInput = false;
    MenuObj.Invoke("SetToSplashScreen");
    InvokeSetAllowSkip(bAllowSkip, true);
}
}   // namespace ns_MainMenu_ShowEngagementPrompt

// @f4 0x1412a2d30  shared/tesforms/character/BGSBaseAlias.h:166
// Private stand-in (Q5 debt): object closed through vft slot 6 (0x30).
struct Closable21e {
    virtual void open();
    virtual void close0();
    virtual void sync0();
    virtual void query0();
    virtual void scan0();
    virtual void mark0();
    virtual void close();          // 0x30
};

// Closes the given object when present; the owning cell is untouched.
int MainMenu_lambda_27ab0f2e_operator_call(void* self, Closable21e* target)
{
    if (target != NULL) {
        target->close();
    }
    return 1;
}

// @f4 0x1412a2d60  shared/tesforms/character/BGSBaseAlias.h:166
// Private stand-in (Q5 debt): object closed through vft slot 6 (0x30).
struct Closable221 {
    virtual void open();
    virtual void close0();
    virtual void sync0();
    virtual void query0();
    virtual void scan0();
    virtual void mark0();
    virtual void close();          // 0x30
};

// Closes the object when it exists; always reports success.
int MainMenu_lambda_27ab0f2e_helper_func_cdecl(Closable221* self)
{
    if (self != NULL) {
        self->close();
    }
    return 1;
}

// @f4 0x1412a2d90  game/interface/menus/MainMenu.cpp:275
namespace ns_nsMainMenu_ApplyMainMenuMusicCategory {
extern "C" void* BGSAudio_QMasterSoundCategory();
extern "C" void BSSoundHandle_SetSoundCategory(void* a, void* b, uint32_t c);
extern "C" char nsMainMenu_hMainMenuMusicHandle;
extern "C" uint8_t nsMainMenu_MusicCategoryApplied;

extern "C" void nsMainMenu_ApplyMainMenuMusicCategory()
{
    void* p = BGSAudio_QMasterSoundCategory();
    void* rdx = (p != nullptr) ? (reinterpret_cast<uint8_t*>(p) + 0x30) : nullptr;
    BSSoundHandle_SetSoundCategory(&nsMainMenu_hMainMenuMusicHandle, rdx, 0x3E8);
    nsMainMenu_MusicCategoryApplied = 1;
}
}   // namespace ns_nsMainMenu_ApplyMainMenuMusicCategory

// @f4 0x1412a2dd0  game/interface/menus/MainMenu.cpp:438
namespace ns_LoginFunctions_BeginLogin {
namespace Scaleform
{
	namespace GFx
	{
		class Value  // src: RTTI
		{
		public:
			class ObjectInterface  // src: RTTI
			{
			public:
				bool Invoke(void* a_data, Value* a_result, const char* a_name, const Value* a_args, uint64_t a_numArgs, bool a_isDisplayObject);
			};

			bool IsDisplayObject() const { return (type & 0x8F) == 10; }

			bool Invoke(const char* a_name)
			{
				return objectInterface->Invoke(data, 0, a_name, 0, 0, IsDisplayObject());
			}

			ObjectInterface* objectInterface;  // 00
			uint32_t         type;             // 08
			uint32_t         pad0C;            // 0C
			void*            data;             // 10
		};
	}
}

namespace BSPlatform
{
	enum BNetResult
	{
	};

	class BSBethesdaPlatform  // src: RTTI
	{
	public:
		bool IsLoggedIn(bool a_check) const;
		BNetResult Logout();
	};
}

class BSSystemUtility  // src: RTTI
{
public:
	static BSSystemUtility& QInstance();
	void AuthenticateUser();

	uint8_t unk00[0xA8];
	void    (*authCallback)(int32_t a_result);  // A8
};

namespace LoginFunctions
{
	void ShowSpinnerText(const char* a_text);
	void SteamAuthLoginCallback(int32_t a_result);
}

extern BSPlatform::BSBethesdaPlatform* BSTSingletonSDMBase_pinstanceS_BSPlatform;
extern Scaleform::GFx::Value LoginFunctions_ManagerObj;  // login menu movie root
extern bool LoginFunctions_bNeedEula;
extern bool LoginFunctions_bLoginNeedsLink;
extern bool LoginFunctions_bHasOpenedLogin;

void LoginFunctions_BeginLogin()
{
	LoginFunctions_bNeedEula = false;
	LoginFunctions_bLoginNeedsLink = true;
	LoginFunctions_bHasOpenedLogin = true;
	if (BSTSingletonSDMBase_pinstanceS_BSPlatform->IsLoggedIn(true)) {
		LoginFunctions_ManagerObj.Invoke("OnLoginSuccess");
	} else {
		LoginFunctions_ManagerObj.Invoke("EnterLoginState");
		BSTSingletonSDMBase_pinstanceS_BSPlatform->Logout();
		LoginFunctions::ShowSpinnerText("$Logging you in...");
		BSSystemUtility::QInstance().authCallback = LoginFunctions::SteamAuthLoginCallback;
		BSSystemUtility::QInstance().AuthenticateUser();
	}
}
}   // namespace ns_LoginFunctions_BeginLogin

// @f4 0x1412a2eb0  game/interface/menus/MainMenu.cpp:455
namespace ns_LoginFunctions_PopulateEmailCallback {
void LoginFunctions_PopulateEmail(void*, void*, void*);
void LoginFunctions_RequestEulaDocs();

void LoginFunctions_PopulateEmailCallback(int aeResult, void* auiRequestId, void* apString1)
{
    if (aeResult == BSPlatform::BNET_SUCCESS)
    {
        LoginFunctions_PopulateEmail(apString1, auiRequestId, apString1);
    }
    LoginFunctions_RequestEulaDocs();
}
}   // namespace ns_LoginFunctions_PopulateEmailCallback

// @f4 0x1412a2ed0  game/interface/menus/MainMenu.cpp:466
namespace ns_LoginFunctions_PopulateEmail {
// src: PC_PDB_2019 0x1412a2ed0
// LoginFunctions::PopulateEmail(char const* apEmail)

struct NameParts {
    uint16_t length;
    uint16_t flags;
};

struct ParsedName {
    char* text;
    union {
        uint32_t packed;
        NameParts parts;
    };
};

struct Value {
    void* first;
    uint32_t flags;
    void* third;
};

union ShiftedFlags {
    uint32_t value;
    uint8_t bytes[4];
};

struct ObjectInterface {
    uint64_t unk00;
    void* handler;
};

extern char str_empty;
extern char* LoginFunctions_strDefaultEmail;
extern uint16_t LoginFunctions_strDefaultEmail_sLen;
extern uint16_t LoginFunctions_strDefaultEmail_sMaxLen;
extern ObjectInterface* LoginFunctions_LoginObj;
extern uint32_t LoginFunctions_LoginObj_Type;
extern void* LoginFunctions_LoginObj_mValue_IValue;
extern uint8_t MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void BSStringT_char_1_DynamicMemoryManagementPol_Set(ParsedName* output, void const* input, bool flag);
void MemoryManager_UpdateInitState(void* allocator, int* lockState);
void MemoryManager_Deallocate(void* allocator, void* block, bool aligned);
void UIUtils_CreateManagedString(void* handler, Value* result, const char* name);
void Scaleform_GFx_Value_ObjectInterface_SetMember(ObjectInterface* context, void* data, const char* defaultName, Value* result, bool isDefault);
void Scaleform_GFx_Value_ObjectInterface_ObjectRelease(void* first, Value* result, void* third);

namespace LoginFunctions {
void PopulateEmail(char const* apEmail)
{
    ParsedName parsed;
    parsed.text = nullptr;
    parsed.packed = 0;

    BSStringT_char_1_DynamicMemoryManagementPol_Set(&parsed, apEmail, false);

    uint16_t first = parsed.parts.length;
    char* previous = LoginFunctions_strDefaultEmail;
    char* text = parsed.text;
    LoginFunctions_strDefaultEmail = text;
    LoginFunctions_strDefaultEmail_sLen = first;
    uint16_t second = parsed.parts.flags;
    LoginFunctions_strDefaultEmail_sMaxLen = second;

    if (previous != nullptr)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, previous, false);
    }

    Value tempVal;
    tempVal.first = nullptr;
    tempVal.flags = 0;

    UIUtils_CreateManagedString(LoginFunctions_LoginObj->handler, &tempVal,
                  LoginFunctions_strDefaultEmail != nullptr ? LoginFunctions_strDefaultEmail : &str_empty);

    Scaleform_GFx_Value_ObjectInterface_SetMember(LoginFunctions_LoginObj, LoginFunctions_LoginObj_mValue_IValue, "DefaultEmail", &tempVal, (LoginFunctions_LoginObj_Type & 0x8f) == 0xa);

    ShiftedFlags shifted;
    shifted.value = tempVal.flags >> 6;
    if ((shifted.bytes[0] & 1) != 0)
        Scaleform_GFx_Value_ObjectInterface_ObjectRelease(tempVal.first, &tempVal, tempVal.third);
}
}
}   // namespace ns_LoginFunctions_PopulateEmail

// @f4 0x1412a2ff0  game/interface/menus/MainMenu.cpp:496
namespace ns_LoginFunctions_OnLoginFinished {
extern void* LoginFunctions_ManagerObj;
extern uint32_t LoginFunctions_ManagerObj_Type;
extern void* LoginFunctions_ManagerObj_mValue_IValue;

void Scaleform_GFx_Value_ObjectInterface_Invoke(void*, void*, int, const char*, int64_t, int64_t, bool);

void LoginFunctions_OnLoginFinished()
{
    Scaleform_GFx_Value_ObjectInterface_Invoke(LoginFunctions_ManagerObj, LoginFunctions_ManagerObj_mValue_IValue, 0, "OnLoginSuccess", 0, 0, (LoginFunctions_ManagerObj_Type & 143) == 10);
}
}   // namespace ns_LoginFunctions_OnLoginFinished

// @f4 0x1412a3040  game/interface/menus/MainMenu.cpp:475
extern "C" void* BSTSingletonSDMBase_pinstanceS_BSPlatform;
extern "C" void BSPlatform_BSBethesdaPlatform_Logout(void* self);
extern "C" void LoginFunctions_ShowSpinnerText(const char* text);
extern "C" void* BSSystemUtility_QInstance();
extern "C" void LoginFunctions_SteamAuthLoginCallback();
extern "C" void BSSystemUtility_AuthenticateUser(void* self);

extern "C" void LoginFunctions_DoLinkedLogin()
{
    BSPlatform_BSBethesdaPlatform_Logout(BSTSingletonSDMBase_pinstanceS_BSPlatform);
    LoginFunctions_ShowSpinnerText("$Logging you in...");
    void* obj = BSSystemUtility_QInstance();
    *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(obj) + 0xA8) = &LoginFunctions_SteamAuthLoginCallback;
    void* obj2 = BSSystemUtility_QInstance();
    BSSystemUtility_AuthenticateUser(obj2);
}

// @f4 0x1412a3090  game/interface/menus/MainMenu.cpp:502
namespace ns_LoginFunctions_LinkedLoginCallback {
extern int LoginFunctions_ManagerObj_Type;
extern void* LoginFunctions_ManagerObj_mValue_IValue;
extern void* LoginFunctions_ManagerObj;
extern uint8_t LoginFunctions_bIsAccountLinked;
extern uint8_t LoginFunctions_bAutoAcceptEula;
extern uint8_t LoginFunctions_bDoUnamePassLoginAfterEula;
extern void* sBNetDeveloperEmail_uValue_str;

void Scaleform_GFx_Value_ObjectInterface_Invoke(void* a, void* b, int c, const char* name, void* d, void* e, uint8_t f);
void LoginFunctions_RequestEulaDocs();
void LoginFunctions_ReturnToLoginAfterFailure();
void LoginFunctions_PopulateEmail(void* a);

void LoginFunctions_LinkedLoginCallback(int aeResult)
{
    if (aeResult == BSPlatform::BNET_SUCCESS)
    {
        int flags = LoginFunctions_ManagerObj_Type;
        void* arg2 = LoginFunctions_ManagerObj_mValue_IValue;
        void* arg1 = LoginFunctions_ManagerObj;
        uint8_t match = (flags & 0x8f) == 0xa;
        LoginFunctions_bIsAccountLinked = 1;
        Scaleform_GFx_Value_ObjectInterface_Invoke(arg1, arg2, 0, "OnLoginSuccess", 0, 0, match);
        return;
    }

    if (aeResult == BSPlatform::BNET_UNACCEPTED_LEGAL_DOCUMENT)
    {
        LoginFunctions_bAutoAcceptEula = 0;
        LoginFunctions_bDoUnamePassLoginAfterEula = 0;
        LoginFunctions_RequestEulaDocs();
        return;
    }

    unsigned int diff = (unsigned int)(aeResult - 0x6b);
    if (diff > 1)
    {
        LoginFunctions_ReturnToLoginAfterFailure();
        return;
    }

    void* arg = sBNetDeveloperEmail_uValue_str;
    LoginFunctions_bAutoAcceptEula = 1;
    LoginFunctions_bIsAccountLinked = 0;
    LoginFunctions_PopulateEmail(arg);
    LoginFunctions_RequestEulaDocs();
}
}   // namespace ns_LoginFunctions_LinkedLoginCallback

// @f4 0x1412a32e0  game/interface/menus/MainMenu.cpp:588
namespace ns_LoginFunctions_SteamAuthLinkCallback {
extern "C" void* BSSystemUtility_QInstance();
extern "C" void BSPlatform_BSBethesdaPlatform_LinkSteamAsync(void* owner, void* result, uint64_t value, void* callback);
extern "C" void Scaleform_GFx_Value_ObjectInterface_Invoke(void* context, void* source, uint64_t mode, const char* action, void* args, uint64_t count, bool flag);
extern "C" void Scaleform_GFx_Value_ObjectInterface_ObjectRelease(void* object, void* arg, void* name);

extern void* BSTSingletonSDMBase_pinstanceS_BSPlatform;
extern uint8_t LoginFunctions_bLoginNeedsLink;
extern void* LoginFunctions_LoginObj;
extern void* LoginFunctions_LoginObj_mValue_IValue;
extern uint32_t LoginFunctions_LoginObj_Type;
extern uint8_t std_Func_impl_vftable_Callable_fun_BSPlatform;
extern uint8_t LoginFunctions_FirstPartyLinkCallback_address;
extern char str_FAILED_TO_LINK_TO_STEAM[];
extern char str_ShowLoginScreen[];

struct AuthResult
{
    uint8_t valid;
};

struct AuthProviderVtable
{
    void* unk00;
    void (__fastcall *GetAuth)(void* provider, AuthResult** result, uint64_t* size);
};

struct AuthProvider
{
    AuthProviderVtable* vtable;
};

struct AuthCallback
{
    void* unk00;
    void* unk08;
    uint64_t unk10;
    AuthCallback* unk18;
};

struct LogArg
{
    void* unk00;
    uint32_t unk08;
    uint32_t unk0c;
    void* unk10;
    void* unk18;
};

union Storage
{
    AuthCallback callback;
    LogArg args[2];
};

class LoginFunctions
{
public:
    static void SteamAuthLinkCallback(int __formal);
};

// src: PC_PDB_2019 0x1412a32e0
void LoginFunctions::SteamAuthLinkCallback(int)
{
    Storage storage;
    AuthProvider* provider = (AuthProvider*)BSSystemUtility_QInstance();
    AuthResult* strAuthID;
    uint64_t AuthIDSize;

    provider->vtable->GetAuth(provider, &strAuthID, &AuthIDSize);

    if (strAuthID && strAuthID->valid)
    {
        storage.callback.unk00 = &std_Func_impl_vftable_Callable_fun_BSPlatform;
        storage.callback.unk08 = &LoginFunctions_FirstPartyLinkCallback_address;
        storage.callback.unk18 = &storage.callback;
        BSPlatform_BSBethesdaPlatform_LinkSteamAsync(BSTSingletonSDMBase_pinstanceS_BSPlatform, strAuthID, AuthIDSize, &storage.callback);
        return;
    }

    if (!LoginFunctions_bLoginNeedsLink)
        return;

    LogArg* args = storage.args;
    args[1].unk10 = str_FAILED_TO_LINK_TO_STEAM;
    args[1].unk18 = args[0].unk18;
    bool flag = (LoginFunctions_LoginObj_Type & 0x8f) == 0xa;
    args[1].unk08 = 6;
    args[0].unk00 = 0;
    args[0].unk08 = 0;
    args[1].unk00 = 0;

    Scaleform_GFx_Value_ObjectInterface_Invoke(LoginFunctions_LoginObj, LoginFunctions_LoginObj_mValue_IValue, 0, str_ShowLoginScreen, args, 2, flag);

    LogArg* current = args + 2;
    int count = 1;
    do
    {
        uint32_t bits = current[-1].unk08;
        --current;
        if ((uint8_t)(bits >> 6) & 1)
        {
            Scaleform_GFx_Value_ObjectInterface_ObjectRelease(current->unk00, current, current->unk10);
            current->unk00 = 0;
        }
        current->unk08 = 0;
        --count;
    } while (count >= 0);
}
}   // namespace ns_LoginFunctions_SteamAuthLinkCallback

// @f4 0x1412a3450  game/interface/menus/MainMenu.cpp:701
namespace ns_LoginFunctions_MessageOfTheDayCallback {
struct MovieContext;

struct MovieObjectInterface {
    const void* dispatch;
    MovieContext* context;
};

struct MovieValue {
    MovieObjectInterface* interface;
    uint32_t type;
    void* data;

    MovieValue() : interface(nullptr), type(0) {}
};

extern MovieValue LoginFunctions_ManagerObj;

void UIUtils_CreateManagedString(MovieContext*, MovieValue*);
bool Scaleform_GFx_Value_ObjectInterface_Invoke(MovieObjectInterface*, void*, MovieValue*, const char*,
                   const MovieValue*, size_t, bool);
void Scaleform_GFx_Value_ObjectInterface_ObjectRelease(MovieObjectInterface*, MovieValue*, void*);

void LoginFunctions_MessageOfTheDayCallback(int32_t aeResult)
{
    if (aeResult == BSPlatform::BNET_SUCCESS && ((LoginFunctions_ManagerObj.type & 0x8fu) - 8u) <= 3u) {
        MovieValue arg;
        UIUtils_CreateManagedString(LoginFunctions_ManagerObj.interface->context, &arg);
        Scaleform_GFx_Value_ObjectInterface_Invoke(LoginFunctions_ManagerObj.interface, LoginFunctions_ManagerObj.data, nullptr,
                       "SetMotd", &arg, 1, (LoginFunctions_ManagerObj.type & 0x8f) == 10);

        if (static_cast<uint8_t>(arg.type >> 6) & 1) {
            Scaleform_GFx_Value_ObjectInterface_ObjectRelease(arg.interface, &arg, arg.data);
        }
    }
}
}   // namespace ns_LoginFunctions_MessageOfTheDayCallback

// @f4 0x1412a3510  game/interface/menus/MainMenu.cpp:715
namespace ns_LoginFunctions_GetMessageOfTheDay {
extern "C" void* BSTSingletonSDMBase_pinstanceS_BSPlatform;
extern "C" void* std_Func_impl_vftable_Callable_fun_char;
extern "C" void LoginFunctions_MessageOfTheDayCallback();
extern "C" void BSPlatform_BSBethesdaPlatform_GetMOTDAsync(void* self, void* func);

struct FuncImpl {
    void* vtable;
    void* callable;
    uint64_t unk10;
    void* self;
};

extern "C" void LoginFunctions_GetMessageOfTheDay()
{
    void* self = BSTSingletonSDMBase_pinstanceS_BSPlatform;
    FuncImpl impl;
    impl.vtable = &std_Func_impl_vftable_Callable_fun_char;
    impl.callable = &LoginFunctions_MessageOfTheDayCallback;
    impl.self = &impl;
    BSPlatform_BSBethesdaPlatform_GetMOTDAsync(self, &impl);
}
}   // namespace ns_LoginFunctions_GetMessageOfTheDay

// @f4 0x1412a3560  game/interface/menus/MainMenu.cpp:740
namespace ns_LoginFunctions_GetBnetServerStatus {
void BSPlatform_BSBethesdaPlatform_GetExternalServerStatusAsync(char*, void*);
extern char LoginFunctions_BnetServerStatusCallback[];
extern char std_Func_impl_vftable_Callable_fun_BSExternalServerStatusInfo[];
extern char* BSTSingletonSDMBase_pinstanceS_BSPlatform;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void LoginFunctions_GetBnetServerStatus()
{
    struct Local20 {
        char* f0;
        char* f8;
        uint64_t unused10;
        void* f18;
    };
    Local20 out1;
    char* value1 = BSTSingletonSDMBase_pinstanceS_BSPlatform;
    out1.f0 = std_Func_impl_vftable_Callable_fun_BSExternalServerStatusInfo;
    out1.f8 = LoginFunctions_BnetServerStatusCallback;
    out1.f18 = &out1;
    BSPlatform_BSBethesdaPlatform_GetExternalServerStatusAsync(value1, &out1);
}
}   // namespace ns_LoginFunctions_GetBnetServerStatus

// @f4 0x1412a35b0  game/interface/menus/MainMenu.cpp:679
namespace ns_LoginFunctions_BasicAuthCallback {
void BSPlatform_BSBethesdaPlatform_GetMOTDAsync(char*, void*);
void BSPlatform_BSBethesdaPlatform_GetExternalServerStatusAsync(char*, void*);
extern char LoginFunctions_MessageOfTheDayCallback_address[];
extern char LoginFunctions_BnetServerStatusCallback[];
extern char std_Func_impl_vftable_Callable_fun_char[];
extern char std_Func_impl_vftable_Callable_fun_BSExternalServerStatusInfo[];
extern char* BSTSingletonSDMBase_pinstanceS_BSPlatform;
extern uint32_t LoginFunctions_iAuthResult;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void LoginFunctions_BasicAuthCallback(int aResult)
{
    struct Local20 {
        char* f0;
        char* f8;
        uint64_t unused10;
        void* f18;
    };
    Local20 out1;
    LoginFunctions_iAuthResult = aResult;
    char* value1 = BSTSingletonSDMBase_pinstanceS_BSPlatform;
    out1.f0 = std_Func_impl_vftable_Callable_fun_char;
    out1.f8 = LoginFunctions_MessageOfTheDayCallback_address;
    out1.f18 = &out1;
    BSPlatform_BSBethesdaPlatform_GetMOTDAsync(value1, &out1);
    char* value3 = BSTSingletonSDMBase_pinstanceS_BSPlatform;
    out1.f0 = std_Func_impl_vftable_Callable_fun_BSExternalServerStatusInfo;
    out1.f8 = LoginFunctions_BnetServerStatusCallback;
    out1.f18 = &out1;
    BSPlatform_BSBethesdaPlatform_GetExternalServerStatusAsync(value3, &out1);
}
}   // namespace ns_LoginFunctions_BasicAuthCallback

// @f4 0x1412a3650  game/interface/menus/MainMenu.cpp:794
namespace ns_LoginFunctions_FirstPartyLinkCallback {
namespace BSPlatform {
enum BNetResult : int;
}
namespace LoginFunctions {
void PopulateEULA();
}
extern bool LoginFunctions_bNeedEula;      // the license text has to be shown
extern bool LoginFunctions_bAutoAcceptEula;      // the login has to be repeated
extern bool LoginFunctions_bIsAccountLinked;      // the Steam account is linked
void LoginFunctions_DoLinkedLogin();           // logs out and in again

// Called when linking the Steam account ends; result 0 is success.
void LoginFunctions_FirstPartyLinkCallback(BSPlatform::BNetResult aeResult)
{
    if (aeResult == ::BSPlatform::BNET_SUCCESS)
    {
        LoginFunctions_bIsAccountLinked = true;
        if (LoginFunctions_bNeedEula)
            LoginFunctions::PopulateEULA();
        else if (LoginFunctions_bAutoAcceptEula)
            LoginFunctions_DoLinkedLogin();
    }
}
}   // namespace ns_LoginFunctions_FirstPartyLinkCallback

// @f4 0x1412a3680  game/interface/menus/MainMenu.cpp:810
namespace ns_LoginFunctions_RequestEulaDocs {
extern const void* std_Func_impl_vftable_lambda_c917cf2a[];

struct LegalDocumentsCallback
{
    const void* const* vtable;
    void* unk08;
    void* unk10;
    LegalDocumentsCallback* impl;

    LegalDocumentsCallback() : vtable(std_Func_impl_vftable_lambda_c917cf2a) { impl = this; }
    LegalDocumentsCallback(const LegalDocumentsCallback& other);
};

struct PlatformLegalService
{
    void BSPlatform_BSBethesdaPlatform_GetLegalDocumentsListAsync(bool required, LegalDocumentsCallback callback);
};

extern PlatformLegalService* BSTSingletonSDMBase_pinstanceS_BSPlatform;
extern uint64_t appTimer_uiLastTime;
extern bool LoginFunctions_bIsDownloadingEULA;
extern bool LoginFunctions_bNeedEula;
extern float LoginFunctions_fEULATimeStamp;
extern const float real_3a83126f;

void LoginFunctions_ShowSpinnerText(const char* text);

void LoginFunctions_RequestEulaDocs()
{
    LoginFunctions_ShowSpinnerText("$Loading EULA...");
    BSTSingletonSDMBase_pinstanceS_BSPlatform->BSPlatform_BSBethesdaPlatform_GetLegalDocumentsListAsync(true, LegalDocumentsCallback());
    LoginFunctions_bIsDownloadingEULA = true;
    LoginFunctions_fEULATimeStamp = appTimer_uiLastTime * real_3a83126f;
    LoginFunctions_bNeedEula = false;
}
}   // namespace ns_LoginFunctions_RequestEulaDocs

// @f4 0x1412a39c0  game/interface/menus/MainMenu.cpp:863
#pragma push_macro("LocalEulaArray")
#pragma push_macro("LocalObjectInterface")
#pragma push_macro("LocalValue")
namespace ns_LoginFunctions_EnterEulaScreen {
// addr: 0x140b6be60
// src: RTTI, PC_PDB_2019 0x140b6be60

#define LocalValue Value
#define LocalObjectInterface ObjectInterface
#define LocalEulaArray EulaArray

namespace Scaleform {
namespace GFx {
class LocalValue {
public:
    class LocalObjectInterface {
    public:
        bool Invoke(void* data, LocalValue* result, const char* name, const LocalValue* args, size_t argCount, bool isDisplayObject);
    };

    bool IsDisplayObject() const { return (Type & 0x8f) == 10; }
    bool Invoke(const char* name) { return pObjectInterface->Invoke(pData, 0, name, 0, 0, IsDisplayObject()); }

    LocalObjectInterface* pObjectInterface;
    uint32_t Type;
    void* pData;
};
}
}

// BSTArrayBase::SetAllocSize
bool BSTArrayBase_SetAllocSize(BSTArrayBase* array, const BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t newSize, uint32_t itemSize);

extern uint32_t LoginFunctions_LegalDocsA_iSize;
extern Scaleform::GFx::LocalValue LoginFunctions_LoginObj;

struct LocalEulaArray {
    BSTArrayHeapAllocator alloc;
    BSTArrayBase base;

    void AddZeros(uint32_t n)
    {
        uint32_t newSize = base.size + n;
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&alloc);
        if (BSTArrayBase_SetAllocSize(&base, functor, alloc.capacity, newSize, 1)) {
            char* text = static_cast<char*>(alloc.data) + base.size;
            for (uint32_t i = 0; i < n; ++i)
                new (&text[i]) char();
            base.size += n;
        }
    }
};
extern LocalEulaArray LoginFunctions_DocsAcceptedA;

namespace ModManager {
void LoginFunctions_EnterEulaScreen();
}

void ModManager::LoginFunctions_EnterEulaScreen()
{
    if (LoginFunctions_DocsAcceptedA.alloc.data) {
        LoginFunctions_DocsAcceptedA.alloc.Deallocate();
        LoginFunctions_DocsAcceptedA.base.size = 0;
    }
    LoginFunctions_DocsAcceptedA.AddZeros(LoginFunctions_LegalDocsA_iSize);
    LoginFunctions_LoginObj.Invoke("onEULAPopulated");
}
}   // namespace ns_LoginFunctions_EnterEulaScreen
#pragma pop_macro("LocalEulaArray")
#pragma pop_macro("LocalObjectInterface")
#pragma pop_macro("LocalValue")

// @f4 0x1412a3ac0  game/interface/menus/MainMenu.cpp:870
namespace ns_LoginFunctions_AcceptLegalDocument {
void BSPlatform_BSBethesdaPlatform_AcceptLegalDocumentAsync(char*, uint32_t, void*);
extern char std_Func_impl_vftable_lambda_a83b60c3[];
extern char* BSTSingletonSDMBase_pinstanceS_BSPlatform;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void LoginFunctions_AcceptLegalDocument(int aiLegalDocIndex)
{
    struct Local20 {
        char* f0;
        uint32_t f8;
        uint32_t unusedC;
        uint64_t unused10;
        void* f18;
    };
    Local20 out1;
    out1.f8 = aiLegalDocIndex;
    char* value1 = BSTSingletonSDMBase_pinstanceS_BSPlatform;
    out1.f0 = std_Func_impl_vftable_lambda_a83b60c3;
    out1.f18 = &out1;
    BSPlatform_BSBethesdaPlatform_AcceptLegalDocumentAsync(value1, aiLegalDocIndex, &out1);
}
}   // namespace ns_LoginFunctions_AcceptLegalDocument

// @f4 0x1412a3b00  game/interface/menus/MainMenu.cpp:926
namespace ns_LoginFunctions_LinkAccount {
void* BSSystemUtility_QInstance();
void LoginFunctions_SteamAuthLinkCallback();
void BSSystemUtility_AuthenticateUser(void* object);

struct Object
{
    uint8_t unknown000[0xa8];
    void* handler;
};

void LoginFunctions_LinkAccount()
{
    Object* first = static_cast<Object*>(BSSystemUtility_QInstance());
    first->handler = LoginFunctions_SteamAuthLinkCallback;
    Object* second = static_cast<Object*>(BSSystemUtility_QInstance());
    BSSystemUtility_AuthenticateUser(second);
}
}   // namespace ns_LoginFunctions_LinkAccount

// @f4 0x1412a3b30  game/interface/menus/MainMenu.cpp:941
namespace ns_LoginFunctions_DoStandardLogin {
namespace Scaleform { namespace GFx {
class Value
{
public:
    class ObjectInterface
    {
    public:
        bool Invoke(void* pObject, Value* pRetVal, const char* pMethodName,
                    const Value* pArgs, unsigned __int64 uiNumArgs, bool abArg);
        void ObjectRelease(Value* pValue, void* pData);
    };

    ObjectInterface* m_pInterface;   // 0x00
    unsigned int m_uiType;           // 0x08
    char m_pad00c[4];                // 0x0c
    void* m_pData;                   // 0x10
};
}}

extern "C" Scaleform::GFx::Value::ObjectInterface* LoginFunctions_LoginObj;
extern "C" void* LoginFunctions_LoginObj_mValue_IValue;
extern "C" unsigned int LoginFunctions_LoginObj_Type;
extern "C" void* sBNetDeveloperUsername_uValue_str;

namespace LoginFunctions
{
    // src: PC_PDB_2019 0x1412a3b30
    void DoStandardLogin(bool gotoQuickAccounts)
    {
        if (gotoQuickAccounts)
        {
            LoginFunctions_LoginObj->Invoke(LoginFunctions_LoginObj_mValue_IValue, NULL, "ShowNewAccountPage", NULL, 0,
                                  (LoginFunctions_LoginObj_Type & 0x8f) == 0xa);
            return;
        }

        Scaleform::GFx::Value usernameVal;
        usernameVal.m_pInterface = NULL;
        usernameVal.m_uiType = 6;
        usernameVal.m_pData = sBNetDeveloperUsername_uValue_str;

        LoginFunctions_LoginObj->Invoke(LoginFunctions_LoginObj_mValue_IValue, NULL, "ShowLoginScreen", &usernameVal, 1,
                              (LoginFunctions_LoginObj_Type & 0x8f) == 0xa);

        const bool bNeedsRelease = ((usernameVal.m_uiType >> 6) & 1) != 0;
        if (bNeedsRelease)
            usernameVal.m_pInterface->ObjectRelease(&usernameVal, usernameVal.m_pData);
    }
}
}   // namespace ns_LoginFunctions_DoStandardLogin

// @f4 0x1412a4060  game/interface/menus/MainMenu.cpp:1050
namespace ns_LoginFunctions_LoginCallback {
extern "C" void* BSSystemUtility_QInstance();
extern "C" void BSSystemUtility_AuthenticateUser(void* self);
extern "C" void Scaleform_GFx_Value_ObjectInterface_Invoke(void* a, void* b, void* c, const char* name, void* d, void* e, uint8_t f);
extern "C" void LoginFunctions_SteamAuthLinkCallback();
extern "C" void LoginFunctions_EnterEulaScreen();
extern "C" void LoginFunctions_ReturnToLoginAfterFailure();

extern "C" uint8_t LoginFunctions_bLoginNeedsLink;
extern "C" uint8_t LoginFunctions_bAutoAcceptEula;
extern "C" uint8_t LoginFunctions_bDoUnamePassLoginAfterEula;
extern "C" uint32_t LoginFunctions_ManagerObj_Type;
extern "C" void* LoginFunctions_ManagerObj_mValue_IValue;
extern "C" void* LoginFunctions_ManagerObj;

extern "C" void LoginFunctions_LoginCallback(int aeResult)
{
    if (aeResult == BSPlatform::BNET_SUCCESS) {
        if (LoginFunctions_bLoginNeedsLink != 0) {
            LoginFunctions_bLoginNeedsLink = 0;
            void* p = BSSystemUtility_QInstance();
            *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(p) + 0xa8) = &LoginFunctions_SteamAuthLinkCallback;
            void* q = BSSystemUtility_QInstance();
            BSSystemUtility_AuthenticateUser(q);
        }
        uint32_t flags = LoginFunctions_ManagerObj_Type & 0x8f;
        void* rdx = LoginFunctions_ManagerObj_mValue_IValue;
        void* rcx = LoginFunctions_ManagerObj;
        uint8_t al = (flags == 0xa) ? 1 : 0;
        Scaleform_GFx_Value_ObjectInterface_Invoke(rcx, rdx, nullptr, "OnLoginSuccess", nullptr, nullptr, al);
        return;
    }
    if (aeResult == BSPlatform::BNET_UNACCEPTED_LEGAL_DOCUMENT) {
        LoginFunctions_bAutoAcceptEula = 0;
        LoginFunctions_bLoginNeedsLink = 0;
        LoginFunctions_bDoUnamePassLoginAfterEula = 1;
        void* p = BSSystemUtility_QInstance();
        *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(p) + 0xa8) = &LoginFunctions_SteamAuthLinkCallback;
        void* q = BSSystemUtility_QInstance();
        BSSystemUtility_AuthenticateUser(q);
        LoginFunctions_EnterEulaScreen();
        return;
    }
    LoginFunctions_ReturnToLoginAfterFailure();
}
}   // namespace ns_LoginFunctions_LoginCallback

// @f4 0x1412a4130  game/interface/menus/MainMenu.cpp:1075
namespace ns_LoginFunctions_LinkFirstPartyToBnet {
struct Manager
{
    char pad[0xa8];
    void (*callback)();         // 0xa8
};

extern void* BSTSingletonSDMBase_pinstanceS_BSPlatform;
extern uint8_t LoginFunctions_bIsAccountLinked;

void BSPlatform_BSBethesdaPlatform_Logout(void* object);
void LoginFunctions_ShowSpinnerText(const char* text);
Manager* BSSystemUtility_QInstance();
void BSSystemUtility_AuthenticateUser(Manager* manager);
void LoginFunctions_SteamAuthLoginCallback();
void LoginFunctions_ReturnToLoginAfterFailure(int code);

void LoginFunctions_LinkFirstPartyToBnet(int aeResult)
{
    if (aeResult == BSPlatform::BNET_SUCCESS)
    {
        LoginFunctions_bIsAccountLinked = 1;
        BSPlatform_BSBethesdaPlatform_Logout(BSTSingletonSDMBase_pinstanceS_BSPlatform);
        LoginFunctions_ShowSpinnerText("$Logging you in...");
        BSSystemUtility_QInstance()->callback = LoginFunctions_SteamAuthLoginCallback;
        BSSystemUtility_AuthenticateUser(BSSystemUtility_QInstance());
    }
    else
    {
        LoginFunctions_ReturnToLoginAfterFailure(aeResult);
    }
}
}   // namespace ns_LoginFunctions_LinkFirstPartyToBnet

// @f4 0x1412a4320  game/interface/menus/MainMenu.cpp:1105
namespace ns_LoginFunctions_ReturnToLoginAfterFailure {
struct MenuValueInterface
{
    bool Scaleform_GFx_Value_ObjectInterface_Invoke(void* object, void* result, const char* method, const void* args, uint64_t count, bool isDisplayObject) throw();
};

struct StoredValue {
    void* owner;
    uint32_t type;
    void* payload;
    bool IsManaged() const { return ((type >> 6) & 1) == 1; }
};

struct UiManager;

extern MenuValueInterface* LoginFunctions_ManagerObj;
extern uint32_t LoginFunctions_ManagerObj_Type;
extern void* LoginFunctions_ManagerObj_mValue_IValue;
extern MenuValueInterface* LoginFunctions_LoginObj;
extern uint32_t LoginFunctions_LoginObj_Type;
extern void* LoginFunctions_LoginObj_mValue_IValue;
extern UiManager* BSTSingletonSDMBase_pinstanceS_BSPlatform;
extern const char str_MainMenu_AsyncRequestHandler_Did_not_han[];

const char* BSPlatform_BSBethesdaPlatform_GetBNetResultString(int menuId);
void BSPlatform_BSBethesdaPlatform_LogClientErrorToBNet(unsigned int a, unsigned int b, long long menuId, const void* bindings, const char* name);
int BSPlatform_BSBethesdaPlatform_Logout(UiManager* manager);
void Scaleform_GFx_Value_ObjectInterface_ObjectRelease(void* owner, StoredValue* value, const void* payload);

void LoginFunctions_ReturnToLoginAfterFailure(int aResult)
{
    const char* name = BSPlatform_BSBethesdaPlatform_GetBNetResultString(aResult);
    BSPlatform_BSBethesdaPlatform_LogClientErrorToBNet(BSPlatform::Logger::MainMenu_AsyncRequestHandler, 0, aResult, str_MainMenu_AsyncRequestHandler_Did_not_han, name);
    LoginFunctions_ManagerObj->Scaleform_GFx_Value_ObjectInterface_Invoke(LoginFunctions_ManagerObj_mValue_IValue, 0, "BackToLogin", 0, 0, (LoginFunctions_ManagerObj_Type & 0x8f) == 10);
    StoredValue errorString = {0, 6, const_cast<char*>(name)};
    LoginFunctions_LoginObj->Scaleform_GFx_Value_ObjectInterface_Invoke(LoginFunctions_LoginObj_mValue_IValue, 0, "ShowLoginScreen_AfterFailure", &errorString, 1, (LoginFunctions_LoginObj_Type & 0x8f) == 10);
    BSPlatform_BSBethesdaPlatform_Logout(BSTSingletonSDMBase_pinstanceS_BSPlatform);
    if (errorString.IsManaged())
        Scaleform_GFx_Value_ObjectInterface_ObjectRelease(errorString.owner, &errorString, errorString.payload);
}
}   // namespace ns_LoginFunctions_ReturnToLoginAfterFailure

// @f4 0x1412a4420  game/interface/menus/MainMenu.cpp:1139
namespace ns_LoginFunctions_VirtualKeyboardDone {
extern unsigned char LoginFunctions_bUsingVirtualKeyboard;
extern unsigned char LoginFunctions_strEnteredText[];
void BSStringT_char_1_DynamicMemoryManagementPol_Set(void*, void*, int);

void LoginFunctions_VirtualKeyboardDone(void* apArg1, void* apEnteredText)
{
    BSStringT_char_1_DynamicMemoryManagementPol_Set(LoginFunctions_strEnteredText, apEnteredText, 0);
    LoginFunctions_bUsingVirtualKeyboard = 1;
}
}   // namespace ns_LoginFunctions_VirtualKeyboardDone

// @f4 0x1412a4450  game/interface/menus/MainMenu.cpp:1146
namespace ns_LoginFunctions_Update {
struct MovieObjectInterface;

struct MovieValue
{
    MovieObjectInterface* interface;
    uint32_t type;
    union
    {
        const char* text;
        bool boolean;
        void* managedData;
    };

    explicit MovieValue(const char* value) : interface(0), type(6), text(value) {}
    explicit MovieValue(bool value) : interface(0), type(2), boolean(value) {}

    void Release();
};

extern MovieValue LoginFunctions_ManagerObj;
extern MovieValue LoginFunctions_LoginObj;
extern bool LoginFunctions_bUsingVirtualKeyboard;
extern const char* LoginFunctions_strEnteredText;
extern bool LoginFunctions_bUpdateCreationClubAvailability;
extern bool LoginFunctions_bCreationClubAvailable;

bool Scaleform_GFx_Value_ObjectInterface_Invoke(MovieObjectInterface* interface, void* object, MovieValue* result,
                   const char* method, const MovieValue* arguments, size_t count,
                   bool displayObject);
void Scaleform_GFx_Value_ObjectInterface_ObjectRelease(MovieObjectInterface* interface, MovieValue* value, void* data);

inline void MovieValue::Release()
{
    if (static_cast<uint8_t>(type >> 6) & 1)
    {
        Scaleform_GFx_Value_ObjectInterface_ObjectRelease(interface, this, managedData);
    }
}

inline void Invoke(const MovieValue& receiver, const char* method, const MovieValue& argument)
{
    Scaleform_GFx_Value_ObjectInterface_Invoke(receiver.interface, receiver.managedData, 0, method, &argument, 1,
                   (receiver.type & 0x8f) == 10);
}

void LoginFunctions_Update()
{
    if (LoginFunctions_bUsingVirtualKeyboard)
    {
        const char* textBuffer = "";
        if (LoginFunctions_strEnteredText)
        {
            textBuffer = LoginFunctions_strEnteredText;
        }
        MovieValue text(textBuffer);
        Invoke(LoginFunctions_ManagerObj, "onVKBTextEntered", text);
        Invoke(LoginFunctions_LoginObj, "onVKBTextEntered", text);
        LoginFunctions_bUsingVirtualKeyboard = false;
        text.Release();
    }
    if (LoginFunctions_bUpdateCreationClubAvailability)
    {
        MovieValue access(LoginFunctions_bCreationClubAvailable);
        Invoke(LoginFunctions_ManagerObj, "SetCreationClubAccess", access);
        LoginFunctions_bUpdateCreationClubAvailability = false;
        access.Release();
    }
}
}   // namespace ns_LoginFunctions_Update

// @f4 0x1412a4700  game/interface/menus/MainMenu.cpp:813
namespace ns_MainMenu_lambda_c917cf2a_operator_call {
extern unsigned char LoginFunctions_LegalDocsA[];

void BSTArray_CopyTo_BSLegalDocument(void*, void*);
void LoginFunctions_PopulateEULA();

void MainMenu_lambda_c917cf2a_operator_call(void*, uint32_t aeResult, void*, void* arDocumentList)
{
    BSTArray_CopyTo_BSLegalDocument(arDocumentList, LoginFunctions_LegalDocsA);
    if (aeResult == BSPlatform::BNET_SUCCESS) {
        LoginFunctions_PopulateEULA();
    }
}
}   // namespace ns_MainMenu_lambda_c917cf2a_operator_call

// @f4 0x1412a4740  game/interface/menus/MainMenu.cpp:818
namespace ns_MainMenu_lambda_c917cf2a_helper_func_cdecl {
extern unsigned char LoginFunctions_LegalDocsA[];

void BSTArray_CopyTo_BSLegalDocument(void*, void*);
void LoginFunctions_PopulateEULA();

void MainMenu_lambda_c917cf2a_helper_func_cdecl(uint32_t aeResult, void*, void* arDocumentList)
{
    BSTArray_CopyTo_BSLegalDocument(arDocumentList, LoginFunctions_LegalDocsA);
    if (aeResult == BSPlatform::BNET_SUCCESS) {
        LoginFunctions_PopulateEULA();
    }
}
}   // namespace ns_MainMenu_lambda_c917cf2a_helper_func_cdecl

// @f4 0x1412a49b0  game/interface/menus/MainMenu.cpp:1006
namespace ns_MainMenu_lambda_6d435926_ctor {
extern "C" void __fastcall Scaleform_GFx_Value_ObjectInterface_ObjectAddRef(void* p, void* dst, uint64_t f10);

struct Tail {
    uint64_t f10;
    uint64_t f18;
};

struct Obj {
    void* ptr;
    uint32_t flags;
    uint32_t pad0c;
    Tail tail;

    bool IsOwned() const {
        return (flags >> 6) & 1;
    }

    // src: reasoned name
    Obj(const Obj& o);
};

Obj::Obj(const Obj& _AstrEmailAddress) {
    ptr = 0;
    flags = _AstrEmailAddress.flags;
    tail = _AstrEmailAddress.tail;
    if (_AstrEmailAddress.IsOwned()) {
        void* p = _AstrEmailAddress.ptr;
        uint64_t a3 = tail.f10;
        ptr = p;
        Scaleform_GFx_Value_ObjectInterface_ObjectAddRef(p, this, a3);
    }
}
}   // namespace ns_MainMenu_lambda_6d435926_ctor

// @f4 0x1412a4cf0  game/interface/menus/MainMenu.cpp:1165
namespace ns_LoginFunctions_Cleanup {
extern unsigned int LoginFunctions_ManagerObj_Type;
extern unsigned __int64 LoginFunctions_ManagerObj_mValue_IValue;
extern unsigned __int64 LoginFunctions_ManagerObj;
extern unsigned int LoginFunctions_LoginObj_Type;
extern unsigned __int64 LoginFunctions_LoginObj_mValue_IValue;
extern unsigned __int64 LoginFunctions_LoginObj;
void Scaleform_GFx_Value_ObjectInterface_ObjectRelease(unsigned __int64, void*, unsigned __int64);

void LoginFunctions_Cleanup()
{
	if (((unsigned char)(LoginFunctions_ManagerObj_Type >> 6) & 1))
	{
	Scaleform_GFx_Value_ObjectInterface_ObjectRelease(LoginFunctions_ManagerObj, &LoginFunctions_ManagerObj, LoginFunctions_ManagerObj_mValue_IValue);
	LoginFunctions_ManagerObj = 0;
	}
	unsigned int v0 = LoginFunctions_LoginObj_Type;
	LoginFunctions_ManagerObj_Type = 1;
	if (((unsigned char)(v0 >> 6) & 1))
	{
	Scaleform_GFx_Value_ObjectInterface_ObjectRelease(LoginFunctions_LoginObj, &LoginFunctions_LoginObj, LoginFunctions_LoginObj_mValue_IValue);
	LoginFunctions_LoginObj = 0;
	}
	LoginFunctions_LoginObj_Type = 1;
}
}   // namespace ns_LoginFunctions_Cleanup

// @f4 0x1412a4d80  game/interface/menus/MainMenu.cpp:1601
namespace ns_MainMenu_lambda_c9ce6a58_operator_call {
char* InterfaceStrings_QMainMenu();
void BSUIMessageData_SendUIStringBoolMessage(char*, uint32_t, char*, uint8_t);
extern char MainMenu_LoadSaveListFinishedFS[];

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void MainMenu_lambda_c9ce6a58_operator_call(char* self, uint8_t aResult)
{
    char* result1 = InterfaceStrings_QMainMenu();
    BSUIMessageData_SendUIStringBoolMessage(result1, UIMT_USER_EVENT, MainMenu_LoadSaveListFinishedFS, aResult);
}
}   // namespace ns_MainMenu_lambda_c9ce6a58_operator_call

// @f4 0x1412a4dc0  game/interface/menus/MainMenu.cpp:1603
namespace ns_MainMenu_lambda_c9ce6a58_helper_func_cdecl {
// The menu object the call returns.  src: reasoned name
extern "C" void* InterfaceStrings_QMainMenu();

// Registers the table entry for the menu.  src: reasoned name
extern "C" void BSUIMessageData_SendUIStringBoolMessage(void* menu, int32_t type, void* table, uint8_t flag);

// The table the entry is registered in.  src: reasoned name
extern "C" uint8_t MainMenu_LoadSaveListFinishedFS[];

// Registers the menu in the given table, forwarding the flag.  src: reasoned name
void MainMenu_lambda_c9ce6a58_helper_func_cdecl(uint8_t aResult)
{
    BSUIMessageData_SendUIStringBoolMessage(InterfaceStrings_QMainMenu(), UIMT_USER_EVENT, MainMenu_LoadSaveListFinishedFS, aResult);
}
}   // namespace ns_MainMenu_lambda_c9ce6a58_helper_func_cdecl

// @f4 0x1412a4e10  game/interface/menus/MainMenu.cpp:1641
namespace ns_MainMenu_lambda_c4414c9f_operator_call {
struct Result1;

struct Result1
{
	void** pVtable;
	unsigned int u8;
};

extern unsigned int MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern unsigned __int64 BSTSingletonSDMBase_pinstanceS_MessageMenuManager;
extern char str_empty[];
extern char str_NoProfileSelected[];
extern void* nsMainMenu_NoDurangoUserSignedInCallback_vftable[];
void MemoryManager_UpdateInitState(void*, void*);
void MessageMenuManager_CreateOKMessage(unsigned __int64, void*, void*, Result1*, unsigned int, unsigned char);

void MainMenu_lambda_c4414c9f_operator_call()
{
	if (MemoryManager_Instance_uiinitFence != 2)
	{
	MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	}
	Result1* r1 = static_cast<Result1*>(MemoryManager_Instance_cbuffer.Allocate(0x10, 0, false));
	if (r1)
	{
	r1->u8 = 0;
	r1->pVtable = nsMainMenu_NoDurangoUserSignedInCallback_vftable;
	}
	MessageMenuManager_CreateOKMessage(BSTSingletonSDMBase_pinstanceS_MessageMenuManager, str_empty, str_NoProfileSelected, r1, WARN_SAVELOAD, 0);
}
}   // namespace ns_MainMenu_lambda_c4414c9f_operator_call

// @f4 0x1412a4ec0  game/interface/menus/MainMenu.cpp:2469
namespace ns_MainMenu_lambda_2018f1bf_operator_call {
extern unsigned char MainMenu_ValidateUserFinishedFS[];

void* InterfaceStrings_QMainMenu();
void BSUIMessageData_SendUIStringBoolMessage(void*, int, void*, int);

void MainMenu_lambda_2018f1bf_operator_call(void*, uint8_t aChanged)
{
    if (aChanged == 0) {
        BSUIMessageData_SendUIStringBoolMessage(InterfaceStrings_QMainMenu(), UIMT_USER_EVENT, MainMenu_ValidateUserFinishedFS, 0);
    }
}
}   // namespace ns_MainMenu_lambda_2018f1bf_operator_call

// @f4 0x1412a4f00  game/interface/menus/MainMenu.cpp:2475
namespace ns_MainMenu_lambda_2018f1bf_helper_func_cdecl {
extern unsigned char MainMenu_ValidateUserFinishedFS[];

void* InterfaceStrings_QMainMenu();
void BSUIMessageData_SendUIStringBoolMessage(void*, int, void*, int);

void MainMenu_lambda_2018f1bf_helper_func_cdecl(uint8_t aChanged)
{
    if (aChanged == 0) {
        BSUIMessageData_SendUIStringBoolMessage(InterfaceStrings_QMainMenu(), UIMT_USER_EVENT, MainMenu_ValidateUserFinishedFS, 0);
    }
}
}   // namespace ns_MainMenu_lambda_2018f1bf_helper_func_cdecl

// @f4 0x1412a4f60  bsmain/BSQueuedResourceCollection.h:216
namespace ns_MainMenu_lambda_f8de4c7a_operator_call {
// Opaque entry of the global handle store.
struct HandleEntry;

// The store keeps its entry table 0x200 bytes into the global object.
extern HandleEntry* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* table, void* entry, uint32_t key);

// Drops the handle held through the pointer to pointer when it is set.
bool MainMenu_lambda_f8de4c7a_operator_call(HandleOwner* owner, void** aHandle)
{
    void* entry = *aHandle;
    if (entry)
    {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB((char*)BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace ns_MainMenu_lambda_f8de4c7a_operator_call

// @f4 0x1412a4fe0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_MainMenu_lambda_d0b6555d_operator_call {
struct Resource;
struct ResourceRegistry;

struct ResourceManager
{
    uint8_t managerState[0x200];
    uint8_t registryStorage;
};

struct ResourceVisitor
{
    uint32_t category;
};

extern ResourceManager* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(ResourceRegistry* registry, Resource* resource, uint32_t category);

bool MainMenu_lambda_d0b6555d_operator_call(const ResourceVisitor* visitor, Resource* const* aHandle)
{
    Resource* resource = *aHandle;
    if (resource)
    {
        ResourceRegistry* registry = reinterpret_cast<ResourceRegistry*>(&BSTSingletonSDMBase_pinstanceS_BShkbHkxDB->registryStorage);
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(registry, resource, visitor->category);
    }
    return false;
}
}   // namespace ns_MainMenu_lambda_d0b6555d_operator_call

// @f4 0x1412a5070  bsmain/BSQueuedResourceCollection.h:251
namespace ns_MainMenu_lambda_66327069_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool MainMenu_lambda_66327069_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_MainMenu_lambda_66327069_operator_call

// @f4 0x1412a5090  bsmain/BSQueuedResourceCollection.h:251
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* owner, void* entry);

bool MainMenu_lambda_66327069_helper_func_cdecl(void* entry)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, entry);
    return true;
}

// @f4 0x1412a50e0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_MainMenu_lambda_5e6c7bce_operator_call {
struct Object
{
    char pad00[0xC];
    volatile uint32_t flags;        // 0x0C
};

struct Manager
{
    char pad00[0x100];
    char queue[1];                  // 0x100
};

extern Manager* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* queue, Object* object);

bool MainMenu_lambda_5e6c7bce_operator_call(void* unused, Object** aHandle)
{
    Object* obj = *aHandle;
    Manager* manager = BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
uint32_t s = obj->flags & 0x70000000; if (s == 0x10000000 || s == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager->queue, obj);
        obj->flags;
    }
    return true;
}
}   // namespace ns_MainMenu_lambda_5e6c7bce_operator_call

// @f4 0x1412a5130  bsmain/BSQueuedResourceCollection.h:251
namespace ns_MainMenu_lambda_5e6c7bce_helper_func_cdecl {
struct QueuedEntryState
{
    char pad00[0xc];
    volatile unsigned int flags;
};

struct EntryQueueOwner
{
    char pad000[0x100];
    char queue[8];
};

extern EntryQueueOwner* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* queue, QueuedEntryState* entry);

// Queues the entry when it is in state 1 or 2.
bool MainMenu_lambda_5e6c7bce_helper_func_cdecl(QueuedEntryState** aHandle)
{
    EntryQueueOwner* owner = BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
    QueuedEntryState* entry = *aHandle;
    unsigned int state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(owner->queue, entry);
        entry->flags;
    }
    return true;
}
}   // namespace ns_MainMenu_lambda_5e6c7bce_helper_func_cdecl

// @f4 0x1412a51e0  VC/functional:239
namespace ns_std_Func_impl_ctor_Callable_obj_Func_class_BSPlatform_MainMenu {
// The callable as the source holds it: the flags and two pointers.  src: reasoned name
struct SourceCallable {
    volatile uint32_t flags;  // 0x00
    void* field10;   // 0x08
    void* field18;   // 0x10
};

// The source the implementation object is built from.  src: reasoned name
struct SourceBundle {
    void* field00;          // 0x00
    SourceCallable callable;  // 0x08
};

// The callable as the implementation object holds it.  src: reasoned name
struct ImplCallable {
    void* slot;      // 0x00
    uint32_t flags;  // 0x08
    void* field18;   // 0x10
    void* field20;   // 0x18
};

// The implementation object: its vtable and the callable.  src: reasoned name
struct ImplObject {
    void* vtbl;          // 0x00
    ImplCallable callable;  // 0x08
};

extern "C" void* std_Func_impl_vftable_lambda_6d435926;  // ??_7_Func_impl<_Callable_obj<lambda_...>, ...>
extern "C" void Scaleform_GFx_Value_ObjectInterface_ObjectAddRef(void* value, void** slot, void* extra);

// Builds the implementation object: installs the vtable, copies the callable and,
// when its move flag is set, moves the stored pointer and notifies it.
// src: reasoned name
ImplObject* MakeImplObject(ImplObject* self, const SourceBundle* _Val)
{
    ImplCallable* callable = &self->callable;
    self->vtbl = &std_Func_impl_vftable_lambda_6d435926;
    callable->slot = 0;
    callable->flags = _Val->callable.flags;
    callable->field18 = _Val->callable.field10;
    callable->field20 = _Val->callable.field18;
    uint32_t bits = _Val->callable.flags >> 6;
    if (bits & 1) {
        void* value = _Val->field00;
        callable->slot = value;
        Scaleform_GFx_Value_ObjectInterface_ObjectAddRef(value, &callable->slot, callable->field18);
    }
    return self;
}
}   // namespace ns_std_Func_impl_ctor_Callable_obj_Func_class_BSPlatform_MainMenu

// @f4 0x1412a5280  VC/xrefwrap:317
namespace ns_std_Callable_base_lambda_6d435926_0_ctor_MainMenu {
extern "C" void __fastcall Scaleform_GFx_Value_ObjectInterface_ObjectAddRef(void* p, void* dst, uint64_t f10);

struct Tail {
    uint64_t f10;
    uint64_t f18;
};

struct Obj {
    void* ptr;
    uint32_t flags;
    uint32_t pad0c;
    Tail tail;

    bool IsOwned() const {
        return (flags >> 6) & 1;
    }

    // src: reasoned name
    Obj(const Obj& o);
};

Obj::Obj(const Obj& _Val) {
    ptr = 0;
    flags = _Val.flags;
    tail = _Val.tail;
    if (_Val.IsOwned()) {
        void* p = _Val.ptr;
        uint64_t a3 = tail.f10;
        ptr = p;
        Scaleform_GFx_Value_ObjectInterface_ObjectAddRef(p, this, a3);
    }
}
}   // namespace ns_std_Callable_base_lambda_6d435926_0_ctor_MainMenu

// @f4 0x1412a5350  VC/functional:239
namespace ns_std_Func_impl_ctor_Callable_obj_Func_class_BSPlatform_MainMenu_2 {
extern "C" uint8_t std_Func_impl_vftable_lambda_6d435926;
extern "C" void Scaleform_GFx_Value_ObjectInterface_ObjectAddRef(void* boundObject, void* closure, void* extra);

struct Closure
{
    void* boundObject;
    uint32_t flags;
    uint32_t unk0c;
    void* unk10;
    void* unk18;
};

struct Source
{
    void* boundObject;
    uint32_t flags;
    uint32_t unk0c;
    void* unk10;
    void* unk18;
};

struct FunctionObject
{
    void* vtable;
    Closure closure;
};

FunctionObject* std_Func_impl_ctor_Callable_obj_Func_class_BSPlatform_MainMenu(FunctionObject* function, Source* _Val)
{
    Closure* closure = &function->closure;
    function->vtable = &std_Func_impl_vftable_lambda_6d435926;
    closure->boundObject = 0;
    closure->flags = _Val->flags;
    (&closure->unk10)[0] = _Val->unk10;
    closure->unk18 = _Val->unk18;

    bool enabled = (_Val->flags >> 6) & 1;
    if (enabled)
    {
        void* obj = _Val->boundObject;
        closure->boundObject = obj;
        Scaleform_GFx_Value_ObjectInterface_ObjectAddRef(obj, closure, closure->unk10);
    }

    return function;
}
}   // namespace ns_std_Func_impl_ctor_Callable_obj_Func_class_BSPlatform_MainMenu_2

// @f4 0x1412a53f0  VC/xrefwrap:317
namespace ns_std_Callable_base_lambda_6d435926_0_ctor_MainMenu_2 {
extern "C" void __fastcall Scaleform_GFx_Value_ObjectInterface_ObjectAddRef(void* p, void* dst, uint64_t f10);

struct Tail {
    uint64_t f10;
    uint64_t f18;
};

struct Obj {
    void* ptr;
    uint32_t flags;
    uint32_t pad0c;
    Tail tail;

    bool IsOwned() const {
        return (flags >> 6) & 1;
    }

    // src: reasoned name
    Obj(const Obj& o);
};

Obj::Obj(const Obj& _Val) {
    ptr = 0;
    flags = _Val.flags;
    tail = _Val.tail;
    if (_Val.IsOwned()) {
        void* p = _Val.ptr;
        uint64_t a3 = tail.f10;
        ptr = p;
        Scaleform_GFx_Value_ObjectInterface_ObjectAddRef(p, this, a3);
    }
}
}   // namespace ns_std_Callable_base_lambda_6d435926_0_ctor_MainMenu_2

// @f4 0x1412a5440  VC/xrefwrap:415
namespace ns_std_Callable_obj_lambda_6d435926_0_ctor_MainMenu {
extern "C" void __fastcall Scaleform_GFx_Value_ObjectInterface_ObjectAddRef(void* p, void* dst, uint64_t f10);

struct Tail {
    uint64_t f10;
    uint64_t f18;
};

struct Obj {
    void* ptr;
    uint32_t flags;
    uint32_t pad0c;
    Tail tail;

    bool IsOwned() const {
        return (flags >> 6) & 1;
    }

    // src: reasoned name
    Obj(const Obj& o);
};

Obj::Obj(const Obj& _Val) {
    ptr = 0;
    flags = _Val.flags;
    tail = _Val.tail;
    if (_Val.IsOwned()) {
        void* p = _Val.ptr;
        uint64_t a3 = tail.f10;
        ptr = p;
        Scaleform_GFx_Value_ObjectInterface_ObjectAddRef(p, this, a3);
    }
}
}   // namespace ns_std_Callable_obj_lambda_6d435926_0_ctor_MainMenu

// @f4 0x1412a5490  VC/functional:673
namespace ns_std_function_void_cdecl_BSPlatform_BNetResult_unsigned_int64_ctor_lambda_6d435926 {
void std_Func_class_Do_alloc_lambda_6d435926(char*, char*, uint64_t*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
char* std_function_void_cdecl_BSPlatform_BNetResult_unsigned_int64_ctor_lambda_6d435926(char* self, char* _Func)
{
    uint64_t out1;
    std_Func_class_Do_alloc_lambda_6d435926(self, _Func, &out1);
    return self;
}
}   // namespace ns_std_function_void_cdecl_BSPlatform_BNetResult_unsigned_int64_ctor_lambda_6d435926

// @f4 0x1412a5a70  VC/xmemory0:22
namespace ns_std_Allocate_Callable_fun_BSExternalServerStatusInfo {
// std_Allocate_Callable_fun_BSExternalServerStatusInfo: allocates room for a_count 24-byte items from the engine heap; throws bad_alloc when the size
// overflows or the heap has no room, returns null for a count of zero.
// src: reasoned (the shape of an STL allocator's allocate over the engine heap)

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap
extern int32_t MemoryManager_Instance_uiinitFence;        // the heap start-up state: 2 once it is ready
void MemoryManager_UpdateInitState(MemoryManager* a_heap, int32_t* a_state);  // starts the heap on first use

struct Item {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
};

// The engine's allocation: start the heap if needed, then take the block from it.
inline void* HeapAllocate(size_t a_size)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Instance_cbuffer.Allocate(a_size, 0, false);
}

Item* std_Allocate_Callable_fun_BSExternalServerStatusInfo(size_t _Count)
{
    void* block = 0;
    if (_Count == 0) {
    } else if (static_cast<size_t>(-1) / sizeof(Item) < _Count ||
               (block = HeapAllocate(_Count * sizeof(Item))) == 0) {
        std::_Xbad_alloc();
    }
    return static_cast<Item*>(block);
}
}   // namespace ns_std_Allocate_Callable_fun_BSExternalServerStatusInfo

// @f4 0x1412a5ae0  VC/xmemory0:22
namespace ns_std_Allocate_lambda_6d435926 {
// std_Allocate_lambda_6d435926: allocates room for a_count 48-byte items from the engine heap; throws bad_alloc when the size
// overflows or the heap has no room, returns null for a count of zero.
// src: reasoned (the shape of an STL allocator's allocate over the engine heap)

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap
extern int32_t MemoryManager_Instance_uiinitFence;        // the heap start-up state: 2 once it is ready
void MemoryManager_UpdateInitState(MemoryManager* a_heap, int32_t* a_state);  // starts the heap on first use

struct Item {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
};

// The engine's allocation: start the heap if needed, then take the block from it.
inline void* HeapAllocate(size_t a_size)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Instance_cbuffer.Allocate(a_size, 0, false);
}

Item* std_Allocate_lambda_6d435926(size_t _Count)
{
    void* block = 0;
    if (_Count == 0) {
    } else if (static_cast<size_t>(-1) / sizeof(Item) < _Count ||
               (block = HeapAllocate(_Count * sizeof(Item))) == 0) {
        std::_Xbad_alloc();
    }
    return static_cast<Item*>(block);
}
}   // namespace ns_std_Allocate_lambda_6d435926

// @f4 0x1412a5b50  VC/xmemory0:22
namespace ns_std_Allocate_lambda_a83b60c3 {
// std_Allocate_lambda_a83b60c3: allocates room for a_count 16-byte items from the engine heap; throws bad_alloc when the size
// overflows or the heap has no room, returns null for a count of zero.
// src: reasoned (the shape of an STL allocator's allocate over the engine heap)

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap
extern int32_t MemoryManager_Instance_uiinitFence;        // the heap start-up state: 2 once it is ready
void MemoryManager_UpdateInitState(MemoryManager* a_heap, int32_t* a_state);  // starts the heap on first use

struct Item {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
};

// The engine's allocation: start the heap if needed, then take the block from it.
inline void* HeapAllocate(size_t a_size)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Instance_cbuffer.Allocate(a_size, 0, false);
}

Item* std_Allocate_lambda_a83b60c3(size_t _Count)
{
    void* block = 0;
    if (_Count == 0) {
    } else if (static_cast<size_t>(-1) / sizeof(Item) < _Count ||
               (block = HeapAllocate(_Count * sizeof(Item))) == 0) {
        std::_Xbad_alloc();
    }
    return static_cast<Item*>(block);
}
}   // namespace ns_std_Allocate_lambda_a83b60c3

// @f4 0x1412a5bc0  VC/xmemory0:22
namespace ns_std_Allocate_lambda_c4414c9f {
extern unsigned char MemoryManager_Instance_cbuffer[];  // MemoryManager instance  // src: PDB 1.10.155
extern unsigned MemoryManager_Instance_uiinitFence;         // MemoryManager init fence  // src: PDB 1.10.155

void MemoryManager_UpdateInitState(void* manager, unsigned* initFence);                                       // MemoryManager::UpdateInitState  // src: PDB 1.10.155
void* MemoryManager_Allocate(void* manager, unsigned __int64 size, unsigned alignment, bool aligned); // MemoryManager::Allocate  // src: PDB 1.10.155

namespace std {
__declspec(dllimport) __declspec(noreturn) void __cdecl _Xbad_alloc();
}

// std::_Allocate  // src: PDB 1.10.155
// Allocates room for count stored callables from the game heap; throws bad_alloc on overflow or failure.
static void* GameAllocate(unsigned __int64 size)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Allocate(MemoryManager_Instance_cbuffer, size, 0, false);
}

void* std_Allocate_lambda_c4414c9f(unsigned __int64 _Count, void*)
{
    void* block = 0;
    if (_Count != 0) {
        if (_Count > (unsigned __int64)-1 / 16
            || (block = GameAllocate(_Count * 16)) == 0)
            std::_Xbad_alloc();
    }
    return block;
}
}   // namespace ns_std_Allocate_lambda_c4414c9f

// @f4 0x1412a5c30  VC/xmemory0:22
namespace ns_std_Allocate_lambda_c917cf2a {
// std_Allocate_lambda_c917cf2a: allocates room for a_count 16-byte items from the engine heap; throws bad_alloc when the size
// overflows or the heap has no room, returns null for a count of zero.
// src: reasoned (the shape of an STL allocator's allocate over the engine heap)

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap
extern int32_t MemoryManager_Instance_uiinitFence;        // the heap start-up state: 2 once it is ready
void MemoryManager_UpdateInitState(MemoryManager* a_heap, int32_t* a_state);  // starts the heap on first use

struct Item {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
};

// The engine's allocation: start the heap if needed, then take the block from it.
inline void* HeapAllocate(size_t a_size)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Instance_cbuffer.Allocate(a_size, 0, false);
}

Item* std_Allocate_lambda_c917cf2a(size_t _Count)
{
    void* block = 0;
    if (_Count == 0) {
    } else if (static_cast<size_t>(-1) / sizeof(Item) < _Count ||
               (block = HeapAllocate(_Count * sizeof(Item))) == 0) {
        std::_Xbad_alloc();
    }
    return static_cast<Item*>(block);
}
}   // namespace ns_std_Allocate_lambda_c917cf2a

// @f4 0x1412a5cf0  VC/xrefwrap:431
namespace ns_std_Callable_obj_ApplyX_lambda_c917cf2a {
float BSTArray_CopyTo_BSLegalDocument(char*, char*);
float LoginFunctions_PopulateEULA(float);
extern char LoginFunctions_LegalDocsA[];

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
float std_Callable_obj_ApplyX_lambda_c917cf2a(char* self, char* _V0, char* _V1, char* _V2)
{
    uint32_t value1 = *reinterpret_cast<uint32_t*>(_V0);
    float result2 = BSTArray_CopyTo_BSLegalDocument(_V2, LoginFunctions_LegalDocsA);
    if (value1 == 0) {
        return LoginFunctions_PopulateEULA(result2);
    }
    return result2;
}
}   // namespace ns_std_Callable_obj_ApplyX_lambda_c917cf2a

// @f4 0x1412a5d50  VC/functional:516
namespace ns_std_Func_class_Do_alloc_lambda_6d435926 {
// src: PC_PDB_2019 0x1412a5d50
extern "C" {
    extern unsigned int MemoryManager_Instance_uiinitFence;
    extern char MemoryManager_Instance_cbuffer[];
    extern char std_Func_impl_vftable_lambda_6d435926[];
    void MemoryManager_UpdateInitState(void* cbuffer, unsigned int* fence);
    void* MemoryManager_Allocate(void* cbuffer, unsigned long long size, unsigned int align, bool flag);
    void Scaleform_GFx_Value_ObjectInterface_ObjectAddRef(void* object, void* value, void* arg);
}
namespace std { __declspec(dllimport) __declspec(noreturn) void _Xbad_alloc(); }
struct BindObj { void* f0; unsigned int f8; char pad[4]; void* f10; void* f18; };
struct Callable { void* f0; unsigned int f8; char pad[4]; void* f10; void* f18; };
struct FuncImpl { const void* vtbl; Callable callable; };
struct ImplRef { FuncImpl* p; };
struct FuncClass { char pad[0x18]; FuncImpl* impl; };

void std_Func_class_Do_alloc_lambda_6d435926(FuncClass* self, BindObj* _Val) {
    ImplRef ir;
    if (MemoryManager_Instance_uiinitFence != 2) MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    ir.p = (FuncImpl*)MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x30, 0, false);
    if (!ir.p) std::_Xbad_alloc();
    Callable* c = &ir.p->callable;
    ir.p->vtbl = &std_Func_impl_vftable_lambda_6d435926;
    Callable* d = &ir.p->callable; c = d; c->f0 = 0; c->f8 = _Val->f8; c->f10 = _Val->f10; c->f18 = _Val->f18;
    unsigned int hi = _Val->f8 >> 6; bool b = (hi & 1) != 0;
    if (b) { void* fn = _Val->f0; void* a3; c->f0 = fn; memcpy(&a3, (char*)c+0x10, 8); Scaleform_GFx_Value_ObjectInterface_ObjectAddRef(fn, c, a3); }
    self->impl = ir.p;
}
}   // namespace ns_std_Func_class_Do_alloc_lambda_6d435926

// @f4 0x1412a61b0
namespace ns_MainMenu_lambda_6d435926_ctor_2 {
extern "C" void __fastcall Scaleform_GFx_Value_ObjectInterface_ObjectAddRef(void* p, void* dst, uint64_t f10);

struct Tail {
    uint64_t f10;
    uint64_t f18;
};

struct Obj {
    void* ptr;
    uint32_t flags;
    uint32_t pad0c;
    Tail tail;

    bool IsOwned() const {
        return (flags >> 6) & 1;
    }

    // src: reasoned name
    Obj(const Obj& o);
};

Obj::Obj(const Obj& o) {
    ptr = 0;
    flags = o.flags;
    tail = o.tail;
    if (o.IsOwned()) {
        void* p = o.ptr;
        uint64_t a3 = tail.f10;
        ptr = p;
        Scaleform_GFx_Value_ObjectInterface_ObjectAddRef(p, this, a3);
    }
}
}   // namespace ns_MainMenu_lambda_6d435926_ctor_2

// @f4 0x1412a6200  bsmenu/tmenufactory.h:39
namespace ns_TMenuFactory_MainMenu_g_pMainMenuNameA_ctor {
struct UI;
struct UIPool;
struct Menu;
struct Registration;
struct Argument;

extern UI* BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;
extern UIPool BSTSingletonSDMOpStaticBuffer_UI_QBuffer_cBuffer;
UI* UI_ctor(UIPool* pool);
Menu* TMenuFactory_MainMenu_g_pMainMenuNameA_CreateMenu(Argument* argument);
void UI_RegisterMenu(UI* ui, const char* name, Menu* (*create)(Argument*), Argument* argument);

// Registers the MainMenu creator with the UI, creating the UI on first use.  src: STRING "MainMenu"
Registration* TMenuFactory_MainMenu_g_pMainMenuNameA_ctor(Registration* registration, Argument* apfStaticUpdate)
{
    if (!BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer)
        BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer = UI_ctor(&BSTSingletonSDMOpStaticBuffer_UI_QBuffer_cBuffer);
    UI_RegisterMenu(BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer, "MainMenu", TMenuFactory_MainMenu_g_pMainMenuNameA_CreateMenu, apfStaticUpdate);
    return registration;
}
}   // namespace ns_TMenuFactory_MainMenu_g_pMainMenuNameA_ctor

// @f4 0x1412a6280  VC/xrefwrap:409
namespace ns_std_Callable_obj_lambda_6d435926_0_ctor_Callable_obj_MainMenu {
extern "C" void __fastcall Scaleform_GFx_Value_ObjectInterface_ObjectAddRef(void* p, void* dst, uint64_t f10);

struct Tail {
    uint64_t f10;
    uint64_t f18;
};

struct Obj {
    void* ptr;
    uint32_t flags;
    uint32_t pad0c;
    Tail tail;

    bool IsOwned() const {
        return (flags >> 6) & 1;
    }

    // src: reasoned name
    Obj(const Obj& o);
};

Obj::Obj(const Obj& _Right) {
    ptr = 0;
    flags = _Right.flags;
    tail = _Right.tail;
    if (_Right.IsOwned()) {
        void* p = _Right.ptr;
        uint64_t a3 = tail.f10;
        ptr = p;
        Scaleform_GFx_Value_ObjectInterface_ObjectAddRef(p, this, a3);
    }
}
}   // namespace ns_std_Callable_obj_lambda_6d435926_0_ctor_Callable_obj_MainMenu

// @f4 0x1412a62d0  VC/xrefwrap:404
namespace ns_std_Callable_obj_lambda_6d435926_0_ctor_Callable_obj_MainMenu_2 {
extern "C" void __fastcall Scaleform_GFx_Value_ObjectInterface_ObjectAddRef(void* p, void* dst, uint64_t f10);

struct Tail {
    uint64_t f10;
    uint64_t f18;
};

struct Obj {
    void* ptr;
    uint32_t flags;
    uint32_t pad0c;
    Tail tail;

    bool IsOwned() const {
        return (flags >> 6) & 1;
    }

    // src: reasoned name
    Obj(const Obj& o);
};

Obj::Obj(const Obj& _Right) {
    ptr = 0;
    flags = _Right.flags;
    tail = _Right.tail;
    if (_Right.IsOwned()) {
        void* p = _Right.ptr;
        uint64_t a3 = tail.f10;
        ptr = p;
        Scaleform_GFx_Value_ObjectInterface_ObjectAddRef(p, this, a3);
    }
}
}   // namespace ns_std_Callable_obj_lambda_6d435926_0_ctor_Callable_obj_MainMenu_2

// @f4 0x1412a6390  VC/functional:239
namespace ns_std_Func_impl_ctor_Callable_obj_Func_class_BSPlatform_MainMenu_3 {
extern "C" uint8_t std_Func_impl_vftable_lambda_6d435926;
extern "C" void Scaleform_GFx_Value_ObjectInterface_ObjectAddRef(void* boundObject, void* closure, void* extra);

struct Closure
{
    void* boundObject;
    uint32_t flags;
    uint32_t unk0c;
    void* unk10;
    void* unk18;
};

struct Source
{
    void* boundObject;
    uint32_t flags;
    uint32_t unk0c;
    void* unk10;
    void* unk18;
};

struct FunctionObject
{
    void* vtable;
    Closure closure;
};

FunctionObject* std_Func_impl_ctor_Callable_obj_Func_class_BSPlatform_MainMenu_2(FunctionObject* function, Source* _Val)
{
    Closure* closure = &function->closure;
    function->vtable = &std_Func_impl_vftable_lambda_6d435926;
    closure->boundObject = 0;
    closure->flags = _Val->flags;
    (&closure->unk10)[0] = _Val->unk10;
    closure->unk18 = _Val->unk18;

    bool enabled = (_Val->flags >> 6) & 1;
    if (enabled)
    {
        void* obj = _Val->boundObject;
        closure->boundObject = obj;
        Scaleform_GFx_Value_ObjectInterface_ObjectAddRef(obj, closure, closure->unk10);
    }

    return function;
}
}   // namespace ns_std_Func_impl_ctor_Callable_obj_Func_class_BSPlatform_MainMenu_3

// @f4 0x1412a6570
namespace ns_MainMenu_lambda_6d435926_dtor {
extern "C" void Scaleform_GFx_Value_ObjectInterface_ObjectRelease(void* ptr, void* self, void* arg);

struct Scaleform_GFx_Value_SetUndefined_Struct {
    void* unk00;
    uint32_t unk08;
    uint32_t unk0c;
    void* unk10;
};

extern "C" void MainMenu_lambda_6d435926_dtor(Scaleform_GFx_Value_SetUndefined_Struct* self)
{
    uint32_t bits = self->unk08;
    uint8_t shifted = static_cast<uint8_t>(bits >> 6);
    if ((shifted & 1) != 0) {
        void* ptr = self->unk00;
        void* arg = self->unk10;
        Scaleform_GFx_Value_ObjectInterface_ObjectRelease(ptr, self, arg);
        self->unk00 = nullptr;
        self->unk08 = 0;
    } else {
        self->unk08 = 0;
    }
}
}   // namespace ns_MainMenu_lambda_6d435926_dtor

// @f4 0x1412a65b0
namespace ns_std_Callable_base_lambda_6d435926_0_dtor {
extern "C" void Scaleform_GFx_Value_ObjectInterface_ObjectRelease(void* ptr, void* self, void* arg);

struct Scaleform_GFx_Value_SetUndefined_Struct {
    void* unk00;
    uint32_t unk08;
    uint32_t unk0c;
    void* unk10;
};

extern "C" void std_Callable_base_lambda_6d435926_0_dtor(Scaleform_GFx_Value_SetUndefined_Struct* self)
{
    uint32_t bits = self->unk08;
    uint8_t shifted = static_cast<uint8_t>(bits >> 6);
    if ((shifted & 1) != 0) {
        void* ptr = self->unk00;
        void* arg = self->unk10;
        Scaleform_GFx_Value_ObjectInterface_ObjectRelease(ptr, self, arg);
        self->unk00 = nullptr;
        self->unk08 = 0;
    } else {
        self->unk08 = 0;
    }
}
}   // namespace ns_std_Callable_base_lambda_6d435926_0_dtor

// @f4 0x1412a65f0
namespace ns_std_Callable_obj_lambda_6d435926_0_dtor {
extern "C" void Scaleform_GFx_Value_ObjectInterface_ObjectRelease(void* ptr, void* self, void* arg);

struct Scaleform_GFx_Value_SetUndefined_Struct {
    void* unk00;
    uint32_t unk08;
    uint32_t unk0c;
    void* unk10;
};

extern "C" void std_Callable_obj_lambda_6d435926_0_dtor(Scaleform_GFx_Value_SetUndefined_Struct* self)
{
    uint32_t bits = self->unk08;
    uint8_t shifted = static_cast<uint8_t>(bits >> 6);
    if ((shifted & 1) != 0) {
        void* ptr = self->unk00;
        void* arg = self->unk10;
        Scaleform_GFx_Value_ObjectInterface_ObjectRelease(ptr, self, arg);
        self->unk00 = nullptr;
        self->unk08 = 0;
    } else {
        self->unk08 = 0;
    }
}
}   // namespace ns_std_Callable_obj_lambda_6d435926_0_dtor

// @f4 0x1412a6640  VC/functional:516
namespace ns_std_Func_class_dtor_MainMenu {
// Private stand-in (Q5 debt): block released through its vft slot 4.
struct OwnedBlock239D {
    virtual void open();     // 0x00
    virtual void close();    // 0x08
    virtual void sync();     // 0x10
    virtual void query();    // 0x18
    virtual void releaseOwner(bool keep);   // 0x20
    unsigned long long f08;
    unsigned long long f10;
    unsigned long long back;  // 0x18 — owner link, cleared after release
    unsigned long long f20;
};

struct OwnerBlock239D {
    char pad0000[0x18];
    OwnedBlock239D* owned;    // 0x18
};

// Gives up the owned block: ask it to release itself (it keeps its own
// memory when it is not the owner record), then detach it from this owner.
void std_Func_class_dtor_MainMenu(OwnerBlock239D* self)
{
    OwnedBlock239D* block = self->owned;

    if (block != NULL) {
        block->releaseOwner(static_cast<const void*>(block) != self);
        self->owned = NULL;
    }
}
}   // namespace ns_std_Func_class_dtor_MainMenu

// @f4 0x1412a6710  VC/functional:637
struct ObjectStub
{
    void *unk00;
    void *unk08;
    void *unk10;
    RefStub *ref;

    // src: reasoned name - releases the stored reference twice, clearing it after each release.
    void std_function_dtor_BSExternalServerStatusInfo();
};

void ObjectStub::std_function_dtor_BSExternalServerStatusInfo()
{
    RefStub *held = this->ref;
    if (held != 0) {
        held->Release(held != (RefStub *)this);
        this->ref = 0;
    }

    held = this->ref;
    if (held != 0) {
        held->Release(held != (RefStub *)this);
        this->ref = 0;
    }
}

// @f4 0x1412a6800  game/interface/menus/MainMenu.cpp:350
struct nsMainMenu_DLCChanged_ConfirmResetCallback_operator_call_Settings
{
    uint8_t unk00[0x25];
    bool    a; // 0x25
    bool    b; // 0x26
};

extern nsMainMenu_DLCChanged_ConfirmResetCallback_operator_call_Settings* appMain;
struct nsMainMenu_DLCChanged_ConfirmResetCallback_operator_call_Part;
void MainMenu_ShowLoading(nsMainMenu_DLCChanged_ConfirmResetCallback_operator_call_Part* part, void* arg);

// Reasoned: unless skipped, refreshes the part (0x10) and turns both settings on.
struct nsMainMenu_DLCChanged_ConfirmResetCallback_operator_call_Object
{
    void nsMainMenu_DLCChanged_ConfirmResetCallback_operator_call(bool skip);

    uint8_t             unk00[0x10];
    nsMainMenu_DLCChanged_ConfirmResetCallback_operator_call_Part* part; // 0x10
};

void nsMainMenu_DLCChanged_ConfirmResetCallback_operator_call_Object::nsMainMenu_DLCChanged_ConfirmResetCallback_operator_call(bool skip)
{
    if (!skip)
    {
        MainMenu_ShowLoading(part, NULL);
        nsMainMenu_DLCChanged_ConfirmResetCallback_operator_call_Settings* settings = appMain;
        settings->a = true;
        settings->b = true;
    }
}

// @f4 0x1412a6830  game/interface/menus/MainMenu.cpp:287
// Does nothing (an empty override or callback).
void nsMainMenu_DeviceSelectCallback_operator_call()
{
}

// @f4 0x1412a6840  game/interface/menus/MainMenu.cpp:308
// Does nothing (an empty override or callback).
void nsMainMenu_NoDurangoUserSignedInCallback_operator_call()
{
}

// @f4 0x1412a6860
namespace ns_std_Func_base_scalar_deleting_dtor_MainMenu {
// vftable of std::_Func_base<bool, const BSFixedString&, BSScript::TypeInfo&>.  src: RTTI
extern const void* const std_Func_base_vftable_BSPlatform_BNetResult_uint64_10[];

// The global heap and its singleton state (2 = initialised).
extern char MemoryManager_Instance_cbuffer[];
extern int MemoryManager_Instance_uiinitFence;
// Initialise the heap singleton.
void MemoryManager_UpdateInitState(void* heap, int* state);
// Free a block: heap, block, aligned.
void MemoryManager_Deallocate(void* heap, void* block, bool aligned);

// Stand-in for std::_Func_base<bool, const BSFixedString&, BSScript::TypeInfo&>.
struct EventSink {
    const void* const* vftable;

    EventSink* std_Func_base_scalar_deleting_dtor_MainMenu(uint32_t flags);
};

// src: RTTI - std::_Func_base<bool, const BSFixedString&, BSScript::TypeInfo&>, virtual function slot 0: scalar deleting destructor.
EventSink* EventSink::std_Func_base_scalar_deleting_dtor_MainMenu(uint32_t flags)
{
    vftable = std_Func_base_vftable_BSPlatform_BNetResult_uint64_10;
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_std_Func_base_scalar_deleting_dtor_MainMenu

// @f4 0x1412a68b0
namespace ns_std_Func_impl_scalar_deleting_dtor_Callable_fun_BSExternalServerStatusInfo {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t std_Func_base_vftable_BSPlatform_BNetResult_uint64_10[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* std_Func_impl_scalar_deleting_dtor_Callable_fun_BSExternalServerStatusInfo(void** self, uint32_t flags) {
    *self = std_Func_base_vftable_BSPlatform_BNetResult_uint64_10;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_std_Func_impl_scalar_deleting_dtor_Callable_fun_BSExternalServerStatusInfo

// @f4 0x1412a6900
namespace ns_std_Func_impl_scalar_deleting_dtor_lambda_6d435926 {
namespace Scaleform
{
namespace GFx
{
class Value
{
public:
    class ObjectInterface
    {
    public:
        void ObjectRelease(Value* value, void* object);
    };

    bool IsManaged() const { return ((type >> 6) & 1) != 0; }

    void Reset()
    {
        if (IsManaged())
        {
            objectInterface->ObjectRelease(this, object);
            objectInterface = 0;
        }
        type = 0;
    }

    ObjectInterface* objectInterface;
    uint32_t type;
    void* object;
};
}
}

extern char MemoryManager_Instance_cbuffer[];
extern unsigned int MemoryManager_Instance_uiinitFence;
extern const void* const std_Func_impl_vftable_lambda_6d435926[];
extern const void* const std_Func_base_vftable_BSPlatform_BNetResult_uint64_3[];

class MemoryManager
{
public:
    static MemoryManager* GetInstance()
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
    }

    void Deallocate(void* object, bool aligned);

protected:
    static void UpdateInitState(char* storage, unsigned int* state);
};

struct SavedMenuValueCallback
{
    const void* const* callableVtable;
    Scaleform::GFx::Value capturedValue;

    void* Destroy(unsigned int flags);
};

// src: PC_PDB_2019 0x1412a6900 (scalar deleting destructor of a MainMenu lambda wrapper)
void* SavedMenuValueCallback::Destroy(unsigned int flags)
{
    callableVtable = std_Func_impl_vftable_lambda_6d435926;
    capturedValue.Reset();
    callableVtable = std_Func_base_vftable_BSPlatform_BNetResult_uint64_3;

    if ((flags & 1) != 0)
        MemoryManager::GetInstance()->Deallocate(this, false);

    return this;
}
}   // namespace ns_std_Func_impl_scalar_deleting_dtor_lambda_6d435926

// @f4 0x1412a69a0
namespace ns_std_Func_impl_scalar_deleting_dtor_lambda_a83b60c3 {
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
extern const void* std_Func_base_vftable_BSPlatform_BNetResult_uint64_3[];

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

struct PlatformResultCallback
{
    const void* dispatch;
};

PlatformResultCallback* std_Func_impl_scalar_deleting_dtor_lambda_a83b60c3(PlatformResultCallback* callback, uint32_t flags)
{
    callback->dispatch = std_Func_base_vftable_BSPlatform_BNetResult_uint64_3;
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, callback, false);
    }
    return callback;
}
}   // namespace ns_std_Func_impl_scalar_deleting_dtor_lambda_a83b60c3

// @f4 0x1412a69f0
namespace ns_std_Func_impl_scalar_deleting_dtor_lambda_c4414c9f {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t std_Func_base_vftable[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* std_Func_impl_scalar_deleting_dtor_lambda_c4414c9f(void** self, uint32_t flags) {
    *self = std_Func_base_vftable;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_std_Func_impl_scalar_deleting_dtor_lambda_c4414c9f

// @f4 0x1412a6a40
namespace ns_std_Func_impl_scalar_deleting_dtor_lambda_c917cf2a {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t std_Func_base_vftable_BSPlatform_BNetResult_uint64_6[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* std_Func_impl_scalar_deleting_dtor_lambda_c917cf2a(void** self, uint32_t flags) {
    *self = std_Func_base_vftable_BSPlatform_BNetResult_uint64_6;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_std_Func_impl_scalar_deleting_dtor_lambda_c917cf2a

// @f4 0x1412a6a90
namespace ns_nsMainMenu_DLCChanged_ConfirmResetCallback_scalar_deleting_dtor {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

// src: RTTI (IMessageBoxCallback, vtable slot 0 is its scalar deleting destructor)
class IMessageBoxCallback
{
public:
	virtual ~IMessageBoxCallback() {}

	void* nsMainMenu_DLCChanged_ConfirmResetCallback_scalar_deleting_dtor(unsigned int flags);
};

void* IMessageBoxCallback::nsMainMenu_DLCChanged_ConfirmResetCallback_scalar_deleting_dtor(unsigned int flags)
{
	this->IMessageBoxCallback::~IMessageBoxCallback();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_nsMainMenu_DLCChanged_ConfirmResetCallback_scalar_deleting_dtor

// @f4 0x1412a6ae0
namespace ns_nsMainMenu_DeviceSelectCallback_scalar_deleting_dtor {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

// src: RTTI (IMessageBoxCallback, vtable slot 0 is its scalar deleting destructor)
class IMessageBoxCallback
{
public:
	virtual ~IMessageBoxCallback() {}

	void* nsMainMenu_DeviceSelectCallback_scalar_deleting_dtor(unsigned int flags);
};

void* IMessageBoxCallback::nsMainMenu_DeviceSelectCallback_scalar_deleting_dtor(unsigned int flags)
{
	this->IMessageBoxCallback::~IMessageBoxCallback();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_nsMainMenu_DeviceSelectCallback_scalar_deleting_dtor

// @f4 0x1412a6b30
namespace ns_MainMenu_scalar_deleting_dtor {
extern "C" void MainMenu_dtor(void *obj);

extern "C" AllocatorStub *Scaleform_Memory_pGlobalHeap;

struct MainMenu
{
    // src: reasoned name - runs the base teardown and then, when the flag asks, returns the block to the global allocator.
    void *MainMenu_scalar_deleting_dtor(unsigned int flag);
};

void *MainMenu::MainMenu_scalar_deleting_dtor(unsigned int flag)
{
    MainMenu_dtor(this);

    if (flag & 1)
        Scaleform_Memory_pGlobalHeap->Free(this);

    return this;
}
}   // namespace ns_MainMenu_scalar_deleting_dtor

// @f4 0x1412a6b70
namespace ns_nsMainMenu_NoDurangoUserSignedInCallback_scalar_deleting_dtor {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

// src: RTTI (IMessageBoxCallback, vtable slot 0 is its scalar deleting destructor)
class IMessageBoxCallback
{
public:
	virtual ~IMessageBoxCallback() {}

	void* nsMainMenu_NoDurangoUserSignedInCallback_scalar_deleting_dtor(unsigned int flags);
};

void* IMessageBoxCallback::nsMainMenu_NoDurangoUserSignedInCallback_scalar_deleting_dtor(unsigned int flags)
{
	this->IMessageBoxCallback::~IMessageBoxCallback();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_nsMainMenu_NoDurangoUserSignedInCallback_scalar_deleting_dtor

// @f4 0x1412a6c80  bssystemutilities/BSSystemUtility.h:236
void std_function_void_cdecl_void_operator_assign(char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void BSSystemUtility_SetNoUserWarningCallback(char* self, char* val)
{
    std_function_void_cdecl_void_operator_assign((self + 0xC0));
    char* value2 = *reinterpret_cast<char**>((val + 0x18));
    if (value2 != 0) {
        char* value3 = *reinterpret_cast<char**>(value2);
        bool value4 = value2 != val;
        (*reinterpret_cast<void (***)(char*, bool)>(value2))[4](value2, value4);
        *reinterpret_cast<char**>((val + 0x18)) = 0;
    }
    char* value7 = *reinterpret_cast<char**>((val + 0x18));
    if (value7 != 0) {
        char* value8 = *reinterpret_cast<char**>(value7);
        bool value9 = value7 != val;
        (*reinterpret_cast<void (***)(char*, bool)>(value7))[4](value7, value9);
        *reinterpret_cast<char**>((val + 0x18)) = 0;
    }
}

// @f4 0x1412a6ce0  game/interface/menus/MainMenu.cpp:264
namespace ns_nsMainMenu_TriggerMainMenuMusic {
extern const char str_empty[];
extern char* nsMainMenu_strMainMenuMusicFilename_pString;
extern uint16_t nsMainMenu_MainMusicAttenuation;
extern bool nsMainMenu_MusicCategoryApplied;

struct MusicPath {
    char buffer[0x104];
    char* path;
};

struct ID {
    uint64_t unk00;
    uint64_t unk08;
};

struct AudioManager;
struct MusicCache;
extern MusicCache nsMainMenu_hMainMenuMusicHandle;

char* BSResource_PrepareName(char* buffer, uint32_t size, const char* base, const char* folder);
void BSResource_ID_ctor_char_BSResourceID(ID* key, const char* path);
AudioManager* BSAudioManager_QInstance();
void BSAudioManager_GetSoundHandleByFile(AudioManager* manager, MusicCache* cache, ID* key, uint32_t type, uint8_t flags, const char* base);
void BSSoundHandle_SetStaticAttenuation(MusicCache* cache, uint16_t volume);
void BSSoundHandle_Play(MusicCache* cache);

// Points the music cache at the data folder's music directory.
void nsMainMenu_TriggerMainMenuMusic() {
    MusicPath music;
    music.path = BSResource_PrepareName(music.buffer, sizeof(music.buffer), nsMainMenu_strMainMenuMusicFilename_pString ? nsMainMenu_strMainMenuMusicFilename_pString : str_empty, "music\\");
    ID tmpID;
    BSResource_ID_ctor_char_BSResourceID(&tmpID, music.path);
    BSAudioManager_GetSoundHandleByFile(BSAudioManager_QInstance(), &nsMainMenu_hMainMenuMusicHandle, &tmpID, 0x30, 0x80, nsMainMenu_strMainMenuMusicFilename_pString ? nsMainMenu_strMainMenuMusicFilename_pString : str_empty);
    BSSoundHandle_SetStaticAttenuation(&nsMainMenu_hMainMenuMusicHandle, nsMainMenu_MainMusicAttenuation);
    BSSoundHandle_Play(&nsMainMenu_hMainMenuMusicHandle);
    nsMainMenu_MusicCategoryApplied = false;
}
}   // namespace ns_nsMainMenu_TriggerMainMenuMusic

// @f4 0x1412a6da0  VC/functional:239
namespace ns_std_Func_impl_Copy_Callable_fun_BSExternalServerStatusInfo {
extern char std_Func_impl_vftable_Callable_fun_BSExternalServerStatusInfo;
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void* MemoryManager_Allocate(void* heap, size_t size, uint32_t alignment, bool flag);
void MemoryManager_UpdateInitState(void* heap, void* flag);

namespace std {
__declspec(dllimport) __declspec(noreturn) void __cdecl _Xbad_alloc();
}

// Copies the payload of the source into a block; allocates the block when none is supplied.
CopyableBlock* std_Func_impl_Copy_Callable_fun_BSExternalServerStatusInfo(CopyableBlock* source, CopyableBlock* _Where) {
    if (_Where == nullptr) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        _Where = static_cast<CopyableBlock*>(MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x18, 0, false));
        if (_Where == nullptr) {
            std::_Xbad_alloc();
        }
    }
    _Where->vtable = &std_Func_impl_vftable_Callable_fun_BSExternalServerStatusInfo;
    _Where->payload = source->payload;
    return _Where;
}
}   // namespace ns_std_Func_impl_Copy_Callable_fun_BSExternalServerStatusInfo

// @f4 0x1412a6e10  VC/functional:239
namespace ns_std_Func_impl_Copy_lambda_6d435926 {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

// The lambda wrapper's vtable.  src: RTTI (??_7?$_Func_impl@U?$_Callable_obj@V<lambda_...)
extern "C" unsigned char std_Func_impl_vftable_lambda_6d435926[];

// Memory-manager state and the "manager ready" notifier.  src: reasoned name
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" uint8_t MemoryManager_Instance_cbuffer[];
extern "C" void MemoryManager_UpdateInitState(void* manager, uint32_t* state);

// Takes a second reference to a captured handle.  src: reasoned name
extern "C" void Scaleform_GFx_Value_ObjectInterface_ObjectAddRef(void* src, void** dst, void* type);

// The capture's flag word; bit 6 marks a reference the copy has to own.
// src: reasoned name
typedef union
{
    uint32_t raw;
    struct
    {
        uint32_t low : 6;
        uint32_t owned : 1;
        uint32_t high : 25;
    } f;
} CaptureFlags;

// The two-pointer tail of the capture.  src: reasoned name
typedef struct
{
    void* value;   // 0x00
    void* extra;   // 0x08
} CaptureTail;

// The captured state of the lambda: a handle, its flags and the tail.
// src: reasoned name
struct Capture
{
    void* handle;        // 0x00
    CaptureFlags flags;  // 0x08
    CaptureTail tail;    // 0x10

    Capture() : handle(0), flags(), tail() {}

    // Copies the capture; an owned handle is re-referenced through the helper.
    // src: reasoned name
    __forceinline Capture(const Capture& other)
        : handle(0), flags(other.flags), tail(other.tail)
    {
        bool owned = other.flags.f.owned != 0;
        if (owned)
            Scaleform_GFx_Value_ObjectInterface_ObjectAddRef(handle = other.handle, &handle, tail.value);
    }
};

// The callable the table stores: a vtable and the captured state.
// src: reasoned name
struct FuncImpl
{
    void* vtbl;      // 0x00
    Capture cap;     // 0x08

    __forceinline FuncImpl(const FuncImpl& other) : vtbl(std_Func_impl_vftable_lambda_6d435926), cap(other.cap) {}
};

// Allocates (if needed) and copy-constructs one callable wrapper.
// src: reasoned name
FuncImpl* CopyFunc(FuncImpl* src, FuncImpl* _Where)
{
    if (!_Where)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        _Where = (FuncImpl*)((MemoryManager*)MemoryManager_Instance_cbuffer)->Allocate(0x30, 0, false);
        if (!_Where)
            std::_Xbad_alloc();
    }
    ::new (_Where) FuncImpl(*src);
    return _Where;
}
}   // namespace ns_std_Func_impl_Copy_lambda_6d435926

// @f4 0x1412a6ec0  VC/functional:239
namespace ns_std_Func_impl_Copy_lambda_a83b60c3 {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* apManager, int* apState);
namespace std
{
	__declspec(noreturn) __declspec(dllimport) void __cdecl _Xbad_alloc();
}

struct Object
{
	void** pVtable;
	unsigned int u8;
	char pad0c[0x4];
};
extern void* std_Func_impl_vftable_lambda_a83b60c3[];

Object* std_Func_impl_Copy_lambda_a83b60c3(Object* apThis, void* _Where)
{
	if (!_Where)
	{
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		_Where = MemoryManager_Instance_cbuffer.Allocate(0x10, 0, false);
		if (!_Where)
			std::_Xbad_alloc();
	}
	Object* pObject = static_cast<Object*>(_Where);
	pObject->pVtable = std_Func_impl_vftable_lambda_a83b60c3;
	pObject->u8 = apThis->u8;
	return pObject;
}
}   // namespace ns_std_Func_impl_Copy_lambda_a83b60c3

// @f4 0x1412a6f30  VC/functional:239
namespace ns_std_Func_impl_Copy_lambda_c4414c9f {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* apManager, int* apState);
namespace std
{
	__declspec(noreturn) __declspec(dllimport) void __cdecl _Xbad_alloc();
}

struct Object
{
	void** pVtable;
	char pad08[0x8];
};
extern void* std_Func_impl_vftable_lambda_c4414c9f[];

Object* std_Func_impl_Copy_lambda_c4414c9f(Object* apThis, void* _Where)
{
	if (!_Where)
	{
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		_Where = MemoryManager_Instance_cbuffer.Allocate(0x10, 0, false);
		if (!_Where)
			std::_Xbad_alloc();
	}
	Object* pObject = static_cast<Object*>(_Where);
	pObject->pVtable = std_Func_impl_vftable_lambda_c4414c9f;
	return pObject;
}
}   // namespace ns_std_Func_impl_Copy_lambda_c4414c9f

// @f4 0x1412a6f90  VC/functional:239
namespace ns_std_Func_impl_Copy_lambda_c917cf2a {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* apManager, int* apState);
namespace std
{
	__declspec(noreturn) __declspec(dllimport) void __cdecl _Xbad_alloc();
}

struct Object
{
	void** pVtable;
	char pad08[0x8];
};
extern void* std_Func_impl_vftable_lambda_c917cf2a[];

Object* std_Func_impl_Copy_lambda_c917cf2a(Object* apThis, void* _Where)
{
	if (!_Where)
	{
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		_Where = MemoryManager_Instance_cbuffer.Allocate(0x10, 0, false);
		if (!_Where)
			std::_Xbad_alloc();
	}
	Object* pObject = static_cast<Object*>(_Where);
	pObject->pVtable = std_Func_impl_vftable_lambda_c917cf2a;
	return pObject;
}
}   // namespace ns_std_Func_impl_Copy_lambda_c917cf2a

// @f4 0x1412a6ff0  VC/functional:239
namespace ns_std_Func_impl_Delete_this_Callable_fun_BSExternalServerStatusInfo {
// src: RTTI. std::_Func_impl<std::_Callable_fun<void (*)(BSPlatform::BNetResult, unsigned __int64, const BSPlatform::BSExternalServerStatusInfo&)>, std::allocator<std::function<void (BSPlatform::BNetResult, unsigned __int64, const BSPlatform::BSExternalServerStatusInfo&)>>, ...>,
// virtual slot 4: _Delete_this (VS2012 <functional>: destroy through the virtual destructor, then free the block
// through the MemoryManager).

extern int MemoryManager_Instance_uiinitFence;           // MemoryManager singleton init state
extern char MemoryManager_Instance_cbuffer;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void MemoryManager_Deallocate(void* manager, void* block, bool alignedBlock);

struct MemoryManagerAllocator
{
    template <class T> void destroy(T* object) { object->~T(); }
    void deallocate(void* block, size_t)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
    }
};

struct BNetServerStatusCallbackFuncImpl
{
    virtual BNetServerStatusCallbackFuncImpl* _Copy(void* where) = 0;
    virtual BNetServerStatusCallbackFuncImpl* _Move(void* where) = 0;
    virtual void _Do_call(int result, unsigned __int64 context, const void* info) = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~BNetServerStatusCallbackFuncImpl() {}

    MemoryManagerAllocator allocator;
};

void BNetServerStatusCallbackFuncImpl::_Delete_this(bool _Deallocate)
{
    MemoryManagerAllocator al = allocator;
    al.destroy(this);
    if (_Deallocate)
        al.deallocate(this, 1);
}
}   // namespace ns_std_Func_impl_Delete_this_Callable_fun_BSExternalServerStatusInfo

// @f4 0x1412a7050  VC/functional:239
namespace ns_std_Func_impl_Delete_this_lambda_6d435926 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_6d435926...>, std::allocator<...>, ...>, virtual slot 4:
// _Delete_this (VS2012 <functional>: destroy through the virtual destructor, then free the block through
// the MemoryManager).

extern int MemoryManager_Instance_uiinitFence;           // MemoryManager singleton init state
extern char MemoryManager_Instance_cbuffer;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void MemoryManager_Deallocate(void* manager, void* block, bool alignedBlock);

struct MemoryManagerAllocator
{
    template <class T> void destroy(T* object) { object->~T(); }
    void deallocate(void* block, size_t)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
    }
};

struct Lambda6d435926FuncImpl
{
    virtual Lambda6d435926FuncImpl* _Copy(void* where) = 0;
    virtual Lambda6d435926FuncImpl* _Move(void* where) = 0;
    virtual void _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~Lambda6d435926FuncImpl() {}

    MemoryManagerAllocator allocator;
};

void Lambda6d435926FuncImpl::_Delete_this(bool _Deallocate)
{
    MemoryManagerAllocator al = allocator;
    al.destroy(this);
    if (_Deallocate)
        al.deallocate(this, 1);
}
}   // namespace ns_std_Func_impl_Delete_this_lambda_6d435926

// @f4 0x1412a70b0  VC/functional:239
namespace ns_std_Func_impl_Delete_this_lambda_a83b60c3 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_a83b60c3...>, std::allocator<...>, ...>, virtual slot 4:
// _Delete_this (VS2012 <functional>: destroy through the virtual destructor, then free the block through
// the MemoryManager).

extern int MemoryManager_Instance_uiinitFence;           // MemoryManager singleton init state
extern char MemoryManager_Instance_cbuffer;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void MemoryManager_Deallocate(void* manager, void* block, bool alignedBlock);

struct MemoryManagerAllocator
{
    template <class T> void destroy(T* object) { object->~T(); }
    void deallocate(void* block, size_t)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
    }
};

struct Lambdaa83b60c3FuncImpl
{
    virtual Lambdaa83b60c3FuncImpl* _Copy(void* where) = 0;
    virtual Lambdaa83b60c3FuncImpl* _Move(void* where) = 0;
    virtual void _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~Lambdaa83b60c3FuncImpl() {}

    MemoryManagerAllocator allocator;
};

void Lambdaa83b60c3FuncImpl::_Delete_this(bool _Deallocate)
{
    MemoryManagerAllocator al = allocator;
    al.destroy(this);
    if (_Deallocate)
        al.deallocate(this, 1);
}
}   // namespace ns_std_Func_impl_Delete_this_lambda_a83b60c3

// @f4 0x1412a7110  VC/functional:239
namespace ns_std_Func_impl_Delete_this_lambda_c4414c9f {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_c4414c9f...>, std::allocator<...>, ...>, virtual slot 4:
// _Delete_this (VS2012 <functional>: destroy through the virtual destructor, then free the block through
// the MemoryManager).

extern int MemoryManager_Instance_uiinitFence;           // MemoryManager singleton init state
extern char MemoryManager_Instance_cbuffer;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void MemoryManager_Deallocate(void* manager, void* block, bool alignedBlock);

struct MemoryManagerAllocator
{
    template <class T> void destroy(T* object) { object->~T(); }
    void deallocate(void* block, size_t)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
    }
};

struct Lambdac4414c9fFuncImpl
{
    virtual Lambdac4414c9fFuncImpl* _Copy(void* where) = 0;
    virtual Lambdac4414c9fFuncImpl* _Move(void* where) = 0;
    virtual void _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~Lambdac4414c9fFuncImpl() {}

    MemoryManagerAllocator allocator;
};

void Lambdac4414c9fFuncImpl::_Delete_this(bool _Deallocate)
{
    MemoryManagerAllocator al = allocator;
    al.destroy(this);
    if (_Deallocate)
        al.deallocate(this, 1);
}
}   // namespace ns_std_Func_impl_Delete_this_lambda_c4414c9f

// @f4 0x1412a7170  VC/functional:239
namespace ns_std_Func_impl_Delete_this_lambda_c917cf2a {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_c917cf2a...>, std::allocator<...>, ...>, virtual slot 4:
// _Delete_this (VS2012 <functional>: destroy through the virtual destructor, then free the block through
// the MemoryManager).

extern int MemoryManager_Instance_uiinitFence;           // MemoryManager singleton init state
extern char MemoryManager_Instance_cbuffer;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void MemoryManager_Deallocate(void* manager, void* block, bool alignedBlock);

struct MemoryManagerAllocator
{
    template <class T> void destroy(T* object) { object->~T(); }
    void deallocate(void* block, size_t)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
    }
};

struct Lambdac917cf2aFuncImpl
{
    virtual Lambdac917cf2aFuncImpl* _Copy(void* where) = 0;
    virtual Lambdac917cf2aFuncImpl* _Move(void* where) = 0;
    virtual void _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~Lambdac917cf2aFuncImpl() {}

    MemoryManagerAllocator allocator;
};

void Lambdac917cf2aFuncImpl::_Delete_this(bool _Deallocate)
{
    MemoryManagerAllocator al = allocator;
    al.destroy(this);
    if (_Deallocate)
        al.deallocate(this, 1);
}
}   // namespace ns_std_Func_impl_Delete_this_lambda_c917cf2a

// @f4 0x1412a71d0  VC/functional:239
void std_Func_impl_Do_call_Callable_fun_BSExternalServerStatusInfo(Thunk* apThis, int* apA, void** apB, void* apC)
{
	apThis->pFunc(*apA, *apB, apC);
}

// @f4 0x1412a71f0  VC/functional:239
void MainMenu_lambda_6d435926_operator_call(void* self, int value, void* ptr);

void std_Func_impl_Do_call_lambda_6d435926(void* self, int* _V0, void** _V1)
{
    MainMenu_lambda_6d435926_operator_call((char*)self + 8, *_V0, *_V1);
}

// @f4 0x1412a7200  VC/functional:239
void MainMenu_lambda_a83b60c3_operator_call(void* self, int value, void* ptr);

void std_Func_impl_Do_call_lambda_a83b60c3(void* self, int* _V0, void** _V1)
{
    MainMenu_lambda_a83b60c3_operator_call((char*)self + 8, *_V0, *_V1);
}

// @f4 0x1412a7210  VC/functional:239
namespace ns_std_Func_impl_Do_call_lambda_c4414c9f {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void MainMenu_lambda_c4414c9f_operator_call(void*);

void std_Func_impl_Do_call_lambda_c4414c9f(Object* apArg1)
{
    MainMenu_lambda_c4414c9f_operator_call(&apArg1->m8);
}
}   // namespace ns_std_Func_impl_Do_call_lambda_c4414c9f

// @f4 0x1412a7220  VC/functional:239
namespace ns_std_Func_impl_Do_call_lambda_c917cf2a {
float BSTArray_CopyTo_BSLegalDocument(char*, char*);
float LoginFunctions_PopulateEULA(float);
extern char LoginFunctions_LegalDocsA[];

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
float std_Func_impl_Do_call_lambda_c917cf2a(char* self, char* _V0, char* _V1, char* _V2)
{
    uint32_t value1 = *reinterpret_cast<uint32_t*>(_V0);
    float result2 = BSTArray_CopyTo_BSLegalDocument(_V2, LoginFunctions_LegalDocsA);
    if (value1 == 0) {
        return LoginFunctions_PopulateEULA(result2);
    }
    return result2;
}
}   // namespace ns_std_Func_impl_Do_call_lambda_c917cf2a

// @f4 0x1412a72e0  VC/functional:239
namespace ns_std_Func_impl_Get_Callable_fun_BSExternalServerStatusInfo {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get_Callable_fun_BSExternalServerStatusInfo(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_std_Func_impl_Get_Callable_fun_BSExternalServerStatusInfo

// @f4 0x1412a72f0  VC/functional:239
namespace ns_std_Func_impl_Get_lambda_6d435926 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get_lambda_6d435926(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_std_Func_impl_Get_lambda_6d435926

// @f4 0x1412a7300  VC/functional:239
namespace ns_std_Func_impl_Get_lambda_a83b60c3 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get_lambda_a83b60c3(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_std_Func_impl_Get_lambda_a83b60c3

// @f4 0x1412a7310  VC/functional:239
namespace ns_std_Func_impl_Get_lambda_c4414c9f {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get_lambda_c4414c9f(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_std_Func_impl_Get_lambda_c4414c9f

// @f4 0x1412a7320  VC/functional:239
namespace ns_std_Func_impl_Get_lambda_c917cf2a {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get_lambda_c917cf2a(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_std_Func_impl_Get_lambda_c917cf2a

// @f4 0x1412a7330  VC/functional:516
struct ObjectWithPointer18 {
  void *unk00;
  void *unk08;
  void *unk10;
  void *pointer18;
};

bool std_Func_class_Local_BSExternalServerStatusInfo(ObjectWithPointer18 *object) {
  return object->pointer18 == object;
}

// @f4 0x1412a7340  VC/functional:239
namespace ns_std_Func_impl_Move_Callable_fun_BSExternalServerStatusInfo {
extern char std_Func_impl_vftable_Callable_fun_BSExternalServerStatusInfo;
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void* MemoryManager_Allocate(void* heap, size_t size, uint32_t alignment, bool flag);
void MemoryManager_UpdateInitState(void* heap, void* flag);

namespace std {
__declspec(dllimport) __declspec(noreturn) void __cdecl _Xbad_alloc();
}

// Copies the payload of the source into a block; allocates the block when none is supplied.
CopyableBlock* std_Func_impl_Move_Callable_fun_BSExternalServerStatusInfo(CopyableBlock* source, CopyableBlock* _Where) {
    if (_Where == nullptr) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        _Where = static_cast<CopyableBlock*>(MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x18, 0, false));
        if (_Where == nullptr) {
            std::_Xbad_alloc();
        }
    }
    _Where->vtable = &std_Func_impl_vftable_Callable_fun_BSExternalServerStatusInfo;
    _Where->payload = source->payload;
    return _Where;
}
}   // namespace ns_std_Func_impl_Move_Callable_fun_BSExternalServerStatusInfo

// @f4 0x1412a73b0  VC/functional:239
namespace ns_std_Func_impl_Move_lambda_6d435926 {
// The lambda wrapper's vtable.  src: RTTI (??_7?$_Func_impl@U?$_Callable_obj@V<lambda_...)
extern "C" unsigned char std_Func_impl_vftable_lambda_6d435926[];

// Memory-manager state and the "manager ready" notifier.  src: reasoned name
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" uint8_t MemoryManager_Instance_cbuffer[];
extern "C" void MemoryManager_UpdateInitState(void* manager, uint32_t* state);

// Takes a second reference to a captured handle.  src: reasoned name
extern "C" void Scaleform_GFx_Value_ObjectInterface_ObjectAddRef(void* src, void** dst, void* type);

// The capture's flag word; bit 6 marks a reference the copy has to own.
// src: reasoned name
typedef union
{
    uint32_t raw;
    struct
    {
        uint32_t low : 6;
        uint32_t owned : 1;
        uint32_t high : 25;
    } f;
} CaptureFlags;

// The two-pointer tail of the capture.  src: reasoned name
typedef struct
{
    void* value;   // 0x00
    void* extra;   // 0x08
} CaptureTail;

// The captured state of the lambda: a handle, its flags and the tail.
// src: reasoned name
struct Capture
{
    void* handle;        // 0x00
    CaptureFlags flags;  // 0x08
    CaptureTail tail;    // 0x10

    Capture() : handle(0), flags(), tail() {}

    // Copies the capture; an owned handle is re-referenced through the helper.
    // src: reasoned name
    __forceinline Capture(const Capture& other)
        : handle(0), flags(other.flags), tail(other.tail)
    {
        bool owned = other.flags.f.owned != 0;
        if (owned)
            Scaleform_GFx_Value_ObjectInterface_ObjectAddRef(handle = other.handle, &handle, tail.value);
    }
};

// The callable the table stores: a vtable and the captured state.
// src: reasoned name
struct FuncImpl
{
    void* vtbl;      // 0x00
    Capture cap;     // 0x08

    __forceinline FuncImpl(const FuncImpl& other) : vtbl(std_Func_impl_vftable_lambda_6d435926), cap(other.cap) {}
};

// Allocates (if needed) and copy-constructs one callable wrapper.
// src: reasoned name
FuncImpl* CopyFunc(FuncImpl* src, FuncImpl* _Where)
{
    if (!_Where)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        _Where = (FuncImpl*)((MemoryManager*)MemoryManager_Instance_cbuffer)->Allocate(0x30, 0, false);
        if (!_Where)
            std::_Xbad_alloc();
    }
    ::new (_Where) FuncImpl(*src);
    return _Where;
}
}   // namespace ns_std_Func_impl_Move_lambda_6d435926

// @f4 0x1412a7460  VC/functional:239
namespace ns_std_Func_impl_Move_lambda_a83b60c3 {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* apManager, int* apState);
namespace std
{
	__declspec(noreturn) __declspec(dllimport) void __cdecl _Xbad_alloc();
}

struct Object
{
	void** pVtable;
	unsigned int u8;
	char pad0c[0x4];
};
extern void* std_Func_impl_vftable_lambda_a83b60c3[];

Object* std_Func_impl_Move_lambda_a83b60c3(Object* apThis, void* _Where)
{
	if (!_Where)
	{
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		_Where = MemoryManager_Instance_cbuffer.Allocate(0x10, 0, false);
		if (!_Where)
			std::_Xbad_alloc();
	}
	Object* pObject = static_cast<Object*>(_Where);
	pObject->pVtable = std_Func_impl_vftable_lambda_a83b60c3;
	pObject->u8 = apThis->u8;
	return pObject;
}
}   // namespace ns_std_Func_impl_Move_lambda_a83b60c3

// @f4 0x1412a74d0  VC/functional:239
namespace ns_std_Func_impl_Move_lambda_c4414c9f {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* apManager, int* apState);
namespace std
{
	__declspec(noreturn) __declspec(dllimport) void __cdecl _Xbad_alloc();
}

struct Object
{
	void** pVtable;
	char pad08[0x8];
};
extern void* std_Func_impl_vftable_lambda_c4414c9f[];

Object* std_Func_impl_Move_lambda_c4414c9f(Object* apThis, void* _Where)
{
	if (!_Where)
	{
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		_Where = MemoryManager_Instance_cbuffer.Allocate(0x10, 0, false);
		if (!_Where)
			std::_Xbad_alloc();
	}
	Object* pObject = static_cast<Object*>(_Where);
	pObject->pVtable = std_Func_impl_vftable_lambda_c4414c9f;
	return pObject;
}
}   // namespace ns_std_Func_impl_Move_lambda_c4414c9f

// @f4 0x1412a7530  VC/functional:239
namespace ns_std_Func_impl_Move_lambda_c917cf2a {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* apManager, int* apState);
namespace std
{
	__declspec(noreturn) __declspec(dllimport) void __cdecl _Xbad_alloc();
}

struct Object
{
	void** pVtable;
	char pad08[0x8];
};
extern void* std_Func_impl_vftable_lambda_c917cf2a[];

Object* std_Func_impl_Move_lambda_c917cf2a(Object* apThis, void* _Where)
{
	if (!_Where)
	{
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		_Where = MemoryManager_Instance_cbuffer.Allocate(0x10, 0, false);
		if (!_Where)
			std::_Xbad_alloc();
	}
	Object* pObject = static_cast<Object*>(_Where);
	pObject->pVtable = std_Func_impl_vftable_lambda_c917cf2a;
	return pObject;
}
}   // namespace ns_std_Func_impl_Move_lambda_c917cf2a

// @f4 0x1412a7590  VC/functional:514
namespace ns_std_Func_class_Reset_Func_class {
// An object whose first virtual entry produces the replacement value.  src: reasoned name
class Object {
public:
    virtual void* Clone(void* owner);
};

// A holder of an object pointer through which a value is acquired.  src: reasoned name
class Holder {
public:
    void* pad000[3];
    Object* object;  // 0x18
};

// Acquires the replacement of the holder's object, passing the requesting holder when the
// object refers back to it.  src: reasoned name
void std_Func_class_Reset_Func_class(Holder* self, Holder* _Right)
{
    Object* object = _Right->object;
    if (object == NULL) {
        self->object = object;
        return;
    }
    if ((void*)object == _Right) {
        self->object = (Object*)object->Clone(self);
        return;
    }
    self->object = (Object*)object->Clone(NULL);
}
}   // namespace ns_std_Func_class_Reset_Func_class

// @f4 0x1412a75f0  VC/functional:239
extern char void_cdecl_enum_BSPlatform_BNetResult_unsigned_int64_BSPlatform_BSExternalServerStatusInfo_const_ptr;

class BGSProcedureRangeExecState
{
public:
    const void* std_Func_impl_Target_type_Callable_fun_BSExternalServerStatusInfo() const;
};

const void* BGSProcedureRangeExecState::std_Func_impl_Target_type_Callable_fun_BSExternalServerStatusInfo() const
{
    return &void_cdecl_enum_BSPlatform_BNetResult_unsigned_int64_BSPlatform_BSExternalServerStatusInfo_const_ptr;
}

// @f4 0x1412a7600  VC/functional:239
// src: reasoned name

extern unsigned char lambda_6d435926_RTTI_Type_Descriptor[];

void* std_Func_impl_Target_type_lambda_6d435926()
{
    return lambda_6d435926_RTTI_Type_Descriptor;
}

// @f4 0x1412a7610  VC/functional:239
// src: reasoned name

extern unsigned char lambda_a83b60c3_RTTI_Type_Descriptor[];

void* std_Func_impl_Target_type_lambda_a83b60c3()
{
    return lambda_a83b60c3_RTTI_Type_Descriptor;
}

// @f4 0x1412a7620  VC/functional:239
// src: reasoned name

extern unsigned char lambda_c4414c9f_RTTI_Type_Descriptor[];

void* std_Func_impl_Target_type_lambda_c4414c9f()
{
    return lambda_c4414c9f_RTTI_Type_Descriptor;
}

// @f4 0x1412a7630  VC/functional:239
// src: reasoned name

extern unsigned char lambda_c917cf2a_RTTI_Type_Descriptor[];

void* std_Func_impl_Target_type_lambda_c917cf2a()
{
    return lambda_c917cf2a_RTTI_Type_Descriptor;
}

// @f4 0x1412a7640  VC/functional:516
namespace ns_std_Func_class_Tidy_MainMenu {
// Private stand-in (Q5 debt): block released through its vft slot 4.
struct OwnedBlock239D {
    virtual void open();     // 0x00
    virtual void close();    // 0x08
    virtual void sync();     // 0x10
    virtual void query();    // 0x18
    virtual void releaseOwner(bool keep);   // 0x20
    unsigned long long f08;
    unsigned long long f10;
    unsigned long long back;  // 0x18 — owner link, cleared after release
    unsigned long long f20;
};

struct OwnerBlock239D {
    char pad0000[0x18];
    OwnedBlock239D* owned;    // 0x18
};

// Gives up the owned block: ask it to release itself (it keeps its own
// memory when it is not the owner record), then detach it from this owner.
void std_Func_class_Tidy_MainMenu(OwnerBlock239D* self)
{
    OwnedBlock239D* block = self->owned;

    if (block != NULL) {
        block->releaseOwner(static_cast<const void*>(block) != self);
        self->owned = NULL;
    }
}
}   // namespace ns_std_Func_class_Tidy_MainMenu

// @f4 0x1412a7670  VC/xmemory0:590
namespace ns_std_allocator_allocate_Callable_fun_BSExternalServerStatusInfo {
class MemoryManager;
class GameAllocator;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);

// src: reasoned name from the element size and bad_alloc on overflow or allocation failure.
void* Allocate24ByteElements(GameAllocator*, size_t _Count)
{
    const size_t elementSize = 24;
    void* memory = nullptr;
    if (_Count != 0) {
        if (_Count <= SIZE_MAX / elementSize) {
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, _Count * elementSize, 0, false);
        }
        if (!memory) {
            std::_Xbad_alloc();
        }
    }
    return memory;
}
}   // namespace ns_std_allocator_allocate_Callable_fun_BSExternalServerStatusInfo

// @f4 0x1412a76e0  VC/xmemory0:590
namespace ns_std_allocator_allocate_lambda_6d435926 {
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(char* allocator, int* initFlag);
void* MemoryManager_Allocate(char* allocator, size_t bytes, int reserved0, int reserved1);

void* std_allocator_allocate_lambda_6d435926(void* self, size_t _Count)
{
    void* result = nullptr;
    if (_Count != 0) {
        if (_Count <= 0x555555555555555ULL) {
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            result = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, _Count * 48, 0, 0);
        }
        if (result == nullptr) {
            std::_Xbad_alloc();
        }
    }
    return result;
}
}   // namespace ns_std_allocator_allocate_lambda_6d435926

// @f4 0x1412a7750  VC/xmemory0:590
namespace ns_std_allocator_allocate_lambda_a83b60c3 {
// Allocator for a standard container of 16-byte elements on the game heap: allocates room for a count of elements,
// reporting bad_alloc on overflow or failure (zero elements give null).

struct MemoryManager
{
	void MemoryManager_UpdateInitState(int32_t* a_state);
	void* MemoryManager_Allocate(uint64_t a_size, uint32_t a_alignment, bool a_aligned);
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

static inline void* HeapAllocate(size_t a_size)
{
	if (MemoryManager_Instance_uiinitFence != 2)
		MemoryManager_Instance_cbuffer.MemoryManager_UpdateInitState(&MemoryManager_Instance_uiinitFence);
	return MemoryManager_Instance_cbuffer.MemoryManager_Allocate(a_size, 0, false);
}

struct Element16
{
	uint64_t unk00;  // 00
	uint64_t unk08;  // 08
};

struct HeapAllocator
{
	Element16* std_allocator_allocate_lambda_a83b60c3(size_t a_count);
};

Element16* HeapAllocator::std_allocator_allocate_lambda_a83b60c3(size_t _Count)
{
	void* memory = 0;
	if (_Count == 0)
		;
	else if ((size_t)(-1) / sizeof(Element16) < _Count ||
	         (memory = HeapAllocate(_Count * sizeof(Element16))) == 0)
		std::_Xbad_alloc();
	return static_cast<Element16*>(memory);
}
}   // namespace ns_std_allocator_allocate_lambda_a83b60c3

// @f4 0x1412a77c0  VC/xmemory0:590
namespace ns_std_allocator_allocate_lambda_c4414c9f {
// std_allocator_allocate_lambda_c4414c9f: allocates room for a_count 16-byte items from the engine heap; throws bad_alloc when the size
// overflows or the heap has no room, returns null for a count of zero.
// src: reasoned (the shape of an STL allocator's allocate over the engine heap)

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap
extern int32_t MemoryManager_Instance_uiinitFence;        // the heap start-up state: 2 once it is ready
void MemoryManager_UpdateInitState(MemoryManager* a_heap, int32_t* a_state);  // starts the heap on first use

struct Item {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
};

// The engine's allocation: start the heap if needed, then take the block from it.
inline void* HeapAllocate(size_t a_size)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Instance_cbuffer.Allocate(a_size, 0, false);
}

// The allocator object; this function does not use it.
struct Allocator {
    Item* std_allocator_allocate_lambda_c4414c9f(size_t a_count);
};

Item* Allocator::std_allocator_allocate_lambda_c4414c9f(size_t _Count)
{
    void* block = 0;
    if (_Count == 0) {
    } else if (static_cast<size_t>(-1) / sizeof(Item) < _Count ||
               (block = HeapAllocate(_Count * sizeof(Item))) == 0) {
        std::_Xbad_alloc();
    }
    return static_cast<Item*>(block);
}
}   // namespace ns_std_allocator_allocate_lambda_c4414c9f

// @f4 0x1412a7830  VC/xmemory0:590
namespace ns_std_allocator_allocate_lambda_c917cf2a {
// std_allocator_allocate_lambda_c917cf2a: allocates room for a_count 16-byte items from the engine heap; throws bad_alloc when the size
// overflows or the heap has no room, returns null for a count of zero.
// src: reasoned (the shape of an STL allocator's allocate over the engine heap)

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap
extern int32_t MemoryManager_Instance_uiinitFence;        // the heap start-up state: 2 once it is ready
void MemoryManager_UpdateInitState(MemoryManager* a_heap, int32_t* a_state);  // starts the heap on first use

struct Item {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
};

// The engine's allocation: start the heap if needed, then take the block from it.
inline void* HeapAllocate(size_t a_size)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Instance_cbuffer.Allocate(a_size, 0, false);
}

// The allocator object; this function does not use it.
struct Allocator {
    Item* std_allocator_allocate_lambda_c917cf2a(size_t a_count);
};

Item* Allocator::std_allocator_allocate_lambda_c917cf2a(size_t _Count)
{
    void* block = 0;
    if (_Count == 0) {
    } else if (static_cast<size_t>(-1) / sizeof(Item) < _Count ||
               (block = HeapAllocate(_Count * sizeof(Item))) == 0) {
        std::_Xbad_alloc();
    }
    return static_cast<Item*>(block);
}
}   // namespace ns_std_allocator_allocate_lambda_c917cf2a

// @f4 0x1412a78a0  VC/xmemory0:585
namespace ns_std_allocator_deallocate_Callable_fun_BSExternalServerStatusInfo {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void std_allocator_deallocate_Callable_fun_BSExternalServerStatusInfo(void*, void* _Ptr)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, _Ptr, false);
}
}   // namespace ns_std_allocator_deallocate_Callable_fun_BSExternalServerStatusInfo

// @f4 0x1412a78e0  VC/xmemory0:585
namespace ns_std_allocator_deallocate_lambda_6d435926 {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void std_allocator_deallocate_lambda_6d435926(void*, void* _Ptr)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, _Ptr, false);
}
}   // namespace ns_std_allocator_deallocate_lambda_6d435926

// @f4 0x1412a7920  VC/xmemory0:585
namespace ns_std_allocator_deallocate_lambda_a83b60c3 {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void std_allocator_deallocate_lambda_a83b60c3(void*, void* _Ptr)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, _Ptr, false);
}
}   // namespace ns_std_allocator_deallocate_lambda_a83b60c3

// @f4 0x1412a7960  VC/xmemory0:585
namespace ns_std_allocator_deallocate_lambda_c4414c9f {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void std_allocator_deallocate_lambda_c4414c9f(void*, void* _Ptr)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, _Ptr, false);
}
}   // namespace ns_std_allocator_deallocate_lambda_c4414c9f

// @f4 0x1412a79a0  VC/xmemory0:585
namespace ns_std_allocator_deallocate_lambda_c917cf2a {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void std_allocator_deallocate_lambda_c917cf2a(void*, void* _Ptr)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, _Ptr, false);
}
}   // namespace ns_std_allocator_deallocate_lambda_c917cf2a

// @f4 0x142acdae0  bsmain/bspointerhandlemanager.h:615
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_MainMenu {
struct HandleObject;

struct ObjectHandleSlot {
    HandleObject* object;
    uint32_t generation;
    uint32_t nextFreeSlot;
};

const int32_t HandleSlotCount = 1 << 21;
extern ObjectHandleSlot BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[HandleSlotCount];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_MainMenu();
int atexit_atonexit(void (*cleanup)());

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_MainMenu()
{
    int32_t remaining = HandleSlotCount - 1;
    ObjectHandleSlot* slot = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject;
    do {
        --remaining;
        slot->object = nullptr;
        ++slot;
    } while (remaining >= 0);

    atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_MainMenu);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_MainMenu

// @f4 0x142acdb10  bsmain/bspointerhandlemanager.h:614
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_MainMenu()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}

// @f4 0x142acdb20  bsresource/BSResourceEntryDB.h:534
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

// @f4 0x142acdb70  game/interface/menus/MainMenu.cpp:94
namespace ns_init_MainMenu_LaunchDurangoUserSignIn {
class BSFixedString;

extern BSFixedString MainMenu_LaunchDurangoUserSignIn;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_MainMenu_LaunchDurangoUserSignIn();
extern int atexit_atonexit(void (*cleanup)());

void init_MainMenu_LaunchDurangoUserSignIn()
{
    BSFixedString_ctor_char(&MainMenu_LaunchDurangoUserSignIn, "LaunchDurangoUserSignIn");
    atexit_atonexit(atexit_MainMenu_LaunchDurangoUserSignIn);
}
}   // namespace ns_init_MainMenu_LaunchDurangoUserSignIn

// @f4 0x142acdba0  game/interface/menus/MainMenu.cpp:96
namespace ns_init_MainMenu_LoadSaveListFinishedFS {
// init_MainMenu_LoadSaveListFinishedFS: static initialiser for the "LoadSaveListFinishedFS" node name string; schedules its
// release at exit.

extern BSFixedString MainMenu_LoadSaveListFinishedFS;

BSFixedString* BSFixedString_ctor_char(BSFixedString* a_string, const char* a_text);
void atexit_MainMenu_LoadSaveListFinishedFS();
int atexit_atonexit(void (*a_function)());

int init_MainMenu_LoadSaveListFinishedFS()
{
    BSFixedString_ctor_char(&MainMenu_LoadSaveListFinishedFS, "LoadSaveListFinishedFS");
    return atexit_atonexit(atexit_MainMenu_LoadSaveListFinishedFS);
}
}   // namespace ns_init_MainMenu_LoadSaveListFinishedFS

// @f4 0x142acdc00  game/interface/menus/MainMenu.cpp:93
namespace ns_init_MainMenu_RefreshUserNameAndIconFS {
class BSFixedString;

extern BSFixedString MainMenu_RefreshUserNameAndIconFS;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_MainMenu_RefreshUserNameAndIconFS();
extern int atexit_atonexit(void (*cleanup)());

void init_MainMenu_RefreshUserNameAndIconFS()
{
    BSFixedString_ctor_char(&MainMenu_RefreshUserNameAndIconFS, "RefreshUserNameAndIconFS");
    atexit_atonexit(atexit_MainMenu_RefreshUserNameAndIconFS);
}
}   // namespace ns_init_MainMenu_RefreshUserNameAndIconFS

// @f4 0x142acdc30  game/interface/menus/MainMenu.cpp:92
namespace ns_init_MainMenu_UserSignEventFS {
class BSFixedString;

extern BSFixedString MainMenu_UserSignEventFS;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_MainMenu_UserSignEventFS();
extern int atexit_atonexit(void (*cleanup)());

void init_MainMenu_UserSignEventFS()
{
    BSFixedString_ctor_char(&MainMenu_UserSignEventFS, "UserSignEventFS");
    atexit_atonexit(atexit_MainMenu_UserSignEventFS);
}
}   // namespace ns_init_MainMenu_UserSignEventFS

// @f4 0x142acdc60  game/interface/menus/MainMenu.cpp:95
namespace ns_init_MainMenu_ValidateUserFinishedFS {
class BSFixedString;

extern BSFixedString MainMenu_ValidateUserFinishedFS;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_MainMenu_ValidateUserFinishedFS();
extern int atexit_atonexit(void (*cleanup)());

void init_MainMenu_ValidateUserFinishedFS()
{
    BSFixedString_ctor_char(&MainMenu_ValidateUserFinishedFS, "ValidateUserFinishedFS");
    atexit_atonexit(atexit_MainMenu_ValidateUserFinishedFS);
}
}   // namespace ns_init_MainMenu_ValidateUserFinishedFS

// @f4 0x142acdc90  bscore/bscoremath.h:47
extern float DEG_1_MainMenu;
extern float real_41700000;
extern float DEG_15_MainMenu;

void init_DEG_15_MainMenu()
{
	DEG_15_MainMenu = real_41700000 * DEG_1_MainMenu;
}

// @f4 0x142acdcb0  bscore/bscoremath.h:44
namespace ns_init_DEG_1_MainMenu {
extern float DEG_TO_RAD_MainMenu;
extern float DEG_1_MainMenu;

void init_DEG_1_MainMenu()
{
    DEG_1_MainMenu = DEG_TO_RAD_MainMenu;
}
}   // namespace ns_init_DEG_1_MainMenu

// @f4 0x142acdcd0  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_MainMenu[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_MainMenu()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_MainMenu, 0);
}

// @f4 0x142acdce0  game/interface/menus/MainMenu.cpp:368
namespace ns_init_LoginFunctions_LoginObj {
void atexit_LoginFunctions_LoginObj();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_LoginFunctions_LoginObj()
{
    atexit_atonexit(atexit_LoginFunctions_LoginObj);
}
}   // namespace ns_init_LoginFunctions_LoginObj

// @f4 0x142acdcf0  game/interface/menus/MainMenu.cpp:367
namespace ns_init_LoginFunctions_ManagerObj {
void atexit_LoginFunctions_ManagerObj();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_LoginFunctions_ManagerObj()
{
    atexit_atonexit(atexit_LoginFunctions_ManagerObj);
}
}   // namespace ns_init_LoginFunctions_ManagerObj

// @f4 0x142acdd00  game/interface/menus/MainMenu.cpp:376
namespace ns_init_LoginFunctions_DocsAcceptedA {
extern unsigned char LoginFunctions_DocsAcceptedA[];
extern unsigned char LoginFunctions_DocsAcceptedA_iSize[];
void BSTArrayBase_ctor(void*);
void BSTArrayHeapAllocator_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_LoginFunctions_DocsAcceptedA();

void init_LoginFunctions_DocsAcceptedA()
{
    BSTArrayHeapAllocator_ctor(LoginFunctions_DocsAcceptedA);
    BSTArrayBase_ctor(LoginFunctions_DocsAcceptedA_iSize);
    atexit_atonexit(atexit_LoginFunctions_DocsAcceptedA);
}
}   // namespace ns_init_LoginFunctions_DocsAcceptedA

// @f4 0x142acdd30  game/interface/menus/MainMenu.cpp:375
namespace ns_init_LoginFunctions_LegalDocsA {
extern unsigned char LoginFunctions_LegalDocsA[];
extern unsigned char LoginFunctions_LegalDocsA_iSize[];
void BSTArrayBase_ctor(void*);
void BSTArrayHeapAllocator_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_LoginFunctions_LegalDocsA();

void init_LoginFunctions_LegalDocsA()
{
    BSTArrayHeapAllocator_ctor(LoginFunctions_LegalDocsA);
    BSTArrayBase_ctor(LoginFunctions_LegalDocsA_iSize);
    atexit_atonexit(atexit_LoginFunctions_LegalDocsA);
}
}   // namespace ns_init_LoginFunctions_LegalDocsA

// @f4 0x142acdee0  bshavok/bhkconvert.h:58
namespace ns_init_bhkConvert_fBS2HkScaleSC_MainMenu {
extern float fHk2BSScaleSC_MainMenu;
extern float fBS2HkScaleSC_MainMenu;

float init_bhkConvert_fBS2HkScaleSC_MainMenu()
{
    fBS2HkScaleSC_MainMenu = 1.0f / fHk2BSScaleSC_MainMenu;
    return 1.0f / fHk2BSScaleSC_MainMenu;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_MainMenu

// @f4 0x142acdf00  bspathfinding/MovementDefines.h:247
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_MainMenu {
extern float DEG_15_MainMenu;
extern float fMaxAngleToConsiderForwardC_MainMenu;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_MainMenu()
{
    fMaxAngleToConsiderForwardC_MainMenu = DEG_15_MainMenu;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_MainMenu

// @f4 0x142acdf20  bspathfinding/MovementDefines.h:205
namespace ns_init_Movement_Constants_fSmallAngleS_MainMenu {
extern float DEG_1_MainMenu;
extern float fSmallAngleS_MainMenu;

void init_Movement_Constants_fSmallAngleS_MainMenu()
{
    fSmallAngleS_MainMenu = DEG_1_MainMenu;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_MainMenu

// @f4 0x142acdf40  bspathfinding/MovementDefines.h:208
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_MainMenu {
extern float DEG_1_MainMenu;
extern float fSmallAngleSpeedS_MainMenu;

void init_Movement_Constants_fSmallAngleSpeedS_MainMenu()
{
    fSmallAngleSpeedS_MainMenu = DEG_1_MainMenu;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_MainMenu

// @f4 0x142acdf60  game/interface/menus/MainMenu.cpp:85
namespace ns_init_g_MainMenuFactory {
extern void* BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;
extern char BSTSingletonSDMOpStaticBuffer_UI_QBuffer_cBuffer;
void* UI_ctor(const char* registry);
uint64_t UI_RegisterMenu(void* manager, const char* name, void* callback, int flags);
void TMenuFactory_MainMenu_g_pMainMenuNameA_CreateMenu();

uint64_t init_g_MainMenuFactory()
{
    if (!BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer)
    {
        BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer = UI_ctor(&BSTSingletonSDMOpStaticBuffer_UI_QBuffer_cBuffer);
    }

    return UI_RegisterMenu(BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer, "MainMenu", (void*)&TMenuFactory_MainMenu_g_pMainMenuNameA_CreateMenu, 0);
}
}   // namespace ns_init_g_MainMenuFactory

// @f4 0x142ace1e0  game/interface/menus/MainMenu.cpp:389
namespace ns_init_LoginFunctions_strDefaultEmail {
void atexit_LoginFunctions_strDefaultEmail();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_LoginFunctions_strDefaultEmail()
{
    atexit_atonexit(atexit_LoginFunctions_strDefaultEmail);
}
}   // namespace ns_init_LoginFunctions_strDefaultEmail

// @f4 0x142ace1f0  game/interface/menus/MainMenu.cpp:378
namespace ns_init_LoginFunctions_strEnteredText {
void atexit_LoginFunctions_strEnteredText();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_LoginFunctions_strEnteredText()
{
    atexit_atonexit(atexit_LoginFunctions_strEnteredText);
}
}   // namespace ns_init_LoginFunctions_strEnteredText

// @f4 0x142ace200  game/interface/menus/MainMenu.cpp:392
namespace ns_init_LoginFunctions_strLastPassword {
void atexit_LoginFunctions_strLastPassword();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_LoginFunctions_strLastPassword()
{
    atexit_atonexit(atexit_LoginFunctions_strLastPassword);
}
}   // namespace ns_init_LoginFunctions_strLastPassword

// @f4 0x142ace210  game/interface/menus/MainMenu.cpp:391
namespace ns_init_LoginFunctions_strLastUsername {
void atexit_LoginFunctions_strLastUsername();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_LoginFunctions_strLastUsername()
{
    atexit_atonexit(atexit_LoginFunctions_strLastUsername);
}
}   // namespace ns_init_LoginFunctions_strLastUsername

// @f4 0x142ace220  game/interface/menus/MainMenu.cpp:255
void atexit_nsMainMenu_strMainMenuMusicFilename();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_nsMainMenu_strMainMenuMusicFilename()
{
    atexit_atonexit(atexit_nsMainMenu_strMainMenuMusicFilename);
}

// @f4 0x142ace3b0  bshavok/bhkconvert.h:61
namespace ns_init_bhkConvert_vBS2HkScaleSC_MainMenu {
extern float fBS2HkScaleSC_MainMenu;
extern float vBS2HkScaleSC_MainMenu;
extern float vBS2HkScaleSC_m128_f32_1_MainMenu;
extern float vBS2HkScaleSC_m128_f32_2_MainMenu;

void init_bhkConvert_vBS2HkScaleSC_MainMenu()
{
	vBS2HkScaleSC_MainMenu = fBS2HkScaleSC_MainMenu;
	vBS2HkScaleSC_m128_f32_1_MainMenu = fBS2HkScaleSC_MainMenu;
	vBS2HkScaleSC_m128_f32_2_MainMenu = fBS2HkScaleSC_MainMenu;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_MainMenu

// @f4 0x142ace3e0  bshavok/bhkconvert.h:55
namespace ns_init_bhkConvert_vHk2BSScaleSC_MainMenu {
extern float fHk2BSScaleSC_MainMenu;
extern float vHk2BSScaleSC_MainMenu;
extern float vHk2BSScaleSC_m128_f32_1_MainMenu;
extern float vHk2BSScaleSC_m128_f32_2_MainMenu;

void init_bhkConvert_vHk2BSScaleSC_MainMenu()
{
	vHk2BSScaleSC_MainMenu = fHk2BSScaleSC_MainMenu;
	vHk2BSScaleSC_m128_f32_1_MainMenu = fHk2BSScaleSC_MainMenu;
	vHk2BSScaleSC_m128_f32_2_MainMenu = fHk2BSScaleSC_MainMenu;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_MainMenu

// @f4 0x142bf47c0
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

// @f4 0x142bf4820
namespace ns_atexit_MainMenu_LaunchDurangoUserSignIn {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char MainMenu_LaunchDurangoUserSignIn;
void BSFixedString_dtor(void *object);

void atexit_MainMenu_LaunchDurangoUserSignIn() { BSFixedString_dtor(&MainMenu_LaunchDurangoUserSignIn); }
}   // namespace ns_atexit_MainMenu_LaunchDurangoUserSignIn

// @f4 0x142bf4830
namespace ns_atexit_MainMenu_LoadSaveListFinishedFS {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char MainMenu_LoadSaveListFinishedFS;
void BSFixedString_dtor(void *object);

void atexit_MainMenu_LoadSaveListFinishedFS() { BSFixedString_dtor(&MainMenu_LoadSaveListFinishedFS); }
}   // namespace ns_atexit_MainMenu_LoadSaveListFinishedFS

// @f4 0x142bf4870
namespace ns_atexit_MainMenu_RefreshUserNameAndIconFS {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char MainMenu_RefreshUserNameAndIconFS;
void BSFixedString_dtor(void *object);

void atexit_MainMenu_RefreshUserNameAndIconFS() { BSFixedString_dtor(&MainMenu_RefreshUserNameAndIconFS); }
}   // namespace ns_atexit_MainMenu_RefreshUserNameAndIconFS

// @f4 0x142bf4880
namespace ns_atexit_MainMenu_UserSignEventFS {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char MainMenu_UserSignEventFS;
void BSFixedString_dtor(void *object);

void atexit_MainMenu_UserSignEventFS() { BSFixedString_dtor(&MainMenu_UserSignEventFS); }
}   // namespace ns_atexit_MainMenu_UserSignEventFS

// @f4 0x142bf4890
namespace ns_atexit_MainMenu_ValidateUserFinishedFS {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char MainMenu_ValidateUserFinishedFS;
void BSFixedString_dtor(void *object);

void atexit_MainMenu_ValidateUserFinishedFS() { BSFixedString_dtor(&MainMenu_ValidateUserFinishedFS); }
}   // namespace ns_atexit_MainMenu_ValidateUserFinishedFS

// @f4 0x142bf48a0
namespace ns_atexit_LoginFunctions_LoginObj {
extern void* LoginFunctions_LoginObj;
extern uint32_t LoginFunctions_LoginObj_Type;
extern void* LoginFunctions_LoginObj_mValue_IValue;

void Scaleform_GFx_Value_ObjectInterface_ObjectRelease(void*, void*, void*);

void atexit_LoginFunctions_LoginObj()
{
    const bool isSet = (LoginFunctions_LoginObj_Type >> 6 & 1) != 0;
    if (isSet) {
        Scaleform_GFx_Value_ObjectInterface_ObjectRelease(LoginFunctions_LoginObj, &LoginFunctions_LoginObj, LoginFunctions_LoginObj_mValue_IValue);
        LoginFunctions_LoginObj = 0;
    }
    LoginFunctions_LoginObj_Type = 0;
}
}   // namespace ns_atexit_LoginFunctions_LoginObj

// @f4 0x142bf48f0
namespace ns_atexit_LoginFunctions_ManagerObj {
extern void* LoginFunctions_ManagerObj;
extern uint32_t LoginFunctions_ManagerObj_Type;
extern void* LoginFunctions_ManagerObj_mValue_IValue;

void Scaleform_GFx_Value_ObjectInterface_ObjectRelease(void*, void*, void*);

void atexit_LoginFunctions_ManagerObj()
{
    const bool isSet = (LoginFunctions_ManagerObj_Type >> 6 & 1) != 0;
    if (isSet) {
        Scaleform_GFx_Value_ObjectInterface_ObjectRelease(LoginFunctions_ManagerObj, &LoginFunctions_ManagerObj, LoginFunctions_ManagerObj_mValue_IValue);
        LoginFunctions_ManagerObj = 0;
    }
    LoginFunctions_ManagerObj_Type = 0;
}
}   // namespace ns_atexit_LoginFunctions_ManagerObj

// @f4 0x142bf4940
namespace ns_atexit_LoginFunctions_DocsAcceptedA {
// A global array: the heap block, then the count.  src: modding community (BSTArray layout)
struct GlobalArray {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;
};

extern GlobalArray LoginFunctions_DocsAcceptedA;
void BSTArray_bool_BSTArrayHeapAllocator_DestructItems(GlobalArray* array, uint32_t first, uint32_t count);
// The array halves' destructors.  src: BSTArray.h note
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Exit: destroys the elements, frees the block and tears the array down.
void atexit_LoginFunctions_DocsAcceptedA()
{
    if (LoginFunctions_DocsAcceptedA.heap.data) {
        BSTArray_bool_BSTArrayHeapAllocator_DestructItems(&LoginFunctions_DocsAcceptedA, 0, LoginFunctions_DocsAcceptedA.base.size);
        LoginFunctions_DocsAcceptedA.heap.Deallocate();
        LoginFunctions_DocsAcceptedA.base.size = 0;
    }
    BSTArrayBase_dtor(&LoginFunctions_DocsAcceptedA.base);
    BSTArrayHeapAllocator_dtor(&LoginFunctions_DocsAcceptedA.heap);
}
}   // namespace ns_atexit_LoginFunctions_DocsAcceptedA

// @f4 0x142bf49a0
namespace ns_atexit_LoginFunctions_LegalDocsA {
extern BSTArrayHeapAllocator LoginFunctions_LegalDocsA;
extern BSTArrayBase LoginFunctions_LegalDocsA_iSize;
void BSPlatform_BSLegalDocument_dtor(void* item);
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Destroys the global array at 0x145adc148: its items (BSPlatform_BSLegalDocument_dtor), its block, then the base and allocator.
void atexit_LoginFunctions_LegalDocsA()
{
    char* item = static_cast<char*>(LoginFunctions_LegalDocsA.data);
    if (item) {
        uint32_t count = LoginFunctions_LegalDocsA_iSize.size;
        if (count) {
            size_t n = count;
            do {
                BSPlatform_BSLegalDocument_dtor(item);
                item += 0x40;
            } while (--n);
        }
        LoginFunctions_LegalDocsA.Deallocate();
        LoginFunctions_LegalDocsA_iSize.size = 0;
    }
    BSTArrayBase_dtor(&LoginFunctions_LegalDocsA_iSize);
    BSTArrayHeapAllocator_dtor(&LoginFunctions_LegalDocsA);
}
}   // namespace ns_atexit_LoginFunctions_LegalDocsA

// @f4 0x142bf4c90
namespace ns_atexit_LoginFunctions_strDefaultEmail {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
extern void* LoginFunctions_strDefaultEmail;
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void atexit_LoginFunctions_strDefaultEmail()
{
    void* rbx = LoginFunctions_strDefaultEmail;
    if (rbx != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, rbx, 0);
        LoginFunctions_strDefaultEmail = 0;
    }
}
}   // namespace ns_atexit_LoginFunctions_strDefaultEmail

// @f4 0x142bf4cf0
namespace ns_atexit_LoginFunctions_strEnteredText {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
extern void* LoginFunctions_strEnteredText;
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void atexit_LoginFunctions_strEnteredText()
{
    void* rbx = LoginFunctions_strEnteredText;
    if (rbx != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, rbx, 0);
        LoginFunctions_strEnteredText = 0;
    }
}
}   // namespace ns_atexit_LoginFunctions_strEnteredText

// @f4 0x142bf4d50
namespace ns_atexit_LoginFunctions_strLastPassword {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
extern void* LoginFunctions_strLastPassword;
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void atexit_LoginFunctions_strLastPassword()
{
    void* rbx = LoginFunctions_strLastPassword;
    if (rbx != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, rbx, 0);
        LoginFunctions_strLastPassword = 0;
    }
}
}   // namespace ns_atexit_LoginFunctions_strLastPassword

// @f4 0x142bf4db0
namespace ns_atexit_LoginFunctions_strLastUsername {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
extern void* LoginFunctions_strLastUsername;
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void atexit_LoginFunctions_strLastUsername()
{
    void* rbx = LoginFunctions_strLastUsername;
    if (rbx != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, rbx, 0);
        LoginFunctions_strLastUsername = 0;
    }
}
}   // namespace ns_atexit_LoginFunctions_strLastUsername

// @f4 0x142bf4e10
// Same code as 0x142b43e00 (matched). Original name unknown.

extern uint64_t nsMainMenu_strMainMenuMusicFilename_pString;

void atexit_nsMainMenu_strMainMenuMusicFilename() { nsMainMenu_strMainMenuMusicFilename_pString = 0; }
