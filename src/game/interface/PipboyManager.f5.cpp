// Functions of game/interface/PipboyManager in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142a8ff10  game/interface/PipboyManager.cpp:105
// src: PC_PDB_2019 0x142a8ff10: fPipboy3DItemPAScale. One definition, two functions: its dynamic initializer 0x142a8ff10 and its atexit
// destructor 0x142bd2c60.
SettingT<INISettingCollection> fPipboy3DItemPAScale("fPipboy3DItemScreenScale:Interface", 0.5f);

// @f4 0x142a8ff80  game/interface/PipboyManager.cpp:103
// src: PC_PDB_2019 0x142a8ff80: fPipboy3DItemPAScreenPosX. One definition, two functions: its dynamic initializer 0x142a8ff80 and its atexit
// destructor 0x142bd2ca0.
SettingT<INISettingCollection> fPipboy3DItemPAScreenPosX("fPipboy3DItemScreenPosX:Interface", 0.7f);

// @f4 0x142a8fff0  game/interface/PipboyManager.cpp:104
// src: PC_PDB_2019 0x142a8fff0: fPipboy3DItemPAScreenPosY. One definition, two functions: its dynamic initializer 0x142a8fff0 and its atexit
// destructor 0x142bd2ce0.
SettingT<INISettingCollection> fPipboy3DItemPAScreenPosY("fPipboy3DItemScreenPosY:Interface", 0.4f);

// @f4 0x142a90060  game/interface/PipboyManager.cpp:102
// src: PC_PDB_2019 0x142a90060: fPipboy3DItemScale. One definition, two functions: its dynamic initializer 0x142a90060 and its atexit
// destructor 0x142bd2d20.
SettingT<INISettingCollection> fPipboy3DItemScale("fPipboy3DItemScreenScale:Interface", 0.6f);

// @f4 0x142a900d0  game/interface/PipboyManager.cpp:100
// src: PC_PDB_2019 0x142a900d0: fPipboy3DItemScreenPosX. One definition, two functions: its dynamic initializer 0x142a900d0 and its atexit
// destructor 0x142bd2d60.
SettingT<INISettingCollection> fPipboy3DItemScreenPosX("fPipboy3DItemScreenPosX:Interface", 0.72f);

// @f4 0x142a90140  game/interface/PipboyManager.cpp:101
// src: PC_PDB_2019 0x142a90140: fPipboy3DItemScreenPosY. One definition, two functions: its dynamic initializer 0x142a90140 and its atexit
// destructor 0x142bd2da0.
SettingT<INISettingCollection> fPipboy3DItemScreenPosY("fPipboy3DItemScreenPosY:Interface", 0.35f);

// @f4 0x142a901b0  game/interface/PipboyManager.cpp:88
// src: PC_PDB_2019 0x142a901b0: fPipboyFlickerBrightness. One definition, two functions: its dynamic initializer 0x142a901b0 and its atexit
// destructor 0x142bd2de0.
SettingT<INISettingCollection> fPipboyFlickerBrightness("fPipboyFlickerBrightness:Pipboy", -0.1f);

// @f4 0x142a90220  game/interface/PipboyManager.cpp:90
// src: PC_PDB_2019 0x142a90220: fPipboyFlickerDelayMax. One definition, two functions: its dynamic initializer 0x142a90220 and its atexit
// destructor 0x142bd2e20.
SettingT<INISettingCollection> fPipboyFlickerDelayMax("fPipboyFlickerDelayMax:Pipboy", 25.0f);

// @f4 0x142a90290  game/interface/PipboyManager.cpp:89
// src: PC_PDB_2019 0x142a90290: fPipboyFlickerDelayMin. One definition, two functions: its dynamic initializer 0x142a90290 and its atexit
// destructor 0x142bd2e60.
SettingT<INISettingCollection> fPipboyFlickerDelayMin("fPipboyFlickerDelayMin:Pipboy", 15.0f);

// @f4 0x142a90300  game/interface/PipboyManager.cpp:92
// src: PC_PDB_2019 0x142a90300: fPipboyFlickerDurationMax. One definition, two functions: its dynamic initializer 0x142a90300 and its atexit
// destructor 0x142bd2ea0.
SettingT<INISettingCollection> fPipboyFlickerDurationMax("fPipboyFlickerDurationMax:Pipboy", 0.6f);

// @f4 0x142a90370  game/interface/PipboyManager.cpp:91
// src: PC_PDB_2019 0x142a90370: fPipboyFlickerDurationMin. One definition, two functions: its dynamic initializer 0x142a90370 and its atexit
// destructor 0x142bd2ee0.
SettingT<INISettingCollection> fPipboyFlickerDurationMin("fPipboyFlickerDurationMin:Pipboy", 0.1f);

