// Functions of shared/ai/ActionPoints in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142a54d60  shared/ai/ActionPoints.cpp:25
// src: PC_PDB_2019 0x142a54d60: fActionPointsAttackMagic. One definition, two functions: its dynamic initializer 0x142a54d60 and its atexit
// destructor 0x142bb7ba0.
SettingT<GameSettingCollection> fActionPointsAttackMagic("fActionPointsAttackMagic", 1.0f);

// @f4 0x142a54dd0  shared/ai/ActionPoints.cpp:23
// src: PC_PDB_2019 0x142a54dd0: fActionPointsAttackOneHandMelee. One definition, two functions: its dynamic initializer 0x142a54dd0 and its atexit
// destructor 0x142bb7be0.
SettingT<GameSettingCollection> fActionPointsAttackOneHandMelee("fActionPointsAttackOneHandMelee", 1.0f);

// @f4 0x142a54e40  shared/ai/ActionPoints.cpp:26
// src: PC_PDB_2019 0x142a54e40: fActionPointsAttackRanged. One definition, two functions: its dynamic initializer 0x142a54e40 and its atexit
// destructor 0x142bb7c20.
SettingT<GameSettingCollection> fActionPointsAttackRanged("fActionPointsAttackRanged", 20.0f);

// @f4 0x142a54eb0  shared/ai/ActionPoints.cpp:24
// src: PC_PDB_2019 0x142a54eb0: fActionPointsAttackTwoHandMelee. One definition, two functions: its dynamic initializer 0x142a54eb0 and its atexit
// destructor 0x142bb7c60.
SettingT<GameSettingCollection> fActionPointsAttackTwoHandMelee("fActionPointsAttackTwoHandMelee", 1.0f);

// @f4 0x142a54f20  shared/ai/ActionPoints.cpp:22
// src: PC_PDB_2019 0x142a54f20: fActionPointsAttackUnarmed. One definition, two functions: its dynamic initializer 0x142a54f20 and its atexit
// destructor 0x142bb7ca0.
SettingT<GameSettingCollection> fActionPointsAttackUnarmed("fActionPointsAttackUnarmed", 1.0f);

// @f4 0x142a54f90  shared/ai/ActionPoints.cpp:30
// src: PC_PDB_2019 0x142a54f90: fActionPointsHeal. One definition, two functions: its dynamic initializer 0x142a54f90 and its atexit
// destructor 0x142bb7ce0.
SettingT<GameSettingCollection> fActionPointsHeal("fActionPointsHeal", 1.0f);

// @f4 0x142a55000  shared/ai/ActionPoints.cpp:123
// src: PC_PDB_2019 0x142a55000: fActionPointsPowerAttackMult. One definition, two functions: its dynamic initializer 0x142a55000 and its atexit
// destructor 0x142bb7d20.
SettingT<GameSettingCollection> fActionPointsPowerAttackMult("fActionPointsPowerAttackMult", 1.5f);

// @f4 0x142a55070  shared/ai/ActionPoints.cpp:27
// src: PC_PDB_2019 0x142a55070: fActionPointsReload. One definition, two functions: its dynamic initializer 0x142a55070 and its atexit
// destructor 0x142bb7d60.
SettingT<GameSettingCollection> fActionPointsReload("fActionPointsReload", 10.0f);

// @f4 0x142a550e0  shared/ai/ActionPoints.cpp:219
// src: PC_PDB_2019 0x142a550e0: fActionPointsRestoreRate. One definition, two functions: its dynamic initializer 0x142a550e0 and its atexit
// destructor 0x142bb7da0.
SettingT<GameSettingCollection> fActionPointsRestoreRate("fActionPointsRestoreRate", 1.0f);

// @f4 0x142a55150  shared/ai/ActionPoints.cpp:124
// src: PC_PDB_2019 0x142a55150: fActionPointsRunAndGunMult. One definition, two functions: its dynamic initializer 0x142a55150 and its atexit
// destructor 0x142bb7de0.
SettingT<GameSettingCollection> fActionPointsRunAndGunMult("fActionPointsRunAndGunMult", 0.5f);

// @f4 0x142a551c0  shared/ai/ActionPoints.cpp:28
// src: PC_PDB_2019 0x142a551c0: fActionPointsSwitchWeapon. One definition, two functions: its dynamic initializer 0x142a551c0 and its atexit
// destructor 0x142bb7e20.
SettingT<GameSettingCollection> fActionPointsSwitchWeapon("fActionPointsSwitchWeapon", 1.0f);

// @f4 0x142a55230  shared/ai/ActionPoints.cpp:29
// src: PC_PDB_2019 0x142a55230: fActionPointsToggleWeaponDrawn. One definition, two functions: its dynamic initializer 0x142a55230 and its atexit
// destructor 0x142bb7e60.
SettingT<GameSettingCollection> fActionPointsToggleWeaponDrawn("fActionPointsToggleWeaponDrawn", 1.0f);

// @f4 0x142a552a0  shared/ai/ActionPoints.cpp:125
// src: PC_PDB_2019 0x142a552a0: fActionPointsVATSMeleeMult. One definition, two functions: its dynamic initializer 0x142a552a0 and its atexit
// destructor 0x142bb7ea0.
SettingT<GameSettingCollection> fActionPointsVATSMeleeMult("fActionPointsVATSMeleeMult", 5.0f);
