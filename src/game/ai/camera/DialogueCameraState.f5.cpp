// Functions of game/ai/camera/DialogueCameraState in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142a6ee20  game/ai/camera/DialogueCameraState.cpp:53
// src: PC_PDB_2019 0x142a6ee20: fDialogueCameraCutVoiceLength. One definition, two functions: its dynamic initializer 0x142a6ee20 and its atexit
// destructor 0x142bc3bf0.
SettingT<INISettingCollection> fDialogueCameraCutVoiceLength("fDialogueCameraCutVoiceLength:Dialogue", 1.2f);

// @f4 0x142a6ee90  game/ai/camera/DialogueCameraState.cpp:57
// src: PC_PDB_2019 0x142a6ee90: fDialogueCameraLeftThumbstickExit. One definition, two functions: its dynamic initializer 0x142a6ee90 and its atexit
// destructor 0x142bc3c30.
SettingT<INISettingCollection> fDialogueCameraLeftThumbstickExit("fDialogueCameraLeftThumbstickExit:Dialogue", 0.5f);

// @f4 0x142a6ef00  game/ai/camera/DialogueCameraState.cpp:59
// src: PC_PDB_2019 0x142a6ef00: fDialogueCameraMouseMoveExit. One definition, two functions: its dynamic initializer 0x142a6ef00 and its atexit
// destructor 0x142bc3c70.
SettingT<INISettingCollection> fDialogueCameraMouseMoveExit("fDialogueCameraMouseMoveExit:Dialogue", 80.0f);

// @f4 0x142a6ef70  game/ai/camera/DialogueCameraState.cpp:52
// src: PC_PDB_2019 0x142a6ef70: fDialogueCameraNextSceneDelay. One definition, two functions: its dynamic initializer 0x142a6ef70 and its atexit
// destructor 0x142bc3cb0.
SettingT<INISettingCollection> fDialogueCameraNextSceneDelay("fDialogueCameraNextSceneDelay:Dialogue", 0.75f);

// @f4 0x142a6efe0  game/ai/camera/DialogueCameraState.cpp:64
// src: PC_PDB_2019 0x142a6efe0: fDialogueCameraOffscreenBorder. One definition, two functions: its dynamic initializer 0x142a6efe0 and its atexit
// destructor 0x142bc3cf0.
SettingT<INISettingCollection> fDialogueCameraOffscreenBorder("fDialogueCameraOffscreenBorder:Dialogue", 0.1f);

// @f4 0x142a6f050  game/ai/camera/DialogueCameraState.cpp:65
// src: PC_PDB_2019 0x142a6f050: fDialogueCameraOffscreenSpring. One definition, two functions: its dynamic initializer 0x142a6f050 and its atexit
// destructor 0x142bc3d30.
SettingT<INISettingCollection> fDialogueCameraOffscreenSpring("fDialogueCameraOffscreenSpring:Dialogue", 1.0f);

// @f4 0x142a6f130  game/ai/camera/DialogueCameraState.cpp:63
// src: PC_PDB_2019 0x142a6f130: fDialogueCameraPlayerControlsRightStickTimer. One definition, two functions: its dynamic initializer 0x142a6f130 and its atexit
// destructor 0x142bc3db0.
SettingT<INISettingCollection> fDialogueCameraPlayerControlsRightStickTimer("fDialogueCameraPlayerControlsRightStickTimer:Dialogue", 1.5f);

// @f4 0x142a6f1a0  game/ai/camera/DialogueCameraState.cpp:62
// src: PC_PDB_2019 0x142a6f1a0: fDialogueCameraPlayerControlsTimer. One definition, two functions: its dynamic initializer 0x142a6f1a0 and its atexit
// destructor 0x142bc3df0.
SettingT<INISettingCollection> fDialogueCameraPlayerControlsTimer("fDialogueCameraPlayerControlsTimer:Dialogue", 0.6f);

