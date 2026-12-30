// Functions of bshavok/bhkWorld in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142af7720  bshavok/bhkWorld.cpp:105
// src: PC_PDB_2019 0x142af7720: fHavokWindMultiplier. One definition, two functions: its dynamic initializer 0x142af7720 and its atexit
// destructor 0x142bffdb0.
SettingT<INISettingCollection> fHavokWindMultiplier("fHavokWindMultiplier:HAVOK", 1500.0f);

// @f4 0x142af7790  bshavok/bhkWorld.cpp:754
// src: PC_PDB_2019 0x142af7790: fMaxRandomDelay. One definition, two functions: its dynamic initializer 0x142af7790 and its atexit
// destructor 0x142bffdf0.
SettingT<INISettingCollection> fMaxRandomDelay("fMaxRandomDelay:HAVOK", -1.0f);

// @f4 0x142af7800  bshavok/bhkWorld.cpp:751
// src: PC_PDB_2019 0x142af7800: fMaxWindActionTimingDifference. One definition, two functions: its dynamic initializer 0x142af7800 and its atexit
// destructor 0x142bffe30.
SettingT<INISettingCollection> fMaxWindActionTimingDifference("fMaxWindActionTimingDifference:HAVOK", 0.8f);
