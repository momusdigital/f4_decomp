// Functions of game/ai/PowerArmor in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142a744f0  game/ai/PowerArmor.cpp:204
namespace ns_init_fPowerArmorLimbArmorBase {
extern "C" __declspec(thread) uint32_t etMemContextS;
extern "C" void SettingT_GameSettingCollection_InitCollection();
extern "C" int atexit_atonexit(void (*fn)());
extern "C" void __cdecl atexit_fPowerArmorLimbArmorBase();
extern "C" uint8_t fPowerArmorLimbArmorBase[];
extern "C" void** SettingT_GameSettingCollection_pCollection;

// Initializes and registers the static GameSetting entry.
// src: reasoned name
void RegisterGameSetting() {
    uint32_t prev = etMemContextS;
    etMemContextS = 0x63;
    SettingT_GameSettingCollection_InitCollection();
    ((void (__fastcall *)(void*, void*))((void**)SettingT_GameSettingCollection_pCollection[0])[1])(SettingT_GameSettingCollection_pCollection, &fPowerArmorLimbArmorBase);
    etMemContextS = prev;
    atexit_atonexit(atexit_fPowerArmorLimbArmorBase);
}
}   // namespace ns_init_fPowerArmorLimbArmorBase

// @f4 0x142a74560  game/ai/PowerArmor.cpp:205
namespace ns_init_fPowerArmorLimbArmorDmgReductionExp {
extern __declspec(thread) uint32_t etMemContextS;   // the thread's memory-context id

// Sets the thread's memory context for its lifetime and restores the previous one.
struct MemoryContextScope
{
	explicit MemoryContextScope(uint32_t context) : saved(etMemContextS) { etMemContextS = context; }
	~MemoryContextScope() { etMemContextS = saved; }
	uint32_t saved;
};

// src: RTTI (GameSettingCollection); Add is slot 1
class GameSettingCollection
{
public:
	virtual ~GameSettingCollection();
	virtual void Add(void* setting);
};

extern GameSettingCollection* SettingT_GameSettingCollection_pCollection;   // the singleton
extern unsigned char fPowerArmorLimbArmorDmgReductionExp[];         // the setting object
void SettingT_GameSettingCollection_InitCollection();                          // creates the singleton on first use
void DestroyGameSetting_fPowerArmorLimbArmorDmgReductionExp();
int atexit_atonexit(void (*function)());         // atexit

// src: STRING "fPowerArmorLimbArmorDmgReductionExp" (the key of the setting at fPowerArmorLimbArmorDmgReductionExp)
void InitGameSetting_fPowerArmorLimbArmorDmgReductionExp()
{
	{
		MemoryContextScope scope(0x63);
		SettingT_GameSettingCollection_InitCollection();
		SettingT_GameSettingCollection_pCollection->Add(fPowerArmorLimbArmorDmgReductionExp);
	}
	atexit_atonexit(DestroyGameSetting_fPowerArmorLimbArmorDmgReductionExp);
}
}   // namespace ns_init_fPowerArmorLimbArmorDmgReductionExp

// @f4 0x142a745d0  game/ai/PowerArmor.cpp:203
namespace ns_init_fPowerArmorLimbArmorFactor {
extern "C" __declspec(thread) uint32_t etMemContextS;
extern "C" void SettingT_GameSettingCollection_InitCollection();
extern "C" int atexit_atonexit(void (*fn)());
extern "C" void __cdecl atexit_fPowerArmorLimbArmorFactor();
extern "C" uint8_t fPowerArmorLimbArmorFactor[];
extern "C" void** SettingT_GameSettingCollection_pCollection;

// Initializes and registers the static GameSetting entry.
// src: reasoned name
void RegisterGameSetting() {
    uint32_t prev = etMemContextS;
    etMemContextS = 0x63;
    SettingT_GameSettingCollection_InitCollection();
    ((void (__fastcall *)(void*, void*))((void**)SettingT_GameSettingCollection_pCollection[0])[1])(SettingT_GameSettingCollection_pCollection, &fPowerArmorLimbArmorFactor);
    etMemContextS = prev;
    atexit_atonexit(atexit_fPowerArmorLimbArmorFactor);
}
}   // namespace ns_init_fPowerArmorLimbArmorFactor

