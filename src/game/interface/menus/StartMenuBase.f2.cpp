// Functions of game/interface/menus/StartMenuBase in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <math.h>
#include <new>
#include "enums/HUDColorTypes.h"

// @f4 0x140bbd520  game/interface/menus/StartMenuBase.cpp:103
// Main menu set-up: loads the "MainMenu" movie, reads its data version, sizes the black loading
// clip on 16:9 screens, binds every child clip and text field, then calls the movie's InitMenu.
// src: strings "MainMenu", "root1.Menu_mc", "InitMenu" in the executable

// A Scaleform value as the menu code uses it (facts only: field offsets and the managed flag).
struct Value {
    Value() : objectInterface(0), type(0) {}
    Value(double v) : objectInterface(0), type(5) { data.number = v; }

    bool IsDisplayObject() const { return (type & 0x8f) == 0xa; }
    bool IsManaged() const { return (bool)((type >> 6) & 1); }

    void* objectInterface;
    uint32_t type;
    union {
        double number;
        uint32_t uintValue;
        void* object;
    } data;
    void* DataAux;
};

// Scaleform object interface calls (this = the value's object interface).
bool Scaleform_GFx_Value_ObjectInterface_GetMember(void* iface, void* data, const char* name, Value* out, bool isDisplayObject);
bool Scaleform_GFx_Value_ObjectInterface_SetMember(void* iface, void* data, const char* name, const Value* value, bool isDisplayObject);
bool Scaleform_GFx_Value_ObjectInterface_Invoke(void* iface, void* data, Value* result, const char* name, const Value* args, uint64_t argCount, bool isDisplayObject);
void Scaleform_GFx_Value_ObjectInterface_ObjectRelease(void* iface, Value* value, void* data);

static inline bool GetMember(Value* obj, const char* name, Value* out)
{
    return Scaleform_GFx_Value_ObjectInterface_GetMember(obj->objectInterface, obj->data.object, name, out, obj->IsDisplayObject());
}

static inline bool SetMember(Value* obj, const char* name, const Value& value)
{
    return Scaleform_GFx_Value_ObjectInterface_SetMember(obj->objectInterface, obj->data.object, name, &value, obj->IsDisplayObject());
}

static inline void ReleaseValue(Value* v)
{
    if (v->IsManaged())
        Scaleform_GFx_Value_ObjectInterface_ObjectRelease(v->objectInterface, v, v->data.object);
}

static inline void SetNumber(Value* obj, const char* name, double number)
{
    Value value(number);
    SetMember(obj, name, value);
    ReleaseValue(&value);
}

struct MenuClipArray : BSTArrayHeapAllocator, BSTArrayBase {
    void PushBack(void* clip)
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
        uint32_t index = AddUninitialized(functor, capacity, 8);
        new ((void**)data + index) void*(clip);
    }
};

extern void* BSTSingletonSDMBase_pinstanceS_BSScaleformManager;
extern uint32_t StartMenuBase_DLC_DataVersion;
extern uint32_t BSGraphics_gState_uiBackBufferWidth;
extern uint32_t BSGraphics_gState_uiBackBufferHeight;
extern const float real_3fcccccd;
extern const float real_38d1b717;
extern const double real_4089100000000000;
extern const double real_c044000000000000;
extern "C" const char str_y[];
extern "C" const char str_BackgroundAndBracketsHelpTopic_mc_HelpPa[];

class MainMenu;

bool BSScaleformManager_LoadMovie(void* manager, MainMenu* menu, void** movie, const char* name, const char* root, int scaleMode, float depth);
void BSGFxObject_make_unique_ptr_Movie_14(void* buttonBar, void* movie, const char* root);
void StartMenuBase_SetUpPanelBackground(MainMenu* menu, void* clip);
void GameMenuBase_SetUpButtonBar(MainMenu* menu, void* buttonBar, const char* name, int count);

