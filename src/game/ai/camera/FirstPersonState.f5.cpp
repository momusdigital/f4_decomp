// Functions of game/ai/camera/FirstPersonState in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142ac2cc0  game/ai/camera/FirstPersonState.cpp:58
// src: PC_PDB_2019 0x142ac2cc0: f1st3rdSwitchDelay_G. One definition, two functions: its dynamic initializer 0x142ac2cc0 and its atexit
// destructor 0x142bee730.
SettingT<INISettingCollection> f1st3rdSwitchDelay_G("f1st3rdSwitchDelay:Camera", 0.25f);

// @f4 0x142ac2d30  game/ai/camera/FirstPersonState.cpp:53
// src: PC_PDB_2019 0x142ac2d30: f1stHorzDampeningSpringConstant_G. One definition, two functions: its dynamic initializer 0x142ac2d30 and its atexit
// destructor 0x142bee770.
SettingT<INISettingCollection> f1stHorzDampeningSpringConstant_G("f1stHorzDampeningSpringConstant:Camera", 0.0001f);

// @f4 0x142ac2da0  game/ai/camera/FirstPersonState.cpp:54
// src: PC_PDB_2019 0x142ac2da0: f1stHorzDampeningVelocityDampening_G. One definition, two functions: its dynamic initializer 0x142ac2da0 and its atexit
// destructor 0x142bee7b0.
SettingT<INISettingCollection> f1stHorzDampeningVelocityDampening_G("f1stHorzDampeningVelocityDampening:Camera", 0.4f);

// @f4 0x142ac2e10  game/ai/camera/FirstPersonState.cpp:70
// src: PC_PDB_2019 0x142ac2e10: f1stPitchOffsetMouseFollowSpeed. One definition, two functions: its dynamic initializer 0x142ac2e10 and its atexit
// destructor 0x142bee7f0.
SettingT<INISettingCollection> f1stPitchOffsetMouseFollowSpeed("f1stPitchOffsetMouseFollowSpeed:Camera", 15.0f);

// @f4 0x142ac2e80  game/ai/camera/FirstPersonState.cpp:71
// src: PC_PDB_2019 0x142ac2e80: f1stPitchOffsetMouseMaxLag. One definition, two functions: its dynamic initializer 0x142ac2e80 and its atexit
// destructor 0x142bee830.
SettingT<INISettingCollection> f1stPitchOffsetMouseMaxLag("f1stPitchOffsetMouseMaxLag:Camera", 4.0f);

// @f4 0x142ac2ef0  game/ai/camera/FirstPersonState.cpp:66
// src: PC_PDB_2019 0x142ac2ef0: f1stPitchOffsetMultOffAccel_G. One definition, two functions: its dynamic initializer 0x142ac2ef0 and its atexit
// destructor 0x142bee870.
SettingT<INISettingCollection> f1stPitchOffsetMultOffAccel_G("f1stPitchOffsetMultOffAccel:Camera", 1.0f);

// @f4 0x142ac2f60  game/ai/camera/FirstPersonState.cpp:67
// src: PC_PDB_2019 0x142ac2f60: f1stPitchOffsetMultOffMaxSpeed_G. One definition, two functions: its dynamic initializer 0x142ac2f60 and its atexit
// destructor 0x142bee8b0.
SettingT<INISettingCollection> f1stPitchOffsetMultOffMaxSpeed_G("f1stPitchOffsetMultOffMaxSpeed:Camera", 1.0f);

// @f4 0x142ac2fd0  game/ai/camera/FirstPersonState.cpp:64
// src: PC_PDB_2019 0x142ac2fd0: f1stPitchOffsetMultOnAccel_G. One definition, two functions: its dynamic initializer 0x142ac2fd0 and its atexit
// destructor 0x142bee8f0.
SettingT<INISettingCollection> f1stPitchOffsetMultOnAccel_G("f1stPitchOffsetMultOnAccel:Camera", 0.5f);

