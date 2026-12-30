// Functions of shared/facegen/BSFaceGenUtils in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142a543f0  shared/facegen/BSFaceGenUtils.cpp:3187
namespace ns_init_BSFaceGenUtils_fGeneticBlendFactorBodyMorphRegions {
extern "C" __declspec(thread) uint32_t etMemContextS;
extern "C" void SettingT_INISettingCollection_InitCollection();
extern "C" int atexit_atonexit(void (*fn)());
extern "C" void __cdecl atexit_BSFaceGenUtils_fGeneticBlendFactorBodyMorphRegions();
extern "C" uint8_t BSFaceGenUtils_fGeneticBlendFactorBodyMorphRegions[];
extern "C" void** SettingT_INISettingCollection_pCollection;

// Initializes and registers the static INISetting entry.
// src: reasoned name
void RegisterINISetting() {
    uint32_t prev = etMemContextS;
    etMemContextS = 0x63;
    SettingT_INISettingCollection_InitCollection();
    ((void (__fastcall *)(void*, void*))((void**)SettingT_INISettingCollection_pCollection[0])[1])(SettingT_INISettingCollection_pCollection, &BSFaceGenUtils_fGeneticBlendFactorBodyMorphRegions);
    etMemContextS = prev;
    atexit_atonexit(atexit_BSFaceGenUtils_fGeneticBlendFactorBodyMorphRegions);
}
}   // namespace ns_init_BSFaceGenUtils_fGeneticBlendFactorBodyMorphRegions

// @f4 0x142a54460  shared/facegen/BSFaceGenUtils.cpp:3188
namespace ns_init_BSFaceGenUtils_fGeneticBlendFactorFacialBoneRegions {
extern __declspec(thread) int32_t etMemContextS;  // allocation context

class SettingCollection
{
public:
	virtual void Unk00();
	virtual void Register(void* a_setting);  // 08
};

extern SettingCollection* SettingT_INISettingCollection_pCollection;
extern uint8_t BSFaceGenUtils_fGeneticBlendFactorFacialBoneRegions;

void SettingT_INISettingCollection_InitCollection();
void DestroyINISetting_fGeneticBlendFactorFacialBoneRegions_Facegen();  // src: symbol name
int atexit_atonexit(void (*a_func)());

// src: reasoned - static initializer: registers the setting under allocation context 99 and schedules its destructor.
int init_BSFaceGenUtils_fGeneticBlendFactorFacialBoneRegions()
{
	int32_t saved = etMemContextS;
	etMemContextS = 99;
	SettingT_INISettingCollection_InitCollection();
	SettingT_INISettingCollection_pCollection->Register(&BSFaceGenUtils_fGeneticBlendFactorFacialBoneRegions);
	etMemContextS = saved;
	return atexit_atonexit(DestroyINISetting_fGeneticBlendFactorFacialBoneRegions_Facegen);
}
}   // namespace ns_init_BSFaceGenUtils_fGeneticBlendFactorFacialBoneRegions

// @f4 0x142a544d0  shared/facegen/BSFaceGenUtils.cpp:3189
extern "C" __declspec(thread) uint32_t etMemContextS;
extern "C" void SettingT_INISettingCollection_InitCollection();
extern "C" int atexit_atonexit(void (*fn)());
extern "C" void __cdecl atexit_BSFaceGenUtils_fGeneticBlendFactorMorphSliders();
extern "C" uint8_t BSFaceGenUtils_fGeneticBlendFactorMorphSliders[];
extern "C" void** SettingT_INISettingCollection_pCollection;

// Initializes and registers the static INISetting entry.
// src: reasoned name
void RegisterINISetting() {
    uint32_t prev = etMemContextS;
    etMemContextS = 0x63;
    SettingT_INISettingCollection_InitCollection();
    ((void (__fastcall *)(void*, void*))((void**)SettingT_INISettingCollection_pCollection[0])[1])(SettingT_INISettingCollection_pCollection, &BSFaceGenUtils_fGeneticBlendFactorMorphSliders);
    etMemContextS = prev;
    atexit_atonexit(atexit_BSFaceGenUtils_fGeneticBlendFactorMorphSliders);
}

// @f4 0x142a54540  shared/facegen/BSFaceGenUtils.cpp:3185
namespace ns_init_BSFaceGenUtils_fGeneticBlendFactorSkinTone {
extern __declspec(thread) uint32_t etMemContextS;   // the thread's memory-context id

// Sets the thread's memory context for its lifetime and restores the previous one.
struct MemoryContextScope
{
	explicit MemoryContextScope(uint32_t context) : saved(etMemContextS) { etMemContextS = context; }
	~MemoryContextScope() { etMemContextS = saved; }
	uint32_t saved;
};

// src: RTTI (INISettingCollection); Add is slot 1
class INISettingCollection
{
public:
	virtual ~INISettingCollection();
	virtual void Add(void* setting);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;   // the singleton
extern unsigned char BSFaceGenUtils_fGeneticBlendFactorSkinTone[];         // the setting object
void SettingT_INISettingCollection_InitCollection();                          // creates the singleton on first use
void DestroyINISetting_fGeneticBlendFactorSkinTone_Facegen();
int atexit_atonexit(void (*function)());         // atexit

// src: STRING "fGeneticBlendFactorSkinTone:Facegen" (the key of the setting at BSFaceGenUtils_fGeneticBlendFactorSkinTone)
void InitINISetting_fGeneticBlendFactorSkinTone_Facegen()
{
	{
		MemoryContextScope scope(0x63);
		SettingT_INISettingCollection_InitCollection();
		SettingT_INISettingCollection_pCollection->Add(BSFaceGenUtils_fGeneticBlendFactorSkinTone);
	}
	atexit_atonexit(DestroyINISetting_fGeneticBlendFactorSkinTone_Facegen);
}
}   // namespace ns_init_BSFaceGenUtils_fGeneticBlendFactorSkinTone

// @f4 0x142a545b0  shared/facegen/BSFaceGenUtils.cpp:3186
namespace ns_init_BSFaceGenUtils_fGeneticBlendFactorWeight {
extern __declspec(thread) int32_t etMemContextS;  // allocation context

class SettingCollection
{
public:
	virtual void Unk00();
	virtual void Register(void* a_setting);  // 08
};

extern SettingCollection* SettingT_INISettingCollection_pCollection;
extern uint8_t BSFaceGenUtils_fGeneticBlendFactorWeight;

void SettingT_INISettingCollection_InitCollection();
void DestroyINISetting_fGeneticBlendFactorWeight_Facegen();  // src: symbol name
int atexit_atonexit(void (*a_func)());

// src: reasoned - static initializer: registers the setting under allocation context 99 and schedules its destructor.
int init_BSFaceGenUtils_fGeneticBlendFactorWeight()
{
	int32_t saved = etMemContextS;
	etMemContextS = 99;
	SettingT_INISettingCollection_InitCollection();
	SettingT_INISettingCollection_pCollection->Register(&BSFaceGenUtils_fGeneticBlendFactorWeight);
	etMemContextS = saved;
	return atexit_atonexit(DestroyINISetting_fGeneticBlendFactorWeight_Facegen);
}
}   // namespace ns_init_BSFaceGenUtils_fGeneticBlendFactorWeight
