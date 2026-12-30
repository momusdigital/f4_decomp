// Functions of game/interface/FlatScreenModel in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142a778a0  game/interface/FlatScreenModel.cpp:25
// src: PC_PDB_2019 0x142a778a0: fUIFlatModel_TranslateX. One definition, two functions: its dynamic initializer 0x142a778a0 and its atexit
// destructor 0x142bc7b70.
SettingT<INISettingCollection> fUIFlatModel_TranslateX("fUIFlatModel_TranslateX:Interface", 0.0f);

// @f4 0x142a77910  game/interface/FlatScreenModel.cpp:26
// src: PC_PDB_2019 0x142a77910: fUIFlatModel_TranslateY. One definition, two functions: its dynamic initializer 0x142a77910 and its atexit
// destructor 0x142bc7bb0.
SettingT<INISettingCollection> fUIFlatModel_TranslateY("fUIFlatModel_TranslateY:Interface", 350.0f);

// @f4 0x142a77980  game/interface/FlatScreenModel.cpp:27
// src: PC_PDB_2019 0x142a77980: fUIFlatModel_TranslateZ. One definition, two functions: its dynamic initializer 0x142a77980 and its atexit
// destructor 0x142bc7bf0.
SettingT<INISettingCollection> fUIFlatModel_TranslateZ("fUIFlatModel_TranslateZ:Interface", 0.0f);
