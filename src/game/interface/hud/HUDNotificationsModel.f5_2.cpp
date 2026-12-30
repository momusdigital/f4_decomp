// Functions of game/interface/hud/HUDNotificationsModel in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142a7fe40  game/interface/hud/HUDNotificationsModel.cpp:62
// src: PC_PDB_2019 0x142a7fe40: fQuestFadePerSecond. One definition, two functions: its dynamic initializer 0x142a7fe40 and its atexit
// destructor 0x142bca3c0.
SettingT<INISettingCollection> fQuestFadePerSecond("fQuestFadePerSecond:Interface", 150.0f);

// @f4 0x142a7feb0  game/interface/hud/HUDNotificationsModel.cpp:67
// src: PC_PDB_2019 0x142a7feb0: fXPAnimSpeed. One definition, two functions: its dynamic initializer 0x142a7feb0 and its atexit
// destructor 0x142bca400.
SettingT<INISettingCollection> fXPAnimSpeed("fXPAnimSpeed:Interface", 0.0025f);
