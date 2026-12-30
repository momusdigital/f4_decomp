// Functions of game/interface/menus/StartMenu_Settings in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "Setting.h"
#include "shared/BSAudio.h"
#include "shared/BSISoundCategory.h"
#include "types/BSSoundCategoryHandle.h"
#include "types/BGSGrassManager.h"

// @f4 0x140bc1170  game/interface/menus/StartMenu_Settings.cpp:195
namespace ns_StartMenuBase_SendGameplayOptions {
class StartMenuBase;
struct MovieObjectInterface;

struct Value {
    MovieObjectInterface* pObjectInterface;
    enum ValueType {
        Undefined = 0,
        Boolean = 2,
        UInt = 4,
        Number = 5,
        String = 6,
        DisplayObject = 10,
        ManagedBit = 0x40,
        TypeMask = 0x8f
    };
    ValueType type;
    union {
        bool boolean;
        uint32_t integer;
        double number;
        void* object;
        const char* text;
    } data;
    void* DataAux;

    bool IsDisplayObject() const { return (type & TypeMask) == DisplayObject; }
    bool IsManaged() const { return (type & ManagedBit) != 0; }
    void Release();
};

void Scaleform_GFx_Value_ObjectInterface_ObjectRelease(MovieObjectInterface*, Value* reference, void* object);
bool Scaleform_GFx_Value_ObjectInterface_SetMember(MovieObjectInterface*, void* object, const char* name, Value*, bool isDisplayObject);
bool Scaleform_GFx_Value_ObjectInterface_GetElement(MovieObjectInterface*, void* array, uint32_t index, Value*);

inline void Value::Release()
{
    if (IsManaged())
        Scaleform_GFx_Value_ObjectInterface_ObjectRelease(pObjectInterface, this, data.object);
}

struct OptionList {
    Value option;
    Value property;

    void Read(const Value* args, uint32_t index)
    {
        Scaleform_GFx_Value_ObjectInterface_GetElement(args->pObjectInterface, args->data.object, index, &option);
    }

    void Set(const char* name, const char* text)
    {
        property.pObjectInterface = nullptr;
        property.type = Value::String;
        property.data.text = text;
        SetProperty(name);
    }

    void Get(const Value* args, uint32_t index, uint32_t id)
    {
        Read(args, index);
        Set("ID", id);
    }

    void Set(const char* name, uint32_t number)
    {
        property.pObjectInterface = nullptr;
        property.type = Value::UInt;
        property.data.integer = number;
        SetProperty(name);
    }

    void Set(const char* name, double number)
    {
        property.pObjectInterface = nullptr;
        property.type = Value::Number;
        property.data.number = number;
        SetProperty(name);
    }

    void Set(const char* name, bool enabled)
    {
        property.pObjectInterface = nullptr;
        property.type = Value::Boolean;
        property.data.boolean = enabled;
        SetProperty(name);
    }

