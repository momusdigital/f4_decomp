// Functions of game/savegame/BGSSaveLoadManager in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142a9d460  game/savegame/BGSSaveLoadManager.cpp:172
// src: PC_PDB_2019 0x142a9d460: fAutosaveEveryXMins. One definition, two functions: its dynamic initializer 0x142a9d460 and its atexit
// destructor 0x142bd8790.
SettingT<INIPrefSettingCollection> fAutosaveEveryXMins("fAutosaveEveryXMins:SaveGame", 10.0f);

// @f4 0x142a9d510  game/savegame/BGSSaveLoadManager.cpp:171
// src: PC_PDB_2019 0x142a9d510: fSaveGameFadeInDuration. One definition, two functions: its dynamic initializer 0x142a9d510 and its atexit
// destructor 0x142bd87d0.
SettingT<INISettingCollection> fSaveGameFadeInDuration("fSaveGameFadeInDuration:SaveGame", -1.0f);
