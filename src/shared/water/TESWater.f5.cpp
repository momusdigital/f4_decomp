// Functions of shared/water/TESWater in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142a68ed0  shared/water/TESWater.cpp:137
namespace ns_init_TESWaterSystem_fCubeMapRefreshRate {
extern "C" __declspec(thread) uint32_t etMemContextS;
extern "C" void SettingT_INISettingCollection_InitCollection();
extern "C" int atexit_atonexit(void (*fn)());
extern "C" void __cdecl atexit_TESWaterSystem_fCubeMapRefreshRate();
extern "C" uint8_t TESWaterSystem_fCubeMapRefreshRate[];
extern "C" void** SettingT_INISettingCollection_pCollection;

// Initializes and registers the static INISetting entry.
// src: reasoned name
void RegisterINISetting() {
    uint32_t prev = etMemContextS;
    etMemContextS = 0x63;
    SettingT_INISettingCollection_InitCollection();
    ((void (__fastcall *)(void*, void*))((void**)SettingT_INISettingCollection_pCollection[0])[1])(SettingT_INISettingCollection_pCollection, &TESWaterSystem_fCubeMapRefreshRate);
    etMemContextS = prev;
    atexit_atonexit(atexit_TESWaterSystem_fCubeMapRefreshRate);
}
}   // namespace ns_init_TESWaterSystem_fCubeMapRefreshRate

// @f4 0x142a68f40  shared/water/TESWater.cpp:149
namespace ns_init_TESWaterSystem_fExteriorWaterReflectionThreshold {
extern __declspec(thread) int32_t etMemContextS;  // allocation context

class SettingCollection
{
public:
	virtual void Unk00();
	virtual void Register(void* a_setting);  // 08
};

extern SettingCollection* SettingT_INISettingCollection_pCollection;
extern uint8_t TESWaterSystem_fExteriorWaterReflectionThreshold;

void SettingT_INISettingCollection_InitCollection();
void DestroyINISetting_fExteriorWaterReflectionThreshold_Water();  // src: symbol name
int atexit_atonexit(void (*a_func)());

// src: reasoned - static initializer: registers the setting under allocation context 99 and schedules its destructor.
int init_TESWaterSystem_fExteriorWaterReflectionThreshold()
{
	int32_t saved = etMemContextS;
	etMemContextS = 99;
	SettingT_INISettingCollection_InitCollection();
	SettingT_INISettingCollection_pCollection->Register(&TESWaterSystem_fExteriorWaterReflectionThreshold);
	etMemContextS = saved;
	return atexit_atonexit(DestroyINISetting_fExteriorWaterReflectionThreshold_Water);
}
}   // namespace ns_init_TESWaterSystem_fExteriorWaterReflectionThreshold

// @f4 0x142a68fb0  shared/water/TESWater.cpp:150
extern "C" __declspec(thread) uint32_t etMemContextS;
extern "C" void SettingT_INISettingCollection_InitCollection();
extern "C" int atexit_atonexit(void (*fn)());
extern "C" void __cdecl atexit_TESWaterSystem_fInteriorWaterReflectionThreshold();
extern "C" uint8_t TESWaterSystem_fInteriorWaterReflectionThreshold[];
extern "C" void** SettingT_INISettingCollection_pCollection;

// Initializes and registers the static INISetting entry.
// src: reasoned name
void RegisterINISetting() {
    uint32_t prev = etMemContextS;
    etMemContextS = 0x63;
    SettingT_INISettingCollection_InitCollection();
    ((void (__fastcall *)(void*, void*))((void**)SettingT_INISettingCollection_pCollection[0])[1])(SettingT_INISettingCollection_pCollection, &TESWaterSystem_fInteriorWaterReflectionThreshold);
    etMemContextS = prev;
    atexit_atonexit(atexit_TESWaterSystem_fInteriorWaterReflectionThreshold);
}

// @f4 0x142a69020  shared/water/TESWater.cpp:115
namespace ns_init_TESWaterSystem_fSurfaceTileSize {
extern __declspec(thread) int32_t etMemContextS;  // allocation context

class SettingCollection
{
public:
	virtual void Unk00();
	virtual void Register(void* a_setting);  // 08
};

extern SettingCollection* SettingT_INISettingCollection_pCollection;
extern uint8_t TESWaterSystem_fSurfaceTileSize;

void SettingT_INISettingCollection_InitCollection();
void DestroyINISetting_fSurfaceTileSize_Water();  // src: symbol name
int atexit_atonexit(void (*a_func)());

// src: reasoned - static initializer: registers the setting under allocation context 99 and schedules its destructor.
int init_TESWaterSystem_fSurfaceTileSize()
{
	int32_t saved = etMemContextS;
	etMemContextS = 99;
	SettingT_INISettingCollection_InitCollection();
	SettingT_INISettingCollection_pCollection->Register(&TESWaterSystem_fSurfaceTileSize);
	etMemContextS = saved;
	return atexit_atonexit(DestroyINISetting_fSurfaceTileSize_Water);
}
}   // namespace ns_init_TESWaterSystem_fSurfaceTileSize

