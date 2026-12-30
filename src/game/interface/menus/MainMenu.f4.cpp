// Functions of game/interface/menus/MainMenu in the original source (src: PDB 1.10.155).
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include <functional>
#include "MemoryManager.h"
#include "Setting.h"
#include <stddef.h>
#include <stdint.h>
#include <string.h>
#include <new>
#include "shared/IMenu.h"
#include "shared/BSISoundCategory.h"
#include "shared/DynamicMemoryManagementPol.h"
#include "BSTArray_inst.h"
#include "shared/SWFToCodeFunctionHandler.h"
#include "shared/BSInputEventUser.h"
#include "BSSoundHandle.h"
#include "types/BSSystemUtility.h"
#include "enums/BSPlatform_BizInt.h"
#include "enums/UI_MESSAGE_TYPE.h"
#include "enums/WARNING_TYPES.h"

// @f4 0x1412a07e0  game/interface/menus/MainMenu.cpp:1506
namespace ns_MainMenu_ProcessMessage {
extern __declspec(thread) uint32_t etMemContextS;

class BSFixedString {
public:
    bool operator==(const BSFixedString& rhs) const { return data == rhs.data; }

    void* data;
};

enum UI_MESSAGE_TYPE {
    kUpdate = 0,
    kShow = 1,
    kReshow = 2,
    kHide = 3,
    kForceHide = 4,
    kScaleformEvent = 5,
    kUserEvent = 6,
    kInventoryUpdate = 7,
    kUserProfileChange = 8,
    kMUStatusChange = 9,
    kResumeCaching = 10
};

enum UI_MESSAGE_RESULTS {
    kHandled = 0,
    kIgnore = 1,
    kPassOn = 2
};

class IUIMessageData {
public:
    virtual ~IUIMessageData();

    BSFixedString unk08;
};

class BSUIMessageData : public IUIMessageData {
public:
    static void SendUIStringMessage(const BSFixedString& arMenuName, UI_MESSAGE_TYPE aType, const BSFixedString& arString);

    void* unk10;
    void* pString;
    BSFixedString fsData;
    bool bData;
};

class UIMessage {
public:
    virtual ~UIMessage();
    virtual const BSUIMessageData* QDataConst() const;
    virtual BSUIMessageData* QData();

    BSFixedString Menu;
    UI_MESSAGE_TYPE eType;
};

namespace InterfaceStrings {
const BSFixedString& QClosingAllMenus();
const BSFixedString& QCreationClubMenu();
const BSFixedString& QMainMenu();
const BSFixedString& QRefreshMenu();
}

namespace Scaleform {
namespace GFx {

class Value {
public:
    class ObjectInterface {
    public:
        bool GetMember(void* pdata, const char* name, Value* pval, bool isdobj) const;
        bool Invoke(void* pdata, Value* presult, const char* name, const Value* pargs, unsigned __int64 nargs, bool isdobj);
        void ObjectRelease(Value* val, void* pobj);
    };

    Value() : pObjectInterface(0), Type(0) {}
    ~Value()
    {
        if (IsManagedValue())
            pObjectInterface->ObjectRelease(this, mValue.pData);
    }

    bool IsManagedValue() const { return (Type >> 6) & 1; }
    bool IsBool() const { return (Type & 0x8F) == 2; }
    bool IsDisplayObject() const { return (Type & 0x8F) == 0xA; }
    bool GetBool() const { return mValue.BValue; }

    bool GetMember(const char* name, Value* pval) const
    {
        return pObjectInterface->GetMember(mValue.pData, name, pval, IsDisplayObject());
    }
    bool Invoke(const char* name, Value* presult = 0, const Value* pargs = 0, unsigned __int64 nargs = 0)
    {
        return pObjectInterface->Invoke(mValue.pData, presult, name, pargs, nargs, IsDisplayObject());
    }

    ObjectInterface* pObjectInterface;
    uint32_t Type;
    union {
        void* pData;
        bool BValue;
    } mValue;
    unsigned __int64 DataAux;
};

}
}


class BSSoundCategoryHandle {
public:
    BSSoundCategoryHandle(BSISoundCategory* apCategory);
    void Pause(bool abPause, uint16_t aiFadeMS);

    BSISoundCategory* pCategory;
};


class BGSSoundCategory_BGSAudio_QMasterSoundCategory {
public:
    char unk00[0x30];
    char category[8];

    BSISoundCategory* AsCategory() { return reinterpret_cast<BSISoundCategory*>(category); }
};

BGSSoundCategory_BGSAudio_QMasterSoundCategory* BGSAudio_QMasterSoundCategory();

class BackgroundScreenModel {
public:
    void Hide();
};

class UISaveLoadManager {
public:
    void ResetSaveList();
};

class BGSSaveLoadManager {
public:
    void QueueBuildSaveGameList(void (*apCallback)(bool));
};

class UIMessageQueue {
public:
    void AddMessage(const BSFixedString& arMenu, UI_MESSAGE_TYPE aType);
};

struct NoUserWarningCallback_BSSystemUtility_SetNoUserWarningCallback {
    NoUserWarningCallback_BSSystemUtility_SetNoUserWarningCallback(const void* apVtbl) : pVtbl(apVtbl) { pImpl = this; }
    NoUserWarningCallback_BSSystemUtility_SetNoUserWarningCallback(const NoUserWarningCallback_BSSystemUtility_SetNoUserWarningCallback& arOther);

    const void* pVtbl;
    void* unk08[2];
    void* pImpl;
};

extern const void* const std_Func_impl_vftable_lambda_c4414c9f[];

class BSSystemUtility {
public:
    static BSSystemUtility& QInstance();
    bool GetUserSignedIn() const;
    void AuthenticateUser();
    void BSSystemUtility_SetNoUserWarningCallback_(NoUserWarningCallback_BSSystemUtility_SetNoUserWarningCallback aCallback);
    void DisplayNoUserWarningDialog();

    char unk00[0xa8];
    void (*pBasicAuthCallback)(int);
    char unkB0[0xe4 - 0xb0];
    bool bUserSignedIn;
};

class BSSaveDataSystemUtility {
public:
    static BSSaveDataSystemUtility& QInstance();
    void ValidateUserAsync(void (*apCallback)(unsigned __int64));
};

void MainMenu_UserValidatedCB(unsigned __int64 auiFreeSpace);
void MainMenu_lambda_c9ce6a58_helper_func_cdecl(bool abSuccess);
void AppResourceCaching_Resume();

template <class CharT, int N, class Policy>
class BSStringT;

namespace BSPlatform {

enum BNetResult {};

class BSBethesdaPlatform {
public:
    virtual ~BSBethesdaPlatform();

    void Initialize(bool abEditor, int aiUnk);
    unsigned __int64 GetBlacklistAsync(std::function<void(BNetResult, unsigned __int64, const BSTArray<BSStringT<char, -1, DynamicMemoryManagementPol>, BSTArrayHeapAllocator>&)> aCallback);
    void HandleFirstPartyUserSignedIn();
    void HandleFirstPartyUserSignedOut();

    char cSingleton;
    bool bEnablePlatform;
    bool bInitialized;
};

}

namespace LoginFunctions {
void BeginLogin();
void OnLoginFinished();
void BasicAuthCallback(int aiResult);
}

class Main {
public:
    static bool CheckForExit();
    static void DoBeforeNewOrLoad();
};

struct MainState {
    char unk00[0x24];
    bool bQuitGame;
    bool unk25;
    bool bResetGame;
};

struct InputState {
    char unk00[0xc5];
    bool unkC5;
    bool unkC6;
};

namespace SendHUDMessage {
void ShowHUD();
}

extern "C" const char str_BackOutFromLoadGame[];
extern "C" const char str_shouldIgnoreInput[];
extern "C" const char str_ReturnToMainState[];
extern "C" const char str_InitMenu[];
extern BackgroundScreenModel* BSTSingletonSDMBase_pinstanceS_BackgroundScreenModel;
extern UISaveLoadManager* BSTSingletonSDMBase_pinstanceS_UISaveLoadManager;
extern BGSSaveLoadManager* pSaveLoadManager;
extern UIMessageQueue* BSTSingletonSDMBase_pinstanceS_UIMessageQueue;
extern BSPlatform::BSBethesdaPlatform* BSTSingletonSDMBase_pinstanceS_BSPlatform;
extern MainState* appMain;
extern InputState* tes_2;
extern uint16_t uMainMenuMusicFadeTimeMS_uValue_str;
extern BSSoundHandle nsMainMenu_hMainMenuMusicHandle;
extern bool bAutoSkipMainMenuLogin_uValue_str;
extern bool LoginFunctions_bHasOpenedLogin;
extern bool nsMainMenu_MenuReadyForInput;
extern BSFixedString MainMenu_UserSignEventFS;
extern BSFixedString MainMenu_RefreshUserNameAndIconFS;
extern BSFixedString MainMenu_ValidateUserFinishedFS;
extern BSFixedString MainMenu_LoadSaveListFinishedFS;



class IMenu : public SWFToCodeFunctionHandler, public BSInputEventUser {
public:
    virtual void Unk01();
    virtual void Unk02();
    virtual UI_MESSAGE_RESULTS ProcessMessage(UIMessage& arMessage);
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk0A();
    virtual void Unk0B();
    virtual void Unk0C();
    virtual void Unk0D();
    virtual void Unk0E();
    virtual void Unk0F();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Unk12();
    virtual void Unk13();
    virtual void Unk14();
    virtual void OnMenuInit();

    Scaleform::GFx::Value uiMovie;
    char unk40[0x230 - 0x40];
};

class StartMenuBase : public IMenu {
public:
    virtual UI_MESSAGE_RESULTS ProcessMessage(UIMessage& arMessage);
    static void InitialGetBlacklistCallback(BSPlatform::BNetResult aResult, unsigned __int64 auiRequestID, const BSTArray<BSStringT<char, -1, DynamicMemoryManagementPol>, BSTArrayHeapAllocator>& arBlacklist);

protected:
    bool ShouldUpdateModManager();
    void AttemptCloseModManager();
    bool HasModPluginOrderChanged();
};

class MainMenu : public StartMenuBase {
public:
    virtual UI_MESSAGE_RESULTS ProcessMessage(UIMessage& arMessage);
    void ShowLoading(bool abShow);

protected:
    void ShowGamerTagAndIcon(bool abShow);

private:
    void ShowMenu();
    void ShowEngagementPrompt();

public:
    uint32_t eMainMenuExitCondition;
    char unk234[0x274 - 0x234];
    bool bChoseContinue;
    bool bQueueStartNewGame;
    bool bQueueContinueGame;
    bool bCreditScreen;
    bool UserEngaged;
    bool bMainBinkShown;
    bool bAllowSkip;
    bool DebounceMainListPress;
    bool NativeConsolePanelIsOpen;
};

struct MemoryContextScope {
    explicit MemoryContextScope(uint32_t aContext) : uiOld(etMemContextS) { etMemContextS = aContext; }
    ~MemoryContextScope() { etMemContextS = uiOld; }
    uint32_t uiOld;
};

// src: PC_PDB_2019 0x1412a07e0
UI_MESSAGE_RESULTS MainMenu::ProcessMessage(UIMessage& arMessage)
{
    MemoryContextScope context(0x42);
    UI_MESSAGE_RESULTS result = StartMenuBase::ProcessMessage(arMessage);
    switch (arMessage.eType) {
    case kShow:
        bCreditScreen = false;
        break;
    case kHide: {
        ShowGamerTagAndIcon(false);
        uint16_t fadeTime = uMainMenuMusicFadeTimeMS_uValue_str;
        nsMainMenu_hMainMenuMusicHandle.FadeOutAndRelease(fadeTime);
        if (eMainMenuExitCondition == 1) {
            BGSSoundCategory_BGSAudio_QMasterSoundCategory* master = BGSAudio_QMasterSoundCategory();
            if (master) {
                BSSoundCategoryHandle catHndl(master->AsCategory());
                catHndl.Pause(false, fadeTime + 1000);
            }
        }
        if (arMessage.QData() && arMessage.QData()->fsData == InterfaceStrings::QClosingAllMenus())
            BSTSingletonSDMBase_pinstanceS_BackgroundScreenModel->Hide();
        InputState* input = tes_2;
        bool inputBusy = input && (input->unkC5 || input->unkC6);
        bool exiting = appMain->bQuitGame || Main::CheckForExit() || appMain->bResetGame;
        if (eMainMenuExitCondition == 0 && !inputBusy && !exiting) {
            Main::DoBeforeNewOrLoad();
            SendHUDMessage::ShowHUD();
        }
        break;
    }
    case kUpdate:
        if (bCreditScreen == true) {
            bCreditScreen = false;
            ShowMenu();
            BSUIMessageData::SendUIStringMessage(InterfaceStrings::QMainMenu(), kUserEvent, MainMenu_RefreshUserNameAndIconFS);
        }
        if (arMessage.QData() && arMessage.QData()->bData) {
            if (arMessage.QData()->fsData == InterfaceStrings::QRefreshMenu()) {
                uiMovie.Invoke(str_BackOutFromLoadGame);
                eMainMenuExitCondition = 0;
                nsMainMenu_MenuReadyForInput = true;
                if (bChoseContinue) {
                    BSTSingletonSDMBase_pinstanceS_UISaveLoadManager->ResetSaveList();
                    bChoseContinue = false;
                    pSaveLoadManager->QueueBuildSaveGameList(MainMenu_lambda_c9ce6a58_helper_func_cdecl);
                    ShowLoading(false);
                }
            } else {
                result = kPassOn;
            }
        }
        break;
    case kScaleformEvent:
        if (BSSystemUtility::QInstance().bUserSignedIn && !NativeConsolePanelIsOpen) {
            Scaleform::GFx::Value ignoreInput;
            uiMovie.GetMember(str_shouldIgnoreInput, &ignoreInput);
            if (ignoreInput.IsBool() && ignoreInput.GetBool())
                result = kHandled;
            else
                result = IMenu::ProcessMessage(arMessage);
        }
        break;
    case kUserEvent:
        if (arMessage.QData()) {
            BSUIMessageData* data = arMessage.QData();
            if (data->fsData == MainMenu_UserSignEventFS) {
                bool unchanged = !HasModPluginOrderChanged();
                if (ShouldUpdateModManager())
                    AttemptCloseModManager();
                if (unchanged)
                    BSSystemUtility::QInstance().BSSystemUtility_SetNoUserWarningCallback_(NoUserWarningCallback_BSSystemUtility_SetNoUserWarningCallback(std_Func_impl_vftable_lambda_c4414c9f));
                if (data->bData) {
                    BSSaveDataSystemUtility::QInstance().ValidateUserAsync(MainMenu_UserValidatedCB);
                } else {
                    BSTSingletonSDMBase_pinstanceS_BSPlatform->HandleFirstPartyUserSignedOut();
                    if (BSSystemUtility::QInstance().bUserSignedIn) {
                        BSSystemUtility::QInstance().DisplayNoUserWarningDialog();
                        UIMessageQueue* queue = BSTSingletonSDMBase_pinstanceS_UIMessageQueue;
                        queue->AddMessage(InterfaceStrings::QCreationClubMenu(), kHide);
                    }
                }
            } else if (data->fsData == MainMenu_ValidateUserFinishedFS) {
                if (!BSTSingletonSDMBase_pinstanceS_BSPlatform->bInitialized)
                    BSTSingletonSDMBase_pinstanceS_BSPlatform->Initialize(false, 0);
                BSTSingletonSDMBase_pinstanceS_BSPlatform->GetBlacklistAsync(StartMenuBase::InitialGetBlacklistCallback);
                if (data->bData) {
                    BSTSingletonSDMBase_pinstanceS_BSPlatform->HandleFirstPartyUserSignedIn();
                } else if (BSSystemUtility::QInstance().bUserSignedIn) {
                    nsMainMenu_MenuReadyForInput = true;
                    if (!bAutoSkipMainMenuLogin_uValue_str && !LoginFunctions_bHasOpenedLogin) {
                        LoginFunctions::BeginLogin();
                    } else {
                        BSSystemUtility::QInstance().pBasicAuthCallback = LoginFunctions::BasicAuthCallback;
                        BSSystemUtility::QInstance().AuthenticateUser();
                        LoginFunctions::OnLoginFinished();
                    }
                } else {
                    uiMovie.Invoke(str_ReturnToMainState);
                    ShowEngagementPrompt();
                }
            } else if (data->fsData == MainMenu_LoadSaveListFinishedFS) {
                uiMovie.Invoke(str_InitMenu);
                OnMenuInit();
                nsMainMenu_MenuReadyForInput = true;
                if (!bAutoSkipMainMenuLogin_uValue_str && !LoginFunctions_bHasOpenedLogin) {
                    LoginFunctions::BeginLogin();
                } else {
                    BSSystemUtility::QInstance().pBasicAuthCallback = LoginFunctions::BasicAuthCallback;
                    BSSystemUtility::QInstance().AuthenticateUser();
                    LoginFunctions::OnLoginFinished();
                }
            } else if (data->fsData == MainMenu_RefreshUserNameAndIconFS) {
                ShowGamerTagAndIcon(BSSystemUtility::QInstance().GetUserSignedIn());
            }
        }
        break;
    case kResumeCaching:
        AppResourceCaching_Resume();
        break;
    default:
        result = IMenu::ProcessMessage(arMessage);
        break;
    }
    return result;
}
}   // namespace ns_MainMenu_ProcessMessage

