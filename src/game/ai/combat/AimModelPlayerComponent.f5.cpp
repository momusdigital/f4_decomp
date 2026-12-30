// Functions of game/ai/combat/AimModelPlayerComponent in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142a70bc0  game/ai/combat/AimModelPlayerComponent.cpp:24
// src: PC_PDB_2019 0x142a70bc0: fAimModelPlayerSnapCapsuleRadius. One definition, two functions: its dynamic initializer 0x142a70bc0 and its atexit
// destructor 0x142bc4bd0.
SettingT<INISettingCollection> fAimModelPlayerSnapCapsuleRadius("fAimModelPlayerSnapCapsuleRadius:Combat", 85.0f);

// @f4 0x142a70c30  game/ai/combat/AimModelPlayerComponent.cpp:30
// src: PC_PDB_2019 0x142a70c30: fAimModelPlayerSnapHeightPercent. One definition, two functions: its dynamic initializer 0x142a70c30 and its atexit
// destructor 0x142bc4c10.
SettingT<INISettingCollection> fAimModelPlayerSnapHeightPercent("fAimModelPlayerSnapHeightPercent:Combat", 0.7f);

// @f4 0x142a70ca0  game/ai/combat/AimModelPlayerComponent.cpp:27
// src: PC_PDB_2019 0x142a70ca0: fAimModelPlayerSnapMaxDist. One definition, two functions: its dynamic initializer 0x142a70ca0 and its atexit
// destructor 0x142bc4c50.
SettingT<INISettingCollection> fAimModelPlayerSnapMaxDist("fAimModelPlayerSnapMaxDist:Combat", 2000.0f);

// @f4 0x142a70d10  game/ai/combat/AimModelPlayerComponent.cpp:36
// src: PC_PDB_2019 0x142a70d10: fAimModelPlayerSnapSpeedDeg. One definition, two functions: its dynamic initializer 0x142a70d10 and its atexit
// destructor 0x142bc4c90.
SettingT<INISettingCollection> fAimModelPlayerSnapSpeedDeg("fAimModelPlayerSnapSpeedDeg:Combat", 80.0f);

// @f4 0x142a70d80  game/ai/combat/AimModelPlayerComponent.cpp:33
// src: PC_PDB_2019 0x142a70d80: fAimModelPlayerSnapTimeSec. One definition, two functions: its dynamic initializer 0x142a70d80 and its atexit
// destructor 0x142bc4cd0.
SettingT<INISettingCollection> fAimModelPlayerSnapTimeSec("fAimModelPlayerSnapTimeSec:Combat", 0.4f);
