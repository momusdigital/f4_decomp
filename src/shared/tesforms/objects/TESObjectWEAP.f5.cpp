// Functions of shared/tesforms/objects/TESObjectWEAP in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x1429c69c0  shared/tesforms/objects/TESObjectWEAP.cpp:128
namespace ns_init_f3PArrowTiltUpAngle {
struct SettingMgr {
    virtual void v0();
    virtual void Register(void* setting);
};

extern "C" {
extern __declspec(thread) uint32_t etMemContextS;
extern SettingMgr* SettingT_INISettingCollection_pCollection;
extern uint8_t f3PArrowTiltUpAngle;
void SettingT_INISettingCollection_InitCollection();
void atexit_f3PArrowTiltUpAngle();
int atexit_atonexit(void (*fn)());
}

// Initializes and registers an INI setting under TLS context 0x63.
// src: reasoned name
int init_f3PArrowTiltUpAngle() {
    uint32_t prev = etMemContextS;
    etMemContextS = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Register(&f3PArrowTiltUpAngle);
    etMemContextS = prev;
    return atexit_atonexit(atexit_f3PArrowTiltUpAngle);
}
}   // namespace ns_init_f3PArrowTiltUpAngle

// @f4 0x1429c6c80  shared/tesforms/objects/TESObjectWEAP.cpp:637
// src: PC_PDB_2019 0x1429c6c80: fCombatSneak2HSwordMult. One definition, two functions: its dynamic initializer 0x1429c6c80 and its atexit
// destructor 0x142b659d0.
SettingT<GameSettingCollection> fCombatSneak2HSwordMult("fCombatSneak2HSwordMult", 1.0f);

// @f4 0x1429c6cf0  shared/tesforms/objects/TESObjectWEAP.cpp:639
// src: PC_PDB_2019 0x1429c6cf0: fCombatSneakBowMult. One definition, two functions: its dynamic initializer 0x1429c6cf0 and its atexit
// destructor 0x142b65a10.
SettingT<GameSettingCollection> fCombatSneakBowMult("fCombatSneakBowMult", 2.0f);

// @f4 0x1429c6fd0  shared/tesforms/objects/tesobjectweapbridge.cxx:611
namespace ns_init_WeaponProperties_fPropModScaleWeapcAccuracyBonus {
struct SettingMgr {
    virtual void v0();
    virtual void Register(void* setting);
};

extern "C" {
extern __declspec(thread) uint32_t etMemContextS;
extern SettingMgr* SettingT_GameSettingCollection_pCollection;
extern uint8_t WeaponProperties_fPropModScaleWeapcAccuracyBonus;
void SettingT_GameSettingCollection_InitCollection();
void atexit_WeaponProperties_fPropModScaleWeapcAccuracyBonus();
int atexit_atonexit(void (*fn)());
}

// Initializes and registers an INI setting under TLS context 0x63.
// src: reasoned name
int init_WeaponProperties_fPropModScaleWeapcAccuracyBonus() {
    uint32_t prev = etMemContextS;
    etMemContextS = 0x63;
    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Register(&WeaponProperties_fPropModScaleWeapcAccuracyBonus);
    etMemContextS = prev;
    return atexit_atonexit(atexit_WeaponProperties_fPropModScaleWeapcAccuracyBonus);
}
}   // namespace ns_init_WeaponProperties_fPropModScaleWeapcAccuracyBonus

// @f4 0x1429c7190  shared/tesforms/objects/tesobjectweapbridge.cxx:618
namespace ns_init_WeaponProperties_fPropModScaleWeapeStaggerValue {
struct SettingMgr {
    virtual void v0();
    virtual void Register(void* setting);
};

extern "C" {
extern __declspec(thread) uint32_t etMemContextS;
extern SettingMgr* SettingT_GameSettingCollection_pCollection;
extern uint8_t WeaponProperties_fPropModScaleWeapeStaggerValue;
void SettingT_GameSettingCollection_InitCollection();
void atexit_WeaponProperties_fPropModScaleWeapeStaggerValue();
int atexit_atonexit(void (*fn)());
}

// Initializes and registers an INI setting under TLS context 0x63.
// src: reasoned name
int init_WeaponProperties_fPropModScaleWeapeStaggerValue() {
    uint32_t prev = etMemContextS;
    etMemContextS = 0x63;
    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Register(&WeaponProperties_fPropModScaleWeapeStaggerValue);
    etMemContextS = prev;
    return atexit_atonexit(atexit_WeaponProperties_fPropModScaleWeapeStaggerValue);
}
}   // namespace ns_init_WeaponProperties_fPropModScaleWeapeStaggerValue

// @f4 0x1429c7510  shared/tesforms/objects/tesobjectweapbridge.cxx:573
namespace ns_init_WeaponProperties_fPropModScaleWeapfAimModelMinConeDegrees {
struct SettingMgr {
    virtual void v0();
    virtual void Register(void* setting);
};

extern "C" {
extern __declspec(thread) uint32_t etMemContextS;
extern SettingMgr* SettingT_GameSettingCollection_pCollection;
extern uint8_t WeaponProperties_fPropModScaleWeapfAimModelMinConeDegrees;
void SettingT_GameSettingCollection_InitCollection();
void atexit_WeaponProperties_fPropModScaleWeapfAimModelMinConeDegrees();
int atexit_atonexit(void (*fn)());
}

// Initializes and registers an INI setting under TLS context 0x63.
// src: reasoned name
int init_WeaponProperties_fPropModScaleWeapfAimModelMinConeDegrees() {
    uint32_t prev = etMemContextS;
    etMemContextS = 0x63;
    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Register(&WeaponProperties_fPropModScaleWeapfAimModelMinConeDegrees);
    etMemContextS = prev;
    return atexit_atonexit(atexit_WeaponProperties_fPropModScaleWeapfAimModelMinConeDegrees);
}
}   // namespace ns_init_WeaponProperties_fPropModScaleWeapfAimModelMinConeDegrees

