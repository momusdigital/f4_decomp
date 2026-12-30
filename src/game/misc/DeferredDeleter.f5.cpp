// Functions of game/misc/DeferredDeleter in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142a9f0f0  game/misc/DeferredDeleter.cpp:37
// src: PC_PDB_2019 0x142a9f0f0: fDDUpdateBudgetMS. One definition, two functions: its dynamic initializer 0x142a9f0f0 and its atexit
// destructor 0x142bd9670.
SettingT<INISettingCollection> fDDUpdateBudgetMS("fUpdateBudgetMS:DeferredDeleter", 1.0f);