    void SetProperty(const char* name)
    {
        Scaleform_GFx_Value_ObjectInterface_SetMember(option.pObjectInterface, option.data.object, name, &property, option.IsDisplayObject());
        property.Release();
    }
};

inline float Normalize(float current, float min, float max)
{
    float result = (current - min) / (max - min);
    const float upperBound = 1.0f;
    if (result > 0.0f) {
        if (!(result < upperBound))
            return upperBound;
    } else {
        result = 0.0f;
    }
    return result;
}

extern bool bStroud_uValue_str, bInvertYValues_G_uValue_str, bGamePadRumble_G_uValue_str, bGamepadEnable_G_uValue_str;
extern bool bSaveOnRest_uValue_str, bSaveOnWait_uValue_str, bSaveOnTravel_uValue_str, bSaveOnPause_uValue_str, bPipboyCompanionEnabled_uValue_str;
extern float fGamepadHeadingSensitivity_G_uValue_str, fGamepadHeadingSensitivityDefault_uValue_str, fGamepadHeadingSensitivityMin_uValue_str, fGamepadHeadingSensitivityMax_uValue_str;
extern float fMouseHeadingSensitivity_G_uValue_str, fMouseHeadingSensitivityDefault_uValue_str, fMouseHeadingSensitivityMin_uValue_str, fMouseHeadingSensitivityMax_uValue_str;
extern float fAutosaveEveryXMins_uValue_str;
extern void* BSTSingletonSDMBase_pinstanceS_BSInputDeviceManager;
bool BSInputDeviceManager_IsGamepadConnected(void*);
unsigned StartMenuBase_GetMenuDifficultyLevel(void*);

// Populates the gameplay settings shown in the options menu.
// src: difficulty guide text and autosave interval choices
void StartMenuBase_SendGameplayOptions(StartMenuBase* menu, const Value* arOptionArray)
{
    OptionList optionObj;
    optionObj.option.pObjectInterface = nullptr;
    optionObj.option.type = Value::Undefined;
    uint32_t difficulty = StartMenuBase_GetMenuDifficultyLevel(menu);
    optionObj.Get(arOptionArray, 0, 0);
    optionObj.Set("value", difficulty);
    optionObj.Set("defaultVal", 2.0);
    optionObj.Set("guideText", bStroud_uValue_str ? "$SettingDifficultyGuideText_HC" : "$SettingDifficultyGuideText");
    optionObj.Set("difficultyUpdate", true);
    optionObj.Get(arOptionArray, 1, 1);
    optionObj.Set("value", bInvertYValues_G_uValue_str ? 1.0 : 0.0);
    optionObj.Set("defaultVal", 0.0);
    optionObj.Get(arOptionArray, 2, 2);
    if (BSInputDeviceManager_IsGamepadConnected(BSTSingletonSDMBase_pinstanceS_BSInputDeviceManager)) {
        optionObj.Set("value", double(Normalize(fGamepadHeadingSensitivity_G_uValue_str, fGamepadHeadingSensitivityMin_uValue_str, fGamepadHeadingSensitivityMax_uValue_str)));
        optionObj.Set("defaultVal", double(Normalize(fGamepadHeadingSensitivityDefault_uValue_str, fGamepadHeadingSensitivityMin_uValue_str, fGamepadHeadingSensitivityMax_uValue_str)));
    } else {
        optionObj.Set("value", double(Normalize(fMouseHeadingSensitivity_G_uValue_str, fMouseHeadingSensitivityMin_uValue_str, fMouseHeadingSensitivityMax_uValue_str)));
        optionObj.Set("defaultVal", double(Normalize(fMouseHeadingSensitivityDefault_uValue_str, fMouseHeadingSensitivityMin_uValue_str, fMouseHeadingSensitivityMax_uValue_str)));
    }
    optionObj.Get(arOptionArray, 3, 3);
    optionObj.Set("value", bGamePadRumble_G_uValue_str ? 1.0 : 0.0);
    optionObj.Set("defaultVal", 1.0);
    optionObj.Get(arOptionArray, 4, 4);
    optionObj.Set("value", bGamepadEnable_G_uValue_str ? 1.0 : 0.0);
    optionObj.Set("defaultVal", 1.0);

    bool allowSaving = difficulty != 6;
    optionObj.Read(arOptionArray, 5);
    if (allowSaving) {
        optionObj.Set("ID", 5u);
        optionObj.Set("value", bSaveOnRest_uValue_str ? 1.0 : 0.0);
        optionObj.Set("defaultVal", 1.0);
    }
    optionObj.Read(arOptionArray, 6);
    if (allowSaving) {
        optionObj.Set("ID", 6u);
        optionObj.Set("value", bSaveOnWait_uValue_str ? 1.0 : 0.0);
        optionObj.Set("defaultVal", 1.0);
    }
    optionObj.Read(arOptionArray, 7);
    if (allowSaving) {
        optionObj.Set("ID", 7u);
        optionObj.Set("value", bSaveOnTravel_uValue_str ? 1.0 : 0.0);
        optionObj.Set("defaultVal", 1.0);
    }
    optionObj.Read(arOptionArray, 8);
    if (allowSaving) {
        optionObj.Set("ID", 8u);
        if (!bSaveOnPause_uValue_str) optionObj.Set("value", 6.0);
        else if (fAutosaveEveryXMins_uValue_str == 5.0f) optionObj.Set("value", 0.0);
        else if (fAutosaveEveryXMins_uValue_str == 10.0f) optionObj.Set("value", 1.0);
        else if (fAutosaveEveryXMins_uValue_str == 15.0f) optionObj.Set("value", 2.0);
        else if (fAutosaveEveryXMins_uValue_str == 30.0f) optionObj.Set("value", 3.0);
        else if (fAutosaveEveryXMins_uValue_str == 45.0f) optionObj.Set("value", 4.0);
        else if (fAutosaveEveryXMins_uValue_str == 60.0f) optionObj.Set("value", 5.0);
        optionObj.Set("defaultVal", 1.0);
    }
    optionObj.Get(arOptionArray, 9, 9);
    optionObj.Set("value", bPipboyCompanionEnabled_uValue_str ? 1.0 : 0.0);
    optionObj.Set("defaultVal", 0.0);
    optionObj.option.Release();
}
}   // namespace ns_StartMenuBase_SendGameplayOptions

