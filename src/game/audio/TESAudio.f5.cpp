// Functions of game/audio/TESAudio in the original source (src: PDB 1.10.155).
#include "f4_common.h"

// @f4 0x142a99bf0  game/audio/TESAudio.cpp:80
namespace ns_init_fASFadeOutTime {
extern __declspec(thread) int32_t etMemContextS;  // allocation context

class SettingCollection
{
public:
	virtual void Unk00();
	virtual void Register(void* a_setting);  // 08
};

extern SettingCollection* SettingT_INISettingCollection_pCollection;
extern uint8_t fASFadeOutTime;

void SettingT_INISettingCollection_InitCollection();
void SettingDestructor_fASFadeOutTime_Audio();  // src: symbol name
int atexit_atonexit(void (*a_func)());

// src: reasoned - static initializer: registers the setting under allocation context 99 and schedules its destructor.
int init_fASFadeOutTime()
{
	int32_t saved = etMemContextS;
	etMemContextS = 99;
	SettingT_INISettingCollection_InitCollection();
	SettingT_INISettingCollection_pCollection->Register(&fASFadeOutTime);
	etMemContextS = saved;
	return atexit_atonexit(SettingDestructor_fASFadeOutTime_Audio);
}
}   // namespace ns_init_fASFadeOutTime

// @f4 0x142a99c60  game/audio/TESAudio.cpp:82
namespace ns_init_fASWeatherFadeInSecs {
extern "C" __declspec(thread) uint32_t etMemContextS;
extern "C" void SettingT_INISettingCollection_InitCollection();
extern "C" int atexit_atonexit(void (*fn)());
extern "C" void __cdecl atexit_fASWeatherFadeInSecs();
extern "C" uint8_t fASWeatherFadeInSecs[];
extern "C" void** SettingT_INISettingCollection_pCollection;

// Initializes and registers the static INISetting entry.
// src: reasoned name
void RegisterINISetting() {
    uint32_t prev = etMemContextS;
    etMemContextS = 0x63;
    SettingT_INISettingCollection_InitCollection();
    ((void (__fastcall *)(void*, void*))((void**)SettingT_INISettingCollection_pCollection[0])[1])(SettingT_INISettingCollection_pCollection, &fASWeatherFadeInSecs);
    etMemContextS = prev;
    atexit_atonexit(atexit_fASWeatherFadeInSecs);
}
}   // namespace ns_init_fASWeatherFadeInSecs

// @f4 0x142a99cd0  game/audio/TESAudio.cpp:81
namespace ns_init_fASWeatherFadeOutSecs {
extern "C" __declspec(thread) uint32_t etMemContextS;
extern "C" void SettingT_INISettingCollection_InitCollection();
extern "C" int atexit_atonexit(void (*fn)());
extern "C" void __cdecl atexit_fASWeatherFadeOutSecs();
extern "C" uint8_t fASWeatherFadeOutSecs[];
extern "C" void** SettingT_INISettingCollection_pCollection;

// Initializes and registers the static INISetting entry.
// src: reasoned name
void RegisterINISetting() {
    uint32_t prev = etMemContextS;
    etMemContextS = 0x63;
    SettingT_INISettingCollection_InitCollection();
    ((void (__fastcall *)(void*, void*))((void**)SettingT_INISettingCollection_pCollection[0])[1])(SettingT_INISettingCollection_pCollection, &fASWeatherFadeOutSecs);
    etMemContextS = prev;
    atexit_atonexit(atexit_fASWeatherFadeOutSecs);
}
}   // namespace ns_init_fASWeatherFadeOutSecs

