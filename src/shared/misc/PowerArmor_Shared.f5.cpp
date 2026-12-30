// Functions of shared/misc/PowerArmor_Shared in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x1429b3740  shared/misc/PowerArmor_Shared.cpp:74
struct SettingMgr {
    virtual void v0();
    virtual void Register(void* setting);
};

extern "C" {
extern __declspec(thread) uint32_t etMemContextS;
extern SettingMgr* SettingT_GameSettingCollection_pCollection;
extern uint8_t PowerArmor_fWorkbenchMaxPowerArmorDistance;
void SettingT_GameSettingCollection_InitCollection();
void atexit_PowerArmor_fWorkbenchMaxPowerArmorDistance();
int atexit_atonexit(void (*fn)());
}

// Initializes and registers an INI setting under TLS context 0x63.
// src: reasoned name
int init_PowerArmor_fWorkbenchMaxPowerArmorDistance() {
    uint32_t prev = etMemContextS;
    etMemContextS = 0x63;
    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Register(&PowerArmor_fWorkbenchMaxPowerArmorDistance);
    etMemContextS = prev;
    return atexit_atonexit(atexit_PowerArmor_fWorkbenchMaxPowerArmorDistance);
}