void BSGFxObject_make_unique_ptr_Value_13(void** out, Value* parent, const char* name);
void BSGFxObject_make_unique_ptr_Value_36(void** out, Value* parent, const char* name);
void BSGFxObject_make_unique_ptr_Value_15(void** out, Value* parent, const char* name);
void BSGFxObject_make_unique_ptr_Value_48(void** out, Value* parent, const char* name);
void BSGFxObject_make_unique_ptr_Value_46(void** out, Value* parent, const char* name);
void BSGFxObject_make_unique_ptr_Value_35(void** out, Value* parent, const char* name);
void BSGFxObject_make_unique_ptr_Value_41(void** out, Value* parent, const char* name);
void BSGFxObject_make_unique_ptr_Value_47(void** out, Value* parent, const char* name);
void BSGFxObject_make_unique_ptr_Value_40(void** out, Value* parent, const char* name);
void BSGFxObject_make_unique_ptr_Value_39(void** out, Value* parent, const char* name);
void BSGFxObject_make_unique_ptr_Value_43(void** out, Value* parent, const char* name);
void BSGFxObject_make_unique_ptr_Value_17(void** out, Value* parent, const char* name);
void BSGFxObject_make_unique_ptr_Value_12(void** out, Value* parent, const char* name);
void BSGFxObject_make_unique_ptr_Value_33(void** out, Value* parent, const char* name);
void BSGFxObject_make_unique_ptr_Value_11(void** out, Value* parent, const char* name);
void BSGFxObject_make_unique_ptr_Value_18(void** out, Value* parent, const char* name);
void BSGFxObject_make_unique_ptr_Value_20(void** out, Value* parent, const char* name);
void BSGFxObject_make_unique_ptr_Value_57(void** out, Value* parent, const char* name);
void BSGFxObject_make_unique_ptr_Value_27(void** out, Value* parent, const char* name);
void BSGFxObject_make_unique_ptr_Value_28(void** out, Value* parent, const char* name);
void BSGFxObject_make_unique_ptr_Value_16(void** out, Value* parent, const char* name);
void BSGFxObject_make_unique_ptr_Value_23(void** out, Value* parent, const char* name);
void BSGFxObject_make_unique_ptr_Value_29(void** out, Value* parent, const char* name);
void BSGFxObject_make_unique_ptr_Value_45(void** out, Value* parent, const char* name);
void BSGFxObject_make_unique_ptr_Value_14(void** out, Value* parent, const char* name);
void BSGFxObject_make_unique_ptr_Value_19(void** out, Value* parent, const char* name);

struct ButtonHintBarHolder {
    void* bar;
    uint8_t unk08[0x50];
};

class BSGFxShaderFXTarget;
class MainMenu {
public:
    virtual void Vf00();
    virtual void Call();
    virtual void MapCodeObjectFunctions();
    virtual void ProcessMessage();
    virtual void AdvanceMovie();
    virtual void PreDisplay();
    virtual void PostDisplay();
    virtual void PassesRenderConditionText();
    virtual void SetIsTopButtonBar();
    virtual void OnMenuStackChanged();
    virtual void OnMenuDisplayStateChanged();
    virtual void OnAddedToMenuStack();
    virtual void OnRemovedFromMenuStack();
    virtual void CanAdvanceMovie();
    virtual void CanHandleWhenDisabled();
    virtual void OnButtonEventRelease();
    virtual void CacheShaderFXQuadsForRenderer_Impl();
    virtual void TransferCachedShaderFXQuadsForRenderer();
    virtual void SetViewportRect();
    virtual void AppendShaderFXInfos();
    virtual void DoLoadGame();
    virtual void InitMainList();
    virtual void GetIsMenuReady();
    virtual void SaveSettings_Derived();
    virtual void OnMenuReady();

    void StartMenuBase_InitializeMovie();

    uint8_t unk08[0x18];
    Value menuObj;        // 0x20
    void* uiMovie;                 // 0x40
    uint8_t unk48[0x28];
    MenuClipArray clips;           // 0x70
    ButtonHintBarHolder buttonHintBar; // 0x88
    void* mainPanel;               // 0xe0
    void* versionText;             // 0xe8
    void* mainPanelBackground;     // 0xf0
    void* loadPanelBackground;     // 0xf8
    void* loadPanelBrackets;       // 0x100
    void* saveLoadList;            // 0x108
    void* playerInfoText;          // 0x110
    void* confirmText;             // 0x118
    void* levelText;               // 0x120
    void* saveTimeText;            // 0x128
    void* locationText;            // 0x130
    void* levelMeter;              // 0x138
    void* modsLoadedText;          // 0x140
    void* settingsPanel;           // 0x148
    void* optionsList;             // 0x150
    void* dlcPanel;                // 0x158
    void* spinner;                 // 0x160
    void* colorReference;          // 0x168
    void* splashScreenText;        // 0x170
    void* controlsPanel;           // 0x178
    void* helpPanel;               // 0x180
    void* helpPanelBackground;     // 0x188
    void* gamerTag;                // 0x190
    void* gamerTagText;            // 0x198
    void* gamerIcon;               // 0x1a0
    void* bethesdaLogo;            // 0x1a8
    void* characterSelectList;     // 0x1b0
    void* remapPrompt;             // 0x1b8
    void* guideText;               // 0x1c0
    void* blackLoading;            // 0x1c8
    void* modManager;              // 0x1d0
    void* dlcImageSizer;           // 0x1d8
    void* dlcPanelBrackets;        // 0x1e0
    void* loginHolder;             // 0x1e8
    void* messageOfTheDay;         // 0x1f0
};

