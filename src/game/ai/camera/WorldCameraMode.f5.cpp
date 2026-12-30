// Functions of game/ai/camera/WorldCameraMode in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142a6fd00  game/ai/camera/WorldCameraMode.cpp:43
// src: PC_PDB_2019 0x142a6fd00: fOverlayNormalSnowStrength. One definition, two functions: its dynamic initializer 0x142a6fd00 and its atexit
// destructor 0x142bc43b0.
SettingT<INISettingCollection> fOverlayNormalSnowStrength("fOverlayNormalSnowStrength:Camera", 0.4f);

// @f4 0x142a6fd70  game/ai/camera/WorldCameraMode.cpp:42
// src: PC_PDB_2019 0x142a6fd70: fOverlayNormalStrength. One definition, two functions: its dynamic initializer 0x142a6fd70 and its atexit
// destructor 0x142bc43f0.
SettingT<INISettingCollection> fOverlayNormalStrength("fOverlayNormalStrength:Camera", 1.1f);

// @f4 0x142a6fde0  game/ai/camera/WorldCameraMode.cpp:45
// src: PC_PDB_2019 0x142a6fde0: fOverlayScale. One definition, two functions: its dynamic initializer 0x142a6fde0 and its atexit
// destructor 0x142bc4430.
SettingT<INISettingCollection> fOverlayScale("fOverlayScale:Camera", 3.5e-05f);

// @f4 0x142a6fe50  game/ai/camera/WorldCameraMode.cpp:46
// src: PC_PDB_2019 0x142a6fe50: fOverlaySnowScale. One definition, two functions: its dynamic initializer 0x142a6fe50 and its atexit
// destructor 0x142bc4470.
SettingT<INISettingCollection> fOverlaySnowScale("fOverlaySnowScale:Camera", 4.5e-05f);

// @f4 0x142a6ff00  game/ai/camera/WorldCameraMode.cpp:51
// src: PC_PDB_2019 0x142a6ff00: fWorldCameraDepthBlurScale. One definition, two functions: its dynamic initializer 0x142a6ff00 and its atexit
// destructor 0x142bc44b0.
SettingT<INISettingCollection> fWorldCameraDepthBlurScale("fWorldCameraDepthBlurScale:Camera", 0.3f);

// @f4 0x142a6ff70  game/ai/camera/WorldCameraMode.cpp:49
// src: PC_PDB_2019 0x142a6ff70: fWorldCameraFocalDepth. One definition, two functions: its dynamic initializer 0x142a6ff70 and its atexit
// destructor 0x142bc44f0.
SettingT<INISettingCollection> fWorldCameraFocalDepth("fWorldCameraFocalDepth:Camera", 45000.0f);

// @f4 0x142a6ffe0  game/ai/camera/WorldCameraMode.cpp:50
// src: PC_PDB_2019 0x142a6ffe0: fWorldCameraMaximumDepthBlur. One definition, two functions: its dynamic initializer 0x142a6ffe0 and its atexit
// destructor 0x142bc4530.
SettingT<INISettingCollection> fWorldCameraMaximumDepthBlur("fWorldCameraMaximumDepthBlur:Camera", 0.45f);

// @f4 0x142a70050  game/ai/camera/WorldCameraMode.cpp:52
// src: PC_PDB_2019 0x142a70050: fWorldCameraNearDepthBlurScale. One definition, two functions: its dynamic initializer 0x142a70050 and its atexit
// destructor 0x142bc4570.
SettingT<INISettingCollection> fWorldCameraNearDepthBlurScale("fWorldCameraNearDepthBlurScale:Camera", 4.0f);

// @f4 0x142a700c0  game/ai/camera/WorldCameraMode.cpp:38
// src: PC_PDB_2019 0x142a700c0: fWorldTransitionHeight. One definition, two functions: its dynamic initializer 0x142a700c0 and its atexit
// destructor 0x142bc45b0.
SettingT<INISettingCollection> fWorldTransitionHeight("fWorldTransitionHeight:Camera", 10000.0f);