// @f4 0x140bc2040  game/interface/menus/StartMenu_Settings.cpp:292
namespace ns_StartMenuBase_SendDisplayOptions {
struct MovieObjectInterface;
struct PipboySettings;

struct MovieValue {
    MovieObjectInterface* objectInterface;
    enum ValueType {
        Undefined = 0,
        Boolean = 2,
        UInt = 4,
        Number = 5,
        DisplayObject = 10,
        ManagedBit = 0x40,
        TypeMask = 0x8f
    };
    ValueType type;
    union {
        bool boolean;
        uint32_t integer;
        double number;
        void* object;
    } data;
    void* movie;

    bool IsDisplayObject() const { return (type & TypeMask) == DisplayObject; }
    bool IsManaged() const { return (type & ManagedBit) != 0; }
    void Release();
};

void Scaleform_GFx_Value_ObjectInterface_ObjectRelease(MovieObjectInterface*, MovieValue* reference, void* object);
bool Scaleform_GFx_Value_ObjectInterface_SetMember(MovieObjectInterface*, void* object, const char* name, MovieValue*, bool isDisplayObject);
bool Scaleform_GFx_Value_ObjectInterface_GetElement(MovieObjectInterface*, void* array, uint32_t index, MovieValue*);

inline void MovieValue::Release()
{
    if (IsManaged())
        Scaleform_GFx_Value_ObjectInterface_ObjectRelease(objectInterface, this, data.object);
}

struct OptionList {
    MovieValue option;
    MovieValue property;

    void Get(const MovieValue* args, uint32_t index, uint32_t id)
    {
        Scaleform_GFx_Value_ObjectInterface_GetElement(args->objectInterface, args->data.object, index, &option);
        Set("ID", id);
    }

    void Set(const char* name, uint32_t number)
    {
        property.objectInterface = nullptr;
        property.type = MovieValue::UInt;
        property.data.integer = number;
        SetProperty(name);
    }

    void Set(const char* name, double number)
    {
        property.objectInterface = nullptr;
        property.type = MovieValue::Number;
        property.data.number = number;
        SetProperty(name);
    }

    void Set(const char* name, bool enabled)
    {
        property.objectInterface = nullptr;
        property.type = MovieValue::Boolean;
        property.data.boolean = enabled;
        SetProperty(name);
    }

