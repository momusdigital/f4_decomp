// Functions of game/interface/menus/StartMenuBase in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "MemoryManager.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <new>
#include "Setting.h"
#include <stdint.h>
#include <stddef.h>
#include <string.h>
#include "shared/AllocatorStub.h"
#include "shared/BSTArrayIterator.h"
#include "shared/ManagedObject.h"
#include "shared/NiPtrElem.h"
#include "shared/NiRefObj.h"
#include "shared/Part.h"
#include "shared/BSGFxShaderFXTarget.h"
#include "types/BSInputDeviceManager.h"
#include "enums/BackgroundColorTypes.h"
#include "enums/UI_SCREENSHOT_TYPE.h"
#include "enums/WARNING_TYPES.h"

// @f4 0x140bbb9d0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_StartMenuBase_lambda_3917b636_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* apList, void* apObject, unsigned int auiValue);

bool StartMenuBase_lambda_3917b636_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_NiNode(BSTSingletonSDMBase_pinstanceS_BSModelDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_StartMenuBase_lambda_3917b636_operator_call

// @f4 0x140bbba20  bsmain/BSQueuedResourceCollection.h:251
namespace ns_StartMenuBase_lambda_4b841932_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool StartMenuBase_lambda_4b841932_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_StartMenuBase_lambda_4b841932_operator_call

// @f4 0x140bbbf90  game/interface/menus/StartMenuBase.cpp:315
namespace ns_StartMenuBase_AdvanceMovie {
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
        return pObjectInterface->Invoke(mValue.pData, result, name, args, argCount, IsDisplayObject());
    }
    bool Invoke(const char* name, Value* result = 0) { return Invoke(name, result, 0, 0); }

    ObjectInterface* pObjectInterface;
    ValueType Type;
    union ValueUnion {
        void* pData;
    } mValue;
    unsigned __int64 DataAux;
};

// A Scaleform movie.  src: PC_PDB_2019 (class name)
class Movie;
}  // namespace GFx
}  // namespace Scaleform

// Fills the save and load lists of the menus.  src: PC_PDB_2019 (class name); layout src: reasoned
class UISaveLoadManager {
public:
    // src: PC_PDB_2019 (bound name)
    void UpdateSaveLoadListLoading(Scaleform::GFx::Movie& movie, Scaleform::GFx::Value& list, bool force);
    uint8_t pad00[0x59];
    bool listLoading;             // +59
};
// The save and load manager.  src: PC_PDB_2019 (UISaveLoadManager* pinstanceS)
extern UISaveLoadManager* BSTSingletonSDMBase_pinstanceS_UISaveLoadManager;
// Whether the game's audio is ready.  src: reasoned
extern bool Main_bGameDataLoaded;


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
    Scaleform::GFx::Value menuObj;          // +20
    Scaleform::GFx::Movie* uiMovie;         // +40 (a BSTSmartPointer in the game)
    uint8_t pad48[0x98];
};

// The base of the game's menus.  src: PC_PDB_2019 (class name)
class GameMenuBase : public IMenu {
};

// The base of the start and pause menus.  src: PC_PDB_2019 (class name and layout)
class StartMenuBase : public GameMenuBase {
public:
    virtual void AdvanceMovie(float afTimeDelta, unsigned __int64 auiTime);

protected:
    // src: PC_PDB_2019 (bound names)
    void UpdateRemapMode();
    void UpdateModManager();

public:
    uint8_t padE0[0x120];                         // +E0: the panels' shader targets, the difficulty shown
    Scaleform::GFx::Value SaveLoadPanelObj;      // +200
    bool GameDataReady;                          // +220
    bool bControlsChanged;                       // +221
};

// Advances the start or pause menu: tells the movie once that audio is available, keeps the save list loading,
// updates the control remapping, the movie and the mod manager.
// src: PC_PDB_2019 0x140bbbf90
void StartMenuBase::AdvanceMovie(float afTimeDelta, unsigned __int64 auiTime)
{
    if (!GameDataReady && Main_bGameDataLoaded) {
        GameDataReady = true;
        menuObj.Invoke("SetAudioAvailable");
    }
    if (BSTSingletonSDMBase_pinstanceS_UISaveLoadManager->listLoading) {
        BSTSingletonSDMBase_pinstanceS_UISaveLoadManager->UpdateSaveLoadListLoading(*uiMovie, SaveLoadPanelObj, true);
    }
    UpdateRemapMode();
    IMenu::AdvanceMovie(afTimeDelta, auiTime);
    UpdateModManager();
}
}   // namespace ns_StartMenuBase_AdvanceMovie

// @f4 0x140bbc050  game/interface/menus/StartMenuBase.cpp:253
// Registers the start menu's script callbacks by name, each with its own index, then hands the menu on to one more
// setup step.

class StartMenuBase;

void SWFToCodeFunctionHandler_MapCodeMethodToASFunction(StartMenuBase* menu, const char* name, uint32_t index);
void StartMenuBase_ModManager_MapCodeObjectFunctions(StartMenuBase* menu);

// src: RTTI (class name; this is its virtual function slot 2)
class StartMenuBase
{
public:
    void MapCodeObjectFunctions();
};

void StartMenuBase::MapCodeObjectFunctions()
{
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction(this, "onContinuePress", 0);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction(this, "onNewPress", 1);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction(this, "ContinueGame", 2);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction(this, "StartNewGame", 3);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction(this, "RegisterSaveLoadPanel", 4);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction(this, "PopulateSaveList", 6);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction(this, "PopulateLoadList", 8);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction(this, "InitialPopulateLoadList", 5);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction(this, "FinishSaveGame", 9);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction(this, "ShowContinueSecondPanel", 10);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction(this, "FinishLoadGame", 11);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction(this, "PrepSaveGameScreenshot", 12);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction(this, "onDisabledLoadPress", 14);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction(this, "requestLoadGame", 13);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction(this, "onQuitPress", 15);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction(this, "PlayOKSound", 16);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction(this, "PlayCancelSound", 17);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction(this, "PlayFocusSound", 18);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction(this, "DeleteSave", 19);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction(this, "SetBackgroundVisible", 20);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction(this, "RequestGameplayOptions", 21);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction(this, "RequestDisplayOptions", 22);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction(this, "RequestAudioOptions", 23);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction(this, "RequestInputMappings", 24);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction(this, "ResetControlsToDefaults", 25);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction(this, "StartRemapMode", 26);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction(this, "SaveSettings", 27);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction(this, "onSettingsValueChange", 28);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction(this, "onHUDColorUpdate", 29);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction(this, "onPipboyColorUpdate", 30);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction(this, "GetShowBethesdaNetOption", 31);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction(this, "GetShowCreationClubOption", 32);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction(this, "SetToMenu", 33);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction(this, "PopulateCharacterList", 7);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction(this, "SetCurrentCharacter", 34);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction(this, "IsMainMenuReady", 35);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction(this, "GetHasSavedGames", 36);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction(this, "GetCurrentCharacter", 37);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction(this, "HasMoreThanOneCharacter", 38);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction(this, "onFinishInit", 39);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction(this, "endModMusic", 40);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction(this, "AreModsLoaded", 41);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction(this, "UseMinimalModMenu", 42);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction(this, "EnterCreationClub", 43);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction(this, "onLoginScreenOpen", 44);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction(this, "onLoginScreenClose", 45);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction(this, "startEditText", 48);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction(this, "endEditText", 49);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction(this, "attemptLogin", 46);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction(this, "PopulateEULA", 47);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction(this, "createQuickAccount", 50);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction(this, "AcceptLegalDoc", 51);
    StartMenuBase_ModManager_MapCodeObjectFunctions(this);
}

