// Functions of bspathfinding/MovementPathManagerAgentStaticAvoider in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142b3be30  bspathfinding/MovementPathManagerAgentStaticAvoider.cpp:47
extern "C" __declspec(thread) uint32_t etMemContextS;
extern "C" void SettingT_INISettingCollection_InitCollection();
extern "C" int atexit_atonexit(void (*fn)());
extern "C" void __cdecl atexit_fAcceptableErrorRatioC();
extern "C" uint8_t fAcceptableErrorRatioC[];
extern "C" void** SettingT_INISettingCollection_pCollection;

// Initializes and registers the static INISetting entry.
// src: reasoned name
void RegisterINISetting() {
    uint32_t prev = etMemContextS;
    etMemContextS = 0x63;
    SettingT_INISettingCollection_InitCollection();
    ((void (__fastcall *)(void*, void*))((void**)SettingT_INISettingCollection_pCollection[0])[1])(SettingT_INISettingCollection_pCollection, &fAcceptableErrorRatioC);
    etMemContextS = prev;
    atexit_atonexit(atexit_fAcceptableErrorRatioC);
}

// @f4 0x142b3bea0  bspathfinding/MovementPathManagerAgentStaticAvoider.cpp:48
namespace ns_init_fDefaultAvoidNodeCostC {
extern __declspec(thread) int32_t etMemContextS;  // allocation context

class SettingCollection
{
public:
	virtual void Unk00();
	virtual void Register(void* a_setting);  // 08
};

extern SettingCollection* SettingT_INISettingCollection_pCollection;
extern uint8_t fDefaultAvoidNodeCostC;

void SettingT_INISettingCollection_InitCollection();
void DestroyINISetting_fDefaultAvoidNodeCost_Pathfinding();  // src: symbol name
int atexit_atonexit(void (*a_func)());

// src: reasoned - static initializer: registers the setting under allocation context 99 and schedules its destructor.
int init_fDefaultAvoidNodeCostC()
{
	int32_t saved = etMemContextS;
	etMemContextS = 99;
	SettingT_INISettingCollection_InitCollection();
	SettingT_INISettingCollection_pCollection->Register(&fDefaultAvoidNodeCostC);
	etMemContextS = saved;
	return atexit_atonexit(DestroyINISetting_fDefaultAvoidNodeCost_Pathfinding);
}
}   // namespace ns_init_fDefaultAvoidNodeCostC

// @f4 0x142b3bf10  bspathfinding/MovementPathManagerAgentStaticAvoider.cpp:49
namespace ns_init_fDefaultStaticAvoidNodeRadiusSC {
extern __declspec(thread) int32_t etMemContextS;  // allocation context

class SettingCollection
{
public:
	virtual void Unk00();
	virtual void Register(void* a_setting);  // 08
};

extern SettingCollection* SettingT_INISettingCollection_pCollection;
extern uint8_t fDefaultStaticAvoidNodeRadiusSC;

void SettingT_INISettingCollection_InitCollection();
void DestroyINISetting_fDefaultStaticAvoidNodeRadius_Pathfinding();  // src: symbol name
int atexit_atonexit(void (*a_func)());

// src: reasoned - static initializer: registers the setting under allocation context 99 and schedules its destructor.
int init_fDefaultStaticAvoidNodeRadiusSC()
{
	int32_t saved = etMemContextS;
	etMemContextS = 99;
	SettingT_INISettingCollection_InitCollection();
	SettingT_INISettingCollection_pCollection->Register(&fDefaultStaticAvoidNodeRadiusSC);
	etMemContextS = saved;
	return atexit_atonexit(DestroyINISetting_fDefaultStaticAvoidNodeRadius_Pathfinding);
}
}   // namespace ns_init_fDefaultStaticAvoidNodeRadiusSC

// @f4 0x142b3bfe0  bspathfinding/MovementPathManagerAgentStaticAvoider.cpp:46
namespace ns_init_fTotalDisplacementThresholdRadiusMultC {
extern __declspec(thread) int32_t etMemContextS;  // allocation context

class SettingCollection
{
public:
	virtual void Unk00();
	virtual void Register(void* a_setting);  // 08
};

extern SettingCollection* SettingT_INISettingCollection_pCollection;
extern uint8_t fTotalDisplacementThresholdRadiusMultC;

void SettingT_INISettingCollection_InitCollection();
void DestroyINISetting_fTotalDisplacementThresholdRadiusMult_Pathfinding();  // src: symbol name
int atexit_atonexit(void (*a_func)());

// src: reasoned - static initializer: registers the setting under allocation context 99 and schedules its destructor.
int init_fTotalDisplacementThresholdRadiusMultC()
{
	int32_t saved = etMemContextS;
	etMemContextS = 99;
	SettingT_INISettingCollection_InitCollection();
	SettingT_INISettingCollection_pCollection->Register(&fTotalDisplacementThresholdRadiusMultC);
	etMemContextS = saved;
	return atexit_atonexit(DestroyINISetting_fTotalDisplacementThresholdRadiusMult_Pathfinding);
}
}   // namespace ns_init_fTotalDisplacementThresholdRadiusMultC
