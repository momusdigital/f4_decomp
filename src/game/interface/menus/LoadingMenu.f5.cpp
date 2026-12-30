// Functions of game/interface/menus/LoadingMenu in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142acb910  game/interface/menus/LoadingMenu.cpp:111
// src: PC_PDB_2019 0x142acb910: fLoadingMenuSceneLight2DiffuseColorB. One definition, two functions: its dynamic initializer 0x142acb910 and its atexit
// destructor 0x142bf34c0.
SettingT<INISettingCollection> fLoadingMenuSceneLight2DiffuseColorB("fLoadingMenuSceneLight2DiffuseColorB:Interface", 0.74f);

// @f4 0x142acb980  game/interface/menus/LoadingMenu.cpp:110
// src: PC_PDB_2019 0x142acb980: fLoadingMenuSceneLight2DiffuseColorG. One definition, two functions: its dynamic initializer 0x142acb980 and its atexit
// destructor 0x142bf3500.
SettingT<INISettingCollection> fLoadingMenuSceneLight2DiffuseColorG("fLoadingMenuSceneLight2DiffuseColorG:Interface", 0.78f);

// @f4 0x142acb9f0  game/interface/menus/LoadingMenu.cpp:109
// src: PC_PDB_2019 0x142acb9f0: fLoadingMenuSceneLight2DiffuseColorR. One definition, two functions: its dynamic initializer 0x142acb9f0 and its atexit
// destructor 0x142bf3540.
SettingT<INISettingCollection> fLoadingMenuSceneLight2DiffuseColorR("fLoadingMenuSceneLight2DiffuseColorR:Interface", 0.64f);

// @f4 0x142acba60  game/interface/menus/LoadingMenu.cpp:113
// src: PC_PDB_2019 0x142acba60: fLoadingMenuSceneLight2DimmerValue. One definition, two functions: its dynamic initializer 0x142acba60 and its atexit
// destructor 0x142bf3580.
SettingT<INISettingCollection> fLoadingMenuSceneLight2DimmerValue("fLoadingMenuSceneLight2DimmerValue:Interface", 12.0f);

// @f4 0x142acbad0  game/interface/menus/LoadingMenu.cpp:112
// src: PC_PDB_2019 0x142acbad0: fLoadingMenuSceneLight2Radius. One definition, two functions: its dynamic initializer 0x142acbad0 and its atexit
// destructor 0x142bf35c0.
SettingT<INISettingCollection> fLoadingMenuSceneLight2Radius("fLoadingMenuSceneLight2Radius:Interface", 4000.0f);

// @f4 0x142acbb40  game/interface/menus/LoadingMenu.cpp:114
// src: PC_PDB_2019 0x142acbb40: fLoadingMenuSceneLight2SpotFOV. One definition, two functions: its dynamic initializer 0x142acbb40 and its atexit
// destructor 0x142bf3600.
SettingT<INISettingCollection> fLoadingMenuSceneLight2SpotFOV("fLoadingMenuSceneLight2SpotFOV:Interface", 10.0f);

// @f4 0x142acbbb0  game/interface/menus/LoadingMenu.cpp:106
// src: PC_PDB_2019 0x142acbbb0: fLoadingMenuSceneLight2X. One definition, two functions: its dynamic initializer 0x142acbbb0 and its atexit
// destructor 0x142bf3640.
SettingT<INISettingCollection> fLoadingMenuSceneLight2X("fLoadingMenuSceneLight2X:Interface", 1450.0f);

// @f4 0x142acbc20  game/interface/menus/LoadingMenu.cpp:107
// src: PC_PDB_2019 0x142acbc20: fLoadingMenuSceneLight2Y. One definition, two functions: its dynamic initializer 0x142acbc20 and its atexit
// destructor 0x142bf3680.
SettingT<INISettingCollection> fLoadingMenuSceneLight2Y("fLoadingMenuSceneLight2Y:Interface", 2400.0f);

// @f4 0x142acbc90  game/interface/menus/LoadingMenu.cpp:108
// src: PC_PDB_2019 0x142acbc90: fLoadingMenuSceneLight2Z. One definition, two functions: its dynamic initializer 0x142acbc90 and its atexit
// destructor 0x142bf36c0.
SettingT<INISettingCollection> fLoadingMenuSceneLight2Z("fLoadingMenuSceneLight2Z:Interface", 1700.0f);

