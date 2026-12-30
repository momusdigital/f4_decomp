// Functions of shared/distantterrain/BGSTerrainNode in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142a67920  shared/distantterrain/BGSTerrainNode.cpp:43
// src: PC_PDB_2019 0x142a67920: fBlockLevel0Distance. One definition, two functions: its dynamic initializer 0x142a67920 and its atexit
// destructor 0x142bbef70.
SettingT<INIPrefSettingCollection> fBlockLevel0Distance("fBlockLevel0Distance:TerrainManager", 14336.0f);

// @f4 0x142a67990  shared/distantterrain/BGSTerrainNode.cpp:44
// src: PC_PDB_2019 0x142a67990: fBlockLevel1Distance. One definition, two functions: its dynamic initializer 0x142a67990 and its atexit
// destructor 0x142bbefb0.
SettingT<INIPrefSettingCollection> fBlockLevel1Distance("fBlockLevel1Distance:TerrainManager", 27876.0f);

// @f4 0x142a67a00  shared/distantterrain/BGSTerrainNode.cpp:45
// src: PC_PDB_2019 0x142a67a00: fBlockLevel2Distance. One definition, two functions: its dynamic initializer 0x142a67a00 and its atexit
// destructor 0x142bbeff0.
SettingT<INIPrefSettingCollection> fBlockLevel2Distance("fBlockLevel2Distance:TerrainManager", 83232.0f);

// @f4 0x142a67a70  shared/distantterrain/BGSTerrainNode.cpp:46
// src: PC_PDB_2019 0x142a67a70: fBlockMaximumDistance. One definition, two functions: its dynamic initializer 0x142a67a70 and its atexit
// destructor 0x142bbf030.
SettingT<INIPrefSettingCollection> fBlockMaximumDistance("fBlockMaximumDistance:TerrainManager", 161232.0f);

// @f4 0x142a67ae0  shared/distantterrain/BGSTerrainNode.cpp:64
extern "C" __declspec(thread) uint32_t etMemContextS;
extern "C" void SettingT_INISettingCollection_InitCollection();
extern "C" int atexit_atonexit(void (*fn)());
extern "C" void __cdecl atexit_fFadeSeconds();
extern "C" uint8_t fFadeSeconds[];
extern "C" void** SettingT_INISettingCollection_pCollection;

// Initializes and registers the static INISetting entry.
// src: reasoned name
void RegisterINISetting() {
    uint32_t prev = etMemContextS;
    etMemContextS = 0x63;
    SettingT_INISettingCollection_InitCollection();
    ((void (__fastcall *)(void*, void*))((void**)SettingT_INISettingCollection_pCollection[0])[1])(SettingT_INISettingCollection_pCollection, &fFadeSeconds);
    etMemContextS = prev;
    atexit_atonexit(atexit_fFadeSeconds);
}

// @f4 0x142a67b50  shared/distantterrain/BGSTerrainNode.cpp:40
// src: PC_PDB_2019 0x142a67b50: fSplitDistanceMult. One definition, two functions: its dynamic initializer 0x142a67b50 and its atexit
// destructor 0x142bbf0b0.
SettingT<INIPrefSettingCollection> fSplitDistanceMult("fSplitDistanceMult:TerrainManager", 0.75f);

// @f4 0x142a67bc0  shared/distantterrain/BGSTerrainNode.cpp:49
namespace ns_init_fTreeLoadDistance {
extern __declspec(thread) int32_t etMemContextS;  // allocation context

class SettingCollection
{
public:
	virtual void Unk00();
	virtual void Register(void* a_setting);  // 08
};

extern SettingCollection* SettingT_INIPrefSettingCollection_pCollection;
extern uint8_t fTreeLoadDistance;

void SettingT_INIPrefSettingCollection_InitCollection();
void SettingDestructor_fTreeLoadDistance_TerrainManager();  // src: symbol name
int atexit_atonexit(void (*a_func)());

// src: reasoned - static initializer: registers the setting under allocation context 99 and schedules its destructor.
int init_fTreeLoadDistance()
{
	int32_t saved = etMemContextS;
	etMemContextS = 99;
	SettingT_INIPrefSettingCollection_InitCollection();
	SettingT_INIPrefSettingCollection_pCollection->Register(&fTreeLoadDistance);
	etMemContextS = saved;
	return atexit_atonexit(SettingDestructor_fTreeLoadDistance_TerrainManager);
}
}   // namespace ns_init_fTreeLoadDistance
