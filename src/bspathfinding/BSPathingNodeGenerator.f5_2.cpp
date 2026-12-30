// Functions of bspathfinding/BSPathingNodeGenerator in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142b40050  bspathfinding/BSPathingNodeGenerator.cpp:27
namespace ns_init_fMaxDistanceFromNavmeshMultSC {
extern __declspec(thread) int32_t etMemContextS;  // allocation context

class SettingCollection
{
public:
	virtual void Unk00();
	virtual void Register(void* a_setting);  // 08
};

extern SettingCollection* SettingT_INISettingCollection_pCollection;
extern uint8_t fMaxDistanceFromNavmeshMultSC;

void SettingT_INISettingCollection_InitCollection();
void DestroyINISetting_fMaxDistanceFromNavmeshMult_Pathfinding();  // src: symbol name
int atexit_atonexit(void (*a_func)());

// src: reasoned - static initializer: registers the setting under allocation context 99 and schedules its destructor.
int init_fMaxDistanceFromNavmeshMultSC()
{
	int32_t saved = etMemContextS;
	etMemContextS = 99;
	SettingT_INISettingCollection_InitCollection();
	SettingT_INISettingCollection_pCollection->Register(&fMaxDistanceFromNavmeshMultSC);
	etMemContextS = saved;
	return atexit_atonexit(DestroyINISetting_fMaxDistanceFromNavmeshMult_Pathfinding);
}
}   // namespace ns_init_fMaxDistanceFromNavmeshMultSC

// @f4 0x142b40100  bspathfinding/BSPathingNodeGenerator.cpp:28
extern "C" __declspec(thread) uint32_t etMemContextS;
extern "C" void SettingT_INISettingCollection_InitCollection();
extern "C" int atexit_atonexit(void (*fn)());
extern "C" void __cdecl atexit_fSmoothingStepHeight();
extern "C" uint8_t fSmoothingStepHeight[];
extern "C" void** SettingT_INISettingCollection_pCollection;

// Initializes and registers the static INISetting entry.
// src: reasoned name
void RegisterINISetting() {
    uint32_t prev = etMemContextS;
    etMemContextS = 0x63;
    SettingT_INISettingCollection_InitCollection();
    ((void (__fastcall *)(void*, void*))((void**)SettingT_INISettingCollection_pCollection[0])[1])(SettingT_INISettingCollection_pCollection, &fSmoothingStepHeight);
    etMemContextS = prev;
    atexit_atonexit(atexit_fSmoothingStepHeight);
}