// @f4 0x1429c7b30  shared/tesforms/objects/tesobjectweapbridge.cxx:540
namespace ns_init_WeaponProperties_fPropModScaleWeapfDamageToWeaponMult {
struct SettingMgr {
    virtual void v0();
    virtual void Register(void* setting);
};

extern "C" {
extern __declspec(thread) uint32_t etMemContextS;
extern SettingMgr* SettingT_GameSettingCollection_pCollection;
extern uint8_t WeaponProperties_fPropModScaleWeapfDamageToWeaponMult;
void SettingT_GameSettingCollection_InitCollection();
void atexit_WeaponProperties_fPropModScaleWeapfDamageToWeaponMult();
int atexit_atonexit(void (*fn)());
}

// Initializes and registers an INI setting under TLS context 0x63.
// src: reasoned name
int init_WeaponProperties_fPropModScaleWeapfDamageToWeaponMult() {
    uint32_t prev = etMemContextS;
    etMemContextS = 0x63;
    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Register(&WeaponProperties_fPropModScaleWeapfDamageToWeaponMult);
    etMemContextS = prev;
    return atexit_atonexit(atexit_WeaponProperties_fPropModScaleWeapfDamageToWeaponMult);
}
}   // namespace ns_init_WeaponProperties_fPropModScaleWeapfDamageToWeaponMult

// @f4 0x1429c7f90  shared/tesforms/objects/tesobjectweapbridge.cxx:542
namespace ns_init_WeaponProperties_fPropModScaleWeapfSecondaryDamage {
struct SettingMgr {
    virtual void v0();
    virtual void Register(void* setting);
};

extern "C" {
extern __declspec(thread) uint32_t etMemContextS;
extern SettingMgr* SettingT_GameSettingCollection_pCollection;
extern uint8_t WeaponProperties_fPropModScaleWeapfSecondaryDamage;
void SettingT_GameSettingCollection_InitCollection();
void atexit_WeaponProperties_fPropModScaleWeapfSecondaryDamage();
int atexit_atonexit(void (*fn)());
}

// Initializes and registers an INI setting under TLS context 0x63.
// src: reasoned name
int init_WeaponProperties_fPropModScaleWeapfSecondaryDamage() {
    uint32_t prev = etMemContextS;
    etMemContextS = 0x63;
    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Register(&WeaponProperties_fPropModScaleWeapfSecondaryDamage);
    etMemContextS = prev;
    return atexit_atonexit(atexit_WeaponProperties_fPropModScaleWeapfSecondaryDamage);
}
}   // namespace ns_init_WeaponProperties_fPropModScaleWeapfSecondaryDamage

// @f4 0x1429c8690  shared/tesforms/objects/tesobjectweapbridge.cxx:605
namespace ns_init_WeaponProperties_fPropModScaleWeappNPCAddAmmoList {
struct SettingMgr {
    virtual void v0();
    virtual void Register(void* setting);
};

extern "C" {
extern __declspec(thread) uint32_t etMemContextS;
extern SettingMgr* SettingT_GameSettingCollection_pCollection;
extern uint8_t WeaponProperties_fPropModScaleWeappNPCAddAmmoList;
void SettingT_GameSettingCollection_InitCollection();
void atexit_WeaponProperties_fPropModScaleWeappNPCAddAmmoList();
int atexit_atonexit(void (*fn)());
}

// Initializes and registers an INI setting under TLS context 0x63.
// src: reasoned name
int init_WeaponProperties_fPropModScaleWeappNPCAddAmmoList() {
    uint32_t prev = etMemContextS;
    etMemContextS = 0x63;
    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Register(&WeaponProperties_fPropModScaleWeappNPCAddAmmoList);
    etMemContextS = prev;
    return atexit_atonexit(atexit_WeaponProperties_fPropModScaleWeappNPCAddAmmoList);
}
}   // namespace ns_init_WeaponProperties_fPropModScaleWeappNPCAddAmmoList

// @f4 0x1429c8850  shared/tesforms/objects/tesobjectweapbridge.cxx:570
namespace ns_init_WeaponProperties_fPropModScaleWeapuiValue {
struct SettingMgr {
    virtual void v0();
    virtual void Register(void* setting);
};

extern "C" {
extern __declspec(thread) uint32_t etMemContextS;
extern SettingMgr* SettingT_GameSettingCollection_pCollection;
extern uint8_t WeaponProperties_fPropModScaleWeapuiValue;
void SettingT_GameSettingCollection_InitCollection();
void atexit_WeaponProperties_fPropModScaleWeapuiValue();
int atexit_atonexit(void (*fn)());
}

// Initializes and registers an INI setting under TLS context 0x63.
// src: reasoned name
int init_WeaponProperties_fPropModScaleWeapuiValue() {
    uint32_t prev = etMemContextS;
    etMemContextS = 0x63;
    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Register(&WeaponProperties_fPropModScaleWeapuiValue);
    etMemContextS = prev;
    return atexit_atonexit(atexit_WeaponProperties_fPropModScaleWeapuiValue);
}
}   // namespace ns_init_WeaponProperties_fPropModScaleWeapuiValue