// @f4 0x142acbd00  game/interface/menus/LoadingMenu.cpp:121
// src: PC_PDB_2019 0x142acbd00: fLoadingMenuSceneLight3DiffuseColorB. One definition, two functions: its dynamic initializer 0x142acbd00 and its atexit
// destructor 0x142bf3700.
SettingT<INISettingCollection> fLoadingMenuSceneLight3DiffuseColorB("fLoadingMenuSceneLight3DiffuseColorB:Interface", 0.74f);

// @f4 0x142acbd70  game/interface/menus/LoadingMenu.cpp:120
// src: PC_PDB_2019 0x142acbd70: fLoadingMenuSceneLight3DiffuseColorG. One definition, two functions: its dynamic initializer 0x142acbd70 and its atexit
// destructor 0x142bf3740.
SettingT<INISettingCollection> fLoadingMenuSceneLight3DiffuseColorG("fLoadingMenuSceneLight3DiffuseColorG:Interface", 0.82f);

// @f4 0x142acbde0  game/interface/menus/LoadingMenu.cpp:119
// src: PC_PDB_2019 0x142acbde0: fLoadingMenuSceneLight3DiffuseColorR. One definition, two functions: its dynamic initializer 0x142acbde0 and its atexit
// destructor 0x142bf3780.
SettingT<INISettingCollection> fLoadingMenuSceneLight3DiffuseColorR("fLoadingMenuSceneLight3DiffuseColorR:Interface", 0.8f);

// @f4 0x142acbe50  game/interface/menus/LoadingMenu.cpp:123
// src: PC_PDB_2019 0x142acbe50: fLoadingMenuSceneLight3DimmerValue. One definition, two functions: its dynamic initializer 0x142acbe50 and its atexit
// destructor 0x142bf37c0.
SettingT<INISettingCollection> fLoadingMenuSceneLight3DimmerValue("fLoadingMenuSceneLight3DimmerValue:Interface", 1.2f);

// @f4 0x142acbec0  game/interface/menus/LoadingMenu.cpp:122
// src: PC_PDB_2019 0x142acbec0: fLoadingMenuSceneLight3Radius. One definition, two functions: its dynamic initializer 0x142acbec0 and its atexit
// destructor 0x142bf3800.
SettingT<INISettingCollection> fLoadingMenuSceneLight3Radius("fLoadingMenuSceneLight3Radius:Interface", 5000.0f);

// @f4 0x142acbf30  game/interface/menus/LoadingMenu.cpp:124
// src: PC_PDB_2019 0x142acbf30: fLoadingMenuSceneLight3SpotFOV. One definition, two functions: its dynamic initializer 0x142acbf30 and its atexit
// destructor 0x142bf3840.
SettingT<INISettingCollection> fLoadingMenuSceneLight3SpotFOV("fLoadingMenuSceneLight3SpotFOV:Interface", 10.0f);

// @f4 0x142acbfa0  game/interface/menus/LoadingMenu.cpp:116
// src: PC_PDB_2019 0x142acbfa0: fLoadingMenuSceneLight3X. One definition, two functions: its dynamic initializer 0x142acbfa0 and its atexit
// destructor 0x142bf3880.
SettingT<INISettingCollection> fLoadingMenuSceneLight3X("fLoadingMenuSceneLight3X:Interface", 400.0f);

// @f4 0x142acc010  game/interface/menus/LoadingMenu.cpp:117
// src: PC_PDB_2019 0x142acc010: fLoadingMenuSceneLight3Y. One definition, two functions: its dynamic initializer 0x142acc010 and its atexit
// destructor 0x142bf38c0.
SettingT<INISettingCollection> fLoadingMenuSceneLight3Y("fLoadingMenuSceneLight3Y:Interface", -800.0f);

// @f4 0x142acc080  game/interface/menus/LoadingMenu.cpp:118
// src: PC_PDB_2019 0x142acc080: fLoadingMenuSceneLight3Z. One definition, two functions: its dynamic initializer 0x142acc080 and its atexit
// destructor 0x142bf3900.
SettingT<INISettingCollection> fLoadingMenuSceneLight3Z("fLoadingMenuSceneLight3Z:Interface", 220.0f);