// @f4 0x142a99d40  game/audio/TESAudio.cpp:926
namespace ns_init_TESAudio_fAudioMasterVolume {
extern __declspec(thread) int32_t etMemContextS;  // allocation context

class SettingCollection
{
public:
	virtual void Unk00();
	virtual void Register(void* a_setting);  // 08
};

extern SettingCollection* SettingT_INIPrefSettingCollection_pCollection;
extern uint8_t TESAudio_fAudioMasterVolume;

void SettingT_INIPrefSettingCollection_InitCollection();
void SettingDestructor_fAudioMasterVolume_AudioMenu();  // src: symbol name
int atexit_atonexit(void (*a_func)());

// src: reasoned - static initializer: registers the setting under allocation context 99 and schedules its destructor.
int init_TESAudio_fAudioMasterVolume()
{
	int32_t saved = etMemContextS;
	etMemContextS = 99;
	SettingT_INIPrefSettingCollection_InitCollection();
	SettingT_INIPrefSettingCollection_pCollection->Register(&TESAudio_fAudioMasterVolume);
	etMemContextS = saved;
	return atexit_atonexit(SettingDestructor_fAudioMasterVolume_AudioMenu);
}
}   // namespace ns_init_TESAudio_fAudioMasterVolume

// @f4 0x142a99dd0  game/audio/TESAudio.cpp:2172
namespace ns_init_TESAudio_VoiceCategoryMgmt_fDialogueDuckingCooldownSecs {
extern __declspec(thread) int32_t etMemContextS;  // allocation context

class SettingCollection
{
public:
	virtual void Unk00();
	virtual void Register(void* a_setting);  // 08
};

extern SettingCollection* SettingT_INISettingCollection_pCollection;
extern uint8_t TESAudio_VoiceCategoryMgmt_fDialogueDuckingCooldownSecs;

void SettingT_INISettingCollection_InitCollection();
void SettingDestructor_fDialogueDuckingCooldownSecs_Audio();  // src: symbol name
int atexit_atonexit(void (*a_func)());

// src: reasoned - static initializer: registers the setting under allocation context 99 and schedules its destructor.
int init_TESAudio_VoiceCategoryMgmt_fDialogueDuckingCooldownSecs()
{
	int32_t saved = etMemContextS;
	etMemContextS = 99;
	SettingT_INISettingCollection_InitCollection();
	SettingT_INISettingCollection_pCollection->Register(&TESAudio_VoiceCategoryMgmt_fDialogueDuckingCooldownSecs);
	etMemContextS = saved;
	return atexit_atonexit(SettingDestructor_fDialogueDuckingCooldownSecs_Audio);
}
}   // namespace ns_init_TESAudio_VoiceCategoryMgmt_fDialogueDuckingCooldownSecs

// @f4 0x142a99e40  game/audio/TESAudio.cpp:2173
namespace ns_init_TESAudio_VoiceCategoryMgmt_fInterestingDuckingCooldownSecs {
extern "C" __declspec(thread) uint32_t etMemContextS;
extern "C" void SettingT_INISettingCollection_InitCollection();
extern "C" int atexit_atonexit(void (*fn)());
extern "C" void __cdecl atexit_TESAudio_VoiceCategoryMgmt_fInterestingDuckingCooldownSecs();
extern "C" uint8_t TESAudio_VoiceCategoryMgmt_fInterestingDuckingCooldownSecs[];
extern "C" void** SettingT_INISettingCollection_pCollection;

// Initializes and registers the static INISetting entry.
// src: reasoned name
void RegisterINISetting() {
    uint32_t prev = etMemContextS;
    etMemContextS = 0x63;
    SettingT_INISettingCollection_InitCollection();
    ((void (__fastcall *)(void*, void*))((void**)SettingT_INISettingCollection_pCollection[0])[1])(SettingT_INISettingCollection_pCollection, &TESAudio_VoiceCategoryMgmt_fInterestingDuckingCooldownSecs);
    etMemContextS = prev;
    atexit_atonexit(atexit_TESAudio_VoiceCategoryMgmt_fInterestingDuckingCooldownSecs);
}
}   // namespace ns_init_TESAudio_VoiceCategoryMgmt_fInterestingDuckingCooldownSecs

