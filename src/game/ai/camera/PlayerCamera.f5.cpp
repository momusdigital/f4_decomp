// Functions of game/ai/camera/PlayerCamera in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142ac4720  game/ai/camera/PlayerCamera.cpp:81
// src: PC_PDB_2019 0x142ac4720: fCameraCasterBleedOutSize_G. One definition, two functions: its dynamic initializer 0x142ac4720 and its atexit
// destructor 0x142bef410.
SettingT<INISettingCollection> fCameraCasterBleedOutSize_G("fCameraCasterBleedOutSize:Camera", 17.0f);

// @f4 0x142ac4790  game/ai/camera/PlayerCamera.cpp:82
// src: PC_PDB_2019 0x142ac4790: fCameraCasterDialogueSize_G. One definition, two functions: its dynamic initializer 0x142ac4790 and its atexit
// destructor 0x142bef450.
SettingT<INISettingCollection> fCameraCasterDialogueSize_G("fCameraCasterDialogueSize:Camera", 3.0f);

// @f4 0x142ac4800  game/ai/camera/PlayerCamera.cpp:77
// src: PC_PDB_2019 0x142ac4800: fCameraCasterSize_G. One definition, two functions: its dynamic initializer 0x142ac4800 and its atexit
// destructor 0x142bef490.
SettingT<INISettingCollection> fCameraCasterSize_G("fCameraCasterSize:Camera", 15.0f);

// @f4 0x142ac4870  game/ai/camera/PlayerCamera.cpp:79
// src: PC_PDB_2019 0x142ac4870: fCameraCasterTargetFurnitureSize_G. One definition, two functions: its dynamic initializer 0x142ac4870 and its atexit
// destructor 0x142bef4d0.
SettingT<INISettingCollection> fCameraCasterTargetFurnitureSize_G("fCameraCasterTargetFurnitureSize:Camera", 40.0f);

// @f4 0x142ac48e0  game/ai/camera/PlayerCamera.cpp:78
// src: PC_PDB_2019 0x142ac48e0: fCameraCasterTargetPASize_G. One definition, two functions: its dynamic initializer 0x142ac48e0 and its atexit
// destructor 0x142bef510.
SettingT<INISettingCollection> fCameraCasterTargetPASize_G("fCameraCasterTargetPASize:Camera", 15.0f);

// @f4 0x142ac4950  game/ai/camera/PlayerCamera.cpp:80
// src: PC_PDB_2019 0x142ac4950: fCameraCasterTargetSize_G. One definition, two functions: its dynamic initializer 0x142ac4950 and its atexit
// destructor 0x142bef550.
SettingT<INISettingCollection> fCameraCasterTargetSize_G("fCameraCasterTargetSize:Camera", 8.0f);

// @f4 0x142ac49c0  game/ai/camera/PlayerCamera.cpp:83
// src: PC_PDB_2019 0x142ac49c0: fCharControllerCheckHeightOffset_G. One definition, two functions: its dynamic initializer 0x142ac49c0 and its atexit
// destructor 0x142bef590.
SettingT<INISettingCollection> fCharControllerCheckHeightOffset_G("fCharControllerCheckHeightOffset:Camera", 124.0f);

// @f4 0x142ac4a30  game/ai/camera/PlayerCamera.cpp:98
// src: PC_PDB_2019 0x142ac4a30: fDefaultEyeHeightSC. One definition, two functions: its dynamic initializer 0x142ac4a30 and its atexit
// destructor 0x142bef5d0.
SettingT<INISettingCollection> fDefaultEyeHeightSC("fDefaultEyeHeight:Camera", 120.0f);

// @f4 0x142ac4aa0  game/ai/camera/PlayerCamera.cpp:94
// src: PC_PDB_2019 0x142ac4aa0: fHorseDismountYawCorrection. One definition, two functions: its dynamic initializer 0x142ac4aa0 and its atexit
// destructor 0x142bef610.
SettingT<INISettingCollection> fHorseDismountYawCorrection("fHorseDismountYawCorrection:Camera", 0.32f);

// @f4 0x142ac4bc0  game/ai/camera/PlayerCamera.cpp:85
// src: PC_PDB_2019 0x142ac4bc0: fMinTimeInvisible_G. One definition, two functions: its dynamic initializer 0x142ac4bc0 and its atexit
// destructor 0x142bef690.
SettingT<INISettingCollection> fMinTimeInvisible_G("fMinTimeInvisible:Camera", 0.05f);

// @f4 0x142ac4c30  game/ai/camera/PlayerCamera.cpp:96
// src: PC_PDB_2019 0x142ac4c30: fPitchZeroBlendTime_G. One definition, two functions: its dynamic initializer 0x142ac4c30 and its atexit
// destructor 0x142bef6d0.
SettingT<INISettingCollection> fPitchZeroBlendTime_G("fPitchZeroBlendTime:Camera", 0.75f);