// @f4 0x1412a1020  game/interface/menus/MainMenu.cpp:1863
namespace ns_MainMenu_Call {
struct ObjectInterface { void* methods; void* movie; };
struct Value;
void Scaleform_GFx_Value_ObjectInterface_SetMember(ObjectInterface*, void*, const char*, const Value*, bool);
void Scaleform_GFx_Value_ObjectInterface_ObjectRelease(ObjectInterface*, Value*, void*);
void Scaleform_GFx_Value_ObjectInterface_Invoke(ObjectInterface*, void*, Value*, const char*, const Value*, size_t, bool);
void Scaleform_GFx_Value_ObjectInterface_RemoveElements(ObjectInterface*, void*, uint32_t, int32_t);
void Scaleform_GFx_Value_ObjectInterface_PushBack(ObjectInterface*, void*, const Value*);
void Scaleform_GFx_Value_ObjectInterface_GetElement(ObjectInterface*, void*, uint32_t, Value*);
void Scaleform_GFx_Value_ObjectInterface_SetElement(ObjectInterface*, void*, uint32_t, const Value*);
struct Value {
    ObjectInterface* objectInterface;
    enum Type { Undefined, Boolean = 2, Int = 3, UInt = 4, Number = 5, String = 6, Array = 9, Display = 10, Mask = 0x8f } type;
    union { uint32_t integer; double floating; void* object; bool boolean; const char* text; const char** managedText; } data;
    void* movieState;
    Value() : objectInterface(0), type(Undefined) {}
    explicit Value(bool v) : objectInterface(0), type(Boolean) { data.boolean = v; }
    explicit Value(const char* v) : objectInterface(0), type(String) { data.text = v; }
    ~Value() { Clear(); }
    bool IsManaged() const { return (static_cast<uint8_t>(static_cast<uint32_t>(type) >> 6) & 1) != 0; }
    void Clear() {
        if (IsManaged()) {
            Scaleform_GFx_Value_ObjectInterface_ObjectRelease(objectInterface, this, data.object);
            objectInterface = 0;
        }
        type = Undefined;
    }
    Type GetType() const { return static_cast<Type>(type & Mask); }
    const char* GetString() const { return IsManaged() ? *data.managedText : data.text; }
    void Set(const char* name, const Value& value) {
        Scaleform_GFx_Value_ObjectInterface_SetMember(objectInterface, data.object, name, &value, (type & Mask) == Display);
    }
    void Invoke(const char* name, Value* result, const Value* args, size_t count) {
        Scaleform_GFx_Value_ObjectInterface_Invoke(objectInterface, data.object, result, name, args, count, (type & Mask) == Display);
    }
    void RemoveElements(uint32_t index, int32_t count) { Scaleform_GFx_Value_ObjectInterface_RemoveElements(objectInterface, data.object, index, count); }
    void PushBack(const Value& value) { Scaleform_GFx_Value_ObjectInterface_PushBack(objectInterface, data.object, &value); }
    void GetElement(uint32_t index, Value* value) { Scaleform_GFx_Value_ObjectInterface_GetElement(objectInterface, data.object, index, value); }
    void SetElement(uint32_t index, const Value& value) { Scaleform_GFx_Value_ObjectInterface_SetElement(objectInterface, data.object, index, &value); }
};

struct Params {
    Value* pRetVal;
    void* pMovie;
    Value* pThis;
    Value* pArgsWithThisRef;
    Value* pArgs;
    uint32_t ArgCount;
    void* pUserData;
};

struct MainMenu {
    void* methods;
    uint8_t pad08[0x18];
    Value menuObject;
    void* movie;
    uint8_t pad48[0x10];
    uint32_t flags;
    uint8_t pad5c[0x214];
    uint32_t selectedIndex;
    uint8_t pad274;
    bool b275;
    bool b276;
    bool b277;
    uint8_t pad278;
    bool b279;
    uint8_t pad27a;
    bool b27b;
};

void* AllocateDefaultAlignedBytes(size_t size);

struct RefCounted {
    uint32_t refCount;
    RefCounted() : refCount(0) {}
};
struct MessageCallback : RefCounted {
    virtual void Run(uint32_t button) = 0;
    static void* operator new(size_t size) { return AllocateDefaultAlignedBytes(size); }
};
namespace nsMainMenu {
struct DLCChanged_ConfirmResetCallback : MessageCallback {
    MainMenu* menu;
    DLCChanged_ConfirmResetCallback(MainMenu* m) : menu(m) {}
    virtual void Run(uint32_t button);
};
}

struct LoginRequest {
    const char* text;
    void (*callback)();
    void* unk10;
    void* unk18;
    uint32_t size;
    uint32_t id;
    bool unk28;
    bool flag;
    LoginRequest() : text(0), callback(0), unk10(0), unk18(0), size(0x40), id(0), unk28(false), flag(false) {}
};
struct BSVirtualKeyboardDevice {
    virtual void Initialize();
    virtual void Poll();
    virtual void Shutdown();
    virtual void IsConnected();
    virtual void V4();
    virtual void ClearInputState();
    virtual void Send(LoginRequest* request);
};

extern __declspec(thread) uint32_t etMemContextS;
struct ContextScope {
    explicit ContextScope(uint32_t context) : old(etMemContextS) { etMemContextS = context; }
    ~ContextScope() { etMemContextS = old; }
    uint32_t old;
};
extern void* BSTSingletonSDMBase_pinstanceS_UISaveLoadManager;
extern void* sMenuNewGameSoundFile_uValue_str;
extern uint32_t uMenuPreESMAttenmB_uValue_str;
extern bool LoadingMenu_bLoadingToNewGame_S;
extern void* pMoviePlayer;
extern void* BSTSingletonSDMBase_pinstanceS_UIMessageQueue;
extern bool MainMenu_AddonsMenuOpen;
extern void* BSTSingletonSDMBase_pinstanceS_TESDataHandler;
extern void* BSTSingletonSDMBase_pinstanceS_MessageMenuManager;
extern "C" const char str_empty[];
extern uint16_t uMainMenuMusicFadeTimeMS_uValue_str;
extern void* nsMainMenu_hMainMenuMusicHandle;
extern void* sMainMenuMusic_uValue_str;
extern void* nsMainMenu_strMainMenuMusicFilename;
extern bool nsMainMenu_MusicCategoryApplied;
extern uint16_t uMainMenuMusicAttnmB_uValue_str;
extern uint16_t nsMainMenu_MainMusicAttenuation;
extern void* BSTSingletonSDMBase_pinstanceS_BSPlatform;
extern void* LoginFunctions_LoginObj;
extern void* BSTSingletonSDMBase_pinstanceS_ControlMap;
extern void* BSTSingletonSDMBase_pinstanceS_BSInputDeviceManager;

void StartMenuBase_Call(MainMenu*, Params*);
void MainMenu_CreateContinueConfirmation();
void UISaveLoadManager_PerformSaveValidityChecks(void*, void (*)(), int);
void MainMenu_NotifyMenuOfNewGame(MainMenu*);
void MainMenu_ShowLoading(MainMenu*, bool);
void UIUtils_PlayMenuSound_PreESM(void*, uint32_t);
void AppResourceCaching_Pause();
void StartMenuBase_OnSaveLoadPress(MainMenu*, Value*, uint8_t, bool);
void StartMenuBase_QuitToDesktop(MainMenu*);
void IMenu_RefreshPlatform(MainMenu*);
void MoviePlayer_StopCurrentMovie(void*);
void* InterfaceStrings_QCreditsMenu();
void UIMessageQueue_AddMessage(void*, void*, int);
const char* BSGameDataSystemUtility_GetDLCMasterFile(uint32_t);
void Scaleform_GFx_Movie_CreateObject(void*, Value*, void*, void*, int);
void* BSSystemUtility_QInstance();
bool BSSystemUtility_GetAdditionalContentIsInstalled(void*, uint32_t);
bool BSSystemUtility_GetAdditionalContentIsDownloaded(void*, uint32_t);
bool BSSystemUtility_GetAdditionalContentIsAvailable(void*, uint32_t);
void BSSystemUtility_DisplayMarketplaceDialog(void*, uint32_t);
void* TESDataHandler_GetListFile(void*, const char*);
void MessageMenuManager_CreateYesNoMessage(void*, const char*, const char*, MessageCallback*, int, bool, bool);
void MainMenu_EnableModManagerMusic(MainMenu*, bool);
void BSSoundHandle_FadeOutAndRelease(void*, uint16_t);
void BSStringT_char_260_FixedLengthMemoryManagementPol_Set(void*, void*, int);
void BSPlatform_BSBethesdaPlatform_SubmitBizIntClientTrackingEvent(void*, int);
void LoginFunctions_InitLoginObject(Value*, Value*);
bool Scaleform_GFx_Value_operator_eq(Value*, void*);
void LoginFunctions_AttemptLogin(const char*, const char*);
void LoginFunctions_EnterEulaScreen();
void ControlMap_SetTextEntryMode(void*, bool);
void LoginFunctions_VirtualKeyboardDone();
BSVirtualKeyboardDevice* BSInputDeviceManager_QVkeyboard(void*);
void LoginFunctions_CreateQuickAccount(Value*, bool, bool);
void LoginFunctions_AcceptLegalDocument(uint32_t);

void MainMenu_Call(MainMenu* menu, Params* params) {
    ContextScope scope(0x44);
    StartMenuBase_Call(menu, params);
    switch (static_cast<int32_t>(reinterpret_cast<intptr_t>(params->pUserData))) {
    case 0:
        if (menu->b27b)
            menu->b27b = false;
        else
            UISaveLoadManager_PerformSaveValidityChecks(BSTSingletonSDMBase_pinstanceS_UISaveLoadManager, MainMenu_CreateContinueConfirmation, 0);
        break;
    case 1:
        MainMenu_NotifyMenuOfNewGame(menu);
        break;
    case 2:
        menu->b276 = true;
        MainMenu_ShowLoading(menu, true);
        break;
    case 3:
        UIUtils_PlayMenuSound_PreESM(sMenuNewGameSoundFile_uValue_str, uMenuPreESMAttenmB_uValue_str);
        LoadingMenu_bLoadingToNewGame_S = true;
        MainMenu_ShowLoading(menu, true);
        AppResourceCaching_Pause();
        menu->b275 = true;
        break;
    case 5:
        if (params->ArgCount == 2 && params->pArgs[0].GetType() == Value::Array && params->pArgs[1].GetType() == Value::UInt)
            StartMenuBase_OnSaveLoadPress(menu, &params->pArgs[0], static_cast<uint8_t>(params->pArgs[1].data.integer), true);
        break;
    case 8:
        if (params->ArgCount == 2 && params->pArgs[0].GetType() == Value::Array && params->pArgs[1].GetType() == Value::UInt)
            StartMenuBase_OnSaveLoadPress(menu, &params->pArgs[0], static_cast<uint8_t>(params->pArgs[1].data.integer), false);
        break;
    case 11:
        if (params->ArgCount == 1 && params->pArgs[0].GetType() == Value::Int) {
            MainMenu_ShowLoading(menu, true);
            menu->selectedIndex = params->pArgs[0].data.integer;
        }
        break;
    case 15:
        StartMenuBase_QuitToDesktop(menu);
        break;
    case 33:
        menu->flags |= 0x400;
        IMenu_RefreshPlatform(menu);
        if (!menu->b279)
            MoviePlayer_StopCurrentMovie(pMoviePlayer);
        break;
    case 53: {
        menu->b277 = true;
        menu->menuObject.Invoke("SetToCredits", 0, 0, 0);
        void* queue = BSTSingletonSDMBase_pinstanceS_UIMessageQueue;
        UIMessageQueue_AddMessage(queue, InterfaceStrings_QCreditsMenu(), UIMT_SHOW);
        break;
    }
    case 10:
    case 57:
    {
        Value* result = params->pRetVal;
        if (result->IsManaged()) {
            Scaleform_GFx_Value_ObjectInterface_ObjectRelease(result->objectInterface, result, result->data.object);
            result->objectInterface = 0;
        }
        result->type = Value::Boolean;
        result->data.boolean = true;
        break;
    }
    case 58:
        if (params->ArgCount == 2 && params->pArgs[0].GetType() == Value::Array) {
            MainMenu_AddonsMenuOpen = true;
            int32_t index = params->pArgs[1].data.integer;
            if (index == -1) {
                params->pArgs[0].RemoveElements(0, -1);
                Value entry;
                for (uint32_t i = 0; i < 7; ++i) {
                    const char* name = BSGameDataSystemUtility_GetDLCMasterFile(i);
                    Scaleform_GFx_Movie_CreateObject(menu->movie, &entry, 0, 0, 0);
                    entry.Set("text", Value(name));
                    bool installed = BSSystemUtility_GetAdditionalContentIsInstalled(BSSystemUtility_QInstance(), i + 1) || BSSystemUtility_GetAdditionalContentIsDownloaded(BSSystemUtility_QInstance(), i + 1);
                    entry.Set("installed", Value(installed));
                    entry.Set("available", Value(BSSystemUtility_GetAdditionalContentIsAvailable(BSSystemUtility_QInstance(), i + 1)));
                    entry.Set("disabled", Value(!installed));
                    params->pArgs[0].PushBack(entry);
                }
            } else {
                Value entry;
                params->pArgs[0].GetElement(index, &entry);
                bool installed = BSSystemUtility_GetAdditionalContentIsInstalled(BSSystemUtility_QInstance(), index + 1) || BSSystemUtility_GetAdditionalContentIsDownloaded(BSSystemUtility_QInstance(), index + 1);
                entry.Set("installed", Value(installed));
                entry.Set("available", Value(BSSystemUtility_GetAdditionalContentIsAvailable(BSSystemUtility_QInstance(), index + 1)));
                entry.Set("disabled", Value(!installed));
                params->pArgs[0].SetElement(index, entry);
            }
        }
        break;
    case 61: {
        MainMenu_AddonsMenuOpen = false;
        bool changed = false;
        uint32_t i = 0;
        while (!changed) {
            if (i >= 7)
                break;
            bool known = TESDataHandler_GetListFile(BSTSingletonSDMBase_pinstanceS_TESDataHandler, BSGameDataSystemUtility_GetDLCMasterFile(i)) != 0;
            ++i;
            if (BSSystemUtility_GetAdditionalContentIsInstalled(BSSystemUtility_QInstance(), i))
                changed = !known ? true : changed;
        }        if (changed) {
            MessageMenuManager_CreateYesNoMessage(BSTSingletonSDMBase_pinstanceS_MessageMenuManager, str_empty, "$ChangedDLC_ConfirmReset",
                          new nsMainMenu::DLCChanged_ConfirmResetCallback(menu), WARN_MENUS, false, false);
        }
        break;
    }    case 59:
        if (params->ArgCount == 1) {
            uint32_t index = params->pArgs[0].data.integer;
            BSSystemUtility_DisplayMarketplaceDialog(BSSystemUtility_QInstance(), index + 1);
        }
        break;
    case 39:
        MainMenu_EnableModManagerMusic(menu, true);
        break;
    case 40:
        BSSoundHandle_FadeOutAndRelease(&nsMainMenu_hMainMenuMusicHandle, uMainMenuMusicFadeTimeMS_uValue_str);
        nsMainMenu_MusicCategoryApplied = false;
        BSStringT_char_260_FixedLengthMemoryManagementPol_Set(&nsMainMenu_strMainMenuMusicFilename, sMainMenuMusic_uValue_str, 0);
        nsMainMenu_MainMusicAttenuation = uMainMenuMusicAttnmB_uValue_str;
        BSPlatform_BSBethesdaPlatform_SubmitBizIntClientTrackingEvent(BSTSingletonSDMBase_pinstanceS_BSPlatform, BSPlatform::BizInt::OpenMainMenu);
        break;
    case 62:
        LoginFunctions_InitLoginObject(&params->pArgs[0], &params->pArgs[1]);
        break;
    case 46:
        if (Scaleform_GFx_Value_operator_eq(&params->pArgs[2], &LoginFunctions_LoginObj))
            LoginFunctions_AttemptLogin(params->pArgs[0].GetString(), params->pArgs[1].GetString());
        break;
    case 47:
        if (Scaleform_GFx_Value_operator_eq(&params->pArgs[0], &LoginFunctions_LoginObj))
            LoginFunctions_EnterEulaScreen();
        break;
    case 48:
        if (Scaleform_GFx_Value_operator_eq(&params->pArgs[params->ArgCount - 1], &LoginFunctions_LoginObj)) {
            ControlMap_SetTextEntryMode(BSTSingletonSDMBase_pinstanceS_ControlMap, true);
            uint32_t count = params->ArgCount;
            LoginRequest request;
            if (count >= 1 && params->pArgs[0].GetType() == Value::String)
                request.text = params->pArgs[0].GetString();
            if (count >= 2 && params->pArgs[1].GetType() == Value::Boolean)
                request.flag = params->pArgs[1].data.boolean;
            request.size = 0x40;
            request.callback = LoginFunctions_VirtualKeyboardDone;
            request.id = 0x15e;
            BSInputDeviceManager_QVkeyboard(BSTSingletonSDMBase_pinstanceS_BSInputDeviceManager)->Send(&request);
        }
        break;
    case 49:
        if (Scaleform_GFx_Value_operator_eq(&params->pArgs[0], &LoginFunctions_LoginObj))
            ControlMap_SetTextEntryMode(BSTSingletonSDMBase_pinstanceS_ControlMap, false);
        break;
    case 50:
        if (Scaleform_GFx_Value_operator_eq(&params->pArgs[3], &LoginFunctions_LoginObj))
            LoginFunctions_CreateQuickAccount(&params->pArgs[0], params->pArgs[1].data.boolean, params->pArgs[2].data.boolean);
        break;
    case 51:
        if (Scaleform_GFx_Value_operator_eq(&params->pArgs[1], &LoginFunctions_LoginObj))
            LoginFunctions_AcceptLegalDocument(params->pArgs[0].data.integer);
        break;
    }
}
}   // namespace ns_MainMenu_Call

