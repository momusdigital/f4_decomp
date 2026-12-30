// Functions of game/interface/BuildABot in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142a75a60  game/interface/BuildABot.cpp:1442
namespace ns_init_BuildABot_fBuildABotMouseRotationScalar {
extern __declspec(thread) int32_t etMemContextS;  // allocation context

class SettingCollection
{
public:
	virtual void Unk00();
	virtual void Register(void* a_setting);  // 08
};

extern SettingCollection* SettingT_INISettingCollection_pCollection;
extern uint8_t BuildABot_fBuildABotMouseRotationScalar;

void SettingT_INISettingCollection_InitCollection();
void DestroyINISetting_fBuildABotMouseRotationScalar_Interface();  // src: symbol name
int atexit_atonexit(void (*a_func)());

// src: reasoned - static initializer: registers the setting under allocation context 99 and schedules its destructor.
int init_BuildABot_fBuildABotMouseRotationScalar()
{
	int32_t saved = etMemContextS;
	etMemContextS = 99;
	SettingT_INISettingCollection_InitCollection();
	SettingT_INISettingCollection_pCollection->Register(&BuildABot_fBuildABotMouseRotationScalar);
	etMemContextS = saved;
	return atexit_atonexit(DestroyINISetting_fBuildABotMouseRotationScalar_Interface);
}
}   // namespace ns_init_BuildABot_fBuildABotMouseRotationScalar
