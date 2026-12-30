// Functions of game/misc/ActorUtils in the original source (src: PDB 1.10.155).
#include "f4_common.h"

// @f4 0x142a9af00  game/misc/ActorUtils.cpp:58
namespace ns_init_fVertibirdAvoidNodeSizeS {
extern __declspec(thread) int32_t etMemContextS;  // allocation context

class SettingCollection
{
public:
	virtual void Unk00();
	virtual void Register(void* a_setting);  // 08
};

extern SettingCollection* SettingT_INISettingCollection_pCollection;
extern uint8_t fVertibirdAvoidNodeSizeS;

void SettingT_INISettingCollection_InitCollection();
void SettingDestructor_fVertibirdAvoidNodeSize();  // src: symbol name
int atexit_atonexit(void (*a_func)());

// src: reasoned - static initializer: registers the setting under allocation context 99 and schedules its destructor.
int init_fVertibirdAvoidNodeSizeS()
{
	int32_t saved = etMemContextS;
	etMemContextS = 99;
	SettingT_INISettingCollection_InitCollection();
	SettingT_INISettingCollection_pCollection->Register(&fVertibirdAvoidNodeSizeS);
	etMemContextS = saved;
	return atexit_atonexit(SettingDestructor_fVertibirdAvoidNodeSize);
}
}   // namespace ns_init_fVertibirdAvoidNodeSizeS

// @f4 0x142a9af70  game/misc/ActorUtils.cpp:59
extern "C" __declspec(thread) uint32_t etMemContextS;
extern "C" void SettingT_INISettingCollection_InitCollection();
extern "C" int atexit_atonexit(void (*fn)());
extern "C" void __cdecl atexit_fVertibirdAvoidNodeSpacingS();
extern "C" uint8_t fVertibirdAvoidNodeSpacingS[];
extern "C" void** SettingT_INISettingCollection_pCollection;

// Initializes and registers the static INISetting entry.
// src: reasoned name
void RegisterINISetting() {
    uint32_t prev = etMemContextS;
    etMemContextS = 0x63;
    SettingT_INISettingCollection_InitCollection();
    ((void (__fastcall *)(void*, void*))((void**)SettingT_INISettingCollection_pCollection[0])[1])(SettingT_INISettingCollection_pCollection, &fVertibirdAvoidNodeSpacingS);
    etMemContextS = prev;
    atexit_atonexit(atexit_fVertibirdAvoidNodeSpacingS);
}