// @f4 0x1412a1f20  game/interface/menus/MainMenu.cpp:2495
namespace ns_MainMenu_ShowLoading {
namespace Scaleform {
namespace GFx {

// A value passed between the game and its Scaleform movies.  src: modding community (Buffout 4 PDB)
class Value {
public:
    enum ValueType {
        VT_Undefined = 0,
        VT_Null = 1,
        VT_Boolean = 2,
        VT_Int = 3,
        VT_UInt = 4,
        VT_Number = 5,
        VT_String = 6,
        VT_StringW = 7,
        VT_Object = 8,
        VT_Array = 9,
        VT_DisplayObject = 10,
        VT_Closure = 11,
        VTC_ManagedBit = 0x40,
        VTC_ConvertBit = 0x80,
        VTC_TypeMask = VTC_ConvertBit | 0x0F
    };

    // The movie side of a managed value.  src: modding community (Buffout 4 PDB)
    class ObjectInterface {
    public:
        // Scaleform::GFx::Value::ObjectInterface::SetMember  // src: modding community (Buffout 4 PDB)
        bool Scaleform_GFx_Value_ObjectInterface_SetMember(void* data, const char* name, const Value& value, bool isDisplayObject);
        // Scaleform::GFx::Value::ObjectInterface::GetMember  // src: modding community (Buffout 4 PDB)
        bool Scaleform_GFx_Value_ObjectInterface_GetMember(void* data, const char* name, Value* value, bool isDisplayObject);
        // Scaleform::GFx::Value::ObjectInterface::Invoke  // src: modding community (Buffout 4 PDB)
        bool Scaleform_GFx_Value_ObjectInterface_Invoke(void* data, Value* result, const char* name, const Value* args, uint64_t count,
                           bool isDisplayObject);
        // Scaleform::GFx::Value::ObjectInterface::GetElement  // src: modding community (Buffout 4 PDB)
        bool Scaleform_GFx_Value_ObjectInterface_GetElement(void* data, uint32_t index, Value* value);
        // Scaleform::GFx::Value::ObjectInterface::ObjectAddRef  // src: modding community (Buffout 4 PDB)
        void Scaleform_GFx_Value_ObjectInterface_ObjectAddRef(Value* value, void* data);
        // Scaleform::GFx::Value::ObjectInterface::ObjectRelease  // src: modding community (Buffout 4 PDB)
        void Scaleform_GFx_Value_ObjectInterface_ObjectRelease(Value* value, void* data);
    };

    union ValueUnion {
        int32_t IValue;
        uint32_t UIValue;
        double NValue;
        bool BValue;
        const char* pString;
        const char** pStringManaged;
        void* pData;
    };

    Value() : pObjectInterface(0), Type(VT_Undefined) {}
    Value(bool v) : pObjectInterface(0), Type(VT_Boolean) { mValue.BValue = v; }
    Value(int32_t v) : pObjectInterface(0), Type(VT_Int) { mValue.IValue = v; }
    Value(uint32_t v) : pObjectInterface(0), Type(VT_UInt) { mValue.UIValue = v; }
    Value(double v) : pObjectInterface(0), Type(VT_Number) { mValue.NValue = v; }
    Value(const char* v) : pObjectInterface(0), Type(VT_String) { mValue.pString = v; }

    ~Value()
    {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
        Type = VT_Undefined;
    }

    bool IsManagedValue() const { return (Type & VTC_ManagedBit) != 0; }
    bool IsArray() const { return (Type & VTC_TypeMask) == VT_Array; }
    bool IsNull() const { return (Type & VTC_TypeMask) == VT_Null; }
    bool IsObject() const
    {
        uint32_t type = Type & VTC_TypeMask;
        return type == VT_Object || type == VT_Array || type == VT_DisplayObject || type == VT_Closure;
    }
    bool IsDisplayObject() const { return (Type & VTC_TypeMask) == VT_DisplayObject; }
    bool GetBool() const { return mValue.BValue; }
    const char* GetString() const { return IsManagedValue() ? *mValue.pStringManaged : mValue.pString; }

    void SetNumber(double v)
    {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
        Type = VT_Number;
        mValue.NValue = v;
    }

    void SetBoolean(bool v)
    {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
        Type = VT_Boolean;
        mValue.BValue = v;
    }

    void AcquireManagedValue(const Value& src)
    {
        pObjectInterface = src.pObjectInterface;
        pObjectInterface->Scaleform_GFx_Value_ObjectInterface_ObjectAddRef(this, mValue.pData);
    }
    void ReleaseManagedValue()
    {
        pObjectInterface->Scaleform_GFx_Value_ObjectInterface_ObjectRelease(this, mValue.pData);
        pObjectInterface = 0;
    }

    bool SetMember(const char* name, const Value& value)
    {
        return pObjectInterface->Scaleform_GFx_Value_ObjectInterface_SetMember(mValue.pData, name, value, IsDisplayObject());
    }
    bool Invoke(const char* name, Value* result, const Value* args, uint64_t count)
    {
        return pObjectInterface->Scaleform_GFx_Value_ObjectInterface_Invoke(mValue.pData, result, name, args, count, IsDisplayObject());
    }
    bool GetElement(uint32_t index, Value* value) const { return pObjectInterface->Scaleform_GFx_Value_ObjectInterface_GetElement(mValue.pData, index, value); }
    bool GetMember(const char* name, Value* value) const
    {
        return pObjectInterface->Scaleform_GFx_Value_ObjectInterface_GetMember(mValue.pData, name, value, IsDisplayObject());
    }

    ObjectInterface* pObjectInterface;
    ValueType Type;
    ValueUnion mValue;
    uint64_t DataAux;  // src: reasoned (copied at +0x18)
};

}  // namespace GFx
}  // namespace Scaleform

// The thread's memory context.  src: reasoned
extern __declspec(thread) uint32_t etMemContextS;
// Files the thread's allocations under one memory context while it exists.  src: reasoned
struct ScopedMemoryContext {
    explicit ScopedMemoryContext(uint32_t context) : previous(etMemContextS) { etMemContextS = context; }
    ~ScopedMemoryContext() { etMemContextS = previous; }

    uint32_t previous;
};

// Set while the main menu waits for something.  src: reasoned
extern bool nsMainMenu_MenuReadyForInput;

// The name of the movie function ("SetToLoading").  src: reasoned
extern const char str_SetToLoading[];

// The main menu.  src: RTTI
class MainMenu {
public:
    // MainMenu::ShowLoading  // src: modding community (Buffout 4 PDB)
    void ShowLoading(bool loading);

    uint8_t pad000[0x20];  // src: reasoned (the menu object starts at +0x20)
    Scaleform::GFx::Value menuObj;
};

// Shows or hides the loading state of the menu movie.
void MainMenu::ShowLoading(bool aShowBlack)
{
    nsMainMenu_MenuReadyForInput = false;
    ScopedMemoryContext context(0x44);
    Scaleform::GFx::Value showBlack(aShowBlack);
    menuObj.Invoke(str_SetToLoading, 0, &showBlack, 1);
}
}   // namespace ns_MainMenu_ShowLoading

