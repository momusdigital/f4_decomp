// Functions of shared/formcomponents/TESActorBaseData in the original source (src: PDB 1.10.155).
#include "f4_common.h"

// @f4 0x1429ab350  shared/formcomponents/TESActorBaseData.cpp:91
struct SettingMgr {
    virtual void v0();
    virtual void Register(void* setting);
};

extern "C" {
extern __declspec(thread) uint32_t etMemContextS;
extern SettingMgr* SettingT_GameSettingCollection_pCollection;
extern uint8_t TESActorBaseData_fAlignGoodMinKarma;
void SettingT_GameSettingCollection_InitCollection();
void atexit_TESActorBaseData_fAlignGoodMinKarma();
int atexit_atonexit(void (*fn)());
}

// Initializes and registers an INI setting under TLS context 0x63.
// src: reasoned name
int init_TESActorBaseData_fAlignGoodMinKarma() {
    uint32_t prev = etMemContextS;
    etMemContextS = 0x63;
    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Register(&TESActorBaseData_fAlignGoodMinKarma);
    etMemContextS = prev;
    return atexit_atonexit(atexit_TESActorBaseData_fAlignGoodMinKarma);
}