// @f4 0x142a69090  shared/water/TESWater.cpp:116
namespace ns_init_TESWaterSystem_fTileTextureDivisor {
extern __declspec(thread) int32_t etMemContextS;  // allocation context

class SettingCollection
{
public:
	virtual void Unk00();
	virtual void Register(void* a_setting);  // 08
};

extern SettingCollection* SettingT_INISettingCollection_pCollection;
extern uint8_t TESWaterSystem_fTileTextureDivisor;

void SettingT_INISettingCollection_InitCollection();
void DestroyINISetting_fTileTextureDivisor_Water();  // src: symbol name
int atexit_atonexit(void (*a_func)());

// src: reasoned - static initializer: registers the setting under allocation context 99 and schedules its destructor.
int init_TESWaterSystem_fTileTextureDivisor()
{
	int32_t saved = etMemContextS;
	etMemContextS = 99;
	SettingT_INISettingCollection_InitCollection();
	SettingT_INISettingCollection_pCollection->Register(&TESWaterSystem_fTileTextureDivisor);
	etMemContextS = saved;
	return atexit_atonexit(DestroyINISetting_fTileTextureDivisor_Water);
}
}   // namespace ns_init_TESWaterSystem_fTileTextureDivisor

// @f4 0x142a69100  shared/water/TESWater.cpp:143
namespace ns_init_TESWaterSystem_fWadingWaterQuadSize {
extern "C" __declspec(thread) uint32_t etMemContextS;
extern "C" void SettingT_INISettingCollection_InitCollection();
extern "C" int atexit_atonexit(void (*fn)());
extern "C" void __cdecl atexit_TESWaterSystem_fWadingWaterQuadSize();
extern "C" uint8_t TESWaterSystem_fWadingWaterQuadSize[];
extern "C" void** SettingT_INISettingCollection_pCollection;

// Initializes and registers the static INISetting entry.
// src: reasoned name
void RegisterINISetting() {
    uint32_t prev = etMemContextS;
    etMemContextS = 0x63;
    SettingT_INISettingCollection_InitCollection();
    ((void (__fastcall *)(void*, void*))((void**)SettingT_INISettingCollection_pCollection[0])[1])(SettingT_INISettingCollection_pCollection, &TESWaterSystem_fWadingWaterQuadSize);
    etMemContextS = prev;
    atexit_atonexit(atexit_TESWaterSystem_fWadingWaterQuadSize);
}
}   // namespace ns_init_TESWaterSystem_fWadingWaterQuadSize

// @f4 0x142a69170  shared/water/TESWater.cpp:144
namespace ns_init_TESWaterSystem_fWadingWaterTextureRes {
extern __declspec(thread) int32_t etMemContextS;  // allocation context

class SettingCollection
{
public:
	virtual void Unk00();
	virtual void Register(void* a_setting);  // 08
};

extern SettingCollection* SettingT_INISettingCollection_pCollection;
extern uint8_t TESWaterSystem_fWadingWaterTextureRes;

void SettingT_INISettingCollection_InitCollection();
void DestroyINISetting_fWadingWaterTextureRes_Water();  // src: symbol name
int atexit_atonexit(void (*a_func)());

// src: reasoned - static initializer: registers the setting under allocation context 99 and schedules its destructor.
int init_TESWaterSystem_fWadingWaterTextureRes()
{
	int32_t saved = etMemContextS;
	etMemContextS = 99;
	SettingT_INISettingCollection_InitCollection();
	SettingT_INISettingCollection_pCollection->Register(&TESWaterSystem_fWadingWaterTextureRes);
	etMemContextS = saved;
	return atexit_atonexit(DestroyINISetting_fWadingWaterTextureRes_Water);
}
}   // namespace ns_init_TESWaterSystem_fWadingWaterTextureRes

// @f4 0x142a691e0  shared/water/TESWater.cpp:146
namespace ns_init_TESWaterSystem_fWaterGroupHeightRange {
extern __declspec(thread) int32_t etMemContextS;  // allocation context

class SettingCollection
{
public:
	virtual void Unk00();
	virtual void Register(void* a_setting);  // 08
};

extern SettingCollection* SettingT_INISettingCollection_pCollection;
extern uint8_t TESWaterSystem_fWaterGroupHeightRange;

void SettingT_INISettingCollection_InitCollection();
void DestroyINISetting_fWaterGroupHeightRange_Water();  // src: symbol name
int atexit_atonexit(void (*a_func)());

// src: reasoned - static initializer: registers the setting under allocation context 99 and schedules its destructor.
int init_TESWaterSystem_fWaterGroupHeightRange()
{
	int32_t saved = etMemContextS;
	etMemContextS = 99;
	SettingT_INISettingCollection_InitCollection();
	SettingT_INISettingCollection_pCollection->Register(&TESWaterSystem_fWaterGroupHeightRange);
	etMemContextS = saved;
	return atexit_atonexit(DestroyINISetting_fWaterGroupHeightRange_Water);
}
}   // namespace ns_init_TESWaterSystem_fWaterGroupHeightRange

// @f4 0x142a694b0  shared/water/TESWater.cpp:179
// src: PC_PDB_2019 0x142a694b0: fRefractionWaterPlaneBias. One definition, two functions: its dynamic initializer 0x142a694b0 and its atexit
// destructor 0x142bc0040.
SettingT<INISettingCollection> fRefractionWaterPlaneBias("fRefractionWaterPlaneBias:Water", 3.0f);