// @f4 0x142a74640  game/ai/PowerArmor.cpp:202
namespace ns_init_fPowerArmorLimbDamageBase {
extern "C" __declspec(thread) uint32_t etMemContextS;
extern "C" void SettingT_GameSettingCollection_InitCollection();
extern "C" int atexit_atonexit(void (*fn)());
extern "C" void __cdecl atexit_fPowerArmorLimbDamageBase();
extern "C" uint8_t fPowerArmorLimbDamageBase[];
extern "C" void** SettingT_GameSettingCollection_pCollection;

// Initializes and registers the static GameSetting entry.
// src: reasoned name
void RegisterGameSetting() {
    uint32_t prev = etMemContextS;
    etMemContextS = 0x63;
    SettingT_GameSettingCollection_InitCollection();
    ((void (__fastcall *)(void*, void*))((void**)SettingT_GameSettingCollection_pCollection[0])[1])(SettingT_GameSettingCollection_pCollection, &fPowerArmorLimbDamageBase);
    etMemContextS = prev;
    atexit_atonexit(atexit_fPowerArmorLimbDamageBase);
}
}   // namespace ns_init_fPowerArmorLimbDamageBase

// @f4 0x142a746b0  game/ai/PowerArmor.cpp:201
namespace ns_init_fPowerArmorLimbDamageFactor {
extern __declspec(thread) int32_t etMemContextS;  // allocation context

class SettingCollection
{
public:
	virtual void Unk00();
	virtual void Register(void* a_setting);  // 08
};

extern SettingCollection* SettingT_GameSettingCollection_pCollection;
extern uint8_t fPowerArmorLimbDamageFactor;

void SettingT_GameSettingCollection_InitCollection();
void DestroyGameSetting_fPowerArmorLimbDamageFactor();  // src: symbol name
int atexit_atonexit(void (*a_func)());

// src: reasoned - static initializer: registers the setting under allocation context 99 and schedules its destructor.
int init_fPowerArmorLimbDamageFactor()
{
	int32_t saved = etMemContextS;
	etMemContextS = 99;
	SettingT_GameSettingCollection_InitCollection();
	SettingT_GameSettingCollection_pCollection->Register(&fPowerArmorLimbDamageFactor);
	etMemContextS = saved;
	return atexit_atonexit(DestroyGameSetting_fPowerArmorLimbDamageFactor);
}
}   // namespace ns_init_fPowerArmorLimbDamageFactor

// @f4 0x142a74720  game/ai/PowerArmor.cpp:207
extern "C" __declspec(thread) uint32_t etMemContextS;
extern "C" void SettingT_GameSettingCollection_InitCollection();
extern "C" int atexit_atonexit(void (*fn)());
extern "C" void __cdecl atexit_fPowerArmorLimbMaxDamageReduction();
extern "C" uint8_t fPowerArmorLimbMaxDamageReduction[];
extern "C" void** SettingT_GameSettingCollection_pCollection;

// Initializes and registers the static GameSetting entry.
// src: reasoned name
void RegisterGameSetting() {
    uint32_t prev = etMemContextS;
    etMemContextS = 0x63;
    SettingT_GameSettingCollection_InitCollection();
    ((void (__fastcall *)(void*, void*))((void**)SettingT_GameSettingCollection_pCollection[0])[1])(SettingT_GameSettingCollection_pCollection, &fPowerArmorLimbMaxDamageReduction);
    etMemContextS = prev;
    atexit_atonexit(atexit_fPowerArmorLimbMaxDamageReduction);
}

// @f4 0x142a74790  game/ai/PowerArmor.cpp:206
namespace ns_init_fPowerArmorLimbMinDamageReduction {
extern "C" __declspec(thread) uint32_t etMemContextS;
extern "C" void SettingT_GameSettingCollection_InitCollection();
extern "C" int atexit_atonexit(void (*fn)());
extern "C" void __cdecl atexit_fPowerArmorLimbMinDamageReduction();
extern "C" uint8_t fPowerArmorLimbMinDamageReduction[];
extern "C" void** SettingT_GameSettingCollection_pCollection;

// Initializes and registers the static GameSetting entry.
// src: reasoned name
void RegisterGameSetting() {
    uint32_t prev = etMemContextS;
    etMemContextS = 0x63;
    SettingT_GameSettingCollection_InitCollection();
    ((void (__fastcall *)(void*, void*))((void**)SettingT_GameSettingCollection_pCollection[0])[1])(SettingT_GameSettingCollection_pCollection, &fPowerArmorLimbMinDamageReduction);
    etMemContextS = prev;
    atexit_atonexit(atexit_fPowerArmorLimbMinDamageReduction);
}
}   // namespace ns_init_fPowerArmorLimbMinDamageReduction