// @f4 0x142a6f210  game/ai/camera/DialogueCameraState.cpp:69
// src: PC_PDB_2019 0x142a6f210: fDialogueCameraPlayerDesiredDist2ndWay. One definition, two functions: its dynamic initializer 0x142a6f210 and its atexit
// destructor 0x142bc3e30.
SettingT<INISettingCollection> fDialogueCameraPlayerDesiredDist2ndWay("fDialogueCameraPlayerDesiredDist2ndWay:Dialogue", 50.0f);

// @f4 0x142a6f280  game/ai/camera/DialogueCameraState.cpp:67
// src: PC_PDB_2019 0x142a6f280: fDialogueCameraPlayerDesiredDist. One definition, two functions: its dynamic initializer 0x142a6f280 and its atexit
// destructor 0x142bc3e70.
SettingT<INISettingCollection> fDialogueCameraPlayerDesiredDist("fDialogueCameraPlayerDesiredDist:Dialogue", 80.0f);

// @f4 0x142a6f2f0  game/ai/camera/DialogueCameraState.cpp:70
// src: PC_PDB_2019 0x142a6f2f0: fDialogueCameraPlayerForceResponseDelay. One definition, two functions: its dynamic initializer 0x142a6f2f0 and its atexit
// destructor 0x142bc3eb0.
SettingT<INISettingCollection> fDialogueCameraPlayerForceResponseDelay("fDialogueCameraPlayerForceResponseDelay:Dialogue", 1.0f);

// @f4 0x142a6f360  game/ai/camera/DialogueCameraState.cpp:58
// src: PC_PDB_2019 0x142a6f360: fDialogueCameraPlayerPosDeltaExit. One definition, two functions: its dynamic initializer 0x142a6f360 and its atexit
// destructor 0x142bc3ef0.
SettingT<INISettingCollection> fDialogueCameraPlayerPosDeltaExit("fDialogueCameraPlayerPosDeltaExit:Dialogue", 60.0f);

// @f4 0x142a6f3d0  game/ai/camera/DialogueCameraState.cpp:72
// src: PC_PDB_2019 0x142a6f3d0: fDialogueCameraPlayerRotBlendOutTime. One definition, two functions: its dynamic initializer 0x142a6f3d0 and its atexit
// destructor 0x142bc3f30.
SettingT<INISettingCollection> fDialogueCameraPlayerRotBlendOutTime("fDialogueCameraPlayerRotBlendOutTime:Dialogue", 70.0f);

// @f4 0x142a6f440  game/ai/camera/DialogueCameraState.cpp:60
// src: PC_PDB_2019 0x142a6f440: fDialogueCameraPlayerRotDeltaExit. One definition, two functions: its dynamic initializer 0x142a6f440 and its atexit
// destructor 0x142bc3f70.
SettingT<INISettingCollection> fDialogueCameraPlayerRotDeltaExit("fDialogueCameraPlayerRotDeltaExit:Dialogue", 8.0f);

// @f4 0x142a6f4b0  game/ai/camera/DialogueCameraState.cpp:66
// src: PC_PDB_2019 0x142a6f4b0: fDialogueCameraPlayerTooCloseDist. One definition, two functions: its dynamic initializer 0x142a6f4b0 and its atexit
// destructor 0x142bc3fb0.
SettingT<INISettingCollection> fDialogueCameraPlayerTooCloseDist("fDialogueCameraPlayerTooCloseDist:Dialogue", 65.0f);

// @f4 0x142a6f520  game/ai/camera/DialogueCameraState.cpp:54
// src: PC_PDB_2019 0x142a6f520: fDialogueCameraSkipShortLineCameraTimer. One definition, two functions: its dynamic initializer 0x142a6f520 and its atexit
// destructor 0x142bc3ff0.
SettingT<INISettingCollection> fDialogueCameraSkipShortLineCameraTimer("fDialogueCameraSkipShortLineCameraTimer:Dialogue", 7.0f);
