// Functions of game/interface/hud/HUDEvents in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142a79cc0  game/interface/hud/HUDEvents.cpp:22
namespace ns_init_uHUDMessageThrottleTimeMS {
// src: PC_PDB_2019 0x142a79cc0: uHUDMessageThrottleTimeMS. One definition, two functions: its dynamic initializer 0x142a79cc0 and its atexit
// destructor 0x142bc89b0.
SettingT<INISettingCollection> uHUDMessageThrottleTimeMS("uHUDMessageThrottleTimeMS:Interface", 5000u);
}   // namespace ns_init_uHUDMessageThrottleTimeMS

// @f4 0x142bc89b0
// src: PC_PDB_2019 0x142a79cc0: uHUDMessageThrottleTimeMS. One definition, two functions: its dynamic initializer 0x142a79cc0 and its atexit
// destructor 0x142bc89b0.
SettingT<INISettingCollection> uHUDMessageThrottleTimeMS("uHUDMessageThrottleTimeMS:Interface", 5000u);