    void SetProperty(const char* name)
    {
        Scaleform_GFx_Value_ObjectInterface_SetMember(option.objectInterface, option.data.object, name, &property, option.IsDisplayObject());
        property.Release();
    }

};

extern float fLODFadeOutMultActors_uValue_str, fActorLODMin_uValue_str, fActorLODMax_uValue_str;
extern float fLODFadeOutMultItems_uValue_str, fItemLODMin_uValue_str, fItemLODMax_uValue_str;
extern float fLODFadeOutMultObjects_uValue_str, fObjectLODMin_uValue_str, fObjectLODMax_uValue_str;
extern float fGrassStartFadeDistance_uValue_str, fGrassMinStartFadeDistance_uValue_str, fGrassMaxStartFadeDistance_uValue_str;
extern bool bCrosshairEnabled_uValue_str, bDialogueCameraEnable_uValue_str, bShowFloatingQuestMarkers_uValue_str;
extern float fHUDOpacity_uValue_str;
extern int32_t iHUDColorR_uValue_str, iHUDColorG_uValue_str, iHUDColorB_uValue_str;
extern float fPipboyEffectColorR_uValue_str, fPipboyEffectColorG_uValue_str, fPipboyEffectColorB_uValue_str;
extern PipboySettings* BSTSingletonSDMBase_pinstanceS_SubtitleManager;

bool SubtitleManager_GetDialogueSubtitlesEnabled(PipboySettings*);
bool SubtitleManager_GetGeneralSubtitlesEnabled(PipboySettings*);
uint32_t nsHUDActiveEffects_GetCurrentSetting();
uint32_t nsHUDActiveEffects_GetDefaultSetting();

inline float Normalize(float current, float min, float max)
{
    float result = (current - min) / (max - min);
    const float upperBound = 1.0f;
    if (result > 0.0f) {
        if (!(result < upperBound))
            return upperBound;
    } else {
        result = 0.0f;
    }
    return result;
}

void StartMenuBase_SendDisplayOptions(void*, const MovieValue* arOptionArray)
{
    OptionList optionObj;
    optionObj.option.objectInterface = nullptr;
    optionObj.option.type = MovieValue::Undefined;

    optionObj.Get(arOptionArray, 0, 10);
    optionObj.Set("value", static_cast<double>(Normalize(fLODFadeOutMultActors_uValue_str, fActorLODMin_uValue_str, fActorLODMax_uValue_str)));
    optionObj.Set("defaultVal", 0.3077);
    optionObj.Get(arOptionArray, 1, 11);
    optionObj.Set("value", static_cast<double>(Normalize(fLODFadeOutMultItems_uValue_str, fItemLODMin_uValue_str, fItemLODMax_uValue_str)));
    optionObj.Set("defaultVal", 0.2857);
    optionObj.Get(arOptionArray, 2, 12);
    optionObj.Set("value", static_cast<double>(Normalize(fLODFadeOutMultObjects_uValue_str, fObjectLODMin_uValue_str, fObjectLODMax_uValue_str)));
    optionObj.Set("defaultVal", 0.3571);
    optionObj.Get(arOptionArray, 3, 13);
    optionObj.Set("value", static_cast<double>(Normalize(fGrassStartFadeDistance_uValue_str, fGrassMinStartFadeDistance_uValue_str, fGrassMaxStartFadeDistance_uValue_str)));
    optionObj.Set("defaultVal", 0.53);

    optionObj.Get(arOptionArray, 4, 14);
    optionObj.Set("value", static_cast<double>(bCrosshairEnabled_uValue_str ? 1.0 : 0.0));
    optionObj.Set("defaultVal", 1.0);
    optionObj.Get(arOptionArray, 5, 15);
    optionObj.Set("value", static_cast<double>(bDialogueCameraEnable_uValue_str ? 1.0 : 0.0));
    optionObj.Set("defaultVal", 1.0);
    optionObj.Get(arOptionArray, 6, 16);
    optionObj.Set("value", static_cast<double>(SubtitleManager_GetDialogueSubtitlesEnabled(BSTSingletonSDMBase_pinstanceS_SubtitleManager) ? 1.0 : 0.0));
    optionObj.Set("defaultVal", 0.0);
    optionObj.Get(arOptionArray, 7, 17);
    optionObj.Set("value", static_cast<double>(SubtitleManager_GetGeneralSubtitlesEnabled(BSTSingletonSDMBase_pinstanceS_SubtitleManager) ? 1.0 : 0.0));
    optionObj.Set("defaultVal", 0.0);
    optionObj.Get(arOptionArray, 8, 18);
    optionObj.Set("value", static_cast<double>(bShowFloatingQuestMarkers_uValue_str ? 1.0 : 0.0));
    optionObj.Set("defaultVal", 1.0);
    optionObj.Get(arOptionArray, 9, 19);
    optionObj.Set("value", nsHUDActiveEffects_GetCurrentSetting());
    optionObj.Set("defaultVal", nsHUDActiveEffects_GetDefaultSetting());
    optionObj.Get(arOptionArray, 10, 20);
    optionObj.Set("value", static_cast<double>(fHUDOpacity_uValue_str));
    optionObj.Set("defaultVal", 1.0);

    const float channelScale = 1.0f / 255.0f;
    optionObj.Get(arOptionArray, 11, 21);
    optionObj.Set("value", static_cast<double>(iHUDColorR_uValue_str * channelScale));
    optionObj.Set("defaultVal", static_cast<double>(18.0 / 255.0));
    optionObj.Set("hudColorUpdate", true);
    optionObj.Get(arOptionArray, 12, 22);
    optionObj.Set("value", static_cast<double>(iHUDColorG_uValue_str * channelScale));
    optionObj.Set("defaultVal", 1.0);
    optionObj.Set("hudColorUpdate", true);
    optionObj.Get(arOptionArray, 13, 23);
    optionObj.Set("value", static_cast<double>(iHUDColorB_uValue_str * channelScale));
    optionObj.Set("defaultVal", static_cast<double>(21.0 / 255.0));
    optionObj.Set("hudColorUpdate", true);

    optionObj.Get(arOptionArray, 14, 24);
    optionObj.Set("value", static_cast<double>(fPipboyEffectColorR_uValue_str));
    optionObj.Set("defaultVal", static_cast<double>(0.08f));
    optionObj.Set("pipboyColorUpdate", true);
    optionObj.Get(arOptionArray, 15, 25);
    optionObj.Set("value", static_cast<double>(fPipboyEffectColorG_uValue_str));
    optionObj.Set("defaultVal", 1.0);
    optionObj.Set("pipboyColorUpdate", true);
    optionObj.Get(arOptionArray, 16, 26);
    optionObj.Set("value", static_cast<double>(fPipboyEffectColorB_uValue_str));
    optionObj.Set("defaultVal", static_cast<double>(0.09f));
    optionObj.Set("pipboyColorUpdate", true);

    optionObj.option.Release();
}
}   // namespace ns_StartMenuBase_SendDisplayOptions

