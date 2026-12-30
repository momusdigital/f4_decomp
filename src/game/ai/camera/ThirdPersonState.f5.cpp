// Functions of game/ai/camera/ThirdPersonState in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142ac50d0  game/ai/camera/ThirdPersonState.cpp:83
// src: PC_PDB_2019 0x142ac50d0: f3rdPersonAimDist. One definition, two functions: its dynamic initializer 0x142ac50d0 and its atexit
// destructor 0x142bef960.
SettingT<INISettingCollection> f3rdPersonAimDist("f3rdPersonAimDist:Camera", 30.0f);

// @f4 0x142ac5140  game/ai/camera/ThirdPersonState.cpp:84
// src: PC_PDB_2019 0x142ac5140: f3rdPersonAimDollySpeed. One definition, two functions: its dynamic initializer 0x142ac5140 and its atexit
// destructor 0x142bef9a0.
SettingT<INISettingCollection> f3rdPersonAimDollySpeed("f3rdPersonAimDollySpeed:Camera", 6.0f);

// @f4 0x142ac51b0  game/ai/camera/ThirdPersonState.cpp:81
// src: PC_PDB_2019 0x142ac51b0: f3rdPersonAimFOV. One definition, two functions: its dynamic initializer 0x142ac51b0 and its atexit
// destructor 0x142bef9e0.
SettingT<INISettingCollection> f3rdPersonAimFOV("f3rdPersonAimFOV:Camera", 50.0f);

// @f4 0x142ac5220  game/ai/camera/ThirdPersonState.cpp:82
// src: PC_PDB_2019 0x142ac5220: f3rdPersonAimFOVAnimateSec. One definition, two functions: its dynamic initializer 0x142ac5220 and its atexit
// destructor 0x142befa20.
SettingT<INISettingCollection> f3rdPersonAimFOVAnimateSec("f3rdPersonAimFOVAnimateSec:Camera", 0.15f);

// @f4 0x142ac5290  game/ai/camera/ThirdPersonState.cpp:64
// src: PC_PDB_2019 0x142ac5290: f3rdPersonPowerArmorCameraAdjust. One definition, two functions: its dynamic initializer 0x142ac5290 and its atexit
// destructor 0x142befa60.
SettingT<INISettingCollection> f3rdPersonPowerArmorCameraAdjust("f3rdPersonPowerArmorCameraAdjust:Camera", -6.0f);

// @f4 0x142ac5320  game/ai/camera/ThirdPersonState.cpp:61
// src: PC_PDB_2019 0x142ac5320: fCameraRecoveryMult_G. One definition, two functions: its dynamic initializer 0x142ac5320 and its atexit
// destructor 0x142befaa0.
SettingT<INISettingCollection> fCameraRecoveryMult_G("fCameraRecoveryMult:Camera", 0.9f);

// @f4 0x142ac5390  game/ai/camera/ThirdPersonState.cpp:75
// src: PC_PDB_2019 0x142ac5390: fChaseCameraMaxAngle_G. One definition, two functions: its dynamic initializer 0x142ac5390 and its atexit
// destructor 0x142befae0.
SettingT<INISettingCollection> fChaseCameraMaxAngle_G("fChaseCameraMaxAngle:Camera", 30.0f);

// @f4 0x142ac5400  game/ai/camera/ThirdPersonState.cpp:74
// src: PC_PDB_2019 0x142ac5400: fChaseCameraSpeed_G. One definition, two functions: its dynamic initializer 0x142ac5400 and its atexit
// destructor 0x142befb20.
SettingT<INISettingCollection> fChaseCameraSpeed_G("fChaseCameraSpeed:Camera", 10.0f);

// @f4 0x142ac5470  game/ai/camera/ThirdPersonState.cpp:70
// src: PC_PDB_2019 0x142ac5470: fCollisionRecoverySpeed_G. One definition, two functions: its dynamic initializer 0x142ac5470 and its atexit
// destructor 0x142befb60.
SettingT<INISettingCollection> fCollisionRecoverySpeed_G("fCollisionRecoverySpeed:Camera", 3.0f);

