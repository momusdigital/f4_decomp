// Functions of bspathfinding/MovementMessageJump in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142b3c7f0  bspathfinding/MovementMessageJump.cpp:30
namespace ns_init_fDropDownLedgeMaxXYJumpDistance {
extern __declspec(thread) int32_t etMemContextS;  // allocation context

class SettingCollection
{
public:
	virtual void Unk00();
	virtual void Register(void* a_setting);  // 08
};

extern SettingCollection* SettingT_INISettingCollection_pCollection;
extern uint8_t fDropDownLedgeMaxXYJumpDistance;

void SettingT_INISettingCollection_InitCollection();
void DestroyINISetting_fDropDownLedgeMaxXYJumpDistance_Pathfinding();  // src: symbol name
int atexit_atonexit(void (*a_func)());

// src: reasoned - static initializer: registers the setting under allocation context 99 and schedules its destructor.
int init_fDropDownLedgeMaxXYJumpDistance()
{
	int32_t saved = etMemContextS;
	etMemContextS = 99;
	SettingT_INISettingCollection_InitCollection();
	SettingT_INISettingCollection_pCollection->Register(&fDropDownLedgeMaxXYJumpDistance);
	etMemContextS = saved;
	return atexit_atonexit(DestroyINISetting_fDropDownLedgeMaxXYJumpDistance_Pathfinding);
}
}   // namespace ns_init_fDropDownLedgeMaxXYJumpDistance
