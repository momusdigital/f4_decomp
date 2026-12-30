// Functions of bspathfinding/MovementPathManagerAgentStaticAvoider in the original source (src: PDB 1.10.155).
#include "f4_common.h"

// @f4 0x142b3c0c0  bspathfinding/MovementPathManagerAgentStaticAvoider.cpp:44
extern __declspec(thread) int32_t etMemContextS;  // allocation context

class SettingCollection
{
public:
	virtual void Unk00();
	virtual void Register(void* a_setting);  // 08
};

extern SettingCollection* SettingT_INISettingCollection_pCollection;
extern uint8_t fTotalTimeThresholdC;

void SettingT_INISettingCollection_InitCollection();
void DestroyINISetting_fTotalTimeThreshold_Pathfinding();  // src: symbol name
int atexit_atonexit(void (*a_func)());

// src: reasoned - static initializer: registers the setting under allocation context 99 and schedules its destructor.
int init_fTotalTimeThresholdC()
{
	int32_t saved = etMemContextS;
	etMemContextS = 99;
	SettingT_INISettingCollection_InitCollection();
	SettingT_INISettingCollection_pCollection->Register(&fTotalTimeThresholdC);
	etMemContextS = saved;
	return atexit_atonexit(DestroyINISetting_fTotalTimeThreshold_Pathfinding);
}
