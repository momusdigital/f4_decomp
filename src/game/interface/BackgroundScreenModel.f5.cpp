// Functions of game/interface/BackgroundScreenModel in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142a75550  game/interface/BackgroundScreenModel.cpp:19
// src: PC_PDB_2019 0x142a75550: fUIBackgroundModel_TranslateX. One definition, two functions: its dynamic initializer 0x142a75550 and its atexit
// destructor 0x142bc6cd0.
SettingT<INISettingCollection> fUIBackgroundModel_TranslateX("fUIBackgroundModel_TranslateX:Interface", 0.0f);

// @f4 0x142a755c0  game/interface/BackgroundScreenModel.cpp:20
// src: PC_PDB_2019 0x142a755c0: fUIBackgroundModel_TranslateY. One definition, two functions: its dynamic initializer 0x142a755c0 and its atexit
// destructor 0x142bc6d10.
SettingT<INISettingCollection> fUIBackgroundModel_TranslateY("fUIBackgroundModel_TranslateY:Interface", 475.0f);

// @f4 0x142a75630  game/interface/BackgroundScreenModel.cpp:21
// src: PC_PDB_2019 0x142a75630: fUIBackgroundModel_TranslateZ. One definition, two functions: its dynamic initializer 0x142a75630 and its atexit
// destructor 0x142bc6d50.
SettingT<INISettingCollection> fUIBackgroundModel_TranslateZ("fUIBackgroundModel_TranslateZ:Interface", 0.0f);
