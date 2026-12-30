// Functions of shared/misc/VatsEffectControl in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x1429b8d60  shared/misc/VatsEffectControl.cpp:42
// src: PC_PDB_2019 0x1429b8d60: fVatsEffectBurstIntensity. One definition, two functions: its dynamic initializer 0x1429b8d60 and its atexit
// destructor 0x142b5e5c0.
SettingT<INISettingCollection> fVatsEffectBurstIntensity("fVatsEffectBurstIntensity:VATS", 1.5f);
