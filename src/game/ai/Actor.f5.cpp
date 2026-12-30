// Functions of game/ai/Actor in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142aa5a00  game/ai/Actor.cpp:35067
namespace ns_init_fDecapInitialSpeed {
extern "C" __declspec(thread) uint32_t etMemContextS;
extern "C" void SettingT_INISettingCollection_InitCollection();
extern "C" int atexit_atonexit(void (*fn)());
extern "C" void __cdecl atexit_fDecapInitialSpeed();
extern "C" uint8_t fDecapInitialSpeed[];
extern "C" void** SettingT_INISettingCollection_pCollection;

// Initializes and registers the static INISetting entry.
// src: reasoned name
void RegisterINISetting() {
    uint32_t prev = etMemContextS;
    etMemContextS = 0x63;
    SettingT_INISettingCollection_InitCollection();
    ((void (__fastcall *)(void*, void*))((void**)SettingT_INISettingCollection_pCollection[0])[1])(SettingT_INISettingCollection_pCollection, &fDecapInitialSpeed);
    etMemContextS = prev;
    atexit_atonexit(atexit_fDecapInitialSpeed);
}
}   // namespace ns_init_fDecapInitialSpeed

// @f4 0x142aa5aa0  game/ai/Actor.cpp:367
// src: PC_PDB_2019 0x142aa5aa0: fElevatorFadeStartTime. One definition, two functions: its dynamic initializer 0x142aa5aa0 and its atexit
// destructor 0x142bdded0.
SettingT<INISettingCollection> fElevatorFadeStartTime("fElevatorFadeStartTime:General", 4.0f);

// @f4 0x142aa5b10  game/ai/Actor.cpp:37603
namespace ns_init_fFXPickMaxDistance {
extern "C" __declspec(thread) uint32_t etMemContextS;
extern "C" void SettingT_INISettingCollection_InitCollection();
extern "C" int atexit_atonexit(void (*fn)());
extern "C" void __cdecl atexit_fFXPickMaxDistance();
extern "C" uint8_t fFXPickMaxDistance[];
extern "C" void** SettingT_INISettingCollection_pCollection;

// Initializes and registers the static INISetting entry.
// src: reasoned name
void RegisterINISetting() {
    uint32_t prev = etMemContextS;
    etMemContextS = 0x63;
    SettingT_INISettingCollection_InitCollection();
    ((void (__fastcall *)(void*, void*))((void**)SettingT_INISettingCollection_pCollection[0])[1])(SettingT_INISettingCollection_pCollection, &fFXPickMaxDistance);
    etMemContextS = prev;
    atexit_atonexit(atexit_fFXPickMaxDistance);
}
}   // namespace ns_init_fFXPickMaxDistance

// @f4 0x142aa5b80  game/ai/Actor.cpp:965
namespace ns_init_fFollowerTeleportOffsetFudgeSC {
extern __declspec(thread) int32_t etMemContextS;  // allocation context

class SettingCollection
{
public:
	virtual void Unk00();
	virtual void Register(void* a_setting);  // 08
};

extern SettingCollection* SettingT_INISettingCollection_pCollection;
extern uint8_t fFollowerTeleportOffsetFudgeSC;

void SettingT_INISettingCollection_InitCollection();
void DestroyINISetting_fFollowerTeleportOffsetFudge_Pathfinding();  // src: symbol name
int atexit_atonexit(void (*a_func)());

// src: reasoned - static initializer: registers the setting under allocation context 99 and schedules its destructor.
int init_fFollowerTeleportOffsetFudgeSC()
{
	int32_t saved = etMemContextS;
	etMemContextS = 99;
	SettingT_INISettingCollection_InitCollection();
	SettingT_INISettingCollection_pCollection->Register(&fFollowerTeleportOffsetFudgeSC);
	etMemContextS = saved;
	return atexit_atonexit(DestroyINISetting_fFollowerTeleportOffsetFudge_Pathfinding);
}
}   // namespace ns_init_fFollowerTeleportOffsetFudgeSC