// @f4 0x1412a1fe0  game/interface/menus/MainMenu.cpp:2244
namespace ns_MainMenu_NotifyMenuOfNewGame {
namespace Scaleform {
    namespace GFx {
        // src: PC_PDB_2019
        class Value {
        public:
            // src: PC_PDB_2019
            class ObjectInterface {
            public:
                // src: PC_PDB_2019 0x1420b9c80
                void ObjectRelease(Value* value, void* data);
                // src: PC_PDB_2019
                bool Invoke(void* data, Value* result, const char* name, const Value* args, uint64_t numArgs,
                            bool isDisplayObject);
            };

            enum {
                kString = 6,
                kManagedBit = 0x40,
                kTypeMask = 0x8F,
                kDisplayObject = 10
            };

            Value(const char* text) : objectInterface(0), type(kString) { value.string = text; }
            ~Value()
            {
                if (IsManaged()) {
                    objectInterface->ObjectRelease(this, value.data);
                    objectInterface = 0;
                }
                type = 0;
            }

            Value& operator=(const char* text)
            {
                if (IsManaged()) {
                    objectInterface->ObjectRelease(this, value.data);
                    objectInterface = 0;
                }
                value.string = text;
                type = kString;
                return *this;
            }

            bool IsManaged() const { return (type & kManagedBit) != 0; }
            bool IsDisplayObject() const { return (type & kTypeMask) == kDisplayObject; }
            bool Invoke(const char* name, Value* result, const Value* args, uint64_t numArgs)
            {
                return objectInterface->Invoke(value.data, result, name, args, numArgs, IsDisplayObject());
            }

            ObjectInterface* objectInterface;
            uint32_t type;
            union {
                double number;
                const char* string;
                void* data;
            } value;
            uint64_t dataAux;
        };
    }
}

// src: PC_PDB_2019
enum DifficultyLevel {
    kDifficulty_VeryEasy,
    kDifficulty_Easy,
    kDifficulty_Normal,
    kDifficulty_Hard,
    kDifficulty_VeryHard,
    kDifficulty_Survival,
    kDifficulty_TrueSurvival  // src: modding community
};

// src: PC_PDB_2019
class TESDataHandler {
public:
    // src: PC_PDB_2019 0x140117d00
    bool CheckModsLoaded(bool everModded);
};

extern TESDataHandler* BSTSingletonSDMBase_pinstanceS_TESDataHandler;
extern uint32_t StartMenuBase_DLC_DataVersion;

// src: PC_PDB_2019
class StartMenuBase {
public:
    virtual ~StartMenuBase();

    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    Scaleform::GFx::Value menuObj;

protected:
    // src: PC_PDB_2019 0x140bbd1e0
    DifficultyLevel GetMenuDifficultyLevel();
};

// src: PC_PDB_2019
class MainMenu : public StartMenuBase {
protected:
    void NotifyMenuOfNewGame();
};

// Asks the menu to confirm starting a new game, warning about survival difficulty and loaded mods.
// src: PC_PDB_2019 0x1412a1fe0
void MainMenu::NotifyMenuOfNewGame()
{
    if (StartMenuBase_DLC_DataVersion >= 1) {
        Scaleform::GFx::Value newGamePrompt(GetMenuDifficultyLevel() == kDifficulty_TrueSurvival ? "$ConfirmNew_HC"
                                                                                           : "$ConfirmNew");
        if (BSTSingletonSDMBase_pinstanceS_TESDataHandler && BSTSingletonSDMBase_pinstanceS_TESDataHandler->CheckModsLoaded(false)) {
            newGamePrompt = GetMenuDifficultyLevel() == kDifficulty_TrueSurvival ? "$ConfirmNew_HC_Mods" : "$ConfirmNew_Mods";
        }
        menuObj.Invoke("ConfirmNewGame", 0, &newGamePrompt, 1);
    } else {
        menuObj.Invoke("ConfirmNewGame", 0, 0, 0);
    }
}
}   // namespace ns_MainMenu_NotifyMenuOfNewGame

// @f4 0x1412a2150  game/interface/menus/MainMenu.cpp:1365
namespace ns_MainMenu_InitMainList {
namespace Scaleform {
namespace GFx {
class Value {
public:
    class ObjectInterface {
    public:
        bool Invoke(void* object, Value* result, const char* method, const Value* args,
                    size_t argCount, bool isDisplayObject);
        void ObjectRelease(Value* value, void* object);
    };

    Value() : objectInterface(nullptr), type(VT_Undefined) {}

    void SetBoolean(bool boolean)
    {
        if (IsManagedValue()) {
            objectInterface->ObjectRelease(this, data.object);
            objectInterface = nullptr;
        }
        type = VT_Boolean;
        data.boolean = boolean;
    }

    ~Value()
    {
        if (IsManagedValue()) {
            objectInterface->ObjectRelease(this, data.object);
            objectInterface = nullptr;
        }
        type = VT_Undefined;
    }

    bool Invoke(const char* method, Value* result, const Value* args, size_t argCount) const
    {
        return objectInterface->Invoke(data.object, result, method, args, argCount, IsDisplayObject());
    }

    bool IsUndefined() const { return GetType() == VT_Undefined; }

private:
    enum ValueType : unsigned int {
        VT_Undefined = 0,
        VT_Boolean = 2,
        VT_DisplayObject = 10,
        VTF_TypeMask = 0x8f
    };

    ValueType GetType() const { return static_cast<ValueType>(type & VTF_TypeMask); }
    bool IsDisplayObject() const { return GetType() == VT_DisplayObject; }
    bool IsManagedValue() const { return (static_cast<unsigned char>(type >> 6) & 1) != 0; }

    ObjectInterface* objectInterface;
    ValueType type;
    union {
        bool boolean;
        void* object;
    } data;
    size_t dataAux;
};
}
}

enum MEM_CONTEXT { kMenuMemory = 0x42 };
extern __declspec(thread) MEM_CONTEXT etMemContextS;

class AutoMemContext {
public:
    explicit AutoMemContext(MEM_CONTEXT context) : previousContext(etMemContextS)
    {
        etMemContextS = context;
    }
    ~AutoMemContext() { etMemContextS = previousContext; }

private:
    MEM_CONTEXT previousContext;
};



class IMenu : public SWFToCodeFunctionHandler, public BSInputEventUser {
protected:
    Scaleform::GFx::Value menuObj;
};

extern unsigned int StartMenuBase_DLC_DataVersion;

class MainMenu : public IMenu {
protected:
    virtual void InitMainList();
};

// src: PC_PDB_2019 0x1412a2150
void MainMenu::InitMainList()
{
    AutoMemContext context(kMenuMemory);
    typedef Scaleform::GFx::Value Value;
    Value propsList[4];
    propsList[0].SetBoolean(true);
    propsList[1].SetBoolean(StartMenuBase_DLC_DataVersion >= 2);
    propsList[2].SetBoolean(true);
    propsList[3].SetBoolean(false);
    if (!menuObj.IsUndefined())
        menuObj.Invoke("InitList", nullptr, propsList, sizeof(propsList) / sizeof(propsList[0]));
}
}   // namespace ns_MainMenu_InitMainList

// @f4 0x1412a2b20  game/interface/menus/MainMenu.cpp:2503
namespace ns_MainMenu_ShowMenu {
namespace BSPlatform
{
    enum BNetResult
    {
    };

    struct BSExternalServerStatusInfo;
}

typedef std::function<void (BSPlatform::BNetResult, uint64_t, const char*)> BNetMessageCallback;
typedef std::function<void (BSPlatform::BNetResult, uint64_t, const BSPlatform::BSExternalServerStatusInfo&)> BNetServerStatusCallback;

extern __declspec(thread) uint32_t etMemContextS;   // thread memory context
extern void* BSTSingletonSDMBase_pinstanceS_BSPlatform;
extern bool nsMainMenu_MenuReadyForInput;

void LoginFunctions_MessageOfTheDayCallback(BSPlatform::BNetResult result, uint64_t id, const char* message);
void LoginFunctions_BnetServerStatusCallback(BSPlatform::BNetResult result, uint64_t id, const BSPlatform::BSExternalServerStatusInfo& info);
void BSPlatform_BSBethesdaPlatform_GetMOTDAsync(void* manager, BNetMessageCallback callback);
void BSPlatform_BSBethesdaPlatform_GetExternalServerStatusAsync(void* manager, BNetServerStatusCallback callback);
void Scaleform_GFx_Value_ObjectInterface_Invoke(void* a, void* b, void* c, const char* name, void* d, void* e, bool flag);

class MainMenu
{
public:
    void MainMenu_ShowMenu();

    char pad00[0x20];
    void* MenuObj_pObjectInterface;        // 0x20
    uint32_t MenuObj_Type;     // 0x28
    void* MenuObj_mValue;         // 0x30
};

void MainMenu::MainMenu_ShowMenu()
{
    uint32_t savedContext = etMemContextS;
    etMemContextS = 0x44;
    nsMainMenu_MenuReadyForInput = true;
    BSPlatform_BSBethesdaPlatform_GetMOTDAsync(BSTSingletonSDMBase_pinstanceS_BSPlatform, BNetMessageCallback(LoginFunctions_MessageOfTheDayCallback));
    BSPlatform_BSBethesdaPlatform_GetExternalServerStatusAsync(BSTSingletonSDMBase_pinstanceS_BSPlatform, BNetServerStatusCallback(LoginFunctions_BnetServerStatusCallback));
    Scaleform_GFx_Value_ObjectInterface_Invoke(MenuObj_pObjectInterface, MenuObj_mValue, 0, "ReturnToMainState", 0, 0, (MenuObj_Type & 0x8f) == 0xa);
    etMemContextS = savedContext;
}
}   // namespace ns_MainMenu_ShowMenu

// @f4 0x1412a2c10  game/interface/menus/MainMenu.cpp:2516
namespace ns_MainMenu_InvokeSetAllowSkip {
extern __declspec(thread) uint32_t etMemContextS;   // the thread's memory context

// Files the allocations of a scope under one memory context.
struct MemoryContextScope
{
    MemoryContextScope(uint32_t auiContext) : uiPrevious(etMemContextS) { etMemContextS = auiContext; }
    ~MemoryContextScope() { etMemContextS = uiPrevious; }

    uint32_t uiPrevious;
};

namespace Scaleform
{
namespace GFx
{
class Value
{
public:
    enum ValueTypeControl
    {
        VTC_ConvertBit = 0x80,
        VTC_ManagedBit = 0x40,
        VTC_TypeMask = VTC_ConvertBit | 0x0F
    };

    enum ValueType
    {
        VT_Undefined = 0x00,
        VT_Null = 0x01,
        VT_Boolean = 0x02,
        VT_Int = 0x03,
        VT_UInt = 0x04,
        VT_Number = 0x05,
        VT_String = 0x06,
        VT_StringW = 0x07,
        VT_Object = 0x08,
        VT_Array = 0x09,
        VT_DisplayObject = 0x0A
    };

    class ObjectInterface
    {
    public:
        bool Invoke(void* pdata, Value* presult, const char* name, const Value* pargs, unsigned __int64 nargs, bool isdobj);
        void ObjectAddRef(Value* val, void* pobj);
        void ObjectRelease(Value* val, void* pobj);
    };

    union ValueUnion
    {
        int IValue;
        unsigned UValue;
        double NValue;
        bool BValue;
        const char* pString;
        void* pData;
    };

    Value() : pObjectInterface(0), Type(VT_Undefined) {}
    Value(bool v) : pObjectInterface(0), Type(VT_Boolean) { mValue.BValue = v; }
    ~Value()
    {
        if (IsManagedValue())
            ReleaseManagedValue();
        Type = VT_Undefined;
    }

    bool IsManagedValue() const { return (Type & VTC_ManagedBit) != 0; }
    bool IsDisplayObject() const { return (Type & VTC_TypeMask) == VT_DisplayObject; }

    bool Invoke(const char* pmethodName, Value* presult, const Value* pargs, unsigned __int64 nargs)
    {
        return pObjectInterface->Invoke(mValue.pData, presult, pmethodName, pargs, nargs, IsDisplayObject());
    }

    const Value& operator=(const Value& src)
    {
        if (this != &src)
        {
            if (IsManagedValue())
                ReleaseManagedValue();
            Type = src.Type;
            mValue = src.mValue;
            DataAux = src.DataAux;
            if (src.IsManagedValue())
                AcquireManagedValue(src);
        }
        return *this;
    }

    void AcquireManagedValue(const Value& src)
    {
        pObjectInterface = src.pObjectInterface;
        pObjectInterface->ObjectAddRef(this, mValue.pData);
    }

    void ReleaseManagedValue()
    {
        pObjectInterface->ObjectRelease(this, mValue.pData);
        pObjectInterface = 0;
    }

    ObjectInterface* pObjectInterface;
    ValueType Type;
    ValueUnion mValue;
    unsigned __int64 DataAux;
};
}
}

// src: PC_PDB_2019 (class MainMenu, 1000 bytes); only what is used here is declared
class MainMenu
{
public:
    char cPad00[0x20];
    Scaleform::GFx::Value menuObj;   // 0x20 (IMenu::menuObj)

private:
    void InvokeSetAllowSkip(bool aSkip, bool aSplash);
};

// src: PC_PDB_2019 0x1412a2c10
void MainMenu::InvokeSetAllowSkip(bool aSkip, bool aSplash)
{
    MemoryContextScope kContext(0x44);
    Scaleform::GFx::Value args[2];
    args[0] = aSkip;
    args[1] = aSplash;
    menuObj.Invoke("SetAllowSkip", 0, args, 2);
}
}   // namespace ns_MainMenu_InvokeSetAllowSkip

