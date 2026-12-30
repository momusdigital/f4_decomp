// Functions of bshavok/BSClothUtils in the original source (src: PDB 1.10.155).
#include "f4_common.h"

// @f4 0x142af8200  bshavok/BSClothUtils.cpp:1096
namespace ns_init_BSClothUtils_fMaxBoneSpeedBeforeDefaultStiffness {
extern "C" __declspec(thread) uint32_t etMemContextS;
extern "C" void SettingT_INISettingCollection_InitCollection();
extern "C" int atexit_atonexit(void (*fn)());
extern "C" void __cdecl atexit_BSClothUtils_fMaxBoneSpeedBeforeDefaultStiffness();
extern "C" uint8_t BSClothUtils_fMaxBoneSpeedBeforeDefaultStiffness[];
extern "C" void** SettingT_INISettingCollection_pCollection;

// Initializes and registers the static INISetting entry.
// src: reasoned name
void RegisterINISetting() {
    uint32_t prev = etMemContextS;
    etMemContextS = 0x63;
    SettingT_INISettingCollection_InitCollection();
    ((void (__fastcall *)(void*, void*))((void**)SettingT_INISettingCollection_pCollection[0])[1])(SettingT_INISettingCollection_pCollection, &BSClothUtils_fMaxBoneSpeedBeforeDefaultStiffness);
    etMemContextS = prev;
    atexit_atonexit(atexit_BSClothUtils_fMaxBoneSpeedBeforeDefaultStiffness);
}
}   // namespace ns_init_BSClothUtils_fMaxBoneSpeedBeforeDefaultStiffness

// @f4 0x142af8270  bshavok/BSClothUtils.cpp:1093
namespace ns_init_BSClothUtils_fMaxRootAngleBeforeTeleport {
extern "C" __declspec(thread) uint32_t etMemContextS;
extern "C" void SettingT_INISettingCollection_InitCollection();
extern "C" int atexit_atonexit(void (*fn)());
extern "C" void __cdecl atexit_BSClothUtils_fMaxRootAngleBeforeTeleport();
extern "C" uint8_t BSClothUtils_fMaxRootAngleBeforeTeleport[];
extern "C" void** SettingT_INISettingCollection_pCollection;

// Initializes and registers the static INISetting entry.
// src: reasoned name
void RegisterINISetting() {
    uint32_t prev = etMemContextS;
    etMemContextS = 0x63;
    SettingT_INISettingCollection_InitCollection();
    ((void (__fastcall *)(void*, void*))((void**)SettingT_INISettingCollection_pCollection[0])[1])(SettingT_INISettingCollection_pCollection, &BSClothUtils_fMaxRootAngleBeforeTeleport);
    etMemContextS = prev;
    atexit_atonexit(atexit_BSClothUtils_fMaxRootAngleBeforeTeleport);
}
}   // namespace ns_init_BSClothUtils_fMaxRootAngleBeforeTeleport

// @f4 0x142af82e0  bshavok/BSClothUtils.cpp:1090
extern "C" __declspec(thread) uint32_t etMemContextS;
extern "C" void SettingT_INISettingCollection_InitCollection();
extern "C" int atexit_atonexit(void (*fn)());
extern "C" void __cdecl atexit_BSClothUtils_fMaxRootDistanceBeforeTeleport();
extern "C" uint8_t BSClothUtils_fMaxRootDistanceBeforeTeleport[];
extern "C" void** SettingT_INISettingCollection_pCollection;

// Initializes and registers the static INISetting entry.
// src: reasoned name
void RegisterINISetting() {
    uint32_t prev = etMemContextS;
    etMemContextS = 0x63;
    SettingT_INISettingCollection_InitCollection();
    ((void (__fastcall *)(void*, void*))((void**)SettingT_INISettingCollection_pCollection[0])[1])(SettingT_INISettingCollection_pCollection, &BSClothUtils_fMaxRootDistanceBeforeTeleport);
    etMemContextS = prev;
    atexit_atonexit(atexit_BSClothUtils_fMaxRootDistanceBeforeTeleport);
}