// @f4 0x142ac54e0  game/ai/camera/ThirdPersonState.cpp:44
// src: PC_PDB_2019 0x142ac54e0: fFreeRotationDialogueSpeed_G. One definition, two functions: its dynamic initializer 0x142ac54e0 and its atexit
// destructor 0x142befba0.
SettingT<INISettingCollection> fFreeRotationDialogueSpeed_G("fFreeRotationDialogueSpeed:Camera", 0.1f);

// @f4 0x142ac5550  game/ai/camera/ThirdPersonState.cpp:43
// src: PC_PDB_2019 0x142ac5550: fFreeRotationSpeed_G. One definition, two functions: its dynamic initializer 0x142ac5550 and its atexit
// destructor 0x142befbe0.
SettingT<INISettingCollection> fFreeRotationSpeed_G("fFreeRotationSpeed:Camera", 3.0f);

// @f4 0x142ac5600  game/ai/camera/ThirdPersonState.cpp:39
// src: PC_PDB_2019 0x142ac5600: fMinCurrentZoom_G. One definition, two functions: its dynamic initializer 0x142ac5600 and its atexit
// destructor 0x142befc20.
SettingT<INISettingCollection> fMinCurrentZoom_G("fMinCurrentZoom:Camera", 0.0f);

// @f4 0x142ac5670  game/ai/camera/ThirdPersonState.cpp:47
// src: PC_PDB_2019 0x142ac5670: fMouseWheelZoomIncrement_G. One definition, two functions: its dynamic initializer 0x142ac5670 and its atexit
// destructor 0x142befc60.
SettingT<INISettingCollection> fMouseWheelZoomIncrement_G("fMouseWheelZoomIncrement:Camera", 0.075f);

// @f4 0x142ac56e0  game/ai/camera/ThirdPersonState.cpp:49
// src: PC_PDB_2019 0x142ac56e0: fMouseWheelZoomMinDelta_G. One definition, two functions: its dynamic initializer 0x142ac56e0 and its atexit
// destructor 0x142befca0.
SettingT<INISettingCollection> fMouseWheelZoomMinDelta_G("fMouseWheelZoomMinDelta:Camera", 0.005f);

// @f4 0x142ac5750  game/ai/camera/ThirdPersonState.cpp:48
// src: PC_PDB_2019 0x142ac5750: fMouseWheelZoomSpeed_G. One definition, two functions: its dynamic initializer 0x142ac5750 and its atexit
// destructor 0x142befce0.
SettingT<INISettingCollection> fMouseWheelZoomSpeed_G("fMouseWheelZoomSpeed:Camera", 3.0f);

// @f4 0x142ac57c0  game/ai/camera/ThirdPersonState.cpp:55
// src: PC_PDB_2019 0x142ac57c0: fOverShoulderCombatAddY_G. One definition, two functions: its dynamic initializer 0x142ac57c0 and its atexit
// destructor 0x142befd20.
SettingT<INISettingCollection> fOverShoulderCombatAddY_G("fOverShoulderCombatAddY:Camera", 0.0f);

// @f4 0x142ac5830  game/ai/camera/ThirdPersonState.cpp:53
// src: PC_PDB_2019 0x142ac5830: fOverShoulderCombatPosX_G. One definition, two functions: its dynamic initializer 0x142ac5830 and its atexit
// destructor 0x142befd60.
SettingT<INISettingCollection> fOverShoulderCombatPosX_G("fOverShoulderCombatPosX:Camera", 0.0f);

// @f4 0x142ac58a0  game/ai/camera/ThirdPersonState.cpp:54
// src: PC_PDB_2019 0x142ac58a0: fOverShoulderCombatPosZ_G. One definition, two functions: its dynamic initializer 0x142ac58a0 and its atexit
// destructor 0x142befda0.
SettingT<INISettingCollection> fOverShoulderCombatPosZ_G("fOverShoulderCombatPosZ:Camera", 0.0f);

// @f4 0x142ac5910  game/ai/camera/ThirdPersonState.cpp:58
// src: PC_PDB_2019 0x142ac5910: fOverShoulderMeleeCombatAddY_G. One definition, two functions: its dynamic initializer 0x142ac5910 and its atexit
// destructor 0x142befde0.
SettingT<INISettingCollection> fOverShoulderMeleeCombatAddY_G("fOverShoulderMeleeCombatAddY:Camera", 0.0f);

