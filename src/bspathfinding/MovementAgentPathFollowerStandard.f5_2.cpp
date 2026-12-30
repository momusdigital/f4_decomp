// Functions of bspathfinding/MovementAgentPathFollowerStandard in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142b3b020  bspathfinding/MovementAgentPathFollowerStandard.cpp:72
namespace ns_init_fAvoidanceDistanceRadiusMultS {
extern __declspec(thread) int32_t etMemContextS;  // allocation context

class SettingCollection
{
public:
	virtual void Unk00();
	virtual void Register(void* a_setting);  // 08
};

extern SettingCollection* SettingT_INISettingCollection_pCollection;
extern uint8_t fAvoidanceDistanceRadiusMultS;

void SettingT_INISettingCollection_InitCollection();
void DestroyINISetting_fAvoidanceDistanceRadiusMult_Pathfinding();  // src: symbol name
int atexit_atonexit(void (*a_func)());

// src: reasoned - static initializer: registers the setting under allocation context 99 and schedules its destructor.
int init_fAvoidanceDistanceRadiusMultS()
{
	int32_t saved = etMemContextS;
	etMemContextS = 99;
	SettingT_INISettingCollection_InitCollection();
	SettingT_INISettingCollection_pCollection->Register(&fAvoidanceDistanceRadiusMultS);
	etMemContextS = saved;
	return atexit_atonexit(DestroyINISetting_fAvoidanceDistanceRadiusMult_Pathfinding);
}
}   // namespace ns_init_fAvoidanceDistanceRadiusMultS

// @f4 0x142b3b120  bspathfinding/MovementAgentPathFollowerStandard.cpp:73
namespace ns_init_fPathEndIdlePickLocationDistanceMultS {
extern __declspec(thread) int32_t etMemContextS;  // allocation context

class SettingCollection
{
public:
	virtual void Unk00();
	virtual void Register(void* a_setting);  // 08
};

extern SettingCollection* SettingT_INISettingCollection_pCollection;
extern uint8_t fPathEndIdlePickLocationDistanceMultS;

void SettingT_INISettingCollection_InitCollection();
void DestroyINISetting_fPathEndIdlePickLocationDistanceMult_Pathfinding();  // src: symbol name
int atexit_atonexit(void (*a_func)());

// src: reasoned - static initializer: registers the setting under allocation context 99 and schedules its destructor.
int init_fPathEndIdlePickLocationDistanceMultS()
{
	int32_t saved = etMemContextS;
	etMemContextS = 99;
	SettingT_INISettingCollection_InitCollection();
	SettingT_INISettingCollection_pCollection->Register(&fPathEndIdlePickLocationDistanceMultS);
	etMemContextS = saved;
	return atexit_atonexit(DestroyINISetting_fPathEndIdlePickLocationDistanceMult_Pathfinding);
}
}   // namespace ns_init_fPathEndIdlePickLocationDistanceMultS

// @f4 0x142b3b2b0  bspathfinding/MovementAgentPathFollowerStandard.cpp:66
// src: PC_PDB_2019 0x142b3b2b0: fTeleportNodeAngleToleranceSC. One definition, two functions: its dynamic initializer 0x142b3b2b0 and its atexit
// destructor 0x142c02a10.
SettingT<INISettingCollection> fTeleportNodeAngleToleranceSC("fTeleportNodeAngleTolerance:Pathfinding", 5.0f);