// @f4 0x1412a3140  game/interface/menus/MainMenu.cpp:561
#pragma push_macro("SF_INLINE")
namespace ns_LoginFunctions_SteamAuthLoginCallback {
// The game's heap.  src: PC_PDB_2019 (class name)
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
        unsigned int UIValue;
        const char* pString;
        const char** pStringManaged;
        void* pData;
    };

    // The movie side of a managed value.  src: PC_PDB_2019 (class name)
    class ObjectInterface {
    public:
        // src: PC_PDB_2019 (bound names)
        bool GetMember(void* data, const char* name, Value* value, bool isDisplayObject) const;
        bool SetMember(void* data, const char* name, const Value& value, bool isDisplayObject);
        bool GetElement(void* data, unsigned int index, Value* value) const;
        unsigned int GetArraySize(void* data) const;
        bool RemoveElements(void* data, unsigned int index, int count);
        bool Invoke(void* data, Value* result, const char* name, const Value* args, uint64_t argCount, bool isDisplayObject);
        // src: PC_PDB_2019 (bound name)
        void ObjectAddRef(Value* value, void* data);
        // Scaleform::GFx::Value::ObjectInterface::ObjectRelease  // src: PC_PDB_2019 0x1420b9c80
        void ObjectRelease(Value* value, void* data);
    };

    Value() : pObjectInterface(0), Type(VT_Undefined) {}
    Value(bool v) : pObjectInterface(0), Type(VT_Boolean) { mValue.BValue = v; }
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

// The system's platform services (Steam on PC).  src: PC_PDB_2019 (class name)
class BSSystemUtility {
public:
    // BSSystemUtility::QInstance  src: PC_PDB_2019 (bound name)
    static BSSystemUtility& QInstance();
    virtual ~BSSystemUtility();
    // Gives the signed-in user's encrypted app ticket and its size.  src: reasoned (the Steam version stores a buffer
    // and its length)
    virtual void GetEncryptedAppTicket(unsigned char*& ticket, uint64_t& size);
};

namespace BSPlatform {
    // The result of a Bethesda.net request.  src: PC_PDB_2019 (enum name)
    enum BNetResult {};
    // What the Bethesda.net servers say about themselves.  src: PC_PDB_2019 (struct name)
    struct BSExternalServerStatusInfo;

    // The Bethesda.net platform.  src: PC_PDB_2019 (class name)
    class BSBethesdaPlatform {
    public:
        // src: PC_PDB_2019 (bound names)
        uint64_t LoginSteamAsync(unsigned char* ticket, uint64_t size, std::function<void (BNetResult, uint64_t)> callback);
        uint64_t GetMOTDAsync(std::function<void (BNetResult, uint64_t, const char*)> callback);
        uint64_t GetExternalServerStatusAsync(
            std::function<void (BNetResult, uint64_t, const BSExternalServerStatusInfo&)> callback);
    };
}

// The platform singleton.  src: reasoned
extern BSPlatform::BSBethesdaPlatform* BSTSingletonSDMBase_pinstanceS_BSPlatform;
// An empty message.  src: reasoned (points at an empty string)
extern const char* sBNetDeveloperUsername_uValue_str;

// The main menu's login functions.  src: PC_PDB_2019 (namespace name)
namespace LoginFunctions {
    // The movie objects that get the login answers, and whether a login is waiting.  src: reasoned
    extern Scaleform::GFx::Value LoginFunctions_ManagerObj;
    extern Scaleform::GFx::Value LoginFunctions_LoginObj;
    extern bool LoginFunctions_bLoginNeedsLink;

    // src: PC_PDB_2019 (bound names)
    void LinkedLoginCallback(BSPlatform::BNetResult result, uint64_t handle);
    void MessageOfTheDayCallback(BSPlatform::BNetResult result, uint64_t handle, const char* message);
    void BnetServerStatusCallback(BSPlatform::BNetResult result, uint64_t handle,
                                  const BSPlatform::BSExternalServerStatusInfo& info);
    void SteamAuthLoginCallback(int result);
}

// Logs in to Bethesda.net with the user's Steam ticket, or shows the login screen when there is no ticket; then asks
// for the message of the day and the server status.  src: PC_PDB_2019 0x1412a3140
void LoginFunctions::SteamAuthLoginCallback(int result)
{
    unsigned char* strAuthID;
    uint64_t AuthIDSize;
    BSSystemUtility::QInstance().GetEncryptedAppTicket(strAuthID, AuthIDSize);
    if (strAuthID && *strAuthID) {
        if (BSTSingletonSDMBase_pinstanceS_BSPlatform->LoginSteamAsync(strAuthID, AuthIDSize, LinkedLoginCallback) == (uint64_t)-1) {
            LoginFunctions_ManagerObj.Invoke("OnLoginSuccess", 0, 0, 0);
        }
    } else {
        LoginFunctions_bLoginNeedsLink = false;
        Scaleform::GFx::Value message(sBNetDeveloperUsername_uValue_str);
        LoginFunctions_LoginObj.Invoke("ShowLoginScreen", 0, &message, 1);
    }
    BSTSingletonSDMBase_pinstanceS_BSPlatform->GetMOTDAsync(MessageOfTheDayCallback);
    BSTSingletonSDMBase_pinstanceS_BSPlatform->GetExternalServerStatusAsync(BnetServerStatusCallback);
}
}   // namespace ns_LoginFunctions_SteamAuthLoginCallback
#pragma pop_macro("SF_INLINE")

// @f4 0x1412a3700  game/interface/menus/MainMenu.cpp:828
#pragma push_macro("SF_INLINE")
namespace ns_LoginFunctions_PopulateEULA {
// The game's heap.  src: PC_PDB_2019 (class name)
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

// A Scaleform movie.  src: PC_PDB_2019 (class name)
class Movie {
public:
    // Scaleform::GFx::Movie::CreateObject  // src: PC_PDB_2019 0x1420ff480 (the shared symbol map does not bind its
    // decorated name)
    void CreateObject(Value* value, const char* className, const Value* args, unsigned int argCount);
};

}  // namespace GFx
}  // namespace Scaleform

// The game's helpers for Scaleform values.  src: PC_PDB_2019 (namespace name)
namespace UIUtils {
    // src: PC_PDB_2019 (bound name)
    void CreateManagedString(Scaleform::GFx::Movie& movie, Scaleform::GFx::Value* value, const char* string);
}

// The engine's string.  src: PC_PDB_2019 (class name and layout)
template <class C, int N, class Policy>
class BSStringT {
public:
    const C* GetString() const { return pString ? pString : ""; }
    C* pString;
    uint16_t sLen;
    uint16_t sMaxLen;
};
typedef BSStringT<char, -1, DynamicMemoryManagementPol> BSString;

template <class T>
class BSTArrayIterator {
public:
    BSTArrayIterator(T* item) : current(item) {}
    BSTArrayIterator(const BSTArrayIterator& other) : current(other.current) {}
    ~BSTArrayIterator() {}
    T& operator*() const { return *current; }
    T* operator->() const { return current; }
    BSTArrayIterator& operator++()
    {
        ++current;
        return *this;
    }
    bool operator!=(const BSTArrayIterator& other) const { return current != other.current; }
    T* current;
};

// The engine's dynamic array.  src: PC_PDB_2019 (class name)
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    typedef BSTArrayIterator<T> iterator;
    iterator begin()
    {
        T* item = static_cast<T*>(data);
        if (!size) {
            item = 0;
        }
        return iterator(item);
    }
    iterator end()
    {
        T* item;
        if (!size) {
            item = 0;
        } else {
            item = static_cast<T*>(data) + size;
        }
        return iterator(item);
    }
};

namespace BSPlatform {
    // The result of a Bethesda.net request.  src: PC_PDB_2019 (enum name)
    enum BNetResult {};

    // A legal document from Bethesda.net.  src: PC_PDB_2019 (class name); layout src: reasoned (0x40 bytes; the id,
    // title and text the menu reads)
    class BSLegalDocument {
    public:
        int id;               // +00
        BSString title;       // +08
        uint64_t pad18[4];
        const char* text;     // +38
    };

    // The Bethesda.net platform.  src: PC_PDB_2019 (class name)
    class BSBethesdaPlatform {
    public:
    };
}
// The platform singleton.  src: PC_PDB_2019 (BSPlatform::BSBethesdaPlatform* pinstanceS)
extern BSPlatform::BSBethesdaPlatform* BSTSingletonSDMBase_pinstanceS_BSPlatform;

// The login screens' functions.  src: PC_PDB_2019 (namespace name)
namespace LoginFunctions {
    // The login movie, the legal documents and the EULA state.  src: reasoned
    extern Scaleform::GFx::Value LoginFunctions_LoginObj;
    extern BSTArray<BSPlatform::BSLegalDocument> LoginFunctions_LegalDocsA;
    extern float LoginFunctions_fEULATimeStamp;
    extern bool LoginFunctions_bAutoAcceptEula;
    extern bool LoginFunctions_bIsDownloadingEULA;

    // src: PC_PDB_2019 (bound names)
    void EnterEulaScreen();
    void PopulateEULA();
}

// Fills the EULA pages with the legal documents, then shows the new-account page (when the user came from it) or
// the EULA screen.  src: PC_PDB_2019 0x1412a3700
void LoginFunctions::PopulateEULA()
{
    LoginFunctions_fEULATimeStamp = 0.0f;
    LoginFunctions_bIsDownloadingEULA = false;
    Scaleform::GFx::Value EULAArray;
    LoginFunctions_LoginObj.GetMember("EULAPagesA", &EULAArray);
    EULAArray.RemoveElements(0);
    for (BSTArray<BSPlatform::BSLegalDocument>::iterator it = LoginFunctions_LegalDocsA.begin(), end = LoginFunctions_LegalDocsA.end();
         it != end; ++it) {
        Scaleform::GFx::Value newEULAPage;
        Scaleform::GFx::Value tempVal;
        LoginFunctions_LoginObj.pObjectInterface->pMovieRoot->CreateObject(&newEULAPage, 0, 0, 0);
        UIUtils::CreateManagedString(*LoginFunctions_LoginObj.pObjectInterface->pMovieRoot, &tempVal, it->text ? it->text : "");
        newEULAPage.SetMember("text", tempVal);
        UIUtils::CreateManagedString(*LoginFunctions_LoginObj.pObjectInterface->pMovieRoot, &tempVal, it->title.GetString());
        newEULAPage.SetMember("title", tempVal);
        newEULAPage.SetMember("id", Scaleform::GFx::Value(it->id));
        EULAArray.PushBack(newEULAPage);
    }
    if (LoginFunctions_bAutoAcceptEula) {
        LoginFunctions_LoginObj.Invoke("ShowNewAccountPage", 0, 0, 0);
    } else {
        EnterEulaScreen();
    }
}
}   // namespace ns_LoginFunctions_PopulateEULA
#pragma pop_macro("SF_INLINE")

// @f4 0x1412a4190  game/interface/menus/MainMenu.cpp:1122
#pragma push_macro("SF_INLINE")
namespace ns_LoginFunctions_InitLoginObject {
// The game's heap.  src: PC_PDB_2019 (class name)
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
        unsigned int UIValue;
        const char* pString;
        const char** pStringManaged;
        void* pData;
    };

    // The movie side of a managed value.  src: PC_PDB_2019 (class name)
    class ObjectInterface {
    public:
        // src: PC_PDB_2019 (bound names)
        bool GetMember(void* data, const char* name, Value* value, bool isDisplayObject) const;
        bool SetMember(void* data, const char* name, const Value& value, bool isDisplayObject);
        bool GetElement(void* data, unsigned int index, Value* value) const;
        unsigned int GetArraySize(void* data) const;
        bool RemoveElements(void* data, unsigned int index, int count);
        bool Invoke(void* data, Value* result, const char* name, const Value* args, uint64_t argCount, bool isDisplayObject);
        // src: PC_PDB_2019 (bound name)
        void ObjectAddRef(Value* value, void* data);
        // Scaleform::GFx::Value::ObjectInterface::ObjectRelease  // src: PC_PDB_2019 0x1420b9c80
        void ObjectRelease(Value* value, void* data);
    };

    Value() : pObjectInterface(0), Type(VT_Undefined) {}
    Value(bool v) : pObjectInterface(0), Type(VT_Boolean) { mValue.BValue = v; }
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

// The main menu's login functions.  src: PC_PDB_2019 (namespace name)
namespace LoginFunctions {
    // The movie object of the login screen.  src: reasoned
    extern Scaleform::GFx::Value LoginFunctions_LoginObj;

    // src: PC_PDB_2019 (bound name)
    void InitLoginObject(Scaleform::GFx::Value& armanagerObj, Scaleform::GFx::Value& arloginObj);
}

// Keeps the login screen's movie object and tells it to show Skip instead of Cancel.  src: PC_PDB_2019 0x1412a4190
void LoginFunctions::InitLoginObject(Scaleform::GFx::Value& armanagerObj, Scaleform::GFx::Value& arloginObj)
{
    LoginFunctions_LoginObj = arloginObj;
    LoginFunctions_LoginObj.SetMember("UseSkipInsteadOfCancel", Scaleform::GFx::Value(true));
}
}   // namespace ns_LoginFunctions_InitLoginObject
#pragma pop_macro("SF_INLINE")

// @f4 0x1412a4290  game/interface/menus/MainMenu.cpp:1130
namespace ns_LoginFunctions_ShowSpinnerText {
// LoginFunctions_ShowSpinnerText: calls ShowSpinner on the interface object held in LoginFunctions_LoginObj with the given text, when that value
// is neither undefined nor null. Scaleform::GFx::Value after CommonLibF4 (GFx_Player.h: layout, types, the inline
// constructor, destructor and Invoke); the object interface's out-of-line Invoke and ObjectRelease are placeholders;
// private stand-ins until include/ has them.

namespace Scaleform
{
    namespace GFx
    {
        // src: CommonLibF4 GFx_Player.h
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

                kManagedBit = 1 << 6,
                kConvertBit = 1 << 7,
                kTypeMask = kConvertBit | 0x0F
            };

            class ObjectInterface
            {
            public:
                bool Invoke(void* data, Value* result, const char* name, const Value* args, size_t numArgs, bool isDisplayObject);   // Invoke
                void ObjectRelease(Value* value, void* object);   // ObjectRelease
            };

            Value(const char* text) : _objectInterface(0), _type(kString) { _value.string = text; }

            ~Value()
            {
                if (IsManagedValue())
                    ReleaseManagedValue();
                _type = kUndefined;
            }