// @f4 0x142a90450  game/interface/PipboyManager.cpp:82
// src: PC_PDB_2019 0x142a90450: fPipboyLargeBurstFadeRate. One definition, two functions: its dynamic initializer 0x142a90450 and its atexit
// destructor 0x142bd2f60.
SettingT<INISettingCollection> fPipboyLargeBurstFadeRate("fPipboyLargeBurstFadeRate:Pipboy", 4.0f);

// @f4 0x142a904c0  game/interface/PipboyManager.cpp:81
// src: PC_PDB_2019 0x142a904c0: fPipboyLargeBurstIntensity. One definition, two functions: its dynamic initializer 0x142a904c0 and its atexit
// destructor 0x142bd2fa0.
SettingT<INISettingCollection> fPipboyLargeBurstIntensity("fPipboyLargeBurstIntensity:Pipboy", 1.0f);

// @f4 0x142a90530  game/interface/PipboyManager.cpp:71
// src: PC_PDB_2019 0x142a90530: fPipboyLoopFadeTimeSeconds. One definition, two functions: its dynamic initializer 0x142a90530 and its atexit
// destructor 0x142bd2fe0.
SettingT<INISettingCollection> fPipboyLoopFadeTimeSeconds("fPipboyLoopFadeTimeSeconds:Pipboy", 0.5f);

// @f4 0x142a905a0  game/interface/PipboyManager.cpp:118
// src: PC_PDB_2019 0x142a905a0: fPipboyMouseAdjust. One definition, two functions: its dynamic initializer 0x142a905a0 and its atexit
// destructor 0x142bd3020.
SettingT<INISettingCollection> fPipboyMouseAdjust("fPipboyMouseAdjust:Pipboy", 0.1f);

// @f4 0x142a90610  game/interface/PipboyManager.cpp:117
// src: PC_PDB_2019 0x142a90610: fPipboyMouseRotateSpeed. One definition, two functions: its dynamic initializer 0x142a90610 and its atexit
// destructor 0x142bd3060.
SettingT<INISettingCollection> fPipboyMouseRotateSpeed("fPipboyMouseRotateSpeed:Pipboy", 0.000125f);

// @f4 0x142a906f0  game/interface/PipboyManager.cpp:86
// src: PC_PDB_2019 0x142a906f0: fPipboyPulseRate. One definition, two functions: its dynamic initializer 0x142a906f0 and its atexit
// destructor 0x142bd30e0.
SettingT<INISettingCollection> fPipboyPulseRate("fPipboyPulseRate:Pipboy", 0.5f);

// @f4 0x142a90760  game/interface/PipboyManager.cpp:73
// src: PC_PDB_2019 0x142a90760: fPipboyRotateFollowSpeed. One definition, two functions: its dynamic initializer 0x142a90760 and its atexit
// destructor 0x142bd3120.
SettingT<INISettingCollection> fPipboyRotateFollowSpeed("fPipboyRotateFollowSpeed:Pipboy", 1.1f);

// @f4 0x142a907d0  game/interface/PipboyManager.cpp:74
// src: PC_PDB_2019 0x142a907d0: fPipboyRotateSpeed. One definition, two functions: its dynamic initializer 0x142a907d0 and its atexit
// destructor 0x142bd3160.
SettingT<INISettingCollection> fPipboyRotateSpeed("fPipboyRotateSpeed:Pipboy", 0.5f);

// @f4 0x142a90840  game/interface/PipboyManager.cpp:72
// src: PC_PDB_2019 0x142a90840: fPipboyScanlineFrequency. One definition, two functions: its dynamic initializer 0x142a90840 and its atexit
// destructor 0x142bd31a0.
SettingT<INISettingCollection> fPipboyScanlineFrequency("fScanlineFrequency:Pipboy", 200.0f);

// @f4 0x142a908b0  game/interface/PipboyManager.cpp:76
// src: PC_PDB_2019 0x142a908b0: fPipboyScreenDiffuseIntensity. One definition, two functions: its dynamic initializer 0x142a908b0 and its atexit
// destructor 0x142bd31e0.
SettingT<INISettingCollection> fPipboyScreenDiffuseIntensity("fPipboyScreenDiffuseIntensity:Display", 0.15f);

