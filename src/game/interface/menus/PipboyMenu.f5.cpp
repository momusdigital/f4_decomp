// Functions of game/interface/menus/PipboyMenu in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142a88420  game/interface/menus/PipboyMenu.cpp:58
// src: PC_PDB_2019 0x142a88420: fGamepadCursorSpeedPipboy_G. One definition, two functions: its dynamic initializer 0x142a88420 and its atexit
// destructor 0x142bcf1d0.
SettingT<INISettingCollection> fGamepadCursorSpeedPipboy_G("fGamepadCursorSpeed:Pipboy", 500.0f);

// @f4 0x142a884b0  game/interface/menus/PipboyMenu.cpp:1196
// src: PC_PDB_2019 0x142a884b0: fPipboyDeadZone. One definition, two functions: its dynamic initializer 0x142a884b0 and its atexit
// destructor 0x142bcf210.
SettingT<INISettingCollection> fPipboyDeadZone("fPipboyDeadZone:Interface", 0.85f);

// @f4 0x142a88520  game/interface/menus/PipboyMenu.cpp:67
// src: PC_PDB_2019 0x142a88520: fPipboyItemRotateSpeed. One definition, two functions: its dynamic initializer 0x142a88520 and its atexit
// destructor 0x142bcf250.
SettingT<INISettingCollection> fPipboyItemRotateSpeed("fPipboyItemRotateSpeed", 0.5f);