// @f4 0x140bbcd00  game/interface/menus/StartMenuBase.cpp:334
void StartMenuBase_UpdateModManager_RenderLock();

void StartMenuBase_PreDisplay(void)
{
    StartMenuBase_UpdateModManager_RenderLock();
    return;
}

// @f4 0x140bbcd10  game/interface/menus/StartMenuBase.cpp:741
class PauseMenu;

bool StartMenuBase_GetIsMenuReady(const PauseMenu*)
{
    return true;
}

// @f4 0x140bbcd20  game/interface/menus/StartMenuBase.cpp:749
struct Manager
{
    bool BGSSaveLoadManager_HasSaveGames() throw();
};

extern Manager* pSaveLoadManager;

bool StartMenuBase_GetHasSavedGames()
{
    if (pSaveLoadManager && pSaveLoadManager->BGSSaveLoadManager_HasSaveGames())
        return true;
    return false;
}

// @f4 0x140bbcd50  game/interface/menus/StartMenuBase.cpp:548
namespace ns_StartMenuBase_OnSaveLoadPress {
void UISaveLoadManager_SetSaveLoadListParams(char*);
void UISaveLoadManager_PerformSaveValidityChecks(char*, char*, uint32_t);
extern char StartMenuBase_PopulateSaveLoadList_address[];
extern char StartMenuBase_PopulateSaveLoadListForContinueCharacter_address[];
extern char* BSTSingletonSDMBase_pinstanceS_UISaveLoadManager;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void StartMenuBase_OnSaveLoadPress(char* self, char* arSaveList, char* auiBatchSize, bool aSetContinueCharacter)
{
    char* value1 = BSTSingletonSDMBase_pinstanceS_UISaveLoadManager;
    UISaveLoadManager_SetSaveLoadListParams(value1);
    char* value3 = BSTSingletonSDMBase_pinstanceS_UISaveLoadManager;
    char* value4 = aSetContinueCharacter != 0 ? StartMenuBase_PopulateSaveLoadListForContinueCharacter_address : StartMenuBase_PopulateSaveLoadList_address;
    UISaveLoadManager_PerformSaveValidityChecks(value3, value4, 0);
}
}   // namespace ns_StartMenuBase_OnSaveLoadPress

// @f4 0x140bbcda0  game/interface/menus/StartMenuBase.cpp:556
namespace ns_StartMenuBase_PopulateSaveLoadList {
// generated by the f4d team's rule-based decompiler (v53), checked and named by kylechoidev

struct Object;

struct Object
{
    uint8_t pad0[0x40];
    void* m40; // +0x40
    uint8_t pad48[0x1b8];
    unsigned char m200; // +0x200
};

extern Object* StartMenuBase_pMenu_S;
extern void* BSTSingletonSDMBase_pinstanceS_UISaveLoadManager;
void UISaveLoadManager_StartSaveLoadListLoading(void*, void*, void*, int);

void StartMenuBase_PopulateSaveLoadList()
{
    UISaveLoadManager_StartSaveLoadListLoading(BSTSingletonSDMBase_pinstanceS_UISaveLoadManager, StartMenuBase_pMenu_S->m40, &StartMenuBase_pMenu_S->m200, 0);
}
}   // namespace ns_StartMenuBase_PopulateSaveLoadList

// @f4 0x140bbcdd0  game/interface/menus/StartMenuBase.cpp:563
namespace ns_StartMenuBase_PopulateSaveLoadListForContinueCharacter {
// generated by the f4d team's rule-based decompiler (v53), checked and named by kylechoidev

struct Object;

struct Object
{
    uint8_t pad0[0x40];
    void* m40; // +0x40
    uint8_t pad48[0x1b8];
    unsigned char m200; // +0x200
};

extern Object* StartMenuBase_pMenu_S;
extern void* BSTSingletonSDMBase_pinstanceS_UISaveLoadManager;
void UISaveLoadManager_StartSaveLoadListLoading(void*, void*, void*, unsigned char);

void StartMenuBase_PopulateSaveLoadListForContinueCharacter()
{
    UISaveLoadManager_StartSaveLoadListLoading(BSTSingletonSDMBase_pinstanceS_UISaveLoadManager, StartMenuBase_pMenu_S->m40, &StartMenuBase_pMenu_S->m200, 1);
}
}   // namespace ns_StartMenuBase_PopulateSaveLoadListForContinueCharacter

// @f4 0x140bbce00  game/interface/menus/StartMenuBase.cpp:644
namespace ns_StartMenuBase_PrepSaveGameScreenshot {
uint8_t UISaveLoadManager_PrepSaveGameScreenshot(char*, char*, char*, uint32_t);
void Scaleform_GFx_Value_ObjectInterface_Invoke(char*, char*, uint32_t, const char*, char*, char*, uint8_t);
extern char* BSTSingletonSDMBase_pinstanceS_UISaveLoadManager;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void StartMenuBase_PrepSaveGameScreenshot(char* self, char* aiSaveIndex, char* arSaveEntry)
{
    char* value1 = BSTSingletonSDMBase_pinstanceS_UISaveLoadManager;
    uint8_t result2 = UISaveLoadManager_PrepSaveGameScreenshot(value1, aiSaveIndex, arSaveEntry, UIST_SCENE);
    if (result2 != 0) {
        uint32_t value3 = *reinterpret_cast<uint32_t*>((self + 0x208));
        char* value4 = *reinterpret_cast<char**>((self + 0x210));
        char* value5 = *reinterpret_cast<char**>((self + 0x200));
        uint32_t value6 = value3 & 0x8f;
        bool value7 = value6 == 0xA;
        Scaleform_GFx_Value_ObjectInterface_Invoke(value5, value4, 0, "ShowScreenshot", 0, 0, value7);
    }
}
}   // namespace ns_StartMenuBase_PrepSaveGameScreenshot

// @f4 0x140bbce70  game/interface/menus/StartMenuBase.cpp:569
namespace ns_StartMenuBase_CheckForValidSavedGame {
class StartMenuBase;
// A Scaleform value (type in the low bits of the flags).  src: modding community (GFx::Value)
struct Value {
    bool IsObject() const { return (type & 0x8f) == 0xa; }

