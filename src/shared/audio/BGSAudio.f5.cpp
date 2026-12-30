// Functions of shared/audio/BGSAudio in the original source (src: PDB 1.10.155).
#include "f4_common.h"

// @f4 0x142a6d840  shared/audio/BGSAudio.cpp:291
namespace ns_init_fPipboyRadioMaxFrequency {
extern "C" __declspec(thread) uint32_t etMemContextS;
extern "C" void SettingT_GameSettingCollection_InitCollection();
extern "C" int atexit_atonexit(void (*fn)());
extern "C" void __cdecl atexit_fPipboyRadioMaxFrequency();
extern "C" uint8_t fPipboyRadioMaxFrequency[];
extern "C" void** SettingT_GameSettingCollection_pCollection;

// Initializes and registers the static GameSetting entry.
// src: reasoned name
void RegisterGameSetting() {
    uint32_t prev = etMemContextS;
    etMemContextS = 0x63;
    SettingT_GameSettingCollection_InitCollection();
    ((void (__fastcall *)(void*, void*))((void**)SettingT_GameSettingCollection_pCollection[0])[1])(SettingT_GameSettingCollection_pCollection, &fPipboyRadioMaxFrequency);
    etMemContextS = prev;
    atexit_atonexit(atexit_fPipboyRadioMaxFrequency);
}
}   // namespace ns_init_fPipboyRadioMaxFrequency

// @f4 0x142a6d8b0  shared/audio/BGSAudio.cpp:290
extern "C" __declspec(thread) uint32_t etMemContextS;
extern "C" void SettingT_GameSettingCollection_InitCollection();
extern "C" int atexit_atonexit(void (*fn)());
extern "C" void __cdecl atexit_fPipboyRadioMinFrequency();
extern "C" uint8_t fPipboyRadioMinFrequency[];
extern "C" void** SettingT_GameSettingCollection_pCollection;

// Initializes and registers the static GameSetting entry.
// src: reasoned name
void RegisterGameSetting() {
    uint32_t prev = etMemContextS;
    etMemContextS = 0x63;
    SettingT_GameSettingCollection_InitCollection();
    ((void (__fastcall *)(void*, void*))((void**)SettingT_GameSettingCollection_pCollection[0])[1])(SettingT_GameSettingCollection_pCollection, &fPipboyRadioMinFrequency);
    etMemContextS = prev;
    atexit_atonexit(atexit_fPipboyRadioMinFrequency);
}

// @f4 0x142a6d920  shared/audio/BGSAudio.cpp:288
namespace ns_init_fRadioStationFuzzyRange {
extern "C" __declspec(thread) uint32_t etMemContextS;
extern "C" void SettingT_GameSettingCollection_InitCollection();
extern "C" int atexit_atonexit(void (*fn)());
extern "C" void __cdecl atexit_fRadioStationFuzzyRange();
extern "C" uint8_t fRadioStationFuzzyRange[];
extern "C" void** SettingT_GameSettingCollection_pCollection;

// Initializes and registers the static GameSetting entry.
// src: reasoned name
void RegisterGameSetting() {
    uint32_t prev = etMemContextS;
    etMemContextS = 0x63;
    SettingT_GameSettingCollection_InitCollection();
    ((void (__fastcall *)(void*, void*))((void**)SettingT_GameSettingCollection_pCollection[0])[1])(SettingT_GameSettingCollection_pCollection, &fRadioStationFuzzyRange);
    etMemContextS = prev;
    atexit_atonexit(atexit_fRadioStationFuzzyRange);
}
}   // namespace ns_init_fRadioStationFuzzyRange

