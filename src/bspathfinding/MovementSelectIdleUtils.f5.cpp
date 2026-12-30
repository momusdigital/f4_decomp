// Functions of bspathfinding/MovementSelectIdleUtils in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142b39ba0  bspathfinding/MovementSelectIdleUtils.cpp:40
namespace ns_init_fMaxAcceptablePercentDesiredSpeedS {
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
extern unsigned char fMaxAcceptablePercentDesiredSpeedS[];         // the setting object
void SettingT_INISettingCollection_InitCollection();                          // creates the singleton on first use
void DestroyINISetting_fMaxAcceptablePercentDesiredSpeed_Pathfinding();
int atexit_atonexit(void (*function)());         // atexit

// src: STRING "fMaxAcceptablePercentDesiredSpeed:Pathfinding" (the key of the setting at fMaxAcceptablePercentDesiredSpeedS)
void InitINISetting_fMaxAcceptablePercentDesiredSpeed_Pathfinding()
{
	{
		MemoryContextScope scope(0x63);
		SettingT_INISettingCollection_InitCollection();
		SettingT_INISettingCollection_pCollection->Add(fMaxAcceptablePercentDesiredSpeedS);
	}
	atexit_atonexit(DestroyINISetting_fMaxAcceptablePercentDesiredSpeed_Pathfinding);
}
}   // namespace ns_init_fMaxAcceptablePercentDesiredSpeedS

// @f4 0x142b39c10  bspathfinding/MovementSelectIdleUtils.cpp:41
namespace ns_init_fMaxAcceptablePercentStartSpeedS {
extern __declspec(thread) int32_t etMemContextS;  // allocation context

class SettingCollection
{
public:
	virtual void Unk00();
	virtual void Register(void* a_setting);  // 08
};

extern SettingCollection* SettingT_INISettingCollection_pCollection;
extern uint8_t fMaxAcceptablePercentStartSpeedS;

void SettingT_INISettingCollection_InitCollection();
void DestroyINISetting_fMaxAcceptablePercentStartSpeed_Pathfinding();  // src: symbol name
int atexit_atonexit(void (*a_func)());

// src: reasoned - static initializer: registers the setting under allocation context 99 and schedules its destructor.
int init_fMaxAcceptablePercentStartSpeedS()
{
	int32_t saved = etMemContextS;
	etMemContextS = 99;
	SettingT_INISettingCollection_InitCollection();
	SettingT_INISettingCollection_pCollection->Register(&fMaxAcceptablePercentStartSpeedS);
	etMemContextS = saved;
	return atexit_atonexit(DestroyINISetting_fMaxAcceptablePercentStartSpeed_Pathfinding);
}
}   // namespace ns_init_fMaxAcceptablePercentStartSpeedS

// @f4 0x142b39ca0  bspathfinding/MovementSelectIdleUtils.cpp:37
namespace ns_init_fMaxOffsetFromPathToIgnoreSqrSC {
extern "C" __declspec(thread) uint32_t etMemContextS;
extern "C" void SettingT_INISettingCollection_InitCollection();
extern "C" int atexit_atonexit(void (*fn)());
extern "C" void __cdecl atexit_fMaxOffsetFromPathToIgnoreSqrSC();
extern "C" uint8_t fMaxOffsetFromPathToIgnoreSqrSC[];
extern "C" void** SettingT_INISettingCollection_pCollection;

// Initializes and registers the static INISetting entry.
// src: reasoned name
void RegisterINISetting() {
    uint32_t prev = etMemContextS;
    etMemContextS = 0x63;
    SettingT_INISettingCollection_InitCollection();
    ((void (__fastcall *)(void*, void*))((void**)SettingT_INISettingCollection_pCollection[0])[1])(SettingT_INISettingCollection_pCollection, &fMaxOffsetFromPathToIgnoreSqrSC);
    etMemContextS = prev;
    atexit_atonexit(atexit_fMaxOffsetFromPathToIgnoreSqrSC);
}
}   // namespace ns_init_fMaxOffsetFromPathToIgnoreSqrSC