    void* objectInterface;
    uint32_t type;
    uint32_t unk0c;
    void* data;
};

struct SaveLoadManager;
struct MessageQueue;
extern SaveLoadManager* BSTSingletonSDMBase_pinstanceS_UISaveLoadManager;
extern MessageQueue* BSTSingletonSDMBase_pinstanceS_MessageMenuManager;
extern void* sSaveGameCorruptMenuMessage_uValue_str;
extern char str_empty[];

bool UISaveLoadManager_IsSaveValid(SaveLoadManager* manager, uint32_t saveId);
void MessageMenuManager_CreateOKMessage(MessageQueue* queue, const char* menu, void* data, void* extra, uint32_t message, bool flag);
void Scaleform_GFx_Value_ObjectInterface_Invoke(void* objectInterface, void* data, void* result, const char* method, void* arguments, void* argumentCount, bool isObject);

// Asks the menu to confirm loading the save, or shows the default message when it cannot be loaded.
void StartMenuBase_CheckForValidSavedGame(StartMenuBase* unused, Value* arSavePanel, int aiSaveIndex) {
    if (!UISaveLoadManager_IsSaveValid(BSTSingletonSDMBase_pinstanceS_UISaveLoadManager, aiSaveIndex)) {
        MessageMenuManager_CreateOKMessage(BSTSingletonSDMBase_pinstanceS_MessageMenuManager, str_empty, sSaveGameCorruptMenuMessage_uValue_str, 0, WARN_SAVELOAD, false);
        return;
    }
    Scaleform_GFx_Value_ObjectInterface_Invoke(arSavePanel->objectInterface, arSavePanel->data, 0, "onOKToLoadConfirm", 0, 0, arSavePanel->IsObject());
}
}   // namespace ns_StartMenuBase_CheckForValidSavedGame

// @f4 0x140bbcf10  game/interface/menus/StartMenuBase.cpp:768
namespace ns_StartMenuBase_ShouldHandleEvent {
class StartMenuBase;
struct InputEvent;
struct Object2;

struct InputEvent
{
    virtual void vf0();
    virtual void HasIDCode();
    virtual Object2* QUserEvent();
};

struct Object2
{
    void* m0; // +0x0
};

extern int UserEvents_QRightStick_local_static_guard;
extern void* UserEvents_QRightStick_RightStickStr;
void* BSFixedString_ctor_char(void*, const char*);
unsigned char IMenu_ShouldHandleEvent(void*, void*);
void* atexit_atonexit(void (*)());
void atexit_UserEvents_QRightStick_RightStickStr();

bool StartMenuBase_ShouldHandleEvent(void* apArg1, InputEvent* apEvent)
{
    unsigned char result = IMenu_ShouldHandleEvent(apArg1, apEvent);
    if (result == 0)
    {
        if ((UserEvents_QRightStick_local_static_guard & 1) == 0)
        {
            UserEvents_QRightStick_local_static_guard = UserEvents_QRightStick_local_static_guard | 1;
            BSFixedString_ctor_char(&UserEvents_QRightStick_RightStickStr, "RightStick");
            atexit_atonexit(atexit_UserEvents_QRightStick_RightStickStr);
        }
        Object2* result4 = apEvent->QUserEvent();
        if (result4->m0 != UserEvents_QRightStick_RightStickStr)
        {
            return false;
        }
    }
    return true;
}
}   // namespace ns_StartMenuBase_ShouldHandleEvent

// @f4 0x140bbcf80  game/interface/menus/StartMenuBase.cpp:775
extern "C" void StartMenuBase_OnRightStickInput(void* self, float xmm1, float xmm2);

struct CreationClubMenu_HandleEvent_Struct {
    uint8_t unk00[0x24];
    uint32_t unk24;
    uint8_t unk28[0x08];
    uint32_t unk30;
    uint8_t unk34[0x04];
    float unk38;
    float unk3c;
};

extern "C" void StartMenuBase_HandleEvent(void* self, CreationClubMenu_HandleEvent_Struct* obj)
{
    if (obj->unk30 == 0xC) {
        float f1 = obj->unk38;
        float f2 = obj->unk3c;
        StartMenuBase_OnRightStickInput(reinterpret_cast<uint8_t*>(self) - 0x10, f1, f2);
    }
    obj->unk24 = 2;
}

// @f4 0x140bbd0e0  game/interface/menus/StartMenuBase.cpp:689
extern void* appMain;
void Main_RequestQuitGame(void*);

void StartMenuBase_QuitToDesktop()
{
    Main_RequestQuitGame(appMain);
}

// @f4 0x140bbd100  game/interface/menus/StartMenuBase.cpp:651
namespace ns_StartMenuBase_SaveSettings {
extern "C" __declspec(dllimport) int strcpy_s(char* dst, size_t size, const char* src);

extern BSInputDeviceManager* BSTSingletonSDMBase_pinstanceS_BSInputDeviceManager;   // BSInputDeviceManager::pInstance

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
        bool Invoke(void* apData, Value* apResult, const char* apName, const Value* apArgs, uint64_t aArgCount, bool abIsDisplayObject);
    };

    enum { VTC_TypeMask = 0x8F, VT_DisplayObject = 0x0A };

    bool IsDisplayObject() const { return (Type & VTC_TypeMask) == VT_DisplayObject; }

    bool Invoke(const char* apName)
    {
        return pObjectInterface->Invoke(mValue, 0, apName, 0, 0, IsDisplayObject());
    }

    ObjectInterface* pObjectInterface;
    uint32_t Type;
    void* mValue;
};
}
}

class GameMenuBase
{
public:
    virtual void v0(); virtual void Call(); virtual void MapCodeObjectFunctions(); virtual void ProcessMessage(); virtual void AdvanceMovie();
    virtual void PreDisplay(); virtual void PostDisplay(); virtual void PassesRenderConditionText(); virtual void SetIsTopButtonBar(); virtual void OnMenuStackChanged();
    virtual void OnMenuDisplayStateChanged(); virtual void OnAddedToMenuStack(); virtual void OnRemovedFromMenuStack(); virtual void CanAdvanceMovie(); virtual void CanHandleWhenDisabled();
    virtual void OnButtonEventRelease(); virtual void CacheShaderFXQuadsForRenderer_Impl(); virtual void TransferCachedShaderFXQuadsForRenderer(); virtual void SetViewportRect(); virtual void AppendShaderFXInfos();
    virtual void DoLoadGame(); virtual void InitMainList(); virtual void GetIsMenuReady();
    virtual void SaveMenuSettings();

    char pad08[0x18];
    Scaleform::GFx::Value menuObj;   // 0x20
};

class StartMenuBase : public GameMenuBase
{
public:
    void SaveSettings();

protected:
    void SaveControls();

    char pad38[0x221 - 0x38];
public:
    bool bControlsChanged;
};

// Accessors for the protected parts of the INI preference collection.
struct INIPrefAccess : SettingT<INIPrefSettingCollection>
{
    static INIPrefSettingCollection* Get()
    {
        InitCollection();
        return pCollection;
    }
};

struct INIPrefWriter : INIPrefSettingCollection
{
    void WriteAll() { WriteSettings(); }
};

// SettingCollection::WriteSettingsToFile (0x140551a40), inlined here by the whole-program optimizer.
static void WriteSettingsToFile(INIPrefSettingCollection* apCollection, const char* apFile)
{
    if (apFile)
    {
        if (apFile != apCollection->pSettingFile)
            strcpy_s(apCollection->pSettingFile, 0x104, apFile);
    }
    else
        apCollection->pSettingFile[0] = 0;
    if (apCollection->Open(true))
    {
        static_cast<INIPrefWriter*>(apCollection)->WriteAll();
        apCollection->Close();
    }
}