// @f4 0x142ac3040  game/ai/camera/FirstPersonState.cpp:65
// src: PC_PDB_2019 0x142ac3040: f1stPitchOffsetMultOnMaxSpeed_G. One definition, two functions: its dynamic initializer 0x142ac3040 and its atexit
// destructor 0x142bee930.
SettingT<INISettingCollection> f1stPitchOffsetMultOnMaxSpeed_G("f1stPitchOffsetMultOnMaxSpeed:Camera", 0.6f);

// @f4 0x142ac30b0  game/ai/camera/FirstPersonState.cpp:61
// src: PC_PDB_2019 0x142ac30b0: f1stPitchOffsetTarget_G. One definition, two functions: its dynamic initializer 0x142ac30b0 and its atexit
// destructor 0x142bee970.
SettingT<INISettingCollection> f1stPitchOffsetTarget_G("f1stPitchOffsetTarget:Camera", 0.75f);

// @f4 0x142ac3120  game/ai/camera/FirstPersonState.cpp:51
// src: PC_PDB_2019 0x142ac3120: f1stVertDampeningSpringConstant_G. One definition, two functions: its dynamic initializer 0x142ac3120 and its atexit
// destructor 0x142bee9b0.
SettingT<INISettingCollection> f1stVertDampeningSpringConstant_G("f1stVertDampeningSpringConstant:Camera", 0.001f);

// @f4 0x142ac3190  game/ai/camera/FirstPersonState.cpp:52
// src: PC_PDB_2019 0x142ac3190: f1stVertDampeningVelocityDampening_G. One definition, two functions: its dynamic initializer 0x142ac3190 and its atexit
// destructor 0x142bee9f0.
SettingT<INISettingCollection> f1stVertDampeningVelocityDampening_G("f1stVertDampeningVelocityDampening:Camera", 0.6f);

// @f4 0x142ac3220  game/ai/camera/FirstPersonState.cpp:45
// src: PC_PDB_2019 0x142ac3220: fFirstPersonDisablePOVLerpDPS_G. One definition, two functions: its dynamic initializer 0x142ac3220 and its atexit
// destructor 0x142beea30.
SettingT<INISettingCollection> fFirstPersonDisablePOVLerpDPS_G("fFirstPersonDisablePOVLerpDPS:Camera", 2.0f);

// @f4 0x142ac3310  game/ai/camera/FirstPersonState.cpp:46
// src: PC_PDB_2019 0x142ac3310: fFirstPersonSittingRotationSpeedX_G. One definition, two functions: its dynamic initializer 0x142ac3310 and its atexit
// destructor 0x142beeab0.
SettingT<INISettingCollection> fFirstPersonSittingRotationSpeedX_G("fFirstPersonSittingRotationSpeedX:Camera", 0.1f);

// @f4 0x142ac3380  game/ai/camera/FirstPersonState.cpp:47
// src: PC_PDB_2019 0x142ac3380: fFirstPersonSittingRotationSpeedY_G. One definition, two functions: its dynamic initializer 0x142ac3380 and its atexit
// destructor 0x142beeaf0.
SettingT<INISettingCollection> fFirstPersonSittingRotationSpeedY_G("fFirstPersonSittingRotationSpeedY:Camera", 0.05f);

// @f4 0x142ac33f0  game/ai/camera/FirstPersonState.cpp:74
// src: PC_PDB_2019 0x142ac33f0: fIronSightsAnimSec. One definition, two functions: its dynamic initializer 0x142ac33f0 and its atexit
// destructor 0x142beeb30.
SettingT<GameSettingCollection> fIronSightsAnimSec("fIronSightsAnimSec", 0.25f);

// @f4 0x142ac34e0  game/ai/camera/FirstPersonState.cpp:77
// src: PC_PDB_2019 0x142ac34e0: fVATS1stPersonOffset. One definition, two functions: its dynamic initializer 0x142ac34e0 and its atexit
// destructor 0x142beeb70.
SettingT<GameSettingCollection> fVATS1stPersonOffset("fVATS1stPersonOffset", -2.0f);
