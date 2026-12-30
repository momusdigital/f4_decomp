// Functions of game/interface/menus/WorkbenchMenuBase in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142a8d880  game/interface/menus/WorkbenchMenuBase.cpp:55
// src: PC_PDB_2019 0x142a8d880: fExamine3DScreenPositionX. One definition, two functions: its dynamic initializer 0x142a8d880 and its atexit
// destructor 0x142bd1c40.
SettingT<INISettingCollection> fExamine3DScreenPositionX("fExamine3DScreenPositionX:Interface", 0.5f);

// @f4 0x142a8d8f0  game/interface/menus/WorkbenchMenuBase.cpp:56
// src: PC_PDB_2019 0x142a8d8f0: fExamine3DScreenPositionY. One definition, two functions: its dynamic initializer 0x142a8d8f0 and its atexit
// destructor 0x142bd1c80.
SettingT<INISettingCollection> fExamine3DScreenPositionY("fExamine3DScreenPositionY:Interface", 0.35f);

// @f4 0x142a8d960  game/interface/menus/WorkbenchMenuBase.cpp:57
// src: PC_PDB_2019 0x142a8d960: fExamineAnimTime. One definition, two functions: its dynamic initializer 0x142a8d960 and its atexit
// destructor 0x142bd1cc0.
SettingT<INISettingCollection> fExamineAnimTime("fExamineAnimTime:Interface", 128.0f);

// @f4 0x142a8da30  game/interface/menus/WorkbenchMenuBase.cpp:58
// src: PC_PDB_2019 0x142a8da30: fWorkbenchItemScreenScale. One definition, two functions: its dynamic initializer 0x142a8da30 and its atexit
// destructor 0x142bd1d00.
SettingT<INISettingCollection> fWorkbenchItemScreenScale("fWorkbenchItemScreenScale:Interface", 1.5f);