extern const char str_onSettingsSaved[];   // "onSettingsSaved"

// src: PC_PDB_2019 0x140bbd100
void StartMenuBase::SaveSettings()
{
    BSTSingletonSDMBase_pinstanceS_BSInputDeviceManager->ProcessGamepadEnabledChange();
    SaveMenuSettings();
    WriteSettingsToFile(INIPrefAccess::Get(), INIPrefAccess::Get()->pSettingFile);
    if (bControlsChanged)
        SaveControls();
    menuObj.Invoke(str_onSettingsSaved);
}
}   // namespace ns_StartMenuBase_SaveSettings

// @f4 0x140bbd1e0  game/interface/menus/StartMenuBase.cpp:757
namespace ns_StartMenuBase_GetMenuDifficultyLevel {
enum DifficultyLevel : int;

class PlayerCharacter {
public:
    DifficultyLevel GetDifficultyLevel() const;
};

extern PlayerCharacter* pPlayer_2;

class StartMenuBase {
protected:
    DifficultyLevel GetMenuDifficultyLevel();

private:
    struct CachedDifficulty {
        DifficultyLevel value;
        bool valid;

        void Set(DifficultyLevel level)
        {
            if (valid) {
                value = level;
            } else {
                value = level;
                valid = true;
            }
        }
    };

    char unknown00[0x1f8];
    CachedDifficulty menuDifficulty;
};

// src: PC_PDB_2019 0x140bbd1e0
DifficultyLevel StartMenuBase::GetMenuDifficultyLevel()
{
    if (!menuDifficulty.valid)
        menuDifficulty.Set(pPlayer_2->GetDifficultyLevel());
    return menuDifficulty.value;
}
}   // namespace ns_StartMenuBase_GetMenuDifficultyLevel

// @f4 0x140bbd240  game/interface/menus/StartMenuBase.cpp:594
namespace ns_StartMenuBase_SetMenuColor {
struct MenuColorTarget;
extern const float NiColor_WHITE[3];
extern uint32_t StartMenuBase_DLC_DataVersion;  // Menu movie data version.

void BSGFxShaderFXTarget_CreateAndSetFiltersToHUD(MenuColorTarget* target, unsigned color, float amount);
void BSGFxShaderFXTarget_CreateAndSetFiltersToColor_NiColor(MenuColorTarget* target, const float* rgb, float amount);
void BSGFxShaderFXTarget_EnableShadedBackground_BackgroundColorTypes(MenuColorTarget* target, unsigned mode, float amount);

struct PauseMenu {
    uint8_t unknown00[0x90];
    MenuColorTarget* primaryTarget;
    uint8_t unknown98[0x48];
    MenuColorTarget* mainPanel;
    MenuColorTarget* versionText;
    MenuColorTarget* mainPanelBackground;
    MenuColorTarget* loadPanelBackground;
    MenuColorTarget* loadPanelBrackets;
    MenuColorTarget* saveList;
    MenuColorTarget* playerInfo;
    MenuColorTarget* confirmText;
    MenuColorTarget* levelText;
    MenuColorTarget* saveTime;
    MenuColorTarget* locationText;
    MenuColorTarget* levelMeter;
    MenuColorTarget* modsLoaded;
    MenuColorTarget* settingsPanel;
    MenuColorTarget* optionsList;
    MenuColorTarget* dlcPanel;
    MenuColorTarget* spinner;
    MenuColorTarget* colorReference;
    MenuColorTarget* splashScreenText;
    MenuColorTarget* controlsPanel;
    MenuColorTarget* pHelpPanelBackground__Myptr;
    MenuColorTarget* helpBackground;
    MenuColorTarget* gamerTag;
    MenuColorTarget* gamerTagText;
    MenuColorTarget* gamerIcon;
    MenuColorTarget* bethesdaLogo;
    MenuColorTarget* characterSelectList;
    MenuColorTarget* remapPrompt;
    MenuColorTarget* guideText;
    MenuColorTarget* blackLoading;
    MenuColorTarget* modManager;
    MenuColorTarget* dlcImageSizer;
    MenuColorTarget* dlcPanelBrackets;
    MenuColorTarget* loginHolder;
    MenuColorTarget* messageOfTheDay;

    void UpdateTargetColors();
};

// src: PauseMenu RTTI and the movie clip names bound during menu initialization.
void PauseMenu::UpdateTargetColors() {
    BSGFxShaderFXTarget_CreateAndSetFiltersToHUD(mainPanel, 3, 1.0f);
    BSGFxShaderFXTarget_CreateAndSetFiltersToHUD(versionText, 3, 1.0f);
    BSGFxShaderFXTarget_CreateAndSetFiltersToHUD(loadPanelBrackets, 3, 1.0f);
    BSGFxShaderFXTarget_CreateAndSetFiltersToHUD(saveList, 3, 1.0f);
    BSGFxShaderFXTarget_CreateAndSetFiltersToHUD(playerInfo, 3, 1.0f);
    BSGFxShaderFXTarget_CreateAndSetFiltersToHUD(confirmText, 3, 1.0f);
    BSGFxShaderFXTarget_CreateAndSetFiltersToHUD(levelText, 3, 1.0f);
    BSGFxShaderFXTarget_CreateAndSetFiltersToHUD(saveTime, 3, 1.0f);
    BSGFxShaderFXTarget_CreateAndSetFiltersToHUD(locationText, 3, 1.0f);
    BSGFxShaderFXTarget_CreateAndSetFiltersToHUD(levelMeter, 3, 1.0f);
    BSGFxShaderFXTarget_CreateAndSetFiltersToHUD(settingsPanel, 3, 1.0f);
    BSGFxShaderFXTarget_CreateAndSetFiltersToHUD(optionsList, 3, 1.0f);
    BSGFxShaderFXTarget_CreateAndSetFiltersToHUD(spinner, 3, 1.0f);
    BSGFxShaderFXTarget_CreateAndSetFiltersToHUD(colorReference, 3, 1.0f);
    BSGFxShaderFXTarget_CreateAndSetFiltersToHUD(splashScreenText, 3, 1.0f);
    BSGFxShaderFXTarget_CreateAndSetFiltersToHUD(controlsPanel, 3, 1.0f);
    BSGFxShaderFXTarget_CreateAndSetFiltersToHUD(primaryTarget, 3, 1.0f);
    BSGFxShaderFXTarget_CreateAndSetFiltersToHUD(gamerTag, 3, 1.0f);
    BSGFxShaderFXTarget_CreateAndSetFiltersToColor_NiColor(gamerIcon, NiColor_WHITE, 1.0f);
    BSGFxShaderFXTarget_CreateAndSetFiltersToHUD(bethesdaLogo, 3, 1.0f);
    BSGFxShaderFXTarget_CreateAndSetFiltersToHUD(characterSelectList, 3, 1.0f);
    BSGFxShaderFXTarget_CreateAndSetFiltersToHUD(remapPrompt, 3, 1.0f);
    BSGFxShaderFXTarget_CreateAndSetFiltersToHUD(guideText, 3, 1.0f);
    BSGFxShaderFXTarget_CreateAndSetFiltersToColor_NiColor(blackLoading, NiColor_WHITE, 1.0f);
    BSGFxShaderFXTarget_CreateAndSetFiltersToColor_NiColor(loginHolder, NiColor_WHITE, 1.0f);
    BSGFxShaderFXTarget_CreateAndSetFiltersToHUD(messageOfTheDay, 3, 1.0f);

    if (StartMenuBase_DLC_DataVersion >= 4) {
        BSGFxShaderFXTarget_CreateAndSetFiltersToColor_NiColor(dlcImageSizer, NiColor_WHITE, 1.0f);
        BSGFxShaderFXTarget_CreateAndSetFiltersToHUD(dlcPanelBrackets, 3, 1.0f);
    }
    BSGFxShaderFXTarget_EnableShadedBackground_BackgroundColorTypes(loadPanelBackground, PLAYER_SET_COLOR, 1.0f);
    if (StartMenuBase_DLC_DataVersion >= 2)
        BSGFxShaderFXTarget_CreateAndSetFiltersToHUD(dlcPanel, 3, 1.0f);
    if (StartMenuBase_DLC_DataVersion >= 3)
        BSGFxShaderFXTarget_CreateAndSetFiltersToColor_NiColor(modManager, NiColor_WHITE, 1.0f);
    if (StartMenuBase_DLC_DataVersion >= 7)
        BSGFxShaderFXTarget_CreateAndSetFiltersToHUD(modsLoaded, 3, 1.0f);
}
}   // namespace ns_StartMenuBase_SetMenuColor