// @f4 0x142aa5bf0  game/ai/Actor.cpp:882
// src: PC_PDB_2019 0x142aa5bf0: fFootIKDistance. One definition, two functions: its dynamic initializer 0x142aa5bf0 and its atexit
// destructor 0x142bddf90.
SettingT<INISettingCollection> fFootIKDistance("fFootIKDistance:GamePlay", 1024.0f);

// @f4 0x142aa5c60  game/ai/Actor.cpp:906
// src: PC_PDB_2019 0x142aa5c60: fHardLandingDamageThreshold. One definition, two functions: its dynamic initializer 0x142aa5c60 and its atexit
// destructor 0x142bddfd0.
SettingT<INISettingCollection> fHardLandingDamageThreshold("fHardLandingDamageThreshold:Audio", 500.0f);

// @f4 0x142aa5cd0  game/ai/Actor.cpp:889
// src: PC_PDB_2019 0x142aa5cd0: fHitEffectThresholdMod. One definition, two functions: its dynamic initializer 0x142aa5cd0 and its atexit
// destructor 0x142bde010.
SettingT<INISettingCollection> fHitEffectThresholdMod("fHitEffectThresholdMod:Combat", 0.04f);

// @f4 0x142aa5d40  game/ai/Actor.cpp:888
// src: PC_PDB_2019 0x142aa5d40: fHitEffectThresholdSevere. One definition, two functions: its dynamic initializer 0x142aa5d40 and its atexit
// destructor 0x142bde050.
SettingT<INISettingCollection> fHitEffectThresholdSevere("fHitEffectThresholdSevere:Combat", 0.043f);

// @f4 0x142aa5db0  game/ai/Actor.cpp:877
// src: PC_PDB_2019 0x142aa5db0: fHitVectorDelay. One definition, two functions: its dynamic initializer 0x142aa5db0 and its atexit
// destructor 0x142bde090.
SettingT<INISettingCollection> fHitVectorDelay("fHitVectorDelay:Combat", 0.4f);

// @f4 0x142aa5e20  game/ai/Actor.cpp:880
// src: PC_PDB_2019 0x142aa5e20: fJumpAnimDelay. One definition, two functions: its dynamic initializer 0x142aa5e20 and its atexit
// destructor 0x142bde0d0.
SettingT<INISettingCollection> fJumpAnimDelay("fJumpAnimDelay:HAVOK", 0.75f);

// @f4 0x142aa5e90  game/ai/Actor.cpp:365
// src: PC_PDB_2019 0x142aa5e90: fLookAtPointZOffsetS. One definition, two functions: its dynamic initializer 0x142aa5e90 and its atexit
// destructor 0x142bde110.
SettingT<INISettingCollection> fLookAtPointZOffsetS("fLookAtPointZOffset:Pathfinding", 30.0f);

// @f4 0x142aa5f40  game/ai/Actor.cpp:949
// src: PC_PDB_2019 0x142aa5f40: fMaxFrameCounterDifferenceToConsiderVisibleS. One definition, two functions: its dynamic initializer 0x142aa5f40 and its atexit
// destructor 0x142bde150.
SettingT<INISettingCollection> fMaxFrameCounterDifferenceToConsiderVisibleS("fMaxFrameCounterDifferenceToConsiderVisible:Animation", 0.06666667f);

// @f4 0x142aa5fb0  game/ai/Actor.cpp:903
// src: PC_PDB_2019 0x142aa5fb0: fMaxPathLookAtPointDistSC. One definition, two functions: its dynamic initializer 0x142aa5fb0 and its atexit
// destructor 0x142bde190.
SettingT<INISettingCollection> fMaxPathLookAtPointDistSC("fMaxPathLookAtPointDist:HeadTracking", 512.0f);

