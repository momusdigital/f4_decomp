// Functions of shared/misc/LipSynchAnim in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x1429b2910  shared/misc/LipSynchAnim.cpp:221
struct SettingMgr {
    virtual void v0();
    virtual void Register(void* setting);
};

extern "C" {
extern __declspec(thread) uint32_t etMemContextS;
extern SettingMgr* SettingT_INISettingCollection_pCollection;
extern uint8_t fDialogueHeadRollExaggeration;
void SettingT_INISettingCollection_InitCollection();
void atexit_fDialogueHeadRollExaggeration();
int atexit_atonexit(void (*fn)());
}

// Initializes and registers an INI setting under TLS context 0x63.
// src: reasoned name
int init_fDialogueHeadRollExaggeration() {
    uint32_t prev = etMemContextS;
    etMemContextS = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Register(&fDialogueHeadRollExaggeration);
    etMemContextS = prev;
    return atexit_atonexit(atexit_fDialogueHeadRollExaggeration);
}