// @f4 0x142acc0f0  game/interface/menus/LoadingMenu.cpp:101
// src: PC_PDB_2019 0x142acc0f0: fLoadingMenuSceneLightDiffuseColorB. One definition, two functions: its dynamic initializer 0x142acc0f0 and its atexit
// destructor 0x142bf3940.
SettingT<INISettingCollection> fLoadingMenuSceneLightDiffuseColorB("fLoadingMenuSceneLightDiffuseColorB:Interface", 0.9f);

// @f4 0x142acc160  game/interface/menus/LoadingMenu.cpp:100
// src: PC_PDB_2019 0x142acc160: fLoadingMenuSceneLightDiffuseColorG. One definition, two functions: its dynamic initializer 0x142acc160 and its atexit
// destructor 0x142bf3980.
SettingT<INISettingCollection> fLoadingMenuSceneLightDiffuseColorG("fLoadingMenuSceneLightDiffuseColorG:Interface", 1.0f);

// @f4 0x142acc1d0  game/interface/menus/LoadingMenu.cpp:99
// src: PC_PDB_2019 0x142acc1d0: fLoadingMenuSceneLightDiffuseColorR. One definition, two functions: its dynamic initializer 0x142acc1d0 and its atexit
// destructor 0x142bf39c0.
SettingT<INISettingCollection> fLoadingMenuSceneLightDiffuseColorR("fLoadingMenuSceneLightDiffuseColorR:Interface", 1.0f);

// @f4 0x142acc240  game/interface/menus/LoadingMenu.cpp:103
// src: PC_PDB_2019 0x142acc240: fLoadingMenuSceneLightDimmerValue. One definition, two functions: its dynamic initializer 0x142acc240 and its atexit
// destructor 0x142bf3a00.
SettingT<INISettingCollection> fLoadingMenuSceneLightDimmerValue("fLoadingMenuSceneLightDimmerValue:Interface", 8.5f);

// @f4 0x142acc2b0  game/interface/menus/LoadingMenu.cpp:102
// src: PC_PDB_2019 0x142acc2b0: fLoadingMenuSceneLightRadius. One definition, two functions: its dynamic initializer 0x142acc2b0 and its atexit
// destructor 0x142bf3a40.
SettingT<INISettingCollection> fLoadingMenuSceneLightRadius("fLoadingMenuSceneLightRadius:Interface", 5000.0f);

// @f4 0x142acc390  game/interface/menus/LoadingMenu.cpp:96
// src: PC_PDB_2019 0x142acc390: fLoadingMenuSceneLightX. One definition, two functions: its dynamic initializer 0x142acc390 and its atexit
// destructor 0x142bf3ac0.
SettingT<INISettingCollection> fLoadingMenuSceneLightX("fLoadingMenuSceneLightX:Interface", -1800.0f);

// @f4 0x142acc400  game/interface/menus/LoadingMenu.cpp:97
// src: PC_PDB_2019 0x142acc400: fLoadingMenuSceneLightY. One definition, two functions: its dynamic initializer 0x142acc400 and its atexit
// destructor 0x142bf3b00.
SettingT<INISettingCollection> fLoadingMenuSceneLightY("fLoadingMenuSceneLightY:Interface", 1000.0f);

// @f4 0x142acc470  game/interface/menus/LoadingMenu.cpp:98
// src: PC_PDB_2019 0x142acc470: fLoadingMenuSceneLightZ. One definition, two functions: its dynamic initializer 0x142acc470 and its atexit
// destructor 0x142bf3b40.
SettingT<INISettingCollection> fLoadingMenuSceneLightZ("fLoadingMenuSceneLightZ:Interface", 1500.0f);

// @f4 0x142acc4e0  game/interface/menus/LoadingMenu.cpp:83
// src: PC_PDB_2019 0x142acc4e0: fLoadingModel_DefaultSpinRate. One definition, two functions: its dynamic initializer 0x142acc4e0 and its atexit
// destructor 0x142bf3b80.
SettingT<INISettingCollection> fLoadingModel_DefaultSpinRate("fLoadingModel_DefaultSpinRate:Interface", 0.08f);

// @f4 0x142acc550  game/interface/menus/LoadingMenu.cpp:77
// src: PC_PDB_2019 0x142acc550: fLoadingModel_KeyToPanSpeed. One definition, two functions: its dynamic initializer 0x142acc550 and its atexit
// destructor 0x142bf3bc0.
SettingT<INISettingCollection> fLoadingModel_KeyToPanSpeed("fLoadingModel_MouseToRotateSpeed:Interface", 0.005f);

