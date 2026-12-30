// Functions of bsmenu/MenuCursor in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142b15aa0  bsmenu/MenuCursor.cpp:27
namespace ns_init_iGamepadCursorMouseOverride {
// src: PC_PDB_2019 0x142b15aa0: iGamepadCursorMouseOverride. One definition, two functions: its dynamic initializer 0x142b15aa0 and its atexit
// destructor 0x142c01520.
SettingT<INISettingCollection> iGamepadCursorMouseOverride("iGamepadCursorMouseOverride:Interface", 1);
}   // namespace ns_init_iGamepadCursorMouseOverride

// @f4 0x142c014a0
// src: PC_PDB_2019 0x142b159c0: fDefaultGamepadCursorSpeed_G. One definition, two functions: its dynamic initializer 0x142b159c0 and its atexit
// destructor 0x142c014a0.
SettingT<INISettingCollection> fDefaultGamepadCursorSpeed_G("fGamepadCursorSpeed:Interface", 1400.0f);

// @f4 0x142c014e0
// src: PC_PDB_2019 0x142b15a30: fGamepadCursorDeadzone. One definition, two functions: its dynamic initializer 0x142b15a30 and its atexit
// destructor 0x142c014e0.
SettingT<INISettingCollection> fGamepadCursorDeadzone("fGamepadCursorDeadzone:Interface", 0.07f);

// @f4 0x142c01520
// src: PC_PDB_2019 0x142b15aa0: iGamepadCursorMouseOverride. One definition, two functions: its dynamic initializer 0x142b15aa0 and its atexit
// destructor 0x142c01520.
SettingT<INISettingCollection> iGamepadCursorMouseOverride("iGamepadCursorMouseOverride:Interface", 1);
