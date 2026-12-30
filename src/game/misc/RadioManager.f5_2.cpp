// Functions of game/misc/RadioManager in the original source (src: PDB 1.10.155).
#include "f4_common.h"

// @f4 0x142a9bdf0  game/misc/RadioManager.cpp:342
namespace ns_init_fRadioMinSignalLevel {
extern __declspec(thread) int32_t etMemContextS;  // allocation context

class SettingCollection
{
public:
	virtual void Unk00();
	virtual void Register(void* a_setting);  // 08
};

extern SettingCollection* SettingT_INISettingCollection_pCollection;
extern uint8_t fRadioMinSignalLevel;

void SettingT_INISettingCollection_InitCollection();
void SettingDestructor_fRadioMinSignalLevel_General();  // src: symbol name
int atexit_atonexit(void (*a_func)());

// src: reasoned - static initializer: registers the setting under allocation context 99 and schedules its destructor.
int init_fRadioMinSignalLevel()
{
	int32_t saved = etMemContextS;
	etMemContextS = 99;
	SettingT_INISettingCollection_InitCollection();
	SettingT_INISettingCollection_pCollection->Register(&fRadioMinSignalLevel);
	etMemContextS = saved;
	return atexit_atonexit(SettingDestructor_fRadioMinSignalLevel_General);
}
}   // namespace ns_init_fRadioMinSignalLevel

// @f4 0x142a9be60  game/misc/RadioManager.cpp:344
namespace ns_init_fRadioPathSearchFailTimeMult {
extern "C" __declspec(thread) uint32_t etMemContextS;
extern "C" void SettingT_INISettingCollection_InitCollection();
extern "C" int atexit_atonexit(void (*fn)());
extern "C" void __cdecl atexit_fRadioPathSearchFailTimeMult();
extern "C" uint8_t fRadioPathSearchFailTimeMult[];
extern "C" void** SettingT_INISettingCollection_pCollection;

// Initializes and registers the static INISetting entry.
// src: reasoned name
void RegisterINISetting() {
    uint32_t prev = etMemContextS;
    etMemContextS = 0x63;
    SettingT_INISettingCollection_InitCollection();
    ((void (__fastcall *)(void*, void*))((void**)SettingT_INISettingCollection_pCollection[0])[1])(SettingT_INISettingCollection_pCollection, &fRadioPathSearchFailTimeMult);
    etMemContextS = prev;
    atexit_atonexit(atexit_fRadioPathSearchFailTimeMult);
}
}   // namespace ns_init_fRadioPathSearchFailTimeMult

// @f4 0x142a9bed0  game/misc/RadioManager.cpp:339
namespace ns_init_fRadioPathSearchInterval {
extern __declspec(thread) int32_t etMemContextS;  // allocation context

class SettingCollection
{
public:
	virtual void Unk00();
	virtual void Register(void* a_setting);  // 08
};

extern SettingCollection* SettingT_INISettingCollection_pCollection;
extern uint8_t fRadioPathSearchInterval;

void SettingT_INISettingCollection_InitCollection();
void SettingDestructor_fRadioPathSearchInterval_General();  // src: symbol name
int atexit_atonexit(void (*a_func)());

// src: reasoned - static initializer: registers the setting under allocation context 99 and schedules its destructor.
int init_fRadioPathSearchInterval()
{
	int32_t saved = etMemContextS;
	etMemContextS = 99;
	SettingT_INISettingCollection_InitCollection();
	SettingT_INISettingCollection_pCollection->Register(&fRadioPathSearchInterval);
	etMemContextS = saved;
	return atexit_atonexit(SettingDestructor_fRadioPathSearchInterval_General);
}
}   // namespace ns_init_fRadioPathSearchInterval

// @f4 0x142a9bf40  game/misc/RadioManager.cpp:340
extern "C" __declspec(thread) uint32_t etMemContextS;
extern "C" void SettingT_INISettingCollection_InitCollection();
extern "C" int atexit_atonexit(void (*fn)());
extern "C" void __cdecl atexit_fRadioRadiusCheckInterval();
extern "C" uint8_t fRadioRadiusCheckInterval[];
extern "C" void** SettingT_INISettingCollection_pCollection;

// Initializes and registers the static INISetting entry.
// src: reasoned name
void RegisterINISetting() {
    uint32_t prev = etMemContextS;
    etMemContextS = 0x63;
    SettingT_INISettingCollection_InitCollection();
    ((void (__fastcall *)(void*, void*))((void**)SettingT_INISettingCollection_pCollection[0])[1])(SettingT_INISettingCollection_pCollection, &fRadioRadiusCheckInterval);
    etMemContextS = prev;
    atexit_atonexit(atexit_fRadioRadiusCheckInterval);
}

// @f4 0x142a9bfb0  game/misc/RadioManager.cpp:341
namespace ns_init_fRadioStaleLocInterval {
extern "C" __declspec(thread) uint32_t etMemContextS;
extern "C" void SettingT_INISettingCollection_InitCollection();
extern "C" int atexit_atonexit(void (*fn)());
extern "C" void __cdecl atexit_fRadioStaleLocInterval();
extern "C" uint8_t fRadioStaleLocInterval[];
extern "C" void** SettingT_INISettingCollection_pCollection;

// Initializes and registers the static INISetting entry.
// src: reasoned name
void RegisterINISetting() {
    uint32_t prev = etMemContextS;
    etMemContextS = 0x63;
    SettingT_INISettingCollection_InitCollection();
    ((void (__fastcall *)(void*, void*))((void**)SettingT_INISettingCollection_pCollection[0])[1])(SettingT_INISettingCollection_pCollection, &fRadioStaleLocInterval);
    etMemContextS = prev;
    atexit_atonexit(atexit_fRadioStaleLocInterval);
}
}   // namespace ns_init_fRadioStaleLocInterval
