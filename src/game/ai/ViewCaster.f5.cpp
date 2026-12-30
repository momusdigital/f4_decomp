// Functions of game/ai/ViewCaster in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142a74ca0  game/ai/ViewCaster.cpp:68
// src: PC_PDB_2019 0x142a74ca0: f3rdPersonCameraBoneHeightMult_G. One definition, two functions: its dynamic initializer 0x142a74ca0 and its atexit
// destructor 0x142bc6930.
SettingT<INISettingCollection> f3rdPersonCameraBoneHeightMult_G("f3rdPersonCameraBoneHeightMult:Interface", 3.0f);

// @f4 0x142a74d10  game/ai/ViewCaster.cpp:67
// src: PC_PDB_2019 0x142a74d10: f3rdPersonCameraPickBoost_G. One definition, two functions: its dynamic initializer 0x142a74d10 and its atexit
// destructor 0x142bc6970.
SettingT<INISettingCollection> f3rdPersonCameraPickBoost_G("f3rdPersonCameraPickBoost:Interface", 20.0f);

// @f4 0x142a74d80  game/ai/ViewCaster.cpp:65
// src: PC_PDB_2019 0x142a74d80: fActivatePickLength_G. One definition, two functions: its dynamic initializer 0x142a74d80 and its atexit
// destructor 0x142bc69b0.
SettingT<INISettingCollection> fActivatePickLength_G("fActivatePickLength:Interface", 180.0f);

// @f4 0x142a74df0  game/ai/ViewCaster.cpp:64
// src: PC_PDB_2019 0x142a74df0: fActivatePickRadius_G. One definition, two functions: its dynamic initializer 0x142a74df0 and its atexit
// destructor 0x142bc69f0.
SettingT<INISettingCollection> fActivatePickRadius_G("fActivatePickRadius:Interface", 16.0f);

// @f4 0x142a74e80  game/ai/ViewCaster.cpp:76
// src: PC_PDB_2019 0x142a74e80: fCommandActivatePickRadius_G. One definition, two functions: its dynamic initializer 0x142a74e80 and its atexit
// destructor 0x142bc6a30.
SettingT<INISettingCollection> fCommandActivatePickRadius_G("fCommandActivatePickRadius:Interface", 32.0f);

// @f4 0x142a750f0  game/ai/ViewCaster.cpp:1001
// src: PC_PDB_2019 0x142a750f0: fTeammateCommandMenuDegrees. One definition, two functions: its dynamic initializer 0x142a750f0 and its atexit
// destructor 0x142bc6b30.
SettingT<INISettingCollection> fTeammateCommandMenuDegrees("fTeammateCommandMenuDegrees:Combat", 16.0f);
