// Functions of game/interface/menus/LockpickingMenu in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142accff0  game/interface/menus/LockpickingMenu.cpp:74
// src: PC_PDB_2019 0x142accff0: fLockCenterOffset. One definition, two functions: its dynamic initializer 0x142accff0 and its atexit
// destructor 0x142bf4240.
SettingT<INISettingCollection> fLockCenterOffset("fLockCenterOffset:Interface", 1.3f);

// @f4 0x142acd0d0  game/interface/menus/LockpickingMenu.cpp:68
// src: PC_PDB_2019 0x142acd0d0: fLockPositionX. One definition, two functions: its dynamic initializer 0x142acd0d0 and its atexit
// destructor 0x142bf42c0.
SettingT<INISettingCollection> fLockPositionX("fLockPositionX:Interface", 0.0f);

// @f4 0x142acd140  game/interface/menus/LockpickingMenu.cpp:69
// src: PC_PDB_2019 0x142acd140: fLockPositionY. One definition, two functions: its dynamic initializer 0x142acd140 and its atexit
// destructor 0x142bf4300.
SettingT<INISettingCollection> fLockPositionY("fLockPositionY:Interface", -10.0f);

// @f4 0x142acd1b0  game/interface/menus/LockpickingMenu.cpp:70
// src: PC_PDB_2019 0x142acd1b0: fLockPositionYWide. One definition, two functions: its dynamic initializer 0x142acd1b0 and its atexit
// destructor 0x142bf4340.
SettingT<INISettingCollection> fLockPositionYWide("fLockPositionYWide:Interface", 70.0f);

// @f4 0x142acd220  game/interface/menus/LockpickingMenu.cpp:71
// src: PC_PDB_2019 0x142acd220: fLockPositionZ. One definition, two functions: its dynamic initializer 0x142acd220 and its atexit
// destructor 0x142bf4380.
SettingT<INISettingCollection> fLockPositionZ("fLockPositionZ:Interface", 1.0f);

// @f4 0x142acd290  game/interface/menus/LockpickingMenu.cpp:77
// src: PC_PDB_2019 0x142acd290: fLockRotCenterOffsetX. One definition, two functions: its dynamic initializer 0x142acd290 and its atexit
// destructor 0x142bf43c0.
SettingT<INISettingCollection> fLockRotCenterOffsetX("fLockRotCenterOffsetX:Interface", -0.2f);

// @f4 0x142acd300  game/interface/menus/LockpickingMenu.cpp:78
// src: PC_PDB_2019 0x142acd300: fLockRotCenterOffsetZ. One definition, two functions: its dynamic initializer 0x142acd300 and its atexit
// destructor 0x142bf4400.
SettingT<INISettingCollection> fLockRotCenterOffsetZ("fLockRotCenterOffsetZ:Interface", 1.4f);

// @f4 0x142acd370  game/interface/menus/LockpickingMenu.cpp:65
// src: PC_PDB_2019 0x142acd370: fLockRotationSpeed. One definition, two functions: its dynamic initializer 0x142acd370 and its atexit
// destructor 0x142bf4440.
SettingT<INISettingCollection> fLockRotationSpeed("fLockRotationSpeed:Interface", 80.0f);

// @f4 0x142acd3e0  game/interface/menus/LockpickingMenu.cpp:86
// src: PC_PDB_2019 0x142acd3e0: fLockpickMenuLightDiffuseX. One definition, two functions: its dynamic initializer 0x142acd3e0 and its atexit
// destructor 0x142bf4480.
SettingT<INISettingCollection> fLockpickMenuLightDiffuseX("fLockpickMenuLightDiffuseX:Interface", 0.95f);

// @f4 0x142acd450  game/interface/menus/LockpickingMenu.cpp:87
// src: PC_PDB_2019 0x142acd450: fLockpickMenuLightDiffuseY. One definition, two functions: its dynamic initializer 0x142acd450 and its atexit
// destructor 0x142bf44c0.
SettingT<INISettingCollection> fLockpickMenuLightDiffuseY("fLockpickMenuLightDiffuseY:Interface", 0.984f);