// @f4 0x140bbe220  game/interface/menus/StartMenuBase.cpp:94
// StartMenuBase_SetUpPanelBackground: registers a movie clip: appends it to the clip list, sets its property 2 to
// the default value and resets its state.

struct MovieClip
{
    void BSGFxShaderFXTarget_EnableShadedBackground_BackgroundColorTypes(unsigned int a_property, float a_value);
    void BSGFxShaderFXTarget_SetBackgroundEnabled(bool a_flag);
};

extern float real_3f800000;

struct ClipList
{
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct ClipRegistry
{
    void StartMenuBase_SetUpPanelBackground(MovieClip* a_clip);

    unsigned char pad00[0x70];
    ClipList clips;
};

void ClipRegistry::StartMenuBase_SetUpPanelBackground(MovieClip* a_clip)
{
    {
        ClipList* list = &clips;
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&list->allocator);
        uint32_t index = list->base.AddUninitialized(functor, list->allocator.capacity, sizeof(MovieClip*));
        new (static_cast<MovieClip**>(list->allocator.data) + index) MovieClip*(a_clip);
    }
    a_clip->BSGFxShaderFXTarget_EnableShadedBackground_BackgroundColorTypes(PLAYER_SET_COLOR, real_3f800000);
    a_clip->BSGFxShaderFXTarget_SetBackgroundEnabled(false);
}

// @f4 0x140bbe2b0  bsmain/BSQueuedResourceCollection.h:216
extern unsigned __int64 BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

extern "C" void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(unsigned __int64 aStreamer, void* aEntry, unsigned int aEntryIndex);

// src: PDB 1.10.155 <lambda_c80e109bcd6777220292b07780a22f28>::operator()
// Reschedules the streamer entry currently held for a handle, then returns false.
bool StartMenuBase_lambda_c80e109b_operator_call(const unsigned int* aHandle, void** aEntrySlot)
{
    void* entry = *aEntrySlot;
    if (entry != nullptr)
    {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB + 0x200, entry, (unsigned int)*aHandle);
    }
    return false;
}

// @f4 0x140bbe330  bsmain/BSQueuedResourceCollection.h:216
namespace ns_StartMenuBase_lambda_043eda48_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* apList, void* apObject, unsigned int auiValue);

bool StartMenuBase_lambda_043eda48_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_BSAnimationDBData(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_StartMenuBase_lambda_043eda48_operator_call

// @f4 0x140bbe3c0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_StartMenuBase_lambda_1732baeb_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool StartMenuBase_lambda_1732baeb_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_StartMenuBase_lambda_1732baeb_operator_call

// @f4 0x140bbe3e0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_StartMenuBase_lambda_1732baeb_helper_func_cdecl {
struct EventSource;
struct EventSink;

extern EventSource* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(EventSource* source, EventSink* sink);

// Hands the sink to the global source; always succeeds.
bool StartMenuBase_lambda_1732baeb_helper_func_cdecl(EventSink* aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_StartMenuBase_lambda_1732baeb_helper_func_cdecl

// @f4 0x140bbe430  bsmain/BSQueuedResourceCollection.h:251
namespace ns_StartMenuBase_lambda_29413891_operator_call {
// A reference-counted engine object: the heap block, the count and the state
// bits packed above them.  The state word is shared with other threads, so it
// is read through a volatile view.  src: reasoned name
struct RefObject {
    void* data;              // 0x00
    int32_t count;           // 0x08
    volatile uint32_t flags; // 0x0c
};

extern unsigned char* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
extern "C" void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* manager, RefObject* object);

// Releases one reference when the object is idle, then reports success.  src: reasoned name
bool RefObject_Release(bool* unused, RefObject** aHandle)
{
    RefObject* object = *aHandle;
    unsigned char* manager = BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
    uint32_t state = object->flags & 0x70000000;
    if ((state + 0xf0000000) & 0xefffffff)
        return true;
    BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager + 0x100, object);
    (void)object->flags;
    return true;
}
}   // namespace ns_StartMenuBase_lambda_29413891_operator_call

// @f4 0x140bbe480  bsmain/BSQueuedResourceCollection.h:251
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool StartMenuBase_lambda_29413891_helper_func_cdecl(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}

// @f4 0x140bbe4e0  bscore/BSTGlobalEvent.h:86
namespace ns_BSTGlobalEvent_Notify_ColorUpdateEvent {
struct Pool;
struct Item;

// An object whose working part sits at +0x10.  src: reasoned name
struct Owner {
    char unknown000[0x10];
    Part part;
};

extern Owner* BSTSingletonSDMBase_pinstanceS_ColorUpdateEvent;
extern Owner* BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer;
extern Pool BSTSingletonSDMOpStaticBuffer_cBuffer_ColorUpdateEvent;
Owner* BSTGlobalEvent_EventSource_ColorUpdateEvent_ctor(Pool* pool, Part* part);
void BSTEventSource_ColorUpdateEvent_Notify(Part* part, Item* item);

// Creates the global on first use, then hands it the item.
void BSTGlobalEvent_Notify_ColorUpdateEvent(Item* arEvent)
{
    if (!BSTSingletonSDMBase_pinstanceS_ColorUpdateEvent)
        BSTSingletonSDMBase_pinstanceS_ColorUpdateEvent = BSTGlobalEvent_EventSource_ColorUpdateEvent_ctor(&BSTSingletonSDMOpStaticBuffer_cBuffer_ColorUpdateEvent, &BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer->part);
    BSTEventSource_ColorUpdateEvent_Notify(&BSTSingletonSDMBase_pinstanceS_ColorUpdateEvent->part, arEvent);
}
}   // namespace ns_BSTGlobalEvent_Notify_ColorUpdateEvent

