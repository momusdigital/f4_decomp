// Functions of game/interface/MenuControls in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142ace570  game/interface/MenuControls.cpp:68
// src: PC_PDB_2019 0x142ace570: fFavoritesGamepadDelay. One definition, two functions: its dynamic initializer 0x142ace570 and its atexit
// destructor 0x142bf5090.
SettingT<INISettingCollection> fFavoritesGamepadDelay("fFavoritesGamepadDelay:Controls", 0.3f);

// @f4 0x142ace5e0  game/interface/MenuControls.cpp:63
// src: PC_PDB_2019 0x142ace5e0: fKeyboardRepeatDelay_G. One definition, two functions: its dynamic initializer 0x142ace5e0 and its atexit
// destructor 0x142bf50d0.
SettingT<INISettingCollection> fKeyboardRepeatDelay_G("fKeyboardRepeatDelay:Controls", 0.3f);

// @f4 0x142ace650  game/interface/MenuControls.cpp:64
// src: PC_PDB_2019 0x142ace650: fKeyboardRepeatRate_G. One definition, two functions: its dynamic initializer 0x142ace650 and its atexit
// destructor 0x142bf5110.
SettingT<INISettingCollection> fKeyboardRepeatRate_G("fKeyboardRepeatRate:Controls", 0.05f);

// @f4 0x142ace700  game/interface/MenuControls.cpp:67
// src: PC_PDB_2019 0x142ace700: fPermitPipboyInvocationTimer. One definition, two functions: its dynamic initializer 0x142ace700 and its atexit
// destructor 0x142bf5150.
SettingT<INISettingCollection> fPermitPipboyInvocationTimer("fPipboyZoomDelay:Controls", 0.18f);

// @f4 0x142ace770  game/interface/MenuControls.cpp:66
// src: PC_PDB_2019 0x142ace770: fPipboyLightDelay. One definition, two functions: its dynamic initializer 0x142ace770 and its atexit
// destructor 0x142bf5190.
SettingT<INISettingCollection> fPipboyLightDelay("fPipboyLightDelay:Controls", 0.3f);