// @f4 0x142a90920  game/interface/PipboyManager.cpp:77
// src: PC_PDB_2019 0x142a90920: fPipboyScreenDiffuseIntensityPA. One definition, two functions: its dynamic initializer 0x142a90920 and its atexit
// destructor 0x142bd3220.
SettingT<INISettingCollection> fPipboyScreenDiffuseIntensityPA("fPipboyScreenDiffuseIntensityPA:Display", 1.0f);

// @f4 0x142a90990  game/interface/PipboyManager.cpp:78
// src: PC_PDB_2019 0x142a90990: fPipboyScreenEmitIntensity. One definition, two functions: its dynamic initializer 0x142a90990 and its atexit
// destructor 0x142bd3260.
SettingT<INISettingCollection> fPipboyScreenEmitIntensity("fPipboyScreenEmitIntensity:Display", 1.25f);

// @f4 0x142a90a00  game/interface/PipboyManager.cpp:79
// src: PC_PDB_2019 0x142a90a00: fPipboyScreenEmitIntensityPA. One definition, two functions: its dynamic initializer 0x142a90a00 and its atexit
// destructor 0x142bd32a0.
SettingT<INISettingCollection> fPipboyScreenEmitIntensityPA("fPipboyScreenEmitIntensityPA:Display", 3.0f);

// @f4 0x142a90a70  game/interface/PipboyManager.cpp:97
// src: PC_PDB_2019 0x142a90a70: fPipboyShudderDuration. One definition, two functions: its dynamic initializer 0x142a90a70 and its atexit
// destructor 0x142bd32e0.
SettingT<INISettingCollection> fPipboyShudderDuration("fPipboyShudderDuration:Pipboy", 16.0f);

// @f4 0x142a90ae0  game/interface/PipboyManager.cpp:96
// src: PC_PDB_2019 0x142a90ae0: fPipboyShudderIntensity. One definition, two functions: its dynamic initializer 0x142a90ae0 and its atexit
// destructor 0x142bd3320.
SettingT<INISettingCollection> fPipboyShudderIntensity("fPipboyShudderIntensity:Pipboy", 0.2f);

// @f4 0x142a90bc0  game/interface/PipboyManager.cpp:83
// src: PC_PDB_2019 0x142a90bc0: fPipboySmallBurstIntensity. One definition, two functions: its dynamic initializer 0x142a90bc0 and its atexit
// destructor 0x142bd33a0.
SettingT<INISettingCollection> fPipboySmallBurstIntensity("fPipboySmallBurstIntensity:Pipboy", 0.25f);

// @f4 0x142a90c30  game/interface/PipboyManager.cpp:99
// src: PC_PDB_2019 0x142a90c30: fPipboyVerticalHoldCount. One definition, two functions: its dynamic initializer 0x142a90c30 and its atexit
// destructor 0x142bd33e0.
SettingT<INISettingCollection> fPipboyVerticalHoldCount("fPipboyVerticalHoldCount:Pipboy", 3.0f);

// @f4 0x142a90ca0  game/interface/PipboyManager.cpp:98
// src: PC_PDB_2019 0x142a90ca0: fPipboyVerticalHoldRate. One definition, two functions: its dynamic initializer 0x142a90ca0 and its atexit
// destructor 0x142bd3420.
SettingT<INISettingCollection> fPipboyVerticalHoldRate("fPipboyVerticalHoldRate:Pipboy", 8.0f);

// @f4 0x142a90d10  game/interface/PipboyManager.cpp:95
// src: PC_PDB_2019 0x142a90d10: fPipboyVerticalScanDelayMax. One definition, two functions: its dynamic initializer 0x142a90d10 and its atexit
// destructor 0x142bd3460.
SettingT<INISettingCollection> fPipboyVerticalScanDelayMax("fPipboyVerticalScanDelayMax:Pipboy", 10.0f);

// @f4 0x142a90d80  game/interface/PipboyManager.cpp:94
// src: PC_PDB_2019 0x142a90d80: fPipboyVerticalScanDelayMin. One definition, two functions: its dynamic initializer 0x142a90d80 and its atexit
// destructor 0x142bd34a0.
SettingT<INISettingCollection> fPipboyVerticalScanDelayMin("fPipboyVerticalScanDelayMin:Pipboy", 3.0f);

// @f4 0x142a90df0  game/interface/PipboyManager.cpp:93
// src: PC_PDB_2019 0x142a90df0: fPipboyVerticalScanRate. One definition, two functions: its dynamic initializer 0x142a90df0 and its atexit
// destructor 0x142bd34e0.
SettingT<INISettingCollection> fPipboyVerticalScanRate("fPipboyVerticalScanRate:Pipboy", 0.5f);