// @f4 0x142a99eb0  game/audio/TESAudio.cpp:2169
namespace ns_init_TESAudio_VoiceCategoryMgmt_fInterestingHighlightRadius {
extern "C" __declspec(thread) uint32_t etMemContextS;
extern "C" void SettingT_INISettingCollection_InitCollection();
extern "C" int atexit_atonexit(void (*fn)());
extern "C" void __cdecl atexit_TESAudio_VoiceCategoryMgmt_fInterestingHighlightRadius();
extern "C" uint8_t TESAudio_VoiceCategoryMgmt_fInterestingHighlightRadius[];
extern "C" void** SettingT_INISettingCollection_pCollection;

// Initializes and registers the static INISetting entry.
// src: reasoned name
void RegisterINISetting() {
    uint32_t prev = etMemContextS;
    etMemContextS = 0x63;
    SettingT_INISettingCollection_InitCollection();
    ((void (__fastcall *)(void*, void*))((void**)SettingT_INISettingCollection_pCollection[0])[1])(SettingT_INISettingCollection_pCollection, &TESAudio_VoiceCategoryMgmt_fInterestingHighlightRadius);
    etMemContextS = prev;
    atexit_atonexit(atexit_TESAudio_VoiceCategoryMgmt_fInterestingHighlightRadius);
}
}   // namespace ns_init_TESAudio_VoiceCategoryMgmt_fInterestingHighlightRadius

// @f4 0x142a99f40  game/audio/TESAudio.cpp:98
namespace ns_init_fMenuModeFadeInTime {
extern "C" __declspec(thread) uint32_t etMemContextS;
extern "C" void SettingT_INISettingCollection_InitCollection();
extern "C" int atexit_atonexit(void (*fn)());
extern "C" void __cdecl atexit_fMenuModeFadeInTime();
extern "C" uint8_t fMenuModeFadeInTime[];
extern "C" void** SettingT_INISettingCollection_pCollection;

// Initializes and registers the static INISetting entry.
// src: reasoned name
void RegisterINISetting() {
    uint32_t prev = etMemContextS;
    etMemContextS = 0x63;
    SettingT_INISettingCollection_InitCollection();
    ((void (__fastcall *)(void*, void*))((void**)SettingT_INISettingCollection_pCollection[0])[1])(SettingT_INISettingCollection_pCollection, &fMenuModeFadeInTime);
    etMemContextS = prev;
    atexit_atonexit(atexit_fMenuModeFadeInTime);
}
}   // namespace ns_init_fMenuModeFadeInTime

// @f4 0x142a99fb0  game/audio/TESAudio.cpp:97
namespace ns_init_fMenuModeFadeOutTime {
extern "C" __declspec(thread) uint32_t etMemContextS;
extern "C" void SettingT_INISettingCollection_InitCollection();
extern "C" int atexit_atonexit(void (*fn)());
extern "C" void __cdecl atexit_fMenuModeFadeOutTime();
extern "C" uint8_t fMenuModeFadeOutTime[];
extern "C" void** SettingT_INISettingCollection_pCollection;

// Initializes and registers the static INISetting entry.
// src: reasoned name
void RegisterINISetting() {
    uint32_t prev = etMemContextS;
    etMemContextS = 0x63;
    SettingT_INISettingCollection_InitCollection();
    ((void (__fastcall *)(void*, void*))((void**)SettingT_INISettingCollection_pCollection[0])[1])(SettingT_INISettingCollection_pCollection, &fMenuModeFadeOutTime);
    etMemContextS = prev;
    atexit_atonexit(atexit_fMenuModeFadeOutTime);
}
}   // namespace ns_init_fMenuModeFadeOutTime

// @f4 0x142a9a020  game/audio/TESAudio.cpp:2174
namespace ns_init_TESAudio_VoiceCategoryMgmt_fNearbyDuckingCooldownSecs {
extern "C" __declspec(thread) uint32_t etMemContextS;
extern "C" void SettingT_INISettingCollection_InitCollection();
extern "C" int atexit_atonexit(void (*fn)());
extern "C" void __cdecl atexit_TESAudio_VoiceCategoryMgmt_fNearbyDuckingCooldownSecs();
extern "C" uint8_t TESAudio_VoiceCategoryMgmt_fNearbyDuckingCooldownSecs[];
extern "C" void** SettingT_INISettingCollection_pCollection;

// Initializes and registers the static INISetting entry.
// src: reasoned name
void RegisterINISetting() {
    uint32_t prev = etMemContextS;
    etMemContextS = 0x63;
    SettingT_INISettingCollection_InitCollection();
    ((void (__fastcall *)(void*, void*))((void**)SettingT_INISettingCollection_pCollection[0])[1])(SettingT_INISettingCollection_pCollection, &TESAudio_VoiceCategoryMgmt_fNearbyDuckingCooldownSecs);
    etMemContextS = prev;
    atexit_atonexit(atexit_TESAudio_VoiceCategoryMgmt_fNearbyDuckingCooldownSecs);
}
}   // namespace ns_init_TESAudio_VoiceCategoryMgmt_fNearbyDuckingCooldownSecs

