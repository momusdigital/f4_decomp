// Functions of bsanimation/BShkbAnimationGraph in the original source (src: PDB 1.10.155).
#include "f4_common.h"

// @f4 0x142ae03b0  bsanimation/BShkbAnimationGraph.cpp:159
namespace ns_init_fAnimInterpFarDistS {
extern __declspec(thread) int32_t etMemContextS;  // allocation context

class SettingCollection
{
public:
	virtual void Unk00();
	virtual void Register(void* a_setting);  // 08
};

extern SettingCollection* SettingT_INISettingCollection_pCollection;
extern uint8_t fAnimInterpFarDistS;

void SettingT_INISettingCollection_InitCollection();
void DestroyINISetting_fAnimInterpFarDist_Animation();  // src: symbol name
int atexit_atonexit(void (*a_func)());

// src: reasoned - static initializer: registers the setting under allocation context 99 and schedules its destructor.
int init_fAnimInterpFarDistS()
{
	int32_t saved = etMemContextS;
	etMemContextS = 99;
	SettingT_INISettingCollection_InitCollection();
	SettingT_INISettingCollection_pCollection->Register(&fAnimInterpFarDistS);
	etMemContextS = saved;
	return atexit_atonexit(DestroyINISetting_fAnimInterpFarDist_Animation);
}
}   // namespace ns_init_fAnimInterpFarDistS

// @f4 0x142ae0420  bsanimation/BShkbAnimationGraph.cpp:151
namespace ns_init_fAnimInterpMaxTimeS {
extern "C" __declspec(thread) uint32_t etMemContextS;
extern "C" void SettingT_INISettingCollection_InitCollection();
extern "C" int atexit_atonexit(void (*fn)());
extern "C" void __cdecl atexit_fAnimInterpMaxTimeS();
extern "C" uint8_t fAnimInterpMaxTimeS[];
extern "C" void** SettingT_INISettingCollection_pCollection;

// Initializes and registers the static INISetting entry.
// src: reasoned name
void RegisterINISetting() {
    uint32_t prev = etMemContextS;
    etMemContextS = 0x63;
    SettingT_INISettingCollection_InitCollection();
    ((void (__fastcall *)(void*, void*))((void**)SettingT_INISettingCollection_pCollection[0])[1])(SettingT_INISettingCollection_pCollection, &fAnimInterpMaxTimeS);
    etMemContextS = prev;
    atexit_atonexit(atexit_fAnimInterpMaxTimeS);
}
}   // namespace ns_init_fAnimInterpMaxTimeS

// @f4 0x142ae0490  bsanimation/BShkbAnimationGraph.cpp:147
extern "C" __declspec(thread) uint32_t etMemContextS;
extern "C" void SettingT_INISettingCollection_InitCollection();
extern "C" int atexit_atonexit(void (*fn)());
extern "C" void __cdecl atexit_fAnimInterpMinTimeS();
extern "C" uint8_t fAnimInterpMinTimeS[];
extern "C" void** SettingT_INISettingCollection_pCollection;

// Initializes and registers the static INISetting entry.
// src: reasoned name
void RegisterINISetting() {
    uint32_t prev = etMemContextS;
    etMemContextS = 0x63;
    SettingT_INISettingCollection_InitCollection();
    ((void (__fastcall *)(void*, void*))((void**)SettingT_INISettingCollection_pCollection[0])[1])(SettingT_INISettingCollection_pCollection, &fAnimInterpMinTimeS);
    etMemContextS = prev;
    atexit_atonexit(atexit_fAnimInterpMinTimeS);
}

// @f4 0x142ae0500  bsanimation/BShkbAnimationGraph.cpp:158
namespace ns_init_fAnimInterpNearDistS {
extern "C" __declspec(thread) uint32_t etMemContextS;
extern "C" void SettingT_INISettingCollection_InitCollection();
extern "C" int atexit_atonexit(void (*fn)());
extern "C" void __cdecl atexit_fAnimInterpNearDistS();
extern "C" uint8_t fAnimInterpNearDistS[];
extern "C" void** SettingT_INISettingCollection_pCollection;

// Initializes and registers the static INISetting entry.
// src: reasoned name
void RegisterINISetting() {
    uint32_t prev = etMemContextS;
    etMemContextS = 0x63;
    SettingT_INISettingCollection_InitCollection();
    ((void (__fastcall *)(void*, void*))((void**)SettingT_INISettingCollection_pCollection[0])[1])(SettingT_INISettingCollection_pCollection, &fAnimInterpNearDistS);
    etMemContextS = prev;
    atexit_atonexit(atexit_fAnimInterpNearDistS);
}
}   // namespace ns_init_fAnimInterpNearDistS

// @f4 0x142ae0570  bsanimation/BShkbAnimationGraph.cpp:164
namespace ns_init_fAnimInterpSlopS {
extern __declspec(thread) int32_t etMemContextS;  // allocation context

class SettingCollection
{
public:
	virtual void Unk00();
	virtual void Register(void* a_setting);  // 08
};

extern SettingCollection* SettingT_INISettingCollection_pCollection;
extern uint8_t fAnimInterpSlopS;

void SettingT_INISettingCollection_InitCollection();
void DestroyINISetting_fAnimInterpSlop_Animation();  // src: symbol name
int atexit_atonexit(void (*a_func)());

// src: reasoned - static initializer: registers the setting under allocation context 99 and schedules its destructor.
int init_fAnimInterpSlopS()
{
	int32_t saved = etMemContextS;
	etMemContextS = 99;
	SettingT_INISettingCollection_InitCollection();
	SettingT_INISettingCollection_pCollection->Register(&fAnimInterpSlopS);
	etMemContextS = saved;
	return atexit_atonexit(DestroyINISetting_fAnimInterpSlop_Animation);
}
}   // namespace ns_init_fAnimInterpSlopS

// @f4 0x142ae0600  bsanimation/BShkbAnimationGraph.cpp:141
namespace ns_init_fBoneLODDistanceScaleS {
extern __declspec(thread) int32_t etMemContextS;  // allocation context

class SettingCollection
{
public:
	virtual void Unk00();
	virtual void Register(void* a_setting);  // 08
};

extern SettingCollection* SettingT_INISettingCollection_pCollection;
extern uint8_t fBoneLODDistanceScaleS;

void SettingT_INISettingCollection_InitCollection();
void atexit_fBoneLODDistanceScaleS();
int atexit_atonexit(void (*a_func)());

// src: reasoned - static initializer: registers the setting under allocation context 99 and schedules its destructor.
int init_fBoneLODDistanceScaleS()
{
	int32_t saved = etMemContextS;
	etMemContextS = 99;
	SettingT_INISettingCollection_InitCollection();
	SettingT_INISettingCollection_pCollection->Register(&fBoneLODDistanceScaleS);
	etMemContextS = saved;
	return atexit_atonexit(atexit_fBoneLODDistanceScaleS);
}
}   // namespace ns_init_fBoneLODDistanceScaleS