// @f4 0x142acc5c0  game/interface/menus/LoadingMenu.cpp:92
// src: PC_PDB_2019 0x142acc5c0: fLoadingModel_MaxScreenThresholdX. One definition, two functions: its dynamic initializer 0x142acc5c0 and its atexit
// destructor 0x142bf3c00.
SettingT<INISettingCollection> fLoadingModel_MaxScreenThresholdX("fLoadingModel_MaxScreenThresholdX:Interface", 0.85f);

// @f4 0x142acc630  game/interface/menus/LoadingMenu.cpp:94
// src: PC_PDB_2019 0x142acc630: fLoadingModel_MaxScreenThresholdY. One definition, two functions: its dynamic initializer 0x142acc630 and its atexit
// destructor 0x142bf3c40.
SettingT<INISettingCollection> fLoadingModel_MaxScreenThresholdY("fLoadingModel_MaxScreenThresholdX:Interface", 0.65f);

// @f4 0x142acc6a0  game/interface/menus/LoadingMenu.cpp:87
// src: PC_PDB_2019 0x142acc6a0: fLoadingModel_MaxZoomDistance. One definition, two functions: its dynamic initializer 0x142acc6a0 and its atexit
// destructor 0x142bf3c80.
SettingT<INISettingCollection> fLoadingModel_MaxZoomDistance("fLoadingModel_MaxZoomDistance:Interface", 1.0f);

// @f4 0x142acc710  game/interface/menus/LoadingMenu.cpp:91
// src: PC_PDB_2019 0x142acc710: fLoadingModel_MinScreenThresholdX. One definition, two functions: its dynamic initializer 0x142acc710 and its atexit
// destructor 0x142bf3cc0.
SettingT<INISettingCollection> fLoadingModel_MinScreenThresholdX("fLoadingModel_MinScreenThresholdX:Interface", 0.15f);

// @f4 0x142acc780  game/interface/menus/LoadingMenu.cpp:93
// src: PC_PDB_2019 0x142acc780: fLoadingModel_MinScreenThresholdY. One definition, two functions: its dynamic initializer 0x142acc780 and its atexit
// destructor 0x142bf3d00.
SettingT<INISettingCollection> fLoadingModel_MinScreenThresholdY("fLoadingModel_MinScreenThresholdX:Interface", 0.35f);

// @f4 0x142acc7f0  game/interface/menus/LoadingMenu.cpp:88
// src: PC_PDB_2019 0x142acc7f0: fLoadingModel_MinZoomDistance. One definition, two functions: its dynamic initializer 0x142acc7f0 and its atexit
// destructor 0x142bf3d40.
SettingT<INISettingCollection> fLoadingModel_MinZoomDistance("fLoadingModel_MinZoomDistance:Interface", -1.0f);

// @f4 0x142acc860  game/interface/menus/LoadingMenu.cpp:78
// src: PC_PDB_2019 0x142acc860: fLoadingModel_MouseToRotateSpeed. One definition, two functions: its dynamic initializer 0x142acc860 and its atexit
// destructor 0x142bf3d80.
SettingT<INISettingCollection> fLoadingModel_MouseToRotateSpeed("fLoadingModel_MouseToRotateSpeed:Interface", 0.1f);

// @f4 0x142acc8d0  game/interface/menus/LoadingMenu.cpp:79
// src: PC_PDB_2019 0x142acc8d0: fLoadingModel_MouseToZoomSpeed. One definition, two functions: its dynamic initializer 0x142acc8d0 and its atexit
// destructor 0x142bf3dc0.
SettingT<INISettingCollection> fLoadingModel_MouseToZoomSpeed("fLoadingModel_MouseToZoomSpeed:Interface", 0.025f);

// @f4 0x142acca20  game/interface/menus/LoadingMenu.cpp:80
// src: PC_PDB_2019 0x142acca20: fLoadingModel_ThumbstickToRotateSpeed. One definition, two functions: its dynamic initializer 0x142acca20 and its atexit
// destructor 0x142bf3e80.
SettingT<INISettingCollection> fLoadingModel_ThumbstickToRotateSpeed("fLoadingModel_ThumbstickToRotateSpeed:Interface", 0.6f);
