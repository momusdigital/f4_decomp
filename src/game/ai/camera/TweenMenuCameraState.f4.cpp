// Functions of game/ai/camera/TweenMenuCameraState in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142bf0120
// src: PC_PDB_2019 0x142ac5fa0: fTweenCamRotAngle. One definition, two functions: its dynamic initializer 0x142ac5fa0 and its atexit
// destructor 0x142bf0120.
SettingT<INISettingCollection> fTweenCamRotAngle("fTweenCamRotAngle:Camera", 0.05f);

// @f4 0x142bf0160
// src: PC_PDB_2019 0x142ac6010: fTweenCamRotClosingSpeed. One definition, two functions: its dynamic initializer 0x142ac6010 and its atexit
// destructor 0x142bf0160.
SettingT<INISettingCollection> fTweenCamRotClosingSpeed("fTweenCamRotClosingSpeed:Camera", 10.0f);

// @f4 0x142bf01a0
// src: PC_PDB_2019 0x142ac6080: fTweenCamRotSpeed. One definition, two functions: its dynamic initializer 0x142ac6080 and its atexit
// destructor 0x142bf01a0.
SettingT<INISettingCollection> fTweenCamRotSpeed("fTweenCamRotSpeed:Camera", 4.0f);

// @f4 0x142bf01e0
// src: PC_PDB_2019 0x142ac60f0: fTweenCamZoomFOVMod. One definition, two functions: its dynamic initializer 0x142ac60f0 and its atexit
// destructor 0x142bf01e0.
SettingT<INISettingCollection> fTweenCamZoomFOVMod("fTweenCamZoomFOVMod:Camera", 10.0f);

// @f4 0x142bf0220
// src: PC_PDB_2019 0x142ac6160: fTweenCamZoomSpeed. One definition, two functions: its dynamic initializer 0x142ac6160 and its atexit
// destructor 0x142bf0220.
SettingT<INISettingCollection> fTweenCamZoomSpeed("fTweenCamZoomSpeed:Camera", 25.0f);
