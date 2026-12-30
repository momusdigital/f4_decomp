// Functions of game/interface/menus/BookMenu in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142ac6680  game/interface/menus/BookMenu.cpp:65
// src: PC_PDB_2019 0x142ac6680: fBookDistance. One definition, two functions: its dynamic initializer 0x142ac6680 and its atexit
// destructor 0x142bf04f0.
SettingT<INISettingCollection> fBookDistance("fBookDistance:Interface", 110.0f);

// @f4 0x142ac66f0  game/interface/menus/BookMenu.cpp:73
// src: PC_PDB_2019 0x142ac66f0: fBookMenuLightDiffuseX. One definition, two functions: its dynamic initializer 0x142ac66f0 and its atexit
// destructor 0x142bf0530.
SettingT<INISettingCollection> fBookMenuLightDiffuseX("fBookMenuLightDiffuseX:Interface", 1.0f);

// @f4 0x142ac6760  game/interface/menus/BookMenu.cpp:74
// src: PC_PDB_2019 0x142ac6760: fBookMenuLightDiffuseY. One definition, two functions: its dynamic initializer 0x142ac6760 and its atexit
// destructor 0x142bf0570.
SettingT<INISettingCollection> fBookMenuLightDiffuseY("fBookMenuLightDiffuseY:Interface", 1.0f);

// @f4 0x142ac67d0  game/interface/menus/BookMenu.cpp:75
// src: PC_PDB_2019 0x142ac67d0: fBookMenuLightDiffuseZ. One definition, two functions: its dynamic initializer 0x142ac67d0 and its atexit
// destructor 0x142bf05b0.
SettingT<INISettingCollection> fBookMenuLightDiffuseZ("fBookMenuLightDiffuseZ:Interface", 1.0f);

// @f4 0x142ac68b0  game/interface/menus/BookMenu.cpp:70
// src: PC_PDB_2019 0x142ac68b0: fBookMenuLightPosX. One definition, two functions: its dynamic initializer 0x142ac68b0 and its atexit
// destructor 0x142bf0630.
SettingT<INISettingCollection> fBookMenuLightPosX("fBookMenuLightPosX:Interface", 0.0f);

// @f4 0x142ac6920  game/interface/menus/BookMenu.cpp:71
// src: PC_PDB_2019 0x142ac6920: fBookMenuLightPosY. One definition, two functions: its dynamic initializer 0x142ac6920 and its atexit
// destructor 0x142bf0670.
SettingT<INISettingCollection> fBookMenuLightPosY("fBookMenuLightPosY:Interface", 0.0f);

// @f4 0x142ac6990  game/interface/menus/BookMenu.cpp:72
// src: PC_PDB_2019 0x142ac6990: fBookMenuLightPosZ. One definition, two functions: its dynamic initializer 0x142ac6990 and its atexit
// destructor 0x142bf06b0.
SettingT<INISettingCollection> fBookMenuLightPosZ("fBookMenuLightPosZ:Interface", 80.0f);

// @f4 0x142ac6a00  game/interface/menus/BookMenu.cpp:76
// src: PC_PDB_2019 0x142ac6a00: fBookMenuLightSpecularX. One definition, two functions: its dynamic initializer 0x142ac6a00 and its atexit
// destructor 0x142bf06f0.
SettingT<INISettingCollection> fBookMenuLightSpecularX("fBookMenuLightSpecularX:Interface", 650.0f);

// @f4 0x142ac6a70  game/interface/menus/BookMenu.cpp:77
// src: PC_PDB_2019 0x142ac6a70: fBookMenuLightSpecularY. One definition, two functions: its dynamic initializer 0x142ac6a70 and its atexit
// destructor 0x142bf0730.
SettingT<INISettingCollection> fBookMenuLightSpecularY("fBookMenuLightSpecularY:Interface", 0.0f);

// @f4 0x142ac6ae0  game/interface/menus/BookMenu.cpp:78
// src: PC_PDB_2019 0x142ac6ae0: fBookMenuLightSpecularZ. One definition, two functions: its dynamic initializer 0x142ac6ae0 and its atexit
// destructor 0x142bf0770.
SettingT<INISettingCollection> fBookMenuLightSpecularZ("fBookMenuLightSpecularZ:Interface", 0.0f);

// @f4 0x142ac6b50  game/interface/menus/BookMenu.cpp:67
// src: PC_PDB_2019 0x142ac6b50: fBookOpenTime. One definition, two functions: its dynamic initializer 0x142ac6b50 and its atexit
// destructor 0x142bf07b0.
SettingT<INISettingCollection> fBookOpenTime("fBookOpenTime:Interface", 1000.0f);

// @f4 0x142ac6bc0  game/interface/menus/BookMenu.cpp:63
// src: PC_PDB_2019 0x142ac6bc0: fBookPosHeightPercentage. One definition, two functions: its dynamic initializer 0x142ac6bc0 and its atexit
// destructor 0x142bf07f0.
SettingT<INISettingCollection> fBookPosHeightPercentage("fBookPosHeightPercentage:Interface", 0.5f);

// @f4 0x142ac6ca0  game/interface/menus/BookMenu.cpp:68
// src: PC_PDB_2019 0x142ac6ca0: fBookXRotation. One definition, two functions: its dynamic initializer 0x142ac6ca0 and its atexit
// destructor 0x142bf0870.
SettingT<INISettingCollection> fBookXRotation("fBookXRotation:Interface", -25.0f);

// @f4 0x142ac6d30  game/interface/menus/BookMenu.cpp:66
// src: PC_PDB_2019 0x142ac6d30: fNoteDistance. One definition, two functions: its dynamic initializer 0x142ac6d30 and its atexit
// destructor 0x142bf08b0.
SettingT<INISettingCollection> fNoteDistance("fNoteDistance:Interface", 36.0f);
