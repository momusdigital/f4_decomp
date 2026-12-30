// Functions of shared/pathfinding/obstacle/NavMeshObstacleManager in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142a64f40  shared/pathfinding/obstacle/NavMeshObstacleManager.cpp:116
namespace ns_init_fObstacleManagerMinHeightS {
extern __declspec(thread) int32_t etMemContextS;  // allocation context

class SettingCollection
{
public:
	virtual void Unk00();
	virtual void Register(void* a_setting);  // 08
};

extern SettingCollection* SettingT_INISettingCollection_pCollection;
extern uint8_t fObstacleManagerMinHeightS;

void SettingT_INISettingCollection_InitCollection();
void DestroyINISetting_fObstacleManagerMinHeight_Pathfinding();  // src: symbol name
int atexit_atonexit(void (*a_func)());

// src: reasoned - static initializer: registers the setting under allocation context 99 and schedules its destructor.
int init_fObstacleManagerMinHeightS()
{
	int32_t saved = etMemContextS;
	etMemContextS = 99;
	SettingT_INISettingCollection_InitCollection();
	SettingT_INISettingCollection_pCollection->Register(&fObstacleManagerMinHeightS);
	etMemContextS = saved;
	return atexit_atonexit(DestroyINISetting_fObstacleManagerMinHeight_Pathfinding);
}
}   // namespace ns_init_fObstacleManagerMinHeightS

// @f4 0x142a64fb0  shared/pathfinding/obstacle/NavMeshObstacleManager.cpp:117
extern "C" __declspec(thread) uint32_t etMemContextS;
extern "C" void SettingT_INISettingCollection_InitCollection();
extern "C" int atexit_atonexit(void (*fn)());
extern "C" void __cdecl atexit_fObstacleManagerMinWidthS();
extern "C" uint8_t fObstacleManagerMinWidthS[];
extern "C" void** SettingT_INISettingCollection_pCollection;

// Initializes and registers the static INISetting entry.
// src: reasoned name
void RegisterINISetting() {
    uint32_t prev = etMemContextS;
    etMemContextS = 0x63;
    SettingT_INISettingCollection_InitCollection();
    ((void (__fastcall *)(void*, void*))((void**)SettingT_INISettingCollection_pCollection[0])[1])(SettingT_INISettingCollection_pCollection, &fObstacleManagerMinWidthS);
    etMemContextS = prev;
    atexit_atonexit(atexit_fObstacleManagerMinWidthS);
}

// @f4 0x142a65020  shared/pathfinding/obstacle/NavMeshObstacleManager.cpp:101
// src: PC_PDB_2019 0x142a65020: fObstacleUpdateDeltaWhenMoving. One definition, two functions: its dynamic initializer 0x142a65020 and its atexit
// destructor 0x142bbde30.
SettingT<INISettingCollection> fObstacleUpdateDeltaWhenMoving("fObstacleUpdateDeltaWhenMoving:Pathfinding", 1.0f);

// @f4 0x142a65090  shared/pathfinding/obstacle/NavMeshObstacleManager.cpp:102
// src: PC_PDB_2019 0x142a65090: fObstacleUpdateDeltaWhenUnknown. One definition, two functions: its dynamic initializer 0x142a65090 and its atexit
// destructor 0x142bbde70.
SettingT<INISettingCollection> fObstacleUpdateDeltaWhenUnknown("fObstacleUpdateDeltaWhenUnknown:Pathfinding", 5.0f);
