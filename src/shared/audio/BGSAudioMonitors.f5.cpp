// Functions of shared/audio/BGSAudioMonitors in the original source (src: PDB 1.10.155).
#include "f4_common.h"

// @f4 0x142a6dca0  shared/audio/BGSAudioMonitors.cpp:43
namespace ns_init_fAudioRumbleBigExponent {
extern "C" __declspec(thread) uint32_t etMemContextS;
extern "C" void SettingT_INISettingCollection_InitCollection();
extern "C" int atexit_atonexit(void (*fn)());
extern "C" void __cdecl atexit_fAudioRumbleBigExponent();
extern "C" uint8_t fAudioRumbleBigExponent[];
extern "C" void** SettingT_INISettingCollection_pCollection;

// Initializes and registers the static INISetting entry.
// src: reasoned name
void RegisterINISetting() {
    uint32_t prev = etMemContextS;
    etMemContextS = 0x63;
    SettingT_INISettingCollection_InitCollection();
    ((void (__fastcall *)(void*, void*))((void**)SettingT_INISettingCollection_pCollection[0])[1])(SettingT_INISettingCollection_pCollection, &fAudioRumbleBigExponent);
    etMemContextS = prev;
    atexit_atonexit(atexit_fAudioRumbleBigExponent);
}
}   // namespace ns_init_fAudioRumbleBigExponent

// @f4 0x142a6dd10  shared/audio/BGSAudioMonitors.cpp:42
namespace ns_init_fAudioRumbleSmallExponent {
extern "C" __declspec(thread) uint32_t etMemContextS;
extern "C" void SettingT_INISettingCollection_InitCollection();
extern "C" int atexit_atonexit(void (*fn)());
extern "C" void __cdecl atexit_fAudioRumbleSmallExponent();
extern "C" uint8_t fAudioRumbleSmallExponent[];
extern "C" void** SettingT_INISettingCollection_pCollection;

// Initializes and registers the static INISetting entry.
// src: reasoned name
void RegisterINISetting() {
    uint32_t prev = etMemContextS;
    etMemContextS = 0x63;
    SettingT_INISettingCollection_InitCollection();
    ((void (__fastcall *)(void*, void*))((void**)SettingT_INISettingCollection_pCollection[0])[1])(SettingT_INISettingCollection_pCollection, &fAudioRumbleSmallExponent);
    etMemContextS = prev;
    atexit_atonexit(atexit_fAudioRumbleSmallExponent);
}
}   // namespace ns_init_fAudioRumbleSmallExponent

// @f4 0x142a6dd80  shared/audio/BGSAudioMonitors.cpp:47
namespace ns_init_fBigRumbleDecayHalflife {
extern "C" __declspec(thread) uint32_t etMemContextS;
extern "C" void SettingT_INISettingCollection_InitCollection();
extern "C" int atexit_atonexit(void (*fn)());
extern "C" void __cdecl atexit_fBigRumbleDecayHalflife();
extern "C" uint8_t fBigRumbleDecayHalflife[];
extern "C" void** SettingT_INISettingCollection_pCollection;

// Initializes and registers the static INISetting entry.
// src: reasoned name
void RegisterINISetting() {
    uint32_t prev = etMemContextS;
    etMemContextS = 0x63;
    SettingT_INISettingCollection_InitCollection();
    ((void (__fastcall *)(void*, void*))((void**)SettingT_INISettingCollection_pCollection[0])[1])(SettingT_INISettingCollection_pCollection, &fBigRumbleDecayHalflife);
    etMemContextS = prev;
    atexit_atonexit(atexit_fBigRumbleDecayHalflife);
}
}   // namespace ns_init_fBigRumbleDecayHalflife

// @f4 0x142a6ddf0  shared/audio/BGSAudioMonitors.cpp:45
namespace ns_init_fSidechainDecayHalflife {
extern "C" __declspec(thread) uint32_t etMemContextS;
extern "C" void SettingT_INISettingCollection_InitCollection();
extern "C" int atexit_atonexit(void (*fn)());
extern "C" void __cdecl atexit_fSidechainDecayHalflife();
extern "C" uint8_t fSidechainDecayHalflife[];
extern "C" void** SettingT_INISettingCollection_pCollection;

// Initializes and registers the static INISetting entry.
// src: reasoned name
void RegisterINISetting() {
    uint32_t prev = etMemContextS;
    etMemContextS = 0x63;
    SettingT_INISettingCollection_InitCollection();
    ((void (__fastcall *)(void*, void*))((void**)SettingT_INISettingCollection_pCollection[0])[1])(SettingT_INISettingCollection_pCollection, &fSidechainDecayHalflife);
    etMemContextS = prev;
    atexit_atonexit(atexit_fSidechainDecayHalflife);
}
}   // namespace ns_init_fSidechainDecayHalflife

// @f4 0x142a6de60  shared/audio/BGSAudioMonitors.cpp:46
extern "C" __declspec(thread) uint32_t etMemContextS;
extern "C" void SettingT_INISettingCollection_InitCollection();
extern "C" int atexit_atonexit(void (*fn)());
extern "C" void __cdecl atexit_fSmallRumbleDecayHalflife();
extern "C" uint8_t fSmallRumbleDecayHalflife[];
extern "C" void** SettingT_INISettingCollection_pCollection;

// Initializes and registers the static INISetting entry.
// src: reasoned name
void RegisterINISetting() {
    uint32_t prev = etMemContextS;
    etMemContextS = 0x63;
    SettingT_INISettingCollection_InitCollection();
    ((void (__fastcall *)(void*, void*))((void**)SettingT_INISettingCollection_pCollection[0])[1])(SettingT_INISettingCollection_pCollection, &fSmallRumbleDecayHalflife);
    etMemContextS = prev;
    atexit_atonexit(atexit_fSmallRumbleDecayHalflife);
}