// @f4 0x142acd4c0  game/interface/menus/LockpickingMenu.cpp:88
// src: PC_PDB_2019 0x142acd4c0: fLockpickMenuLightDiffuseZ. One definition, two functions: its dynamic initializer 0x142acd4c0 and its atexit
// destructor 0x142bf4500.
SettingT<INISettingCollection> fLockpickMenuLightDiffuseZ("fLockpickMenuLightDiffuseZ:Interface", 0.9f);

// @f4 0x142acd530  game/interface/menus/LockpickingMenu.cpp:83
// src: PC_PDB_2019 0x142acd530: fLockpickMenuLightPosX. One definition, two functions: its dynamic initializer 0x142acd530 and its atexit
// destructor 0x142bf4540.
SettingT<INISettingCollection> fLockpickMenuLightPosX("fLockpickMenuLightPosX:Interface", 30.0f);

// @f4 0x142acd5a0  game/interface/menus/LockpickingMenu.cpp:84
// src: PC_PDB_2019 0x142acd5a0: fLockpickMenuLightPosY. One definition, two functions: its dynamic initializer 0x142acd5a0 and its atexit
// destructor 0x142bf4580.
SettingT<INISettingCollection> fLockpickMenuLightPosY("fLockpickMenuLightPosY:Interface", -25.0f);

// @f4 0x142acd610  game/interface/menus/LockpickingMenu.cpp:85
// src: PC_PDB_2019 0x142acd610: fLockpickMenuLightPosZ. One definition, two functions: its dynamic initializer 0x142acd610 and its atexit
// destructor 0x142bf45c0.
SettingT<INISettingCollection> fLockpickMenuLightPosZ("fLockpickMenuLightPosZ:Interface", 100.0f);

// @f4 0x142acd680  game/interface/menus/LockpickingMenu.cpp:89
// src: PC_PDB_2019 0x142acd680: fLockpickMenuLightRadius. One definition, two functions: its dynamic initializer 0x142acd680 and its atexit
// destructor 0x142bf4600.
SettingT<INISettingCollection> fLockpickMenuLightRadius("fLockpickMenuLightRadius:Interface", 480.0f);

// @f4 0x142acd6f0  game/interface/menus/LockpickingMenu.cpp:90
extern "C" __declspec(thread) uint32_t etMemContextS;
extern "C" void SettingT_INISettingCollection_InitCollection();
extern "C" int atexit_atonexit(void (*fn)());
extern "C" void __cdecl atexit_fLockpickingBrightness();
extern "C" uint8_t fLockpickingBrightness[];
extern "C" void** SettingT_INISettingCollection_pCollection;

// Initializes and registers the static INISetting entry.
// src: reasoned name
void RegisterINISetting() {
    uint32_t prev = etMemContextS;
    etMemContextS = 0x63;
    SettingT_INISettingCollection_InitCollection();
    ((void (__fastcall *)(void*, void*))((void**)SettingT_INISettingCollection_pCollection[0])[1])(SettingT_INISettingCollection_pCollection, &fLockpickingBrightness);
    etMemContextS = prev;
    atexit_atonexit(atexit_fLockpickingBrightness);
}

// @f4 0x142acd780  game/interface/menus/LockpickingMenu.cpp:62
// src: PC_PDB_2019 0x142acd780: fPickMaxAngle. One definition, two functions: its dynamic initializer 0x142acd780 and its atexit
// destructor 0x142bf4680.
SettingT<GameSettingCollection> fPickMaxAngle("fPickMaxAngle", 90.0f);

// @f4 0x142acd860  game/interface/menus/LockpickingMenu.cpp:59
// src: PC_PDB_2019 0x142acd860: fPickRotationSpeed. One definition, two functions: its dynamic initializer 0x142acd860 and its atexit
// destructor 0x142bf4700.
SettingT<INISettingCollection> fPickRotationSpeed("fPickRotationSpeed:Interface", 400.0f);

// @f4 0x142acd910  game/interface/menus/LockpickingMenu.cpp:81
// src: PC_PDB_2019 0x142acd910: fUnlockDoorDelay. One definition, two functions: its dynamic initializer 0x142acd910 and its atexit
// destructor 0x142bf4740.
SettingT<INISettingCollection> fUnlockDoorDelay("fUnlockDoorDelay:Interface", 1.5f);
