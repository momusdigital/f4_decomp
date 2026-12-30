// Functions of game/ai/movement/MovementPlannerAgentWarp in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142aafb30  game/ai/movement/MovementPlannerAgentWarp.cpp:55
namespace ns_init_fMinFailureDistanceSC {
// InitINISetting_fMinFailureDistance_Pathfinding: start-up: registers the INI setting fMinFailureDistance_Pathfinding with its collection and queues its exit handler.
// src: reasoned (its exit handler is the registry's DestroyINISetting_fMinFailureDistance_Pathfinding; the registry names its siblings InitINISetting_*)

struct LocalSetting;

struct SettingCollection
{
	virtual void Unk00();
	virtual void AddSetting(LocalSetting* a_setting);  // 08
};

extern __declspec(thread) uint32_t etMemContextS;  // per-thread memory context id
extern SettingCollection* SettingT_INISettingCollection_pCollection;  // the setting collection
extern LocalSetting fMinFailureDistanceSC;          // the setting

void SettingT_INISettingCollection_InitCollection();
int atexit_atonexit(void (*a_func)());  // atexit
void DestroyINISetting_fMinFailureDistance_Pathfinding();

void InitINISetting_fMinFailureDistance_Pathfinding()
{
	uint32_t saved = etMemContextS;
	etMemContextS = 0x63;
	SettingT_INISettingCollection_InitCollection();
	SettingT_INISettingCollection_pCollection->AddSetting(&fMinFailureDistanceSC);
	etMemContextS = saved;
	atexit_atonexit(DestroyINISetting_fMinFailureDistance_Pathfinding);
}
}   // namespace ns_init_fMinFailureDistanceSC

// @f4 0x142aafbe0  game/ai/movement/MovementPlannerAgentWarp.cpp:54
namespace ns_init_fWarpMaxTimeSC {
extern "C" __declspec(thread) uint32_t etMemContextS;
extern "C" void SettingT_INISettingCollection_InitCollection();
extern "C" int atexit_atonexit(void (*fn)());
extern "C" void __cdecl atexit_fWarpMaxTimeSC();
extern "C" uint8_t fWarpMaxTimeSC[];
extern "C" void** SettingT_INISettingCollection_pCollection;

// Initializes and registers the static INISetting entry.
// src: reasoned name
void RegisterINISetting() {
    uint32_t prev = etMemContextS;
    etMemContextS = 0x63;
    SettingT_INISettingCollection_InitCollection();
    ((void (__fastcall *)(void*, void*))((void**)SettingT_INISettingCollection_pCollection[0])[1])(SettingT_INISettingCollection_pCollection, &fWarpMaxTimeSC);
    etMemContextS = prev;
    atexit_atonexit(atexit_fWarpMaxTimeSC);
}
}   // namespace ns_init_fWarpMaxTimeSC

// @f4 0x142aafc50  game/ai/movement/MovementPlannerAgentWarp.cpp:53
extern "C" __declspec(thread) uint32_t etMemContextS;
extern "C" void SettingT_INISettingCollection_InitCollection();
extern "C" int atexit_atonexit(void (*fn)());
extern "C" void __cdecl atexit_fWarpPathOffsetSC();
extern "C" uint8_t fWarpPathOffsetSC[];
extern "C" void** SettingT_INISettingCollection_pCollection;

// Initializes and registers the static INISetting entry.
// src: reasoned name
void RegisterINISetting() {
    uint32_t prev = etMemContextS;
    etMemContextS = 0x63;
    SettingT_INISettingCollection_InitCollection();
    ((void (__fastcall *)(void*, void*))((void**)SettingT_INISettingCollection_pCollection[0])[1])(SettingT_INISettingCollection_pCollection, &fWarpPathOffsetSC);
    etMemContextS = prev;
    atexit_atonexit(atexit_fWarpPathOffsetSC);
}

// @f4 0x142aafcc0  game/ai/movement/MovementPlannerAgentWarp.cpp:52
namespace ns_init_fWarpRequestActorRadiusSC {
extern "C" __declspec(thread) uint32_t etMemContextS;
extern "C" void SettingT_INISettingCollection_InitCollection();
extern "C" int atexit_atonexit(void (*fn)());
extern "C" void __cdecl atexit_fWarpRequestActorRadiusSC();
extern "C" uint8_t fWarpRequestActorRadiusSC[];
extern "C" void** SettingT_INISettingCollection_pCollection;

// Initializes and registers the static INISetting entry.
// src: reasoned name
void RegisterINISetting() {
    uint32_t prev = etMemContextS;
    etMemContextS = 0x63;
    SettingT_INISettingCollection_InitCollection();
    ((void (__fastcall *)(void*, void*))((void**)SettingT_INISettingCollection_pCollection[0])[1])(SettingT_INISettingCollection_pCollection, &fWarpRequestActorRadiusSC);
    etMemContextS = prev;
    atexit_atonexit(atexit_fWarpRequestActorRadiusSC);
}
}   // namespace ns_init_fWarpRequestActorRadiusSC