// @f4 0x140bbe530  bsmenu/components/BSGFxObject.h:91
namespace ns_BSGFxObject_make_unique_ptr_Value_17 {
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
BSGFxShaderFXTarget* BSGFxShaderFXTarget_ctor_Value_char(void* memory, void* first, void* second);

// Replaces the owned object of a holder with a newly created one.
void BSGFxObject_make_unique_ptr_Value_17(Holder* arPointer, void* arParam1, void* arParam2)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0xb0, 0, false);
    arPointer->Replace(Holder(memory ? BSGFxShaderFXTarget_ctor_Value_char(memory, arParam1, arParam2) : 0));
}
}   // namespace ns_BSGFxObject_make_unique_ptr_Value_17

// @f4 0x140bbe5f0  bsmenu/components/BSGFxObject.h:91
namespace ns_BSGFxObject_make_unique_ptr_Value_18 {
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
BSGFxShaderFXTarget* BSGFxShaderFXTarget_ctor_Value_char(void* memory, void* first, void* second);

// Replaces the owned object of a holder with a newly created one.
void BSGFxObject_make_unique_ptr_Value_18(Holder* arPointer, void* arParam1, void* arParam2)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0xb0, 0, false);
    arPointer->Replace(Holder(memory ? BSGFxShaderFXTarget_ctor_Value_char(memory, arParam1, arParam2) : 0));
}
}   // namespace ns_BSGFxObject_make_unique_ptr_Value_18

// @f4 0x140bbe6b0  bsmenu/components/BSGFxObject.h:91
namespace ns_BSGFxObject_make_unique_ptr_Value_19 {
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
BSGFxShaderFXTarget* BSGFxShaderFXTarget_ctor_Value_char(void* memory, void* first, void* second);

// Replaces the owned object of a holder with a newly created one.
void BSGFxObject_make_unique_ptr_Value_19(Holder* arPointer, void* arParam1, void* arParam2)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0xb0, 0, false);
    arPointer->Replace(Holder(memory ? BSGFxShaderFXTarget_ctor_Value_char(memory, arParam1, arParam2) : 0));
}
}   // namespace ns_BSGFxObject_make_unique_ptr_Value_19

// @f4 0x140bbe770  bsmenu/components/BSGFxObject.h:91
namespace ns_BSGFxObject_make_unique_ptr_Value_20 {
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
BSGFxShaderFXTarget* BSGFxShaderFXTarget_ctor_Value_char(void* memory, void* first, void* second);

// Replaces the owned object of a holder with a newly created one.
void BSGFxObject_make_unique_ptr_Value_20(Holder* arPointer, void* arParam1, void* arParam2)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0xb0, 0, false);
    arPointer->Replace(Holder(memory ? BSGFxShaderFXTarget_ctor_Value_char(memory, arParam1, arParam2) : 0));
}
}   // namespace ns_BSGFxObject_make_unique_ptr_Value_20

// @f4 0x140bbe830  bsmenu/components/BSGFxObject.h:91
namespace ns_BSGFxObject_make_unique_ptr_Value_23 {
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
BSGFxShaderFXTarget* BSGFxShaderFXTarget_ctor_Value_char(void* memory, void* first, void* second);

// Replaces the owned object of a holder with a newly created one.
void BSGFxObject_make_unique_ptr_Value_23(Holder* arPointer, void* arParam1, void* arParam2)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0xb0, 0, false);
    arPointer->Replace(Holder(memory ? BSGFxShaderFXTarget_ctor_Value_char(memory, arParam1, arParam2) : 0));
}
}   // namespace ns_BSGFxObject_make_unique_ptr_Value_23

// @f4 0x140bbe8f0  bsmenu/components/BSGFxObject.h:91
namespace ns_BSGFxObject_make_unique_ptr_Value_27 {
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
BSGFxShaderFXTarget* BSGFxShaderFXTarget_ctor_Value_char(void* memory, void* first, void* second);

// Replaces the owned object of a holder with a newly created one.
void BSGFxObject_make_unique_ptr_Value_27(Holder* arPointer, void* arParam1, void* arParam2)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0xb0, 0, false);
    arPointer->Replace(Holder(memory ? BSGFxShaderFXTarget_ctor_Value_char(memory, arParam1, arParam2) : 0));
}
}   // namespace ns_BSGFxObject_make_unique_ptr_Value_27

// @f4 0x140bbe9b0  bsmenu/components/BSGFxObject.h:91
namespace ns_BSGFxObject_make_unique_ptr_Value_28 {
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
BSGFxShaderFXTarget* BSGFxShaderFXTarget_ctor_Value_char(void* memory, void* first, void* second);

// Replaces the owned object of a holder with a newly created one.
void BSGFxObject_make_unique_ptr_Value_28(Holder* arPointer, void* arParam1, void* arParam2)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0xb0, 0, false);
    arPointer->Replace(Holder(memory ? BSGFxShaderFXTarget_ctor_Value_char(memory, arParam1, arParam2) : 0));
}
}   // namespace ns_BSGFxObject_make_unique_ptr_Value_28

// @f4 0x140bbea70  bsmenu/components/BSGFxObject.h:91
namespace ns_BSGFxObject_make_unique_ptr_Value_29 {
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
BSGFxShaderFXTarget* BSGFxShaderFXTarget_ctor_Value_char(void* memory, void* first, void* second);

// Replaces the owned object of a holder with a newly created one.
void BSGFxObject_make_unique_ptr_Value_29(Holder* arPointer, void* arParam1, void* arParam2)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0xb0, 0, false);
    arPointer->Replace(Holder(memory ? BSGFxShaderFXTarget_ctor_Value_char(memory, arParam1, arParam2) : 0));
}
}   // namespace ns_BSGFxObject_make_unique_ptr_Value_29

// @f4 0x140bbeb30  bsmenu/components/BSGFxObject.h:91
namespace ns_BSGFxObject_make_unique_ptr_Value_35 {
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
BSGFxShaderFXTarget* BSGFxShaderFXTarget_ctor_Value_char(void* memory, void* first, void* second);

// Replaces the owned object of a holder with a newly created one.
void BSGFxObject_make_unique_ptr_Value_35(Holder* arPointer, void* arParam1, void* arParam2)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0xb0, 0, false);
    arPointer->Replace(Holder(memory ? BSGFxShaderFXTarget_ctor_Value_char(memory, arParam1, arParam2) : 0));
}
}   // namespace ns_BSGFxObject_make_unique_ptr_Value_35

// @f4 0x140bbebf0  bsmenu/components/BSGFxObject.h:91
namespace ns_BSGFxObject_make_unique_ptr_Value_39 {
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
BSGFxShaderFXTarget* BSGFxShaderFXTarget_ctor_Value_char(void* memory, void* first, void* second);

// Replaces the owned object of a holder with a newly created one.
void BSGFxObject_make_unique_ptr_Value_39(Holder* arPointer, void* arParam1, void* arParam2)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0xb0, 0, false);
    arPointer->Replace(Holder(memory ? BSGFxShaderFXTarget_ctor_Value_char(memory, arParam1, arParam2) : 0));
}
}   // namespace ns_BSGFxObject_make_unique_ptr_Value_39

