// Functions of game/ai/combat/AimModel in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142a70440  game/ai/combat/AimModel.cpp:53
// src: PC_PDB_2019 0x142a70440: fAimModelAIAccuracyConeMaxExtentOffsetMax. One definition, two functions: its dynamic initializer 0x142a70440 and its atexit
// destructor 0x142bc47d0.
SettingT<GameSettingCollection> fAimModelAIAccuracyConeMaxExtentOffsetMax("fAimModelAIAccuracyConeMaxExtentOffsetMax", 0.0f);

// @f4 0x142a704b0  game/ai/combat/AimModel.cpp:52
// src: PC_PDB_2019 0x142a704b0: fAimModelAIAccuracyConeMaxExtentOffsetMin. One definition, two functions: its dynamic initializer 0x142a704b0 and its atexit
// destructor 0x142bc4810.
SettingT<GameSettingCollection> fAimModelAIAccuracyConeMaxExtentOffsetMin("fAimModelAIAccuracyConeMaxExtentOffsetMin", 10.0f);

// @f4 0x142a70520  game/ai/combat/AimModel.cpp:51
// src: PC_PDB_2019 0x142a70520: fAimModelAIAccuracyConeMinExtentOffsetMax. One definition, two functions: its dynamic initializer 0x142a70520 and its atexit
// destructor 0x142bc4850.
SettingT<GameSettingCollection> fAimModelAIAccuracyConeMinExtentOffsetMax("fAimModelAIAccuracyConeMinExtentOffsetMax", 0.0f);

// @f4 0x142a70590  game/ai/combat/AimModel.cpp:50
// src: PC_PDB_2019 0x142a70590: fAimModelAIAccuracyConeMinExtentOffsetMin. One definition, two functions: its dynamic initializer 0x142a70590 and its atexit
// destructor 0x142bc4890.
SettingT<GameSettingCollection> fAimModelAIAccuracyConeMinExtentOffsetMin("fAimModelAIAccuracyConeMinExtentOffsetMin", 5.0f);

// @f4 0x142a70600  game/ai/combat/AimModel.cpp:47
// src: PC_PDB_2019 0x142a70600: fAimModelAIIronSightsConeMult. One definition, two functions: its dynamic initializer 0x142a70600 and its atexit
// destructor 0x142bc48d0.
SettingT<GameSettingCollection> fAimModelAIIronSightsConeMult("fAimModelAIIronSightsConeMult", 0.3f);

// @f4 0x142a70670  game/ai/combat/AimModel.cpp:60
// src: PC_PDB_2019 0x142a70670: fAimModelFireConeAngleLimitMax. One definition, two functions: its dynamic initializer 0x142a70670 and its atexit
// destructor 0x142bc4910.
SettingT<GameSettingCollection> fAimModelFireConeAngleLimitMax("fAimModelFireConeAngleLimitMax", 30.0f);

// @f4 0x142a70750  game/ai/combat/AimModel.cpp:56
// src: PC_PDB_2019 0x142a70750: fAimModelPlayer3rdSightsConeMultMin. One definition, two functions: its dynamic initializer 0x142a70750 and its atexit
// destructor 0x142bc4990.
SettingT<GameSettingCollection> fAimModelPlayer3rdSightsConeMultMin("fAimModelPlayer3rdSightsConeMultMin", 0.2f);

// @f4 0x142a707c0  game/ai/combat/AimModel.cpp:35
// src: PC_PDB_2019 0x142a707c0: fAimModelRecoilMaxYawDeg. One definition, two functions: its dynamic initializer 0x142a707c0 and its atexit
// destructor 0x142bc49d0.
SettingT<GameSettingCollection> fAimModelRecoilMaxYawDeg("fAimModelRecoilMaxYawDeg", 5.0f);

// @f4 0x142a70830  game/ai/combat/AimModel.cpp:29
// src: PC_PDB_2019 0x142a70830: fAimModelRecoilRunawayExp. One definition, two functions: its dynamic initializer 0x142a70830 and its atexit
// destructor 0x142bc4a10.
SettingT<GameSettingCollection> fAimModelRecoilRunawayExp("fAimModelRecoilRunawayExp", 3.0f);

// @f4 0x142a708a0  game/ai/combat/AimModel.cpp:38
// src: PC_PDB_2019 0x142a708a0: fAimModelRecoilSpringForce. One definition, two functions: its dynamic initializer 0x142a708a0 and its atexit
// destructor 0x142bc4a50.
SettingT<GameSettingCollection> fAimModelRecoilSpringForce("fAimModelRecoilSpringForce", 3000.0f);