// @f4 0x142ac5980  game/ai/camera/ThirdPersonState.cpp:56
// src: PC_PDB_2019 0x142ac5980: fOverShoulderMeleeCombatPosX_G. One definition, two functions: its dynamic initializer 0x142ac5980 and its atexit
// destructor 0x142befe20.
SettingT<INISettingCollection> fOverShoulderMeleeCombatPosX_G("fOverShoulderMeleeCombatPosX:Camera", 0.0f);

// @f4 0x142ac59f0  game/ai/camera/ThirdPersonState.cpp:57
// src: PC_PDB_2019 0x142ac59f0: fOverShoulderMeleeCombatPosZ_G. One definition, two functions: its dynamic initializer 0x142ac59f0 and its atexit
// destructor 0x142befe60.
SettingT<INISettingCollection> fOverShoulderMeleeCombatPosZ_G("fOverShoulderMeleeCombatPosZ:Camera", 0.0f);

// @f4 0x142ac5a60  game/ai/camera/ThirdPersonState.cpp:60
// src: PC_PDB_2019 0x142ac5a60: fOverShoulderOffsetCollisionScalar_G. One definition, two functions: its dynamic initializer 0x142ac5a60 and its atexit
// destructor 0x142befea0.
SettingT<INISettingCollection> fOverShoulderOffsetCollisionScalar_G("fOverShoulderOffsetCollisionScalar:Camera", 0.3f);

// @f4 0x142ac5ad0  game/ai/camera/ThirdPersonState.cpp:51
// src: PC_PDB_2019 0x142ac5ad0: fOverShoulderPosX_G. One definition, two functions: its dynamic initializer 0x142ac5ad0 and its atexit
// destructor 0x142befee0.
SettingT<INISettingCollection> fOverShoulderPosX_G("fOverShoulderPosX:Camera", 0.0f);

// @f4 0x142ac5b40  game/ai/camera/ThirdPersonState.cpp:52
// src: PC_PDB_2019 0x142ac5b40: fOverShoulderPosZ_G. One definition, two functions: its dynamic initializer 0x142ac5b40 and its atexit
// destructor 0x142beff20.
SettingT<INISettingCollection> fOverShoulderPosZ_G("fOverShoulderPosZ:Camera", 0.0f);

// @f4 0x142ac5bb0  game/ai/camera/ThirdPersonState.cpp:67
// src: PC_PDB_2019 0x142ac5bb0: fPitchZoomOutMaxDist_G. One definition, two functions: its dynamic initializer 0x142ac5bb0 and its atexit
// destructor 0x142beff60.
SettingT<INISettingCollection> fPitchZoomOutMaxDist_G("fPitchZoomOutMaxDist:Camera", 100.0f);

// @f4 0x142ac5c20  game/ai/camera/ThirdPersonState.cpp:59
// src: PC_PDB_2019 0x142ac5c20: fShoulderDollySpeed_G. One definition, two functions: its dynamic initializer 0x142ac5c20 and its atexit
// destructor 0x142beffa0.
SettingT<INISettingCollection> fShoulderDollySpeed_G("fShoulderDollySpeed:Camera", 3.0f);

// @f4 0x142ac5d40  game/ai/camera/ThirdPersonState.cpp:38
// src: PC_PDB_2019 0x142ac5d40: fVanityModeMaxDist_G. One definition, two functions: its dynamic initializer 0x142ac5d40 and its atexit
// destructor 0x142bf0020.
SettingT<INISettingCollection> fVanityModeMaxDist_G("fVanityModeMaxDist:Camera", 150.0f);

// @f4 0x142ac5db0  game/ai/camera/ThirdPersonState.cpp:37
// src: PC_PDB_2019 0x142ac5db0: fVanityModeMinDist_G. One definition, two functions: its dynamic initializer 0x142ac5db0 and its atexit
// destructor 0x142bf0060.
SettingT<INISettingCollection> fVanityModeMinDist_G("fVanityModeMinDist:Camera", 0.0f);

// @f4 0x142ac5e90  game/ai/camera/ThirdPersonState.cpp:40
// src: PC_PDB_2019 0x142ac5e90: fVertibirdVanityModeMinDist_G. One definition, two functions: its dynamic initializer 0x142ac5e90 and its atexit
// destructor 0x142bf00e0.
SettingT<INISettingCollection> fVertibirdVanityModeMinDist_G("fVertibirdVanityModeMinDist:Camera", 975.0f);
