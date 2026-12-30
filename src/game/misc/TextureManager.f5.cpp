// Functions of game/misc/TextureManager in the original source (src: PDB 1.10.155).
#include "f4_common.h"

// @f4 0x142aa48f0  game/misc/TextureManager.cpp:70
namespace ns_init_fTextureUpgradeDisabledMinSpeed {
extern "C" __declspec(thread) uint32_t etMemContextS;
extern "C" void SettingT_INISettingCollection_InitCollection();
extern "C" int atexit_atonexit(void (*fn)());
extern "C" void __cdecl atexit_fTextureUpgradeDisabledMinSpeed();
extern "C" uint8_t fTextureUpgradeDisabledMinSpeed[];
extern "C" void** SettingT_INISettingCollection_pCollection;

// Initializes and registers the static INISetting entry.
// src: reasoned name
void RegisterINISetting() {
    uint32_t prev = etMemContextS;
    etMemContextS = 0x63;
    SettingT_INISettingCollection_InitCollection();
    ((void (__fastcall *)(void*, void*))((void**)SettingT_INISettingCollection_pCollection[0])[1])(SettingT_INISettingCollection_pCollection, &fTextureUpgradeDisabledMinSpeed);
    etMemContextS = prev;
    atexit_atonexit(atexit_fTextureUpgradeDisabledMinSpeed);
}
}   // namespace ns_init_fTextureUpgradeDisabledMinSpeed

// @f4 0x142aa4960  game/misc/TextureManager.cpp:60
extern "C" __declspec(thread) uint32_t etMemContextS;
extern "C" void SettingT_INISettingCollection_InitCollection();
extern "C" int atexit_atonexit(void (*fn)());
extern "C" void __cdecl atexit_fUpdateTextureTime();
extern "C" uint8_t fUpdateTextureTime[];
extern "C" void** SettingT_INISettingCollection_pCollection;

// Initializes and registers the static INISetting entry.
// src: reasoned name
void RegisterINISetting() {
    uint32_t prev = etMemContextS;
    etMemContextS = 0x63;
    SettingT_INISettingCollection_InitCollection();
    ((void (__fastcall *)(void*, void*))((void**)SettingT_INISettingCollection_pCollection[0])[1])(SettingT_INISettingCollection_pCollection, &fUpdateTextureTime);
    etMemContextS = prev;
    atexit_atonexit(atexit_fUpdateTextureTime);
}