// @f4 0x140bbecb0  bsmenu/components/BSGFxObject.h:91
namespace ns_BSGFxObject_make_unique_ptr_Value_40 {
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
BSGFxShaderFXTarget* BSGFxShaderFXTarget_ctor_Value_char(void* memory, void* first, void* second);

// Replaces the owned object of a holder with a newly created one.
void BSGFxObject_make_unique_ptr_Value_40(Holder* arPointer, void* arParam1, void* arParam2)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0xb0, 0, false);
    arPointer->Replace(Holder(memory ? BSGFxShaderFXTarget_ctor_Value_char(memory, arParam1, arParam2) : 0));
}
}   // namespace ns_BSGFxObject_make_unique_ptr_Value_40

// @f4 0x140bbed70  bsmenu/components/BSGFxObject.h:91
namespace ns_BSGFxObject_make_unique_ptr_Value_41 {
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
BSGFxShaderFXTarget* BSGFxShaderFXTarget_ctor_Value_char(void* memory, void* first, void* second);

// Replaces the owned object of a holder with a newly created one.
void BSGFxObject_make_unique_ptr_Value_41(Holder* arPointer, void* arParam1, void* arParam2)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0xb0, 0, false);
    arPointer->Replace(Holder(memory ? BSGFxShaderFXTarget_ctor_Value_char(memory, arParam1, arParam2) : 0));
}
}   // namespace ns_BSGFxObject_make_unique_ptr_Value_41

// @f4 0x140bbee30  bsmenu/components/BSGFxObject.h:91
namespace ns_BSGFxObject_make_unique_ptr_Value_47 {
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
BSGFxShaderFXTarget* BSGFxShaderFXTarget_ctor_Value_char(void* memory, void* first, void* second);

// Replaces the owned object of a holder with a newly created one.
void BSGFxObject_make_unique_ptr_Value_47(Holder* arPointer, void* arParam1, void* arParam2)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0xb0, 0, false);
    arPointer->Replace(Holder(memory ? BSGFxShaderFXTarget_ctor_Value_char(memory, arParam1, arParam2) : 0));
}
}   // namespace ns_BSGFxObject_make_unique_ptr_Value_47

// @f4 0x140bbeef0  bsmenu/components/BSGFxObject.h:91
namespace ns_BSGFxObject_make_unique_ptr_Value_57 {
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
BSGFxShaderFXTarget* BSGFxShaderFXTarget_ctor_Value_char(void* memory, void* first, void* second);

// Replaces the owned object of a holder with a newly created one.
void BSGFxObject_make_unique_ptr_Value_57(Holder* arPointer, void* arParam1, void* arParam2)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0xb0, 0, false);
    arPointer->Replace(Holder(memory ? BSGFxShaderFXTarget_ctor_Value_char(memory, arParam1, arParam2) : 0));
}
}   // namespace ns_BSGFxObject_make_unique_ptr_Value_57

// @f4 0x140bbefb0  bsmenu/components/BSGFxObject.h:91
namespace ns_BSGFxObject_make_unique_ptr_Value_12 {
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
BSGFxShaderFXTarget* BSGFxShaderFXTarget_ctor_Value_char(void* memory, void* first, void* second);

// Replaces the owned object of a holder with a newly created one.
void BSGFxObject_make_unique_ptr_Value_12(Holder* arPointer, void* arParam1, void* arParam2)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0xb0, 0, false);
    arPointer->Replace(Holder(memory ? BSGFxShaderFXTarget_ctor_Value_char(memory, arParam1, arParam2) : 0));
}
}   // namespace ns_BSGFxObject_make_unique_ptr_Value_12

// @f4 0x140bbf070  bsmenu/components/BSGFxObject.h:91
namespace ns_BSGFxObject_make_unique_ptr_Value_14 {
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
BSGFxShaderFXTarget* BSGFxShaderFXTarget_ctor_Value_char(void* memory, void* first, void* second);

// Replaces the owned object of a holder with a newly created one.
void BSGFxObject_make_unique_ptr_Value_14(Holder* arPointer, void* arParam1, void* arParam2)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0xb0, 0, false);
    arPointer->Replace(Holder(memory ? BSGFxShaderFXTarget_ctor_Value_char(memory, arParam1, arParam2) : 0));
}
}   // namespace ns_BSGFxObject_make_unique_ptr_Value_14

// @f4 0x140bbf130  bsmenu/components/BSGFxObject.h:91
namespace ns_BSGFxObject_make_unique_ptr_Value_15 {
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
BSGFxShaderFXTarget* BSGFxShaderFXTarget_ctor_Value_char(void* memory, void* first, void* second);

// Replaces the owned object of a holder with a newly created one.
void BSGFxObject_make_unique_ptr_Value_15(Holder* arPointer, void* arParam1, void* arParam2)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0xb0, 0, false);
    arPointer->Replace(Holder(memory ? BSGFxShaderFXTarget_ctor_Value_char(memory, arParam1, arParam2) : 0));
}
}   // namespace ns_BSGFxObject_make_unique_ptr_Value_15

// @f4 0x140bbf2a0
extern "C" void StartMenuBase_dtor(void *obj);

extern "C" AllocatorStub *Scaleform_Memory_pGlobalHeap;

struct ObjectStub
{
    // src: reasoned name - runs the base teardown and then, when the flag asks, returns the block to the global allocator.
    void *StartMenuBase_scalar_deleting_dtor(unsigned int flag);
};

void *ObjectStub::StartMenuBase_scalar_deleting_dtor(unsigned int flag)
{
    StartMenuBase_dtor(this);

    if (flag & 1)
        Scaleform_Memory_pGlobalHeap->Free(this);

    return this;
}

// @f4 0x140bbf320  bscore/bstevent.h:207
namespace ns_BSTEventSource_ColorUpdateEvent_Notify {
void BSSpinLock_Lock(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

template <class T>
inline T Min(T a, T b) { return a < b ? a : b; }

// A BSTArray of pointers on the heap allocator.  src: RTTI (BSTArray layout)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin()
    {
        T* first = nullptr;
        if (size) {
            first = static_cast<T*>(data);
        }
        return BSTArrayIterator<T>(first);
    }
    BSTArrayIterator<T> end()
    {
        T* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<T*>(data) + size;
        }
        return BSTArrayIterator<T>(last);
    }

    uint32_t GetItemIndex(const T& item) const
    {
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < size && index == (uint32_t)-1; ++i) {
            if (static_cast<T*>(data)[i] == item) {
                index = i;
            }
        }
        return index;
    }

    void Add(const T& item)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != (uint32_t)-1) {
            T* slot = static_cast<T*>(data) + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    void Clear()
    {
        if (data) {
            size = 0;
        }
    }

    void RemoveFast(uint32_t index)
    {
        uint32_t moved = 1;
        uint32_t count = size - index - 1;
        if (count < moved) {
            moved = count;
        }
        MoveItems(data, index, size - moved, moved, sizeof(T));
        --size;
    }
};

