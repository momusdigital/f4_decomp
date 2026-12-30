// Functions of game/interface/UI3DSceneManager in the original source (src: PDB 1.10.155).
#include "f4_common.h"

// @f4 0x142acf880  game/interface/UI3DSceneManager.cpp:38
extern __declspec(thread) int32_t etMemContextS;  // allocation context

class SettingCollection
{
public:
	virtual void Unk00();
	virtual void Register(void* a_setting);  // 08
};

extern SettingCollection* SettingT_INISettingCollection_pCollection;
extern uint8_t UI3DSceneManager_fBookLightDiffuseColorB;

void SettingT_INISettingCollection_InitCollection();
void DestroyINISetting_fBookLightDiffuseColorB_Interface();  // src: symbol name
int atexit_atonexit(void (*a_func)());

// src: reasoned - static initializer: registers the setting under allocation context 99 and schedules its destructor.
int init_UI3DSceneManager_fBookLightDiffuseColorB()
{
	int32_t saved = etMemContextS;
	etMemContextS = 99;
	SettingT_INISettingCollection_InitCollection();
	SettingT_INISettingCollection_pCollection->Register(&UI3DSceneManager_fBookLightDiffuseColorB);
	etMemContextS = saved;
	return atexit_atonexit(DestroyINISetting_fBookLightDiffuseColorB_Interface);
}