// @f4 0x142aa6020  game/ai/Actor.cpp:366
// src: PC_PDB_2019 0x142aa6020: fMaxSpeedPercentageDifferenceToAttemptFootSyncS. One definition, two functions: its dynamic initializer 0x142aa6020 and its atexit
// destructor 0x142bde1d0.
SettingT<INISettingCollection> fMaxSpeedPercentageDifferenceToAttemptFootSyncS("fMaxSpeedPercentageDifferenceToAttemptFootSync:Pathfinding", 0.05f);

// @f4 0x142aa6090  game/ai/Actor.cpp:878
// src: PC_PDB_2019 0x142aa6090: fMinBloodDamage. One definition, two functions: its dynamic initializer 0x142aa6090 and its atexit
// destructor 0x142bde210.
SettingT<INISettingCollection> fMinBloodDamage("fMinBloodDamage:Combat", 1.0f);

// @f4 0x142aa6100  game/ai/Actor.cpp:902
// src: PC_PDB_2019 0x142aa6100: fMinPathLookAtPointDistSC. One definition, two functions: its dynamic initializer 0x142aa6100 and its atexit
// destructor 0x142bde250.
SettingT<INISettingCollection> fMinPathLookAtPointDistSC("fMinPathLookAtPointDist:HeadTracking", 128.0f);

// @f4 0x142aa6170  game/ai/Actor.cpp:16705
namespace ns_init_NavMeshMovement_fNotVisibleNavmeshMoveDist {
extern __declspec(thread) int32_t etMemContextS;  // allocation context

class SettingCollection
{
public:
	virtual void Unk00();
	virtual void Register(void* a_setting);  // 08
};

extern SettingCollection* SettingT_INISettingCollection_pCollection;
extern uint8_t NavMeshMovement_fNotVisibleNavmeshMoveDist;

void SettingT_INISettingCollection_InitCollection();
void DestroyINISetting_fNotVisibleNavmeshMoveDist_Actor();  // src: symbol name
int atexit_atonexit(void (*a_func)());

// src: reasoned - static initializer: registers the setting under allocation context 99 and schedules its destructor.
int init_NavMeshMovement_fNotVisibleNavmeshMoveDist()
{
	int32_t saved = etMemContextS;
	etMemContextS = 99;
	SettingT_INISettingCollection_InitCollection();
	SettingT_INISettingCollection_pCollection->Register(&NavMeshMovement_fNotVisibleNavmeshMoveDist);
	etMemContextS = saved;
	return atexit_atonexit(DestroyINISetting_fNotVisibleNavmeshMoveDist_Actor);
}
}   // namespace ns_init_NavMeshMovement_fNotVisibleNavmeshMoveDist

// @f4 0x142aa61e0  game/ai/Actor.cpp:904
// src: PC_PDB_2019 0x142aa61e0: fPathLookAtPointTimeSC. One definition, two functions: its dynamic initializer 0x142aa61e0 and its atexit
// destructor 0x142bde2d0.
SettingT<INISettingCollection> fPathLookAtPointTimeSC("fPathLookAtPointTime:HeadTracking", 2.0f);

// @f4 0x142aa6250  game/ai/Actor.cpp:672
// src: PC_PDB_2019 0x142aa6250: fPlayerFlyingMountBaseTargetSpeed. One definition, two functions: its dynamic initializer 0x142aa6250 and its atexit
// destructor 0x142bde310.
SettingT<INISettingCollection> fPlayerFlyingMountBaseTargetSpeed("fPlayerFlyingMountBaseTargetSpeed:GENERAL", 700.0f);

// @f4 0x142aa62c0  game/ai/Actor.cpp:919
// src: PC_PDB_2019 0x142aa62c0: fPlayerMaxLookDown. One definition, two functions: its dynamic initializer 0x142aa62c0 and its atexit
// destructor 0x142bde350.
SettingT<INISettingCollection> fPlayerMaxLookDown("fPlayerMaxLookDown:Controls", -80.0f);