            int GetType() const { return _type & kTypeMask; }
            bool IsUndefined() const { return GetType() == kUndefined; }
            bool IsNull() const { return GetType() == kNull; }
            bool IsDisplayObject() const { return GetType() == kDisplayObject; }
            bool IsManagedValue() const { return (_type & kManagedBit) != 0; }
            void ReleaseManagedValue() { _objectInterface->ObjectRelease(this, _value.data); }

            bool Invoke(const char* name, Value* result, const Value* args, size_t numArgs)
            {
                return _objectInterface->Invoke(_value.data, result, name, args, numArgs, IsDisplayObject());
            }

            union ValueUnion
            {
                const char* string;
                void* data;
            };

            ObjectInterface* _objectInterface;
            int _type;
            ValueUnion _value;
        };
    }
}

extern Scaleform::GFx::Value LoginFunctions_LoginObj;   // the interface object

void LoginFunctions_ShowSpinnerText(const char* astrText)
{
    if (!LoginFunctions_LoginObj.IsUndefined() && !LoginFunctions_LoginObj.IsNull())
    {
        Scaleform::GFx::Value spinnerTextVal(astrText);
        LoginFunctions_LoginObj.Invoke("ShowSpinner", 0, &spinnerTextVal, 1);
    }
}
}   // namespace ns_LoginFunctions_ShowSpinnerText

// @f4 0x1412a45e0  game/interface/menus/MainMenu.cpp:724
namespace ns_LoginFunctions_BnetServerStatusCallback {
// src: PC_PDB_2019 0x1412a45e0

namespace Scaleform {
namespace GFx {

class Value {
public:
    enum ValueType {
        VT_Undefined = 0x00,
        VT_Boolean = 0x02,
        VT_Object = 0x08,
        VT_DisplayObject = 0x0a,
        VT_Closure = 0x0b,
        VTC_ManagedBit = 0x40,
        VTC_TypeMask = 0x8f
    };

    union ValueUnion {
        bool BValue;
        double NValue;
        void* pData;
    };

    class ObjectInterface {
    public:
        bool Invoke(void* pdata, Value* presult, const char* name, const Value* pargs, unsigned __int64 nargs,
                    bool isdobj);
        void ObjectRelease(Value* val, void* pobj);
    };

    Value() : pObjectInterface(0), Type(VT_Undefined) {}
    Value(bool v) : pObjectInterface(0), Type(VT_Boolean) { mValue.BValue = v; }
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
    Value(const Value& src) : pObjectInterface(0), Type(src.Type)
    {
        mValue = src.mValue;
        DataAux = src.DataAux;
        if (src.IsManagedValue()) {
            AcquireManagedValue(src);
        }
    }
    ~Value()
    {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
        Type = VT_Undefined;
    }

    ValueType GetType() const { return ValueType(Type & VTC_TypeMask); }
    bool IsManagedValue() const { return (Type & VTC_ManagedBit) != 0; }
    bool IsObject() const { return GetType() >= VT_Object && GetType() <= VT_Closure; }
    bool IsDisplayObject() const { return GetType() == VT_DisplayObject; }
    bool Invoke(const char* name, Value* presult, const Value* pargs, unsigned __int64 nargs)
    {
        return pObjectInterface->Invoke(mValue.pData, presult, name, pargs, nargs, IsDisplayObject());
    }

private:
    void AcquireManagedValue(const Value& src);
    void ReleaseManagedValue()
    {
        pObjectInterface->ObjectRelease(this, mValue.pData);
        pObjectInterface = 0;
    }

public:
    ObjectInterface* pObjectInterface;   // +0x00
    ValueType Type;                      // +0x08
    ValueUnion mValue;                   // +0x10
    unsigned __int64 DataAux;            // +0x18
};

}  // namespace GFx
}  // namespace Scaleform

namespace BSPlatform {

enum BNetResult {
    BNET_OK = 0
};

struct BSExternalServerStatusInfo {
    enum Status {
        STATUS_UP = 0
    };

    Status eCreationClubStatus;   // +0x00
    Status eModsStatus;           // +0x04
};

}  // namespace BSPlatform

extern Scaleform::GFx::Value LoginFunctions_ManagerObj;

namespace LoginFunctions {

void BnetServerStatusCallback(BSPlatform::BNetResult aeResult, unsigned __int64 auiRequestId,
                              const BSPlatform::BSExternalServerStatusInfo& arStatusInfo)
{
    if (aeResult == BSPlatform::BNET_OK && LoginFunctions_ManagerObj.IsObject()) {
        Scaleform::GFx::Value args[2];
        args[0] = Scaleform::GFx::Value(arStatusInfo.eCreationClubStatus ==
                                        BSPlatform::BSExternalServerStatusInfo::STATUS_UP);
        args[1] = Scaleform::GFx::Value(arStatusInfo.eModsStatus == BSPlatform::BSExternalServerStatusInfo::STATUS_UP);
        LoginFunctions_ManagerObj.Invoke("UpdateBnetStatus", 0, args, 2);
    }
}

}  // namespace LoginFunctions
}   // namespace ns_LoginFunctions_BnetServerStatusCallback

// @f4 0x1412a47a0  game/interface/menus/MainMenu.cpp:872
namespace ns_MainMenu_lambda_a83b60c3_operator_call {
namespace BSPlatform {
    enum BNetResult {
        kBNetSuccess = 0
    };

    class BSBethesdaPlatform {
    public:
        BNetResult Logout();
    };
}

namespace Scaleform {
namespace GFx {

class Value {
public:
    class ObjectInterface {
    public:
        bool Invoke(void* pdata, Value* presult, const char* name, const Value* pargs, size_t nargs, bool isdobj);
        void ObjectRelease(Value* pval, void* pdata);
    };

    enum ValueType {
        VT_Undefined = 0,
        VT_Null = 1,
        VT_String = 6,
        VT_DisplayObject = 10,
        VT_TypeMask = 0x8F,
        VT_ManagedBit = 0x40
    };

    ObjectInterface* pObjectInterface;
    uint32_t Type;
    union {
        const char* pString;
        void* pData;
    } mValue;
    size_t DataAux;

    Value(const char* ps) : pObjectInterface(0), Type(VT_String) {
        mValue.pString = ps;
    }

    ~Value() {
        if (IsManagedValue()) {
            pObjectInterface->ObjectRelease(this, mValue.pData);
        }
    }

    bool IsManagedValue() const {
        return ((Type >> 6) & 1) != 0;
    }

    bool IsDefined() const {
        return (Type & VT_TypeMask) > VT_Null;
    }

    bool IsDisplayObject() const {
        return (Type & VT_TypeMask) == VT_DisplayObject;
    }

    bool Invoke(const char* name, Value* presult, const Value* pargs, size_t nargs) {
        return pObjectInterface->Invoke(mValue.pData, presult, name, pargs, nargs, IsDisplayObject());
    }
};

}
}

class BSSystemUtility {
public:
    virtual ~BSSystemUtility();
    virtual void GetAuthID(const char** appAuthID, size_t* apSize) = 0;

    static BSSystemUtility& QInstance();
    void AuthenticateUser();

    uint64_t unk08; uint64_t unk10; uint64_t unk18; uint64_t unk20;
    uint64_t unk28; uint64_t unk30; uint64_t unk38; uint64_t unk40;
    uint64_t unk48; uint64_t unk50; uint64_t unk58; uint64_t unk60;
    uint64_t unk68; uint64_t unk70; uint64_t unk78; uint64_t unk80;
    uint64_t pTitleNetworkId; uint64_t unk90; uint64_t unk98; uint64_t unkA0;
    void (*pAuthCallback)(int);
};

namespace LoginFunctions {
    bool AttemptLogin(const char* apUser, const char* apPass);
    void ReturnToLoginAfterFailure(BSPlatform::BNetResult aeResult);
    void SteamAuthLoginCallback(int aiCode);
}

struct AuthEntry {
    int32_t id;
    int32_t unk04;
    uint64_t unk08; uint64_t unk10; uint64_t unk18;
    uint64_t unk20; uint64_t unk28; uint64_t unk30; uint64_t unk38;
};

template <class T>
struct SimpleArray : public BSTArrayHeapAllocator, public BSTArrayBase {
    T& operator[](uint32_t i) { return static_cast<T*>(data)[i]; }
};

extern SimpleArray<AuthEntry> LoginFunctions_LegalDocsA;
extern SimpleArray<bool> LoginFunctions_DocsAcceptedA;
extern bool LoginFunctions_bDoUnamePassLoginAfterEula;
extern const char* LoginFunctions_strLastUsername;
extern const char* LoginFunctions_strLastPassword;
extern const char str_empty[];
extern BSPlatform::BSBethesdaPlatform* BSTSingletonSDMBase_pinstanceS_BSPlatform;
extern Scaleform::GFx::Value LoginFunctions_LoginObj;
extern Scaleform::GFx::Value LoginFunctions_ManagerObj;

struct LoginCallbackLambda {
    int32_t authId;

    void operator()(BSPlatform::BNetResult aeResult, void* apFormal) const;
};

// src: PC_PDB_2019 0x1412a47a0
void LoginCallbackLambda::operator()(BSPlatform::BNetResult aeResult, void* apFormal) const {
    (void)apFormal;
    if (aeResult == BSPlatform::kBNetSuccess) {
        bool allMatched = true;
        for (uint32_t i = 0; i < LoginFunctions_LegalDocsA.size; ++i) {
            if (authId == LoginFunctions_LegalDocsA[i].id) {
                LoginFunctions_DocsAcceptedA[i] = true;
            }
        }

        for (uint32_t i = 0; i < LoginFunctions_DocsAcceptedA.size; ++i) {
            if (!allMatched) {
                return;
            }
            allMatched = LoginFunctions_DocsAcceptedA[i];
        }

        if (!allMatched) {
            return;
        }

        const char* strAuthID;
        size_t AuthIDSize;
        BSSystemUtility::QInstance().GetAuthID(&strAuthID, &AuthIDSize);
        if (!strAuthID || !*strAuthID) {
            LoginFunctions_ManagerObj.Invoke("OnLoginSuccess", 0, 0, 0);
            return;
        }

        if (LoginFunctions_bDoUnamePassLoginAfterEula) {
            const char* user = LoginFunctions_strLastUsername ? LoginFunctions_strLastUsername : str_empty;
            const char* pass = LoginFunctions_strLastPassword ? LoginFunctions_strLastPassword : str_empty;
            LoginFunctions::AttemptLogin(user, pass);
            return;
        }

        BSTSingletonSDMBase_pinstanceS_BSPlatform->Logout();
        if (LoginFunctions_LoginObj.IsDefined()) {
            Scaleform::GFx::Value arg("$Logging you in...");
            LoginFunctions_LoginObj.Invoke("ShowSpinner", 0, &arg, 1);
        }

        BSSystemUtility::QInstance().pAuthCallback = &LoginFunctions::SteamAuthLoginCallback;
        BSSystemUtility::QInstance().AuthenticateUser();
    } else {
        LoginFunctions::ReturnToLoginAfterFailure(aeResult);
    }
}
}   // namespace ns_MainMenu_lambda_a83b60c3_operator_call

// @f4 0x1412a4a10  game/interface/menus/MainMenu.cpp:977
// src: PDB 1.10.155 0x1412a4a10 (function name, parameters and locals; class, struct, enumeration, enumerator, member,
// method and layout of the stand-in types; untouched ranges are gaps named by their offset)

namespace LoginFunctions
{
    // src: PC_PDB_2019 0x1412a32e0
    void SteamAuthLinkCallback(int);
}


namespace BSPlatform
{
    // src: PDB 1.10.155 (enum BNetResult: the enumerators the code uses)
    enum BNetResult
    {
        BNET_SUCCESS = 0,
        BNET_UNACCEPTED_LEGAL_DOCUMENT = 0x6e,
        BNET_BEAM_EMAIL_ADDRESS_ALREADY_TAKEN = 0x78
    };

    // src: PDB 1.10.155 (class BSBethesdaPlatform)
    class BSBethesdaPlatform
    {
    public:
        // BSBethesdaPlatform::GetBNetResultString (src: PDB 1.10.155): the shared map has no name at this address.
        static const char* GetBNetResultString(BNetResult aeResult);
    };
}

namespace Scaleform
{
    namespace GFx
    {
        // src: PC_PDB_2019 0x1420b1d20, 0x1420b9c80, 0x1420b9c30, 0x140a01aa0; src: PDB 1.10.155 (class Value)
        class Value
        {
        protected:
            enum ValueTypeControl
            {
                VTC_ManagedBit = 0x40,
                VTC_TypeMask = 0x8f
            };

            class ObjectInterface
            {
            public:
                bool Invoke(void* apData, Value* apResult, const char* apName, const Value* apArgs, unsigned __int64 auiArgCount,
                            bool abDisplayObject);
                void ObjectAddRef(Value* apValue, void* apData);
                void ObjectRelease(Value* apValue, void* apData);
            };

        public:
            enum ValueType
            {
                VT_Undefined = 0x00,
                VT_String = 0x06,
                VT_DisplayObject = 0x0a
            };

            Value() : pObjectInterface(0), Type(VT_Undefined) {}
            Value(const char* apString) : pObjectInterface(0), Type(VT_String) { mValue.pString = apString; }
            Value(const Value& arSource)
                : pObjectInterface(0), Type(arSource.Type), mValue(arSource.mValue), DataAux(arSource.DataAux)
            {
                if (arSource.IsManagedValue())
                    AcquireManagedValue(arSource);
            }

            ~Value()
            {
                if (IsManagedValue())
                    ReleaseManagedValue();
                Type = VT_Undefined;
            }

            const Value& operator=(const Value& arSource)
            {
                if (this != &arSource)
                {
                    if (IsManagedValue())
                        ReleaseManagedValue();
                    Type = arSource.Type;
                    mValue = arSource.mValue;
                    DataAux = arSource.DataAux;
                    if (arSource.IsManagedValue())
                        AcquireManagedValue(arSource);
                }
                return *this;
            }

            ValueType GetType() const { return static_cast<ValueType>(Type & VTC_TypeMask); }
            bool IsDisplayObject() const { return GetType() == VT_DisplayObject; }

