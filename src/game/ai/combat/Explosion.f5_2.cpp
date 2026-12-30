// Functions of game/ai/combat/Explosion in the original source (src: PDB 1.10.155).
#include "f4_common.h"

// @f4 0x142ab4da0  game/ai/combat/Explosion.cpp:132
extern "C" __declspec(thread) uint32_t etMemContextS;
extern "C" void SettingT_INISettingCollection_InitCollection();
extern "C" int atexit_atonexit(void (*fn)());
extern "C" void __cdecl atexit_fDebrisDecalTimer();
extern "C" uint8_t fDebrisDecalTimer[];
extern "C" void** SettingT_INISettingCollection_pCollection;

// Initializes and registers the static INISetting entry.
// src: reasoned name
void RegisterINISetting() {
    uint32_t prev = etMemContextS;
    etMemContextS = 0x63;
    SettingT_INISettingCollection_InitCollection();
    ((void (__fastcall *)(void*, void*))((void**)SettingT_INISettingCollection_pCollection[0])[1])(SettingT_INISettingCollection_pCollection, &fDebrisDecalTimer);
    etMemContextS = prev;
    atexit_atonexit(atexit_fDebrisDecalTimer);
}

// @f4 0x142ab4e50  game/ai/combat/Explosion.cpp:1699
namespace ns_init_fMaxLinearSpeedAfterExplosion {
extern __declspec(thread) int32_t etMemContextS;  // allocation context

class SettingCollection
{
public:
	virtual void Unk00();
	virtual void Register(void* a_setting);  // 08
};

extern SettingCollection* SettingT_INISettingCollection_pCollection;
extern uint8_t fMaxLinearSpeedAfterExplosion;

void SettingT_INISettingCollection_InitCollection();
void DestroyINISetting_fMaxLinearSpeedAfterExplosion_Explosion();  // src: symbol name
int atexit_atonexit(void (*a_func)());

// src: reasoned - static initializer: registers the setting under allocation context 99 and schedules its destructor.
int init_fMaxLinearSpeedAfterExplosion()
{
	int32_t saved = etMemContextS;
	etMemContextS = 99;
	SettingT_INISettingCollection_InitCollection();
	SettingT_INISettingCollection_pCollection->Register(&fMaxLinearSpeedAfterExplosion);
	etMemContextS = saved;
	return atexit_atonexit(DestroyINISetting_fMaxLinearSpeedAfterExplosion_Explosion);
}
}   // namespace ns_init_fMaxLinearSpeedAfterExplosion