// @f4 0x142a9a090  game/audio/TESAudio.cpp:2170
extern "C" __declspec(thread) uint32_t etMemContextS;
extern "C" void SettingT_INISettingCollection_InitCollection();
extern "C" int atexit_atonexit(void (*fn)());
extern "C" void __cdecl atexit_TESAudio_VoiceCategoryMgmt_fNearbyHighlightRadius();
extern "C" uint8_t TESAudio_VoiceCategoryMgmt_fNearbyHighlightRadius[];
extern "C" void** SettingT_INISettingCollection_pCollection;

// Initializes and registers the static INISetting entry.
// src: reasoned name
void RegisterINISetting() {
    uint32_t prev = etMemContextS;
    etMemContextS = 0x63;
    SettingT_INISettingCollection_InitCollection();
    ((void (__fastcall *)(void*, void*))((void**)SettingT_INISettingCollection_pCollection[0])[1])(SettingT_INISettingCollection_pCollection, &TESAudio_VoiceCategoryMgmt_fNearbyHighlightRadius);
    etMemContextS = prev;
    atexit_atonexit(atexit_TESAudio_VoiceCategoryMgmt_fNearbyHighlightRadius);
}

// @f4 0x142a9a100  game/audio/TESAudio.cpp:2364
namespace ns_init_TESAudio_DuckingMgmt_fNonDialogVoiceDuckingFadeIn {
extern "C" __declspec(thread) uint32_t etMemContextS;
extern "C" void SettingT_INISettingCollection_InitCollection();
extern "C" int atexit_atonexit(void (*fn)());
extern "C" void __cdecl atexit_TESAudio_DuckingMgmt_fNonDialogVoiceDuckingFadeIn();
extern "C" uint8_t TESAudio_DuckingMgmt_fNonDialogVoiceDuckingFadeIn[];
extern "C" void** SettingT_INISettingCollection_pCollection;

// Initializes and registers the static INISetting entry.
// src: reasoned name
void RegisterINISetting() {
    uint32_t prev = etMemContextS;
    etMemContextS = 0x63;
    SettingT_INISettingCollection_InitCollection();
    ((void (__fastcall *)(void*, void*))((void**)SettingT_INISettingCollection_pCollection[0])[1])(SettingT_INISettingCollection_pCollection, &TESAudio_DuckingMgmt_fNonDialogVoiceDuckingFadeIn);
    etMemContextS = prev;
    atexit_atonexit(atexit_TESAudio_DuckingMgmt_fNonDialogVoiceDuckingFadeIn);
}
}   // namespace ns_init_TESAudio_DuckingMgmt_fNonDialogVoiceDuckingFadeIn

// @f4 0x142a9a170  game/audio/TESAudio.cpp:2363
namespace ns_init_TESAudio_DuckingMgmt_fNonDialogVoiceDuckingFadeOut {
extern "C" __declspec(thread) uint32_t etMemContextS;
extern "C" void SettingT_INISettingCollection_InitCollection();
extern "C" int atexit_atonexit(void (*fn)());
extern "C" void __cdecl atexit_TESAudio_DuckingMgmt_fNonDialogVoiceDuckingFadeOut();
extern "C" uint8_t TESAudio_DuckingMgmt_fNonDialogVoiceDuckingFadeOut[];
extern "C" void** SettingT_INISettingCollection_pCollection;

// Initializes and registers the static INISetting entry.
// src: reasoned name
void RegisterINISetting() {
    uint32_t prev = etMemContextS;
    etMemContextS = 0x63;
    SettingT_INISettingCollection_InitCollection();
    ((void (__fastcall *)(void*, void*))((void**)SettingT_INISettingCollection_pCollection[0])[1])(SettingT_INISettingCollection_pCollection, &TESAudio_DuckingMgmt_fNonDialogVoiceDuckingFadeOut);
    etMemContextS = prev;
    atexit_atonexit(atexit_TESAudio_DuckingMgmt_fNonDialogVoiceDuckingFadeOut);
}
}   // namespace ns_init_TESAudio_DuckingMgmt_fNonDialogVoiceDuckingFadeOut