            bool Invoke(const char* apName, Value* apResult, const Value* apArgs, unsigned __int64 auiArgCount)
            {
                return pObjectInterface->Invoke(mValue.pData, apResult, apName, apArgs, auiArgCount, IsDisplayObject());
            }

        protected:
            ObjectInterface* pObjectInterface;

            union ValueUnion
            {
                long IValue;
                unsigned long UIValue;
                double NValue;
                bool BValue;
                const char* pString;
                const char** pStringManaged;
                const wchar_t* pStringW;
                void* pData;
            };

            ValueType Type;
            ValueUnion mValue;
            unsigned __int64 DataAux;

            bool IsManagedValue() const { return (Type & VTC_ManagedBit) != 0; }

            void AcquireManagedValue(const Value& arSource)
            {
                pObjectInterface = arSource.pObjectInterface;
                pObjectInterface->ObjectAddRef(this, mValue.pData);
            }

            void ReleaseManagedValue()
            {
                pObjectInterface->ObjectRelease(this, mValue.pData);
                pObjectInterface = 0;
            }
        };
    }
}

extern Scaleform::GFx::Value LoginFunctions_LoginObj;
extern bool LoginFunctions_bAutoAcceptEula;
extern bool LoginFunctions_bNeedEula;
extern const char* sBNetDeveloperUsername_uValue_str;

// The lambda of this function, written out as the closure the compiler generates (its capture and its call operator), because the checker binds only placeholders.
// src: PDB 1.10.155 (the lambda inside LoginFunctions::CreateQuickAccount: its capture and its call operator)
class lambda_6d4359260f667c5c02878b9918893e31
{
public:
    void operator()(BSPlatform::BNetResult aeResult, unsigned __int64 aRequestID) const;

    Scaleform::GFx::Value astrEmailAddress;
};

// src: PDB 1.10.155 0x1412a4a10 (the lambda's call operator)
void lambda_6d4359260f667c5c02878b9918893e31::operator()(BSPlatform::BNetResult aeResult, unsigned __int64 aRequestID) const
{
    if (aeResult == BSPlatform::BNET_SUCCESS)
    {
        BSSystemUtility::QInstance().pUserAuthNotificationCallback = &LoginFunctions::SteamAuthLinkCallback;
        BSSystemUtility::QInstance().AuthenticateUser();
    }
    else if (aeResult == BSPlatform::BNET_BEAM_EMAIL_ADDRESS_ALREADY_TAKEN)
    {
        LoginFunctions_bAutoAcceptEula = false;
        LoginFunctions_LoginObj.Invoke("HideSpinner", 0, 0, 0);
        Scaleform::GFx::Value arg;
        arg = sBNetDeveloperUsername_uValue_str;
        LoginFunctions_LoginObj.Invoke("ShowLoginScreen", 0, &arg, 1);
    }
    else if (aeResult == BSPlatform::BNET_UNACCEPTED_LEGAL_DOCUMENT)
    {
        LoginFunctions_bNeedEula = true;
        BSSystemUtility::QInstance().pUserAuthNotificationCallback = &LoginFunctions::SteamAuthLinkCallback;
        BSSystemUtility::QInstance().AuthenticateUser();
    }
    else
    {
        LoginFunctions_LoginObj.Invoke("HideSpinner", 0, 0, 0);
        Scaleform::GFx::Value args[2];
        args[0] = astrEmailAddress;
        args[1] = Scaleform::GFx::Value(BSPlatform::BSBethesdaPlatform::GetBNetResultString(aeResult));
        LoginFunctions_LoginObj.Invoke("ShowNewAccountPage", 0, args, 2);
    }
}

// @f4 0x1412a5600  bscore/BSStringUtilities.h:33
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_BSStringUtilities_Split_MainMenu {
// Source: disassembly of 0x1412a5600 + PC_PDB_2019 facts: pdb_function name, params and locals (ptokContext, buff),
// pdb_class BSStringT<char,-1,DynamicMemoryManagementPol> layout; shared BSTArray.h / MemoryManager.h; map callee names.
#define BSTARRAY_SPECIAL_MEMBERS
#define BSTARRAYHEAP_SPECIAL_MEMBERS

// src: PC_PDB_2019 DynamicMemoryManagementPol<char,-1> (empty policy base)
template <class T, int N>
class DynamicMemoryManagementPol {
protected:
    // src: PC_PDB_2019 DynamicMemoryManagementPol<char,-1>::Allocate (map ?Allocate@?$DynamicMemoryManagementPol@D$0?0@@IEAA_K_KAEAPEAD@Z)
    uint64_t Allocate(uint64_t auiSize, T*& apString);
    // src: reasoned (the policy's release of a string block, the pair of PC_PDB_2019 DynamicMemoryManagementPol::Allocate)
    void Free(T* apString) { MemoryManager::Instance().Deallocate(apString, false); }
};

// src: PC_PDB_2019 DynamicMemoryManagementPol<char,-1>::Allocate (map name of 0x140043110), body from its disassembly
// @f4-second-body 0x140043110
template <class T, int N>
uint64_t DynamicMemoryManagementPol<T, N>::Allocate(uint64_t auiSize, T*& apString)
{
    if (auiSize > (uint64_t)N)
        auiSize = (uint64_t)N;
    apString = static_cast<T*>(MemoryManager::Instance().Allocate(auiSize, 0, false));
    return apString ? auiSize : 0;
}

// src: PC_PDB_2019 BSStringT<char,-1,DynamicMemoryManagementPol> (bscore/bsstring.h:459, 16 bytes)
template <class T, int N, template <class, int> class Pol>
class BSStringT : public Pol<T, N> {
public:
    BSStringT(const T* apString) : pString(0), sLen(0), sMaxLen(0) { Set(apString, 0); }
    BSStringT(BSStringT&& arString) : sLen(arString.sLen)
    {
        unsigned short usMaxLen = arString.sMaxLen;   // src: reasoned (the taken max length, held while the source is cleared) // Q14: source lengths cleared before the copy is stored, as the game does
        arString.sLen = 0;
        arString.sMaxLen = 0;
        sMaxLen = usMaxLen;
        T* pTemp = arString.pString;   // src: reasoned (the taken buffer, held while the source is cleared) // Q14: source pointer cleared before the copy is stored, as the game does
        arString.pString = 0;
        pString = pTemp;
    }
    ~BSStringT()
    {
        if (pString) {
            this->Free(pString);
            pString = 0;
        }
    }
    bool Set(const T* apString, uint64_t auiLength);

    T* pString;               // 0x00
    unsigned short sLen;      // 0x08
    unsigned short sMaxLen;   // 0x0a
};

// src: PC_PDB_2019 bscore/bstarray.h:255 (BSTArray<T, Allocator> : Allocator, BSTArrayBase; flag-only copy of BSTArray_inst.h)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    uint32_t Add(T&& arItem)
    {
        uint32_t uiIndex = AddUninitialized(BSTArrayAllocatorFunctor<Allocator>(this), Allocator::QAllocSize(), sizeof(T));
        new (static_cast<T*>(Allocator::QBuffer()) + uiIndex) T(static_cast<T&&>(arItem));
        return uiIndex;
    }
    void Clear(bool abFreeMemory)
    {
        if (Allocator::QBuffer()) {
            DestructItems(0, size);
            if (abFreeMemory)
                Allocator::Deallocate();
            size = 0;
        }
    }

private:
    void DestructItems(uint32_t auiStartIndex, uint32_t auiCount)
    {
        if (auiCount) {
            T* pItem = static_cast<T*>(Allocator::QBuffer()) + auiStartIndex;
            for (uint32_t i = 0; i < auiCount; ++i, ++pItem)
                pItem->~T();
        }
    }
};

// src: PC_PDB_2019 BSStringT<char,-1,DynamicMemoryManagementPol>::Set (map name of 0x140044040), body from its disassembly
// @f4-second-body 0x140044040
template <class T, int N, template <class, int> class Pol>
bool BSStringT<T, N, Pol>::Set(const T* apString, uint64_t auiLength)
{
    uint64_t uiLen = apString ? strlen(apString) : 0;   // src: reasoned (length of the new text)
    if (!auiLength)   // Q14: the length parameter reused as the wanted size, branch order as in the game
        auiLength = uiLen + 1;
    else
        ++auiLength;
    uint64_t uiSize = auiLength;   // src: reasoned (bytes wanted, the null included)
    T* pOldString = pString;   // src: reasoned (the buffer before a reallocation, freed after the copy)
    if (uiSize > sMaxLen) {
        uint64_t uiAllocated = this->Allocate(uiSize, pString);   // src: reasoned (bytes the policy gave back)
        sMaxLen = (unsigned short)(uiAllocated <= 0xffff ? uiAllocated : 0xffff);   // Q14: clamp written in the game's compare order
        if (sMaxLen < uiSize)
            uiSize = sMaxLen;
    }
    if (uiSize <= uiLen)
        uiLen = uiSize - 1;
    if (pString) {
        if (apString) {
            if (sMaxLen >= 1) {
                uint64_t uiDestSize = sMaxLen < uiLen ? sMaxLen : uiLen;   // src: reasoned (the size passed to the copy)
                if (apString + uiLen > pString && pString + uiDestSize > apString)
                    memmove_s(pString, uiDestSize, apString, uiLen);
                else
                    memcpy_s(pString, uiDestSize, apString, uiLen);
                pString[uiLen] = 0;
                sLen = (unsigned short)(uiLen <= 0xffff ? uiLen : 0xffff);
            } else {
                sLen = 0;
            }
        } else if (uiSize) {
            *pString = 0;
            sLen = 0;
        } else {
            pString = 0;
            sLen = 0;
            sMaxLen = 0;
        }
        if (pOldString != pString && pOldString)
            this->Free(pOldString);
    }
    return uiLen != 0;
}

typedef BSStringT<char, -1, DynamicMemoryManagementPol> BSString;   // src: reasoned (short name for the PDB string type)

extern "C" const char str_empty[];

namespace BSStringUtilities {
template <class String, class Allocator>
void Split(const char* apString, const char* apSplitOn, BSTArray<String, Allocator>& arSplitStrings, bool abAllowEmptyFields);

// src: PC_PDB_2019 0x1412a5600
template <>
void Split<BSString, BSTArrayHeapAllocator>(const char* apString, const char* apSplitOn, BSTArray<BSString, BSTArrayHeapAllocator>& arSplitStrings, bool abAllowEmptyFields)
{
    uint32_t uiLen = (uint32_t)strlen(apString) + 1;
    MemoryManager::AutoScrapBuffer buff(uiLen, 8);
    char* pBuffer = static_cast<char*>(buff.pPtr);
    strcpy_s(pBuffer, uiLen, apString);
    arSplitStrings.Clear(true);

    if (abAllowEmptyFields && uiLen > 1 && apSplitOn && *apString == *apSplitOn)
        arSplitStrings.Add(BSString(str_empty));

    char* ptokContext = 0;
    for (char* pToken = strtok_s(pBuffer, apSplitOn, &ptokContext); pToken; pToken = strtok_s(0, apSplitOn, &ptokContext)) {
        arSplitStrings.Add(BSString(pToken));
        if (abAllowEmptyFields) {
            for (; *ptokContext && strchr(apSplitOn, *ptokContext); ++ptokContext) {
                *ptokContext = 0;
                arSplitStrings.Add(BSString(ptokContext));
            }
        }
    }

    if (abAllowEmptyFields && uiLen > 1 && strchr(apSplitOn, apString[uiLen - 2]))
        arSplitStrings.Add(BSString(str_empty));
}
}
}   // namespace ns_BSStringUtilities_Split_MainMenu
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x1412a6680  VC/functional:239
namespace ns_std_Func_impl_dtor_lambda_6d435926 {
extern uint8_t std_Func_impl_vftable_lambda_6d435926[];
extern uint8_t std_Func_base_vftable_BSPlatform_BNetResult_uint64_3[];

namespace Scaleform
{
    namespace GFx
    {
        class Value
        {
        public:
            enum ValueTypeControl
            {
                VTC_ManagedBit = 0x40
            };

            class ObjectInterface
            {
            public:
                void ObjectRelease(Value* apVal, void* apData);
            };

            ObjectInterface* pObjectInterface;
            uint32_t Type;
            uint32_t uiPad;
            void* mValue;

            bool IsManagedValue() const
            {
                return (Type & VTC_ManagedBit) != 0;
            }

            void ReleaseManagedValue()
            {
                pObjectInterface->ObjectRelease(this, mValue);
                pObjectInterface = 0;
            }

            ~Value()
            {
                if (IsManagedValue())
                    ReleaseManagedValue();
                Type = 0;
            }
        };
    }
}

struct BNetCallbackFuncBase
{
    void* pVtable;

    ~BNetCallbackFuncBase()
    {
        pVtable = std_Func_base_vftable_BSPlatform_BNetResult_uint64_3;
    }
};

// src: PC_PDB_2019 0x1412a6680
struct MainMenuBNetCallbackFuncImpl : public BNetCallbackFuncBase
{
    Scaleform::GFx::Value m_callbackValue;

    ~MainMenuBNetCallbackFuncImpl();
};

// src: PC_PDB_2019 0x1412a6680
MainMenuBNetCallbackFuncImpl::~MainMenuBNetCallbackFuncImpl()
{
    pVtable = std_Func_impl_vftable_lambda_6d435926;
}
}   // namespace ns_std_Func_impl_dtor_lambda_6d435926

