// Functions of game/ai/combat/VATS in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142ab6980  game/ai/combat/VATS.cpp:179
// src: PC_PDB_2019 0x142ab6980: fVATSAttackTimeSecMin. One definition, two functions: its dynamic initializer 0x142ab6980 and its atexit
// destructor 0x142be9580.
SettingT<INISettingCollection> fVATSAttackTimeSecMin("fVATSAttackTimeSecMin:VATS", 0.3f);

// @f4 0x142ab6bb0  game/ai/combat/VATS.cpp:162
// src: PC_PDB_2019 0x142ab6bb0: fVATSLightElevation. One definition, two functions: its dynamic initializer 0x142ab6bb0 and its atexit
// destructor 0x142be96c0.
SettingT<INISettingCollection> fVATSLightElevation("fVATSLightElevation:VATS", 100.0f);

// @f4 0x142ab6c20  game/ai/combat/VATS.cpp:153
// src: PC_PDB_2019 0x142ab6c20: fVATSLightLevelMax. One definition, two functions: its dynamic initializer 0x142ab6c20 and its atexit
// destructor 0x142be9700.
SettingT<INISettingCollection> fVATSLightLevelMax("fVATSLightLevelMax:VATS", 400.0f);

// @f4 0x142ab6d00  game/ai/combat/VATS.cpp:138
// src: PC_PDB_2019 0x142ab6d00: fVATSPathGenTimeMax. One definition, two functions: its dynamic initializer 0x142ab6d00 and its atexit
// destructor 0x142be9780.
SettingT<INISettingCollection> fVATSPathGenTimeMax("fVATSPathGenTimeMax:VATS", 1.0f);

// @f4 0x142ab6d70  game/ai/combat/VATS.cpp:185
// src: PC_PDB_2019 0x142ab6d70: fVATSProjectileHide3DAngleDeg. One definition, two functions: its dynamic initializer 0x142ab6d70 and its atexit
// destructor 0x142be97c0.
SettingT<INISettingCollection> fVATSProjectileHide3DAngleDeg("fVATSProjectileHide3DAngleDeg:VATS", 20.0f);

// @f4 0x142ab6de0  game/ai/combat/VATS.cpp:182
// src: PC_PDB_2019 0x142ab6de0: fVATSProjectileMissLimitDeg. One definition, two functions: its dynamic initializer 0x142ab6de0 and its atexit
// destructor 0x142be9800.
SettingT<INISettingCollection> fVATSProjectileMissLimitDeg("fVATSProjectileMissLimitDeg:VATS", 5.0f);

// @f4 0x142ab6e50  game/ai/combat/VATS.cpp:3012
// src: PC_PDB_2019 0x142ab6e50: fVATSRangedLongDistance. One definition, two functions: its dynamic initializer 0x142ab6e50 and its atexit
// destructor 0x142be9840.
SettingT<INISettingCollection> fVATSRangedLongDistance("fVATSRangedLongDistance:VATS", 2500.0f);

// @f4 0x142ab6ec0  game/ai/combat/VATS.cpp:3007
// src: PC_PDB_2019 0x142ab6ec0: fVATSRangedLowHealthPercent. One definition, two functions: its dynamic initializer 0x142ab6ec0 and its atexit
// destructor 0x142be9880.
SettingT<INISettingCollection> fVATSRangedLowHealthPercent("fVATSRangedLowHealthPercent:VATS", 5.0f);

// @f4 0x142ab6f30  game/ai/combat/VATS.cpp:3011
// src: PC_PDB_2019 0x142ab6f30: fVATSRangedPercentMin. One definition, two functions: its dynamic initializer 0x142ab6f30 and its atexit
// destructor 0x142be98c0.
SettingT<INISettingCollection> fVATSRangedPercentMin("fVATSRangedPercentMin:VATS", 50.0f);

// @f4 0x142ab6fa0  game/ai/combat/VATS.cpp:3008
// src: PC_PDB_2019 0x142ab6fa0: fVATSRangedPercentSneakKill. One definition, two functions: its dynamic initializer 0x142ab6fa0 and its atexit
// destructor 0x142be9900.
SettingT<INISettingCollection> fVATSRangedPercentSneakKill("fVATSRangedPercentSneakKill:VATS", 20.0f);

// @f4 0x142ab7010  game/ai/combat/VATS.cpp:3009
// src: PC_PDB_2019 0x142ab7010: fVATSRangedPercentTargetNoThreat. One definition, two functions: its dynamic initializer 0x142ab7010 and its atexit
// destructor 0x142be9940.
SettingT<INISettingCollection> fVATSRangedPercentTargetNoThreat("fVATSRangedPercentTargetNoThreat:VATS", 10.0f);

// @f4 0x142ab7080  game/ai/combat/VATS.cpp:3010
// src: PC_PDB_2019 0x142ab7080: fVATSRangedTargetLowLevelMult. One definition, two functions: its dynamic initializer 0x142ab7080 and its atexit
// destructor 0x142be9980.
SettingT<INISettingCollection> fVATSRangedTargetLowLevelMult("fVATSRangedTargetLowLevelMult:VATS", 0.3f);

// @f4 0x142ab70f0  game/ai/combat/VATS.cpp:191
// src: PC_PDB_2019 0x142ab70f0: fVATSReloadMinTimeMult. One definition, two functions: its dynamic initializer 0x142ab70f0 and its atexit
// destructor 0x142be99c0.
SettingT<INISettingCollection> fVATSReloadMinTimeMult("fVATSReloadMinTimeMult:VATS", 0.66f);

// @f4 0x142ab7160  game/ai/combat/VATS.cpp:188
// src: PC_PDB_2019 0x142ab7160: fVATSSightedEnterSec. One definition, two functions: its dynamic initializer 0x142ab7160 and its atexit
// destructor 0x142be9a00.
SettingT<INISettingCollection> fVATSSightedEnterSec("fVATSSightedEnterSec:VATS", 0.5f);

// @f4 0x142ab72b0  game/ai/combat/VATS.cpp:165
// src: PC_PDB_2019 0x142ab72b0: fVatsLightColorR. One definition, two functions: its dynamic initializer 0x142ab72b0 and its atexit
// destructor 0x142be9ac0.
SettingT<INISettingCollection> fVatsLightColorR("fVatsLightColorR:VATS", 0.7f);