// @f4 0x142a9a2c0  game/audio/TESAudio.cpp:73
namespace ns_init_fRegionSoundPlacementBase {
extern __declspec(thread) uint32_t etMemContextS;   // the thread's memory-context id

// Sets the thread's memory context for its lifetime and restores the previous one.
struct MemoryContextScope
{
	explicit MemoryContextScope(uint32_t context) : saved(etMemContextS) { etMemContextS = context; }
	~MemoryContextScope() { etMemContextS = saved; }
	uint32_t saved;
};

// src: RTTI (INISettingCollection); Add is slot 1
class INISettingCollection
{
public:
	virtual ~INISettingCollection();
	virtual void Add(void* setting);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;   // the singleton
extern unsigned char fRegionSoundPlacementBase[];         // the setting object
void SettingT_INISettingCollection_InitCollection();                          // creates the singleton on first use
void SettingDestructor_fRegionRandomSoundPlacementBase_Audio();
int atexit_atonexit(void (*function)());         // atexit

// src: STRING "fRegionRandomSoundPlacementBase:Audio" (the key of the setting at fRegionSoundPlacementBase)
void InitINISetting_fRegionRandomSoundPlacementBase_Audio()
{
	{
		MemoryContextScope scope(0x63);
		SettingT_INISettingCollection_InitCollection();
		SettingT_INISettingCollection_pCollection->Add(fRegionSoundPlacementBase);
	}
	atexit_atonexit(SettingDestructor_fRegionRandomSoundPlacementBase_Audio);
}
}   // namespace ns_init_fRegionSoundPlacementBase

// @f4 0x142a9a330  game/audio/TESAudio.cpp:74
namespace ns_init_fRegionSoundPlacementRandomOffset {
extern __declspec(thread) uint32_t etMemContextS;   // the thread's memory-context id

// Sets the thread's memory context for its lifetime and restores the previous one.
struct MemoryContextScope
{
	explicit MemoryContextScope(uint32_t context) : saved(etMemContextS) { etMemContextS = context; }
	~MemoryContextScope() { etMemContextS = saved; }
	uint32_t saved;
};

// src: RTTI (INISettingCollection); Add is slot 1
class INISettingCollection
{
public:
	virtual ~INISettingCollection();
	virtual void Add(void* setting);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;   // the singleton
extern unsigned char fRegionSoundPlacementRandomOffset[];         // the setting object
void SettingT_INISettingCollection_InitCollection();                          // creates the singleton on first use
void SettingDestructor_fRegionSoundPlacementRandomOffset_Audio();
int atexit_atonexit(void (*function)());         // atexit

// src: STRING "fRegionSoundPlacementRandomOffset:Audio" (the key of the setting at fRegionSoundPlacementRandomOffset)
void InitINISetting_fRegionSoundPlacementRandomOffset_Audio()
{
	{
		MemoryContextScope scope(0x63);
		SettingT_INISettingCollection_InitCollection();
		SettingT_INISettingCollection_pCollection->Add(fRegionSoundPlacementRandomOffset);
	}
	atexit_atonexit(SettingDestructor_fRegionSoundPlacementRandomOffset_Audio);
}
}   // namespace ns_init_fRegionSoundPlacementRandomOffset

// @f4 0x142a9a3a0  game/audio/TESAudio.cpp:75
namespace ns_init_fRegionSoundPlacementZOffset {
extern __declspec(thread) uint32_t etMemContextS;   // the thread's memory-context id

// Sets the thread's memory context for its lifetime and restores the previous one.
struct MemoryContextScope
{
	explicit MemoryContextScope(uint32_t context) : saved(etMemContextS) { etMemContextS = context; }
	~MemoryContextScope() { etMemContextS = saved; }
	uint32_t saved;
};

// src: RTTI (INISettingCollection); Add is slot 1
class INISettingCollection
{
public:
	virtual ~INISettingCollection();
	virtual void Add(void* setting);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;   // the singleton
extern unsigned char fRegionSoundPlacementZOffset[];         // the setting object
void SettingT_INISettingCollection_InitCollection();                          // creates the singleton on first use
void SettingDestructor_fRegionSoundPlacementZOffset_Audio();
int atexit_atonexit(void (*function)());         // atexit

// src: STRING "fRegionSoundPlacementZOffset:Audio" (the key of the setting at fRegionSoundPlacementZOffset)
void InitINISetting_fRegionSoundPlacementZOffset_Audio()
{
	{
		MemoryContextScope scope(0x63);
		SettingT_INISettingCollection_InitCollection();
		SettingT_INISettingCollection_pCollection->Add(fRegionSoundPlacementZOffset);
	}
	atexit_atonexit(SettingDestructor_fRegionSoundPlacementZOffset_Audio);
}
}   // namespace ns_init_fRegionSoundPlacementZOffset

// @f4 0x142a9a430  game/audio/TESAudio.cpp:94
namespace ns_init_fReverbTransitionTime {
extern __declspec(thread) uint32_t etMemContextS;   // the thread's memory-context id

// Sets the thread's memory context for its lifetime and restores the previous one.
struct MemoryContextScope
{
	explicit MemoryContextScope(uint32_t context) : saved(etMemContextS) { etMemContextS = context; }
	~MemoryContextScope() { etMemContextS = saved; }
	uint32_t saved;
};

// src: RTTI (INISettingCollection); Add is slot 1
class INISettingCollection
{
public:
	virtual ~INISettingCollection();
	virtual void Add(void* setting);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;   // the singleton
extern unsigned char fReverbTransitionTime[];         // the setting object
void SettingT_INISettingCollection_InitCollection();                          // creates the singleton on first use
void SettingDestructor_fReverbTransitionTime_Audio();
int atexit_atonexit(void (*function)());         // atexit

// src: STRING "fReverbTransitionTime:Audio" (the key of the setting at fReverbTransitionTime)
void InitINISetting_fReverbTransitionTime_Audio()
{
	{
		MemoryContextScope scope(0x63);
		SettingT_INISettingCollection_InitCollection();
		SettingT_INISettingCollection_pCollection->Add(fReverbTransitionTime);
	}
	atexit_atonexit(SettingDestructor_fReverbTransitionTime_Audio);
}
}   // namespace ns_init_fReverbTransitionTime

// @f4 0x142a9a4e0  game/audio/TESAudio.cpp:1815
namespace ns_init_TESAudio_fSnapshotTransitionSecsDefault {
extern __declspec(thread) int32_t etMemContextS;  // allocation context

class SettingCollection
{
public:
	virtual void Unk00();
	virtual void Register(void* a_setting);  // 08
};

extern SettingCollection* SettingT_INISettingCollection_pCollection;
extern uint8_t TESAudio_fSnapshotTransitionSecsDefault;

void SettingT_INISettingCollection_InitCollection();
void SettingDestructor_fSnapshotTransitionSecsDefault_Audio();  // src: symbol name
int atexit_atonexit(void (*a_func)());

// src: reasoned - static initializer: registers the setting under allocation context 99 and schedules its destructor.
int init_TESAudio_fSnapshotTransitionSecsDefault()
{
	int32_t saved = etMemContextS;
	etMemContextS = 99;
	SettingT_INISettingCollection_InitCollection();
	SettingT_INISettingCollection_pCollection->Register(&TESAudio_fSnapshotTransitionSecsDefault);
	etMemContextS = saved;
	return atexit_atonexit(SettingDestructor_fSnapshotTransitionSecsDefault_Audio);
}
}   // namespace ns_init_TESAudio_fSnapshotTransitionSecsDefault