// @f4 0x142aa6330  game/ai/Actor.cpp:918
// src: PC_PDB_2019 0x142aa6330: fPlayerMaxLookUp. One definition, two functions: its dynamic initializer 0x142aa6330 and its atexit
// destructor 0x142bde390.
SettingT<INISettingCollection> fPlayerMaxLookUp("fPlayerMaxLookUp:Controls", 80.0f);

// @f4 0x142aa63a0  game/ai/Actor.cpp:670
// src: PC_PDB_2019 0x142aa63a0: fQuadrupedPitchMult. One definition, two functions: its dynamic initializer 0x142aa63a0 and its atexit
// destructor 0x142bde3d0.
SettingT<INISettingCollection> fQuadrupedPitchMult("fQuadrupedPitchMult:HAVOK", 5.7f);

// @f4 0x142aa6410  game/ai/Actor.cpp:925
// src: PC_PDB_2019 0x142aa6410: fRotSpeedCondScaleMinSC. One definition, two functions: its dynamic initializer 0x142aa6410 and its atexit
// destructor 0x142bde410.
SettingT<INISettingCollection> fRotSpeedCondScaleMinSC("fRotSpeedCondScaleMin:Pathfinding", 0.5f);

// @f4 0x142aa64c0  game/ai/Actor.cpp:900
// src: PC_PDB_2019 0x142aa64c0: fUpdateDelaySecondsMax. One definition, two functions: its dynamic initializer 0x142aa64c0 and its atexit
// destructor 0x142bde450.
SettingT<INISettingCollection> fUpdateDelaySecondsMax("fUpdateDelaySecondsMax:HeadTracking", 1.5f);

// @f4 0x142aa6530  game/ai/Actor.cpp:899
namespace ns_init_fUpdateDelaySecondsMin {
extern "C" __declspec(thread) uint32_t etMemContextS;
extern "C" void SettingT_INISettingCollection_InitCollection();
extern "C" int atexit_atonexit(void (*fn)());
extern "C" void __cdecl atexit_fUpdateDelaySecondsMin();
extern "C" uint8_t fUpdateDelaySecondsMin[];
extern "C" void** SettingT_INISettingCollection_pCollection;

// Initializes and registers the static INISetting entry.
// src: reasoned name
void RegisterINISetting() {
    uint32_t prev = etMemContextS;
    etMemContextS = 0x63;
    SettingT_INISettingCollection_InitCollection();
    ((void (__fastcall *)(void*, void*))((void**)SettingT_INISettingCollection_pCollection[0])[1])(SettingT_INISettingCollection_pCollection, &fUpdateDelaySecondsMin);
    etMemContextS = prev;
    atexit_atonexit(atexit_fUpdateDelaySecondsMin);
}
}   // namespace ns_init_fUpdateDelaySecondsMin

// @f4 0x142aa65a0  game/ai/Actor.cpp:16706
extern "C" __declspec(thread) uint32_t etMemContextS;
extern "C" void SettingT_INISettingCollection_InitCollection();
extern "C" int atexit_atonexit(void (*fn)());
extern "C" void __cdecl atexit_NavMeshMovement_fVisibleNavmeshMoveDist();
extern "C" uint8_t NavMeshMovement_fVisibleNavmeshMoveDist[];
extern "C" void** SettingT_INISettingCollection_pCollection;

// Initializes and registers the static INISetting entry.
// src: reasoned name
void RegisterINISetting() {
    uint32_t prev = etMemContextS;
    etMemContextS = 0x63;
    SettingT_INISettingCollection_InitCollection();
    ((void (__fastcall *)(void*, void*))((void**)SettingT_INISettingCollection_pCollection[0])[1])(SettingT_INISettingCollection_pCollection, &NavMeshMovement_fVisibleNavmeshMoveDist);
    etMemContextS = prev;
    atexit_atonexit(atexit_NavMeshMovement_fVisibleNavmeshMoveDist);
}