class UnknownEvent;
class Unknown;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink {
public:
    virtual ~UnknownSink();
    virtual int ProcessEvent(const UnknownEvent* event, Unknown* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink*> sinks;
    BSTArray<UnknownSink*> pendingRegisters;
    BSTArray<UnknownSink*> pendingUnregisters;
    int8_t notifying;

    void BSTEventSource_ColorUpdateEvent_Notify(const UnknownEvent* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown::BSTEventSource_ColorUpdateEvent_Notify(const UnknownEvent* arEvent)
{
    BSSpinLock_Lock(&lock, nullptr);
    if (!notifying && pendingRegisters.size) {
        for (auto& sink : pendingRegisters) {
            if (sinks.GetItemIndex(sink) == (uint32_t)-1) {
                sinks.Add(sink);
            }
        }
        pendingRegisters.Clear();
    }
    ++notifying;
    for (auto& sink : sinks) {
        if (!pendingUnregisters.size || pendingUnregisters.GetItemIndex(sink) == (uint32_t)-1) {
            if (sink->ProcessEvent(arEvent, this)) {
                break;
            }
        }
    }
    if (!--notifying && pendingUnregisters.size) {
        for (auto& sink : pendingUnregisters) {
            uint32_t index = sinks.GetItemIndex(sink);
            if (index != (uint32_t)-1) {
                sinks.RemoveFast(index);
            }
        }
        pendingUnregisters.Clear();
    }
    lock.Unlock();
}
}   // namespace ns_BSTEventSource_ColorUpdateEvent_Notify

// @f4 0x142a8aa90  bsmain/bspointerhandlemanager.h:615
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_StartMenuBase {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_StartMenuBase();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_StartMenuBase() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_StartMenuBase);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_StartMenuBase

// @f4 0x142a8aac0  bsmain/bspointerhandlemanager.h:614
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_StartMenuBase()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}

// @f4 0x142a8aad0  bsresource/BSResourceEntryDB.h:534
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

// @f4 0x142a8ab20  bsresource/bsresourcestreamer.h:162
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_StartMenuBase();

void init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_StartMenuBase()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_StartMenuBase);
}

// @f4 0x142a8ab30  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_StartMenuBase {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_StartMenuBase();

void init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_StartMenuBase()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_StartMenuBase);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_StartMenuBase

// @f4 0x142a8ab40  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_StartMenuBase {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_StartMenuBase();

void init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_StartMenuBase()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_StartMenuBase);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_StartMenuBase

// @f4 0x142a8ab50  bscore/bscoremath.h:47
namespace ns_init_DEG_15_StartMenuBase {
extern float DEG_1_StartMenuBase;
extern float DEG_15_StartMenuBase;

// Static initializer: derives a scaled value from another static float.
void init_DEG_15_StartMenuBase()
{
    DEG_15_StartMenuBase = DEG_1_StartMenuBase * 15.0f;
}
}   // namespace ns_init_DEG_15_StartMenuBase

// @f4 0x142a8ab70  bscore/bscoremath.h:44
extern float DEG_TO_RAD_StartMenuBase;
extern float DEG_1_StartMenuBase;

void init_DEG_1_StartMenuBase()
{
    DEG_1_StartMenuBase = DEG_TO_RAD_StartMenuBase;
}

// @f4 0x142a8ab90  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_StartMenuBase[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_StartMenuBase()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_StartMenuBase, 0);
}

// @f4 0x142a8aba0  bshavok/bhkconvert.h:58
namespace ns_init_bhkConvert_fBS2HkScaleSC_StartMenuBase {
extern float fHk2BSScaleSC_StartMenuBase;
extern float fBS2HkScaleSC_StartMenuBase;

// Derives one global setting from another at startup.
void init_bhkConvert_fBS2HkScaleSC_StartMenuBase()
{
    fBS2HkScaleSC_StartMenuBase = 1.0f / fHk2BSScaleSC_StartMenuBase;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_StartMenuBase

// @f4 0x142a8abc0  bspathfinding/MovementDefines.h:247
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_StartMenuBase {
extern float DEG_15_StartMenuBase;
extern float fMaxAngleToConsiderForwardC_StartMenuBase;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_StartMenuBase()
{
    fMaxAngleToConsiderForwardC_StartMenuBase = DEG_15_StartMenuBase;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_StartMenuBase

// @f4 0x142a8abe0  bspathfinding/MovementDefines.h:205
extern float DEG_1_StartMenuBase;
extern float fSmallAngleS_StartMenuBase;

void init_Movement_Constants_fSmallAngleS_StartMenuBase()
{
    fSmallAngleS_StartMenuBase = DEG_1_StartMenuBase;
}

// @f4 0x142a8ac00  bspathfinding/MovementDefines.h:208
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_StartMenuBase {
extern float DEG_1_StartMenuBase;
extern float fSmallAngleSpeedS_StartMenuBase;

void init_Movement_Constants_fSmallAngleSpeedS_StartMenuBase()
{
    fSmallAngleSpeedS_StartMenuBase = DEG_1_StartMenuBase;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_StartMenuBase

// @f4 0x142a8ae60  bshavok/bhkconvert.h:61
namespace ns_init_bhkConvert_vBS2HkScaleSC_StartMenuBase {
extern float fBS2HkScaleSC_StartMenuBase;
extern float vBS2HkScaleSC_StartMenuBase;
extern float vBS2HkScaleSC_m128_f32_1_StartMenuBase;
extern float vBS2HkScaleSC_m128_f32_2_StartMenuBase;

// Fills three global settings from one at startup.
void init_bhkConvert_vBS2HkScaleSC_StartMenuBase()
{
    vBS2HkScaleSC_StartMenuBase = fBS2HkScaleSC_StartMenuBase;
    vBS2HkScaleSC_m128_f32_1_StartMenuBase = fBS2HkScaleSC_StartMenuBase;
    vBS2HkScaleSC_m128_f32_2_StartMenuBase = fBS2HkScaleSC_StartMenuBase;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_StartMenuBase

// @f4 0x142a8ae90  bshavok/bhkconvert.h:55
namespace ns_init_bhkConvert_vHk2BSScaleSC_StartMenuBase {
extern float fHk2BSScaleSC_StartMenuBase;
extern float vHk2BSScaleSC_StartMenuBase;
extern float vHk2BSScaleSC_m128_f32_1_StartMenuBase;
extern float vHk2BSScaleSC_m128_f32_2_StartMenuBase;

// Fills three global settings from one at startup.
void init_bhkConvert_vHk2BSScaleSC_StartMenuBase()
{
    vHk2BSScaleSC_StartMenuBase = fHk2BSScaleSC_StartMenuBase;
    vHk2BSScaleSC_m128_f32_1_StartMenuBase = fHk2BSScaleSC_StartMenuBase;
    vHk2BSScaleSC_m128_f32_2_StartMenuBase = fHk2BSScaleSC_StartMenuBase;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_StartMenuBase

// @f4 0x142bd00b0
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

// @f4 0x142bd0110
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_StartMenuBase {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_StartMenuBase()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_StartMenuBase

// @f4 0x142bd0120
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_StartMenuBase {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_StartMenuBase()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_StartMenuBase

// @f4 0x142bd0130
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_StartMenuBase {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_StartMenuBase()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_StartMenuBase
