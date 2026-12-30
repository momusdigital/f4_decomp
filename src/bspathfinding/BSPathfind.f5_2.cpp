// Functions of bspathfinding/BSPathfind in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142b388f0  bspathfinding/BSPathfind.cpp:52
namespace ns_init_fFindClosestEdgesRadius {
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
extern unsigned char fFindClosestEdgesRadius[];         // the setting object
void SettingT_INISettingCollection_InitCollection();                          // creates the singleton on first use
void DestroyINISetting_fFindClosestEdgesRadius_BSPathing();
int atexit_atonexit(void (*function)());         // atexit

// src: STRING "fFindClosestEdgesRadius:BSPathing" (the key of the setting at fFindClosestEdgesRadius)
void InitINISetting_fFindClosestEdgesRadius_BSPathing()
{
	{
		MemoryContextScope scope(0x63);
		SettingT_INISettingCollection_InitCollection();
		SettingT_INISettingCollection_pCollection->Add(fFindClosestEdgesRadius);
	}
	atexit_atonexit(DestroyINISetting_fFindClosestEdgesRadius_BSPathing);
}
}   // namespace ns_init_fFindClosestEdgesRadius

// @f4 0x142b38960  bspathfinding/BSPathfind.cpp:60
namespace ns_init_fLedgeJumpHeightBufferSC {
extern __declspec(thread) int32_t etMemContextS;  // allocation context

class SettingCollection
{
public:
	virtual void Unk00();
	virtual void Register(void* a_setting);  // 08
};

extern SettingCollection* SettingT_INISettingCollection_pCollection;
extern uint8_t fLedgeJumpHeightBufferSC;

void SettingT_INISettingCollection_InitCollection();
void DestroyINISetting_fLedgeJumpHeightBuffer_Pathfinding();  // src: symbol name
int atexit_atonexit(void (*a_func)());

// src: reasoned - static initializer: registers the setting under allocation context 99 and schedules its destructor.
int init_fLedgeJumpHeightBufferSC()
{
	int32_t saved = etMemContextS;
	etMemContextS = 99;
	SettingT_INISettingCollection_InitCollection();
	SettingT_INISettingCollection_pCollection->Register(&fLedgeJumpHeightBufferSC);
	etMemContextS = saved;
	return atexit_atonexit(DestroyINISetting_fLedgeJumpHeightBuffer_Pathfinding);
}
}   // namespace ns_init_fLedgeJumpHeightBufferSC

// @f4 0x142b389f0  bspathfinding/BSPathfind.cpp:53
namespace ns_init_fPseudoSweptSegmentMinObstacleWidth {
extern __declspec(thread) int32_t etMemContextS;  // allocation context

class SettingCollection
{
public:
	virtual void Unk00();
	virtual void Register(void* a_setting);  // 08
};

extern SettingCollection* SettingT_INISettingCollection_pCollection;
extern uint8_t fPseudoSweptSegmentMinObstacleWidth;

void SettingT_INISettingCollection_InitCollection();
void DestroyINISetting_fPseudoSweptSegmentMinObstacleWidth_BSPathing();  // src: symbol name
int atexit_atonexit(void (*a_func)());

// src: reasoned - static initializer: registers the setting under allocation context 99 and schedules its destructor.
int init_fPseudoSweptSegmentMinObstacleWidth()
{
	int32_t saved = etMemContextS;
	etMemContextS = 99;
	SettingT_INISettingCollection_InitCollection();
	SettingT_INISettingCollection_pCollection->Register(&fPseudoSweptSegmentMinObstacleWidth);
	etMemContextS = saved;
	return atexit_atonexit(DestroyINISetting_fPseudoSweptSegmentMinObstacleWidth_BSPathing);
}
}   // namespace ns_init_fPseudoSweptSegmentMinObstacleWidth

// @f4 0x142b38aa0  bspathfinding/BSPathfind.cpp:59
extern "C" __declspec(thread) uint32_t etMemContextS;
extern "C" void SettingT_INISettingCollection_InitCollection();
extern "C" int atexit_atonexit(void (*fn)());
extern "C" void __cdecl atexit_fStaticPathTangentSmoothingFactorC();
extern "C" uint8_t fStaticPathTangentSmoothingFactorC[];
extern "C" void** SettingT_INISettingCollection_pCollection;

// Initializes and registers the static INISetting entry.
// src: reasoned name
void RegisterINISetting() {
    uint32_t prev = etMemContextS;
    etMemContextS = 0x63;
    SettingT_INISettingCollection_InitCollection();
    ((void (__fastcall *)(void*, void*))((void**)SettingT_INISettingCollection_pCollection[0])[1])(SettingT_INISettingCollection_pCollection, &fStaticPathTangentSmoothingFactorC);
    etMemContextS = prev;
    atexit_atonexit(atexit_fStaticPathTangentSmoothingFactorC);
}

// @f4 0x142b38b10  bspathfinding/BSPathfind.cpp:70
// src: PC_PDB_2019 0x142b38b10: fTangentMagnitudeForPathEndpoints. One definition, two functions: its dynamic initializer 0x142b38b10 and its atexit
// destructor 0x142c01fd0.
SettingT<INISettingCollection> fTangentMagnitudeForPathEndpoints("fTangentMagnitudeForPathEndpoints:Pathfinding", 1.0f);
