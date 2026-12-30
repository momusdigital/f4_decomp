// Functions of bsshader/visibility/BSPrecomputedVisibility in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142b499f0  bsshader/visibility/BSPrecomputedVisibility.cpp:282
namespace ns_init_BSPrecomputedVisibility_fAccurateOcclusionThresholdDefault {
extern "C" __declspec(thread) uint32_t etMemContextS;
extern "C" void SettingT_INISettingCollection_InitCollection();
extern "C" int atexit_atonexit(void (*fn)());
extern "C" void __cdecl atexit_BSPrecomputedVisibility_fAccurateOcclusionThresholdDefault();
extern "C" uint8_t BSPrecomputedVisibility_fAccurateOcclusionThresholdDefault[];
extern "C" void** SettingT_INISettingCollection_pCollection;

// Initializes and registers the static INISetting entry.
// src: reasoned name
void RegisterINISetting() {
    uint32_t prev = etMemContextS;
    etMemContextS = 0x63;
    SettingT_INISettingCollection_InitCollection();
    ((void (__fastcall *)(void*, void*))((void**)SettingT_INISettingCollection_pCollection[0])[1])(SettingT_INISettingCollection_pCollection, &BSPrecomputedVisibility_fAccurateOcclusionThresholdDefault);
    etMemContextS = prev;
    atexit_atonexit(atexit_BSPrecomputedVisibility_fAccurateOcclusionThresholdDefault);
}
}   // namespace ns_init_BSPrecomputedVisibility_fAccurateOcclusionThresholdDefault

// @f4 0x142b49a60  bsshader/visibility/BSPrecomputedVisibility.cpp:266
namespace ns_init_BSPrecomputedVisibility_fPreVisCameraBufferNear {
extern "C" __declspec(thread) uint32_t etMemContextS;
extern "C" void SettingT_INISettingCollection_InitCollection();
extern "C" int atexit_atonexit(void (*fn)());
extern "C" void __cdecl atexit_BSPrecomputedVisibility_fPreVisCameraBufferNear();
extern "C" uint8_t BSPrecomputedVisibility_fPreVisCameraBufferNear[];
extern "C" void** SettingT_INISettingCollection_pCollection;

// Initializes and registers the static INISetting entry.
// src: reasoned name
void RegisterINISetting() {
    uint32_t prev = etMemContextS;
    etMemContextS = 0x63;
    SettingT_INISettingCollection_InitCollection();
    ((void (__fastcall *)(void*, void*))((void**)SettingT_INISettingCollection_pCollection[0])[1])(SettingT_INISettingCollection_pCollection, &BSPrecomputedVisibility_fPreVisCameraBufferNear);
    etMemContextS = prev;
    atexit_atonexit(atexit_BSPrecomputedVisibility_fPreVisCameraBufferNear);
}
}   // namespace ns_init_BSPrecomputedVisibility_fPreVisCameraBufferNear

// @f4 0x142b49ad0  bsshader/visibility/BSPrecomputedVisibility.cpp:267
extern "C" __declspec(thread) uint32_t etMemContextS;
extern "C" void SettingT_INISettingCollection_InitCollection();
extern "C" int atexit_atonexit(void (*fn)());
extern "C" void __cdecl atexit_BSPrecomputedVisibility_fPreVisCameraZShift();
extern "C" uint8_t BSPrecomputedVisibility_fPreVisCameraZShift[];
extern "C" void** SettingT_INISettingCollection_pCollection;

// Initializes and registers the static INISetting entry.
// src: reasoned name
void RegisterINISetting() {
    uint32_t prev = etMemContextS;
    etMemContextS = 0x63;
    SettingT_INISettingCollection_InitCollection();
    ((void (__fastcall *)(void*, void*))((void**)SettingT_INISettingCollection_pCollection[0])[1])(SettingT_INISettingCollection_pCollection, &BSPrecomputedVisibility_fPreVisCameraZShift);
    etMemContextS = prev;
    atexit_atonexit(atexit_BSPrecomputedVisibility_fPreVisCameraZShift);
}
