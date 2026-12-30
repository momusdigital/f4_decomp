#include "Setting.h"
#include <stdlib.h>
#include "SCRIPT_PARAMETER.h"
#include "TESObjectREFR.h"
#include "ScriptLocals.h"

class Script {
public:
  static bool ParseParameters(const SCRIPT_PARAMETER *, const char *,
                              unsigned &, TESObjectREFR *, TESObjectREFR *,
                              Script *, ScriptLocals *, ...);
  static bool SetINISettingFunction(const SCRIPT_PARAMETER *, const char *,
                                    TESObjectREFR *, TESObjectREFR *, Script *,
                                    ScriptLocals *, float &, unsigned &);
};
class ConsoleLog {
public:
  void PrintLine(const char *, ...);
};
class PlayerCamera {
public:
  char state[0x168];
  float fov;
  void ResetFOVToDefaults();
  bool InFirstPerson() const { return QCameraEquals(0); }

private:
  bool QCameraEquals(unsigned) const;
};
extern ConsoleLog *BSTSingletonSDMBase_pinstanceS_ConsoleLog;
extern PlayerCamera *BSTSingletonSDMBase_pinstanceS_PlayerCamera;
extern __declspec(thread) bool Script_m_bSystemOutput;
extern SettingT<INIPrefSettingCollection> iDifficultySetting_G;
extern SettingT<INISettingCollection> bStroud;
extern SettingT<INISettingCollection> BSSceneGraph_fDefaultWorldFOV, BSSceneGraph_fDefault1stPersonFOV;
template <class Collection> struct SettingLookup : SettingT<Collection> {
  static Setting *Find(const char *key) {
    SettingT<Collection>::InitCollection();
    return SettingT<Collection>::pCollection->GetPtr(key);
  }
};
extern Setting &Setting_operator_assign_char(Setting *, const char *);
enum Setting::SETTING_TYPE : int {
  kBoolean,
  kChar,
  kUnsignedChar,
  kInteger,
  kUnsigned,
  kFloat,
  kString,
  kRGB,
  kRGBA
};
namespace SettingHandlerMap {
void SettingUpdated(const Setting &);
}
// src: PC_PDB_2019 0x1404f1fa0
bool Script::SetINISettingFunction(const SCRIPT_PARAMETER *apParameters,
                                   const char *apCompiledParams,
                                   TESObjectREFR *apRefObject,
                                   TESObjectREFR *apContainer, Script *apScript,
                                   ScriptLocals *apScriptLocals,
                                   float &afReturnValue, unsigned &auiOffset) {
  char settingName[512], settingValue[512];
  if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject,
                       apContainer, apScript, apScriptLocals, settingName,
                       settingValue))
    return false;
  Setting *setting = SettingLookup<INISettingCollection>::Find(settingName);
  if (!setting) {
    setting = SettingLookup<INIPrefSettingCollection>::Find(settingName);
  }
  if (setting != &iDifficultySetting_G && setting != &bStroud && setting) {
    switch (Setting::DataType(setting->pKey)) {
    case Setting::kBoolean:
      setting->uValue.c = atoi(settingValue) != 0;
      SettingHandlerMap::SettingUpdated(*setting);
      if (Script_m_bSystemOutput)
        BSTSingletonSDMBase_pinstanceS_ConsoleLog->PrintLine("INISetting %s >> %i", settingName,
                                 setting->uValue.c != 0);
      break;
    case Setting::kInteger:
      setting->uValue.i = atoi(settingValue);
      SettingHandlerMap::SettingUpdated(*setting);
      if (Script_m_bSystemOutput)
        BSTSingletonSDMBase_pinstanceS_ConsoleLog->PrintLine("INISetting %s >> %i", settingName,
                                 setting->uValue.i);
      break;
    case Setting::kFloat:
      setting->uValue.f = static_cast<float>(atof(settingValue));
      SettingHandlerMap::SettingUpdated(*setting);
      if (Script_m_bSystemOutput)
        BSTSingletonSDMBase_pinstanceS_ConsoleLog->PrintLine("INISetting %s >> %.2f", settingName,
                                 setting->uValue.f);
      if (setting->pKey == BSSceneGraph_fDefaultWorldFOV.pKey ||
          setting->pKey == BSSceneGraph_fDefault1stPersonFOV.pKey) {
        BSTSingletonSDMBase_pinstanceS_PlayerCamera->ResetFOVToDefaults();
        if (BSTSingletonSDMBase_pinstanceS_PlayerCamera->InFirstPerson())
          BSTSingletonSDMBase_pinstanceS_PlayerCamera->fov = BSSceneGraph_fDefault1stPersonFOV.uValue.f;
        else
          BSTSingletonSDMBase_pinstanceS_PlayerCamera->fov = BSSceneGraph_fDefaultWorldFOV.uValue.f;
      }
      break;
    case Setting::kString:
      Setting_operator_assign_char(setting, settingValue);
      if (Script_m_bSystemOutput)
        BSTSingletonSDMBase_pinstanceS_ConsoleLog->PrintLine("INISetting %s >> '%s'", settingName,
                                 setting->uValue.str);
      break;
    case Setting::kRGB:
      setting->uValue.u = strtoul(settingValue, 0, 16) << 8;
      SettingHandlerMap::SettingUpdated(*setting);
      if (Script_m_bSystemOutput)
        BSTSingletonSDMBase_pinstanceS_ConsoleLog->PrintLine("INISetting %s >> %06x", settingName,
                                 setting->uValue.u >> 8);
      break;
    case Setting::kRGBA:
      setting->uValue.u = strtoul(settingValue, 0, 16);
      SettingHandlerMap::SettingUpdated(*setting);
      if (Script_m_bSystemOutput)
        BSTSingletonSDMBase_pinstanceS_ConsoleLog->PrintLine("INISetting %s >> %08x", settingName,
                                 setting->uValue.u);
      break;
    case Setting::kUnsigned: {
      int value = atoi(settingValue);
      if (value < 0)
        BSTSingletonSDMBase_pinstanceS_ConsoleLog->PrintLine("INISetting %s >> Invalid Value", settingName);
      else {
        setting->uValue.u = value;
        SettingHandlerMap::SettingUpdated(*setting);
      }
      if (Script_m_bSystemOutput)
        BSTSingletonSDMBase_pinstanceS_ConsoleLog->PrintLine("INISetting %s >> %u", settingName,
                                 setting->uValue.u);
      break;
    }
    default:
      BSTSingletonSDMBase_pinstanceS_ConsoleLog->PrintLine("INISetting %s >> UNKNOWN TYPE", settingName);
    }
  } else {
    BSTSingletonSDMBase_pinstanceS_ConsoleLog->PrintLine("INISetting %s >> NOT FOUND", settingName);
  }
  return true;
}