// @f4 0x142b39d10  bspathfinding/MovementSelectIdleUtils.cpp:39
namespace ns_init_fMaxPercentDesiredOrientationAngleToTweenS {
extern "C" __declspec(thread) uint32_t etMemContextS;
extern "C" void SettingT_INISettingCollection_InitCollection();
extern "C" int atexit_atonexit(void (*fn)());
extern "C" void __cdecl atexit_fMaxPercentDesiredOrientationAngleToTweenS();
extern "C" uint8_t fMaxPercentDesiredOrientationAngleToTweenS[];
extern "C" void** SettingT_INISettingCollection_pCollection;

// Initializes and registers the static INISetting entry.
// src: reasoned name
void RegisterINISetting() {
    uint32_t prev = etMemContextS;
    etMemContextS = 0x63;
    SettingT_INISettingCollection_InitCollection();
    ((void (__fastcall *)(void*, void*))((void**)SettingT_INISettingCollection_pCollection[0])[1])(SettingT_INISettingCollection_pCollection, &fMaxPercentDesiredOrientationAngleToTweenS);
    etMemContextS = prev;
    atexit_atonexit(atexit_fMaxPercentDesiredOrientationAngleToTweenS);
}
}   // namespace ns_init_fMaxPercentDesiredOrientationAngleToTweenS

// @f4 0x142b39da0  bspathfinding/MovementSelectIdleUtils.cpp:32
namespace ns_init_fPathToAnimLengthMaxMultiplierSC {
extern "C" __declspec(thread) uint32_t etMemContextS;
extern "C" void SettingT_INISettingCollection_InitCollection();
extern "C" int atexit_atonexit(void (*fn)());
extern "C" void __cdecl atexit_fPathToAnimLengthMaxMultiplierSC();
extern "C" uint8_t fPathToAnimLengthMaxMultiplierSC[];
extern "C" void** SettingT_INISettingCollection_pCollection;

// Initializes and registers the static INISetting entry.
// src: reasoned name
void RegisterINISetting() {
    uint32_t prev = etMemContextS;
    etMemContextS = 0x63;
    SettingT_INISettingCollection_InitCollection();
    ((void (__fastcall *)(void*, void*))((void**)SettingT_INISettingCollection_pCollection[0])[1])(SettingT_INISettingCollection_pCollection, &fPathToAnimLengthMaxMultiplierSC);
    etMemContextS = prev;
    atexit_atonexit(atexit_fPathToAnimLengthMaxMultiplierSC);
}
}   // namespace ns_init_fPathToAnimLengthMaxMultiplierSC

// @f4 0x142b39e50  bspathfinding/MovementSelectIdleUtils.cpp:44
extern "C" __declspec(thread) uint32_t etMemContextS;
extern "C" void SettingT_INISettingCollection_InitCollection();
extern "C" int atexit_atonexit(void (*fn)());
extern "C" void __cdecl atexit_fWeightOfMovementAnglePercentageToTiesS();
extern "C" uint8_t fWeightOfMovementAnglePercentageToTiesS[];
extern "C" void** SettingT_INISettingCollection_pCollection;

// Initializes and registers the static INISetting entry.
// src: reasoned name
void RegisterINISetting() {
    uint32_t prev = etMemContextS;
    etMemContextS = 0x63;
    SettingT_INISettingCollection_InitCollection();
    ((void (__fastcall *)(void*, void*))((void**)SettingT_INISettingCollection_pCollection[0])[1])(SettingT_INISettingCollection_pCollection, &fWeightOfMovementAnglePercentageToTiesS);
    etMemContextS = prev;
    atexit_atonexit(atexit_fWeightOfMovementAnglePercentageToTiesS);
}

