// Functions of bshavok/bhkCharacterController in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142af7ba0  bshavok/bhkCharacterController.cpp:510
namespace ns_init_bhkCharacterController_fCharControllerWarpDistSqr {
extern "C" __declspec(thread) uint32_t etMemContextS;
extern "C" void SettingT_INISettingCollection_InitCollection();
extern "C" int atexit_atonexit(void (*fn)());
extern "C" void __cdecl atexit_bhkCharacterController_fCharControllerWarpDistSqr();
extern "C" uint8_t bhkCharacterController_fCharControllerWarpDistSqr[];
extern "C" void** SettingT_INISettingCollection_pCollection;

// Initializes and registers the static INISetting entry.
// src: reasoned name
void RegisterINISetting() {
    uint32_t prev = etMemContextS;
    etMemContextS = 0x63;
    SettingT_INISettingCollection_InitCollection();
    ((void (__fastcall *)(void*, void*))((void**)SettingT_INISettingCollection_pCollection[0])[1])(SettingT_INISettingCollection_pCollection, &bhkCharacterController_fCharControllerWarpDistSqr);
    etMemContextS = prev;
    atexit_atonexit(atexit_bhkCharacterController_fCharControllerWarpDistSqr);
}
}   // namespace ns_init_bhkCharacterController_fCharControllerWarpDistSqr

// @f4 0x142af7cd0  bshavok/bhkCharacterController.cpp:3183
namespace ns_init_fGoodPosCastCheckDepthS {
extern "C" __declspec(thread) uint32_t etMemContextS;
extern "C" void SettingT_INISettingCollection_InitCollection();
extern "C" int atexit_atonexit(void (*fn)());
extern "C" void __cdecl atexit_fGoodPosCastCheckDepthS();
extern "C" uint8_t fGoodPosCastCheckDepthS[];
extern "C" void** SettingT_INISettingCollection_pCollection;

// Initializes and registers the static INISetting entry.
// src: reasoned name
void RegisterINISetting() {
    uint32_t prev = etMemContextS;
    etMemContextS = 0x63;
    SettingT_INISettingCollection_InitCollection();
    ((void (__fastcall *)(void*, void*))((void**)SettingT_INISettingCollection_pCollection[0])[1])(SettingT_INISettingCollection_pCollection, &fGoodPosCastCheckDepthS);
    etMemContextS = prev;
    atexit_atonexit(atexit_fGoodPosCastCheckDepthS);
}
}   // namespace ns_init_fGoodPosCastCheckDepthS

// @f4 0x142af7d40  bshavok/bhkCharacterController.cpp:3182
extern "C" __declspec(thread) uint32_t etMemContextS;
extern "C" void SettingT_INISettingCollection_InitCollection();
extern "C" int atexit_atonexit(void (*fn)());
extern "C" void __cdecl atexit_fGoodPosCheckDepthS();
extern "C" uint8_t fGoodPosCheckDepthS[];
extern "C" void** SettingT_INISettingCollection_pCollection;

// Initializes and registers the static INISetting entry.
// src: reasoned name
void RegisterINISetting() {
    uint32_t prev = etMemContextS;
    etMemContextS = 0x63;
    SettingT_INISettingCollection_InitCollection();
    ((void (__fastcall *)(void*, void*))((void**)SettingT_INISettingCollection_pCollection[0])[1])(SettingT_INISettingCollection_pCollection, &fGoodPosCheckDepthS);
    etMemContextS = prev;
    atexit_atonexit(atexit_fGoodPosCheckDepthS);
}

// @f4 0x142af7db0  bshavok/bhkCharacterController.cpp:3437
namespace ns_init_fStepHeightModifier {
extern "C" __declspec(thread) uint32_t etMemContextS;
extern "C" void SettingT_INISettingCollection_InitCollection();
extern "C" int atexit_atonexit(void (*fn)());
extern "C" void __cdecl atexit_fStepHeightModifier();
extern "C" uint8_t fStepHeightModifier[];
extern "C" void** SettingT_INISettingCollection_pCollection;

// Initializes and registers the static INISetting entry.
// src: reasoned name
void RegisterINISetting() {
    uint32_t prev = etMemContextS;
    etMemContextS = 0x63;
    SettingT_INISettingCollection_InitCollection();
    ((void (__fastcall *)(void*, void*))((void**)SettingT_INISettingCollection_pCollection[0])[1])(SettingT_INISettingCollection_pCollection, &fStepHeightModifier);
    etMemContextS = prev;
    atexit_atonexit(atexit_fStepHeightModifier);
}
}   // namespace ns_init_fStepHeightModifier
