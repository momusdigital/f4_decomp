#include "f4_common.h"
#include "BSFaceGenAnimationData.h"
#include "Setting.h"

// The blink and lip sync game settings; their names are not in the symbol map. Their values are read as fBlinkDownTime_uValue_str,
// fBlinkUpTime_uValue_str, fBlinkDelayMin_uValue_str, fBlinkDelayMax_uValue_str and fBlendInTimeAtStartOfLine_uValue_str (fBlinkDownTime, fBlinkUpTime, fBlinkDelayMin,
// fBlinkDelayMax and the lip blend-in time, after the handlers below and the uses in 0x140668170 and 0x140667e50).
extern Setting fBlinkDownTime;
extern Setting fBlinkUpTime;
extern Setting fBlinkDelayMin;
extern Setting fBlinkDelayMax;
extern Setting fBlendInTimeAtStartOfLine;

namespace SettingHandlerMap {
    void InstallSettingHandler(Setting* apSetting, void (*apHandler)(const Setting&));   // 0x141c91bd0
}
void OnBlinkDelayChanged(const Setting& arSetting);   // 0x1406694e0
void OnBlinkDownTimeChanged(const Setting& arSetting);   // 0x140669560
void OnBlinkUpTimeChanged(const Setting& arSetting);   // 0x1406695e0
void OnBlendInTimeChanged(const Setting& arSetting);   // 0x140669660

// Installs the handlers that recompute the blink and lip sync timing when their settings change.
// src: PC_PDB_2019 (the name, as the callers' copies declare it); the handler names are the tree's definitions
void BSFaceGenAnimationData::InitSDM()
{
    SettingHandlerMap::InstallSettingHandler(&fBlinkDownTime, OnBlinkDownTimeChanged);
    SettingHandlerMap::InstallSettingHandler(&fBlinkUpTime, OnBlinkUpTimeChanged);
    SettingHandlerMap::InstallSettingHandler(&fBlendInTimeAtStartOfLine, OnBlendInTimeChanged);
    SettingHandlerMap::InstallSettingHandler(&fBlinkDelayMin, OnBlinkDelayChanged);
    SettingHandlerMap::InstallSettingHandler(&fBlinkDelayMax, OnBlinkDelayChanged);
}