// @f4 0x142b39ec0  bspathfinding/MovementSelectIdleUtils.cpp:43
namespace ns_init_fWeightOfOrientationPercentageToTiesS {
extern "C" __declspec(thread) uint32_t etMemContextS;
extern "C" void SettingT_INISettingCollection_InitCollection();
extern "C" int atexit_atonexit(void (*fn)());
extern "C" void __cdecl atexit_fWeightOfOrientationPercentageToTiesS();
extern "C" uint8_t fWeightOfOrientationPercentageToTiesS[];
extern "C" void** SettingT_INISettingCollection_pCollection;

// Initializes and registers the static INISetting entry.
// src: reasoned name
void RegisterINISetting() {
    uint32_t prev = etMemContextS;
    etMemContextS = 0x63;
    SettingT_INISettingCollection_InitCollection();
    ((void (__fastcall *)(void*, void*))((void**)SettingT_INISettingCollection_pCollection[0])[1])(SettingT_INISettingCollection_pCollection, &fWeightOfOrientationPercentageToTiesS);
    etMemContextS = prev;
    atexit_atonexit(atexit_fWeightOfOrientationPercentageToTiesS);
}
}   // namespace ns_init_fWeightOfOrientationPercentageToTiesS

// @f4 0x142b39f30  bspathfinding/MovementSelectIdleUtils.cpp:45
namespace ns_init_fWeightOfSpeedPercentageToTiesS {
extern __declspec(thread) int32_t etMemContextS;  // allocation context

class SettingCollection
{
public:
	virtual void Unk00();
	virtual void Register(void* a_setting);  // 08
};

extern SettingCollection* SettingT_INISettingCollection_pCollection;
extern uint8_t fWeightOfSpeedPercentageToTiesS;

void SettingT_INISettingCollection_InitCollection();
void DestroyINISetting_fWeightOfSpeedPercentageToTies_Pathfinding();  // src: symbol name
int atexit_atonexit(void (*a_func)());

// src: reasoned - static initializer: registers the setting under allocation context 99 and schedules its destructor.
int init_fWeightOfSpeedPercentageToTiesS()
{
	int32_t saved = etMemContextS;
	etMemContextS = 99;
	SettingT_INISettingCollection_InitCollection();
	SettingT_INISettingCollection_pCollection->Register(&fWeightOfSpeedPercentageToTiesS);
	etMemContextS = saved;
	return atexit_atonexit(DestroyINISetting_fWeightOfSpeedPercentageToTies_Pathfinding);
}
}   // namespace ns_init_fWeightOfSpeedPercentageToTiesS

// @f4 0x142b39fa0  bspathfinding/MovementSelectIdleUtils.cpp:46
namespace ns_init_fWrongRotationalDirectionAdditiveToTiesS {
extern __declspec(thread) int32_t etMemContextS;  // allocation context

class SettingCollection
{
public:
	virtual void Unk00();
	virtual void Register(void* a_setting);  // 08
};

extern SettingCollection* SettingT_INISettingCollection_pCollection;
extern uint8_t fWrongRotationalDirectionAdditiveToTiesS;

void SettingT_INISettingCollection_InitCollection();
void DestroyINISetting_fWrongRotationalDirectionAdditiveToTies_Pathfinding();  // src: symbol name
int atexit_atonexit(void (*a_func)());

// src: reasoned - static initializer: registers the setting under allocation context 99 and schedules its destructor.
int init_fWrongRotationalDirectionAdditiveToTiesS()
{
	int32_t saved = etMemContextS;
	etMemContextS = 99;
	SettingT_INISettingCollection_InitCollection();
	SettingT_INISettingCollection_pCollection->Register(&fWrongRotationalDirectionAdditiveToTiesS);
	etMemContextS = saved;
	return atexit_atonexit(DestroyINISetting_fWrongRotationalDirectionAdditiveToTies_Pathfinding);
}
}   // namespace ns_init_fWrongRotationalDirectionAdditiveToTiesS