void MainMenu::StartMenuBase_InitializeMovie()
{
    if (!BSScaleformManager_LoadMovie(BSTSingletonSDMBase_pinstanceS_BSScaleformManager, this, &uiMovie, "MainMenu", "root1.Menu_mc", 1, 0.0f))
        return;

    Value dataVersionVal;
    bool gotVersion = GetMember(&menuObj, "dataVersion", &dataVersionVal);
    StartMenuBase_DLC_DataVersion = gotVersion ? dataVersionVal.data.uintValue : StartMenuBase_DLC_DataVersion;

    float aspect = (float)BSGraphics_gState_uiBackBufferWidth / (float)BSGraphics_gState_uiBackBufferHeight;
    if (fabsf(real_3fcccccd - aspect) <= real_38d1b717) {
        Value blackBackground;
        if (GetMember(&menuObj, "BlackLoading_mc", &blackBackground)) {
            SetNumber(&blackBackground, "height", real_4089100000000000);
            SetNumber(&blackBackground, str_y, real_c044000000000000);
        }
        ReleaseValue(&blackBackground);
    }

    BSGFxObject_make_unique_ptr_Movie_14(&buttonHintBar, uiMovie, "root1.Menu_mc");

    BSGFxObject_make_unique_ptr_Value_13(&mainPanel, &menuObj, "MainPanel_mc");
    clips.PushBack(mainPanel);
    BSGFxObject_make_unique_ptr_Value_36(&mainPanelBackground, &menuObj, "MainPanel_mc.MainPanelBackground_mc");
    StartMenuBase_SetUpPanelBackground(this, mainPanelBackground);
    BSGFxObject_make_unique_ptr_Value_15(&versionText, &menuObj, "VersionText_tf");
    clips.PushBack(versionText);
    BSGFxObject_make_unique_ptr_Value_48(&loadPanelBackground, &menuObj, "BackgroundAndBrackets_mc.LoadPanelBackground_mc");
    StartMenuBase_SetUpPanelBackground(this, loadPanelBackground);
    BSGFxObject_make_unique_ptr_Value_46(&loadPanelBrackets, &menuObj, "BackgroundAndBrackets_mc.LoadPanelBrackets_mc");
    clips.PushBack(loadPanelBrackets);
    BSGFxObject_make_unique_ptr_Value_35(&saveLoadList, &menuObj, "SaveLoadHolder_mc.Panel_mc.List_mc");
    clips.PushBack(saveLoadList);
    BSGFxObject_make_unique_ptr_Value_41(&playerInfoText, &menuObj, "SaveLoadHolder_mc.Panel_mc.PlayerInfo_tf");
    clips.PushBack(playerInfoText);
    BSGFxObject_make_unique_ptr_Value_47(&confirmText, &menuObj, "ConfirmPanel_mc.Text_mc.TextPulse_mc.textField");
    clips.PushBack(confirmText);
    BSGFxObject_make_unique_ptr_Value_40(&levelText, &menuObj, "SaveLoadHolder_mc.Panel_mc.LevelText_tf");
    clips.PushBack(levelText);
    BSGFxObject_make_unique_ptr_Value_39(&saveTimeText, &menuObj, "SaveLoadHolder_mc.Panel_mc.SaveTime_tf");
    clips.PushBack(saveTimeText);
    BSGFxObject_make_unique_ptr_Value_43(&locationText, &menuObj, "SaveLoadHolder_mc.Panel_mc.LocationText_tf");
    clips.PushBack(locationText);
    BSGFxObject_make_unique_ptr_Value_41(&levelMeter, &menuObj, "SaveLoadHolder_mc.Panel_mc.LevelMeter_mc");
    clips.PushBack(levelMeter);
    if (StartMenuBase_DLC_DataVersion >= 7) {
        BSGFxObject_make_unique_ptr_Value_41(&modsLoadedText, &menuObj, "SaveLoadHolder_mc.Panel_mc.ModsLoaded_tf");
        clips.PushBack(modsLoadedText);
    }
    BSGFxObject_make_unique_ptr_Value_17(&settingsPanel, &menuObj, "SettingsPanel_mc");
    clips.PushBack(settingsPanel);
    if (StartMenuBase_DLC_DataVersion >= 2) {
        BSGFxObject_make_unique_ptr_Value_12(&dlcPanel, &menuObj, "DLCPanel_mc");
        clips.PushBack(dlcPanel);
    }
    BSGFxObject_make_unique_ptr_Value_33(&optionsList, &menuObj, "OptionsPanel_mc.Fader_mc.List_mc");
    clips.PushBack(optionsList);
    BSGFxObject_make_unique_ptr_Value_11(&spinner, &menuObj, "Spinner_mc");
    clips.PushBack(spinner);
    BSGFxObject_make_unique_ptr_Value_18(&colorReference, &menuObj, "ColorReference_mc");
    clips.PushBack(colorReference);
    BSGFxObject_make_unique_ptr_Value_20(&splashScreenText, &menuObj, "SplashScreenText_tf");
    clips.PushBack(splashScreenText);
    BSGFxObject_make_unique_ptr_Value_17(&controlsPanel, &menuObj, "ControlsPanel_mc");
    clips.PushBack(controlsPanel);
    BSGFxObject_make_unique_ptr_Value_57(&helpPanel, &menuObj, str_BackgroundAndBracketsHelpTopic_mc_HelpPa);
    StartMenuBase_SetUpPanelBackground(this, helpPanel);
    BSGFxObject_make_unique_ptr_Value_27(&helpPanelBackground, &menuObj, "HelpPanel_mc.background_mc");
    StartMenuBase_SetUpPanelBackground(this, helpPanelBackground);
    BSGFxObject_make_unique_ptr_Value_12(&gamerTag, &menuObj, "GamerTag_mc");
    clips.PushBack(gamerTag);
    BSGFxObject_make_unique_ptr_Value_28(&gamerTagText, &menuObj, "GamerTag_mc.GamerTagText_tf");
    clips.PushBack(gamerTagText);
    BSGFxObject_make_unique_ptr_Value_13(&gamerIcon, &menuObj, "GamerIcon_mc");
    clips.PushBack(gamerIcon);
    BSGFxObject_make_unique_ptr_Value_16(&bethesdaLogo, &menuObj, "BethesdaLogo_mc");
    clips.PushBack(bethesdaLogo);
    BSGFxObject_make_unique_ptr_Value_23(&characterSelectList, &menuObj, "CharacterSelectList_mc");
    clips.PushBack(characterSelectList);
    BSGFxObject_make_unique_ptr_Value_15(&remapPrompt, &menuObj, "RemapPrompt_mc");
    clips.PushBack(remapPrompt);
    BSGFxObject_make_unique_ptr_Value_29(&guideText, &menuObj, "OptionsPanel_mc.GuideText_tf");
    clips.PushBack(guideText);
    BSGFxObject_make_unique_ptr_Value_16(&blackLoading, &menuObj, "BlackLoading_mc");
    clips.PushBack(blackLoading);
    if (StartMenuBase_DLC_DataVersion >= 4) {
        BSGFxObject_make_unique_ptr_Value_17(&dlcImageSizer, &menuObj, "DLCImageSizer_mc");
        clips.PushBack(dlcImageSizer);
        BSGFxObject_make_unique_ptr_Value_45(&dlcPanelBrackets, &menuObj, "BackgroundAndBrackets_mc.DLCPanelBrackets_mc");
        clips.PushBack(dlcPanelBrackets);
    }
    if (StartMenuBase_DLC_DataVersion >= 3) {
        BSGFxObject_make_unique_ptr_Value_14(&modManager, &menuObj, "ModManager_mc");
        clips.PushBack(modManager);
    }
    BSGFxObject_make_unique_ptr_Value_15(&loginHolder, &menuObj, "LoginHolder_mc");
    clips.PushBack(loginHolder);
    BSGFxObject_make_unique_ptr_Value_19(&messageOfTheDay, &menuObj, "MessageOfTheDay_mc");
    clips.PushBack(messageOfTheDay);

    GameMenuBase_SetUpButtonBar(this, buttonHintBar.bar, "ButtonHintBar_mc", PLAYER_SET_COLOR);
    OnMenuReady();
    Scaleform_GFx_Value_ObjectInterface_Invoke(menuObj.objectInterface, menuObj.data.object, 0, "InitMenu", 0, 0, menuObj.IsDisplayObject());
    ReleaseValue(&dataVersionVal);
}
