// Functions of game/interface/PipboyRadioController in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142a92c20  game/interface/PipboyRadioController.cpp:20
// src: PC_PDB_2019 0x142a92c20: fRadioStaticBurstFreq. One definition, two functions: its dynamic initializer 0x142a92c20 and its atexit
// destructor 0x142bd4010.
SettingT<INISettingCollection> fRadioStaticBurstFreq("fRadioStaticBurstFreq:Pipboy", 0.05f);

// @f4 0x142a92c90  game/interface/PipboyRadioController.cpp:21
// src: PC_PDB_2019 0x142a92c90: fRadioStationChaseSpeed. One definition, two functions: its dynamic initializer 0x142a92c90 and its atexit
// destructor 0x142bd4050.
SettingT<INISettingCollection> fRadioStationChaseSpeed("fRadioStationChaseSpeed:Pipboy", 1.0f);