// @f4 0x142a6d990  shared/audio/BGSAudio.cpp:265
namespace ns_init_fSidechainAttackSecs {
extern __declspec(thread) int32_t etMemContextS;  // allocation context

class SettingCollection
{
public:
	virtual void Unk00();
	virtual void Register(void* a_setting);  // 08
};

extern SettingCollection* SettingT_INISettingCollection_pCollection;
extern uint8_t fSidechainAttackSecs;

void SettingT_INISettingCollection_InitCollection();
void SettingDestructor_fSidechainAttackSecs_Audio();  // src: symbol name
int atexit_atonexit(void (*a_func)());

// src: reasoned - static initializer: registers the setting under allocation context 99 and schedules its destructor.
int init_fSidechainAttackSecs()
{
	int32_t saved = etMemContextS;
	etMemContextS = 99;
	SettingT_INISettingCollection_InitCollection();
	SettingT_INISettingCollection_pCollection->Register(&fSidechainAttackSecs);
	etMemContextS = saved;
	return atexit_atonexit(SettingDestructor_fSidechainAttackSecs_Audio);
}
}   // namespace ns_init_fSidechainAttackSecs

// @f4 0x142a6da00  shared/audio/BGSAudio.cpp:266
namespace ns_init_fSidechainReleaseSecs {
extern __declspec(thread) int32_t etMemContextS;  // allocation context

class SettingCollection
{
public:
	virtual void Unk00();
	virtual void Register(void* a_setting);  // 08
};

extern SettingCollection* SettingT_INISettingCollection_pCollection;
extern uint8_t fSidechainReleaseSecs;

void SettingT_INISettingCollection_InitCollection();
void SettingDestructor_fSidechainReleaseSecs_Audio();  // src: symbol name
int atexit_atonexit(void (*a_func)());

// src: reasoned - static initializer: registers the setting under allocation context 99 and schedules its destructor.
int init_fSidechainReleaseSecs()
{
	int32_t saved = etMemContextS;
	etMemContextS = 99;
	SettingT_INISettingCollection_InitCollection();
	SettingT_INISettingCollection_pCollection->Register(&fSidechainReleaseSecs);
	etMemContextS = saved;
	return atexit_atonexit(SettingDestructor_fSidechainReleaseSecs_Audio);
}
}   // namespace ns_init_fSidechainReleaseSecs

// @f4 0x142a6da70  shared/audio/BGSAudio.cpp:268
namespace ns_init_fSidechainThresholdMaxDB {
extern __declspec(thread) int32_t etMemContextS;  // allocation context

class SettingCollection
{
public:
	virtual void Unk00();
	virtual void Register(void* a_setting);  // 08
};

extern SettingCollection* SettingT_INISettingCollection_pCollection;
extern uint8_t fSidechainThresholdMaxDB;

void SettingT_INISettingCollection_InitCollection();
void SettingDestructor_fSidechainThresholdMaxDB_Audio();  // src: symbol name
int atexit_atonexit(void (*a_func)());

// src: reasoned - static initializer: registers the setting under allocation context 99 and schedules its destructor.
int init_fSidechainThresholdMaxDB()
{
	int32_t saved = etMemContextS;
	etMemContextS = 99;
	SettingT_INISettingCollection_InitCollection();
	SettingT_INISettingCollection_pCollection->Register(&fSidechainThresholdMaxDB);
	etMemContextS = saved;
	return atexit_atonexit(SettingDestructor_fSidechainThresholdMaxDB_Audio);
}
}   // namespace ns_init_fSidechainThresholdMaxDB

// @f4 0x142a6dae0  shared/audio/BGSAudio.cpp:267
extern "C" __declspec(thread) uint32_t etMemContextS;
extern "C" void SettingT_INISettingCollection_InitCollection();
extern "C" int atexit_atonexit(void (*fn)());
extern "C" void __cdecl atexit_fSidechainThresholdMinDB();
extern "C" uint8_t fSidechainThresholdMinDB[];
extern "C" void** SettingT_INISettingCollection_pCollection;

// Initializes and registers the static INISetting entry.
// src: reasoned name
void RegisterINISetting() {
    uint32_t prev = etMemContextS;
    etMemContextS = 0x63;
    SettingT_INISettingCollection_InitCollection();
    ((void (__fastcall *)(void*, void*))((void**)SettingT_INISettingCollection_pCollection[0])[1])(SettingT_INISettingCollection_pCollection, &fSidechainThresholdMinDB);
    etMemContextS = prev;
    atexit_atonexit(atexit_fSidechainThresholdMinDB);
}