// @f4 0x140bc3910  game/interface/menus/StartMenu_Settings.cpp:429
namespace ns_StartMenuBase_OnSettingsValueChange {
class BSInputDeviceManager {
public:
    char pad[0x33];
    bool bGamepadFlagA;
    bool bGamepadFlagB;
};
class BSAudioManager {
public:
    void SetMasterVolume(float afNewVol);
};
class TESForm {
public:
    static TESForm *GetFormByNumericID(unsigned int aiSearchID);
    char pad[0x1a];
    unsigned char formType;
    char pad2[0x30 - 0x1b];
    char category[8];
};
enum DifficultyLevel { DL_0 };
class PlayerCharacter {
public:
    DifficultyLevel ConstrainDifficultyLevel(DifficultyLevel aDifficulty) const;
};
namespace SettingHandlerMap { void SettingUpdated(const Setting &arSetting); }
namespace Rumble { void SetRumble(bool abOn); }
namespace SendHUDMessage { void UpdateHUDOpacity(); }
class TES { public: static void InitFadeOutMultipliers(); };
void UpdateMeshLODFadeSettings();
namespace BSAudioUtil { float AudioSliderToVolume(float f); }
namespace TESAudio { SettingT<INIPrefSettingCollection> &QMasterAudioVolumeSetting(); }
extern bool BSInputDeviceManager_IsGamepadConnected(BSInputDeviceManager const *self);
extern BSAudio &BSAudioManager_QInstance();
extern void BSSoundCategoryHandle_ctor(BSSoundCategoryHandle *self, BSISoundCategory *p);
extern void nsHUDActiveEffects_UpdateSetting(long long a);
extern void SubtitleManager_SetDialogueSubtitlesEnabled(void *o, bool b);
extern void SubtitleManager_SetGeneralSubtitlesEnabled(void *o, bool b);

extern BSInputDeviceManager *BSTSingletonSDMBase_pinstanceS_BSInputDeviceManager;
extern PlayerCharacter *pPlayer_2;
extern BGSGrassManager *BSTSingletonSDMBase_pinstanceS_BGSGrassManager;
extern void *BSTSingletonSDMBase_pinstanceS_SubtitleManager;
extern bool bGamepadEnable_G_uValue_str;

extern SettingT<INIPrefSettingCollection> bInvertYValues_G;
extern SettingT<INIPrefSettingCollection> fGamepadHeadingSensitivity_G;
extern SettingT<INIPrefSettingCollection> fMouseHeadingSensitivity_G;
extern SettingT<INIPrefSettingCollection> bGamePadRumble_G;
extern SettingT<INIPrefSettingCollection> bShowFloatingQuestMarkers;
extern SettingT<INIPrefSettingCollection> bSaveOnRest;
extern SettingT<INIPrefSettingCollection> bSaveOnWait;
extern SettingT<INIPrefSettingCollection> bSaveOnTravel;
extern SettingT<INIPrefSettingCollection> fAutosaveEveryXMins;
extern SettingT<INIPrefSettingCollection> bSaveOnPause;
extern SettingT<INIPrefSettingCollection> bPipboyCompanionEnabled;
extern SettingT<INIPrefSettingCollection> fHUDOpacity;
extern SettingT<INIPrefSettingCollection> iHUDColorR;
extern SettingT<INIPrefSettingCollection> iHUDColorG;
extern SettingT<INIPrefSettingCollection> iHUDColorB;
extern SettingT<INIPrefSettingCollection> fModMenuEffectColorR;
extern SettingT<INIPrefSettingCollection> fModMenuEffectColorG;
extern SettingT<INIPrefSettingCollection> fModMenuEffectColorB;
extern SettingT<INIPrefSettingCollection> fModMenuEffectHighlightColorR;
extern SettingT<INIPrefSettingCollection> fModMenuEffectHighlightColorG;
extern SettingT<INIPrefSettingCollection> fModMenuEffectHighlightColorB;
extern SettingT<INIPrefSettingCollection> fPipboyEffectColorR;
extern SettingT<INIPrefSettingCollection> fPipboyEffectColorG;
extern SettingT<INIPrefSettingCollection> fPipboyEffectColorB;
extern SettingT<INIPrefSettingCollection> fLODFadeOutMultActors;
extern SettingT<INIPrefSettingCollection> fLODFadeOutMultItems;
extern SettingT<INIPrefSettingCollection> fLODFadeOutMultObjects;
extern SettingT<INIPrefSettingCollection> fMeshLODFadeScalar;
extern SettingT<INIPrefSettingCollection> fGrassStartFadeDistance;
extern SettingT<INIPrefSettingCollection> bCrosshairEnabled;
extern SettingT<INIPrefSettingCollection> bDialogueCameraEnable;
extern float fGamepadHeadingSensitivityMax_uValue_str, fGamepadHeadingSensitivityMin_uValue_str, fMouseHeadingSensitivityMax_uValue_str, fMouseHeadingSensitivityMin_uValue_str;
extern float fActorLODMax_uValue_str, fActorLODMin_uValue_str, fItemLODMax_uValue_str, fItemLODMin_uValue_str;
extern float fObjectLODMax_uValue_str, fObjectLODMin_uValue_str, fMeshLODFadeScalarMax_uValue_str, fMeshLODFadeScalarMin_uValue_str;
extern float fGrassMaxStartFadeDistance_uValue_str, fGrassMinStartFadeDistance_uValue_str, fGrassStartFadeDistance_uValue_str;
extern float fLODFadeOutMultActors_uValue_str, fLODFadeOutMultItems_uValue_str, fLODFadeOutMultObjects_uValue_str, fMeshLODFadeScalar_uValue_str;
extern float fModMenuEffectColorR_uValue_str, fModMenuEffectHighlightColorR_uValue_str, fModMenuEffectColorG_uValue_str, fModMenuEffectHighlightColorG_uValue_str, fModMenuEffectColorB_uValue_str, fModMenuEffectHighlightColorB_uValue_str;
extern float fPipboyEffectColorR_uValue_str, fPipboyEffectColorG_uValue_str, fPipboyEffectColorB_uValue_str;
extern float fHUDOpacity_uValue_str, fGamepadHeadingSensitivity_G_uValue_str, fMouseHeadingSensitivity_G_uValue_str, fAutosaveEveryXMins_uValue_str;
extern int iHUDColorR_uValue_str, iHUDColorG_uValue_str, iHUDColorB_uValue_str;
extern bool bInvertYValues_G_uValue_str, bGamePadRumble_G_uValue_str, bShowFloatingQuestMarkers_uValue_str, bSaveOnRest_uValue_str, bSaveOnWait_uValue_str, bSaveOnTravel_uValue_str, bSaveOnPause_uValue_str, bPipboyCompanionEnabled_uValue_str, bCrosshairEnabled_uValue_str, bDialogueCameraEnable_uValue_str;

class GameMenuBase { public: virtual ~GameMenuBase(); char base[0x1f0]; };
class StartMenuBase : public GameMenuBase {
public:
    DifficultyLevel CurrentDisplayDifficultyLevel;
    bool difficultyEngaged;
protected:
    void OnSettingsValueChange(unsigned int auiSettingID, double adNewValue);
};

// src: PC_PDB_2019 0x140bc3910
void StartMenuBase::OnSettingsValueChange(unsigned int auiSettingID, double adNewValue) {
    switch (auiSettingID) {
    case 1:
        { bool b = adNewValue == 1.0; bInvertYValues_G_uValue_str = b; }
        SettingHandlerMap::SettingUpdated(bInvertYValues_G);
        break;
    case 2: {
        if (BSInputDeviceManager_IsGamepadConnected(BSTSingletonSDMBase_pinstanceS_BSInputDeviceManager)) {
            fGamepadHeadingSensitivity_G_uValue_str = (fGamepadHeadingSensitivityMax_uValue_str - fGamepadHeadingSensitivityMin_uValue_str) * (float)adNewValue + fGamepadHeadingSensitivityMin_uValue_str;
            SettingHandlerMap::SettingUpdated(fGamepadHeadingSensitivity_G);
        } else {
            fMouseHeadingSensitivity_G_uValue_str = (fMouseHeadingSensitivityMax_uValue_str - fMouseHeadingSensitivityMin_uValue_str) * (float)adNewValue + fMouseHeadingSensitivityMin_uValue_str;
            SettingHandlerMap::SettingUpdated(fMouseHeadingSensitivity_G);
        }
        break;
    }
    case 3:
        { bool b = adNewValue == 1.0; bGamePadRumble_G_uValue_str = b; }
        SettingHandlerMap::SettingUpdated(bGamePadRumble_G);
        if (bGamepadEnable_G_uValue_str && bGamePadRumble_G_uValue_str) Rumble::SetRumble(true);
        else Rumble::SetRumble(false);
        break;
    case 4: {
        bool b = adNewValue == 1.0;
        BSInputDeviceManager *m = BSTSingletonSDMBase_pinstanceS_BSInputDeviceManager;
        m->bGamepadFlagA = b;
        m->bGamepadFlagB = true;
        if (adNewValue == 1.0) Rumble::SetRumble(bGamePadRumble_G_uValue_str);
        else Rumble::SetRumble(false);
        break;
    }
    case 0:
        CurrentDisplayDifficultyLevel = pPlayer_2->ConstrainDifficultyLevel((DifficultyLevel)(int)adNewValue);
        if (!difficultyEngaged) difficultyEngaged = true;
        break;
    case 18:
        { bool b = adNewValue == 1.0; bShowFloatingQuestMarkers_uValue_str = b; }
        SettingHandlerMap::SettingUpdated(bShowFloatingQuestMarkers);
        break;
    case 19:
        nsHUDActiveEffects_UpdateSetting((long long)adNewValue);
        break;
    case 5:
        { bool b = adNewValue == 1.0; bSaveOnRest_uValue_str = b; }
        SettingHandlerMap::SettingUpdated(bSaveOnRest);
        break;
    case 6:
        { bool b = adNewValue == 1.0; bSaveOnWait_uValue_str = b; }
        SettingHandlerMap::SettingUpdated(bSaveOnWait);
        break;
    case 7:
        { bool b = adNewValue == 1.0; bSaveOnTravel_uValue_str = b; }
        SettingHandlerMap::SettingUpdated(bSaveOnTravel);
        break;
    case 8:
        if (adNewValue == 0.0) fAutosaveEveryXMins_uValue_str = 5.0f;
        else if (adNewValue == 1.0) fAutosaveEveryXMins_uValue_str = 10.0f;
        else if (adNewValue == 2.0) fAutosaveEveryXMins_uValue_str = 15.0f;
        else if (adNewValue == 3.0) fAutosaveEveryXMins_uValue_str = 30.0f;
        else if (adNewValue == 4.0) fAutosaveEveryXMins_uValue_str = 45.0f;
        else if (adNewValue == 5.0) fAutosaveEveryXMins_uValue_str = 60.0f;
        else goto skip8;
        SettingHandlerMap::SettingUpdated(fAutosaveEveryXMins);
    skip8:
        bSaveOnPause_uValue_str = adNewValue < 6.0;
        SettingHandlerMap::SettingUpdated(bSaveOnPause);
        break;
    case 9:
        { bool b = adNewValue == 1.0; bPipboyCompanionEnabled_uValue_str = b; }
        SettingHandlerMap::SettingUpdated(bPipboyCompanionEnabled);
        break;
    case 20:
        fHUDOpacity_uValue_str = (float)adNewValue;
        SettingHandlerMap::SettingUpdated(fHUDOpacity);
        SendHUDMessage::UpdateHUDOpacity();
        break;
    case 21: {
        double v = adNewValue;
        if (v > 1.0) v = 1.0;
        else if (v < 0.005) v = 0.005;
        iHUDColorR_uValue_str = (int)(v * 255.0);
        SettingHandlerMap::SettingUpdated(iHUDColorR);
        fModMenuEffectColorR_uValue_str = (float)v;
        SettingHandlerMap::SettingUpdated(fModMenuEffectColorR);
        fModMenuEffectHighlightColorR_uValue_str = (float)v;
        SettingHandlerMap::SettingUpdated(fModMenuEffectHighlightColorR);
        break;
    }
    case 22: {
        double v = adNewValue;
        if (v > 1.0) v = 1.0;
        else if (v < 0.005) v = 0.005;
        iHUDColorG_uValue_str = (int)(v * 255.0);
        SettingHandlerMap::SettingUpdated(iHUDColorG);
        fModMenuEffectColorG_uValue_str = (float)v;
        SettingHandlerMap::SettingUpdated(fModMenuEffectColorG);
        fModMenuEffectHighlightColorG_uValue_str = (float)v;
        SettingHandlerMap::SettingUpdated(fModMenuEffectHighlightColorG);
        break;
    }
    case 23: {
        double v = adNewValue;
        if (v > 1.0) v = 1.0;
        else if (v < 0.005) v = 0.005;
        iHUDColorB_uValue_str = (int)(v * 255.0);
        SettingHandlerMap::SettingUpdated(iHUDColorB);
        fModMenuEffectColorB_uValue_str = (float)v;
        SettingHandlerMap::SettingUpdated(fModMenuEffectColorB);
        fModMenuEffectHighlightColorB_uValue_str = (float)v;
        SettingHandlerMap::SettingUpdated(fModMenuEffectHighlightColorB);
        break;
    }
    case 24: {
        double v = adNewValue;
        if (v > 1.0) v = 1.0;
        else if (v < 0.005) v = 0.005;
        fPipboyEffectColorR_uValue_str = (float)v;
        SettingHandlerMap::SettingUpdated(fPipboyEffectColorR);
        break;
    }
    case 25: {
        double v = adNewValue;
        if (v > 1.0) v = 1.0;
        else if (v < 0.005) v = 0.005;
        fPipboyEffectColorG_uValue_str = (float)v;
        SettingHandlerMap::SettingUpdated(fPipboyEffectColorG);
        break;
    }
    case 26: {
        double v = adNewValue;
        if (v > 1.0) v = 1.0;
        else if (v < 0.005) v = 0.005;
        fPipboyEffectColorB_uValue_str = (float)v;
        SettingHandlerMap::SettingUpdated(fPipboyEffectColorB);
        break;
    }
    case 10:
        fLODFadeOutMultActors_uValue_str = (fActorLODMax_uValue_str - fActorLODMin_uValue_str) * (float)adNewValue + fActorLODMin_uValue_str;
        SettingHandlerMap::SettingUpdated(fLODFadeOutMultActors);
        TES::InitFadeOutMultipliers();
        break;
    case 11:
        fLODFadeOutMultItems_uValue_str = (fItemLODMax_uValue_str - fItemLODMin_uValue_str) * (float)adNewValue + fItemLODMin_uValue_str;
        SettingHandlerMap::SettingUpdated(fLODFadeOutMultItems);
        TES::InitFadeOutMultipliers();
        break;
    case 12: {
        float f = (float)adNewValue;
        fLODFadeOutMultObjects_uValue_str = (fObjectLODMax_uValue_str - fObjectLODMin_uValue_str) * f + fObjectLODMin_uValue_str;
        SettingHandlerMap::SettingUpdated(fLODFadeOutMultObjects);
        TES::InitFadeOutMultipliers();
        fMeshLODFadeScalar_uValue_str = (fMeshLODFadeScalarMax_uValue_str - fMeshLODFadeScalarMin_uValue_str) * f + fMeshLODFadeScalarMin_uValue_str;
        SettingHandlerMap::SettingUpdated(fMeshLODFadeScalar);
        UpdateMeshLODFadeSettings();
        break;
    }
    case 13:
        fGrassStartFadeDistance_uValue_str = (fGrassMaxStartFadeDistance_uValue_str - fGrassMinStartFadeDistance_uValue_str) * (float)adNewValue + fGrassMinStartFadeDistance_uValue_str;
        SettingHandlerMap::SettingUpdated(fGrassStartFadeDistance);
        BSTSingletonSDMBase_pinstanceS_BGSGrassManager->UpdateGrassRadius();
        break;
    case 14:
        { bool b = adNewValue == 1.0; bCrosshairEnabled_uValue_str = b; }
        SettingHandlerMap::SettingUpdated(bCrosshairEnabled);
        break;
    case 15:
        { bool b = adNewValue == 1.0; bDialogueCameraEnable_uValue_str = b; }
        SettingHandlerMap::SettingUpdated(bDialogueCameraEnable);
        break;
    case 16:
        SubtitleManager_SetDialogueSubtitlesEnabled(BSTSingletonSDMBase_pinstanceS_SubtitleManager, adNewValue == 1.0);
        break;
    case 17:
        SubtitleManager_SetGeneralSubtitlesEnabled(BSTSingletonSDMBase_pinstanceS_SubtitleManager, adNewValue == 1.0);
        break;
    case 27: {
        float vol = BSAudioUtil::AudioSliderToVolume((float)adNewValue);
        ((BSAudioManager *)&BSAudioManager_QInstance())->SetMasterVolume(vol);
        TESAudio::QMasterAudioVolumeSetting().uValue.f = vol;
        break;
    }
    default: {
        TESForm *form = TESForm::GetFormByNumericID(auiSettingID);
        if (form && form->formType == 0x86) {
            BSSoundCategoryHandle catHandle;
            BSSoundCategoryHandle_ctor(&catHandle, (BSISoundCategory *)form->category);
            catHandle.SetVolume(BSAudioUtil::AudioSliderToVolume((float)adNewValue));
        }
        break;
    }
    }
}
}   // namespace ns_StartMenuBase_OnSettingsValueChange
