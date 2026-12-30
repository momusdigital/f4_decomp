// Functions of bshavok/bhkCharacterStateOnGround in the original source (src: PDB 1.10.155).
#include "f4_common.h"

// @f4 0x142b14880  bshavok/bhkCharacterStateOnGround.cpp:39
namespace ns_init_fUnsupportCastLengthS {
extern "C" __declspec(thread) uint32_t etMemContextS;
extern "C" void SettingT_INISettingCollection_InitCollection();
extern "C" int atexit_atonexit(void (*fn)());
extern "C" void __cdecl atexit_fUnsupportCastLengthS();
extern "C" uint8_t fUnsupportCastLengthS[];
extern "C" void** SettingT_INISettingCollection_pCollection;

// Initializes and registers the static INISetting entry.
// src: reasoned name
void RegisterINISetting() {
    uint32_t prev = etMemContextS;
    etMemContextS = 0x63;
    SettingT_INISettingCollection_InitCollection();
    ((void (__fastcall *)(void*, void*))((void**)SettingT_INISettingCollection_pCollection[0])[1])(SettingT_INISettingCollection_pCollection, &fUnsupportCastLengthS);
    etMemContextS = prev;
    atexit_atonexit(atexit_fUnsupportCastLengthS);
}
}   // namespace ns_init_fUnsupportCastLengthS

// @f4 0x142b148f0  bshavok/bhkCharacterStateOnGround.cpp:36
extern "C" __declspec(thread) uint32_t etMemContextS;
extern "C" void SettingT_INISettingCollection_InitCollection();
extern "C" int atexit_atonexit(void (*fn)());
extern "C" void __cdecl atexit_fUnsupportedGravMultS();
extern "C" uint8_t fUnsupportedGravMultS[];
extern "C" void** SettingT_INISettingCollection_pCollection;

// Initializes and registers the static INISetting entry.
// src: reasoned name
void RegisterINISetting() {
    uint32_t prev = etMemContextS;
    etMemContextS = 0x63;
    SettingT_INISettingCollection_InitCollection();
    ((void (__fastcall *)(void*, void*))((void**)SettingT_INISettingCollection_pCollection[0])[1])(SettingT_INISettingCollection_pCollection, &fUnsupportedGravMultS);
    etMemContextS = prev;
    atexit_atonexit(atexit_fUnsupportedGravMultS);
}
