// Functions of bshavok/bhkRagdollPenetrationUtil in the original source (src: PDB 1.10.155).
#include "f4_common.h"

// @f4 0x142af8440  bshavok/bhkRagdollPenetrationUtil.cpp:51
namespace ns_init_bhkRagdollPenetrationUtil_fDesiredVel {
extern "C" __declspec(thread) uint32_t etMemContextS;
extern "C" void SettingT_INISettingCollection_InitCollection();
extern "C" int atexit_atonexit(void (*fn)());
extern "C" void __cdecl atexit_bhkRagdollPenetrationUtil_fDesiredVel();
extern "C" uint8_t bhkRagdollPenetrationUtil_fDesiredVel[];
extern "C" void** SettingT_INISettingCollection_pCollection;

// Initializes and registers the static INISetting entry.
// src: reasoned name
void RegisterINISetting() {
    uint32_t prev = etMemContextS;
    etMemContextS = 0x63;
    SettingT_INISettingCollection_InitCollection();
    ((void (__fastcall *)(void*, void*))((void**)SettingT_INISettingCollection_pCollection[0])[1])(SettingT_INISettingCollection_pCollection, &bhkRagdollPenetrationUtil_fDesiredVel);
    etMemContextS = prev;
    atexit_atonexit(atexit_bhkRagdollPenetrationUtil_fDesiredVel);
}
}   // namespace ns_init_bhkRagdollPenetrationUtil_fDesiredVel

// @f4 0x142af84b0  bshavok/bhkRagdollPenetrationUtil.cpp:55
namespace ns_init_bhkRagdollPenetrationUtil_fDetectionUpdateTimeSec {
extern "C" __declspec(thread) uint32_t etMemContextS;
extern "C" void SettingT_INISettingCollection_InitCollection();
extern "C" int atexit_atonexit(void (*fn)());
extern "C" void __cdecl atexit_bhkRagdollPenetrationUtil_fDetectionUpdateTimeSec();
extern "C" uint8_t bhkRagdollPenetrationUtil_fDetectionUpdateTimeSec[];
extern "C" void** SettingT_INISettingCollection_pCollection;

// Initializes and registers the static INISetting entry.
// src: reasoned name
void RegisterINISetting() {
    uint32_t prev = etMemContextS;
    etMemContextS = 0x63;
    SettingT_INISettingCollection_InitCollection();
    ((void (__fastcall *)(void*, void*))((void**)SettingT_INISettingCollection_pCollection[0])[1])(SettingT_INISettingCollection_pCollection, &bhkRagdollPenetrationUtil_fDetectionUpdateTimeSec);
    etMemContextS = prev;
    atexit_atonexit(atexit_bhkRagdollPenetrationUtil_fDetectionUpdateTimeSec);
}
}   // namespace ns_init_bhkRagdollPenetrationUtil_fDetectionUpdateTimeSec

// @f4 0x142af8520  bshavok/bhkRagdollPenetrationUtil.cpp:53
extern "C" __declspec(thread) uint32_t etMemContextS;
extern "C" void SettingT_INISettingCollection_InitCollection();
extern "C" int atexit_atonexit(void (*fn)());
extern "C" void __cdecl atexit_bhkRagdollPenetrationUtil_fImpulseLimit();
extern "C" uint8_t bhkRagdollPenetrationUtil_fImpulseLimit[];
extern "C" void** SettingT_INISettingCollection_pCollection;

// Initializes and registers the static INISetting entry.
// src: reasoned name
void RegisterINISetting() {
    uint32_t prev = etMemContextS;
    etMemContextS = 0x63;
    SettingT_INISettingCollection_InitCollection();
    ((void (__fastcall *)(void*, void*))((void**)SettingT_INISettingCollection_pCollection[0])[1])(SettingT_INISettingCollection_pCollection, &bhkRagdollPenetrationUtil_fImpulseLimit);
    etMemContextS = prev;
    atexit_atonexit(atexit_bhkRagdollPenetrationUtil_fImpulseLimit);
}