// @f4 0x1412a6bc0  bsmenu/tmenufactory.h:49
namespace ns_TMenuFactory_MainMenu_g_pMainMenuNameA_CreateMenu {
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
class MainMenu : public IMenu {
public:
    // MainMenu::MainMenu(UIMessage&)  // src: modding community (Buffout 4 PDB)
    MainMenu* MainMenu_ctor(UIMessage& message);
};

// src: reasoned (the other menus' factories use g_p<Menu>Name)
extern char* g_pMainMenuName;

// Makes the menu named MenuName.  src: modding community (Buffout 4 PDB)
template <class T, char** MenuName>
class TMenuFactory {
public:
    static IMenu* CreateMenu(UIMessage& message);
};

// Allocates and constructs a MainMenu.  src: reasoned (the TMenuFactory shape; it constructs a MainMenu)
template <>
IMenu* TMenuFactory<MainMenu, &g_pMainMenuName>::CreateMenu(UIMessage& arMessage)
{
    MemoryContextScope context(66);
    void* memory = Scaleform_Memory_pGlobalHeap->Alloc(0x3E8);  // sizeof(MainMenu)
    if (memory) {
        return static_cast<MainMenu*>(memory)->MainMenu_ctor(arMessage);
    }
    return 0;
}
}   // namespace ns_TMenuFactory_MainMenu_g_pMainMenuNameA_CreateMenu

// @f4 0x142acdd60  game/interface/menus/MainMenu.cpp:116
namespace ns_init_bAutoSkipMainMenuLogin {
// src: PC_PDB_2019 0x142acdd60: bAutoSkipMainMenuLogin. One definition, two functions: its dynamic initializer 0x142acdd60 and its atexit
// destructor 0x142bf4a10.
SettingT<INISettingCollection> bAutoSkipMainMenuLogin("bAutoSkipMainMenuLogin:Bethesda.net", true);
}   // namespace ns_init_bAutoSkipMainMenuLogin

// @f4 0x142acddc0  game/interface/menus/MainMenu.cpp:104
namespace ns_init_bPlayMainMenuMusic {
// src: PC_PDB_2019 0x142acddc0: bPlayMainMenuMusic. One definition, two functions: its dynamic initializer 0x142acddc0 and its atexit
// destructor 0x142bf4a50.
SettingT<INISettingCollection> bPlayMainMenuMusic("bPlayMainMenuMusic:General", true);
}   // namespace ns_init_bPlayMainMenuMusic

// @f4 0x142acde20  game/interface/menus/MainMenu.cpp:111
namespace ns_init_bShowCrewOnMainMenu {
// src: PC_PDB_2019 0x142acde20: bShowCrewOnMainMenu. One definition, two functions: its dynamic initializer 0x142acde20 and its atexit
// destructor 0x142bf4a90.
SettingT<INISettingCollection> bShowCrewOnMainMenu("bShowCrewOnMainMenu", true);
}   // namespace ns_init_bShowCrewOnMainMenu

// @f4 0x142acde80  game/interface/menus/MainMenu.cpp:110
// src: PC_PDB_2019 0x142acde80: bTEMPEnableMainMenuBink. One definition, two functions: its dynamic initializer 0x142acde80 and its atexit
// destructor 0x142bf4ad0.
SettingT<INISettingCollection> bTEMPEnableMainMenuBink("bEnableMainMenuBink:General", true);

// @f4 0x142acdfa0  game/interface/menus/MainMenu.cpp:115
namespace ns_init_sBNetDeveloperEmail {
// src: PC_PDB_2019 0x142acdfa0: sBNetDeveloperEmail. One definition, two functions: its dynamic initializer 0x142acdfa0 and its atexit
// destructor 0x142bf4b10.
SettingT<INISettingCollection> sBNetDeveloperEmail("sDeveloperEmail:Bethesda.net", "");
}   // namespace ns_init_sBNetDeveloperEmail

// @f4 0x142ace000  game/interface/menus/MainMenu.cpp:103
namespace ns_init_sCharGenQuest_G {
// src: PC_PDB_2019 0x142ace000: sCharGenQuest_G. One definition, two functions: its dynamic initializer 0x142ace000 and its atexit
// destructor 0x142bf4b50.
SettingT<INISettingCollection> sCharGenQuest_G("sCharGenQuest:General", "0001ED86");
}   // namespace ns_init_sCharGenQuest_G

// @f4 0x142ace060  game/interface/menus/MainMenu.cpp:112
namespace ns_init_sGamerIconTextureName {
// src: PC_PDB_2019 0x142ace060: sGamerIconTextureName. One definition, two functions: its dynamic initializer 0x142ace060 and its atexit
// destructor 0x142bf4b90.
SettingT<INISettingCollection> sGamerIconTextureName("sGamerIconTextureName:General", "BGSUserIcon");
}   // namespace ns_init_sGamerIconTextureName

// @f4 0x142ace0c0  game/interface/menus/MainMenu.cpp:105
// src: PC_PDB_2019 0x142ace0c0: sMainMenuMusic. One definition, two functions: its dynamic initializer 0x142ace0c0 and its atexit
// destructor 0x142bf4bd0.
SettingT<INISettingCollection> sMainMenuMusic("sMainMenuMusic:General", "\\Data\\Music\\Special\\MUS_MainTheme.xwm");

// @f4 0x142ace120  game/interface/menus/MainMenu.cpp:114
namespace ns_init_sMenuNewGameSoundFile {
// src: PC_PDB_2019 0x142ace120: sMenuNewGameSoundFile. One definition, two functions: its dynamic initializer 0x142ace120 and its atexit
// destructor 0x142bf4c10.
SettingT<INISettingCollection> sMenuNewGameSoundFile("sMenuNewGameSoundFile:General", "Sound\\FX\\UI\\UI_Start_NewGame_01.wav");
}   // namespace ns_init_sMenuNewGameSoundFile

// @f4 0x142ace180  game/interface/menus/MainMenu.cpp:113
namespace ns_init_sMenuStartSoundFile {
// src: PC_PDB_2019 0x142ace180: sMenuStartSoundFile. One definition, two functions: its dynamic initializer 0x142ace180 and its atexit
// destructor 0x142bf4c50.
SettingT<INISettingCollection> sMenuStartSoundFile("sMenuNewGameSoundFile:General", "Sound\\FX\\UI\\UI_Start_01.wav");
}   // namespace ns_init_sMenuStartSoundFile

// @f4 0x142ace230  game/interface/menus/MainMenu.cpp:109
namespace ns_init_uMainMenuDelayBeforeAllowSkip {
// src: PC_PDB_2019 0x142ace230: uMainMenuDelayBeforeAllowSkip. One definition, two functions: its dynamic initializer 0x142ace230 and its atexit
// destructor 0x142bf4e20.
SettingT<INISettingCollection> uMainMenuDelayBeforeAllowSkip("uMainMenuDelayBeforeAllowSkip:General", 5000u);
}   // namespace ns_init_uMainMenuDelayBeforeAllowSkip

// @f4 0x142ace290  game/interface/menus/MainMenu.cpp:107
// src: PC_PDB_2019 0x142ace290: uMainMenuMusicAttnmB. One definition, two functions: its dynamic initializer 0x142ace290 and its atexit
// destructor 0x142bf4e60.
SettingT<INISettingCollection> uMainMenuMusicAttnmB("uMainMenuMusicAttnmB:General", 300u);

// @f4 0x142ace2f0  game/interface/menus/MainMenu.cpp:106
namespace ns_init_uMainMenuMusicFadeTimeMS {
// src: PC_PDB_2019 0x142ace2f0: uMainMenuMusicFadeTimeMS. One definition, two functions: its dynamic initializer 0x142ace2f0 and its atexit
// destructor 0x142bf4ea0.
SettingT<INISettingCollection> uMainMenuMusicFadeTimeMS("uMainMenuMusicFadeTimeMS:General", 1500u);
}   // namespace ns_init_uMainMenuMusicFadeTimeMS

// @f4 0x142ace350  game/interface/menus/MainMenu.cpp:108
namespace ns_init_uModMenuMusicAttnmB {
// src: PC_PDB_2019 0x142ace350: uModMenuMusicAttnmB. One definition, two functions: its dynamic initializer 0x142ace350 and its atexit
// destructor 0x142bf4ee0.
SettingT<INISettingCollection> uModMenuMusicAttnmB("uMainMenuMusicAttnmB:General", 2000u);
}   // namespace ns_init_uModMenuMusicAttnmB

// @f4 0x142bf4a10
namespace ns_atexit_bAutoSkipMainMenuLogin {
// src: PC_PDB_2019 0x142acdd60: bAutoSkipMainMenuLogin. One definition, two functions: its dynamic initializer 0x142acdd60 and its atexit
// destructor 0x142bf4a10.
SettingT<INISettingCollection> bAutoSkipMainMenuLogin("bAutoSkipMainMenuLogin:Bethesda.net", true);
}   // namespace ns_atexit_bAutoSkipMainMenuLogin

// @f4 0x142bf4a50
// src: PC_PDB_2019 0x142acddc0: bPlayMainMenuMusic. One definition, two functions: its dynamic initializer 0x142acddc0 and its atexit
// destructor 0x142bf4a50.
SettingT<INISettingCollection> bPlayMainMenuMusic("bPlayMainMenuMusic:General", true);

// @f4 0x142bf4a90
namespace ns_atexit_bShowCrewOnMainMenu {
// src: PC_PDB_2019 0x142acde20: bShowCrewOnMainMenu. One definition, two functions: its dynamic initializer 0x142acde20 and its atexit
// destructor 0x142bf4a90.
SettingT<INISettingCollection> bShowCrewOnMainMenu("bShowCrewOnMainMenu", true);
}   // namespace ns_atexit_bShowCrewOnMainMenu

// @f4 0x142bf4ad0
namespace ns_atexit_bTEMPEnableMainMenuBink {
// src: PC_PDB_2019 0x142acde80: bTEMPEnableMainMenuBink. One definition, two functions: its dynamic initializer 0x142acde80 and its atexit
// destructor 0x142bf4ad0.
SettingT<INISettingCollection> bTEMPEnableMainMenuBink("bEnableMainMenuBink:General", true);
}   // namespace ns_atexit_bTEMPEnableMainMenuBink

// @f4 0x142bf4b10
namespace ns_atexit_sBNetDeveloperEmail {
// src: PC_PDB_2019 0x142acdfa0: sBNetDeveloperEmail. One definition, two functions: its dynamic initializer 0x142acdfa0 and its atexit
// destructor 0x142bf4b10.
SettingT<INISettingCollection> sBNetDeveloperEmail("sDeveloperEmail:Bethesda.net", "");
}   // namespace ns_atexit_sBNetDeveloperEmail

// @f4 0x142bf4b50
// src: PC_PDB_2019 0x142ace000: sCharGenQuest_G. One definition, two functions: its dynamic initializer 0x142ace000 and its atexit
// destructor 0x142bf4b50.
SettingT<INISettingCollection> sCharGenQuest_G("sCharGenQuest:General", "0001ED86");

// @f4 0x142bf4b90
namespace ns_atexit_sGamerIconTextureName {
// src: PC_PDB_2019 0x142ace060: sGamerIconTextureName. One definition, two functions: its dynamic initializer 0x142ace060 and its atexit
// destructor 0x142bf4b90.
SettingT<INISettingCollection> sGamerIconTextureName("sGamerIconTextureName:General", "BGSUserIcon");
}   // namespace ns_atexit_sGamerIconTextureName

// @f4 0x142bf4bd0
namespace ns_atexit_sMainMenuMusic {
// src: PC_PDB_2019 0x142ace0c0: sMainMenuMusic. One definition, two functions: its dynamic initializer 0x142ace0c0 and its atexit
// destructor 0x142bf4bd0.
SettingT<INISettingCollection> sMainMenuMusic("sMainMenuMusic:General", "\\Data\\Music\\Special\\MUS_MainTheme.xwm");
}   // namespace ns_atexit_sMainMenuMusic

// @f4 0x142bf4c10
namespace ns_atexit_sMenuNewGameSoundFile {
// src: PC_PDB_2019 0x142ace120: sMenuNewGameSoundFile. One definition, two functions: its dynamic initializer 0x142ace120 and its atexit
// destructor 0x142bf4c10.
SettingT<INISettingCollection> sMenuNewGameSoundFile("sMenuNewGameSoundFile:General", "Sound\\FX\\UI\\UI_Start_NewGame_01.wav");
}   // namespace ns_atexit_sMenuNewGameSoundFile

// @f4 0x142bf4c50
// src: PC_PDB_2019 0x142ace180: sMenuStartSoundFile. One definition, two functions: its dynamic initializer 0x142ace180 and its atexit
// destructor 0x142bf4c50.
SettingT<INISettingCollection> sMenuStartSoundFile("sMenuNewGameSoundFile:General", "Sound\\FX\\UI\\UI_Start_01.wav");

// @f4 0x142bf4e20
namespace ns_atexit_uMainMenuDelayBeforeAllowSkip {
// src: PC_PDB_2019 0x142ace230: uMainMenuDelayBeforeAllowSkip. One definition, two functions: its dynamic initializer 0x142ace230 and its atexit
// destructor 0x142bf4e20.
SettingT<INISettingCollection> uMainMenuDelayBeforeAllowSkip("uMainMenuDelayBeforeAllowSkip:General", 5000u);
}   // namespace ns_atexit_uMainMenuDelayBeforeAllowSkip

// @f4 0x142bf4e60
namespace ns_atexit_uMainMenuMusicAttnmB {
// src: PC_PDB_2019 0x142ace290: uMainMenuMusicAttnmB. One definition, two functions: its dynamic initializer 0x142ace290 and its atexit
// destructor 0x142bf4e60.
SettingT<INISettingCollection> uMainMenuMusicAttnmB("uMainMenuMusicAttnmB:General", 300u);
}   // namespace ns_atexit_uMainMenuMusicAttnmB

// @f4 0x142bf4ea0
namespace ns_atexit_uMainMenuMusicFadeTimeMS {
// src: PC_PDB_2019 0x142ace2f0: uMainMenuMusicFadeTimeMS. One definition, two functions: its dynamic initializer 0x142ace2f0 and its atexit
// destructor 0x142bf4ea0.
SettingT<INISettingCollection> uMainMenuMusicFadeTimeMS("uMainMenuMusicFadeTimeMS:General", 1500u);
}   // namespace ns_atexit_uMainMenuMusicFadeTimeMS

// @f4 0x142bf4ee0
// src: PC_PDB_2019 0x142ace350: uModMenuMusicAttnmB. One definition, two functions: its dynamic initializer 0x142ace350 and its atexit
// destructor 0x142bf4ee0.
SettingT<INISettingCollection> uModMenuMusicAttnmB("uMainMenuMusicAttnmB:General", 2000u);
